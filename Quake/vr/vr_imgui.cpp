// vr_imgui.cpp -- Dear ImGui in the game: see vr_imgui.hpp.

#include "vr_imgui.hpp"
#include "vr_flathdr.hpp"
#include "keys_seat.h"
#include "cvars/vr_cvars_misc_i.hpp"
#include "q_defs.h"
#include "strl_fn.h"
#include "common.h"
#include "console.h"
#include "vid.h"
#include "keys.h"
#include "glquake.h"

#include "thirdparty/imgui/imgui.h"
#include "thirdparty/imgui/imgui_internal.h"
#include "thirdparty/imgui/imgui_impl_opengl3.h"
#include "thirdparty/imgui/imgui_impl_sdl2.h"
#include "vr_api_host.h"
#include "vr_api_fs.h"
#include "vr_api_client.h"
#include "q_gltypes.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"

#include "SDL_events.h"
#include "SDL_scancode.h"
#include "SDL_video.h"

#include <stdio.h>

extern "C" int VR_IsActive(void);

using namespace qvr;

namespace
{

// ImGui's state here (the main thread's: the input loop, the host frame, the swap).
struct ImState
{
    bool     want{false};      // a tool is open (this frame)
    bool     tried{false};     // ensure() ran (once: a failure is not retried every frame)
    bool     ready{false};     // the context and both backends are made
    bool     frameOpen{false}; // NewFrame called, Render not yet
    int      theme{-1};
    char     iniPath[MAX_OSPATH]{};
    unsigned panelFb{0}; // setPanel's (0: the desktop window)
    int      panelW{0};
    int      panelH{0};
    float    panelTexels{1.f};
    bool     fed{false}; // feedMouse's, for the next frame
    float    fedX{0.f};
    float    fedY{0.f};
    bool     fedDown{false};
    bool     fedRight{false}, fedMiddle{false};
    float    fedWheel{0.f};
};
ImState im;

// The ID check's (vr_imgui_idcheck): a frame's items by ID and label (ImGui's item hooks, IMGUI_ENABLE_TEST_ENGINE).
constexpr int maxCheckItems = 4096;
constexpr int maxCheckNamed = 64; // conflicts named on the console (each once)
struct CheckItem
{
    ImGuiID id;
    char    label[40];
};
struct IdCheck
{
    bool      on{false};      // a test's
    bool      running{false}; // this frame's hooks on
    CheckItem items[maxCheckItems]{};
    int       count{0};
    int       last{0}; // conflicts in the last frame checked
    int       seen{0}; // ... in every frame since it began
    ImGuiID   named[maxCheckNamed]{};
    int       namedCount{0};
};
IdCheck idc; // seat-shared: the debug UI's

[[nodiscard]] bool checkWanted()
{
    return idc.on || vr_imgui_idcheck.value != 0.f;
}

// The frame's items: any ID twice (an item allowed to repeat its ID not counted), named once on the console.
void checkFrame()
{
    if (!idc.running)
    {
        return;
    }
    idc.running   = false;
    int conflicts = 0;
    for (int i = 0; i < idc.count; i++)
    {
        for (int j = 0; j < i; j++)
        {
            if (idc.items[j].id != idc.items[i].id)
            {
                continue;
            }
            conflicts++;
            bool named = false;
            for (int k = 0; k < idc.namedCount; k++)
            {
                named = named || idc.named[k] == idc.items[i].id;
            }
            if (!named && idc.namedCount < maxCheckNamed)
            {
                idc.named[idc.namedCount++] = idc.items[i].id;
                Con_Printf("imgui: ID conflict: \"%s\" and \"%s\" (0x%08X): PushID or \"##\" one of them\n",
                           idc.items[j].label,
                           idc.items[i].label,
                           static_cast<unsigned>(idc.items[i].id));
            }
            break;
        }
    }
    idc.last = conflicts;
    idc.seen += conflicts;
}

void endOpenFrame()
{
    if (im.frameOpen)
    {
        ImGui::EndFrame();
        im.frameOpen = false;
    }
}

} // namespace

