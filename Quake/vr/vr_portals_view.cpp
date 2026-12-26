// vr_portals.cpp -- see vr_portals.hpp.

#include "vr_svstatus.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_portals.hpp"
#include <stdio.h>
#include "q_types.h"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "pr_comp.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "image.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_backend.hpp"
#include "vr_files.hpp"
#include "vr_gfx.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_move.hpp"
#include "vr_trace_client.hpp"
#include "vr_protocol.hpp"
#include "vr_stereo.hpp"
#include "vr_testkit.hpp"
#include "vr_view.hpp"
#include "vr_geom.hpp"
#include "vr_portals_scene.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"

#include "vr_api_content.h"
#include "vr_api_render.h"

namespace qvr::portals
{
using namespace detail;

namespace detail
{
struct ViewCandidate
{
    int   side  = -1;
    float score = 0.f;
};

// Views within views (vr_portals_recursion): a camera's depth is how many gates it looks through - 0 the eye's own
// camera (or the flat or spectator one), 1 a view through a gate, 2 a gate seen in that view, and so on. A camera's
// views are drawn before it (stereo::renderPortal: each view's own views first, deepest first), each into its depth's
// texture array, which its teleport faces then show.
// the deepest view: the first gate and three more within it (vr_portals_recursion 3)

// The views seen by one camera: its candidates, ranked, and those drawn (their array's layers in order).
struct Level
{
    za::Array<ViewCandidate, 8> candidates;
    za::Array<int, 8>           renderedSides;
    int                         candidateViews = 0, renderedViews = 0;
    unsigned                    texture    = 0;  // their texture array (0: none drawn)
    int                         textureEye = -1; // the eye it was drawn for (diagnostics)
};

using geom::vec;

// This frame's view test (update() and vr_portals_view share it, so the reasons printed are the ones acted on):
// the head, the leaf it is in and its PVS, and where it looks. Invalid when the head is not in the world.
struct ViewTest
{
    const byte* vis = nullptr;
    glm::vec3   head{0.f}, forward{0.f};
    bool        valid = false;
};


int chosen = -1; // the side being ranked or picked for a view (-1: none)
struct GateHistory
{
    int previous{-1};
};
seat::PerSeat<GateHistory, seat::Lifetime::Client, seat::Replication::Local> history{"portal selection"};
int&                                                                         lastChosen()
{
    return history.get(seat::currentCtx({})).previous;
}

za::Array<Level, kMaxDepth + 1> levels; // by the depth of the camera seeing them (the deepest sees none)
// The view of each depth being made (1..kMaxDepth; 0 unused): the side it looks through and its box on the eye's
// screen (NDC, with a margin; or the whole screen: the gate's box reaches behind the eye), within its parent's.
za::Array<int, kMaxDepth + 1>       path{};
za::Array<glm::vec4, kMaxDepth + 1> rects{};
za::Array<bool, kMaxDepth + 1>      rectAll{};
int rankDepth   = 0; // the depth of the camera whose views update(), selectView() and wantedForView() rank and pick
int nestedViews = 0; // views within views drawn for this camera (vr_portals_recursion_max)
int drawDepth   = 0; // the depth of the camera being drawn (0: no view through a gate)

glm::vec3 chosenOrigin{0.f}, chosenAngles{0.f}; // last rendered camera, for flat/eye/spectator diagnostics

glm::vec4 eyeRect{-1.f, -1.f, 1.f, 1.f}; // the box wantedForView found last (see rects)
bool      eyeRectAll = true;

// The side the camera being drawn looks through (-1: none, the eye's own).
[[nodiscard]] int drawnSide()
{
    return drawDepth > 0 ? path[drawDepth] : -1;
}


// The exact same rigid transform as movement and shots. Screen-coordinate sampling in LiquidPortal requires this
// camera: moving it nearer without changing the projection makes the view and a shot through that pixel disagree.
// VR_PortalView draws from here; vr_portals_view and vr_portals_shot report it.
[[nodiscard]] glm::vec3 carriedView(const Side& sd, const glm::vec3& head)
{
    return sd.turn * (head - sd.from) + sd.to;
}

// Whether side i is seen through another gate (the line from the eye to its middle crosses another side over its gate,
// from that side's front): the gate in front is the one looked through (a teleporter behind a teleporter, as in start).
[[nodiscard]] bool behindGate(za::SizeT i, const glm::vec3& eye)
{
    const auto&     sides  = viewGates().sides;
    const glm::vec3 middle = (sides[i].mins + sides[i].maxs) * 0.5f;
    for (za::SizeT j = 0; j < sides.size(); j++)
    {
        const Side& o = sides[j];
        if (j == i || o.trigger == sides[i].trigger)
        {
            continue;
        }
        const float d0 = glm::dot(o.normal, eye) - o.dist, d1 = glm::dot(o.normal, middle) - o.dist;
        if (d0 <= 0.f || d1 >= -1.f)
        {
            continue;
        }
        const glm::vec3 c = eye + (middle - eye) * (d0 / (d0 - d1));
        if (!glm::any(glm::lessThan(c, o.mins - 1.f)) && !glm::any(glm::greaterThan(c, o.maxs + 1.f)))
        {
            return true;
        }
    }
    return false;
}


// The leaf a view through side `sd` is seen from: the destination's, just beyond its point (VR_PortalViewLeaf).
[[nodiscard]] mleaf_t* destinationLeaf(const Side& sd)
{
    const glm::vec3 p = sd.to + sd.turn * -sd.normal * 8.f;
    vec3_t          q{p.x, p.y, p.z};
    mleaf_t*        dest = Mod_PointInLeaf(q, cl.worldmodel);
    return dest && dest->contents != CONTENTS_SOLID ? dest : nullptr;
}

// `through`: a camera in a view through that side (carried behind its exit: often in a wall), seen from its
// destination's leaf.
[[nodiscard]] ViewTest viewTest(const float* origin = nullptr, const float* viewAngles = nullptr, int through = -1)
{
    ViewTest            vt;
    const hands::State& s = hands::current();
    if (!origin && !s.valid)
    {
        return vt;
    }
    const glm::vec3 head  = origin ? vec(origin) : s.head;
    const glm::vec3 angle = viewAngles ? vec(viewAngles) : s.headAngles;
    vec3_t          h{head.x, head.y, head.z};
    mleaf_t*        leaf = through >= 0 ? destinationLeaf(viewGates().sides[static_cast<za::SizeT>(through)])
                                        : Mod_PointInLeaf(h, cl.worldmodel);
    if (!leaf || leaf->contents == CONTENTS_SOLID)
    {
        return vt;
    }
    vec3_t angles{angle.x, angle.y, angle.z}, f, r, u;
    AngleVectors(angles, f, r, u);
    vt.vis     = Mod_LeafPVS(leaf, cl.worldmodel);
    vt.head    = head;
    vt.forward = vec(f);
    vt.valid   = true;
    return vt;
}

// Why side i is not looked through this frame (nullptr: it is a candidate). `d` is the head's distance to its nearest
// point, `score` what it ranks by (its area over its square distance, held a while).
[[nodiscard]] const char* rejected(const ViewTest& vt, za::SizeT i, float& d, float& score)
{
    const Side& sd = viewGates().sides[i];
    d              = glm::distance(nearestPoint(sd, vt.head), vt.head);
    score          = sd.area / (d * d + 4096.f) * (static_cast<int>(i) == lastChosen() ? 1.5f : 1.f);
    if (glm::dot(sd.normal, vt.head) - sd.dist < 0.f) // (to the plane: the walk through it)
    {
        return "behind its plane";
    }
    if (!inPvs(vt.vis, sd.leaf))
    {
        return "not in the head's PVS";
    }
    if (d > kRange)
    {
        return "out of range";
    }
    const glm::vec3 toMiddle = (sd.mins + sd.maxs) * 0.5f - vt.head;
    const float     len      = glm::length(toMiddle);
    if (len > 64.f && glm::dot(vt.forward, toMiddle / len) < 0.2f)
    {
        return "not looked at";
    }
    if (behindGate(i, vt.head))
    {
        return "behind another gate";
    }
    return nullptr;
}

// Whether side i shows in a view through side `through`: some of it beyond that view's near plane (the exit's
// plane, VR_PortalClip), where it is drawn.
[[nodiscard]] bool beyondExit(int through, za::SizeT i)
{
    const auto&     sides = viewGates().sides;
    const Side&     p     = sides[static_cast<za::SizeT>(through)];
    const glm::vec3 n     = p.turn * p.normal;
    const float     plane = glm::dot(n, p.to) - 1.f;
    const Side&     sd    = sides[i];
    for (int c = 0; c < 8; c++)
    {
        const glm::vec3 corner{(c & 1) ? sd.maxs.x : sd.mins.x,
                               (c & 2) ? sd.maxs.y : sd.mins.y,
                               (c & 4) ? sd.maxs.z : sd.mins.z};
        if (glm::dot(n, corner) < plane)
        {
            return true;
        }
    }
    return false;
}

} // namespace detail

int mapGates()
{
    if (!enabled() || vr_portals.value <= 0.f || !viewReady(cl.worldmodel))
    {
        return 0;
    }
    return static_cast<int>(viewGates().sides.size());
}

void update(const float* origin, const float* angles, int depth)
{
    const auto& sides = viewGates().sides;
    depth             = za::clamp(depth, 0, kMaxDepth);
    rankDepth         = depth;
    chosen            = -1;
    if (depth == 0)
    {
        for (Level& lv : levels)
        {
            lv.candidateViews = lv.renderedViews = 0;
            lv.texture                           = 0;
            lv.textureEye                        = -1;
        }
        drawDepth   = 0;
        nestedViews = 0;
    }
    Level& level         = levels[depth];
    level.candidateViews = level.renderedViews = 0;
    level.texture                              = 0;
    level.textureEye                           = -1;
    if (depth >= maxDepth())
    {
        return;
    }
    if (!enabled())
    {

        if (const auto* local = localSource())
            local->forget();
        lastChosen() = -1;
        return;
    }
    if (vr_portals.value <= 0.f || !viewReady(cl.worldmodel, depth == 0))
    {
        return;
    }
    if (sides.empty())
    {
        return;
    }
    if (depth == 0)
    {
        chosenOrigin = origin ? vec(origin) : hands::current().head;
        chosenAngles = angles ? vec(angles) : hands::current().headAngles;
    }
    const int through = depth > 0 ? path[depth] : -1;
    if (depth > 0 && through < 0)
    {
        return;
    }
    const ViewTest vt = viewTest(origin, angles, through);
    if (!vt.valid)
    {
        return;
    }

    const int limit      = viewLimit(depth);
    auto&     candidates = level.candidates;
    for (za::SizeT i = 0; i < sides.size(); i++)
    {
        float d = 0.f, score = 0.f;
        if (rejected(vt, i, d, score) || (through >= 0 && !beyondExit(through, i)))
        {
            continue;
        }
        chosen = static_cast<int>(i);
        if (!wantedForView())
        {
            continue;
        } // offscreen gates must not consume the view budget
        int at = level.candidateViews;
        if (at == limit)
        {
            at = limit - 1;
            if (score <= candidates[at].score)
            {
                continue;
            }
        }
        else
        {
            ++level.candidateViews;
        }
        while (at > 0 && score > candidates[at - 1].score)
        {
            candidates[at] = candidates[at - 1];
            --at;
        }
        candidates[at] = {static_cast<int>(i), score};
    }
    chosen = level.candidateViews ? candidates[0].side : -1;
    if (depth == 0)
    {
        lastChosen() = chosen;
    }
}

// The eye's camera: vr_portals_maxviews; a view through a gate: vr_portals_recursion_views; deeper, the best one alone
// (each gate deeper a single line of views: at most vr_portals_recursion_views times vr_portals_recursion views
// within the views of an eye's gates, however many gates they see).
int viewLimit(int depth)
{
    const float limit = depth == 0 ? vr_portals_maxviews.value : depth == 1 ? vr_portals_recursion_views.value : 1.f;
    return za::clamp(static_cast<int>(limit), 1, 8);
}
int viewCount(int depth)
{
    return levels[za::clamp(depth, 0, kMaxDepth)].candidateViews;
}
int layer(int depth)
{
    return levels[za::clamp(depth - 1, 0, kMaxDepth)].renderedViews;
}
void selectView(int view, int depth)
{
    rankDepth           = za::clamp(depth, 0, kMaxDepth - 1);
    chosen              = levels[rankDepth].candidates[view].side;
    path[rankDepth + 1] = chosen;
    for (int d = rankDepth + 1; d <= kMaxDepth; d++) // what was drawn for another view of this depth is not its
    {
        levels[d].candidateViews = levels[d].renderedViews = 0;
        levels[d].texture                                  = 0;
    }
}

int scaleAt(int depth)
{
    const int step  = za::clamp(static_cast<int>(vr_portals_recursion_scale.value), 1, 4);
    int       scale = 1;
    for (int d = 2; d <= depth; d++)
    {
        scale *= step;
    }
    return scale;
}

void carryCamera(int depth)
{
    const int side = depth > 0 && depth <= kMaxDepth ? path[depth] : -1;
    if (!enabled() || side < 0)
    {
        return;
    }
    const Side&     sd = viewGates().sides[static_cast<za::SizeT>(side)];
    const glm::vec3 o  = carriedView(sd, vec(r_refdef.vieworg));
    for (int i = 0; i < 3; i++)
    {
        r_refdef.vieworg[i] = o[i];
    }
    r_refdef.viewangles[YAW] += sd.yaw;
}

bool wantedForView()
{
    if (!enabled() || chosen < 0)
    {
        return false;
    }
    const Side& sd = viewGates().sides[static_cast<za::SizeT>(chosen)];
    vec3_t      f, r, u;
    AngleVectors(r_refdef.viewangles, f, r, u);
    float rt = za::tan(glm::radians(r_refdef.fov_x * 0.5f));
    float up = za::tan(glm::radians(r_refdef.fov_y * 0.5f));
    float l = -rt, dn = -up;
    if (stereo::isRenderingEye() && !stereo::isSpectator())
    {
        const Fov& fov = frameState().eyes[stereo::eye()].fov;
        l              = za::tan(fov.left);
        rt             = za::tan(fov.right);
        up             = za::tan(fov.up);
        dn             = za::tan(fov.down);
    }
    if (rt - l <= 0.f || up - dn <= 0.f)
    {
        return false;
    }

    // The gate's box on the eye's screen (its corners; the whole screen if one is behind the eye or near it).
    glm::vec2 lo{1e9f}, hi{-1e9f};
    eyeRectAll = false;
    for (int c = 0; c < 8; c++)
    {
        const glm::vec3 corner{(c & 1) ? sd.maxs.x : sd.mins.x,
                               (c & 2) ? sd.maxs.y : sd.mins.y,
                               (c & 4) ? sd.maxs.z : sd.mins.z};
        const glm::vec3 v = corner - vec(r_refdef.vieworg);
        const float     x = glm::dot(v, vec(f));
        if (x < 2.f)
        {
            eyeRectAll = true;
            break;
        }
        const glm::vec2 t{glm::dot(v, vec(r)) / x, glm::dot(v, vec(u)) / x};
        const glm::vec2 ndc{(2.f * t.x - (rt + l)) / (rt - l), (2.f * t.y - (up + dn)) / (up - dn)};
        lo = glm::min(lo, ndc);
        hi = glm::max(hi, ndc);
    }
    if (!eyeRectAll)
    {
        if (hi.x < -1.f || hi.y < -1.f || lo.x > 1.f || lo.y > 1.f)
        {
            return false; // not on this eye's screen
        }
        eyeRect = glm::clamp(glm::vec4{lo - 0.02f, hi + 0.02f}, -1.f, 1.f);
    }
    // Within a view, only through that view's own gate (its box on the screen).
    if (rankDepth > 0 && !rectAll[rankDepth])
    {
        const glm::vec4 parent = rects[rankDepth];
        if (eyeRectAll)
        {
            eyeRect    = parent;
            eyeRectAll = false;
        }
        eyeRect = glm::vec4{glm::max(glm::vec2{eyeRect}, glm::vec2{parent}),
                            glm::min(glm::vec2{eyeRect.z, eyeRect.w}, glm::vec2{parent.z, parent.w})};
        if (eyeRect.x >= eyeRect.z || eyeRect.y >= eyeRect.w)
        {
            return false; // not seen through the gate the view is in
        }
    }
    rects[rankDepth + 1]   = eyeRect;
    rectAll[rankDepth + 1] = eyeRectAll;
    return true;
}

void beginView(int depth)
{
    drawDepth = za::clamp(depth, 0, kMaxDepth);
    if (drawDepth >= maxDepth()) // the deepest views show no views of their own
    {
        levels[drawDepth].renderedViews = 0;
        levels[drawDepth].texture       = 0;
    }
}

bool moreViews(int depth)
{
    return depth < 1 || nestedViews < za::clamp(static_cast<int>(vr_portals_recursion_max.value), 0, 64);
}

void endView(qvk_tex tex, int depth)
{
    depth = za::clamp(depth, 1, kMaxDepth);
    nestedViews += depth > 1 ? 1 : 0;
    drawDepth         = depth - 1;
    Level& parent     = levels[depth - 1];
    parent.texture    = tex;
    parent.textureEye = stereo::eye();
    if (parent.renderedViews < 8)
    {
        parent.renderedSides[parent.renderedViews++] = path[depth];
    }
}

// (a still's view too, vr_gatepicture.cpp: not the player's own, drawn without his HUD, hands and screens)
bool viewing()
{
    return drawDepth > 0 || stereo::isStill();
}

int viewDepth()
{
    return drawDepth;
}

glm::vec3 cameraOrigin()
{
    return drawDepth > 0 ? chosenOrigin : vec(r_refdef.vieworg);
}

namespace
{
constexpr int kLightViews = 16; // the eye's own and the views through gates whose torches light (prepareLightViews)
struct LightView
{
    glm::vec3        eye{0.f};
    za::Vector<byte> pvs;
    int              side{-1};  // the gate it looks out of (-1: the eye's own)
    int              depth{0};  // how many gates deep (0: the eye's own)
    glm::vec3        into{0.f}; // through a gate: its exit's plane, facing into the room it looks into (what it sees is
    float intoDist{0.f}; // in front: an unvised map's PVS has every room, and a carried eye can be near any of them)
};
za::SizeT heldBytes(const LightView& v)
{
    return mem::heldBytes(v.pvs);
}
struct LightViews
{
    za::Array<LightView, kLightViews> views;
    za::Vector<gfx::Vertex>           mask;
    auto                              members()
    {
        return mem::list(views, mask);
    }
};
// Client frame, before light selection. PVS rows are owned: Mod_LeafPVS reuses its decompression buffer.
mem::Scratch<LightViews> lightViews{"portal light views"};
int                      lightViewCount = 0;
} // namespace

// The eye's PVS, then the view through each gate in it (in front of the gate, near: kRange), and within those views
// the gates they see, a gate deeper each round, as many as the views drawn (vr_portals_recursion: maxDepth): a torch in
// a room two gates away lights what the view within a view shows, as its lightmaps already do. Each view's eye is
// carried through its gates (its distance to a torch is the way through them).
void prepareLightViews(const glm::vec3& eye)
{
    const auto& sides = viewGates().sides;
    auto*       world = cl.worldmodel;
    lightViewCount    = 0;
    if (!world)
    {
        return;
    }
    const int  bytes = (world->numleafs + 7) / 8;
    const auto add   = [&](const glm::vec3& camera, const glm::vec3& leafPoint, int side, int depth)
    {
        vec3_t     p{leafPoint.x, leafPoint.y, leafPoint.z};
        mleaf_t*   leaf = Mod_PointInLeaf(p, world);
        LightView& view = lightViews.views[lightViewCount++];
        view.eye        = camera;
        view.side       = side;
        view.depth      = depth;
        if (side >= 0)
        {
            const Side& sd = sides[static_cast<za::SizeT>(side)];
            view.into      = sd.turn * -sd.normal;
            view.intoDist  = glm::dot(view.into, sd.to) - 1.f;
        }
        view.pvs.resize(bytes);
        const byte* vis = Mod_LeafPVS(leaf, world);
        ZA_MEMCPY(view.pvs.data(), vis, bytes);
    };
    add(eye, eye, -1, 0);
    if (!enabled() || vr_portals.value <= 0.f || !viewReady(world))
    {
        return;
    }
    const int count = static_cast<int>(sides.size());
    int       first = 0, last = 1; // this round's views: those added by the last
    for (int depth = 1; depth <= maxDepth() && first < last; depth++)
    {
        for (int v = first; v < last; v++)
        {
            const glm::vec3 from = lightViews.views[v].eye;
            const int       out  = lightViews.views[v].side;
            for (int s = 0; s < count && lightViewCount < kLightViews; s++)
            {
                const Side& sd = sides[static_cast<za::SizeT>(s)];
                if (glm::dot(sd.normal, from) < sd.dist || !inPvs(lightViews.views[v].pvs.data(), sd.leaf) ||
                    glm::distance(from, nearestPoint(sd, from)) > kRange || !viewOpen(sd, false))
                {
                    continue;
                }
                if (out >= 0)
                {
                    // Beyond the exit it looks out of (as the rooms sent to a client: VR_PortalAddPVS), not the gate
                    // it came out of nor one beside it.
                    const Side&     exit   = sides[static_cast<za::SizeT>(out)];
                    const glm::vec3 n      = exit.turn * exit.normal;
                    bool            beyond = false;
                    for (int c = 0; c < 8 && !beyond; c++)
                    {
                        const glm::vec3 corner{(c & 1) ? sd.maxs.x : sd.mins.x,
                                               (c & 2) ? sd.maxs.y : sd.mins.y,
                                               (c & 4) ? sd.maxs.z : sd.mins.z};
                        beyond = glm::dot(n, corner) < glm::dot(n, exit.to) - 1.f;
                    }
                    if (!beyond)
                    {
                        continue;
                    }
                }
                add(carriedView(sd, from), sd.to + sd.turn * -sd.normal * 8.f, s, depth);
            }
        }
        first = last;
        last  = lightViewCount;
    }
}

float lightDistance(const glm::vec3& pos, int leaf)
{
    float best = 1e9f;
    for (int i = 0; i < lightViewCount; i++)
    {
        const LightView& view = lightViews.views[i];
        if (inPvs(view.pvs.data(), leaf) && (view.side < 0 || glm::dot(view.into, pos) >= view.intoDist))
        {
            best = za::min(best, glm::distance(pos, view.eye));
        }
    }
    return best;
}

namespace
{

bool shotPending = false;
int  shotCount   = 0;

struct Luma
{
    float mean = 0.f, max = 0.f; // luma 0..255
    int   black = 0, count = 0;  // under 12
    int   geometry = 0;          // excludes clear and the near-depth mask
    float depthMax = 0.f;        // includes the mask; not evidence of scene geometry by itself
};

// What `box` (the gate's box on the eye's screen, in NDC: x,y its lower corner, z,w its upper) of a read-back scene
// shows. `rgb` is RGBA floats as GL reads them, `depth` the same in its units.
[[nodiscard]] Luma portalsMeasure(const za::Vector<float>& rgb,
                                  const za::Vector<float>& depth,
                                  int                      width,
                                  int                      height,
                                  const glm::vec4&         box)
{
    Luma      r;
    const int x0 = za::max(0, static_cast<int>((box.x + 1.f) * 0.5f * width));
    const int x1 = za::min(width, static_cast<int>((box.z + 1.f) * 0.5f * width));
    const int y0 = za::max(0, static_cast<int>((box.y + 1.f) * 0.5f * height));
    const int y1 = za::min(height, static_cast<int>((box.w + 1.f) * 0.5f * height));
    for (int y = y0; y < y1; y++)
    {
        for (int x = x0; x < x1; x++)
        {
            const za::SizeT i = static_cast<za::SizeT>(y) * width + x;
            const float     l = (0.299f * rgb[i * 4] + 0.587f * rgb[i * 4 + 1] + 0.114f * rgb[i * 4 + 2]) * 255.f;
            r.mean += l;
            r.max = za::max(r.max, l);
            r.black += l < 12.f ? 1 : 0;
            r.count++;
            r.geometry += depth[i] > 0.f && depth[i] < 1.f ? 1 : 0;
            r.depthMax = za::max(r.depthMax, depth[i]);
        }
    }
    r.mean /= za::max(r.count, 1);
    return r;
}

void printLuma(const char* what, const Luma& r)
{
    Con_Printf("  %-9s %6d px  mean %6.1f max %6.1f black%% %5.1f geometry%% %5.1f depth max %.4f\n",
               what,
               r.count,
               r.mean,
               r.max,
               100.f * r.black / za::max(r.count, 1),
               100.f * r.geometry / za::max(r.count, 1),
               r.depthMax);
}

} // namespace

void requestShot()
{
    shotPending = true;
}

bool shotWanted()
{
    return shotPending;
}

void takeShot(const r_view_t& v)
{
    const GLuint sceneFbo = framebufs.composite.fbo; // (its targets: vr_stereo.cpp renderPortal)
    const int    width = v.width, height = v.height;
    shotPending = false;
    if (!sceneFbo || width <= 0 || height <= 0)
    {
        Con_Printf("VR portal shot: no view through a gate to read.\n");
        return;
    }
    const za::SizeT   n = static_cast<za::SizeT>(width) * height;
    za::Vector<float> rgb(n * 4), depth(n);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, sceneFbo);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, width, height, GL_RGBA, GL_FLOAT, rgb.data());
    glReadPixels(0, 0, width, height, GL_DEPTH_COMPONENT, GL_FLOAT, depth.data());
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);

    // The view just drawn (endView has stepped back to its parent): its side, and the camera it was drawn from (the
    // caller puts r_refdef back after this).
    const int side = path[za::min(drawDepth + 1, kMaxDepth)];
    Con_Printf("VR portal shot %d: side %d eye %d, %dx%d, eye (%.2f %.2f %.2f)\n",
               shotCount,
               side,
               stereo::eye(),
               width,
               height,
               chosenOrigin.x,
               chosenOrigin.y,
               chosenOrigin.z);
    Con_Printf("  drawn from (%.2f %.2f %.2f), angles (%.2f %.2f %.2f)\n",
               r_refdef.vieworg[0],
               r_refdef.vieworg[1],
               r_refdef.vieworg[2],
               r_refdef.viewangles[0],
               r_refdef.viewangles[1],
               r_refdef.viewangles[2]);
    Con_Printf("  its box: x %.3f..%.3f y %.3f..%.3f%s\n",
               eyeRect.x,
               eyeRect.z,
               eyeRect.y,
               eyeRect.w,
               eyeRectAll ? " (the whole screen)" : "");
    const glm::vec4 all{-1.f, -1.f, 1.f, 1.f};
    printLuma("whole", portalsMeasure(rgb, depth, width, height, all));
    printLuma(eyeRectAll ? "whole box" : "gate box", portalsMeasure(rgb, depth, width, height, eyeRect));

    za::Vector<byte> png(n * 3);
    for (za::SizeT i = 0; i < n; i++)
    {
        for (int c = 0; c < 3; c++)
        {
            png[i * 3 + c] = static_cast<byte>(za::clamp(rgb[i * 4 + c], 0.f, 1.f) * 255.f + 0.5f);
        }
    }
    const za::String dir = za::String{com_gamedir} + "/portalshots";
    files::createDirectories(dir.cStr());
    const za::String path = dir + "/" + va("%s_%03d.png", cl.mapname[0] ? cl.mapname : "none", shotCount);
    if (Image_WritePNGPath(path.cStr(), png.data(), width, height, 24, false))
    {
        Con_Printf("  Wrote %s\n", path.cStr());
    }
    // Its float scene too (as vr_eyeshot 2's .pfm: bottom row first), to compare with the eye's over the same pixels.
    const za::String pfm = dir + "/" + va("%s_%03d.pfm", cl.mapname[0] ? cl.mapname : "none", shotCount);
    if (FILE* f = fopen(pfm.cStr(), "wb"))
    {
        fprintf(f, "PF\n%d %d\n-1.0\n", width, height);
        for (za::SizeT i = 0; i < n; i++)
        {
            fwrite(&rgb[i * 4], sizeof(float), 3, f);
        }
        fclose(f);
    }
    ++shotCount;
}

} // namespace qvr::portals

