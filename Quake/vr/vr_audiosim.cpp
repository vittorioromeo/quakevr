// vr_audiosim.cpp -- the spatial audio's scene and simulations; see vr_audiosim.hpp and
// docs/vr-port/archive/ROUND21.md, "Spatial audio (Steam Audio)".

#include <stdlib.h>
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_jobs.hpp"
#include "vr_steamaudio.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_profile.hpp"
#include "vr_audiosim.hpp"
#include "vr_brushes.hpp"
#include "vr_geom.hpp"
#include "vr_entlists.hpp"

#include "Zancle/Algorithm/Copy.hpp"
#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Concurrency/LockGuard.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <ctype.h>

namespace qvr::audio
{

// ----------------------------------------------------------------------------
// Space

IPLVector3 toSteam(const glm::vec3& q, float unitsPerMetre)
{
    const float s = 1.f / unitsPerMetre;
    return IPLVector3{-q.y * s, q.z * s, -q.x * s};
}

IPLVector3 dirToSteam(const glm::vec3& q)
{
    return IPLVector3{-q.y, q.z, -q.x};
}

IPLCoordinateSpace3 coordinates(const glm::vec3& pos, const glm::vec3& fwd, const glm::vec3& right, const glm::vec3& up, float unitsPerMetre)
{
    IPLCoordinateSpace3 c{};
    c.right  = dirToSteam(right);
    c.up     = dirToSteam(up);
    c.ahead  = dirToSteam(fwd);
    c.origin = toSteam(pos, unitsPerMetre);
    return c;
}

// ----------------------------------------------------------------------------
// Materials

namespace
{

// Absorption, scattering, transmission (low, middle, high). Absorption after Steam Audio's own presets (concrete,
// wood, metal); transmission is the game's, not physics': a wall lets a monster behind it through quieter and duller,
// not silent (vr_snd_occlusion scales how much of it applies).
const IPLMaterial materials[static_cast<int>(SurfaceMaterial::Count)] = {
    {{0.05f, 0.07f, 0.08f}, 0.20f, {0.25f, 0.08f, 0.02f}}, // Stone
    {{0.11f, 0.07f, 0.06f}, 0.20f, {0.35f, 0.12f, 0.04f}}, // Wood
    {{0.20f, 0.07f, 0.06f}, 0.10f, {0.30f, 0.10f, 0.03f}}, // Metal
    {{0.05f, 0.05f, 0.05f}, 0.30f, {0.90f, 0.85f, 0.80f}}, // Grate
};

bool contains(const char* lower, const char* part)
{
    return ZA_STRSTR(lower, part) != nullptr;
}

} // namespace

SurfaceMaterial materialOf(const char* textureName, bool fence)
{
    if (fence)
    {
        return SurfaceMaterial::Grate;
    }
    char lower[32]{};
    for (int i = 0; i < 31 && textureName && textureName[i]; i++)
    {
        lower[i] = static_cast<char>(tolower(static_cast<unsigned char>(textureName[i])));
    }
    if (contains(lower, "wood") || contains(lower, "plank") || contains(lower, "crate"))
    {
        return SurfaceMaterial::Wood;
    }
    if (contains(lower, "met") || contains(lower, "tech") || contains(lower, "plat") || contains(lower, "door") ||
        contains(lower, "comp"))
    {
        return SurfaceMaterial::Metal;
    }
    return SurfaceMaterial::Stone;
}

const IPLMaterial& material(SurfaceMaterial m)
{
    return materials[za::clamp(static_cast<int>(m), 0, static_cast<int>(SurfaceMaterial::Count) - 1)];
}

// ----------------------------------------------------------------------------
// Meshes

void Mesh::addPolygon(const glm::vec3* points, int count, const glm::vec3& normal, SurfaceMaterial m, float unitsPerMetre)
{
    if (count < 3)
    {
        return;
    }
    // Wound so that the triangles' normals (Steam Audio's: (b - a) x (c - a), right-handed; our change of axes is a
    // rotation, so the Quake winding carries over) face the level: its diffuse reflections go back into the room.
    glm::vec3 n{0.f};
    for (int k = 1; k + 1 < count && glm::dot(n, n) < 1e-6f; k++)
    {
        n = glm::cross(points[k] - points[0], points[k + 1] - points[0]);
    }
    const bool flip = glm::dot(n, normal) < 0.f;
    const int  base = static_cast<int>(vertices.size());
    for (int k = 0; k < count; k++)
    {
        vertices.pushBack(toSteam(points[k], unitsPerMetre));
    }
    for (int k = 1; k + 1 < count; k++)
    {
        IPLTriangle t{};
        t.indices[0] = base;
        t.indices[1] = base + (flip ? k + 1 : k);
        t.indices[2] = base + (flip ? k : k + 1);
        triangles.pushBack(t);
        materials.pushBack(static_cast<IPLint32>(m));
    }
}

void Mesh::addBox(const glm::vec3& mins, const glm::vec3& maxs, bool inward, SurfaceMaterial m, float unitsPerMetre)
{
    const glm::vec3 c[8] = {{mins.x, mins.y, mins.z},
                            {maxs.x, mins.y, mins.z},
                            {maxs.x, maxs.y, mins.z},
                            {mins.x, maxs.y, mins.z},
                            {mins.x, mins.y, maxs.z},
                            {maxs.x, mins.y, maxs.z},
                            {maxs.x, maxs.y, maxs.z},
                            {mins.x, maxs.y, maxs.z}};
    struct Face
    {
        int       v[4];
        glm::vec3 out;
    };
    const Face faces[6] = {// clang-format off
        {{0, 1, 2, 3}, {0.f, 0.f, -1.f}}, {{4, 5, 6, 7}, {0.f, 0.f, 1.f}},  {{0, 1, 5, 4}, {0.f, -1.f, 0.f}},
        {{3, 2, 6, 7}, {0.f, 1.f, 0.f}},  {{0, 3, 7, 4}, {-1.f, 0.f, 0.f}}, {{1, 2, 6, 5}, {1.f, 0.f, 0.f}}};
    // clang-format on
    for (const Face& f : faces)
    {
        const glm::vec3 p[4] = {c[f.v[0]], c[f.v[1]], c[f.v[2]], c[f.v[3]]};
        addPolygon(p, 4, inward ? -f.out : f.out, m, unitsPerMetre);
    }
}

void appendBrushModel(const qmodel_t* model, Mesh& out, float unitsPerMetre)
{
    if (!model || model->type != mod_brush || !model->surfaces)
    {
        return;
    }
    glm::vec3 points[64];
    for (int s = 0; s < model->nummodelsurfaces; s++)
    {
        const msurface_t* surf = model->surfaces + model->firstmodelsurface + s;
        if (surf->flags & (SURF_DRAWSKY | SURF_DRAWTURB))
        {
            continue; // the sky is open; liquids let sound through (their surface is no wall)
        }
        const int count = za::min<int>(surf->numedges, 64);
        for (int e = 0; e < count; e++)
        {
            const int    edge = model->surfedges[surf->firstedge + e];
            const float* v    = edge >= 0 ? model->vertexes[model->edges[edge].v[0]].position
                                          : model->vertexes[model->edges[-edge].v[1]].position;
            points[e]         = geom::vec(v);
        }
        glm::vec3 normal{surf->plane->normal[0], surf->plane->normal[1], surf->plane->normal[2]};
        if (surf->flags & SURF_PLANEBACK)
        {
            normal = -normal;
        }
        const int        texnum = surf->texinfo ? surf->texinfo->texnum : -1;
        const texture_t* tex    = texnum >= 0 && texnum < model->numtextures ? model->textures[texnum] : nullptr;
        out.addPolygon(points, count, normal, materialOf(tex ? tex->name : "", (surf->flags & SURF_DRAWFENCE) != 0), unitsPerMetre);
    }
}

// ----------------------------------------------------------------------------
// Simulation

Simulation::~Simulation()
{
    destroy();
}

bool Simulation::create(int rate, int frameSize, IPLReflectionEffectType reflection, int maxOrder, float maxDuration, int maxRays)
{
    destroy();
    sa = steamaudio::api();
    if (!sa)
    {
        return false;
    }
    IPLSimulationSettings s{};
    s.flags          = static_cast<IPLSimulationFlags>(IPL_SIMULATIONFLAGS_DIRECT | IPL_SIMULATIONFLAGS_REFLECTIONS);
    s.sceneType      = IPL_SCENETYPE_DEFAULT;
    s.reflectionType = reflection;
    s.maxNumOcclusionSamples = 32;
    s.maxNumRays             = maxRays;
    s.numDiffuseSamples      = 32;
    s.maxDuration            = maxDuration;
    s.maxOrder               = maxOrder;
    s.maxNumSources          = 2; // reflections sources only (reverbSource, reverbSecond; phonon.h)
    s.numThreads             = 1; // the task that runs it is the pool's (Steam Audio's own threads are not wanted)
    s.samplingRate           = rate;
    s.frameSize              = frameSize;
    if (sa->iplSimulatorCreate(steamaudio::context(), &s, &simulator) != IPL_STATUS_SUCCESS)
    {
        simulator = nullptr;
        return false;
    }
    type  = reflection;
    order = maxOrder;
    IPLSourceSettings direct{};
    direct.flags = IPL_SIMULATIONFLAGS_DIRECT;
    for (IPLSource& src : sources)
    {
        if (sa->iplSourceCreate(simulator, &direct, &src) != IPL_STATUS_SUCCESS || !src)
        {
            destroy();
            return false;
        }
        sa->iplSourceAdd(src, simulator);
    }
    za::fill(directWasActive, true);
    IPLSourceSettings reverb{};
    reverb.flags = IPL_SIMULATIONFLAGS_REFLECTIONS;
    if (sa->iplSourceCreate(simulator, &reverb, &reverbSource) != IPL_STATUS_SUCCESS || !reverbSource)
    {
        destroy();
        return false;
    }
    sa->iplSourceAdd(reverbSource, simulator);
    if (sa->iplSourceCreate(simulator, &reverb, &reverbSecond) != IPL_STATUS_SUCCESS || !reverbSecond)
    {
        destroy();
        return false;
    }
    sa->iplSourceAdd(reverbSecond, simulator);
    sa->iplSimulatorCommit(simulator);
    {
        const za::LockGuard lock{mutex};
        za::fill(directValid, false);
        reflectionsValid       = false;
        reflectionsSecondValid = false;
    }
    lastDirect = lastReflections = -1e9;
    roomChanged                  = false;
    return true;
}

void Simulation::finishTasks()
{
    directTask.wait();
    reflectionsTask.wait();
}

void Simulation::releaseBuilt(Built& b)
{
    if (b.mesh)
    {
        sa->iplStaticMeshRelease(&b.mesh);
    }
    if (b.scene)
    {
        sa->iplSceneRelease(&b.scene);
    }
    b.mesh  = nullptr;
    b.scene = nullptr;
}

void Simulation::releaseParts()
{
    for (WorldPart& p : worldParts)
    {
        if (p.mesh && scene)
        {
            sa->iplStaticMeshRemove(p.mesh, scene);
        }
        Built b{nullptr, p.mesh, 0, 0.0};
        releaseBuilt(b);
    }
    worldParts.clear();
}

void Simulation::waitParts()
{
    if (!partsBuilding.valid())
    {
        return;
    }
    PartsBuilt p = partsBuilding.get();
    for (Built& b : p.built)
    {
        releaseBuilt(b);
    }
}

void Simulation::partsNow()
{
    if (!partsBuilding.valid())
    {
        return;
    }
    finishTasks();
    applyParts(partsBuilding.get());
}

bool Simulation::buildParts(void (*make)(void* user, za::Vector<Part>& out), void* user)
{
    if (!simulator || !scene || partsBuilding.valid())
    {
        return false;
    }
    // (the scene outlives the build: releaseScene waits for it first)
    auto work = [api = sa, target = scene, make, user, epoch = sceneEpoch]() mutable
    {
        PartsBuilt out;
        out.epoch          = epoch;
        const double     a = Sys_DoubleTime();
        za::Vector<Part> parts;
        make(user, parts);
        const double b = Sys_DoubleTime();
        for (Part& p : parts)
        {
            out.keys.pushBack(p.key);
            out.built.pushBack(buildMesh(api, target, ZA_MOVE(p.mesh)));
        }
        out.makeMs  = (b - a) * 1000.0;
        out.buildMs = (Sys_DoubleTime() - b) * 1000.0;
        return out;
    };
    partsBuilding = sceneLane ? sceneLane->async(ZA_MOVE(work)) : jobs::async(ZA_MOVE(work));
    return true;
}

void Simulation::applyParts(PartsBuilt&& p)
{
    if (p.epoch != sceneEpoch || !scene)
    {
        for (Built& b : p.built)
        {
            releaseBuilt(b); // (made for an older scene: a map since)
        }
        return;
    }
    const double start    = Sys_DoubleTime();
    const auto   contains = [](const za::Vector<int>& v, int key)
    {
        for (const int k : v)
        {
            if (k == key)
            {
                return true;
            }
        }
        return false;
    };
    // Only the parts being replaced leave the scene.
    for (za::SizeT i = worldParts.size(); i-- > 0;)
    {
        WorldPart& w = worldParts[i];
        if (!contains(p.keys, w.key))
        {
            continue;
        }
        if (w.mesh)
        {
            sa->iplStaticMeshRemove(w.mesh, scene);
        }
        Built b{nullptr, w.mesh, 0, 0.0};
        releaseBuilt(b);
        worldParts[i] = worldParts.back();
        worldParts.popBack();
    }
    // The new ones in (an empty one: none).
    int builtTris = 0;
    for (za::SizeT i = 0; i < p.built.size(); i++)
    {
        Built& b = p.built[i];
        if (!b.mesh)
        {
            continue;
        }
        WorldPart w;
        w.key       = p.keys[i];
        w.mesh      = b.mesh;
        w.triangles = b.triangles;
        sa->iplStaticMeshAdd(w.mesh, scene);
        builtTris += w.triangles;
        worldParts.pushBack(w);
    }
    // The map's own world out: the parts stand in for it from now on.
    if (worldMesh)
    {
        sa->iplStaticMeshRemove(worldMesh, scene);
        sa->iplStaticMeshRelease(&worldMesh);
        worldMesh = nullptr;
    }
    sa->iplSceneCommit(scene);
    roomChanged   = true; // Ignore the standing-still delay, preserving the reverb rate and CPU budget.
    PartStats& st = partStatsNow;
    st.parts      = static_cast<int>(worldParts.size());
    st.triangles  = 0;
    for (const WorldPart& w : worldParts)
    {
        st.triangles += w.triangles;
    }
    st.builtTris = builtTris;
    st.makeMs    = p.makeMs;
    st.buildMs   = p.buildMs;
    st.applyMs   = (Sys_DoubleTime() - start) * 1000.0;
}

void Simulation::releaseScene()
{
    waitParts(); // (its meshes are the scene's)
    releaseParts();
    partStatsNow = PartStats{};
    ++sceneEpoch;
    for (Instance& in : instances)
    {
        if (scene)
        {
            sa->iplInstancedMeshRemove(in.mesh, scene);
        }
        sa->iplInstancedMeshRelease(&in.mesh);
    }
    instances.clear();
    instanceAt.clear();
    for (SubScene& sub : subScenes)
    {
        if (sub.mesh)
        {
            sa->iplStaticMeshRelease(&sub.mesh);
        }
        if (sub.scene)
        {
            sa->iplSceneRelease(&sub.scene);
        }
    }
    subScenes.clear();
    if (worldMesh)
    {
        sa->iplStaticMeshRelease(&worldMesh);
    }
    if (scene)
    {
        sa->iplSceneRelease(&scene);
    }
    worldMesh = nullptr;
    scene     = nullptr;
    triangles = 0;
    dirty     = false;
}

void Simulation::destroy()
{
    if (building.valid())
    {
        Built b = building.get();
        for (SubScene& sub : b.subScenes)
        {
            if (sub.mesh)
            {
                sa->iplStaticMeshRelease(&sub.mesh);
            }
            if (sub.scene)
            {
                sa->iplSceneRelease(&sub.scene);
            }
        }
        if (b.mesh)
        {
            sa->iplStaticMeshRelease(&b.mesh);
        }
        if (b.scene)
        {
            sa->iplSceneRelease(&b.scene);
        }
    }
    if (!simulator)
    {
        return;
    }
    finishTasks();
    waitParts();
    releaseScene();
    sceneLane.reset();
    for (IPLSource& src : sources)
    {
        if (src)
        {
            sa->iplSourceRemove(src, simulator);
            sa->iplSourceRelease(&src);
        }
        src = nullptr;
    }
    if (reverbSource)
    {
        sa->iplSourceRemove(reverbSource, simulator);
        sa->iplSourceRelease(&reverbSource);
    }
    reverbSource = nullptr;
    if (reverbSecond)
    {
        sa->iplSourceRemove(reverbSecond, simulator);
        sa->iplSourceRelease(&reverbSecond);
    }
    reverbSecond = nullptr;
    sa->iplSimulatorRelease(&simulator);
    simulator = nullptr;
}

Simulation::Built Simulation::build(const steamaudio::Api* sa, IPLContext context, Mesh&& mesh, za::Vector<SubMesh>&& subs)
{
    Built            b;
    const double     start = Sys_DoubleTime();
    IPLSceneSettings settings{};
    settings.type = IPL_SCENETYPE_DEFAULT;
    if (sa->iplSceneCreate(context, &settings, &b.scene) != IPL_STATUS_SUCCESS)
    {
        b.scene = nullptr;
        return b;
    }
    if (!mesh.triangles.empty())
    {
        IPLStaticMeshSettings ms{};
        ms.numVertices     = static_cast<IPLint32>(mesh.vertices.size());
        ms.numTriangles    = static_cast<IPLint32>(mesh.triangles.size());
        ms.numMaterials    = static_cast<IPLint32>(SurfaceMaterial::Count);
        ms.vertices        = mesh.vertices.data();
        ms.triangles       = mesh.triangles.data();
        ms.materialIndices = mesh.materials.data();
        ms.materials       = const_cast<IPLMaterial*>(materials);
        if (sa->iplStaticMeshCreate(b.scene, &ms, &b.mesh) == IPL_STATUS_SUCCESS)
        {
            sa->iplStaticMeshAdd(b.mesh, b.scene);
            b.triangles = ms.numTriangles;
        }
        else
        {
            b.mesh = nullptr;
        }
    }
    sa->iplSceneCommit(b.scene);
    // Pre-build brush submodel sub-scenes asynchronously alongside the world so doors/lifts don't hitch on first sight.
    for (SubMesh& sm : subs)
    {
        if (sm.sub < 0 || sm.sub > 4096)
        {
            continue;
        }
        if (static_cast<int>(b.subScenes.size()) <= sm.sub)
        {
            b.subScenes.resize(sm.sub + 1);
        }
        SubScene& s = b.subScenes[sm.sub];
        if (s.made)
        {
            continue;
        }
        s.made = true;
        if (!sm.mesh.triangles.empty())
        {
            Built sb = build(sa, context, ZA_MOVE(sm.mesh));
            s.scene  = sb.scene;
            s.mesh   = sb.mesh;
        }
    }
    b.ms = (Sys_DoubleTime() - start) * 1000.0;
    return b;
}

Simulation::Built Simulation::buildMesh(const steamaudio::Api* sa, IPLScene scene, Mesh&& mesh)
{
    Built        b;
    const double start = Sys_DoubleTime();
    if (!mesh.triangles.empty())
    {
        IPLStaticMeshSettings ms{};
        ms.numVertices     = static_cast<IPLint32>(mesh.vertices.size());
        ms.numTriangles    = static_cast<IPLint32>(mesh.triangles.size());
        ms.numMaterials    = static_cast<IPLint32>(SurfaceMaterial::Count);
        ms.vertices        = mesh.vertices.data();
        ms.triangles       = mesh.triangles.data();
        ms.materialIndices = mesh.materials.data();
        ms.materials       = const_cast<IPLMaterial*>(materials);
        if (sa->iplStaticMeshCreate(scene, &ms, &b.mesh) == IPL_STATUS_SUCCESS)
        {
            b.triangles = ms.numTriangles;
        }
        else
        {
            b.mesh = nullptr;
        }
    }
    b.ms = (Sys_DoubleTime() - start) * 1000.0;
    return b;
}

void Simulation::useBuilt(Built b)
{
    releaseScene();
    roomChanged = true;
    scene       = b.scene;
    worldMesh   = b.mesh;
    triangles   = b.triangles;
    buildMs     = b.ms;
    subScenes   = ZA_MOVE(b.subScenes);
    if (scene)
    {
        sa->iplSimulatorSetScene(simulator, scene);
        sa->iplSimulatorCommit(simulator);
    }
    const za::LockGuard lock{mutex};
    za::fill(directValid, false);
    reflectionsValid       = false;
    reflectionsSecondValid = false;
}

void Simulation::buildScene(Mesh&& world, za::Vector<SubMesh>&& subs)
{
    if (!simulator)
    {
        return;
    }
    finishTasks();
    waitParts();
    if (building.valid())
    {
        Built old = building.get(); // (a newer map: the older build dropped)
        for (SubScene& sub : old.subScenes)
        {
            if (sub.mesh)
            {
                sa->iplStaticMeshRelease(&sub.mesh);
            }
            if (sub.scene)
            {
                sa->iplSceneRelease(&sub.scene);
            }
        }
        if (old.mesh)
        {
            sa->iplStaticMeshRelease(&old.mesh);
        }
        if (old.scene)
        {
            sa->iplSceneRelease(&old.scene);
        }
    }
    // Building the map's acceleration structure can occupy a worker for hundreds of
    // milliseconds. On small pools, keep one available for the next shot. Set up
    // the low priority lane at map load, never during a hit.
    if (jobs::workers() > 0 && jobs::workers() <= 2)
    {
        if (!sceneLane)
            sceneLane = jobs::makeLane("qvr acoustics", jobs::workerNice);
    }
    else
    {
        sceneLane.reset();
    }

    auto work = [api = sa, context = steamaudio::context(), mesh = ZA_MOVE(world), subMeshes = ZA_MOVE(subs)]() mutable
    { return build(api, context, ZA_MOVE(mesh), ZA_MOVE(subMeshes)); };
    building = sceneLane ? sceneLane->async(ZA_MOVE(work)) : jobs::async(ZA_MOVE(work));
}

void Simulation::buildSceneNow(Mesh&& world)
{
    if (!simulator)
    {
        return;
    }
    finishTasks();
    useBuilt(build(sa, steamaudio::context(), ZA_MOVE(world)));
}

void Simulation::dropScene()
{
    if (!simulator)
    {
        return;
    }
    finishTasks();
    if (scene)
    {
        sa->iplSimulatorSetScene(simulator, nullptr);
        sa->iplSimulatorCommit(simulator);
    }
    releaseScene();
}

void Simulation::indexInstances()
{
    za::fill(instanceAt.begin(), instanceAt.end(), 0);
    for (za::SizeT i = 0; i < instances.size(); i++)
    {
        const int key = instances[i].key;
        if (key >= 0 && static_cast<za::SizeT>(key) < instanceAt.size())
        {
            instanceAt[static_cast<za::SizeT>(key)] = static_cast<int>(i + 1);
        }
    }
}

void Simulation::beginInstances()
{
    instancesChangedNow = false;
    for (Instance& in : instances)
    {
        in.wanted = false;
    }
}

void Simulation::placeInstance(int key, int sub, const IPLMatrix4x4& transform, void (*make)(int, Mesh&, void*), void* user)
{
    if (!scene || sub < 0 || sub > 4096)
    {
        return;
    }
    if (static_cast<int>(subScenes.size()) <= sub)
    {
        subScenes.resize(sub + 1);
    }
    SubScene& s = subScenes[sub];
    if (!s.made)
    {
        s.made = true;
        Mesh mesh;
        make(sub, mesh, user);
        if (!mesh.triangles.empty())
        {
            Built b = build(sa, steamaudio::context(), ZA_MOVE(mesh));
            s.scene = b.scene;
            s.mesh  = b.mesh;
        }
    }
    if (!s.scene)
    {
        return;
    }
    // (Changes are applied by applyInstances: a simulation may be running now.)
    constexpr int   maxIndexed = 1 << 16;
    const bool      indexed    = key >= 0 && key < maxIndexed;
    const za::SizeT at         = indexed ? static_cast<za::SizeT>(key) : 0;
    auto            it         = instances.end();
    if (indexed && at < instanceAt.size() && instanceAt[at] > 0 &&
        instances[static_cast<za::SizeT>(instanceAt[at] - 1)].key == key)
    {
        it = instances.begin() + (instanceAt[at] - 1);
    }
    else
    {
        it = za::findIf(instances.begin(), instances.end(), [&](const Instance& in) { return in.key == key; });
    }
    if (it == instances.end())
    {
        Instance in;
        in.key       = key;
        in.sub       = sub;
        in.transform = transform;
        instances.pushBack(in);
        instancesChangedNow = true;
        it                  = instances.end() - 1;
        if (indexed)
        {
            if (instanceAt.size() <= at)
            {
                instanceAt.resize(at + 1, 0);
            }
            instanceAt[at] = static_cast<int>(instances.size());
        }
    }
    it->wanted = true;
    if (it->sub != sub)
    {
        it->sub             = sub;
        it->remake          = true; // (another model now)
        instancesChangedNow = true;
    }
    if (ZA_MEMCMP(&it->transform, &transform, sizeof transform) != 0)
    {
        it->transform       = transform;
        it->moved           = true;
        instancesChangedNow = true;
    }
}

void Simulation::applyInstances()
{
    if (!scene)
    {
        return;
    }
    for (Instance& in : instances)
    {
        if ((!in.wanted || in.remake) && in.mesh)
        {
            sa->iplInstancedMeshRemove(in.mesh, scene);
            sa->iplInstancedMeshRelease(&in.mesh);
            in.mesh = nullptr;
            dirty   = true;
        }
        in.remake = false;
        if (!in.wanted)
        {
            continue;
        }
        if (!in.mesh)
        {
            IPLInstancedMeshSettings s{};
            s.subScene  = subScenes[in.sub].scene;
            s.transform = in.transform;
            if (sa->iplInstancedMeshCreate(scene, &s, &in.mesh) == IPL_STATUS_SUCCESS)
            {
                sa->iplInstancedMeshAdd(in.mesh, scene);
                dirty = true;
            }
            else
            {
                in.mesh = nullptr;
            }
        }
        else if (in.moved)
        {
            sa->iplInstancedMeshUpdateTransform(in.mesh, scene, in.transform);
            dirty = true;
        }
        in.moved = false;
    }
    const za::SizeT before = instances.size();
    za::vectorEraseIf(instances, [](const Instance& in) { return !in.wanted; });
    if (instances.size() != before)
    {
        indexInstances();
    }
    if (dirty)
    {
        sa->iplSceneCommit(scene);
        dirty = false;
    }
}

void Simulation::runDirect(const DirectJob& job)
{
    const double              start = Sys_DoubleTime();
    IPLSimulationSharedInputs shared{};
    shared.listener = job.listener;
    sa->iplSimulatorSetSharedInputs(simulator, IPL_SIMULATIONFLAGS_DIRECT, &shared);
    int flags = 0;
    if (job.settings.occlusion)
    {
        flags |= IPL_DIRECTSIMULATIONFLAGS_OCCLUSION | IPL_DIRECTSIMULATIONFLAGS_TRANSMISSION;
    }
    if (job.settings.air)
    {
        flags |= IPL_DIRECTSIMULATIONFLAGS_AIRABSORPTION;
    }
    for (int i = 0; i < maxSources; i++)
    {
        const bool active = i < job.count && job.sources[i].active;
        if (!active && !directWasActive[i])
        {
            continue;
        }
        directWasActive[i] = active;
        IPLSimulationInputs in{};
        in.flags                         = active ? IPL_SIMULATIONFLAGS_DIRECT : static_cast<IPLSimulationFlags>(0);
        in.directFlags                   = static_cast<IPLDirectSimulationFlags>(active ? flags : 0);
        in.source.right                  = IPLVector3{1.f, 0.f, 0.f};
        in.source.up                     = IPLVector3{0.f, 1.f, 0.f};
        in.source.ahead                  = IPLVector3{0.f, 0.f, -1.f};
        in.source.origin                 = active ? job.sources[i].pos : job.listener.origin;
        in.distanceAttenuationModel.type = IPL_DISTANCEATTENUATIONTYPE_DEFAULT;
        in.airAbsorptionModel.type       = IPL_AIRABSORPTIONTYPE_DEFAULT;
        in.directivity.dipoleWeight      = 0.f;
        in.directivity.dipolePower       = 1.f;
        const int samples                = za::clamp(job.settings.occlusionSamples, 1, 32);
        in.occlusionType                 = samples > 1 ? IPL_OCCLUSIONTYPE_VOLUMETRIC : IPL_OCCLUSIONTYPE_RAYCAST;
        in.occlusionRadius               = job.settings.occlusionRadius;
        in.numOcclusionSamples           = samples;
        in.numTransmissionRays           = 1; // the nearest wall only (a Quake wall is two faces)
        in.reverbScale[0] = in.reverbScale[1] = in.reverbScale[2] = 1.f;
        sa->iplSourceSetInputs(sources[i], IPL_SIMULATIONFLAGS_DIRECT, &in);
    }
    sa->iplSimulatorRunDirect(simulator);
    za::Array<DirectResult, maxSources> out{};
    za::Array<bool, maxSources>         valid{};
    za::Array<unsigned, maxSources>     serial{};
    for (int i = 0; i < job.count && i < maxSources; i++)
    {
        if (!job.sources[i].active)
        {
            continue;
        }
        IPLSimulationOutputs o{};
        sa->iplSourceGetOutputs(sources[i], IPL_SIMULATIONFLAGS_DIRECT, &o);
        DirectResult& r = out[i];
        if (job.settings.occlusion)
        {
            r.occlusion = za::clamp(o.direct.occlusion, 0.f, 1.f);
            for (int b = 0; b < 3; b++)
            {
                r.transmission[b] = za::clamp(o.direct.transmission[b], 0.f, 1.f);
            }
        }
        if (job.settings.air)
        {
            for (int b = 0; b < 3; b++)
            {
                r.air[b] = za::clamp(o.direct.airAbsorption[b], 0.f, 1.f);
            }
        }
        valid[i]  = true;
        serial[i] = job.sources[i].serial;
    }
    const double        ms = (Sys_DoubleTime() - start) * 1000.0;
    const za::LockGuard lock{mutex};
    directOut    = out;
    directValid  = valid;
    directSerial = serial;
    directTaskMs = ms;
    directRuns++;
}

void Simulation::runReflections(const ReflectionsJob& job)
{
    const double              start = Sys_DoubleTime();
    IPLSimulationSharedInputs shared{};
    shared.listener              = job.listener;
    shared.numRays               = job.settings.rays;
    shared.numBounces            = job.settings.bounces;
    shared.duration              = job.settings.duration;
    shared.order                 = za::min(job.settings.order, order);
    shared.irradianceMinDistance = 1.f;
    sa->iplSimulatorSetSharedInputs(simulator, IPL_SIMULATIONFLAGS_REFLECTIONS, &shared);
    IPLSimulationInputs in{};
    in.flags                         = IPL_SIMULATIONFLAGS_REFLECTIONS;
    in.source                        = job.listener;
    in.distanceAttenuationModel.type = IPL_DISTANCEATTENUATIONTYPE_DEFAULT;
    in.airAbsorptionModel.type       = IPL_AIRABSORPTIONTYPE_DEFAULT;
    in.reverbScale[0] = in.reverbScale[1] = in.reverbScale[2] = 1.f;
    in.hybridReverbTransitionTime                             = job.settings.hybridTransition;
    in.hybridReverbOverlapPercent                             = 0.25f;
    in.baked                                                  = IPL_FALSE;
    sa->iplSourceSetInputs(reverbSource, IPL_SIMULATIONFLAGS_REFLECTIONS, &in);
    // The second response (the game-time render's): the same, simulated only while it is wanted.
    IPLSimulationInputs second = in;
    second.flags = job.settings.second ? IPL_SIMULATIONFLAGS_REFLECTIONS : static_cast<IPLSimulationFlags>(0);
    sa->iplSourceSetInputs(reverbSecond, IPL_SIMULATIONFLAGS_REFLECTIONS, &second);
    sa->iplSimulatorRunReflections(simulator);
    IPLSimulationOutputs o{};
    sa->iplSourceGetOutputs(reverbSource, IPL_SIMULATIONFLAGS_REFLECTIONS, &o);
    IPLSimulationOutputs o2{};
    if (job.settings.second)
    {
        sa->iplSourceGetOutputs(reverbSecond, IPL_SIMULATIONFLAGS_REFLECTIONS, &o2);
    }
    const double        ms = (Sys_DoubleTime() - start) * 1000.0;
    const za::LockGuard lock{mutex};
    reflectionsOut         = o.reflections;
    reflectionsValid       = true;
    reflectionsSecondOut   = o2.reflections;
    reflectionsSecondValid = job.settings.second;
    reflectionsTaskMs      = ms;
    reflectionsRuns++;
}

void Simulation::update(const IPLCoordinateSpace3& listener, const Source* src, int count, const SimSettings& s, double now)
{
    if (!simulator)
    {
        return;
    }
    const bool directIdle      = directTask.ready();
    const bool reflectionsIdle = reflectionsTask.ready();
    if (directIdle && reflectionsIdle)
    {
        if (building.valid() && building.ready())
        {
            useBuilt(building.get());
        }
        if (partsBuilding.valid() && partsBuilding.ready())
        {
            QVR_PROFILE("audio parts apply");
            applyParts(partsBuilding.get()); // (geomodaudio: the carved world's parts)
        }
        if (!partsBuilding.valid())
        {
            QVR_PROFILE("audio instances apply");
            applyInstances();
        }
    }
    if (!scene)
    {
        return;
    }
    if (directIdle && (s.occlusion || s.air) && now - lastDirect >= s.directInterval)
    {
        lastDirect         = now;
        directJob.listener = listener;
        directJob.count    = za::min(count, maxSources);
        za::copy(src, src + directJob.count, directJob.sources.begin());
        directJob.settings = s;
        if (auto* pool = jobs::pool())
            directTask.post(*pool,
                            [](void* ctx)
            {
                auto& sim = *static_cast<Simulation*>(ctx);
                sim.runDirect(sim.directJob);
            },
                            this);
        else
            runDirect(directJob);
    }
    // Only read the last worker's timing and run count after acquiring completion.
    // On the shared acoustic lane a queued response would wait for the new mesh, then
    // trace the *old* scene before we could commit it. Schedule it on the new scene instead.
    if (!reflectionsIdle || !s.reverb || (sceneLane && partsBuilding.valid()))
        return;

    // The room's response: every reverbInterval, but no more than reverbDuty of a worker (the last run's time over it)
    // and, while the listener stays within reverbStill of the last run's place, every reverbStillTime (its response is
    // in the world's frame: turning the head needs no new one, the decode turns it).
    double wait = s.reverbInterval;
    if (s.reverbDuty > 0.0 && reflectionsRuns > 0)
    {
        wait = za::max(wait, reflectionsTaskMs / 1000.0 / s.reverbDuty);
    }
    bool still = false;
    if (s.reverbStill > 0.f && reflectionsRuns > 0)
    {
        const float dx = listener.origin.x - lastReflectionsAt.x;
        const float dy = listener.origin.y - lastReflectionsAt.y;
        const float dz = listener.origin.z - lastReflectionsAt.z;
        still          = dx * dx + dy * dy + dz * dz < s.reverbStill * s.reverbStill;
    }
    if (still && !roomChanged)
    {
        wait = za::max(wait, s.reverbStillTime);
    }
    if (now - lastReflections >= wait)
    {
        roomChanged             = false;
        lastReflections         = now;
        lastReflectionsAt       = listener.origin;
        reflectionsJob.listener = listener;
        reflectionsJob.settings = s;
        if (auto* pool = sceneLane ? sceneLane.get() : jobs::pool())
            reflectionsTask.post(*pool,
                                 [](void* ctx)
            {
                auto& sim = *static_cast<Simulation*>(ctx);
                sim.runReflections(sim.reflectionsJob);
            },
                                 this);
        else
            runReflections(reflectionsJob);
    }
}

bool Simulation::direct(int slot, unsigned serial, DirectResult& out) const
{
    if (slot < 0 || slot >= maxSources)
    {
        return false;
    }
    const za::LockGuard lock{mutex};
    if (!directValid[slot] || directSerial[slot] != serial)
    {
        return false;
    }
    out = directOut[slot];
    return true;
}

bool Simulation::reflectionsSecond(IPLReflectionEffectParams& out) const
{
    const za::LockGuard lock{mutex};
    if (!reflectionsSecondValid)
    {
        return false;
    }
    out = reflectionsSecondOut;
    return true;
}

bool Simulation::reflections(IPLReflectionEffectParams& out) const
{
    const za::LockGuard lock{mutex};
    if (!reflectionsValid)
    {
        return false;
    }
    out = reflectionsOut;
    return true;
}

void Simulation::runDirectNow(const IPLCoordinateSpace3& listener, const Source* src, int count, const SimSettings& s)
{
    if (!simulator || !scene)
    {
        return;
    }
    finishTasks();
    directJob.listener = listener;
    directJob.count    = za::min(count, maxSources);
    za::copy(src, src + directJob.count, directJob.sources.begin());
    directJob.settings = s;
    runDirect(directJob);
}

void Simulation::runReflectionsNow(const IPLCoordinateSpace3& listener, const SimSettings& s)
{
    if (!simulator || !scene)
    {
        return;
    }
    finishTasks();
    reflectionsJob.listener = listener;
    reflectionsJob.settings = s;
    runReflections(reflectionsJob);
}

double Simulation::directMs() const
{
    const za::LockGuard lock{mutex};
    return directTaskMs;
}

double Simulation::reflectionsMs() const
{
    const za::LockGuard lock{mutex};
    return reflectionsTaskMs;
}

Simulation::Runs Simulation::runs() const
{
    const za::LockGuard lock{mutex};
    return Runs{directRuns, directTaskMs, reflectionsRuns, reflectionsTaskMs};
}

void Simulation::saveObj(const char* baseName)
{
    if (scene)
    {
        finishTasks();
        sa->iplSceneSaveOBJ(scene, baseName);
    }
}

// ----------------------------------------------------------------------------
// Brush entities

namespace
{

struct MakeContext
{
    float unitsPerMetre;
};

void makeSubmodel(int sub, Mesh& out, void* user)
{
    const float upm = static_cast<const MakeContext*>(user)->unitsPerMetre;
    char        name[16];
    q_snprintf(name, sizeof name, "*%d", sub);
    for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
    {
        if (!ZA_STRCMP(cl.model_precache[i]->name, name))
        {
            appendBrushModel(cl.model_precache[i], out, upm);
            return;
        }
    }
}

} // namespace

int trackBrushEntities(Simulation& sim, float unitsPerMetre)
{
    if (!sim.hasScene() || !cl_entities)
    {
        return 0;
    }
    int         seen = 0;
    MakeContext ctx{unitsPerMetre};
    sim.beginInstances();
    for (const int i : entlists::here(ENTLIST_BRUSH))
    {
        const entity_t* e = &cl_entities[i];
        const qmodel_t* m = e->model;
        if (!Mod_IsBspSubmodel(m))
        {
            continue;
        }
        const int sub = m->brush_id;
        // Quake's rotation (angle vectors: forward, left, up as columns), turned into Steam Audio's axes (C R C^T, C
        // the change of axes), and the offset.
        vec3_t f, r, u;
        vec3_t angles{e->angles[0], e->angles[1], e->angles[2]};
        AngleVectors(angles, f, r, u);
        const glm::vec3 col[3] = {{f[0], f[1], f[2]}, {-r[0], -r[1], -r[2]}, {u[0], u[1], u[2]}};
        // C: steam = (-q.y, q.z, -q.x). Steam's axis j is Quake's axis qa[j] times sg[j].
        const int    qa[3] = {1, 2, 0};
        const float  sg[3] = {-1.f, 1.f, -1.f};
        IPLMatrix4x4 t{};
        for (int row = 0; row < 3; row++)
        {
            for (int c = 0; c < 3; c++)
            {
                // (C R C^T)[row][c] = sg[row] * R[qa[row]][qa[c]] * sg[c]; R[a][b] = col[b][a]
                t.elements[row][c] = sg[row] * col[qa[c]][qa[row]] * sg[c];
            }
        }
        const IPLVector3 o = toSteam(geom::vec(e->origin), unitsPerMetre);
        t.elements[0][3]   = o.x;
        t.elements[1][3]   = o.y;
        t.elements[2][3]   = o.z;
        t.elements[3][3]   = 1.f;
        sim.placeInstance(i, sub, t, makeSubmodel, &ctx);
        seen++;
    }
    return seen;
}

} // namespace qvr::audio
