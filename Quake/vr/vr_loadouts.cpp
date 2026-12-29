// vr_loadouts.cpp -- see vr_loadouts.hpp: the rules' file, their words and the pick. The odds: vr_loadouts_server.cpp.

#include "vr_loadouts.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "strl_fn.h"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/String/StringView.hpp"

#include "vr_agpose.hpp"
#include "vr_weapon_ids.h"
#include "vr_files.hpp"
#include "vr_process.hpp"

#include <stdlib.h>

namespace qvr::loadouts
{
namespace
{

struct WeaponRow
{
    const char* key;
    int         code; // (VR_AG_Decode's)
    const char* title;
    bool        melee;
};
#define QVR_AGHOLD(key, code, label, grunt, enforcer)     {#key, code, label, true},
#define QVR_AGGUN(key, code, label, grunt, enforcer, cat) {#key, code, label, false},
constexpr WeaponRow weaponRows[] = {
#include "vr_agholds.inc"
    // (the codes with no Weapon Holds row of their own)
    {"drill", 107, "Drill", true},
    {"dagger", 105, "Dagger", true},
    {"spear", 106, "Spear", true},
    {"deathknightsword", 104, "Death Knight's Sword", true},
    {"deathguardsword", 114, "Death Guard's Sword (AD)", true},
    {"rotaryshotgun", 108, "Rotary Shotgun (Dwell)", false},
    {"crystallance", 109, "Crystal Lance (Dwell)", false},
};
#undef QVR_AGGUN
#undef QVR_AGHOLD
constexpr int numWeapons = static_cast<int>(sizeof(weaponRows) / sizeof(weaponRows[0]));
static_assert(numWeapons <= mostWeapons);

constexpr const char* kindKeys[kindCount] = {"grunt", "enforcer", "knight", "deathknight", "deathguard", "crossbowknight", "ogre"};
static_assert(kindCount == agpose::numKinds, "a rules' list for each armed kind");
constexpr const char* handKeys[static_cast<int>(Hand::Count)] = {"main", "sidearm", "melee", "both"};
constexpr const char* skillKeys[skillCount]                   = {"easy", "normal", "hard", "nightmare"};
constexpr const char* skillTitles[skillCount]                 = {"Easy", "Normal", "Hard", "Nightmare"};
constexpr int         lastMap                                 = 99;

constexpr const char* filePath     = "data/loadouts.txt";
constexpr const char* defaultsPath = "data/loadouts_default.txt";

struct State
{
    Rules    rules;
    Rules    file; // as last read or written
    OddsDesk desk;
};
mem::Process<State>    state;
const za::Vector<Rule> noRules;

[[nodiscard]] bool gunner(int kind)
{
    return kind == 0 ||
           kind == 1; // (the grunt, the enforcer: a gun of their own; the others' own weapon is in the right hand)
}

// ---- The file -----------------------------------------------------------------------------------------------------

struct Reader
{
    const char*             text;
    const char*             at;
    const char*             name;
    za::Vector<za::String>* said;
    int                     problems{0};

