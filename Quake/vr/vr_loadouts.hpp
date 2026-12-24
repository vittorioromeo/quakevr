// vr_loadouts.hpp -- the armed humanoids' loadout rules (docs/vr-port/ARMED_MONSTERS.md, "Loadout rules"): per kind, an
// ordered list read from quakevr/data/loadouts.txt and edited in the Loadout Rules window (vr_loadoutstudio.cpp), tried
// on every armed humanoid a map spawns (Quake/game/vr_armedrepl.cpp VR_AGR_Pick). A kind with no rule holds exactly
// what the replacements' settings give it.
#pragma once

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::loadouts
{

inline constexpr int kindCount = 7; // the armed rows (VR_AM_Row): grunt, enforcer, knight, death knight, AD's two, ogre
inline constexpr int mostRules = 24;   // a kind's
inline constexpr int mostWeapons = 64; // the table's room (weaponCount)
inline constexpr int skillCount  = 4;
inline constexpr int anyWeapon   = -1; // a condition not asked
inline constexpr int emptyHanded = -2; // Rule::instead's "none"

// The hand a rule fills. Melee: the kind's melee weapon's (the ogre's and the knights' right hand, a gunner's left).
enum class Hand : int
{
    Main,
    Sidearm,
    Melee,
    Both,
    Count
};

struct Rule
{
    Hand  hand{Hand::Sidearm};
    int   weapon{0};            // (a row of the weapons' table)
    float chance{10.f};         // percent, on Easy
    float harder{0.f};          // percent more on Nightmare: a third of it on Normal, two on Hard
    int   eligible{anyWeapon};  // only when a player is eligible for this weapon
    int   owns{anyWeapon};      // ... has it
    int   instead{anyWeapon};   // ... when that hand would hold this otherwise (emptyHanded: nothing)
    int   mapFrom{0}, mapTo{0}; // the map's number in its episode (0: no limit)
    int   skillFrom{0}, skillTo{skillCount - 1};

    [[nodiscard]] bool operator==(const Rule&) const = default;
};

struct Rules
{
    za::Vector<Rule> kinds[kindCount];
};
[[nodiscard]] bool same(const Rules& a, const Rules& b);

// The weapons a rule can name: a key for the file, the armed code (VR_AG_Decode's), a title.
[[nodiscard]] int         weaponCount();
[[nodiscard]] const char* weaponKey(int weapon);
[[nodiscard]] const char* weaponTitle(int weapon);
[[nodiscard]] int         weaponCode(int weapon);
[[nodiscard]] bool        weaponMelee(int weapon);
[[nodiscard]] int         weaponOfCode(int code); // -1: none
[[nodiscard]] int         weaponOfKey(const char* key);
[[nodiscard]] const char* handKey(Hand hand);
[[nodiscard]] const char* skillTitle(int skill);
// Whether `hand` is `kind`'s left (Both: false).
[[nodiscard]] bool leftHand(int kind, Hand hand);
// The rule's chance on `skill`, in percent.
[[nodiscard]] float chanceOn(const Rule& rule, int skill);
// The rule in plain words.
[[nodiscard]] za::String sentence(int kind, const Rule& rule);

// The rules in play. set: until the file is read again (the window's edits; a test's).
[[nodiscard]] const Rules&            current();
[[nodiscard]] const za::Vector<Rule>& of(int kind); // (none for a kind out of range)
void                                  set(const Rules& rules);

// The file's text read into `out`: how many problems, each printed with `name` and its line and put in `said` when
// given. A rule with a problem is left out.
int                      parse(const char* text, const char* name, Rules& out, za::Vector<za::String>* said = nullptr);
[[nodiscard]] za::String text(const Rules& rules);
// quakevr/data/loadouts.txt (loadouts_default.txt when it is missing). False: neither could be read.
bool               load();
bool               save(); // the rules in play, written
[[nodiscard]] bool readFile(bool defaults, Rules& out);
[[nodiscard]] bool matchesFile();            // the rules in play are the file's
void               registerCommands();       // reads the file; vr_loadouts_reload, vr_loadouts_list, vr_loadouts_save
void               registerServerCommands(); // vr_loadouts_map (vr_loadouts_server.cpp)

// ---- The pick -----------------------------------------------------------------------------------------------------

struct Loadout
{
    int code{0}, code2{0};   // the right hand's armed code and the left's (0: empty)
    int rule{-1}, rule2{-1}; // the rule that gave each (-1: none)
};

// What a rule asks of the game (Quake/game/vr_armedrepl.cpp).
struct Situation
{
    int skill{0}, map{0};
    bool (*eligible)(int code);
    bool (*owns)(int code);
    bool (*holds)(int kind, int code);            // the kind can hold it, in this game's data
    bool (*pairs)(int kind, int code, int code2); // ... both at once
};

// `kind`'s rules tried on the loadout it would have: the right hand's in their order, then the left's; the first that
// hits fills its hand. A draw of its own for each rule from `seed`, whether it applies or not.
void apply(int kind, const Situation& at, za::U64 seed, Loadout& loadout);

// ---- The odds (the window's) --------------------------------------------------------------------------------------

struct Odds
{
    int rolls{0};
    int usual{0};                                          // ... that no rule hit
    int right[mostWeapons + 1]{}, left[mostWeapons + 1]{}; // by the weapons' table (its count: an empty hand)
    int rule[mostRules]{};                                 // how often each rule filled a hand
};
enum class Arms : int // what the odds take the players to have
{
    Theirs,
    All,
    None
};
// What the window asks for, and the server answers a little at a time in its own frames (oddsFrame).
struct OddsRequest
{
    int                kind{0}, map{1};
    Arms               arms{Arms::All};
    int                opening{0}; // the window's opening it belongs to (another map's odds are never shown)
    [[nodiscard]] bool operator==(const OddsRequest&) const = default;
};
// The request and the answer so far, in the shared module: the window writes the first, the server the second.
struct OddsDesk
{
    bool        asked{false}; // renewed by the window each frame, taken by the server's: closed, nothing is rolled
    OddsRequest request;
    int         revision{0}; // the rules in play: one more with each change
    OddsRequest answered;
    int         answeredRevision{-1};
    Odds        odds[skillCount];
};
[[nodiscard]] OddsDesk& oddsDesk();
constexpr int           oddsRolls = 6000; // a skill, in all (within about 1% of the truth)

void askOdds(const OddsRequest& request);
// The answer so far copied out; false (`out` left as it was): none yet for this request and the rules in play.
[[nodiscard]] bool readOdds(const OddsRequest& request, Odds (&out)[skillCount]);
void               oddsFrame(); // the server's frame (vr_loadouts_server.cpp)

} // namespace qvr::loadouts

namespace qc
{
void VR_AGR_Census(); // vr_loadouts_map: the map's armed humanoids and their weapons, with a hash of all
// (the game's side of oddsFrame, in the server's VM: game/vr_armedrepl.cpp)
void VR_AGR_Odds(int kind, int skill, int map, qvr::loadouts::Arms arms, int count, qvr::loadouts::Odds& out);
} // namespace qc
