// vr_dazzledata.cpp -- the dazzle shield's per-kind tweaks (vr_dazzledata.hpp): the table, its file, QC's dazzletweak.
//
// The file (quakevr/data/dazzle.txt, under the last base folder that has a quakevr/ folder, as the armour's and the
// reloads'): one line a field that is not zero, `<kind> <single|dual> <field> <values>`, fields hand, hand_turn, elbow
// (three numbers), twist (one), gun, gun_turn (three), stretch (one). A field left out is zero; no file: all zero (the base pose exactly).

#include "vr_dazzledata.hpp"

#include "vr_agpose.hpp"
#include "vr_cvars.hpp"
#include "vr_engine.hpp"
#include "vr_files.hpp"
#include "vr_held.hpp"
#include "vr_strings.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include <stdio.h>
#include <string.h>

namespace qvr::dazzledata
{

namespace
{

constexpr const char* kindNames[kindCount] = {"grunt", "enforcer", "knight", "deathknight", "deathguard", "crossbowknight"};
constexpr const char* kindLabels[kindCount] = {"Grunt", "Enforcer", "Knight", "Death Knight", "AD Death Guard", "AD Crossbow Knight"};
constexpr const char* setNames[setCount] = {"single", "dual"};
constexpr const char* meleeSetNames[setCount] = {"single_melee", "dual_melee"};
constexpr const char* gunClassNames[gunClassCount] = {"pistol", "rifle", "heavy", "melee", "fists", "two", "two_melee"};
constexpr const char* gunClassLabels[gunClassCount] = {"Pistol", "Rifle / Shotgun", "Heavy", "Melee", "Fists", "Two Guns",
    "Two Melee"};

struct Table
{
    Tweak tweaks[kindCount][setCount];
    // The melee sets (his words 2026-11-30, route 3: "the poses start the same as the ranged ones, but I tweak them
    // separately"): used while its right hand holds a melee weapon. Not its own (the default): a copy of the ranged set,
    // kept current (meleeAt), never saved; its own once edited (meleeOwn), saved as `<kind> single_melee ...`.
    Tweak melee[kindCount][setCount];
    bool meleeOwned[kindCount][setCount]{};
    bool meleeHint{false}; // (the native pose's: the humanoid shielding now holds a melee weapon; PF_dazzletweak)
    // The gun hand's per weapon class (dazzle6), and while parsing: the classes given their own lines, an old file's set
    // lines (single, dual, single_melee, dual_melee: the classes they covered seeded from them after)
    GunTweak gun[kindCount][gunClassCount];
    bool gunSeen[kindCount][gunClassCount]{};
    GunTweak legacy[kindCount][setCount * 2];
    int gunHint{-1}; // (the native pose's: its pose class; PF_dazzletweak)
    bool loaded{false};
    int revision{0};
    int saved{0};
};
Table table;                // seat-shared: dazzle.txt's tweaks (the server's data, one file)
char pathText[MAX_OSPATH];  // seat-shared: dazzle.txt's path

[[nodiscard]] int indexOf(const za::StringView w, const char* const* names, int n)
{
    for(int i = 0; i < n; i++)
    {
        if(w == za::StringView{names[i]})
        {
            return i;
        }
    }
    return -1;
}

void parse(const za::StringView text)
{
    int lineNo = 0;
    files::forLines(text, [&](za::StringView line) {
        lineNo++;
        files::Words words{line};
        za::StringView kindW, setW, fieldW;
        if(!words.next(kindW) || kindW.size() == 0 || kindW[0] == '/')
        {
            return; // (blank, or a comment)
        }
        if(!words.next(setW) || !words.next(fieldW))
        {
            Con_Printf("\x02%s:%d: expected \"<kind> <single|dual> <field> <values>\"\n", pathText, lineNo);
            return;
        }
        const int kind = indexOf(kindW, kindNames, kindCount);
        const int gc = indexOf(setW, gunClassNames, gunClassCount);
        if(kind >= 0 && gc >= 0)
        {
            // (a gun class's own line: dazzle6)
            GunTweak& g = table.gun[kind][gc];
            glm::vec3* gv = fieldW == za::StringView{"gun"} ? &g.off : fieldW == za::StringView{"gun_turn"} ? &g.turn : nullptr;
            glm::vec3 r{0.f};
            if(!gv || !words.next(r.x) || !words.next(r.y) || !words.next(r.z))
            {
                Con_Printf("\x02%s:%d: bad field \"%.*s\"\n", pathText, lineNo, static_cast<int>(fieldW.size()), fieldW.data());
                return;
            }
            *gv = r;
            table.gunSeen[kind][gc] = true;
            return;
        }
        const int meleeSet = indexOf(setW, meleeSetNames, setCount);
        const int set = meleeSet >= 0 ? meleeSet : indexOf(setW, setNames, setCount);
        if(kind < 0 || set < 0)
        {
            Con_Printf("\x02%s:%d: no kind or set \"%.*s %.*s\" (skipped)\n", pathText, lineNo, static_cast<int>(kindW.size()),
                kindW.data(), static_cast<int>(setW.size()), setW.data());
            return;
        }
        if(meleeSet >= 0)
        {
            table.meleeOwned[kind][set] = true;
        }
        Tweak& t = meleeSet >= 0 ? table.melee[kind][set] : table.tweaks[kind][set];
        GunTweak& old = table.legacy[kind][meleeSet >= 0 ? setCount + set : set]; // (an old file's: seeds its classes)
        glm::vec3* v = fieldW == za::StringView{"hand"} ? &t.hand
                       : fieldW == za::StringView{"hand_turn"} ? &t.handTurn
                       : fieldW == za::StringView{"elbow"} ? &t.elbow
                       : fieldW == za::StringView{"gun"} ? &old.off
                       : fieldW == za::StringView{"gun_turn"} ? &old.turn
                                                          : nullptr;
        bool ok = true;
        if(v)
        {
            glm::vec3 r{0.f};
            ok = words.next(r.x) && words.next(r.y) && words.next(r.z);
            *v = ok ? r : *v;
        }
        else if(fieldW == za::StringView{"twist"})
        {
            float f = 0.f;
            ok = words.next(f);
            t.twist = ok ? f : t.twist;
        }
        else if(fieldW == za::StringView{"stretch"})
        {
            float f = 0.f;
            ok = words.next(f);
            t.stretch = ok ? za::clamp(f, 0.f, Tweak::stretchMost) : t.stretch;
        }
        else
        {
            ok = false;
        }
        if(!ok)
        {
            Con_Printf("\x02%s:%d: bad field \"%.*s\"\n", pathText, lineNo, static_cast<int>(fieldW.size()), fieldW.data());
        }
    });
    // (an old file's set lines seed the classes with no line of their own, as they were used: single the guns and the
    // fists, its melee set (its own, else single's) a melee weapon, dual two guns, its melee set two melee weapons)
    for(int k = 0; k < kindCount; k++)
    {
        const GunTweak& single = table.legacy[k][0];
        const GunTweak& dual = table.legacy[k][1];
        const GunTweak& singleM = table.meleeOwned[k][0] ? table.legacy[k][setCount] : single;
        const GunTweak& dualM = table.meleeOwned[k][1] ? table.legacy[k][setCount + 1] : dual;
        const GunTweak* from[gunClassCount] = {&single, &single, &single, &singleM, &single, &dual, &dualM};
        for(int c = 0; c < gunClassCount; c++)
        {
            if(!table.gunSeen[k][c])
            {
                table.gun[k][c] = *from[c];
            }
        }
    }
}

[[nodiscard]] za::String fileText()
{
    za::String out{"// quakevr/data/dazzle.txt -- the flashlight dazzle's shield pose tweaked per armed humanoid kind (vr_dazzledata.hpp;\n"
                   "// written by the Dazzle Studio, vr_dazzlestudio). Laid on the base pose (QC VR_AGP_Shield); a field left out is zero,\n"
                   "// all zero is the base pose exactly. `<kind> <single|dual> <field> <values>`: kinds grunt enforcer knight deathknight\n"
                   "// deathguard crossbowknight; single: one weapon (or none), dual: two (vr_agrunt_dazzle_dual's shield). Fields:\n"
                   "// hand (the shielding hand moved: forward, left, up in its body, units), hand_turn (the shielding hand turned, pitch\n"
                   "// yaw roll degrees: one weapon its bare hand at the wrist, two the left weapon in that hand), elbow (added to its\n"
                   "// elbow's way '0.3 1 -0.45'), twist (degrees: the elbow turned about the shoulder-to-hand line), stretch (the\n"
                   "// dazzle's own IK stretch, 0 .. 0.5: added to its kind's IK stretch while it shields).\n"
                   "// single_melee, dual_melee: the set used while its right hand holds a melee weapon (none: the ranged set).\n"
                   "// The gun hand per weapon class: `<kind> <pistol|rifle|heavy|melee|fists|two|two_melee> gun|gun_turn x y z`: gun\n"
                   "// (the gun hand moved away while it shields: forward, left, up), gun_turn (turned about its grip, pitch yaw roll;\n"
                   "// aimed, only its roll about the aim line shows).\n"};
    for(int k = 0; k < kindCount; k++)
    {
        for(int s = 0; s < setCount * 2; s++)
        {
            const bool m = s >= setCount;
            if(m && !table.meleeOwned[k][s - setCount])
            {
                continue;
            }
            const Tweak& t = m ? table.melee[k][s - setCount] : table.tweaks[k][s];
            const char* kn = kindNames[k];
            const char* sn = m ? meleeSetNames[s - setCount] : setNames[s];
            const auto vec = [&](const char* field, const glm::vec3& v) {
                if(v != glm::vec3{0.f} || (m && !ZA_STRCMP(field, "hand"))) // (a melee set's hand always: it is there)
                {
                    strings::appendf(out, "%s %s %s %g %g %g\n", kn, sn, field, v.x, v.y, v.z);
                }
            };
            vec("hand", t.hand);
            vec("hand_turn", t.handTurn);
            vec("elbow", t.elbow);
            if(t.twist != 0.f)
            {
                strings::appendf(out, "%s %s twist %g\n", kn, sn, t.twist);
            }
            if(t.stretch != 0.f)
            {
                strings::appendf(out, "%s %s stretch %g\n", kn, sn, t.stretch);
            }
        }
        for(int c = 0; c < gunClassCount; c++)
        {
            const GunTweak& g = table.gun[k][c];
            if(g.off != glm::vec3{0.f})
            {
                strings::appendf(out, "%s %s gun %g %g %g\n", kindNames[k], gunClassNames[c], g.off.x, g.off.y, g.off.z);
            }
            if(g.turn != glm::vec3{0.f})
            {
                strings::appendf(out, "%s %s gun_turn %g %g %g\n", kindNames[k], gunClassNames[c], g.turn.x, g.turn.y, g.turn.z);
            }
        }
    }
    return out;
}

void load_f()
{
    Con_Printf("dazzledata: %s %s\n", filePath(), load() ? "read" : "not found: all zero (the base pose)");
}

void save_f()
{
    Con_Printf("dazzledata: %s %s\n", filePath(), save() ? "written" : "COULD NOT BE WRITTEN");
}

} // namespace

bool Tweak::zero() const
{
    return hand == glm::vec3{0.f} && handTurn == glm::vec3{0.f} && elbow == glm::vec3{0.f} && twist == 0.f && stretch == 0.f;
}

int gunClassOf(int poseClass)
{
    switch(poseClass)
    {
        case agpose::Pistol: return GunPistol;
        case agpose::Launcher:
        case agpose::Sprayer:
        case agpose::LaserCannon:
        case agpose::Widowmaker: return GunHeavy;
        case agpose::Melee:
        case agpose::Melee2:
        case agpose::Saw:
        case agpose::Pole: return GunMelee;
        case agpose::Fists: return GunFists;
        case agpose::TwoGuns: return GunTwo;
        case agpose::TwoMelee: return GunTwoMelee;
        default: return GunRifle;
    }
}

const char* gunClassName(int c)
{
    return gunClassNames[za::clamp(c, 0, gunClassCount - 1)];
}

const char* gunClassLabel(int c)
{
    return gunClassLabels[za::clamp(c, 0, gunClassCount - 1)];
}

GunTweak& gunAt(int kind, int c)
{
    if(!table.loaded)
    {
        (void)load();
    }
    return table.gun[za::clamp(kind, 0, kindCount - 1)][za::clamp(c, 0, gunClassCount - 1)];
}

void setGunClassHint(int poseClass)
{
    table.gunHint = poseClass;
}

glm::quat turnQuat(const glm::vec3& pyr)
{
    if(pyr == glm::vec3{0.f})
    {
        return glm::quat{1.f, 0.f, 0.f, 0.f};
    }
    return glm::normalize(glm::quat_cast(held::axesFromAngles(&pyr[0], true)));
}

glm::vec3 turnVector(const glm::vec3& pyr)
{
    glm::quat q = turnQuat(pyr);
    q = q.w < 0.f ? -q : q;
    const float s = za::sqrt(za::max(0.f, 1.f - q.w * q.w));
    if(s < 1e-6f)
    {
        return glm::vec3{0.f};
    }
    const float deg = 2.f * za::acos(za::min(1.f, q.w)) * (180.f / 3.14159265f);
    return glm::vec3{q.x, q.y, q.z} / s * deg;
}

const char* kindName(int kind)
{
    return kindNames[za::clamp(kind, 0, kindCount - 1)];
}

const char* kindLabel(int kind)
{
    return kindLabels[za::clamp(kind, 0, kindCount - 1)];
}

Tweak& at(int kind, int set)
{
    if(!table.loaded)
    {
        (void)load();
    }
    return table.tweaks[za::clamp(kind, 0, kindCount - 1)][za::clamp(set, 0, setCount - 1)];
}

Tweak& meleeAt(int kind, int set)
{
    Tweak& ranged = at(kind, set);
    kind = za::clamp(kind, 0, kindCount - 1);
    set = za::clamp(set, 0, setCount - 1);
    if(!table.meleeOwned[kind][set])
    {
        table.melee[kind][set] = ranged; // (not its own: the ranged set's, as it is now)
    }
    return table.melee[kind][set];
}

bool meleeOwn(int kind, int set)
{
    (void)at(kind, set);
    return table.meleeOwned[za::clamp(kind, 0, kindCount - 1)][za::clamp(set, 0, setCount - 1)];
}

void setMeleeOwn(int kind, int set, bool own)
{
    (void)meleeAt(kind, set);
    table.meleeOwned[za::clamp(kind, 0, kindCount - 1)][za::clamp(set, 0, setCount - 1)] = own;
    touched();
}

const Tweak& used(int kind, int set, bool melee)
{
    return melee && meleeOwn(kind, set) ? meleeAt(kind, set) : at(kind, set);
}

void setMeleeHint(bool melee)
{
    table.meleeHint = melee;
}

void touched()
{
    table.revision++;
}

int revision()
{
    return table.revision;
}

int savedRevision()
{
    return table.saved;
}

const char* filePath()
{
    // (quakevr/ in the last base folder that has one, as the armour's and the reloads': the file the studio writes is the one read)
    const char* name = vr_dazzle_file.string && vr_dazzle_file.string[0] ? vr_dazzle_file.string : "data/dazzle.txt";
    for(int i = com_numbasedirs - 1; i >= 0; i--)
    {
        char dir[MAX_OSPATH];
        q_snprintf(dir, sizeof(dir), "%s/quakevr", com_basedirs[i]);
        if(files::isDirectory(dir) || i == 0)
        {
            q_snprintf(pathText, sizeof(pathText), "%s/%s", dir, name);
            return pathText;
        }
    }
    q_snprintf(pathText, sizeof(pathText), "quakevr/%s", name);
    return pathText;
}

bool load()
{
    const char* path = filePath();
    clear();
    za::String text;
    const bool found = files::readText(path, text);
    if(found)
    {
        parse(za::StringView{text.cStr()});
    }
    table.revision++;
    table.saved = table.revision;
    return found;
}

bool save()
{
    const char* path = filePath();
    char dir[MAX_OSPATH];
    q_strlcpy(dir, path, sizeof(dir));
    if(char* slash = strrchr(dir, '/'))
    {
        *slash = 0;
        (void)files::createDirectories(dir);
    }
    const bool ok = files::writeText(path, za::StringView{fileText().cStr()});
    if(ok)
    {
        table.saved = table.revision;
    }
    return ok;
}

void clear()
{
    table.loaded = true;
    for(int k = 0; k < kindCount; k++)
    {
        for(int s = 0; s < setCount; s++)
        {
            table.tweaks[k][s] = Tweak{};
            table.melee[k][s] = Tweak{};
            table.meleeOwned[k][s] = false;
            table.legacy[k][s] = table.legacy[k][setCount + s] = GunTweak{};
        }
        for(int c = 0; c < gunClassCount; c++)
        {
            table.gun[k][c] = GunTweak{};
            table.gunSeen[k][c] = false;
        }
    }
    touched();
}

void initConversion(); // (below)

void init()
{
    Cmd_AddCommand("vr_dazzle_load", load_f);
    Cmd_AddCommand("vr_dazzle_save", save_f);
    initConversion();
}

// ---- The Rig Studio's Dazzle Shield keys (dazzlerig; agpose::Dazzle) -------------------------------------------------

namespace
{

// The set's own class (the old sets: single, single_melee, dual, dual_melee).
[[nodiscard]] int setClass(int set, bool melee)
{
    return set == 1 ? (melee ? agpose::TwoMelee : agpose::TwoGuns) : (melee ? agpose::Melee : agpose::Gun);
}

// The old gun class of a Dazzle Shield key's class (dazzle6's: the conversion and the compare).
[[nodiscard]] int legacyGunClass(int klass)
{
    switch(klass)
    {
        case agpose::Pistol: return GunPistol;
        case agpose::Launcher: return GunHeavy;
        case agpose::Melee: return GunMelee;
        case agpose::Fists: return GunFists;
        case agpose::TwoGuns: return GunTwo;
        case agpose::TwoMelee: return GunTwoMelee;
        default: return GunRifle;
    }
}

// The Dazzle Shield key classes (agpose::dazzleClass's own): one key each per kind.
constexpr int dazzleKeyClasses[] = {agpose::Gun, agpose::Pistol, agpose::Launcher, agpose::Melee, agpose::Fists,
    agpose::TwoGuns, agpose::TwoMelee};

// The old path's answer (dazzle.txt: dazzle6's dazzletweak).
[[nodiscard]] glm::vec3 legacyField(int kind, int set, bool melee, int hint, int field)
{
    const Tweak& t = used(kind, set, melee);
    const int gc = hint >= 0 ? gunClassOf(hint) : set == 1 ? (melee ? GunTwoMelee : GunTwo) : (melee ? GunMelee : GunRifle);
    const GunTweak& g = gunAt(kind, gc);
    return field == 0 ? t.hand : field == 1 ? t.handTurn : field == 2 ? t.elbow : field == 3 ? glm::vec3{t.twist, 0.f, 0.f}
           : field == 4 ? g.off : field == 5 ? g.turn : field == 6 ? turnVector(t.handTurn) : field == 7 ? glm::vec3{t.stretch, 0.f, 0.f}
                                                                                                    : glm::vec3{0.f};
}

[[nodiscard]] glm::vec3 keyField(int kind, int set, bool melee, int hint, int field)
{
    const Shield s = shieldOf(kind, set, melee, hint);
    return field == 0 ? s.hand : field == 1 ? s.handTurn : field == 2 ? s.elbow : field == 3 ? glm::vec3{s.twist, 0.f, 0.f}
           : field == 4 ? s.gunOff : field == 5 ? s.gunTurn : field == 6 ? s.handVec : field == 7 ? glm::vec3{s.stretch, 0.f, 0.f}
                                                                                                : glm::vec3{0.f};
}

// vr_dazzle_rows <cfg path> (the conversion, once): dazzle.txt's sets and gun classes as Dazzle Shield keys, written as a
// config's vr_agrunt_poses line (4 decimals) for pose_defaults.py --in-place to make shipped rows of. A gun category's key
// equal to its kind's rifle key is left out (it follows the rifle's, agpose's shippedOf).
void rows_f()
{
    if(Cmd_Argc() < 2)
    {
        Con_Printf("vr_dazzle_rows <cfg path>\n");
        return;
    }
    (void)at(0, 0); // (the file read)
    za::String text{"vr_agrunt_poses \""};
    int n = 0;
    for(int k = 0; k < kindCount; k++)
    {
        agpose::Key rifle;
        for(const int c : dazzleKeyClasses)
        {
            const bool melee = c == agpose::Melee || c == agpose::TwoMelee;
            const int set = c == agpose::TwoGuns || c == agpose::TwoMelee ? 1 : 0;
            const Tweak& t = used(k, set, melee);
            const GunTweak& g = gunAt(k, legacyGunClass(c));
            agpose::Key key;
            key.v[agpose::RPos] = g.off;
            key.v[agpose::RTurn] = turnVector(g.turn);
            key.v[agpose::LPos] = t.hand;
            key.v[agpose::LTurn] = turnVector(t.handTurn);
            key.v[agpose::ElbowL] = t.elbow;
            key.v[agpose::DazzleExtra] = glm::vec3{t.twist, t.stretch, 0.f};
            bool zero = true, asRifle = true;
            for(int p = 0; p < agpose::NumParts; p++)
            {
                zero = zero && key.v[p] == glm::vec3{0.f};
                asRifle = asRifle && key.v[p] == rifle.v[p];
            }
            if(c == agpose::Gun)
            {
                rifle = key;
            }
            if((agpose::isGunCategory(c) && c != agpose::Gun) ? asRifle : zero)
            {
                continue;
            }
            strings::appendf(text, "%d", agpose::code(k, c, agpose::Dazzle, 0));
            for(int p = 0; p < agpose::NumParts; p++)
            {
                for(int a = 0; a < 3; a++)
                {
                    strings::appendf(text, " %.4f", static_cast<double>(key.v[p][a]));
                }
            }
            text += ";";
            n++;
        }
    }
    text += "\"\n";
    const bool ok = files::writeText(Cmd_Argv(1), za::StringView{text.cStr()});
    Con_Printf("dazzle rows: %d keys %s %s\n", n, ok ? "written to" : "COULD NOT BE WRITTEN to", Cmd_Argv(1));
}

// vr_dazzle_compare (the conversion's data check): dazzletweak's every answer from the keys against dazzle.txt's, every
// kind, pose class (and none: QuakeC's own pose), set, melee flag and field; the turns as rotations (degrees apart), the
// rest as numbers. Verdict "dazzlecompare: N passed, M failed".
void compare_f()
{
    constexpr float placeMost = 0.001f, turnMost = 0.01f;
    float worst[8]{};
    testkit::Tally tally;
    for(int k = 0; k < kindCount; k++)
    {
        for(int hint = -1; hint < agpose::NumClasses; hint++)
        {
            if(hint >= 0 && !agpose::isClass(hint))
            {
                continue;
            }
            for(int set = 0; set < 2; set++)
            {
                for(int m = 0; m < 2; m++)
                {
                    for(int f = 0; f < 8; f++)
                    {
                        const glm::vec3 a = legacyField(k, set, m != 0, hint, f);
                        const glm::vec3 b = keyField(k, set, m != 0, hint, f);
                        float off = 0.f;
                        if(f == 1 || f == 5)
                        {
                            const float d = za::abs(glm::dot(turnQuat(a), turnQuat(b)));
                            off = 2.f * za::acos(za::min(1.f, d)) * (180.f / 3.14159265f);
                        }
                        else
                        {
                            off = glm::length(a - b);
                        }
                        worst[f] = za::max(worst[f], off);
                        tally.check(off <= (f == 1 || f == 5 || f == 6 ? turnMost : placeMost), "dazzlecompare",
                            va("kind %d class %d set %d melee %d field %d: old %g %g %g, keys %g %g %g (%g off)", k, hint, set, m, f,
                                static_cast<double>(a.x), static_cast<double>(a.y), static_cast<double>(a.z), static_cast<double>(b.x),
                                static_cast<double>(b.y), static_cast<double>(b.z), static_cast<double>(off)));
                    }
                }
            }
        }
    }
    Con_Printf("dazzlecompare worst: hand %.6f, hand turn %.6f deg, elbow %.6f, twist %.6f, gun %.6f, gun turn %.6f deg, "
               "hand turn vector %.6f, stretch %.6f\n",
        static_cast<double>(worst[0]), static_cast<double>(worst[1]), static_cast<double>(worst[2]), static_cast<double>(worst[3]),
        static_cast<double>(worst[4]), static_cast<double>(worst[5]), static_cast<double>(worst[6]), static_cast<double>(worst[7]));
    tally.verdict("dazzlecompare");
}

} // namespace

int shieldClass(int set, bool melee, int poseClass)
{
    const int own = setClass(set, melee);
    const int c = poseClass >= 0 && agpose::isClass(poseClass) ? agpose::dazzleClass(poseClass) : own;
    const bool held = own == agpose::Gun ? (c == agpose::Gun || c == agpose::Pistol || c == agpose::Launcher || c == agpose::Fists)
                                         : c == own;
    return held ? c : own;
}

int gunClass(int set, bool melee, int poseClass)
{
    return poseClass >= 0 ? (agpose::isClass(poseClass) ? agpose::dazzleClass(poseClass) : agpose::Gun) : setClass(set, melee);
}

glm::vec3 pyrOf(const glm::vec3& rotVec)
{
    const float deg = glm::length(rotVec);
    if(deg < 1e-6f)
    {
        return glm::vec3{0.f};
    }
    const glm::quat q = glm::angleAxis(deg * (3.14159265f / 180.f), rotVec / deg);
    glm::vec3 out{0.f};
    held::anglesFromAxes(glm::mat3_cast(q), &out[0], true);
    return out;
}

Shield shieldOf(int kind, int set, bool melee, int poseClass)
{
    Shield s;
    const int k = za::clamp(kind, 0, kindCount - 1);
    const agpose::Key a = agpose::value(agpose::code(k, shieldClass(set, melee, poseClass), agpose::Dazzle, 0));
    const agpose::Key g = agpose::value(agpose::code(k, gunClass(set, melee, poseClass), agpose::Dazzle, 0));
    s.hand = a.v[agpose::LPos];
    s.handVec = a.v[agpose::LTurn];
    s.handTurn = pyrOf(s.handVec);
    s.elbow = a.v[agpose::ElbowL];
    s.twist = a.v[agpose::DazzleExtra].x;
    s.stretch = za::clamp(a.v[agpose::DazzleExtra].y, 0.f, agpose::dazzleStretchMost);
    s.gunOff = g.v[agpose::RPos];
    s.gunTurn = pyrOf(g.v[agpose::RTurn]);
    return s;
}

float stretchNow(int kind, int set, bool melee)
{
    if(vr_dazzle_legacy.value != 0.f)
    {
        return za::clamp(used(kind, set, melee).stretch, 0.f, Tweak::stretchMost);
    }
    return shieldOf(kind, set, melee, table.gunHint).stretch;
}

void initConversion() // (dazzlerig: the conversion's commands)
{
    Cmd_AddCommand("vr_dazzle_rows", rows_f);
    Cmd_AddCommand("vr_dazzle_compare", compare_f);
}

void PF_dazzletweak()
{
    const int kind = static_cast<int>(G_FLOAT(OFS_PARM0));
    const int set = G_FLOAT(OFS_PARM1) != 0.f ? 1 : 0;
    const int field = static_cast<int>(G_FLOAT(OFS_PARM2));
    float* out = G_VECTOR(OFS_RETURN);
    glm::vec3 v{0.f};
    if(kind >= 0 && kind < kindCount)
    {
        v = vr_dazzle_legacy.value != 0.f ? legacyField(kind, set, table.meleeHint, table.gunHint, field)
                                          : keyField(kind, set, table.meleeHint, table.gunHint, field); // (dazzlerig)
    }
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
}

} // namespace qvr::dazzledata