    // The next word, in com_token; false at the end.
    [[nodiscard]] bool next()
    {
        at = at ? COM_Parse(at) : nullptr;
        return at != nullptr;
    }
    [[nodiscard]] bool is(const char* word) const
    {
        return !ZA_STRCMP(com_token, word);
    }
    [[nodiscard]] int line() const
    {
        int n = 1;
        for (const char* p = text; *p && (!at || p < at); p++)
        {
            n += *p == '\n' ? 1 : 0;
        }
        return n;
    }
    void problem(const char* what)
    {
        problems++;
        Con_Printf("\x02%s:%d: %s\n", name, line(), what);
        if (said)
        {
            said->pushBack(za::String{va("%s:%d: %s", name, line(), what)});
        }
    }
};

[[nodiscard]] bool number(const char* word, float lo, float hi, float& out)
{
    char*       end = nullptr;
    const float v   = strtof(word, &end);
    if (end == word || *end || !(v >= lo && v <= hi))
    {
        return false;
    }
    out = v;
    return true;
}

[[nodiscard]] int wordIn(const char* word, const char* const* words, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (!ZA_STRCMP(word, words[i]))
        {
            return i;
        }
    }
    return -1;
}

// `key`'s value (com_token) into the rule; what is wrong with it, or nullptr.
[[nodiscard]] const char* readKey(const char* key, Rule& r)
{
    const char* const value  = com_token;
    const auto        weapon = [value](int& out) -> const char*
    {
        const int w = weaponOfKey(value);
        if (w < 0)
        {
            return va("no weapon \"%s\"", value);
        }
        out = w;
        return nullptr;
    };
    const auto skill = [value](int& out) -> const char*
    {
        const int s = wordIn(value, skillKeys, skillCount);
        if (s < 0)
        {
            return va("\"%s\": easy, normal, hard or nightmare", value);
        }
        out = s;
        return nullptr;
    };
    const auto map = [value](int& out) -> const char*
    {
        float v = 0.f;
        if (!number(value, 0.f, static_cast<float>(lastMap), v))
        {
            return va("\"%s\": a map's number in its episode, 0 to %d", value, lastMap);
        }
        out = static_cast<int>(v);
        return nullptr;
    };
    if (!ZA_STRCMP(key, "hand"))
    {
        const int h = wordIn(value, handKeys, static_cast<int>(Hand::Count));
        r.hand      = h < 0 ? r.hand : static_cast<Hand>(h);
        return h < 0 ? va("hand \"%s\": main, sidearm, melee or both", value) : nullptr;
    }
    if (!ZA_STRCMP(key, "chance"))
    {
        return number(value, 0.f, 100.f, r.chance) ? nullptr : va("chance \"%s\": 0 to 100 percent", value);
    }
    if (!ZA_STRCMP(key, "harder"))
    {
        return number(value, -100.f, 100.f, r.harder) ? nullptr : va("harder \"%s\": -100 to 100 percent", value);
    }
    if (!ZA_STRCMP(key, "weapon"))
    {
        return weapon(r.weapon);
    }
    if (!ZA_STRCMP(key, "eligible"))
    {
        return weapon(r.eligible);
    }
    if (!ZA_STRCMP(key, "owns"))
    {
        return weapon(r.owns);
    }
    if (!ZA_STRCMP(key, "instead"))
    {
        if (!ZA_STRCMP(value, "none"))
        {
            r.instead = emptyHanded;
            return nullptr;
        }
        return weapon(r.instead);
    }
    if (!ZA_STRCMP(key, "map_from"))
    {
        return map(r.mapFrom);
    }
    if (!ZA_STRCMP(key, "map_to"))
    {
        return map(r.mapTo);
    }
    if (!ZA_STRCMP(key, "skill_from"))
    {
        return skill(r.skillFrom);
    }
    if (!ZA_STRCMP(key, "skill_to"))
    {
        return skill(r.skillTo);
    }
    return va("no key \"%s\"", key);
}

// What is wrong with a whole rule, or nullptr.
[[nodiscard]] const char* wrong(const Rule& r)
{
    return r.hand == Hand::Melee && !weaponMelee(r.weapon) ? "hand \"melee\" needs a melee weapon"
           : r.mapTo > 0 && r.mapFrom > r.mapTo            ? "map_from is past map_to"
           : r.skillFrom > r.skillTo                       ? "skill_from is past skill_to"
                                                           : nullptr;
}

// ---- The words ----------------------------------------------------------------------------------------------------

[[nodiscard]] za::String withArticle(const char* title)
{
    const char c     = title[0];
    const bool vowel = c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
    return za::String{va("%s %s", vowel ? "an" : "a", title)};
}

[[nodiscard]] const char* percent(float v)
{
    return v == static_cast<float>(static_cast<int>(v))
               ? va("%d%%", static_cast<int>(v))
               : va("%.1f%%", static_cast<double>(v));
}

// ---- The pick -----------------------------------------------------------------------------------------------------

[[nodiscard]] za::U64 mixed(za::U64 z)
{
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}

// Rule `index`'s draw, in percent. (Its own stream: the settings' picks draw theirs as if there were no rules.)
[[nodiscard]] float drawOf(za::U64 seed, int index)
{
    const za::U64 z = mixed(seed + static_cast<za::U64>(index + 1) * 0x9E3779B97F4A7C15ull);
    return static_cast<float>(static_cast<double>(z >> 40) * (100.0 / 16777216.0));
}

[[nodiscard]] bool applies(int kind, const Rule& r, const Situation& at, int would)
{
    if (at.skill < r.skillFrom || at.skill > r.skillTo || (r.mapFrom > 0 && at.map < r.mapFrom) ||
        (r.mapTo > 0 && (at.map < 1 || at.map > r.mapTo)))
    {
        return false;
    }
    if (r.instead != anyWeapon)
    {
        const int expected = r.instead == emptyHanded ? 0 : weaponCode(r.instead);
        // Pre-AD-launcher rules used "grenade" to match the ogre's default left hand.
        // Leave explicit weapon picks, other kinds and inventory predicates exact.
        const bool legacyOgre = kind == agpose::ogre && r.hand == Hand::Sidearm && would == WID_ADGRENADE &&
                                expected == WID_GRENADE_LAUNCHER;
        if (would != expected && !legacyOgre)
            return false;
    }
    return (r.eligible == anyWeapon || at.eligible(weaponCode(r.eligible))) &&
           (r.owns == anyWeapon || at.owns(weaponCode(r.owns)));
}

// ---- The commands -------------------------------------------------------------------------------------------------

void reload_f()
{
    const bool read  = load();
    int        count = 0;
    for (const za::Vector<Rule>& k : state.rules.kinds)
    {
        count += static_cast<int>(k.size());
    }
    Con_Printf("loadouts: %s: %d rules\n", read ? filePath : "no rules file", count);
}

void list_f()
{
    for (int kind = 0; kind < kindCount; kind++)
    {
        for (const Rule& r : of(kind))
        {
            Con_Printf("loadouts: %s\n", sentence(kind, r).cStr());
        }
    }
}

} // namespace

