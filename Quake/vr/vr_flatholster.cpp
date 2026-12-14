// vr_flatholster.cpp -- see vr_flatholster.hpp.

#include "vr_flatholster.hpp"
#include "keys_seat.h"
#include "vr_hand.hpp"

#include "vr_api_proto.h"
#include "vr_attach.hpp"
#include "vr_avatar.hpp"
#include "vr_bindpanel.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "vr_holsterzones.hpp"
#include "vr_mem.hpp"
#include "vr_toolgun_icons.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vid.h"
#include "sbar.h"
#include "client.h"
#include "gl_model.h"
#include "keys.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_flatplay.hpp"
#include "vr_lighter.hpp"
#include "vr_flatswap.hpp"
#include "vr_gadget.hpp"
#include "vr_gfx.hpp"
#include "vr_notectx.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_timescale.hpp"
#include "vr_toolgun.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_view.hpp"
#include "vr_weapon_ids.h"
#include "vr_weaponwheel.hpp"

#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"

#include <stdio.h>
#include "vr_seat.hpp"
extern "C" int Key_StringToKeynum(const char* str);                // keys.c
extern "C" int VR_FlatHudClip(int left, int* clip, int* clipSize); // vr_flathud.cpp

namespace qvr::flatholster
{

namespace
{

// The menu's virtual screen (its image's pixels: vr_gadget_holster.inc), and where each thing on it is.
constexpr float panelW       = 480.f;
constexpr float panelH       = 248.f;
constexpr int   holsterCount = 6;

// The holsters as the stats have them (STAT_QVR_HOLSTERWEAPON0 + i: QC holsterweapon i, vr_flatholster.qc), each its
// place on the figure: the shoulders high, the chest's in the middle, the hips low; the player's left on the left.
struct HolsterPlace
{
    const char* title;
    float       x, y;             // the slot's corner
    float       anchorX, anchorY; // where its stroke meets the figure
};
constexpr HolsterPlace places[holsterCount] = {
    // clang-format off
    {"L SHOULDER", 8.f, 18.f, 106.f, 40.f}, {"R SHOULDER", 172.f, 18.f, 150.f, 40.f},
    {"LEFT HIP", 8.f, 162.f, 116.f, 118.f}, {"RIGHT HIP", 172.f, 162.f, 140.f, 118.f},
    {"LEFT CHEST", 8.f, 90.f, 121.f, 70.f}, {"RIGHT CHEST", 172.f, 90.f, 135.f, 70.f}};
// clang-format on
constexpr float slotW   = 76.f;
constexpr float slotH   = 56.f;
constexpr float buttonH = 12.f;

// The figure: head, shoulders, spine, hips, arms, legs.
constexpr glm::vec4 figure[] =
    {{121.f, 20.f, 135.f, 20.f},
     {135.f, 20.f, 135.f, 34.f},
     {135.f, 34.f, 121.f, 34.f},
     {121.f, 34.f, 121.f, 20.f},
     {104.f, 40.f, 152.f, 40.f},
     {128.f, 34.f, 128.f, 118.f},
     {112.f, 118.f, 144.f, 118.f},
     {104.f, 40.f, 96.f, 100.f},
     {152.f, 40.f, 160.f, 100.f},
     {116.f, 118.f, 110.f, 200.f},
     {140.f, 118.f, 146.f, 200.f}};

constexpr glm::vec4 handRect[2] = {{262.f, 40.f, 88.f, 100.f}, {384.f, 40.f, 88.f, 100.f}}; // the left hand's, the right's
constexpr glm::vec4 swapRect{354.f, 76.f, 26.f, 26.f};
// DROP BOTH: under the hands' DROPs, in the middle between them (his words 2026-11-10: "add a 'drop both' button under
// the hands at the center").
constexpr glm::vec4 dropBothRect{317.f, 162.f, 100.f, 14.f};
// UNLOAD under each hand, below DROP BOTH (his words 2026-11-10: "add a per-hand 'unload button' that empties a gun's
// magazine (if applicable) and returns the ammunition to the ammo storage").
constexpr float unloadY = 180.f;
// FLIP GRIP under each UNLOAD (his words 2026-11-13: a per-hand "flip grip" button, for a sword or dagger).
constexpr float flipY = 198.f;

enum class Act : int
{
    HolsterLeft,  // holster `index` <-> the left hand (impulse 60 + 3i)
    HolsterDrop,  // holster `index` to the ground (61 + 3i)
    HolsterRight, // holster `index` <-> the right hand (62 + 3i)
    HandDrop,     // hand `index` (0 the left, 1 the right) drops (78, 79)
    DropBoth,     // both hands drop, the off hand first (81)
    Swap,         // the hands swap (48: 3's)
    Unload,       // hand `index`'s gun's live rounds back into the reserve (82, 83)
    FlipGrip,     // hand `index`'s sword or dagger turned over, as the eject button does (84, 85)
    PouchLeft, // the back pouch's grenade (`index` 0) or cluster (1) into the left hand: the weapon wheel's BACK POUCH
    PouchRight // ... into the right hand (weaponwheel::pickPouch: take, swap or put back, its rules)
};
// The back pouch (flatmenu3, his words 2026-11-28: "MMB/TAB menu should also have the grenade slot/buttons like the
// weapon wheels"): over the hands, GRENADE on the left and CLUSTER on the right, each its compact slot between its L
// and R buttons, "BACK POUCH" over them. Shown while the pouch is on (vr_handgrenade); both kinds always there (greyed
// with none left), so nothing moves with the ammo. (flatmenu4, his words 2026-11-28: "the combined width of the
// '[L][GRENADE][R]' set of widgets matched the width of the 'left hand' and 'right hand' panels") Each kind's row over
// a hand's panel, as wide: GRENADE over LEFT HAND, CLUSTER over RIGHT HAND.
constexpr float pouchY       = 11.f;
constexpr float pouchH       = 26.f;
constexpr float pouchX[2]    = {handRect[0].x, handRect[1].x}; // each kind's left edge (its L button's)
constexpr float pouchButtonW = 12.f;
constexpr float pouchSlotW   = handRect[0].z - 2.f * pouchButtonW - 2.f; // (1 between each button and the slot)
static_assert(handRect[0].z == handRect[1].z, "the pouch's rows are as wide as the hands' panels");
[[nodiscard]] glm::vec4 pouchSlotRect(int kind)
{
    return {pouchX[kind] + pouchButtonW + 1.f, pouchY, pouchSlotW, pouchH};
}
struct Button
{
    Act       act;
    int       index;
    glm::vec4 rect;
    char      name[16];
};
constexpr int buttonCount = holsterCount * 3 + 8 + 4;

[[nodiscard]] bool pouchAct(Act a)
{
    return a == Act::PouchLeft || a == Act::PouchRight;
}

[[nodiscard]] bool pouchOn()
{
    return weaponwheel::pouchKind(HAND_OFF, false).on;
}

struct FlatholsterState
{
    bool      open{false};       // open this frame (vr_flat_holster_menu_mode 0: the key held; 1: toggled on)
    float     fade{0.f};         // 0 closed .. 1 open
    double    lastTime{-1.0};    // realtime at the last frame
    bool      escLatch{false};   // Esc closed it: shut until the key is let go (mode 0)
    bool      cmdHeld{false};    // +flatholsters
    bool      keyWas{false};     // the key (or +flatholsters) down, last frame
    bool      toggled{false};    // mode 1: a press opened it, the next one closes it
    bool      lmbClicked{false}; // mode 0: the left button clicked during this hold (then letting go only closes)
    bool      lmb{false};        // the left button, last frame
    glm::vec2 cursor{panelW * 0.5f, panelH * 0.5f};
    float     scale{2.f};  // window pixels a panel pixel, as last drawn
    glm::vec4 screen{0.f}; // the panel on the window, as last drawn (x, y, w, h; y down)
    int       clicks{0};
    za::Array<Button, buttonCount> buttons{};
    bool                           laidOut{false};
    int  dragFrom{-1};   // the slot a weapon is being dragged from (its holster 0 .. 5, a hand: handSlot), -1 none
    int  drops{0};       // drags let go on a place the weapon may go (the tests)
    bool fakeLmb{false}; // vr_flatholster_test's left button held (a drag's)
};
// splitscreen (SPLITSCREEN.md, phase 4a): the current seat's (seat::Part::FlatHolster)
[[nodiscard]] FlatholsterState& st()
{
    return seat::part<FlatholsterState>(seat::current(), seat::Part::FlatHolster);
}

// The slots a weapon is dragged between (his words 2026-11-13: "drag and drop as well as the existing buttons"): the
// holsters 0 .. 5 (their stat order), then the left hand's and the right hand's.
// Then the back pouch's two kinds (flatmenu4: GRENADE, CLUSTER dragged onto a hand; a hand's grenade dragged back).
constexpr int               slotCount = holsterCount + 4;
[[nodiscard]] constexpr int handSlot(int h)
{
    return holsterCount + h;
}
[[nodiscard]] constexpr int pouchSlot(int kind)
{
    return holsterCount + 2 + kind;
}
[[nodiscard]] constexpr bool isPouchSlot(int s)
{
    return s >= pouchSlot(0) && s < slotCount;
}

// What the menu shows (the server's stats) this frame.
struct Contents
{
    int holster[holsterCount]{};
    int holsterModel[holsterCount]{};
    int hand[2]{};       // weapon ids, the left (off) and the right (main)
    int handModel[2]{};  // model indices
    int lighterHand{-1}; // The belt lighter is client-side. It has no weapon or carry stat.
    int carry[2]{};      // the entity each carries (a box, a prop), 0 none
    int clip[2]{}; // the live rounds in each hand's gun's clip (the flat HUD's clip: VR_FlatHudClip), 0 none or no clip
    int flags[2]{}; // each hand's weapon's flags (a sword's kind: the dagger)
    int holsterFlags[holsterCount]{};
    bool flippable[2]{}; // that hand holds a weapon whose grip can be flipped (view::heldGripFlippable: the eject flip's)
    bool unloadFull[2]{}; // that gun's ammo full up in the reserve: no round would go back
    bool unloadable[2]{}; // UNLOAD would move rounds now (some fit, not reloading): lit (the weapon wheel's UNLOAD too)
    bool tooBig[2]{}; // that hand's weapon too big for a holster (QC WeaponIdToHolsterable: a drag greys the holsters)
    int  gren[2]{};   // the hand grenade it holds (handGrenade): 0 none, 1 unarmed, 2 an unarmed multi-grenade, 3 armed
};

[[nodiscard]] Contents contents()
{
    Contents c;
    for (int i = 0; i < holsterCount; i++)
    {
        c.holster[i]      = cl.stats[protocol::STAT_QVR_HOLSTERWEAPON0 + i];
        c.holsterModel[i] = cl.stats[protocol::STAT_QVR_HOLSTERWEAPONMODEL0 + i];
    }
    c.lighterHand  = flatplay::active() ? lighter::heldHand() : -1;
    c.hand[0]      = cl.stats[protocol::STAT_QVR_WEAPON2];
    c.hand[1]      = cl.stats[protocol::STAT_QVR_WEAPON];
    c.handModel[0] = cl.stats[protocol::STAT_QVR_WEAPONMODEL2];
    c.handModel[1] = cl.stats[STAT_WEAPON];
    c.carry[0]     = cl.stats[protocol::STAT_QVR_CARRYOFF];
    c.carry[1]     = cl.stats[protocol::STAT_QVR_CARRYMAIN];
    c.flags[0]     = cl.stats[protocol::STAT_QVR_WEAPONFLAGS2];
    c.flags[1]     = cl.stats[protocol::STAT_QVR_WEAPONFLAGS];
    for (int i = 0; i < holsterCount; i++)
    {
        // (The stat slot's own, as c.holster's: view::holsterFlags takes a drawn holster's index, another order
        // (vr_view.cpp bodyHolster), and named a holstered dagger by another slot's flags: "sword".)
        c.holsterFlags[i] = cl.stats[protocol::STAT_QVR_HOLSTERWEAPONFLAGS0 + i];
    }
    for (int h = 0; h < 2; h++)
    {
        constexpr int foregripCarried = 2; // QC QVR_WPNFLAG_FOREGRIP_CARRIED
        c.flippable[h] = c.hand[h] != WID_FIST && view::heldGripFlippable(h) && (c.flags[h] & foregripCarried) == 0;
    }
    for (int h = 0; h < 2; h++)
    {
        int clip = 0, size = 0;
        // (The HUD's rule for a gun with a clip, not one whose clip is its only ammo: VR_FlatHudClip's `left` 0 the main hand.)
        if (c.hand[h] != WID_FIST && VR_FlatHudClip(h == 0 ? 1 : 0, &clip, &size))
        {
            c.clip[h] = clip;
        }
    }
    // (UNLOAD greyed when none of the clip's rounds would fit in the reserve: STAT_QVR_FLATUNLOADFULL, bit 0 the off hand.)
    const int full  = cl.stats[protocol::STAT_QVR_FLATUNLOADFULL];
    c.unloadFull[0] = (full & 1) != 0;
    c.unloadFull[1] = (full & 2) != 0;
    c.tooBig[0]     = (full & 4) != 0; // (the same stat's bits 2 and 3)
    c.tooBig[1]     = (full & 8) != 0;
    c.unloadable[0] = (full & 16) != 0; // (bits 4 and 5: the server's own test, either mode)
    c.unloadable[1] = (full & 32) != 0;
    c.gren[0]       = (full >> 6) & 3; // (grenhold: two bits a hand, QC VR_FlatReload_HandFrameOn)
    c.gren[1]       = (full >> 8) & 3;
    return c;
}

[[nodiscard]] const char* modelName(int index)
{
    return index > 0 && index < MAX_MODELS && cl.model_precache[index] ? cl.model_precache[index]->name : "";
}

// Holster slot `i`'s label: its weapon by its kind (a sword's: the dagger) or by its model (AD's and Dwell's variants:
// notectx::weaponName), empty for none.
[[nodiscard]] const char* holsterSlotName(const Contents& c, int i)
{
    return c.holster[i] != WID_FIST ? notectx::weaponName(c.holster[i], c.holsterFlags[i], modelName(c.holsterModel[i])) : "";
}

// A weapon's ammo type by its id (QC vr_weaponutil.qc VR_WEAPONS' ammo, ammo2 with QVR_WPNFLAG_USE_SECONDARY_AMMO: the
// mission pack's lava nails, multi-rockets, plasma): a holstered gun's, which no stat names (the hands' are
// STAT_QVR_AMMOTYPE / STAT_QVR_AMMO2). AID_*: 0 none, 1 shells, 2 nails, 3 rockets, 4 cells, 5 lava, 6 multi, 7 plasma.
constexpr unsigned char widAmmo[WID_LAST + 1][2] =
    {{0, 0}, {0, 0}, {0, 0}, {4, 4}, {1, 1}, {1, 1}, {2, 5}, {2, 5}, {3, 6}, {3, 3}, {3, 6},
     {4, 7}, {4, 4}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {4, 4}, {0, 0}, {0, 0}, {0, 0},
     {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {2, 5}, {0, 0}, {1, 1}}; // (29 the nail pistol: its lava nails, nplava)
static_assert(WID_REVOLVER == 31 && WID_LAST == 31, "widAmmo follows QC's VR_WEAPONS");

[[nodiscard]] int ammoTypeOf(int wid, int flags)
{
    constexpr int secondaryAmmo = 1; // QC QVR_WPNFLAG_USE_SECONDARY_AMMO
    return wid >= 0 && wid <= WID_LAST ? widAmmo[wid][(flags & secondaryAmmo) != 0 ? 1 : 0] : 0;
}

// The reserve of ammo type `aid` (-1 none).
[[nodiscard]] int reserveOf(int aid)
{
    switch (aid)
    {
        case 1:
            return cl.stats[STAT_SHELLS];
        case 2:
            return cl.stats[STAT_NAILS];
        case 3:
            return cl.stats[STAT_ROCKETS];
        case 4:
            return cl.stats[STAT_CELLS];
        case 5:
            return cl.stats[protocol::STAT_QVR_AMMOLAVA];
        case 6:
            return cl.stats[protocol::STAT_QVR_AMMOMULTI];
        case 7:
            return cl.stats[protocol::STAT_QVR_AMMOPLASMA];
        default:
            return -1;
    }
}

// A gun's ammunition and attachment into `out`: its magazine where it has one (reloading on, or a gun whose magazine is
// its only ammo: the AD guns, the grunt's), the reserve of its ammo type.
void fillAmmo(HolsterSlot& out, int clip, int clipSize, int aid, int uid)
{
    const bool magazine = clipSize > 0 && (cl.stats[protocol::STAT_QVR_RELOADMODE] != 0 || aid == 0);
    out.clip            = magazine ? clip : 0;
    out.clipSize        = magazine ? clipSize : 0;
    out.ammoType        = aid;
    out.reserve         = reserveOf(aid);
    out.attach          = uid != 0 ? attach::kindOfUid(uid) : 0;
}

void handAmmo(HolsterSlot& out, int h)
{
    using namespace protocol;
    const bool main = h != 0;
    fillAmmo(out,
             cl.stats[main ? STAT_QVR_WEAPONCLIP : STAT_QVR_WEAPONCLIP2],
             cl.stats[main ? STAT_QVR_WEAPONCLIPSIZE : STAT_QVR_WEAPONCLIPSIZE2],
             cl.stats[main ? STAT_QVR_AMMOTYPE : STAT_QVR_AMMO2],
             cl.stats[main ? STAT_QVR_WEAPONUID : STAT_QVR_WEAPONUID2]);
}

// wheelui (his words 2026-11-28: "replace the stickman figure with an actual preview of the player"): the player's own
// body as posed now (avatar::posedMesh, its head as seen from outside), drawn by the thumbnails' rasteriser, grey and
// lit, seen from behind and a little above (his left on the image's left, as the slots), where the stick figure stood;
// each slot's stroke to where its holster is drawn on it (zones::drawnAt). Made again each frame the menu is drawn.
constexpr glm::vec4 bodyRect{84.f, 10.f, 88.f, 204.f}; // (x, y, w, h) on the image
constexpr int       bodyPicW     = 132;                // its picture's pixels (1.5 a menu pixel)
constexpr int       bodyPicH     = 306;
constexpr float     bodyViewRise = 0.35f; // the view's rise behind the body (up over back)
constexpr float     bindPanelGap = 4.f;   // menu pixels between the bindings panel and the menu under it

struct BodyScratch
{
    za::Vector<glm::vec3>     verts;
    za::Vector<unsigned>      tris;
    za::Vector<unsigned char> parts;
    auto                      members()
    {
        return mem::list(verts, tris, parts);
    }
};
mem::Scratch<BodyScratch> bodyScratch{// seat-shared: rebuilt before each use
                                      "holster menu body"};

struct BodyPreview
{
    gfx::Picture            picture;
    toolgun::icons::Framing framing;
    bool                    ok{false};
    int                     frame{-1}; // host_framecount it was made in
    int                     made{0};   // (vr_flatholster_dump)
    int                     kept{0};   // frames it was kept as made (the body moved under keepPixels)
    float     moved{0.f}; // (vr_flatholster_dump) the last frame's most movement from the drawn body, picture pixels
    glm::vec3 level{0.f}; // the view's level direction it was drawn from
    za::Vector<glm::vec3> drawnVerts; // (pcperf: the body's vertices as the picture shows them; keepPixels)
};
// split20: each seat's (seat::Part::HolsterBody): each seat's holster menu shows its own body
[[nodiscard]] BodyPreview& bodyPreview()
{
    return seat::part<BodyPreview>(seat::current(), seat::Part::HolsterBody);
}

// (pcperf) The body's vertices as the picture shows them: a body that moved less than keepPixels of the picture since
// keeps its picture (the raster was 1.5-2.2 ms a frame: standing with the menu open, its slowed time, the pose drifts
// by hundredths of a pixel). Measured against the drawn vertices, never the last frame's, so the picture is never
// further off than that. (split21: each seat's, its BodyPreview's drawnVerts: seat 2's body is not seat 1's)
constexpr float keepPixels = 0.05f;

// The most any vertex of `now` moved from `was` (units; a different mesh: infinity).
[[nodiscard]] float mostMoved(const za::Vector<glm::vec3>& was, const za::Vector<glm::vec3>& now)
{
    if (was.size() != now.size())
    {
        return 1e30f;
    }
    float most = 0.f;
    for (za::SizeT i = 0; i < now.size(); i++)
    {
        const glm::vec3 d = now[i] - was[i];
        most              = za::max(most, za::max(za::abs(d.x), za::abs(d.y), za::abs(d.z)));
    }
    return most;
}

// The body drawn this frame (false: not posed, or nothing drawn: the stick figure instead).
[[nodiscard]] bool posedBody()
{
    BodyPreview& b = bodyPreview();
    if (b.frame == host_framecount)
    {
        return b.ok;
    }
    QVR_PROFILE("holster menu body");
    b.frame = host_framecount;
    avatar::Skeleton sk;
    if (!avatar::skeleton(sk))
    {
        b.ok = false;
        return false;
    }
    const glm::vec3 fwd = sk.pelvisFrame.rot[2];
    glm::vec3       level{fwd.x, fwd.y, 0.f};
    level = glm::length(level) > 1e-3f ? glm::normalize(level) : glm::vec3{1.f, 0.f, 0.f};
    {
        QVR_PROFILE("holster menu body mesh");
        if (!avatar::posedMesh(bodyScratch.verts, bodyScratch.tris, bodyScratch.parts, true))
        {
            b.ok = false;
            return false;
        }
    }
    // (pcperf) Seen the same way and moved less than keepPixels: the picture kept (keepPixels).
    const float pixelsPerUnit = b.framing.scale;
    b.moved                   = b.ok ? mostMoved(b.drawnVerts, bodyScratch.verts) * pixelsPerUnit : 1e30f;
    if (b.ok && level == b.level && b.moved < keepPixels)
    {
        b.kept++;
        return true;
    }
    QVR_PROFILE("holster menu body raster");
    b.ok = toolgun::icons::drawMesh(bodyScratch.verts,
                                    bodyScratch.tris,
                                    -level + glm::vec3{0.f, 0.f, bodyViewRise},
                                    bodyPicW,
                                    bodyPicH,
                                    b.picture,
                                    b.framing);
    b.made += b.ok ? 1 : 0;
    b.level      = level;
    b.drawnVerts = bodyScratch.verts;
    return b.ok;
}

// Holster `i`'s place on the body's picture (menu pixels): where it is drawn, else the stick figure's.
[[nodiscard]] glm::vec2 bodyAnchor(int i)
{
    glm::vec3 at;
    if (!zones::drawnAt(i, at))
    {
        return {places[i].anchorX, places[i].anchorY};
    }
    const glm::vec2 p = bodyPreview().framing.place(at);
    return {bodyRect.x + p.x * bodyRect.z / static_cast<float>(bodyPicW),
            bodyRect.y + p.y * bodyRect.w / static_cast<float>(bodyPicH)};
}

// A slot's weapon into the menu's slot (the holster menu's and the weapon wheel's).
void toMenuSlot(gadget::HolsterMenuSlot& s, const HolsterSlot& w)
{
    s.title    = w.title;
    s.name     = w.name;
    s.model    = w.model;
    s.clip     = w.clip;
    s.clipSize = w.clipSize;
    s.ammoType = w.ammoType;
    s.reserve  = w.reserve;
    s.attach   = w.attach;
}

void layOut()
{
    if (st().laidOut)
    {
        return;
    }
    st().laidOut   = true;
    int        n   = 0;
    const auto add = [&n](Act act, int index, const glm::vec4& r, const char* name)
    {
        Button& b = st().buttons[n++];
        b.act     = act;
        b.index   = index;
        b.rect    = r;
        q_strlcpy(b.name, name, sizeof(b.name));
    };
    char name[16];
    for (int i = 0; i < holsterCount; i++)
    {
        const float x = places[i].x, y = places[i].y + slotH + 1.f;
        q_snprintf(name, sizeof(name), "h%d l", i);
        add(Act::HolsterLeft, i, {x, y, 22.f, buttonH}, name);
        q_snprintf(name, sizeof(name), "h%d drop", i);
        add(Act::HolsterDrop, i, {x + 24.f, y, 28.f, buttonH}, name);
        q_snprintf(name, sizeof(name), "h%d r", i);
        add(Act::HolsterRight, i, {x + 54.f, y, 22.f, buttonH}, name);
    }
    add(Act::HandDrop, 0, {handRect[0].x, handRect[0].y + handRect[0].w + 4.f, handRect[0].z, 14.f}, "left drop");
    add(Act::HandDrop, 1, {handRect[1].x, handRect[1].y + handRect[1].w + 4.f, handRect[1].z, 14.f}, "right drop");
    add(Act::DropBoth, 0, dropBothRect, "both drop");
    add(Act::Swap, 0, swapRect, "swap");
    add(Act::Unload, 0, {handRect[0].x, unloadY, handRect[0].z, 14.f}, "left unload");
    add(Act::Unload, 1, {handRect[1].x, unloadY, handRect[1].z, 14.f}, "right unload");
    add(Act::FlipGrip, 0, {handRect[0].x, flipY, handRect[0].z, 14.f}, "left flip");
    add(Act::FlipGrip, 1, {handRect[1].x, flipY, handRect[1].z, 14.f}, "right flip");
    for (int kind = 0; kind < 2; kind++)
    {
        const float x = pouchX[kind];
        add(Act::PouchLeft, kind, {x, pouchY, pouchButtonW, pouchH}, kind == 0 ? "pouch g l" : "pouch c l");
        add(Act::PouchRight,
            kind,
            {x + pouchButtonW + pouchSlotW + 2.f, pouchY, pouchButtonW, pouchH},
            kind == 0 ? "pouch g r" : "pouch c r");
    }
}

[[nodiscard]] bool inside(const glm::vec4& r, const glm::vec2& p)
{
    return p.x >= r.x && p.y >= r.y && p.x < r.x + r.z && p.y < r.y + r.w;
}

// SWAP (and a drag from hand to hand) does something: a weapon or a carried thing in either hand (his words 2026-11-28:
// held grenades and small props, "the 'swap hands' button should work"; QC VR_FlatSwapHands), not one thing held in
// both hands. (vr_flat_swap_things retired 2026-12-08: carried things always change hands.)
[[nodiscard]] bool swapOk(const Contents& c)
{
    const bool carries = c.carry[0] != 0 || c.carry[1] != 0;
    const bool any     = c.hand[0] != WID_FIST || c.hand[1] != WID_FIST || carries || c.lighterHand >= 0;
    return any && !(c.carry[0] != 0 && c.carry[0] == c.carry[1]);
}

// What a hand's panel shows for the thing it carries (flatmenu4, his words 2026-11-28: "If I hold a small prop in my
// hand (e.g. brick, rock, health kit, etc.) the TAB menu should display a preview"): its model's thumbnail (an .mdl, or
// a .bsp file: the health kits, the rocks; a map's own brush model, "*N", has no file: none) and a short name from the
// file (b_bh25 "health", vr_brick2 "brick"; a hand grenade by its kind).
char carriedNames[2][24]{}; // seat-shared: filled and read within one panel's draw, in one seat's pass
void carriedLook(const Contents& c, int h, const char*& name, const char*& model)
{
    if (c.lighterHand == h)
    {
        name  = "lighter";
        model = "progs/vr_lighter.mdl";
        return;
    }
    name  = "carried";
    model = "";
    if (c.gren[h] != 0)
    {
        name  = c.gren[h] == 3 ? "armed" : c.gren[h] == 2 ? "cluster" : "grenade";
        model = c.gren[h] == 2 ? "progs/mervup.mdl" : "progs/grenade.mdl";
        return;
    }
    if (c.carry[h] <= 0 || c.carry[h] >= cl.num_entities)
    {
        return;
    }
    const qmodel_t* m = cl_entities[c.carry[h]].model;
    if (!m || m->name[0] == '*' || (m->type != mod_alias && m->type != mod_brush))
    {
        return;
    }
    model = m->name;
    if (cl_entities[c.carry[h]].qvr_fuse)
    {
        name = !q_strcasecmp(model, "progs/vr_dynbundle.mdl") ? "dynamite bundle" : "dynamite";
        return;
    }
    // The file's own name: no folder, no extension, no "b_" / "vr_", no number at its end.
    const char* base = ZA_STRRCHR(m->name, '/');
    base             = base ? base + 1 : m->name;
    if (!q_strncasecmp(base, "b_", 2))
    {
        base += 2;
    }
    else if (!q_strncasecmp(base, "vr_", 3))
    {
        base += 3;
    }
    char* out = carriedNames[h];
    q_strlcpy(out, base, sizeof(carriedNames[h]));
    if (char* dot = ZA_STRRCHR(out, '.'))
    {
        *dot = 0;
    }
    for (size_t n = ZA_STRLEN(out); n > 0 && out[n - 1] >= '0' && out[n - 1] <= '9'; n--)
    {
        out[n - 1] = 0;
    }
    if (!q_strncasecmp(out, "bh", 2) && out[2] == 0)
    {
        q_strlcpy(out, "health", sizeof(carriedNames[h])); // (the health boxes: b_bh10, b_bh25, b_bh100)
    }
    name = !q_strcasecmp(out, "dynbundle") ? "dynamite bundle" : out[0] ? out : "carried";
}

// Whether the button does something now (else drawn dim, and a click on it does nothing).
[[nodiscard]] bool enabled(const Button& b, const Contents& c)
{
    const auto handHas = [&c](int h) { return c.hand[h] != WID_FIST || c.carry[h] != 0 || lighter::busy(h); };
    switch (b.act)
    {
        // (A hand grenade isn't a carried prop here, grenhold: the press puts it back in the pouch, the holster's
        // weapon then drawn; armed, the server's refusal says why.)
        case Act::HolsterLeft:
            return (c.holster[b.index] != WID_FIST || c.hand[0] != WID_FIST || c.gren[0]) && (!c.carry[0] || c.gren[0]);
        case Act::HolsterRight:
            return (c.holster[b.index] != WID_FIST || c.hand[1] != WID_FIST || c.gren[1]) && (!c.carry[1] || c.gren[1]);
        case Act::HolsterDrop:
            return c.holster[b.index] != WID_FIST;
        case Act::HandDrop:
            return handHas(b.index);
        case Act::DropBoth:
            return handHas(0) || handHas(1);
        case Act::Swap:
            return !lighter::flatChanging() && swapOk(c);
        // (A hand grenade: UNLOAD puts it back in the pouch, flatmenu4; armed, the server's refusal says why.)
        case Act::Unload:
            return c.unloadable[b.index] || c.gren[b.index] != 0;
        case Act::FlipGrip:
            return c.flippable[b.index];
        case Act::PouchLeft:
            return weaponwheel::pouchKind(HAND_OFF, b.index != 0).usable;
        case Act::PouchRight:
            return weaponwheel::pouchKind(HAND_MAIN, b.index != 0).usable;
    }
    return false;
}

[[nodiscard]] int impulseOf(const Button& b)
{
    switch (b.act)
    {
        case Act::HolsterLeft:
            return 60 + 3 * b.index;
        case Act::HolsterDrop:
            return 61 + 3 * b.index;
        case Act::HolsterRight:
            return 62 + 3 * b.index;
        case Act::HandDrop:
            return b.index == 0 ? 78 : 79;
        case Act::DropBoth:
            return 81;
        case Act::Swap:
            return 48;
        case Act::Unload:
            return b.index == 0 ? 82 : 83;
        case Act::FlipGrip:
            return b.index == 0 ? 84 : 85;
        case Act::PouchLeft:
        case Act::PouchRight:
            return 0; // (a client command: weaponwheel::pickPouch)
    }
    return 0;
}

[[nodiscard]] const Button* buttonAt(const glm::vec2& p)
{
    layOut();
    const bool pouch = pouchOn();
    for (const Button& b : st().buttons)
    {
        if (inside(b.rect, p) && (pouch || !pouchAct(b.act)))
        {
            return &b;
        }
    }
    return nullptr;
}

void sendImpulse(int impulse)
{
    char cmd[32];
    q_snprintf(cmd, sizeof(cmd), "impulse %d\n", impulse);
    Cbuf_InsertText(cmd);
}

// Clicks and drags into a hand share this path. Stow the belt lighter before
// asking the server for a weapon in the same hand.
void trade(int hand, int impulse)
{
    if (lighter::busy(hand))
    {
        lighter::flatStowThen(impulse);
        return;
    }
    sendImpulse(impulse);
}

// A click where the cursor is: the button's impulse (QC vr_flatholster.qc), as the console's `impulse N` would send it.
void click()
{
    const Button*  b = buttonAt(st().cursor);
    const Contents c = contents();
    if (!b || !enabled(*b, c))
    {
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flat holsters: click at %.0f %.0f: %s\n",
                       st().cursor.x,
                       st().cursor.y,
                       b ? "that button does nothing now" : "no button");
        }
        return;
    }
    if (b->act == Act::Swap)
    {
        flatplay::swapHands("the holster menu's SWAP"); // (3's own: the hands meet first, vr_flatswap.cpp)
    }
    else if (pouchAct(b->act))
    {
        weaponwheel::pickPouch(b->act == Act::PouchLeft ? HAND_OFF : HAND_MAIN, b->index != 0);
    }
    else if (b->act == Act::HolsterLeft || b->act == Act::HolsterRight)
    {
        trade(b->act == Act::HolsterLeft ? HAND_OFF : HAND_MAIN, impulseOf(*b));
    }
    else if (b->act == Act::HandDrop && (b->index == c.lighterHand || lighter::busy(b->index)))
    {
        lighter::flatStow();
    }
    else
    {
        if (b->act == Act::DropBoth && (c.lighterHand >= 0 || lighter::busy(HAND_OFF) || lighter::busy(HAND_MAIN)))
        {
            lighter::flatStow();
        }
        sendImpulse(impulseOf(*b));
    }
    st().clicks++;
    Con_DPrintf("flat holsters: %s (impulse %d)\n", b->name, impulseOf(*b));
}

// Drag and drop between the slots (his words 2026-11-13): hand to holster and back, hand to hand (a swap), holster to
// holster (a swap). Each drop is a button's own action (the same impulses, so the same rules: QC's holster refusal, Melee
// Only's, a carried prop's), and a holster to holster drop QC's VR_FlatHolster_SwapHolsters (impulse 24 + the pair).
[[nodiscard]] glm::vec4 slotRect(int s)
{
    return isPouchSlot(s)      ? pouchSlotRect(s - pouchSlot(0))
           : s >= holsterCount ? handRect[s - holsterCount]
                               : glm::vec4{places[s].x, places[s].y, slotW, slotH};
}

[[nodiscard]] int slotAt(const glm::vec2& p)
{
    const bool pouch = pouchOn();
    for (int s = 0; s < slotCount; s++)
    {
        if ((pouch || !isPouchSlot(s)) && inside(slotRect(s), p))
        {
            return s;
        }
    }
    return -1;
}

// Slot `s` holds something that can be picked up and dragged: a weapon; a hand grenade (flatmenu4: back onto the pouch,
// or to the other hand, SWAP's); a carried prop (flatfix5, his words 2026-11-29: "it should be possible to drag and
// drop them between hands": onto the other hand only, SWAP's, so only while SWAP would pass it: vr_flat_swap_things,
// not one thing in both hands); a back pouch kind with some left (onto a hand: its L or R).
[[nodiscard]] bool draggable(int s, const Contents& c)
{
    if (s < 0 || s >= slotCount)
    {
        return false;
    }
    if (isPouchSlot(s))
    {
        return pouchOn() && weaponwheel::pouchKind(HAND_OFF, s != pouchSlot(0)).left > 0;
    }
    if (s >= holsterCount)
    {
        const int h = s - holsterCount;
        // (A carried prop goes nowhere but the other hand: dropValid greys the holsters and the pouch for it.)
        return (c.hand[h] != WID_FIST && !c.carry[h]) || c.gren[h] != 0 ||
               ((c.carry[h] != 0 || c.lighterHand == h) && swapOk(c));
    }
    return c.holster[s] != WID_FIST;
}

// Whether the weapon in slot `from` may be let go on slot `to` (else that slot greyed and the drop cancelled): the
// buttons' own rules (enabled()) and a weapon too big for a holster kept out of them (QC WeaponIdToHolsterable).
[[nodiscard]] bool dropValid(int from, int to, const Contents& c)
{
    if (!draggable(from, c) || to < 0 || to >= slotCount || to == from)
    {
        return false;
    }
    if (isPouchSlot(from)) // (onto a hand: the pouch's L or R, weaponwheel::pickPouch's rules)
    {
        return to >= holsterCount && !isPouchSlot(to) &&
               weaponwheel::pouchKind(to == handSlot(0) ? HAND_OFF : HAND_MAIN, from != pouchSlot(0)).usable;
    }
    if (isPouchSlot(to)) // (a hand's grenade back: UNLOAD's; armed, the server's refusal)
    {
        return from >= holsterCount && c.gren[from - holsterCount] != 0;
    }
    const bool fromHand = from >= holsterCount, toHand = to >= holsterCount;
    if (fromHand && toHand)
    {
        return swapOk(c); // (SWAP's)
    }
    if (fromHand)
    {
        const int h = from - holsterCount;
        return c.hand[h] != WID_FIST && !c.carry[h] && !c.tooBig[h]; // (the holster's L or R: a trade)
    }
    if (toHand)
    {
        return !c.carry[to - holsterCount] ||
               c.gren[to - holsterCount]; // (the holster's L or R: a grenade goes back first)
    }
    return true; // (holster to holster: a trade, any weapon fits any holster)
}

// The impulse of holsters a and b trading (QC VR_FlatHolster_Pair): 24 + the pair's place among a < b.
[[nodiscard]] int holsterPairImpulse(int a, int b)
{
    if (a > b)
    {
        za::genericSwap(a, b);
    }
    int k = 0;
    for (int i = 0; i < holsterCount - 1; i++)
    {
        for (int j = i + 1; j < holsterCount; j++)
        {
            if (i == a && j == b)
            {
                return 24 + k;
            }
            k++;
        }
    }
    return 0;
}

// The dragged weapon let go where the cursor is: dropped on a place it may go, else the drag cancelled.
void endDrag()
{
    const int from = st().dragFrom;
    st().dragFrom  = -1;
    if (from < 0)
    {
        return;
    }
    const Contents c  = contents();
    const int      to = slotAt(st().cursor);
    if (!dropValid(from, to, c))
    {
        Con_DPrintf("flat holsters: drag from slot %d let go on %d: cancelled\n", from, to);
        return;
    }
    const bool fromHand = from >= holsterCount && !isPouchSlot(from), toHand = to >= holsterCount && !isPouchSlot(to);
    int        impulse = 0;
    if (isPouchSlot(from))
    {
        weaponwheel::pickPouch(to == handSlot(0) ? HAND_OFF : HAND_MAIN,
                               from != pouchSlot(0)); // (the pouch's L or R)
    }
    else if (isPouchSlot(to))
    {
        impulse = from == handSlot(0) ? 82 : 83; // (UNLOAD's: the grenade back in the pouch)
    }
    else if (fromHand && toHand)
    {
        flatplay::swapHands("the holster menu's drag"); // (SWAP's: the hands meet first)
    }
    else if (fromHand || toHand)
    {
        const int hs = fromHand ? to : from, h = (fromHand ? from : to) - holsterCount;
        impulse = (h == 0 ? 60 : 62) + 3 * hs; // (the holster's L or R)
    }
    else
    {
        impulse = holsterPairImpulse(from, to);
    }
    if (impulse)
    {
        if (toHand)
        {
            trade(to - holsterCount, impulse);
        }
        else
        {
            sendImpulse(impulse);
        }
    }
    st().drops++;
    Con_DPrintf("flat holsters: drag from slot %d to %d (impulse %d)\n", from, to, impulse);
}

// The left button pressed on the menu: a button clicked, or a weapon picked up to drag.
void pressAt()
{
    if (buttonAt(st().cursor))
    {
        click();
        return;
    }
    const int s = slotAt(st().cursor);
    if (draggable(s, contents()))
    {
        st().dragFrom = s;
        Con_DPrintf("flat holsters: drag from slot %d\n", s);
    }
}

[[nodiscard]] bool keyHeld()
{
    return flatplay::keyHeld(vr_flat_key_holster_menu);
}

// vr_flat_holster_menu_mode 1: a press opens it, clicks, the next press closes it; 0: held, let go on a button.
[[nodiscard]] bool toggleMode()
{
    return vr_flat_holster_menu_mode.value != 0.f;
}

// vr_flatholster_test's run (below), stepped by frame().
void testStep();

} // namespace

