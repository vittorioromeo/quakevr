// vr_muzzlewisps.hpp -- smoke wisps off your guns' barrels after you stop firing (archive/ROUND23.md, "Persistent
// muzzle wisps"): once a gun has not fired for a moment (vr_gunfx_wisp_delay), each of its barrels (the shotgun's one,
// the super shotgun's and the nailgun's two; the thunderbolt's one, faint and blue-grey) trails a very thin, faint,
// soft line of smoke for a few seconds (vr_gunfx_wisp_time), following the muzzle as the gun moves: the smoke left
// behind rises and curls in a slow turbulent flow (a divergence-free field: it curls, never bunches up), widening and
// fading over vr_gunfx_wisp_fade. Each barrel's trail is a chain of points let go at the muzzle (a ring of them:
// nothing allocated), drawn as one soft ribbon (vr_ribbons.hpp), all of them in one draw. The players' guns only (each
// local player's own by seat, in every view); settings:
// Weapons > Weapon Effects > Gunfire Particles (vr_gunfx_wisp*). vr_debug_gunfx 1 prints "gunfx wisps start ..." as a
// gun's start (and how long after its last shot) and "gunfx wisps faded ..." once they are gone.
//
// Blowing on them (vr_smoke_blow, opt-in; vr_smoke_blow_* tunables): with smoke near your mouth the microphone's level
// is listened to (voicenotes::micLevel); above the threshold for a moment, the smoke within reach of your mouth is
// pushed the way you face and ages faster. vr_smoke_blow_check tests it with a fake level on fake wisps.

#pragma once

#include <glm/vec3.hpp>

namespace qvr
{
class SeatCtx;
class WorldStep;
namespace seat
{
struct Seat;
}
} // namespace qvr

namespace qvr::muzzlewisps
{

constexpr int maxBarrels = 2;

// Your hand's gun this frame (gunfx::handFrame): its barrels' muzzles, the way they point, and how its shots charge
// them (a shot's share of full smoke, 0 none: the gun leaves no wisps), how thick the smoke is (its opacity at full)
// and its tint (times its grey: the thunderbolt's blue-grey).
struct Gun
{
    glm::vec3 at[maxBarrels]{};
    int       barrels{0};
    glm::vec3 fwd{1.f, 0.f, 0.f};
    float     charge{0.f};
    float     alpha{0.f};
    glm::vec3 tint{1.f};
};

// `ctx`'s player's gun in `hand` as drawn this frame (`fired`: it fired this frame). Not called for a frame: no gun in
// that hand (its wisps already let go keep fading).
void handFrame(const SeatCtx& ctx, int hand, const Gun& gun, bool fired);

// Whether `hand`'s barrels still hold smoke to let go (its gun is wanted each frame till then).
[[nodiscard]] bool smoking(const SeatCtx& ctx, int hand);

// A gun that left a hand still smoking (thrown, dropped, holstered): its wisps go on for their time, following it on
// the prop lying about or in its holster (vr_gunfx.cpp finds it). maxLoose such guns of a player's at once (the least
// smoke given up).
constexpr int maxLoose = 4;
// `hand`'s smoke handed to a loose gun (its trails and their time go with it; the hand starts afresh): its index, -1 if
// the hand held none.
[[nodiscard]] int release(const SeatCtx& ctx, int hand);
// Loose gun `index` as drawn this frame (its barrels where it is now). Not called for a frame: it is not drawn (its
// wisps let go keep fading, none let go).
void looseFrame(const SeatCtx& ctx, int index, const Gun& gun);
// Whether loose gun `index` still holds smoke to let go.
[[nodiscard]] bool looseSmoking(const SeatCtx& ctx, int index);

// mpsync (his item 4: the wisps were your guns' alone): another player's gun in `hand` ([0] off, [1] main) as his copy
// draws it this frame (`fired`: his shot came this frame, QVR_SVC_FIRED), its smoke charged by his shots as yours by
// yours (vr_gunfx.cpp othersFrame). maxOthers such guns at once (a new shot takes the one with least smoke left).
constexpr int maxOthers = 4;
void          otherFrame(int player, int hand, const Gun& gun, bool fired);
// Whether player `player`'s gun in `hand` still holds smoke to let go.
[[nodiscard]] bool otherSmoking(int player, int hand);
// The same of any player, a local one's own guns included (vr_mp_sync_report).
[[nodiscard]] bool playerSmoking(int player, int hand);

// Moved on once a frame, every gun and every copy placed (VR_SetupViewEntities).
void step(const WorldStep& world);
// The scene's translucent pass (vr_particles.cpp), each view.
void drawTranslucent();

// Seat `s`'s own guns' wisps forgotten; the other players' (a new map, a disconnect: vr_gunfx.cpp does both).
void forget(seat::Seat& s);
void clear();

// Verification helper (vr_watergunfx_check): runs advance() on a charged barrel at `dryPos` vs `wetPos` and reports
// how many smoke nodes were emitted at each.
void probeUnderwater(const glm::vec3& dryPos, const glm::vec3& wetPos, int& dryNodes, int& wetNodes);

void init(); // commands

} // namespace qvr::muzzlewisps
