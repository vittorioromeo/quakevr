#include "q_types.h"
#include "keys_seat.h"
#include <stdio.h>
#include <stdlib.h>
// vr_menubrand.cpp -- the menus in Quake VR's colours:
//
// - The banner: Quake VR: UNLEASHED's vertical logo (quakevr/gfx/vr/menu_banner.png, made by
//   Misc/quakevr/make_menu_banner.py) where Quake's vertical plaque (gfx/qplaque.lmp) was, as tall (144 menu pixels
//   from its top), centred a little left of the plaque's column so that the main menu's cursor stays clear of it
//   (menu.c, M_DrawPlaque). With the VR menu style the plaque is left out (the panel's rows reach its column), so the
//   banner stands at the panel's right edge, vertically centred (menulayout), on every menu, the same size on all. The
//   image is mipmapped and filtered smoothly, and only its opaque rectangle is drawn (the image found from its alpha).
//   Without the image: Quake's plaque, as before.
// - The version label (vr_menu_version): "Quake VR: UNLEASHED - v0.9" over "by Vittorio Romeo" over a "Support on
//   Ko-fi" link (Ko-fi's cup before it), small, right-aligned in a box like the status box's (as far from the corner,
//   its lines as far inside it) in the canvas's bottom right corner of every menu (VR and flat), the version from the
//   repository's VERSION file (VR_Version: MAJOR.MINOR while PATCH is 0, else the whole), a dev build's "-dev" fainter;
//   the build (VR_BuildInfo) small and faint at its bottom (menulayout). The VR menu style's zoom buttons stand over it.
//   Drawn before the page (what opens over it hides it), and only where nothing the menu draws reaches under it
//   (qvr::menu::contentRightBelow) nor the status box comes down to it. The link lights up under the laser or the
//   desktop mouse; a press (trigger, click) opens https://ko-fi.com/vittorioromeovee in the desktop's browser
//   (SDL_OpenURL) once, and the link says so for a few seconds (vr_menu_link_dryrun: only printed).
// - The update notice (vr_update.cpp: the release feed names a newer version; vr_update_check): "Update available:
//   Quake VR: UNLEASHED X.Y.Z" in a box of its own just above the version box (right-aligned with it), a link like
//   Ko-fi's (lit under the laser or the mouse; a press opens the release's page once, the same feedback, repeat guard
//   and dry run). Drawn with the version box only, and only where the menu leaves room for it there too.
// - The colours (vr_menu_recolor): while the menus draw, the gui shader turns their browns, tans, oranges and
//   yellows towards a blood red (gl_shaders.h, MenuRecolor; gl_draw.c, Draw_SetMenuRecolor), a true hue change in
//   Oklab: the lightness kept, the chroma kept but for vr_menu_recolor_saturation, greys, blues and greens left
//   alone. Only what M_Draw draws: not the game, the HUD or the console under the menu; and not the banner, which
//   is red already.

#include "vr_color.hpp"
#include "cvars/vr_cvars_menu.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "strl_fn.h"
#include "common.h"
#include "console.h"
#include "wad.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "keys.h"
#include "menu.h"
#include "host.h"
#include "vr_engine_draw.hpp"
#include "vr_hue.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_menupaint.hpp"
#include "vr_menuui.hpp"
#include "tunables/vr_tunables_misc_m.hpp"
#include "vr_update.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cbrt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Round.hpp"
#include "vr_api_runtime.h"
#include "vr_api_client.h"

#include "SDL_error.h"
#include "SDL_misc.h"

extern "C" int   M_TextLeft(void);   // menu.c
extern "C" float m_mousex, m_mousey; // menu.c: the menus' mouse, in menu coordinates

