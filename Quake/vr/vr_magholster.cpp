// vr_magholster.cpp -- see vr_magholster.hpp.

#include "vr_framestep.hpp"
#include "vr_magholster.hpp"
#include "vr_player_fields.hpp"
#include "cvar_type.h"
#include "keys_seat.h"
#include "vr_seat.hpp"
#include "vr_serverrules.hpp"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "world.h"
#include "keys.h"
#include "host.h"
#include "vr_backend.hpp"
#include "vr_hands.hpp"

#include "vr_body.hpp"
#include "vr_cellcord.hpp"
#include "vr_client.hpp"
#include "vr_coil.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_holster.hpp"
#include "cvars/vr_cvars_magholster.hpp"
#include "vr_gfx.hpp"
#include "vr_lines.hpp"
#include "vr_mem.hpp"
#include "vr_menu.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_trace_client.hpp"
#include "vr_throw.hpp"
#include "vr_gravity.hpp"
#include "vr_mag_return.hpp"
#include "vr_weight.hpp"
#include "vr_input.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_misc_m.hpp"
#include "q_sound.h"
#include <glm/gtc/quaternion.hpp>
#include "vr_units.hpp"
#include "vr_verlet.hpp"
#include "vr_view.hpp"
#include "vr_entlists.hpp"

#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_host.h"


namespace qvr::magholster
{
namespace
{

constexpr int   numSlots        = protocol::numHolsters;
constexpr float lanyardLength   = 0.11f;  // metres of chain hanging off the bound weapon
constexpr float stubLength      = 0.045f; // and off its holster while it is away
constexpr float tetherSlack     = 0.01f;  // the tether's length over the straight line, a share of it
constexpr float tetherExtra     = 0.12f;  // metres more close by (its sag in a hand), none from tetherTautAt on
constexpr float tetherTautAt    = 2.f;    // metres
constexpr float mostLinks       = 600.f;  // a tether's links grow when this many (vr_coil.cpp: 640) would not reach
constexpr int   limitRounds     = 3;      // verlet::limitPieces' rounds a step (vr_magholster_chain_limit)
constexpr int   minTetherPieces = 10;     // the simulated tether's fewest pieces (vr_coil.cpp's chain: 12 springs)
const glm::vec3 keyLight        = glm::normalize(glm::vec3{0.3f, 0.2f, 1.f});
const glm::vec3 down{0.f, 0.f, -1.f};

// The bind button's presses and releases taken from the game, and what is still to tell the QC.
struct Input
{
    bool     stickTaken[2]{};
    bool     faceTaken[2]{};
    int      pending{0};
    unsigned recallSerial{};
    int      presses{0}; // bind presses taken (bindPresses: the tests)
};
enum class Where
{
    None,    // not seen (another player's hand, a holster not drawn, not sent)
    Holster, // in a holster (its own or another), drawn
    Hand,    // in a hand
    World    // lying about, flying back
};

[[nodiscard]] const char* whereName(Where w)
{
    switch (w)
    {
        case Where::Holster:
            return "holstered";
        case Where::Hand:
            return "held";
        case Where::World:
            return "away";
        default:
            return "unseen";
    }
}

// The chains of each holster's binding, and the draw's (built once a frame, uploaded once, drawn in both eyes).
enum Chain : int
{
    Lanyard,
    Stub,
    Tether,
    ChainCount
};

// The tether as a chain of points (vr_verlet.hpp, the grappling hook rope's own steps),
// pinned at the holster and the weapon, lying on and wrapping round the world (client-side only); its links drawn along
// it (coil::Cord::shape).
struct TetherSim
{
    za::Vector<glm::vec3> p, prev; // its points, and last step's (Verlet)
    float                 lastDt{0.f};
    double                time{-1.0}; // vr_gametime of its last step
    glm::vec3             lastHome{0.f};
    glm::vec3 lastSpaceOrigin{0.f}; // the play space last step (hands::State::spaceOrigin, turnYaw): the stick's moves
    float     lastSpaceYaw{0.f};
    za::Vector<char>      touching;    // each point left lying on or stopped by the world last step (not carried)
    float                 length{0.f}; // its length this step, units
    za::Vector<glm::vec3> logged[2];   // vr_magholster_chain_log: its points in the play space the last two steps
    int                   loggedSteps{0};
    int                   traces{0}; // the last step's world traces
    float                 ms{0.f};   // its steps' time, eased (vr_magholster_info)
};

struct Slot
{
    int        uid{0};
    Where      where{Where::None};
    int        holster{-1}; // where == Holster: which
    int        hand{-1};    // where == Hand: which
    int        entity{0};   // where == World: the client entity (kept to find it again at once)
    glm::vec3  gun{0.f};
    glm::vec3  home{0.f};  // the chains' end at the holster (view::holsterPoint)
    glm::vec3  reach{0.f}; // the holster's reach point (body::holsterPositions: where the hand goes, where it flies to)
    glm::vec3  lastRel{0.f};     // the weapon's point off its holster last frame
    float      lastTurnYaw{0.f}; // and the play space's turn then (hands::State::turnYaw)
    coil::Cord cords[ChainCount];
    gfx::TubeBatch batch[ChainCount];
    int            sides[ChainCount]{};
    gfx::TubeBatch tail; // the tether past vr_magholster_chain_lod along it: a plain thin line on to the weapon
    TetherSim      sim;
};

// sysaudit2 (Holsters 5): each seat's own (seat::Part::MagHolster): one seat's press or return command was
// polled by whichever seat came first; and one seat's view restarted the other's chains every frame.
struct SeatHolsters
{
    Input input;
    Slot  slots[numSlots];
    int   builtFrame{-1};
};
[[nodiscard]] SeatHolsters& holsters()
{
    return seat::part<SeatHolsters>(seat::current(), seat::Part::MagHolster);
}
[[nodiscard]] Input& input()
{
    return holsters().input;
}

view::ViewEntity worldGun; // a weapon lying about as a view entity (its client entity's copy), for view::modelPoint

struct MagScratch
{
    za::Vector<gfx::TubeRing> rings;
    za::Vector<gfx::TubeRing> tail; // the tether's line past vr_magholster_chain_lod
    za::Vector<glm::vec3>     from; // the tether's points before its step (stepTether)
    za::Vector<glm::vec3>     resampled;
    za::Vector<char>          pinned;
    za::Vector<char>  held; // pinned, or lying on the world (vr_magholster_chain_limit leaves those to the collision)
    za::Vector<float> rests;
    auto              members()
    {
        return qvr::mem::list(rings, tail, from, resampled, pinned, held, rests);
    }
};
mem::Scratch<MagScratch> magholsterScratch{"magholster"};

// The QC's QVR_HS_* holster hotspots as body::Holster slots (the holsterweapon<slot> fields' order), -1 not one.
[[nodiscard]] int slotOfHotspot(int hs)
{
    switch (hs)
    {
        case body::HS_LEFT_SHOULDER_HOLSTER:
            return body::LeftShoulder;
        case body::HS_RIGHT_SHOULDER_HOLSTER:
            return body::RightShoulder;
        case body::HS_LEFT_HIP_HOLSTER:
            return body::LeftHip;
        case body::HS_RIGHT_HIP_HOLSTER:
            return body::RightHip;
        case body::HS_LEFT_UPPER_HOLSTER:
            return body::LeftUpper;
        case body::HS_RIGHT_UPPER_HOLSTER:
            return body::RightUpper;
        default:
            return -1;
    }
}

// (A guest of another machine's game too: his presses go up as "vr_magpoll", his bindings come down as stats.)
[[nodiscard]] bool inGame()
{
    // (The host's rule; a guest who has them off keeps his presses for their usual action all the same)
    return vr_magholster.value != 0.f && serverrules::own(&vr_magholster) != 0.f && cls.state == ca_connected &&
           cls.signon == SIGNONS && !cl.intermission && cl.stats[STAT_HEALTH] > 0;
}

// Whether `hand`'s press of the stick (else the lower face button) is the bind button's, at a holster that has a
// weapon in it or one bound, or an empty one while that hand holds a weapon.
// `kicker`: the stick's key kicks (vr_kick: the right stick's click by default). Then only a hand holding a weapon and
// still (vr_magholster_kick_still) binds: a kick with the hand resting at a hip holster kicks (crouchtut).
[[nodiscard]] bool wants(int hand, bool stick, bool kicker)
{
    if (!inGame() || key_dest != key_game)
    {
        return false;
    }
    const int  mode = static_cast<int>(vr_magholster_button.value);
    const bool ours = mode == 3
                          ? !stick
                          : stick && (mode == 0 || (mode == 1 && hand == HAND_OFF) || (mode == 2 && hand == HAND_MAIN));
    if (!ours)
    {
        return false;
    }
    const hands::State& s    = hands::current();
    const int           slot = s.valid ? slotOfHotspot(s.hotspot[hand]) : -1;
    // (Or an empty one while this hand holds a weapon: that weapon bound to it from the hand, not put away first; the
    // author's 2026-10-22 note.)
    const int held = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONUID : protocol::STAT_QVR_WEAPONUID2];
    if (stick && kicker && (held == 0 || glm::length(s.ownVel[hand]) >= vr_magholster_kick_still.value))
    {
        return false;
    }
    return slot >= 0 && (cl.stats[protocol::STAT_QVR_HOLSTERWEAPONUID0 + slot] != 0 ||
                         cl.stats[protocol::STAT_QVR_MAGBIND0 + slot] != 0 || held != 0);
}

// The point of a weapon drawn as `ve` the chains hang from: its model's bottom (vr_cellcord.cpp's: where a cell cord
// leaves a gun), as drawn.
[[nodiscard]] glm::vec3 gunPoint(const view::ViewEntity& ve)
{
    return view::modelPoint(ve, cellcord::weaponBottom(ve.ent.model));
}

// Where the weapon with id `uid` is this frame, and its point the chains hang from.
void locate(Slot& c)
{
    c.where = Where::None;
    for (int j = 0; j < numSlots; j++)
    {
        if (cl.stats[protocol::STAT_QVR_HOLSTERWEAPONUID0 + j] == c.uid)
        {
            const entity_t*         e  = view::holsteredWeapon(j);
            const view::ViewEntity* ve = e && e->model ? view::find(e) : nullptr;
            if (ve)
            {
                c.where   = Where::Holster;
                c.holster = j;
                c.gun     = gunPoint(*ve);
            }
            return; // (a holster not drawn: unseen)
        }
    }
    for (int h = 0; h < 2; h++)
    {
        if (cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONUID : protocol::STAT_QVR_WEAPONUID2] == c.uid)
        {
            const view::ViewEntity* ve = view::heldWeapon(h);
            if (ve && ve->ent.model)
            {
                c.where = Where::Hand;
                c.hand  = h;
                c.gun   = gunPoint(*ve);
            }
            return;
        }
    }
    const auto lying = [&](int n)
    {
        if (n <= 0 || n >= cl.num_entities || n == cl.viewentity)
        {
            return false;
        }
        const entity_t&         e = cl_entities[n];
        const client::EntityVr* d = client::entityVr(n);
        return e.model && e.msgtime == cl.mtime[0] && d && d->weaponUid == c.uid;
    };
    if (!lying(c.entity))
    {
        c.entity = 0;
        for (const int n : entlists::here(ENTLIST_MODEL))
        {
            if (lying(n))
            {
                c.entity = n;
                break;
            }
        }
    }
    if (c.entity)
    {
        c.where            = Where::World;
        worldGun.ent       = cl_entities[c.entity];
        worldGun.netEntity = c.entity;
        c.gun              = gunPoint(worldGun);
    }
}