using namespace qvr;

// R_RenderView, before R_SetupView: the view through the gate moved there (the eye's own, set up with its entities,
// carried through the gate: the same rigid mapping as movement and shots, see carriedView).
extern "C" void VR_PortalView(void)
{
    if (!portals::enabled() || portals::drawnSide() < 0)
    {
        return;
    }
    const portals::Side& sd = portals::viewGates().sides[static_cast<za::SizeT>(portals::drawnSide())];
    const glm::vec3      o  = portals::carriedView(sd, portals::vec(r_refdef.vieworg));
    for (int i = 0; i < 3; i++)
    {
        r_refdef.vieworg[i] = o[i];
    }
    r_refdef.viewangles[YAW] += sd.yaw;
}

// R_SetupView: in the view through the gate, the leaf it is seen from is the destination's, just beyond its point (the
// view itself is carried behind it: in a wall, or another room, whose PVS would leave the
// destination out, dark); else the view's own.
extern "C" mleaf_t* VR_PortalViewLeaf(mleaf_t* leaf)
{
    if (!portals::enabled() || portals::drawnSide() < 0)
    {
        return leaf;
    }
    const portals::Side& sd = portals::viewGates().sides[static_cast<za::SizeT>(portals::drawnSide())];
    const glm::vec3      p  = sd.to + sd.turn * -sd.normal * 8.f;
    vec3_t               q{p.x, p.y, p.z};
    mleaf_t*             dest = Mod_PointInLeaf(q, cl.worldmodel);
    return dest && dest->contents != CONTENTS_SOLID ? dest : leaf;
}

