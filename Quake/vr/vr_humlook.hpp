#pragma once

// vr_humlook.hpp -- the armed humanoids' recolours by the weapon they spawned with (the author's ask, 2026-11-21: "run-time
// conditional hue/tint recolors on their textures, and also hue/tint recolors on the backpacks"; ARMED_MONSTERS.md,
// "Recolours by weapon"). QC gives each armed humanoid its look as it is armed (vr_humrepl.qc VR_HUM_Look: .vr_hum_look,
// its row times 16 plus its weapon's category; its worn pack the same plus partPack); this sends each entity's look to
// the clients (QVR_SVC_HUMLOOK, reliable, on a change) and fills the alias instance's Recolor rows from the table
// (quakevr/humlook.txt: a colour, strength, lightness and tint per row, category and part).
//
// Which texels (phase 2, his verdict on phase 1: "The recolors look a bit unnatural and also affect the skin/faces of the
// enemies"): a mask per skin (2 bits a Quake texel: clothes, pack or left), made from the skin's 8-bit palette rows as it
// is first drawn (quakevr/humlook_masks.txt: each key's rows; a skin's own rows and texels painted by hand where rows are
// shared), in one storage buffer the shader reads (HumMasks, SSBO 17). The dye keeps each texel's shading (its luminance
// in the row's colour, or a tint of its own colour). Faces and flesh are on rows no mask counts. The Texture Studio
// (vr_humstudio.cpp; Debug > Tools) edits the table and the masks live. Off (vr_humlook 0) nothing is recoloured.

#include "q_defs.h"
#include "common.h"
#include "gl_model.h"
#include "vr_modelmetadata.hpp"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

struct entity_s;

namespace qvr
{
class SeatCtx;
}

