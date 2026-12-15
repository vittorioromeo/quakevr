// Shared scene resources. A listen server and its views use one BSP. A remote
// connection publishes its own replica, independently of any player's view.
#pragma once
struct qmodel_s;
namespace qvr::mapresources
{
[[nodiscard]] const qmodel_s* world();      // loaded map for rendering and spatial indexes
[[nodiscard]] const qmodel_s* brushWorld(); // also available during server spawn
[[nodiscard]] const qmodel_s* precache();   // while resolving inline models
[[nodiscard]] bool            isReplica(const qmodel_s* map);
[[nodiscard]] bool            vrModels(); // scale and shape policy for this map
} // namespace qvr::mapresources