// R_MarkSurfaces: a view leaf with a liquid's or a gate's face in it takes the PVS round the view's origin (SV_FatPVS,
// for seeing through the surface). In the view through the gate that origin is the camera carried behind the
// destination (in a wall, or another room: its PVS empty or elsewhere, the world through the gate black: vrteleporters'
// loop, its turns and its platform gate, whose destinations' leaves touch a gate's face); there it is the destination's
// point, the one VR_PortalViewLeaf finds the leaf by.
extern "C" void VR_PortalPVSOrigin(float origin[3])
{
    if (!portals::enabled() || portals::drawnSide() < 0)
    {
        return;
    }
    const portals::Side& sd = portals::viewGates().sides[static_cast<za::SizeT>(portals::drawnSide())];
    const glm::vec3      p  = sd.to + sd.turn * -sd.normal * 8.f;
    vec3_t               q{p.x, p.y, p.z};
    const mleaf_t*       dest = Mod_PointInLeaf(q, cl.worldmodel);
    if (dest && dest->contents != CONTENTS_SOLID)
    {
        geom::store(p, origin);
    }
}

// R_SetFrustum, its view matrix made (Quake's view space: x forward, y left, z up), its projection's not yet multiplied
// in: in the view through the gate, the projection's depth row made oblique (Lengyel's), its near plane the gate's
// plane carried to the destination: with reversed Z, depth = 1 - kOblique * (P . v) / w, P the plane (in view space,
// positive beyond the gate, normalised), w the distance along the view. Nothing between the view and that plane is
// drawn (its depth over 1); beyond it, the depth falls as 1/distance as the usual reversed Z's does, and stays over 0
// within the eyes' field of view (kOblique under the cosine of its widest angle): no far plane.
extern "C" void VR_PortalClip(float proj[16], const float view[16])
{
    if (!portals::enabled() || portals::drawnSide() < 0 || !gl_clipcontrol_able)
    {
        return;
    }
    const portals::Side& sd = portals::viewGates().sides[static_cast<za::SizeT>(portals::drawnSide())];
    const glm::vec3      n  = sd.turn * sd.normal;
    // (Half a unit beyond the exit's plane: the exit gate's own teleport faces lie in it, and their copy facing back (a
    // liquid's faces are made both ways) would cover the view, once views within views draw teleport faces.)
    const glm::vec4 world{-n, glm::dot(n, sd.to) - 0.5f};
    glm::vec4       p = world * glm::inverse(glm::make_mat4(view));
    p /= glm::length(glm::vec3{p});
    p.w = za::min(p.w, -1.f); // the view at least a unit in front of the plane: the depth's precision
    for (int c = 0; c < 4; c++)
    {
        proj[c * 4 + 2] = proj[c * 4 + 3] - portals::kOblique * p[c];
    }
}