namespace qvr::humlook
{

inline constexpr int maxKinds = 8; // armed monster rows (QC VR_AM_*: grunt .. death knight, AD's two knights, ogre)
inline constexpr int maxCategories = 16;   // weapon categories (QC VR_HUM_CAT_*; 0 none)
inline constexpr int partPack      = 4096; // a look's part bit: its worn backpack (else its body)
// The elite bit travels with the look (QVR_SVC_HUMLOOK). Each client chooses emissive eyes or the original gold
// outline and pulsing clothes (catElite). With eyes, both clothes and pack keep their weapon colours.
inline constexpr int eliteBit = 8192;
// A look's dead bit (the engine's alone, never QC's field: stateOf adds it to an elite's look, or its worn pack's, once
// its body is dead, health <= 0 or deadflag set: killed, gibbed, a ragdoll or a corpse). The client then fades the
// elite's marker and dye pulse out over vr_elite_death_fade (eliteFade); the dye and the gold trim stay. An older
// client ignores it (it reads the look through its other bits).
inline constexpr int deadBit  = 16384;
inline constexpr int catElite = 15;
// The masks' keys: the seven bodies (grunt, enforcer, knight, death knight, both AD knights and ogre),
// then a worn pack, then a player's body (clothhue: its shirt and trousers dyed his colour; vr_playercolour.cpp). Named
// in the masks' file, so their numbers can grow.
inline constexpr int numKeys   = 9;
inline constexpr int keyPack   = 7;
inline constexpr int keyPlayer = 8;
inline constexpr int numKinds  = keyPack; // the kinds with a body key (the Texture Studio's Type row)
// clothhue2: the Texture Studio's Type row past the kinds: Quake VR's player body (its key keyPlayer, clothes only;
// no table row: its colour is the player's).
inline constexpr int kindPlayer = numKinds;

// A fists-only grunt has no weapon look. The stock and disarmed skins share a face grid.
[[nodiscard]] inline int mouthKind(const char* model)
{
    switch (modelmeta::identifyPath(model))
    {
        case modelmeta::Id::Soldier:
        case modelmeta::Id::VrGrunt:
            return 0;
        case modelmeta::Id::Ogre:
        case modelmeta::Id::VrOgre:
            return 6;
        default:
            return -1; // helmets and models without a mouth layout
    }
}

// A texel's class: painted (ClassNone: its palette row decides), or a row's (none, clothes, pack).
inline constexpr unsigned char ClassNone = 0, ClassClothes = 1, ClassPack = 2, ClassNever = 3;

// A row of the table (a type, category and part).
struct Spec
{
    bool  set{false};
    float rgb[3]{1.f, 1.f, 1.f}; // the colour dyed
    float strength{0.f};         // how much (0..1)
    float light{1.f};            // the lightness's factor
    float tint{0.f};             // 0 the dye, 1 the texel's colour times the colour
};

// A skin's mask: its model's skin and key (a kind's body or a pack), its 8-bit texels, our painted texels.
struct Skin
{
    za::String                model;
    int                       skin{0};
    int                       key{0};
    int                       w{0}, h{0};
    za::Vector<unsigned char> texels;    // the skin's palette indices (read from the model's file)
    za::Vector<unsigned char> paint;     // per texel: ClassNone (its row decides) or the class painted
    za::Vector<unsigned char> nearFlesh; // per texel: 1 amid flesh (a dyed row's texel left as it is: an arm's highlight)
    bool            ownRows{false};      // its own rows' classes instead of its key's
    unsigned char   rows[16]{};
    bool            read{false}; // its file read (texels empty: none to be had)
    int             first{-1};   // its words' first in the buffer (-1: not there)
    bool            dirty{true}; // to be written again
    za::Vector<int> cursor;      // the Texture Studio's brush: the texels it would change now (shown, never saved)
    za::Vector<unsigned char> colour; // Quake VR's body (clothhue2): its image's colour per mask texel (rgb; the studio's flat view)
};

// VR_ServerFrameEnd: each entity's look sent to the clients where it changed.
void serverFrame();
// VR_WriteClientSpawnState: every look (after a clear), for a client coming in.
void serverWriteAll(struct sizebuf_s* msg);
// QVR_SVC_HUMLOOK: an entity's look set or cleared (-1: all cleared).
void parseEvent();
// The console commands (vr_humlook_reload, vr_humlook_info; the studio's).
void registerCommands();
// VR_AliasInstance: `e`'s four Recolor rows (all zero: none).
void instanceRows(const struct entity_s* e, float rows[4][4]);
// clothhue2: a player's clothes are a hue shift, not a dye (his words: "look more tinted than a hue shift"): each texel
// keeps its lightness and its saturation's variation, its hue his. `hsl`: his hue (degrees), saturation (0..2: its
// factor on the texel's, 1 as painted) and lightness (0..1: 0.5 the texel's own, towards white above, black below).
// The texel's saturation is first lifted by a soft floor (mix(floor, 1, s)): the olive vest's darkest browns (HSL
// saturation 0.35 at lightness 0.04..0.35, Quake's row 1) read their new hue (0.35 -> 0.61), the order kept. His
// tunables on top (Body > Clothes in Colour): vr_clothes_saturation (times his saturation), vr_clothes_lightness (the
// shifted lightness times it), vr_clothes_sat_floor (the floor, 0.4 as made).
inline constexpr float clothesLightReach = 0.85f; // (lightness 1 or 0: 85% of the way to white or black, details kept)
// The shader's HumHue (shaders/alias/alias.frag) on the CPU: `c` hue-shifted by `p` (hue 0..1, saturation factor,
// lightness, floor); `q` the strength and the lightness's factor.
void humHue(const float c[3], const float p[4], const float q[2], float out[3]);
// clothhue (vr_playercolour.cpp clothesRows): `e`'s rows hue-shifting a player body's clothes (Quake VR's body, id's
// player.mdl: the player key's mask) to `hsl` (hue degrees, saturation, lightness as above; `rgb` his colour at its
// fullest, kept in row 0 for the readers); false (rows untouched) for another model or when its mask cannot be had.
// Its mask's clothes texels counted into `texels` when given (the test's).
[[nodiscard]] bool playerRows(const struct entity_s* e,
                              const float            rgb[3],
                              const float            hsl[3],
                              float                  rows[4][4],
                              int*                   texels = nullptr);
// clothhue's mask test: Quake VR's body skin `skin`'s player mask, its texels by make_vrbody.py's blocks (0 the arms'
// skin, 1 the head, 2 the torso (vest, belt, armour), 3 the legs (trousers, thigh plates), 4 the boots and their shafts,
// 5 the bracers): `clothes` dyed, `all` in the block (the mask's texels); of the skin's own texels (full size), those
// of the worn armour's colours (make_vrbody.py ARMOR_RAMPS) and of the flesh (row 7): `armour[0]` / `flesh[0]` dyed,
// `[1]` all. False when it cannot be had. `made`: the mask as made (the studio's paint left out), else as in use.
inline constexpr int playerMaskBlocks = 6;
[[nodiscard]] bool   playerMaskStats(int  skin,
                                     int  clothes[playerMaskBlocks],
                                     int  all[playerMaskBlocks],
                                     int  armour[2],
                                     int  flesh[2],
                                     bool made = false);
// FaceGrid in alias.frag. Both AD knights use the same face.
[[nodiscard]] constexpr int eyeLayout(int kind)
{
    return kind >= 5 ? kind - 1 : kind;
}
// VR_AliasInstance / EliteMarker: emission RGB and a selector. Negative picks a skin's eye layout, positive packs
// the original rim and fill (eliteGlowRim, eliteGlowFill), zero disables both. Only the rim adapts to model light.
void eliteGlow(const struct entity_s* e, float out[4], const float* light = nullptr, float (*rows)[4] = nullptr);
// An eliteGlow's fill (0 .. 1) and its rim's power (fresnel to it: 2 as made).
[[nodiscard]] float eliteGlowFill(const float glow[4]);
[[nodiscard]] float eliteGlowRim(const float glow[4]);
// The client's entity `num` is an elite, including while its marker fades.
[[nodiscard]] bool isElite(int num);
// Body key for a living elite in this view, or -1 for all other entities (including its pack).
[[nodiscard]] int liveEliteKind(const SeatCtx& ctx, int num);
// The client's entity `num`'s elite effects (marker, rim, dye pulse) as a share: 1 alive, easing to 0 over
// vr_elite_death_fade seconds of client time from its look's deadBit arriving (0 at once for one dead on arrival: a
// connect or a load), then 0.
[[nodiscard]] float eliteFade(int num);
// The client frame: vr_humlook_fadetest's steps.
void testFrame();

// The table's and the masks' files (vr_humlook_file, vr_humlook_masks_file: in quakevr/).
[[nodiscard]] const char* tableName();
[[nodiscard]] const char* masksName();
// A row of the table (set or not; nullptr: none such). Changes show on the next frame.
[[nodiscard]] Spec* spec(int kind, int cat, int part);
// A key's palette rows' classes (16; nullptr: none such).
[[nodiscard]] unsigned char* keyRows(int key);
// A texel's class in the mask (0 left, 1 clothes, 2 pack).
[[nodiscard]] unsigned classAt(const Skin& s, int t);
[[nodiscard]] unsigned madeClassAt(const Skin& s, int t); // classAt as made: the studio's paint left out
// The mask of `model`'s skin for that key (made and read at first use; nullptr: no 8-bit skin). Set `dirty` after a change.
[[nodiscard]] Skin* skinFor(const qmodel_t* model, int skinnum, int key);
// A look's mask key (-1 none), and the client's look of an entity.
[[nodiscard]] int               keyOf(int look);
[[nodiscard]] int               lookOf(int num);
[[nodiscard]] za::Vector<Skin>& allSkins();
// clothhue2: Quake VR's body skin `skin`'s player mask (progs/vrbody, keyPlayer; read at first use; nullptr: none).
[[nodiscard]] Skin* playerSkin(int skin);
// deeppc2: that mask read and written to the GPU's buffer now (the load's prewarm), as its first draw would.
void               preparePlayerSkin(int skin);
void               reload();
[[nodiscard]] bool saveTable();
[[nodiscard]] bool saveMasks();

// The Texture Studio (vr_humstudio.cpp).
void                      studioInit();     // its commands
void                      studioFrame();    // the client frame: its sliders against the table, its strokes
[[nodiscard]] bool        studioOverlay();  // the masks shown on the recoloured (vr_humstudio_overlay)
[[nodiscard]] bool        studioCursorOn(); // a brush cursor shown on a skin now (its instances drawn with their mask)
void                      studioDraw2D();   // the 2D pass: the edited skin's flat view while painting
[[nodiscard]] const char* studioStatus();   // its page's status line
[[nodiscard]] const char* studioRowText(int row); // a palette row's line on its page (its class on the skin edited)
void                      studioRowPick(int row); // ... cycled: none, clothes, pack
// Its strokes' buttons: VR (a hand's trigger paints, its grip erases, B/Y undoes; true: eaten) and flat (+attack).
[[nodiscard]] bool studioButton(int hand, int button, bool down);
[[nodiscard]] bool studioAttack(bool down);
// clothhue2: the studio's lineup of player bodies (Type: Player Body): added to the frame's entities (VR_SetupViewEntities),
// and a figure's colour (hue degrees, saturation, lightness: the first yours, the others red, blue, green, yellow).
void               studioAddEntities();
[[nodiscard]] bool studioBodyColour(const struct entity_s* e, float hsl[3]);

} // namespace qvr::humlook
