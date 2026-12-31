#pragma once

#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Client-only header included by server code"
#endif
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
namespace qvr
{
class SeatStep;
}

namespace qvr
{
struct VrMove;
}
namespace qvr::hands
{
struct State;
}
namespace qvr::savefx
{
struct Writer;
struct Reader;
} // namespace qvr::savefx
namespace qvr::lighter
{
void  save(savefx::Writer&);
void  restore(savefx::Reader&);
bool  held(int hand);
int   heldHand();
bool  enabled();
int   frame();
float scale();
bool  loose();
bool  hovered();
bool  hovered(int hand);
void  updateHover(const hands::State& game);
bool  loosePose(glm::vec3& pos, glm::quat& rot);
void  update(const SeatStep& own, const hands::State& s);
void  init();
void  flatKey();
void  flatStrike();
bool  busy(int h);
void  flatStow();
void  flatSwap();
void  flatStowThen(int impulse);
void  flatStowThenWheel(int hand, int key);
bool  flatChanging();
void  flatFrame();
float flatReach(int h);
void  flame();
void  writeMove(VrMove& move);

void reset();
bool button(int hand, bool grip, bool pressed);
} // namespace qvr::lighter