// R_RenderScene, after the clear and the lenses' hidden area: in the view through the gate, the depth outside the
// gate's box on the eye's screen set to the near plane, so nothing there is shaded (only the gate's pixels are read).
extern "C" void VR_DrawPortalMask(void)
{
    if (!portals::enabled() || portals::drawDepth <= 0 || portals::rectAll[portals::drawDepth] || !gl_clipcontrol_able)
    {
        return;
    }
    const glm::vec4 r = portals::rects[portals::drawDepth];
    const glm::vec2 quads[4][2] =
        {{{-1.f, -1.f}, {1.f, r.y}}, {{-1.f, r.w}, {1.f, 1.f}}, {{-1.f, r.y}, {r.x, r.w}}, {{r.z, r.y}, {1.f, r.w}}};
    // draw uploads synchronously; the next eye/portal may reuse this storage.
    auto& tris = portals::lightViews.mask;
    tris.clear();
    tris.reserve(24); // four quads, six vertices each
    for (const auto& q : quads)
    {
        if (q[1].x <= q[0].x || q[1].y <= q[0].y)
        {
            continue;
        }
        const glm::vec3 a{q[0].x, q[0].y, 1.f}, b{q[1].x, q[0].y, 1.f}, c{q[1].x, q[1].y, 1.f}, d{q[0].x, q[1].y, 1.f};
        for (const glm::vec3& p : {a, b, c, a, c, d})
        {
            gfx::Vertex v;
            v.pos   = p;
            v.color = glm::vec4{0.f};
            tris.pushBack(v);
        }
    }
    if (tris.empty())
    {
        return;
    }
    gfx::State state;
    state.shade      = gfx::Shade::Color;
    state.blend      = gfx::Blend::Opaque;
    state.depthTest  = true; // passes against the clear (GL skips depth writes without the test)
    state.depthWrite = true;
    gfx::draw(tris, glm::mat4{1.f}, state);
}

