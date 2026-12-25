#include "q_types.h"
#include "progs.h"
#include "server.h"
#include "vr_drawnpose.hpp"

namespace qvr::drawnpose
{
namespace
{
int viewNum(edict_t* ent)
{
    return sv.active && ent && !ent->free ? NUM_FOR_EDICT(ent) : 0;
}
} // namespace
Source bone(edict_t* ent, int b, rigpose::Rigid& out, float& scale)
{
    return bone(viewNum(ent), b, out, scale);
}
bool armedMesh(edict_t* ent, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals, za::U32* build)
{
    return armedMesh(viewNum(ent), out, normals, build);
}


bool armedMeshView(edict_t* ent, const glm::vec3*& pos, const glm::vec3*& nor, za::SizeT& count, za::U32& build)
{
    return armedMeshView(viewNum(ent), pos, nor, count, build);
}

bool armedBox(edict_t* ent, glm::vec3& lo, glm::vec3& hi, za::SizeT& count)
{
    return armedBox(viewNum(ent), lo, hi, count);
}
} // namespace qvr::drawnpose
