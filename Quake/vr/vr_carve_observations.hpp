// Render observations for the carve tests. No client state crosses the boundary.
#pragma once
#if !defined(QVR_INTERACTIVE_TEST_TU)
    #error "Carve observations require an interactive test"
#endif
#include <glm/vec3.hpp>
namespace qvr::brushes
{
struct SlotLightCheck;
}
namespace qvr::brushlight
{
struct LightView;
}
namespace qvr::carveobs
{
enum class Kind
{
    Moss,
    Web
};
struct Shadows
{
    int lights, redraws;
};
// Registered once before the console tests. The host can inspect the results
// or drive the fixture without importing client state or an entire renderer.
struct View
{
    Shadows (*shadows)();
    bool (*received)(int);
    const unsigned char* (*craterVis)(const glm::vec3&); // borrowed until next PVS query
    double (*camera)(int seat, glm::dvec3& origin, glm::dvec3& direction);
    bool (*playerFits)(const glm::vec3&);
    int (*drawn)(int); // -1 when the client has no such model
    unsigned (*dropped)(Kind);
    void (*near)(Kind, const glm::vec3&, float, int&, int&, glm::vec3*);
    brushes::SlotLightCheck (*checkSlotLight)(bool);
    bool (*faceLight)(int, int, double&, bool&);
    bool (*rebakeCheck)(int&, int&, unsigned&);
    bool (*surfaceHolds)(const void*, const void*, const glm::dvec3&, double);
    void (*setLate)(int);
    void (*lateCounts)(int&, int&);
    bool (*lightInfo)(int, glm::dvec3&, double&, int&);
    int (*pending)();
    int (*lightCount)();
    bool (*lightView)(int, brushlight::LightView&);
    double (*lightShareAt)(int, const glm::dvec3&, const glm::dvec3&);
    void (*setOutsideSkip)(bool);
    glm::dvec3 (*minlightBytes)();
    void (*setMinlight)(const glm::dvec3&);
};
void        attach(const View& source);
const View& view();
} // namespace qvr::carveobs