namespace qvr::imgui
{

void want(bool on)
{
    im.want = on;
    if (!on)
    {
        endOpenFrame();
    }
}

bool wanted()
{
    return im.want;
}

bool ready()
{
    return im.ready;
}

bool frameOpen()
{
    return im.frameOpen;
}

bool ensure()
{
    if (im.ready || im.tried)
    {
        return im.ready;
    }
    if (VR_IsActive() && !im.panelFb)
    {
        return false; // (a headset session: the desktop window is its mirror; the other tools are flat-screen only)
    }
    SDL_Window*   window  = static_cast<SDL_Window*>(VID_GetWindow());
    SDL_GLContext context = SDL_GL_GetCurrentContext();
    if (!window || !context)
    {
        return false;
    }
    im.tried = true;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    q_snprintf(im.iniPath, sizeof(im.iniPath), "%s/imgui.ini", com_gamedir);
    io.IniFilename = im.iniPath;
    io.LogFilename = nullptr;
    if (!ImGui_ImplSDL2_InitForOpenGL(window, context))
    {
        Con_Printf("imgui: the SDL2 backend could not start\n");
        ImGui::DestroyContext();
        return false;
    }
    if (!ImGui_ImplOpenGL3_Init(VR_GLESCompat() ? "#version 300 es" : "#version 330")) // (-glescompat: its ES shaders)
    {
        Con_Printf("imgui: the OpenGL3 backend could not start\n");
        ImGui_ImplSDL2_Shutdown();
        ImGui::DestroyContext();
        return false;
    }
    setTheme(im.theme < 0 ? 0 : im.theme);
    im.ready = true;
    Con_Printf("imgui: Dear ImGui %s ready (%s)\n", IMGUI_VERSION, im.iniPath);
    return true;
}

void setPanel(unsigned framebuffer, int width, int height, float texels)
{
    im.panelFb     = framebuffer;
    im.panelW      = width;
    im.panelH      = height;
    im.panelTexels = texels;
}

void feedMouse(float x, float y, bool down, float wheel, bool right, bool middle)
{
    im.fedRight  = right;
    im.fedMiddle = middle;
    im.fed       = true;
    im.fedX      = x;
    im.fedY      = y;
    im.fedDown   = down;
    im.fedWheel  = wheel;
}

void setTheme(int theme)
{
    im.theme = theme;
    if (!ImGui::GetCurrentContext())
    {
        return;
    }
    switch (theme)
    {
        case 1:
            ImGui::StyleColorsLight();
            break;
        case 2:
            ImGui::StyleColorsClassic();
            break;
        default:
            ImGui::StyleColorsDark();
            break;
    }
    ImGuiStyle& s      = ImGui::GetStyle();
    s.WindowRounding   = 4.f;
    s.FrameRounding    = 3.f;
    s.GrabRounding     = 3.f;
    s.WindowBorderSize = 1.f;
}

bool beginFrame()
{
    endOpenFrame(); // (a frame begun and never drawn: a skipped screen update)
    if (!im.want || !ensure())
    {
        return false;
    }
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGuiIO& io = ImGui::GetIO();
    if (im.panelFb)
    {
        io.DisplaySize             = ImVec2{static_cast<float>(im.panelW), static_cast<float>(im.panelH)};
        io.DisplayFramebufferScale = ImVec2{im.panelTexels, im.panelTexels};
    }
    if (im.fed)
    {
        io.AddMousePosEvent(im.fedX, im.fedY);
        io.AddMouseButtonEvent(ImGuiMouseButton_Left, im.fedDown);
        io.AddMouseButtonEvent(ImGuiMouseButton_Right, im.fedRight);
        io.AddMouseButtonEvent(ImGuiMouseButton_Middle, im.fedMiddle);
        if (im.fedWheel != 0.f)
        {
            io.AddMouseWheelEvent(0.f, im.fedWheel);
        }
        im.fed = false;
    }
    idc.running                                     = checkWanted();
    idc.count                                       = 0;
    ImGui::GetCurrentContext()->TestEngineHookItems = idc.running;
    ImGui::NewFrame();
    im.frameOpen = true;
    return true;
}

void shutdown()
{
    endOpenFrame();
    if (!im.ready)
    {
        return;
    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    im.ready = false;
}

void windowReplaced()
{
    if (!im.ready)
    {
        return; // (ensure binds the window there is when it starts)
    }
    endOpenFrame();
    ImGui_ImplSDL2_Shutdown();
    if (!ImGui_ImplSDL2_InitForOpenGL(static_cast<SDL_Window*>(VID_GetWindow()), SDL_GL_GetCurrentContext()))
    {
        Con_Printf("imgui: the SDL2 backend could not follow the new window\n");
        ImGui_ImplOpenGL3_Shutdown();
        ImGui::DestroyContext();
        im.ready = false;
    }
}

} // namespace qvr::imgui

namespace
{
// The commands a key bound to still runs while a tool holds the keys (its toggle: the same key opens and closes it).
constexpr const char* toolToggles[] = {"vr_armourstudio_window"};

[[nodiscard]] bool bindsToolToggle(const int quakeKey)
{
    const char* b = quakeKey >= 0 && quakeKey < MAX_KEYS ? Key_Seat()->bindings[quakeKey] : nullptr;
    if (!b)
    {
        return false;
    }
    while (*b == ' ' || *b == '"')
    {
        b++;
    }
    for (const char* t : toolToggles)
    {
        const za::SizeT n = ZA_STRLEN(t);
        if (!ZA_STRNCMP(b, t, n) && (b[n] == '\0' || b[n] == ' ' || b[n] == ';' || b[n] == '"'))
        {
            return true;
        }
    }
    return false;
}
} // namespace

// in_sdl.c's IN_SendKeyEvents, each event first: nonzero when ImGui takes it (a tool is open in the game: the game's
// own handling skips it). Zero cost while no tool is open (one flag). `quakeKey`: a key event's game key (-1 none).
extern "C" int VR_ImGuiEvent(const void* event, const int quakeKey)
{
    if (!im.want || !im.ready)
    {
        return 0;
    }
    const SDL_Event* ev    = static_cast<const SDL_Event*>(event);
    const bool       input = ev->type == SDL_KEYDOWN || ev->type == SDL_KEYUP || ev->type == SDL_TEXTINPUT ||
                             ev->type == SDL_MOUSEMOTION || ev->type == SDL_MOUSEBUTTONDOWN ||
                             ev->type == SDL_MOUSEBUTTONUP || ev->type == SDL_MOUSEWHEEL;
    if (key_dest != key_game)
    {
        // (the console or a menu over the tool: theirs; ImGui only told the keys let go, so none sticks)
        if (ev->type == SDL_KEYUP || ev->type == SDL_MOUSEBUTTONUP)
        {
            ImGui_ImplSDL2_ProcessEvent(ev);
        }
        return 0;
    }
    const bool mouse = ev->type == SDL_MOUSEMOTION || ev->type == SDL_MOUSEBUTTONDOWN ||
                       ev->type == SDL_MOUSEBUTTONUP || ev->type == SDL_MOUSEWHEEL;
    if (im.panelFb && mouse)
    {
        return 1; // (on a panel the laser is its mouse: feedMouse)
    }
    ImGui_ImplSDL2_ProcessEvent(ev);
    if (!input)
    {
        return 0; // (window events: the engine's too)
    }
    // A key bound to a tool's toggle runs its binding too (the same key closes the window it opened), unless ImGui
    // types into a field.
    if ((ev->type == SDL_KEYDOWN || ev->type == SDL_KEYUP) && !ImGui::GetIO().WantTextInput && bindsToolToggle(quakeKey))
    {
        return 0;
    }
    // The console's key still opens the console (unless ImGui types into a field).
    if ((ev->type == SDL_KEYDOWN || ev->type == SDL_KEYUP) && ev->key.keysym.scancode == SDL_SCANCODE_GRAVE &&
        !ImGui::GetIO().WantTextInput)
    {
        return 0;
    }
    return 1;
}

// Key_TextEntry in the game (IN_UpdateInputMode, each frame): SDL's text input while a tool is open, or ImGui's fields
// get Backspace, Enter and the arrows but never a typed character (SDL sends SDL_TEXTINPUT only while it is started,
// and the game stops it in play). On while a field is being typed in (a device with an on-screen keyboard shows it),
// else on without the on-screen keyboard (a desktop's typing is ready from the first key: ImGui's WantTextInput comes
// a frame after the click).
extern "C" int VR_ImGuiTextMode(void)
{
    if (!im.want || !im.ready)
    {
        return -1;
    }
    return ImGui::GetIO().WantTextInput ? TEXTMODE_ON : TEXTMODE_NOPOPUP;
}

// GL_EndRendering, after the post-process and before the swap (and vr_screenshot_frames' shot): the frame's windows
// drawn into the window's framebuffer, the GL state the engine keeps (or caches) put back as it was.
extern "C" void VR_ImGuiRender(void)
{
    if (!im.frameOpen)
    {
        return;
    }
    im.frameOpen = false;
    checkFrame(); // (every window of the frame submitted)
    ImGui::Render();
    ImDrawData* data = ImGui::GetDrawData();
    if (!data || data->CmdListsCount == 0)
    {
        return;
    }
    const GLuint drawFb      = GL_BoundDrawFramebuffer();
    const GLuint readFb      = GL_BoundReadFramebuffer();
    GLint        unpackAlign = 4, unpackRow = 0, unpackSkipRows = 0, unpackSkipPixels = 0;
    GLboolean    depthMask = GL_TRUE, colorMask[4] = {GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE};
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &unpackAlign);
    glGetIntegerv(GL_UNPACK_ROW_LENGTH, &unpackRow);
    glGetIntegerv(GL_UNPACK_SKIP_ROWS, &unpackSkipRows);
    glGetIntegerv(GL_UNPACK_SKIP_PIXELS, &unpackSkipPixels);
    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMask);
    glGetBooleanv(GL_COLOR_WRITEMASK, colorMask);
    // (ES: no GL_FRAMEBUFFER_SRGB switch without EXT_sRGB_write_control; nothing turns it on there.)
    const GLboolean srgb = VR_GLESCompat() ? GL_FALSE : glIsEnabled(GL_FRAMEBUFFER_SRGB);
    // (in the window: its float target while HDR output is on, drawn at paper white; flathdr)
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, im.panelFb ? im.panelFb : flathdr::windowTarget());
    if (srgb)
    {
        glDisable(GL_FRAMEBUFFER_SRGB);
    }
    glDepthMask(GL_TRUE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
    if (im.panelFb)
    {
        // (a target of its own: nothing of the last frame under the windows)
        GLfloat clear[4] = {0.f, 0.f, 0.f, 0.f};
        glGetFloatv(GL_COLOR_CLEAR_VALUE, clear);
        const GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
        glDisable(GL_SCISSOR_TEST);
        glClearColor(0.06f, 0.06f, 0.07f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(clear[0], clear[1], clear[2], clear[3]);
        if (scissor)
        {
            glEnable(GL_SCISSOR_TEST);
        }
    }
    ImGui_ImplOpenGL3_RenderDrawData(data); // (its own state saved and put back: programs, buffers, textures, blend, ...)
    glPixelStorei(GL_UNPACK_ALIGNMENT, unpackAlign);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, unpackRow);
    glPixelStorei(GL_UNPACK_SKIP_ROWS, unpackSkipRows);
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, unpackSkipPixels);
    glDepthMask(depthMask);
    glColorMask(colorMask[0], colorMask[1], colorMask[2], colorMask[3]);
    if (srgb)
    {
        glEnable(GL_FRAMEBUFFER_SRGB);
    }
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, drawFb);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, readFb);
}