namespace
{

constexpr const char* bannerImage  = "gfx/vr/menu_banner"; // png, tga or jpg
constexpr float       plaqueHeight = 144.f;                // gfx/qplaque.lmp's height (menu pixels)
constexpr float plaqueCentre = 14.f;  // the banner's middle from the plaque's left (its column 32 wide: 16 would put
                                      // a 48 wide banner's right edge on the main menu's cursor, at x 54)
constexpr float columnHeight = 216.f; // the banner's height there (true pixels: the plaque's at the shipped row spacing,
                                      // 1.5), the same on every menu (their canvases stretch y by different amounts)
constexpr float columnGap       = 8.f;  // under the buttons, and above the panel's bottom (true pixels)
constexpr float columnMinHeight = 40.f; // the least banner worth drawing there (true pixels)
constexpr float flatGap         = 8.f;  // a flat screen's banner: at least this clear left of the menu's text (menu x)

// An image drawn in the menus: the banner, and Ko-fi's logo (the version box's link).
struct Banner
{
    const char* path{};           // png, tga or jpg
    alignas(16) za::U8 pic[64]{}; // its qpic_t (Draw_LoadImagePic: Draw_PicBytes () bytes)
    int bounds[4]{};              // the image's opaque rectangle (texels): left, top, right, bottom
    int state{0};                 // 0: not loaded yet, 1: loaded, -1: no image
};

Banner banner{bannerImage};
Banner kofiLogo{"gfx/vr/kofi_symbol"}; // Ko-fi's cup, unaltered (Ko-fi's brand assets; the installer's Assets/kofi_symbol.png)

// Where the banner was last drawn (menu x and y; nothing: x1 < x0), for menu_vr pos: on a flat screen's menus
// (bannerPlace), and in the VR menu style's column (columnPlace, when: host_framecount; `beside` the buttons or under them).
struct BannerPlace
{
    float x0{0.f}, x1{-1.f}, y0{0.f}, y1{-1.f};
    int   frame{-10};
    bool  beside{false};
};
BannerPlace bannerPlace;
BannerPlace columnPlace;

[[nodiscard]] qpic_t* imagePic(Banner& b)
{
    if (b.state == 0)
    {
        b.state = -1;
        if (Draw_PicBytes() > sizeof(b.pic))
        {
            Con_Warning("VR: the menus' %s pic needs %d bytes\n", b.path, static_cast<int>(Draw_PicBytes()));
        }
        else if (!Draw_LoadImagePic(reinterpret_cast<qpic_t*>(b.pic), b.path, b.bounds))
        {
            Con_DPrintf("VR: no %s image%s\n", b.path, &b == &banner ? ": Quake's plaque in the menus" : "");
        }
        else if (b.bounds[2] > b.bounds[0] && b.bounds[3] > b.bounds[1])
        {
            b.state = 1;
        }
    }
    return b.state > 0 ? reinterpret_cast<qpic_t*>(b.pic) : nullptr;
}

[[nodiscard]] qpic_t* bannerPic()
{
    return imagePic(banner);
}

// An image's width over its height (its opaque rectangle's).
[[nodiscard]] float imageAspect(const Banner& b)
{
    return static_cast<float>(b.bounds[2] - b.bounds[0]) / static_cast<float>(b.bounds[3] - b.bounds[1]);
}

[[nodiscard]] float bannerAspect()
{
    return imageAspect(banner);
}

// How much more the menu canvas stretches y than x (gl_draw.c, Draw_KeepMenuGlyphSize: pictures keep their size).
[[nodiscard]] float glyphStretch()
{
    const drawtransform_t& t = glcanvas.transform;
    if (glcanvas.type != CANVAS_MENU)
    {
        return 1.f;
    }
    const float k = -t.scale[1] * vid.guiheight / (t.scale[0] * vid.guiwidth);
    return k < 1.001f ? 1.f : k;
}

// An image (its opaque rectangle) from (x, top) (menu pixels) `width` across and `height` true pixels down (as wide as
// they are across), in its own colours (not the menus' red), faded as the menu's canvas colour says.
void drawImage(const Banner& b, qpic_t* pic, float x, float top, float width, float height)
{
    const za::U32  c       = glcanvas.colorstack[glcanvas.colorstacktop];
    const float    rgb[3]  = {static_cast<float>(c & 0xff) / 255.f,
                              static_cast<float>((c >> 8) & 0xff) / 255.f,
                              static_cast<float>((c >> 16) & 0xff) / 255.f};
    const float    alpha   = static_cast<float>((c >> 24) & 0xff) / 255.f;
    const float    w       = static_cast<float>(pic->width);
    const float    h       = static_cast<float>(pic->height);
    const float    k       = glyphStretch();
    const qboolean recolor = Draw_SetMenuRecolor(false);
    // (Draw_SubPic moves a picture's y and shrinks its height by the stretch: give it what lands on top..height.)
    Draw_SubPic(x,
                top - height * (1.f - 1.f / k) * 0.5f,
                width,
                height,
                pic,
                static_cast<float>(b.bounds[0]) / w,
                static_cast<float>(b.bounds[1]) / h,
                static_cast<float>(b.bounds[2] - b.bounds[0]) / w,
                static_cast<float>(b.bounds[3] - b.bounds[1]) / h,
                rgb,
                alpha);
    Draw_SetMenuRecolor(recolor);
}

void drawBanner(qpic_t* pic, float x, float top, float width, float height)
{
    drawImage(banner, pic, x, top, width, height);
}

// Oklab's hue (radians) of an sRGB colour (gamma 2.2, as the gui shader takes it).
[[nodiscard]] float oklabHue(const glm::vec3& srgb)
{
    const glm::vec3 c{za::pow(srgb.x, 2.2f), za::pow(srgb.y, 2.2f), za::pow(srgb.z, 2.2f)};
    const float     l = za::cbrt(0.4122214708f * c.x + 0.5363325363f * c.y + 0.0514459929f * c.z);
    const float     m = za::cbrt(0.2119034982f * c.x + 0.6806995451f * c.y + 0.1073969566f * c.z);
    const float     s = za::cbrt(0.0883024619f * c.x + 0.2817188376f * c.y + 0.6299787005f * c.z);
    const float     a = 1.9779984951f * l - 2.4285922050f * m + 0.4505937099f * s;
    const float     b = 0.0259040371f * l + 0.7827717662f * m - 0.8086757660f * s;
    return za::atan2(b, a);
}

} // namespace

// Where VR_MenuDrawBanner (x, y) draws across, before it keeps clear of the menu's text (M_Main_Draw: the main menu's
// rows moved left, the banner with them, as far as the canvas leaves it room).
extern "C" int VR_MenuBannerExtent(int x, float* left, float* right)
{
    if (VR_MenuHidesPlaque())
    {
        return 0;
    }
    if (!bannerPic())
    {
        *left  = static_cast<float>(x);
        *right = *left + 32.f; // (gfx/qplaque.lmp's width)
        return 1;
    }
    const float width = plaqueHeight * glyphStretch() * bannerAspect();
    *left             = static_cast<float>(x) + plaqueCentre - width * 0.5f;
    *right            = *left + width;
    return 1;
}

// Quake's plaque's place, its top left at (x, y): the banner as tall, centred on plaqueCentre.
extern "C" int VR_MenuDrawBanner(int x, int y)
{
    qpic_t* pic = bannerPic();
    if (!pic)
    {
        return 0;
    }
    const float k      = glyphStretch();
    float       height = plaqueHeight * k;
    float       width  = height * bannerAspect();
    float       left   = static_cast<float>(x) + plaqueCentre - width * 0.5f;
    // Clear left of the menu's text, as the headset's column is (menu::contentLeft): the VR pages' long labels and
    // help, and Ironwail's lists, reach into the plaque's column. As far left as the canvas goes; narrower (and
    // shorter) where even that is too near; left out where too little of it would be left.
    const float text  = m_state == m_vr ? qvr::menu::contentLeft() : static_cast<float>(M_TextLeft());
    const float right = za::fmin(left + width, text - flatGap);
    if (right < left + width)
    {
        left   = za::fmax(right - width, glcanvas.left + 2.f);
        width  = right - left;
        height = width / bannerAspect();
        if (height < columnMinHeight)
        {
            bannerPlace = {};
            return 1; // (no plaque either)
        }
    }
    drawBanner(pic, left, static_cast<float>(y), width, height);
    bannerPlace = {left, left + width, static_cast<float>(y), static_cast<float>(y) + height / k};
    return 1;
}

