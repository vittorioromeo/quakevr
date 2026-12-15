// Authoritative poses and snapshot reads. Caller-owned arrays only last until publish returns.
#include "vr_ragdoll_server.hpp"
#include "vr_local_sink.hpp"
#include "vr_ragdoll_skin.hpp"
#include "vr_shared_world.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Base/Memcpy.hpp"

namespace qvr::ragdoll::server
{
namespace
{
// Index by edict without reserving bone arrays for every unrelated entity.
struct Record
{
    int                            num{};
    const Rig*                     rig{};
    int                            bodies{};
    za::U32                        cut{};
    bool                           bleeds{};
    float                          scale{};
    double                         poseTime{}, stepTime{};
    za::Array<glm::quat, maxBones> rot{};
    za::Array<glm::vec3, maxBones> pos{};

    [[nodiscard]] NetPose pose() const
    {
        return {rig, bodies, cut, bleeds, scale, poseTime, rot.data(), pos.data()};
    }
};

struct Store
{
    za::Vector<int>    byNum; // dense index + 1, zero for absent
    za::Vector<Record> active;

    [[nodiscard]] int index(int num) const
    {
        return num > 0 && num < static_cast<int>(byNum.size()) ? byNum[static_cast<za::SizeT>(num)] - 1 : -1;
    }

    Record& ensure(int num)
    {
        const auto n = static_cast<za::SizeT>(num);
        if (n >= byNum.size())
            byNum.resize(n + 32, 0);
        int& id = byNum[n];
        if (!id)
        {
            active.emplaceBack();
            id                = static_cast<int>(active.size());
            active.back().num = num;
        }
        return active[static_cast<za::SizeT>(id - 1)];
    }
};

seat::SharedWorld<Store, seat::Replication::Replicated> records{"ragdoll snapshots"};
seat::LocalSink<View>                                   local;

} // namespace

void attach(const View& view)
{
    local.attach(view);
}

bool published(int num)
{
    return records.get().index(num) >= 0;
}

bool serverPose(int num, NetPose& out)
{
    const Store& store = records.get();
    const int    i     = store.index(num);
    if (i < 0)
        return false;
    out = store.active[static_cast<za::SizeT>(i)].pose();
    return true;
}

bool skinnedVertices(int num, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals)
{
    NetPose pose;
    return serverPose(num, pose) && skin(pose, out, normals);
}

void publish(int              num,
             const Rig*       rig,
             int              bodies,
             const glm::quat* rot,
             const glm::vec3* pos,
             float            scale,
             double           time,
             int              heldBy,
             za::U32          cut,
             bool             bleeds)
{
    if (num <= 0 || !rig || bodies <= 0 || bodies > maxBones)
        return;
    auto& r    = records.get().ensure(num);
    r.rig      = rig;
    r.bodies   = bodies;
    r.cut      = cut;
    r.bleeds   = bleeds;
    r.scale    = scale;
    r.stepTime = r.poseTime = time;
    const auto count        = static_cast<za::SizeT>(bodies);
    ZA_MEMCPY(r.rot.data(), rot, count * sizeof(*rot));
    ZA_MEMCPY(r.pos.data(), pos, count * sizeof(*pos));
    if (const auto* view = local.get())
        view->pose(num, r.pose(), heldBy);
}

bool republish(int num, const Rig* rig, double time)
{
    Store&    store = records.get();
    const int i     = store.index(num);
    if (i < 0)
        return false;
    Record& r = store.active[static_cast<za::SizeT>(i)];
    if (r.rig != rig || !(time > r.stepTime) || time - r.stepTime >= 0.1)
        return false;
    // Keep poseTime unchanged for delta compression while local interpolation advances.
    r.stepTime = time;
    if (const auto* view = local.get())
        view->still(num, r.pose(), time);
    return true;
}

void unpublish(int num)
{
    Store&    store = records.get();
    const int i     = store.index(num);
    if (i < 0)
        return;
    const auto index = static_cast<za::SizeT>(i);
    if (index + 1 != store.active.size())
    {
        store.active[index]                                          = store.active.back();
        store.byNum[static_cast<za::SizeT>(store.active[index].num)] = i + 1;
    }
    store.active.popBack();
    store.byNum[static_cast<za::SizeT>(num)] = 0;
    if (const auto* view = local.get())
        view->remove(num);
}

void unpublishAll()
{
    auto& store = records.get();
    store.active.clear();
    store.byNum.clear();
    if (const auto* view = local.get())
        view->clear();
}

} // namespace qvr::ragdoll::server
