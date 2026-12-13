// vr_rigstudio_strike.cpp -- the Rig Studio's tools for polishing the armed humanoids' phase-based acts (RIGSTUDIO.md,
// "The strike timeline and the ghosts"; agent/rigtools, 2026-11-02):
//
// - The strike timeline (the Pose Studio Data window, a strike or the Cast picked): while the subject is held in an act
//   the studio tells QC its time into it each frame (VR_AGK_Hold: weapondrawnpose(g, -1, 19)), and QC tells back its
//   phases' lengths and its keys' times (.vr_rs_times, .vr_rs_trec, .vr_rs_keys: VR_AGK_TellTimes). Play, pause, loop,
//   step a frame, speed 0.05x..2x, and a scrubber showing the phases and the keys. Paused, the act sits on the picked
//   phase's key (as before) until scrubbed or stepped elsewhere; a Pose Keys drag puts it back there.
// - The onion skin (vr_rigstudio_onion*): ghosts of the act before (warm) and after (cool) its time, every onion_step
//   seconds or at its phase points, fading out. Each is the subject as the game solved it at that time (its arms, hands,
//   chest and weapons: relinkSkinned's note, kept by its time as it plays); after an edit the act is played through once
//   at 1x to take them again (Auto Refresh).
// - The IK ghost (Tools > Display; vr_rigstudio_ikghost): for each hand, where its set values put it and its weapon (the
//   targets before the arms' IK and limits) beside the hand and weapon as solved, joined, with what held it off.
// - The fly camera (W A S D, Q E down and up, Shift faster): the camera and its orbit's focus moved together.
//
// All of it drawn with the studio's ImGui lists (translucent, never picked), only while the studio is open.
//
// vr_rigstudio_test_strike (open the studio with a gun: `vr_rigstudio monster_vr_grunt 4`; ends on `rigstudio strike: N
// passed, M failed`): the shove's times from QC, its keys parked and scrubbed (the hands moving), playback's speed, the
// onion's ghosts taken, the IK ghost of an out-of-reach key (undone exactly), the fly camera; screenshots of each.

#include "q_types.h"
#include <stddef.h>
#include "vr_rigstudio_internal.hpp"
#include "vr_progs.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "host.h"
#include "vr_agarms.hpp"
#include "vr_agpose.hpp"
#include "vr_meleetell.hpp"
#include "vr_meleeaudit.hpp"
#include "vr_agoffgrip.hpp"
#include "vr_posestudio.hpp"
#include "vr_rigpose.hpp"
#include "vr_render.hpp"
#include "vr_geom.hpp"
#include "vr_testkit.hpp"

#include "thirdparty/imgui/imgui.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>

#include <stdio.h>

using namespace qvr;
using namespace qvr::rigstudio::detail;

namespace
{

using geom::deg;
constexpr float  frameStep     = 1.f / 72.f;  // s: a step (<, >, the arrow keys) of the act's time
constexpr float  binDt         = 1.f / 144.f; // s: the onion's samples kept this far apart
constexpr int    maxBins       = 400;         // (a 2.7 s act: the longest is 1.45)
constexpr int    maxOnion      = 6;
constexpr double refreshSettle = 0.3; // s (real): an edit's data unchanged this long before Auto Refresh plays it

// The subject as the game solved it at one time of its act (world).
struct GhostWeapon
{
    const qmodel_t* model{nullptr};
    int             pose{0};
    glm::mat4       m{1.f};   // its packed vertices -> the world
    glm::mat4       own{1.f}; // its model's own frame (x forward, y left, z up: weaponLocalGeometry's) -> the world
};
struct GhostPose
{
    bool        valid{false};
    bool        arm[2]{false, false};
    glm::vec3   shoulder[2]{}, elbow[2]{}, hand[2]{};
    glm::vec3   waist{0.f}, chest{0.f};
    GhostWeapon weapon[2];
};

struct Ghosts
{
    GhostPose bins[maxBins];
    int       pose{-1}, kind{-1}, klass{-1};
    za::U32   hash{0};
    double    hashAt{0.0};      // realtime: when the data last changed
    za::U32   refreshedHash{0}; // the data Auto Refresh last played (not again for it)
    bool      refreshing{false};
    float     resumeT{0.f};
    bool      resumeParked{true};
};
Ghosts gh;

// Where the strike keys' controls were drawn last (screen; vr_rigstudio_test_strikekeys' mock mouse aims at them).
struct KeysUiRects
{
    glm::vec2 barAt{0.f};
    float     barW{0.f}, barH{0.f};
    glm::vec2 add{0.f}, remove{0.f};
};
KeysUiRects keysUi;

// vr_rigstudio_test_strike's state.
struct StrikeTest
{
    bool           on{false};
    int            step{0};
    int            waited{0};
    testkit::Tally tally;
    glm::vec3      hand[4]{};
    float          t0{0.f};
    double         s0{0.0};
    agpose::Key    key0;
    int            code{-1};
    glm::vec3      cam0{0.f};
};
StrikeTest stest;

[[nodiscard]] ImU32 col(const glm::vec4& c)
{
    return ImGui::ColorConvertFloat4ToU32(ImVec4{c.r, c.g, c.b, c.a});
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
    edict_t* e = EDICT_NUM(st.subject);
    return e->free ? nullptr : e;
}

// The subject solved lately (its note this frame or a few before).
[[nodiscard]] bool noteFreshNow()
{
    return st.noteFrame >= 0 && host_framecount - st.noteFrame <= 5 && st.note.ent == st.subject && st.subject > 0;
}

[[nodiscard]] Studio::Swing& sw()
{
    return st.swing;
}

// The act's phase points: its phases' bounds and its keys' times, sorted (s).
int phasePoints(float* out, int most)
{
    const Studio::Swing& s = sw();
    float                p[5 + agpose::maxStrikeKeys];
    int                  n  = 0;
    float                at = 0.f;
    p[n++]                  = 0.f;
    for (int i = 0; i < 4; i++)
    {
        at += s.times[i];
        if (s.times[i] > 0.f)
        {
            p[n++] = at;
        }
    }
    for (int k = 0; k < agpose::maxStrikeKeys; k++)
    {
        if (s.has[k])
        {
            p[n++] = s.keys[k];
        }
    }
    // (sorted, the near-equal merged)
    for (int i = 1; i < n; i++)
    {
        for (int j = i; j > 0 && p[j] < p[j - 1]; j--)
        {
            const float x = p[j];
            p[j]          = p[j - 1];
            p[j - 1]      = x;
        }
    }
    int m = 0;
    for (int i = 0; i < n && m < most; i++)
    {
        if (m == 0 || p[i] - out[m - 1] > binDt)
        {
            out[m++] = p[i];
        }
    }
    return m;
}

// The phases' names on the scrubber (by the act: the shove's push, the Cast's raise...).
[[nodiscard]] const char* segmentName(int pose, int seg)
{
    if (pose == agpose::Shove)
    {
        const char* n[4] = {"wind-up", "push", "recover", "back"};
        return n[seg];
    }
    if (pose == agpose::Cast)
    {
        const char* n[4] = {"raise", "hold", "", "lower"};
        return n[seg];
    }
    if (pose == agpose::Bayonet)
    {
        const char* n[4] = {"draw back", "drive", "hold", "back"};
        return n[seg];
    }
    if (pose == agpose::SawThrust)
    {
        const char* n[4] = {"wind-up", "strike", "cut", "recover"};
        return n[seg];
    }
    const char* n[4] = {"wind-up", "strike", "hold", "recover"};
    return n[seg];
}

// The data the ghosts were taken with: the held act's keys, its kind and class's stretch, the aim target, the subject.
[[nodiscard]] za::U32 dataHash()
{
    za::U32    h   = 2166136261u;
    const auto mix = [&](const void* p, za::SizeT n)
    {
        const auto* b = static_cast<const unsigned char*>(p);
        for (za::SizeT i = 0; i < n; i++)
        {
            h = (h ^ b[i]) * 16777619u;
        }
    };
    const Studio::Swing& s = sw();
    const int keys         = agpose::isStrike(s.heldPose) ? agpose::maxStrikeKeys : 1; // (its places in its Time part)
    for (int k = 0; k < keys && s.heldPose >= 0; k++)
    {
        const agpose::Key key = agpose::value(agpose::code(st.subjKind, st.subjClass, s.heldPose, k));
        mix(&key, sizeof(key));
    }
    const float stretch = agpose::stretch(st.subjKind, st.subjClass);
    mix(&stretch, sizeof(stretch));
    mix(&st.aim.at, sizeof(st.aim.at));
    const int misc[5] = {st.aim.on ? 1 : 0, st.subject, s.heldPose, st.subjKind, st.subjClass};
    mix(misc, sizeof(misc));
    return h;
}

void clearGhosts()
{
    for (GhostPose& g : gh.bins)
    {
        g.valid = false;
    }
}

[[nodiscard]] int binOf(float t)
{
    return za::clamp(static_cast<int>(t / binDt + 0.5f), 0, maxBins - 1);
}

// The ghost kept nearest `t` (within two bins), or none.
[[nodiscard]] const GhostPose* ghostAt(float t)
{
    const int b = binOf(t);
    for (int d = 0; d <= 2; d++)
    {
        for (int s = -1; s <= 1; s += 2)
        {
            const int i = b + d * s;
            if (i >= 0 && i < maxBins && gh.bins[i].valid)
            {
                return &gh.bins[i];
            }
        }
    }
    return nullptr;
}

// The onion's times: before (negative k) and after `t`.
int onionTimes(float* times, int* ks, int most)
{
    const float len = strikeLength();
    const int   n   = za::clamp(static_cast<int>(vr_rigstudio_onion_count.value), 1, maxOnion);
    const float t   = sw().t;
    int         m   = 0;
    if (vr_rigstudio_onion_mode.value >= 1.f)
    {
        float     p[5 + agpose::maxStrikeKeys];
        const int np     = phasePoints(p, 5 + agpose::maxStrikeKeys);
        int       before = 0;
        for (int i = np - 1; i >= 0 && before < n && m < most; i--)
        {
            if (p[i] < t - binDt)
            {
                times[m] = p[i];
                ks[m++]  = -(++before);
            }
        }
        int after = 0;
        for (int i = 0; i < np && after < n && m < most; i++)
        {
            if (p[i] > t + binDt)
            {
                times[m] = p[i];
                ks[m++]  = ++after;
            }
        }
        return m;
    }
    const float step = za::clamp(vr_rigstudio_onion_step.value, 0.01f, 0.5f);
    for (int k = 1; k <= n && m < most; k++)
    {
        for (int s = -1; s <= 1 && m < most; s += 2)
        {
            const float at = t + static_cast<float>(s * k) * step;
            if (at >= 0.f && at <= len)
            {
                times[m] = at;
                ks[m++]  = s * k;
            }
        }
    }
    return m;
}

// The subject's model space -> the world (the note's space).
[[nodiscard]] glm::mat4 spaceMatrix(const posestudio::Space& s)
{
    const float y = s.yawDeg * deg;
    glm::mat4   m{1.f};
    m[0] = glm::vec4{za::cos(y) * s.scale, za::sin(y) * s.scale, 0.f, 0.f};
    m[1] = glm::vec4{-za::sin(y) * s.scale, za::cos(y) * s.scale, 0.f, 0.f};
    m[2] = glm::vec4{0.f, 0.f, s.scale, 0.f};
    m[3] = glm::vec4{s.origin, 1.f};
    return m;
}

[[nodiscard]] glm::mat4 rigidMatrix(const rigpose::Rigid& r)
{
    glm::mat4 m = glm::mat4_cast(r.rot);
    m[3]        = glm::vec4{r.pos, 1.f};
    return m;
}

// Weapon entity `num` drawn at `frame` (model space, an entity's frame) of the subject (`space`): its packed vertices
// -> the world (render::entityMatrix's at the origin unturned, then the frame).
bool weaponGhost(int num, const glm::mat4& space, const rigpose::Rigid& frame, GhostWeapon& out)
{
    if (num <= 0 || num >= cl_max_edicts || !cl_entities[num].model || cl_entities[num].model->type != mod_alias)
    {
        return false;
    }
    const entity_t& e = cl_entities[num];
    entity_t        at{};
    at.model = e.model;
    at.scale = e.scale ? e.scale : ENTSCALE_DEFAULT;
    float m0[16];
    render::entityMatrix(at, false, at.scale, glm::vec3{0.f}, m0);
    glm::mat4 f0;
    for (int c = 0; c < 4; c++)
    {
        f0[c] = glm::vec4{m0[c * 4], m0[c * 4 + 1], m0[c * 4 + 2], m0[c * 4 + 3]};
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e.model));
    out.model       = e.model;
    out.pose        = hdr && e.frame >= 0 && e.frame < hdr->numframes ? hdr->frames[e.frame].firstpose : 0;
    out.m           = space * rigidMatrix(frame) * f0;
    out.own         = space * rigidMatrix(frame);
    return true;
}

