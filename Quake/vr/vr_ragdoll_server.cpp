// Authoritative poses and snapshot reads. Caller-owned arrays only last until publish returns.
#include "vr_ragdoll_server.hpp"
#include "vr_local_sink.hpp"
#include "vr_ragdoll_skin.hpp"
#include "vr_shared_world.hpp"
#include <glm/geometric.hpp>
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Base/Memcpy.hpp"

namespace qvr::ragdoll::server
{
namespace
{
// Index by edict without reserving bone arrays for every unrelated entity.
enum class SnapshotState
{
    Exact,
    First,
    Compare,
    Cached
};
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

    SnapshotState snapshot{SnapshotState::Exact};

    void changed(bool looseCorpse)
    {
        if (!looseCorpse)
            snapshot = SnapshotState::Exact;
        else if (snapshot == SnapshotState::Exact)
            snapshot = SnapshotState::First;
        else if (snapshot == SnapshotState::Cached)
            snapshot = SnapshotState::Compare;
    }

    [[nodiscard]] NetPose pose() const
    {
        return {rig, bodies, cut, bleeds, scale, poseTime, rot.data(), pos.data()};
    }
};

// Solver drift in an otherwise quiet body changes the timestamp and causes a delta
// every tick. Compare to the last snapshot pose, never the previous simulation
// step, so small movements accumulate and a slowly sliding body is still sent.
[[nodiscard]] bool nearReference(const Record& now, const Record& sent)
{
    if (now.rig != sent.rig || now.bodies != sent.bodies || now.scale != sent.scale || now.cut != sent.cut ||
        now.bleeds != sent.bleeds || now.poseTime < sent.poseTime)
        return false;
    constexpr float maxShift = 0.125f;      // one root position unit on the wire
    constexpr float minDot   = 0.99999048f; // cos(0.5 degrees / 2), q and -q represent the same turn
    for (int b = 0; b < now.bodies; ++b)
    {
        const auto i = static_cast<za::SizeT>(b);
        const auto d = now.pos[i] - sent.pos[i];
        if (glm::dot(d, d) > maxShift * maxShift || za::fabs(glm::dot(now.rot[i], sent.rot[i])) < minDot)
            return false;
    }
    return true;
}

struct Store
{
    za::Vector<int>    byNum; // dense index + 1, zero for absent
    za::Vector<Record> active;
    // Allocated only for remote snapshots of unheld corpses, indexed like active.
    za::Vector<Record> reference;

    [[nodiscard]] int index(int num) const
    {
        return num > 0 && num < static_cast<int>(byNum.size()) ? byNum[static_cast<za::SizeT>(num)] - 1 : -1;
    }

    [[nodiscard]] NetPose forSnapshot(za::SizeT i)
    {
        auto& current = active[i];
        if (current.snapshot == SnapshotState::Exact)
            return current.pose();
        if (current.snapshot == SnapshotState::Cached)
            return reference[i].pose(); // same simulation step for every recipient
        if (i >= reference.size())
            reference.resize(active.size());
        auto& sent = reference[i];
        if (current.snapshot == SnapshotState::First || !nearReference(current, sent))
            sent = current;
        current.snapshot = SnapshotState::Cached;
        return sent.pose();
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

bool snapshotPose(int num, NetPose& out)
{
    auto&     store = records.get();
    const int i     = store.index(num);
    if (i < 0)
        return false;
    out = store.forSnapshot(static_cast<za::SizeT>(i));
    return true;
}

// Exercise actual snapshot selection without modifying live edicts or the local view.
bool testSnapshotRest()
{
    Store fixture;
    auto& r  = fixture.ensure(1);
    r.bodies = 2;
    r.rot[0] = r.rot[1] = glm::quat{1.f, 0.f, 0.f, 0.f};
    r.pos[0] = r.pos[1] = glm::vec3{0.f};
    const auto sample   = [&](double time, bool loose)
    {
        r.poseTime = time;
        r.changed(loose);
        return fixture.forSnapshot(0).time;
    };
    if (sample(1, true) != 1)
        return false;
    r.pos[1].x = 0.07f;
    r.rot[0]   = -r.rot[0];
    if (sample(2, true) != 1 || fixture.forSnapshot(0).time != 1 || r.pose().time != 2)
        return false;
    r.pos[1].x = 0.14f; // two subthreshold steps together must trigger an update
    if (sample(3, true) != 3)
        return false;
    r.rot[1] = glm::normalize(glm::quat{1.f, 0.01f, 0.f, 0.f});
    if (sample(4, true) != 4)
        return false;
    r.cut = 2;
    return sample(5, true) == 5 && sample(6, false) == 6 && sample(7, true) == 7;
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
             bool             bleeds,
             bool             looseCorpse)
{
    if (num <= 0 || !rig || bodies <= 0 || bodies > maxBones)
        return;
    auto& r = records.get().ensure(num);
    r.changed(looseCorpse);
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
    r.changed(false); // asleep: send the exact final pose once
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
        store.active[index] = store.active.back();
        store.active[index].changed(false); // the compacted slot had a different owner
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
    store.reference.clear();
    store.active.clear();
    store.byNum.clear();
    if (const auto* view = local.get())
        view->clear();
}

} // namespace qvr::ragdoll::server