// The flashlight's chain (vr_flashlight.cpp updateCord), its links times vr_magholster_chain_size (at least
// `atLeast`: a long tether's, so that its links reach), dull steel; `length` metres relaxed.
[[nodiscard]] coil::Style chainStyle(float length, float atLeast = 0.f)
{
    const float size = za::max(za::clamp(vr_magholster_chain_size.value, 0.2f, 3.f), atLeast);
    coil::Style style;
    style.length     = length;
    style.rigid      = true; // (iron: it hangs its own length, never stretched by its weight nor springing)
    style.airDamping = 3.f;  // (a short heavy chain: it settles from a swing in a second or two)
    style.chain      = true;
    style.wireRadius = 0.002f * size;
    style.linkLength = 0.016f * size;
    style.linkWidth  = 0.008f * size;
    style.albedo     = glm::vec3{0.3f, 0.3f, 0.29f};
    style.rust       = glm::vec3{0.22f, 0.17f, 0.13f};
    return style;
}

// A chain hanging `length` metres off `at`, carried along by `body`'s movement (its holster's: the body's
// as drawn this frame, as the cell cords' pouch; the player's origin stepped against it, jittering the chain; fixed for
// a weapon lying about: its own movement swings it).
void hang(coil::Cord& cord, const glm::vec3& at, float length, const glm::vec3& body)
{
    const float m2u = units::metresToUnits();
    cord.update(at + down * (length * m2u), down, at, down, chainStyle(length), body, true);
}

