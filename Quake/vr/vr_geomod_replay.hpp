// The networking side can replay decoded edits on the replica, never on a hosted map.
#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
namespace qvr::brushes
{
struct Journal;
}
namespace qvr::geomodnet
{
namespace wire
{
struct Op;
}
struct DoorReport
{
    int     count;
    za::U32 hash;
};
struct WorldOps
{
    void (*prepare)();
    bool (*edit)(const wire::Op& op, bool live, brushes::Journal& changes);
    bool (*pieces)(const wire::Op& op, brushes::Journal& changes); // false: no room, nothing changed
    void (*undo)(const brushes::Journal& changes, const za::Vector<glm::dvec3>& previous);
    bool (*textureAt)(const glm::dvec3& point, const glm::dvec3& normal, char (&texture)[16]);
    DoorReport (*doors)();
    int (*records)();
    void (*printStats)();
    void (*joinStage)(); // geomod::joinStage, previewRunning
    bool (*previewRunning)();
};
const WorldOps& runtime();
#if !defined(QVR_CLIENT_TU)
void bind(const WorldOps& ops);
void registerSender();
#endif
} // namespace qvr::geomodnet