// VR_WaterView (each view's frame data): the sides shown on the teleport faces in the view being drawn (gl_shaders.h,
// LiquidPortal; within a view through a gate, the views drawn for it: vr_portals_recursion): each one's plane (normal
// towards the eye, distance), its box (w: how much of the view is shown, 0 none).
extern "C" void VR_PortalFrameData(float plane[8][4], float mins[8][4], float maxs[8][4])
{
    ZA_MEMSET(plane, 0, 8 * 4 * sizeof(float));
    ZA_MEMSET(mins, 0, 8 * 4 * sizeof(float));
    ZA_MEMSET(maxs, 0, 8 * 4 * sizeof(float));
    const portals::Level& level = portals::levels[portals::drawDepth];
    if (!portals::enabled() || !level.texture || stereo::isStill())
    {
        return;
    }
    for (int layer = 0; layer < level.renderedViews; ++layer)
    {
        const portals::Side& sd = portals::viewGates().sides[level.renderedSides[layer]];
        for (int i = 0; i < 3; i++)
        {
            plane[layer][i] = sd.normal[i];
            mins[layer][i]  = sd.mins[i];
            maxs[layer][i]  = sd.maxs[i];
        }
        plane[layer][3] = sd.dist;
        mins[layer][3]  = za::clamp(vr_portals.value, 0.f, 1.f);
    }
}

// R_DrawBrushModels_Water: the views through the gates for this view's teleport faces (unit 17, PortalScene; 0: none).
extern "C" qvk_tex VR_PortalTexture(void)
{
    const portals::Level& level = portals::levels[portals::drawDepth];
    return portals::enabled() && level.renderedViews > 0 && !stereo::isStill() ? level.texture : 0u;
}

extern "C" int VR_PortalDrawing(void)
{
    return portals::viewing() ? 1 : 0;
}

// R_DrawBrushModels_Water, R_EntHasWater: in a view through a gate, the teleport faces are left out unless views
// within views are on (vr_portals_recursion): then they show the views drawn for them, and the deepest views' faces
// their shimmer.
extern "C" int VR_PortalHideTeleport(void)
{
    return portals::drawDepth > 0 && portals::maxDepth() <= 1 ? 1 : 0;
}

extern "C" float VR_TeleportOpacity(void)
{
    return portals::enabled() ? za::clamp(vr_teleporter_surface_opacity.value, 0.f, 1.f) : 1.f;
}

