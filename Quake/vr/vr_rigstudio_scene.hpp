#pragma once
#include <glm/vec3.hpp>
namespace qvr::rigstudio::scene
{
// The default camera on a stage at `stage` (the player's start facing `yaw`): its focus and its eye.
constexpr float stageCamYaw = 20.f, stageCamPitch = 10.f, stageCamDist = 90.f, stageCamUp = 24.f;

struct Census
{
    int used{0}, monsters{0}, weapons{0}, records{0}, tanks{0};
    int owned{0}; // the subject's: what it owns, and what those own
    int mineW{0}; // ... of them its held weapons
    int mineT{0}; // ... its worn tanks
    int mineR{0}; // the records its weapons hold
};


struct Stage
{
    glm::vec3 home{}, stage{};
    float     stageYaw{};
};
#ifdef QVR_SERVER_TU
bool   previewPoint(int seat, glm::vec3& at, float& facing);
bool   findStage(int seat, Stage& stage);
bool   protect(int seat, bool enable);
bool   valid(int subject);
void   crowdForTest(int upTo);
bool   angle(int prop, const glm::vec3& at, float& error);
Census census(int subject);
int spawn(int seat, const char* name, bool armed, int weapon, int weapon2, const glm::vec3& at, const glm::vec3& angles);
void hold(int subject, float yaw, bool armed, const glm::vec3& aim, bool on, bool dazzle, bool live, int bayonet);
#endif
} // namespace qvr::rigstudio::scene