// The chains' end at holster `slot` moved by vr_magholster_chain_x/y/z and its kind's (units in the body's frame:
// forward, outwards, up).
[[nodiscard]] glm::vec3 originOffset(const hands::State& s, int slot)
{
    const bool      hip   = slot == body::LeftHip || slot == body::RightHip;
    const bool      upper = slot == body::LeftUpper || slot == body::RightUpper;
    const cvar_t&   kx    = hip     ? vr_magholster_chain_hip_x
                            : upper ? vr_magholster_chain_upper_x
                                    : vr_magholster_chain_shoulder_x;
    const cvar_t&   ky    = hip     ? vr_magholster_chain_hip_y
                            : upper ? vr_magholster_chain_upper_y
                                    : vr_magholster_chain_shoulder_y;
    const cvar_t&   kz    = hip     ? vr_magholster_chain_hip_z
                            : upper ? vr_magholster_chain_upper_z
                                    : vr_magholster_chain_shoulder_z;
    const glm::vec3 off{vr_magholster_chain_x.value + kx.value,
                        vr_magholster_chain_y.value + ky.value,
                        vr_magholster_chain_z.value + kz.value};
    if (off == glm::vec3{0.f})
    {
        return off;
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, fwd, right, up);
    const bool left = slot == body::LeftHip || slot == body::LeftUpper || slot == body::LeftShoulder;
    return fwd * off.x + (left ? -right : right) * off.y + up * off.z;
}

// A Chain Origin setting chosen (vr_magholster_chain_x/y/z, its kinds'): their names end so.
[[nodiscard]] bool tweakingOrigin()
{
    const cvar_t* chosen = menu::selectedSetting();
    if (!chosen || q_strncasecmp(chosen->name, "vr_magholster_chain_", 20))
    {
        return false;
    }
    const za::SizeT n = ZA_STRLEN(chosen->name);
    return n > 2 && chosen->name[n - 2] == '_' &&
           (chosen->name[n - 1] == 'x' || chosen->name[n - 1] == 'y' || chosen->name[n - 1] == 'z');
}

// The tether's chain of points stepped for this frame, `length` units long from `c.home`
// to `c.gun`: its points vr_magholster_chain_spacing apart (a long one's farther: vr_magholster_chain_points at most;
// resampled, its shape kept, as their number changes), carried by the body's movement near the holster
// (vr_magholster_chain_carry), falling, slowed by the air (_drag), held to their spacing (_iterations, _stiffness, _limit) and
// out of the world (_collide, _radius, _slide): vr_verlet.hpp, the grappling hook rope's steps. Afresh (straight) when
// first seen, after a pause, or when an end jumps.
// vr_magholster_chain_log: the simulated tether's points in the play space (what you see of it as you walk and turn
// with the sticks), "magsway <slot> move <mm> jerk <mm> mid <x y z mm> n <points>": their most movement there a step,
// their most jerk (the second difference), and the middle point off the holster's end (turned with the play space).
void logSway(Slot& c, const hands::State& s)
{
    TetherSim&      t  = c.sim;
    const za::SizeT n  = t.p.size();
    const float     mm = 1000.f / units::metresToUnits();
    if (t.logged[0].size() != n || t.logged[1].size() != n)
    {
        t.loggedSteps = 0;
    }
    float                  move = 0.f, jerk = 0.f;
    za::Vector<glm::vec3>& local = magholsterScratch.resampled;
    local.clear();
    for (za::SizeT i = 0; i < n; i++)
    {
        const glm::vec3 q = hands::rotateYaw(t.p[i] - s.spaceOrigin, -s.turnYaw);
        local.pushBack(q);
        if (t.loggedSteps >= 1)
        {
            move = za::max(move, glm::distance(q, t.logged[0][i]) * mm);
        }
        if (t.loggedSteps >= 2)
        {
            jerk = za::max(jerk, glm::length(q - 2.f * t.logged[0][i] + t.logged[1][i]) * mm);
        }
    }
    const glm::vec3 mid  = (local[n / 2] - local[0]) * mm;
    const glm::vec3 home = local[0] * mm, gun = local[n - 1] * mm;
    Con_Printf("magsway %d move %.1f jerk %.1f mid %.0f %.0f %.0f n %d home %.0f %.0f %.0f gun %.0f %.0f %.0f\n",
               static_cast<int>(&c - holsters().slots),
               move,
               jerk,
               mid.x,
               mid.y,
               mid.z,
               static_cast<int>(n),
               home.x,
               home.y,
               home.z,
               gun.x,
               gun.y,
               gun.z);
    t.logged[1] = t.logged[0];
    t.logged[0] = local;
    t.loggedSteps++;
    // (And its pieces: the longest and shortest off their length, %, the middle point's sag under the line between the
    // ends, its length, mm; magchain_stretch_test.sh.)
    float longest = 0.f, shortest = 1e9f, total = 0.f;
    bool  finite = true;
    for (za::SizeT i = 0; i + 1 < n; i++)
    {
        const float d = glm::distance(t.p[i], t.p[i + 1]);
        longest       = za::max(longest, d);
        shortest      = za::min(shortest, d);
        total += d;
        finite = finite && ZA_ISFINITE(d);
    }
    const float     rest     = t.length / static_cast<float>(n - 1);
    const glm::vec3 chordMid = 0.5f * (t.p[0] + t.p[n - 1]);
    Con_Printf("magpiece %d stretch %.1f squeeze %.1f sag %.1f rest %.1f total %.1f length %.1f home %.1f gun %.1f finite %d\n",
               static_cast<int>(&c - holsters().slots),
               100.f * (longest - rest) / rest,
               100.f * (rest - shortest) / rest,
               (chordMid.z - t.p[n / 2].z) * mm,
               rest * mm,
               total * mm,
               t.length * mm,
               glm::distance(t.p[0], t.p[1]) * mm,
               glm::distance(t.p[n - 2], t.p[n - 1]) * mm,
               finite ? 1 : 0);
}