namespace qvr::portals
{
// vr_portals_view (Debug > Teleporters): why this frame looks through a gate or through none - every side of every gate
// in the map, and the rule that stops it (the same test update() acts on), plus what the last frame drew: the scene
// through a gate, or nothing (the gate's faces then show their own texture). For checking the view by hand, and for
// measuring how far away a gate is still looked through.
static void viewInfo_f()
{
    if (!viewReady(cl.worldmodel))
    {
        Con_Printf("VR portals: no world.\n");
        return;
    }
    if (!enabled())
    {
        Con_Printf("VR portals: off (vr_teleporters 0): nothing is looked through.\n");
        return;
    }
    Con_Printf("VR portals: looking through side %d (%d sides, range %g, vr_portals %g)\n",
               chosen,
               static_cast<int>(viewGates().sides.size()),
               kRange,
               vr_portals.value);
    Con_Printf("  last camera: %d gate views rendered (limit %d)\n", levels[0].renderedViews, viewLimit(0));
    for (int d = 1; d < maxDepth(); d++) // views within views: the last view of each depth's own
    {
        Con_Printf("  within the last view %d gate%s deep: %d views rendered (limit %d), the first through side %d\n",
                   d,
                   d > 1 ? "s" : "",
                   levels[d].renderedViews,
                   viewLimit(d),
                   levels[d].renderedViews ? levels[d].renderedSides[0] : -1);
    }
    Con_Printf("  last frame: %s\n",
               levels[0].texture ? "the scene through the gate, drawn for that camera"
                                 : "nothing drawn through a gate (its faces are dark)");
    if (chosen >= 0)
    {
        Con_Printf("  its box on that camera's screen: x %.3f..%.3f y %.3f..%.3f%s\n",
                   eyeRect.x,
                   eyeRect.z,
                   eyeRect.y,
                   eyeRect.w,
                   eyeRectAll ? " (the whole screen)" : "");
        const Side& s = viewGates().sides[chosen];
        Con_Printf(
            "  its gate: plane through (%.0f %.0f %.0f) facing (%.2f %.2f %.2f), from (%.0f %.0f %.0f) to "
            "(%.0f %.0f %.0f), turned %.0f\n",
            s.from.x,
            s.from.y,
            s.from.z,
            s.normal.x,
            s.normal.y,
            s.normal.z,
            s.from.x,
            s.from.y,
            s.from.z,
            s.to.x,
            s.to.y,
            s.to.z,
            s.yaw);
    }
    const ViewTest vt = viewTest(&chosenOrigin.x, &chosenAngles.x);
    if (!vt.valid)
    {
        Con_Printf("  the head is not in the world: no gate is looked through.\n");
        return;
    }
    Con_Printf("  head (%.0f %.0f %.0f)\n", vt.head.x, vt.head.y, vt.head.z);
    if (chosen >= 0)
    {
        // Where the view through it is actually drawn from (VR_PortalView): the head carried through the gate.
        const Side&     s       = viewGates().sides[chosen];
        const glm::vec3 carried = carriedView(s, vt.head);
        Con_Printf("  the view is drawn from (%.0f %.0f %.0f), turned %.0f\n", carried.x, carried.y, carried.z, s.yaw);
    }
    for (za::SizeT i = 0; i < viewGates().sides.size(); i++)
    {
        float       d = 0.f, score = 0.f;
        const char* why = rejected(vt, i, d, score);
        Con_Printf("  side %d: %-22s %6.0f units  score %.4g\n", static_cast<int>(i), why ? why : "looked through", d, score);
    }
}

static void shot_f()
{
    requestShot();
    Con_Printf("VR portal shot: the next view through a gate will be read back.\n");
}

static void lightViews_f()
{
    if (!cl.worldmodel)
    {
        return;
    }
    const glm::vec3 eye  = vec(r_refdef.vieworg);
    const double    t0   = Sys_DoubleTime();
    constexpr int   reps = 200;
    for (int i = 0; i < reps; i++)
    {
        prepareLightViews(eye);
    }
    const double us      = (Sys_DoubleTime() - t0) * 1e6 / reps;
    int          deepest = 0;
    for (int i = 0; i < lightViewCount; i++)
    {
        deepest = za::max(deepest, lightViews.views[i].depth);
    }
    Con_Printf("light views: %d (deepest %d; vr_portals_recursion %g) from %.0f %.0f %.0f, %.1f us to make\n",
               lightViewCount,
               deepest,
               vr_portals_recursion.value,
               eye.x,
               eye.y,
               eye.z,
               us);
    for (int i = 0; i < lightViewCount; i++)
    {
        const LightView& v = lightViews.views[i];
        Con_Printf("  view %d: depth %d, side %d, eye %.0f %.0f %.0f\n", i, v.depth, v.side, v.eye.x, v.eye.y, v.eye.z);
    }
    if (Cmd_Argc() >= 4)
    {
        vec3_t      o{static_cast<float>(Q_atof(Cmd_Argv(1))),
                      static_cast<float>(Q_atof(Cmd_Argv(2))),
                      static_cast<float>(Q_atof(Cmd_Argv(3)))};
        const int   leaf = static_cast<int>(Mod_PointInLeaf(o, cl.worldmodel) - cl.worldmodel->leafs) - 1;
        const float d    = lightDistance(vec(o), leaf);
        if (d >= 1e8f)
        {
            Con_Printf("  point %.0f %.0f %.0f: in no view's PVS\n", o[0], o[1], o[2]);
        }
        else
        {
            Con_Printf("  point %.0f %.0f %.0f: %.0f units for a torch there\n", o[0], o[1], o[2], d);
        }
    }
}


} // namespace qvr::portals
namespace qvr::portals
{
namespace
{
int             splitLogFrame = -1;
za::Vector<int> splitLogged; // the entities logged this frame (vr_portals_debug_split)

// vr_portals_selfview_test: from its "start" to its "end", the eyes drawn (eyeThrough's calls), those drawn from another
// room, and the player's own models (hands, guns, what they hold) drawn (VR_PortalAlias) and drawn cut by a gate.
struct SelfViewWatch
{
    bool on    = false;
    int  views = 0, carried = 0, ownDrawn = 0, ownCut = 0;
};
SelfViewWatch  selfView;
testkit::Tally selfViewTally;

// vr_portals_debug_split: once a frame (the first view drawing it), an entity drawn cut by a gate, and the watched one
// (the main hand's held object, or an entity's number) also when not cut.
void logSplit(const entity_t* e, const Side* picked, const glm::vec3& centre, const glm::vec3 (&corners)[8])
{
    const float mode = vr_portals_debug_split.value;
    if (mode == 0.f || viewing() || e < cl_entities || e >= cl_entities + cl_max_edicts)
    {
        return;
    }
    const int num     = static_cast<int>(e - cl_entities);
    const int watched = mode < 0.f ? cl.stats[protocol::STAT_QVR_CARRYMAIN] : static_cast<int>(mode);
    if (!picked && num != watched)
    {
        return;
    }
    if (splitLogFrame != host_framecount)
    {
        splitLogFrame = host_framecount;
        splitLogged.clear();
    }
    for (const int done : splitLogged)
    {
        if (done == num)
        {
            return;
        }
    }
    splitLogged.pushBack(num);
    if (!picked)
    {
        Con_Printf("portal split: frame %d ent %d %s at %.1f %.1f %.1f whole middle %.1f %.1f %.1f\n",
                   host_framecount,
                   num,
                   e->model->name,
                   centre.x,
                   centre.y,
                   centre.z,
                   centre.x,
                   centre.y,
                   centre.z);
        return;
    }
    float lo = 1e9f, hi = -1e9f;
    for (const glm::vec3& p : corners)
    {
        const float d = glm::dot(picked->normal, p) - picked->dist;
        lo            = za::min(lo, d);
        hi            = za::max(hi, d);
    }
    // Its middle in the room it is in (carried through when past the plane): what a test follows frame by frame.
    const float     d    = glm::dot(picked->normal, centre) - picked->dist;
    const glm::vec3 seen = d < 0.f ? carried(*picked, centre) : centre;
    Con_Printf("portal split: frame %d ent %d %s at %.1f %.1f %.1f cut by the plane %.2f %.2f %.2f %.1f (box %.1f..%.1f from it) middle %.1f %.1f %.1f\n",
               host_framecount,
               num,
               e->model->name,
               centre.x,
               centre.y,
               centre.z,
               picked->normal.x,
               picked->normal.y,
               picked->normal.z,
               picked->dist,
               lo,
               hi,
               seen.x,
               seen.y,
               seen.z);
}
} // namespace
} // namespace qvr::portals

