# Recast/Detour (vendored: Recast and Detour only)

Mikko Mononen's navigation-mesh toolset, zlib licence (`License.txt`).

- Upstream: https://github.com/recastnavigation/recastnavigation, tag `v1.6.0` (commit `6dc1667`)
- Archive: `recastnavigation-1.6.0.zip` (GitHub's tag archive, 1.3 MB), SHA-256
  `8B50C62177249554B226514B307E6C529934A62B3926822777BF6ABB8906A155`
- Vendored: `Recast/Include`, `Recast/Source` (without `RecastLayers.cpp`: DetourTileCache's layers, unused),
  `Detour/Include`, `Detour/Source`, `License.txt`. Not vendored: DetourCrowd, DetourTileCache, DebugUtils,
  RecastDemo, Tests, the CMake files.
- Local changes, each marked `QVR:`, in Detour only: far one-way off-mesh links for teleporters (`DetourNavMesh`);
  store exactly one BV tree leaf per ground polygon and check its scratch allocation (`DetourNavMeshBuilder`),
  validate replacements before releasing live obstacle tiles (`DT_TILE_QVR_REPLACE` in `DetourNavMesh`),
  `findPathQvr`, `findPath`'s results in less time, with its open list and a node pool of a bucket a node
  (`DetourNavMeshQuery`, `DetourNode`; `vr_nav_pathbench` compares the two searches).

Used by `Quake/vr/vr_nav.cpp` (docs/vr-port/NAVMESH.md). Built as its own static library, always optimised without its
asserts (NDEBUG), Debug builds too, warnings off: `Quake/vr/vr.cmake` (`qvr_recast`), `Quake/vr/vr.mk` (the Makefiles). Its allocations go through
`rcAlloc` / `dtAlloc`, whose default is malloc: the process's C heap, which is mimalloc (`vr_crtheap.c`), so no custom
allocator is installed.