void qvr::menuui::bannerRect(float& x0, float& x1, float& y0, float& y1)
{
    x0 = bannerPlace.x0;
    x1 = bannerPlace.x1;
    y0 = bannerPlace.y0;
    y1 = bannerPlace.y1;
}

bool qvr::menuui::bannerColumnRect(float& x0, float& x1, float& y0, float& y1)
{
    x0 = columnPlace.x0;
    x1 = columnPlace.x1;
    y0 = columnPlace.y0;
    y1 = columnPlace.y1;
    return columnPlace.beside;
}

bool qvr::menuui::bannerColumnShown()
{
    return columnPlace.x1 >= columnPlace.x0 && host_framecount - columnPlace.frame <= 2;
}

// Host_Init, after Draw_Init: the menus' images loaded now, not at the first menu's draw (VRTRACE_20261016: a 40 ms
// frame at the first menu open, the banner's decode). In the start-up's window, so the next start decodes them ahead
// on a worker (vr_imgprefetch.cpp's list).
extern "C" void VR_MenuBrandPreload()
{
    (void)bannerPic();
    (void)imagePic(kofiLogo);
}

// The VR menu style: the banner at the panel's right edge, vertically centred (menulayout, his words 2026-11-30),
// columnGap from the edge, columnHeight tall (less where the room between the status box and the zoom buttons over the
// version box is shorter, or narrower where the menu reaches nearer: menu::contentRightBelow), kept between them. Where
// that leaves less than columnMinHeight: under the corner's buttons in their column (or, where they are only icons, in
// the panel's margin left of the menus), as before.
extern "C" void VR_MenuDrawBannerColumn()
{
    if (!qvr::menuui::active() || glcanvas.type != CANVAS_MENU)
    {
        return;
    }
    qpic_t* pic = bannerPic();
    if (!pic)
    {
        return;
    }
    const float k = glyphStretch();
    // (Above the bottom left corner's rows: the spectator camera's switch, RenderDoc's button.)
    const float bottom = za::fmin(glcanvas.bottom, qvr::menuui::cornerRowsTop());
    {
        // The right edge: between the status box (top right) and the zoom buttons (bottom right), clear of the menu.
        const float statusBottom = qvr::menuui::statusBottom(1e9f);
        const float spanTop      = za::fmax(glcanvas.top, statusBottom) + columnGap / k;
        const float spanBottom   = za::fmin(glcanvas.bottom, qvr::menuui::zoomButtonsTop()) - columnGap / k;
        const float bx1          = glcanvas.right - columnGap;
        float       height       = za::fmin(columnHeight, (spanBottom - spanTop) * k); // true pixels
        // (centred on the canvas's middle, within the span)
        const float mid   = (glcanvas.top + glcanvas.bottom) * 0.5f;
        float       top   = za::fmin(za::fmax(mid - height * 0.5f / k, spanTop), spanBottom - height / k);
        const float bx0   = qvr::menu::contentRightBelow(top) + flatGap;
        float       width = height * bannerAspect();
        if (width > bx1 - bx0)
        {
            width  = bx1 - bx0;
            height = width / bannerAspect();
            top    = za::fmin(za::fmax(mid - height * 0.5f / k, spanTop), spanBottom - height / k);
        }
        if (height >= columnMinHeight)
        {
            drawBanner(pic, bx1 - width, top, width, height);
            columnPlace = {bx1 - width, bx1, top, top + height / k, host_framecount, true};
            return;
        }
    }
    float x0 = qvr::menuui::toolbarLeft();
    float x1 = qvr::menuui::toolbarRight();
    if (x1 - x0 < columnMinHeight)
    {
        x0 = glcanvas.left + 4.f;
        x1 = qvr::menuui::toolbarLimit(); // (as near the menu as the column may come)
    }
    const float top    = qvr::menuui::toolbarBottom() + columnGap / k;
    float       height = za::fmin(columnHeight, (bottom - top) * k - columnGap); // true pixels
    float       width  = height * bannerAspect();
    if (width > x1 - x0)
    {
        width  = x1 - x0;
        height = width / bannerAspect();
    }
    if (height < columnMinHeight)
    {
        return;
    }
    drawBanner(pic, (x0 + x1 - width) * 0.5f, top, width, height);
    columnPlace = {(x0 + x1 - width) * 0.5f, (x0 + x1 + width) * 0.5f, top, top + height / k, host_framecount, false};
}