namespace qvr::portals
{
namespace
{
// An exit with no gate of its own is only an aperture to what comes out of it: an entity drawn cut there must be moving
// out (its last two messages' places), not resting where the gate leads.
// How far the body (VR_PortalAlias's root) may stand behind a gate's plane and still reach its own models through it:
// the frame a crossing is carried, the body the hands are placed from may be just past the plane.
constexpr float kOwnRootSlack = 8.f;

[[nodiscard]] bool movingOut(const entity_t* e, const Side& exit)
{
    if (e < cl_entities || e >= cl_entities + cl_max_edicts)
    {
        return false;
    }
    const glm::vec3 moved = vec(e->msg_origins[0]) - vec(e->msg_origins[1]);
    return glm::dot(exit.normal, moved) > 0.25f;
}
} // namespace
} // namespace qvr::portals

extern "C" int VR_PortalAlias(const entity_t* e,
                              const float     boundsMatrix[16],
                              const float     matrix[16],
                              float           mapped[16],
                              float           sourceClip[4],
                              float           destinationClip[4])
{
    using namespace qvr::portals;
    if (!e || !e->model || !viewWalk())
    {
        return 0;
    }
    const auto& sides = viewGates().sides;
    if (sides.empty())
        return 0;
    const glm::mat4 bounds = glm::make_mat4(boundsMatrix);
    glm::vec3       corners[8], centre{0.f};
    for (int c = 0; c < 8; c++)
    {
        corners[c] = glm::vec3{bounds * glm::vec4{(c & 1) ? e->model->maxs[0] : e->model->mins[0],
                                                  (c & 2) ? e->model->maxs[1] : e->model->mins[1],
                                                  (c & 4) ? e->model->maxs[2] : e->model->mins[2],
                                                  1.f}};
        centre += corners[c] / 8.f;
    }
    // The player's own models (hands, guns) and what his hands hold (drawn where the tracked hands are, in his room's
    // coordinates): wholly past a gate's plane in front of him, they are drawn through it, not behind its surface.
    const bool own = qvr::view::find(e) != nullptr || (e >= cl_entities && e < cl_entities + cl_max_edicts &&
                                                       held::drawnInHands(static_cast<int>(e - cl_entities)));
    // The body the hands reach from, where the hands are placed from (hands::State: the same frame's; the view entity's
    // lerped origin is already carried on the frame of a crossing while the hands are placed from the body before it:
    // a held object or a gun reaching through was drawn behind the gate's surface for that frame, a hitch).
    const hands::State& hs      = hands::current();
    const glm::vec3     root    = hs.valid ? hs.playerOrigin
                                  : cl.viewentity > 0 && cl.viewentity < cl.num_entities
                                      ? vec(cl_entities[cl.viewentity].origin)
                                      : hs.head;
    float               nearest = 1e9f;
    Side                picked;
    bool                found = false;
    for (const Side& entry : sides)
    {
        if (!entry.openForModels)
        {
            continue;
        }
        for (int reverse = 0; reverse < 2; reverse++)
        {
            const Side sd = reverse ? viewReverse(entry) : entry;
            // An exit in the open (an id map's one-way gate) is never an aperture to the player's own models: they are
            // drawn where his hands are, in his room, whichever way they move (2026-11-16, start: hands cut at its exit).
            if (reverse && !entry.paired && (own || !movingOut(e, sd)))
            {
                continue;
            }
            // The player's own models reach through a gate only from its front, where his body stands: from behind its
            // plane what lies past it is in his own room (start's skill gates stand back to back with the hub's gate,
            // 64 units apart: a flat gun reaching 60 units ahead from in front of one crossed the other's plane and was
            // carried off through it, and the body's shoulders in the hub, their box reaching back past a skill gate's
            // plane, were drawn where that gate leads, floating in front of the eye; teleportrender, ROUND28).
            const float rootSide = glm::dot(sd.normal, root) - sd.dist;
            if (own && rootSide < -kOwnRootSlack)
            {
                continue;
            }
            float lo = 1e9f, hi = -1e9f;
            for (const glm::vec3& p : corners)
            {
                const float d = glm::dot(sd.normal, p) - sd.dist;
                lo            = za::min(lo, d);
                hi            = za::max(hi, d);
            }
            const float d        = glm::dot(sd.normal, centre) - sd.dist;
            const bool  reaching = own && !reverse && rootSide >= 0.f && glm::distance(root, centre) < 160.f;
            if (lo >= 0.f || (hi <= 0.f && !reaching) || za::fabs(d) >= nearest)
            {
                continue;
            }
            // Through the aperture: where the box meets the gate's plane (the middle of its edges' crossings: what
            // passes through, not the whole box's shadow on the plane, which a long gun held aslant, or the box of all
            // its frames, throws far past the aperture's edges); a model wholly through (a gun pushed in to the wrist):
            // where the line from the body to it crosses the plane.
            glm::vec3 meet{0.f};
            int       crossings = 0;
            for (int c = 0; c < 8; c++)
            {
                for (int axis = 0; axis < 3; axis++)
                {
                    const int other = c | (1 << axis);
                    if (other == c)
                    {
                        continue;
                    }
                    const float da = glm::dot(sd.normal, corners[c]) - sd.dist,
                                db = glm::dot(sd.normal, corners[other]) - sd.dist;
                    if ((da < 0.f) == (db < 0.f))
                    {
                        continue;
                    }
                    meet += glm::mix(corners[c], corners[other], da / (da - db));
                    crossings++;
                }
            }
            if (crossings > 0)
            {
                meet /= static_cast<float>(crossings);
            }
            else
            {
                const float a = glm::dot(sd.normal, root) - sd.dist, b = d;
                if (a - b < 1e-5f)
                {
                    continue;
                }
                meet = glm::mix(root, centre, a / (a - b));
            }
            if (!onGate(sd, meet, 1.f))
            {
                continue;
            }
            nearest = za::fabs(d);
            picked  = sd;
            found   = true;
        }
    }
    logSplit(e, found ? &picked : nullptr, centre, corners);
    // (logSplit covers the map's entities; the player's own view models are not among them: each eye's cut logged here.)
    if (vr_portals_debug_split.value != 0.f && own && found && !viewing() &&
        (e < cl_entities || e >= cl_entities + cl_max_edicts))
    {
        // (Its distances first: a test reads them, and a long line wraps in the run's log.)
        Con_Printf(
            "portal split: own body %.1f middle %.1f from the plane %.2f %.2f %.2f %.1f: %s (draw group %d) "
            "middle at %.1f %.1f %.1f, body at %.1f %.1f %.1f\n",
            glm::dot(picked.normal, root) - picked.dist,
            glm::dot(picked.normal, centre) - picked.dist,
            picked.normal.x,
            picked.normal.y,
            picked.normal.z,
            picked.dist,
            e->model->name,
            qvr::view::drawGroup(e),
            centre.x,
            centre.y,
            centre.z,
            root.x,
            root.y,
            root.z);
    }
    if (selfView.on && own)
    {
        selfView.ownDrawn++;
        selfView.ownCut += found ? 1 : 0;
    }
    if (!found)
    {
        return 0;
    }
    glm::mat4 transport{picked.turn};
    transport[3]           = glm::vec4{picked.to - picked.turn * picked.from, 1.f};
    const glm::mat4 result = transport * glm::make_mat4(matrix);
    ZA_MEMCPY(mapped, glm::value_ptr(result), 16 * sizeof(float));
    const Side      dest = viewReverse(picked);
    const glm::vec4 a{picked.normal, -picked.dist}, b{dest.normal, -dest.dist};
    ZA_MEMCPY(sourceClip, glm::value_ptr(a), 4 * sizeof(float));
    ZA_MEMCPY(destinationClip, glm::value_ptr(b), 4 * sizeof(float));
    return 1;
}