void frame(bool on)
{
    const double now   = realtime;
    const float  dt    = st().lastTime >= 0.0 ? za::clamp(static_cast<float>(now - st().lastTime), 0.f, 0.1f) : 0.f;
    st().lastTime      = now;
    const bool held    = keyHeld() || st().cmdHeld;
    const bool pressed = held && !st().keyWas, letGo = !held && st().keyWas;
    st().keyWas = held;
    if (!held)
    {
        st().escLatch = false;
    }
    const bool can = on && vr_flat_holsters.value != 0.f && key_dest == key_game && cls.signon == SIGNONS &&
                     cl.stats[STAT_HEALTH] > 0 && !cl.intermission && toolgun::heldHand() != HAND_MAIN &&
                     !weaponwheel::isOpen(); // (the weapon wheel on 1 / 2 held: one at a time, they share the image)
    // vr_flat_holster_menu_mode (his words 2026-11-10): 0 open while held, and letting go clicks the button under the
    // cursor ("so that I can quickly hover what I want and release the mouse wheel"; over nothing, or after a left click
    // in this hold, it only closes); 1 a press opens it, the left button clicks as often as wanted, the next press closes.
    const bool toggle = toggleMode();
    if (!toggle || !can)
    {
        st().toggled = false;
    }
    else if (pressed)
    {
        st().toggled = !st().toggled;
    }
    if (!toggle && letGo && st().open && !st().lmbClicked)
    {
        click();
    }
    const bool want = can && (toggle ? st().toggled : held && !st().escLatch);
    if (want && !st().open)
    {
        st().cursor = {panelW * 0.5f, panelH * 0.5f}; // (each time in the middle: between the holsters and the hands)
        st().lmbClicked = false;
        Con_DPrintf("flat holsters: the menu opens\n");
    }
    else if (!want && st().open)
    {
        Con_DPrintf("flat holsters: the menu closes\n");
    }
    st().open            = want;
    const float fadeTime = za::clamp(vr_flat_holster_menu_fade_time.value, 0.f, 1.f);
    const float step     = fadeTime > 0.f ? dt / fadeTime : 1.f;
    st().fade            = za::clamp(st().fade + (st().open ? step : -step), 0.f, 1.f);
    if (!on)
    {
        st().fade = 0.f;
    }

    // The left button: a click on the menu (flatplay::routeFire fires nothing while it is open), or a weapon picked up
    // and dragged while held, let go on another slot (a drop) or anywhere else (cancelled); the menu closed mid-drag
    // cancels it too.
    const bool lmb = (seat::current().input.attack.state & 1) != 0 || st().fakeLmb;
    if (!st().open)
    {
        st().dragFrom = -1;
    }
    else if (lmb && !st().lmb)
    {
        pressAt();
        st().lmbClicked = true;
    }
    else if (!lmb && st().dragFrom >= 0)
    {
        endDrag();
    }
    st().lmb = lmb;
    testStep();
}