bool same(const Rules& a, const Rules& b)
{
    for (int kind = 0; kind < kindCount; kind++)
    {
        const za::Vector<Rule>&x = a.kinds[kind], &y = b.kinds[kind];
        if (x.size() != y.size())
        {
            return false;
        }
        for (za::SizeT i = 0; i < x.size(); i++)
        {
            if (!(x[i] == y[i]))
            {
                return false;
            }
        }
    }
    return true;
}

int weaponCount()
{
    return numWeapons;
}

const char* weaponKey(int weapon)
{
    return weaponRows[weapon].key;
}

const char* weaponTitle(int weapon)
{
    return weaponRows[weapon].title;
}

int weaponCode(int weapon)
{
    return weaponRows[weapon].code;
}

bool weaponMelee(int weapon)
{
    return weaponRows[weapon].melee;
}

int weaponOfCode(int code)
{
    for (int i = 0; i < numWeapons; i++)
    {
        if (weaponRows[i].code == code)
        {
            return i;
        }
    }
    return -1;
}

int weaponOfKey(const char* key)
{
    for (int i = 0; i < numWeapons; i++)
    {
        if (!ZA_STRCMP(weaponRows[i].key, key))
        {
            return i;
        }
    }
    return -1;
}

const char* handKey(Hand hand)
{
    return handKeys[static_cast<int>(hand)];
}

const char* skillTitle(int skill)
{
    return skillTitles[za::clamp(skill, 0, skillCount - 1)];
}

bool leftHand(int kind, Hand hand)
{
    return hand == Hand::Sidearm || (hand == Hand::Melee && gunner(kind));
}

float chanceOn(const Rule& rule, int skill)
{
    return za::clamp(rule.chance + rule.harder * static_cast<float>(skill) / static_cast<float>(skillCount - 1), 0.f, 100.f);
}