// A tether started afresh: its `length` hung under the line between its ends in a parabola (with its slack: drawn
// straight, its pieces are all that much too short, and nothing can bend them out of the line), its points even along
// it, and stopped by the world below that line.
void hangAfresh(za::Vector<glm::vec3>& out, const Slot& c, float length, int pieces)
{
    const glm::vec3 chord = c.gun - c.home;
    const float     d     = glm::length(chord);
    const float     slack = za::max(length - d, 0.f);
    // (Under it, square to it: sideways for a line straight up and down.)
    const glm::vec3 way = d > 1e-3f ? chord / d : glm::vec3{0.f, 0.f, -1.f};
    glm::vec3       sag = glm::vec3{0.f, 0.f, -1.f} - way * -way.z;
    sag                 = glm::length(sag) > 1e-3f ? glm::normalize(sag) : glm::vec3{1.f, 0.f, 0.f};
    // (Its depth: 3 d s / 8 is the parabola's for a little slack s, s / 2 a line folded in half.)
    const float            depth = za::sqrt(0.375f * d * slack + 0.25f * slack * slack);
    za::Vector<glm::vec3>& curve = magholsterScratch.resampled;
    curve.clear();
    const int steps = pieces * 4;
    for (int i = 0; i <= steps; i++)
    {
        const float f = static_cast<float>(i) / static_cast<float>(steps);
        curve.pushBack(c.home + chord * f + sag * (depth * 4.f * f * (1.f - f)));
    }
    out.clear();
    verlet::resample(curve.data(), steps + 1, pieces, out);
    for (za::SizeT i = 1; i + 1 < out.size(); i++)
    {
        const glm::vec3 on = c.home + chord * (static_cast<float>(i) / static_cast<float>(pieces));
        const trace_t   tr = worldtrace::world(on, out[i]);
        if (tr.fraction < 1.f)
        {
            out[i] = tr.startsolid ? on : glm::mix(on, out[i], za::max(0.f, tr.fraction - 0.02f));
        }
    }
}

void stepTether(Slot& c, float length, const hands::State& s)
{
    TetherSim& t         = c.sim;
    t.length             = length;
    const double started = Sys_DoubleTime();
    const float  m2u     = units::metresToUnits();
    const int    most    = za::clamp(static_cast<int>(vr_magholster_chain_points.value), 4, 256);
    const float  spacing = za::max(za::clamp(vr_magholster_chain_spacing.value, 0.02f, 4.f) * m2u,
                                   length / static_cast<float>(most));
    // (A short one, in the hand: never fewer than the old chain's pieces, its curve as smooth.)
    const int pieces    = za::clamp(static_cast<int>(za::ceil(length / spacing)), za::min(minTetherPieces, most), most);
    const za::SizeT n   = static_cast<za::SizeT>(pieces) + 1;
    const double    now = vr_gametime;
    const bool fresh = !c.cords[Tether].visible() || t.p.size() < 2 || t.time < 0.0 || now - t.time > 0.5 || now < t.time ||
                       glm::distance(t.p[0], c.home) > 1.5f * m2u || glm::distance(t.p.back(), c.gun) > 1.5f * m2u;
    if (fresh)
    {
        hangAfresh(t.p, c, length, pieces);
        t.prev            = t.p;
        t.lastDt          = 0.f;
        t.lastHome        = c.home;
        t.lastSpaceOrigin = s.spaceOrigin;
        t.lastSpaceYaw    = s.turnYaw;
        t.touching.clear();
        t.loggedSteps = 0;
    }
    else if (t.p.size() != n)
    {
        for (za::Vector<glm::vec3>* v : {&t.p, &t.prev})
        {
            za::Vector<glm::vec3>& out = magholsterScratch.resampled;
            out.clear();
            verlet::resample(v->data(), static_cast<int>(v->size()), pieces, out);
            *v = out;
        }
    }
    za::Vector<char>& pinned = magholsterScratch.pinned;
    pinned.clear();
    pinned.resize(n, 0);
    pinned[0] = pinned[n - 1]   = 1;
    za::Vector<glm::vec3>& from = magholsterScratch.from;
    from.assignRange(t.p.data(), t.p.data() + n);
    t.p[0] = t.prev[0] = c.home;
    t.p[n - 1] = t.prev[n - 1] = c.gun;
    t.traces                   = 0;
    if (!fresh && now == t.time)
    {
        return; // (no time passed: as it was, its ends where they are)
    }
    const float dt = fresh ? 1.f / 90.f : static_cast<float>(za::clamp(now - t.time, 1.0 / 500.0, 1.0 / 20.0));

    // The stick's walk and turn (the play space's own move since the last step: not the real body's in the room) carry
    // the free points along whole but vr_magholster_chain_sway of it, their speed turned with it (2026-10-17: "it
    // should have a very slight wobble, but right now it goes all over the place"): along the chain from the holster to
    // a weapon on the body (in a hand, a holster), less and less to one lying about.
    const float share  = 1.f - za::clamp(vr_magholster_chain_sway.value, 0.f, 1.f);
    const float turned = s.turnYaw - t.lastSpaceYaw;
    const auto  moved  = [&](const glm::vec3& x)
    { return s.spaceOrigin + hands::rotateYaw(x - t.lastSpaceOrigin, turned); };
    const bool onBody = c.where == Where::Hand || c.where == Where::Holster;
    if (t.touching.size() != n)
    {
        t.touching.clear();
        t.touching.resize(n, 0);
    }
    // And the rest of the holster's move (the real body's; all of it with Locomotion Sway 1, as before) carries the
    // chain near it along (none of it at the weapon): walking with it hanging off the hip does not drag it out behind.
    // A point lying on the world is not carried by the stick's moves but dragged as before, by all of the holster's
    // move (the chain drawn round a corner as magchain2 had it: left where it lay, pulled only, a piece cut the corner).
    const float     carryShare = za::clamp(vr_magholster_chain_carry.value, 0.f, 1.f);
    const glm::vec3 homeMove   = c.home - t.lastHome;
    const glm::vec3 carry      = (homeMove - (moved(t.lastHome) - t.lastHome) * share) * carryShare;
    const bool      locomoted  = share > 0.f && (s.spaceOrigin != t.lastSpaceOrigin || turned != 0.f);
    for (za::SizeT i = 1; i + 1 < n; i++)
    {
        const float along = static_cast<float>(i) / static_cast<float>(pieces);
        glm::vec3   move  = homeMove * carryShare * (1.f - along);
        if (locomoted && !t.touching[i])
        {
            const float k = share * (onBody ? 1.f : 1.f - along);
            t.p[i] += (moved(t.p[i]) - t.p[i]) * k;
            t.prev[i] += (moved(t.prev[i]) - t.prev[i]) * k;
            move = carry * (1.f - along);
        }
        t.p[i] += move;
        t.prev[i] += move;
    }
    verlet::fall(t.p.data(),
                 t.prev.data(),
                 pinned.data(),
                 n,
                 dt,
                 t.lastDt,
                 za::clamp(vr_magholster_chain_drag.value, 0.f, 20.f),
                 9.81f * m2u);
    za::Vector<float>& rests = magholsterScratch.rests;
    rests.clear();
    rests.resize(n, length / static_cast<float>(pieces));
    verlet::holdLengths(t.p.data(),
                        pinned.data(),
                        n,
                        rests.data(),
                        za::clamp(static_cast<int>(vr_magholster_chain_iterations.value), 1, 64),
                        za::clamp(vr_magholster_chain_stiffness.value, 0.05f, 1.f));
    if (vr_magholster_chain_limit.value > 0.f)
    {
        // (Not the points on the world: wrapped round a corner, longer than its length, the limit would pull the free ones
        // on while the collision stops the others, and one piece at the corner takes up the lot: 122 % instead of 43 %.)
        za::Vector<char>& held = magholsterScratch.held;
        held.clear();
        held.resize(n, 0);
        for (za::SizeT i = 0; i < n; i++)
        {
            held[i] = pinned[i] || t.touching[i];
        }
        verlet::limitPieces(t.p.data(),
                            t.prev.data(),
                            held.data(),
                            n,
                            rests.data(),
                            za::clamp(vr_magholster_chain_limit.value, 0.01f, 0.9f),
                            limitRounds);
    }
    if (vr_magholster_chain_collide.value != 0.f)
    {
        verlet::collide(worldtrace::clientLine,
                        t.p.data(),
                        t.prev.data(),
                        from.data(),
                        pinned.data(),
                        n,
                        za::clamp(vr_magholster_chain_radius.value, 0.05f, 8.f),
                        za::clamp(vr_magholster_chain_slide.value, 0.f, 1.f),
                        &t.traces,
                        t.touching.data());
    }
    else
    {
        t.touching.clear();
        t.touching.resize(n, 0);
    }
    t.lastDt          = dt;
    t.time            = now;
    t.lastHome        = c.home;
    t.lastSpaceOrigin = s.spaceOrigin;
    t.lastSpaceYaw    = s.turnYaw;
    if (c.uid && vr_magholster_chain_log.value != 0.f)
    {
        logSway(c, s);
    }
    const float ms = static_cast<float>((Sys_DoubleTime() - started) * 1000.0);
    t.ms           = t.ms > 0.f ? glm::mix(t.ms, ms, 0.05f) : ms;
}

