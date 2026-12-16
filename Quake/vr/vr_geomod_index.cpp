#include "vr_geomod.hpp"
#include "vr_geomod_index.hpp"

namespace qvr::geomod
{
// The world reset in vr_geomod.cpp must join both the promote and classify jobs
// before clearing these arrays. Keep capacity across maps and advance the version
// even on a load into the same BSP.
namespace detail
{
mem::Cache<CarveIndex> carveIndex{"carve index", mem::Never};
} // namespace detail

int boxCount()
{
    return static_cast<int>(detail::carveIndex.boxes.size() / 2);
}

void box(int i, glm::vec3& lo, glm::vec3& hi)
{
    lo = glm::vec3{detail::carveIndex.boxes[static_cast<za::SizeT>(i) * 2]};
    hi = glm::vec3{detail::carveIndex.boxes[static_cast<za::SizeT>(i) * 2 + 1]};
}

const za::Vector<glm::dvec3>& boxList()
{
    return detail::carveIndex.boxes;
}

const za::Vector<int>& promotedList()
{
    return detail::carveIndex.promoted;
}

unsigned version()
{
    return detail::carveIndex.version;
}

bool staging()
{
    return detail::carveIndex.staging;
}
} // namespace qvr::geomod