za::String sentence(int kind, const Rule& rule)
{
    za::String  out;
    const auto  when  = [&out](const char* what) { out += va("%s%s", out.empty() ? "When " : " and ", what); };
    const char* hand  = leftHand(kind, rule.hand) ? "left hand" : "right hand";
    const char* title = weaponTitle(rule.weapon);
    if (rule.eligible != anyWeapon)
    {
        when(va("a player is eligible for the %s", weaponTitle(rule.eligible)));
    }
    if (rule.owns != anyWeapon)
    {
        when(va("a player has the %s", weaponTitle(rule.owns)));
    }
    if (rule.instead == emptyHanded)
    {
        when(va("its %s would be empty", hand));
    }
    else if (rule.instead != anyWeapon)
    {
        when(va("its %s would hold %s", hand, withArticle(weaponTitle(rule.instead)).cStr()));
    }
    if (rule.mapFrom > 0 || rule.mapTo > 0)
    {
        when(rule.mapTo <= 0              ? va("the map is number %d of its episode or later", rule.mapFrom)
             : rule.mapFrom <= 0          ? va("the map is number %d of its episode or earlier", rule.mapTo)
             : rule.mapFrom == rule.mapTo ? va("the map is number %d of its episode", rule.mapTo)
                                          : va("the map is number %d to %d of its episode", rule.mapFrom, rule.mapTo));
    }
    if (rule.skillFrom > 0 || rule.skillTo < skillCount - 1)
    {
        when(rule.skillFrom == rule.skillTo   ? va("the skill is %s", skillTitle(rule.skillTo))
             : rule.skillTo == skillCount - 1 ? va("the skill is %s or harder", skillTitle(rule.skillFrom))
             : rule.skillFrom == 0 ? va("the skill is %s or easier", skillTitle(rule.skillTo))
                                   : va("the skill is %s to %s", skillTitle(rule.skillFrom), skillTitle(rule.skillTo)));
    }
    za::String holds;
    switch (rule.hand)
    {
        case Hand::Both:
            holds = va("hold %s in each hand", withArticle(title).cStr());
            break;
        case Hand::Melee:
            holds = va("wield %s as their melee weapon", withArticle(title).cStr());
            break;
        case Hand::Sidearm:
            holds = va("hold %s as their sidearm", withArticle(title).cStr());
            break;
        default:
            holds = va("hold %s as their main weapon", withArticle(title).cStr());
            break;
    }
    za::String who{agpose::kindsName(kind)};
    if (out.empty())
    {
        if (who[0] >= 'a' && who[0] <= 'z')
        {
            who[0] = static_cast<char>(who[0] - 'a' + 'A');
        }
    }
    else
    {
        out += ", ";
    }
    out += va("%s %s ", who.cStr(), holds.cStr());
    out += percent(rule.chance);
    out += " of the time";
    if (rule.harder != 0.f)
    {
        out += rule.harder > 0.f ? ", up to +" : ", down to ";
        out += percent(rule.harder);
        out += " with difficulty";
    }
    out += '.';
    return out;
}

const Rules& current()
{
    return state.rules;
}

const za::Vector<Rule>& of(int kind)
{
    return kind >= 0 && kind < kindCount ? state.rules.kinds[kind] : noRules;
}

void set(const Rules& rules)
{
    state.rules = rules;
    state.desk.revision++;
}

int parse(const char* text, const char* name, Rules& out, za::Vector<za::String>* said)
{
    out = Rules{};
    Reader in{text, text, name, said};
    bool   have = in.next(); // (a word read and not used yet)
    while (have)
    {
        if (!in.is("rule"))
        {
            in.problem(va("\"%s\": expected rule <kind> { ... }", com_token));
            while ((have = in.next()) && !in.is("rule"))
            {
            }
            continue;
        }
        if (!in.next())
        {
            in.problem("a rule with no kind");
            break;
        }
        const int kind = wordIn(com_token, kindKeys, kindCount);
        const int bad  = in.problems;
        if (kind < 0)
        {
            in.problem(va("no kind \"%s\" (grunt, enforcer, knight, deathknight, deathguard, crossbowknight, ogre)",
                          com_token));
        }
        if (!(have = in.next()) || !in.is("{"))
        {
            in.problem("expected { after the rule's kind");
            while (have && !in.is("rule"))
            {
                have = in.next();
            }
            continue;
        }
        Rule rule;
        bool hasHand = false, hasWeapon = false, hasChance = false, closed = false;
        while ((have = in.next()))
        {
            if (in.is("}"))
            {
                closed = true;
                break;
            }
            if (in.is("rule"))
            {
                break; // (the next one's: this one never closed)
            }
            char key[24];
            q_strlcpy(key, com_token, sizeof(key));
            if (!(have = in.next()) || in.is("}"))
            {
                in.problem(va("\"%s\" has no value", key));
                closed = have;
                break;
            }
            if (const char* const what = readKey(key, rule))
            {
                in.problem(what);
            }
            hasHand |= !ZA_STRCMP(key, "hand");
            hasWeapon |= !ZA_STRCMP(key, "weapon");
            hasChance |= !ZA_STRCMP(key, "chance");
        }
        if (!closed)
        {
            in.problem("a rule with no }");
        }
        else if (in.problems == bad)
        {
            if (!hasHand || !hasWeapon || !hasChance)
            {
                in.problem("a rule needs a hand, a weapon and a chance");
            }
            else if (const char* const what = wrong(rule))
            {
                in.problem(what);
            }
            else if (out.kinds[kind].size() >= static_cast<za::SizeT>(mostRules))
            {
                in.problem(va("more than %d rules for %s", mostRules, agpose::kindsName(kind)));
            }
        }
        if (in.problems == bad)
        {
            out.kinds[kind].pushBack(rule);
        }
        have = closed ? in.next() : have;
    }
    if (in.problems > 0)
    {
        Con_Printf("\x02%s: %d problem%s: those rules are left out\n", name, in.problems, in.problems == 1 ? "" : "s");
    }
    return in.problems;
}