namespace
{

constexpr const char* versionTitle   = "Quake VR: UNLEASHED - ";
constexpr const char* versionAuthor  = "by Vittorio Romeo";
constexpr const char* versionDevMark = "-dev";
constexpr const char* linkText       = "Support on Ko-fi";
constexpr const char* linkUrl        = "https://ko-fi.com/vittorioromeovee";
constexpr float versionCorner = 4.f; // the box from the canvas's right and bottom edges (true pixels; the status box's)
constexpr float versionPad = 4.f; // its lines from its edges (true pixels; the status box's: vr_menuui.cpp, StatusMetrics)
constexpr float versionGap = 8.f; // clear of what the menu draws beside it (menu x) and of the status box (true pixels)
constexpr float versionGapAbove = 4.f; // and of what it draws above it (true pixels; a VR page's help box ends 4 above its bottom)
constexpr float  buildInfoSize = 5.f; // the build text's glyphs, the version box's last row (true pixels)
constexpr float  buildInfoStep = 7.f; // its two rows this far apart (true pixels)
constexpr double linkFeedback  = 3.0; // seconds the link says it opened the page
constexpr double linkRepeat    = 1.5; // seconds a second press does nothing (a double click, both triggers)

// The label as last placed, for menu_vr pos and the link's presses.
struct VersionLabel
{
    char  text[64]{};
    float x0{0.f}, x1{-1.f}, y0{0.f}, y1{-1.f};     // the box (menu x and y)
    float lx0{0.f}, lx1{-1.f}, ly0{0.f}, ly1{-1.f}; // what the link takes (menu x and y): its row, to the canvas's corner
    float       lxc{0.f}, lyc{0.f};                 // the link's middle (vr_mock_laser kofi)
    float       contentRight{0.f};                  // what the menu draws right to under it (and versionGapAbove above)
    float       statusBottom{0.f};
    const char* leftOut{"no menu drawn yet"}; // why it was not drawn (nullptr: drawn)
    int         menu{m_none};                 // the menu it was last drawn over
    int         frame{-10};                   // and when (host_framecount)
    bool        hot{false};                   // the link under the laser or the mouse
    double      pressed{-100.0};              // when the link was last pressed (realtime)
    int         opened{0};                    // the times it opened the page (or, in tests, printed it)
};
VersionLabel versionLabel;

// The update notice as last placed (vr_update.cpp says whether there is one): a link of its own.
constexpr const char* noticePrefix = "Update available: ";
constexpr const char* noticeName   = "Quake VR: UNLEASHED v";
constexpr float       noticeGap    = 3.f; // its box above the version box (true pixels)
struct UpdateNotice
{
    char        version[28]{};                        // the version shown (the feed's, cut to fit)
    int         lines{1};                             // its rows: 1, or 2 where the menu reaches under one
    float       x0{0.f}, x1{-1.f}, y0{0.f}, y1{-1.f}; // the box (menu x and y): the link takes all of it
    float       lxc{0.f}, lyc{0.f};                   // its middle (vr_mock_laser update)
    float       contentRight{0.f};                    // what the menu draws right to beside it
    const char* leftOut{"no menu drawn yet"};         // why it was not drawn (nullptr: drawn)
    int         menu{m_none};
    int         frame{-10};
    bool        hot{false};
    double      pressed{-100.0};
    int         opened{0};
};
UpdateNotice updateNotice;

// "v" and the version: MAJOR.MINOR while PATCH is 0 ("v0.9"), else the whole ("v0.9.1", "v1.0.0-beta.1").
void versionShown(char* out, za::SizeT size)
{
    const char* v     = VR_Version();
    int         major = 0, minor = 0, patch = 0, end = 0;
    if (sscanf(v, "%d.%d.%d%n", &major, &minor, &patch, &end) == 3 && patch == 0 && v[end] == '\0')
    {
        q_snprintf(out, size, "v%d.%d", major, minor);
    }
    else
    {
        q_snprintf(out, size, "v%s", v);
    }
}

// The canvas's colour (the menus' fade), its alpha times `alpha`, for what is drawn next.
void pushFaded(float alpha)
{
    const za::U32 c = glcanvas.colorstack[glcanvas.colorstacktop];
    GL_PushCanvasColor(static_cast<float>(c & 0xff) / 255.f,
                       static_cast<float>((c >> 8) & 0xff) / 255.f,
                       static_cast<float>((c >> 16) & 0xff) / 255.f,
                       static_cast<float>((c >> 24) & 0xff) / 255.f * alpha);
}

// `text` from x on the row whose middle is ym (menu y), `size` across, in the menus' tan (turned red with them), or
// white.
float drawSmall(float x, float ym, float size, const char* text, bool white = false)
{
    for (const char* c = text; *c; c++, x += size)
    {
        Draw_CharacterEx(x, ym - size * 0.5f, size, size, white ? *c : *c | 128);
    }
    return x;
}

// What the link says: "Support on Ko-fi", or for a while after a press, where the page opened (the headset's
// player does not see the desktop's browser).
[[nodiscard]] const char* linkShown()
{
    if (realtime - versionLabel.pressed < linkFeedback)
    {
        return qvr::vrActive() ? "Opened on your desktop" : "Opened in your browser";
    }
    return linkText;
}

// Where the box goes (menu x and y), from the menu canvas's transform (as the menus lay out, whether or not it is the
// one set): versionCorner from the canvas's right and bottom edges, its lines versionPad inside it, right-aligned:
// the title, the author, and a little lower the link (Ko-fi's cup and its text).
// menulayout3 (his item 21): every line centred in the box, the title over the version over the author, then apart from
// them and from the build under it a button, its letters vr_menu_kofi_scale times the box's, pulsing with a glow.
struct VersionBox
{
    float x0, x1, y0, y1; // the box
    float right, bottom;  // the canvas's corner
    float size, step, k;
    float textRight;                                // the box's inside right end (the update notice's lines' right end)
    float xc;                                       // the box's middle (menu x): every line centred on it
    float titleY, versionY, authorY, linkY, buildY; // the rows' middles
    float linkSize;                                 // the button's letters (true pixels)
    float linkHalf;                                 // the button's half height (true pixels)
    float linkX0, linkX1;                           // its ends (menu x)
    float iconHeight;                               // Ko-fi's cup (true pixels)
    float titleWidth, versionWidth, authorWidth, buildWidth;
    int   titleChars;   // the title's part of `title` ("Quake VR: UNLEASHED", before " - ")
    char  build[2][48]; // the build's rows (buildInfoRows; the second "" for one row), from buildY down
    bool  dev;
};

// VR_BuildInfo ("1.1.0-dev build 4321 (abc1234+dirty) 2026-10-17 14:05") as the version box shows it: from "build" to
// the commit's ")", then the date (the whole in one row where it is not in that form).
void buildInfoRows(char* first, char* second, za::SizeT size)
{
    const char* info  = VR_BuildInfo();
    const char* from  = ZA_STRSTR(info, "build ");
    const char* close = from ? ZA_STRCHR(from, ')') : nullptr;
    if (!close || close[1] != ' ')
    {
        q_strlcpy(first, info, size);
        second[0] = '\0';
        return;
    }
    q_snprintf(first, size, "%.*s", static_cast<int>(close + 1 - from), from);
    q_strlcpy(second, close + 2, size);
}
[[nodiscard]] VersionBox versionBox(char* title, za::SizeT titleSize)
{
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float left, top, right, bottom;
    Draw_GetTransformBounds(&t, &left, &top, &right, &bottom);
    // The status box's size: nearer the corner buttons' 8 in the headset, small on a flat screen.
    const bool headset = qvr::menuui::active();
    VersionBox b{};
    b.right             = right;
    b.bottom            = bottom;
    b.size              = headset ? 7.f : 5.f;
    b.step              = headset ? 9.f : 7.f;
    b.k                 = za::fmax(1.f, -t.scale[1] * vid.guiheight / (t.scale[0] * vid.guiwidth)); // (as glyphStretch)
    const float linkGap = headset ? 6.f : 4.f; // the button this far from the lines above and below it (true pixels)
    b.linkSize          = za::round(b.size * CLAMP(0.5f, qvr::vr_menu_kofi_scale.value, 3.f));
    b.linkHalf          = b.linkSize * 0.5f + 3.f;
    b.iconHeight        = b.linkSize + 3.f; // (within the button)
    char version[40];
    versionShown(version, sizeof(version));
    b.dev = VR_VersionIsDev() != 0;
    q_snprintf(title, titleSize, "%s%s", versionTitle, version);
    b.titleChars   = static_cast<int>(ZA_STRLEN(versionTitle)) - 3; // (less " - ")
    b.titleWidth   = b.size * static_cast<float>(b.titleChars);
    b.versionWidth = b.size * static_cast<float>(ZA_STRLEN(version) + (b.dev ? ZA_STRLEN(versionDevMark) : 0));
    b.authorWidth  = b.size * static_cast<float>(ZA_STRLEN(versionAuthor));
    // (The button as wide as its longest text, so that a press does not change it.)
    const float iconWidth = b.iconHeight * 1.25f + b.linkSize * 0.5f;
    const float linkWidth = 6.f + iconWidth + b.linkSize * static_cast<float>(ZA_STRLEN("Opened on your desktop")) + 6.f;
    b.x1        = right - versionCorner;
    b.textRight = b.x1 - versionPad;
    // menulayout (his words 2026-11-30): the build (VR_BuildInfo) at its bottom, small and faint, under the button: in
    // two rows from its "build" on (the version is over the button already), the commit's, then the date's.
    buildInfoRows(b.build[0], b.build[1], sizeof(b.build[0]));
    b.buildWidth       = buildInfoSize * static_cast<float>(q_max(ZA_STRLEN(b.build[0]), ZA_STRLEN(b.build[1])));
    const float widest = za::fmax(za::fmax(za::fmax(b.titleWidth, b.versionWidth), za::fmax(b.authorWidth, linkWidth)),
                                  b.buildWidth);
    b.x0               = b.textRight - widest - versionPad;
    b.xc               = (b.x0 + b.x1) * 0.5f;
    b.linkX0           = b.xc - linkWidth * 0.5f;
    b.linkX1           = b.xc + linkWidth * 0.5f;
    b.y1               = bottom - versionCorner / b.k;
    const float buildRows = b.build[1][0] ? 2.f * buildInfoSize + buildInfoStep - buildInfoSize : buildInfoSize;
    const float height    = versionPad + 3.f * b.step - (b.step - b.size) + linkGap + 2.f * b.linkHalf + linkGap +
                            buildRows + versionPad; // true pixels
    b.y0                  = b.y1 - height / b.k;
    b.titleY              = b.y0 + (versionPad + b.size * 0.5f) / b.k;
    b.versionY            = b.titleY + b.step / b.k;
    b.authorY             = b.versionY + b.step / b.k;
    b.linkY               = b.authorY + (b.size * 0.5f + linkGap + b.linkHalf) / b.k;
    b.buildY              = b.y1 - (versionPad + buildRows - buildInfoSize * 0.5f) / b.k;
    return b;
}

// The update notice's box: versionPad inside it, noticeGap above the version box, right-aligned with it and as wide as
// its text needs (as wide as its feedback's at least, so that a press does not change it), no narrower than the version
// box. One row ("Update available: Quake VR: UNLEASHED X.Y.Z"), or where the menu reaches under that, two ("Update
// available:" over the release's name), as narrow as the version box.
struct NoticeBox
{
    int   lines;
    float x0, x1, y0, y1, yc;
    float textRight;
    float rowY[2]; // the rows' middles
    float half;    // the highlight's half height (true pixels)
};
[[nodiscard]] NoticeBox noticeBox(const VersionBox& b, const char* version, int lines)
{
    const za::SizeT name   = ZA_STRLEN(noticeName) + ZA_STRLEN(version);
    const za::SizeT prefix = ZA_STRLEN(noticePrefix);
    const za::SizeT chars  = lines == 1 ? prefix + name : (prefix - 1 > name ? prefix - 1 : name);
    const float width = b.size *
                        za::fmax(static_cast<float>(chars), static_cast<float>(ZA_STRLEN("Opened on your desktop")));
    NoticeBox   n{};
    n.lines          = lines;
    n.x1             = b.x1;
    n.textRight      = b.textRight;
    n.x0             = za::fmin(b.x0, n.textRight - width - versionPad);
    n.y1             = b.y0 - noticeGap / b.k;
    const float rows = lines == 1 ? b.size : b.step + b.size;
    n.y0             = n.y1 - (versionPad + rows + versionPad) / b.k;
    n.yc             = (n.y0 + n.y1) * 0.5f;
    n.rowY[0]        = n.y0 + (versionPad + b.size * 0.5f) / b.k;
    n.rowY[1]        = n.rowY[0] + b.step / b.k;
    n.half           = b.linkHalf + (lines == 1 ? 0.f : b.step * 0.5f);
    return n;
}

// The notice's version, cut to fit its buffer (false: no notice).
[[nodiscard]] bool noticeVersion(char* out, za::SizeT size)
{
    const qvr::update::Notice* n = qvr::update::notice();
    if (!n)
    {
        return false;
    }
    q_strlcpy(out, n->version.cStr(), size);
    return true;
}

// Whether the label is over this menu now (drawn this frame or the last).
[[nodiscard]] bool labelShown()
{
    const VersionLabel& v = versionLabel;
    return !v.leftOut && v.menu == m_state && key_dest == key_menu && host_framecount - v.frame <= 2;
}

// Whether the update notice is over this menu now (drawn this frame or the last).
[[nodiscard]] bool noticeShown()
{
    const UpdateNotice& n = updateNotice;
    return !n.leftOut && n.menu == m_state && key_dest == key_menu && host_framecount - n.frame <= 2;
}

[[nodiscard]] bool noticeAt(float x, float y)
{
    const UpdateNotice& n = updateNotice;
    return noticeShown() && x >= n.x0 && x <= n.x1 && y >= n.y0 && y <= n.y1;
}

// The page in the desktop's browser (SDL_OpenURL), or only its address printed: vr_menu_link_dryrun, and the kit's test
// runs (QVR_TEST_HIDDEN), never open a browser.
void openLink(const char* url, int& opened)
{
    opened++;
    const bool dry = qvr::vr_menu_link_dryrun.value || getenv("QVR_TEST_HIDDEN");
    Con_Printf("menu link: opening %s (%d)%s\n", url, opened, dry ? " (dry run: no browser)" : "");
    if (!dry && SDL_OpenURL(url) != 0)
    {
        Con_Printf("menu link: the browser could not be opened (%s)\n", SDL_GetError());
    }
}

} // namespace

