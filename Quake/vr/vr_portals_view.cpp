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
#include "r_passes.h"
extern "C"
{
#include "r_passes_local.h"
}
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_backend.hpp"
#include "vr_device.hpp"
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
#include "vr_tonemap.hpp"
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
// Views within views (vr_portals_recursion): a camera's depth is how many gates it looks through - 0 the eye's own
// camera (or the flat or spectator one), 1 a view through a gate, 2 a gate seen in that view, and so on. A round's
// views (r_passes.c R_DrawRound) are made here before the first is drawn (VR_PortalViews): out of the matrix and the
// place of the view that looks through the gates, nothing else. Each is drawn before the one that shows it.
//
// A view through a gate is the camera's own picture of the other room: the same pixels, so its image is as large as the
// camera's and the teleport faces read it by their pixel (LiquidPortal), but only the gate's box on the screen is
// drawn: the matrix is cut to the box and `area` is the box. What isn't in the box is neither cleared nor culled in nor
// shaded nor copied, and a gate within the view is cut to the view's own box by the same.
//
// The views share one set of targets, for they are drawn one after the other; each is copied (its box) into its layer
// of the pictures of its depth, an array, which the camera one depth up shows. Of the eyes' pictures one gate deep the
// second eye's lie behind the first's (all of both eyes' are drawn before either eye); deeper ones and the window's
// need one eye's.

// A camera: where it is, and what of the world lands where in its image (the image of the root's view: a place in it,
// in pixels from the lower left corner of what is drawn, divided by the depth's scale, is the same place in each).
struct Camera
{
    glm::vec3  origin{0.f}, forward{1.f, 0.f, 0.f};
    glm::mat4  clip{1.f};               // world to clip space, whose -1..1 is `area`
    glm::ivec4 area{0};                 // x, y, width, height
    float      margin = 0;              // pixels round a gate's box (its faces' waver, the filter)
    glm::vec4  cut{1.f, 1.f, 0.f, 0.f}; // `area` in the image of the root's view (cutOfEye)
};

// A gate that a camera shows, or both eyes' cameras: its box in each one's image (x, y, its far corner).
struct ViewCandidate
{
    int                     side  = -1;
    float                   score = 0.f;
    za::Array<bool, 2>      seen{};
    za::Array<glm::vec4, 2> box{};
};

using geom::vec;

// This frame's view test (rank() and vr_portals_view share it, so the reasons printed are the ones acted on):
// the head, the leaf it is in and its PVS, and where it looks. Invalid when the head is not in the world.
struct ViewTest
{
    const byte* vis = nullptr;
    glm::vec3   head{0.f}, forward{0.f};
    bool        valid = false;
};

struct GateHistory
{
    int previous{-1};
};
seat::PerSeat<GateHistory, seat::Lifetime::Client, seat::Replication::Local> history{"portal selection"};
int&                                                                         lastChosen()
{
    return history.get(seat::currentCtx({})).previous;
}

// What is known of a round's view beside its r_view_t: of the views through gates, and of those that look through them.
struct Record
{
    glm::mat4  clip{1.f};          // the view's own (viewproj[0]): what it is found by when its turn comes
    int        eye = 0, depth = 0; // depth 0: not through a gate
    bool       window = false;     // (not the eyes')
    glm::vec3  origin{0.f}, angles{0.f};
    glm::ivec4 area{0};
    glm::vec4  cut{1.f, 1.f, 0.f, 0.f};
    int        side = -1, parent = -1, root = -1, layer = 0; // through which gate, for which view, its layer there
    int        scale = 1;                                    // its pixels are this many of the root's a side
    int        shown = 0;                                    // the gates it shows, in their layers' order
    za::Array<int, 8> sides{};
    int               step = 1; // their pixels are this many of its own
};
constexpr int mostRecords = 72;

struct Round
{
    za::Array<Record, mostRecords> records{};
    int                            count = 0;
    za::Array<int, kMaxDepth + 1>  gates{};            // by a camera's depth: the most that one of them shows
    bool                           collecting = false; // its views are being made: none is set up yet
    int                            current    = -1;    // the record of the view set up last (-1: of a still, a test)
    int                            pending    = -1;    // the view through a gate that was drawn and not copied yet
    bool                           carried    = false; // r_refdef is a view's through a gate; `refdef` the caller's
    refdef_t                       refdef{};
};
Round round; // seat-shared: a round is one seat's, made and drawn before the next one's begins

// A round's start; and the last one's records go with the gates they name (a new map, new gates from the server): the
// next frame's R_SetupEye asks for the current view's (VR_PortalFrameData) before its own round is made.
void forgetViews()
{
    round.count   = 0;
    round.gates   = {};
    round.current = round.pending = -1;
    round.carried                 = false; // (an error jumped out of a round: r_refdef is made anew every frame)
}
mem::Reset viewsReset{"portal views", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &forgetViews}; // seat-shared: a registration

// An image's size that grows at once and shrinks once it was too large for some seconds: nothing is made anew while a
// gate comes and goes.
constexpr za::U64 idleFrames = 300; // as r_passes_local.h's R_IDLE_FRAMES
struct Grown
{
    int     size = 0;
    za::U64 last = 0; // the frame that needed all of it
    int     want(int need)
    {
        const za::U64 now = qvk_frame_number();
        if (need >= size || last + idleFrames < now)
        {
            size = need;
            last = now;
        }
        return size;
    }
};
struct Pictures
{
    r_targets_t                     targets{};
    za::Array<qvk_image, kMaxDepth> arrays{};
    za::Array<Grown, kMaxDepth>     layers{}; // (of one eye)
    za::Array<za::U64, kMaxDepth>   used{};
    Grown                           width, height;
    za::U64                         targetsUsed = 0;
    int                             made        = 0; // how often an image was (vr_portals_view)
};
struct AllPictures
{
    Pictures eyes, window; // (their sizes differ)
};
mem::Device<AllPictures> pictures;

[[nodiscard]] const Record* currentRecord()
{
    return round.current >= 0 ? &round.records[round.current] : nullptr;
}

// How many gates deep the view being drawn is (0: the eye's own), and the side it looks through (-1: none).
[[nodiscard]] int drawnDepth()
{
    const Record* r = currentRecord();
    return r ? r->depth : 0;
}
[[nodiscard]] int drawnSide()
{
    const Record* r = currentRecord();
    return r ? r->side : -1;
}