// The subject's ghost from its note (world).
GhostPose poseFromNote(const posestudio::Note& n)
{
    GhostPose       g;
    const glm::mat4 sm = spaceMatrix(n.space);
    const auto      w  = [&](const glm::vec3& p) { return glm::vec3{sm * glm::vec4{p, 1.f}}; };
    for (int s = 0; s < 2; s++)
    {
        g.arm[s]      = n.placed.shoulder[s] != glm::vec3{0.f};
        g.shoulder[s] = w(n.placed.shoulder[s]);
        g.elbow[s]    = w(n.placed.elbow[s]);
        g.hand[s]     = w(n.placed.hand[s].pos);
        if (n.placed.on[s])
        {
            weaponGhost(s == 0 ? n.prop : n.propL, sm, n.placed.weapon[s], g.weapon[s]);
        }
    }
    g.waist = w(n.waist);
    g.chest = (g.shoulder[0] + g.shoulder[1]) * 0.5f;
    g.valid = true;
    return g;
}

// A weapon's triangles, its faces to the camera only, filled with `c`.
void drawWeaponGhost(ImDrawList* dl, const GhostWeapon& w, const glm::vec4& c)
{
    if (!w.model)
    {
        return;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(w.model)));
    if (!hdr || w.pose < 0 || w.pose >= hdr->numposes)
    {
        return;
    }
    const auto* verts = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes) +
                        static_cast<ptrdiff_t>(w.pose) * hdr->numverts;
    const auto* desc  = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    const auto* idx   = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    const ImU32 fill  = col(c);
    const bool  flip  = glm::determinant(glm::mat3{w.m}) < 0.f;
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        glm::vec3 p[3];
        glm::vec2 s[3];
        bool      ok = true;
        for (int k = 0; k < 3; k++)
        {
            const trivertx_t& t = verts[desc[idx[i + k]].vertindex];
            p[k]                = glm::vec3{w.m * glm::vec4{t.v[0], t.v[1], t.v[2], 1.f}};
            ok                  = ok && project(p[k], s[k]);
        }
        if (!ok)
        {
            continue;
        }
        // (its faces to the camera: either winding, the screen's: no face drawn twice over)
        const float area = (s[1].x - s[0].x) * (s[2].y - s[0].y) - (s[2].x - s[0].x) * (s[1].y - s[0].y);
        if ((area > 0.f) != flip)
        {
            continue;
        }
        dl->AddTriangleFilled(iv(s[0]), iv(s[1]), iv(s[2]), fill);
    }
}

// One ghost: its arms (shoulder, elbow, hand), its chest, its weapons, tinted `c`.
void drawGhostPose(ImDrawList* dl, const GhostPose& g, const glm::vec4& c)
{
    const ImU32 line = col(c);
    const ImU32 dot  = col(glm::vec4{glm::vec3{c}, za::min(1.f, c.a * 1.4f)});
    for (int s = 0; s < 2; s++)
    {
        drawWeaponGhost(dl, g.weapon[s], glm::vec4{glm::vec3{c}, c.a * 0.55f});
        glm::vec2 sh, el, ha;
        if (g.arm[s] && project(g.shoulder[s], sh) && project(g.elbow[s], el) && project(g.hand[s], ha))
        {
            dl->AddLine(iv(sh), iv(el), line, 4.f);
            dl->AddLine(iv(el), iv(ha), line, 4.f);
            dl->AddCircleFilled(iv(el), 3.f, dot, 8);
            dl->AddCircleFilled(iv(ha), 4.5f, dot, 10);
        }
    }
    glm::vec2 wa, ch, s0, s1;
    if (project(g.waist, wa) && project(g.chest, ch))
    {
        dl->AddLine(iv(wa), iv(ch), line, 3.f);
    }
    if (g.arm[0] && g.arm[1] && project(g.shoulder[0], s0) && project(g.shoulder[1], s1))
    {
        dl->AddLine(iv(s0), iv(s1), line, 3.f);
    }
}

void drawOnionSkin(ImDrawList* dl)
{
    const Studio::Swing& s = sw();
    if (vr_rigstudio_onion.value == 0.f || s.heldPose < 0 || !s.timed)
    {
        return;
    }
    float     times[2 * maxOnion + 2];
    int       ks[2 * maxOnion + 2];
    const int m = onionTimes(times, ks, 2 * maxOnion + 2);
    const int n = za::clamp(static_cast<int>(vr_rigstudio_onion_count.value), 1, maxOnion);
    // (the farthest first: the nearest over them)
    for (int far = n; far >= 1; far--)
    {
        for (int i = 0; i < m; i++)
        {
            if (za::abs(ks[i]) != far)
            {
                continue;
            }
            const GhostPose* g = ghostAt(times[i]);
            if (!g)
            {
                continue;
            }
            const float     fade = 1.f - 0.6f * static_cast<float>(far - 1) / static_cast<float>(za::max(n, 2) - 1);
            const glm::vec4 c    = ks[i] < 0 ? glm::vec4{1.f, 0.45f, 0.2f, 0.6f * fade}
                                             : glm::vec4{0.25f, 0.75f, 1.f, 0.6f * fade};
            drawGhostPose(dl, *g, c);
        }
    }
}

// The IK ghost: each hand's set values (its goal before the IK and its limits) beside the hand as solved.
void drawIkGhost(ImDrawList* dl)
{
    const int which = static_cast<int>(vr_rigstudio_ikghost.value);
    if (which <= 0 || !noteFreshNow())
    {
        return;
    }
    const posestudio::Note& n  = st.note;
    const glm::mat4         sm = spaceMatrix(n.space);
    const auto              w  = [&](const glm::vec3& p) { return glm::vec3{sm * glm::vec4{p, 1.f}}; };
    // (the right weapon's wanted frame carries the off hand on its second grip or cupping the right hand)
    const bool offOnGun = n.placed.held2 || n.placed.cupped;
    for (int s = 0; s < 2; s++)
    {
        if (!(which & (1 << s)))
        {
            continue;
        }
        const glm::vec4 c    = s == 0 ? glm::vec4{0.35f, 0.85f, 1.f, 1.f} : glm::vec4{1.f, 0.5f, 0.95f, 1.f};
        rigpose::Rigid  want = n.placed.hand[s];
        bool            have = false;
        GhostWeapon     gw;
        if (s == 1 && offOnGun && n.t.goal[0] == agarms::Goal::Frame && n.placed.on[0])
        {
            // (on the right gun: carried with its wanted frame)
            const glm::mat4 rel = glm::inverse(rigidMatrix(n.placed.weapon[0])) * rigidMatrix(n.placed.hand[1]);
            const glm::mat4 wm  = rigidMatrix(n.t.weapon[0]) * rel;
            want.pos            = glm::vec3{wm[3]};
            want.rot            = glm::quat_cast(glm::mat3{wm});
            have                = true;
        }
        else if (n.t.goal[s] == agarms::Goal::Frame && n.placed.on[s])
        {
            const glm::mat4 rel = glm::inverse(rigidMatrix(n.placed.weapon[s])) * rigidMatrix(n.placed.hand[s]);
            const glm::mat4 wm  = rigidMatrix(n.t.weapon[s]) * rel;
            want.pos            = glm::vec3{wm[3]};
            want.rot            = glm::quat_cast(glm::mat3{wm});
            weaponGhost(s == 0 ? n.prop : n.propL, sm, n.t.weapon[s], gw); // (none: the hand alone)
            have = true;
        }
        else if (n.t.goal[s] == agarms::Goal::Point)
        {
            want.pos = n.t.weapon[s].pos;
            have     = true;
        }
        if (!have)
        {
            continue;
        }
        drawWeaponGhost(dl, gw, glm::vec4{glm::vec3{c}, 0.3f});
        const glm::vec3 wantW = w(want.pos), handW = w(n.placed.hand[s].pos), shW = w(n.placed.shoulder[s]);
        glm::vec2       a, b, sh;
        const float     gap = glm::length(want.pos - n.placed.hand[s].pos) * n.space.scale;
        const float turn = 2.f * glm::degrees(za::acos(za::min(1.f, za::abs(glm::dot(want.rot, n.placed.hand[s].rot)))));
        if (project(wantW, a) && project(handW, b))
        {
            // (the set place: a hollow diamond; to it from the solved hand, dashed)
            const ImU32 cc = col(glm::vec4{glm::vec3{c}, 0.9f});
            dl->AddQuad(ImVec2{a.x, a.y - 7.f}, ImVec2{a.x + 7.f, a.y}, ImVec2{a.x, a.y + 7.f}, ImVec2{a.x - 7.f, a.y}, cc, 2.f);
            const glm::vec2 d   = a - b;
            const float     len = glm::length(d);
            // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
            for (float u = 0.f; u < len; u += 8.f)
            {
                dl->AddLine(iv(b + d * (u / za::max(len, 1e-3f))),
                            iv(b + d * (za::min(u + 4.f, len) / za::max(len, 1e-3f))),
                            cc,
                            1.5f);
            }
            if (project(shW, sh))
            {
                dl->AddLine(iv(sh), iv(a), col(glm::vec4{glm::vec3{c}, 0.35f}), 3.f); // (the arm as set: straight to it)
            }
            char text[160];
            q_snprintf(text,
                       sizeof(text),
                       "%s set: %.1fu %.0fdeg off (reach %.1f, body %.1f, wrist %.0f, elbow %.0f)",
                       s == 0 ? "R" : "L",
                       gap,
                       turn,
                       n.placed.reach[s],
                       n.placed.pushed[s],
                       n.placed.wrist[s],
                       n.placed.poleOff[s]);
            dl->AddText(ImVec2{a.x + 9.f, a.y + 2.f}, cc, text);
        }
        // (the elbow's pole as set: from the solved elbow)
        glm::vec2 e0, e1;
        if (glm::length(n.t.pole[s]) > 1e-3f && project(w(n.placed.elbow[s]), e0) &&
            project(w(n.placed.elbow[s] + glm::normalize(n.t.pole[s]) * 8.f), e1))
        {
            dl->AddLine(iv(e0), iv(e1), col(glm::vec4{glm::vec3{c}, 0.8f}), 2.f);
            dl->AddCircle(iv(e1), 3.f, col(glm::vec4{glm::vec3{c}, 0.8f}), 8, 1.5f);
        }
    }
}

void refreshGhosts()
{
    Studio::Swing& s = sw();
    if (s.heldPose < 0 || !s.timed)
    {
        return;
    }
    gh.refreshing    = true;
    gh.resumeT       = s.t;
    gh.resumeParked  = s.parked;
    gh.refreshedHash = gh.hash;
    Con_DPrintf("rigstudio: the onion's ghosts taken again (data %08x, back to %.3f s)\n", gh.hash, s.t);
    s.t       = 0.f;
    s.playing = true;
    s.parked  = false;
}

void stopRefresh()
{
    if (!gh.refreshing)
    {
        return;
    }
    Studio::Swing& s = sw();
    gh.refreshing    = false;
    s.t              = gh.resumeT;
    s.parked         = gh.resumeParked;
    s.playing        = false;
}

void strikeStatus()
{
    const Studio::Swing& s = sw();
    za::String           keys;
    for (int k = 0; k < agpose::maxStrikeKeys; k++)
    {
        if (s.has[k])
        {
            keys += va(" %d@%.4f", k, static_cast<double>(s.keys[k]));
        }
    }
    Con_Printf("strike: pose %d (%s) t %.4f / %.4f s, phase %d, %s%s%s, speed %.2fx; times %.3f %.3f %.3f %.3f, keys%s\n",
               s.heldPose,
               s.heldPose >= 0 ? agpose::poseName(st.subjClass, s.heldPose) : "none",
               s.t,
               strikeLength(),
               st.pdPhase,
               s.playing ? "playing" : "paused",
               s.parked ? " (on the key)" : "",
               s.loop ? ", loop" : "",
               s.speed,
               s.times[0],
               s.times[1],
               s.times[2],
               s.times[3],
               keys.cStr());
}

// ---- The picked strike's keys: added, removed, retimed (agent/posekeys; agpose::addKey, removeKey, setKeyPlace) ----

[[nodiscard]] agpose::ActTimes actTimes()
{
    agpose::ActTimes a;
    for (int i = 0; i < 4; i++)
    {
        a.t[i] = sw().times[i];
    }
    a.swing = agpose::isSwing(st.pdPose); // (the readable swing's strike multipliers)
    a.punch = agpose::isPunch(st.pdPose); // (the unarmed attacks')
    return a;
}

[[nodiscard]] int pickedCode(int phase)
{
    return agpose::code(st.pdKind, st.pdClass, st.pdPose, phase);
}

// Whether the window's strike is the act held now (its times known: a key's time means its act's).
[[nodiscard]] bool keysEditable()
{
    const Studio::Swing& s = sw();
    return agpose::isStrike(st.pdPose) && s.timed && s.heldPose == st.pdPose && st.subjKind == st.pdKind &&
           st.subjClass == st.pdClass;
}