// The tether's pieces (its nodes', simulated either way) through the world: the old chain's long ones through the
// floor (vr_magholster_info, tests); `last` the last such piece (from the holster), -1 none.
[[nodiscard]] int throughWorld(const coil::Cord& cord, int& last)
{
    const za::Vector<glm::vec3>& p        = cord.nodes();
    int                          crossing = 0;
    last                                  = -1;
    for (za::SizeT i = 0; cord.visible() && i + 1 < p.size(); i++)
    {
        const trace_t tr = worldtrace::world(p[i], p[i + 1]);
        if (tr.startsolid || tr.fraction < 0.999f)
        {
            crossing++;
            last = static_cast<int>(i);
        }
    }
    return crossing;
}

// vr_magholster_chain_log: each chain's nodes off its anchor (its second end) the last two frames, for its movement
// and jerk (the second difference: a calm chain's is small, a jittering one's large).
constexpr int logNodes = 16;
struct ChainLog
{
    glm::vec3 rel[2][logNodes]{};
    int       frames{0};
};
ChainLog chainLogs[numSlots][ChainCount];
double   chainLogTime = -1.0; // (the log's last frame's vr_gametime: only frames the chains moved in)

void logChain(int slot, int k, const coil::Cord& cord, float dtMs)
{
    ChainLog& l = chainLogs[slot][k];
    if (!cord.visible() || cord.nodes().size() > static_cast<za::SizeT>(logNodes))
    {
        l.frames = 0;
        return;
    }
    const za::Vector<glm::vec3>& p    = cord.nodes();
    const int                    n    = static_cast<int>(p.size());
    const float                  mm   = 1000.f / units::metresToUnits();
    float                        move = 0.f, jerk = 0.f;
    glm::vec3                    rel[logNodes];
    for (int i = 0; i < n; i++)
    {
        // (Off its anchor: a tether's off the line between its ends, a hanging one's off its second end.)
        const float t = static_cast<float>(i) / static_cast<float>(n - 1);
        rel[i] = p[i] -
                 (k == Tether ? glm::mix(p[0], p[static_cast<za::SizeT>(n - 1)], t) : p[static_cast<za::SizeT>(n - 1)]);
        if (l.frames >= 1)
        {
            move = za::max(move, glm::distance(rel[i], l.rel[0][i]) * mm);
        }
        if (l.frames >= 2)
        {
            jerk = za::max(jerk, glm::length(rel[i] - 2.f * l.rel[0][i] + l.rel[1][i]) * mm);
        }
    }
    for (int i = 0; i < n; i++)
    {
        l.rel[1][i] = l.rel[0][i];
        l.rel[0][i] = rel[i];
    }
    l.frames++;
    Con_Printf("magchain %d %c err %.1f move %.1f jerk %.1f frames %d dt %.1f\n",
               slot,
               "LST"[k],
               100.f * cord.springError(),
               move,
               jerk,
               l.frames,
               dtMs);
}

void hideSlot(Slot& c)
{
    for (coil::Cord& cord : c.cords)
    {
        cord.hide();
    }
    c.where = Where::None;
}

// vr_magholster_info: each holster's binding, where its weapon is, its chains.
void info_f()
{
    Con_Printf("magnetic holsters: %s, button %g, return %g s / %g m, flight %g s, style %g, size %g, alpha %g\n",
               vr_magholster.value != 0.f ? "on" : "off",
               vr_magholster_button.value,
               vr_magholster_return_time.value,
               vr_magholster_return_distance.value,
               vr_magholster_flight_time.value,
               vr_magholster_style.value,
               vr_magholster_chain_size.value,
               vr_magholster_chain_alpha.value);
    const float m2u = units::metresToUnits();
    for (int i = 0; i < numSlots; i++)
    {
        const Slot& c   = holsters().slots[i];
        const int   uid = cl.stats[protocol::STAT_QVR_MAGBIND0 + i];
        if (!uid)
        {
            continue;
        }
        Con_Printf("magholster %d: weapon %d %s, chain end %.1f cm off the reach point",
                   i,
                   uid,
                   whereName(c.where),
                   glm::distance(c.home, c.reach) / m2u * 100.f);
        if (c.where == Where::Holster && c.holster == i)
        {
            Con_Printf(", the gun's point %.1f cm off the chain end", glm::distance(c.gun, c.home) / m2u * 100.f);
        }
        if (c.where == Where::Holster)
        {
            Con_Printf(" (holster %d)", c.holster);
        }
        else if (c.where == Where::Hand)
        {
            Con_Printf(" (%s hand)", c.hand == HAND_MAIN ? "main" : "off");
        }
        else if (c.where == Where::World)
        {
            Con_Printf(" (entity %d, %.2f m from its holster)", c.entity, glm::distance(c.gun, c.home) / m2u);
        }
        // (Its links up to vr_magholster_chain_lod along it, a plain line on from there: "chain N links + line M m";
        // a line all the way: "line".)
        const coil::Cord& tether  = c.cords[Tether];
        const bool        allLine = tether.visible() && tether.links() == 0 && tether.tailLength() > 0.f;
        Con_Printf("; lanyard %s %d links, stub %s, tether %s %d links %.2f m",
                   c.cords[Lanyard].visible() ? "on" : "off",
                   c.cords[Lanyard].links(),
                   c.cords[Stub].visible() ? "on" : "off",
                   allLine            ? "line"
                   : tether.visible() ? "chain"
                                      : "off",
                   tether.links(),
                   tether.length());
        if (tether.visible() && tether.tailLength() > 0.f)
        {
            Con_Printf(" + line %.2f m", tether.tailLength());
        }
        Con_Printf("\n");
        if (tether.visible())
        {
            int       last     = -1;
            const int crossing = throughWorld(tether, last);
            Con_Printf(
                "magholster %d tether: %s, %d nodes, %d pieces through the world (the last: %d), worst piece %.0f%% "
                "off, %d traces, step %.3f ms\n",
                i,
                c.sim.time >= 0.0 ? "simulated" : "not stepped yet",
                static_cast<int>(tether.nodes().size()),
                crossing,
                last,
                100.f * tether.springError(),
                c.sim.traces,
                c.sim.ms);
        }
    }
}

