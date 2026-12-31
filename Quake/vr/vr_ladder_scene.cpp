#include "vr_ladder_pose.hpp"
#include "vr_mem.hpp"
namespace qvr::ladders
{
namespace
{
struct Scene
{
    za::Vector<Pose> poses;
};
mem::Cache<Scene> scene{"ladder poses", mem::MapChange};
} // namespace
za::Vector<Pose>& tubePoses()
{
    return scene.poses;
}
} // namespace qvr::ladders