// The keys' times now (the held act's: the subject's kind and class), each frame and after an edit.
void readKeyTimes()
{
    Studio::Swing& s = sw();
    for (int k = 0; k < agpose::maxStrikeKeys; k++)
    {
        s.has[k] = false;
    }
    if (s.heldPose < 0 || !s.timed || st.subjKind < 0 || st.subjClass < 0)
    {
        return;
    }
    const agpose::ActTimes a = actTimes();
    if (!agpose::isStrike(s.heldPose))
    {
        s.keys[0] = agpose::keyTime(agpose::code(st.subjKind, st.subjClass, s.heldPose, 0), a); // (the Cast's one)
        s.has[0]  = true;
        return;
    }
    agpose::ActKey keys[agpose::maxStrikeKeys];
    const int      n = agpose::actKeys(st.subjKind, st.subjClass, s.heldPose, a, keys);
    for (int i = 0; i < n; i++)
    {
        s.keys[keys[i].phase] = agpose::placeTime(a, keys[i].place);
        s.has[keys[i].phase]  = true;
    }
}

int strikeAddKey()
{
    Studio::Swing& s = sw();
    if (!keysEditable())
    {
        say("Add Key: hold the subject in this strike first (Play), of this kind and class");
        return -1;
    }
    pushPosesUndo("key added");
    const int ph = agpose::addKey(st.pdKind, st.pdClass, st.pdPose, actTimes(), s.t);
    if (ph < 0)
    {
        st.undo.popBack();
        say("Add Key: a key is there already, or all seven in-betweens are in use");
        return -1;
    }
    st.pdPhase = ph;
    readKeyTimes();
    strikePark(); // (on it: as it was there, nothing changed)
    if (agpose::isSwing(st.pdPose) && !agpose::swingOld())
    {
        // (a swing's weapon between two keys goes the straight way, not the keys' mix the key was added with: the
        // server's next pose of the subject fits the key to the weapon as it was: agpose::SwingFit)
        agpose::SwingFit& fit = agpose::swingFit();
        fit.ent               = st.subject;
        fit.code              = pickedCode(ph);
        fit.at                = s.keys[ph];
        fit.frames            = 8;
    }
    say(va("key added at %.3f s (an in-between: edit it as any key)", static_cast<double>(s.keys[ph])));
    return ph;
}

bool strikeRemoveKey()
{
    const int c = pickedCode(st.pdPhase);
    if (!agpose::isStrike(st.pdPose) || st.pdPhase < agpose::numPhases || !agpose::hasKey(c))
    {
        say("Remove Key: only an in-between key (the wind-up's, the blow's and the follow-through's stay)");
        return false;
    }
    const float place = agpose::keyPlace(c);
    pushPosesUndo("key removed");
    agpose::removeKey(c);
    // (the key before it picked: the nearest that stays)
    agpose::ActKey keys[agpose::maxStrikeKeys];
    const int      n    = agpose::actKeys(st.pdKind, st.pdClass, st.pdPose, actTimes(), keys);
    int            pick = 0;
    for (int i = 0; i < n; i++)
    {
        pick = keys[i].place < place ? keys[i].phase : pick;
    }
    st.pdPhase = pick;
    readKeyTimes();
    strikePark();
    say("key removed");
    return true;
}

// The picked key to time `t` (s into the act; kept between its neighbours). `undoable`: an undo step pushed first.
void strikeKeyTime(float t, bool undoable)
{
    if (!keysEditable())
    {
        return;
    }
    const int c = pickedCode(st.pdPhase);
    if (undoable)
    {
        pushPoseUndo(c);
    }
    (void)agpose::setKeyPlace(c, agpose::actPlace(actTimes(), t));
    readKeyTimes();
}

// vr_rigstudio_strike [play | pause | park | t <s> | step <frames> | speed <x> | loop 0|1 | refresh | addkey | delkey |
// keytime <s> | keyreset]...: the strike timeline as its buttons work it; then its state printed.
void strike_f()
{
    Studio::Swing& s = sw();
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        const char* w = Cmd_Argv(i);
        const float v = i + 1 < Cmd_Argc() ? static_cast<float>(Q_atof(Cmd_Argv(i + 1))) : 0.f;
        if (!ZA_STRCMP(w, "play"))
        {
            stopRefresh();
            if (!s.on && s.heldPose < 0)
            {
                swingPlay();
            }
            else
            {
                s.playing = true;
                s.parked  = false;
            }
        }
        else if (!ZA_STRCMP(w, "pause"))
        {
            stopRefresh();
            s.playing = false;
        }
        else if (!ZA_STRCMP(w, "park"))
        {
            strikePark();
        }
        else if (!ZA_STRCMP(w, "t"))
        {
            strikeSetTime(v);
            i++;
        }
        else if (!ZA_STRCMP(w, "step"))
        {
            strikeSetTime(s.t + v * frameStep);
            i++;
        }
        else if (!ZA_STRCMP(w, "speed"))
        {
            s.speed = za::clamp(v, strikeSpeedMin, strikeSpeedMax);
            i++;
        }
        else if (!ZA_STRCMP(w, "loop"))
        {
            s.loop = v != 0.f;
            i++;
        }
        else if (!ZA_STRCMP(w, "refresh"))
        {
            refreshGhosts();
        }
        else if (!ZA_STRCMP(w, "addkey"))
        {
            (void)strikeAddKey();
        }
        else if (!ZA_STRCMP(w, "delkey"))
        {
            (void)strikeRemoveKey();
        }
        else if (!ZA_STRCMP(w, "keytime"))
        {
            strikeKeyTime(v, true);
            i++;
        }
        else if (!ZA_STRCMP(w, "keyreset"))
        {
            pushPoseUndo(pickedCode(st.pdPhase));
            agpose::clearKeyTime(pickedCode(st.pdPhase));
            readKeyTimes();
        }
        else
        {
            Con_Printf(
                "vr_rigstudio_strike [play | pause | park | t <s> | step <frames> | speed <x> | loop 0|1 | refresh | "
                "addkey | delkey | keytime <s> | keyreset]...\n");
            return;
        }
    }
    strikeStatus();
}

void testStrike_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio strike: open the studio with a gun first (vr_rigstudio monster_vr_grunt 4)\n");
        testkit::verdict("rigstudio strike", 0, 1);
        return;
    }
    stest    = StrikeTest{};
    stest.on = true;
    Con_Printf("rigstudio strike: begun\n");
}

} // namespace

