#pragma once
#include "Zancle/Container/Array.hpp"
#include <glm/vec3.hpp>
namespace qvr::ragtool
{
// One local editor for one subject. The server owns the simulation.
// The page can see only the owner and the list of rigged models.
constexpr int mostModels = 128;
struct Panel
{
    bool on{};
    bool pendingLaunch{};
    int  seat{};
    // The models: the toolgun's spawn list's monsters with a rig, available now.
    za::Array<int, mostModels> models{};
    int                        modelCount{0};
    bool                       listed{false};
    int                        listings{0}; // the lists made (the menu's Ragdoll Tool page built again: modelsListed)
};

struct Workbench
{
    const Panel* panel;
    void (*launch)();
    void (*start)();
    bool (*cameraFocus)(int seat, glm::vec3& focus);
    void (*moveGoal)(int seat, const glm::vec3& delta);
    void (*showSubject)(int seat, float scale);
    const char* (*status)();
};
#ifdef QVR_SERVER_TU
void install(const Workbench&);
#endif
const Workbench* workbench();
void             registerOverlay();
bool             owns(int seat);
} // namespace qvr::ragtool
