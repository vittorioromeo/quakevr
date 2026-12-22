// vr_worldtext.hpp -- QC-driven 3D text labels (func_worldtext_banner, tutorial signs, ...).
//
// The server owns the list (created by the worldtext_* builtins while spawning or playing),
// broadcasts every change and replays the whole list to each client when it spawns.
// The client keeps a mirror for rendering. Floating texts (below) are fire-and-forget.

#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include "q_defs.h"
#include "common.h"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"


namespace qvr::worldtext
{

enum class HAlign : int
{
    Left   = 0,
    Centre = 1,
    Right  = 2
};

// What a text is: a screen of its own, or letters cut into the surface it stands on (vr_carvedtext.cpp). The numbers
// are a map's (worldtext_look) and travel (QVR_SVC_WORLDTEXT_LOOK).
enum class Look : int
{
    Screen = 0, // a small CRT (vr_worldtext_crt), or plain text
    Wood   = 1, // cut into wood, burnt dark
    Count
};

struct WorldText
{
    za::String text; // (the client's: as shown, its tokens resolved: vr_msgtokens.hpp)
    za::String raw;  // the client's: the text as sent when it has tokens (resolved again as the binds change), else ""
    glm::vec3  pos{0.f};
    glm::vec3  angles{0.f};
    HAlign     hAlign{HAlign::Left};
    float      scale{1.f};
    Look       look{Look::Screen};
    bool       dim{false};    // a cut one greyed out (what it names can't be used)
    glm::vec2  box{0.f};      // a cut one's room in units, across and down (0: as large as `scale` says)
    bool       greyed{false}; // the client's: what it names can't be used (its text came with "{off}" first, or with
                              // "{vronly}" in flat-screen play: vr_msgtokens.hpp): drawn dim
};

// A panel board: a text that is not shown as text but says what a panel drawn by the wrist gadget's screen code holds
// (gadget::renderPanelBoard). "{arena:" and the Survival Arena's numbers (Quake/game/vr_arena_banners.cpp); it travels,
// replays to a spawning client and goes into a demo as any text does. Its face is panelWidth by panelHeight pixels of
// the screen's, `scale` units each. An empty text is no board, as for any other.
inline constexpr int panelWidth  = 250;
inline constexpr int panelHeight = 40;
[[nodiscard]] bool   isPanel(const char* text);

// A floating text: a short-lived label that rises from a point and fades out, facing the viewer
// (the firing range dummy's damage numbers). The server only passes them on (unreliably, to every
// client); the client keeps them for floatTextLife seconds.
struct FloatText
{
    za::String text;
    glm::vec3  pos{0.f};
    glm::vec3  color{1.f};
    float      scale{1.f};
    double     start{0.0}; // the client time it appeared
};

inline constexpr double floatTextLife = 1.5;

// Server side (called by the builtins with the QC VM current).
[[nodiscard]] int serverMake();
void              serverSetText(int handle, const char* text);
void              serverSetPos(int handle, const glm::vec3& pos);
void              serverSetAngles(int handle, const glm::vec3& angles);
void              serverSetHAlign(int handle, HAlign hAlign);
void              serverSetScale(int handle, float scale);
void              serverSetLook(int handle, Look look, bool dim, const glm::vec2& box);
void              serverWriteAll(sizebuf_t* msg); // replay for a spawning client
void              serverFloatText(const glm::vec3& pos, const char* text, const glm::vec3& color, float scale);
// The server's texts (the Rig Studio places its subject clear of them: vr_rigstudio.cpp findStage).
[[nodiscard]] const za::Vector<WorldText>& serverTextList();
// A text's half size in world units (its longest line and its lines, 8 units a character at scale 1): x across, y down.
[[nodiscard]] inline glm::vec2 halfSize(const WorldText& t)
{
    const char* text = t.text.cStr();
    if (text[0] == '{' && text[1] == 'a' && text[2] == 'r' && text[3] == 'e' && text[4] == 'n' && text[5] == 'a' &&
        text[6] == ':')
    {
        return glm::vec2{static_cast<float>(panelWidth), static_cast<float>(panelHeight)} * (t.scale * 0.5f);
    }
    int longest = 0, line = 0, lines = 1;
    for (const char* c = text; *c; c++)
    {
        if (*c == '\n')
        {
            lines++;
            line = 0;
            continue;
        }
        line++;
        longest = line > longest ? line : longest;
    }
    const float charSize = 8.f * t.scale; // (vr_text3d.cpp's: a line 1.25 of it)
    return glm::vec2{charSize * static_cast<float>(longest), charSize * 1.25f * static_cast<float>(lines)} * 0.5f;
}

// Client side.
void clientReset();
void clientParse(int subcmd); // QVR_SVC_WORLDTEXT_*
void clientParseFloatText();  // QVR_SVC_FLOATTEXT
// QVR_SVC_VIEWMESSAGE, or QVR_SVC_ARENAMESSAGE (`arena`): the Survival Arena's, which with vr_arena_wrist the wrist
// gadget's hologram shows instead (gadget::arenaMessage; in view as before when it has none).
void clientParseViewMessage(bool arena);
// The Survival Arena's messages shown in the middle of the view (a view message, or a flat screen's centre print) so
// far: the tests' (QC panelboard_read's what 7).
[[nodiscard]] int arenaInViewCount();
void              clientWriteAll(sizebuf_t* msg); // the client's texts, for a demo recorded mid-game
[[nodiscard]] const za::Vector<WorldText>& clientTexts();
// Which list clientTexts() is: a new number at each clientReset (a new map or connection; never 0), so that what is
// kept for a handle (vr_text3d.cpp's boards) is not taken for the next list's.
[[nodiscard]] unsigned clientGeneration();

// The floating texts still showing at client time `now` (those done are dropped).
[[nodiscard]] const za::Vector<FloatText>& clientFloatTexts(double now);

// A view message (QC viewmessage: target_vr_message, the tutorial's welcome): floating in the middle of the view, at
// eye level, as VR Calibration's text (setup::drawViewText), for the seconds the server says; not in the wrist gadget's
// hologram. Without a headset, a centre print held that long instead. Showing (VR): new tips wait (vr_tips.cpp), as for
// a centre print.
[[nodiscard]] bool viewMessageShowing();
// Once a frame (vr_main.cpp, after the texts are cleared): the view message drawn while it lasts (in game: not in a
// menu, paused or at the intermission).
void viewMessageFrame();

} // namespace qvr::worldtext