void return_f()
{
    input().pending |= 4;
    ++input().recallSerial;
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_magholster_info", info_f);
    Cmd_AddCommand("vr_magholster_return", return_f);
}

bool button(int hand, bool HandInput::* which, bool now, bool kicker)
{
    const bool stick = which == &HandInput::stickClick;
    if (!stick && which != &HandInput::primary)
    {
        return false;
    }
    bool& taken = stick ? input().stickTaken[hand] : input().faceTaken[hand];
    if (!now)
    {
        const bool was = taken;
        taken          = false;
        return was;
    }
    if (!wants(hand, stick, kicker))
    {
        return false;
    }
    taken = true;
    input().presses++;
    input().pending |= hand == HAND_MAIN ? 2 : 1;
    if (vr_debug_buttons.value)
    {
        Con_Printf("magnetic holsters: %s hand's bind press at holster %d\n",
                   hand == HAND_MAIN ? "main" : "off",
                   slotOfHotspot(hands::current().hotspot[hand]));
    }
    return true;
}

int bindPresses()
{
    return input().presses;
}

int poll()
{
    const int p     = input().pending;
    input().pending = 0;
    return p;
}

bool returningToBelt(float ratio)
{
    return ratio <= za::clamp(vr_magholster_gear_return_range.value, 1.f, 3.f);
}

void gearHover(int hand, bool active, bool& previous)
{
    // Same preference and pulse envelope as VRHolsterHaptic and VR_Haptic_HolsterHover.
    if (active && vr_holster_haptics.ofThisSeat() == 1.f)
        qvr::input::queueHaptic(hand, 0.f, 0.1f, 75.f, 0.02f);
    else if (active && !previous && vr_holster_haptics.ofThisSeat() == 2.f)
    {
        const float t = za::max(0.05f, vr_holster_haptic_time.value);
        qvr::input::queueHaptic(hand, 0.f, t * 0.45f, 80.f, 0.65f);
        qvr::input::queueHaptic(hand, t * 0.4f, t * 0.35f, 80.f, 0.4f);
        qvr::input::queueHaptic(hand, t * 0.7f, t * 0.3f, 80.f, 0.2f);
    }
    previous = active;
}

void highlight(view::ViewEntity& ve, bool hover)
{
    ve.lightMultiply = hover;
    ve.lightMod      = glm::vec3{hover ? 2.2f : 1.f};
}

static void reelSound(const glm::vec3& at)
{
    const float volume = za::clamp(vr_magholster_zip_volume.value, 0.f, 1.f);
    if (volume > 0.f)
    {
        vec3_t pos{at.x, at.y, at.z};
        if (auto* sfx = S_PrecacheSound("vr/magholster_zip.wav"))
            S_StartSound(-0x0F1A55, 0, sfx, pos, volume, 1.f);
    }
}

// Only elapsed durations survive a save. Game time and the manual recall
// counter are local to the running client.
struct SavedFlight
{
    FlightPersistent motion;
    float            age, rest, returning;
};

void Flight::save(savefx::Writer& w) const
{
    SavedFlight saved{*this,
                      static_cast<float>(vr_gametime - released),
                      landed < 0 ? -1.f : static_cast<float>(vr_gametime - landed),
                      recall < 0 ? -1.f : static_cast<float>(vr_gametime - recall)};
    player::fields(w, saved);
}

bool Flight::restore(savefx::Reader& r)
{
    SavedFlight saved{};
    player::fields(r, saved);
    const auto& [motion, age, rest, returning] = saved;
    if (!r.ok || !(age >= 0 && age < 1e9f && rest >= -1 && rest <= age && returning >= -1 && returning <= age))
        return false;
    for (const auto* v : {&motion.at, &motion.vel, &motion.spin, &motion.launch})
        if (!(glm::length(*v) < 1e7f))
            return false;
    for (const auto* q : {&motion.rot, &motion.from})
    {
        const float n = glm::dot(*q, *q);
        if (!(n > 0.99f && n < 1.01f))
            return false;
    }
    static_cast<FlightPersistent&>(*this) = motion;
    last                                  = vr_gametime;
    called                                = input().recallSerial;
    released                              = last - age;
    landed                                = rest < 0 ? -1 : za::max(0., last - rest);
    recall                                = returning < 0 ? -1 : za::max(0., last - returning);
    return true;
}

void Flight::release(int hand, const glm::vec3& pos, const glm::quat& turn, bool allowThrow)
{
    *this    = Flight{};
    at       = pos;
    rot      = turn;
    called   = input().recallSerial;
    released = last = vr_gametime;
    if (allowThrow && hand >= 0)
    {
        const auto motion = throwing::release(1 << hand, throwing::releaseAt(hand));
        if (glm::length(motion.vel) > 0.65f)
        {
            vel  = weight::throwVelocity(motion.vel, motion.flick, 0.f, 1).vel * units::metresToUnits();
            spin = weight::throwSpin(motion.angVel, 0.f, 1);
            return;
        }
    }
    recall = last;
    launch = at;
    from   = rot;
    if (hand >= 0)
        reelSound(at);
}

