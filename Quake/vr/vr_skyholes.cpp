// vr_skyholes.cpp -- skylight: a roof holed to the sky throws a soft light into the room (vr_skyholes.hpp).

#include "vr_skyholes.hpp"

#include "q_types.h"
#include "common.h"
#include "console.h"
#include "sys.h"
#include "client.h"
#include "gl_model.h"
#include "vr_brushes.hpp"
#include "vr_brushlight.hpp"
#include "vr_geomod.hpp"
#include "tunables/vr_tunables_misc_s.hpp"

#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

namespace qvr::skyholes
{
namespace
{

constexpr double grid      = 24.0; // the columns' spacing
constexpr int    slotCount = brushlight::skyLightSlots;
constexpr double pi        = 3.14159265358979323846;
constexpr double unit      = 128.0; // (a light's value is its light at 128 units: brushlight's falloffUnit)
constexpr double openShare = 0.75;  // an open floor's share of "_sunlight2" (the dome's suns, their angle term)

// skylight3: the place and the strength are the same on every client and after a load, whatever the order the carves
// came in: both are worked out from the list of boxes and the open columns alone, with nothing remembered of where a
// light stood (the slot it takes is remembered, which no surface's light depends on).
constexpr int searchAll = 4;     // up to this many boxes every column is tried again at a change; over it, the
                                 // latest carve's and the older boxes' columns under it
constexpr double moveFar = 96.0; // the light leaves its first place when the hole's middle is further off than this
constexpr double bytes   = 0.5;  // a lightmap byte per light unit (brushlight's rangeScale)

struct Column
{
    int    x{0}, y{0}; // grid steps
    double under{0.0}; // where its way up starts: in the room, just under its box
    int    hole{-1};
    int    box{0}; // the first box of the list over it
};

struct Hole
{
    glm::dvec3 middle{0.0}; // (the columns' sum while gathered)
    int        columns{0};
    glm::dvec3 origin{0.0};
    int        box{0x7fffffff}; // the first box of the list over one of its columns
};

struct Slot
{
    bool       on{false};
    glm::dvec3 origin{0.0}, colour{1.0};
    double     value{0.0}, cap{0.0}, reach{0.0};
    double     least{0.0}, end{0.0}; // (end: where it adds nothing more -- the surfaces past it are left alone)
    int        columns{0};
};

struct Settings
{
    double gain, cap, reach, bounce, merge, deflt;
    int    most;
    double step, least;

