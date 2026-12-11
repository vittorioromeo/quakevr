// vr_rigstudio_swing.cpp -- the Rig Studio's Swing Keys (ROUND28 "swingstudio"; RIGSTUDIO.md, "Swing Keys"): the armed
// humanoids' readable swing (vr_meleetell.hpp: vr_agrunt_meleetell's NEW) posed on the subject. Per weapon class
// (sword, axe, hammer: the subject's held weapon's) and direction (the Pose Studio Data's picked swing: Overhead,
// Diagonal, Horizontal = flat, Backhand = rising) its four keys: the Guard (the class's natural guard), the Chamber
// (the held wind-up: the wind-up key drawn vr_agrunt_tell_chamber further back from the arc), the Arc (the strike's
// Bezier point) and the End (the follow-through). Each a dot on the subject (where the game puts the weapon hand: the
// body's fit, the target's height, the Pose Keys' place laid on), picked and dragged with the studio's handle (arrows,
// planes and centre move it; the rings turn its blade), or typed in. Edits are live (meleetell::data: every humanoid
// swinging NEW at once), undoable, and saved to quakevr/data/meleetell_keys.txt with the studio's Save (or this
// section's). Playback: Play OLD, Play NEW, Alternate (OLD then NEW, looping), at 0.25 / 0.5 / 1x, the timeline above
// scrubbing it; the blade tip's trail (meleeaudit::blade, as vr_meleeaudit_trail) kept per side, OLD orange, NEW green.
// The times are the game's own (QC VR_AGP_Times -> meleetell::swingTimes, read back through the strike timeline).
#include "q_types.h"
#include <stddef.h>
#include "vr_rigstudio_internal.hpp"
#include "vr_meleeaudit.hpp"
#include "vr_progs.hpp"
#include "vr_meleetell.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "tunables/vr_tunables_agrunt.hpp"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "thirdparty/imgui/imgui.h"
#include "vr_geom.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Cos.hpp"