za::String text(const Rules& rules)
{
    za::String out =
        "// quakevr/data/loadouts.txt -- what the armed humanoids a map spawns may hold (docs/vr-port/ARMED_MONSTERS.md,\n"
        "// \"Loadout rules\"). Edited in game by the Loadout Rules window (vr_loadoutstudio), which writes this file whole;\n"
        "// by hand: vr_loadouts_reload reads it again. A map's enemies already standing keep theirs.\n"
        "//\n"
        "// rule <kind> { hand \"..\" weapon \"..\" chance \"..\" ... }\n"
        "//   kind     grunt enforcer knight deathknight deathguard crossbowknight ogre\n"
        "//   hand     main (the right hand's), sidearm (the left hand's), melee (its melee weapon: the ogre's and the\n"
        "//            knights' right hand, a grunt's or an enforcer's left), both (one in each)\n"
        "//   chance   percent on Easy; harder: percent more on Nightmare (a third of it on Normal, two on Hard)\n"
        "// and only when, all of those given:\n"
        "//   eligible <weapon>   a player is eligible for it, as for the replacements' own picks\n"
        "//   owns <weapon>       a player has it\n"
        "//   instead <weapon>    that hand would hold it otherwise (\"none\": nothing)\n"
        "//                    An ogre sidearm rule using instead \"grenade\" also matches its default adgrenade.\n"
        "//   map_from, map_to    the map's number in its episode (e1m4: 4)\n"
        "//   skill_from, skill_to    easy normal hard nightmare\n"
        "// A kind's rules are tried from the top, the right hand's and then the left's: the first that hits fills the hand.\n"
        "// None: the weapon the settings give it (Armed Humanoid Replacements), and for the ogre its own. A weapon the map\n"
        "// itself gives is never changed. Weapons:\n//  ";
    int column = 4;
    for (int i = 0; i < numWeapons; i++)
    {
        const int length = static_cast<int>(za::StringView{weaponKey(i)}.size()) + 1;
        if (column + length > 118)
        {
            out += "\n//  ";
            column = 4;
        }
        out += ' ';
        out += weaponKey(i);
        column += length;
    }
    out += '\n';
    for (int kind = 0; kind < kindCount; kind++)
    {
        out += rules.kinds[kind].empty() ? "" : "\n";
        for (const Rule& r : rules.kinds[kind])
        {
            out += va("rule %s { hand \"%s\" weapon \"%s\"", kindKeys[kind], handKey(r.hand), weaponKey(r.weapon));
            out += va(" chance \"%g\"", static_cast<double>(r.chance));
            out += r.harder != 0.f ? va(" harder \"%g\"", static_cast<double>(r.harder)) : "";
            out += r.eligible != anyWeapon ? va(" eligible \"%s\"", weaponKey(r.eligible)) : "";
            out += r.owns != anyWeapon ? va(" owns \"%s\"", weaponKey(r.owns)) : "";
            out += r.instead != anyWeapon
                       ? va(" instead \"%s\"", r.instead == emptyHanded ? "none" : weaponKey(r.instead))
                       : "";
            out += r.mapFrom > 0 ? va(" map_from \"%d\"", r.mapFrom) : "";
            out += r.mapTo > 0 ? va(" map_to \"%d\"", r.mapTo) : "";
            out += r.skillFrom > 0 ? va(" skill_from \"%s\"", skillKeys[r.skillFrom]) : "";
            out += r.skillTo < skillCount - 1 ? va(" skill_to \"%s\"", skillKeys[r.skillTo]) : "";
            out += " }\n";
        }
    }
    return out;
}