// ImGui's item hooks (IMGUI_ENABLE_TEST_ENGINE, imconfig.h): only the ID check's. Called only while it runs.
void ImGuiTestEngineHook_ItemAdd(ImGuiContext*, ImGuiID id, const ImRect&, const ImGuiLastItemData* item)
{
    if (!idc.running || id == 0 || idc.count >= maxCheckItems ||
        (item && (item->ItemFlags & ImGuiItemFlags_AllowDuplicateId)))
    {
        return;
    }
    CheckItem& c = idc.items[idc.count++];
    c.id         = id;
    c.label[0]   = 0;
}

void ImGuiTestEngineHook_ItemInfo(ImGuiContext*, ImGuiID id, const char* label, ImGuiItemStatusFlags flags)
{
    // (an item's label, given after its ItemAdd)
    if (idc.running && idc.count > 0 && idc.items[idc.count - 1].id == id && label)
    {
        q_strlcpy(idc.items[idc.count - 1].label, label, sizeof(idc.items[0].label));
    }
    // (rsdual: vr_imgui_idcheck 2 opens every closed header and tree node, from the next frame, so the items under them
    // are checked too: their open state kept where ImGui keeps it, the window's state storage by the node's ID.)
    if (idc.running && vr_imgui_idcheck.value >= 2.f && (flags & ImGuiItemStatusFlags_Openable) &&
        !(flags & ImGuiItemStatusFlags_Opened))
    {
        ImGui::GetStateStorage()->SetInt(id, 1);
    }
}

void ImGuiTestEngineHook_Log(ImGuiContext*, const char*, ...)
{
}

const char* ImGuiTestEngine_FindItemDebugLabel(ImGuiContext*, ImGuiID)
{
    return nullptr;
}
