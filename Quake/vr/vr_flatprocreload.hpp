// vr_flatprocreload.hpp -- flatscreen play's procedural reload (flatprocreload; his words 2026-11-28: "adding actual
// procedural reloading animations to flatscreen play, gated behind an option, on by default"): the shotgun held in one
// hand, the other empty, reloaded as a headset reloads it, the free hand driven between the ammo pouch and the gun's
// loading port (vr_flatprocreload.cpp; the game's side is QC vr_flatreload.qc's procedural reload, which takes and
// loads the rounds by VR's own paths in vr_reload.qc; docs/vr-port/FLATPLAY.md, "Reloading").

#pragma once

#include "vr_hands.hpp"

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>

struct cvar_s;

namespace qvr::flatprocreload
{

// vr_flatprocreload_report (Debug > Reports > Flatscreen Play; the tests).
void init();
// Once a frame, from flatplay::frame (`on`: the mode runs, the fly camera isn't flying): the server's bits read (the
// procedural reload of a hand's gun up or down), the free hand's trip stepped, the pouch's take sent (impulse 99) as
// the hand gets there, a punch's or the failsafe's cancel sent (impulse 100).
void frame(bool on);
// After flatplay's pose and the force grab's (flatplay::poseHands): the gun tilted to present its port, the free hand
// moved and turned along its trip.
void apply(hands::State& s);
// Whether hand `h` is the free hand of a trip (going, at the pouch, carrying, coming back) or of the key-pose lock: it
// lets go of a two-handed grip (vr_twohand.cpp, vr_flatsight.cpp), the gun keeps its stance, and neither hand pushes
// the other (vr_selfcollide.cpp, vr_view_hands.cpp pushOut): its way is drawn through the gun.
[[nodiscard]] bool busy(int h);
// flatfix (his words 2026-12-01 item 19): a key of the hands' own actions (swap, throw / drop, the quick grenade, the holster
// and drop keys, the force grab, attach; flatplay::keyHeld asks) held during a trip: the trip is cancelled (impulse 106, the
// round back in the pouch) and the key reads as not held until the server's reload has stopped, then as held: the press
// goes through once the hands are free (a tap shorter than that only cancels). False for any other key, or no trip.
[[nodiscard]] bool holdsBack(const cvar_s& key);
// reloadcancel (his words 2026-12-10: "ensure that cancellation works immediately with the fire button, but that the weapon
// doesn't actually fire until it's in the right position/orientation"): hand `h`'s fire button as the move sends it
// (`fire`: as flatplay::routeFire routes it; vr_client.cpp). A shot that cancels a trip on that hand's gun cancels it at
// once (impulse 110, the game's "fired"; the end's keys played vr_flat_prl_shot_rush times faster), and it, or a shot fired
// while the end plays, is held back while the keys still turn the gun more than vr_flat_prl_shot_deg off its own pose (or
// move it more than vr_flat_prl_shot_units): it goes the first frame the gun is back, or after vr_flat_prl_shot_wait
// seconds with the gun put back in its own pose at once (never along the tilted muzzle). A tap shorter than the wait still
// fires once. Anything else passes as it is. Flat play only (a headset's reload is the player's own hands).
[[nodiscard]] bool sendFire(int h, bool fire);
// The loading port of the gun in hand `g` the move sends while a trip reloads it (vr_client.cpp): from the gun hand of `s`
// (position and turn) and the port as measured in that hand's frame, the very place the free hand aims the round at (so
// the server's test, round against port, is the hands' relative placement: the player's motion, the view's sway, a turn
// since the last render don't come between them). False: no trip on that gun (the port carried as for every gun).
// How much hand `h`'s fingers take the grip a headset's hand has on a round from the pouch (0..1, eased; vr_view.cpp
// updateFingerFrames: the grip squeezed, the index closing with it, wrapped round the round by vr_hand_fit as a headset's):
// the free hand of a trip while it holds the round (the take to the insert), or of the key-pose lock with its pair.
[[nodiscard]] float gripShare(int h);
// The view, each hand as it is drawn (vr_view_hands.cpp setupHand, before drawHand): noteDrawn keeps the gun hand's game
// pose `s` and its drawn pose; attachDrawn moves the free hand of a trip, from the carry to the insert (eased in and out),
// onto the gun as drawn: the game's free hand relative to the game's gun hand, put on the drawn gun hand (the drawn gun
// sways off the game's on the move; the pair, aimed in the game's frame, then goes into the drawn port too). Drawn only.
void               noteDrawn(const hands::State& s, int hand, const glm::vec3& pos, const glm::vec3& rot);
void               attachDrawn(const hands::State& s, int hand, glm::vec3& pos, glm::vec3& rot);
[[nodiscard]] bool portNow(const hands::State& s, int g, glm::vec3& port);
// reloadstudio2 (his note 2026-11-28 item 10): the reload's free hand `h` on its way back (a reload's-end key to its
// own pose, the last insert done; the lock on such a key too): the gun's two-handed grip may take it now
// (vr_flatsight.cpp gripWanted), so that key's own pose is the grip and the hand goes there straight, not to the body's
// side first. One-handed guns: no grip, as before.
[[nodiscard]] bool freesForGrip(int h);
// flatfix4 (his words 2026-11-28 item 8: it still went down to the body's side first): the share (0..1, before its
// ease) of such a key a real trip's free hand `h` has played, -1 for none. A gun whose free hand the stance draws on
// its hotspot (the look: drawn only, flatsight::lookShare; the nailguns, the shotgun) can't use the grip's pin: the
// hand's own pose stays at the body's side. So the look goes on in step with the key (flatsight frame) while the key
// holds the hand where it set off (lookHolds): drawn, straight from there onto the hotspot.
[[nodiscard]] float returnShare(int h);
// reloadstudio6 (rs5 open (a)): the stance's look a two-handed gun's free hand `h` keeps on its first key (0..1, before its
// ease; -1 none): a real trip's first key takes it off in step with the key, from where it was as the trip started (before,
// it eased off at gripEase on its own: the super shotgun's hand 44 degrees off midway through its present key); the lock on
// key 1 shows the same (the look the stance would have, settled, times 1 - t). flatsight::lookShare goes by it.
[[nodiscard]] float lookLeave(int h);
// reloadstudio6 (rs5 open (c)): on an Eject key (a real trip's or the lock's), the stance's share the key leaves (0..1, before
// its ease; -1 none): a gun whose stance goes with its magazine's grip (the super nailgun) lets it go in step with the key
// (flatsight frame, once the stance is no longer wanted), as the lock shows it, not at stanceEase from the server's word.
[[nodiscard]] float stanceLeave();
// reloadfix7 (his words 2026-11-29 items 2 and 4: the super nailgun's "abrupt jump right after ejection", the grenade
// launcher's "little abrupt jump towards the end" of its reach): whether the grip's pin had the reload's free hand `h`
// as the reload started (1; 0: the stance's look; -1 no reload under way or locked for it). The stance goes by it for
// the whole reload (flatsight stanceAndLook): the live answer changed mid-reload and the stance went off or on in a
// frame (the gun 4.4-5.7 units back or forward): the super nailgun's 2H hotspot with its magazine out is one the pin
// takes, a launcher's reach tilts its grip out of the pin's way.
[[nodiscard]] int carryHeld(int h);
// reloadstudio6: the free hand `h` on a real trip's Take key at the pouch, the key played to its end, nothing in it
// yet: at the pouch's hotspot whatever its zone says (vr_body.cpp updateHotspots), so the take goes. The shotgun's
// "reach again" and "grip" end 2-3 units over the pouch, out of its zone: the second take had worked only because the
// hand's own pose, which the keys' starts were offsets from, sank as the fist guard let go (flatplay::propInFist).
[[nodiscard]] bool takesAtPouch(int h);
// The gun in hand `h` posed by a procedural reload (a trip's or the lock's): flat play's open pose of a broken-open super
// shotgun or a swung-out revolver (vr_flatreload.cpp openFrame) eases out for it, the keys' tilt alone, as the studio shows.
[[nodiscard]] bool posesGun(int h);
// The lock's gun in hand `h` drawn open (reloadstudio3): the super shotgun broken open, the revolver's cylinder swung out,
// on the keys a real reload has it open (from an Open key played to a Close key; or open already), as the game draws it.
[[nodiscard]] bool lockOpens(int h);
// The weapon flags (STAT_QVR_WEAPONFLAGS) the game would have for the lock's gun in `h` on the locked key: broken open
// (the super shotgun), its magazine out (an Eject key played, no Insert since: the magazine drawn out, the magazine's
// grip gone, so the gun is held as in a real reload); `flags` as they are for any other gun.
[[nodiscard]] int lockWeaponFlags(int h, int flags);
// The revolver's state bits (STAT_QVR_REVOLVER) the same: swung out, its spent shells out (flat play's swing-out).
[[nodiscard]] int lockRevolverBits(int h, int bits);
// The key-pose lock (vr_flat_prl_lock, prlfix: to tune the poses) holding a taped pair in the free hand: that hand and
// the pair's size (vr_view.cpp prlPair draws it); false: no pair to draw.
[[nodiscard]] bool lockPair(int& hand, float& scale);
// Its skin (reloadmuzzle: the revolver's slugs, 1).
[[nodiscard]] int lockItemSkin();
// Where that pair is for the hand drawn at `handPos` turned `handRot` (hands::State angles), and its model's axes
// (forward, left, up): as it sat in the hand at the last real take (a default before one).
[[nodiscard]] glm::vec3 lockPairPlace(const glm::vec3& handPos, const glm::vec3& handRot, glm::mat3& axes);
// The model drawn for it: the taped pair, a magazine gun's magazine (reloadmags; QC VR_Reload_MagModel's), a launcher's
// round or the revolver's slugs (reloadmuzzle).
[[nodiscard]] const char* lockItemModel();
// Whether flat-screen play shows the ammo pouch (the server says the procedural reload is on: STAT_QVR_FLATRELOAD's
// 64), vr_body.cpp ammoPouchEnabled.
[[nodiscard]] bool pouchShown();
// Flat-screen play's own nudge of the pouch (vr_flat_ammo_pouch_x/y/z in the body's frame of yaw `bodyYaw`) while it is
// shown there; zero otherwise (vr_body.cpp ammoPouchPosition).
[[nodiscard]] glm::vec3 pouchOffset(float bodyYaw);
// And its turn (vr_flat_ammo_pouch_pitch/yaw/roll) and its size (vr_flat_ammo_pouch_scale in place of the headset's
// `headsetScale`), vr_view.cpp setupAmmoPouch.
[[nodiscard]] glm::vec3 pouchTurn();
[[nodiscard]] float     pouchScale(float headsetScale);

// The Reload Studio's readouts (vr_reloadstudio.cpp): the lock (its key from 0, its share; the gun it would hold and
// its weapon ID), the trip (its gun's weapon, its key, share), the item's gap to its destination now and as the last
// insert's key reached its end (the success readout), and the counts.
struct Status
{
    bool  locked{false};
    int   lockKey{-1};
    float lockShare{1.f};
    int   lockGun{-1};
    int   lockWeapon{0};
    bool  tripOn{false};
    int   tripWeapon{0};
    int   tripKey{-1};
    float tripShare{0.f};
    bool  tripFromAsLock{false}; // reloadstudio4: the trip's key starts where the lock starts it
    bool  tripStartedOpen{
        false}; // reloadstudio5: the trip took an open pose over at its start (the gun broken open, swung out)
    bool        tripEnding{false};
    float       portGap{-1.f};
    float       insertGap{-1.f};
    int         trips{0}, seated{0}, dropped{0}, cancels{0}, failsafes{0};
    const char* lastCancel{"-"};
};
[[nodiscard]] Status status();
// The locked key's free hand as drawn (its place and turn) and the frame its offsets are in (a place and its axes:
// forward, left, up; the gun hand's for the destination's keys, the body's otherwise) and the key's target
// (reloadsys::Target): the studio's gizmo. False: not locked.
bool lockFrames(glm::vec3& framePos, glm::mat3& frameAxes, glm::vec3& handPos, glm::vec3& handRot, int& kind);
// reloadstudio2: the locked key's gun hand as drawn (its place and turn), the body's frame its moves are in (forward, right;
// up +z) and its side (1: the right hand's; -1 the left's: its turns' yaw and roll and its "in" mirrored). False: not locked.
bool lockGunFrame(glm::vec3& handPos, glm::vec3& handRot, glm::vec3& bodyFwd, glm::vec3& bodyRight, float& side);

// reloadstudio2 (his note item 11): the free hand and the item in it as drawn this frame -- the lock's or a real
// reload's -- in the drawn gun hand's frame (forward, left, up; turns as the angles of the relative axes): the hand
// placed (before the grasp), the hand entity drawn (after the grasp's palm move), the item, the item in the placed
// hand's own frame, the grasp's palm move (rig units) and turn (degrees), what it wraps (0 nothing, 1 a held thing, 2 a
// weapon), the five fingers' curls. vr_flatprocreload_pose prints it; the studio's pose test compares the lock's with a
// held real reload's (vr_flat_prl_hold).
struct PoseSample
{
    bool      lock{false};
    int       key{-1};
    float     t{0.f};
    glm::vec3 handPos{0.f}, handRot{0.f}, drawnPos{0.f}, drawnRot{0.f};
    bool      item{false};
    glm::vec3 itemPos{0.f}, itemRot{0.f}, inHandPos{0.f}, inHandRot{0.f};
    float     palmMove{0.f}, palmTurn{0.f};
    int       wraps{0};
    bool onGrip{false}; // reloadstudio4: the free hand drawn on (or easing off) the gun's grip or its stance's hotspot
    bool fromPin{
        false}; // reloadstudio6: a real trip's first key, its free hand set off from a pinned grip (the launchers'):
                // the pin and vr_twohand's hold let go on their own clocks, not the keys' (the lock shows neither)
    float       curl[5]{};
    const char* itemModel{""}; // (the item's model's name)
    int         itemFrame{0};
    glm::vec3   gunAt{0.f}, gunRot{0.f},
        freeAt{0.f}; // (the gun hand and the free hand off the player's origin; the gun hand's angles)
    // reloadstudio4: both hands as drawn in the body's frame (off the player's origin, turned by the body's yaw:
    // forward, left, up; turns as the angles of the relative axes), the view's pitch and the body's yaw off the view's.
    glm::vec3 freeBodyPos{0.f}, freeBodyRot{0.f}, gunBodyPos{0.f}, gunBodyRot{0.f};
    float     viewPitch{0.f}, bodyOffView{0.f};
    // reloadfix8: what the keys aimed the free hand at, in the gun hand's game frame: the port measured (and its opening's
    // way), the item's place and reference in the hand (the match test prints them where studio and game part).
    glm::vec3 portIn{0.f}, faceIn{0.f}, itemAt{0.f}, itemRef{0.f};
    glm::vec3 gunOff{0.f}; // the gun hand as drawn off its game pose (hands::current), in the drawn gun hand's frame
};
bool poseSample(PoseSample& out);
// reloadstudio4 (the studio's match test): a real reload's pose sample taken at each frame's start (as drawn last
// frame, with the key and share it was drawn at: the two in step), the frame it was taken; the key's start as the
// lock's (the keys before it played to their ends, in order), an ending's key.
struct TripSample
{
    int        frame{-1};
    int        key{-1};
    float      t{0.f};
    bool       fromAsLock{false};
    bool       ending{false};
    float      prevT{0.f}; // the share the key before got to (1: done; less: cut short, a round seated on the way)
    PoseSample pose;
};
// The samples taken so far (a running count) and sample `i` of them (false: not kept, the last 16 are).
[[nodiscard]] int tripSampleCount();
bool              tripSampleAt(int i, TripSample& out);

} // namespace qvr::flatprocreload
