#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Container/Vector.hpp"
struct qmodel_s;
struct aliashdr_t;
namespace qvr::anchor
{
struct DrawnPoses;
glm::vec3 sampleVertex(const aliashdr_t* hdr, const DrawnPoses& poses, int v, int zero, float zeroBlend);
void      restVertices(const aliashdr_t* hdr, int pose, za::Vector<glm::vec3>& rest);
void      sampleVertices(const aliashdr_t*      hdr,
                         const DrawnPoses&      poses,
                         int                    zero,
                         float                  zeroBlend,
                         za::Vector<glm::vec3>& rest,
                         za::Vector<glm::vec3>& now);
[[nodiscard]] const aliashdr_t* quakeHeader(const qmodel_s* model);
[[nodiscard]] glm::vec3         sample(const qmodel_s*   model,
                                       const aliashdr_t* hdr,
                                       const char*       text,
                                       const DrawnPoses& poses,
                                       int               zero,
                                       float             zeroBlend);
} // namespace qvr::anchor
