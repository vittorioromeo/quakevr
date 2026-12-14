#pragma once
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
struct edict_s;
namespace qvr
{
struct VrMove;
}
namespace qvr::hands
{
struct State;
}
namespace qvr::lighter
{
bool  held(int hand);
int   heldHand();
bool  enabled();
int   frame();
float scale();
bool  loose();
bool  loosePose(glm::vec3& pos, glm::quat& rot);
void  update(const hands::State& s);
void  init();
void  flatKey();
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

void sampleWicks(); // server fire on decorative growth

// The player whose lighter reaches this fuse, or null.
[[nodiscard]] edict_s* touchesFuse(const glm::vec3& a, const glm::vec3& b);

void reset();
bool button(int hand, bool grip, bool pressed);
} // namespace qvr::lighter