// What the last root camera saw, for vr_portals_view and vr_portals_shot.
struct LastCamera
{
    glm::vec3 origin{0.f}, forward{1.f, 0.f, 0.f};
    int       side = -1;                 // the first of its gates (-1: none)
    glm::vec4 box{-1.f, -1.f, 1.f, 1.f}; // its box on the screen, -1..1
    int       shotCount   = 0;
    bool      shotPending = false;
};
LastCamera lastCamera; // seat-shared: a diagnosis of whichever camera was the last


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
[[nodiscard]] ViewTest viewTest(const glm::vec3& origin, const glm::vec3& forward, int through = -1)
{
    ViewTest vt;
    vec3_t   h{origin.x, origin.y, origin.z};
    mleaf_t* leaf = through >= 0 ? destinationLeaf(viewGates().sides[static_cast<za::SizeT>(through)])
                                 : Mod_PointInLeaf(h, cl.worldmodel);
    if (!leaf || leaf->contents == CONTENTS_SOLID)
    {
        return vt;
    }
    vt.vis     = Mod_LeafPVS(leaf, cl.worldmodel);
    vt.head    = origin;
    vt.forward = forward;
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

#ifndef QVR_RELEASE
void checkMarks(const Record& r);
void drawTestMarks(qvk_cmd* c, const r_view_t* v);
void marksRound(const r_view_t* of);
#endif

namespace
{

// A gate's box in a camera's image, with its margin (its corners before the camera, and where its edges pass from there
// to behind it). False: it isn't in it.
[[nodiscard]] bool boxInImage(const Camera& cam, const Side& sd, glm::vec4& box)
{
    constexpr float         front = 0.05f; // (nearer than the near plane)
    const glm::vec4         all{cam.area.x, cam.area.y, cam.area.x + cam.area.z, cam.area.y + cam.area.w};
    glm::vec2               lo{1e9f}, hi{-1e9f};
    za::Array<glm::vec4, 8> at{};
    const auto              add = [&](const glm::vec4& p)
    {
        lo = glm::min(lo, glm::vec2{p} / p.w);
        hi = glm::max(hi, glm::vec2{p} / p.w);
    };
    for (int c = 0; c < 8; c++)
    {
        const glm::vec3 corner{(c & 1) ? sd.maxs.x : sd.mins.x,
                               (c & 2) ? sd.maxs.y : sd.mins.y,
                               (c & 4) ? sd.maxs.z : sd.mins.z};
        at[c] = cam.clip * glm::vec4{corner, 1.f};
        if (at[c].w >= front)
        {
            add(at[c]);
        }
    }
    for (int c = 0; c < 8; c++)
    {
        for (const int axis : {1, 2, 4})
        {
            const glm::vec4 &p = at[c], &q = at[c | axis];
            if (!(c & axis) && (p.w >= front) != (q.w >= front))
            {
                glm::vec4 cut = glm::mix(p, q, (front - p.w) / (q.w - p.w));
                cut.w         = front;
                add(cut);
            }
        }
    }
    if (hi.x < -1.f || hi.y < -1.f || lo.x > 1.f || lo.y > 1.f)
    {
        return false; // (all of it behind the camera too: hi stays under lo)
    }
    lo = glm::max(lo, glm::vec2{-1.f});
    hi = glm::min(hi, glm::vec2{1.f});
    const glm::vec2 corner{cam.area.x, cam.area.y},
        half{0.5f * static_cast<float>(cam.area.z), 0.5f * static_cast<float>(cam.area.w)};
    lo  = corner + (lo + 1.f) * half - cam.margin;
    hi  = corner + (hi + 1.f) * half + cam.margin;
    box = {za::max(lo.x, all.x), za::max(lo.y, all.y), za::min(hi.x, all.z), za::min(hi.y, all.w)};
    return box.x < box.z && box.y < box.w;
}

// The gates that a camera shows (or either eye's of two), the best first.
int rank(const Camera* cams, int eyes, int through, int depth, za::Array<ViewCandidate, 8>& out)
{
    const auto&            sides = viewGates().sides;
    const int              limit = viewLimit(depth);
    za::Array<ViewTest, 2> tests{};
    int                    count = 0;
    for (int e = 0; e < eyes; e++)
    {
        tests[e] = viewTest(cams[e].origin, cams[e].forward, through);
    }
    for (za::SizeT i = 0; i < sides.size(); i++)
    {
        ViewCandidate c;
        bool          any = false;
        c.side            = static_cast<int>(i);
        for (int e = 0; e < eyes; e++)
        {
            float d = 0.f, score = 0.f;
            // (one that isn't on the screen must not take another's place)
            if (tests[e].valid && !rejected(tests[e], i, d, score) && (through < 0 || beyondExit(through, i)) &&
                boxInImage(cams[e], sides[i], c.box[e]))
            {
                any = c.seen[e] = true;
                c.score         = za::max(c.score, score);
            }
        }
        if (!any)
        {
            continue;
        }
        int at = count;
        if (at == limit)
        {
            at = limit - 1;
            if (c.score <= out[at].score)
            {
                continue;
            }
        }
        else
        {
            ++count;
        }
        while (at > 0 && c.score > out[at - 1].score)
        {
            out[at] = out[at - 1];
            --at;
        }
        out[at] = c;
    }
    return count;
}

// A view of `depth` has one pixel for so many of the root's a side: vr_portals_recursion_scale times more each gate
// deeper, but never fewer than a 240-line view's, and never a fourth alone. Whole numbers, each a multiple of the last.
[[nodiscard]] int scaleAt(int depth, int height)
{
    const int step = za::clamp(static_cast<int>(vr_portals_recursion_scale.value), 1, 4), most = za::max(4, height / 240);
    int scale = 1;
    for (int d = 2; d <= depth; d++)
    {
        scale *= za::clamp(most / scale, 1, step);
    }
    return scale;
}

// The camera carried through a gate, its image cut to the gate's box there (at `step` times fewer pixels a side).
//
// Its depth is oblique (Lengyel's): the near plane is the gate's own, carried to the destination. With reversed Z,
// depth = 1 - kOblique * P / w, P the distance beyond that plane, w the distance along the view: nothing between the
// camera and the plane is drawn (its depth over 1); beyond it the depth falls as 1/distance as the usual reversed Z's
// does, and stays over 0 within the eyes' field of view (kOblique under the cosine of its widest angle): no far plane.
[[nodiscard]] Camera through(const Camera& cam, const Side& sd, const glm::vec4& box, int step, const glm::ivec2& image)
{
    constexpr int grid = 8; // (what a tiler and the coarse shading's rate like better than any corner)
    Camera        out;
    const auto down = [&](float v) { return static_cast<int>(glm::floor(v / static_cast<float>(step * grid))) * grid; };
    const auto up   = [&](float v) { return static_cast<int>(glm::ceil(v / static_cast<float>(step * grid))) * grid; };
    const int  x0 = za::max(down(box.x), 0), y0 = za::max(down(box.y), 0);
    out.area    = {x0, y0, za::max(za::min(up(box.z), image.x) - x0, 1), za::max(za::min(up(box.w), image.y) - y0, 1)};
    out.origin  = carriedView(sd, cam.origin);
    out.forward = sd.turn * cam.forward;
    out.margin  = cam.margin / static_cast<float>(step);

    const glm::mat3 turnBack = glm::transpose(sd.turn);
    glm::mat4       back{turnBack}; // the destination's room to the gate's
    back[3]  = glm::vec4{sd.from - turnBack * sd.to, 1.f};
    out.clip = cam.clip * back;

    // (Half a unit beyond the exit's plane: the exit gate's own teleport faces lie in it, and their copy facing back (a
    // liquid's faces are made both ways) would cover the view, once views within views draw teleport faces.)
    const glm::vec3 n = sd.turn * sd.normal;
    glm::vec4       plane{-n, glm::dot(n, sd.to) - 0.5f};
    plane.w -= za::max(glm::dot(plane, glm::vec4{out.origin, 1.f}) + 1.f,
                       0.f); // at least a unit before it: the depth's precision
    const float     cut = 1.f / static_cast<float>(step);
    const glm::vec2 size{out.area.z, out.area.w}, whole{cam.area.z, cam.area.w};
    const glm::vec2 k = whole * cut / size;
    const glm::vec2 b = (2.f * glm::vec2{cam.area.x, cam.area.y} + whole) * cut / size - 2.f * glm::vec2{x0, y0} / size - 1.f;
    out.cut = glm::vec4{k * glm::vec2{cam.cut}, k * glm::vec2{cam.cut.z, cam.cut.w} + b};
    for (int c = 0; c < 4; c++)
    {
        const float w = out.clip[c].w;
        out.clip[c].x = k.x * out.clip[c].x + b.x * w;
        out.clip[c].y = k.y * out.clip[c].y + b.y * w;
        out.clip[c].z = w - kOblique * plane[c];
    }
    return out;
}

[[nodiscard]] Camera cameraOf(const float origin[3], const float clip[16], int width, int height)
{
    Camera cam;
    cam.origin  = vec(origin);
    cam.clip    = glm::make_mat4(clip);
    cam.forward = glm::normalize(glm::vec3{cam.clip[0].w, cam.clip[1].w, cam.clip[2].w});
    cam.area    = {0, 0, width, height};
    cam.margin  = 0.01f * static_cast<float>(width);
    return cam;
}

void noteCamera(const Camera* cams, int eyes, const za::Array<ViewCandidate, 8>& seen, int count)
{
    lastCamera.origin  = cams[0].origin;
    lastCamera.forward = cams[0].forward;
    lastCamera.side    = count ? seen[0].side : -1;
    lastChosen()       = lastCamera.side;
    if (count)
    {
        const int       e = seen[0].seen[0] || eyes < 2 ? 0 : 1;
        const glm::vec2 size{cams[e].area.z, cams[e].area.w};
        const glm::vec4 box = seen[0].box[e];
        lastCamera.box      = {glm::vec2{box} / size * 2.f - 1.f, glm::vec2{box.z, box.w} / size * 2.f - 1.f};
    }
}

// Whether anything is looked through on this map at all.
[[nodiscard]] bool ready()
{
    if (!enabled())
    {
        if (const auto* local = localSource())
        {
            local->forget();
        }
        lastChosen() = -1;
        return false;
    }
    return vr_portals.value > 0.f && viewReady(cl.worldmodel, true) && !viewGates().sides.empty();
}

struct Making
{
    const r_view_t&               of;
    Pictures&                     to;
    glm::ivec2                    image{0};
    qvk_format                    format = QVK_RGBA16F;
    r_view_t*                     out    = nullptr;
    int                           count = 0, max = 0;
    int                           root = 0;
    za::Array<int, 2>             nested{}; // views within views, of each eye (vr_portals_recursion_max is an eye's)
    za::Array<int, kMaxDepth + 1> layers{};
};

[[nodiscard]] glm::vec3 anglesOf(const r_view_t& v)
{
    const float *f = v.axes[0], *r = v.axes[1], *u = v.axes[2];
    return glm::degrees(glm::vec3{-glm::asin(za::clamp(f[2], -1.f, 1.f)), za::atan2(f[1], f[0]), za::atan2(-r[2], u[2])});
}

// The views through the gates that the camera of record `by` shows (both eyes' cameras: a gate either sees is one
// layer, a view for each eye that sees it), each after those within it.
void addViews(Making& m, const Camera* cams, int eyes, int by)
{
    const int depth = round.records[by].depth, scale = round.records[by].scale;
    if (depth >= maxDepth())
    {
        return;
    }
    za::Array<ViewCandidate, 8> seen{};
    const int                   count = rank(cams, eyes, round.records[by].side, depth, seen);
    round.gates[depth]                = za::max(round.gates[depth], count);
    if (depth == 0)
    {
        noteCamera(cams, eyes, seen, count);
    }
    const int nestedMost = za::clamp(static_cast<int>(vr_portals_recursion_max.value), 0, 64);
    const int total = scaleAt(depth + 1, m.of.height), step = total / scale;
    int&      nested = m.nested[round.records[by].eye & 1]; // (a view within a view has one eye)
    for (int i = 0; i < count; i++)
    {
        const ViewCandidate& c     = seen[i];
        const int            views = (c.seen[0] ? 1 : 0) + (c.seen[1] ? 1 : 0);
        if ((depth > 0 && nested >= nestedMost) || m.count + views > m.max || round.count + views > mostRecords)
        {
            break;
        }
        m.max -= views; // (kept free of the views within these)
        Record&   parent    = round.records[by];
        const int layer     = parent.shown++;
        parent.sides[layer] = c.side;
        parent.step         = step;
        m.layers[depth + 1] = za::max(m.layers[depth + 1], parent.shown);
        for (int e = 0; e < eyes; e++)
        {
            if (!c.seen[e])
            {
                continue;
            }
            const Camera cam = through(cams[e],
                                       viewGates().sides[static_cast<za::SizeT>(c.side)],
                                       c.box[e],
                                       step,
                                       (m.image + total - 1) / total);
            r_view_t     v{};
            v.kind    = R_VIEW_PORTAL;
            v.eye     = eyes == 2 ? e : round.records[by].eye;
            v.seat    = m.of.seat;
            v.depth   = depth + 1;
            v.eyes    = 1;
            v.samples = 1; // (it is only read, by the gate's pixels)
            v.stream  = QVK_VIEWS;
            v.area    = {cam.area.x, cam.area.y, cam.area.z, cam.area.w};
            v.width   = cam.area.z;
            v.height  = cam.area.w;
            if (total == 1 && !m.of.direct && m.of.eyes == 1 && !m.of.area.x && !m.of.area.y)
            {
                v.rate = m.of.rate; // (the same pixels as the eye's)
            }
            geom::store(cam.origin, v.origin[0]);
            ZA_MEMCPY(v.viewproj[0], glm::value_ptr(cam.clip), sizeof(v.viewproj[0]));
            R_ViewFrustum(&v);
            R_ViewTargets(&v, &m.to.targets, m.to.width.size, m.to.height.size, m.format, 0);

            const int at = round.count++;
            Record&   r  = round.records[at];
            r            = Record{};
            r.clip       = cam.clip;
            r.eye        = v.eye;
            r.depth      = v.depth;
            r.window     = round.records[by].window;
            r.origin     = cam.origin;
            r.angles     = anglesOf(v);
            r.area       = cam.area;
            r.cut        = cam.cut;
            r.side       = c.side;
            r.parent     = by;
            r.root       = m.root;
            r.layer      = layer;
            r.scale      = total;
            addViews(m, &cam, 1, at);
            m.out[m.count++] = v;
        }
        m.max += views;
        nested += depth > 0 ? 1 : 0;
    }
}

[[nodiscard]] Pictures& picturesOf(const Record& r)
{
    return r.window ? pictures.window : pictures.eyes;
}

// Which layer of its depth's pictures a view through a gate goes to.
[[nodiscard]] int layerOf(const Record& r)
{
    const bool second = r.depth == 1 && !r.window && r.eye == 1;
    return r.layer + (second ? picturesOf(r).layers[r.depth - 1].size : 0);
}

// The pictures that a camera one gate less deep shows, its own eye's first (LiquidPortal: the second eye's lie behind
// the first's, and a pass of both adds half of the layers for the second).
[[nodiscard]] qvk_tex picturesFor(const Record& r, const r_view_t& v)
{
    const Pictures& p     = picturesOf(r);
    const qvk_image image = p.arrays[r.depth];
    if (r.depth == 0 && !r.window && v.eyes == 1 && r.eye == 1)
    {
        qvk_view_of second{};
        second.layer = p.layers[0].size;
        return qvk_sample_part(image, QVK_LINEAR, &second); // (to its last layer: named one alone it would be no array)
    }
    return qvk_sample(image, QVK_LINEAR);
}

void takeShot(const Record& r);

// What the view before this one drew, into its layer. Between two views, when no pass of theirs is open.
void copyPending()
{
    if (round.pending < 0)
    {
        return;
    }
    const Record& r = round.records[round.pending];
    Pictures&     p = picturesOf(r);
    round.pending   = -1;
    const qvk_rect area{r.area.x, r.area.y, r.area.z, r.area.w};
    qvk_copy(qvk_stream_cmd(QVK_VIEWS), p.arrays[r.depth - 1], 0, layerOf(r), area.x, area.y, p.targets.scene, 0, 0, area);
    if (lastCamera.shotPending)
    {
        takeShot(r);
    }
#ifndef QVR_RELEASE
    checkMarks(r);
#endif
}

void freePictures(Pictures& p)
{
    R_FreeTargets(&p.targets);
    for (qvk_image& a : p.arrays)
    {
        if (a.id)
        {
            qvk_image_destroy(&a);
        }
    }
    const int made = p.made;
    p              = Pictures{};
    p.made         = made;
}

} // namespace

void update(const float* origin, const float* angles)
{
    forgetViews();
    if (!ready())
    {
        return;
    }
    const refdef_t saved = r_refdef;
    float          proj[16], view[16], clip[16];
    VectorCopy(origin, r_refdef.vieworg);
    VectorCopy(angles, r_refdef.viewangles);
    R_StereoViewMatrices(proj, view, clip);
    r_refdef = saved;
    za::Array<ViewCandidate, 8> seen{};
    const Camera                cam = cameraOf(origin, clip, 1000, 1000);
    round.gates[0]                  = rank(&cam, 1, -1, 0, seen);
    noteCamera(&cam, 1, seen, round.gates[0]);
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
    return round.gates[za::clamp(depth, 0, kMaxDepth)];
}

// (a still's view too, vr_gatepicture.cpp: not the player's own, drawn without his HUD, hands and screens)
bool viewing()
{
    return drawnDepth() > 0 || stereo::isStill();
}

int viewDepth()
{
    return drawnDepth();
}

glm::vec4 cutOfEye()
{
    const Record* r = currentRecord();
    return r ? r->cut : glm::vec4{1.f, 1.f, 0.f, 0.f};
}

glm::vec3 cameraOrigin()
{
    const Record* r = currentRecord();
    return r && r->depth > 0 ? round.records[r->root].origin : vec(r_refdef.vieworg);
}

void trimTargets()
{
    const za::U64 now = qvk_frame_number();
    for (Pictures* p : {&pictures.eyes, &pictures.window})
    {
        if (p->targets.scene.id && p->targetsUsed + idleFrames < now)
        {
            freePictures(*p);
        }
        for (za::SizeT d = 0; d < p->arrays.size(); d++) // (views within views went out of sight, or off)
        {
            if (p->arrays[d].id && p->used[d] + idleFrames < now)
            {
                qvk_image_destroy(&p->arrays[d]);
                p->layers[d] = Grown{};
            }
        }
    }
}

void releaseTargets()
{
    freePictures(pictures.eyes);
    freePictures(pictures.window);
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
    auto                              members()
    {
        return mem::list(views);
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
struct Luma
{
    float mean = 0.f, max = 0.f; // luma 0..255
    int   black    = 0;          // under 12
    int   geometry = 0;          // not the clear
    float depthMax = 0.f;
};
} // namespace

namespace
{

// vr_portals_shot: the view through a gate just drawn, read back (it waits for the GPU: a diagnosis).
void takeShot(const Record& r)
{
    const r_targets_t& t     = picturesOf(r).targets;
    const int          width = r.area.z, height = r.area.w;
    const za::SizeT    n = static_cast<za::SizeT>(width) * height;
    za::Vector<float>  rgb(n * 4), depth(n);
    const qvk_rect     area{r.area.x, r.area.y, width, height};
    lastCamera.shotPending = false;
    if (!qvk_read(t.scene, 0, 0, area, QVK_RGBA32F, rgb.data()) || !qvk_read(t.zbuffer, 0, 0, area, QVK_R32F, depth.data()))
    {
        Con_Printf("VR portal shot: the view couldn't be read.\n");
        return;
    }
    const Record& root = round.records[r.root];
    Con_Printf("VR portal shot %d: side %d eye %d, %dx%d, eye (%.2f %.2f %.2f)\n",
               lastCamera.shotCount,
               r.side,
               r.eye,
               width,
               height,
               root.origin.x,
               root.origin.y,
               root.origin.z);
    Con_Printf("  drawn from (%.2f %.2f %.2f), angles (%.2f %.2f %.2f)\n",
               r.origin.x,
               r.origin.y,
               r.origin.z,
               r.angles.x,
               r.angles.y,
               r.angles.z);
    Con_Printf("  its box: %d %d, a pixel of it %d of the eye's\n", r.area.x, r.area.y, r.scale);
    Luma l;
    for (za::SizeT i = 0; i < n; i++)
    {
        const float y = (0.299f * rgb[i * 4] + 0.587f * rgb[i * 4 + 1] + 0.114f * rgb[i * 4 + 2]) * 255.f;
        l.mean += y;
        l.max = za::max(l.max, y);
        l.black += y < 12.f ? 1 : 0;
        l.geometry += depth[i] > 0.f && depth[i] < 1.f ? 1 : 0;
        l.depthMax = za::max(l.depthMax, depth[i]);
    }
    Con_Printf("  gate box  %6d px  mean %6.1f max %6.1f black%% %5.1f geometry%% %5.1f depth max %.4f\n",
               static_cast<int>(n),
               l.mean / static_cast<float>(n),
               l.max,
               100.f * l.black / static_cast<float>(n),
               100.f * l.geometry / static_cast<float>(n),
               l.depthMax);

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
    const za::String path = dir + "/" + va("%s_%03d.png", cl.mapname[0] ? cl.mapname : "none", lastCamera.shotCount);
    if (Image_WritePNGPath(path.cStr(), png.data(), width, height, 24, false))
    {
        Con_Printf("  Wrote %s\n", path.cStr());
    }
    // Its float scene too (as vr_eyeshot 2's .pfm: bottom row first), to compare with the eye's over the same pixels.
    const za::String pfm = dir + "/" + va("%s_%03d.pfm", cl.mapname[0] ? cl.mapname : "none", lastCamera.shotCount);
    if (FILE* f = fopen(pfm.cStr(), "wb"))
    {
        fprintf(f, "PF\n%d %d\n-1.0\n", width, height);
        for (za::SizeT i = 0; i < n; i++)
        {
            fwrite(&rgb[i * 4], sizeof(float), 3, f);
        }
        fclose(f);
    }
    ++lastCamera.shotCount;
}

} // namespace

} // namespace qvr::portals

using namespace qvr;

// r_passes.c, a round's start: the views through the gates that `of` sees, each before the one that shows it.
extern "C" int VR_PortalViews(const r_view_t* of, r_view_t* out, int max)
{
    using namespace portals;
    if (of->kind == R_VIEW_PORTAL || of->kind == R_VIEW_STILL || !cl.worldmodel) // (a still's round may lie within another's)
    {
        return 0;
    }
    if (!round.collecting)
    {
        forgetViews();
        round.collecting = true;
#ifndef QVR_RELEASE
        marksRound(of);
#endif
    }
    if (const int test = R_PassesTestGates(of, out, max)) // (`vr_allpasses gates`)
    {
        return test;
    }
    if (round.count >= mostRecords)
    {
        return 0;
    }
    const int root = round.count++;
    Record&   r    = round.records[root];
    r              = Record{};
    r.clip         = glm::make_mat4(of->viewproj[0]);
    r.eye          = of->eyes == 2 ? 0 : of->eye;
    r.window       = of->kind != R_VIEW_EYE;
    r.origin       = vec(of->origin[0]);
    r.area         = {of->area.x, of->area.y, of->area.w, of->area.h};
    r.root         = root;
    if (!ready())
    {
        return 0;
    }

    const qvk_image_desc image = *qvk_image_info(of->scene); // (a copy: its place may go to the next image made)
    Making               m{*of, picturesOf(r)};
    // As large as the image that shows them, so that their size stays while a part of it is drawn (dynamic resolution,
    // a seat's tile); a headset's image is larger than anything drawn into it.
    m.image  = of->direct ? glm::ivec2{of->width, of->height} : glm::ivec2{image.width, image.height};
    m.format = of->direct ? tonemap::sceneImageFormat() : image.format;
    m.out    = out;
    m.max    = max;
    m.root   = root;
    Camera cams[2];
    for (int e = 0; e < of->eyes; e++)
    {
        cams[e] = cameraOf(of->origin[e], of->viewproj[e], of->width, of->height);
    }
    m.to.width.want(m.image.x);
    m.to.height.want(m.image.y);
    addViews(m, cams, of->eyes, root);
    if (!m.count)
    {
        return 0;
    }
    m.to.targetsUsed = qvk_frame_number();
    for (int d = 0; d < kMaxDepth; d++)
    {
        if (!m.layers[d + 1])
        {
            continue;
        }
        const int            scale = scaleAt(d + 1, of->height), eyes = d == 0 && !r.window ? 2 : 1;
        const qvk_image_desc before = *qvk_image_info(m.to.arrays[d]);
        qvk_image_desc       desc{};
        desc.name   = "portal views";
        desc.format = m.format;
        desc.kind   = QVK_2D_ARRAY;
        desc.width  = (m.to.width.size + scale - 1) / scale;
        desc.height = (m.to.height.size + scale - 1) / scale;
        desc.layers = m.to.layers[d].want(m.layers[d + 1]) * eyes;
        desc.use    = QVK_DRAWN | QVK_COPIED;
        if (qvk_image_ensure(&m.to.arrays[d], &desc))
        {
            const float black[4] = {0.f, 0.f, 0.f, 1.f};
            qvk_image_clear(m.to.arrays[d], black);
            m.to.made++;
            Con_DPrintf("VR: teleporter views' pictures (depth %d) made: %dx%d, %d layers (were %dx%d, %d)\n",
                        d + 1,
                        desc.width,
                        desc.height,
                        desc.layers,
                        before.width,
                        before.height,
                        before.layers);
        }
        m.to.used[d] = qvk_frame_number();
    }
    return m.count;
}

// R_SetupView's start: which view is drawn next. One through a gate has no r_refdef of its own: the camera's, turned.
extern "C" void VR_PortalSetup(const r_view_t* v)
{
    using namespace portals;
    round.collecting = false;
    round.current    = -1;
    for (int i = 0; i < round.count && v->kind != R_VIEW_STILL; i++)
    {
        const Record& r = round.records[i];
        if ((r.depth > 0) == (v->kind == R_VIEW_PORTAL) && r.eye == (v->eyes == 2 ? 0 : v->eye) &&
            !ZA_MEMCMP(glm::value_ptr(r.clip), v->viewproj[0], sizeof(v->viewproj[0])))
        {
            round.current = i;
            break;
        }
    }
    const Record* r = currentRecord();
    if (r && r->depth > 0)
    {
        if (!round.carried)
        {
            round.refdef  = r_refdef;
            round.carried = true;
        }
        geom::store(r->origin, r_refdef.vieworg);
        geom::store(r->angles, r_refdef.viewangles);
    }
    else if (round.carried)
    {
        r_refdef      = round.refdef;
        round.carried = false;
    }
}

// The view's frame data and images: the gates it shows. (The frame data of a view made from r_refdef was filled before
// its round's gates were known.)
extern "C" bool VR_Portals_Gather(r_view_t* v)
{
    using namespace portals;
    copyPending();
    VR_PortalFrameData(r_framedata.portalplane, r_framedata.portalmin, r_framedata.portalmax);
    v->set.image[QVK_VI_GATE_PICTURE] = VR_GatePictureTexture();
    const Record* r                   = currentRecord();
    if (!r)
    {
        return false;
    }
    if (r->shown)
    {
        const float scale            = 1.f / static_cast<float>(r->step);
        v->set.image[QVK_VI_PORTALS] = picturesFor(*r, *v);
        r_framedata.portaluv[0]      = r->depth > 0 || v->direct ? 0.f : -static_cast<float>(v->area.x) * scale;
        r_framedata.portaluv[1]      = r->depth > 0 || v->direct ? 0.f : -static_cast<float>(v->area.y) * scale;
        r_framedata.portaluv[2]      = scale;
        r_framedata.portaluv[3]      = static_cast<float>(r->scale * r->step); // the layer's pixels to the root view's
    }
    if (r->depth > 0)
    {
        const int area[4] = {v->area.x, v->area.y, v->area.w, v->area.h};
        for (int i = 0; i < 4; i++)
        {
            r_framedata.sceneviewport[i] = static_cast<float>(area[i]);
        }
        round.pending = round.current;
    }
    return false;
}

// R_TrimTargets, once a frame.
extern "C" void VR_PortalTrimTargets(void)
{
    portals::trimTargets();
}

// R_SetupView: in the view through the gate, the leaf it is seen from is the destination's, just beyond its point (the
// view itself is carried behind it: in a wall, or another room, whose PVS would leave the
// destination out, dark); else the view's own.
extern "C" mleaf_t* VR_PortalViewLeaf(mleaf_t* leaf)
{
    const int      side = portals::enabled() ? portals::drawnSide() : -1;
    mleaf_t* const dest = side >= 0 ? portals::destinationLeaf(portals::viewGates().sides[static_cast<za::SizeT>(side)])
                                    : nullptr;
    return dest ? dest : leaf;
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

#ifndef QVR_RELEASE
extern "C" bool vk_pipelines_patient(bool on); // vk/vk_core.h, which needs Vulkan's headers

namespace qvr::portals
{
namespace
{
// vr_portals_marks: three squares in each view through a gate of the next rounds (the last is judged), along the ray
// through the view's middle: a red one before the gate's plane, which must not be seen, a green one beyond it, and a
// blue one twice as wide further off, seen round the green one. Then its picture and its depth are read back: whether
// they are where the camera that looks through the gate would see them in the other room, as large and as deep.
struct Marks
{
    int            wanted = 0;                 // rounds still to come
    bool           on = false, judged = false; // drawn in this round; and it is the last
    testkit::Tally tally;
    int            views    = 0;
    bool           bothEyes = false; // the round's view is of both: `second` the second's matrix
    glm::mat4      second{1.f};
};
Marks                 marks; // seat-shared: one test at a time
constexpr const char* marksName = "vr_portals_marks";

struct MarkPlace
{
    glm::vec3 at[3];   // red, green, blue
    float     half[3]; // units
    float     pixels;  // half the green one's side
    float     depth;   // its depth
};
MarkPlace markPlace(const Record& r)
{
    const Side&     sd  = viewGates().sides[static_cast<za::SizeT>(r.side)];
    const auto      row = [&](int i) { return glm::vec3{r.clip[0][i], r.clip[1][i], r.clip[2][i]}; };
    const glm::vec3 x = row(0), y = row(1), forward = row(3);
    glm::vec3       ray = glm::normalize(glm::cross(x, y));
    ray *= glm::dot(ray, forward) < 0.f ? -1.f : 1.f;
    const glm::vec3 beyond = -(sd.turn * sd.normal);
    const float     reach  = -(glm::dot(beyond, r.origin - sd.to) - 0.5f) / glm::dot(beyond, ray); // to the near plane
    const float     along[3] = {reach * 0.6f, reach + 4.f, reach + 8.f}, sizes[3] = {3.f, 1.f, 2.f};
    MarkPlace       out;
    out.pixels = glm::floor(0.125f * static_cast<float>(za::min(r.area.z, r.area.w)));
    // (the image's right: what is left of the clip's x without the way ahead; a pixel is so many units at distance 1)
    const float across = glm::length(x - forward * glm::dot(x, forward)) * 0.5f * static_cast<float>(r.area.z);
    for (int i = 0; i < 3; i++)
    {
        out.at[i]   = r.origin + ray * along[i];
        out.half[i] = out.pixels * sizes[i] * along[i] * glm::dot(ray, forward) / across;
    }
    const float behind = za::max(-(glm::dot(beyond, r.origin - sd.to) - 0.5f), 1.f); // (as `through` has it)
    const float w      = along[1] * glm::dot(ray, forward);
    out.depth          = 1.f - kOblique * (glm::dot(beyond, ray) * along[1] - behind) / w;
    return out;
}

void takeMark(const Record& r, const float* colours, int width, int x, int y, const glm::vec3& want, const char* what)
{
    const float* p = colours + 4 * (static_cast<za::SizeT>(y) * width + x);
    marks.tally
        .check(glm::distance(glm::vec3{p[0], p[1], p[2]}, want) < 0.02f,
               marksName,
               va("%s, %d deep through side %d, eye %d: %.2f %.2f %.2f", what, r.depth, r.side, r.eye, p[0], p[1], p[2]));
}

} // namespace

void checkMarks(const Record& r)
{
    if (!marks.judged)
    {
        return;
    }
    const MarkPlace place = markPlace(r);
    const Pictures& p     = picturesOf(r);
    const int width = r.area.z, height = r.area.w, x = width / 2, y = height / 2, half = static_cast<int>(place.pixels);
    const qvk_rect area{r.area.x, r.area.y, width, height};
    za::Vector<float> colours(static_cast<za::SizeT>(width) * height * 4), depth(static_cast<za::SizeT>(width) * height);
    marks.views++;
    marks.tally.check(qvk_read(p.arrays[r.depth - 1], 0, layerOf(r), area, QVK_RGBA32F, colours.data()),
                      marksName,
                      "the picture was read");
    takeMark(r, colours.data(), width, x, y, {0.f, 1.f, 0.f}, "the green mark in the middle");
    if (half >= 5) // (in a view of a few pixels the middle says enough)
    {
        takeMark(r, colours.data(), width, x + half - 2, y - half + 2, {0.f, 1.f, 0.f}, "its corner");
        takeMark(r, colours.data(), width, x + half + 2, y, {0.f, 0.f, 1.f}, "the blue one right of it");
        takeMark(r, colours.data(), width, x, y + 2 * half - 2, {0.f, 0.f, 1.f}, "the blue one's edge");
    }
    const float* outside = colours.data() + 4 * (static_cast<za::SizeT>(y) * width + x - 2 * half - half / 2);
    marks.tally.check(!(outside[0] > 0.9f && outside[1] < 0.1f),
                      marksName,
                      va("no red mark, %d deep through side %d", r.depth, r.side));
    if (!qvk_device()->tiler) // (there it stays in the tile)
    {
        marks.tally.check(qvk_read(p.targets.zbuffer, 0, 0, area, QVK_R32F, depth.data()), marksName, "the depth was read");
        const float got = depth[static_cast<za::SizeT>(y) * width + x];
        marks.tally.check(za::fabs(got - place.depth) < 2e-4f + kOblique * static_cast<float>(r.scale) /
                                                                    static_cast<float>(round.records[r.root].area.w),
                          marksName,
                          va("its depth %.5f, should be %.5f", got, place.depth));
    }
    // Carried back through every gate on the way, the green mark is under the same pixel of the first camera.
    glm::vec3 seen = place.at[1];
    for (const Record* q = &r; q->depth > 0; q = &round.records[q->parent])
    {
        const Side& sd = viewGates().sides[static_cast<za::SizeT>(q->side)];
        seen           = glm::transpose(sd.turn) * (seen - sd.to) + sd.from;
    }
    const Record&   root  = round.records[r.root];
    const int       eye   = r.eye == 1 && !r.window && marks.bothEyes ? 1 : 0;
    const glm::vec4 clip  = (eye ? marks.second : root.clip) * glm::vec4{seen, 1.f};
    const glm::vec2 pixel = (glm::vec2{clip} / clip.w * 0.5f + 0.5f) * glm::vec2{root.area.z, root.area.w} /
                            static_cast<float>(r.scale);
    const glm::vec2 mine{static_cast<float>(r.area.x) + 0.5f * static_cast<float>(width),
                         static_cast<float>(r.area.y) + 0.5f * static_cast<float>(height)};
    marks.tally.check(glm::distance(pixel, mine) < 0.1f,
                      marksName,
                      va("%d deep through side %d, eye %d: the first camera sees it at %.2f %.2f, drawn at %.2f %.2f",
                         r.depth,
                         r.side,
                         r.eye,
                         pixel.x,
                         pixel.y,
                         mine.x,
                         mine.y));
}
void drawTestMarks(qvk_cmd* c, const r_view_t* v)
{
    const Record* r = currentRecord();
    if (!marks.on || !c || !r || r->depth < 1)
    {
        return;
    }
    const MarkPlace            place = markPlace(*r);
    const glm::vec3            right = vec(v->axes[1]), up = vec(v->axes[2]);
    const glm::vec4            colours[3] = {{1.f, 0.f, 0.f, 1.f}, {0.f, 1.f, 0.f, 1.f}, {0.f, 0.f, 1.f, 1.f}};
    za::Array<gfx::Vertex, 18> tris{};
    int                        n = 0;
    for (int i = 0; i < 3; i++)
    {
        for (const glm::vec2 k : {glm::vec2{-1.f, -1.f}, {1.f, -1.f}, {1.f, 1.f}, {-1.f, -1.f}, {1.f, 1.f}, {-1.f, 1.f}})
        {
            tris[n].pos     = place.at[i] + (right * k.x + up * k.y) * place.half[i];
            tris[n++].color = colours[i];
        }
    }
    gfx::State state;
    state.shade        = gfx::Shade::Color;
    state.blend        = gfx::Blend::Opaque;
    state.depthWrite   = true;
    const bool patient = vk_pipelines_patient(true); // (a mark left out would be no fault of the view's)
    gfx::draw({tris.data(), tris.size()}, r->clip, state);
    vk_pipelines_patient(patient);
}

// A round begins: the marks asked for are drawn in it; those of the last one were.
void marksRound(const r_view_t* of)
{
    if (marks.judged)
    {
        marks.judged = false;
        Con_Printf("%s: %d views through gates\n", marksName, marks.views);
        marks.tally.verdict(marksName);
    }
    marks.on = marks.wanted > 0;
    if (marks.on && --marks.wanted == 0)
    {
        marks.judged = true;
        marks.views  = 0;
        marks.tally.reset();
        marks.bothEyes = of->eyes == 2;
        marks.second   = glm::make_mat4(of->viewproj[1]);
    }
}

static void marks_f()
{
    marks.wanted = 40;
}
} // namespace qvr::portals
#endif

// Nothing: a view through a gate is cut to the gate's box (portals::through), and there is nothing outside of it to
// keep from being shaded. The test's marks are drawn here, first of all that the view draws.
extern "C" void VR_PortalMask_Draw(qvk_cmd* c, const r_view_t* v)
{
#ifndef QVR_RELEASE
    portals::drawTestMarks(c, v);
#else
    (void)c, (void)v;
#endif
}

// VR_WaterView (each view's frame data): the sides shown on the teleport faces in the view being drawn
// (world/liquid.glsl, LiquidPortal; within a view through a gate, the views drawn for it: vr_portals_recursion): each
// one's plane (normal towards the eye, distance), its box (w: how much of the view is shown, 0 none).
extern "C" void VR_PortalFrameData(float plane[8][4], float mins[8][4], float maxs[8][4])
{
    ZA_MEMSET(plane, 0, 8 * 4 * sizeof(float));
    ZA_MEMSET(mins, 0, 8 * 4 * sizeof(float));
    ZA_MEMSET(maxs, 0, 8 * 4 * sizeof(float));
    const portals::Record* r = portals::currentRecord();
    if (!portals::enabled() || !r || stereo::isStill())
    {
        return;
    }
    for (int layer = 0; layer < r->shown; ++layer)
    {
        const portals::Side& sd = portals::viewGates().sides[static_cast<za::SizeT>(r->sides[layer])];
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

extern "C" int VR_PortalDrawing(void)
{
    return portals::viewing() ? 1 : 0;
}

// R_DrawBrushModels_Water, R_EntHasWater: in a view through a gate, the teleport faces are left out unless views
// within views are on (vr_portals_recursion): then they show the views drawn for them, and the deepest views' faces
// their shimmer.
extern "C" int VR_PortalHideTeleport(void)
{
    return portals::drawnDepth() > 0 && portals::maxDepth() <= 1 ? 1 : 0;
}

extern "C" float VR_TeleportOpacity(void)
{
    return portals::enabled() ? za::clamp(vr_teleporter_surface_opacity.value, 0.f, 1.f) : 1.f;
}

namespace qvr::portals
{
// vr_portals_view (Debug > Teleporters): why this frame looks through a gate or through none - every side of every gate
// in the map, and the rule that stops it (the same test rank() acts on), plus what the last frame drew: the scene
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
    const auto& sides = viewGates().sides;
    Con_Printf("VR portals: looking through side %d (%d sides, range %g, vr_portals %g)\n",
               lastCamera.side,
               static_cast<int>(sides.size()),
               kRange,
               vr_portals.value);
    int root = -1;
    for (int i = 0; i < round.count; i++)
    {
        root = round.records[i].depth == 0 ? i : root;
    }
    Con_Printf("  last camera: %d gate views rendered (limit %d)\n", root >= 0 ? round.records[root].shown : 0, viewLimit(0));
    for (int d = 1; d < maxDepth(); d++) // views within views: the last view of each depth's own
    {
        const Record* last = nullptr;
        for (int i = 0; i < round.count; i++)
        {
            last = round.records[i].depth == d && round.records[i].root == root ? &round.records[i] : last;
        }
        Con_Printf("  within the last view %d gate%s deep: %d views rendered (limit %d), the first through side %d\n",
                   d,
                   d > 1 ? "s" : "",
                   last ? last->shown : 0,
                   viewLimit(d),
                   last && last->shown ? last->sides[0] : -1);
    }
    Con_Printf("  last frame: %s\n",
               root >= 0 && round.records[root].shown ? "the scene through the gate, drawn for that camera"
                                                      : "nothing drawn through a gate (its faces are dark)");
    for (int i = 0; i < round.count; i++)
    {
        const Record& r = round.records[i];
        if (r.depth > 0)
        {
            Con_Printf("  view %d: %d gate%s deep through side %d, for view %d (eye %d), %dx%d at %d %d, 1/%d of the pixels a side\n",
                       i,
                       r.depth,
                       r.depth > 1 ? "s" : "",
                       r.side,
                       r.parent,
                       r.eye,
                       r.area.z,
                       r.area.w,
                       r.area.x,
                       r.area.y,
                       r.scale);
        }
    }
    for (const Pictures* p : {&pictures.eyes, &pictures.window})
    {
        Con_Printf("  the %s pictures: %dx%d, layers %d %d %d %d, made %d times\n",
                   p == &pictures.eyes ? "eyes'" : "window's",
                   p->width.size,
                   p->height.size,
                   p->arrays[0].id ? p->layers[0].size : 0,
                   p->arrays[1].id ? p->layers[1].size : 0,
                   p->arrays[2].id ? p->layers[2].size : 0,
                   p->arrays[3].id ? p->layers[3].size : 0,
                   p->made);
    }
    if (lastCamera.side >= 0 && lastCamera.side < static_cast<int>(sides.size()))
    {
        Con_Printf("  its box on that camera's screen: x %.3f..%.3f y %.3f..%.3f\n",
                   lastCamera.box.x,
                   lastCamera.box.z,
                   lastCamera.box.y,
                   lastCamera.box.w);
        const Side& s = sides[static_cast<za::SizeT>(lastCamera.side)];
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
        // Where the view through it is drawn from: the head carried through the gate.
        const glm::vec3 carried = carriedView(s, lastCamera.origin);
        Con_Printf("  the view is drawn from (%.0f %.0f %.0f), turned %.0f\n", carried.x, carried.y, carried.z, s.yaw);
    }
    const ViewTest vt = viewTest(lastCamera.origin, lastCamera.forward);
    if (!vt.valid)
    {
        Con_Printf("  the head is not in the world: no gate is looked through.\n");
        return;
    }
    Con_Printf("  head (%.0f %.0f %.0f)\n", vt.head.x, vt.head.y, vt.head.z);
    for (za::SizeT i = 0; i < sides.size(); i++)
    {
        float       d = 0.f, score = 0.f;
        const char* why = rejected(vt, i, d, score);
        Con_Printf("  side %d: %-22s %6.0f units  score %.4g\n", static_cast<int>(i), why ? why : "looked through", d, score);
    }
}

static void shot_f()
{
    lastCamera.shotPending = true;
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

extern "C" int VR_PortalAliasMay(void)
{
    return qvr::portals::viewWalk() && !qvr::portals::viewGates().sides.empty();
}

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
#ifndef QVR_RELEASE
    Cmd_AddCommand("vr_portals_marks", marks_f);
#endif
    Cmd_AddCommand("vr_portals_selfview_test", selfViewTest_f);
    Cmd_AddCommand("vr_portals_reachtest", reachTest_f);
}
} // namespace qvr::portals