extern "C" int VR_PortalDebugHideOwn(const entity_t* e)
{
    if (vr_portals_debug_hide_own.value == 0.f || !e)
    {
        return 0;
    }
    // (VR_PortalAlias's `own`: the view entities, and what the hands hold.)
    return qvr::view::find(e) != nullptr || (e >= cl_entities && e < cl_entities + cl_max_edicts &&
                                             qvr::held::drawnInHands(static_cast<int>(e - cl_entities)));
}


namespace qvr::portals
{

bool eyeThrough(const glm::vec3& body, glm::vec3& eye, glm::vec3& angles)
{
    if (!viewWalk())
    {
        return false;
    }
    float first = 1.f;
    Side  through{};
    bool  found = false;
    for (const Side& entry : viewGates().sides)
    {
        if (!entry.openForModels)
        {
            continue;
        }
        for (int back = 0; back < 2; back++)
        {
            // Forward: the eye in ahead of the body. Back (the exit's face): the body carried, the eye still behind -
            // only where the exit is a gate's face (paired): an exit in the open (an id map's one-way gate) has nothing
            // behind it but its own room, and a head leant back across it was drawn from the entrance, the player
            // seeing himself in that gate and not his hands (2026-11-16, start's exit by the start).
            if (back && !entry.paired)
            {
                continue;
            }
            const Side  sd = back ? viewReverse(entry) : entry;
            const float a  = glm::dot(sd.normal, body) - sd.dist;
            const float b  = glm::dot(sd.normal, eye) - sd.dist;
            if (a < 0.f || b >= 0.f || a - b < 1e-5f)
            {
                continue;
            }
            const float t = a / (a - b);
            if (t >= first || !onGate(sd, glm::mix(body, eye, t), 1.f))
            {
                continue;
            }
            first   = t;
            through = sd;
            found   = true;
        }
    }
    if (selfView.on)
    {
        selfView.views++;
        selfView.carried += found ? 1 : 0;
    }
    if (!found)
    {
        return false;
    }
    eye      = carried(through, eye);
    angles.y = anglemod(angles.y + through.yaw);
    return true;
}
// vr_portals_selfview_test start | end (Misc/quakevr/teleporters/selfview_test.sh): an eye at a gate's exit is drawn
// from another room only through a paired exit (a gate's own face), and the player's own models are never cut by an
// exit in the open (an id map's one-way gate). "end" checks each side's exit with a body 6 units in front of it and an
// eye 6 behind (eyeThrough: carried for a paired side, not for an unpaired one), that the eye now straddles an unpaired
// exit over its opening (the live set-up), and from "start" on: eyes drawn, none from another room, own models drawn,
// none cut. "sides": the sides' exits alone (any map). Prints "vr_portals_selfview_test: N passed, M failed".
static void selfViewTest_f()
{
    const auto&           sides = viewGates().sides;
    constexpr const char* name  = "vr_portals_selfview_test";
    const char*           step  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(step, "start"))
    {
        selfViewTally.reset();
        selfView    = SelfViewWatch{};
        selfView.on = true;
        return;
    }
    const bool sidesOnly = !ZA_STRCMP(step, "sides");
    if (ZA_STRCMP(step, "end") != 0 && !sidesOnly)
    {
        Con_Printf("%s start | end | sides\n", name);
        return;
    }
    if (sidesOnly)
    {
        selfViewTally.reset();
    }
    const SelfViewWatch live = selfView;
    selfView.on              = false;
    if (!viewWalk())
    {
        selfViewTally.check(false, name, "no map, or vr_portals_walk off");
        selfViewTally.verdict(name);
        return;
    }
    for (int i = 0; i < static_cast<int>(sides.size()); i++)
    {
        const Side      entry   = sides[static_cast<za::SizeT>(i)];
        const Side      exit    = viewReverse(entry);
        const glm::vec3 mid     = (exit.mins + exit.maxs) * 0.5f;
        glm::vec3       eye     = mid - exit.normal * 6.f, angles{0.f};
        const bool      through = eyeThrough(mid + exit.normal * 6.f, eye, angles);
        bool            open    = false;
        {
            open = viewOpen(entry, true);
        }
        Con_Printf("%s: side %d (%s) exit at %.0f %.0f %.0f: eye behind it %s\n",
                   name,
                   i,
                   entry.paired ? "paired" : "unpaired",
                   mid.x,
                   mid.y,
                   mid.z,
                   through ? "drawn from the entrance" : "drawn here");
        selfViewTally.check(through == (entry.paired && open),
                            name,
                            va("side %d: an eye behind its exit %s", i, through ? "drawn from the entrance" : "not carried"));
    }
    if (sidesOnly)
    {
        selfViewTally.verdict(name);
        return;
    }
    const hands::State& hs        = hands::current();
    int                 straddled = -1;
    for (int i = 0; hs.valid && i < static_cast<int>(sides.size()); i++)
    {
        const Side& entry = sides[static_cast<za::SizeT>(i)];
        if (entry.paired)
        {
            continue;
        }
        const Side exit = viewReverse(entry);
        const float a = glm::dot(exit.normal, hs.playerOrigin) - exit.dist, b = glm::dot(exit.normal, hs.head) - exit.dist;
        if (a < 0.f || b >= 0.f || !onGate(exit, hs.head - exit.normal * b, 1.f))
        {
            continue;
        }
        straddled = i;
        Con_Printf("%s: the body %.1f units in front of side %d's exit, the eye %.1f behind it\n", name, a, i, -b);
    }
    Con_Printf("%s: since start: %d eyes drawn, %d from another room; own models drawn %d times, %d cut by a gate\n",
               name,
               live.views,
               live.carried,
               live.ownDrawn,
               live.ownCut);
    selfViewTally.check(straddled >= 0, name, "the eye straddles no one-way exit (the set-up)");
    selfViewTally.check(live.views > 0, name, "no eye drawn");
    selfViewTally.check(live.carried == 0, name, "an eye drawn from another room (yourself seen in the gate)");
    selfViewTally.check(live.ownDrawn > 0, name, "own models (hands) not drawn");
    selfViewTally.check(live.ownCut == 0, name, "own models (hands) cut by a gate");
    selfViewTally.verdict(name);
}


static void reachTest_f()
{
    if (const auto* local = localSource(); !local || !local->reportReach(Cmd_LocalSeat()))
        return;
    entity_t* own[3]{};
    view::woundTargets(own);
    entity_t* hand = own[2];
    if (hand && hand->model)
    {
        float matrix[16], bounds[16], mappedMatrix[16], source[4], dest[4];
        R_EntityMatrix(matrix, hand->origin, hand->angles, hand->scale);
        VR_AliasPreTransform(hand, matrix);
        ZA_MEMCPY(bounds, matrix, sizeof(bounds));
        const aliashdr_t* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(hand->model));
        ApplyTranslation(matrix, hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]);
        ApplyScale(matrix, hdr->scale[0], hdr->scale[1], hdr->scale[2]);
        VR_AliasPostTransform(hand, matrix);
        const int copies = VR_PortalAlias(hand, bounds, matrix, mappedMatrix, source, dest);
        Con_Printf("reachtest: hand_model=%s clipped_copies=%d bone_poses=%d\n",
                   hand->model->name,
                   copies ? 2 : 1,
                   VR_AliasBonePoses(hand, nullptr));
    }
}

void registerViewCommands()
{
    Cmd_AddCommand("vr_portals_view", viewInfo_f);
    Cmd_AddCommand("vr_portals_lightviews", lightViews_f);
    Cmd_AddCommand("vr_portals_shot", shot_f);
    Cmd_AddCommand("vr_portals_selfview_test", selfViewTest_f);
    Cmd_AddCommand("vr_portals_reachtest", reachTest_f);
}
} // namespace qvr::portals