bool readFile(bool defaults, Rules& out)
{
    const char* const path = defaults ? defaultsPath : filePath;
    byte* const       file = COM_LoadMallocFile(path, nullptr);
    if (!file)
    {
        return false;
    }
    (void)parse(reinterpret_cast<const char*>(file), path, out);
    free(file);
    return true;
}

bool load()
{
    Rules      read;
    const bool found = readFile(false, read) || readFile(true, read);
    state.rules      = read;
    state.desk.revision++;
    state.file = read;
    if (!found)
    {
        Con_Printf("\x02loadouts: no %s\n", filePath);
    }
    return found;
}

bool save()
{
    char path[MAX_OSPATH];
    if (!files::writeText(files::quakevrWritePath(filePath, path, sizeof(path)), text(state.rules).cStr()))
    {
        return false;
    }
    state.file = state.rules;
    return true;
}

OddsDesk& oddsDesk()
{
    return state.desk;
}

void askOdds(const OddsRequest& request)
{
    state.desk.request = request;
    state.desk.asked   = true;
}

bool readOdds(const OddsRequest& request, Odds (&out)[skillCount])
{
    const OddsDesk& desk = state.desk;
    if (!(desk.answered == request) || desk.answeredRevision != desk.revision)
    {
        return false;
    }
    for (int s = 0; s < skillCount; s++)
    {
        out[s] = desk.odds[s];
    }
    return true;
}

bool matchesFile()
{
    return same(state.rules, state.file);
}

void registerCommands()
{
    (void)load();
    Cmd_AddCommand("vr_loadouts_reload", reload_f);
    Cmd_AddCommand("vr_loadouts_list", list_f);
    Cmd_AddCommand("vr_loadouts_save",
                   [] { Con_Printf(save() ? "loadouts: %s written\n" : "\x02loadouts: cannot write %s\n", filePath); });
}

void apply(int kind, const Situation& at, za::U64 seed, Loadout& loadout)
{
    const za::Vector<Rule>& rules = of(kind);
    const int               count = static_cast<int>(rules.size());
    const int               right = loadout.code, left = loadout.code2;
    const auto              hits = [&](int i, int would)
    {
        const Rule& r = rules[static_cast<za::SizeT>(i)];
        return drawOf(seed, i) < chanceOn(r, at.skill) && applies(kind, r, at, would) &&
               at.holds(kind, weaponCode(r.weapon));
    };
    for (int i = 0; i < count && loadout.rule < 0; i++)
    {
        const Rule& r    = rules[static_cast<za::SizeT>(i)];
        const int   code = weaponCode(r.weapon);
        if (leftHand(kind, r.hand) || !hits(i, right) || (r.hand == Hand::Both && !at.pairs(kind, code, code)))
        {
            continue;
        }
        loadout.rule = i;
        loadout.code = code;
        if (r.hand == Hand::Both)
        {
            loadout.code2 = code;
            loadout.rule2 = i;
            return;
        }
        // (the left hand keeps what goes with it)
        loadout.code2 = left > 0 && at.pairs(kind, code, left) ? left : 0;
    }
    const int would = loadout.code2;
    for (int i = 0; i < count && loadout.rule2 < 0; i++)
    {
        const Rule& r    = rules[static_cast<za::SizeT>(i)];
        const int   code = weaponCode(r.weapon);
        if (leftHand(kind, r.hand) && hits(i, would) && at.pairs(kind, loadout.code, code))
        {
            loadout.rule2 = i;
            loadout.code2 = code;
        }
    }
}

} // namespace qvr::loadouts
