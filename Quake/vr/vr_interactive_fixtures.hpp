#pragma once
#include <glm/fwd.hpp>
namespace qvr::carveobs
{
struct View;
}
namespace qvr::interactive
{
// Only present in a build with the renderer and interactive fixtures.
struct Tests
{
    void (*start)(const carveobs::View&);
    void (*dazzleFrame)(bool signedOn);
    void (*dazzleShutdown)();
    void (*bore)(const glm::vec3&, const glm::vec3&);
};
#ifdef QVR_SERVER_TU
void registerTests();
#endif
#ifndef QVR_CLIENT_TU
void attach(const Tests&);
#endif
const Tests& tests();
} // namespace qvr::interactive
