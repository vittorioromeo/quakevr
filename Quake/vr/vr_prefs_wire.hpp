// Both ends of the preferences and rig messages use this order and precision.
#pragma once
#include "vr_clientprefs.hpp"
#include "vr_move.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "vr_grip.hpp"
#include "vr_gripfit.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Container/Vector.hpp"
#include <glm/vec4.hpp>
namespace qvr::clientprefs::wire
{

// The per-player preferences: settings of how a player's own hands and controls work that the server's code reads (each
// by the player's name: bi::clientpref, clientprefs::of; vr_prefcvar.hpp). Balance stays the server's (server rules:
// vr_serverrules.cpp, B6); what only his own client reads needs no sending. The list's order is the "vr_prefs"
// command's: QVR_NET_VERSION changes with it, including additions to the tail.
inline constexpr const char* prefNames[] = {
    // how he holds the guns (each hand's aim)
    "vr_gunangle",
    "vr_gunyaw",
    "vr_offhandpitch",
    "vr_offhandyaw",
    "vr_handcal_off_mirror",
    // grips, holsters, two hands
    "vr_weapon_grip_mode",
    "vr_weapon_cycle_mode",
    "vr_holster_haptics",
    "vr_2h_handoff",
    "vr_ammo_switch_empty_hand",
    // reloading: how his hands work a gun (sysprefs, part B top 8: were the host's for everyone; vr_reload_mode* is a
    // server rule now, the game's way of reloading for every player)
    "vr_reload_ssg_break",
    "vr_reload_front",
    "vr_nailpistol_mag_pull",
    "vr_ammo_pouch_mags_max",
    "vr_revolver_shell_pairs",
    // grabbing and grenades
    "vr_forcegrab_mode",
    "vr_handgrenade_arm",
    "vr_pouch_grab_button",
    // the grapple rope's haptics: his own strength (sysaudit2: was the host's for everyone; QC VR_Grapple_Haptic)
    "vr_grapple_haptics",
    // flat-screen play's
    "vr_flat_autoreload",
    "vr_flat_reload_hold",
    "vr_flat_grenade_arm_mode",
    "vr_flat_holster_drop_ahead",
    "vr_flat_holsters",
    "vr_flat_saw_autostart",
    "vr_flat_ssg_break",
    "vr_flat_mag_eject",
    "vr_flat_revolver_eject",
    "vr_flat_1h_dagger",
    "vr_flat_1h_axe",
    // flat-screen locomotion the server runs for him (sysprefs, part A top 5: were the host's for everyone; vr_slide.cpp,
    // vr_climb.cpp read them by clientprefs::of)
    "vr_flat_slide",
    "vr_flat_mantle",
    "vr_flat_mantle_reach",
    "vr_flat_mantle_height",
    "vr_flat_mantle_look",
    "vr_flat_mantle_look_max",
    "vr_flat_mantle_grunt_delay",
    "vr_flat_mantle_time",
    "vr_flat_ladder",
    "vr_flat_rope",
    // Teleport: off, the bound button's, Smooth + Teleport's rules (revseat: the host's were everyone's; vr_physics.cpp
    // VR_ClientTeleport)
    "vr_teleport_enabled",
    // the reverse grip (B3f: the server's choice for him at a grab, vr_heldpose.cpp reverseGrip)
    "vr_revgrip",
    // his link: the most the server sends him a second (B12, vr_netsnap.cpp)
    "vr_net_rate",
    // his armour's look: its plates on his body or not (QC vr_playerplates.qc; splitmenu: each splitscreen player's own)
    "vr_player_plates",
    // the force grab: its button, what aims it, how leniently (gripgrab; the server holds the last within its bounds)
    "vr_forcegrab_button",
    "vr_forcegrab_aim",
    "vr_forcegrab_leniency",
    // ... its tick as the hand points at something it can pull (guards2: went by the host's for everyone)
    "vr_forcegrab_eligible_haptics",
    "vr_reload_ssg_open_flick",
    "vr_reload_ssg_pry",
    "vr_reload_ssg_open_hit",
    "vr_reload_ssg_open_button",
    "vr_reload_ssg_close_flick",
    "vr_reload_ssg_close_pry",
    "vr_reload_ssg_close_hit",
    "vr_reload_ssg_close_auto",
    "vr_reload_ssg_close_button",
    "vr_flat_shove",
    "vr_flat_kick",
    "vr_cellcord_laser",
    "vr_cellcord_hammer",
    "vr_cellcord_superaxe",
    "vr_cellcord_lance",
    "vr_death_view"};
constexpr int prefCount = static_cast<int>(sizeof(prefNames) / sizeof(prefNames[0]));
// A preference's place in prefNames by name, at compile time (-1: none).
[[nodiscard]] constexpr int prefIndex(const char* name)
{
    for (int i = 0; i < prefCount; i++)
    {
        const char* a = prefNames[i];
        const char* b = name;
        while (*a && *a == *b)
        {
            a++;
            b++;
        }
        if (*a == *b)
        {
            return i;
        }
    }
    return -1;
}
// vr_net_rate's place: asked for each client every server frame (vr_netsnap.cpp, vr_voicerelay.cpp), so indexOf answers
// it without the search.
constexpr int netRatePref = prefIndex("vr_net_rate");
static_assert(netRatePref >= 0, "vr_net_rate is a per-player preference");
// One fixed-size token of float bits, high nibble first. Exact even for very
// large or very small preferences, independent of the console's number grammar.
constexpr int prefsCommandVersion = 2;
constexpr int prefsDigits         = 8 * prefCount;
static_assert(prefsDigits + 32 < 1024);

// The rig (B3): each hand's fist as this client poses it (held::fist: spheres in the hand's frame, world units), in
// 64ths of a unit, up as "vr_rig <version> <hand> <total> <first> <hex>" (4 shorts a sphere, at most rigChunk spheres
// a command, one command a frame) when a sphere moved more than a step.
constexpr int   rigCommandVersion = 2;
constexpr int   maxFistSpheres    = 128;
constexpr int   rigChunk          = 24;
constexpr float rigStep           = 64.f;

// All three hulls fit in one reliable string, at the same precision as a remote move.
constexpr int legDigits = VrLegs::parts * VrLegs::corners * 3 * 4;
static_assert(legDigits + 32 < 1024);
struct LegFit
{
    VrLegs::Shape shape{};
    za::U16       revision{};

