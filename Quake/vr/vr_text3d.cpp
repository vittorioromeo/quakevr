// vr_text3d.cpp -- see vr_text3d.hpp. Layout from the old engine's R_DrawWorldText.

#include "vr_setup_hosted.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_text3d.hpp"
#include "vr_shootlights.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "client_seat.h"
#include "vr_ctrlicons.hpp"
#include "vr_fontstyle.hpp"
#include "vr_testkit.hpp"
#include "vr_tracy.h"
#include "vr_color.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "vr_shadows.hpp"
#include "vr_decals.hpp"
#include "vr_grass.hpp"
#include "vr_amb_moss.hpp"
#include "cvars/vr_cvars_ammo.hpp"
#include "cvars/vr_cvars_gadget.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "vr_adtank.hpp"
#include "vr_cellcord.hpp"
#include "vr_chainsaw.hpp"
#include "vr_magholster.hpp"
#include "vr_flail.hpp"
#include "vr_dynamite_fx.hpp"
#include "vr_hue.hpp"
#include "vr_carvedtext.hpp"
#include "vr_worldtext.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter_pose.hpp"
#include "vr_gadget.hpp"
#include "vr_gearlights.hpp"
#include "vr_profile.hpp"
#include "vr_rope.hpp"
#include "vr_climbrope.hpp"
#include "vr_ladders.hpp"
#include "vr_permanent.hpp"
#include "vr_portals.hpp"
#include "vr_stereo.hpp"
#include "vr_screenstyle.hpp"
#include "vr_oneusescreen.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_api_core.h"
#include "vr_api_render.h"
#include "tunables/vr_tunables_flat.hpp"


