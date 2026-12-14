#pragma once
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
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
bool  lit();
float scale();
bool  loose();
bool  loosePose(glm::vec3& pos, glm::quat& rot);
void  update(const hands::State& s);
void  init();
void  flatKey();
void  flame();
void  writeMove(VrMove& move);
bool  touchesFuse(const glm::vec3& a, const glm::vec3& b);
void  reset();
bool  button(int hand, bool grip, bool pressed);
} // namespace qvr::lighter