#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::rigstudio::detail
{
namespace
{

namespace mt = meleetell;
using geom::deg;

enum KeyId : int
{
    KeyNone = -1,
    KeyGuard,
    KeyChamber,
    KeyArc,
    KeyEnd,
    NumKeys
};
constexpr const char* keyNames[NumKeys] = {"Guard", "Chamber", "Arc", "End"};

constexpr int maxTrail = 720;

struct Trail
{
    za::Vector<glm::vec3> tips;
};

// The section's state (the studio's: one subject).
struct SwingEd
{
    int   key{KeyNone};
    int   side{-1}; // Play's: -1 the game's (the cvar, the A/B), 0 OLD, 1 NEW
    bool  alternate{false};
    bool  trail{true};
    bool  markers{true};
    bool  scroll{false}; // (the test's shots: the window scrolled to the section)
    float lastT{-1.f};
    int   lastSide{-1};
    Trail trails[2]; // OLD, NEW
    // A drag: the keys as it began
    mt::Set   start{};
    glm::vec3 startAt{0.f};
};
SwingEd ed; // seat-shared: the Rig Studio's (one flat-screen editor)

// vr_rigstudio_test_swing's state.
struct SwingTest
{
    bool           on{false};
    int            step{0};
    int            waited{0};
    testkit::Tally tally;
    glm::vec3      hand[3]{};
    mt::Set        kept{};
};
SwingTest stw; // seat-shared: the Rig Studio's test

[[nodiscard]] ImU32 col(const glm::vec4& c)
{
    return ImGui::ColorConvertFloat4ToU32(ImVec4{c.x, c.y, c.z, c.w});
}

[[nodiscard]] ImVec2 iv(const glm::vec2& v)
{
    return ImVec2{v.x, v.y};
}

[[nodiscard]] edict_t* subjectEd()
{
    if (!sv.active || st.subject <= 0 || st.subject >= sv.qcvm.num_edicts)
    {
        return nullptr;
    }
    const progs::ServerVm vm; // (asked from the client frame too: the server's edicts)
    edict_t*              e = EDICT_NUM(st.subject);
    return e->free ? nullptr : e;
}

// The direction the Pose Studio Data's pose picks (-1: not a sword's, axe's or hammer's swing).
[[nodiscard]] int pickedKind()
{
    if (st.pdPose < agpose::Overhead || st.pdPose > agpose::Backhand)
    {
        return -1;
    }
    if (st.pdClass != agpose::Melee && st.pdClass != agpose::Melee2 && st.pdClass != agpose::TwoMelee)
    {
        return -1;
    }
    return st.pdPose - agpose::Overhead;
}

// The subject's swing frame: its class, its fit, the target's height, its model space (posestudio's note).
struct Frame
{
    int       wc{0};
    glm::vec3 scale{1.f}, shift{0.f};
    float     dz{0.f};
    glm::vec3 origin{0.f};
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
    float     size{1.f};
    glm::vec3 ride{0.f}; // model space: the hand's goal as set now less the fitted place the swing gave it
};

[[nodiscard]] bool frameOf(Frame& f)
{
    if (!subjectEd() || st.note.ent != st.subject || !mt::noted(st.subject, f.wc, f.scale, f.shift, f.dz, f.ride))
    {
        return false;
    }
    // (the targets ride on the chest's anchor as it moves, and the Pose Keys lay their place on: the hand's goal as the
    // arms were given it, less the swing's own place fitted, carries the dots with them; exact at the time shown)
    const glm::vec3 fitted = f.ride * f.scale + f.shift;
    const glm::vec3 goal   = st.note.t.goal[0] == agarms::Goal::Frame
                                 ? rigpose::apply(st.note.t.weapon[0], st.note.t.offset[0].pos)
                                 : fitted;
    f.ride                 = goal - fitted;
    f.origin               = st.note.space.origin;
    f.turn                 = glm::angleAxis(st.note.space.yawDeg * deg, glm::vec3{0.f, 0.f, 1.f});
    f.size                 = st.note.space.scale;
    return true;
}

// A point of the swing's frame (the humanoid's own: x forward, y left, z up) in the world: fitted to its body, in its
// model space, then the world's.
[[nodiscard]] glm::vec3 toWorldAt(const Frame& f, const glm::vec3& l)
{
    return f.origin + f.turn * ((l * f.scale + f.shift + f.ride) * f.size);
}
[[nodiscard]] glm::vec3 toWorldDir(const Frame& f, const glm::vec3& d)
{
    return f.turn * (d * f.scale);
}
// A world move back into the swing's frame (the fit's scale undone).
[[nodiscard]] glm::vec3 toLocalMove(const Frame& f, const glm::vec3& w)
{
    const glm::vec3 m = glm::inverse(f.turn) * w / za::max(0.01f, f.size);
    return glm::vec3{m.x / f.scale.x, m.y / f.scale.y, m.z / f.scale.z};
}

// Key `key`'s place (the swing's frame, as the game holds it: the chamber drawn back, the arc and end raised by dz)
// and its blade's way (zero: none).
void keyPlace(const Frame& f, int wc, int kind, int key, glm::vec3& at, glm::vec3& fw)
{
    const mt::Set&  s = mt::data();
    const mt::Keys& k = s.swing[wc][kind];
    fw                = glm::vec3{0.f};
    switch (key)
    {
        case KeyGuard:
            at = s.guard[wc].at;
            fw = s.guard[wc].fw;
            break;
        case KeyChamber:
            at = mt::chamberOf(wc, k.w, k.c);
            fw = k.wfw;
            break;
        case KeyArc:
            at = k.c + glm::vec3{0.f, 0.f, f.dz * 0.5f};
            break;
        default:
            at = k.e + glm::vec3{0.f, 0.f, f.dz};
            fw = k.efw;
            break;
    }
}

[[nodiscard]] glm::vec3 keyWorld(const Frame& f, int wc, int kind, int key, glm::vec3* fwWorld = nullptr)
{
    glm::vec3 at, fw;
    keyPlace(f, wc, kind, key, at, fw);
    if (fwWorld)
    {
        *fwWorld = glm::length(fw) > 0.001f ? glm::normalize(toWorldDir(f, fw)) : glm::vec3{0.f};
    }
    return toWorldAt(f, at);
}

// Key `key` set from its place `at` (as keyPlace gives it) and its blade `fw` (unused where none).
void setKey(int wc, int kind, int key, const Frame& f, const glm::vec3& at, const glm::vec3& fw)
{
    mt::Set&  s = mt::data();
    mt::Keys& k = s.swing[wc][kind];
    switch (key)
    {
        case KeyGuard:
            s.guard[wc].at = at;
            s.guard[wc].fw = fw;
            break;
        case KeyChamber:
            k.w   = mt::unchamber(wc, at, k.c);
            k.wfw = fw;
            break;
        case KeyArc:
            k.c = at - glm::vec3{0.f, 0.f, f.dz * 0.5f};
            break;
        default:
            k.e   = at - glm::vec3{0.f, 0.f, f.dz};
            k.efw = fw;
            break;
    }
    mt::touched();
}

[[nodiscard]] bool editing(Frame& f, int& kind)
{
    kind = pickedKind();
    return kind >= 0 && frameOf(f);
}

void setSide(int side)
{
    ed.side = side;
    mt::force(st.subject, side);
}

// Play OLD / NEW / Alternate: the subject held in the picked swing from its start, looping.
void play(int side, bool alternate)
{
    setSide(side);
    ed.alternate = alternate;
    swingPlay();
    st.swing.loop = true;
    ed.lastT      = -1.f;
}

// The times the game gives the subject's swing on a side (meleetell::swingTimes, as VR_AGP_Times calls it), before
// Enemy Melee Speed's slowing: the wind-up (its hold in it), the strike, the recovery.
void sideTimes(int side, int wc, int kind, float& tw, float& ts, float& tr)
{
    const bool heavy = wc != mt::classSword;
    tw               = heavy ? 0.36f : 0.28f;
    ts               = heavy ? 0.18f : 0.15f;
    tr               = heavy ? 0.36f : 0.3f;
    const progs::ServerVm vm; // (the UI's: the server's humanoid focused)
    const int             was = mt::forcedSide(st.subject);
    edict_t*              e   = subjectEd();
    mt::force(st.subject, side);
    mt::focus(e);
    mt::swingTimes(wc, static_cast<float>(kind), tw, ts, tr);
    mt::force(st.subject, was);
}

void drawPath(ImDrawList* dl, const Frame& f, int wc, int kind)
{
    // (the hand's way through the swing as NEW moves it: guard -> chamber straight, chamber -> arc -> end a Bezier;
    // the Pose Keys' place blended along)
    glm::vec3 pts[4];
    for (int i = 0; i < NumKeys; i++)
    {
        pts[i] = keyWorld(f, wc, kind, i);
    }
    glm::vec2 a, b;
    if (project(pts[0], a) && project(pts[1], b))
    {
        dl->AddLine(iv(a), iv(b), col(glm::vec4{0.8f, 0.8f, 0.8f, 0.5f}), 1.f);
    }
    glm::vec2 was;
    bool      have = false;
    for (int i = 0; i <= 24; i++)
    {
        const float     u = static_cast<float>(i) / 24.f, v = 1.f - u;
        const glm::vec3 p = pts[1] * (v * v) + pts[2] * (2.f * v * u) + pts[3] * (u * u);
        glm::vec2       s;
        const bool      ok = project(p, s);
        if (ok && have)
        {
            dl->AddLine(iv(was), iv(s), col(glm::vec4{1.f, 0.85f, 0.3f, 0.75f}), 2.f);
        }
        was  = s;
        have = ok;
    }
}

void drawTrails(ImDrawList* dl)
{
    for (int side = 0; side < 2; side++)
    {
        const za::Vector<glm::vec3>& t = ed.trails[side].tips;
        const glm::vec4 tint = side == 1 ? glm::vec4{0.4f, 1.f, 0.4f, 0.9f} : glm::vec4{1.f, 0.6f, 0.3f, 0.9f};
        glm::vec2       was;
        bool            have = false;
        for (za::SizeT i = 0; i < t.size(); i++)
        {
            glm::vec2  s;
            const bool ok = project(t[i], s);
            if (ok && have)
            {
                dl->AddLine(iv(was), iv(s), col(tint), 2.5f);
            }
            was  = s;
            have = ok;
        }
    }
}

} // namespace

void pushSwingUndo(const char* what)
{
    Snapshot s;
    s.swingEntry = true;
    s.swingSet   = mt::data();
    s.what       = what;
    st.undo.pushBack(ZA_MOVE(s));
    if (st.undo.size() > static_cast<za::SizeT>(maxUndo))
    {
        st.undo.erase(st.undo.begin());
    }
    st.redo.clear();
}

void swingUnpick()
{
    ed.key = KeyNone;
}

void swingSaved()
{
    if (!mt::dirty())
    {
        return;
    }
    const bool ok = mt::save();
    (void)mt::load(); // (read back: what plays is the file's)
    say(ok ? va("swing keys saved: %s", mt::filePath()) : va("could not write %s", mt::filePath()));
}

void swingClose()
{
    mt::force(-1, -1);
    ed = SwingEd{};
}

void swingServerFrame()
{
    if (!st.open)
    {
        return;
    }
    // (the subject respawned or changed: its new edict forced)
    if (ed.side >= 0 && mt::forcedSide(st.subject) != ed.side)
    {
        mt::force(st.subject, ed.side);
    }
    const Studio::Swing& s = st.swing;
    if (s.heldPose < 0 || !s.timed)
    {
        ed.lastT = -1.f;
        return;
    }
    const bool wrapped = s.playing && ed.lastT >= 0.f && s.t + 1e-4f < ed.lastT;
    if (wrapped && ed.alternate && ed.side >= 0)
    {
        setSide(1 - ed.side); // (Alternate: the other side each time round)
    }
    // The blade tip's trail: the side playing now, begun again with each play through
    const int side = ed.side >= 0 ? ed.side : (vr_agrunt_meleetell.value != 0.f ? 1 : 0);
    if (s.playing && ed.trail)
    {
        Trail& t = ed.trails[side];
        if (wrapped || ed.lastT < 0.f || side != ed.lastSide)
        {
            t.tips.clear();
        }
        glm::vec3 hilt, tip;
        if (meleeaudit::blade(st.subject, hilt, tip) && t.tips.size() < static_cast<za::SizeT>(maxTrail))
        {
            t.tips.pushBack(tip);
        }
    }
    ed.lastT    = s.playing ? s.t : ed.lastT;
    ed.lastSide = side;
}

void swingDraw(ImDrawList* dl)
{
    if (ed.trail)
    {
        drawTrails(dl);
    }
    Frame f;
    int   kind = -1;
    if (!ed.markers || !editing(f, kind))
    {
        return;
    }
    const int wc = f.wc;
    drawPath(dl, f, wc, kind);
    for (int i = 0; i < NumKeys; i++)
    {
        glm::vec3       fw;
        const glm::vec3 at = keyWorld(f, wc, kind, i, &fw);
        glm::vec2       s, e;
        if (!project(at, s))
        {
            continue;
        }
        const bool      picked = ed.key == i;
        const glm::vec4 c      = picked ? glm::vec4{1.f, 0.9f, 0.2f, 1.f} : glm::vec4{0.95f, 0.45f, 0.95f, 0.95f};
        if (glm::length(fw) > 0.f && project(at + fw * 10.f, e))
        {
            dl->AddLine(iv(s), iv(e), col(c), 2.f); // (its blade's way)
        }
        dl->AddCircleFilled(iv(s), picked ? 6.f : 5.f, col(c));
        dl->AddCircle(iv(s), picked ? 6.f : 5.f, col(glm::vec4{0.f, 0.f, 0.f, 0.8f}));
        dl->AddText(ImVec2{s.x + 8.f, s.y - 7.f}, col(c), keyNames[i]);
    }
}

bool swingClick(const glm::vec2& m)
{
    Frame f;
    int   kind = -1;
    if (!ed.markers || !editing(f, kind))
    {
        return false;
    }
    int   best = KeyNone;
    float bd   = 9.f;
    for (int i = 0; i < NumKeys; i++)
    {
        glm::vec2 s;
        if (project(keyWorld(f, f.wc, kind, i), s) && glm::length(s - m) < bd)
        {
            bd   = glm::length(s - m);
            best = i;
        }
    }
    if (best == KeyNone)
    {
        return false;
    }
    ed.key          = best;
    st.pdPart       = -1;
    st.aim.selected = false;
    // (the swing parked where that key is whole: the stance's start, the wind-up's end, the strike's middle and end)
    const Studio::Swing& s = st.swing;
    if (s.heldPose == st.pdPose && s.timed)
    {
        const float t[NumKeys] = {0.f, s.times[0], s.times[0] + s.times[1] * 0.5f, s.times[0] + s.times[1]};
        strikeSetTime(t[best]);
    }
    return true;
}

bool swingHandle(glm::vec3& centre, bool& turns)
{
    Frame f;
    int   kind = -1;
    if (ed.key == KeyNone || !ed.markers || !editing(f, kind))
    {
        return false;
    }
    glm::vec3 fw;
    centre = keyWorld(f, f.wc, kind, ed.key, &fw);
    turns  = ed.key != KeyArc;
    return true;
}

void swingDragBegin()
{
    pushSwingUndo(va("swing key: %s", ed.key >= 0 ? keyNames[ed.key] : "?"));
    ed.start = mt::data();
}

void swingDragMove(const glm::vec3& world)
{
    Frame f;
    int   kind = -1;
    if (ed.key == KeyNone || !editing(f, kind))
    {
        return;
    }
    const mt::Set kept = mt::data();
    mt::data()         = ed.start; // (the place as the drag began)
    glm::vec3 at, fw;
    keyPlace(f, f.wc, kind, ed.key, at, fw);
    mt::data() = kept;
    setKey(f.wc, kind, ed.key, f, at + toLocalMove(f, world), fw);
}

void swingDragTurn(const glm::vec3& axisWorld, float radians)
{
    Frame f;
    int   kind = -1;
    if (ed.key == KeyNone || ed.key == KeyArc || !editing(f, kind))
    {
        return;
    }
    const mt::Set kept = mt::data();
    mt::data()         = ed.start;
    glm::vec3 at, fw, now, nowFw;
    keyPlace(f, f.wc, kind, ed.key, at, fw);
    mt::data() = kept;
    keyPlace(f, f.wc, kind, ed.key, now, nowFw);
    // (its blade's way turned in the swing's frame: the axis brought there, the fit's stretch left out of a direction)
    const glm::vec3 axisL = glm::inverse(f.turn) * axisWorld;
    const float     len   = za::max(0.001f, glm::length(fw));
    setKey(f.wc, kind, ed.key, f, now, glm::normalize(glm::angleAxis(radians, axisL) * (fw / len)) * len);
}

void swingDragEnd()
{
    // (the drag's one undo step already kept; the onion's ghosts follow the data's change by themselves)
}

void swingKeysUi()
{
    const int kind = pickedKind();
    if (kind < 0)
    {
        return;
    }
    ImGui::SeparatorText("Swing Keys (readable swing)");
    if (ed.scroll)
    {
        const ImVec2 d = ImGui::GetIO().DisplaySize; // (the window at the right, clear of the subject)
        ImGui::SetWindowPos(ImVec2{d.x - 400.f, 24.f});
        ImGui::SetWindowSize(ImVec2{396.f, d.y - 48.f});
        ImGui::SetScrollHereY(0.f);
        ed.scroll = false;
    }
    Frame      f;
    const bool have = frameOf(f);
    const int  wc   = have ? f.wc : mt::classSword;
    ImGui::Text("%s, %s swing%s", mt::className(wc), mt::kindName(kind), have ? "" : " (the subject not posed yet)");
    ImGui::SameLine();
    ImGui::TextDisabled("%s%s", mt::fileFound() ? "meleetell_keys.txt" : "built-in keys", mt::dirty() ? " (edited)" : "");
    helpMarker(
        "The readable swing's keys (Readable Enemy Swings, vr_agrunt_meleetell: NEW) for the subject's weapon class "
        "(sword: the swords, the crowbar, the daggers; axe: the axes; hammer: Mjolnir, AD's hammer and mace) and the "
        "picked swing's direction. Every humanoid of that class swings with them (grunts, enforcers, knights, death "
        "knights: the class is the weapon's), NEW only: OLD is the old swing exactly. Click a dot (Guard, Chamber: the "
        "held wind-up, Arc: the strike's curve, End: the follow-through) and drag its handle: arrows, planes and "
        "centre move it, the rings turn its blade (the line from the dot). The dots are where the game puts the weapon "
        "hand: the Pose Keys' place is laid on. Ctrl+Z undoes; Save (Ctrl+S, or below) writes "
        "quakevr/data/meleetell_keys.txt and reads it back.");
    // Play OLD / NEW / Alternate, the speed, the trail
    const auto sideButton = [&](const char* label, bool on, int side, bool alt)
    {
        if (on)
        {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4{0.25f, 0.45f, 0.25f, 1.f});
        }
        if (ImGui::Button(label))
        {
            play(side, alt);
        }
        if (on)
        {
            ImGui::PopStyleColor();
        }
        ImGui::SameLine();
    };
    sideButton("Play OLD", ed.side == 0 && !ed.alternate, 0, false);
    sideButton("Play NEW", ed.side == 1 && !ed.alternate, 1, false);
    sideButton("Alternate", ed.alternate, 0, true);
    if (ImGui::Button("Game's"))
    {
        setSide(-1);
        ed.alternate = false;
    }
    ImGui::SameLine();
    helpMarker(
        "Play OLD / Play NEW: the subject swings the picked direction over and over, the old swing or the readable "
        "one, whatever Readable Enemy Swings says. Alternate: OLD, then NEW, then OLD... Game's: as the setting (and "
        "the A/B) says. The timeline above scrubs, steps and pauses it; the times are the game's (VR_AGP_Times).");
    ImGui::TextUnformatted("Speed");
    const float speeds[3] = {0.25f, 0.5f, 1.f};
    for (const float v : speeds)
    {
        ImGui::SameLine();
        if (ImGui::RadioButton(v == 1.f ? "1x" : v == 0.5f ? "0.5x" : "0.25x", za::fabs(st.swing.speed - v) < 1e-3f))
        {
            st.swing.speed = v;
        }
    }
    ImGui::SameLine();
    ImGui::Checkbox("Tip Trail", &ed.trail);
    ImGui::SameLine();
    if (ImGui::SmallButton("Clear"))
    {
        ed.trails[0].tips.clear();
        ed.trails[1].tips.clear();
    }
    ImGui::SameLine();
    ImGui::Checkbox("Dots", &ed.markers);
    float tw0, ts0, tr0, tw1, ts1, tr1;
    sideTimes(0, wc, kind, tw0, ts0, tr0);
    sideTimes(1, wc, kind, tw1, ts1, tr1);
    ImGui::TextDisabled("OLD: wind-up %.2f s, strike %.2f s   NEW: wind-up %.2f s, strike %.2f s", tw0, ts0, tw1, ts1);
    if (ed.side >= 0)
    {
        ImGui::SameLine();
        ImGui::TextColored(ed.side == 1 ? ImVec4{0.4f, 1.f, 0.4f, 1.f} : ImVec4{1.f, 0.6f, 0.3f, 1.f},
                           ed.side == 1 ? "NEW" : "OLD");
    }
    // The key picked: its numbers
    int pick = ed.key + 1;
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 7.f);
    if (ImGui::Combo("Key##swingkey", &pick, "None\0Guard\0Chamber\0Arc\0End\0"))
    {
        ed.key = pick - 1;
        if (ed.key >= 0)
        {
            st.pdPart = -1;
        }
    }
    if (ed.key >= 0 && have)
    {
        glm::vec3 at, fw;
        keyPlace(f, wc, kind, ed.key, at, fw);
        bool       changed = false;
        const bool withFw  = ed.key != KeyArc;
        changed |= ImGui::DragFloat3("Place##swing", &at.x, 0.1f, -60.f, 60.f, "%.2f");
        if (ImGui::IsItemActivated())
        {
            pushSwingUndo(va("swing key: %s", keyNames[ed.key]));
        }
        if (withFw)
        {
            changed |= ImGui::DragFloat3("Blade##swing", &fw.x, 0.01f, -1.f, 1.f, "%.3f");
            if (ImGui::IsItemActivated())
            {
                pushSwingUndo(va("swing key: %s blade", keyNames[ed.key]));
            }
        }
        if (changed)
        {
            setKey(wc, kind, ed.key, f, at, fw);
        }
        if (ImGui::Button("Reset Key"))
        {
            pushSwingUndo("swing key reset");
            const mt::Set& b = mt::builtIn();
            mt::Set&       d = mt::data();
            if (ed.key == KeyGuard)
            {
                d.guard[wc] = b.guard[wc];
            }
            else
            {
                mt::Keys&       k          = d.swing[wc][kind];
                const mt::Keys& o          = b.swing[wc][kind];
                (ed.key == KeyChamber ? k.w
                 : ed.key == KeyArc   ? k.c
                                      : k.e) = (ed.key == KeyChamber ? o.w
                                              : ed.key == KeyArc     ? o.c
                                                                     : o.e);
                if (ed.key != KeyArc)
                {
                    (ed.key == KeyChamber ? k.wfw : k.efw) = (ed.key == KeyChamber ? o.wfw : o.efw);
                }
            }
            mt::touched();
        }
        ImGui::SameLine();
        helpMarker(
            "Place: the dot's place in the humanoid's own frame (x forward, y left, z up; units, before its body's "
            "fit). The Chamber's is where it holds (the wind-up key drawn back), the Arc's and End's raised with the "
            "target's height as the game does. Blade: the blade's way there. Reset Key: the built-in one (the old "
            "table's).");
    }
    if (ImGui::Button("Save Swing Keys"))
    {
        if (mt::dirty())
        {
            swingSaved();
        }
        else
        {
            say("the swing keys are as saved");
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Revert##swing"))
    {
        pushSwingUndo("swing keys reverted");
        (void)mt::load();
        say("swing keys: the file's again");
    }
    ImGui::SameLine();
    if (ImGui::Button("Copy to Other Classes"))
    {
        pushSwingUndo("swing keys copied to the other classes");
        mt::Set& d = mt::data();
        for (int c = 0; c < mt::numClasses; c++)
        {
            if (c != wc)
            {
                d.swing[c][kind] = d.swing[wc][kind];
            }
        }
        mt::touched();
    }
    helpMarker("Copy to Other Classes: this direction's keys (not the guard) given to the other two classes.");
}

// vr_rigstudio_test_swing (the studio open on a grunt with a sword: vr_rigstudio monster_vr_grunt 13): the timeline's
// times are meleetell's (OLD and NEW), an edit of the chamber moves the drawn hand on NEW and not on OLD, undo puts it
// back, the chamber's dot is where the hand holds, Alternate swaps OLD and NEW each time round and leaves both trails.
// Ends `rigstudio swing: N passed, M failed`.
namespace
{
void testSwing_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio swing: open the studio with a sword first (vr_rigstudio monster_vr_grunt 13)\n");
        testkit::verdict("rigstudio swing", 0, 1);
        return;
    }
    stw      = SwingTest{};
    stw.on   = true;
    stw.kept = mt::data();
    Con_Printf("rigstudio swing: begun\n");
}