bool shown()
{
    return st().open || st().fade > 0.f;
}

bool open()
{
    return st().open;
}

float cursorFromMiddleX()
{
    return st().cursor.x - panelW * 0.5f;
}

bool holdCommand()
{
    return st().cmdHeld;
}

float timeScale()
{
    return st().open ? za::clamp(vr_flat_holster_menu_timescale.value, 0.05f, 1.f) : 1.f;
}

float crosshairAlpha()
{
    return 1.f - st().fade * za::clamp(vr_flat_holster_menu_xhair_fade.value, 0.f, 1.f);
}

float blurRadius()
{
    return st().fade * za::clamp(vr_flat_holster_menu_blur.value, 0.f, 40.f);
}

bool mouse(int dx, int dy)
{
    if (!st().open)
    {
        return false;
    }
    // vr_flat_holster_menu_cursor_speed 1: the cursor keeps up with the desktop's pointer (a count a window pixel).
    const float k = za::max(vr_flat_holster_menu_cursor_speed.value, 0.f) / za::max(st().scale, 0.1f);
    st().cursor.x = za::clamp(st().cursor.x + static_cast<float>(dx) * k, 0.f, panelW - 1.f);
    st().cursor.y = za::clamp(st().cursor.y + static_cast<float>(dy) * k, 0.f, panelH - 1.f);
    return true;
}

