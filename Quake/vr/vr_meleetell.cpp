// vr_meleetell.cpp -- the armed humanoids' readable melee swing (vr_meleetell.hpp; ROUND28 "meleetell").

#include "vr_meleetell.hpp"

#include <glm/geometric.hpp>
#include "quakedef.h"
#include "vr_weapon_ids.h"
#include "vr_testkit.hpp"
#include "vr_progs.hpp"
#include "vr_files.hpp"
#include "vr_strings.hpp"
#include "strl_fn.h"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "tunables/vr_tunables_agrunt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::meleetell
{
namespace
{

// AD's melee kinds (QC VR_ADMELEE_*: vr_builtins_agpose.inc's agc_VR_ADMELEE_HAMMER, _MACE)
constexpr float adHammer = 5.f;
constexpr float adMace   = 6.f;

// (QC's float literals, as VR_AGP_SwingKeys wrote them: the same values)
// clang-format off
constexpr Keys swingKeys[4] = {
    {{0.f, -7.f, 24.f},  {-0.55f, 0.05f, 0.83f},  {16.f, -6.f, 22.f},  {17.f, -3.f, 2.f},  {0.6f, 0.f, -0.8f}},
    {{1.f, -14.f, 21.f}, {-0.4f, -0.55f, 0.73f},  {17.f, -10.f, 16.f}, {14.f, 7.f, 0.f},   {0.5f, 0.55f, -0.67f}},
    {{3.f, -17.f, 12.f}, {-0.45f, -0.85f, 0.25f}, {20.f, -6.f, 12.f},  {9.f, 13.f, 10.f},  {0.25f, 0.95f, 0.1f}},
    {{8.f, 12.f, 6.f},   {0.1f, 0.8f, -0.55f},    {19.f, 2.f, 12.f},   {10.f, -14.f, 20.f}, {0.3f, -0.7f, 0.65f}},
};

// The natural guards (the right hand; its blade's way): a sword's point forward at the chest (a middle guard), an
// axe cocked at the shoulder, a hammer up by the shoulder, its head over the hand.
constexpr Guard guards[3] = {
    {{9.f, -6.f, 1.f},  {0.8f, 0.25f, 0.55f}},
    {{4.f, -11.f, 6.f}, {-0.3f, -0.1f, 0.95f}},
    {{5.f, -9.f, 4.f},  {-0.15f, 0.1f, 0.98f}},
};
// clang-format on

constexpr glm::vec3 shoulderR{0.f, -9.7f, 12.f}; // VR_AGP_SHOULDER_R
constexpr float     unitM = 0.0381f;             // metres a unit

[[nodiscard]] int clampClass(int wc)
{
    return za::clamp(wc, 0, 2);
}

[[nodiscard]] Set makeBuiltIn()
{
    Set s{};
    for (int c = 0; c < numClasses; c++)
    {
        for (int k = 0; k < numKinds; k++)
        {
            s.swing[c][k] = swingKeys[k];
        }
        s.guard[c] = guards[c];
    }
    return s;
}

// The keys (swingstudio). seat-shared: the server's swings (one game's tuning), as reloads.txt's table.
const Set builtInSet = makeBuiltIn();
Set       table      = makeBuiltIn(); // seat-shared: the keys in play (data())
int       gen        = 0;             // seat-shared: generation()
Set       savedSet   = makeBuiltIn(); // seat-shared: the keys as last loaded or saved (dirty())
bool      found      = false;         // seat-shared: fileFound()
char      pathText[MAX_OSPATH];       // seat-shared: filePath()'s

constexpr const char* classNames[numClasses] = {"sword", "axe", "hammer"};
constexpr const char* kindNames[numKinds]    = {"overhead", "diagonal", "flat", "rising"};

// The studio's: the forced humanoid and side (force), each humanoid's noted fit (note), by edict number.
constexpr int maxNoted = 256;
struct Noted
{
    glm::vec3 scale{1.f}, shift{0.f};
    float     dz{0.f};
    glm::vec3 hand{0.f};
    int       wc{0};
    bool      has{false};
};
int   forcedEnt  = -1; // seat-shared: the Rig Studio's subject (one, flat-only)
int   forcedWhat = -1; // seat-shared: ... its side
Noted notes[maxNoted]; // seat-shared: the server's humanoids (the studio's probe)

[[nodiscard]] float byClass(int wc, float sword, float axe, float hammer)
{
    const int c = clampClass(wc);
    return c == classSword ? sword : c == classAxe ? axe : hammer;
}

[[nodiscard]] float windup(int wc)
{
    return za::max(0.01f,
                   byClass(wc,
                           vr_agrunt_tell_windup_sword.value,
                           vr_agrunt_tell_windup_axe.value,
                           vr_agrunt_tell_windup_hammer.value));
}

[[nodiscard]] float hold(int wc)
{
    return za::max(0.f,
                   byClass(wc,
                           vr_agrunt_tell_hold_sword.value,
                           vr_agrunt_tell_hold_axe.value,
                           vr_agrunt_tell_hold_hammer.value));
}

[[nodiscard]] float skillScale()
{
    const int   s    = za::clamp(static_cast<int>(skill.value + 0.5f), 0, 3);
    const float k[4] = {vr_agrunt_tell_skill_easy.value,
                        vr_agrunt_tell_skill_normal.value,
                        vr_agrunt_tell_skill_hard.value,
                        vr_agrunt_tell_skill_nightmare.value};
    return za::clamp(k[s], 0.1f, 5.f);
}

[[nodiscard]] float smooth(float t) // VR_Smooth
{
    t = za::clamp(t, 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

[[nodiscard]] glm::vec3 bezier(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, float u)
{
    const float v = 1.f - u;
    return a * (v * v) + b * (2.f * v * u) + c * (u * u);
}

// The blade tip's peak speed over a strike of 1 s (units a second), as VR_AGP_Melee moves it: its hand on the Bezier
// w -> c -> e, its blade on wfw -> cfw -> efw, both eased by VR_Smooth; the tip `reach` units out along the blade.
[[nodiscard]] float tipPeak(int wc, float kind, float reach)
{
    Keys k = keys(wc, kind);
    chamber(wc, k.w, k.c);
    const glm::vec3 wfw = glm::normalize(k.wfw), efw = glm::normalize(k.efw);
    const glm::vec3 cfw = glm::normalize(k.c - shoulderR) * 2.f;
    constexpr int   n   = 48;
    const auto tip = [&](float u) { return bezier(k.w, k.c, k.e, u) + glm::normalize(bezier(wfw, cfw, efw, u)) * reach; };
    glm::vec3 was  = tip(0.f);
    float     most = 0.f;
    for (int i = 1; i <= n; i++)
    {
        const glm::vec3 at = tip(smooth(static_cast<float>(i) / n));
        most               = za::max(most, glm::length(at - was) * n);
        was                = at;
    }
    return most;
}

} // namespace

namespace
{
double pinnedUntil = -1.0; // seat-shared: the server's swing (holdOld: realtime the old swing is held until)
// The A/B comparison (vr_agrunt_meleetell_ab): each humanoid's side, by edict number (0 not yet seen, 1 OLD, 2 NEW).
// seat-shared: the server's humanoids.
constexpr int maxAb = 4096;
signed char   abSide[maxAb]{}; // seat-shared: the server's humanoids
double        abStamp  = -1.0; // seat-shared: sv.qcvm.time last seen (a new map clears the sides)
int           focusEnt = -1;   // seat-shared: the humanoid the pose or timing now asks about (focus)

[[nodiscard]] float abPeriod()
{
    // (slowed with the swings themselves: Enemy Melee Speed, so a slowed swing still fits in its slot)
    return za::max(1.f, vr_agrunt_tell_ab_period.value) / za::clamp(vr_agrunt_melee_speed.value, 0.1f, 1.f);
}

// The A/B's answer for edict `n` (-1: no A/B, the cvar's; 0 OLD; 1 NEW).
[[nodiscard]] int abFor(int n)
{
    const int mode = static_cast<int>(vr_agrunt_meleetell_ab.value);
    if (mode <= 0 || !sv.active || n < 1 || n >= maxAb || n >= sv.qcvm.num_edicts)
    {
        return -1;
    }
    if (sv.qcvm.time < abStamp)
    {
        for (signed char& s : abSide)
        {
            s = 0;
        }
    }
    abStamp = sv.qcvm.time;
    if (mode == 2) // (one after another: every humanoid OLD then NEW, by its act's slot)
    {
        edict_t*    e    = EDICT_NUM(n);
        const auto& f    = progs::fields();
        const float act  = f.vr_ag_act >= 0 ? progs::fieldFloat(e, f.vr_ag_act) : 0.f;
        const float at   = act != 0.f ? progs::fieldFloatOr(e, f.vr_ag_act_at, 0.f) : static_cast<float>(sv.qcvm.time);
        const int   slot = static_cast<int>(at / abPeriod() + 0.001f);
        return slot & 1;
    }
    if (abSide[n] == 0) // (side by side: OLD on the player's left, NEW on the right, as first seen)
    {
        const edict_t* pl = progs::localPlayer();
        const edict_t* e  = EDICT_NUM(n);
        if (!pl)
        {
            return -1;
        }
        const float     yaw = pl->v.v_angle[1] * (3.14159265f / 180.f);
        const glm::vec3 left{-za::sin(yaw), za::cos(yaw), 0.f};
        const glm::vec3 d{e->v.origin[0] - pl->v.origin[0], e->v.origin[1] - pl->v.origin[1], 0.f};
        abSide[n] = glm::dot(d, left) > 0.f ? 1 : 2;
    }
    return abSide[n] == 2 ? 1 : 0;
}
} // namespace

void focus(const edict_t* e)
{
    focusEnt = (e && sv.active) ? NUM_FOR_EDICT(const_cast<edict_t*>(e)) : -1;
}

int abState(int n)
{
    return abFor(n);
}

bool abDemo(float time, float& next, float& kind)
{
    if (vr_agrunt_meleetell_ab.value <= 0.f)
    {
        return false;
    }
    const float p    = abPeriod();
    const float slot = za::floor(time / p + 0.001f);
    // (not yet set, set for another period, or a slot missed while its humanoid still swung: the next slot, in step)
    if (next <= 0.f || next > time + p + 1.f || time > next + 0.1f)
    {
        next = (slot + 1.f) * p;
        kind = -1.f;
        return true;
    }
    if (time < next)
    {
        kind = -1.f;
        return true;
    }
    next = (slot + 1.f) * p;
    // (the directions in turn: overhead, diagonal, flat, rising; one after another: each twice, OLD then NEW)
    const int s = static_cast<int>(slot);
    kind        = static_cast<float>((vr_agrunt_meleetell_ab.value >= 2.f ? s / 2 : s) & 3);
    return true;
}

bool on()
{
    if (realtime < pinnedUntil && realtime > pinnedUntil - 1.0)
    {
        return false;
    }
    if (focusEnt >= 0 && focusEnt == forcedEnt && forcedWhat >= 0)
    {
        return forcedWhat == 1; // (the Rig Studio's Play OLD / NEW)
    }
    const int ab = abFor(focusEnt);
    return ab >= 0 ? ab == 1 : vr_agrunt_meleetell.value != 0.f;
}

void holdOld()
{
    pinnedUntil = realtime + 0.3;
}

void force(int edictNum, int side)
{
    forcedEnt  = side >= 0 ? edictNum : -1;
    forcedWhat = side >= 0 ? (side != 0 ? 1 : 0) : -1;
}

int forcedSide(int edictNum)
{
    return edictNum >= 0 && edictNum == forcedEnt ? forcedWhat : -1;
}

void note(const edict_t* g, int wc, const glm::vec3& fitScale, const glm::vec3& fitShift, float dz, const glm::vec3& hand)
{
    const int n = (g && sv.active) ? NUM_FOR_EDICT(const_cast<edict_t*>(g)) : -1;
    if (n >= 0 && n < maxNoted)
    {
        notes[n] = Noted{fitScale, fitShift, dz, hand, wc, true};
    }
}

bool noted(int edictNum, int& wc, glm::vec3& fitScale, glm::vec3& fitShift, float& dz, glm::vec3& hand)
{
    if (edictNum < 0 || edictNum >= maxNoted || !notes[edictNum].has)
    {
        return false;
    }
    fitScale = notes[edictNum].scale;
    fitShift = notes[edictNum].shift;
    dz       = notes[edictNum].dz;
    hand     = notes[edictNum].hand;
    wc       = notes[edictNum].wc;
    return true;
}

int kindIndex(float kind)
{
    return kind == 0.f ? 0 : kind == 1.f ? 1 : kind == 2.f ? 2 : 3; // (QC: any other kind the rising one)
}

const Keys& keys(int wc, float kind)
{
    const int k = kindIndex(kind);
    return on() ? table.swing[clampClass(wc)][k] : swingKeys[k];
}

const Set& builtIn()
{
    return builtInSet;
}

Set& data()
{
    return table;
}

void touched()
{
    gen++;
}

int generation()
{
    return gen;
}

bool dirty()
{
    return !meleetell::same(table, savedSet);
}

bool fileFound()
{
    return found;
}

const char* className(int wc)
{
    return classNames[clampClass(wc)];
}

const char* kindName(int kind)
{
    return kindNames[za::clamp(kind, 0, numKinds - 1)];
}

const char* filePath()
{
    // (quakevr/ in the last base folder that has one, as reloads.txt's: the file the studio writes is the one read)
    return files::quakevrWritePath("data/meleetell_keys.txt", pathText, sizeof(pathText));
}

bool same(const Set& a, const Set& b)
{
    const auto eq = [](const glm::vec3& x, const glm::vec3& y) { return x.x == y.x && x.y == y.y && x.z == y.z; };
    for (int c = 0; c < numClasses; c++)
    {
        for (int k = 0; k < numKinds; k++)
        {
            const Keys &p = a.swing[c][k], &q = b.swing[c][k];
            if (!eq(p.w, q.w) || !eq(p.wfw, q.wfw) || !eq(p.c, q.c) || !eq(p.e, q.e) || !eq(p.efw, q.efw))
            {
                return false;
            }
        }
        if (!eq(a.guard[c].at, b.guard[c].at) || !eq(a.guard[c].fw, b.guard[c].fw))
        {
            return false;
        }
    }
    return true;
}

za::String fileText(const Set& s)
{
    za::String out;
    out +=
        "// quakevr/data/meleetell_keys.txt -- the armed humanoids' readable swing (vr_agrunt_meleetell's NEW; ROUND28\n"
        "// \"meleetell\", \"swingstudio\"): per weapon class (sword, axe, hammer) its guard and, per direction, the\n"
        "// wind-up key and its blade (the chamber is it drawn vr_agrunt_tell_chamber further back from the arc), the\n"
        "// strike's arc point, its end and blade. Local frames: x forward, y left, z up (units, the humanoid's own).\n"
        "// Written by the Rig Studio (Pose Studio Data > Swing Keys; vr_meleetell_keys save). A missing line: the\n"
        "// built-in keys (vr_meleetell.cpp). OLD (vr_agrunt_meleetell 0) never reads this file.\n";
    const auto v = [&](const char* name, const glm::vec3& x)
    { strings::appendf(out, "  %s %g %g %g", name, x.x, x.y, x.z); };
    for (int c = 0; c < numClasses; c++)
    {
        strings::appendf(out, "\nguard %s", classNames[c]);
        v("at", s.guard[c].at);
        v("fw", s.guard[c].fw);
        out += "\n";
        for (int k = 0; k < numKinds; k++)
        {
            const Keys& q = s.swing[c][k];
            strings::appendf(out, "swing %s %s", classNames[c], kindNames[k]);
            v("wind", q.w);
            v("wind_fw", q.wfw);
            v("arc", q.c);
            v("end", q.e);
            v("end_fw", q.efw);
            out += "\n";
        }
    }
    return out;
}

void parse(const char* text, Set& into)
{
    const auto index = [](za::StringView w, const char* const* names, int n)
    {
        for (int i = 0; i < n; i++)
        {
            if (w == za::StringView{names[i]})
            {
                return i;
            }
        }
        return -1;
    };
    files::forLines(za::StringView{text},
                    [&](za::StringView line)
    {
        files::Words   in{line};
        za::StringView what, klass;
        if (!in.next(what) || !in.next(klass))
        {
            return;
        }
        const int c = index(klass, classNames, numClasses);
        if (c < 0)
        {
            return;
        }
        const bool isSwing = what == za::StringView{"swing"};
        int        k       = -1;
        if (isSwing)
        {
            za::StringView kw;
            k = in.next(kw) ? index(kw, kindNames, numKinds) : -1;
            if (k < 0)
            {
                return;
            }
        }
        else if (what != za::StringView{"guard"})
        {
            return;
        }
        Keys  q = isSwing ? into.swing[c][k] : Keys{};
        Guard g = into.guard[c];
        // (each named field: three numbers; an unknown name or a short line ends the line, its fields
        // read so far kept)
        za::StringView name;
        while (in.next(name))
        {
            glm::vec3 x;
            if (!in.next(x.x) || !in.next(x.y) || !in.next(x.z))
            {
                break;
            }
            glm::vec3* to = !isSwing                            ? (name == za::StringView{"at"}   ? &g.at
                                                                   : name == za::StringView{"fw"} ? &g.fw
                                                                                                  : nullptr)
                            : name == za::StringView{"wind"}    ? &q.w
                            : name == za::StringView{"wind_fw"} ? &q.wfw
                            : name == za::StringView{"arc"}     ? &q.c
                            : name == za::StringView{"end"}     ? &q.e
                            : name == za::StringView{"end_fw"}  ? &q.efw
                                                                : nullptr;
            if (!to)
            {
                break;
            }
            *to = x;
        }
        if (isSwing)
        {
            into.swing[c][k] = q;
        }
        else
        {
            into.guard[c] = g;
        }
    });
}

bool load()
{
    table = builtInSet;
    za::String text;
    found = files::readText(filePath(), text);
    if (found)
    {
        parse(text.cStr(), table);
    }
    gen++;
    savedSet = table;
    return found;
}

bool save()
{
    const char* path = filePath();
    char        dir[MAX_OSPATH];
    q_strlcpy(dir, path, sizeof(dir));
    if (char* slash = ZA_STRRCHR(dir, '/'))
    {
        *slash = 0;
        (void)files::createDirectories(dir);
    }
    const bool ok = files::writeText(path, fileText(table).toStringView());
    if (ok)
    {
        savedSet = table;
        found    = true;
    }
    return ok;
}

int weaponClass(bool heavy, float wid, float swordKind)
{
    if (!heavy)
    {
        return classSword;
    }
    return (wid == WID_MJOLNIR || (wid == WID_SWORD && (swordKind == adHammer || swordKind == adMace)))
               ? classHammer
               : classAxe;
}

void swingTimes(int wc, float kind, float& tw, float& ts, float& tr)
{
    if (!on())
    {
        return;
    }
    tw                = (windup(wc) + hold(wc)) * skillScale();
    const float reach = za::max(0.f,
                                byClass(wc,
                                        vr_agrunt_tell_reach_sword.value,
                                        vr_agrunt_tell_reach_axe.value,
                                        vr_agrunt_tell_reach_hammer.value));
    const float cap   = byClass(wc,
                                vr_agrunt_tell_tipcap_sword.value,
                                vr_agrunt_tell_tipcap_axe.value,
                                vr_agrunt_tell_tipcap_hammer.value);
    const float least = za::max(0.03f,
                                byClass(wc,
                                        vr_agrunt_tell_strike_sword.value,
                                        vr_agrunt_tell_strike_axe.value,
                                        vr_agrunt_tell_strike_hammer.value));
    ts = cap > 0.f
             ? za::max(least, tipPeak(wc, kind, reach) * za::max(0.1f, vr_agrunt_tell_tipcap_est.value) * unitM / cap)
             : least;
    (void)tr; // (the recovery as before)
}

float windFrac(float s, float tw, int wc)
{
    if (!on())
    {
        return s / tw;
    }
    const float share = windup(wc) / (windup(wc) + hold(wc));
    return za::min(1.f, s / za::max(0.001f, tw * share));
}

void chamber(int wc, glm::vec3& w, const glm::vec3& c)
{
    if (!on())
    {
        return;
    }
    w = chamberOf(wc, w, c);
}

glm::vec3 chamberOf(int wc, const glm::vec3& w, const glm::vec3& c)
{
    const glm::vec3 back = w - c;
    const float     len  = glm::length(back);
    return len > 0.001f ? w + back * (vr_agrunt_tell_chamber.value * byClass(wc, 1.f, 1.15f, 1.15f) / len) : w;
}

glm::vec3 unchamber(int wc, const glm::vec3& held, const glm::vec3& c)
{
    // (chamberOf moves w along c -> w by d: so w is `held` brought d back toward c, never past 0.5 units from it)
    const glm::vec3 back = held - c;
    const float     len  = glm::length(back);
    const float     d    = vr_agrunt_tell_chamber.value * byClass(wc, 1.f, 1.15f, 1.15f);
    return len > 0.001f ? c + back * (za::max(0.5f, len - d) / len) : held;
}

void guard(int wc, glm::vec3& ready, glm::vec3& readyFw)
{
    if (!on())
    {
        return;
    }
    const Guard& g    = table.guard[clampClass(wc)];
    const float  k    = za::clamp(byClass(wc,
                                          vr_agrunt_tell_guard_sword.value,
                                          vr_agrunt_tell_guard_axe.value,
                                          vr_agrunt_tell_guard_hammer.value),
                                  0.f,
                                  1.f);
    ready             = ready + (g.at - ready) * k;
    const glm::vec3 f = readyFw + (glm::normalize(g.fw) - readyFw) * k;
    readyFw           = glm::length(f) > 0.001f ? glm::normalize(f) : readyFw;
}

float twist()
{
    return on() ? vr_agrunt_tell_twist.value : 1.f;
}

float stanceYaw(float rdy, float dist)
{
    if (!on())
    {
        return 0.f;
    }
    const float nearU = vr_agrunt_tell_stance_near.value, farU = vr_agrunt_tell_stance_far.value;
    const float k = farU > nearU ? smooth((farU - dist) / (farU - nearU)) : (dist <= nearU ? 1.f : 0.f);
    return vr_agrunt_tell_stance_yaw.value * k * za::clamp(rdy, 0.f, 1.f);
}

bool plant()
{
    return on() && vr_agrunt_tell_plant.value != 0.f;
}

float step()
{
    return on() ? za::max(0.f, vr_agrunt_tell_step.value) : 0.f;
}

float stepAt(float s, float tw, int wc)
{
    return s <= 0.f ? 0.f : step() * smooth(windFrac(s, tw, wc));
}

namespace
{

struct Check
{
    testkit::Tally t;
    void           operator()(bool ok, const char* what)
    {
        t.check(ok, "meleetell_selftest", what);
    }
};

[[nodiscard]] bool same(const glm::vec3& a, const glm::vec3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// The old swing's numbers (VR_AGP_SwingKeys, VR_AGP_Times, VR_AGP_READY before meleetell), checked against with it off.
// clang-format off
constexpr Keys oldKeys[4] = {
    {{0, -7, 24},  {-0.55f, 0.05f, 0.83f},  {16, -6, 22},  {17, -3, 2},   {0.6f, 0, -0.8f}},
    {{1, -14, 21}, {-0.4f, -0.55f, 0.73f},  {17, -10, 16}, {14, 7, 0},    {0.5f, 0.55f, -0.67f}},
    {{3, -17, 12}, {-0.45f, -0.85f, 0.25f}, {20, -6, 12},  {9, 13, 10},   {0.25f, 0.95f, 0.1f}},
    {{8, 12, 6},   {0.1f, 0.8f, -0.55f},    {19, 2, 12},   {10, -14, 20}, {0.3f, -0.7f, 0.65f}},
};
// clang-format on

// vr_meleetell_selftest: off, every helper leaves the old swing exactly; on, the times, the hold, the chamber, the
// guards, the stance, the step and the difficulty as tuned.
void selftest_f()
{
    Check       ck;
    const float wasOn = vr_agrunt_meleetell.value, wasSkill = skill.value;
    Cvar_SetValueQuick(&vr_agrunt_meleetell, 0.f);
    {
        // (the data file's keys edited: OLD still the old table, every class)
        const Set kept = table;
        for (int c = 0; c < numClasses; c++)
        {
            for (int k = 0; k < numKinds; k++)
            {
                table.swing[c][k].w.z += 5.f;
                table.swing[c][k].e.x -= 3.f;
            }
        }
        for (int c = 0; c < numClasses; c++)
        {
            for (int k = 0; k < 4; k++)
            {
                const Keys& a = keys(c, static_cast<float>(k));
                ck(same(a.w, oldKeys[k].w) && same(a.wfw, oldKeys[k].wfw) && same(a.c, oldKeys[k].c) &&
                       same(a.e, oldKeys[k].e) && same(a.efw, oldKeys[k].efw),
                   "off: the keys are the old ones (the file's edited)");
            }
        }
        table = kept;
    }
    ck(&keys(0, 7.f) == &keys(0, 3.f), "off: any other kind is the rising one (as QC)");
    for (int c = 0; c < 3; c++)
    {
        for (int k = 0; k < 4; k++)
        {
            float tw = 0.28f, ts = 0.15f, tr = 0.3f;
            swingTimes(c, static_cast<float>(k), tw, ts, tr);
            ck(tw == 0.28f && ts == 0.15f && tr == 0.3f, "off: the light swing's times unchanged");
            float hw = 0.36f, hs = 0.18f, hr = 0.36f;
            swingTimes(c, static_cast<float>(k), hw, hs, hr);
            ck(hw == 0.36f && hs == 0.18f && hr == 0.36f, "off: the heavy swing's times unchanged");
        }
        bool exact = true;
        for (float s = 0.f; s < 0.36f; s += 0.0137f)
        {
            exact = exact && windFrac(s, 0.28f, c) == s / 0.28f && windFrac(s, 0.36f, c) == s / 0.36f;
        }
        ck(exact, "off: the wind-up's progress is s / tw exactly");
        glm::vec3       w = oldKeys[1].w, r{10.f, -7.f, 4.f}, rf = glm::normalize(glm::vec3{0.3f, 0.1f, 0.95f});
        const glm::vec3 rf0 = rf;
        chamber(c, w, oldKeys[1].c);
        guard(c, r, rf);
        ck(same(w, oldKeys[1].w) && same(r, {10.f, -7.f, 4.f}) && same(rf, rf0), "off: the chamber and guard unchanged");
        ck(stepAt(0.2f, 0.28f, c) == 0.f, "off: no step of its own");
    }
    ck(twist() == 1.f && stanceYaw(1.f, 10.f) == 0.f && !plant() && step() == 0.f, "off: no twist, stance or plant");

    Cvar_SetValueQuick(&vr_agrunt_meleetell, 1.f);
    Cvar_SetValueQuick(&skill, 1.f);
    for (int c = 0; c < 3; c++)
    {
        float tw = 0.28f, ts = 0.15f, tr = 0.3f;
        swingTimes(c, 2.f, tw, ts, tr);
        const float wantTw = (windup(c) + hold(c)) * skillScale();
        ck(za::fabs(tw - wantTw) < 1e-5f, "on: the wind-up is the class's wind-up and hold");
        ck(ts >= byClass(c,
                         vr_agrunt_tell_strike_sword.value,
                         vr_agrunt_tell_strike_axe.value,
                         vr_agrunt_tell_strike_hammer.value) -
                       1e-6f &&
               ts < 2.f && tr == 0.3f,
           "on: the strike at least its least, the recovery as before");
        const float motion = tw * windup(c) / (windup(c) + hold(c));
        ck(windFrac(motion * 0.5f, tw, c) > 0.45f && windFrac(motion * 0.5f, tw, c) < 0.55f,
           "on: half way through the motion at half its time");
        ck(windFrac(motion + 0.001f, tw, c) == 1.f && windFrac(tw - 0.001f, tw, c) == 1.f, "on: held at the chamber");
        glm::vec3 w = oldKeys[1].w;
        chamber(c, w, oldKeys[1].c);
        ck(glm::length(w - oldKeys[1].c) > glm::length(oldKeys[1].w - oldKeys[1].c) + 0.5f * vr_agrunt_tell_chamber.value,
           "on: the chamber drawn further back");
        glm::vec3 r{10.f, -7.f, 4.f}, rf = glm::normalize(glm::vec3{0.3f, 0.1f, 0.95f});
        guard(c, r, rf);
        ck(glm::length(r - table.guard[c].at) < 0.01f ||
               byClass(c, vr_agrunt_tell_guard_sword.value, vr_agrunt_tell_guard_axe.value, vr_agrunt_tell_guard_hammer.value) <
                   1.f,
           "on: the class's guard");
        // (the tip's estimated peak within its cap: the strike long enough)
        for (int k = 0; k < 4; k++)
        {
            float tw2 = 0.f, ts2 = 0.f, tr2 = 0.f;
            swingTimes(c, static_cast<float>(k), tw2, ts2, tr2);
            const float reach = byClass(c,
                                        vr_agrunt_tell_reach_sword.value,
                                        vr_agrunt_tell_reach_axe.value,
                                        vr_agrunt_tell_reach_hammer.value);
            const float cap   = byClass(c,
                                        vr_agrunt_tell_tipcap_sword.value,
                                        vr_agrunt_tell_tipcap_axe.value,
                                        vr_agrunt_tell_tipcap_hammer.value);
            const float est = tipPeak(c, static_cast<float>(k), reach) * vr_agrunt_tell_tipcap_est.value * unitM / ts2;
            ck(cap <= 0.f || est <= cap * 1.001f, "on: the estimated tip within its cap");
            Con_Printf("meleetell_selftest: class %d kind %d: wind-up %.3f s, strike %.3f s, tip est %.1f m/s\n",
                       c,
                       k,
                       tw2,
                       ts2,
                       est);
        }
    }
    ck(stanceYaw(1.f, 10.f) == vr_agrunt_tell_stance_yaw.value && stanceYaw(1.f, 5000.f) == 0.f &&
           stanceYaw(0.f, 10.f) == 0.f,
       "on: the stance near, none far or out of guard");
    ck(za::fabs(stepAt(0.29f, 0.29f, 0) - step()) < 1e-4f && stepAt(0.f, 0.29f, 0) == 0.f, "on: one step over the wind-up");
    float twN = 0.f, tsN = 0.f, trN = 0.f, twX = 0.f, tsX = 0.f, trX = 0.f;
    swingTimes(0, 1.f, twN, tsN, trN);
    Cvar_SetValueQuick(&skill, 3.f);
    swingTimes(0, 1.f, twX, tsX, trX);
    ck(twX == twN * skillScale() / za::clamp(vr_agrunt_tell_skill_normal.value, 0.1f, 5.f) ||
           za::fabs(twX - twN * vr_agrunt_tell_skill_nightmare.value / vr_agrunt_tell_skill_normal.value) < 1e-4f,
       "on: Nightmare's wind-up by its scale");
    Con_Printf("meleetell_selftest: sword wind-up %.3f s on Normal, %.3f s on Nightmare\n", twN, twX);
    Cvar_SetValueQuick(&skill, wasSkill);
    Cvar_SetValueQuick(&vr_agrunt_meleetell, wasOn);

    // The A/B's synced demo (vr_agrunt_meleetell_ab): off, no say; on, every humanoid on the period's slots, the
    // directions in turn (one after another: each twice), a missed slot skipped (never a swing out of step).
    {
        const float wasAb = vr_agrunt_meleetell_ab.value, wasSpeed = vr_agrunt_melee_speed.value;
        const float p = vr_agrunt_tell_ab_period.value;
        Cvar_SetValueQuick(&vr_agrunt_melee_speed, 1.f);
        float next = 0.f, kind = 0.f;
        Cvar_SetValueQuick(&vr_agrunt_meleetell_ab, 0.f);
        ck(!abDemo(p * 0.5f, next, kind), "ab off: the demo's own timing");
        Cvar_SetValueQuick(&vr_agrunt_meleetell_ab, 1.f);
        ck(abDemo(p * 0.5f, next, kind) && kind < 0.f && za::fabs(next - p) < 0.01f, "ab: first swing at the next slot");
        ck(abDemo(p * 0.9f, next, kind) && kind < 0.f, "ab: none before the slot");
        ck(abDemo(p * 1.02f, next, kind) && kind == 1.f && za::fabs(next - 2.f * p) < 0.01f, "ab: slot 1 swings kind 1");
        ck(abDemo(p * 2.f + 0.5f, next, kind) && kind < 0.f && za::fabs(next - 3.f * p) < 0.01f,
           "ab: a missed slot skipped, in step");
        ck(abDemo(p * 3.f + 0.01f, next, kind) && kind == 3.f, "ab: slot 3 swings kind 3");
        Cvar_SetValueQuick(&vr_agrunt_meleetell_ab, 2.f);
        next = 3.f * p;
        ck(abDemo(p * 3.f + 0.01f, next, kind) && kind == 1.f, "ab one after another: slots 2, 3 the same kind");
        Cvar_SetValueQuick(&vr_agrunt_meleetell_ab, wasAb);
        Cvar_SetValueQuick(&vr_agrunt_melee_speed, wasSpeed);
    }
    ck.t.verdict("meleetell_selftest");
}

// vr_meleetell_keys [load | save | print | check]: the swing keys' data file (quakevr/data/meleetell_keys.txt). check
// (swingstudio): the built-ins are the old table for every class, the shipped file loaded is the built-ins bit for bit
// (nothing changes in play), its text read back is the same, a load after an edit puts the file's keys back, and OLD
// never reads it. Ends `meleetell_keys: N passed, M failed`.
void keys_f()
{
    const char* what = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(what, "load"))
    {
        Con_Printf("meleetell_keys: %s %s\n", load() ? "loaded" : "no file (the built-in keys):", filePath());
        return;
    }
    if (!q_strcasecmp(what, "save"))
    {
        Con_Printf("meleetell_keys: %s %s\n", save() ? "saved" : "could not write", filePath());
        return;
    }
    if (!q_strcasecmp(what, "print"))
    {
        Con_Printf("%s", fileText(table).cStr());
        return;
    }
    if (q_strcasecmp(what, "check") != 0)
    {
        Con_Printf("vr_meleetell_keys load | save | print | check  (%s; %s%s)\n",
                   filePath(),
                   found ? "loaded" : "not found: the built-ins",
                   dirty() ? ", edited" : "");
        return;
    }
    testkit::Tally t;
    const char*    name = "meleetell_keys";
    bool           old  = true;
    for (int c = 0; c < numClasses; c++)
    {
        for (int k = 0; k < numKinds; k++)
        {
            const Keys& a = builtInSet.swing[c][k];
            old           = old && same(a.w, oldKeys[k].w) && same(a.wfw, oldKeys[k].wfw) && same(a.c, oldKeys[k].c) &&
                            same(a.e, oldKeys[k].e) && same(a.efw, oldKeys[k].efw);
        }
    }
    t.check(old, name, "the built-in keys are the old table (every class)");
    const Set kept = table;
    t.check(load(), name, va("the shipped file found: %s", filePath()));
    t.check(meleetell::same(table, builtInSet), name, "the shipped file's keys are the built-ins bit for bit");
    Set back = builtInSet;
    for (int c = 0; c < numClasses; c++)
    {
        back.swing[c][1].w = glm::vec3{99.f}; // (overwritten by the text: every line read)
        back.guard[c].fw   = glm::vec3{-9.f};
    }
    parse(fileText(table).cStr(), back);
    t.check(meleetell::same(back, table), name, "its text read back: the same keys");
    Set edited = table;
    edited.swing[2][3].c += glm::vec3{0.125f, -0.5f, 2.25f};
    edited.guard[1].at.x = 3.5f;
    Set edBack           = builtInSet;
    parse(fileText(edited).cStr(), edBack);
    t.check(meleetell::same(edBack, edited), name, "an edited set's text read back: the same keys");
    table.swing[0][0].w.z += 4.f;
    touched();
    t.check(dirty(), name, "an edit: dirty");
    (void)load();
    t.check(meleetell::same(table, builtInSet) && !dirty(), name, "a load after an edit: the file's keys back, clean");
    table = kept;
    t.verdict(name);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_meleetell_selftest", selftest_f);
    Cmd_AddCommand("vr_meleetell_keys", keys_f);
    (void)load(); // (the swing keys' file: the built-ins when missing)
}

} // namespace qvr::meleetell