namespace qvr::text3d
{
namespace
{

struct Queued
{
    za::String                text;
    glm::vec3                 pos{};
    glm::vec3                 angles{};
    Align                     align{};
    float                     scale{};
    bool                      screen{};
    bool                      tinted{false}; // a screen's text in `tint`, not the screen's colour (queue's `tint`)
    glm::vec3                 tint{1.f};
    const screenstyle::Style* style{nullptr}; // a screen's look (queue's `style`; null: the default)
    Glyphs                    glyphs;         // a screen's text resized and moved on its glass (queue's `glyphs`)
    bool                      overlay{false}; // over the eye's image, not depth tested (queueOverlay)
    za::Vector<OverlayBar>    bars;           // queueOverlay's
    float                     backing{0.55f};
    bool                      shape{false}; // an overlay's filled four-cornered shape, no text (queueOverlayShape)
    glm::vec3                 corners[4]{}; // its corners, in order round it
    glm::vec4                 shapeColor{1.f};
    int seat{0}; // split13: the seat whose code queued it (its view's pass): drawn in that seat's pass alone
};

// This frame's texts: the first queuedCount of `queued`, whose elements (and their strings' buffers) are kept for the
// next frame's.
za::Vector<Queued> queued;
za::SizeT          queuedCount = 0;

// split13: the ammo screens each seat's last pass laid out (passScreens)
struct PassScreens
{
    int       count = 0;
    glm::vec3 pos[maxPassScreens]{};
    za::U32   hash[maxPassScreens]{};
};
PassScreens passShown[MAX_SPLITSEATS]; // seat-shared: by seat (vr_seat_render_test's record)

[[nodiscard]] za::Span<const Queued> queuedTexts()
{
    return {queued.data(), queuedCount};
}

[[nodiscard]] Queued& nextQueued()
{
    if (queuedCount == queued.size())
    {
        queued.emplaceBack();
    }
    Queued& q = queued[queuedCount++];
    q.seat    = CL_SeatIndex();
    return q;
}
za::Vector<gfx::Vertex> vertices;     // glyphs
za::Vector<gfx::Vertex> screenGlyphs; // the ammo screens' whitened glyphs without the CRT look (in the brightened font)
za::Vector<gfx::Vertex> screenPanels; // an ammo screen's bezel and face: on a gun or a pouch (the flatscreen model FOV)
za::Vector<gfx::Vertex> panels;       // screens behind them
za::Vector<gfx::Vertex> floating;     // floating texts (blended: they fade)
za::Vector<gfx::Vertex> backings;     // the wrist log's backing (blended; drawOverlay, over the eye's image)
za::Vector<gfx::Vertex> logText;      // and its text
za::Vector<gfx::Vertex> wristLogText; // the wrist log's text (the gadget's font: fontstyle::Surface::Gadget)
// ctrlicons: the overlay texts' control icons (each its glyph's texture: drawOverlay, after their text)
struct OverlayIcon
{
    gfx::Texture texture{0};
    gfx::Vertex  v[6]{};
};
za::Vector<OverlayIcon> overlayIcons; // seat-shared: the pass's own, cleared each frame (as logText)
za::Vector<OverlayIcon> boardIcons;   // seat-shared: the boards' icons over their faces (faceIcons), likewise
constexpr float         iconSize = 1.4f;
constexpr float tallIconSize = 1.9f; // keycaps: a mouse button's (as tall as a keycap) // an icon's side, in characters (its room: ctrlicons::iconColumns)
ctrlicons::Shown shownIcons; // seat-shared: scratch: a text laid out just before it is drawn; a text as drawn with its
                             // icons (layoutOverlay, the boards' and tips' images)
za::String plainText; // seat-shared: scratch: a text laid out just before it is drawn; a text without its icons (the plain world texts)
za::Vector<gfx::Vertex> screenInkGlyphs; // the ammo screens' glyphs in the screen's ink (not whitened; the ammo screens' font)
za::Vector<gfx::Vertex> glows;           // the screens' soft glows (added)
za::Vector<gfx::Vertex> screenGlows; // those on him: an ammo screen's, the wrist gadget's (the flatscreen model FOV)
// The ammo screens as small CRTs (vr_weapon_screen_crt): each screen text's image (its face and
// text, in the order they were queued), drawn at the end of the 2D pass (renderScreens) and shown
// in the eyes the next frame through Shade::Screen, like the wrist gadget's.
constexpr int screenScale = 8;      // texels a pixel of the virtual screen (a font pixel)
constexpr int maxScreenImages = 64; // the hands', the holsters' and the nearest guns lying round (vr_weapon_screen_idle,
                                    // vr_weapon_world_attach_max: up to 48; made only once wanted)
struct ScreenImage
{
    gfx::RenderTarget target;
    int               width{0}, height{0}; // its virtual screen (font pixels), 0 before it is drawn
    int               frame{-1};           // the host frame it was last wanted in
    za::String        drawn; // what is drawn in it: the text, its alignment and the palette (redrawn when they change)
    int               drawnAlign{-1};
    glm::vec3         drawnFace{-1.f}, drawnText{-1.f};
    int               drawnFont{-1}; // and the font's style (fontstyle::generation(Ammo))
    glm::vec3 drawnGlyphs{-1.f};     // and its text's size and shift on the glass (queue's `glyphs`: size, right, up)
    glm::vec3 drawnRest{-1.f};  // and its lines after the first (queue's `glyphs`: restSize, restBright), its fillSize
    bool      trueColor{false}; // drawn in its own colours (its text whitened: vr_ammo_screen_text_white)
};
za::Array<ScreenImage, maxScreenImages> screenImages;
// The images are found by what they show, not by the screens' order: the world's guns are queued nearest first, so a
// step (a gun nearer than another, one coming into range) reordered them, and each screen whose slot had shown another
// text was drawn again, its target made again when the size differed (the author's firing range session: ~1700 targets
// made in 10 minutes). Now a screen whose text is in an image uses it (screens with the same text share one), and a new
// text takes the image unused the longest, one of its size first (drawn again, not made again).
struct ScreenSlots
{
    za::Array<int, maxScreenImages> byOrder{}; // renderScreens' last frame: its n-th screen's image (-1: none)
    int                             draws{0};  // images drawn so far (vr_memstats)
    int                             shared{0}; // screens shown through another's image so far
};
ScreenSlots screenSlots;

// An ammo screen's quad this frame, with its own glitch.
struct ScreenQuad
{
    za::Array<gfx::Vertex, 6> vertices;
    glm::vec4                 params;
    glm::vec3                 size;
    gfx::Texture              texture;
    bool                      board{false}; // a map's board: stands in the world
    bool      trueColor{false};       // its text whitened (vr_ammo_screen_text_white): the image in its own colours
    glm::vec4 frame{0.f}, glass{0.f}; // its rounded glass (vr_screenstyle.hpp; State::frame, State::glass)
    float     taper{1.f};             // and its trapezoid (State::taper)
    float     lodBias{0.f};           // and its text's sharpness (State::lodBias)
};
za::Vector<ScreenQuad> screenQuads;
int                    screenCount = 0; // screen texts laid out this frame

// spacewarp3: the ammo screens' own motion (gfx::State::prevFromNow; temporal AA's and SpaceWarp's motion vectors), as
// the wrist gadget's screen has it (vr_gadget.cpp ScreenMotion). Drawn with depth but no motion of their own, the
// screens took the camera's, as if fixed in the world: SpaceWarp's made-up frames left them behind their moving guns
// (his words, 2026-11-29: "ammo screens have the same weird warping issue"). A screen's place in the frame's (its
// index: the queue's order, the same in every pass of a frame) keys its world transform a host frame ago.
struct ScreenMotion
{
    int         frame{-1}; // the host frame `now` is of
    glm::mat4   now{1.f};  // world from the screen (its anchor's axes, unit scale)
    glm::mat4   prevFromNow{1.f};
    const void* style{nullptr}; // (another screen at this index since: no motion taken from it)
};
// text3d's own screens take the first 32; the One-Use screens (vr_oneusescreen.cpp) the rest (otherScreenMotion).
constexpr za::SizeT ownScreenMotions = 32;
constexpr za::SizeT maxScreenMotions = ownScreenMotions + 16;
za::Array<ScreenMotion, maxScreenMotions> screenMotions{}; // seat-shared: indexed by the frame's screen index (all seats')
// A screen beyond this from its place a host frame ago (units, degrees) is another (the queue's order changed): none.
constexpr float screenMotionMaxMove    = 48.f;
constexpr float screenMotionMaxTurnCos = 0.5f; // (60 degrees)

// This pass's screens' parts in the batches (layout), each with its motion: drawn a screen at a time (drawByScreen).
struct ScreenParts
{
    za::SizeT                      panels[2]{0, 0};
    za::SizeT                      glyphs[2]{0, 0};
    const za::Vector<gfx::Vertex>* glyphBatch{nullptr};
    za::SizeT                      quads[2]{0, 0};
    const glm::mat4*               prevFromNow{nullptr};
};
za::Vector<ScreenParts> screenParts; // seat-shared: the pass's own (laid out anew in each seat's pass, as the batches)

// Screen `index`'s motion this host frame (world from it now: `now`).
[[nodiscard]] const glm::mat4* screenMotion(int index, const glm::mat4& now, const void* style, za::SizeT limit = ownScreenMotions)
{
    if (index < 0 || index >= static_cast<int>(limit))
    {
        return nullptr;
    }
    ScreenMotion& m = screenMotions[static_cast<za::SizeT>(index)];
    if (m.frame != host_framecount)
    {
        const bool      same = m.frame == host_framecount - 1 && m.style == style &&
                               glm::length(glm::vec3(now[3]) - glm::vec3(m.now[3])) < screenMotionMaxMove &&
                               glm::dot(glm::vec3(now[2]), glm::vec3(m.now[2])) > screenMotionMaxTurnCos;
        const glm::mat4 prev = same ? m.now : now;
        m.now                = now;
        m.style              = style;
        m.frame              = host_framecount;
        m.prevFromNow        = prev * glm::inverse(now);
    }
    return &m.prevFromNow;
}

// A screens' batch drawn a screen at a time, each with its own motion; what lies between them (no screen's: a map's
// boards) as before. `range(parts)`: the screen's [begin, end) in this batch, or nullptr.
template <typename Range>
void drawByScreen(za::Span<const gfx::Vertex> batch,
                  const glm::mat4&            viewProjection,
                  gfx::State                  state,
                  gfx::Texture                texture,
                  Range                       range)
{
    // drawcalls (vr_draw_merge 1): where no own motion is written, the parts differ in nothing drawn: one draw, the
    // same triangles in the same order (State::once's marks are per draw: those keep their parts)
    if ((VR_DrawMerge() & 1) && !state.once && !gfx::ownMotionWritten(state))
    {
        state.prevFromNow = nullptr;
        gfx::draw(batch, viewProjection, state, texture);
        return;
    }
    za::SizeT  at   = 0;
    const auto part = [&](za::SizeT end, const glm::mat4* motion)
    {
        if (end > at)
        {
            state.prevFromNow = motion;
            gfx::draw(za::Span<const gfx::Vertex>(batch.data() + at, end - at), viewProjection, state, texture);
            at = end;
        }
    };
    for (const ScreenParts& p : screenParts)
    {
        if (const za::SizeT* r = range(p))
        {
            part(r[0], nullptr);
            part(r[1], p.prevFromNow);
        }
    }
    part(batch.size(), nullptr);
}

// The ammo screens' CRT strength (vr_weapon_screen_crt).
[[nodiscard]] float screenCrt()
{
    return CLAMP(0.f, vr_weapon_screen_crt.value, 2.f);
}

// A screen text's shape: its lines' longest, and how many there are; the room round them, in font
// pixels (whole ones, so that its image's pixels fall on the font's).
struct ScreenShape
{
    int               columns{0}, rows{0}, pad{0};
    [[nodiscard]] int width() const
    {
        return columns * 8 + pad * 2;
    }
    [[nodiscard]] int height() const
    {
        return rows * 8 + pad * 2;
    }
};

[[nodiscard]] int screenPad()
{
    return static_cast<int>(za::lround(8.f * 0.35f * za::max(0.f, vr_weapon_screen_padding.value)));
}

// A screen's image (its virtual screen, in font pixels) and how much finer than the font it is: sized by its text, or
// a styled screen with an opening of its own (vr_screenstyle.hpp: a housing's) the opening's size and shape, its text
// centred in it, k times finer when the text needs more room than the opening has. `opening`: the glass's half size in
// font pixels (0: none), and its taper (vr_screenstyle.hpp: a trapezoid's top over its bottom, 1 the rectangle; the
// text's block, centred, must fit the width at its top line).
struct ImageFit
{
    int   width{0}, height{0};
    float k{1.f};
};

// `text`: the text block's width and height in font pixels (textBlock).
[[nodiscard]] ImageFit imageFit(const glm::vec2& text, int pad, const glm::vec3& opening)
{
    const int w = static_cast<int>(ZA_MATH_CEILF(text.x)) + pad * 2;
    const int h = static_cast<int>(ZA_MATH_CEILF(text.y)) + pad * 2;
    if (opening.x <= 0.f || opening.y <= 0.f)
    {
        return {w, h, 1.f};
    }
    // The width at the block's top, (H + h) / 2 up a glass H = 2 opening.y k tall, is 2 opening.x k (1 - (1 - t) (H + h)
    // / 2H): at least w when k >= (w + opening.x (1 - t) h / 2 opening.y) / (opening.x (1 + t)) (t 1: w / 2 opening.x).
    const float t  = CLAMP(0.1f, opening.z, 1.f);
    const float fw = static_cast<float>(w), fh = static_cast<float>(h);
    const float kw = (fw + opening.x * (1.f - t) * fh / (2.f * opening.y)) / (opening.x * (1.f + t));
    const float k  = za::max(1.f, za::max(kw, fh / (2.f * opening.y)));
    return {static_cast<int>(za::lround(2.f * opening.x * k)), static_cast<int>(za::lround(2.f * opening.y * k)), k};
}

// A screen's fill (queue's `glyphs`: fillCols, fill, fillMargin): how many times the font's size its text block is drawn
// so that the widest text it can show fills its glass (`opening`: a housing's, styledOpening; its width less the margins
// and the room the shift takes, the trapezoid's narrower top as imageFit), times `fill`. 1: no fill, or no opening.
[[nodiscard]] float fillSize(const Glyphs& g, const glm::vec3& opening)
{
    if (g.fillCols.x <= 0.f || opening.x <= 0.f || opening.y <= 0.f)
    {
        return 1.f;
    }
    const float ox   = opening.x * (1.f - 2.f * g.fillMargin - 2.f * ZA_MATH_FABSF(g.shift.x));
    const float oy   = opening.y * (1.f - 2.f * g.fillMargin - 2.f * ZA_MATH_FABSF(g.shift.y));
    float       fill = g.fill;
    if (ox > 0.f && oy > 0.f)
    {
        const float w  = 8.f * za::max(g.fillCols.x, g.restSize * g.fillCols.y);
        const float h  = 8.f * (1.f + (g.fillCols.y > 0.f ? g.restSize : 0.f));
        const float t  = CLAMP(0.1f, opening.z, 1.f);
        const float kw = (w + ox * (1.f - t) * h / (2.f * oy)) / (ox * (1.f + t));
        fill           = g.fill / za::max(kw, h / (2.f * oy));
    }
    // (A style's cap, `fillMax`: the numbers never grown past the font's size times it.)
    return g.fillMax > 0.f ? za::min(fill, g.fillMax) : fill;
}

// The opening a queued screen's style gives it, and its taper (none unless styled: vr_weapon_screen_style).
[[nodiscard]] glm::vec3 styledOpening(const screenstyle::Style* style)
{
    return style && screenstyle::enabled() ? glm::vec3{style->opening, style->taper} : glm::vec3{0.f, 0.f, 1.f};
}

// The screens' palette (the wrist gadget's, by default the player's hue): its text, and its face behind it.
[[nodiscard]] glm::vec3 screenText()
{
    const float bright = CLAMP(0.f, vr_gadget_screen_brightness.value, 2.f) * gearlights::screen(); // (the gear lights)
    return glm::min(hue::color(vr_gadget_screen_hue, 0.55f, bright), glm::vec3{1.f});
}

[[nodiscard]] glm::vec3 screenFace()
{
    const float back = CLAMP(0.f, vr_gadget_screen_background.value, 4.f);
    return hue::color(vr_gadget_screen_hue, 0.57f, 0.12f * za::max(back, 0.2f));
}

// Their text's own colour (vr_ammo_screen_text_white): the screen's colour towards near-white as the wrist gadget's
// values (gadget::whitened, in its brightened font). The face, the frame's glow and the CRT's phosphor (its static, its
// rolling bar) stay screenText().
[[nodiscard]] float screenWhiteness()
{
    return CLAMP(0.f, vr_ammo_screen_text_white.value, 1.f);
}

[[nodiscard]] glm::vec3 screenInk()
{
    const float bright = CLAMP(0.f, vr_gadget_screen_brightness.value, 2.f) * gearlights::screen(); // (the gear lights)
    return glm::min(gadget::whitened(hue::color(vr_gadget_screen_hue, 0.55f, 1.f), screenWhiteness()) * bright,
                    glm::vec3{1.f});
}

// The face as the CRT shader shows it without whitened text (Shade::Screen's lit(): its brightness in the phosphor's
// colour), to draw it in its own colours under whitened text (State::trueColor) and look the same.
[[nodiscard]] glm::vec3 screenFaceLit(const glm::vec3& f, const glm::vec3& phosphor)
{
    const float lit = 0.5f * za::max(f.r, za::max(f.g, f.b)) + 0.6f * glm::dot(f, glm::vec3{0.2126f, 0.7152f, 0.0722f});
    return phosphor * lit;
}

[[nodiscard]] glm::vec3 screenFaceLit()
{
    return screenFaceLit(screenFace(), screenText());
}

// A tinted screen's face (an ammo warning's colour: queue's `tint`): the face's brightness and saturation in the tint's
// colour, so that the whole screen turns the warning's colour, not only its text.
[[nodiscard]] glm::vec3 tintedFace(const glm::vec3& tint)
{
    const glm::vec3 f = screenFace();
    const glm::vec3 t = glm::max(tint, glm::vec3{0.f});
    const float     m = za::max(t.r, za::max(t.g, t.b));
    if (m <= 0.f)
    {
        return f;
    }
    return za::max(f.r, za::max(f.g, f.b)) * glm::mix(glm::vec3{1.f}, t / m, 0.57f);
}

// Map text boards (world texts: the tutorial's, func_worldtext_banner) as CRT screens
// (vr_worldtext_crt): each board's text in an image of its own, sized by it and redrawn only when it
// (or the palette) changes, at the end of the 2D pass (renderScreens), shown through Shade::Screen.
// A board keeps the size of its largest page so far (a banner's pages differ; it grows once, as
// they first come round), and glitches at moments of its own and as its page turns.
constexpr int   maxBoardImages = 256;
constexpr int   boardPad       = 6;      // font pixels round the text
constexpr float boardTexels    = 1.5e6f; // an image's texels at most (8 a font pixel for all but big boards)
struct Board
{
    za::String text; // its text as last seen
    Align      align{Align::Left};
    int        columns{0}, rows{0}; // the largest page so far
    unsigned   generation{0};       // the world text list it belongs to (worldtext::clientGeneration: handles are
                                    // reused by the next map's, and a map's model by another map after a game change)
    double            changed{-100.0}; // realtime its text last changed
    bool              wanted{false};   // laid out this frame
    bool              panel{false};    // a panel board (worldtext::isPanel): the gadget's image, none of its own
    gfx::RenderTarget target;
    int               width{0}, height{0}; // its image's virtual screen (font pixels), 0 before it is drawn
    bool              greyed{false};       // its text dim (worldtext::WorldText::greyed)
    za::String        drawn;               // the text in its image
    glm::vec4         drawnPalette{-1.f};  // and the palette it was drawn in
    int               drawnFont{-1};       // and the font's style (fontstyle::generation(World))
};
za::Vector<Board> boards;
int               worldImageDraws = 0; // the boards' and tip screens' images drawn so far (vr_fontstyle_live_test)
void              liveStep();          // vr_fontstyle_live_test's step a frame (renderScreens)

// Tips' screens over the scene (queueOverlayScreen): this frame's, and their images (as the boards', a few kept by
// their text).
struct TipScreen
{
    int        seat{0}; // the seat whose tip it is: drawn in its view alone
    za::String text;
    glm::vec3  pos{}, right{}, up{};
    float      charSize{}, alpha{};
    glm::vec3  eye{}; // the head's middle: the cable's facing and width, and its start (not the frame's first view)
    bool       line{};
    glm::vec3  lineTo{};
    float      widthPerUnit{};
};
za::Vector<TipScreen> tipScreens;
za::SizeT             tipScreenCount = 0;
struct TipImage
{
    za::String        text; // drawn in it
    glm::vec4         palette{-1.f};
    int               font{-1}; // the font's style it was drawn in (fontstyle::generation(World))
    gfx::RenderTarget target;
    int               width{0}, height{0}; // its virtual screen (font pixels), 0 before it is drawn
    int               frame{-1};           // the host frame it was last wanted in
};
constexpr int                     maxTipImages = 4;
za::Array<TipImage, maxTipImages> tipImages;
// A tip screen's draws this frame, in order (drawOverlay): the cable's bezel, face and glow, then the screen's (over
// the cable's start: no seam).
struct TipDraw
{
    int                     seat{0}; // TipScreen::seat
    za::Vector<gfx::Vertex> cableBezel, cableFace, cableGlows, bezel, face, glows;
    za::Vector<OverlayIcon> icons; // its control icons over its face (faceIcons)
    gfx::Texture            texture{0};
    glm::vec4               params{0.f};
    glm::vec3               size{1.f};
};
za::Vector<TipDraw> tipDraws;

// The menu panels in the world queued this frame (queueImageBoard), laid out in each pass's scene as CRT boards.
struct ImageBoard
{
    gfx::Texture image{0};
    glm::ivec2   pixels{0};
    glm::vec3    pos{0.f}, right{0.f}, up{0.f};
    glm::vec2    halfSize{0.f};
    float        frame{1.f};
};
za::Vector<ImageBoard> imageBoards; // seat-shared: the world's panels (seat 1 points at them), laid out in every seat's pass
za::SizeT imageBoardCount = 0;      // seat-shared: likewise
za::SizeT tipDrawCount    = 0;

// The boards' CRT strength (vr_worldtext_crt; 0 the old plain text).
[[nodiscard]] float boardCrt()
{
    return CLAMP(0.f, vr_worldtext_crt.value, 2.f);
}

// Their palette: one phosphor colour (vr_worldtext_hue: amber by default), the brightness and the
// face's darkness of the wrist gadget's screen.
[[nodiscard]] glm::vec3 boardText()
{
    const float bright = CLAMP(0.f, vr_gadget_screen_brightness.value, 2.f);
    return glm::min(hsv(vr_worldtext_hue.value, 0.6f, bright), glm::vec3{1.f});
}

// A greyed board's (what it names can't be used): nearly no colour, dimmer, still to be read.
[[nodiscard]] glm::vec3 boardText(bool greyed)
{
    const glm::vec3 text = boardText();
    return greyed ? glm::mix(text, glm::vec3{glm::dot(text, glm::vec3{0.3f, 0.6f, 0.1f})}, 0.85f) * 0.6f : text;
}

[[nodiscard]] glm::vec3 boardFace()
{
    const float back = CLAMP(0.f, vr_gadget_screen_background.value, 4.f);
    return hsv(vr_worldtext_hue.value, 0.6f, 0.11f * za::max(back, 0.2f));
}

gadget::Log  wristLog;
gadget::Glow gadgetGlow;
int          builtFrame = -1; // the host frame they were laid out in; -1 when texts were queued since

// The camera's four side planes (from r_matviewproj, as the layout is drawn: VR_DrawSceneOpaque), each a normal and
// its offset, for the boards' cull: a board wholly outside makes no pixels in this view, so its geometry is not laid
// out (the eyes and the teleporters' views each lay out every board of the map: vrteleporters' loop with gates within
// gates, a third of a millisecond a frame).
glm::vec4 viewPlanes[4]{};

void setViewPlanes(const glm::mat4& viewProj)
{
    const glm::mat4 m = glm::transpose(viewProj); // its rows
    viewPlanes[0]     = m[3] + m[0];
    viewPlanes[1]     = m[3] - m[0];
    viewPlanes[2]     = m[3] + m[1];
    viewPlanes[3]     = m[3] - m[1];
}

// A sphere's place: some of it inside the four planes (clip space's -w <= x, y <= w).
bool sphereSeen(const glm::vec3& c, float r)
{
    for (const glm::vec4& p : viewPlanes)
    {
        if (glm::dot(glm::vec3{p}, c) + p.w < -r * glm::length(glm::vec3{p}))
        {
            return false;
        }
    }
    return true;
}
za::Vector<za::StringView> textLines; // layout()'s, kept between calls
za::Vector<int> lineTops; // seat-shared: scratch: pageLines()'s, for the text laid out last (keycaps' taller lines)
int             pageHeight{0}; // seat-shared: scratch: pageLines()'s page height (font pixels)
za::String      lineText;      // one of textLines as a C string (the board and screen images), kept between calls

void glyph(const glm::vec3&         topLeft,
           const glm::vec3&         right,
           const glm::vec3&         down,
           unsigned char            c,
           const glm::vec4&         color,
           za::Vector<gfx::Vertex>& out = vertices)
{
    float             grow = 0.f; // (a restyled letter's outline and shadow round it: Menu > Fonts)
    const glm::vec4   uv   = gfx::fontGlyph(c, &grow);
    const glm::vec3   at = topLeft - (right + down) * grow, across = right * (1.f + 2.f * grow),
                      below = down * (1.f + 2.f * grow);
    const gfx::Vertex tl{at, {uv.x, uv.y}, color};
    const gfx::Vertex tr{at + across, {uv.z, uv.y}, color};
    const gfx::Vertex br{at + across + below, {uv.z, uv.w}, color};
    const gfx::Vertex bl{at + below, {uv.x, uv.w}, color};
    // (Written in place: no temporary list of six copied one push at a time.)
    const za::SizeT n = out.size();
    out.resize(n + 6);
    gfx::Vertex* v = out.data() + n;
    v[0]           = tl;
    v[1]           = tr;
    v[2]           = br;
    v[3]           = tl;
    v[4]           = br;
    v[5]           = bl;
}

// A floating text (worldtext::FloatText) at client time `now`, facing the camera (`eye`, `right`,
// `up`): it pops in a little large, rises 20 units, easing out, and fades over its last 40%. A dark
// copy just behind it keeps it readable against anything. Pulled towards the viewer a little, so
// that it is not hidden inside what was hit.
void layoutFloating(const worldtext::FloatText& ft, double now, const glm::vec3& eye, const glm::vec3& right, const glm::vec3& up)
{
    const fontstyle::Use font{fontstyle::Surface::World}; // (Screens > World Text Font)
    if (ft.text.empty())
    {
        return;
    }

    const float t     = CLAMP(0.f, static_cast<float>((now - ft.start) / worldtext::floatTextLife), 1.f);
    const float rise  = 1.f - (1.f - t) * (1.f - t);
    const float alpha = t < 0.6f ? 1.f : 1.f - (t - 0.6f) / 0.4f;
    const float pop   = 1.f + 0.35f * za::max(0.f, 1.f - t / 0.12f);

    glm::vec3   pos   = ft.pos + glm::vec3{0.f, 0.f, 20.f * rise};
    glm::vec3   toEye = eye - pos;
    const float dist  = glm::length(toEye);
    toEye             = dist > 0.01f ? toEye / dist : glm::vec3{0.f};
    pos += toEye * za::min(10.f, dist * 0.5f);

    const float     charSize = 8.f * ft.scale * pop;
    const glm::vec3 hInc     = right * charSize;
    const glm::vec3 vInc     = -up * charSize;
    const glm::vec3 topLeft  = pos - (hInc * static_cast<float>(ft.text.size()) + vInc) * 0.5f;
    const glm::vec3 shadow   = (right - up) * (charSize * 0.1f) - toEye * 0.3f;

    for (const bool dark : {true, false})
    {
        const glm::vec4 color = dark ? glm::vec4{0.f, 0.f, 0.f, alpha * 0.8f} : glm::vec4{ft.color, alpha};
        glm::vec3       p     = topLeft + (dark ? shadow : glm::vec3{0.f});
        for (const char c : ft.text)
        {
            if (c != ' ')
            {
                glyph(p, hInc, vInc, static_cast<unsigned char>(c), color, floating);
            }
            p += hInc;
        }
    }
}

void quad(const glm::vec3&         a,
          const glm::vec3&         b,
          const glm::vec3&         c,
          const glm::vec3&         d,
          const glm::vec4&         color,
          za::Vector<gfx::Vertex>& out = panels)
{
    for (const glm::vec3* p : {&a, &b, &c, &a, &c, &d})
    {
        out.pushBack({*p, {0.f, 0.f}, color});
    }
}

// The wrist gadget's log (gadget::log), facing the camera (`eye`, `right`, `up`): left-aligned
// lines on a dark, translucent backing, its bottom edge's centre just over the gadget's screen. It
// fades out as the screen turns away from the viewer (the arm lowered, or aiming).
void layoutLog(const gadget::Log& log, const glm::vec3& eye, const glm::vec3& right, const glm::vec3& up)
{
    const fontstyle::Use font{fontstyle::Surface::Gadget}; // (Screens > Wrist Gadget Font)
    const glm::vec3      toEye  = eye - log.base;
    const float          facing = glm::dot(log.normal, toEye) / za::max(glm::length(toEye), 0.01f);
    const float          shown  = CLAMP(0.f, (facing - 0.2f) / 0.3f, 1.f);
    if (shown <= 0.f)
    {
        return;
    }

    za::SizeT longest = 0;
    float     alpha   = 0.f;
    for (za::SizeT i = 0; i < log.lines.size(); i++)
    {
        longest = za::max(longest, log.lines[i].size());
        alpha   = za::max(alpha, log.alpha[i] * shown);
    }
    if (longest == 0)
    {
        return;
    }

    const float     charSize = log.charSize;
    const float     lineStep = charSize * 1.25f;
    const float     width    = charSize * static_cast<float>(longest);
    const float     height   = lineStep * static_cast<float>(log.lines.size());
    const glm::vec3 bottom   = log.base + up * log.lift;
    const glm::vec3 topLeft  = bottom - right * (width * 0.5f) + up * height;

    const float     pad = charSize * 0.5f;
    const glm::vec3 l = -right * (width * 0.5f + pad), r = right * (width * 0.5f + pad);
    const glm::vec3 b = bottom - up * pad, t = bottom + up * (height + pad);
    quad(b + l, b + r, t + r, t + l, glm::vec4{log.backColor, 0.6f * alpha}, backings);

    const glm::vec3 hInc = right * charSize;
    const glm::vec3 vInc = -up * charSize;
    for (za::SizeT i = 0; i < log.lines.size(); i++)
    {
        const glm::vec4 color{log.color, log.alpha[i] * shown};
        glm::vec3       p = topLeft - up * (lineStep * static_cast<float>(i) + (lineStep - charSize) * 0.5f);
        for (const char c : log.lines[i])
        {
            if (c != ' ')
            {
                glyph(p, hInc, vInc, static_cast<unsigned char>(c), color, wristLogText);
            }
            p += hInc;
        }
    }
}

// A soft glow round a screen's edge (gadget::Glow), as the bloom would give it: two rings, a
// narrow bright one and a wide faint one, each fading out from the edge (the vertex colour's alpha
// times 1 - distance^2: Shade::SoftEdge), their corners quarter discs.
void glowRing(const gadget::Glow& g, float spread, float alpha, za::Vector<gfx::Vertex>& out = glows)
{
    const glm::vec3 r = g.right, u = g.up;
    const float     w = g.halfSize.x, h = g.halfSize.y;
    const glm::vec4 color{glm::vec3{g.color}, alpha};
    // A quad from (x0, y0) to (x1, y1) in the screen's plane, with its corners' fading coordinates.
    const auto piece =
        [&](float x0, float y0, float x1, float y1, glm::vec2 f00, glm::vec2 f10, glm::vec2 f11, glm::vec2 f01)
    {
        const gfx::Vertex a{g.centre + r * x0 + u * y0, f00, color};
        const gfx::Vertex b{g.centre + r * x1 + u * y0, f10, color};
        const gfx::Vertex c{g.centre + r * x1 + u * y1, f11, color};
        const gfx::Vertex d{g.centre + r * x0 + u * y1, f01, color};
        for (const gfx::Vertex* v : {&a, &b, &c, &a, &c, &d})
        {
            out.pushBack(*v);
        }
    };
    const float     s = spread;
    const glm::vec2 o{0.f}, x{1.f, 0.f}, y{0.f, 1.f}, xy{1.f, 1.f};
    piece(w, -h, w + s, h, o, x, x, o);     // right
    piece(-w - s, -h, -w, h, x, o, o, x);   // left
    piece(-w, h, w, h + s, o, o, y, y);     // top
    piece(-w, -h - s, w, -h, y, y, o, o);   // bottom
    piece(w, h, w + s, h + s, o, x, xy, y); // corners
    piece(-w - s, h, -w, h + s, x, o, y, xy);
    piece(w, -h - s, w + s, -h, y, xy, x, o);
    piece(-w - s, -h - s, -w, -h, xy, y, o, x);
}

void glow(const gadget::Glow& g, za::Vector<gfx::Vertex>& out = glows)
{
    glowRing(g, g.spread * 0.35f, g.color.a, out);
    glowRing(g, g.spread, g.color.a * 0.45f, out);
}

// A box centred on `c`, half extents `hr` along `right`, `hu` along `up`, `hn` along `n`; its
// faces shaded a little by which way they face, so that it reads as a solid.
void box(const glm::vec3&         c,
         const glm::vec3&         right,
         const glm::vec3&         up,
         const glm::vec3&         n,
         float                    hr,
         float                    hu,
         float                    hn,
         const glm::vec3&         color,
         za::Vector<gfx::Vertex>& out = panels)
{
    const glm::vec3 r = right * hr, u = up * hu, f = n * hn;
    const auto      shade = [&](float k) { return glm::vec4{color * k, 1.f}; };
    quad(c + f - r - u, c + f + r - u, c + f + r + u, c + f - r + u, shade(1.f), out);   // front
    quad(c - f - r - u, c - f - r + u, c - f + r + u, c - f + r - u, shade(0.6f), out);  // back
    quad(c - r - u - f, c - r - u + f, c - r + u + f, c - r + u - f, shade(0.75f), out); // left
    quad(c + r - u - f, c + r + u - f, c + r + u + f, c + r - u + f, shade(0.75f), out); // right
    quad(c - u - r - f, c - u + r - f, c - u + r + f, c - u - r + f, shade(0.65f), out); // bottom
    quad(c + u - r - f, c + u - r + f, c + u + r + f, c + u + r - f, shade(0.9f), out);  // top
}

// Characters a line of `length` is moved in by, of the longest `longest`.
[[nodiscard]] float indent(Align align, za::SizeT longest, za::SizeT length)
{
    const float slack = static_cast<float>(longest - length);
    return align == Align::Left ? 0.f : align == Align::Centre ? slack * 0.5f : slack;
}

// `text`'s lines into textLines; the longest's length.
za::SizeT splitLines(za::StringView text)
{
    textLines.clear();
    for (za::SizeT start = 0; start <= text.size();)
    {
        const za::SizeT end = za::min(text.find('\n', start), text.size());
        textLines.pushBack(text.substrByPosLen(start, end - start));
        start = end + 1;
    }
    za::SizeT longest = 0;
    for (za::StringView l : textLines)
    {
        longest = za::max(longest, l.size());
    }
    return longest;
}

// keycaps (the coordinator's review 2026-12-05: the letters clear of the cap): on a board's or tip's image a line with a
// keycap or a mouse button's icon has capLinePad font pixels more above and below it, its cap that much taller.
// lineTops: the lines' tops in their page (font pixels) for the text laid out last (shownIcons, textLines); its height.
constexpr int capLinePad = 3;
int           pageLines()
{
    lineTops.clear();
    int y = 0;
    for (za::SizeT i = 0; i < textLines.size(); i++)
    {
        bool tall = false;
        for (int k = 0; k < shownIcons.capCount && !tall; k++)
        {
            tall = shownIcons.caps[k].line == static_cast<int>(i);
        }
        for (int k = 0; k < shownIcons.count && !tall; k++)
        {
            tall = shownIcons.icons[k].line == static_cast<int>(i) && shownIcons.icons[k].tall;
        }
        lineTops.pushBack(y + (tall ? capLinePad : 0));
        y += 8 + (tall ? 2 * capLinePad : 0);
    }
    pageHeight = y;
    return y;
}

// The page's rows (8 font pixels each) for the text laid out last, its taller lines' room counted.
[[nodiscard]] int pageRows()
{
    return (pageLines() + 7) / 8;
}

// The page's top in an image of `rows` rows (the page centred; pageLines first): add lineTops[i] for line i's.
[[nodiscard]] int pageTop(int rows)
{
    return boardPad + (rows * 8 - pageHeight) / 2;
}

// textLines' line `i` size, times the first's (queue's `glyphs`: the lines after the first restSize).
[[nodiscard]] float lineSize(const Glyphs& g, za::SizeT i)
{
    return i == 0 ? 1.f : g.restSize;
}

// textLines as a block (splitLines first): its width and height in font pixels at the font's size, its lines sized by
// lineSize (all 1: the longest's columns and the lines' count, times 8).
[[nodiscard]] glm::vec2 textBlock(const Glyphs& g)
{
    glm::vec2 block{0.f};
    for (za::SizeT i = 0; i < textLines.size(); i++)
    {
        const float s = lineSize(g, i);
        block.x       = za::max(block.x, 8.f * s * static_cast<float>(textLines[i].size()));
        block.y += 8.f * s;
    }
    return block;
}

// Line `i`'s left edge in the block, in font pixels at the font's size (as indent: aligned in the block's width).
[[nodiscard]] float lineLeft(Align align, const glm::vec2& block, const Glyphs& g, za::SizeT i)
{
    const float slack = block.x - 8.f * lineSize(g, i) * static_cast<float>(textLines[i].size());
    return align == Align::Left ? 0.f : align == Align::Centre ? slack * 0.5f : slack;
}

// A screen's image and fill (layout's and renderScreens' alike; splitLines first): the block grown to fill a housing's
// glass (fillSize: its margins replace the padding), the image fitted to it.
struct ScreenFit
{
    ImageFit  fit;
    float     fill{1.f};
    glm::vec2 block{0.f}; // the block as drawn at the fill (font pixels of the image at k 1)
};

[[nodiscard]] ScreenFit screenFit(const Glyphs& g, int pad, const glm::vec3& opening)
{
    const float     fill    = fillSize(g, opening);
    const bool      filling = g.fillCols.x > 0.f && opening.x > 0.f && opening.y > 0.f;
    const glm::vec2 block   = textBlock(g) * fill;
    return {imageFit(block, filling ? 0 : pad, opening), fill, block};
}

// An overlay text (queueOverlay): centred lines, white on a dark backing, into the log's (drawn over
// the eye's image, not depth tested).
void layoutOverlay(const Queued& q)
{
    if (q.shape)
    {
        quad(q.corners[0], q.corners[1], q.corners[2], q.corners[3], q.shapeColor, backings);
        return;
    }
    const fontstyle::Use font{fontstyle::Surface::World}; // (Screens > World Text Font)
    ctrlicons::layout(q.text, shownIcons);                // (ctrlicons: each icon's room in the lines)
    const za::SizeT longest = splitLines(shownIcons.text);
    if (longest == 0)
    {
        return;
    }
    vec3_t a{q.angles.x, q.angles.y, q.angles.z}, f, r, u;
    AngleVectors(a, f, r, u);
    const glm::vec3 right{r[0], r[1], r[2]};
    const glm::vec3 up{u[0], u[1], u[2]};
    const float     charSize = 8.f * q.scale;
    const glm::vec3 hInc     = right * charSize;
    const glm::vec3 vInc     = -up * charSize;
    const float     width    = charSize * static_cast<float>(longest);
    const float     height   = charSize * static_cast<float>(textLines.size());
    const glm::vec3 topLeft  = q.pos - right * (width * 0.5f) + up * (height * 0.5f);

    const float     pad = charSize * 0.4f;
    const glm::vec3 l = -right * (width * 0.5f + pad), rr = right * (width * 0.5f + pad);
    const glm::vec3 b = q.pos - up * (height * 0.5f + pad), t = q.pos + up * (height * 0.5f + pad);
    quad(b + l, b + rr, t + rr, t + l, glm::vec4{0.f, 0.f, 0.f, q.backing}, backings);
    for (const OverlayBar& bar : q.bars)
    {
        // A cell's middle 70%, from the bar's column: the track (dim), then the bar.
        const glm::vec3 top   = topLeft + vInc * (static_cast<float>(bar.line) + 0.15f) + hInc * bar.column;
        const glm::vec3 down  = vInc * 0.7f;
        const glm::vec3 track = hInc * bar.track, fill = hInc * za::min(bar.cells, bar.track + 1.f);
        quad(top + down, top + track + down, top + track, top, glm::vec4{bar.color.r, bar.color.g, bar.color.b, 0.12f}, backings);
        quad(top + down, top + fill + down, top + fill, top, bar.color, backings);
    }
    for (za::SizeT i = 0; i < textLines.size(); i++)
    {
        const za::StringView line = textLines[i];
        glm::vec3 p = topLeft + vInc * static_cast<float>(i) + hInc * (static_cast<float>(longest - line.size()) * 0.5f);
        for (const char c : line)
        {
            if (c != ' ')
            {
                glyph(p, hInc, vInc, static_cast<unsigned char>(c), glm::vec4{q.tint, 1.f}, logText);
            }
            p += hInc;
        }
    }
    // ctrlicons: each icon a square a little taller than a character, at the left of its room, centred on its line.
    for (int k = 0; k < shownIcons.count; k++)
    {
        const ctrlicons::Icon& ic = shownIcons.icons[k];
        glm::vec4              uv;
        const gfx::Texture     tex = gfx::picTexture(ic.pic, uv);
        if (!tex || ic.line >= static_cast<int>(textLines.size()))
        {
            continue;
        }
        const float     side   = iconSize;
        const float     indent = static_cast<float>(longest - textLines[static_cast<za::SizeT>(ic.line)].size()) * 0.5f;
        const glm::vec3 cell   = topLeft + vInc * static_cast<float>(ic.line) +
                                 hInc * (indent + static_cast<float>(ic.column));
        const glm::vec3 tl     = cell + hInc * 0.05f - vInc * ((side - 1.f) * 0.5f);
        const glm::vec3 across = hInc * side, below = vInc * side;
        const glm::vec4 white{1.f, 1.f, 1.f, 1.f};
        OverlayIcon&    o = overlayIcons.emplaceBack();
        o.texture         = tex;
        o.v[0]            = {tl, {uv.x, uv.y}, white};
        o.v[1]            = {tl + across, {uv.z, uv.y}, white};
        o.v[2]            = {tl + across + below, {uv.z, uv.w}, white};
        o.v[3]            = o.v[0];
        o.v[4]            = o.v[2];
        o.v[5]            = {tl + below, {uv.x, uv.w}, white};
        ctrlicons::stats().overlay++;
    }
}

// A screen image's colours as the settings have them now (vr_ammo_screen_text_white: its own, whitened).
struct ScreenLook
{
    glm::vec3 face;
    glm::vec3 text;
    bool      trueColor;
    int       font; // the ammo screens' font's style (fontstyle::generation(Ammo): Screens > Ammo Screen Font)
};

// A tinted screen's text (queue's `tint`): the colour at the screen's brightness (the gear lights too).
[[nodiscard]] glm::vec3 tintedText(const glm::vec3& tint)
{
    const float bright = CLAMP(0.f, vr_gadget_screen_brightness.value, 2.f) * gearlights::screen();
    return glm::min(glm::max(tint, glm::vec3{0.f}) * bright, glm::vec3{1.f});
}

[[nodiscard]] ScreenLook screenLook(const glm::vec3* tint = nullptr)
{
    const bool trueColor = screenWhiteness() > 0.f;
    // (Drawn in one phosphor colour, the CRT shader lights the face in the text's colour, the tint's too.)
    const glm::vec3 face = !trueColor ? screenFace()
                           : tint     ? screenFaceLit(tintedFace(*tint), tintedText(*tint))
                                      : screenFaceLit();
    return {face,
            tint        ? tintedText(*tint)
            : trueColor ? screenInk()
                        : screenText(),
            trueColor,
            fontstyle::generation(fontstyle::Surface::Ammo)};
}

// The image that shows `text` so (whenever it was drawn: what it shows still holds), or -1.
[[nodiscard]] glm::vec3 glyphsKey(const Glyphs& g)
{
    return {g.size, g.shift.x, g.shift.y};
}

[[nodiscard]] int findScreenImage(za::StringView    text,
                                  int               align,
                                  const ScreenLook& look,
                                  const ImageFit&   fit,
                                  const Glyphs&     glyphs,
                                  float             fill)
{
    const glm::vec3 key = glyphsKey(glyphs);
    const glm::vec3 rest{glyphs.restSize, glyphs.restBright, fill};
    for (int i = 0; i < maxScreenImages; i++)
    {
        const ScreenImage& image = screenImages[static_cast<za::SizeT>(i)];
        if (image.width == fit.width && image.height == fit.height && image.target.tex && image.drawnAlign == align &&
            image.drawnFace == look.face && image.drawnText == look.text && image.drawnFont == look.font &&
            image.drawnGlyphs == key && image.drawnRest == rest && image.drawn == text)
        {
            return i;
        }
    }
    return -1;
}

void layout(za::StringView            text,
            const glm::vec3&          posIn,
            const glm::vec3&          angles,
            Align                     align,
            float                     scale,
            bool                      screen    = false,
            const glm::vec3*          tint      = nullptr,
            const screenstyle::Style* styleIn   = nullptr,
            const Glyphs&             glyphSize = {})
{
    // A screen's look (vr_screenstyle.hpp): its weapon's, else the default; off (vr_weapon_screen_style 0) the old one.
    const bool                styled = screen && screenstyle::enabled();
    const screenstyle::Style& style  = styleIn ? *styleIn : screenstyle::fallback();
    glm::vec3                 pos    = posIn;
    if (styled)
    {
        scale *= style.size;
    }
    const fontstyle::Use font{screen ? fontstyle::Surface::Ammo : fontstyle::Surface::World}; // (Screens' font pages)
    const za::SizeT      longest = splitLines(text);
    if (longest == 0)
    {
        return;
    }

    glm::vec3 right, up;
    vec3_t    a{angles.x, angles.y, angles.z}, f, r, u;
    AngleVectors(a, f, r, u);
    right = {r[0], r[1], r[2]};
    up    = {u[0], u[1], u[2]};
    if (styled)
    {
        pos += right * style.offset.x + up * style.offset.y + glm::normalize(glm::cross(right, up)) * style.offset.z;
    }

    // A sign read from behind is turned round rather than mirrored (screens have a back).
    if (!screen)
    {
        glm::vec3 eye, camRight, camUp;
        gfx::sceneCamera(eye, camRight, camUp);
        if (glm::dot(eye - pos, glm::cross(right, up)) < 0.f)
        {
            right = -right;
        }
    }

    const float charSize = 8.f * scale;
    // The glyphs' own size and centre (a screen's `glyphs`: moved by shares of its glass, set below; grown to fill a
    // housing's glass: fillSize).
    const float     fill       = styled ? fillSize(glyphSize, glm::vec3{style.opening, style.taper}) : 1.f;
    const float     glyphChar  = screen ? charSize * glyphSize.size * fill : charSize;
    const glm::vec3 hInc       = right * glyphChar;
    const glm::vec3 vInc       = -up * glyphChar;
    glm::vec3       textCentre = pos;
    const Glyphs    lines      = screen ? glyphSize : Glyphs{}; // (its lines' sizes: lineSize)
    const glm::vec2 block      = textBlock(lines);              // font pixels

    // The screen: a bezel box behind the text and its lit face just behind the text, the readable
    // side facing the viewer (right x up points at them); the gadget's palette. As a CRT
    // (vr_weapon_screen_crt), the face and the text are its image (renderScreens), drawn over the
    // face through the CRT shader, with a glitch of its own: the screens glitch at other moments.
    glm::vec4 textColor{1.f};
    glm::vec4 inkColor{1.f}; // the glyphs' (a screen's whitened text: vr_ammo_screen_text_white)
    if (tint)
    {
        textColor = glm::vec4{glm::clamp(*tint, glm::vec3{0.f}, glm::vec3{1.f}), 1.f}; // (plain floating text)
    }
    za::Vector<gfx::Vertex>* glyphs   = &vertices;
    bool                     imaged   = false;
    za::SizeT                screenAt = 0; // (a screen's entry in screenParts, +1; 0: none)
    if (screen)
    {
        const int       index = screenCount++;
        const glm::vec3 n     = glm::normalize(glm::cross(right, up));
        {
            glm::mat4 now{glm::mat3{right, up, n}};
            now[3] = glm::vec4(posIn, 1.f);
            ScreenParts p;
            p.prevFromNow = screenMotion(index, now, styleIn);
            p.panels[0]   = screenPanels.size();
            p.quads[0]    = screenQuads.size();
            p.glyphBatch  = screenWhiteness() > 0.f ? &screenGlyphs : &screenInkGlyphs;
            p.glyphs[0]   = p.glyphBatch->size();
            screenParts.pushBack(p);
            screenAt = screenParts.size();
        }
        const float bright = CLAMP(0.f, vr_gadget_screen_brightness.value, 2.f);
        textColor          = glm::vec4{tint ? tintedText(*tint) : screenText(), 1.f};
        inkColor           = glm::vec4{tint ? tintedText(*tint) : screenInk(), 1.f};
        glyphs             = screenWhiteness() > 0.f ? &screenGlyphs : &screenInkGlyphs;

        // The glass's half size: its text's and the padding round it, or a housing's opening (vr_screenstyle.hpp).
        const int       padPixels = screenPad();
        const glm::vec2 opening   = styled ? style.opening : glm::vec2{0.f};
        const ImageFit  fit       = screenFit(lines, padPixels, glm::vec3{opening, styled ? style.taper : 1.f}).fit;
        const bool      fitted    = opening.x > 0.f && opening.y > 0.f;
        const float glassW = fitted ? charSize / 8.f * opening.x
                                    : charSize * (ZA_MATH_CEILF(block.x) / 16.f + static_cast<float>(padPixels) / 8.f);
        const float glassH = fitted ? charSize / 8.f * opening.y
                                    : charSize * (ZA_MATH_CEILF(block.y) / 16.f + static_cast<float>(padPixels) / 8.f);
        textCentre += right * (2.f * glassW * glyphSize.shift.x) + up * (2.f * glassH * glyphSize.shift.y);
        const float bezel = charSize * 0.3f * (styled ? style.box : 1.f);
        const float depth = charSize * 0.5f;
        const float gap   = charSize * 0.04f;

        // (Styled, the box is the glass's thick frame: near black, and the glass's rounded corners show it. Tapered
        // glass, vr_screenstyle.hpp: as wide as its narrow top, so that it stays inside the housing's opening; as wide
        // as the bottom, its top corners stuck out past the housing's slanted sides, two black ears.)
        const float boxW = (styled ? glassW * CLAMP(0.1f, style.taper, 1.f) : glassW) + bezel;
        box(pos - n * (gap * 2.f + depth * 0.5f),
            right,
            up,
            n,
            boxW,
            glassH + bezel,
            depth * 0.5f,
            styled ? glm::vec3{0.035f, 0.036f, 0.04f} : glm::vec3{0.13f, 0.13f, 0.14f},
            screenPanels);
        const glm::vec3 c  = pos - n * gap;
        const glm::vec3 bl = c - right * glassW - up * glassH;
        const glm::vec3 br = c + right * glassW - up * glassH;
        const glm::vec3 tr = c + right * glassW + up * glassH;
        const glm::vec3 tl = c - right * glassW + up * glassH;

        const float crt  = screenCrt() * (styled ? style.crt : 1.f);
        int         slot = findScreenImage(text, static_cast<int>(align), screenLook(tint), fit, glyphSize, fill);
        if (slot < 0 && index < maxScreenImages)
        {
            slot = screenSlots.byOrder[static_cast<za::SizeT>(index)]; // (its text changed: last frame's, stretched)
            if (slot >= 0 && screenImages[static_cast<za::SizeT>(slot)].frame < host_framecount - 2)
            {
                slot = -1; // not left over from before a pause of the 2D pass
            }
        }
        const ScreenImage* image = slot >= 0 ? &screenImages[static_cast<za::SizeT>(slot)] : nullptr;
        imaged                   = crt > 0.f && image && image->width > 0 && image->target.tex;
        if (imaged)
        {
            // The image is last frame's (the 2D pass comes after the eyes), stretched over this one's
            // face should its text have changed shape.
            const glm::vec4   phosphor = textColor;
            const gfx::Vertex v[4]     = {{bl, {0.f, 0.f}, phosphor},
                                          {br, {1.f, 0.f}, phosphor},
                                          {tr, {1.f, 1.f}, phosphor},
                                          {tl, {0.f, 1.f}, phosphor}};
            const double      offset   = 2.9 + 3.7 * index;
            const float       time     = static_cast<float>(za::fmod(realtime, 1000.0));
            screenQuads.pushBack(
                {.vertices  = {v[0], v[1], v[2], v[0], v[2], v[3]},
                 .params    = {time, crt, gadget::glitch(realtime + offset) * za::min(crt, 1.f), gadget::textGlow()},
                 .size      = {static_cast<float>(image->width), static_cast<float>(image->height), 1.f},
                 .texture   = image->target.tex,
                 .trueColor = image->trueColor,
                 .frame     = styled ? glm::vec4{style.radius * fit.k, style.bevel * fit.k, style.vignette, style.sheen}
                                     : glm::vec4{0.f},
                 .glass = styled ? glm::vec4{glm::vec3{textColor} * style.glass * style.tint, style.soft} : glm::vec4{0.f},
                 .taper = styled ? style.taper : 1.f});
        }
        else
        {
            quad(bl, br, tr, tl, glm::vec4{tint ? tintedFace(*tint) : screenFace(), 1.f}, screenPanels);
        }

        // Its glow (vr_screen_glow), over the bezel and a little beyond, just in front of the face (dimmed: the gear lights).
        // (Styled: none. Set in its frame, the glass's light stays inside its opening: the shader's glow round the digits.)
        const float k = styled && imaged ? 0.f : CLAMP(0.f, vr_screen_glow.value, 3.f) * gearlights::light();
        if (k > 0.f && bright > 0.f)
        {
            glow({.centre   = pos - n * (gap * 0.5f),
                  .right    = right,
                  .up       = up,
                  .halfSize = {glassW, glassH},
                  .spread   = bezel + charSize * 0.6f,
                  .color    = glm::vec4{glm::vec3{textColor}, 0.22f * k}},
                 screenGlows);
        }
    }

    const glm::vec3 topLeft   = textCentre - (hInc * (block.x / 8.f) + vInc * (block.y / 8.f)) * 0.5f;
    float           rowsAbove = 0.f; // (in lines of the font's size)
    for (za::SizeT i = 0; i < textLines.size() && !imaged; i++)
    {
        const float     s = lineSize(lines, i);
        const glm::vec3 h = hInc * s, v = vInc * s;
        glm::vec4       color = screen ? inkColor : textColor;
        if (i > 0)
        {
            color = glm::vec4{glm::vec3{color} * lines.restBright, color.a}; // (dimmer: towards black, the plain face)
        }
        glm::vec3 p = topLeft + vInc * rowsAbove + hInc * (lineLeft(align, block, lines, i) / 8.f);
        rowsAbove += s;
        for (char c : textLines[i])
        {
            if (c != ' ')
            {
                glyph(p, h, v, static_cast<unsigned char>(c), color, *glyphs);
            }
            p += h;
        }
    }
    if (screenAt > 0) // (the screen's parts end here)
    {
        ScreenParts& p = screenParts[screenAt - 1];
        p.panels[1]    = screenPanels.size();
        p.quads[1]     = screenQuads.size();
        p.glyphs[1]    = p.glyphBatch->size();
    }
}

// A CRT board's body, laid out for this pass: the bezel's box, the face (its image through the CRT shader, else the
// plain face) and the soft glow round it (vr_screen_glow). A world text's (layoutBoard) and a menu panel's in the world
// (queueImageBoard, vr_worldui.cpp).
struct BoardBody
{
    glm::vec3 pos, right, up, n;           // its middle, its face's axes and the way it faces
    float     halfW, halfH, pad, charSize; // the face's half size (its margin `pad` round that) and the bezel's measure
    glm::vec3 textColor;
    gfx::Texture image;     // 0: the plain face
    glm::vec3    imageSize; // its virtual screen (pixels across, down, scanlines a pixel)
    float        turn;      // a burst of static (a page turning)
    double       seed;      // its own moments of glitch
    bool         trueColor;
    bool panel{false}; // a menu panel in the world (queueImageBoard): its text sharper, its glow less (vr_flat_wuitext_*)
};

void layoutBoardBody(const BoardBody& d)
{
    const glm::vec3& pos   = d.pos;
    const glm::vec3& right = d.right;
    const glm::vec3& up    = d.up;
    const glm::vec3& n     = d.n;
    const float      halfW = d.halfW, halfH = d.halfH, pad = d.pad, charSize = d.charSize;
    const float      bezel     = charSize * 0.45f;
    const float      depth     = charSize * 0.6f;
    const float      gap       = charSize * 0.04f;
    const float      panelGlow = d.panel ? CLAMP(0.f, vr_flat_wuitext_glow.value, 3.f) : 1.f;
    // All it draws: the bezel's box (behind the face by up to 2 gaps and its depth), the face, the glow's rings round
    // the face (out to its spread: the bezel and 0.8 of a character), each side of `pos` whichever way it faces.
    const float reachX = halfW + pad + bezel + charSize * 0.8f, reachY = halfH + pad + bezel + charSize * 0.8f;
    const float reachZ = gap * 2.f + depth;
    if (!sphereSeen(pos, za::sqrt(reachX * reachX + reachY * reachY + reachZ * reachZ) + 1.f))
    {
        return; // (still wanted: its image kept up for when it is seen)
    }

    box(pos - n * (gap * 2.f + depth * 0.5f),
        right,
        up,
        n,
        halfW + pad + bezel,
        halfH + pad + bezel,
        depth * 0.5f,
        glm::vec3{0.1f, 0.1f, 0.11f});
    const glm::vec3 c  = pos - n * gap;
    const glm::vec3 bl = c - right * (halfW + pad) - up * (halfH + pad);
    const glm::vec3 br = c + right * (halfW + pad) - up * (halfH + pad);
    const glm::vec3 tr = c + right * (halfW + pad) + up * (halfH + pad);
    const glm::vec3 tl = c - right * (halfW + pad) + up * (halfH + pad);

    const glm::vec3&   textColor = d.textColor;
    const gfx::Texture image     = d.image;
    if (image)
    {
        const float       crt    = boardCrt();
        const float       glitch = za::max(gadget::glitch(realtime + d.seed), d.turn);
        const glm::vec4   phosphor{textColor, 1.f};
        const gfx::Vertex v[4] = {{bl, {0.f, 0.f}, phosphor},
                                  {br, {1.f, 0.f}, phosphor},
                                  {tr, {1.f, 1.f}, phosphor},
                                  {tl, {0.f, 1.f}, phosphor}};
        const float       time = static_cast<float>(za::fmod(realtime, 1000.0));
        screenQuads.pushBack(
            {.vertices  = {v[0], v[1], v[2], v[0], v[2], v[3]},
             .params    = {time, crt, glitch * za::min(crt, 1.f), gadget::textGlow() * panelGlow},
             .size      = d.imageSize,
             .texture   = image,
             .board     = true,
             .trueColor = d.trueColor,
             .lodBias   = d.panel ? CLAMP(0.f, vr_flat_wuitext_sharp.value, 4.f) : 0.f});
    }
    else
    {
        quad(bl, br, tr, tl, glm::vec4{boardFace(), 1.f});
    }

    const float k = CLAMP(0.f, vr_screen_glow.value, 3.f) * panelGlow;
    if (k > 0.f)
    {
        glow({.centre   = pos - n * (gap * 0.5f),
              .right    = right,
              .up       = up,
              .halfSize = {halfW + pad, halfH + pad},
              .spread   = bezel + charSize * 0.8f,
              .color    = glm::vec4{textColor, 0.16f * k}});
    }
}

void                    faceIcons(za::Vector<OverlayIcon>& out,
                                  const glm::vec3&         topLeft,
                                  const glm::vec3&         right,
                                  const glm::vec3&         up,
                                  float                    unitsPerPixel,
                                  int                      columns,
                                  int                      rows,
                                  Align                    align,
                                  const glm::vec4&         tint);
[[nodiscard]] glm::vec4 faceIconTint(const glm::vec3& phosphor, float alpha);

// World text `index` as a CRT board (vr_worldtext_crt): a bezel box round its text's block (the
// largest page's), the face its image through the CRT shader (the plain face until the image is
// drawn: a frame), a soft glow round it (vr_screen_glow). Read from behind, it turns round, as the
// plain text does.
void layoutBoard(za::SizeT index, const worldtext::WorldText& wt)
{
    if (index >= boards.size())
    {
        boards.resize(index + 1);
    }
    Board& b = boards[index];
    if (b.generation != worldtext::clientGeneration())
    {
        gfx::RenderTarget kept = b.target;
        b                      = Board{};
        b.target               = kept;
        b.generation           = worldtext::clientGeneration();
    }

    ctrlicons::layout(wt.text, shownIcons); // (ctrlicons: the lines as drawn, each icon's room in them)
    const za::SizeT longest = splitLines(shownIcons.text);
    b.panel                 = worldtext::isPanel(wt.text.cStr());
    if (wt.text != b.text)
    {
        b.text    = wt.text;
        b.changed = realtime;
    }
    b.align  = static_cast<Align>(wt.hAlign);
    b.greyed = wt.greyed;
    if (longest == 0)
    {
        return;
    }
    if (!b.panel)
    {
        b.columns = za::max(b.columns, static_cast<int>(longest));
        b.rows    = za::max(b.rows, pageRows()); // (keycaps: its taller lines' room)
    }
    b.wanted = true;

    vec3_t a{wt.angles.x, wt.angles.y, wt.angles.z}, f, r, u;
    AngleVectors(a, f, r, u);
    glm::vec3       right{r[0], r[1], r[2]};
    const glm::vec3 up{u[0], u[1], u[2]};
    {
        glm::vec3 eye, camRight, camUp;
        gfx::sceneCamera(eye, camRight, camUp);
        if (glm::dot(eye - wt.pos, glm::cross(right, up)) < 0.f)
        {
            right = -right;
        }
    }
    const glm::vec3 n = glm::normalize(glm::cross(right, up));

    const float charSize = 8.f * wt.scale;
    // (A panel's image is its whole face: `scale` units a pixel of it, its margins its own.)
    const float halfW       = b.panel ? wt.scale * static_cast<float>(worldtext::panelWidth) * 0.5f
                                      : charSize * static_cast<float>(b.columns) * 0.5f;
    const float halfH       = b.panel ? wt.scale * static_cast<float>(worldtext::panelHeight) * 0.5f
                                      : charSize * static_cast<float>(b.rows) * 0.5f;
    const float pad         = b.panel ? 0.f : charSize / 8.f * static_cast<float>(boardPad);
    const float sinceChange = static_cast<float>(realtime - b.changed);
    // Its own moments (offset by its handle), and a burst as its page turns (not a panel's: its numbers move every
    // second, and that is no page).
    layoutBoardBody(
        {.pos       = wt.pos,
         .right     = right,
         .up        = up,
         .n         = n,
         .halfW     = halfW,
         .halfH     = halfH,
         .pad       = pad,
         .charSize  = charSize,
         .textColor = b.panel ? gadget::panelBoardPhosphor() : boardText(b.greyed),
         .image     = b.panel       ? gadget::panelBoardTexture()
                      : b.width > 0 ? b.target.tex
                                    : 0,
         .imageSize = b.panel ? glm::vec3{worldtext::panelWidth, worldtext::panelHeight, 1.f}
                              : glm::vec3{static_cast<float>(b.width), static_cast<float>(b.height), 1.f},
         .turn = !b.panel && sinceChange >= 0.f && sinceChange < 0.3f ? 0.8f * za::sin(sinceChange / 0.3f * 3.14159265f) : 0.f,
         .seed      = 11.3 + 5.9 * static_cast<double>(index),
         .trueColor = b.panel});
    // Its control icons over the face, in front of it by its gap (the face is that far behind `pos`), once its image
    // (their room) is drawn (wuicrisp).
    if (!b.panel && b.width > 0 && b.target.tex && shownIcons.count > 0)
    {
        const glm::vec3 topLeft = wt.pos - right * (halfW + pad) + up * (halfH + pad);
        faceIcons(boardIcons, topLeft, right, up, charSize / 8.f, b.columns, b.rows, b.align, faceIconTint(boardText(), 1.f));
    }
}

// keycaps2 (his words 2026-12-05: "the rectangle is a bit too glowy"): a cap's stroke of `shade` (capRects': 1 the
// border's full weight) on a face: darker than the face, an engraved frame, so the CRT shader's glow (which comes
// from the bright strokes) leaves it quiet and the label inside keeps the text's own look.
[[nodiscard]] glm::vec3 capInk(const glm::vec3& face, float shade)
{
    return face * (1.f - 0.6f * za::min(1.f, shade * 1.6f));
}

// A board's image (a tip screen's too): `text` on the face, its lines aligned in `columns` and the page centred in
// `rows`, into `target` (made with mipmaps: the glow, and far away), boardPad font pixels round it.
void drawBoardImage(gfx::RenderTarget& target,
                    za::StringView     boardText,
                    int                columns,
                    int                rows,
                    Align              align,
                    const glm::vec3&   text,
                    const glm::vec3&   face,
                    const char*        name)
{
    const int width  = columns * 8 + boardPad * 2;
    const int height = rows * 8 + boardPad * 2;
    // Its virtual screen in font pixels: whole ones, so that the image's pixels fall on the font's.
    const float fit   = za::sqrt(boardTexels / static_cast<float>(width * height));
    const int   scale = za::clamp(static_cast<int>(fit), 2, 8);
    worldImageDraws++;
    if (!target.ensure(width * scale, height * scale, gfx::RenderTargetFormat{.mipmaps = true, .fboName = "vr canvas"}, name))
    {
        Con_Warning("VR: a board's framebuffer is incomplete (%s)\n", name);
        return;
    }
    gfx::begin2D(target, width, height);
    gfx::draw2D::fill(0.f, 0.f, static_cast<float>(width), static_cast<float>(height), face);
    gfx::draw2D::color(glm::vec4{text, 1.f});
    ctrlicons::layout(boardText, shownIcons); // (ctrlicons: each icon's room in the lines)
    splitLines(shownIcons.text);
    pageLines();
    const int top = pageTop(rows); // the page centred
    for (za::SizeT i = 0; i < textLines.size(); i++)
    {
        za::String& line = lineText;
        line             = textLines[i];
        const float x = static_cast<float>(boardPad) + 8.f * indent(align, static_cast<za::SizeT>(columns), line.size());
        gfx::draw2D::text(x, static_cast<float>(top + lineTops[i]), 8.f, line.cStr());
    }
    gfx::draw2D::color(glm::vec4{1.f});
    // keycaps: each key's cap round its label, a frame darker than the face (capInk: no glow of its own).
    for (int k = 0; k < shownIcons.capCount; k++)
    {
        const ctrlicons::Cap& cap = shownIcons.caps[k];
        if (cap.line >= static_cast<int>(textLines.size()))
        {
            continue;
        }
        const za::SizeT len = textLines[static_cast<za::SizeT>(cap.line)].size();
        const float x = static_cast<float>(boardPad) +
                        8.f * (indent(align, static_cast<za::SizeT>(columns), len) + static_cast<float>(cap.column));
        ctrlicons::CapRect r[ctrlicons::capRectCount];
        ctrlicons::capRects(x, static_cast<float>(top + lineTops[static_cast<za::SizeT>(cap.line)]), cap.columns, r);
        for (const ctrlicons::CapRect& c : r)
        {
            gfx::draw2D::fill(c.x, c.y, c.w, c.h, capInk(face, c.shade));
        }
    }
    // (ctrlicons: the icons' room left empty here: each icon is drawn over the face, faceIcons, not through the CRT
    // shader, whose glow blurred them; his VR note 2026-12-05, wuicrisp.)
    gfx::end2D();
}

// ctrlicons over a board's or tip's face (wuicrisp: as crisp as the text; the glyph's own mipmapped texture, no CRT glow
// or scanlines): the icons of the text laid out last (shownIcons, textLines), each where drawBoardImage leaves its room
// (at the left of it, a little taller than a character, centred on its line), as textured quads into `out`. `topLeft`:
// the face's top left corner (the image's), `right`, `up` its directions, `unitsPerPixel` world units a pixel of its
// virtual screen; `columns`, `rows`, `align` as the image was drawn; `tint` the icons' colour (alpha: how shown).
void faceIcons(za::Vector<OverlayIcon>& out,
               const glm::vec3&         topLeft,
               const glm::vec3&         right,
               const glm::vec3&         up,
               float                    unitsPerPixel,
               int                      columns,
               int                      rows,
               Align                    align,
               const glm::vec4&         tint)
{
    const int top = pageTop(rows); // (drawBoardImage's; lineTops: the text's pageLines)
    for (int k = 0; k < shownIcons.count; k++)
    {
        const ctrlicons::Icon& ic = shownIcons.icons[k];
        glm::vec4              uv;
        const gfx::Texture     tex = gfx::picTexture(ic.pic, uv);
        if (!tex || ic.line >= static_cast<int>(textLines.size()))
        {
            continue;
        }
        const za::SizeT len  = textLines[static_cast<za::SizeT>(ic.line)].size();
        const float     side = 8.f * (ic.tall ? tallIconSize : iconSize);
        const float x = static_cast<float>(boardPad) +
                        8.f * (indent(align, static_cast<za::SizeT>(columns), len) + static_cast<float>(ic.column)) + 0.4f;
        const float     y  = static_cast<float>(top + lineTops[static_cast<za::SizeT>(ic.line)]) - (side - 8.f) * 0.5f;
        const glm::vec3 tl = topLeft + right * (x * unitsPerPixel) - up * (y * unitsPerPixel);
        const glm::vec3 across = right * (side * unitsPerPixel), below = -up * (side * unitsPerPixel);
        OverlayIcon&    o = out.emplaceBack();
        o.texture         = tex;
        o.v[0]            = {tl, {uv.x, uv.y}, tint};
        o.v[1]            = {tl + across, {uv.z, uv.y}, tint};
        o.v[2]            = {tl + across + below, {uv.z, uv.w}, tint};
        o.v[3]            = o.v[0];
        o.v[4]            = o.v[2];
        o.v[5]            = {tl + below, {uv.x, uv.w}, tint};
        ctrlicons::stats().image++;
    }
}

// The icons' colour on a screen: the phosphor's, lit towards white as the text's strokes are (their cores whitened).
[[nodiscard]] glm::vec4 faceIconTint(const glm::vec3& phosphor, float alpha)
{
    constexpr float whitened = 0.5f;
    return {glm::mix(phosphor, glm::vec3{1.f}, whitened), alpha};
}

// The tip screens' images whose text or palette changed (renderScreens): each this frame's text in an image, the one
// holding it already or the one wanted least lately.
void renderTipImages()
{
    const fontstyle::Use font{fontstyle::Surface::World}; // (Screens > World Text Font)
    const glm::vec3      text = boardText(), face = boardFace();
    const glm::vec4      palette{vr_worldtext_hue.value, text.g, face.g, text.r};
    // (the font's style, and the control icons' controller: ctrlicons)
    const int style = fontstyle::generation(fontstyle::Surface::World) * 977 + static_cast<int>(ctrlicons::signature());
    for (za::SizeT i = 0; i < tipScreenCount; i++)
    {
        const TipScreen& t     = tipScreens[i];
        TipImage*        image = nullptr;
        for (TipImage& candidate : tipImages)
        {
            if (candidate.text == t.text && candidate.target.tex)
            {
                image = &candidate;
            }
        }
        if (!image)
        {
            image = &tipImages[0];
            for (TipImage& candidate : tipImages)
            {
                image = candidate.frame < image->frame ? &candidate : image;
            }
        }
        image->frame = host_framecount;
        if (image->target.tex && image->text == t.text && image->palette == palette && image->font == style)
        {
            continue;
        }
        ctrlicons::layout(t.text, shownIcons); // (ctrlicons: each icon's room in the lines)
        const za::SizeT columns = splitLines(shownIcons.text);
        const int       rows    = pageRows();
        drawBoardImage(image->target, t.text, static_cast<int>(columns), rows, Align::Centre, text, face, "tip screen");
        image->text    = t.text;
        image->palette = palette;
        image->font    = style;
        image->width   = static_cast<int>(columns) * 8 + boardPad * 2;
        image->height  = rows * 8 + boardPad * 2;
    }
}

// A tip screen's draws (once a frame, its cable facing the head's middle): its bezel, its face through the CRT shader
// (the plain face until its image is drawn: a frame), the boards' glow round it; and its cable, the same three, from
// well inside the screen to its point, ending in a spot.
void layoutTipScreen(const TipScreen& t)
{
    const glm::vec3& eye = t.eye;
    ctrlicons::layout(t.text, shownIcons); // (ctrlicons: each icon's room in the lines)
    const za::SizeT columns = splitLines(shownIcons.text);
    if (columns == 0 || t.alpha <= 0.f)
    {
        return;
    }
    if (tipDrawCount == tipDraws.size())
    {
        tipDraws.emplaceBack();
    }
    TipDraw& d = tipDraws[tipDrawCount++];
    d.seat     = t.seat;
    d.cableBezel.clear();
    d.cableFace.clear();
    d.bezel.clear();
    d.face.clear();
    d.glows.clear();
    d.cableGlows.clear();
    d.icons.clear();
    d.texture = 0;

    const glm::vec3  textColor = boardText();
    const glm::vec4  phosphor{textColor, t.alpha};
    const glm::vec4  bezelColor{0.1f, 0.1f, 0.11f, t.alpha};
    const float      glowK   = CLAMP(0.f, vr_screen_glow.value, 3.f);
    const int        tipRows = pageRows(); // (keycaps: its taller lines' room)
    const float      rows    = static_cast<float>(tipRows);
    const float      halfW   = t.charSize * static_cast<float>(columns) * 0.5f;
    const float      halfH   = t.charSize * rows * 0.5f;
    const float      pad     = t.charSize / 8.f * static_cast<float>(boardPad);
    const float      bezel   = t.charSize * 0.45f;
    const glm::vec3 &r = t.right, &u = t.up;
    const auto       rect = [&](za::Vector<gfx::Vertex>& out, float hw, float hh, const glm::vec4& color)
    {
        const glm::vec3   bl = t.pos - r * hw - u * hh, br = t.pos + r * hw - u * hh;
        const glm::vec3   tr = t.pos + r * hw + u * hh, tl = t.pos - r * hw + u * hh;
        const gfx::Vertex v[4] =
            {{bl, {0.f, 0.f}, color}, {br, {1.f, 0.f}, color}, {tr, {1.f, 1.f}, color}, {tl, {0.f, 1.f}, color}};
        for (const int i : {0, 1, 2, 0, 2, 3})
        {
            out.pushBack(v[i]);
        }
    };

    const TipImage* image = nullptr;
    for (const TipImage& candidate : tipImages)
    {
        if (candidate.text == t.text && candidate.target.tex && candidate.width > 0)
        {
            image = &candidate;
        }
    }
    const float crt = boardCrt() > 0.f ? boardCrt() : 1.f;
    if (image)
    {
        d.texture = image->target.tex;
        d.params  = {static_cast<float>(za::fmod(realtime, 1000.0)),
                     crt,
                     gadget::glitch(realtime + 23.7) * za::min(crt, 1.f),
                     gadget::textGlow()};
        d.size    = {static_cast<float>(image->width), static_cast<float>(image->height), 1.f};
    }

    // The screen: its bezel, its face (the plain face colour until the image is drawn), its glow.
    rect(d.bezel, halfW + pad + bezel, halfH + pad + bezel, bezelColor);
    rect(image ? d.face : d.bezel, halfW + pad, halfH + pad, image ? phosphor : glm::vec4{boardFace(), t.alpha});
    if (image && shownIcons.count > 0)
    {
        faceIcons(d.icons,
                  t.pos - r * (halfW + pad) + u * (halfH + pad),
                  r,
                  u,
                  t.charSize / 8.f,
                  static_cast<int>(columns),
                  tipRows,
                  Align::Centre,
                  faceIconTint(textColor, t.alpha));
    }
    if (glowK > 0.f)
    {
        glow({.centre   = t.pos,
              .right    = r,
              .up       = u,
              .halfSize = {halfW + pad, halfH + pad},
              .spread   = bezel + t.charSize * 0.8f,
              .color    = glm::vec4{textColor, 0.16f * glowK * t.alpha}},
             d.glows);
    }
    if (!t.line)
    {
        return;
    }

    // The cable: from inside the screen, halfway from its middle to where the way to the point leaves it, seen from the
    // eye (under the screen: the screen is drawn over its start), to the point.
    const glm::vec3 n       = glm::normalize(glm::cross(r, u));
    const glm::vec3 toPoint = t.lineTo - eye;
    const float     facing  = glm::dot(toPoint, n);
    const float     along   = za::abs(facing) > 1e-6f ? glm::dot(t.pos - eye, n) / facing : 0.f;
    if (along <= 0.f)
    {
        return; // the point is behind the eye, as the screen's plane goes
    }
    const glm::vec3 onPlane = eye + toPoint * along - t.pos;
    const float     dx = glm::dot(onPlane, r), dy = glm::dot(onPlane, u);
    const float     edgeW = halfW + pad + bezel, edgeH = halfH + pad + bezel;
    if (za::abs(dx) <= edgeW && za::abs(dy) <= edgeH)
    {
        return; // behind the screen
    }
    const float     k      = za::min(za::abs(dx) > 1e-4f ? edgeW / za::abs(dx) : 1e9f,
                                     za::abs(dy) > 1e-4f ? edgeH / za::abs(dy) : 1e9f);
    const glm::vec3 a      = t.pos + (r * dx + u * dy) * (k * 0.5f);
    const glm::vec3 b      = t.lineTo;
    const glm::vec3 way    = b - a;
    const float     length = glm::length(way);
    if (length < 1e-3f)
    {
        return;
    }
    const auto side = [&](const glm::vec3& p)
    {
        const glm::vec3 s   = glm::cross(way, eye - p);
        const float     len = glm::length(s);
        return len > 1e-6f ? s / len * (t.widthPerUnit * glm::distance(eye, p)) : glm::vec3{0.f};
    };
    const glm::vec3 sa = side(a), sb = side(b);
    // The face's texels: inside its padding (no text there), across the cable and along it.
    const float u0   = image ? 0.2f * static_cast<float>(boardPad) / static_cast<float>(image->width) : 0.f;
    const float u1   = image ? 0.8f * static_cast<float>(boardPad) / static_cast<float>(image->width) : 0.f;
    const float v0   = image ? 0.2f * static_cast<float>(boardPad) / static_cast<float>(image->height) : 0.f;
    const float v1   = image ? 0.8f * static_cast<float>(boardPad) / static_cast<float>(image->height) : 0.f;
    const auto  band = [&](za::Vector<gfx::Vertex>& out, float width, const glm::vec4& color)
    {
        const gfx::Vertex v[4] = {{a - sa * width, {u0, v0}, color},
                                  {b - sb * width, {u1, v0}, color},
                                  {b + sb * width, {u1, v1}, color},
                                  {a + sa * width, {u0, v1}, color}};
        for (const int i : {0, 1, 2, 0, 2, 3})
        {
            out.pushBack(v[i]);
        }
    };
    // A round spot at the point: eight sides, facing the eye.
    const auto spot = [&](za::Vector<gfx::Vertex>& out, float radius, const glm::vec4& color)
    {
        const glm::vec3 toEye = glm::normalize(eye - b);
        const glm::vec3 x     = glm::normalize(za::abs(toEye.z) < 0.9f ? glm::cross(toEye, glm::vec3{0.f, 0.f, 1.f})
                                                                       : glm::cross(toEye, glm::vec3{1.f, 0.f, 0.f}));
        const glm::vec3 y     = glm::cross(toEye, x);
        const float     rad   = radius * t.widthPerUnit * glm::distance(eye, b);
        const glm::vec2 mid{(u0 + u1) * 0.5f, (v0 + v1) * 0.5f};
        for (int i = 0; i < 8; i++)
        {
            const float a0 = static_cast<float>(i) * 0.785398f, a1 = static_cast<float>(i + 1) * 0.785398f;
            out.pushBack({b, mid, color});
            out.pushBack({b + (x * glm::cos(a0) + y * glm::sin(a0)) * rad, mid, color});
            out.pushBack({b + (x * glm::cos(a1) + y * glm::sin(a1)) * rad, mid, color});
        }
    };
    band(d.cableBezel, 2.f, bezelColor);
    spot(d.cableBezel, 3.6f, bezelColor);
    const glm::vec4 cableFace = image ? phosphor : glm::vec4{boardFace(), t.alpha};
    band(image ? d.cableFace : d.cableBezel, 1.f, cableFace);
    spot(image ? d.cableFace : d.cableBezel, 2.2f, cableFace);
    if (glowK > 0.f)
    {
        const float w = t.widthPerUnit * glm::distance(eye, (a + b) * 0.5f);
        glow({.centre   = (a + b) * 0.5f,
              .right    = way / length,
              .up       = glm::normalize(glm::cross(way / length, eye - (a + b) * 0.5f)),
              .halfSize = {length * 0.5f, w},
              .spread   = w * 3.f,
              .color    = glm::vec4{textColor, 0.16f * glowK * t.alpha}},
             d.cableGlows);
    }
}

// The boards' images whose text or palette changed (renderScreens).
void renderBoards()
{
    const fontstyle::Use font{fontstyle::Surface::World}; // (Screens > World Text Font)
    // A board of an earlier map that this one has not laid out (layoutBoard gives a board of this map's world texts
    // their generation; by model it was, but a game change reuses the models, NOTES.md vrfiringrange_2026-10-06_13-12-36): its
    // image freed (up to 8 MB of VRAM each, else held for the rest of the session by the most boards any map had), and
    // not drawn again (while the next map loads, the scene is not laid out: `wanted` is the last map's).
    for (Board& b : boards)
    {
        if (b.generation != worldtext::clientGeneration())
        {
            b.wanted = false;
            if (b.target.tex)
            {
                b.target.destroy();
            }
        }
    }
    // The panel boards' one image (the gadget's own drawing), whatever vr_worldtext_crt says: the look is the layout's.
    bool panelWanted = false;
    for (const Board& b : boards)
    {
        if (b.wanted && b.panel)
        {
            gadget::renderPanelBoard(b.text.cStr());
            panelWanted = true;
        }
    }
    if (!panelWanted)
    {
        gadget::releasePanelBoard();
    }
    if (boardCrt() <= 0.f)
    {
        return;
    }
    const glm::vec3 face = boardFace();
    // (the font's style, and the control icons' controller: ctrlicons)
    const int style = fontstyle::generation(fontstyle::Surface::World) * 977 + static_cast<int>(ctrlicons::signature());
    int       images = 0;
    for (Board& b : boards)
    {
        if (!b.wanted || b.columns == 0 || images++ >= maxBoardImages)
        {
            continue;
        }
        const int       width  = b.columns * 8 + boardPad * 2;
        const int       height = b.rows * 8 + boardPad * 2;
        const glm::vec3 text   = boardText(); // (a greyed one's image as any: its colour is the face's, layoutBoard)
        const glm::vec4 palette{vr_worldtext_hue.value, text.g, face.g, text.r};
        if (b.target.tex && b.drawn == b.text && b.drawnPalette == palette && b.drawnFont == style &&
            b.width == width && b.height == height)
        {
            continue;
        }

        drawBoardImage(b.target, b.text, b.columns, b.rows, b.align, text, face, "world text board");

        b.width        = width;
        b.height       = height;
        b.drawn        = b.text;
        b.drawnPalette = palette;
        b.drawnFont    = style;
    }
}

} // namespace

void drawTranslucent()
{
    gadget::drawHologram(); // the wrist gadget's game messages (vr_gadget.cpp)
    if (!(cl.protocolflags & PRFL_QUAKEVR) || builtFrame != host_framecount ||
        (floating.empty() && glows.empty() && screenGlows.empty() && boardIcons.empty()))
    {
        return;
    }
    const glm::mat4 viewProjection = gfx::sceneViewProjection();
    for (const OverlayIcon& o : boardIcons) // (ctrlicons over the boards' faces: each its glyph's mipmapped texture)
    {
        gfx::draw(za::Span<const gfx::Vertex>{o.v, 6},
                  viewProjection,
                  {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Alpha, .depthTest = true, .depthWrite = false},
                  o.texture);
    }
    if (!glows.empty())
    {
        gfx::draw(glows,
                  viewProjection,
                  {.shade = gfx::Shade::SoftEdge, .blend = gfx::Blend::Additive, .depthTest = true, .depthWrite = false});
    }
    if (!screenGlows.empty())
    {
        gfx::draw(screenGlows,
                  viewProjection,
                  {.shade        = gfx::Shade::SoftEdge,
                   .blend        = gfx::Blend::Additive,
                   .depthTest    = true,
                   .depthWrite   = false,
                   .flatModelFov = true});
    }
    if (!floating.empty())
    {
        const fontstyle::Use font{fontstyle::Surface::World};
        gfx::draw(floating,
                  viewProjection,
                  {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Alpha, .depthTest = true, .depthWrite = false},
                  gfx::fontTexture());
    }
}

namespace
{
// The current seat's tips laid out again at `place` of the scene camera's view (drawTipScreens).
[[nodiscard]] glm::vec4 placeTipScreens(const TipPlace& place, const glm::mat4& viewProjection)
{
    constexpr float distance = 32.f; // (any: not depth tested, and all sizes are shares of the view)
    glm::vec3       eye, right, up;
    gfx::sceneCamera(eye, right, up);
    const glm::vec3 forward = glm::cross(up, right);
    // The view's half extents at that distance: the projection's rows' lengths are 1 / tan of its half angles.
    const auto row = [&](int r)
    { return glm::length(glm::vec3{viewProjection[0][r], viewProjection[1][r], viewProjection[2][r]}); };
    const float w     = row(3);
    const float halfX = distance * w / za::max(row(0), 1e-6f), halfY = distance * w / za::max(row(1), 1e-6f);
    bool        first = true;
    glm::vec4   at{0.f};
    for (za::SizeT i = 0; i < tipScreenCount; i++)
    {
        TipScreen t = tipScreens[i];
        if (t.seat != CL_SeatIndex())
        {
            continue;
        }
        if (za::exchange(first, false))
        {
            tipDrawCount = 0; // (only one seat has tips: vr_tips.cpp)
        }
        ctrlicons::layout(t.text, shownIcons);
        // (both with the padding and the bezel of layoutTipScreen, in characters)
        const float edge    = 2.f * (static_cast<float>(boardPad) / 8.f + 0.45f);
        const float columns = static_cast<float>(splitLines(shownIcons.text)) + edge;
        const float rows    = static_cast<float>(pageRows()) + edge;
        // Its angle of view as queued, as the same share of the view's height whatever the FOV (75%: 73.7 degrees').
        const float angle = t.charSize / za::max(glm::distance(t.eye, t.pos), 1e-3f);
        t.charSize        = za::min(za::min(angle * halfY / 0.75f * place.size, 2.f * halfX * place.widest / columns),
                                    2.f * halfY * za::max(place.bottom - place.top, 0.05f) / rows);
        const float tall = t.charSize * rows / (2.f * halfY), wide = t.charSize * columns / (2.f * halfX);
        t.pos   = eye + forward * distance + up * (halfY * (1.f - 2.f * place.top - tall));
        t.right = right;
        t.up    = up;
        t.eye   = eye;
        layoutTipScreen(t);
        at = {0.5f - wide * 0.5f, place.top, 0.5f + wide * 0.5f, place.top + tall};
    }
    return at;
}
} // namespace

glm::vec4 drawTipScreens(const TipPlace* place)
{
    glm::vec4 at{0.f};
    if (builtFrame != host_framecount || tipScreenCount == 0)
    {
        return at;
    }
    const glm::mat4 viewProjection = gfx::sceneViewProjection();
    if (place)
    {
        at = placeTipScreens(*place, viewProjection);
    }
    // The tips' screens: each one's cable, then the screen over the cable's start.
    const gfx::State color{.shade = gfx::Shade::Color, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false};
    const gfx::State glowState{.shade      = gfx::Shade::SoftEdge,
                               .blend      = gfx::Blend::Additive,
                               .depthTest  = false,
                               .depthWrite = false};
    for (za::SizeT i = 0; i < tipDrawCount; i++)
    {
        const TipDraw& d = tipDraws[i];
        if (d.seat != CL_SeatIndex())
        {
            continue; // (splitscreen: its own seat's view alone)
        }
        const gfx::State face{.shade      = gfx::Shade::Screen,
                              .blend      = gfx::Blend::Alpha,
                              .depthTest  = false,
                              .depthWrite = false,
                              .params     = d.params,
                              .screen     = d.size};
        gfx::draw(d.cableBezel, viewProjection, color);
        if (d.texture && !d.cableFace.empty())
        {
            gfx::draw(d.cableFace, viewProjection, face, d.texture);
        }
        gfx::draw(d.cableGlows, viewProjection, glowState);
        gfx::draw(d.bezel, viewProjection, color);
        if (d.texture && !d.face.empty())
        {
            gfx::draw(d.face, viewProjection, face, d.texture);
            for (const OverlayIcon& o : d.icons) // (ctrlicons over its face: faceIcons)
            {
                gfx::draw(za::Span<const gfx::Vertex>{o.v, 6},
                          viewProjection,
                          {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false},
                          o.texture);
            }
        }
        gfx::draw(d.glows, viewProjection, glowState);
    }
    return at;
}

void drawOverlay()
{
    if (!(cl.protocolflags & PRFL_QUAKEVR) || builtFrame != host_framecount ||
        (logText.empty() && wristLogText.empty() && tipDrawCount == 0 && backings.empty()))
    {
        return;
    }
    const glm::mat4 viewProjection = gfx::sceneViewProjection();
    gfx::draw(backings,
              viewProjection,
              {.shade = gfx::Shade::Color, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false});
    {
        const fontstyle::Use font{fontstyle::Surface::World}; // the tools' hints
        gfx::draw(logText,
                  viewProjection,
                  {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false},
                  gfx::fontTexture());
    }
    for (const OverlayIcon& o : overlayIcons) // (ctrlicons: each its own glyph's texture)
    {
        gfx::draw(za::Span<const gfx::Vertex>{o.v, 6},
                  viewProjection,
                  {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false},
                  o.texture);
    }
    if (!wristLogText.empty())
    {
        const fontstyle::Use font{fontstyle::Surface::Gadget}; // the wrist log
        gfx::draw(wristLogText,
                  viewProjection,
                  {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false},
                  gfx::fontTexture());
    }
    drawTipScreens();
}

void queue(za::StringView            text,
           const glm::vec3&          pos,
           const glm::vec3&          angles,
           Align                     align,
           float                     scale,
           bool                      screen,
           const glm::vec3*          tint,
           const screenstyle::Style* style,
           const Glyphs&             glyphs)
{
    Queued& q = nextQueued();
    q.text    = text;
    q.pos     = pos;
    q.angles  = angles;
    q.align   = align;
    q.scale   = scale;
    q.screen  = screen;
    q.tinted  = tint != nullptr;
    q.tint    = tint ? *tint : glm::vec3{1.f};
    q.style   = style;
    q.glyphs  = {CLAMP(0.05f, glyphs.size, 20.f),
                 glm::clamp(glyphs.shift, glm::vec2{-2.f}, glm::vec2{2.f}),
                 CLAMP(0.1f, glyphs.restSize, 4.f),
                 CLAMP(0.f, glyphs.restBright, 1.f),
                 glm::clamp(glyphs.fillCols, glm::vec2{0.f}, glm::vec2{16.f}),
                 CLAMP(0.1f, glyphs.fill, 4.f),
                 CLAMP(0.f, glyphs.fillMargin, 0.4f),
                 style && style->fillMax > 0.f ? CLAMP(0.1f, style->fillMax, 4.f) : 0.f};
    q.overlay = false;
    q.bars.clear();
    builtFrame = -1;
}

void queueOverlayImpl(za::StringView             text,
                      const glm::vec3&           pos,
                      const glm::vec3&           angles,
                      float                      scale,
                      za::Span<const OverlayBar> bars,
                      float                      backing,
                      const glm::vec3*           tint)
{
    Queued& q = nextQueued();
    q.text    = text;
    q.pos     = pos;
    q.angles  = angles;
    q.align   = Align::Centre;
    q.scale   = scale;
    q.screen  = false;
    q.tinted  = tint != nullptr;
    q.tint    = tint ? *tint : glm::vec3{1.f};
    q.glyphs  = {};
    q.overlay = true;
    q.shape   = false;
    q.bars.assignRange(bars.begin(), bars.end());
    q.backing  = backing;
    builtFrame = -1;
}

void queueOverlayShape(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& d, const glm::vec4& color)
{
    Queued& q    = nextQueued();
    q.text       = za::StringView{};
    q.screen     = false;
    q.tinted     = false;
    q.overlay    = true;
    q.shape      = true;
    q.corners[0] = a;
    q.corners[1] = b;
    q.corners[2] = c;
    q.corners[3] = d;
    q.shapeColor = color;
    q.bars.clear();
    builtFrame = -1;
}

void queueOverlayScreen(
    za::StringView   text,
    const glm::vec3& pos,
    const glm::vec3& right,
    const glm::vec3& up,
    float            charSize,
    float            alpha,
    const glm::vec3& eye,
    const glm::vec3* lineTo,
    float            widthPerUnit)
{
    if (tipScreenCount == tipScreens.size())
    {
        tipScreens.emplaceBack();
    }
    TipScreen& t   = tipScreens[tipScreenCount++];
    t.seat         = CL_SeatIndex();
    t.text         = text;
    t.pos          = pos;
    t.right        = right;
    t.up           = up;
    t.charSize     = charSize;
    t.alpha        = alpha;
    t.eye          = eye;
    t.line         = lineTo != nullptr;
    t.lineTo       = lineTo ? *lineTo : glm::vec3{0.f};
    t.widthPerUnit = widthPerUnit;
    builtFrame     = -1;
}


void queueImageBoard(qvk_tex           image,
                     const glm::ivec2& pixels,
                     const glm::vec3&  pos,
                     const glm::vec3&  right,
                     const glm::vec3&  up,
                     const glm::vec2&  halfSize,
                     float             frame)
{
    if (!image || pixels.x <= 0 || pixels.y <= 0)
    {
        return;
    }
    if (imageBoardCount >= imageBoards.size())
    {
        imageBoards.resize(imageBoardCount + 1);
    }
    imageBoards[imageBoardCount++] =
        {.image = image, .pixels = pixels, .pos = pos, .right = right, .up = up, .halfSize = halfSize, .frame = frame};
}

const glm::mat4* otherScreenMotion(int index, const glm::mat4& now, const void* key)
{
    return index < 0 ? nullptr : screenMotion(static_cast<int>(ownScreenMotions) + index, now, key, maxScreenMotions);
}

void clear()
{
    oneusescreen::clear();
    imageBoardCount = 0;
    queuedCount     = 0;
    tipScreenCount  = 0;
    builtFrame      = -1;
}

void renderScreens()
{
    liveStep(); // (vr_fontstyle_live_test: last frame's images counted, before this frame's)
    renderBoards();
    renderTipImages();
    const fontstyle::Use font{fontstyle::Surface::Ammo}; // the ammo screens (Screens > Ammo Screen Font)
    if (screenCrt() <= 0.f)
    {
        return;
    }

    // First the screens whose text an image shows (kept, shared), then the others into the images left.
    const ScreenLook                 plainLook = screenLook(); // (a tinted screen's text: its own, vr_ammo_color_warn)
    const int                        pad       = screenPad();
    za::Array<int, maxScreenImages>& byOrder   = screenSlots.byOrder;
    int                              count     = 0;
    for (const Queued& q : queuedTexts())
    {
        if (!q.screen)
        {
            continue;
        }
        if (count >= maxScreenImages)
        {
            break;
        }
        const int at                        = count++;
        byOrder[static_cast<za::SizeT>(at)] = -1;
        const za::SizeT columns             = splitLines(q.text);
        if (columns == 0)
        {
            continue;
        }
        const ScreenLook look = q.tinted ? screenLook(&q.tint) : plainLook;
        const ScreenFit  sf   = screenFit(q.glyphs, pad, styledOpening(q.style));
        const int        slot = findScreenImage(q.text, static_cast<int>(q.align), look, sf.fit, q.glyphs, sf.fill);
        if (slot >= 0)
        {
            if (screenImages[static_cast<za::SizeT>(slot)].frame == host_framecount)
            {
                screenSlots.shared++;
            }
            screenImages[static_cast<za::SizeT>(slot)].frame = host_framecount;
            byOrder[static_cast<za::SizeT>(at)]              = slot;
        }
    }
    for (int i = count; i < maxScreenImages; i++)
    {
        byOrder[static_cast<za::SizeT>(i)] = -1;
    }

    int index = 0;
    for (const Queued& q : queuedTexts())
    {
        if (!q.screen)
        {
            continue;
        }
        if (index >= count)
        {
            break;
        }
        const int at = index++;
        if (byOrder[static_cast<za::SizeT>(at)] >= 0)
        {
            continue; // (shown already)
        }
        const za::SizeT longest = splitLines(q.text);
        if (longest == 0)
        {
            continue;
        }
        // Its virtual screen of font pixels (a housing's opening: its shape, the text centred in it).
        const glm::vec2 block  = textBlock(q.glyphs); // at the font's size
        const ScreenFit sf     = screenFit(q.glyphs, pad, styledOpening(q.style));
        const float     fill   = sf.fill;
        const ImageFit& fit    = sf.fit;
        const int       width  = fit.width;
        const int       height = fit.height;
        const int textLeft = (width - static_cast<int>(ZA_MATH_CEILF(sf.block.x))) / 2; // (whole font pixels, as the font's)
        const int textTop = (height - static_cast<int>(ZA_MATH_CEILF(sf.block.y))) / 2;
        // Shown since an earlier screen of this frame drew it (two screens with one new text)?
        const ScreenLook look = q.tinted ? screenLook(&q.tint) : plainLook;
        int              slot = findScreenImage(q.text, static_cast<int>(q.align), look, fit, q.glyphs, fill);
        if (slot >= 0)
        {
            screenSlots.shared++;
            byOrder[static_cast<za::SizeT>(at)] = slot;
            continue;
        }
        // The image unused the longest: one of this size first (drawn again, not made again), else any.
        int sameSize = -1, oldest = -1;
        for (int i = 0; i < maxScreenImages; i++)
        {
            const ScreenImage& image = screenImages[static_cast<za::SizeT>(i)];
            if (image.frame == host_framecount)
            {
                continue;
            }
            if (image.target.tex && image.target.width == width * screenScale &&
                image.target.height == height * screenScale &&
                (sameSize < 0 || image.frame < screenImages[static_cast<za::SizeT>(sameSize)].frame))
            {
                sameSize = i;
            }
            if (oldest < 0 || image.frame < screenImages[static_cast<za::SizeT>(oldest)].frame)
            {
                oldest = i;
            }
        }
        slot = sameSize >= 0 ? sameSize : oldest;
        if (slot < 0)
        {
            continue;
        }
        byOrder[static_cast<za::SizeT>(at)] = slot;
        ScreenImage& image                  = screenImages[static_cast<za::SizeT>(slot)];
        image.width                         = width;
        image.height                        = height;
        image.frame                         = host_framecount;

        // Its face and its text, in the screen's colours (the CRT shader makes it one phosphor colour again). Its text
        // whitened (vr_ammo_screen_text_white): in its own colours, the text in the brightened font, the face as the
        // shader would have lit it (screenFaceLit).
        image.trueColor   = look.trueColor;
        image.drawn       = q.text;
        image.drawnAlign  = static_cast<int>(q.align);
        image.drawnFace   = look.face;
        image.drawnText   = look.text;
        image.drawnFont   = look.font;
        image.drawnGlyphs = glyphsKey(q.glyphs);
        image.drawnRest   = {q.glyphs.restSize, q.glyphs.restBright, fill};
        screenSlots.draws++;
        static constexpr const char* names[maxScreenImages] =
            {"ammo screen 1",  "ammo screen 2",  "ammo screen 3",  "ammo screen 4",  "ammo screen 5",  "ammo screen 6",
             "ammo screen 7",  "ammo screen 8",  "ammo screen 9",  "ammo screen 10", "ammo screen 11", "ammo screen 12",
             "ammo screen 13", "ammo screen 14", "ammo screen 15", "ammo screen 16", "ammo screen 17", "ammo screen 18",
             "ammo screen 19", "ammo screen 20", "ammo screen 21", "ammo screen 22", "ammo screen 23", "ammo screen 24",
             "ammo screen 25", "ammo screen 26", "ammo screen 27", "ammo screen 28", "ammo screen 29", "ammo screen 30",
             "ammo screen 31", "ammo screen 32", "ammo screen 33", "ammo screen 34", "ammo screen 35", "ammo screen 36",
             "ammo screen 37", "ammo screen 38", "ammo screen 39", "ammo screen 40", "ammo screen 41", "ammo screen 42",
             "ammo screen 43", "ammo screen 44", "ammo screen 45", "ammo screen 46", "ammo screen 47", "ammo screen 48",
             "ammo screen 49", "ammo screen 50", "ammo screen 51", "ammo screen 52", "ammo screen 53", "ammo screen 54",
             "ammo screen 55", "ammo screen 56", "ammo screen 57", "ammo screen 58", "ammo screen 59", "ammo screen 60",
             "ammo screen 61", "ammo screen 62", "ammo screen 63", "ammo screen 64"};
        if (!image.target.ensure(image.width * screenScale,
                                 image.height * screenScale,
                                 gfx::RenderTargetFormat{.mipmaps = true, .fboName = "vr canvas"},
                                 names[slot])) // mipmaps: the glow
        {
            Con_Warning("VR: an ammo screen's framebuffer is incomplete\n");
            continue;
        }
        gfx::begin2D(image.target, image.width, image.height);
        gfx::draw2D::fill(0.f, 0.f, static_cast<float>(image.width), static_cast<float>(image.height), look.face);
        gfx::draw2D::color(glm::vec4{look.text, 1.f});
        gadget::useBrightFont(look.trueColor);
        // The text's own size and shift on the glass (queue's `glyphs`: the block kept centred where it was, moved by
        // shares of the image, which is the glass; what falls past its edges is cut off). At 1 and 0 the old places.
        // Its lines after the first (queue's `glyphs`: an ammo screen's total) their own size, and dimmer: their colour
        // that share of the way from the face to the text's.
        // (Grown to fill a housing's glass: `fill`, fillSize.)
        const float g    = q.glyphs.size * fill;
        const float left = static_cast<float>(textLeft) + 0.5f * (ZA_MATH_CEILF(sf.block.x) - block.x * g) +
                           q.glyphs.shift.x * static_cast<float>(width);
        const float top  = static_cast<float>(textTop) + 0.5f * (ZA_MATH_CEILF(sf.block.y) - block.y * g) -
                           q.glyphs.shift.y * static_cast<float>(height);
        float       y    = top;
        for (za::SizeT i = 0; i < textLines.size(); i++)
        {
            za::String& line = lineText;
            line             = textLines[i];
            const float s    = lineSize(q.glyphs, i);
            if (i == 1)
            {
                gfx::draw2D::color(glm::vec4{glm::mix(look.face, look.text, q.glyphs.restBright), 1.f});
            }
            gfx::draw2D::text(left + g * lineLeft(q.align, block, q.glyphs, i), y, 8.f * g * s, line.cStr());
            y += 8.f * g * s;
        }
        gadget::useBrightFont(false);
        gfx::draw2D::color(glm::vec4{1.f});
        gfx::end2D();
    }
}

// ---- vr_fontstyle_live_test: a font style change draws the cached text images again once, on the next frame ----

namespace
{

// Stepped once a frame (renderScreens): the scene settles (the boards', the ammo screens' and the hologram's images
// drawn, then none for a few frames); then each surface's outline and then its shadow is changed: the next frame that
// surface's images are drawn again (the others' not), the frame after none is.
constexpr fontstyle::Surface liveSurfaces[3] = {fontstyle::Surface::World, fontstyle::Surface::Ammo, fontstyle::Surface::Gadget};
constexpr const char* liveNames[3] = {"world text", "ammo screen", "gadget"};
constexpr int         liveChanges  = 6;    // each surface's outline, then its shadow
constexpr int         liveQuiet    = 3;    // frames without a draw: settled
constexpr int         liveGiveUp   = 3000; // frames (a safety net: FAIL "timed out")
struct LiveCounts
{
    int images[3]{}; // liveSurfaces' images drawn so far
};
struct LiveTest
{
    bool running{false};
    bool messaged{false}; // the hologram's message asked for (once in the game)
    int  frames{0};
    int  quiet{0};
    int  step{0}; // 0: settling; 2c + 1: change c made, its redraw checked next; 2c + 2: checking that none follows
    LiveCounts     counts;
    float          restore[liveChanges]{};
    testkit::Tally tally;
};
LiveTest liveTest;

[[nodiscard]] LiveCounts liveCounts()
{
    return {{worldImageDraws, screenSlots.draws, gadget::imageDrawCount()}};
}

[[nodiscard]] bool sameCounts(const LiveCounts& a, const LiveCounts& b)
{
    return a.images[0] == b.images[0] && a.images[1] == b.images[1] && a.images[2] == b.images[2];
}

[[nodiscard]] cvar_t* liveCvar(int change)
{
    const fontstyle::SurfaceCvars& c = fontstyle::cvars(liveSurfaces[change / 2]);
    return change % 2 ? c.shadowOpacity : c.outline;
}

void liveFinish(const char* failure)
{
    LiveTest& t = liveTest;
    if (failure)
    {
        t.tally.check(false, "fontstyle live test", failure);
    }
    for (int c = 0; c < liveChanges; c++)
    {
        Cvar_SetValueQuick(liveCvar(c), t.restore[c]);
    }
    t.running = false;
    t.tally.verdict("fontstyle live test");
}

void liveStep()
{
    LiveTest& t = liveTest;
    if (!t.running)
    {
        return;
    }
    if (++t.frames > liveGiveUp)
    {
        liveFinish("timed out (no board, ammo screen or hologram image drawn, or they never stopped being drawn)");
        return;
    }
    const LiveCounts now  = liveCounts();
    int              next = 0; // the change to make now
    if (t.step == 0)
    {
        if (!t.messaged && cls.signon == SIGNONS)
        {
            Cbuf_AddText("vr_message_test center Font style test\n"); // (the hologram's image)
            t.messaged = true;
        }
        t.quiet  = sameCounts(now, t.counts) ? t.quiet + 1 : 0;
        t.counts = now;
        if (t.quiet < liveQuiet || now.images[0] == 0 || now.images[1] == 0 || now.images[2] == 0)
        {
            return;
        }
    }
    else
    {
        const int         change  = (t.step - 1) / 2;
        const int         surface = change / 2;
        const char* const setting = change % 2 ? "shadow" : "outline";
        if (t.step % 2 == 1)
        {
            for (int k = 0; k < 3; k++)
            {
                const bool redrawn = now.images[k] > t.counts.images[k];
                t.tally.check(redrawn == (k == surface),
                              "fontstyle live test",
                              va("%s %s changed: the %s images %s",
                                 liveNames[surface],
                                 setting,
                                 liveNames[k],
                                 redrawn ? "drawn again" : "not drawn again"));
            }
            Con_Printf("fontstyle live test: %s %s changed: images drawn %d %d %d (world, ammo, gadget)\n",
                       liveNames[surface],
                       setting,
                       now.images[0] - t.counts.images[0],
                       now.images[1] - t.counts.images[1],
                       now.images[2] - t.counts.images[2]);
            t.counts = now;
            t.step++;
            return;
        }
        t.tally.check(sameCounts(now, t.counts),
                      "fontstyle live test",
                      va("%s %s changed: images drawn again the frame after", liveNames[surface], setting));
        t.counts = now;
        next     = change + 1;
        if (next == liveChanges)
        {
            liveFinish(nullptr);
            return;
        }
    }
    cvar_t* const v = liveCvar(next);
    Cvar_SetValueQuick(v, v->value > 0.5f ? 0.25f : 1.f);
    t.step = 2 * next + 1;
}

void liveTestCommand()
{
    liveTest         = LiveTest{};
    liveTest.running = true;
    liveTest.counts  = liveCounts();
    for (int c = 0; c < liveChanges; c++)
    {
        liveTest.restore[c] = liveCvar(c)->value;
    }
    Con_Printf("fontstyle live test: started (the scene's boards, ammo screens and hologram settle first)\n");
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_fontstyle_live_test", liveTestCommand);
}

int passScreens(const int seat, const glm::vec3*& pos, const za::U32*& hash)
{
    const PassScreens& p = passShown[CLAMP(0, seat, MAX_SPLITSEATS - 1)];
    pos                  = p.pos;
    hash                 = p.hash;
    return p.count;
}

void screenStats(int& draws, int& shared)
{
    draws  = screenSlots.draws;
    shared = screenSlots.shared;
}

// Texts queued this frame and map text boards held (vr_memstats).
void counts(int& queuedTexts, int& boardCount)
{
    queuedTexts = static_cast<int>(queuedCount);
    boardCount  = static_cast<int>(boards.size());
}

} // namespace qvr::text3d

extern "C" void VR_DrawSceneOpaque()
{
    QVR_GPU_PROFILE("vr opaque (text3d)");
    using namespace qvr;
    using namespace qvr::text3d;

    if (!stereo::isStill()) // (a place's picture, vr_gatepicture.cpp: nothing of the player's)
    {
        gadget::drawScreen(); // the wrist gadget's screen (vr_gadget.cpp)
        lighterpose::drawOpaque();
        flashlight::drawOpaque(); // the flashlight's cord (vr_flashlight.cpp)
        chainsaw::drawOpaque();   // the chainsaw's starter cord and its handle in the hand (vr_chainsaw.cpp)
        adtank::drawOpaque();     // AD support: the flamethrowers' fuel tank and hose (vr_adtank.cpp)
        magholster::drawOpaque(); // the magnetic holsters' chains (vr_magholster.cpp)
    }
    seat::withLocalSeat(CL_SeatIndex(),
                        [](const SeatCtx& ctx)
    {
        if (!stereo::isStill())
        {
            cellcord::drawOpaque(ctx); // the cell cords (vr_cellcord.cpp)
        }
        flail::drawOpaque(ctx); // AD support: the death sergeant's flail's chain (vr_flail.cpp)
    });
    dynamite::drawOpaque();  // braided cords on carried and thrown props
    rope::drawOpaque();      // the grappling hook's ropes (vr_rope.cpp)
    climbrope::drawOpaque(); // the climbable ropes and chains (vr_climbrope.cpp)
    ladders::drawOpaque();   // the toolgun's ladders (vr_ladders.cpp)
    grass::draw();           // procedural 3D grass & underwater kelp (vr_grass.cpp)
    {
        QVR_TRACY_SCOPE(zoneMoss, "vr moss frame"); // (profiling builds, perf2: its stream and update too)
        QVR_PROFILE("moss frame");                  // (burncost: the profile's "moss" row: its stream, burns and draws)
        ambmoss::draw(); // hanging moss and roots under ledges and ceilings (vr_amb_moss.cpp)
    }
    if (const auto* localMap = mapui::local())
        localMap->drawCheck(
            CL_SeatIndex()); // vr_toolgun_permanent_loadtest: the permanent entities in this frame (vr_permanent.cpp)

    if (!(cl.protocolflags & PRFL_QUAKEVR))
    {
        return;
    }

    decals::draw();
    carvedtext::draw();  // the signs' cut letters (vr_carvedtext.cpp)
    shootlights::draw(); // the shot-out lamps dark, the hit ones flickering (vr_shootlights_client.cpp)
    {
        QVR_TRACY_SCOPE(zoneShadows, "text3d shadows"); // (profiling builds, perf2)
        shadows::draw();
    }

    // Billboards and facing tests belong to this camera, including portal views.
    // Reusing the first portal camera here mirrors text in the main eye view.
    {
        QVR_TRACY_SCOPE(zoneLayout, "text3d layout"); // (profiling builds: the boards, texts and log laid out)
        builtFrame = host_framecount;
        setViewPlanes(gfx::sceneViewProjection()); // the boards' cull (layoutBoard)
        vertices.clear();
        screenGlyphs.clear();
        screenInkGlyphs.clear();
        panels.clear();
        screenPanels.clear();
        screenGlows.clear();
        floating.clear();
        backings.clear();
        logText.clear();
        overlayIcons.clear();
        boardIcons.clear();
        wristLogText.clear();
        glows.clear();
        screenQuads.clear();
        screenParts.clear();
        screenCount = 0;
        if (!stereo::isStill() && gadget::screenGlow(gadgetGlow))
        {
            glow(gadgetGlow, screenGlows);
        }
        for (Board& b : boards)
        {
            b.wanted = false;
        }
        const za::Vector<worldtext::WorldText>& worldTexts = worldtext::clientTexts();
        for (za::SizeT i = 0; i < worldTexts.size(); i++)
        {
            const worldtext::WorldText& wt = worldTexts[i];
            if (wt.look != worldtext::Look::Screen)
            {
                continue; // (cut into the wall: carvedtext::draw)
            }
            if (boardCrt() > 0.f || worldtext::isPanel(wt.text.cStr()))
            {
                layoutBoard(i, wt);
            }
            else
            {
                ctrlicons::plain(wt.text, plainText); // (ctrlicons: the plain text has no icons)
                const glm::vec3 grey{0.35f};
                layout(plainText, wt.pos, wt.angles, static_cast<Align>(wt.hAlign), wt.scale, false, wt.greyed ? &grey : nullptr);
            }
        }
        for (za::SizeT i = 0; i < imageBoardCount; i++) // (the menu panels in the world: queueImageBoard)
        {
            const ImageBoard& ib = imageBoards[i];
            const glm::vec3   n  = glm::normalize(glm::cross(ib.right, ib.up));
            layoutBoardBody(
                {.pos       = ib.pos,
                 .right     = ib.right,
                 .up        = ib.up,
                 .n         = n,
                 .halfW     = ib.halfSize.x,
                 .halfH     = ib.halfSize.y,
                 .pad       = 0.f,
                 .charSize  = ib.frame,
                 .textColor = boardText(),
                 .image     = ib.image,
                 .imageSize = glm::vec3{static_cast<float>(ib.pixels.x), static_cast<float>(ib.pixels.y), 1.f},
                 .turn      = 0.f,
                 .seed      = 23.7 + 7.1 * static_cast<double>(i),
                 .trueColor = false,
                 .panel     = true});
        }
        if (!portals::viewing())
        {
            const int    seat  = CL_SeatIndex();
            PassScreens& shown = passShown[CLAMP(0, seat, MAX_SPLITSEATS - 1)];
            shown.count        = 0;
            for (const Queued& q : queuedTexts())
            {
                if (q.seat == seat && q.screen && !q.overlay && shown.count < maxPassScreens)
                {
                    za::U32 h = 2166136261u; // (FNV-1a)
                    for (const char c : q.text)
                    {
                        h = (h ^ static_cast<unsigned char>(c)) * 16777619u;
                    }
                    shown.pos[shown.count]    = q.pos;
                    shown.hash[shown.count++] = h;
                }
                if (q.seat != seat)
                {
                    // split13: another seat's (its ammo screens on its guns): not in this seat's view. (Counted: a
                    // screen's index is its place among all the frame's, renderScreens' byOrder.)
                    screenCount += q.screen ? 1 : 0;
                    continue;
                }
                if (q.overlay)
                {
                    layoutOverlay(q);
                }
                else
                {
                    layout(q.text, q.pos, q.angles, q.align, q.scale, q.screen, q.tinted ? &q.tint : nullptr, q.style, q.glyphs);
                }
            }
        }

        // Facing the first view drawn this frame (the eyes are a few centimetres apart).
        glm::vec3 eye, right, up;
        gfx::sceneCamera(eye, right, up);
        for (const worldtext::FloatText& ft : worldtext::clientFloatTexts(cl.time))
        {
            layoutFloating(ft, cl.time, eye, right, up);
        }
        if (!portals::viewing() && gadget::log(wristLog))
        {
            layoutLog(wristLog, eye, right, up);
        }
        tipDrawCount = 0;
        for (za::SizeT i = 0; i < tipScreenCount; i++)
        {
            layoutTipScreen(tipScreens[i]);
        }
    }

    const glm::mat4 viewProjection = gfx::sceneViewProjection();
    QVR_TRACY_SCOPE(zoneDraws, "text3d draws"); // (profiling builds, deeppc)
    gfx::draw(panels,
              viewProjection,
              {.shade = gfx::Shade::Color, .blend = gfx::Blend::Opaque, .depthTest = true, .depthWrite = true});
    // (the screens' parts each with its own motion: drawByScreen)
    drawByScreen(screenPanels,
                 viewProjection,
                 {.shade = gfx::Shade::Color, .blend = gfx::Blend::Opaque, .depthTest = true, .depthWrite = true, .flatModelFov = true},
                 0,
                 [](const ScreenParts& p) -> const za::SizeT* { return p.panels; });
    if (!portals::viewing())
    {
        oneusescreen::drawOpaque(viewProjection); // the one-use guns' screens and bezels (vr_oneusescreen.cpp)
    }
    {
        const fontstyle::Use font{fontstyle::Surface::World};
        gfx::draw(vertices,
                  viewProjection,
                  {.shade = gfx::Shade::TextureCutout, .blend = gfx::Blend::Opaque, .depthTest = true, .depthWrite = true},
                  gfx::fontTexture());
    }
    const fontstyle::Use ammoFont{fontstyle::Surface::Ammo}; // the ammo screens' glyphs
    if (!screenInkGlyphs.empty())
    {
        drawByScreen(screenInkGlyphs,
                     viewProjection,
                     {.shade        = gfx::Shade::TextureCutout,
                      .blend        = gfx::Blend::Opaque,
                      .depthTest    = true,
                      .depthWrite   = true,
                      .flatModelFov = true},
                     gfx::fontTexture(),
                     [](const ScreenParts& p) -> const za::SizeT*
        { return p.glyphBatch == &screenInkGlyphs ? p.glyphs : nullptr; });
    }
    if (!screenGlyphs.empty())
    {
        gadget::useBrightFont(true);
        drawByScreen(screenGlyphs,
                     viewProjection,
                     {.shade        = gfx::Shade::TextureCutout,
                      .blend        = gfx::Blend::Opaque,
                      .depthTest    = true,
                      .depthWrite   = true,
                      .flatModelFov = true},
                     gfx::fontTexture(),
                     [](const ScreenParts& p) -> const za::SizeT*
        { return p.glyphBatch == &screenGlyphs ? p.glyphs : nullptr; });
        gadget::useBrightFont(false);
    }
    za::SizeT owner = 0;                               // (the screen whose quad it is: screenParts, in order)
    QVR_TRACY_SCOPE(zoneQuads, "text3d screen quads"); // (profiling builds, deeppc)
    for (za::SizeT i = 0; i < screenQuads.size(); i++)
    {
        const ScreenQuad& q = screenQuads[i];
        while (owner < screenParts.size() && screenParts[owner].quads[1] <= i)
        {
            owner++;
        }
        const glm::mat4* motion = owner < screenParts.size() && screenParts[owner].quads[0] <= i
                                      ? screenParts[owner].prevFromNow
                                      : nullptr;
        gfx::draw(q.vertices,
                  viewProjection,
                  {.shade        = gfx::Shade::Screen,
                   .blend        = gfx::Blend::Opaque,
                   .depthTest    = true,
                   .depthWrite   = true,
                   .params       = q.params,
                   .screen       = q.size,
                   .trueColor    = q.trueColor,
                   .frame        = q.frame,
                   .glass        = q.glass,
                   .taper        = q.taper,
                   .lodBias      = q.lodBias,
                   .flatModelFov = !q.board,
                   .prevFromNow  = motion},
                  q.texture);
    }
    // The blended ones wait for the translucent pass (drawTranslucent): drawn here, writing no
    // depth, the sky drawn next would paint over them wherever it is behind.
}