bool escape()
{
    if (!st().open)
    {
        return false;
    }
    st().open     = false;
    st().escLatch = true;
    st().toggled  = false;
    Con_DPrintf("flat holsters: the menu closes (Esc)\n");
    return true;
}

bool countsTo(const char* name, int& dx, int& dy)
{
    layOut();
    for (const Button& b : st().buttons)
    {
        if (!q_strcasecmp(b.name, name))
        {
            const float k = za::max(st().scale, 0.1f) / za::max(vr_flat_holster_menu_cursor_speed.value, 0.01f);
            dx            = static_cast<int>(za::round((b.rect.x + b.rect.z * 0.5f - st().cursor.x) * k));
            dy            = static_cast<int>(za::round((b.rect.y + b.rect.w * 0.5f - st().cursor.y) * k));
            return true;
        }
    }
    return false;
}

HolsterSlot holsterSlot(int i)
{
    HolsterSlot out;
    if (i < 0 || i >= holsterCount)
    {
        return out;
    }
    const Contents c = contents();
    out.title        = places[i].title;
    out.name         = holsterSlotName(c, i);
    out.model        = c.holster[i] != WID_FIST ? modelName(c.holsterModel[i]) : "";
    if (c.holster[i] != WID_FIST)
    {
        const int size = cl.stats[protocol::STAT_QVR_HOLSTERCLIPSIZE0 + i];
        const int aid  = ammoTypeOf(c.holster[i], c.holsterFlags[i]);
        fillAmmo(out,
                 cl.stats[protocol::STAT_QVR_HOLSTERWEAPONCLIP0 + i],
                 size,
                 aid,
                 cl.stats[protocol::STAT_QVR_HOLSTERWEAPONUID0 + i]);
    }
    return out;
}

bool canDrop(int hand)
{
    const Button b{Act::HandDrop, hand == 0 ? 0 : 1, {}, {}};
    return enabled(b, contents());
}

bool canUnload(int hand)
{
    const Button b{Act::Unload, hand == 0 ? 0 : 1, {}, {}};
    return enabled(b, contents());
}

int handGrenade(int hand)
{
    return contents().gren[hand == 0 ? 0 : 1];
}

bool canFlip(int hand)
{
    const Button b{Act::FlipGrip, hand == 0 ? 0 : 1, {}, {}};
    return enabled(b, contents());
}

HolsterSlot handSlot(int hand)
{
    HolsterSlot out;
    const int   h    = hand == 0 ? 0 : 1;
    out.title        = h == 0 ? "LEFT HAND" : "RIGHT HAND";
    const Contents c = contents();
    if (c.lighterHand == h || (c.hand[h] == WID_FIST && c.carry[h] != 0))
    {
        carriedLook(c, h, out.name, out.model);
        out.carried = c.carry[h] != 0;
    }
    else if (c.hand[h] != WID_FIST)
    {
        out.model = modelName(c.handModel[h]);
        out.name  = notectx::weaponName(c.hand[h], c.flags[h], out.model);
        handAmmo(out, h);
    }
    return out;
}

void drawImage(unsigned texture, const glm::vec2& size, const glm::vec3 (&corner)[4], const glm::mat4& mvp, float alpha)
{
    const gadget::VisorColors colors = gadget::visorColors();
    const glm::vec4           face{colors.face, 0.86f * alpha};
    const gfx::Vertex         f4[4] = {{corner[0], {0.f, 0.f}, face},
                                       {corner[1], {1.f, 0.f}, face},
                                       {corner[2], {1.f, 1.f}, face},
                                       {corner[3], {0.f, 1.f}, face}};
    const gfx::Vertex         fq[6] = {f4[0], f4[1], f4[2], f4[0], f4[2], f4[3]};
    gfx::draw(fq, mvp, {.shade = gfx::Shade::Color, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false});
    const glm::vec4   white{gadget::visorPhosphor().x, gadget::visorPhosphor().y, gadget::visorPhosphor().z, 0.f};
    const gfx::Vertex c4[4] = {{corner[0], {0.f, 0.f}, white},
                               {corner[1], {1.f, 0.f}, white},
                               {corner[2], {1.f, 1.f}, white},
                               {corner[3], {0.f, 1.f}, white}};
    const gfx::Vertex q[6]  = {c4[0], c4[1], c4[2], c4[0], c4[2], c4[3]};
    gfx::draw(q,
              mvp,
              {.shade      = gfx::Shade::Screen,
               .blend      = gfx::Blend::Premultiplied,
               .depthTest  = false,
               .depthWrite = false,
               .params = {static_cast<float>(realtime), za::clamp(vr_flat_holster_menu_crt.value, 0.f, 2.f), 0.f, gadget::textGlow()},
               .screen    = {size.x, size.y, 0.5f},
               .trueColor = true,
               .inkAlpha  = alpha},
              texture);
}

namespace
{
// flatmenu3 (his words 2026-11-28: "there should be enough room to show the horizontal bar at the bottom of the screen
// with the level name, kill/secret counter, etc while the menu is open, so we can use one single key to show the menu,
// bindings reminder, and level stat ... stylize that bar to fit the visual theme of the menus"): TAB's old scoreboard
// (sbar.c Sbar_SoloScoreboard: the level's name, kills, secrets, skill; and the time) as a bar in the menu's look,
// under it at its scale. A deathmatch: everyone's frags, the most first, yours lit (the scoreboard TAB showed there;
// the full ranking stays on +showscores: a pad's right stick click with its alt modifier, and on dying).
constexpr float levelBarH    = 25.f; // menu pixels
constexpr float levelBarGap  = 4.f;  // between the menu and the bar
constexpr int   levelBarMost = 10;   // items at most

struct LevelBarText
{
    char                 title[96]{};
    char                 labels[levelBarMost][24]{};
    char                 values[levelBarMost][16]{};
    gadget::LevelBarItem items[levelBarMost]{};
    int                  count{0};
    int                  frame{-1}; // host_framecount it was made in
    int                  seat{-1};  // the seat it was made for (split22: each seat's own stats, scores and highlight)
};
LevelBarText levelBarText; // seat-shared: remade for each seat that draws it (keyed by frame and seat)

[[nodiscard]] bool levelBarShown()
{
    return vr_flat_holster_menu_levelbar.value != 0.f && cls.signon == SIGNONS;
}

void addBarItem(const char* label, const char* value, bool lit = false)
{
    LevelBarText& b = levelBarText;
    if (b.count >= levelBarMost)
    {
        return;
    }
    q_strlcpy(b.labels[b.count], label, sizeof(b.labels[0]));
    q_strlcpy(b.values[b.count], value, sizeof(b.values[0]));
    b.items[b.count] = {b.labels[b.count], b.values[b.count], lit};
    b.count++;
}

// This frame's bar (made once a frame: the test's report reads it too).
void makeLevelBar()
{
    LevelBarText& b = levelBarText;
    if (b.frame == host_framecount && b.seat == seat::current().index)
    {
        return;
    }
    b.frame = host_framecount;
    b.seat  = seat::current().index;
    b.count = 0;
    if (cl.levelname[0])
    {
        char clean[sizeof(cl.levelname)];
        Mod_SanitizeMapDescription(clean, sizeof(clean), cl.levelname);
        q_snprintf(b.title, sizeof(b.title), "%s (%s)", clean, cl.mapname);
    }
    else
    {
        q_strlcpy(b.title, cl.mapname, sizeof(b.title));
    }
    char v[16];
    if (cl.gametype == GAME_DEATHMATCH)
    {
        // Everyone's frags, the most first (the room for levelBarMost - 1 of them, the time after).
        int order[MAX_SCOREBOARD];
        int n = 0;
        for (int i = 0; i < cl.maxclients && n < MAX_SCOREBOARD; i++)
        {
            if (!cl.scores[i].name[0])
            {
                continue;
            }
            int j = n++;
            for (; j > 0 && cl.scores[order[j - 1]].frags < cl.scores[i].frags; j--)
            {
                order[j] = order[j - 1];
            }
            order[j] = i;
        }
        for (int k = 0; k < n && k < levelBarMost - 1; k++)
        {
            const scoreboard_t& s = cl.scores[order[k]];
            q_snprintf(v, sizeof(v), "%d", s.frags);
            addBarItem(s.name, v, order[k] == cl.viewentity - 1);
        }
    }
    else
    {
        q_snprintf(v, sizeof(v), "%d/%d", cl.stats[STAT_MONSTERS], cl.stats[STAT_TOTALMONSTERS]);
        addBarItem("KILLS", v);
        q_snprintf(v, sizeof(v), "%d/%d", cl.stats[STAT_SECRETS], cl.stats[STAT_TOTALSECRETS]);
        addBarItem("SECRETS", v);
        q_snprintf(v, sizeof(v), "%d", static_cast<int>(skill.value + 0.5f));
        addBarItem("SKILL", v);
    }
    const int secs = za::max(static_cast<int>(cl.time), 0);
    q_snprintf(v, sizeof(v), "%d:%02d", secs / 60, secs % 60);
    addBarItem("TIME", v);
}

void drawLevelBar(const glm::vec4& rect, float alpha)
{
    makeLevelBar();
    gadget::LevelBarView v;
    v.size                       = {panelW, levelBarH};
    v.title                      = levelBarText.title;
    v.items                      = levelBarText.items;
    v.itemCount                  = levelBarText.count;
    const gadget::VisorImage img = gadget::renderLevelBar(v);
    if (img.shown)
    {
        drawOnWindow(img.texture, v.size, rect, alpha);
    }
}
} // namespace