bool qvr::menuui::versionLabelClearance(float& x, float& y)
{
    if (!vr_menu_version.value)
    {
        return false;
    }
    char             title[64];
    const VersionBox b = versionBox(title, sizeof(title));
    x                  = b.x0 - versionGap;
    y                  = b.y0 - versionGapAbove / b.k;
    if (char version[sizeof(UpdateNotice::version)]; noticeVersion(version, sizeof(version)))
    {
        // The update notice above it: the menus keep clear of both (of its narrower two rows: where a page then ends
        // above them, its one row fits too).
        const NoticeBox n = noticeBox(b, version, 2);
        x                 = za::fmin(x, n.x0 - versionGap);
        y                 = n.y0 - versionGapAbove / b.k;
    }
    if (qvr::menuui::active())
    {
        // (menulayout: and the corner's zoom buttons over them)
        float right, bottom;
        zoomCorner(right, bottom);
        x = za::fmin(x, right - zoomButtonsWidth - versionGap);
        y = za::fmin(y, bottom - (zoomButtonsHeight + versionGapAbove) / b.k);
    }
    return true;
}

void qvr::menuui::zoomCorner(float& right, float& bottom)
{
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float left, top;
    Draw_GetTransformBounds(&t, &left, &top, &right, &bottom);
    const float k = za::fmax(1.f, -t.scale[1] * vid.guiheight / (t.scale[0] * vid.guiwidth)); // (as versionBox)
    right -= versionCorner;
    if (vr_menu_version.value)
    {
        char             title[64];
        const VersionBox b = versionBox(title, sizeof(title));
        bottom             = b.y0;
        if (char version[sizeof(UpdateNotice::version)]; noticeVersion(version, sizeof(version)))
        {
            bottom = noticeBox(b, version, 2).y0; // (over the update notice: as the clearance takes it)
        }
    }
    bottom -= versionCorner / k;
}

