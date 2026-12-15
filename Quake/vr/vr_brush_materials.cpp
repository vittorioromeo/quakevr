#include "q_types.h"
#include "common.h"
#include "vr_brush_materials.hpp"
#include "vr_process.hpp"
#include "Zancle/Math/Abs.hpp"
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>

namespace qvr::brushes
{
namespace
{
mem::Process<MaterialView> materials{};
}

void attachMaterials(const MaterialView& view)
{
    materials = view;
}

const MaterialView* materialView()
{
    return materials.generated ? &materials : nullptr;
}
} // namespace qvr::brushes

namespace qvr::lightfixtures
{
bool lightTexture(const char* name)
{
    return name && name[0] != '*' && q_strncasecmp(name, "sky", 3) != 0 &&
           (q_strcasestr(name, "light") || q_strcasestr(name, "lite"));
}

bool onDark(const za::Vector<Dark>& dark, const glm::dvec3& p, const glm::dvec3& n)
{
    for (const Dark& d : dark)
    {
        if (glm::dot(d.normal, n) > 0.99 && za::abs(glm::dot(d.normal, p) - d.dist) < 1.0 &&
            glm::all(glm::greaterThan(p, d.lo - 1.0)) && glm::all(glm::lessThan(p, d.hi + 1.0)))
        {
            return true;
        }
    }
    return false;
}
} // namespace qvr::lightfixtures