void draw()
{
    if (!shown() || !flatplay::active() || vid.width <= 0 || vid.height <= 0)
    {
        return;
    }
    QVR_PROFILE("holster menu");
    layOut();
    const Contents c = contents();

    // The image: the slots, the buttons (lit under the cursor), the figure.
    za::Array<gadget::HolsterMenuSlot, holsterCount + 4> slots{}; // (the holsters, the hands, the pouch's two kinds)
    za::Array<gadget::HolsterMenuButton, buttonCount>    buttons{};
    za::Array<glm::vec4, za::getArraySize(figure) + holsterCount + 1> lines{};
    int                                                               nl = 0;
    // The player's own body as posed (wheelui), else the stick figure; each slot's stroke to its holster on it.
    const bool body = posedBody();
    for (int i = 0; !body && i < za::getArraySize(figure); i++)
    {
        lines[nl++] = figure[i];
    }
    for (int i = 0; i < holsterCount; i++)
    {
        const HolsterPlace& p      = places[i];
        const bool          left   = p.x < 128.f;
        const glm::vec2     anchor = body ? bodyAnchor(i) : glm::vec2{p.anchorX, p.anchorY};
        lines[nl++]                = {left ? p.x + slotW : p.x, p.y + slotH * 0.5f, anchor.x, anchor.y};
        gadget::HolsterMenuSlot& s = slots[i];
        toMenuSlot(s, holsterSlot(i)); // (the weapon wheel's model too)
        s.rect    = {p.x, p.y, slotW, slotH};
        s.hovered = inside(s.rect, st().cursor);
    }
    lines[nl++] = {252.f, 20.f, 252.f, panelH - 16.f}; // (the holsters' half, the hands')
    for (int h = 0; h < 2; h++)
    {
        gadget::HolsterMenuSlot& s = slots[holsterCount + h];
        s.rect                     = handRect[h];
        toMenuSlot(s, flatholster::handSlot(h));
        s.hovered = inside(s.rect, st().cursor);
    }
    // The back pouch's two kinds (flatmenu3), the weapon wheel's BACK POUCH as compact slots.
    const bool pouch = pouchOn();
    int        ns    = holsterCount + 2;
    for (int kind = 0; pouch && kind < 2; kind++)
    {
        const weaponwheel::PouchKind k = weaponwheel::pouchKind(HAND_OFF, kind != 0);
        gadget::HolsterMenuSlot&     s = slots[ns++];
        s.rect                         = pouchSlotRect(kind);
        s.compact                      = true;
        s.name                         = kind != 0 ? "cluster" : "grenade";
        s.model                        = kind != 0 ? "progs/mervup.mdl" : "progs/grenade.mdl";
        s.ammoType                     = kind != 0 ? 6 : 3; // (AID_MULTI_ROCKETS, AID_ROCKETS)
        s.reserve                      = k.left;
        s.hovered                      = inside(s.rect, st().cursor);
        const bool held                = c.gren[0] == kind + 1 || c.gren[1] == kind + 1;
        s.drop = k.left > 0 || held ? gadget::HolsterMenuSlot::Drop::None
                                    : gadget::HolsterMenuSlot::Drop::Invalid; // (greyed: none left)
    }
    int nb = 0;
    for (int i = 0; i < buttonCount; i++)
    {
        const Button& b = st().buttons[i];
        if (pouchAct(b.act) && !pouch)
        {
            continue;
        }
        gadget::HolsterMenuButton& g = buttons[nb++];
        g.rect                       = b.rect;
        g.enabled                    = enabled(b, c);
        g.hovered                    = inside(b.rect, st().cursor);
        switch (b.act)
        {
            case Act::HolsterLeft:
                g.icon  = gadget::MenuIcon::HandLeft;
                g.label = "L";
                break;
            case Act::HolsterRight:
                g.icon  = gadget::MenuIcon::HandRight;
                g.label = "R";
                break;
            case Act::HolsterDrop:
                g.icon = gadget::MenuIcon::Drop;
                break;
            case Act::HandDrop:
                g.icon  = gadget::MenuIcon::Drop;
                g.label = "DROP";
                break;
            case Act::DropBoth:
                g.icon  = gadget::MenuIcon::Drop;
                g.label = "DROP BOTH";
                break;
            case Act::Swap:
                g.icon = gadget::MenuIcon::Swap;
                break;
            case Act::Unload:
                g.icon  = gadget::MenuIcon::Unload;
                g.label = "UNLOAD";
                break;
            case Act::FlipGrip:
                g.icon  = gadget::MenuIcon::FlipGrip;
                g.label = "FLIP GRIP";
                break;
            case Act::PouchLeft:
                g.icon  = gadget::MenuIcon::HandLeft;
                g.label = "L";
                break;
            case Act::PouchRight:
                g.icon  = gadget::MenuIcon::HandRight;
                g.label = "R";
                break;
        }
    }
    gadget::HolsterMenuView v;
    v.size        = {panelW, panelH};
    v.slots       = slots.data();
    v.slotCount   = ns;
    v.buttons     = buttons.data();
    v.buttonCount = nb;
    if (pouch)
    {
        v.caption   = "BACK POUCH";
        v.captionAt = {(pouchX[0] + pouchX[1] + handRect[1].z) * 0.5f, pouchY - 4.f};
    }
    v.lines     = lines.data();
    v.lineCount = nl;
    if (body)
    {
        v.body     = &bodyPreview().picture;
        v.bodyRect = bodyRect;
    }
    v.footer = toggleMode() ? "Click   Drag: move or swap   L/R: trade with that hand   DROP: to the ground"
                            : "Point, let go of the wheel   Drag: move or swap   DROP: to the ground";
    if (st().dragFrom >= 0 && st().dragFrom < slotCount)
    {
        // A drag: its weapon under the cursor, the places it may go lit, the rest greyed.
        using Drop = gadget::HolsterMenuSlot::Drop;
        for (int s = 0; s < slotCount; s++)
        {
            slots[s].drop = s == st().dragFrom               ? Drop::Source
                            : dropValid(st().dragFrom, s, c) ? Drop::Valid
                                                             : Drop::Invalid;
        }
        v.dragModel = slots[st().dragFrom].model;
        v.dragName  = slots[st().dragFrom].name;
        v.dragAt    = st().cursor;
    }
    const gadget::VisorImage img = gadget::renderHolsterMenu(v);
    if (!img.shown)
    {
        return;
    }

    // On the window: vr_flat_holster_menu_size of its height (narrowed to fit its width), in its middle; with the bindings
    // panel over it (wheelui), the two together in the middle, the panel at the menu's scale (smaller if the window is
    // too short for both).
    // flatmenu3: the level bar (levelBarShown) at the window's bottom at the menu's scale, the menu and the panel centred in
    // the room above it (his words 2026-11-28: "a tiny bit smaller and move it upwards").
    const float     W = static_cast<float>(vid.width), H = static_cast<float>(vid.height);
    const glm::vec2 keys   = bindpanel::shown() ? bindpanel::size() : glm::vec2{0.f};
    const float     gapV   = keys.y > 0.f ? bindPanelGap : 0.f;
    const bool      bar    = levelBarShown();
    const float     barV   = bar ? levelBarH + levelBarGap : 0.f; // (menu pixels under the menu: the gap, the bar)
    const float     margin = H * 0.02f;
    float           h      = za::clamp(vr_flat_holster_menu_size.value, 0.2f, 1.f) * H;
    h = za::min(h, (H - 2.f * margin) * panelH / (panelH + gapV + keys.y + barV)); // (all inside the window's height)
    float w = h * panelW / panelH;
    if (w > W * 0.96f)
    {
        w = W * 0.96f;
        h = w * panelH / panelW;
    }
    st().scale        = h / panelH;
    const float above = (keys.y + gapV) * st().scale;
    const float barTop = bar ? H - margin - levelBarH * st().scale : H; // (the room above the bar: the menu and the panel)
    const float x0 = (W - w) * 0.5f;
    const float y0 = bar ? za::max(margin + above, (barTop - levelBarGap * st().scale - h + above) * 0.5f)
                         : (H - h + above) * 0.5f;
    st().screen    = {x0, y0, w, h};
    if (keys.y > 0.f)
    {
        const float ks = za::min(st().scale, W * 0.96f / za::max(keys.x, 1.f));
        bindpanel::drawOnWindow((W - keys.x * ks) * 0.5f, y0 - above, ks, st().fade);
    }
    drawOnWindow(img.texture, {panelW, panelH}, st().screen, st().fade);
    if (bar)
    {
        drawLevelBar({x0, barTop, w, levelBarH * st().scale}, st().fade);
    }
    if (st().open)
    {
        drawCursorOnWindow({x0 + st().cursor.x * st().scale, y0 + st().cursor.y * st().scale}, st().fade);
    }
}

namespace
{
[[nodiscard]] glm::vec3 windowNdc(float x, float y)
{
    const float W = static_cast<float>(za::max(vid.width, 1)), H = static_cast<float>(za::max(vid.height, 1));
    return glm::vec3{x / W * 2.f - 1.f, 1.f - y / H * 2.f, 0.f};
}

void windowQuad(float qx, float qy, float qw, float qh, const glm::vec4& col, gfx::Blend blend)
{
    const gfx::Vertex q[6] = {{windowNdc(qx, qy + qh), {0.f, 0.f}, col},
                              {windowNdc(qx + qw, qy + qh), {1.f, 0.f}, col},
                              {windowNdc(qx + qw, qy), {1.f, 1.f}, col},
                              {windowNdc(qx, qy + qh), {0.f, 0.f}, col},
                              {windowNdc(qx + qw, qy), {1.f, 1.f}, col},
                              {windowNdc(qx, qy), {0.f, 1.f}, col}};
    gfx::draw(q, glm::mat4{1.f}, {.shade = gfx::Shade::Color, .blend = blend, .depthTest = false, .depthWrite = false});
}
} // namespace

void drawOnWindow(unsigned texture, const glm::vec2& size, const glm::vec4& rect, float alpha)
{
    const float               x0 = rect.x, y0 = rect.y, w = rect.z, h = rect.w, a = alpha;
    const gadget::VisorColors colors = gadget::visorColors();
    const float               px     = static_cast<float>(vid.height) / 1080.f;
    // The mount's glow round it (the visor's), then its face and the screen on it, then its frame.
    for (int r = 4; r >= 1; r--)
    {
        const float     o = static_cast<float>(r) * 3.f * px;
        const glm::vec4 g{colors.line, 0.05f * a * static_cast<float>(5 - r)};
        windowQuad(x0 - o, y0 - o, w + 2.f * o, o, g, gfx::Blend::Additive);
        windowQuad(x0 - o, y0 + h, w + 2.f * o, o, g, gfx::Blend::Additive);
        windowQuad(x0 - o, y0, o, h, g, gfx::Blend::Additive);
        windowQuad(x0 + w, y0, o, h, g, gfx::Blend::Additive);
    }
    const glm::vec3 corner[4] = {windowNdc(x0, y0 + h), windowNdc(x0 + w, y0 + h), windowNdc(x0 + w, y0), windowNdc(x0, y0)};
    drawImage(texture, size, corner, glm::mat4{1.f}, a);
    const float     t = za::max(1.f, 2.f * px);
    const glm::vec4 line{colors.line, a};
    windowQuad(x0, y0, w, t, line, gfx::Blend::Alpha);
    windowQuad(x0, y0 + h - t, w, t, line, gfx::Blend::Alpha);
    windowQuad(x0, y0, t, h, line, gfx::Blend::Alpha);
    windowQuad(x0 + w - t, y0, t, h, line, gfx::Blend::Alpha);
}

void drawCursorArrow(const glm::vec2& at, float size, za::FunctionRef<glm::vec3(float, float)> ndc, float alpha)
{
    // An arrow, its tip where it points, dark round its light.
    const gadget::VisorColors colors = gadget::visorColors();
    const float               px     = size / 22.f;
    const float               cx = at.x, cy = at.y, s = size;
    const auto                arrow = [&](float grow, const glm::vec4& col)
    {
        const gfx::Vertex tri[3] = {{ndc(cx - grow * 0.5f, cy - grow), {0.f, 0.f}, col},
                                    {ndc(cx - grow * 0.5f, cy + s + grow), {0.f, 0.f}, col},
                                    {ndc(cx + s * 0.7f + grow, cy + s * 0.68f + grow * 0.5f), {0.f, 0.f}, col}};
        gfx::draw(tri,
                  glm::mat4{1.f},
                  {.shade = gfx::Shade::Color, .blend = gfx::Blend::Alpha, .depthTest = false, .depthWrite = false});
    };
    arrow(2.5f * px, {0.f, 0.f, 0.f, 0.85f * alpha});
    arrow(0.f, {glm::min(colors.value * 1.4f, glm::vec3{1.f}), alpha});
}

void drawCursorOnWindow(const glm::vec2& at, float alpha)
{
    drawCursorArrow(at, 22.f * static_cast<float>(vid.height) / 1080.f, [](float x, float y) {
        return windowNdc(x, y);
    }, alpha);
}