bool qvr::menuui::versionBoxRect(float& x0, float& y0, float& x1, float& y1)
{
    const VersionLabel& v = versionLabel;
    x0                    = v.x0;
    y0                    = v.y0;
    x1                    = v.x1;
    y1                    = v.y1;
    return labelShown();
}

bool qvr::menuui::versionLinkAt(float x, float y)
{
    const VersionLabel& v = versionLabel;
    return (labelShown() && x >= v.lx0 && x <= v.lx1 && y >= v.ly0 && y <= v.ly1) || noticeAt(x, y);
}

bool qvr::menuui::updateLinkSpot(float& x, float& y)
{
    x = updateNotice.lxc;
    y = updateNotice.lyc;
    return noticeShown();
}

bool qvr::menuui::versionLinkSpot(float& x, float& y)
{
    x = versionLabel.lxc;
    y = versionLabel.lyc;
    return labelShown();
}

bool qvr::menuui::versionLinkPress()
{
    if (!versionLinkAt(m_mousex, m_mousey) || !pointerOn(false))
    {
        return false;
    }
    // The update notice's link, or Ko-fi's.
    const qvr::update::Notice* notice  = qvr::update::notice();
    const bool                 update  = notice && noticeAt(m_mousex, m_mousey);
    double&                    pressed = update ? updateNotice.pressed : versionLabel.pressed;
    if (realtime - pressed < linkRepeat)
    {
        return true; // (taken: the page is opening already)
    }
    pressed = realtime;
    qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
    if (update)
    {
        openLink(notice->page.cStr(), updateNotice.opened);
    }
    else
    {
        openLink(linkUrl, versionLabel.opened);
    }
    return true;
}