namespace qvr::rigstudio::detail
{

bool timedPose(int pose)
{
    return agpose::isStrike(pose) || pose == agpose::Cast;
}

float strikeLength()
{
    const Studio::Swing& s = sw();
    return s.timed ? s.times[0] + s.times[1] + s.times[2] + s.times[3] : 0.f;
}

void strikeSetTime(float t)
{
    Studio::Swing& s = sw();
    stopRefresh();
    const float len = strikeLength();
    s.t             = za::clamp(t, 0.f, len > 0.f ? len : t);
    s.playing       = false;
    s.parked        = false;
}

void strikePark()
{
    Studio::Swing& s = sw();
    stopRefresh();
    s.playing = false;
    s.parked  = true;
}

glm::vec3 strikeQuery(int ent)
{
    Studio::Swing& s = sw();
    if (!st.open || ent != st.subject || st.subject <= 0)
    {
        return glm::vec3{1.f, 0.f, 0.f};
    }
    const float speed = za::clamp(s.speed, 0.1f, 1.f); // (QC's own play by count: as Swing Speed was)
    if (s.heldPose < 0)
    {
        return glm::vec3{s.seen ? speed : 1.f, 0.f, 0.f};
    }
    if (s.parked && s.timed)
    {
        const int k = za::clamp(s.heldPhase, 0, agpose::maxStrikeKeys - 1);
        s.t         = s.keys[s.has[k] ? k : 0];
    }
    s.sentT = s.t;
    return glm::vec3{speed, s.t, 1.f};
}

void strikeServerFrame()
{
    Studio::Swing& s   = sw();
    const double   now = sv.qcvm.time;
    const float    dt  = s.lastServer >= 0.0 ? static_cast<float>(za::clamp(now - s.lastServer, 0.0, 0.1)) : 0.f;
    s.lastServer       = now;
    // QC's times for the held act (VR_AGK_TellTimes)
    if (edict_t* e = s.heldPose >= 0 ? subjectEd() : nullptr)
    {
        const glm::vec3 tm  = progs::fieldVec(e, progs::fields().vr_rs_times);
        const float     rec = progs::fieldFloatOr(e, progs::fields().vr_rs_trec, 0.f);
        if (tm.x + tm.y + tm.z + rec > 0.f)
        {
            s.times[0] = tm.x;
            s.times[1] = tm.y;
            s.times[2] = tm.z;
            s.times[3] = rec;
            s.timed    = true;
        }
    }
    readKeyTimes(); // (its keys' times: their places in these times)
    // A Pose Keys drag: the act on the picked phase's key (the key whole, as the handles map it)
    if (st.dragging && (st.dragKind == 11 || st.dragKind == 12) && !s.parked)
    {
        strikePark();
    }
    const float len = strikeLength();
    if (s.playing && len > 0.f)
    {
        const bool refresh = gh.refreshing;
        s.t += dt * (refresh ? 1.f : za::clamp(s.speed, strikeSpeedMin, strikeSpeedMax));
        if (s.t >= len)
        {
            if (refresh)
            {
                stopRefresh();
            }
            else if (s.loop)
            {
                s.t -= len * za::floor(s.t / len);
            }
            else
            {
                s.t       = len;
                s.playing = false;
                s.parked  = true; // (played once: back on the picked phase's key, as Swing held it)
            }
        }
    }
    else if (!s.playing && gh.refreshing)
    {
        stopRefresh();
    }
    // The onion's ghosts: dropped when their act or its data change; played again once the data settle (Auto Refresh)
    const za::U32 h = dataHash();
    if (s.heldPose != gh.pose || st.subjKind != gh.kind || st.subjClass != gh.klass)
    {
        clearGhosts();
        gh.pose          = s.heldPose;
        gh.kind          = st.subjKind;
        gh.klass         = st.subjClass;
        gh.refreshedHash = 0;
    }
    if (h != gh.hash)
    {
        gh.hash   = h;
        gh.hashAt = realtime;
        clearGhosts();
    }
    if (vr_rigstudio_onion.value != 0.f && s.heldPose >= 0 && s.timed && !s.playing && !gh.refreshing && !st.dragging &&
        gh.refreshedHash != gh.hash && realtime - gh.hashAt > refreshSettle)
    {
        float     times[2 * maxOnion + 2];
        int       ks[2 * maxOnion + 2];
        const int m       = onionTimes(times, ks, 2 * maxOnion + 2);
        bool      missing = false;
        for (int i = 0; i < m; i++)
        {
            missing = missing || !ghostAt(times[i]);
        }
        if (missing)
        {
            refreshGhosts();
        }
    }
}

void ghostNote()
{
    const Studio::Swing& s = sw();
    if (s.heldPose < 0 || !s.timed || s.heldPose != gh.pose)
    {
        return;
    }
    gh.bins[binOf(s.sentT)] = poseFromNote(st.note);
}

void drawGhosts(ImDrawList* dl)
{
    drawOnionSkin(dl);
    drawIkGhost(dl);
}

void flyCamera(const glm::vec3& move, bool fast, float dt)
{
    if (move == glm::vec3{0.f})
    {
        return;
    }
    const float     speed = za::max(vr_rigstudio_fly_speed.value, 1.f) * (fast ? 3.f : 1.f);
    const glm::vec3 d     = st.view.fwd * move.x + st.view.right * move.y + glm::vec3{0.f, 0.f, 1.f} * move.z;
    st.cam.focus += d * (speed * za::min(dt, 0.1f)); // (the focus with it: the camera as it was, moved)
}

void strikeTimelineUi()
{
    Studio::Swing& s = sw();
    if (!timedPose(st.pdPose))
    {
        return;
    }
    ImGui::SeparatorText("Timeline");
    const bool  held = s.heldPose >= 0;
    const float len  = strikeLength();
    // Play / pause, to the start, a frame back and on, loop, speed
    if (ImGui::Button(s.playing && !gh.refreshing ? "Pause" : "Play"))
    {
        if (s.playing)
        {
            stopRefresh();
            s.playing = false;
        }
        else if (!held || (s.parked && !s.on))
        {
            swingPlay(); // (held in the act if not yet, from its start)
        }
        else
        {
            stopRefresh();
            s.t       = len > 0.f && s.t >= len - 1e-4f ? 0.f : s.t;
            s.playing = true;
            s.parked  = false;
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("|<"))
    {
        strikeSetTime(0.f);
    }
    ImGui::SameLine();
    if (ImGui::Button("<"))
    {
        strikeSetTime(s.t - frameStep);
    }
    ImGui::SameLine();
    if (ImGui::Button(">"))
    {
        strikeSetTime(s.t + frameStep);
    }
    ImGui::SameLine();
    if (ImGui::Button("Key"))
    {
        strikePark();
    }
    ImGui::SameLine();
    ImGui::Checkbox("Loop", &s.loop);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 7.f);
    ImGui::SliderFloat("Speed",
                       &s.speed,
                       strikeSpeedMin,
                       strikeSpeedMax,
                       "%.2fx",
                       ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_Logarithmic);
    if (s.on)
    {
        ImGui::SameLine();
        if (ImGui::Button("Let Go"))
        {
            stopRefresh();
            s.on      = false;
            s.playing = false;
        }
    }
    helpMarker(
        "The act as the game plays it (QC's times: VR_AGP_Times), at Speed (0.05x..2x). Play (Space): from where it "
        "is (the start when at its end); not looping, it stops back on the picked phase's key. |< the start, < > a "
        "frame (1/72 s; the Left and Right keys), Key: back on the picked phase's key (paused; where it sits, and "
        "where a Pose Keys drag puts it). Drag on the bar to scrub; drag a strike's key (a diamond: the "
        "in-betweens blue) to retime it. Let Go: the subject no longer held in the act "
        "(outside the Pose Keys tool). The subject must be of this kind and class (Follow the Subject).");
    if (st.pdPose == agpose::Bayonet)
    {
        // (thrusttune: the thrust in the world, looping at a dummy side on; Debug > Tests' Bayonet Thrust Loop)
        if (ImGui::Button("Loop in the World"))
        {
            Cbuf_AddText("vr_rigstudio_close\nvr_agrunt_test 243\n");
        }
        ImGui::SameLine();
        if (ImGui::Button("Stop the Loop"))
        {
            Cbuf_AddText("vr_agrunt_test 245\n");
        }
        helpMarker(
            "Closes the studio and spawns a bayonet grunt (vr_agrunt_test_kind's kind) 110 units "
            "ahead thrusting on a loop at a dummy, side on, harmless: its look these keys, its timing and step "
            "Debug > Tunables > Combat > Armed Grunts > Bayonet Thrust (read live; vr_slowmo for slow motion). Open "
            "the studio again to edit while it loops (with Hold Still off). Here, Loop and Speed above play the "
            "held subject's thrust over and over, slowed.");
    }
    if (st.subject > 0 && (st.subjKind != st.pdKind || st.subjClass != st.pdClass))
    {
        ImGui::TextDisabled("Timeline: the subject holds another kind or class");
    }
    // The scrubber: the phases, the keys (the picked one bright), the onion's times, the time
    const float  w = za::max(ImGui::GetContentRegionAvail().x, 120.f);
    const float  h = ImGui::GetFontSize() * 2.6f;
    const ImVec2 o = ImGui::GetCursorScreenPos();
    keysUi.barAt   = glm::vec2{o.x, o.y};
    keysUi.barW    = w;
    keysUi.barH    = h;
    ImGui::InvisibleButton("##strikebar", ImVec2{w, h});
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(o, ImVec2{o.x + w, o.y + h}, col(glm::vec4{0.12f, 0.12f, 0.14f, 1.f}), 3.f);
    if (!held || len <= 0.f)
    {
        dl->AddText(ImVec2{o.x + 6.f, o.y + 6.f},
                    col(glm::vec4{0.7f, 0.7f, 0.7f, 1.f}),
                    "Play (or the Pose Keys tool) holds the subject in this act: its timeline then shows here.");
        return;
    }
    const auto  xOf    = [&](float t) { return o.x + w * za::clamp(t / len, 0.f, 1.f); };
    const float mouseT = (ImGui::GetIO().MousePos.x - o.x) / w * len;
    if (ImGui::IsItemActivated())
    {
        // (pressed on a key's diamond: that key picked, dragged to retime it (a strike's); else scrubbing)
        s.keyDrag  = -1;
        float best = 7.f;
        for (int k = 0; k < agpose::maxStrikeKeys; k++)
        {
            const float d = za::abs(ImGui::GetIO().MousePos.x - xOf(s.keys[k]));
            if (s.has[k] && d < best && ImGui::GetIO().MousePos.y < o.y + h * 0.45f)
            {
                best      = d;
                s.keyDrag = k;
            }
        }
        if (s.keyDrag >= 0 && agpose::isStrike(s.heldPose))
        {
            st.pdPhase = s.keyDrag;
            strikePark();
            if (keysEditable())
            {
                pushPoseUndo(pickedCode(st.pdPhase));
            }
            else
            {
                s.keyDrag = -1;
            }
        }
    }
    if (!ImGui::IsItemActive())
    {
        s.keyDrag = -1;
    }
    if (ImGui::IsItemActive() && ImGui::IsMouseDown(ImGuiMouseButton_Left))
    {
        if (s.keyDrag >= 0)
        {
            strikeKeyTime(mouseT, false); // (the act sits on it as it moves)
            strikePark();
        }
        else
        {
            strikeSetTime(mouseT);
        }
    }
    const glm::vec4 segCol[4] =
        {{0.25f, 0.35f, 0.55f, 1.f}, {0.6f, 0.3f, 0.25f, 1.f}, {0.55f, 0.45f, 0.2f, 1.f}, {0.25f, 0.45f, 0.3f, 1.f}};
    float       at     = 0.f;
    const float barTop = o.y + h * 0.45f;
    for (int i = 0; i < 4; i++)
    {
        if (s.times[i] <= 0.f)
        {
            continue;
        }
        const float x0 = xOf(at), x1 = xOf(at + s.times[i]);
        dl->AddRectFilled(ImVec2{x0, barTop}, ImVec2{x1, o.y + h - 2.f}, col(segCol[i]));
        dl->AddLine(ImVec2{x0, o.y + 2.f}, ImVec2{x0, o.y + h - 2.f}, col(glm::vec4{0.8f, 0.8f, 0.8f, 0.5f}), 1.f);
        const char* name = segmentName(s.heldPose, i);
        if (x1 - x0 > ImGui::CalcTextSize(name).x + 4.f)
        {
            dl->AddText(ImVec2{x0 + 3.f, barTop + 1.f}, col(glm::vec4{0.95f, 0.95f, 0.95f, 0.9f}), name);
        }
        at += s.times[i];
    }
    const bool strike = agpose::isStrike(s.heldPose);
    for (int k = 0; k < agpose::maxStrikeKeys; k++)
    {
        if (!s.has[k])
        {
            continue;
        }
        const float     x      = xOf(s.keys[k]);
        const float     y      = o.y + h * 0.25f;
        const bool      picked = k == st.pdPhase || !strike;
        const glm::vec4 kcv    = picked                   ? glm::vec4{1.f, 0.85f, 0.2f, 1.f}
                                 : k >= agpose::numPhases ? glm::vec4{0.55f, 0.85f, 1.f, 0.9f} // (an in-between: blue)
                                                          : glm::vec4{0.85f, 0.85f, 0.85f, 0.85f};
        const float     r      = k >= agpose::numPhases ? 4.f : 5.f;
        dl->AddQuadFilled(ImVec2{x, y - r}, ImVec2{x + r, y}, ImVec2{x, y + r}, ImVec2{x - r, y}, col(kcv));
        if (ImGui::IsMouseHoveringRect(ImVec2{x - 6.f, o.y}, ImVec2{x + 6.f, o.y + h * 0.45f}))
        {
            ImGui::SetTooltip("key %d: %s at %.3f s%s",
                              k,
                              strike ? agpose::phaseName(s.heldPose, k) : "the Cast",
                              static_cast<double>(s.keys[k]),
                              strike ? " (drag to retime it)" : "");
        }
    }
    if (vr_rigstudio_onion.value != 0.f)
    {
        float     times[2 * maxOnion + 2];
        int       ks[2 * maxOnion + 2];
        const int m = onionTimes(times, ks, 2 * maxOnion + 2);
        for (int i = 0; i < m; i++)
        {
            const float     x = xOf(times[i]);
            const glm::vec4 c = ks[i] < 0 ? glm::vec4{1.f, 0.45f, 0.2f, 0.9f} : glm::vec4{0.25f, 0.75f, 1.f, 0.9f};
            dl->AddLine(ImVec2{x, o.y + h * 0.45f}, ImVec2{x, o.y + h - 2.f}, col(c), ghostAt(times[i]) ? 2.f : 1.f);
        }
    }
    const float px = xOf(s.t);
    dl->AddLine(ImVec2{px, o.y}, ImVec2{px, o.y + h}, col(glm::vec4{1.f, 1.f, 1.f, 1.f}), 2.f);
    ImGui::Text("%.3f / %.3f s (%.0f%%)%s%s",
                s.t,
                len,
                100.f * s.t / len,
                s.parked ? "  on the key" : "",
                gh.refreshing ? "  (taking the ghosts)" : "");
    // The onion skin
    bool onion = vr_rigstudio_onion.value != 0.f;
    if (ImGui::Checkbox("Onion Skin", &onion))
    {
        Cvar_SetValueQuick(&vr_rigstudio_onion, onion ? 1.f : 0.f);
    }
    if (onion)
    {
        ImGui::SameLine();
        int n = za::clamp(static_cast<int>(vr_rigstudio_onion_count.value), 1, maxOnion);
        ImGui::SetNextItemWidth(ImGui::GetFontSize() * 5.f);
        if (ImGui::SliderInt("Each Way", &n, 1, maxOnion))
        {
            Cvar_SetValueQuick(&vr_rigstudio_onion_count, static_cast<float>(n));
        }
        int mode = vr_rigstudio_onion_mode.value >= 1.f ? 1 : 0;
        ImGui::SetNextItemWidth(ImGui::GetFontSize() * 8.f);
        const char* modes[] = {"Every Step", "Phase Points"};
        if (ImGui::Combo("Spacing", &mode, modes, 2))
        {
            Cvar_SetValueQuick(&vr_rigstudio_onion_mode, static_cast<float>(mode));
        }
        if (mode == 0)
        {
            ImGui::SameLine();
            float step = za::clamp(vr_rigstudio_onion_step.value, 0.01f, 0.5f);
            ImGui::SetNextItemWidth(ImGui::GetFontSize() * 6.f);
            if (ImGui::SliderFloat("Step", &step, 0.01f, 0.5f, "%.3f s", ImGuiSliderFlags_Logarithmic))
            {
                Cvar_SetValueQuick(&vr_rigstudio_onion_step, step);
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Refresh"))
        {
            refreshGhosts();
        }
        helpMarker(
            "Ghosts of the act before (orange) and after (blue) its time, fading with distance: every Step seconds, "
            "or at its phase points (its phases' bounds and its keys). Each is the subject as the game solved it at "
            "that time (its arms, hands, chest and weapons), kept as the act plays; after an edit the act plays once "
            "at 1x to take them again (or press Refresh). Never picked.");
    }
}

void strikeKeysUi()
{
    if (!agpose::isStrike(st.pdPose))
    {
        st.pdPhase = 0;
        return;
    }
    Studio::Swing&         s          = sw();
    const bool             timesKnown = keysEditable();
    const agpose::ActTimes a          = actTimes();
    agpose::ActKey         keys[agpose::maxStrikeKeys];
    const int              n  = agpose::actKeys(st.pdKind, st.pdClass, st.pdPose, a, keys);
    int                    at = 0;
    for (int i = 0; i < n; i++)
    {
        at = keys[i].phase == st.pdPhase ? i : at;
    }
    st.pdPhase       = n > 0 ? keys[at].phase : 0;
    const auto label = [&](char* out, za::SizeT size, int i)
    {
        const char* name = agpose::phaseName(st.pdPose, keys[i].phase);
        if (timesKnown)
        {
            snprintf(out, size, "%d. %s (%.3f s)", i + 1, name, static_cast<double>(agpose::placeTime(a, keys[i].place)));
        }
        else
        {
            snprintf(out, size, "%d. %s", i + 1, name);
        }
    };
    // The keys in the act's order (the named three and any in-betweens), < > the one before and after
    char text[96];
    label(text, sizeof(text), at);
    if (ImGui::ArrowButton("##keyprev", ImGuiDir_Left) && at > 0)
    {
        st.pdPhase = keys[at - 1].phase;
        strikePark();
    }
    ImGui::SameLine();
    if (ImGui::ArrowButton("##keynext", ImGuiDir_Right) && at + 1 < n)
    {
        st.pdPhase = keys[at + 1].phase;
        strikePark();
    }
    ImGui::SameLine();
    if (ImGui::BeginCombo("Key", text))
    {
        for (int i = 0; i < n; i++)
        {
            char item[96];
            label(item, sizeof(item), i);
            if (ImGui::Selectable(item, i == at))
            {
                st.pdPhase = keys[i].phase;
                strikePark(); // (the timeline on the picked key)
            }
        }
        ImGui::EndCombo();
    }
    helpMarker(
        "A strike's keys in its act's order: its wind-up's, its blow's and its follow-through's (always there) "
        "and the in-betweens you add. The game blends the two either side of the act's time (the stance before "
        "the first and after the last), along the act as the three always moved. The act's phases (the wind-up, "
        "the strike, the hold, the recovery) and the blow (when it lands, a parry's timing, the sounds) are the "
        "game's: the keys change the look, never when the blow lands.");
    if (!timesKnown)
    {
        ImGui::TextDisabled("Key Time, Add Key: Play holds the subject in this strike (this kind and class)");
        return;
    }
    // The picked key's time (s into the act, at 1x), its place among the phases
    const int c = pickedCode(st.pdPhase);
    float     t = s.keys[st.pdPhase];
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 8.f);
    const bool moved = ImGui::DragFloat("Key Time", &t, 0.001f, 0.f, strikeLength(), "%.3f s", ImGuiSliderFlags_AlwaysClamp);
    if (ImGui::IsItemActivated())
    {
        pushPoseUndo(c);
    }
    if (moved)
    {
        strikeKeyTime(t, false);
        strikePark();
    }
    const float place = agpose::keyPlace(c);
    const int   seg   = za::clamp(static_cast<int>(place), 0, 3);
    ImGui::SameLine();
    ImGui::TextDisabled("%s %.0f%%",
                        segmentName(st.pdPose, seg),
                        static_cast<double>((place - static_cast<float>(seg)) * 100.f));
    const bool named = st.pdPhase < agpose::numPhases;
    if (named && agpose::value(c).v[agpose::Time].y != 0.f)
    {
        ImGui::SameLine();
        if (ImGui::SmallButton("Default Time"))
        {
            pushPoseUndo(c);
            agpose::clearKeyTime(c);
            readKeyTimes();
            strikePark();
        }
    }
    const auto middle = []
    {
        const ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        return glm::vec2{(a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f};
    };
    const bool add = ImGui::Button("Add Key at Playhead");
    keysUi.add     = middle();
    if (add)
    {
        (void)strikeAddKey();
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(named);
    const bool remove = ImGui::Button("Remove Key");
    keysUi.remove     = middle();
    if (remove)
    {
        (void)strikeRemoveKey();
    }
    ImGui::EndDisabled();
    helpMarker(
        "Key Time: when the picked key is whole (s into the act at 1x; drag its diamond on the bar too), kept "
        "between its neighbours; saved as its place in the act's phases (the strike 50%: halfway through the "
        "strike), so a slowed or heavier swing keeps it at the same point. Default Time: a named key back on its "
        "own place. Add Key at Playhead: an in-between key where the playhead is, set to the pose there (nothing "
        "changes until you edit it; up to seven). Remove Key: the picked in-between. Ctrl+Z undoes each.");
}

void ghostsDisplayUi()
{
    const int which = static_cast<int>(vr_rigstudio_ikghost.value);
    bool      r = (which & 1) != 0, l = (which & 2) != 0;
    bool      changed = ImGui::Checkbox("IK Ghost: Right", &r);
    ImGui::SameLine();
    changed |= ImGui::Checkbox("Left", &l);
    if (changed)
    {
        Cvar_SetValueQuick(&vr_rigstudio_ikghost, static_cast<float>((r ? 1 : 0) | (l ? 2 : 0)));
    }
    helpMarker(
        "Where each hand's set values put it, before the arms' IK and their limits: its weapon there (translucent; "
        "the right blue, the left pink), a hollow diamond at the hand as set, a dashed line from the hand as solved, "
        "the arm straight from its shoulder, the elbow's pole as set, and how far off it was held (units, degrees) "
        "and by what: its reach, the body, the wrist's limit, the elbow off its pole. The off hand on the gun rides "
        "on the right weapon's ghost. vr_rigstudio_ikghost.");
}

namespace
{

// vr_rigstudio_test_strikekeys (open the studio with a melee weapon: `vr_rigstudio monster_vr_grunt 13`; ends on
// `rigstudio strikekeys: N passed, M failed`): the Horizontal strike's keys. An in-between added halfway between the
// wind-up's and the blow's keys (the keys as blended at five times unchanged, the hand drawn there unchanged), edited
// (the weapon's goal moves with it: the game blends it), retimed (kept between its neighbours; undone), the blow's
// key retimed and put back (Default Time); the text saved and read back (the key exactly), the act's times unchanged
// (the blow lands when it did); removed (the blend back as it was), the removal undone and the text put back exactly.
struct KeysTest
{
    bool           on{false};
    int            step{0};
    int            waited{0};
    testkit::Tally tally;
    za::String     text0;
    float          times0[4]{};
    float          keys0[agpose::numPhases]{};
    float          sample[5]{};
    agpose::Key    blend0[5];
    int            phase{-1};
    glm::vec3      hand0{0.f}, hand1{0.f}, target0{0.f};
    float          keyT{0.f};
    int            undos{0};
    int            pose{agpose::Horizontal}; // (the Overhead where the Horizontal has in-between keys already)
    int            fitted0{0};
};
KeysTest ktest;

[[nodiscard]] float keyDiff(const agpose::Key& a, const agpose::Key& b)
{
    float most = 0.f;
    for (int p = 0; p < agpose::Time; p++)
    {
        most = za::max(most, glm::length(a.v[p] - b.v[p]));
    }
    return most;
}

[[nodiscard]] int keyCount()
{
    int n = 0;
    for (const bool h : sw().has)
    {
        n += h ? 1 : 0;
    }
    return n;
}

void testStrikeKeys_f()
{
    if (!st.open)
    {
        Cbuf_AddText("vr_rigstudio monster_vr_grunt 13\n"); // (its own enemy: a sword grunt)
    }
    ktest       = KeysTest{};
    ktest.on    = true;
    ktest.text0 = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
    Con_Printf("rigstudio strikekeys: begun\n");
}

void strikeKeysTestTick()
{
    if (!ktest.on)
    {
        return;
    }
    Studio::Swing&  s    = sw();
    testkit::Tally& t    = ktest.tally;
    const char*     name = "rigstudio strikekeys";
    ktest.waited++;
    const auto next = [&]()
    {
        ktest.step++;
        ktest.waited = 0;
    };
    const auto hand = [&]()
    {
        const glm::mat4 sm = spaceMatrix(st.note.space);
        return glm::vec3{sm * glm::vec4{st.note.placed.hand[0].pos, 1.f}};
    };
    const auto blendMoved = [&]()
    {
        float most = 0.f;
        for (int i = 0; i < 5; i++)
        {
            most = za::max(most,
                           keyDiff(agpose::keyAt(st.pdKind, st.pdClass, st.pdPose, actTimes(), ktest.sample[i]),
                                   ktest.blend0[i]));
        }
        return most;
    };
    if (ktest.waited > 72 * 20)
    {
        t.check(false, name, va("timed out (step %d)", ktest.step));
        ktest.step = 99;
    }
    switch (ktest.step)
    {
        case 0: // the Horizontal strike held by Play (the subject's kind and class)
            if (st.subject <= 0 || st.subjKind < 0 || st.subjClass < 0 || !noteFreshNow())
            {
                break;
            }
            st.pdKind  = st.subjKind;
            st.pdClass = st.subjClass;
            st.pdPose  = ktest.pose;
            st.pdPhase = 0;
            Cvar_SetValueQuick(&vr_rigstudio_onion, 0.f);
            st.showPoseData = true;
            frameSelection();
            swingPlay();
            s.speed = 1.f;
            s.loop  = false;
            next();
            break;
        case 1:
            if (s.timed && s.heldPose == ktest.pose && !s.playing && ktest.waited > 2)
            {
                if (keyCount() != agpose::numPhases && ktest.pose == agpose::Horizontal)
                {
                    // (its Horizontal has in-between keys, the shipped sword's: the Overhead's named three)
                    ktest.pose   = agpose::Overhead;
                    ktest.step   = 0;
                    ktest.waited = 0;
                    break;
                }
                t.check(keyCount() == agpose::numPhases, name, va("the strike's keys: %d (want the named 3)", keyCount()));
                for (int i = 0; i < 4; i++)
                {
                    ktest.times0[i] = s.times[i];
                }
                for (int k = 0; k < agpose::numPhases; k++)
                {
                    ktest.keys0[k] = s.keys[k];
                }
                const float a = s.keys[0], b = s.keys[1];
                const float at[5] =
                    {a + (b - a) * 0.2f, a + (b - a) * 0.4f, a + (b - a) * 0.5f, a + (b - a) * 0.7f, (b + s.keys[2]) * 0.5f};
                for (int i = 0; i < 5; i++)
                {
                    ktest.sample[i] = at[i];
                    ktest.blend0[i] = agpose::keyAt(st.pdKind, st.pdClass, st.pdPose, actTimes(), at[i]);
                }
                Con_Printf("rigstudio strikekeys: %s, class %d: times %.3f %.3f %.3f %.3f, keys %.4f %.4f %.4f\n",
                           agpose::poseName(st.pdClass, st.pdPose),
                           st.pdClass,
                           s.times[0],
                           s.times[1],
                           s.times[2],
                           s.times[3],
                           s.keys[0],
                           s.keys[1],
                           s.keys[2]);
                strikeSetTime(ktest.sample[2]); // (halfway between the wind-up's and the blow's keys)
                next();
            }
            break;
        case 2: // an in-between added there: nothing changes
            if (ktest.waited == 12)
            {
                ktest.hand0   = hand();
                ktest.target0 = st.note.t.weapon[0].pos;
                ktest.fitted0 = agpose::swingFit().fitted;
                ktest.phase   = strikeAddKey();
                const bool ok = t.check(ktest.phase >= agpose::numPhases && keyCount() == agpose::numPhases + 1,
                                        name,
                                        va("added: phase %d, %d keys", ktest.phase, keyCount()));
                if (ok)
                {
                    const float kt = s.keys[ktest.phase];
                    t.check(za::abs(kt - ktest.sample[2]) < 0.002f && kt > s.keys[0] && kt < s.keys[1],
                            name,
                            va("at the playhead between its neighbours: %.4f (%.4f .. %.4f)", kt, s.keys[0], s.keys[1]));
                    const float moved = blendMoved();
                    t.check(moved < 0.06f, name, va("the blend unchanged at five times: %.4f at most", moved));
                }
                next();
            }
            break;
        case 3: // the hand drawn on it where it was; then the key edited: the hand with it
            if (ktest.waited == 12)
            {
                ktest.hand1    = hand();
                const float d  = glm::length(ktest.hand1 - ktest.hand0);
                const float dt = glm::length(st.note.t.weapon[0].pos - ktest.target0);
                t.check(d < 0.1f && dt < 0.1f,
                        name,
                        va("the hand drawn where it was before the add: %.3f units (its weapon's goal %.3f)", d, dt));
                if (agpose::isSwing(st.pdPose) && !agpose::isGunClass(st.pdClass))
                {
                    const agpose::SwingFit& fit = agpose::swingFit();
                    t.check(fit.fitted == ktest.fitted0 + 1 && fit.lastOff < 0.05f && fit.lastTurn < 0.5f,
                            name,
                            va("the added key fitted to the weapon on its straight way: %d fit, %.3f units and %.2f "
                               "degrees from where it was",
                               fit.fitted - ktest.fitted0,
                               fit.lastOff,
                               fit.lastTurn));
                }
                ktest.target0 = st.note.t.weapon[0].pos;
                const int c   = pickedCode(ktest.phase);
                pushPoseUndo(c);
                agpose::Key k = agpose::value(c);
                k.v[agpose::RPos].z += 8.f;
                agpose::set(c, k);
                next();
            }
            break;
        case 4:
            if (ktest.waited == 12)
            {
                // (the game's goal for the weapon, before the arm's IK and reach: QC's blend of the keys, whole on this one)
                const glm::vec3 dg = st.note.t.weapon[0].pos - ktest.target0;
                t.check(za::abs(dg.z - 8.f) < 0.3f && za::abs(dg.x) + za::abs(dg.y) < 0.3f,
                        name,
                        va("the edited in-between played: the weapon's goal moved %.2f %.2f %.2f (want 0 0 8; the hand %.2f, in "
                           "reach as it allows)",
                           dg.x,
                           dg.y,
                           dg.z,
                           glm::length(hand() - ktest.hand1)));
                Cbuf_AddText("screenshot\n");
                // retimed: 0.02 s on; then past the blow's key (kept before it), undone
                const float kt = s.keys[ktest.phase];
                strikeKeyTime(kt + 0.02f, true);
                t.check(za::abs(s.keys[ktest.phase] - (kt + 0.02f)) < 0.002f,
                        name,
                        va("retimed: %.4f (want %.4f)", s.keys[ktest.phase], kt + 0.02f));
                ktest.keyT = s.keys[ktest.phase];
                strikeKeyTime(s.keys[1] + 0.1f, true);
                t.check(s.keys[ktest.phase] < s.keys[1] && s.keys[ktest.phase] > s.keys[1] - 0.01f,
                        name,
                        va("dragged past the blow: kept before it (%.4f < %.4f)", s.keys[ktest.phase], s.keys[1]));
                undo();
                readKeyTimes();
                t.check(za::abs(s.keys[ktest.phase] - ktest.keyT) < 1e-4f, name, va("undone: %.4f", s.keys[ktest.phase]));
                // the blow's key retimed, then on its own place again
                st.pdPhase = 1;
                strikeKeyTime(ktest.keys0[1] + 0.01f, true);
                const float moved = s.keys[1];
                pushPoseUndo(pickedCode(1));
                agpose::clearKeyTime(pickedCode(1));
                readKeyTimes();
                t.check(za::abs(moved - ktest.keys0[1] - 0.01f) < 0.002f && za::abs(s.keys[1] - ktest.keys0[1]) < 1e-5f,
                        name,
                        va("the blow's key retimed %.4f, Default Time %.4f (was %.4f)", moved, s.keys[1], ktest.keys0[1]));
                st.pdPhase = ktest.phase;
                strikePark();
                next();
            }
            break;
        case 5: // the in-between's diamond dragged 0.02 s on by the mock mouse: picked, retimed, one undo step
            if (ktest.waited == 6)
            {
                const float len = strikeLength();
                const float x   = keysUi.barAt.x + keysUi.barW * s.keys[ktest.phase] / len;
                const float y   = keysUi.barAt.y + keysUi.barH * 0.25f;
                ktest.keyT      = s.keys[ktest.phase];
                ktest.undos     = static_cast<int>(st.undo.size());
                st.pdPhase      = 0; // (the press picks it)
                strikePark();
                mockLine(glm::vec2{x, y}, glm::vec2{x + keysUi.barW * 0.02f / len, y});
                next();
            }
            break;
        case 6:
            if (ktest.waited > 2 && !mockBusy())
            {
                const float moved = s.keys[ktest.phase] - ktest.keyT;
                t.check(za::abs(moved - 0.02f) < 0.004f && st.pdPhase == ktest.phase &&
                            static_cast<int>(st.undo.size()) == ktest.undos + 1,
                        name,
                        va("its diamond dragged: moved %.4f s (want 0.02), picked %d, %d undo steps",
                           moved,
                           st.pdPhase,
                           static_cast<int>(st.undo.size()) - ktest.undos));
                undo();
                readKeyTimes();
                t.check(za::abs(s.keys[ktest.phase] - ktest.keyT) < 1e-4f,
                        name,
                        va("the drag undone: %.4f", s.keys[ktest.phase]));
                strikeSetTime((s.keys[1] + s.keys[2]) * 0.5f);
                mockLine(keysUi.add, keysUi.add); // (Add Key at Playhead clicked)
                next();
            }
            break;
        case 7:
            if (ktest.waited > 2 && !mockBusy())
            {
                t.check(keyCount() == agpose::numPhases + 2 && st.pdPhase != ktest.phase && st.pdPhase >= agpose::numPhases,
                        name,
                        va("Add Key clicked: %d keys, picked %d", keyCount(), st.pdPhase));
                mockLine(keysUi.remove, keysUi.remove); // (Remove Key clicked: the one just added)
                next();
            }
            break;
        case 8:
            if (ktest.waited > 2 && !mockBusy())
            {
                t.check(keyCount() == agpose::numPhases + 1 && agpose::hasKey(pickedCode(ktest.phase)),
                        name,
                        va("Remove Key clicked: %d keys, the first in-between kept", keyCount()));
                st.pdPhase = ktest.phase;
                strikePark();
                next();
            }
            break;
        case 9: // saved and read back; the act's times as they were
            if (ktest.waited == 6)
            {
                const int         c      = pickedCode(ktest.phase);
                const agpose::Key before = agpose::value(c);
                const za::String  text{vr_agrunt_poses.string};
                Cvar_SetQuick(&vr_agrunt_poses, "");
                const bool gone = !agpose::hasKey(c);
                Cvar_SetQuick(&vr_agrunt_poses, text.cStr());
                const agpose::Key after = agpose::value(c);
                t.check(gone && agpose::hasKey(c) && ZA_MEMCMP(&before, &after, sizeof(before)) == 0,
                        name,
                        va("saved and read back: the key exactly (text %d chars)",
                           static_cast<int>(ZA_STRLEN(text.cStr()))));
                za::String dump;
                agpose::dumpText(dump);
                (void)agoffgrip::dumpText(dump); // (riggrip: the off hand's hotspots)
                t.check(ZA_STRSTR(dump.cStr(), va("%s, in-between", agpose::poseName(st.pdClass, st.pdPose))) != nullptr,
                        name,
                        "the dump's row names the in-between");
                bool same = true;
                for (int i = 0; i < 4; i++)
                {
                    same = same && s.times[i] == ktest.times0[i];
                }
                t.check(same, name, "the act's phases (its blow's time) unchanged by its keys");
                next();
            }
            break;
        case 10: // removed: the blend as it was; the removal undone; the text back
            if (ktest.waited == 6)
            {
                st.pdPhase         = ktest.phase;
                const bool removed = strikeRemoveKey();
                t.check(removed && keyCount() == agpose::numPhases && st.pdPhase < agpose::numPhases,
                        name,
                        va("removed: %d keys, picked %d", keyCount(), st.pdPhase));
                const float moved = blendMoved();
                t.check(moved < 1e-4f, name, va("the blend back as it was: %.5f", moved));
                st.pdPhase = 1;
                t.check(!strikeRemoveKey(), name, "a named key is never removed");
                undo();
                readKeyTimes();
                t.check(keyCount() == agpose::numPhases + 1, name, va("the removal undone: %d keys", keyCount()));
                Cvar_SetQuick(&vr_agrunt_poses, ktest.text0.cStr());
                readKeyTimes();
                t.check(keyCount() == agpose::numPhases && ZA_STRCMP(vr_agrunt_poses.string, ktest.text0.cStr()) == 0,
                        name,
                        "the text put back");
                next();
            }
            break;
        default:
            if (ktest.step >= 11)
            {
                s.on      = false;
                s.playing = false;
                ktest.on  = false;
                t.verdict(name);
            }
            break;
    }
}

// vr_rigstudio_test_swingpath <pose> [log] [bound] [gap]: the weapon's path over a strike as it is drawn (ROUND28
// "swings"). The subject held in the strike (Overhead 14 .. Backhand 17) is scrubbed from its start to its end a frame
// (1/72 s) a step, its keys' own times among the steps; at each the drawn weapon's hand and tip (meleeaudit::blade) are
// read in the subject's own space. Between each two keys (the act's start, its keys, its end): how far the tip and the
// hand leave one plane through the two ends (the best of the planes holding the chord: 0 for any path in one plane),
// how far the weapon's direction leaves the plane of its two end directions, the tip's travel and its largest step.
// Each stretch where the tip travels must stay within `bound` units of its plane as sent (0.75 if not given), and the
// drawn hand (the game's own arms: the Pose Keys tool) within `gap` units of its goal (4 if not given). `log`: an
// `SWP|` line a step (Misc/quakevr/meleeaudit/swingpath.py draws them). Ends `rigstudio swingpath: N passed, M failed`.
// For each in-between key (a strike's phases 3..9) it also prints how far the straight way would pass from the key's
// own pose without it (ROUND28 "swings3"): between its two neighbours, and between the named keys either side of it
// (every in-between key out): the hand's place (units) and the weapon's turn (degrees) where the way comes nearest.
struct PathTest
{
    bool                  on{false};
    int                   step{0};
    int                   waited{0};
    int                   pose{agpose::Overhead};
    int                   second{0}; // a second pose to measure after it (0 none)
    bool                  log{false};
    float                 bound{0.75f};
    float                 gapBound{4.f}; // the drawn hand from its goal (the arms: reach, limits, a frame behind)
    testkit::Tally        tally;
    za::Vector<float>     at;    // the steps' times
    za::Vector<glm::vec3> hands; // read at each (the subject's own space)
    za::Vector<glm::vec3> tips;
    za::Vector<glm::vec3> dirs;
    za::Vector<glm::vec3> goalTips; // the weapon's goal (the pose, before the arms place it): its tip, its direction
    za::Vector<glm::vec3> goalDirs;
    za::Vector<glm::vec3> goalHands; // (its hand and its edge: the in-between keys' report)
    za::Vector<glm::vec3> goalUps;
    za::Vector<int>       boundPhase;     // the stretches' ends' key phases (-1: the act's start, its end)
    float                 placedGap{0.f}; // the studio's placed weapon from its goal, at most (units)
    float                 drawnGap{0.f};  // the drawn weapon's hand from the goal's
    bool                  shot{false};    // a screenshot at the first key (log 2)
    za::Vector<float>     bounds;         // the stretches' ends: 0, the keys' times, the act's length
    int                   i{0};
};
PathTest ptest; // seat-shared: a test of the Rig Studio, one window on the first seat

// How far `p[from..to]` leave one plane holding the chord from the first to the last: the least, over those planes, of
// the largest distance. (No chord, under a unit: the largest distance from the first.)
[[nodiscard]] float offPlane(const za::Vector<glm::vec3>& p, int from, int to)
{
    const glm::vec3 a = p[static_cast<za::SizeT>(from)], b = p[static_cast<za::SizeT>(to)];
    const float     len  = glm::length(b - a);
    float           most = 0.f;
    if (len < 1.f)
    {
        for (int k = from; k <= to; k++)
        {
            most = za::max(most, glm::length(p[static_cast<za::SizeT>(k)] - a));
        }
        return most;
    }
    const glm::vec3 d  = (b - a) / len;
    const glm::vec3 e1 = glm::normalize(
        glm::cross(d, za::abs(d.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    const glm::vec3 e2    = glm::cross(d, e1);
    const auto      worst = [&](float phi)
    {
        const glm::vec3 n = e1 * za::cos(phi) + e2 * za::sin(phi);
        float           w = 0.f;
        for (int k = from; k <= to; k++)
        {
            w = za::max(w, za::abs(glm::dot(p[static_cast<za::SizeT>(k)] - a, n)));
        }
        return w;
    };
    constexpr float pi   = 3.14159265f;
    float           best = 1e9f, bestPhi = 0.f;
    for (int s = 0; s < 180; s++)
    {
        const float phi = static_cast<float>(s) * pi / 180.f;
        const float w   = worst(phi);
        if (w < best)
        {
            best    = w;
            bestPhi = phi;
        }
    }
    for (int s = -20; s <= 20; s++)
    {
        best = za::min(best, worst(bestPhi + static_cast<float>(s) * pi / 3600.f));
    }
    return best;
}

void testSwingPath_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio swingpath: open the studio with a melee weapon first (vr_rigstudio monster_vr_grunt 13)\n");
        testkit::verdict("rigstudio swingpath", 0, 1);
        return;
    }
    ptest      = PathTest{};
    ptest.on   = true;
    ptest.pose = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : agpose::Overhead;
    if (Cmd_Argc() > 1 && ZA_STRCHR(Cmd_Argv(1), ','))
    {
        ptest.second = Q_atoi(ZA_STRCHR(Cmd_Argv(1), ',') + 1); // (<pose>,<pose>: two strikes a run)
    }
    ptest.log  = Cmd_Argc() > 2 && Q_atoi(Cmd_Argv(2)) != 0;
    ptest.shot = Cmd_Argc() > 2 && Q_atoi(Cmd_Argv(2)) == 2;
    if (Cmd_Argc() > 3)
    {
        ptest.bound = static_cast<float>(Q_atof(Cmd_Argv(3)));
    }
    if (Cmd_Argc() > 4)
    {
        ptest.gapBound = static_cast<float>(Q_atof(Cmd_Argv(4)));
    }
    Con_Printf("rigstudio swingpath: begun\n");
}

void swingPathTestTick()
{
    if (!ptest.on)
    {
        return;
    }
    Studio::Swing&  s    = sw();
    testkit::Tally& t    = ptest.tally;
    const char*     name = "rigstudio swingpath";
    ptest.waited++;
    if (ptest.waited > 72 * 20)
    {
        t.check(false, name, va("timed out (step %d)", ptest.step));
        ptest.step = 99;
    }
    switch (ptest.step)
    {
        case 0:
            if (st.subject <= 0 || st.subjKind < 0 || st.subjClass < 0 || !noteFreshNow())
            {
                break;
            }
            st.pdKind  = st.subjKind;
            st.pdClass = st.subjClass;
            st.pdPose  = ptest.pose;
            st.pdPhase = 0;
            Cvar_SetValueQuick(&vr_rigstudio_onion, 0.f);
            st.showPoseData = true;
            // (Pose Keys: the game's own pose drawn; under another tool the arms ride the studio's pose's arm bones,
            // the weapon with them, 19-49 units from its goal: ROUND28 "swings2")
            st.tool     = Tool::PoseKeys;
            st.lastTool = Tool::PoseKeys; // (not "entered": the window's pose stays the strike's)
            swingPlay();
            s.speed      = 1.f;
            s.loop       = false;
            ptest.step   = 1;
            ptest.waited = 0;
            break;
        case 1:
            if (s.timed && s.heldPose == ptest.pose && ptest.waited > 2)
            {
                const float len = strikeLength();
                ptest.bounds.pushBack(0.f);
                ptest.boundPhase.pushBack(-1);
                for (int k = 0; k < agpose::maxStrikeKeys; k++)
                {
                    if (s.has[k] && s.keys[k] > 0.f && s.keys[k] < len)
                    {
                        za::SizeT at = ptest.bounds.size();
                        ptest.bounds.pushBack(s.keys[k]);
                        ptest.boundPhase.pushBack(k);
                        for (; at > 0 && ptest.bounds[at - 1] > ptest.bounds[at]; at--)
                        {
                            const float v            = ptest.bounds[at - 1];
                            ptest.bounds[at - 1]     = ptest.bounds[at];
                            ptest.bounds[at]         = v;
                            const int ph             = ptest.boundPhase[at - 1];
                            ptest.boundPhase[at - 1] = ptest.boundPhase[at];
                            ptest.boundPhase[at]     = ph;
                        }
                    }
                }
                ptest.bounds.pushBack(len);
                ptest.boundPhase.pushBack(-1);
                // (a frame a step, and each key's own time: the stretches' ends read exactly)
                za::SizeT nb = 1;
                for (float at = 0.f; at < len; at += frameStep)
                {
                    while (nb < ptest.bounds.size() && ptest.bounds[nb] <= at + 1e-4f)
                    {
                        if (ptest.bounds[nb] < at - 1e-4f || ptest.at.empty() || ptest.at.back() < ptest.bounds[nb] - 1e-4f)
                        {
                            ptest.at.pushBack(ptest.bounds[nb]);
                        }
                        nb++;
                    }
                    if (ptest.at.empty() || ptest.at.back() < at - 1e-4f)
                    {
                        ptest.at.pushBack(at);
                    }
                }
                for (; nb < ptest.bounds.size(); nb++)
                {
                    if (ptest.at.back() < ptest.bounds[nb] - 1e-4f)
                    {
                        ptest.at.pushBack(ptest.bounds[nb]);
                    }
                }
                Con_Printf("rigstudio swingpath: kind %d class %d pose %d (%s): times %.3f %.3f %.3f %.3f, %d keys, %d steps\n",
                           st.pdKind,
                           st.pdClass,
                           st.pdPose,
                           agpose::poseName(st.pdClass, st.pdPose),
                           s.times[0],
                           s.times[1],
                           s.times[2],
                           s.times[3],
                           static_cast<int>(ptest.bounds.size()) - 2,
                           static_cast<int>(ptest.at.size()));
                strikeSetTime(ptest.at[0]);
                ptest.i      = 0;
                ptest.step   = 2;
                ptest.waited = 0;
            }
            break;
        case 2:
            if (ptest.waited >= 4)
            {
                glm::vec3  hilt{0.f}, tip{0.f}, hand{0.f};
                const bool ok = meleeaudit::blade(st.subject, hilt, tip, &hand);
                glm::vec3  org{0.f};
                float      yaw = 0.f;
                {
                    const progs::ServerVm vm;
                    if (sv.active && st.subject > 0 && st.subject < sv.qcvm.num_edicts)
                    {
                        const edict_t* e = EDICT_NUM(st.subject);
                        org              = glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
                        yaw              = e->v.angles[1] * 3.14159265f / 180.f;
                    }
                }
                const float c = za::cos(yaw), sn = za::sin(yaw);
                const auto  own = [&](const glm::vec3& w)
                {
                    const glm::vec3 r = w - org;
                    return glm::vec3{r.x * c + r.y * sn, -r.x * sn + r.y * c, r.z};
                };
                if (!ok)
                {
                    t.check(false,
                            name,
                            va("no drawn weapon at %.3f s", static_cast<double>(ptest.at[static_cast<za::SizeT>(ptest.i)])));
                    ptest.step = 99;
                    break;
                }
                const glm::vec3 h = own(hand), tp = own(tip), hl = own(hilt);
                ptest.hands.pushBack(h);
                ptest.tips.pushBack(tp);
                ptest.dirs.pushBack(glm::normalize(tp - hl));
                // (the goal: the weapon's frame wanted, its tip as far along it as the drawn one's from its hand)
                const glm::mat4 sm = spaceMatrix(st.note.space);
                const glm::vec3 gh = own(glm::vec3{sm * glm::vec4{st.note.t.weapon[0].pos, 1.f}});
                const glm::vec3 gdw = glm::vec3{sm * glm::vec4{st.note.t.weapon[0].rot * glm::vec3{1.f, 0.f, 0.f}, 0.f}};
                const glm::vec3 gd = glm::normalize(glm::vec3{gdw.x * c + gdw.y * sn, -gdw.x * sn + gdw.y * c, gdw.z});
                const glm::vec3 gtip = gh + gd * glm::length(tp - h);
                ptest.goalTips.pushBack(gtip);
                ptest.goalDirs.pushBack(gd);
                {
                    const glm::vec3 guw = glm::vec3{sm * glm::vec4{st.note.t.weapon[0].rot * glm::vec3{0.f, 0.f, 1.f}, 0.f}};
                    ptest.goalHands.pushBack(gh);
                    ptest.goalUps.pushBack(
                        glm::normalize(glm::vec3{guw.x * c + guw.y * sn, -guw.x * sn + guw.y * c, guw.z}));
                }
                const glm::vec3 ph = own(glm::vec3{sm * glm::vec4{st.note.placed.weapon[0].pos, 1.f}});
                ptest.placedGap    = za::max(ptest.placedGap, glm::length(ph - gh));
                ptest.drawnGap     = za::max(ptest.drawnGap, glm::length(h - gh));
                if (ptest.shot && ptest.i > 0 && ptest.at[static_cast<za::SizeT>(ptest.i)] == ptest.bounds[1])
                {
                    Cbuf_AddText("screenshot\n");
                }
                if (ptest.log)
                {
                    Con_Printf("SWP|%d|%d|%d|%d|%.4f|%.3f %.3f %.3f|%.3f %.3f %.3f|%.3f %.3f %.3f|%.3f %.3f %.3f\n",
                               st.pdKind,
                               st.pdClass,
                               st.pdPose,
                               ptest.i,
                               static_cast<double>(ptest.at[static_cast<za::SizeT>(ptest.i)]),
                               static_cast<double>(h.x),
                               static_cast<double>(h.y),
                               static_cast<double>(h.z),
                               static_cast<double>(tp.x),
                               static_cast<double>(tp.y),
                               static_cast<double>(tp.z),
                               static_cast<double>(gh.x),
                               static_cast<double>(gh.y),
                               static_cast<double>(gh.z),
                               static_cast<double>(gtip.x),
                               static_cast<double>(gtip.y),
                               static_cast<double>(gtip.z));
                }
                ptest.i++;
                ptest.waited = 0;
                if (ptest.i >= static_cast<int>(ptest.at.size()))
                {
                    ptest.step = 3;
                    break;
                }
                strikeSetTime(ptest.at[static_cast<za::SizeT>(ptest.i)]);
            }
            break;
        case 3:
        {
            float worstAll = 0.f;
            for (za::SizeT b = 0; b + 1 < ptest.bounds.size(); b++)
            {
                int from = -1, to = -1;
                for (za::SizeT k = 0; k < ptest.at.size(); k++)
                {
                    if (from < 0 && ptest.at[k] >= ptest.bounds[b] - 1e-4f)
                    {
                        from = static_cast<int>(k);
                    }
                    if (ptest.at[k] <= ptest.bounds[b + 1] + 1e-4f)
                    {
                        to = static_cast<int>(k);
                    }
                }
                if (from < 0 || to <= from)
                {
                    continue;
                }
                const float tipOff  = offPlane(ptest.tips, from, to);
                const float goalOff = offPlane(ptest.goalTips, from, to);
                float       apart   = 0.f; // (the drawn weapon's direction from its goal's, at most)
                for (int k = from; k <= to; k++)
                {
                    apart = za::max(apart,
                                    (1.f / deg) * za::acos(za::clamp(glm::dot(ptest.dirs[static_cast<za::SizeT>(k)],
                                                                              ptest.goalDirs[static_cast<za::SizeT>(k)]),
                                                                     -1.f,
                                                                     1.f)));
                }
                const float handOff = offPlane(ptest.hands, from, to);
                const glm::vec3 da = ptest.dirs[static_cast<za::SizeT>(from)], db = ptest.dirs[static_cast<za::SizeT>(to)];
                const glm::vec3 n      = glm::cross(da, db);
                const float     turn   = (1.f / deg) * (za::acos(za::clamp(glm::dot(da, db), -1.f, 1.f)));
                float           dirOff = 0.f, travel = 0.f, stepMost = 0.f;
                for (int k = from; k <= to; k++)
                {
                    if (glm::length(n) > 0.05f)
                    {
                        dirOff = za::max(dirOff,
                                         (1.f / deg) *
                                             (za::asin(za::clamp(za::abs(glm::dot(ptest.dirs[static_cast<za::SizeT>(k)],
                                                                                  glm::normalize(n))),
                                                                 0.f,
                                                                 1.f))));
                    }
                    if (k > from)
                    {
                        const float d = glm::length(
                            ptest.tips[static_cast<za::SizeT>(k)] - ptest.tips[static_cast<za::SizeT>(k - 1)]);
                        travel += d;
                        stepMost = za::max(stepMost, d);
                    }
                }
                const float chord = glm::length(
                    ptest.tips[static_cast<za::SizeT>(to)] - ptest.tips[static_cast<za::SizeT>(from)]);
                Con_Printf(
                    "rigstudio swingpath: pose %d stretch %d (%.3f-%.3f s): tip off its plane %.2f, hand %.2f, "
                    "goal tip %.2f\n",
                    st.pdPose,
                    static_cast<int>(b),
                    static_cast<double>(ptest.bounds[b]),
                    static_cast<double>(ptest.bounds[b + 1]),
                    static_cast<double>(tipOff),
                    static_cast<double>(handOff),
                    static_cast<double>(goalOff));
                Con_Printf(
                    "rigstudio swingpath: pose %d stretch %d more: direction %.1f deg off a %.0f deg turn, travel %.1f, "
                    "chord %.1f, step %.2f, off goal %.0f deg\n",
                    st.pdPose,
                    static_cast<int>(b),
                    static_cast<double>(dirOff),
                    static_cast<double>(turn),
                    static_cast<double>(travel),
                    static_cast<double>(chord),
                    static_cast<double>(stepMost),
                    static_cast<double>(apart));
                if (chord >= 2.f)
                {
                    // (the weapon as sent: the one the hit, the parry, the tell and the clients' arms read. The drawn
                    // one is the arms' answer to it: their reach and their wrists' limits can hold it a little off)
                    worstAll = za::max(worstAll, goalOff);
                    t.check(goalOff <= ptest.bound,
                            name,
                            va("stretch %d: the tip as sent leaves its plane by %.2f units (at most %.2f; drawn %.2f)",
                               static_cast<int>(b),
                               static_cast<double>(goalOff),
                               static_cast<double>(ptest.bound),
                               static_cast<double>(tipOff)));
                }
            }
            {
                // (the in-between keys: the straight way without each, against the key's own pose)
                const auto poseAt = [&](za::SizeT b, agpose::SwingPose& out)
                {
                    for (za::SizeT k = 0; k < ptest.at.size(); k++)
                    {
                        if (za::abs(ptest.at[k] - ptest.bounds[b]) <= 1e-4f)
                        {
                            out = agpose::SwingPose{ptest.goalHands[k], ptest.goalDirs[k], ptest.goalUps[k]};
                            return true;
                        }
                    }
                    return false;
                };
                const auto frame = [](const agpose::SwingPose& p)
                {
                    const glm::vec3 f = glm::normalize(p.fw);
                    const glm::vec3 u = glm::normalize(p.up - f * glm::dot(p.up, f));
                    return glm::mat3{f, glm::cross(u, f), u};
                };
                const auto passes = [&](za::SizeT a, za::SizeT k, za::SizeT b, float& place, float& turn)
                {
                    agpose::SwingPose pa, pk, pb;
                    if (!poseAt(a, pa) || !poseAt(k, pk) || !poseAt(b, pb))
                    {
                        return false;
                    }
                    place = 1e9f;
                    turn  = 0.f;
                    // (where the way comes nearest: the hand's distance and the turn weighed as the game weighs them,
                    // a point 30 units along the weapon)
                    float best = 1e9f;
                    for (int i = 0; i <= 200; i++)
                    {
                        const agpose::SwingPose w = agpose::swingAt(pa, pb, static_cast<float>(i) / 200.f);
                        const glm::mat3         r = frame(w) * glm::transpose(frame(pk));
                        const float ang = za::acos(za::clamp((r[0][0] + r[1][1] + r[2][2] - 1.f) * 0.5f, -1.f, 1.f));
                        const float d   = glm::length(w.pos - pk.pos);
                        if (d + ang * 30.f < best)
                        {
                            best  = d + ang * 30.f;
                            place = d;
                            turn  = ang / deg;
                        }
                    }
                    return true;
                };
                for (za::SizeT b = 1; b + 1 < ptest.bounds.size(); b++)
                {
                    if (ptest.boundPhase[b] < 3)
                    {
                        continue;
                    }
                    za::SizeT na = b - 1, nb = b + 1;
                    while (na > 0 && ptest.boundPhase[na] >= 3)
                    {
                        na--;
                    }
                    while (nb + 1 < ptest.bounds.size() && ptest.boundPhase[nb] >= 3)
                    {
                        nb++;
                    }
                    float p1 = 0.f, t1 = 0.f, p2 = 0.f, t2 = 0.f;
                    if (passes(b - 1, b, b + 1, p1, t1) && passes(na, b, nb, p2, t2))
                    {
                        Con_Printf(
                            "rigstudio swingpath: midkey kind %d class %d pose %d phase %d at %.3f s: without it, between "
                            "its neighbours (%.3f, %.3f s) the way passes %.2f units %.1f deg from it; between the named "
                            "keys (%.3f, %.3f s) %.2f units %.1f deg\n",
                            st.pdKind,
                            st.pdClass,
                            st.pdPose,
                            ptest.boundPhase[b],
                            static_cast<double>(ptest.bounds[b]),
                            static_cast<double>(ptest.bounds[b - 1]),
                            static_cast<double>(ptest.bounds[b + 1]),
                            static_cast<double>(p1),
                            static_cast<double>(t1),
                            static_cast<double>(ptest.bounds[na]),
                            static_cast<double>(ptest.bounds[nb]),
                            static_cast<double>(p2),
                            static_cast<double>(t2));
                    }
                }
            }
            t.check(ptest.drawnGap <= ptest.gapBound,
                    name,
                    va("pose %d: the drawn weapon's hand stays within %.1f units of its goal (%.2f at most)",
                       st.pdPose,
                       static_cast<double>(ptest.gapBound),
                       static_cast<double>(ptest.drawnGap)));
            Con_Printf(
                "rigstudio swingpath: kind %d class %d pose %d: worst off its plane %.2f; from the goal: placed %.1f, "
                "drawn %.1f\n",
                st.pdKind,
                st.pdClass,
                st.pdPose,
                static_cast<double>(worstAll),
                static_cast<double>(ptest.placedGap),
                static_cast<double>(ptest.drawnGap));
            ptest.placedGap = 0.f;
            ptest.drawnGap  = 0.f;
            ptest.at.clear();
            ptest.hands.clear();
            ptest.tips.clear();
            ptest.dirs.clear();
            ptest.goalTips.clear();
            ptest.goalDirs.clear();
            ptest.goalHands.clear();
            ptest.goalUps.clear();
            ptest.boundPhase.clear();
            ptest.bounds.clear();
            ptest.waited = 0;
            ptest.step   = ptest.second > 0 ? 0 : 99;
            ptest.pose   = ptest.second > 0 ? ptest.second : ptest.pose;
            ptest.second = 0;
            break;
        }
        default:
            strikePark();
            ptest.on = false;
            t.verdict(name);
            break;
    }
}

} // namespace

void strikeTestTick()
{
    strikeKeysTestTick();
    swingPathTestTick();
    if (!stest.on)
    {
        return;
    }
    Studio::Swing&  s    = sw();
    testkit::Tally& t    = stest.tally;
    const char*     name = "rigstudio strike";
    stest.waited++;
    const auto next = [&]()
    {
        stest.step++;
        stest.waited = 0;
    };
    const auto hand = [&]()
    {
        const glm::mat4 sm = spaceMatrix(st.note.space);
        return glm::vec3{sm * glm::vec4{st.note.placed.hand[0].pos, 1.f}};
    };
    if (stest.waited > 72 * 20)
    {
        t.check(false, name, va("timed out (step %d)", stest.step));
        stest.step = 99;
    }
    switch (stest.step)
    {
        case 0: // the shove, held by Play (once the subject stands and QC has told its kind and class): its times from QC
            if (st.subject <= 0 || st.subjKind < 0 || st.subjClass < 0 || !noteFreshNow())
            {
                break;
            }
            // (held by Play, the tool as it is: the Pose Keys tool would put the window back on Carry as it is entered)
            st.pdKind  = st.subjKind >= 0 ? st.subjKind : st.pdKind;
            st.pdClass = st.subjClass >= 0 ? st.subjClass : st.pdClass;
            st.pdPose  = agpose::Shove;
            st.pdPhase = 0;
            Cvar_SetValueQuick(&vr_rigstudio_onion, 0.f);
            Cvar_SetValueQuick(&vr_rigstudio_ikghost, 0.f);
            st.showPoseData = true; // (the timeline in the screenshots, clear of the view)
            frameSelection();
            snapView(3, false); // (its right side: the shove's reach across the view)
            swingPlay();
            s.speed = 1.f;
            s.loop  = false;
            next();
            break;
        case 1:
            if (s.timed && s.heldPose == agpose::Shove)
            {
                const float len = strikeLength();
                // (the shove's own times, VR_AGP_SHOVE_WIND, _PUSH, _RECOVER, _BACK, each by its multiplier as the
                // game takes them: meleetell::shoveTimes; 0.56 s before the multipliers)
                float tw = 0.18f, ts = 0.12f, th = 0.1f, tr = 0.16f;
                meleetell::shoveTimes(tw, ts, th, tr);
                const float want = tw + ts + th + tr;
                t.check(za::abs(len - want) < 0.002f,
                        name,
                        va("the shove's length %.4f (want %.4f)", static_cast<double>(len), static_cast<double>(want)));
                t.check(s.keys[0] < s.keys[1] && s.keys[1] < s.keys[2] && s.keys[2] < len,
                        name,
                        va("its keys in order %.3f %.3f %.3f", s.keys[0], s.keys[1], s.keys[2]));
                Con_Printf("rigstudio strike: shove %.3f s, keys %.4f %.4f %.4f\n", len, s.keys[0], s.keys[1], s.keys[2]);
                next();
            }
            break;
        case 2: // played once, not looping: back on the key
            if (!s.playing && stest.waited > 2)
            {
                t.check(s.parked, name, "after one play: parked on the key");
                st.pdPhase = 0;
                strikePark();
                next();
            }
            break;
        case 3:
        case 4:
        case 5: // each key: the hand as the key puts it (settled)
            if (stest.waited == 12)
            {
                const int k = stest.step - 3;
                // (the window shown by now: moved clear of the view for the screenshots)
                ImGui::SetWindowPos("Pose Studio Data", ImVec2{ImGui::GetIO().DisplaySize.x - 300.f, 30.f});
                ImGui::SetWindowSize("Pose Studio Data", ImVec2{296.f, 330.f});
                t.check(za::abs(s.t - s.keys[k]) < 1e-4f, name, va("parked on key %d: t %.4f", k, s.t));
                stest.hand[k] = hand();
                if (k < 2)
                {
                    st.pdPhase = k + 1;
                    strikePark();
                }
                else
                {
                    t.check(glm::length(stest.hand[0] - stest.hand[1]) > 2.f,
                            name,
                            va("the hand moves wind-up -> push: %.2f", glm::length(stest.hand[0] - stest.hand[1])));
                    t.check(glm::length(stest.hand[1] - stest.hand[2]) > 0.5f,
                            name,
                            va("the hand moves push -> recover: %.2f", glm::length(stest.hand[1] - stest.hand[2])));
                    strikeSetTime((s.keys[0] + s.keys[1]) * 0.5f); // (scrubbed between)
                }
                next();
            }
            break;
        case 6:
            if (stest.waited == 12)
            {
                const glm::vec3 m = hand();
                const float     a = glm::length(m - stest.hand[0]), b = glm::length(m - stest.hand[1]);
                t.check(!s.parked && a > 0.2f && b > 0.2f,
                        name,
                        va("scrubbed between: off both keys' hands (%.2f, %.2f)", a, b));
                // the ghosts' weapon where the game draws it (its origin, its barrel: the aim lines' reading)
                const GhostPose g = poseFromNote(st.note);
                AimLineReading  r;
                if (t.check(g.weapon[0].model && readAimLine(0, r), name, "ghost weapon: a weapon and its drawn reading"))
                {
                    const glm::vec3 o{g.weapon[0].own[3]};
                    const glm::vec3 f    = glm::normalize(glm::vec3{g.weapon[0].own[0]});
                    const float     off  = glm::length(o - r.origin);
                    const float     turn = glm::degrees(za::acos(za::clamp(glm::dot(f, r.barrel), -1.f, 1.f)));
                    t.check(off < 0.5f && turn < 1.f,
                            name,
                            va("ghost weapon on the drawn one: %.3f units, %.2f deg off", off, turn));
                    Con_Printf("rigstudio strike: the ghost weapon %.3f units, %.2f deg off the drawn one\n", off, turn);
                }
                Cbuf_AddText("screenshot\n");
                next();
            }
            break;
        case 7:
            if (stest.waited == 6) // (the screenshot taken: the frame a few behind)
            {
                // playback at 0.5x: its time advanced by half the game's
                s.speed = 0.5f;
                s.loop  = true;
                strikeSetTime(0.f);
                s.playing = true;
                stest.t0  = s.t;
                stest.s0  = sv.qcvm.time;
            }
            if (stest.waited == 36)
            {
                const float game = static_cast<float>(sv.qcvm.time - stest.s0);
                t.check(za::abs((s.t - stest.t0) - game * 0.5f) < 2.f * frameStep,
                        name,
                        va("0.5x: %.4f s of the act in %.4f s of the game", s.t - stest.t0, game));
                s.playing = false;
                // the onion skin: its ghosts taken (Auto Refresh), drawn
                Cvar_SetValueQuick(&vr_rigstudio_onion, 1.f);
                Cvar_SetValueQuick(&vr_rigstudio_onion_count, 2.f);
                Cvar_SetValueQuick(&vr_rigstudio_onion_step, 0.06f);
                Cvar_SetValueQuick(&vr_rigstudio_onion_mode, 0.f);
                st.pdPhase = 1;
                strikePark();
                clearGhosts(); // (taken again by Auto Refresh: the act played once at 1x)
                gh.refreshedHash = 0;
                gh.hashAt        = realtime - 10.0;
                next();
            }
            break;
        case 8: // (Auto Refresh has played the act through and gone back on the key)
            if (stest.waited > 4 && gh.refreshedHash == gh.hash && !gh.refreshing && !s.playing)
            {
                float     times[2 * maxOnion + 2];
                int       ks[2 * maxOnion + 2];
                const int m    = onionTimes(times, ks, 2 * maxOnion + 2);
                int       have = 0;
                for (int i = 0; i < m; i++)
                {
                    have += ghostAt(times[i]) ? 1 : 0;
                }
                t.check(m == 4 && have == m, name, va("onion: %d of %d ghosts taken", have, m));
                const GhostPose* a = m > 0 ? ghostAt(times[0]) : nullptr;
                const GhostPose* b = m > 1 ? ghostAt(times[1]) : nullptr;
                t.check(a && b && glm::length(a->hand[0] - b->hand[0]) > 1.f,
                        name,
                        va("onion: its ghosts' hands apart (%.2f)", a && b ? glm::length(a->hand[0] - b->hand[0]) : 0.f));
                t.check(za::abs(s.t - s.keys[1]) < 1e-4f, name, va("onion: back on the key after taking them (t %.4f)", s.t));
                next();
            }
            break;
        case 9: // the IK ghost: the push's key's right weapon pushed out of reach
            if (stest.waited == 4)
            {
                Cbuf_AddText("screenshot\n"); // (the onion skin)
            }
            if (stest.waited == 12)
            {
                Cvar_SetValueQuick(&vr_rigstudio_onion, 0.f);
                Cvar_SetValueQuick(&vr_rigstudio_ikghost, 3.f);
                stest.code = agpose::code(st.pdKind, st.pdClass, agpose::Shove, 1);
                stest.key0 = agpose::value(stest.code);
                pushPoseUndo(stest.code);
                agpose::Key k = stest.key0;
                k.v[agpose::RPos].x += 30.f;
                agpose::set(stest.code, k);
                next();
            }
            break;
        case 10:
            if (stest.waited == 20)
            {
                const posestudio::Note& n   = st.note;
                const float             gap = glm::length(n.t.weapon[0].pos - n.placed.weapon[0].pos);
                t.check(gap > 5.f, name, va("IK ghost: the weapon held %.2f units off its set place", gap));
                Con_Printf("rigstudio strike: the right weapon set %.2f units past where the IK put it (reach %.2f)\n",
                           gap,
                           n.placed.reach[0]);
                Cbuf_AddText("screenshot\n");
                next();
            }
            break;
        case 11:
            if (stest.waited == 3)
            {
                undo();
                const agpose::Key k = agpose::value(stest.code);
                t.check(ZA_MEMCMP(&k, &stest.key0, sizeof(k)) == 0, name, "IK ghost: the key undone exactly");
                Cvar_SetValueQuick(&vr_rigstudio_ikghost, 0.f);
                // the fly camera: a second forward at Shift
                stest.cam0 = st.cam.focus;
                flyCamera(glm::vec3{1.f, 0.f, 0.f}, true, 0.05f);
                const float moved = glm::length(st.cam.focus - stest.cam0);
                const float want  = za::max(vr_rigstudio_fly_speed.value, 1.f) * 3.f * 0.05f;
                t.check(za::abs(moved - want) < 0.01f && glm::dot(st.cam.focus - stest.cam0, st.view.fwd) > 0.f,
                        name,
                        va("fly: moved %.2f along the view (want %.2f)", moved, want));
                st.cam.focus = stest.cam0;
                next();
            }
            break;
        default:
            if (stest.step >= 12)
            {
                s.on      = false;
                s.playing = false;
                stest.on  = false;
                t.verdict(name);
            }
            break;
    }
}

void strikeInit()
{
    Cmd_AddCommand("vr_rigstudio_strike", strike_f);
    Cmd_AddCommand("vr_rigstudio_test_strike", testStrike_f);
    Cmd_AddCommand("vr_rigstudio_test_strikekeys", testStrikeKeys_f);
    Cmd_AddCommand("vr_rigstudio_test_swingpath", testSwingPath_f);
}

} // namespace qvr::rigstudio::detail
