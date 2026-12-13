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

struct Column
{
    int    x{0}, y{0}; // grid steps
    double under{0.0}; // where its way up starts: in the room, just under its box
    int    hole{-1};
};

struct Hole
{
    glm::dvec3 middle{0.0}; // (the columns' sum while gathered)
    int        columns{0};
    glm::dvec3 origin{0.0};
};

struct Slot
{
    bool       on{false};
    glm::dvec3 origin{0.0}, colour{1.0};
    double     value{0.0}, cap{0.0}, reach{0.0};
    int        columns{0};
};

struct State
{
    const qmodel_t*                world{nullptr};
    bool                           fresh{true};
    unsigned                       version{0};
    za::U32                        serial{0};
    double                         settings{-1.0};
    Slot                           slots[slotCount];
    za::Vector<lightfixtures::Off> lit, vacated;
    za::Vector<Column>             known; // the columns found open so far (sorted)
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

// The open columns over the carved boxes, sorted, each once.
void openColumns(za::Vector<Column>& out)
{
    const za::Vector<glm::dvec3>& boxes = geomod::boxList();
    za::Vector<Column>            all;
    for (za::SizeT i = 0; i + 1 < boxes.size(); i += 2)
    {
        const glm::dvec3& lo = boxes[i];
        const glm::dvec3& hi = boxes[i + 1];
        const int         x0 = static_cast<int>(za::ceil(lo.x / grid)), x1 = static_cast<int>(za::floor(hi.x / grid));
        const int         y0 = static_cast<int>(za::ceil(lo.y / grid)), y1 = static_cast<int>(za::floor(hi.y / grid));
        for (int x = x0; x <= x1; x++)
        {
            for (int y = y0; y <= y1; y++)
            {
                // (a column found open stays open: a carve takes solid away -- not tried again)
                if (const int known = columnAt(state.known, x, y); known >= 0)
                {
                    all.pushBack(state.known[static_cast<za::SizeT>(known)]);
                    continue;
                }
                state.tried++;
                if (brushlight::skyOpened(glm::dvec3{x * grid, y * grid, lo.z - 2.0}))
                {
                    all.pushBack(Column{x, y, lo.z - 2.0, -1});
                }
            }
        }
    }
    za::stableSort(all.begin(), all.end(), before);
    for (const Column& c : all)
    {
        if (out.empty() || before(out.back(), c))
        {
            out.pushBack(c);
        }
    }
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
// widest first; each one's light under the roof at its column nearest the middle.
void findHoles(za::Vector<Hole>& holes, double merge)
{
    za::Vector<Column> columns;
    openColumns(columns);
    state.known = columns;
    state.open  = static_cast<int>(columns.size());
    za::Vector<Hole> parts;
    za::Vector<int>  stack;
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
    za::Vector<int> order;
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
    za::Vector<int> into; // a part's hole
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
    for (za::SizeT j = 0; j < holes.size(); j++)
    {
        const glm::dvec3 m    = holes[j].middle / static_cast<double>(holes[j].columns);
        double           best = 1e30;
        for (const Column& c : columns)
        {
            if (into[static_cast<za::SizeT>(c.hole)] != static_cast<int>(j))
            {
                continue;
            }
            const double dx = c.x * grid - m.x, dy = c.y * grid - m.y;
            if (dx * dx + dy * dy < best)
            {
                best            = dx * dx + dy * dy;
                holes[j].origin = glm::dvec3{c.x * grid, c.y * grid, c.under};
            }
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
    const double gain      = za::max(static_cast<double>(vr_skyhole_gain.value), 0.0);
    const double cap       = za::max(static_cast<double>(vr_skyhole_cap.value), 0.0);
    const double reach     = za::max(static_cast<double>(vr_skyhole_reach.value), 16.0);
    const double bounce    = za::max(static_cast<double>(vr_skyhole_bounce.value), 0.0);
    const double merge     = za::max(static_cast<double>(vr_skyhole_merge.value), 0.0);
    const double deflt     = za::max(static_cast<double>(vr_skyhole_default.value), 0.0);
    const int    most      = za::min(za::max(static_cast<int>(vr_skyhole_max.value), 0), slotCount);
    const double settings  = gain + cap * 3.0 + reach * 7.0 + bounce * 11.0 + merge * 13.0 + deflt * 17.0 + most * 19.0;
    const unsigned version = geomod::version();
    const za::U32  serial  = brushes::editSerial();
    if (!state.fresh && version == state.version && serial == state.serial && settings == state.settings)
    {
        return false;
    }
    if (geomod::staging())
    {
        return false; // (a carve's pieces being made on the pool: the next frame, as the fixtures)
    }
    if (state.fresh)
    {
        for (int k = 0; k < slotCount; k++) // (a reset: none lit first, as the relight's samples made anew have it)
        {
            brushlight::setSkyLight(k, false, glm::dvec3{0.0}, 0.0, glm::dvec3{1.0}, 0.0, 0.0);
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
    const double     brightest = za::max(za::max(open.r, open.g), open.b);
    za::Vector<Hole> holes;
    const double     t0 = Sys_DoubleTime();
    state.tried = state.open = state.found = 0;
    if (gain > 0.0 && brightest > 0.0 && most > 0)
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
        s.value = gain * brightest * (h.columns * grid * grid) / (pi * unit * unit);
        s.cap   = brightest * cap;
        s.reach = reach;
        return s;
    };
    za::Vector<int> waiting;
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
        const Slot& was = state.slots[k];
        const Slot& now = next[k];
        const bool same = was.on == now.on &&
                          (!now.on || (glm::length(was.origin - now.origin) < 0.01 && za::abs(was.value - now.value) < 1e-6 &&
                                       za::abs(was.cap - now.cap) < 1e-6 && za::abs(was.reach - now.reach) < 1e-6 &&
                                       glm::length(was.colour - now.colour) < 1e-6));
        if (now.on)
        {
            state.lit.pushBack(lightfixtures::Off{now.origin, now.reach});
        }
        if (same)
        {
            continue;
        }
        if (was.on && now.on && (glm::length(was.origin - now.origin) > 1.0 || was.reach > now.reach))
        {
            state.vacated.pushBack(lightfixtures::Off{was.origin, was.reach});
        }
        brushlight::setSkyLight(k, now.on, now.origin, now.value, now.colour, now.cap, now.reach);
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
    for (const Slot& s : state.slots)
    {
        lit += s.on ? 1 : 0;
    }
    Con_Printf("sky holes: %d lights; the last search %.3f ms (the worst of %d: %.3f ms), %d columns tried, %d open, in %d holes\n",
               lit,
               state.ms,
               state.searches,
               state.worstMs,
               state.tried,
               state.open,
               state.found);
    for (int k = 0; k < slotCount; k++)
    {
        const Slot& s = state.slots[k];
        if (s.on)
        {
            Con_Printf(
                "  sky hole %d: light at %.0f %.0f %.0f, %d square units open, value %.1f (never over %.0f), reach %.0f, "
                "colour %.2f %.2f %.2f\n",
                k,
                s.origin.x,
                s.origin.y,
                s.origin.z,
                static_cast<int>(s.columns * grid * grid),
                s.value,
                s.cap,
                s.reach,
                s.colour.r,
                s.colour.g,
                s.colour.b);
        }
    }
}

} // namespace qvr::skyholes