    bool operator==(const Settings&) const = default;
};

struct State
{
    const qmodel_t*                world{nullptr};
    bool                           fresh{true};
    unsigned                       version{0};
    za::U32                        serial{0};
    Settings                       settings{};
    Slot                           slots[slotCount];
    za::Vector<lightfixtures::Off> lit, vacated;
    // Map-local scratch. Repeated cuts keep capacity until the map is cleared.
    za::Vector<Column> discovered;
    za::Vector<Hole>   parts, holes;
    za::Vector<int>    stack, order, into, waiting;
    za::Vector<Column> known;     // the columns found open so far (sorted)
    int                boxes{0};  // the boxes at the last search
    int                latest{0}; // ... the first of those the last carve added
    // (the last search: its time, the columns tried and open, the holes before the merge)
    double ms{0.0}, worstMs{0.0};
    int    tried{0}, open{0}, found{0}, searches{0};
};
State state; // seat-shared: the one world's (as the relight's)

[[nodiscard]] bool before(const Column& a, const Column& b)
{
    return a.x != b.x ? a.x < b.x : a.y < b.y;
}

[[nodiscard]] int columnAt(const za::Vector<Column>& columns, int x, int y);

struct Footprint
{
    int x0, x1, y0, y1;
};

[[nodiscard]] Footprint footprint(const za::Vector<glm::dvec3>& boxes, int i)
{
    const glm::dvec3& lo = boxes[static_cast<za::SizeT>(i) * 2];
    const glm::dvec3& hi = boxes[static_cast<za::SizeT>(i) * 2 + 1];
    return Footprint{static_cast<int>(za::ceil(lo.x / grid)),
                     static_cast<int>(za::floor(hi.x / grid)),
                     static_cast<int>(za::ceil(lo.y / grid)),
                     static_cast<int>(za::floor(hi.y / grid))};
}

// The open columns over the carved boxes found (state.known: sorted, each once); true on additions or rollback. A
// column found open stays open (a carve takes solid away) and is not tried again. skylight3: a change tries the columns
// of the boxes the last carve added, and those of the older boxes under them (a column is straight: only a box over it
// can open it); all of them while the boxes are few. (Every one at each change before: in a map carved all over,
// thousands on the main thread.)
[[nodiscard]] bool openColumns()
{
    const za::Vector<glm::dvec3>& boxes      = geomod::boxList();
    const int                     count      = static_cast<int>(boxes.size() / 2);
    const bool                    rolledBack = count < state.boxes;
    if (rolledBack)
    {
        state.known.clear();
        state.boxes = state.latest = 0;
    }
    if (count > state.boxes)
    {
        state.latest = state.boxes;
    }
    state.boxes     = count;
    const int from  = count <= searchAll ? 0 : state.latest;
    auto&     fresh = state.discovered;
    fresh.clear();
    const auto tryAt = [&](int i, int x, int y)
    {
        if (columnAt(state.known, x, y) >= 0)
        {
            return;
        }
        state.tried++;
        const double under = boxes[static_cast<za::SizeT>(i) * 2].z - 2.0;
        if (!brushlight::skyOpened(glm::dvec3{x * grid, y * grid, under}))
        {
            return;
        }
        int first = i; // (the first box of the list over it: the same whichever box's way up found it open)
        for (int k = 0; k < i; k++)
        {
            const Footprint f = footprint(boxes, k);
            if (x >= f.x0 && x <= f.x1 && y >= f.y0 && y <= f.y1)
            {
                first = k;
                break;
            }
        }
        fresh.pushBack(Column{x, y, under, -1, first});
    };
    for (int i = from; i < count; i++)
    {
        const Footprint f = footprint(boxes, i);
        for (int x = f.x0; x <= f.x1; x++)
        {
            for (int y = f.y0; y <= f.y1; y++)
            {
                tryAt(i, x, y);
            }
        }
    }
    for (int i = 0; i < from; i++)
    {
        const Footprint f = footprint(boxes, i);
        for (int n = from; n < count; n++)
        {
            const Footprint g = footprint(boxes, n);
            for (int x = za::max(f.x0, g.x0); x <= za::min(f.x1, g.x1); x++)
            {
                for (int y = za::max(f.y0, g.y0); y <= za::min(f.y1, g.y1); y++)
                {
                    tryAt(i, x, y);
                }
            }
        }
    }
    if (fresh.empty())
    {
        return rolledBack; // Recompute slots even when the last opening disappeared.
    }
    for (const Column& c : state.known)
    {
        fresh.pushBack(c);
    }
    // (one found from two boxes in this search: the lower start kept, whichever came first)
    za::stableSort(fresh.begin(), fresh.end(), [](const Column& a, const Column& b) {
        return before(a, b) || (!before(b, a) && a.under < b.under);
    });
    state.known.clear();
    for (const Column& c : fresh)
    {
        if (state.known.empty() || before(state.known.back(), c))
        {
            state.known.pushBack(c);
        }
    }
    return true;
}

[[nodiscard]] int columnAt(const za::Vector<Column>& columns, int x, int y)
{
    za::SizeT    lo = 0, hi = columns.size();
    const Column want{x, y, 0.0, -1};
    while (lo < hi)
    {
        const za::SizeT mid = (lo + hi) / 2;
        if (before(columns[mid], want))
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }
    return lo < columns.size() && columns[lo].x == x && columns[lo].y == y ? static_cast<int>(lo) : -1;
}

// The holes: columns side by side (a flood over the grid), then those whose middles are within `merge` together, the
// widest first. skylight3: each one's light under the roof at its column nearest the middle of its first box (the first
// of the list over one of its columns): a place that stays as the hole widens, so what the surfaces see of it is kept
// (it stood at the column nearest the hole's middle, which moved with every rocket); when the hole's middle is far
// from it, at the column nearest that middle on a coarse lattice.
void findHoles(za::Vector<Hole>& holes, double merge)
{
    auto& columns = state.known;
    for (Column& column : columns)
    {
        column.hole = -1;
    }
    const za::Vector<glm::dvec3>& boxes = geomod::boxList();
    state.open                          = static_cast<int>(columns.size());
    auto& parts                         = state.parts;
    auto& stack                         = state.stack;
    parts.clear();
    stack.clear();
    for (za::SizeT i = 0; i < columns.size(); i++)
    {
        if (columns[i].hole >= 0)
        {
            continue;
        }
        const int k = static_cast<int>(parts.size());
        parts.pushBack(Hole{});
        columns[i].hole = k;
        stack.pushBack(static_cast<int>(i));
        while (!stack.empty())
        {
            const Column c = columns[static_cast<za::SizeT>(stack.back())];
            stack.popBack();
            parts[static_cast<za::SizeT>(k)].middle += glm::dvec3{c.x * grid, c.y * grid, c.under};
            parts[static_cast<za::SizeT>(k)].columns++;
            for (int dx = -1; dx <= 1; dx++)
            {
                for (int dy = -1; dy <= 1; dy++)
                {
                    const int n = columnAt(columns, c.x + dx, c.y + dy);
                    if (n >= 0 && columns[static_cast<za::SizeT>(n)].hole < 0)
                    {
                        columns[static_cast<za::SizeT>(n)].hole = k;
                        stack.pushBack(n);
                    }
                }
            }
        }
    }
    state.found = static_cast<int>(parts.size());
    // (the widest first; of two as wide the one further west, then south: the same order everywhere)
    auto& order = state.order;
    order.clear();
    for (za::SizeT k = 0; k < parts.size(); k++)
    {
        order.pushBack(static_cast<int>(k));
    }
    za::stableSort(order.begin(),
                   order.end(),
                   [&](int a, int b)
    {
        const Hole& ha = parts[static_cast<za::SizeT>(a)];
        const Hole& hb = parts[static_cast<za::SizeT>(b)];
        return ha.columns != hb.columns ? ha.columns > hb.columns : a < b;
    });
    auto& into = state.into; // a part's hole
    into.assign(parts.size(), -1);
    for (const int k : order)
    {
        const Hole&      p = parts[static_cast<za::SizeT>(k)];
        const glm::dvec3 m = p.middle / static_cast<double>(p.columns);
        int              h = -1;
        for (za::SizeT j = 0; j < holes.size() && h < 0; j++)
        {
            const glm::dvec3 hm = holes[j].middle / static_cast<double>(holes[j].columns);
            if (glm::length(hm - m) < merge)
            {
                h = static_cast<int>(j);
            }
        }
        if (h < 0)
        {
            h = static_cast<int>(holes.size());
            holes.pushBack(Hole{});
        }
        holes[static_cast<za::SizeT>(h)].middle += p.middle;
        holes[static_cast<za::SizeT>(h)].columns += p.columns;
        into[static_cast<za::SizeT>(k)] = h;
    }
    for (const Column& c : columns)
    {
        Hole& h = holes[static_cast<za::SizeT>(into[static_cast<za::SizeT>(c.hole)])];
        h.box   = za::min(h.box, c.box);
    }
    for (za::SizeT j = 0; j < holes.size(); j++)
    {
        // (its column nearest `to`, the first in the columns' order of those as near)
        const auto nearest = [&](const glm::dvec3& to)
        {
            double best = 1e30;
            for (const Column& c : columns)
            {
                if (into[static_cast<za::SizeT>(c.hole)] != static_cast<int>(j))
                {
                    continue;
                }
                const double dx = c.x * grid - to.x, dy = c.y * grid - to.y;
                if (dx * dx + dy * dy < best)
                {
                    best            = dx * dx + dy * dy;
                    holes[j].origin = glm::dvec3{c.x * grid, c.y * grid, c.under};
                }
            }
        };
        const glm::dvec3 m = holes[j].middle / static_cast<double>(holes[j].columns);
        const za::SizeT  b = static_cast<za::SizeT>(holes[j].box) * 2;
        nearest(b + 1 < boxes.size() ? (boxes[b] + boxes[b + 1]) * 0.5 : m);
        const double dx = holes[j].origin.x - m.x, dy = holes[j].origin.y - m.y;
        if (dx * dx + dy * dy > moveFar * moveFar)
        {
            nearest(glm::dvec3{za::floor(m.x / moveFar + 0.5) * moveFar, za::floor(m.y / moveFar + 0.5) * moveFar, m.z});
        }
    }
    for (Hole& h : holes)
    {
        h.origin.z = brushlight::skyRoof(h.origin) - 2.0; // (just under the roof it is in)
    }
    za::stableSort(holes.begin(), holes.end(), [](const Hole& a, const Hole& b) { return a.columns > b.columns; });
}

} // namespace

void reset()
{
    state = State{};
}

bool update(za::Vector<int>& switched)
{
    state.vacated.clear();
    const qmodel_t* w = cl.worldmodel;
    if (!w)
    {
        return false;
    }
    if (w != state.world)
    {
        state       = State{};
        state.world = w;
    }
    const int first = brushlight::skyLightFirst();
    if (first < 0)
    {
        return false;
    }
    const double   gain   = za::max(static_cast<double>(vr_skyhole_gain.value), 0.0);
    const double   cap    = za::max(static_cast<double>(vr_skyhole_cap.value), 0.0);
    const double   reach  = za::max(static_cast<double>(vr_skyhole_reach.value), 16.0);
    const double   bounce = za::max(static_cast<double>(vr_skyhole_bounce.value), 0.0);
    const double   merge  = za::max(static_cast<double>(vr_skyhole_merge.value), 0.0);
    const double   deflt  = za::max(static_cast<double>(vr_skyhole_default.value), 0.0);
    const int      most   = za::min(za::max(static_cast<int>(vr_skyhole_max.value), 0), slotCount);
    const double   step   = za::max(static_cast<double>(vr_skyhole_step.value), 1.0);
    const double   least  = za::max(static_cast<double>(vr_skyhole_least.value), 0.0);
    const Settings settings{gain, cap, reach, bounce, merge, deflt, most, step, least};
    const unsigned version = geomod::version();
    const za::U32  serial  = brushes::worldPieceSerial(); // (skylight3: the world's pieces, not every loose brush)
    if (!state.fresh && version == state.version && serial == state.serial && settings == state.settings)
    {
        return false;
    }
    if (geomod::staging())
    {
        return false; // (a carve's pieces being made on the pool: the next frame, as the fixtures)
    }
    const bool fresh = state.fresh, set = settings != state.settings;
    if (state.fresh)
    {
        for (int k = 0; k < slotCount; k++) // (a reset: none lit first, as the relight's samples made anew have it)
        {
            brushlight::setSkyLight(k, false, glm::dvec3{0.0}, 0.0, glm::dvec3{1.0}, 0.0, 0.0, 0.0);
        }
    }
    state.fresh    = false;
    state.version  = version;
    state.serial   = serial;
    state.settings = settings;
    // The sky's light on an open floor (light units): the dome's, and the sun's share thrown back off its patch; a map
    // with neither key: the default sky's, a pale blue.
    double     sky = 0.0, sun = 0.0;
    glm::dvec3 skyColour{1.0}, sunColour{1.0};
    brushlight::skyKeys(sky, skyColour, sun, sunColour);
    glm::dvec3 open = skyColour * (sky * openShare) + sunColour * (sun * bounce);
    if (sky <= 0.0 && sun <= 0.0)
    {
        open = glm::dvec3{0.75, 0.85, 1.0} * deflt;
    }
    const double brightest = za::max(za::max(open.r, open.g), open.b);
    auto&        holes     = state.holes;
    holes.clear();
    const double t0   = Sys_DoubleTime();
    const bool   lit  = gain > 0.0 && brightest > 0.0 && most > 0; // (off, or a map without sky keys: no search)
    state.tried       = 0;
    const bool opened = lit && openColumns();
    if (lit && !opened && !fresh && !set)
    {
        // (skylight3: no column new and no setting changed: the holes and their lights are as they stand)
        state.ms      = (Sys_DoubleTime() - t0) * 1000.0;
        state.worstMs = za::max(state.worstMs, state.ms);
        state.searches++;
        return false;
    }
    state.open = state.found = 0;
    if (lit)
    {
        findHoles(holes, merge);
    }
    state.ms      = (Sys_DoubleTime() - t0) * 1000.0;
    state.worstMs = za::max(state.worstMs, state.ms);
    state.searches++;
    // The holes into the slots: one near where a light stands keeps its slot, the others take the free ones.
    Slot       next[slotCount];
    bool       taken[slotCount]{};
    const auto make = [&](const Hole& h)
    {
        Slot s;
        s.on      = true;
        s.origin  = h.origin;
        s.columns = h.columns;
        s.colour  = open / brightest;
        // (a patch of sky of the hole's area seen from a floor d under it gives the open floor's light times
        // area / (pi d^2): the light's value is that at 128 units)
        // skylight3: the open area in coarse steps (each `step` times the last, the nearest to it), so a rocket that
        // widens the hole a little leaves the light, and every surface it lights, as it is. (Products only: the same
        // value on every machine.)
        double       area = 1.0;
        const double half = za::sqrt(step);
        while (step > 1.001 && area * half <= static_cast<double>(h.columns))
        {
            area *= step;
        }
        area = step > 1.001 ? area : static_cast<double>(h.columns);
        // Lift the indirect contribution without adding a light or increasing the maximum trace radius.
        s.value = gain * brushlight::skyHoleGain() * brightest * (area * grid * grid) / (pi * unit * unit);
        s.cap   = brightest * cap;
        s.reach = reach;
        s.least = least;
        // ... and its end from its strength: where it would add under half of `least` lightmap units (brushlight's
        // lightValue eases it out from `least`; a small hole's light was traced out to the full reach for under a
        // unit). Halving, sums and products only: the same on every machine.
        s.end = reach;
        if (least > 0.0)
        {
            double lo = 0.0, hi = reach;
            for (int i = 0; i < 24; i++)
            {
                const double d = (lo + hi) * 0.5, u = d / reach, fade = 1.0 - u * u;
                const double v              = za::min(s.value / ((d / unit) * (d / unit)), s.cap) * fade * fade * bytes;
                (v > least * 0.5 ? lo : hi) = d;
            }
            s.end = hi;
        }
        return s;
    };
    auto& waiting = state.waiting;
    waiting.clear();
    for (za::SizeT j = 0; j < holes.size() && static_cast<int>(j) < most; j++)
    {
        int at = -1;
        for (int k = 0; k < slotCount && at < 0; k++)
        {
            if (state.slots[k].on && !taken[k] && glm::length(state.slots[k].origin - holes[j].origin) < 48.0)
            {
                at = k;
            }
        }
        if (at < 0)
        {
            waiting.pushBack(static_cast<int>(j));
            continue;
        }
        taken[at] = true;
        next[at]  = make(holes[j]);
    }
    for (const int j : waiting)
    {
        for (int k = 0; k < slotCount; k++)
        {
            if (!taken[k])
            {
                taken[k] = true;
                next[k]  = make(holes[static_cast<za::SizeT>(j)]);
                break;
            }
        }
    }
    bool any = false;
    state.lit.clear();
    for (int k = 0; k < slotCount; k++)
    {
        const Slot& was  = state.slots[k];
        const Slot& now  = next[k];
        const bool  same = was.on == now.on &&
                           (!now.on ||
                            (glm::length(was.origin - now.origin) < 0.01 && za::abs(was.value - now.value) < 1e-6 &&
                             za::abs(was.cap - now.cap) < 1e-6 && za::abs(was.reach - now.reach) < 1e-6 &&
                             za::abs(was.least - now.least) < 1e-6 && glm::length(was.colour - now.colour) < 1e-6));
        if (now.on)
        {
            state.lit.pushBack(lightfixtures::Off{now.origin, now.end});
        }
        if (same)
        {
            // The quantized brightness can stay fixed while the area and diagnostic signature change.
            state.slots[k].columns = now.columns;
            continue;
        }
        if (was.on && now.on && glm::length(was.origin - now.origin) + was.end > now.end)
        {
            state.vacated.pushBack(lightfixtures::Off{was.origin, was.end});
        }
        brushlight::setSkyLight(k, now.on, now.origin, now.value, now.colour, now.cap, now.reach, now.least);
        state.slots[k] = now;
        switched.pushBack(first + k);
        any = true;
    }
    return any;
}

const za::Vector<lightfixtures::Off>& lights()
{
    return state.lit;
}

const za::Vector<lightfixtures::Off>& vacated()
{
    return state.vacated;
}

void print()
{
    int lit = 0;
    // (the lights' sign: their places, values and reaches whatever their slots -- a remote client and a loaded game
    // show the same)
    za::Vector<int> order;
    for (int k = 0; k < slotCount; k++)
    {
        if (state.slots[k].on)
        {
            lit++;
            order.pushBack(k);
        }
    }
    za::stableSort(order.begin(),
                   order.end(),
                   [](int a, int b)
    {
        const glm::dvec3& p = state.slots[a].origin;
        const glm::dvec3& q = state.slots[b].origin;
        return p.x != q.x ? p.x < q.x : (p.y != q.y ? p.y < q.y : p.z < q.z);
    });
    za::U32    sign = 2166136261u;
    const auto fold = [&](double v)
    { sign = (sign ^ static_cast<za::U32>(static_cast<za::I64>(za::floor(v + 0.5)))) * 16777619u; };
    for (const int k : order)
    {
        const Slot& s = state.slots[k];
        fold(s.origin.x * 8.0);
        fold(s.origin.y * 8.0);
        fold(s.origin.z * 8.0);
        fold(s.value * 100.0);
        fold(s.end * 8.0);
        fold(s.columns);
    }
    Con_Printf("sky holes: %d lights, sign %08x; the last search %.3f ms (the worst of %d: %.3f ms), %d columns tried, %d open, in %d holes\n",
               lit,
               sign,
               state.ms,
               state.searches,
               state.worstMs,
               state.tried,
               state.open,
               state.found);
    int asked[brushlight::skyAskCounts];
    brushlight::skyAsked(asked);
    Con_Printf(
        "sky holes: %d lines asked about (and again: %d a box took the witness, %d a box crossed, "
        "%d the world's pieces changed)\nsky holes: %d of them traced through the carve, %d found open\n",
        asked[0],
        asked[1],
        asked[2],
        asked[3],
        asked[4],
        asked[5]);
    for (int k = 0; k < slotCount; k++)
    {
        const Slot& s = state.slots[k];
        if (s.on)
        {
            Con_Printf(
                "  sky hole %d: light at %.0f %.0f %.0f, %d square units open, value %.1f (never over %.0f), ends at %.0f, "
                "colour %.2f %.2f %.2f\n",
                k,
                s.origin.x,
                s.origin.y,
                s.origin.z,
                static_cast<int>(s.columns * grid * grid),
                s.value,
                s.cap,
                s.end,
                s.colour.r,
                s.colour.g,
                s.colour.b);
        }
    }
}

} // namespace qvr::skyholes