namespace
{

// The update notice above the version box `b` (drawn), when vr_update.cpp has one and the menu leaves room for it.
void drawUpdateNotice(const VersionBox& b)
{
    UpdateNotice& n = updateNotice;
    if (!noticeVersion(n.version, sizeof(n.version)))
    {
        n.leftOut = "no newer version known";
        return;
    }
    const float k = b.k, size = b.size;
    // One row, or where the menu reaches under that, two.
    NoticeBox nb   = noticeBox(b, n.version, 1);
    n.contentRight = qvr::menu::contentRightBelow(nb.y0 - versionGapAbove / k);
    if (nb.x0 < n.contentRight + versionGap)
    {
        nb             = noticeBox(b, n.version, 2);
        n.contentRight = qvr::menu::contentRightBelow(nb.y0 - versionGapAbove / k);
    }
    n.lines = nb.lines;
    n.x0    = nb.x0;
    n.x1    = nb.x1;
    n.y0    = nb.y0;
    n.y1    = nb.y1;
    if (n.x0 < n.contentRight + versionGap)
    {
        n.leftOut = "the menu reaches under it";
        return;
    }
    if (n.y0 < versionLabel.statusBottom + versionGap / k)
    {
        n.leftOut = "the status box reaches down to it";
        return;
    }
    n.leftOut = nullptr;
    n.menu    = m_state;
    n.frame   = host_framecount;
    n.lxc     = (nb.x0 + nb.x1) * 0.5f;
    n.lyc     = nb.yc;
    n.hot     = noticeAt(m_mousex, m_mousey) && qvr::menuui::pointerOn(true);

    // A box like the version box's; lit as the Ko-fi link under the laser or the mouse (all of it: it is one link).
    const qvr::menupaint::Painter p;
    namespace colors = qvr::menupaint::colors;
    const float half = (nb.y1 - nb.y0) * k * 0.5f;
    p.rounded(nb.x0, nb.x1, nb.yc, half, 3.f, colors::boxBorder);
    p.rounded(nb.x0 + 1.f, nb.x1 - 1.f, nb.yc, half - 1.f, 2.f, colors::boxFill);
    if (n.hot)
    {
        p.rounded(nb.x0 + 2.f, nb.x1 - 2.f, nb.yc, nb.half, 2.f, colors::highlightEdge);
        p.rounded(nb.x0 + 3.f, nb.x1 - 3.f, nb.yc, nb.half - 1.f, 1.5f, colors::buttonHover);
    }
    // "Update available:" white, the release's name in the menus' tan (white too while lit); for a while after a
    // press, where the page opened.
    if (realtime - n.pressed < linkFeedback)
    {
        const char* text = qvr::vrActive() ? "Opened on your desktop" : "Opened in your browser";
        drawSmall(nb.textRight - size * static_cast<float>(ZA_STRLEN(text)), nb.yc, size, text, true);
        return;
    }
    char name[64];
    q_snprintf(name, sizeof(name), "%s%s", noticeName, n.version);
    const float nameX = nb.textRight - size * static_cast<float>(ZA_STRLEN(name));
    if (nb.lines == 1)
    {
        drawSmall(nameX - size * static_cast<float>(ZA_STRLEN(noticePrefix)), nb.yc, size, noticePrefix, true);
        drawSmall(nameX, nb.yc, size, name, n.hot);
        return;
    }
    char prefix[24];
    q_strlcpy(prefix, noticePrefix, sizeof(prefix));
    prefix[ZA_STRLEN(prefix) - 1] = '\0'; // (its trailing space)
    drawSmall(nb.textRight - size * static_cast<float>(ZA_STRLEN(prefix)), nb.rowY[0], size, prefix, true);
    drawSmall(nameX, nb.rowY[1], size, name, n.hot);
}

} // namespace

