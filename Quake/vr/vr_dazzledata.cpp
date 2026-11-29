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

#include "Zancle/Base/Strcmp.hpp"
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

void init()
{
    Cmd_AddCommand("vr_dazzle_load", load_f);
    Cmd_AddCommand("vr_dazzle_save", save_f);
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
        const Tweak& t = used(kind, set, table.meleeHint);
        // (the gun hand's: its weapon class's, the native pose's hint; else its set's, the melee hint's: dazzle6)
        const int gc = table.gunHint >= 0 ? gunClassOf(table.gunHint)
                       : set == 1             ? (table.meleeHint ? GunTwoMelee : GunTwo)
                                              : (table.meleeHint ? GunMelee : GunRifle);
        const GunTweak& g = gunAt(kind, gc);
        v = field == 0 ? t.hand : field == 1 ? t.handTurn : field == 2 ? t.elbow : field == 3 ? glm::vec3{t.twist, 0.f, 0.f}
            : field == 4 ? g.off : field == 5 ? g.turn : field == 6 ? turnVector(t.handTurn) : field == 7 ? glm::vec3{t.stretch, 0.f, 0.f} : glm::vec3{0.f};
    }
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
}

} // namespace qvr::dazzledata