bool Flight::step(const glm::vec3& mount, const glm::quat& turn, float radius, bool lamp)
{
    const double now       = vr_gametime;
    float        dt        = static_cast<float>(za::clamp(now - last, 0., 0.08));
    const float  unitsPerM = units::metresToUnits();
    if (now < last)
        return false;
    if (recall < 0)
    {
        const float delay = vr_magholster_return_time.value;
        const float range = vr_magholster_return_distance.value;
        const float rest  = vr_magholster_land_time.value;
        const float dist  = glm::distance(at, mount) / unitsPerM;
        const bool  ready = rest <= 0.f || (landed >= 0 && now - landed >= rest);
        // Keep a finite leash on purely client-side props even if a map has no floor.
        if (called != input().recallSerial || dist > 12.f ||
            (ready && ((range > 0.f && dist >= range) || (delay > 0.f && now - released >= delay))))
        {
            recall = now;
            launch = at;
            from   = rot;
            reelSound(at);
        }
    }
    if (recall >= 0)
    {
        const float t = static_cast<float>(now - recall) / za::max(0.05f, vr_magholster_flight_time.value);
        last          = now;
        if (t >= 1.f)
        {
            S_LocalSound("weapons/holster1.wav");
            return false;
        }
        at  = flyPoint(launch, mount, t, unitsPerM);
        rot = glm::slerp(from, turn, t * t * (3.f - 2.f * t));
        return true;
    }
    last = now;
    // Keep resting gear in place until the brush supporting it moves or is carved away.
    const glm::vec3 up{0.f, 0.f, 1.f};
    if (landed >= 0)
    {
        if (worldtrace::world(at, at - up * (radius + 0.25f)).fraction < 1.f)
            return true;
        landed = -1;
    }
    while (dt > 0.f)
    {
        const float h = za::min(dt, 1.f / 90.f);
        dt -= h;
        vel.z -= 9.81f * unitsPerM * za::clamp(sv_gravity.value / 800.f, 0.f, 4.f) * h;
        const float speed = glm::length(spin);
        if (speed > 0.001f)
            rot = glm::normalize(glm::angleAxis(speed * h, spin / speed) * rot);
        const glm::vec3 target  = at + vel * h;
        const glm::vec3 stepVec = target - at;
        const float     stepLen = glm::length(stepVec);
        const glm::vec3 end     = stepLen > 1e-4f ? target + stepVec * (radius / stepLen) : target - up * radius;
        const auto      tr      = worldtrace::world(at, end);
        if (tr.startsolid || tr.allsolid)
            return false;
        if (tr.fraction >= 1.f)
        {
            at = target;
            continue;
        }
        const glm::vec3 n{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
        at             = glm::vec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]} + n * (radius + 0.04f);
        const float vn = glm::dot(vel, n);
        vel            = (vel - n * vn) * 0.63f - n * za::min(vn, 0.f) * 0.24f;
        spin *= 0.5f;
        if (n.z > 0.65f && glm::length(vel) < 9.f)
        {
            vel    = glm::vec3{0.f};
            landed = now;
            // Lay the broad side on the surface, retaining the throw's heading.
            const glm::vec3 axis = rot * (lamp ? glm::vec3{0, 0, 1} : glm::vec3{1, 0, 0});
            rot                  = glm::normalize(glm::quat(axis, glm::dot(axis, n) < 0.f ? -n : n) * rot);
            break;
        }
    }
    return true;
}

namespace
{
struct GearChain
{
    Slot slot;
    int  updated{-1}, built{-1};
};
struct GearChains
{
    GearChain items[2];
};
GearChain& chain(Gear gear)
{
    return seat::part<GearChains>(seat::current(), seat::Part::GearTethers).items[static_cast<int>(gear)];
}
void shapeTether(Slot& c, float metres, const hands::State& s)
{
    const float m2u    = units::metresToUnits();
    const float length = metres * (1.f + tetherSlack) + tetherExtra * za::clamp(1.f - metres / tetherTautAt, 0.f, 1.f);
    // (Its links grow when the most links would not reach as far as they are drawn.)
    const float       linked = za::min(length, za::max(0.f, vr_magholster_chain_lod.value));
    const coil::Style style  = chainStyle(length, linked / (mostLinks * 0.016f));
    QVR_PROFILE("magnetic holsters tether sim");
    stepTether(c, length * m2u, s);
    c.cords[Tether].shape(c.sim.p.data(), c.sim.p.size(), style);
}
} // namespace
coil::Cord& gearCord(Gear gear)
{
    return chain(gear).slot.cords[Tether];
}
void gearChain(const SeatStep&, Gear gear, const hands::State& s, const glm::vec3& home, const glm::vec3& end, bool loose)
{
    auto& g   = chain(gear);
    g.updated = host_framecount; // (drawn in this frame only)
    auto& c   = g.slot;
    c.where   = loose ? Where::World : Where::Hand;
    c.home    = home;
    c.gun     = end;
    shapeTether(c, glm::distance(home, end) / units::metresToUnits(), s);
}