extern "C" void VR_MenuDrawVersion()
{
    VersionLabel& v      = versionLabel;
    v.x1                 = v.x0 - 1.f;
    v.hot                = false;
    updateNotice.hot     = false;
    updateNotice.leftOut = "the version box is not drawn";
    if (!qvr::vr_menu_version.value)
    {
        v.leftOut = "vr_menu_version 0";
        return;
    }
    if (glcanvas.type != CANVAS_MENU)
    {
        v.leftOut = "not the menu canvas";
        return;
    }
    const VersionBox b    = versionBox(v.text, sizeof(v.text));
    const float      size = b.size, k = b.k;
    v.x0           = b.x0;
    v.x1           = b.x1;
    v.y0           = b.y0;
    v.y1           = b.y1;
    v.contentRight = qvr::menu::contentRightBelow(v.y0 - versionGapAbove / k);
    v.statusBottom = qvr::menuui::statusBottom(v.x1);
    if (v.x0 < v.contentRight + versionGap)
    {
        v.leftOut = "the menu reaches under it";
        return;
    }
    if (v.y0 < v.statusBottom + versionGap / k)
    {
        v.leftOut = "the status box reaches down to it";
        return;
    }
    v.leftOut = nullptr;
    v.menu    = m_state;
    v.frame   = host_framecount;
    // The link takes its button, and a little round it.
    v.lx0 = b.linkX0 - 2.f;
    v.lx1 = b.linkX1 + 2.f;
    v.ly0 = b.linkY - (b.linkHalf + 2.f) / k;
    v.ly1 = b.linkY + (b.linkHalf + 2.f) / k;
    v.lxc = b.xc;
    v.lyc = b.linkY;
    v.hot = qvr::menuui::versionLinkAt(m_mousex, m_mousey) && qvr::menuui::pointerOn(true);

    // A box like the status box (vr_menuui.cpp, VR_MenuDrawStatus).
    const qvr::menupaint::Painter p;
    namespace colors = qvr::menupaint::colors;
    const float half = (b.y1 - b.y0) * k * 0.5f;
    const float yc   = (b.y0 + b.y1) * 0.5f;
    p.rounded(b.x0, b.x1, yc, half, 3.f, colors::boxBorder);
    p.rounded(b.x0 + 1.f, b.x1 - 1.f, yc, half - 1.f, 2.f, colors::boxFill);

    // The title over the version (a dev build's "-dev" fainter) over the author, centred.
    pushFaded(0.85f);
    drawSmall(b.xc - b.titleWidth * 0.5f, b.titleY, size, va("%.*s", b.titleChars, v.text));
    const char* version = v.text + ZA_STRLEN(versionTitle);
    const float devX    = drawSmall(b.xc - b.versionWidth * 0.5f, b.versionY, size, version);
    GL_PopCanvasColor();
    if (b.dev)
    {
        pushFaded(0.45f); // (subtle: a build not made for a release)
        drawSmall(devX, b.versionY, size, versionDevMark);
        GL_PopCanvasColor();
    }
    pushFaded(0.6f);
    drawSmall(b.xc - b.authorWidth * 0.5f, b.authorY, size, versionAuthor);
    GL_PopCanvasColor();

    // The button: a soft glow round it pulsing (vr_menu_kofi_glow, vr_menu_kofi_pulse), to draw the eye; its frame lit as
    // the corner's buttons under the laser or the mouse, its text white (where the page opened, a while once pressed).
    const float glow = CLAMP(0.f, qvr::vr_menu_kofi_glow.value, 1.f);
    if (glow > 0.f)
    {
        const double period = CLAMP(0.1, static_cast<double>(qvr::vr_menu_kofi_pulse.value), 30.0);
        const float  wave   = 0.5f - 0.5f * za::cos(static_cast<float>(realtime / period * 6.283185307179586));
        const float  a      = glow * (0.35f + 0.65f * wave);
        for (int ring = 3; ring >= 1; ring--)
        {
            const float grow = 1.5f * static_cast<float>(ring) * (0.6f + 0.4f * wave);
            p.rounded(b.linkX0 - grow,
                      b.linkX1 + grow,
                      b.linkY,
                      b.linkHalf + grow,
                      3.f + grow,
                      glm::vec4{1.f, 0.62f, 0.25f, a * 0.2f});
        }
    }
    p.rounded(b.linkX0, b.linkX1, b.linkY, b.linkHalf, 3.f, v.hot ? colors::highlightEdge : colors::fill);
    p.rounded(b.linkX0 + 1.f, b.linkX1 - 1.f, b.linkY, b.linkHalf - 1.f, 2.f, v.hot ? colors::buttonHover : colors::boxFill);
    const char* text      = linkShown();
    float       iconWidth = 0.f;
    qpic_t*     pic       = imagePic(kofiLogo);
    if (pic)
    {
        iconWidth = b.iconHeight * imageAspect(kofiLogo) + b.linkSize * 0.5f;
    }
    const float textX = b.xc - (iconWidth + b.linkSize * static_cast<float>(ZA_STRLEN(text))) * 0.5f + iconWidth;
    drawSmall(textX, b.linkY, b.linkSize, text, true);
    if (pic)
    {
        const float height = b.iconHeight;
        const float width  = height * imageAspect(kofiLogo);
        drawImage(kofiLogo, pic, textX - b.linkSize * 0.5f - width, b.linkY - height * 0.5f / k, width, height);
    }

    // The build (VR_BuildInfo: "1.1.0 build 4321 (abc1234) 2026-10-17 14:05") at its bottom, small and faint, for a bug
    // report or a screenshot to name it.
    pushFaded(0.55f);
    for (int row = 0; row < 2 && b.build[row][0]; row++)
    {
        const float w = buildInfoSize * static_cast<float>(ZA_STRLEN(b.build[row]));
        drawSmall(b.xc - w * 0.5f, b.buildY + static_cast<float>(row) * buildInfoStep / k, buildInfoSize, b.build[row]);
    }
    GL_PopCanvasColor();

    drawUpdateNotice(b);
}

void qvr::menuui::printVersionLabel()
{
    const VersionLabel& v = versionLabel;
    if (v.leftOut)
    {
        Con_Printf("menu_vr pos: version label \"%s%s\" not drawn (%s; x %.0f..%.0f, y %.1f..%.1f, menu to x %.0f, status to y %.1f)\n",
                   v.text,
                   VR_VersionIsDev() ? versionDevMark : "",
                   v.leftOut,
                   v.x0,
                   v.x1,
                   v.y0,
                   v.y1,
                   v.contentRight,
                   v.statusBottom);
        return;
    }
    Con_Printf("menu_vr pos: version label \"%s%s\" x %.0f..%.0f, y %.1f..%.1f (menu to x %.0f, status to y %.1f; build %s)\n",
               v.text,
               VR_VersionIsDev() ? versionDevMark : "",
               v.x0,
               v.x1,
               v.y0,
               v.y1,
               v.contentRight,
               v.statusBottom,
               VR_BuildVersion());
    Con_Printf("menu_vr pos: version link \"%s\" at %.1f %.1f, takes x %.0f..%.0f, y %.1f..%.1f%s, opened %d\n",
               linkShown(),
               v.lxc,
               v.lyc,
               v.lx0,
               v.lx1,
               v.ly0,
               v.ly1,
               v.hot ? " (lit)" : "",
               v.opened);
    const UpdateNotice& n = updateNotice;
    if (n.leftOut)
    {
        Con_Printf("menu_vr pos: update notice not drawn (%s), opened %d\n", n.leftOut, n.opened);
        return;
    }
    Con_Printf("menu_vr pos: update notice \"%s%s%s\" in %d row(s) at %.1f %.1f, x %.0f..%.0f, y %.1f..%.1f (menu to x %.0f)%s, opened %d\n",
               noticePrefix,
               noticeName,
               n.version,
               n.lines,
               n.lxc,
               n.lyc,
               n.x0,
               n.x1,
               n.y0,
               n.y1,
               n.contentRight,
               n.hot ? " (lit)" : "",
               n.opened);
}

extern "C" void VR_MenuRecolor(float* params)
{
    const float strength = za::clamp(qvr::vr_menu_recolor_strength.value, 0.f, 1.f);
    if (strength <= 0.f)
    {
        params[0] = params[1] = params[2] = params[3] = 0.f;
        return;
    }
    params[0] = strength;
    params[1] = oklabHue(qvr::hsv(qvr::hue::of(qvr::vr_menu_recolor_hue), 1.f, 1.f));
    params[2] = za::clamp(qvr::vr_menu_recolor_saturation.value, 0.5f, 3.f);
    params[3] = 0.f;
}