[[nodiscard]] glm::vec3 noteWorld(const glm::vec3& model)
{
    const posestudio::Space& sp = st.note.space;
    const float              y  = sp.yawDeg * deg;
    const glm::vec3          h  = model * sp.scale;
    return sp.origin + glm::vec3{za::cos(y) * h.x - za::sin(y) * h.y, za::sin(y) * h.x + za::cos(y) * h.y, h.z};
}
[[nodiscard]] glm::vec3 noteHand()
{
    return noteWorld(st.note.placed.hand[0].pos);
}
// The right weapon's goal as the game set it (before the arms' IK): the pose's output.
[[nodiscard]] glm::vec3 noteGoal()
{
    return noteWorld(st.note.t.weapon[0].pos);
}
// ... its hand's grip there (the weapon's frame and the hand's grip offset in it): what a dot stands for.
[[nodiscard]] glm::vec3 noteGripGoal()
{
    return noteWorld(rigpose::apply(st.note.t.weapon[0], st.note.t.offset[0].pos));
}
} // namespace

void swingTestTick()
{
    if (!stw.on)
    {
        return;
    }
    Studio::Swing&  s    = st.swing;
    testkit::Tally& t    = stw.tally;
    const char*     name = "rigstudio swing";
    stw.waited++;
    const auto next = [&]()
    {
        stw.step++;
        stw.waited = 0;
    };
    if (stw.waited > 72 * 20)
    {
        t.check(false, name, va("timed out (step %d)", stw.step));
        stw.step = 99;
    }
    Frame f;
    switch (stw.step)
    {
        case 0: // NEW, the overhead swing held by Play
            if (st.subject <= 0 || st.subjKind < 0 || st.subjClass < 0 || st.note.ent != st.subject)
            {
                break;
            }
            st.pdKind       = st.subjKind;
            st.pdClass      = st.subjClass;
            st.pdPose       = agpose::Overhead;
            st.pdPhase      = 0;
            st.showPoseData = true;
            st.showTools    = false; // (the shots: the view and the window only)
            st.showOutliner = false;
            st.showTimeline = false;
            st.showProps    = false;
            st.showSequence = false;
            Cvar_SetValueQuick(&vr_rigstudio_onion, 0.f);
            frameSelection();
            snapView(3, false);
            t.check(pickedKind() == 0, name, va("the overhead swing picked (class %d)", st.pdClass));
            play(1, false);
            st.swing.speed = 1.f;
            next();
            break;
        case 1: // its times: meleetell's (NEW)
            if (s.timed && s.heldPose == agpose::Overhead && stw.waited > 4 && frameOf(f))
            {
                float tw, ts, tr;
                sideTimes(1, f.wc, 0, tw, ts, tr);
                const float sp = s.times[0] > 0.f ? tw / s.times[0] : 0.f; // (Enemy Melee Speed's slowing)
                t.check(sp > 0.05f && sp <= 1.0001f && za::fabs(ts / s.times[1] - sp) < 1e-3f &&
                            za::fabs(tr / s.times[3] - sp) < 1e-3f,
                        name,
                        va("NEW's times are meleetell's: %.3f %.3f %.3f (want %.3f %.3f %.3f at %.2fx)",
                           s.times[0],
                           s.times[1],
                           s.times[3],
                           tw,
                           ts,
                           tr,
                           sp));
                t.check(f.wc == mt::classSword, name, va("a sword's class (%d)", f.wc));
                strikeSetTime(s.times[0] - 0.01f); // (held at the chamber: the wind-up's end)
                next();
            }
            break;
        case 2: // at the chamber: the hand there, the dot near it; the chamber raised 6 units
            if (stw.waited == 4)
            {
                ed.key    = KeyChamber; // (its handle shown: the sheet's first shot)
                ed.scroll = true;
            }
            if (stw.waited == 10)
            {
                Cbuf_AddText("screenshot\n");
            }
            if (stw.waited == 14 && frameOf(f))
            {
                stw.hand[0]         = noteGoal();
                stw.hand[1]         = noteHand();
                const glm::vec3 dot = keyWorld(f, f.wc, 0, KeyChamber);
                const float     gap = glm::length(dot - noteGripGoal());
                Con_Printf(
                    "rigstudio swing: chamber dot %.1f %.1f %.1f, weapon goal %.1f %.1f %.1f (%.2f apart), hand "
                    "%.1f %.1f %.1f; fit %.2f %.2f %.2f + %.2f %.2f %.2f, dz %.2f\n",
                    dot.x,
                    dot.y,
                    dot.z,
                    stw.hand[0].x,
                    stw.hand[0].y,
                    stw.hand[0].z,
                    gap,
                    stw.hand[1].x,
                    stw.hand[1].y,
                    stw.hand[1].z,
                    f.scale.x,
                    f.scale.y,
                    f.scale.z,
                    f.shift.x,
                    f.shift.y,
                    f.shift.z,
                    f.dz);
                t.check(gap < 3.f,
                        name,
                        va("the chamber's dot at the hand's goal (its grip on the weapon as set) (%.2f units)", gap));
                pushSwingUndo("test: chamber up");
                mt::Keys& k = mt::data().swing[f.wc][0];
                k.w.z += 6.f;
                mt::touched();
                next();
            }
            break;
        case 3: // the hand moved up with it (NEW: the data file's keys live)
            if (stw.waited == 14)
            {
                const float up  = noteGoal().z - stw.hand[0].z;
                const float upH = noteHand().z - stw.hand[1].z;
                t.check(up > 2.f, name, va("NEW: the edit moves the weapon's goal up %.2f units (the hand %.2f)", up, upH));
                undo();
                t.check(mt::same(mt::data(), stw.kept), name, "undo: the keys as they were");
                next();
            }
            break;
        case 4: // undone: the hand back
            if (stw.waited == 14)
            {
                const float d = glm::length(noteGoal() - stw.hand[0]);
                t.check(d < 0.5f, name, va("undone: the weapon's goal back (%.2f units)", d));
                play(0, false); // OLD
                next();
            }
            break;
        case 5: // OLD: the old times, the file's edit not seen
            if (s.timed && stw.waited > 20 && frameOf(f))
            {
                float tw, ts, tr;
                sideTimes(0, f.wc, 0, tw, ts, tr);
                const float sp = s.times[0] > 0.f ? tw / s.times[0] : 0.f;
                t.check(za::fabs(tw - 0.28f) < 1e-6f && za::fabs(ts - 0.15f) < 1e-6f && sp > 0.05f &&
                            za::fabs(ts / s.times[1] - sp) < 1e-3f,
                        name,
                        va("OLD's times are the old swing's: %.3f %.3f", s.times[0], s.times[1]));
                strikeSetTime(s.times[0] - 0.01f);
                next();
            }
            break;
        case 6:
            if (stw.waited == 14)
            {
                stw.hand[0] = noteGoal();
                pushSwingUndo("test: chamber up (OLD)");
                mt::data().swing[mt::classSword][0].w.z += 6.f;
                mt::touched();
                next();
            }
            break;
        case 7:
            if (stw.waited == 14)
            {
                const float d = glm::length(noteGoal() - stw.hand[0]);
                t.check(d < 0.05f, name, va("OLD: the edit not seen (%.3f units)", d));
                undo();
                ed.trails[0].tips.clear();
                ed.trails[1].tips.clear();
                play(0, true); // Alternate
                next();
            }
            break;
        case 8: // Alternate: round twice, both trails
            if (stw.waited > 1 && s.timed && ed.trails[0].tips.size() > 10 && ed.trails[1].tips.size() > 10 && ed.side == 0)
            {
                t.check(true, name, "Alternate: OLD and NEW in turn, each with its trail");
                Con_Printf("rigstudio swing: trails OLD %d, NEW %d points\n",
                           static_cast<int>(ed.trails[0].tips.size()),
                           static_cast<int>(ed.trails[1].tips.size()));
                s.speed = 0.5f;
                next();
            }
            break;
        case 9: // (held a moment for a screenshot: both trails, the key unpicked)
            if (stw.waited == 30)
            {
                ed.key = KeyNone;
                Cbuf_AddText("screenshot\n");
            }
            if (stw.waited > 72)
            {
                stw.step = 99;
            }
            break;
        default:
            setSide(-1);
            ed.alternate = false;
            s.playing    = false;
            t.check(mt::same(mt::data(), stw.kept), name, "the keys left as they were");
            stw.on = false;
            t.verdict(name);
            break;
    }
}

void swingInit()
{
    Cmd_AddCommand("vr_rigstudio_test_swing", testSwing_f);
}

} // namespace qvr::rigstudio::detail