    void save(const VrLegs& legs)
    {
        ZA_MEMCPY(shape, legs.shape, sizeof(shape));
        revision = legs.revision;
    }
};

struct Fist
{
    int   n{0};
    short v[maxFistSpheres * 4]{};
};

// The palm frame (B3d): each hand's grip::HandFrame as this client measures it (the jointed hand as drawn: the palm,
// the way it faces, the grip channel), up as "vr_rigframe <version> <hand> <values>" when a value moved more than
// frameStep (units; the directions' parts as much), at most every vr_net_avatarcal_interval. The server places what the
// player holds by it (grip::handFrameOf). With it the grip fit's hand rig (B3f: gripfit::PlayerRig, measured with the
// frame): its rig-to-hand matrix and fingers' shifts; zeros: none.
constexpr int   rigFrameCommandVersion = 2;
constexpr int   frameValueCount    = 13; // palm, palm normal, channel point, channel direction (3 each), channel radius
constexpr int   handRigValueCount  = 12 + 3 * gripfit::rigFingers; // the matrix's columns' x y z, each finger's shift
constexpr int   rigFrameValueCount = frameValueCount + handRigValueCount;
constexpr float frameStep          = 0.05f;

inline void handRigValues(const gripfit::PlayerRig& r, float out[handRigValueCount])
{
    for (int c = 0; c < 4; c++)
    {
        for (int k = 0; k < 3; k++)
        {
            out[c * 3 + k] = r.valid ? r.rigToHand[c][k] : 0.f;
        }
    }
    for (int f = 0; f < gripfit::rigFingers; f++)
    {
        for (int k = 0; k < 3; k++)
        {
            out[12 + f * 3 + k] = r.valid ? r.shift[f][k] : 0.f;
        }
    }
}

[[nodiscard]] inline float handRigSum(const gripfit::PlayerRig& r)
{
    float v[handRigValueCount];
    handRigValues(r, v);
    float sum = 0.f;
    for (const float x : v)
    {
        sum += za::abs(x);
    }
    return sum;
}

inline void frameValues(const grip::HandFrame& f, float out[frameValueCount])
{
    const glm::vec3 parts[4]{f.palm, f.palmNormal, f.channelPoint, f.channelDir};
    for (int p = 0; p < 4; p++)
    {
        for (int k = 0; k < 3; k++)
        {
            out[p * 3 + k] = parts[p][k];
        }
    }
    out[12] = f.channelRadius;
}

[[nodiscard]] inline float frameSum(const grip::HandFrame& f)
{
    float v[frameValueCount];
    frameValues(f, v);
    float sum = 0.f;
    for (const float x : v)
    {
        sum += za::abs(x);
    }
    return sum;
}

// Compare all the hull coordinates at wire precision in vr_mp_prefs.
[[nodiscard]] inline int legSum(const VrLegs::Shape& shape)
{
    int sum = 0, index = 0;
    for (const auto& part : shape)
        for (const auto& corner : part)
            for (int k = 0; k < 3; ++k)
                sum += ++index * static_cast<int>(za::lround(corner[k] * rigStep));
    return sum;
}

// The sum of a fist's coordinates and radii (vr_mp_prefs: the server's and the client's compared).
[[nodiscard]] inline float fistSum(const za::Vector<glm::vec4>& spheres)
{
    float sum = 0.f;
    for (const glm::vec4& s : spheres)
    {
        sum += za::abs(s.x) + za::abs(s.y) + za::abs(s.z) + s.w;
    }
    return sum;
}


} // namespace qvr::clientprefs::wire
namespace qvr::clientprefs
{

struct Catalogue
{
    const cvar_t* vars[wire::prefCount]{};
    bool          resolved{};
};
const Catalogue& catalogue();
void             serverCommands();
void             printReceived();
} // namespace qvr::clientprefs
