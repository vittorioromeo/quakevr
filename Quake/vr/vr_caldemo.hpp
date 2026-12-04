// vr_caldemo.hpp -- the calibration's demonstration figure (calibux; the author, 2026-12-04: "changing the stickman for an
// actual player model IK so that it looks a bit nicer [...] and it would be cool if this player model was holding
// controllers in their hands"). Your own body model (its build, your look), posed by the body's IK (avatar::poseOther)
// from a head and two hands, a jointed hand on each (view::solveHands, as a bot's are placed from its controllers)
// holding a controller (progs/vrcontroller.mdl: make_vrcontroller.py), its trigger lit while it is held. It stands
// 1.7 m in front of you and faces you as a mirror does (your left hand's moves on your left). Body Calibration's poses
// (vr_bodycal.cpp, the stickman before), VR Calibration's standing figure (vr_setup.cpp) and Floor Calibration's
// demonstration (vr_floorcal.cpp: hold the trigger, crouch, touch the floor with that controller, rub, let go).

#pragma once

#include <glm/vec3.hpp>

struct entity_s;
typedef struct entity_s entity_t;

namespace qvr::hands
{
struct State;
}
namespace qvr::view
{
struct ViewEntity;
}

namespace qvr::caldemo
{

// A pose of the figure, in your own body's frame as a mirror shows it (as the stickman's: metres of the modelled body,
// 1.646 m to the eyes; x forward, y your left, z up from the floor between your feet). [0] the hand on your left (the
// figure's right), [1] the one on your right.
struct Pose
{
    glm::vec3 eye{0.f, 0.f, 1.646f};
    float     pitch{0.f};                                                               // the head's, degrees down
    glm::vec3 grip[2]{glm::vec3{0.02f, 0.26f, 0.84f}, glm::vec3{0.02f, -0.26f, 0.84f}}; // each controller's grip
    glm::vec3 point[2]{glm::vec3{0.f, 0.f, -1.f}, glm::vec3{0.f, 0.f, -1.f}};           // where each controller points
    glm::vec3 up[2]{glm::vec3{1.f, 0.f, 0.f}, glm::vec3{1.f, 0.f, 0.f}};                // ... and its top's way
    bool      trigger[2]{false, false};                                                 // its trigger held (lit)
    // Body Calibration's poses (calibux2): each arm exactly so, from the body's own shoulders at its own bones' lengths
    // (avatar::Subject::exactArms): the upper arm along `upper`, the forearm along `fore`, the hand along `point` (its
    // controller placed to put the hand's wrist there; the grips above only the first frame's guess).
    bool      arms{false};
    glm::vec3 upper[2]{glm::vec3{0.f, 0.f, -1.f}, glm::vec3{0.f, 0.f, -1.f}};
    glm::vec3 fore[2]{glm::vec3{0.f, 0.f, -1.f}, glm::vec3{0.f, 0.f, -1.f}};
};

// The figure shown this frame `metres` ahead of where `yaw` looks from `s` (the head), on the floor under it, in pose
// `p`. False: it can't be (no body model, no jointed hand, not in a game): the caller draws its stickman instead.
bool show(const hands::State& s, float yaw, const Pose& p);
// The standing pose (arms down, the controllers pointing down).
[[nodiscard]] Pose standing();
// Floor Calibration's demonstration at `t` seconds into it (a loop): squeeze the trigger, crouch, touch the floor with
// that controller (your right hand's: the figure's left), rub it, let go of the trigger, stand.
[[nodiscard]] Pose     floorDemo(float t);
inline constexpr float floorDemoSeconds = 7.f;

// Where the figure stands (calibux2, the author 2026-12-04: "stay still in place and not move along with the player"):
// fixed in the world from when it is first shown (aheadMetres in front of where you looked then); in the calibration
// room at the map's place for it ("_caldemo": just in front of the front board, facing the calibration spot).
// The calibration's floating words' drop below the eyes (metres; theirs `drop`): in the calibration room above the eyes
// instead, before the front board and over the figure standing in front of it.
[[nodiscard]] float textDrop(float drop);

// VR_AddMpAvatars: the figure (shown this frame or the last) posed and its entities added.
void addEntities();
// VR_AliasBonePoses: the figure's jointed hands' skinning matrices (their count; 0: not one of its entities).
[[nodiscard]] int bonePoses(const entity_t* e, const float** matrices);
// The figure's view entity `e` is (VR_AliasMirrored, the renderer's per-axis scale), or nullptr.
[[nodiscard]] const view::ViewEntity* find(const entity_t* e);
// What `e` is of the figure: 1 a hand, 2 the body, 0 not the figure's (its look: your own, view::lookOf).
[[nodiscard]] int lookKind(const entity_t* e);

// vr_caldemo <off | stand | floor | body step 0..6>: the figure shown in front of you until "off" (Debug > Calibration
// Figure; the screenshots). vr_caldemo_test: each demonstration posed and drawn (the body posed with its head at the
// pose's, the hands' wrists at the controllers, the floor demo's controller at the floor, the trigger lit only while
// held). Ends "caldemo_test: N passed, M failed".
void init();

} // namespace qvr::caldemo