namespace
{

// vr_flatholster_test (Misc/quakevr/flatholster_test.sh; flat-screen play with vr_flat_holsters 1 and the script's own
// weapons: the shotgun in the right hand, the nailgun in the left): the menu held open (+flatholsters) and driven by
// the mouse (the cursor moved onto each button by its counts, vr_flat_mouse_move's, and the left button's click there):
// slow motion at vr_flat_holster_menu_timescale; every holster emptied by its DROP; L and R trading the hands' guns
// with a holster; SWAP; the weapon keys doing nothing; a hand's DROP; UNLOAD (greyed with that ammo full up, partial
// with room for some, then whole); the menu let go and time back at 1. Each step waits on the stats it changes (at most
// `giveUp` frames: a FAIL "timed out"). Ends "flatholster_test: N passed, M failed".
struct FlatholsterTest
{
    int            step{-1}; // -1 not running
    int            frames{0};
    testkit::Tally tally;
    int            holster{0};
    int            clicks{0};         // st().clicks before a step
    float          mode{0.f};         // vr_flat_holster_menu_mode before the test (put back at its end)
    int            shells{0};         // the shells before the right hand's UNLOAD
    int            clip{0};           // ... and the shotgun's clip
    int            sub{0};            // a step's own stages (the greyed UNLOAD's)
    int            daggerSlot{-1};    // the holster a dagger was put in (its stat slot), and what it held before
    float          slotWas[2]{};      // (its weapon id and flags)
    int            dphase{0};         // a drag's stage (dragged())
    int            dragSeen{-1};      // the slot the drag picked up (st().dragFrom after the press)
    bool           hoverValid{false}; // the slot under the cursor before letting go lit (a place the weapon may go)
    int            dropsWas{0};       // st().drops before a drag
    int            propHand{0};       // (flatmenu4) the hand the health box was in before SWAP
};
FlatholsterTest test; // seat-shared: a test's own (one at a time)
constexpr int   giveUp = 400;

void result(bool ok, const char* what)
{
    if (test.tally.check(ok, "flatholster_test", what))
    {
        Con_Printf("flatholster_test: PASS %s\n", what);
    }
}

// The cursor brought onto `name` by the mouse's counts, then the left button's click there (as a real click: click()).
void press(const char* name)
{
    int dx = 0, dy = 0;
    if (!countsTo(name, dx, dy))
    {
        result(false, name);
        return;
    }
    (void)mouse(dx, dy);
    click();
}

// The cursor brought onto panel point `p` by the mouse's counts (no click).
void pointAt(const glm::vec2& p)
{
    const float k = za::max(st().scale, 0.1f) / za::max(vr_flat_holster_menu_cursor_speed.value, 0.01f);
    (void)mouse(static_cast<int>(za::round((p.x - st().cursor.x) * k)),
                static_cast<int>(za::round((p.y - st().cursor.y) * k)));
}

[[nodiscard]] glm::vec2 slotMid(int s)
{
    const glm::vec4 r = slotRect(s);
    return {r.x + r.z * 0.5f, r.y + r.w * 0.5f};
}

// One drag with the mouse, a stage a frame: the cursor onto slot `from`, the left button down (frame() picks the weapon
// up), the cursor to `to`, the slot there read (lit or greyed; a screenshot with `shot`), the button let go (frame()
// drops it or cancels). True once let go.
[[nodiscard]] bool dragged(int from, const glm::vec2& to, bool shot = false)
{
    // (With `shot`: held a few counted frames more, the screenshot taken in their middle: the drawn image lags the
    // cursor by a frame or two.)
    constexpr int shotHold = 8;
    if (shot && test.dphase >= 3 && test.dphase < 3 + shotHold)
    {
        if (test.dphase == 3 + shotHold / 2)
        {
            Cbuf_AddText("screenshot\n"); // (the weapon under the cursor, the places it may go lit)
        }
        test.dphase++;
        return false;
    }
    const int phase = shot && test.dphase >= 3 ? test.dphase - shotHold : test.dphase;
    test.dphase++;
    switch (phase)
    {
        case 0:
            test.dropsWas = st().drops;
            pointAt(slotMid(from));
            st().fakeLmb = true;
            return false;
        case 1:
            test.dragSeen = st().dragFrom;
            pointAt(to);
            return false;
        case 2:
            test.hoverValid = st().dragFrom >= 0 && dropValid(st().dragFrom, slotAt(st().cursor), contents());
            return false;
        case 3:
            st().fakeLmb = false;
            return false;
        default:
            test.dphase = 0;
            return true;
    }
}

// (flatmenu4) Hand `h`'s quick grenade phase as the server sends it: either slot of STAT_QVR_FLATGREN (QC
// VR_FlatGrenade_SlotBits: slot A bits 0-3, slot B 11-14, each the phase + 8 for the main hand).
[[nodiscard]] int grenPhase(int h)
{
    const int stat = cl.stats[protocol::STAT_QVR_FLATGREN];
    for (const int slot : {stat & 15, (stat >> 11) & 15})
    {
        if ((slot & 7) != 0 && ((slot & 8) != 0) == (h == HAND_MAIN))
        {
            return slot & 7;
        }
    }
    return 0;
}

void next()
{
    test.step++;
    test.frames = 0;
    test.sub    = 0;
}

void testStep()
{
    if (test.step < 0)
    {
        return;
    }
    test.frames++;
    const Contents c    = contents();
    const auto     wait = [](bool done, const char* what)
    {
        if (done)
        {
            return true;
        }
        if (test.frames > giveUp)
        {
            char line[96];
            q_snprintf(line, sizeof(line), "%s (timed out)", what);
            result(false, line);
            next();
        }
        return false;
    };
    switch (test.step)
    {
        case 0: // open
            st().cmdHeld = true;
            if (wait(st().open && st().fade >= 1.f && timescale::current() <= timeScale() + 0.001f,
                     "the menu open, time slowed"))
            {
                char line[96];
                q_snprintf(line,
                           sizeof(line),
                           "open, time at %.2f (vr_flat_holster_menu_timescale %.2f)",
                           timescale::current(),
                           vr_flat_holster_menu_timescale.value);
                result(true, line);
                next();
            }
            break;
        case 1: // every holster emptied, one DROP at a time
            if (test.frames == 1)
            {
                while (test.holster < holsterCount && c.holster[test.holster] == WID_FIST)
                {
                    test.holster++;
                }
                if (test.holster >= holsterCount)
                {
                    result(true, "every holster empty (DROP)");
                    next();
                    break;
                }
                char name[16];
                q_snprintf(name, sizeof(name), "h%d drop", test.holster);
                press(name);
            }
            else if (wait(c.holster[test.holster] == WID_FIST, "a holster's DROP"))
            {
                test.frames = 0; // (the next one)
            }
            break;
        case 2:
            result(c.hand[1] == WID_SHOTGUN && c.hand[0] == WID_NAILGUN,
                   "the script's weapons: the shotgun right, the nailgun left");
            press("h0 l");
            next();
            break;
        case 3:
            if (wait(c.holster[0] == WID_NAILGUN && c.hand[0] == WID_FIST,
                     "h0 L: the left hand's nailgun into the left shoulder"))
            {
                result(true, "h0 L: the left hand's nailgun into the left shoulder");
                next();
            }
            break;
        case 4:
            // The menu with a holster full, still for a moment (its thumbnails made, a few a frame): its picture, then h0 R.
            if (test.frames == 20)
            {
                Cbuf_AddText("screenshot\n");
            }
            if (test.frames == 40)
            {
                press("h0 r");
            }
            if (test.frames > 40 && wait(c.holster[0] == WID_SHOTGUN && c.hand[1] == WID_NAILGUN,
                                         "h0 R: the shoulder's nailgun and the right hand's shotgun traded"))
            {
                result(true, "h0 R: the shoulder's nailgun and the right hand's shotgun traded");
                press("swap");
                next();
            }
            break;
        case 5:
            if (wait(c.hand[0] == WID_NAILGUN && c.hand[1] == WID_FIST, "SWAP: the nailgun to the left hand"))
            {
                result(true, "SWAP: the nailgun to the left hand");
                press("h0 r");
                next();
            }
            break;
        case 6:
            if (wait(c.hand[1] == WID_SHOTGUN && c.holster[0] == WID_FIST,
                     "h0 R: the shotgun drawn into the empty right hand"))
            {
                result(true, "h0 R: the shotgun drawn into the empty right hand");
                // Both hands full: the weapon keys do nothing, a weapon walked over is left lying (QC prints its line).
                Cbuf_AddText("impulse 2; impulse 4; impulse 10; impulse 80\n");
                next();
            }
            break;
        case 7:
            // (Counted frames: the four impulses reach the server over the next frames.)
            if (test.frames >= 30)
            {
                result(c.hand[1] == WID_SHOTGUN && c.hand[0] == WID_NAILGUN, "2, 4 and the wheel's cycle change nothing");
                Cbuf_AddText("impulse 47\n"); // H (vr_flat_key_drop's impulse)
                next();
            }
            break;
        case 8:
            if (wait(c.hand[0] == WID_FIST, "H: the off (left) hand's nailgun dropped first"))
            {
                result(c.hand[1] == WID_SHOTGUN, "H: the off (left) hand's nailgun dropped first, the right's shotgun kept");
                Cbuf_AddText("impulse 47\n");
                next();
            }
            break;
        case 9:
            if (wait(c.hand[1] == WID_FIST, "H again: then the main (right) hand's shotgun"))
            {
                result(true, "H again: then the main (right) hand's shotgun");
                const int was = st().clicks;
                press("both drop");
                result(st().clicks == was, "DROP BOTH dim (does nothing) with both hands empty");
                Cbuf_AddText(
                    "impulse 154; wait; impulse 176\n"); // (the script's guns again: the shotgun right, the nailgun left)
                next();
            }
            break;
        case 10:
            // (Loaded as a pickup loads them: VR_FlatReload_CycleIn's clip.) The left hand's nailgun first: its UNLOAD greyed with
            // the nails full up (his words 2026-11-11), lit again with room for some, which go back (the rest stay in the gun).
            if (test.sub == 0)
            {
                if (wait(c.hand[1] == WID_SHOTGUN && c.hand[0] == WID_NAILGUN && c.clip[1] > 0 && c.clip[0] > 5,
                         "both hands full again, loaded"))
                {
                    result(!c.unloadFull[0] && !c.unloadFull[1], "UNLOAD lit with room in the reserve");
                    Cbuf_AddText("give n 200\n"); // (the nails' cap: VR_MaxAmmo)
                    test.sub    = 1;
                    test.frames = 0;
                }
            }
            else if (test.sub == 1)
            {
                if (wait(c.unloadFull[0] && cl.stats[STAT_NAILS] == 200, "the nails full up: the left hand's UNLOAD greyed"))
                {
                    const int was = st().clicks;
                    test.clip     = c.clip[0];
                    press("left unload");
                    result(st().clicks == was, "UNLOAD greyed (does nothing) with the nails full up");
                    result(!c.unloadFull[1], "the right hand's UNLOAD still lit (the shells not full)");
                    Cbuf_AddText("give n 195\n");
                    test.sub    = 2;
                    test.frames = 0;
                }
            }
            else if (test.sub == 2)
            {
                if (wait(!c.unloadFull[0] && cl.stats[STAT_NAILS] == 195,
                         "room for 5 nails: the left hand's UNLOAD lit again"))
                {
                    result(c.clip[0] == test.clip, "the greyed UNLOAD left the nailgun's clip as it was");
                    press("left unload");
                    test.sub    = 3;
                    test.frames = 0;
                }
            }
            else if (wait(cl.stats[STAT_NAILS] == 200, "the left hand's UNLOAD with room for 5"))
            {
                Con_Printf("flatholster_test: UNLOAD with room for 5: nails 195 -> %d, the nailgun's clip %d -> %d\n",
                           cl.stats[STAT_NAILS],
                           test.clip,
                           c.clip[0]);
                result(c.clip[0] == test.clip - 5,
                       "UNLOAD with room for 5: those went back, the rest stayed in the nailgun");
                // UNLOAD (82, 83): the right hand's shotgun's shells back into the reserve, then the left hand's DROP.
                test.shells = cl.stats[STAT_SHELLS];
                test.clip   = c.clip[1];
                press("right unload");
                next();
            }
            break;
        case 11:
            // (Two phases, one impulse a frame: the UNLOAD's result, then the left hand's DROP.)
            if (test.clip > 0)
            {
                if (wait(c.clip[1] == 0, "the right hand's UNLOAD"))
                {
                    Con_Printf("flatholster_test: UNLOAD: shells %d -> %d, the shotgun's clip %d -> %d\n",
                               test.shells,
                               cl.stats[STAT_SHELLS],
                               test.clip,
                               c.clip[1]);
                    result(cl.stats[STAT_SHELLS] == test.shells + test.clip,
                           "UNLOAD: the shotgun's shells back into the reserve");
                    const int was = st().clicks;
                    press("right unload");
                    result(st().clicks == was, "UNLOAD dim (does nothing) with the clip empty");
                    test.clip   = 0;
                    test.frames = 0;
                    press("left drop");
                }
            }
            else if (wait(c.hand[0] == WID_FIST, "the left hand's DROP"))
            {
                result(c.hand[1] == WID_SHOTGUN && c.clip[1] == 0,
                       "the left hand's DROP (the unloaded shotgun not reloaded)");
                Cbuf_AddText("impulse 176\n");
                next();
            }
            break;
        case 12:
            if (wait(c.hand[0] == WID_NAILGUN, "the nailgun in the left hand again"))
            {
                press("both drop");
                next();
            }
            break;
        case 13:
            // FLIP GRIP (his words 2026-11-13; impulses 84, 85): greyed with nothing held, lit with a sword (impulse 163: the main
            // hand's), a click turns the grip over (QVR_WPNFLAG_REVGRIP, as the eject button's), greyed again with a gun.
            if (test.sub == 0)
            {
                if (wait(c.hand[0] == WID_FIST && c.hand[1] == WID_FIST, "DROP BOTH: both hands empty"))
                {
                    result(true, "DROP BOTH: both hands empty");
                    result(!c.flippable[0] && !c.flippable[1], "FLIP GRIP greyed with empty hands");
                    result(!ZA_STRCMP(notectx::weaponName(WID_SWORD, 3072), "dagger") &&
                               !ZA_STRCMP(notectx::weaponName(WID_SWORD, 0), "sword"),
                           "the menu names a dagger (a sword of kind 12) 'dagger', a plain sword 'sword'");
                    Cbuf_AddText("impulse 163\n");
                    test.sub    = 1;
                    test.frames = 0;
                }
            }
            else if (test.sub == 1)
            {
                if (wait(c.hand[1] == WID_SWORD && c.flippable[1], "a sword in the right hand: its FLIP GRIP lit"))
                {
                    result(!c.flippable[0], "the left hand's FLIP GRIP still greyed");
                    result((c.flags[1] & 8192) == 0, "the sword starts with the normal grip");
                    press("right flip");
                    test.sub    = 2;
                    test.frames = 0;
                }
            }
            else if (test.sub == 2)
            {
                if (wait((c.flags[1] & 8192) != 0, "FLIP GRIP: the sword's grip reversed"))
                {
                    result(true, "FLIP GRIP: the sword's grip reversed");
                    press("right flip");
                    test.sub    = 3;
                    test.frames = 0;
                }
            }
            else if (test.sub == 3)
            {
                if (wait((c.flags[1] & 8192) == 0, "FLIP GRIP again: the grip back to normal"))
                {
                    result(true, "FLIP GRIP again: the grip back to normal");
                    Cbuf_AddText("impulse 154\n");
                    test.sub    = 4;
                    test.frames = 0;
                }
            }
            else if (test.sub == 4)
            {
                if (wait(c.hand[1] == WID_SHOTGUN, "the shotgun in the right hand"))
                {
                    const int was = st().clicks;
                    result(!c.flippable[1], "FLIP GRIP greyed with a gun");
                    press("right flip");
                    result(st().clicks == was, "FLIP GRIP greyed (does nothing) with a gun");
                    // A dagger in a holster (his note 2026-11-13: still "sword" there): the left shoulder's, stat slot 0,
                    // whose drawn holster index is another (the hips' first): its slot's label must read its own flags.
                    const progs::ServerVm vm;
                    if (edict_t* pl = progs::localPlayer())
                    {
                        const auto& f   = progs::fields();
                        test.daggerSlot = 0;
                        test.slotWas[0] = progs::fieldFloatOr(pl, f.holsterweapon0, 0.f);
                        test.slotWas[1] = progs::fieldFloatOr(pl, f.holsterweaponflags0, 0.f);
                        progs::setFieldFloat(pl, f.holsterweapon0, static_cast<float>(WID_SWORD));
                        progs::setFieldFloat(pl, f.holsterweaponflags0, 3072.f); // (kind 12: the dagger)
                    }
                    test.sub    = 5;
                    test.frames = 0;
                }
            }
            else if (test.sub == 5)
            {
                if (wait(c.holster[0] == WID_SWORD && c.holsterFlags[0] == 3072, "a dagger in the left shoulder holster"))
                {
                    char line[160];
                    q_snprintf(line,
                               sizeof(line),
                               "a holstered dagger's slot reads '%s' (the hands' 'sword' fix, now the holsters')",
                               holsterSlotName(c, 0));
                    result(!ZA_STRCMP(holsterSlotName(c, 0), "dagger"), line);
                    const progs::ServerVm vm;
                    if (edict_t* pl = progs::localPlayer())
                    {
                        const auto& f = progs::fields();
                        progs::setFieldFloat(pl, f.holsterweapon0, test.slotWas[0]);
                        progs::setFieldFloat(pl, f.holsterweaponflags0, test.slotWas[1]);
                    }
                    test.sub    = 6;
                    test.frames = 0;
                }
            }
            else if (wait(c.holster[0] == static_cast<int>(test.slotWas[0]), "the left shoulder holster as it was"))
            {
                next();
            }
            break;
        // Drag and drop (his words 2026-11-13), the left button held from one slot to another: the right hand's shotgun to the
        // right shoulder and back, the hands swapped, both guns into holsters, holster to holster (a swap, then a move into an
        // empty one), a drop on nothing, on its own slot and a drag from an empty holster doing nothing, the places a weapon
        // too big for a holster (or a carrying hand) may not go greyed; at the end the shotgun in the right hand again.
        case 14:
        {
            const auto sub = [](int n)
            {
                test.sub    = n;
                test.frames = 0;
            };
            const glm::vec2 nothing{300.f, 226.f}; // (under the hands' buttons: no slot, no button)
            switch (test.sub)
            {
                case 0:
                    if (test.frames == 1)
                    {
                        Cbuf_AddText("impulse 176\n"); // (the nailgun in the left hand)
                    }
                    if (wait(c.hand[0] == WID_NAILGUN && c.hand[1] == WID_SHOTGUN && c.holster[1] == WID_FIST,
                             "drag: the nailgun left, the shotgun right"))
                    {
                        sub(1);
                    }
                    break;
                case 1:
                    if (dragged(handSlot(1), slotMid(1), true))
                    {
                        result(test.dragSeen == handSlot(1) && test.hoverValid,
                               "drag: the right hand's shotgun picked up, the right shoulder lit under it");
                        sub(2);
                    }
                    break;
                case 2:
                    if (wait(c.holster[1] == WID_SHOTGUN && c.hand[1] == WID_FIST,
                             "drag: the right hand's shotgun into the right shoulder"))
                    {
                        result(st().drops == test.dropsWas + 1,
                               "drag: the right hand's shotgun into the right shoulder (hand -> holster)");
                        sub(3);
                    }
                    break;
                case 3:
                    if (dragged(1, slotMid(handSlot(1))))
                    {
                        sub(4);
                    }
                    break;
                case 4:
                    if (wait(c.hand[1] == WID_SHOTGUN && c.holster[1] == WID_FIST,
                             "drag: the shoulder's shotgun back into the right hand"))
                    {
                        result(true, "drag: the shoulder's shotgun back into the right hand (holster -> hand)");
                        sub(5);
                    }
                    break;
                case 5:
                    if (dragged(handSlot(0), slotMid(handSlot(1))))
                    {
                        result(test.hoverValid, "drag: the other hand lit under the left hand's nailgun");
                        sub(6);
                    }
                    break;
                case 6:
                    if (wait(c.hand[0] == WID_SHOTGUN && c.hand[1] == WID_NAILGUN, "drag: the hands swapped"))
                    {
                        result(true, "drag: left hand onto the right hand swaps them (hand <-> hand)");
                        sub(7);
                    }
                    break;
                case 7:
                    if (dragged(handSlot(0), slotMid(2)))
                    {
                        sub(8);
                    }
                    break;
                case 8:
                    if (wait(c.holster[2] == WID_SHOTGUN && c.hand[0] == WID_FIST,
                             "drag: the left hand's shotgun into the left hip"))
                    {
                        sub(9);
                    }
                    break;
                case 9:
                    if (dragged(handSlot(1), slotMid(3)))
                    {
                        sub(10);
                    }
                    break;
                case 10:
                    if (wait(c.holster[3] == WID_NAILGUN && c.hand[1] == WID_FIST,
                             "drag: the right hand's nailgun into the right hip"))
                    {
                        result(true, "drag: both hands' guns into the hips");
                        sub(11);
                    }
                    break;
                case 11:
                    if (dragged(2, slotMid(3)))
                    {
                        result(test.hoverValid, "drag: a full holster lit under another holster's gun");
                        sub(12);
                    }
                    break;
                case 12:
                    if (wait(c.holster[2] == WID_NAILGUN && c.holster[3] == WID_SHOTGUN, "drag: the hips' guns swapped"))
                    {
                        result(true,
                               "drag: the left hip's shotgun onto the right hip's nailgun swaps them (holster <-> holster)");
                        sub(13);
                    }
                    break;
                case 13:
                    if (dragged(3, slotMid(5)))
                    {
                        sub(14);
                    }
                    break;
                case 14:
                    if (wait(c.holster[5] == WID_SHOTGUN && c.holster[3] == WID_FIST,
                             "drag: the shotgun moved into the empty right chest"))
                    {
                        result(true,
                               "drag: the right hip's shotgun moved into the empty right chest (holster -> empty holster)");
                        sub(15);
                    }
                    break;
                case 15:
                    if (dragged(5, nothing))
                    {
                        result(test.dragSeen == 5 && !test.hoverValid && st().dragFrom < 0 &&
                                   st().drops == test.dropsWas && c.holster[5] == WID_SHOTGUN,
                               "drag: let go on nothing cancels (the shotgun stays in the right chest)");
                        sub(16);
                    }
                    break;
                case 16:
                    if (dragged(5, slotMid(5)))
                    {
                        result(!test.hoverValid && st().drops == test.dropsWas && c.holster[5] == WID_SHOTGUN,
                               "drag: let go on its own slot cancels");
                        sub(17);
                    }
                    break;
                case 17:
                    if (dragged(3, slotMid(1)))
                    {
                        result(test.dragSeen < 0 && st().drops == test.dropsWas, "drag: an empty holster picks nothing up");
                        // The rules a drag reads (the buttons'): a weapon too big for a holster (QC WeaponIdToHolsterable's
                        // stat bit) greys every holster and leaves the other hand lit; a hand carrying a prop greys itself.
                        result(!c.tooBig[0] && !c.tooBig[1], "drag: the guns' too-big-for-a-holster bits clear");
                        Contents big    = c;
                        big.hand[1]     = WID_SWORD;
                        big.tooBig[1]   = true;
                        bool anyHolster = false;
                        for (int i = 0; i < holsterCount; i++)
                        {
                            anyHolster = anyHolster || dropValid(handSlot(1), i, big);
                        }
                        result(!anyHolster && dropValid(handSlot(1), handSlot(0), big),
                               "drag: a weapon too big for a holster: every holster greyed, the other hand lit");
                        Contents carrying = c;
                        carrying.carry[1] = 1;
                        result(!dropValid(5, handSlot(1), carrying) && dropValid(5, handSlot(0), carrying),
                               "drag: a hand carrying a prop greyed under a holster's gun");
                        // (flatfix5) The carried prop itself picked up: the other hand lit, every holster greyed; one
                        // thing in both hands not picked up (swapOk's).
                        bool propHolster = false;
                        for (int i = 0; i < holsterCount; i++)
                        {
                            propHolster = propHolster || dropValid(handSlot(1), i, carrying);
                        }
                        Contents both = carrying;
                        both.carry[0] = 1;
                        result(draggable(handSlot(1), carrying) && dropValid(handSlot(1), handSlot(0), carrying) &&
                                   !propHolster && !draggable(handSlot(1), both),
                               "drag: a carried prop picked up, the other hand lit, the holsters greyed (not one thing in both hands)");
                        sub(18);
                    }
                    break;
                case 18:
                    if (dragged(5, slotMid(handSlot(1))))
                    {
                        sub(19);
                    }
                    break;
                default:
                    if (wait(c.hand[1] == WID_SHOTGUN && c.holster[5] == WID_FIST,
                             "drag: the chest's shotgun into the empty right hand"))
                    {
                        result(true, "drag: the chest's shotgun into the empty right hand");
                        next();
                    }
                    break;
            }
            break;
        }
        // vr_flat_holster_menu_mode 0 (the test's): letting go of the key clicks the button under the cursor.
        case 15:
            if (wait(c.hand[1] == WID_SHOTGUN, "the shotgun in the right hand again"))
            {
                pointAt({240.f, 124.f}); // (the right chest's slot: no button)
                test.clicks  = st().clicks;
                st().cmdHeld = false;
                next();
            }
            break;
        case 16:
            if (wait(!st().open, "let go over no button: closed"))
            {
                result(st().clicks == test.clicks && c.hand[1] == WID_SHOTGUN && c.holster[1] == WID_FIST,
                       "let go over no button: just closed");
                st().cmdHeld = true;
                next();
            }
            break;
        case 17:
            if (wait(st().open, "held again: open"))
            {
                int dx = 0, dy = 0;
                if (countsTo("h1 r", dx, dy))
                {
                    (void)mouse(dx, dy); // (only pointed at: no click)
                }
                st().cmdHeld = false;
                next();
            }
            break;
        case 18:
            if (wait(c.holster[1] == WID_SHOTGUN && c.hand[1] == WID_FIST,
                     "let go over h1 R: the right hand's shotgun into the right shoulder"))
            {
                result(!st().open, "let go over h1 R: the right hand's shotgun into the right shoulder, the menu closed");
                Cvar_SetValueQuick(&vr_flat_holster_menu_mode, 1.f);
                st().cmdHeld = true; // (a press: it opens)
                next();
            }
            break;
        // vr_flat_holster_menu_mode 1: a press opens it, as many clicks as wanted, the next press closes it.
        case 19:
            st().cmdHeld = false;
            if (test.frames >= 5 && wait(st().open, "toggle: a press opens it"))
            {
                result(true, "toggle: a press opens it, letting go keeps it open");
                press("h1 r");
                next();
            }
            break;
        case 20:
            if (wait(c.hand[1] == WID_SHOTGUN && c.holster[1] == WID_FIST, "toggle: click 1 (h1 R)"))
            {
                result(st().open, "toggle: click 1 (h1 R: the shotgun drawn), still open");
                press("swap");
                next();
            }
            break;
        case 21:
            if (wait(c.hand[0] == WID_SHOTGUN && c.hand[1] == WID_FIST, "toggle: click 2 (SWAP)"))
            {
                result(st().open, "toggle: click 2 (SWAP), still open");
                press("left drop");
                next();
            }
            break;
        case 22:
            if (wait(c.hand[0] == WID_FIST, "toggle: click 3 (the left hand's DROP)"))
            {
                result(st().open, "toggle: click 3 (the left hand's DROP), still open");
                st().cmdHeld = true; // (the next press)
                next();
            }
            break;
        case 23:
            st().cmdHeld = false; // (let go a few frames before the press that opens it again)
            if (test.frames >= 3 && wait(!st().open, "toggle: the next press closes it"))
            {
                result(true, "toggle: the next press closes it");
                st().cmdHeld = true;
                next();
            }
            break;
        case 24:
            st().cmdHeld = false;
            if (wait(st().open, "toggle: opened again"))
            {
                (void)escape();
                next();
            }
            break;
        case 25:
            // (Counted frames: it must stay shut, not open again on the next frame.)
            if (test.frames >= 10)
            {
                result(!st().open && !st().toggled, "toggle: Esc closes it");
                Cvar_SetValueQuick(&vr_flat_holster_menu_mode, test.mode);
                next();
            }
            break;
        case 26:
            if (wait(!shown() && timescale::current() >= 1.f, "the menu closed, time back at 1"))
            {
                result(true, "the menu closed, time back at 1");
                Cbuf_AddText("give r 3; give m 2\n");
                next();
            }
            break;
        // flatmenu3: the back pouch's buttons (the weapon wheel's BACK POUCH: take, swap, put back), both hands empty.
        case 27:
            if (test.frames == 2)
            {
                st().cmdHeld = true;
            }
            if (wait(st().open && cl.stats[STAT_ROCKETS] == 3 && cl.stats[protocol::STAT_QVR_AMMOMULTI] == 2 &&
                         test.frames > 4,
                     "the pouch filled (3 rockets, 2 multi-rockets), the menu open"))
            {
                const auto on = [&c](const char* name)
                {
                    const Button* b = nullptr;
                    for (const Button& x : st().buttons)
                    {
                        b = !q_strcasecmp(x.name, name) ? &x : b;
                    }
                    return b && enabled(*b, c);
                };
                result(pouchOn() && on("pouch g l") && on("pouch g r") && on("pouch c l") && on("pouch c r"),
                       "the pouch's GRENADE and CLUSTER buttons lit for both hands");
                press("pouch g r");
                next();
            }
            break;
        case 28:
            if (wait(c.gren[1] == 1, "the right hand's GRENADE: a grenade in the right hand"))
            {
                result(cl.stats[STAT_ROCKETS] == 2,
                       va("the right hand's GRENADE: a grenade in the hand, %d rockets left", cl.stats[STAT_ROCKETS]));
                press("pouch c r");
                next();
            }
            break;
        case 29:
            if (wait(c.gren[1] == 2, "the right hand's CLUSTER: swapped for a multi-grenade"))
            {
                result(cl.stats[STAT_ROCKETS] == 3 && cl.stats[protocol::STAT_QVR_AMMOMULTI] == 1,
                       va("CLUSTER swaps it: the rocket back (%d), a multi-rocket out (%d)",
                          cl.stats[STAT_ROCKETS],
                          cl.stats[protocol::STAT_QVR_AMMOMULTI]));
                press("pouch c r");
                next();
            }
            break;
        case 30:
            if (wait(c.gren[1] == 0 && cl.stats[protocol::STAT_QVR_AMMOMULTI] == 2, "CLUSTER again: put back"))
            {
                result(true, "CLUSTER again puts it back (2 multi-rockets, the hand empty)");
                pointAt({256.f, 30.f}); // (off the buttons: letting go clicks nothing)
                st().cmdHeld = false;
                next();
            }
            break;
        case 31:
            if (wait(!shown(), "the menu closed"))
            {
                // TAB (flatmenu3: the menu's key beside MMB) held: the menu with the level bar; its old bind (+showscores) not run.
                Cbuf_AddText("vr_mock_key TAB down\n");
                next();
            }
            break;
        case 32:
            if (wait(st().open && test.frames > 6, "TAB held: the menu open"))
            {
                makeLevelBar();
                const bool kills = levelBarText.count > 0 && !q_strcasecmp(levelBarText.labels[0], "KILLS");
                result(flatplay::keyIs(vr_flat_key_holster_menu, K_TAB) && !Sbar_ShowingScores() && levelBarShown() &&
                           kills && levelBarText.title[0],
                       va("TAB held: the menu open, the level bar \"%s\" (%d items, first %s), no scoreboard",
                          levelBarText.title,
                          levelBarText.count,
                          levelBarText.count > 0 ? levelBarText.labels[0] : "none"));
                const float H = static_cast<float>(vid.height), barTop = H * 0.98f - levelBarH * st().scale;
                result(st().screen.y + st().screen.w <= barTop - levelBarGap * st().scale * 0.5f && st().screen.y > 0.f,
                       va("the menu (%.0f .. %.0f) above the level bar (%.0f .. %.0f), all on the window (%.0f high)",
                          st().screen.y,
                          st().screen.y + st().screen.w,
                          barTop,
                          H * 0.98f,
                          H));
                next();
            }
            break;
        case 33:
            if (test.frames == 4)
            {
                Cbuf_AddText("screenshot\n"); // (his review: the menu on TAB with the bar)
            }
            if (test.frames >= 8)
            {
                Cbuf_AddText("vr_mock_key TAB up\n");
                next();
            }
            break;
        case 34:
            if (wait(!st().open, "TAB let go: the menu closed"))
            {
                result(!Sbar_ShowingScores(), "TAB let go: the menu closed, no scoreboard");
                next();
            }
            break;
        // flatmenu4 (his words 2026-11-28): the pouch's rows as wide as the hands' panels; a grenade in each hand; SWAP
        // and UNLOAD with held grenades; GRENADE / CLUSTER dragged onto a hand and a held one dragged back; each hand's
        // fire button throwing its own; a carried health box's preview and SWAP.
        case 35:
            if (test.frames == 2)
            {
                st().cmdHeld = true;
            }
            if (wait(st().open && test.frames > 4, "the menu open again"))
            {
                bool fits = true;
                for (int kind = 0; kind < 2; kind++)
                {
                    const Button* l = nullptr;
                    const Button* r = nullptr;
                    for (const Button& x : st().buttons)
                    {
                        l = x.act == Act::PouchLeft && x.index == kind ? &x : l;
                        r = x.act == Act::PouchRight && x.index == kind ? &x : r;
                    }
                    const glm::vec4 s = pouchSlotRect(kind), hr = handRect[kind];
                    fits = fits && l && r && l->rect.x == hr.x && r->rect.x + r->rect.z == hr.x + hr.z &&
                           s.x > l->rect.x + l->rect.z && s.x + s.z < r->rect.x;
                }
                result(fits,
                       va("the pouch's [L][GRENADE][R] and [L][CLUSTER][R] as wide as LEFT HAND and RIGHT HAND (%.0f, slot %.0f)",
                          handRect[0].z,
                          pouchSlotW));
                press("pouch g l");
                next();
            }
            break;
        case 36:
            if (wait(c.gren[0] == 1, "the left hand's GRENADE: a grenade in the left hand"))
            {
                press("pouch c r");
                next();
            }
            break;
        case 37:
            if (wait(c.gren[0] == 1 && c.gren[1] == 2 && grenPhase(HAND_OFF) == 2 && grenPhase(HAND_MAIN) == 2,
                     "the right hand's CLUSTER while the left holds a grenade: one in each hand"))
            {
                test.sub++; // (frames since: the drawn image lags a frame or two)
                if (test.sub == 4)
                {
                    Cbuf_AddText("screenshot\n"); // (his review: the pouch's rows, a grenade in each hand)
                }
                if (test.sub >= 10)
                {
                    result(cl.stats[STAT_ROCKETS] == 2 && cl.stats[protocol::STAT_QVR_AMMOMULTI] == 1,
                           va("a grenade in the left hand and a cluster in the right, each held (%d rockets, %d multi-rockets left)",
                              cl.stats[STAT_ROCKETS],
                              cl.stats[protocol::STAT_QVR_AMMOMULTI]));
                    result(enabled(Button{Act::Swap, 0, {}, {}}, c) && enabled(Button{Act::Unload, 0, {}, {}}, c),
                           "SWAP and the left hand's UNLOAD lit with the grenades held");
                    press("swap");
                    next();
                }
            }
            break;
        case 38:
            if (wait(c.gren[0] == 2 && c.gren[1] == 1 && grenPhase(HAND_OFF) == 2 && grenPhase(HAND_MAIN) == 2,
                     "SWAP: the cluster to the left hand, the grenade to the right"))
            {
                result(true, "SWAP with a grenade in each hand: the cluster now left, the grenade right, both still held");
                press("left unload");
                next();
            }
            break;
        case 39:
            if (wait(c.gren[0] == 0 && cl.stats[protocol::STAT_QVR_AMMOMULTI] == 2,
                     "UNLOAD: the left hand's cluster back in the pouch"))
            {
                result(c.gren[1] == 1,
                       "UNLOAD with a held cluster puts it back (2 multi-rockets), the right hand's grenade kept");
                next();
            }
            break;
        case 40:
            if (dragged(pouchSlot(1), slotMid(handSlot(0))))
            {
                result(test.dragSeen == pouchSlot(1) && test.hoverValid, "CLUSTER picked up, LEFT HAND lit under it");
                next();
            }
            break;
        case 41:
            if (wait(c.gren[0] == 2 && cl.stats[protocol::STAT_QVR_AMMOMULTI] == 1,
                     "CLUSTER dragged onto LEFT HAND: a cluster in it"))
            {
                result(true, "CLUSTER dragged onto LEFT HAND: a cluster in it (1 multi-rocket left)");
                next();
            }
            break;
        case 42:
            if (dragged(handSlot(0), slotMid(pouchSlot(1))))
            {
                result(test.dragSeen == handSlot(0) && test.hoverValid,
                       "the left hand's cluster picked up, the pouch lit under it");
                next();
            }
            break;
        case 43:
            if (wait(c.gren[0] == 0 && cl.stats[protocol::STAT_QVR_AMMOMULTI] == 2,
                     "the held cluster dragged onto the pouch: put back"))
            {
                result(true, "the held cluster dragged back onto the pouch: put back (2 multi-rockets)");
                press("pouch g l");
                next();
            }
            break;
        case 44:
            if (wait(c.gren[0] == 1 && c.gren[1] == 1 && grenPhase(HAND_OFF) == 2, "a grenade in each hand again"))
            {
                test.shells = cl.stats[STAT_ROCKETS];
                pointAt({256.f, 30.f}); // (off the buttons: letting go clicks nothing)
                st().cmdHeld = false;
                next();
            }
            break;
        case 45: // each hand's fire button: a press arms its grenade, the next held winds it up, let go throws it
            if (test.frames == 6)
            {
                Cbuf_AddText("+attack; +offhandattack\n");
            }
            else if (test.frames == 10)
            {
                Cbuf_AddText("-attack; -offhandattack\n");
            }
            else if (test.frames == 16)
            {
                Cbuf_AddText("+attack; +offhandattack\n");
            }
            else if (test.frames == 50)
            {
                Cbuf_AddText("-attack; -offhandattack\n");
            }
            if (test.frames > 50 &&
                wait(c.gren[0] == 0 && c.gren[1] == 0 && grenPhase(HAND_OFF) == 0 && grenPhase(HAND_MAIN) == 0,
                     "each hand's fire button: both grenades armed and thrown"))
            {
                result(cl.stats[STAT_ROCKETS] == test.shells,
                       va("LMB threw the right hand's grenade and RMB the left's (both hands empty, %d rockets: none back)",
                          cl.stats[STAT_ROCKETS]));
                // (A health box put into the empty main hand: QC vr_impulse_test.qc's spawn, kind 100.)
                Cbuf_AddText("vr_test_spawn 100; vr_test_spawn_hold 1; impulse 241; wait; vr_test_spawn_hold 0\n");
                next();
            }
            break;
        case 46: // a carried health box (a .bsp model): its preview in the hand's panel, and SWAP
            if (test.frames > 2 && wait((c.carry[0] != 0) != (c.carry[1] != 0), "the health box force-grabbed into a hand"))
            {
                st().cmdHeld = true;
                next();
            }
            break;
        case 47:
            if (wait(st().open && test.frames > 6, "the menu open with the health box"))
            {
                const int   h     = c.carry[1] ? 1 : 0;
                const char* name  = "";
                const char* model = "";
                carriedLook(c, h, name, model);
                test.sub++;
                if (test.sub == 4)
                {
                    Cbuf_AddText("screenshot\n"); // (his review: the health box's preview)
                }
                if (test.sub < 10)
                {
                    break;
                }
                result(!q_strcasecmp(name, "health") && model[0] && toolgun::icons::get(model, 0, true),
                       va("the %s hand's panel: \"%s\" with its preview (%s)", h ? "right" : "left", name, model));
                test.propHand = h;
                press("swap");
                next();
            }
            break;
        case 48:
            // (And the swap's drawing over: a drag's swap while it runs would be no second swap, flatswap::press.)
            if (wait(c.carry[1 - test.propHand] != 0 && c.carry[test.propHand] == 0 && !flatswap::busy(),
                     "SWAP: the health box to the other hand"))
            {
                result(true,
                       va("SWAP: the health box from the %s hand to the %s",
                          test.propHand ? "right" : "left",
                          test.propHand ? "left" : "right"));
                next();
            }
            break;
        case 49: // (flatfix5, his words 2026-11-29) the health box dragged back onto the hand it came from
            if (dragged(handSlot(1 - test.propHand), slotMid(handSlot(test.propHand))))
            {
                result(test.dragSeen == handSlot(1 - test.propHand) && test.hoverValid,
                       "drag: the carried health box picked up, the other hand lit under it");
                next();
            }
            break;
        case 50:
            if (wait(c.carry[test.propHand] != 0 && c.carry[1 - test.propHand] == 0,
                     "drag: the health box onto the other hand"))
            {
                result(st().drops == test.dropsWas + 1,
                       va("drag: the health box from the %s hand back to the %s (hand -> hand)",
                          test.propHand ? "left" : "right",
                          test.propHand ? "right" : "left"));
                next();
            }
            break;
        case 51:
            if (wait(!flatswap::busy(), "the hands back after the drag"))
            {
                Cbuf_AddText(test.propHand ? "vr_lighter_take off\n" : "vr_lighter_take main\n");
                next();
            }
            break;
        case 52:
            if (wait(c.lighterHand == 1 - test.propHand && test.frames > 8, "the lighter in the other hand"))
            {
                const int         h     = c.lighterHand;
                const HolsterSlot light = flatholster::handSlot(h);
                if (test.dphase == 0)
                {
                    result(!q_strcasecmp(light.name, "lighter") && toolgun::icons::get(light.model, 0, true) &&
                               canDrop(h) && !canFlip(h) && !canUnload(h),
                           "lighter preview and hand actions");
                }
                if (dragged(handSlot(h), slotMid(handSlot(test.propHand))))
                {
                    next();
                }
            }
            break;
        case 53:
            if (wait(!flatswap::busy() && c.lighterHand == test.propHand && c.carry[1 - test.propHand] != 0,
                     "the lighter and health box traded hands"))
            {
                result(test.hoverValid && st().drops == test.dropsWas + 1, "drag: lighter onto a carried prop");
                press("both drop");
                next();
            }
            break;
        case 54:
            if (wait(!lighter::flatChanging() && c.lighterHand < 0 && !c.carry[0] && !c.carry[1],
                     "the lighter stowed and health box dropped"))
            {
                result(!swapOk(c), "DROP BOTH stows the lighter and drops the carried prop");
                pointAt({256.f, 30.f});
                st().cmdHeld = false;
                next();
            }
            break;
        default:
            test.tally.verdict("flatholster_test");
            test.step = -1;
            break;
    }
}

void flatholsterTest_f()
{
    test      = FlatholsterTest{};
    test.step = 0;
    test.mode = vr_flat_holster_menu_mode.value;
    Cvar_SetValueQuick(&vr_flat_holster_menu_mode, 0.f);
    Con_Printf("flatholster_test: started\n");
}

void hold_f()
{
    st().cmdHeld = true;
}

void release_f()
{
    st().cmdHeld = false;
}

void dump_f()
{
    layOut();
    const Contents c = contents();
    Con_Printf("flat holsters: vr_flat_holsters %g, menu %s (fade %.2f), cursor %.0f %.0f, %d clicks, time scale %.2f\n",
               vr_flat_holsters.value,
               st().open ? "open" : "closed",
               st().fade,
               st().cursor.x,
               st().cursor.y,
               st().clicks,
               timescale::current());
    for (int i = 0; i < holsterCount; i++)
    {
        Con_Printf("  holster %d (%s): %s\n", i, places[i].title, c.holster[i] != WID_FIST ? holsterSlotName(c, i) : "empty");
    }
    // (named as the menu names them: by kind or by model)
    Con_Printf("  left hand: %s%s, right hand: %s%s\n",
               c.lighterHand == 0 || c.carry[0] ? flatholster::handSlot(0).name
                                                : notectx::weaponName(c.hand[0], c.flags[0], modelName(c.handModel[0])),
               c.carry[0] ? " (carries)" : "",
               c.lighterHand == 1 || c.carry[1] ? flatholster::handSlot(1).name
                                                : notectx::weaponName(c.hand[1], c.flags[1], modelName(c.handModel[1])),
               c.carry[1] ? " (carries)" : "");
    for (const Button& b : st().buttons)
    {
        Con_Printf("  button \"%s\" at %.0f %.0f %.0f x %.0f: %s, impulse %d\n",
                   b.name,
                   b.rect.x,
                   b.rect.y,
                   b.rect.z,
                   b.rect.w,
                   enabled(b, c) ? "on" : "off",
                   impulseOf(b));
    }
    makeLevelBar();
    Con_Printf("  level bar (%s): \"%s\"", levelBarShown() ? "shown" : "off", levelBarText.title);
    for (int i = 0; i < levelBarText.count; i++)
    {
        Con_Printf("%s %s %s", i ? "," : "", levelBarText.labels[i], levelBarText.values[i]);
    }
    Con_Printf("\n");
    const toolgun::icons::MeshStats ms = toolgun::icons::lastMeshStats();
    Con_Printf(
        "  body preview: %s, made %d times, kept %d frames (moved under %.2f px), last moved %.3f px, %d triangles into "
        "%d x %d\n",
        bodyPreview().ok ? "shown" : "none",
        bodyPreview().made,
        bodyPreview().kept,
        keepPixels,
        bodyPreview().moved,
        ms.triangles,
        ms.width,
        ms.height);
}

} // namespace

void init()
{
    Cmd_AddCommand("+flatholsters", hold_f); // the wheel's button held, the console's way (a bind or a script)
    Cmd_AddCommand("-flatholsters", release_f);
    Cmd_AddCommand("vr_flat_holster_menu_dump", dump_f);
    Cmd_AddCommand("vr_flatholster_test", flatholsterTest_f);
}

} // namespace qvr::flatholster