void setupView(const hands::State& s)
{
    QVR_PROFILE("magnetic holsters");
    const int              style    = static_cast<int>(vr_magholster_style.value);
    const bool             shown    = inGame() && s.valid && style >= 0 && style <= 2;
    const bool             lanyards = style == 0 || style == 2;
    const bool             tethers  = style == 1 || style == 2;
    const float            m2u      = units::metresToUnits();
    body::HolsterPositions homes{};
    bool                   homesKnown = false;
    SeatHolsters&          mine       = holsters();
    for (int i = 0; i < numSlots; i++)
    {
        Slot&     c   = mine.slots[i];
        const int uid = shown ? cl.stats[protocol::STAT_QVR_MAGBIND0 + i] : 0;
        if (uid != c.uid)
        {
            hideSlot(c);
            c.uid    = uid;
            c.entity = 0;
        }
        if (!uid)
        {
            continue;
        }
        if (!homesKnown)
        {
            homes      = body::holsterPositions(s);
            homesKnown = true;
        }
        // The chains' end at the holster: the holster as drawn (its loops, on the body), not the hand's reach point,
        // which stands out of it (a hand's length out on the hips: the tether seemed to start in the air).
        c.reach = homes[static_cast<za::SizeT>(i)];
        if (!view::holsterPoint(i, c.home))
        {
            c.home = c.reach;
        }
        c.home += originOffset(s, i);
        const Where was        = c.where;
        const int   wasHolster = c.holster, wasHand = c.hand, wasEntity = c.entity;
        locate(c);
        if (c.where != was || c.holster != wasHolster || c.hand != wasHand || c.entity != wasEntity)
        {
            c.cords[Lanyard].hide(); // (moved somewhere else: the lanyard starts afresh; the tether follows it there)
            if (vr_magholster_chain_log.value != 0.f)
            {
                Con_Printf("magchain %d now %s: the lanyard afresh\n", i, whereName(c.where));
            }
        }

        // A jump of the weapon about the body (a teleported hand, the drawn gun's pose eased in): the lanyard and the
        // tether afresh, not whirled out.
        // (The tether's turned with the play space: a snap turn swings the weapon and the holster round together, and
        // stepTether carries its chain round with them, not a jump.)
        const glm::vec3 rel          = c.gun - c.home;
        const glm::vec3 lastRel      = hands::rotateYaw(c.lastRel, s.turnYaw - c.lastTurnYaw);
        const bool      jumped       = glm::distance(rel, c.lastRel) > 0.15f * m2u;
        const bool      carried      = vr_magholster_chain_sway.value < 1.f;
        const bool      tetherJumped = carried ? glm::distance(rel, lastRel) > 0.15f * m2u : jumped;
        if (c.where != Where::World && (jumped || tetherJumped))
        {
            c.cords[Lanyard].hide();
            if (tetherJumped)
            {
                c.cords[Tether].hide();
            }
            if (vr_magholster_chain_log.value != 0.f)
            {
                Con_Printf("magchain %d jump %.2f m: %s afresh\n",
                           i,
                           glm::distance(rel, c.lastRel) / m2u,
                           tetherJumped ? "the chains" : "the lanyard");
            }
        }
        c.lastRel     = rel;
        c.lastTurnYaw = s.turnYaw;

        // The lanyard, off the weapon wherever it is seen: swung as a hand moves it about the body; carried whole by a
        // weapon lying about or flying (its few springs would let a thrown one's stretch out behind it).
        if (lanyards && c.where != Where::None)
        {
            hang(c.cords[Lanyard], c.gun, lanyardLength, c.where == Where::World ? c.gun : c.home);
        }
        else
        {
            c.cords[Lanyard].hide();
        }

        // The tether, from the holster to the weapon wherever it is seen away from it (in a hand, another holster,
        // lying about, flying back): paid out of the holster, slack close by, nearly taut far off; however far
        // (2026-10-17: "never let it disappear"). A chain of points lying on and wrapping round the world (2026-10-17:
        // "the chain goes through the floor and walls too easily"); its links drawn up to vr_magholster_chain_lod along
        // it, a plain line on from there along the same curve (drawOpaque).
        const bool  away   = c.where != Where::None && !(c.where == Where::Holster && c.holster == i);
        const float metres = glm::distance(c.home, c.gun) / m2u;
        const bool  tether = tethers && away;
        if (tether)
        {
            shapeTether(c, metres, s);
        }
        else
        {
            c.cords[Tether].hide();
        }

        // The stub at the holster while the weapon is away from it (but where the tether leaves it).
        if (lanyards && away && !tether)
        {
            hang(c.cords[Stub], c.home, stubLength, c.home);
        }
        else
        {
            c.cords[Stub].hide();
        }
    }
    // A Chain Origin setting chosen (Immersion > Magnetic Holsters): every holster's chain origin marked, bound or not.
    if (inGame() && s.valid && tweakingOrigin())
    {
        if (!homesKnown)
        {
            homes = body::holsterPositions(s);
        }
        for (int i = 0; i < numSlots; i++)
        {
            glm::vec3 at;
            if (!view::holsterPoint(i, at))
            {
                at = homes[static_cast<za::SizeT>(i)];
            }
            lines::point(at + originOffset(s, i), 0.6f, glm::vec4{1.f, 0.55f, 0.1f, 1.f});
        }
    }
    if (vr_magholster_chain_log.value != 0.f && vr_gametime != chainLogTime)
    {
        const float dtMs = chainLogTime < 0.0 ? 0.f : static_cast<float>((vr_gametime - chainLogTime) * 1000.0);
        chainLogTime     = vr_gametime;
        for (int i = 0; i < numSlots; i++)
        {
            for (int k = 0; k < ChainCount; k++)
            {
                logChain(i, k, mine.slots[i].cords[k], dtMs);
            }
        }
    }
}

void drawOpaque()
{
    const float   alpha = za::clamp(vr_magholster_chain_alpha.value, 0.f, 1.f);
    SeatHolsters& mine  = holsters();
    const bool    build = mine.builtFrame != host_framecount;
    mine.builtFrame     = host_framecount;
    const auto drawSlot = [](Slot& c, bool rebuild, float opacity)
    {
        for (int k = 0; k < ChainCount; k++)
        {
            coil::Cord& cord = c.cords[k];
            if (!cord.visible())
            {
                if (k == Tether)
                {
                    c.tail = gfx::TubeBatch{};
                }
                continue;
            }
            if (rebuild)
            {
                QVR_PROFILE("magnetic holsters build");
                const hands::State& s = hands::current();
                // (The tether's links up to vr_magholster_chain_lod along it from the holster, a plain line on from there.)
                const bool  tether = k == Tether;
                const float upTo   = za::max(0.f, vr_magholster_chain_lod.value) * units::metresToUnits();
                const bool  built  = cord.build(0.5f * (s.eyeOrigin[0] + s.eyeOrigin[1]),
                                                magholsterScratch.rings,
                                                c.sides[k],
                                                tether ? upTo : -1.f,
                                                tether ? &magholsterScratch.tail : nullptr);
                c.batch[k]         = built ? gfx::uploadTube(magholsterScratch.rings) : gfx::TubeBatch{};
                if (tether)
                {
                    c.tail = built ? gfx::uploadTube(magholsterScratch.tail) : gfx::TubeBatch{};
                }
            }
            if (c.batch[k].count)
            {
                QVR_GPU_PROFILE("magnetic holsters draw");
                gfx::drawTube(c.batch[k], c.sides[k], cord.albedo(), keyLight, cord.rust(), cord.flat(), opacity);
            }
            if (k == Tether && c.tail.count)
            {
                QVR_GPU_PROFILE("magnetic holsters draw");
                gfx::drawTube(c.tail, coil::Cord::lineSides, cord.albedo(), keyLight, cord.rust(), false, opacity);
            }
        }
    };
    if (alpha > 0.f)
        for (Slot& c : mine.slots)
            drawSlot(c, build, alpha);
    for (auto gear : {Gear::Lamp, Gear::Lighter})
    {
        auto& g = chain(gear);
        if (g.updated == host_framecount)
        {
            drawSlot(g.slot, g.built != host_framecount, 1.f);
            g.built = host_framecount;
        }
    }
}

} // namespace qvr::magholster
