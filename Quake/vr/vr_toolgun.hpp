// vr_toolgun.hpp -- the toolgun (QC WID_TOOLGUN, vr_toolgun.qc; docs/vr-port/TOOLGUN.md): a debug and sandbox tool held
// as a pistol, as Garry's Mod's. Its hand's buttons are its own: the trigger uses the chosen tool on what it points at
// (spawn, remove, physgun, scale, joint), the stick's press switches to the next tool (X/A held: the one before), B/Y
// opens its panel (vr_toolgun_panel.cpp: a small panel of its own over the gun, pointed at with the other hand's thin
// laser), X/A held turns both sticks into the tool's offsets and turn (no walking or turning meanwhile). Every seat has
// its own (splitscreen, the desk seat, a remote client: toolsync): its aim, choices and previews are the seat's, and
// every change it makes to the game goes through one path, the tool actions (vr_toolact.hpp), served by the server for
// the player holding it.

#pragma once

#include "vr_client.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "q_defs.h"
#include "progs.h"
#include "render.h"
#include "vr_hands.hpp"
#include "vr_posing.hpp"
#include "vr_weapon_ids.h"

#include "Zancle/Container/Vector.hpp"

namespace qvr::toolact
{
enum class Op : int;
}

namespace qvr::toolgun
{

constexpr int weaponId = WID_TOOLGUN;

// The tools (vr_toolgun_tool).
enum class Tool : int
{
    Spawn,
    Remove,
    Physgun,
    Scale,
    Joint,
    Brush, // boxes of the map's kind (vr_toolgun_brush.cpp)
    Count
};

// Each tool's colour: its beam's and aim marker's, its icon's and highlights' on the panel (one table since round 23:
// the beam's values; the panel had a lighter Remove and Physgun and a warm white for no tool).
[[nodiscard]] inline glm::vec4 toolColor(Tool tool)
{
    switch (tool)
    {
        case Tool::Spawn:
            return {0.3f, 0.9f, 1.f, 1.f};
        case Tool::Remove:
            return {1.f, 0.15f, 0.1f, 1.f};
        case Tool::Physgun:
            return {0.35f, 0.55f, 1.f, 1.f};
        case Tool::Scale:
            return {1.f, 0.85f, 0.2f, 1.f};
        case Tool::Joint:
            return {0.4f, 1.f, 0.4f, 1.f};
        case Tool::Brush:
            return {1.f, 0.6f, 0.2f, 1.f};
        default:
            return {1.f, 1.f, 1.f, 1.f};
    }
}

void registerCommands();
// (toolpreview) vr_toolgun_ropeghost_test (vr_toolgun_ropeghost_test.cpp): a rope's ghost against the rope made.
void registerRopeGhostTest();

// A new world (its mem::Reset, ResetEvent::ServerWorld): what the tools hold by entity number forgotten.
void reset();
// An entity removed (vr_builtins.cpp onEdictFree): the tools let go of it.
void forget(int num);
// sysaudit2: client slot `slot` left the server (VR_ClientReset): what his physgun held let go of (else a prop he held
// stayed pinned in the air, and a ragdoll on his spring).
void clientDropped(int slot);

// The hand holding the toolgun (HAND_MAIN first), -1 none (or dead, or no local server).
[[nodiscard]] int heldHand();

// The controllers (vr_input.cpp): a press or release of hand `hand`'s button `b`; true: taken, no key sent. The sticks
// each frame while sticksTaken (the physgun holding something, or X/A held on the toolgun's hand): no walking, no
// turning.
bool               button(int hand, posing::Button b, bool down);
[[nodiscard]] bool sticksTaken();
void               sticks(const glm::vec2& off, const glm::vec2& main);
// Flatscreen play's stand-in for the gun stick while X/A is held (vr_flatplay.cpp: the adjust key, the mouse moving):
// `push` units out (the physgun's distance, the brush's push, the scale tool's 1% a unit) and `turn` degrees (the
// physgun's turn), gathered and used on the next frame as the sticks are. True: the adjust takes the mouse (not the
// spawn tool: its ghost turns with the aim).
bool flatNudge(float push, float turn);
// (systool, sysaudit Toolgun 9) Flatscreen play's slide key held while the physgun holds something: the mouse's counts
// slide the held prop to the side and lift it (units: the headset's other stick). False: nothing held (the view's).
bool flatSlide(float side, float lift);

// Once a host frame, after the hands (vr_main.cpp): the aim, the tools' work, their lines and texts.
void frame(const hands::State& s);

// The client's temp entities (vr_client.cpp, after Quake's): the spawn tool's ghost.
void tempEntities();

// The ghost's networked scale and offsets (render::networkData), when `e` is the ghost drawn as an item will be once
// placed (its probe's: a box shrunk, a pickup scaled); null otherwise.
[[nodiscard]] const client::EntityVr* ghostVr(const entity_t* e);

// The tracked controller of `hand` in the world (as the menus' laser: vr_menuui.cpp pointerRay): its place and its
// aim's axes (forward, right, up), not the drawn hand's (which follows the held weapon's weight).
[[nodiscard]] bool controllerFrame(const hands::State& s, int hand, glm::vec3& origin, glm::vec3& fwd, glm::vec3& right, glm::vec3& up);

// How the renderers glow `e` (vr_fgfx.cpp's VR_EntityGlow): 0 none; 0..1 the force grab's hue (the physgun's, scale's
// and joint's targets); 2..3 red (the remover's target: 2 + strength).
[[nodiscard]] float entityGlow(const entity_t* e);

// The spawn list (the panel's grid): each entry's name (`spawnableLabel`: marked "> " when chosen), its section
// ("Monsters", "Props", ...), its model and skin (the thumbnail's); the entry chosen (-1: nothing, or one picked from
// the world).
[[nodiscard]] int         spawnableCount();
[[nodiscard]] const char* spawnableLabel(int i);
[[nodiscard]] const char* spawnableName(int i);
[[nodiscard]] const char* spawnableSection(int i);
[[nodiscard]] const char* spawnableModel(int i);
[[nodiscard]] int         spawnableSkin(int i);
[[nodiscard]] bool        spawnableAvailable(int i); // AD support
// Why entry `i` is unavailable (the file missing, the rules it needs), "" when it is available: printed when its greyed
// tile is pressed, and by vr_toolgun_spawnlist.
[[nodiscard]] const char* spawnableUnavailableWhy(int i);
[[nodiscard]] bool        spawnableAD(int i); // AD support
// The pack an entry comes from: its group on the panel ("" id's and Quake VR's own, "AD", "SoA", "DoE", "MG3", ...).
[[nodiscard]] const char* spawnablePack(int i);
[[nodiscard]] int         spawnableDebugChoice(int i); // AD support
[[nodiscard]] const char* spawnableClass(int i);       // AD support
// The spawn list's entry `i` made standing at `feet` (units) turned to `yaw` (degrees), as the spawn tool makes it (the
// ragdoll tool's subject: vr_ragtool.cpp); null if it is not available or could not be made. `permanent`: also kept in
// the map's companion file, as the spawn tool keeps it with its Permanent switch on (vr_permanent.cpp; its test's).
// `asMap`: made as a map makes it, not as the tool does: a Grunt, Enforcer or Knight its armed replacement by the
// settings (vr_agrunt_repl, vr_agknight), as before toolsync (a scene's `spawn`, vr_scenario.cpp); a caller's
// progs::ToolSpawn still holds it plain.
edict_t* spawnEntryAt(int i, const glm::vec3& feet, float yaw, bool permanent = false, bool asMap = false);
// Entity `num` (a ladder's rail or rung: the ladder) moved to `to` turned to `yaw` and let go of frozen, as the physgun
// moves one and lets go (its dragEnd: a permanent one's entry follows it); false if there is no such entity. Tests.
bool physgunMove(int num, const glm::vec3& to, float yaw);
// The Armed Humanoid page's armour (vr_toolgun_armed_armor, _pieces) on armed monster `e` just made, as the spawn tool
// puts it on its armed spawns (None strips the skill's roll too): the checklist scenes' armour (vr_scenario.cpp).
void armArmedSpawn(edict_t* e);
// Whether the spawn tool's choice is a beast's (the rottweiler, ogre, scrag, fiend: vr_beastarmour.cpp), which wears
// the Monsters page's armour (vr_toolgun_beast_armor, _pieces) as it spawns.
[[nodiscard]] bool beastChosen();
[[nodiscard]] int  selectedSpawnable();
void               selectSpawnable(int i, bool say = true); // (-1: nothing; say: print what is selected)

// The Armed Humanoid page (the panel's; QC vr_armedmon_ui.qc; docs/vr-port/ARMED_MONSTERS.md): the armed monsters'
// table's rows (the kinds) and the weapons they may hold, asked of QC once a map (refresh: the host frame); the choice
// is vr_toolgun_armed_kind, _weapon (0 random from the pool, -1 unarmed, else a weapon's "weapon" code) and _weapon2
// (its left hand's: 0 none).
namespace armed
{
void                      refresh();
[[nodiscard]] int         generation(); // counts the lists' rebuilds
[[nodiscard]] int         kindCount();
[[nodiscard]] const char* kindName(int k);
[[nodiscard]] const char* kindModel(int k);
[[nodiscard]] const char* kindSpawn(int k); // its spawn function (classname: monster_vr_grunt)
[[nodiscard]] int         weaponCount();    // every kind's weapons (melee first)
[[nodiscard]] int         weaponCode(int i);
[[nodiscard]] const char* codeName(int code);       // "Random from Pool", "Unarmed", a weapon's name
[[nodiscard]] int         fits(int kind, int code); // 0: not held by that kind; else 1, + 2 it pairs, + 4 * its class
[[nodiscard]] const char* weaponModel(int code);    // the model it is drawn with in a hand ("": none; QC asked once)
[[nodiscard]] bool        oneHanded(int kind, int code); // it pairs (a one-handed melee weapon, a gun not too big)
[[nodiscard]] bool pairs(int kind, int code, int code2); // the two held one in each hand (both melee or both guns)
[[nodiscard]] int  infectCount(); // what it may be infected with (QC VR_INFECT_ROWS' rows: 0 none)
[[nodiscard]] const char* infectName(int row);
[[nodiscard]] bool        chosen(); // the spawn tool's choice is the page's
void                      choose(); // the page's choice made the spawn tool's (the cvars made valid for the kind first)
[[nodiscard]] const char* ghostModel(int hand); // the choice's held weapons' models (0 right, 1 left; "": none)
// An armed monster of kind `kind` holding `code` (0: its own or the pool's; -1 unarmed) and `code2` in its left hand (0
// none; dropped if the two don't pair), standing at `feet` facing `yaw`, made as the spawn tool makes the page's choice
// but with no armour (the Death Studio's subject); null if it could not be made.
edict_t* spawnAt(int kind, int code, int code2, const glm::vec3& feet, float yaw);
} // namespace armed

// The tools' and the joints' names (vr_toolgun_tool, vr_toolgun_joint), and the tool chosen (said on the console, a
// tick in the gun's hand).
[[nodiscard]] const char* toolName(int tool);
[[nodiscard]] int         jointCount(); // the joint tool's choices (the last: Unjoin)
[[nodiscard]] const char* jointName(int joint);
void                      setTool(int tool);
// (toolsync) The current seat's tool and joint: seat 1's are vr_toolgun_tool and vr_toolgun_joint (the config's, the
// menus'), another seat's its own (begun as seat 1's), so two seats hold different tools at once.
[[nodiscard]] int currentToolIndex();
[[nodiscard]] int jointChoice();
void              setJoint(int joint);
// (toolsync2) The sync tests' (vr_toolgun_test_aim, _trigger; vr_toolsync_test.cpp, mp_test toolsync): the current seat's
// beam turned to `at` (on) or its hand's again; its trigger pressed or let go as its hand's button; what its physgun holds.
void testAim(bool on, const glm::vec3& at);
// (geomodtraces) How far the aim from `from` along `dir` goes as the spawn tool's ghost takes it (the world's stop, or
// the thing met before it: `target`, 0 none), traced as the gun's own aim is (tests).
[[nodiscard]] float testAimReach(const glm::vec3& from, const glm::vec3& dir, int& target);
void                testAimWobble(float units); // (review H2) the test aim swaying up and down this far each way
void                testAimDropout(int frames); // (review H3) no aim for that many frames: a hand's tracking lost
void                testTrigger(bool down);
[[nodiscard]] int   physgunHeld();
// (systool, tests) Whether the seat's physgun holds it as a rigid prop (a remote seat: as the DragStart's reply says),
// and what the server's physgun hold of client `slot` is (0 none; the server's VM current).
[[nodiscard]] bool physgunHeldProp();
[[nodiscard]] int  serverHeld(int slot);

// (toolsync) The tools and the actions each submits (vr_toolact.hpp: its one sync path): toolOps fills `out` (up to
// `max`) and returns how many; every tool has a row (a static_assert counts them), vr_toolact_check checks each served.
[[nodiscard]] int toolCount();
int               toolOps(int tool, toolact::Op* out, int max);


// The panel's info line: the tool, the selection and the offsets; and the gun's screen's (the tool's name, and its
// choice).
[[nodiscard]] const char* stateLine();
[[nodiscard]] const char* screenText();

// The toolgun's panel (vr_toolgun_panel.cpp; docs/vr-port/TOOLGUN.md): a small panel of its own over the gun, B/Y
// opens and closes it, the other hand's thin laser points at it and its trigger clicks. Its top row the tools (a tap
// switches), under it the chosen tool's own choices: the spawn list as a grid of thumbnails in tabs, the joints as
// tiles, the physgun's and the scale tool's switches; More: the cheats and the panel's size.
namespace panel
{
// Open (B/Y), and shown: the toolgun in a hand, in the game (not under a menu).
[[nodiscard]] bool shown();
void               toggle();
void               close();
// The other hand's trigger (from button()): a press with its laser on the panel, and that press's release, are the
// panel's (true: taken).
bool trigger(int hand, bool down);
// Once a host frame (from frame()): where the laser meets it, what it lights up, a click's or a drag's work.
void frame(const hands::State& s);
// The 2D pass's end (vr_panel.cpp VR_End2D): its image, and the thumbnails waiting.
void render();
// In each eye, after the scene (vr_panel.cpp drawInEye): the panel and the laser.
void drawInEye(const hands::State& s);
// Flatscreen play (no headset): the panel shown as an overlay on the window (drawFlat, from the flat 2D pass's end:
// vr_flat_toolgun_panel_size, _x, _y), the desktop mouse moving a cursor on it (flatMouse, from IN_MouseMotion: true
// taken, the view does not turn) and the left button clicking (flatClick: true taken).
[[nodiscard]] bool flatShown();
bool               flatMouse(int dx, int dy);
bool               flatClick(bool down);
void               drawFlat();
void               registerCommands();
} // namespace panel

} // namespace qvr::toolgun
