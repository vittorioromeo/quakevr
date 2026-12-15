// vr_meleetell.cpp -- the armed humanoids' readable melee swing (vr_meleetell.hpp; ROUND28 "meleetell", "meleeonly").

#include "vr_meleetell.hpp"

#include <glm/geometric.hpp>
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "host.h"
#include "server.h"
#include "vr_weapon_ids.h"
#include "vr_agarms.hpp"
#include "vr_hitmodel.hpp"
#include "vr_testkit.hpp"
#include "vr_files.hpp"
#include "vr_strings.hpp"
#include "strl_fn.h"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/String/StringView.hpp"
#include "tunables/vr_tunables_agrunt.hpp"
#include "tunables/vr_tunables_misc_u.hpp"
#include "vr_tunables_api.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::meleetell
{
namespace
{

// AD's melee kinds (QC VR_ADMELEE_*: vr_builtins_agpose.inc's agc_VR_ADMELEE_HAMMER, _MACE)
constexpr float adHammer = 5.f;
constexpr float adMace   = 6.f;

// A missing file's or line's stand-in (with a warning): a plain overhead swing and a middle guard, never a degenerate
// key (a zero blade).
// clang-format off
constexpr Keys  missingKey{{0.f, -7.f, 24.f}, {-0.55f, 0.05f, 0.83f}, {16.f, -6.f, 22.f}, {17.f, -3.f, 2.f}, {0.6f, 0.f, -0.8f}};
constexpr Guard missingGuard{{9.f, -6.f, 1.f}, {0.8f, 0.25f, 0.55f}};
// clang-format on

constexpr glm::vec3 shoulderR{0.f, -9.7f, 12.f}; // VR_AGP_SHOULDER_R
constexpr float     unitM     = 0.0381f;         // metres a unit
constexpr int       numSkills = 4;               // Easy, Normal, Hard, Nightmare

[[nodiscard]] int clampClass(int wc)
{
    return za::clamp(wc, 0, 2);
}

[[nodiscard]] Set placeholders()
{
    Set s{};
    for (int c = 0; c < numClasses; c++)
    {
        for (int k = 0; k < numKinds; k++)
        {
            s.swing[c][k] = missingKey;
        }
        s.guard[c] = missingGuard;
    }
    return s;
}

// The keys (swingstudio). seat-shared: the server's swings (one game's tuning), as reloads.txt's table.
Set  table    = placeholders(); // seat-shared: the keys in play (data())
int  gen      = 0;              // seat-shared: generation()
Set  savedSet = placeholders(); // seat-shared: the keys as last loaded or saved (saved(), dirty())
bool found    = false;          // seat-shared: fileFound()
int  lacking  = 0;              // seat-shared: missing()
char pathText[MAX_OSPATH];      // seat-shared: filePath()'s

constexpr int         numEntries             = numClasses * (numKinds + 1);
constexpr const char* classNames[numClasses] = {"sword", "axe", "hammer"};
constexpr const char* kindNames[numKinds]    = {"overhead", "diagonal", "flat", "rising"};

// The studio's: its subject's noted fit (watch, note).
struct Noted
{
    int       ent{0}; // the watched humanoid's edict number (0: none)
    glm::vec3 scale{1.f}, shift{0.f};
    float     dz{0.f};
    glm::vec3 hand{0.f};
    int       wc{0};
    bool      has{false};
};
Noted watched; // seat-shared: the server's humanoid the studio shows (one studio)

double quickUntil = -1.0; // seat-shared: the server's swing (quicken: realtime its pace holds until)
float  quickBy    = 1.f;  // seat-shared: ... every phase multiplier times this

[[nodiscard]] float byClass(int wc, float sword, float axe, float hammer)
{
    const int c = clampClass(wc);
    return c == classSword ? sword : c == classAxe ? axe : hammer;
}

// The class's tuned wind-up motion and hold (before the skill), each times its multiplier
[[nodiscard]] float windup(int wc)
{
    return za::max(0.01f,
                   byClass(wc,
                           vr_agrunt_tell_windup_sword.value,
                           vr_agrunt_tell_windup_axe.value,
                           vr_agrunt_tell_windup_hammer.value)) *
           mul(PhaseWindup);
}

[[nodiscard]] float hold(int wc)
{
    return za::max(0.f,
                   byClass(wc,
                           vr_agrunt_tell_hold_sword.value,
                           vr_agrunt_tell_hold_axe.value,
                           vr_agrunt_tell_hold_hammer.value)) *
           mul(PhaseHold);
}

[[nodiscard]] float bySkill(const Tunable& easy, const Tunable& normal, const Tunable& hard, const Tunable& nightmare)
{
    const Tunable* t[numSkills] = {&easy, &normal, &hard, &nightmare};
    return za::clamp(t[za::clamp(static_cast<int>(skill.value + 0.5f), 0, numSkills - 1)]->value, 0.1f, 5.f);
}

[[nodiscard]] constexpr float smooth(float t) // VR_Smooth
{
    t = t < 0.f ? 0.f : t > 1.f ? 1.f : t;
    return t * t * (3.f - 2.f * t);
}

// The blow's share of the strike's time before the multipliers: VR_Smooth's inverse of blowEased (0.5334)
[[nodiscard]] constexpr float smoothInverse(float y)
{
    float lo = 0.f, hi = 1.f;
    for (int i = 0; i < 40; i++)
    {
        const float m             = (lo + hi) * 0.5f;
        (smooth(m) < y ? lo : hi) = m;
    }
    return (lo + hi) * 0.5f;
}
constexpr float blowShareValue = smoothInverse(blowEased);

[[nodiscard]] glm::vec3 bezier(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, float u)
{
    const float v = 1.f - u;
    return a * (v * v) + b * (2.f * v * u) + c * (u * u);
}

// The blade tip's peak speed over a strike of 1 s (units a second), as VR_AGP_Melee moves it: its hand on the Bezier
// w -> c -> e, its blade on wfw -> cfw -> efw, both eased by VR_Smooth; the tip `reach` units out along the blade.
[[nodiscard]] float tipPeak(int wc, float kind, float reach)
{
    Keys k              = keys(wc, kind);
    k.w                 = chamberOf(wc, k.w, k.c);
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

// The strike's length before its multipliers: the class's least, longer for the tip cap
[[nodiscard]] float strikeBase(int wc, float kind)
{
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
    return cap > 0.f
               ? za::max(least, tipPeak(wc, kind, reach) * za::max(0.1f, vr_agrunt_tell_tipcap_est.value) * unitM / cap)
               : least;
}

// A strike whose blow lands at share `h` of its time before the multipliers, its part before the blow times `before`
// and after it times `after`: the blow's share of the scaled time, the strike's length's scale, its progress (along
// the unscaled strike) at share `x` of the scaled time, and the inverse. Equal multipliers: the identity, bit for bit.
[[nodiscard]] float splitBlowShare(float h, float before, float after)
{
    const float a = h * before, b = (1.f - h) * after;
    return a / (a + b);
}

[[nodiscard]] float splitScale(float h, float before, float after)
{
    return before == after ? before : h * before + (1.f - h) * after;
}

[[nodiscard]] float splitFrac(float x, float h, float before, float after)
{
    if (before == after)
    {
        return x;
    }
    const float a = splitBlowShare(h, before, after);
    return x < a ? x * (h / a) : h + (x - a) * ((1.f - h) / (1.f - a));
}

[[nodiscard]] float splitTime(float progress, float h, float before, float after)
{
    if (before == after)
    {
        return progress;
    }
    const float a = splitBlowShare(h, before, after);
    return progress < h ? progress * (a / h) : a + (progress - h) * ((1.f - a) / (1.f - h));
}
} // namespace

float mul(int phase)
{
    const Tunable* t[NumPhaseMuls] = {&vr_agrunt_tell_mul_windup,
                                      &vr_agrunt_tell_mul_hold,
                                      &vr_agrunt_tell_mul_strike,
                                      &vr_agrunt_tell_mul_follow,
                                      &vr_agrunt_tell_mul_recover};
    const float    q               = realtime < quickUntil && realtime > quickUntil - 1.0 ? quickBy : 1.f;
    return za::clamp(t[za::clamp(phase, 0, NumPhaseMuls - 1)]->value * q, mulLeast, mulMost);
}

void quicken(float k)
{
    quickUntil = realtime + 0.3;
    quickBy    = k;
}

float blowShare()
{
    return blowShareValue;
}

float skillWindup()
{
    return bySkill(vr_agrunt_tell_skill_easy,
                   vr_agrunt_tell_skill_normal,
                   vr_agrunt_tell_skill_hard,
                   vr_agrunt_tell_skill_nightmare);
}

float skillRecover()
{
    return bySkill(vr_agrunt_tell_skill_recover_easy,
                   vr_agrunt_tell_skill_recover_normal,
                   vr_agrunt_tell_skill_recover_hard,
                   vr_agrunt_tell_skill_recover_nightmare);
}

void skillTimes(float& tw, float& tr)
{
    tw = tw * skillWindup();
    tr = tr * skillRecover();
}

void note(const edict_t* g, int wc, const glm::vec3& fitScale, const glm::vec3& fitShift, float dz, const glm::vec3& hand)
{
    if (watched.ent > 0 && g && sv.active && NUM_FOR_EDICT(const_cast<edict_t*>(g)) == watched.ent)
    {
        watched = Noted{watched.ent, fitScale, fitShift, dz, hand, wc, true};
    }
}

void watch(int edictNum)
{
    if (edictNum != watched.ent)
    {
        watched     = Noted{};
        watched.ent = edictNum;
    }
}

bool noted(int edictNum, int& wc, glm::vec3& fitScale, glm::vec3& fitShift, float& dz, glm::vec3& hand)
{
    if (edictNum != watched.ent || !watched.has)
    {
        return false;
    }
    fitScale = watched.scale;
    fitShift = watched.shift;
    dz       = watched.dz;
    hand     = watched.hand;
    wc       = watched.wc;
    return true;
}

int kindIndex(float kind)
{
    return kind == 0.f ? 0 : kind == 1.f ? 1 : kind == 2.f ? 2 : 3; // (QC: any other kind the rising one)
}

const Keys& keys(int wc, float kind)
{
    return table.swing[clampClass(wc)][kindIndex(kind)];
}

Set& data()
{
    return table;
}

const Set& saved()
{
    return savedSet;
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

int missing()
{
    return lacking;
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
        "// quakevr/data/meleetell_keys.txt -- the armed humanoids' swing keys (ROUND28 \"meleetell\", \"swingstudio\",\n"
        "// \"meleeonly\"): per weapon class (sword, axe, hammer) its guard and, per direction, the wind-up key and its\n"
        "// blade (the chamber is it drawn vr_agrunt_tell_chamber further back from the arc), the strike's arc point, its\n"
        "// end and blade. Local frames: x forward, y left, z up (units, the humanoid's own). Written by the Rig Studio\n"
        "// (Pose Studio Data > Swing Keys; vr_meleetell_keys save). Shipped: a missing file or line is an error.\n";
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

int parse(const char* text, Set& into)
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
    bool seen[numEntries]{};
    int  count = 0;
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
        const int entry = c * (numKinds + 1) + (isSwing ? k : numKinds);
        count += seen[entry] ? 0 : 1;
        seen[entry] = true;
    });
    return count;
}

bool load()
{
    table = placeholders();
    za::String text;
    found   = files::readText(filePath(), text);
    lacking = numEntries - (found ? parse(text.cStr(), table) : 0);
    if (!found)
    {
        Con_Warning(
            "meleetell: %s not found (it ships with the game): the armed humanoids' swings use a plain "
            "placeholder key\n",
            filePath());
    }
    else if (lacking > 0)
    {
        Con_Warning("meleetell: %s lacks %d of its %d swing and guard lines: a plain placeholder in their place\n",
                    filePath(),
                    lacking,
                    numEntries);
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
        lacking  = 0;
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
    tw = windup(wc) + hold(wc);
    // (equal multipliers: the strike scaled as one, exactly; else its two parts each by its own)
    ts = strikeBase(wc, kind) * splitScale(blowShareValue, mul(PhaseStrike), mul(PhaseFollow));
    tr = tr * mul(PhaseRecover);
    skillTimes(tw, tr);
}

float windFrac(float s, float tw, int wc)
{
    const float share = windup(wc) / (windup(wc) + hold(wc));
    return za::min(1.f, s / za::max(0.001f, tw * share));
}

float strikeFrac(float x)
{
    return splitFrac(x, blowShareValue, mul(PhaseStrike), mul(PhaseFollow));
}

float strikeTime(float progress)
{
    return splitTime(progress, blowShareValue, mul(PhaseStrike), mul(PhaseFollow));
}

float unarmedMul(int phase)
{
    const Tunable* t[NumUnarmedMuls] = {&vr_unarmed_tell_mul_windup,
                                        &vr_unarmed_tell_mul_strike,
                                        &vr_unarmed_tell_mul_follow,
                                        &vr_unarmed_tell_mul_recover};
    return za::clamp(t[za::clamp(phase, 0, NumUnarmedMuls - 1)]->value, mulLeast, mulMost);
}

void punchTimes(float& tw, float& ts, float& tr)
{
    tw = tw * unarmedMul(UnarmedWindup);
    ts = ts * splitScale(punchBlow, unarmedMul(UnarmedStrike), unarmedMul(UnarmedFollow));
    tr = tr * unarmedMul(UnarmedRecover);
    skillTimes(tw, tr);
}

void shoveTimes(float& tw, float& ts, float& th, float& tr)
{
    tw = tw * unarmedMul(UnarmedWindup);
    ts = ts * unarmedMul(UnarmedStrike);
    th = th * unarmedMul(UnarmedFollow);
    tr = tr * unarmedMul(UnarmedRecover);
    skillTimes(tw, tr);
}

float punchFrac(float x)
{
    return splitFrac(x, punchBlow, unarmedMul(UnarmedStrike), unarmedMul(UnarmedFollow));
}

float punchTime(float progress)
{
    return splitTime(progress, punchBlow, unarmedMul(UnarmedStrike), unarmedMul(UnarmedFollow));
}

float punchStride(bool striking)
{
    return 1.f / (striking ? splitScale(punchBlow, unarmedMul(UnarmedStrike), unarmedMul(UnarmedFollow))
                           : unarmedMul(UnarmedWindup) * skillWindup());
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
    // (rigsplit: the Guard sliders went, their share 1 as it shipped: the same float steps as with them, so every
    // drawn pose is bit for bit the same)
    const Guard& g    = table.guard[clampClass(wc)];
    const float  k    = 1.f;
    ready             = ready + (g.at - ready) * k;
    const glm::vec3 f = readyFw + (glm::normalize(g.fw) - readyFw) * k;
    readyFw           = glm::length(f) > 0.001f ? glm::normalize(f) : readyFw;
}

float twist()
{
    return vr_agrunt_tell_twist.value;
}

float stanceYaw(float rdy, float dist)
{
    const float nearU = vr_agrunt_tell_stance_near.value, farU = vr_agrunt_tell_stance_far.value;
    const float k = farU > nearU ? smooth((farU - dist) / (farU - nearU)) : (dist <= nearU ? 1.f : 0.f);
    return vr_agrunt_tell_stance_yaw.value * k * za::clamp(rdy, 0.f, 1.f);
}

glm::vec3 drawnLag(edict_t* g)
{
    glm::vec3 origin{0.f}, angles{0.f};
    return !(agarms::oldWays() & 16) && hitmodel::drawnPlace(g, origin, angles)
               ? origin - glm::vec3{g->v.origin[0], g->v.origin[1], g->v.origin[2]}
               : glm::vec3{0.f};
}

glm::vec3 turnShift(edict_t* g, const glm::vec3& handL)
{
    glm::vec3 origin{0.f}, angles{0.f};
    if ((agarms::oldWays() & 16) || !hitmodel::drawnPlace(g, origin, angles))
    {
        return glm::vec3{0.f};
    }
    constexpr float rad = 3.14159265f / 180.f;
    const float     ys  = g->v.angles[1] * rad;
    const float     cs = za::cos(ys), sn = za::sin(ys);
    const glm::vec3 lagW = origin - glm::vec3{g->v.origin[0], g->v.origin[1], g->v.origin[2]};
    const glm::vec3 q    = handL - glm::vec3{lagW.x * cs + lagW.y * sn, lagW.y * cs - lagW.x * sn, lagW.z};
    float           dy   = angles.y - g->v.angles[1];
    dy                   = dy - 360.f * za::floor((dy + 180.f) / 360.f);
    const float cd = za::cos(dy * rad), sd = za::sin(dy * rad);
    // (the anchor on the drawn body: q turned back by the yaw's lag)
    return handL - glm::vec3{q.x * cd + q.y * sd, q.y * cd - q.x * sd, q.z};
}

bool plant()
{
    return vr_agrunt_tell_plant.value != 0.f;
}

float step()
{
    return za::max(0.f, vr_agrunt_tell_step.value);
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

void setTun(const Tunable& t, float v) // (a development build's live value; the test's pins)
{
    tunableSet(tunableIndex(t.name), va("%g", static_cast<double>(v)));
}

[[nodiscard]] bool near(float a, float b, float tol = 1e-4f)
{
    return za::fabs(a - b) <= tol * za::max(1.f, za::fabs(b));
}

// A swing's five phases' lengths as the pose sees them: the wind-up's motion (where windFrac reaches 1) and hold, the
// strike to the blow (where the eased strike reaches blowEased) and the follow-through, the recovery.
struct Lengths
{
    float l[NumPhaseMuls];
};
[[nodiscard]] Lengths lengthsOf(int wc, float kind)
{
    float tw = 0.f, ts = 0.f, tr = 0.3f;
    swingTimes(wc, kind, tw, ts, tr);
    float lo = 0.f, hi = tw;
    for (int i = 0; i < 40; i++)
    {
        const float m                         = (lo + hi) * 0.5f;
        (windFrac(m, tw, wc) < 1.f ? lo : hi) = m;
    }
    const float motion = hi;
    lo = 0.f, hi = 1.f;
    for (int i = 0; i < 40; i++)
    {
        const float m                                 = (lo + hi) * 0.5f;
        (smooth(strikeFrac(m)) < blowEased ? lo : hi) = m;
    }
    const float blow = hi * ts;
    return {{motion, tw - motion, blow, ts - blow, tr}};
}

// The unarmed attacks' four phases as the pose sees them (a cross's and the shove's own times in): the wind-up, the
// strike to the blow (a punch's where its progress reaches punchBlow; the shove's whole push), what follows the blow
// (a punch's strike's rest; the shove's arms held out), the recovery.
struct UnarmedLengths
{
    float l[NumUnarmedMuls];
};
[[nodiscard]] UnarmedLengths punchLengths()
{
    float tw = 0.12f, ts = 0.11f, tr = 0.24f;
    punchTimes(tw, ts, tr);
    float lo = 0.f, hi = 1.f;
    for (int i = 0; i < 40; i++)
    {
        const float m                        = (lo + hi) * 0.5f;
        (punchFrac(m) < punchBlow ? lo : hi) = m;
    }
    return {{tw, hi * ts, ts - hi * ts, tr}};
}
[[nodiscard]] UnarmedLengths shoveLengths()
{
    float tw = 0.18f, ts = 0.12f, th = 0.1f, tr = 0.16f;
    shoveTimes(tw, ts, th, tr);
    return {{tw, ts, th, tr}};
}

// vr_meleetell_selftest's unarmed part (meleeunarmed): the multipliers at 1 leave a punch's and the shove's times and
// progress exactly; each at 0.5 and 2 makes its own phase alone that much longer (2: twice as long); a punch's blow
// lands where its strike's multiplier puts it; its step in as far in all; clamped to 0.25..4.
void unarmedSelftest(Check& ck)
{
    const Tunable* muls[NumUnarmedMuls] = {&vr_unarmed_tell_mul_windup,
                                           &vr_unarmed_tell_mul_strike,
                                           &vr_unarmed_tell_mul_follow,
                                           &vr_unarmed_tell_mul_recover};
    float          was[NumUnarmedMuls];
    for (int p = 0; p < NumUnarmedMuls; p++)
    {
        was[p] = muls[p]->value;
        setTun(*muls[p], 1.f);
    }
    constexpr const char* names[NumUnarmedMuls] = {"wind-up", "strike", "follow-through", "recovery"};
    {
        float tw = 0.12f, ts = 0.11f, tr = 0.24f, sw = 0.18f, ss = 0.12f, sh = 0.1f, sr = 0.16f;
        punchTimes(tw, ts, tr);
        shoveTimes(sw, ss, sh, sr);
        bool exact = tw == 0.12f && ts == 0.11f && tr == 0.24f && sw == 0.18f && ss == 0.12f && sh == 0.1f &&
                     sr == 0.16f && punchStride(false) == 1.f && punchStride(true) == 1.f;
        for (float x = 0.f; x <= 1.f; x += 0.0137f)
        {
            exact = exact && punchFrac(x) == x && punchTime(x) == x;
        }
        ck(exact, "unarmed x1: a punch's and the shove's times, progress and step in exactly as tuned");
    }
    const UnarmedLengths punchBase = punchLengths(), shoveBase = shoveLengths();
    for (int p = 0; p < NumUnarmedMuls; p++)
    {
        for (const float m : {0.5f, 2.f})
        {
            setTun(*muls[p], m);
            const UnarmedLengths punchGot = punchLengths(), shoveGot = shoveLengths();
            setTun(*muls[p], 1.f);
            bool ok = true;
            for (int q = 0; q < NumUnarmedMuls; q++)
            {
                ok = ok && near(punchGot.l[q], punchBase.l[q] * (q == p ? m : 1.f), 2e-4f) &&
                     near(shoveGot.l[q], shoveBase.l[q] * (q == p ? m : 1.f), 2e-4f);
            }
            ck(ok,
               va("unarmed x%.1f %s: only its phase scaled (a punch's %.3f -> %.3f s, the shove's %.3f -> %.3f s)",
                  m,
                  names[p],
                  punchBase.l[p],
                  punchGot.l[p],
                  shoveBase.l[p],
                  shoveGot.l[p]));
        }
    }
    {
        setTun(vr_unarmed_tell_mul_windup, 2.f);
        setTun(vr_unarmed_tell_mul_strike, 2.f);
        setTun(vr_unarmed_tell_mul_follow, 0.5f);
        float tw = 0.12f, ts = 0.11f, tr = 0.24f;
        punchTimes(tw, ts, tr);
        const float blowAt = tw + punchTime(punchBlow) * ts;
        ck(near(blowAt, 2.f * (0.12f + punchBlow * 0.11f), 1e-4f) &&
               near(tw + ts + tr - blowAt, 0.5f * 0.2f * 0.11f + 0.24f, 1e-4f),
           va("wind-up x2, strike x2, follow-through x0.5: a cross's blow at %.3f s (%.3f unscaled), twice as late",
              blowAt,
              0.12f + punchBlow * 0.11f));
        ck(punchFrac((blowAt - tw) / ts + 1e-4f) >= punchBlow && punchFrac((blowAt - tw) / ts - 1e-4f) < punchBlow,
           "the punch's pose's blow there");
        bool inv = true;
        for (float x = 0.f; x <= 1.f; x += 0.05f)
        {
            inv = inv && za::fabs(punchFrac(punchTime(x)) - x) < 1e-5f;
        }
        ck(inv && punchFrac(0.f) == 0.f && za::fabs(punchFrac(1.f) - 1.f) < 1e-5f, "punchTime is punchFrac's inverse");
        ck(near(punchStride(false), 0.5f) && near(punchStride(true) * (ts / 0.11f), 1.f),
           "its step in a tenth of a second shorter as its phases are longer: as far in all");
        setTun(vr_unarmed_tell_mul_strike, 10.f);
        setTun(vr_unarmed_tell_mul_follow, 0.01f);
        ck(unarmedMul(UnarmedStrike) == mulMost && unarmedMul(UnarmedFollow) == mulLeast, "unarmed: clamped to 0.25..4");
    }
    // (the armed swing's multipliers and the unarmed ones each their own)
    {
        for (int p = 0; p < NumUnarmedMuls; p++)
        {
            setTun(*muls[p], 2.f);
        }
        float tw = 0.f, ts = 0.f, tr = 0.3f;
        swingTimes(0, 0.f, tw, ts, tr);
        const float armed = tw + ts + tr;
        for (int p = 0; p < NumUnarmedMuls; p++)
        {
            setTun(*muls[p], 1.f);
        }
        tr = 0.3f;
        swingTimes(0, 0.f, tw, ts, tr);
        ck(armed == tw + ts + tr, "the unarmed multipliers leave an armed swing alone");
    }
    for (int p = 0; p < NumUnarmedMuls; p++)
    {
        setTun(*muls[p], was[p]);
    }
}

// vr_meleetell_selftest's difficulty part (meleeskill), the phase multipliers as tuned: on each difficulty every
// attack's wind-up (its hold in it) and recovery times its two scales, its strike and follow-through the same bit for
// bit, a puncher's step in as far in all. (The x1 parts above: at scale 1 the times are the tuned ones exactly.) Prints
// every attack's tell in seconds on each difficulty: its wind-up with its hold, and its blow.
void skillSelftest(Check& ck)
{
    constexpr const char* skillNames[numSkills] = {"Easy", "Normal", "Hard", "Nightmare"};
    constexpr int         numAttacks            = numClasses + 4;
    constexpr const char* attackNames[numAttacks] = {"sword", "axe", "hammer", "jab", "cross", "hook/uppercut", "shove"};
    struct Times
    {
        float tw{0.f}, ts{0.f}, th{0.f}, tr{0.f}, blow{0.f};
    };
    const auto timesOf = [](int a)
    {
        Times t;
        if (a < numClasses)
        {
            t.tr = a == classSword ? 0.3f : 0.36f; // (VR_AGP_Times: its weight's recovery)
            swingTimes(a, 1.f, t.tw, t.ts, t.tr);
            t.blow = t.tw + strikeTime(blowShare()) * t.ts;
            return t;
        }
        const int k = a - numClasses;
        if (k == 3) // (VR_AGP_SHOVE_*)
        {
            t.tw = 0.18f, t.ts = 0.12f, t.th = 0.1f, t.tr = 0.16f;
            shoveTimes(t.tw, t.ts, t.th, t.tr);
            t.blow = t.tw + t.ts;
            return t;
        }
        t.tw = k == 0 ? 0.08f : k == 1 ? 0.12f : 0.14f; // (VR_AGP_Times' punches)
        t.ts = k == 0 ? 0.1f : k == 1 ? 0.11f : 0.13f;
        t.tr = k == 0 ? 0.18f : 0.24f;
        punchTimes(t.tw, t.ts, t.tr);
        t.blow = t.tw + punchTime(punchBlow) * t.ts;
        return t;
    };
    Cvar_SetValueQuick(&skill, 1.f);
    const float wNormal = skillWindup(), rNormal = skillRecover();
    Times       normal[numAttacks];
    for (int a = 0; a < numAttacks; a++)
    {
        normal[a] = timesOf(a);
    }
    const float stride = punchStride(false), strideStrike = punchStride(true);
    for (int s = 0; s < numSkills; s++)
    {
        Cvar_SetValueQuick(&skill, static_cast<float>(s));
        const float w = skillWindup() / wNormal, r = skillRecover() / rNormal;
        for (int a = 0; a < numAttacks; a++)
        {
            const Times &n = normal[a], t = timesOf(a);
            ck(near(t.tw, n.tw * w) && near(t.tr, n.tr * r) && t.ts == n.ts && t.th == n.th &&
                   (s != 1 || (t.tw == n.tw && t.tr == n.tr)) && near(t.blow - t.tw, n.blow - n.tw),
               va("%s, %s: its wind-up and recovery by the difficulty, its strike and follow-through the same",
                  skillNames[s],
                  attackNames[a]));
            Con_Printf("meleetell_tell: %-9s %-13s wind-up and hold %.3f s, blow at %.3f s, recovery %.3f s, whole %.3f s\n",
                       skillNames[s],
                       attackNames[a],
                       t.tw,
                       t.blow,
                       t.tr,
                       t.tw + t.ts + t.th + t.tr);
        }
        ck(near(punchStride(false) * w, stride) && punchStride(true) == strideStrike, "a puncher's step in as far in all");
    }
}

// vr_meleetell_selftest: the times, the phase multipliers (1: the tuned swing exactly; each at 0.5 and 2 its own phase
// alone that much longer, the blow moved with it, clamped to 0.25..4), the hold, the chamber, the guards, the stance,
// the step as tuned; then the unarmed attacks' (unarmedSelftest) and the difficulty's (skillSelftest).
void selftest_f()
{
    Check          ck;
    const float    wasSkill           = skill.value;
    const Tunable* muls[NumPhaseMuls] = {&vr_agrunt_tell_mul_windup,
                                         &vr_agrunt_tell_mul_hold,
                                         &vr_agrunt_tell_mul_strike,
                                         &vr_agrunt_tell_mul_follow,
                                         &vr_agrunt_tell_mul_recover};
    float          wasMul[NumPhaseMuls];
    for (int p = 0; p < NumPhaseMuls; p++)
    {
        wasMul[p] = muls[p]->value;
        setTun(*muls[p], 1.f);
    }
    Cvar_SetValueQuick(&skill, 1.f);
    const float wasNormal[2] = {vr_agrunt_tell_skill_normal.value, vr_agrunt_tell_skill_recover_normal.value};
    setTun(vr_agrunt_tell_skill_normal, 1.f);
    setTun(vr_agrunt_tell_skill_recover_normal, 1.f);
    constexpr const char* phaseNames[NumPhaseMuls] = {"wind-up", "hold", "strike", "follow-through", "recovery"};

    // The multipliers at 1: the tuned swing exactly (the times as their tunables give them, the progress unscaled)
    for (int c = 0; c < 3; c++)
    {
        const float rawW = byClass(c,
                                   vr_agrunt_tell_windup_sword.value,
                                   vr_agrunt_tell_windup_axe.value,
                                   vr_agrunt_tell_windup_hammer.value);
        const float rawH = byClass(c,
                                   vr_agrunt_tell_hold_sword.value,
                                   vr_agrunt_tell_hold_axe.value,
                                   vr_agrunt_tell_hold_hammer.value);
        for (int k = 0; k < 4; k++)
        {
            float tw = 0.f, ts = 0.f, tr = 0.3f;
            swingTimes(c, static_cast<float>(k), tw, ts, tr);
            ck(tw == rawW + rawH && ts == strikeBase(c, static_cast<float>(k)) && tr == 0.3f,
               "x1: the times the tunables' exactly");
        }
        bool exact = true;
        for (float x = 0.f; x <= 1.f; x += 0.0137f)
        {
            exact = exact && strikeFrac(x) == x && strikeTime(x) == x &&
                    windFrac(x, 0.56f, c) == za::min(1.f, x / za::max(0.001f, 0.56f * (rawW / (rawW + rawH))));
        }
        ck(exact, "x1: the wind-up's and the strike's progress unscaled");
    }
    ck(&keys(0, 7.f) == &keys(0, 3.f), "any other kind is the rising one (as QC)");

    // Each multiplier at 0.5 and 2: its own phase alone that much longer
    for (int c = 0; c < 3; c++)
    {
        for (int k = 0; k < 4; k += 3)
        {
            const Lengths base = lengthsOf(c, static_cast<float>(k));
            for (int p = 0; p < NumPhaseMuls; p++)
            {
                for (const float m : {0.5f, 2.f})
                {
                    setTun(*muls[p], m);
                    const Lengths got = lengthsOf(c, static_cast<float>(k));
                    setTun(*muls[p], 1.f);
                    bool ok = true;
                    for (int q = 0; q < NumPhaseMuls; q++)
                    {
                        ok = ok && near(got.l[q], base.l[q] * (q == p ? m : 1.f), 2e-4f);
                    }
                    ck(ok,
                       va("x%.1f %s: only its phase scaled (class %d kind %d: %.3f -> %.3f s)",
                          m,
                          phaseNames[p],
                          c,
                          k,
                          base.l[p],
                          got.l[p]));
                }
            }
        }
    }
    // The blow lands at the scaled strike's time (where the pose's eased strike reaches 0.55), and the inverse holds
    {
        setTun(vr_agrunt_tell_mul_strike, 2.f);
        setTun(vr_agrunt_tell_mul_follow, 0.5f);
        float tw = 0.f, ts = 0.f, tr = 0.3f;
        swingTimes(0, 0.f, tw, ts, tr);
        const float base   = strikeBase(0, 0.f);
        const float blowAt = tw + strikeTime(blowShare()) * ts;
        ck(near(blowAt - tw, base * blowShare() * 2.f, 1e-4f) &&
               near(ts - (blowAt - tw), base * (1.f - blowShare()) * 0.5f, 1e-4f),
           va("strike x2, follow-through x0.5: the blow at %.3f s into the strike (%.3f unscaled)",
              blowAt - tw,
              base * blowShare()));
        ck(smooth(strikeFrac((blowAt - tw) / ts + 1e-4f)) >= blowEased &&
               smooth(strikeFrac((blowAt - tw) / ts - 1e-4f)) < blowEased,
           "the pose's blow there");
        bool inv = true;
        for (float x = 0.f; x <= 1.f; x += 0.05f)
        {
            inv = inv && za::fabs(strikeFrac(strikeTime(x)) - x) < 1e-5f;
        }
        ck(inv && strikeFrac(0.f) == 0.f && za::fabs(strikeFrac(1.f) - 1.f) < 1e-5f, "strikeTime is strikeFrac's inverse");
        setTun(vr_agrunt_tell_mul_strike, 10.f);
        setTun(vr_agrunt_tell_mul_follow, 0.01f);
        ck(mul(PhaseStrike) == mulMost && mul(PhaseFollow) == mulLeast, "clamped to 0.25..4");
        setTun(vr_agrunt_tell_mul_strike, 1.f);
        setTun(vr_agrunt_tell_mul_follow, 1.f);
    }

    for (int c = 0; c < 3; c++)
    {
        float tw = 0.28f, ts = 0.15f, tr = 0.3f;
        swingTimes(c, 2.f, tw, ts, tr);
        const float motion = tw * windup(c) / (windup(c) + hold(c));
        ck(windFrac(motion * 0.5f, tw, c) > 0.45f && windFrac(motion * 0.5f, tw, c) < 0.55f,
           "half way through the motion at half its time");
        ck(windFrac(motion + 0.001f, tw, c) == 1.f && windFrac(tw - 0.001f, tw, c) == 1.f, "held at the chamber");
        const Keys&     k1 = keys(c, 1.f);
        const glm::vec3 w  = chamberOf(c, k1.w, k1.c);
        ck(glm::length(w - k1.c) > glm::length(k1.w - k1.c) + 0.5f * vr_agrunt_tell_chamber.value,
           "the chamber drawn further back");
        glm::vec3 r{10.f, -7.f, 4.f}, rf = glm::normalize(glm::vec3{0.3f, 0.1f, 0.95f});
        guard(c, r, rf);
        ck(glm::length(r - table.guard[c].at) < 0.01f, "the class's guard");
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
            ck(cap <= 0.f || est <= cap * 1.001f, "the estimated tip within its cap");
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
       "the stance near, none far or out of guard");
    ck(za::fabs(stepAt(0.29f, 0.29f, 0) - step()) < 1e-4f && stepAt(0.f, 0.29f, 0) == 0.f, "one step over the wind-up");
    for (int p = 0; p < NumPhaseMuls; p++)
    {
        setTun(*muls[p], wasMul[p]);
    }
    unarmedSelftest(ck);
    setTun(vr_agrunt_tell_skill_normal, wasNormal[0]);
    setTun(vr_agrunt_tell_skill_recover_normal, wasNormal[1]);
    skillSelftest(ck);
    Cvar_SetValueQuick(&skill, wasSkill);
    ck.t.verdict("meleetell_selftest");
}

// vr_meleetell_keys [load | save | print | check]: the swing keys' data file (quakevr/data/meleetell_keys.txt). check:
// the shipped file found with every swing and guard line, its text read back the same, an edited set's too, dirty after
// an edit, and a load puts the file's keys back. Ends `meleetell_keys: N passed, M failed`.
void keys_f()
{
    const char* what = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(what, "load"))
    {
        Con_Printf("meleetell_keys: %s %s\n", load() ? "loaded" : "no file (placeholders):", filePath());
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
                   found ? (lacking > 0 ? "loaded, lines missing" : "loaded") : "NOT FOUND: placeholders",
                   dirty() ? ", edited" : "");
        return;
    }
    testkit::Tally t;
    const char*    name = "meleetell_keys";
    const Set      kept = table;
    t.check(load(), name, va("the shipped file found: %s", filePath()));
    t.check(missing() == 0, name, va("every swing and guard line there (%d missing)", missing()));
    const Set shipped = table;
    Set       back    = placeholders();
    for (int c = 0; c < numClasses; c++)
    {
        back.swing[c][1].w = glm::vec3{99.f}; // (overwritten by the text: every line read)
        back.guard[c].fw   = glm::vec3{-9.f};
    }
    t.check(parse(fileText(table).cStr(), back) == numEntries && meleetell::same(back, table),
            name,
            "its text read back: the same keys");
    Set edited = table;
    edited.swing[2][3].c += glm::vec3{0.125f, -0.5f, 2.25f};
    edited.guard[1].at.x = 3.5f;
    Set edBack           = placeholders();
    (void)parse(fileText(edited).cStr(), edBack);
    t.check(meleetell::same(edBack, edited), name, "an edited set's text read back: the same keys");
    table.swing[0][0].w.z += 4.f;
    touched();
    t.check(dirty(), name, "an edit: dirty");
    (void)load();
    t.check(meleetell::same(table, shipped) && !dirty(), name, "a load after an edit: the file's keys back, clean");
    Set partial = placeholders();
    t.check(parse("guard axe at 1 2 3 fw 0 0 1\nswing hammer flat wind 1 1 1\nswing hammer flat arc 2 2 2\n", partial) == 2 &&
                meleetell::same(placeholders(),
                                [&]
    {
        Set p         = partial;
        p.guard[1]    = missingGuard;
        p.swing[2][2] = missingKey;
        return p;
    }()),
            name,
            "a partial file: its two entries read once each, the rest placeholders");
    table = kept;
    t.verdict(name);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_meleetell_selftest", selftest_f);
    Cmd_AddCommand("vr_meleetell_keys", keys_f);
    (void)load(); // (the swing keys' file: shipped; missing, a warning and placeholders)
}

} // namespace qvr::meleetell
