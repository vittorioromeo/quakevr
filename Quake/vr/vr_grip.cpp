// vr_grip.cpp -- see vr_grip.hpp.

#include "vr_grip_measure.hpp"
#include "vr_connection.hpp"
#include "vr_grip.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "vr_box3d.hpp"
#include "vr_limbmodel.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "host.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_reload.hpp"
#include "tunables/vr_tunables_reload.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "vr_gripfit.hpp"
#include "vr_held.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include "vr_props.hpp"
#include "vr_geom_closest.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"

using namespace qvr;

namespace qvr::grip
{
namespace
{

struct MeasuredHands
{
    HandFrame             frames[2]{};
    gripfit::PlayerRig    rigs[2]{};
    za::Vector<glm::vec4> fists[2];
    int                   grabs{};
};
seat::PerConnection<MeasuredHands, seat::Replication::Replicated> playerHands{"grip measurements"};

// The settings of a slot that place it.
struct Settings
{
    Mode mode{Mode::WhereTaken};
    glm::vec3 move{0.f}; // the offset (Fixed: the place), the hand's frame (x forward, y left, z up), mirrored for the left
    glm::vec3 turn{0.f}; // pitch, yaw, roll, degrees, mirrored for the left
    glm::vec3 com{0.f};  // its centre of mass off its drawn middle (its axes)
    glm::vec3 tip{0.f};
    float     handleFrom{0.f}, handleTo{0.f}, handleTilt{25.f};
};

Settings settingsOf(int slot, bool left)
{
    using props::Key;
    Settings  s;
    const int mode = static_cast<int>(za::lround(props::value(slot, Key::GripMode)));
    s.mode         = mode >= 0 && mode <= 3 ? static_cast<Mode>(mode) : Mode::WhereTaken;
    s.move         = {props::value(slot, Key::GripX), props::value(slot, Key::GripY), props::value(slot, Key::GripZ)};
    if (s.mode == Mode::Fixed)
    {
        s.move *= props::size(slot); // its origin's place: a point of it, which grows with its Size
    }
    s.turn = {props::value(slot, Key::GripPitch), props::value(slot, Key::GripYaw), props::value(slot, Key::GripRoll)};
    if (left)
    {
        s.move.y = -s.move.y;
        s.turn.y = -s.turn.y;
        s.turn.z = -s.turn.z;
    }
    s.com = {props::scaledValue(slot, Key::ComX), props::scaledValue(slot, Key::ComY), props::scaledValue(slot, Key::ComZ)};
    s.tip = {props::scaledValue(slot, Key::TipX), props::scaledValue(slot, Key::TipY), props::scaledValue(slot, Key::TipZ)};
    s.handleFrom = props::scaledValue(slot, Key::HandleFrom);
    s.handleTo   = props::scaledValue(slot, Key::HandleTo);
    s.handleTilt = za::clamp(props::value(slot, Key::HandleTilt), 0.f, 90.f);
    return s;
}

// The least turn taking the unit vector `a` to the unit vector `b` (a half turn about any axis across them if opposite).
glm::mat3 turnBetween(const glm::vec3& a, const glm::vec3& b)
{
    const float c    = za::clamp(glm::dot(a, b), -1.f, 1.f);
    glm::vec3   axis = glm::cross(a, b);
    const float s    = glm::length(axis);
    if (s < 1e-6f)
    {
        if (c > 0.f)
        {
            return glm::mat3{1.f};
        }
        axis = glm::cross(a, za::fabs(a.x) < 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f});
    }
    return glm::mat3_cast(glm::angleAxis(za::atan2(s, c), glm::normalize(axis)));
}

glm::mat3 orthonormal(const glm::mat3& m)
{
    const glm::vec3 x = glm::normalize(m[0]);
    const glm::vec3 y = glm::normalize(m[1] - x * glm::dot(x, m[1]));
    return glm::mat3{x, y, glm::cross(x, y)};
}

glm::vec3 middleOf(const Prop& prop)
{
    return (prop.lo + prop.hi) * 0.5f;
}

// The farthest the prop (placed at `rot`, its middle at `centre`) reaches from its middle along `dir`.
float reach(const Prop& prop, const glm::mat3& rot, const glm::vec3& centre, const glm::vec3& dir)
{
    const glm::vec3 d    = glm::transpose(rot) * dir; // in its axes
    float           most = 0.f;
    if (!prop.vertices.empty())
    {
        for (const glm::vec3& v : heldVertices(prop))
        {
            most = za::max(most, glm::dot(v - centre, d));
        }
        return most;
    }
    for (int i = 0; i < 8; i++)
    {
        const glm::vec3 v{(i & 1) ? prop.hi.x : prop.lo.x,
                          (i & 2) ? prop.hi.y : prop.lo.y,
                          (i & 4) ? prop.hi.z : prop.lo.z};
        most = za::max(most, glm::dot(v - centre, d));
    }
    return most;
}

// A handled thing's handle (Along the Handle; a force grab's catch): its long axis, its head and the handle along it.
struct Handle
{
    int   k{0};      // its long axis
    float head{1.f}; // the way its head is along it
    float from{0.f}, to{0.f};
};

Handle handleOf(const Prop& prop, const Settings& s)
{
    Handle hd;
    hd.k                = longAxis(prop);
    const int       k   = hd.k;
    const glm::vec3 mid = middleOf(prop);
    // Its head, the end out of the fist on the index finger's side: its melee tip's (a knife's blade, whatever its
    // weight: the bayonet's is towards its socket, and its blade hung below the fist, his flat note 2026-11-27), else
    // the end its weight is towards, else +. (A torch's tip and weight agree: its burning end.)
    if (s.tip != glm::vec3{0.f} && za::fabs(s.tip[k] - mid[k]) > 1e-3f)
    {
        hd.head = s.tip[k] > mid[k] ? 1.f : -1.f;
    }
    else if (za::fabs(s.com[k]) > 1e-3f)
    {
        hd.head = s.com[k] > 0.f ? 1.f : -1.f;
    }
    // The handle: Handle From .. To along the long axis (its model's units from its origin); both 0: the butt's half,
    // short of its end (12% to 45% of its length from the butt).
    hd.from = za::min(s.handleFrom, s.handleTo);
    hd.to   = za::max(s.handleFrom, s.handleTo);
    if (s.handleFrom == 0.f && s.handleTo == 0.f)
    {
        const float len  = prop.hi[k] - prop.lo[k];
        const float butt = hd.head > 0.f ? prop.lo[k] : prop.hi[k];
        hd.from          = butt + hd.head * 0.12f * len;
        hd.to            = butt + hd.head * 0.45f * len;
        if (hd.from > hd.to)
        {
            za::genericSwap(hd.from, hd.to);
        }
    }
    return hd;
}

// A force grab's catch of a thing with a handle (Handle From .. To set: the bayonet, the torch; serverTake `caught`):
// taken as a hand closing on its handle takes it, whatever way it flew in (his VR note vrtesthall_2026-12-02_17-34-59:
// a caught bayonet hung off the fist): its long axis along the grip channel, its head towards the index finger, its
// thinnest side on the palm, the handle's middle at the channel's point. Its grip mode places it from there as from a
// grab (In the Palm keeps that turn about the palm's normal; Along the Handle holds the handle there).
Place caughtPlace(const Prop& prop, const Settings& s, const HandFrame& frame, const Place& taken)
{
    const Handle hd = handleOf(prop, s);
    glm::vec3    axis{0.f};
    axis[hd.k]         = hd.head;
    const glm::vec3 cd = glm::normalize(frame.channelDir);
    glm::mat3       r  = orthonormal(turnBetween(glm::normalize(taken.rot * axis), cd) * taken.rot);
    // About the long axis: the thinner of its other two sides onto the palm (a knife's flat, its edge to the fingers).
    const glm::vec3 size = prop.hi - prop.lo;
    const int       a1 = (hd.k + 1) % 3, a2 = (hd.k + 2) % 3;
    const int       thin  = size[a1] <= size[a2] ? a1 : a2;
    const glm::vec3 n     = glm::normalize(frame.palmNormal);
    const glm::vec3 flatN = n - cd * glm::dot(n, cd); // (the palm's normal across the channel)
    if (glm::length(flatN) > 1e-3f)
    {
        const glm::vec3 a = glm::normalize(r[thin]);
        const glm::vec3 u = glm::normalize(flatN);
        r                 = orthonormal(turnBetween(a, glm::dot(a, u) >= 0.f ? u : -u) * r);
    }
    glm::vec3 grip = middleOf(prop);
    grip[hd.k]     = (hd.from + hd.to) * 0.5f;
    return {frame.channelPoint - r * grip, r};
}

// Along the Handle (vr_grip.hpp): the handle through the fist's grip channel.
Place handlePlace(const Prop& prop, const Settings& s, const HandFrame& frame, const Place& taken)
{
    const Handle    hd   = handleOf(prop, s);
    const int       k    = hd.k;
    const float     head = hd.head, from = hd.from, to = hd.to;
    const glm::vec3 mid = middleOf(prop);

    // The point of the handle the fist is at: where the grip channel's point is along the long axis as taken, kept on
    // the handle.
    const glm::vec3 cp    = frame.channelPoint;
    const glm::vec3 local = glm::transpose(taken.rot) * (cp - taken.pos);
    glm::vec3       held  = mid;
    held[k]               = za::clamp(local[k], from, to);

    // Its long axis along the channel: its head towards the index finger unless it was taken clearly the other way
    // round (within 60 degrees of the little finger's side), leaning off the channel as taken, at most Handle Tilt.
    glm::vec3 axis{0.f};
    axis[k]              = head;
    const glm::vec3 a0   = glm::normalize(taken.rot * axis);
    const glm::vec3 cd   = glm::normalize(frame.channelDir);
    const glm::vec3 u    = glm::dot(a0, cd) >= -0.5f ? cd : -cd;
    glm::vec3       a1   = a0;
    const float     lean = za::acos(za::clamp(glm::dot(a0, u), -1.f, 1.f));
    const float     most = glm::radians(s.handleTilt);
    if (lean > most)
    {
        const glm::vec3 across = glm::cross(u, a0);
        a1 = glm::length(across) > 1e-5f ? glm::mat3_cast(glm::angleAxis(most, glm::normalize(across))) * u : u;
    }
    Place p;
    p.rot = orthonormal(turnBetween(a0, glm::normalize(a1)) * taken.rot);
    p.pos = cp - p.rot * held;
    return p;
}

} // namespace

HandFrame handFrameOf(const edict_t* player, int hand, bool left)
{
    const int slot = progs::clientSlot(player);
    if (slot >= 0 && (hand == 0 || hand == 1))
    {
        const auto& frame = playerHands.get(slot).frames[hand];
        if (frame.measured)
            return frame;
    }
    return defaultFrame(left);
}

void setPlayerFrame(int slot, int hand, const HandFrame& frame)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD && (hand == 0 || hand == 1))
        playerHands.get(slot).frames[hand] = frame;
}

Place palmPlace(const Prop& prop, const glm::vec3& centre, const HandFrame& frame, const Place& taken)
{
    const glm::vec3 n = glm::normalize(frame.palmNormal);
    // The face nearest the palm flat on it: of its axes, the one nearest the palm's normal (either way) turned onto it,
    // the least (so its turn about the normal, how it was taken, is kept). Never its longest (a long stone lies in the
    // palm, it doesn't stand out of it past the fingers).
    const glm::vec3 size    = prop.hi - prop.lo;
    const int       longest = size.x >= size.y && size.x >= size.z ? 0 : size.y >= size.z ? 1 : 2;
    int             best    = longest == 0 ? 1 : 0;
    float           bestDot = -1.f;
    for (int i = 0; i < 3; i++)
    {
        if (i == longest)
        {
            continue;
        }
        const float d = za::fabs(glm::dot(glm::normalize(taken.rot[i]), n));
        if (d > bestDot)
        {
            bestDot = d;
            best    = i;
        }
    }
    const glm::vec3 a = glm::normalize(taken.rot[best]);
    Place           p;
    p.rot = orthonormal(turnBetween(a, glm::dot(a, n) >= 0.f ? n : -n) * taken.rot);
    // Its middle over the grip channel (where the fingers curl round what they hold: the palm's middle is nearer the
    // wrist, and a stone there is out of the fingers' reach), on the palm's skin, as far out as it reaches back towards
    // the palm.
    const glm::vec3 over = frame.channelPoint - n * glm::dot(frame.channelPoint - frame.palm, n);
    const glm::vec3 c    = over + n * reach(prop, p.rot, centre, -n);
    p.pos                = c - p.rot * centre;
    return p;
}

// The middle of `prop`'s mesh at `at` along its axis `k` (a bent leg's is well off its box's): of its triangles cut
// there (a shin has no vertex between its knee and its ankle).
[[nodiscard]] glm::vec3 middleAt(const Prop& prop, int k, float at)
{
    const za::Span<const glm::vec3> vertices = heldVertices(prop);
    glm::vec3                       lo{1e9f}, hi{-1e9f};
    for (za::SizeT t = 0; t + 2 < vertices.size(); t += 3)
    {
        for (za::SizeT j = 0; j < 3; j++)
        {
            const glm::vec3 &a = vertices[t + j], &b = vertices[t + (j + 1) % 3];
            if ((a[k] <= at) != (b[k] <= at))
            {
                const glm::vec3 cut = a + (b - a) * ((at - a[k]) / (b[k] - a[k]));
                lo                  = glm::min(lo, cut);
                hi                  = glm::max(hi, cut);
            }
        }
    }
    glm::vec3 middle = lo.x <= hi.x ? (lo + hi) * 0.5f : middleOf(prop);
    middle[k]        = at;
    return middle;
}

// A piece torn off a body by the hand that held it there (serverTake `torn`): the hand was closed on it, and it lies in
// the closed hand, whatever way the pull had turned it from the real one: a limb lying along the grip channel there,
// the way round and at the place along it that it was held; a head, or a stump, in the palm.
Place tornPlace(const Prop& prop, const HandFrame& frame, const Place& taken)
{
    const glm::vec3 size = prop.hi - prop.lo;
    const int       k    = longAxis(prop);
    if (size[k] < 1.5f * za::max(size[(k + 1) % 3], size[(k + 2) % 3]))
    {
        if (prop.own > 0 && prop.own < static_cast<int>(prop.vertices.size()))
        {
            return {surfacePlace(prop, frame, taken), taken.rot}; // (a shin with its foot: its box's middle is in the air)
        }
        return palmPlace(prop, middleOf(prop), frame, taken);
    }
    const glm::vec3 local = glm::transpose(taken.rot) * (frame.channelPoint - taken.pos);
    const float     at    = za::clamp(local[k], prop.lo[k] + size[k] * 0.2f, prop.hi[k] - size[k] * 0.2f);
    const glm::vec3 held  = middleAt(prop, k, at);
    const glm::vec3 axis  = middleAt(prop, k, at + size[k] * 0.15f) - middleAt(prop, k, at - size[k] * 0.15f);
    const glm::vec3 a     = glm::normalize(taken.rot * axis);
    const glm::vec3 cd    = glm::normalize(frame.channelDir);
    const glm::mat3 r     = orthonormal(turnBetween(a, glm::dot(a, cd) >= 0.f ? cd : -cd) * taken.rot);
    return {frame.channelPoint - r * held, r};
}

// A piece torn off starts with the hand well in it, and gripfit::seat looks no further than a few cm: moved along the way
// the palm faces until the palm is out of it (as far as the deepest of nine places on it needs; not in it: left there).
void outOfPalm(const Prop& prop, const HandFrame& frame, Place& p)
{
    struct Crossing
    {
        float at;
        int   in; // 1: into it, along the way the palm faces; -1: out of it
    };
    constexpr int   most = 32;
    const float     cm   = 0.01f * units::metresToUnits();
    const glm::mat3 back = glm::transpose(p.rot);
    const glm::vec3 n    = back * glm::normalize(frame.palmNormal);
    const glm::vec3 a    = glm::normalize(
        glm::cross(n, za::fabs(n.x) < 0.7f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f}));
    const glm::vec3 b    = glm::cross(n, a);
    const glm::vec3 palm = back * (frame.palm - p.pos);
    float           deep = 0.f;
    for (int i = 0; i < 9; i++)
    {
        const glm::vec3 from = palm + (a * static_cast<float>(i % 3 - 1) + b * static_cast<float>(i / 3 - 1)) * (2.f * cm);
        za::Array<Crossing, most> behind{};
        int                       count = 0, level = 0; // how many of its closed shells the place is in
        for (za::SizeT t = 0; t + 2 < prop.vertices.size(); t += 3)
        {
            const glm::vec3 v = prop.vertices[t], e = prop.vertices[t + 1] - v, f = prop.vertices[t + 2] - v;
            const glm::vec3 h   = glm::cross(n, f);
            const float     det = glm::dot(e, h);
            if (za::fabs(det) < 1e-9f)
            {
                continue;
            }
            const glm::vec3 s = from - v, q = glm::cross(s, e);
            const float     u = glm::dot(s, h) / det, w = glm::dot(n, q) / det;
            if (u < 0.f || w < 0.f || u + w > 1.f)
            {
                continue;
            }
            const float at = glm::dot(f, q) / det;
            const int   in = det < 0.f ? 1 : -1; // (every model's triangles turn so: gripfit::seat)
            if (at > 0.f)
            {
                level -= in;
            }
            else if (count < most)
            {
                behind[static_cast<za::SizeT>(count++)] = {at, in};
            }
        }
        while (level > 0)
        {
            int next = -1; // the nearest behind it
            for (int k = 0; k < count; k++)
            {
                next = next < 0 || behind[static_cast<za::SizeT>(k)].at > behind[static_cast<za::SizeT>(next)].at ? k : next;
            }
            if (next < 0)
            {
                break;
            }
            const Crossing c = behind[static_cast<za::SizeT>(next)];
            level -= c.in;
            deep                                 = level <= 0 ? za::max(deep, -c.at) : deep;
            behind[static_cast<za::SizeT>(next)] = behind[static_cast<za::SizeT>(--count)];
        }
    }
    p.pos += glm::normalize(frame.palmNormal) * deep;
}

Place place(const Prop& prop, const HandFrame& frame, bool left, const Place& taken, Mode* modeOut, glm::vec3* pivotOut)
{
    const Settings s = settingsOf(prop.slot, left);
    if (modeOut)
    {
        *modeOut = s.mode;
    }
    if (s.mode == Mode::Fixed)
    {
        // Its origin at Grip X/Y/Z, turned by Grip Pitch/Yaw/Roll about it (pitch up, yaw left, roll right, whatever
        // the model: a brush model's pitch was the other way round before vr_props_version 40).
        const float angles[3]{-s.turn.x, s.turn.y, s.turn.z};
        if (pivotOut)
        {
            *pivotOut = s.move;
        }
        return {s.move, held::axesFromAngles(angles, true)};
    }
    const glm::vec3 centre = middleOf(prop) + s.com;
    Place           base   = taken;
    glm::vec3       pivot  = frame.palm;
    if (s.mode == Mode::Palm)
    {
        base  = palmPlace(prop, centre, frame, taken);
        pivot = base.pos + base.rot * centre;
    }
    else if (s.mode == Mode::Handle)
    {
        base  = handlePlace(prop, s, frame, taken);
        pivot = frame.channelPoint;
    }
    if (pivotOut)
    {
        *pivotOut = pivot;
    }
    // The offset: turned about the pivot (pitch up, yaw left, roll right: as view angles, the pitch the other way),
    // then moved.
    const float     angles[3]{-s.turn.x, s.turn.y, s.turn.z};
    const glm::mat3 m = held::axesFromAngles(angles, true);
    return {pivot + m * (base.pos - pivot) + s.move, orthonormal(m * base.rot)};
}

namespace
{

// Server side: what each held prop was placed from (by entity).
struct Held
{
    const qmodel_t* model{nullptr};
    int             hand{0};
    bool            left{false};
    HandFrame       frame;
    Prop            prop;
    Place           taken;
    bool      kept{false}; // taken where it was at a regrip (serverKeep): placed as taken while its mode is still:
    Mode      keptMode{Mode::WhereTaken};
    unsigned  generation{0};
    bool      turnStale{false}; // placed again by the client (serverPlace): its turn to be set at the next frame
    Place     now;
    glm::vec3 lastOffset{0.f}; // .carry_offset as last given to QC (forward, right, up)
    bool      pouch{false}; // a hand grenade taken from the pouch (serverFromPouch): turned by vr_grenade_pouch_hold_*
    bool      frontPouch{false}; // (a launcher's round from the ammo pouch: by vr_reload_front_hold_*)
    glm::vec3 pouchTurn{0.f};    // the turn it was placed with (pitch, yaw, roll; mirrored for the left hand)
    glm::vec3 fit{0.f}; // the grip fit's move at the grab (hand frame; vr_gripfit.hpp), on top of its grip's place
    // Kept by this hand as the other let go of it, off its place on the palm still (slacken):
    float     slack{0.f};    // the share of it left (0: none)
    int       slackOf{0};    // whose hand (his entity)
    Place     rest;          // its place on the palm
    glm::vec3 slackPos{0.f}; // from there to where it was (the hand's frame), as the hand was drawn off its controller
    glm::quat slackTurn{1.f, 0.f, 0.f, 0.f};
    glm::vec3 slackAt{0.f}; // the hand when last seen, from the body
    glm::mat3 slackAxes{1.f};
};

// Whether the grip fit moves a prop held by grip mode `mode`: Where Taken and In the Palm; Fixed and Along the Handle
// are authored places in the hand (a torch's handle through the fist).
[[nodiscard]] bool fitsMode(int mode)
{
    return mode == static_cast<int>(Mode::WhereTaken) || mode == static_cast<int>(Mode::Palm);
}

// seat-shared: the server's held props, by entity
ankerl::unordered_dense::map<int, Held> heldProps;

// The grenade pouch's turn in the hand (vr_grenade_pouch_hold_*: pitch up, yaw left, roll right, degrees), mirrored for
// the left hand as the grip's offsets are; the ammo pouch's for a launcher's round (`front`: vr_reload_front_hold_*).
[[nodiscard]] glm::vec3 pouchTurnNow(bool left, bool front)
{
    glm::vec3 t = front ? glm::vec3{vr_reload_front_hold_pitch.value,
                                    vr_reload_front_hold_yaw.value,
                                    vr_reload_front_hold_roll.value}
                        : glm::vec3{vr_grenade_pouch_hold_pitch.value,
                                    vr_grenade_pouch_hold_yaw.value,
                                    vr_grenade_pouch_hold_roll.value};
    if (left)
    {
        t.y = -t.y;
        t.z = -t.z;
    }
    return t;
}

// Whether `h` is to be placed again: its prop's settings changed, or (from the pouch) the pouch's turn in the hand.
[[nodiscard]] bool stale(const Held& h)
{
    return h.generation != props::settingsGeneration() || (h.pouch && h.pouchTurn != pouchTurnNow(h.left, h.frontPouch));
}

[[nodiscard]] const qmodel_t* modelOf(edict_t* e)
{
    const int index = static_cast<int>(e->v.modelindex);
    return index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
}

[[nodiscard]] glm::vec3 toFRU(const glm::vec3& p)
{
    return {p.x, -p.y, p.z};
}

void placeNow(Held& h)
{
    if (h.model && !ZA_STRCMP(h.model->name, "progs/vr_spillpad.mdl"))
    {
        // The narrow side rail sits in the fist on either a direct pickup or a force catch.
        // Tilt the glass up towards the eyes, leaving the full touch area inside the hand.
        const glm::mat3 axes{{0.f, -1.f, 0.f}, {.8f, 0.f, .6f}, {-.6f, 0.f, .8f}};
        h.now        = {h.frame.channelPoint + axes[0] * (h.left ? 6.8f : -6.8f), axes};
        h.generation = props::settingsGeneration();
        return;
    }
    const int mode = static_cast<int>(za::lround(props::value(h.prop.slot, props::Key::GripMode)));
    if (h.kept && mode == static_cast<int>(h.keptMode) && h.keptMode != Mode::Fixed)
    {
        // Held where a regrip left it: its offset on top of that, about the same pivot.
        Place          pretend = h.taken;
        const Settings s       = settingsOf(h.prop.slot, h.left);
        glm::vec3      pivot   = h.frame.palm;
        if (s.mode == Mode::Palm)
        {
            pivot = h.taken.pos + h.taken.rot * (middleOf(h.prop) + s.com);
        }
        else if (s.mode == Mode::Handle)
        {
            pivot = h.frame.channelPoint;
        }
        const float     angles[3]{-s.turn.x, s.turn.y, s.turn.z};
        const glm::mat3 m = held::axesFromAngles(angles, true);
        h.now             = {pivot + m * (pretend.pos - pivot) + s.move, orthonormal(m * pretend.rot)};
    }
    else if (h.pouch && h.frontPouch)
    {
        // A launcher's round from the ammo pouch: the same in the hand whatever the round and its Held Object Offsets
        // (the author's note vrfiringrange_2026-10-08_22-18-19): its middle in the fist's grip channel, its long axis
        // along the hand's forward (as taken), turned about its middle by vr_reload_front_hold_*.
        h.kept      = false;
        h.pouchTurn = pouchTurnNow(h.left, true);
        const float     angles[3]{-h.pouchTurn.x, h.pouchTurn.y, h.pouchTurn.z};
        const glm::mat3 rot = orthonormal(held::axesFromAngles(angles, true) * h.taken.rot);
        h.now               = {h.frame.channelPoint - rot * middleOf(h.prop), rot};
    }
    else
    {
        h.kept = false;
        h.now  = place(h.prop, h.frame, h.left, h.taken);
        if (h.pouch)
        {
            // From the pouch: turned on top of all that, about its middle (vr_grenade_pouch_hold_*; the ammo pouch's
            // launcher rounds, vr_reload_front_hold_*).
            h.pouchTurn = pouchTurnNow(h.left, h.frontPouch);
            const float     angles[3]{-h.pouchTurn.x, h.pouchTurn.y, h.pouchTurn.z};
            const glm::mat3 m   = held::axesFromAngles(angles, true);
            const glm::vec3 mid = h.now.pos + h.now.rot * (middleOf(h.prop) + settingsOf(h.prop.slot, h.left).com);
            h.now               = {mid + m * (h.now.pos - mid), orthonormal(m * h.now.rot)};
        }
        else if (fitsMode(mode))
        {
            h.now.pos += h.fit; // moved out of the hand at the grab (vr_gripfit.hpp), kept for the hold
        }
    }
    h.generation = props::settingsGeneration();
}

void logPlace(const char* what, int num, const Held& h)
{
    if (!developer.value && !vr_debug_carry.value)
    {
        return;
    }
    const int       mode = static_cast<int>(za::lround(props::value(h.prop.slot, props::Key::GripMode)));
    const glm::vec3 a = h.now.rot[0], u = h.now.rot[2];
    Con_Printf(
        "grip: %s %d %s (mode %d, %s hand%s): taken at %.2f %.2f %.2f, held at %.2f %.2f %.2f, its x %.2f %.2f %.2f, "
        "its z %.2f %.2f %.2f (hand frame: forward, left, up; generation %u, frame %d)\n",
        what,
        num,
        h.model ? h.model->name : "?",
        mode,
        h.left ? "left" : "right",
        h.frame.measured ? ", measured" : "",
        h.taken.pos.x,
        h.taken.pos.y,
        h.taken.pos.z,
        h.now.pos.x,
        h.now.pos.y,
        h.now.pos.z,
        a.x,
        a.y,
        a.z,
        u.x,
        u.y,
        u.z,
        h.generation,
        host_framecount);
}

void fitPlace(int num, edict_t* player, int hand, const Held& h, Place& p)
{
    const glm::mat3 toProp = glm::transpose(p.rot);
    glm::vec3       move{0.f};
    if (gripfit::fit(num,
                     hand,
                     player ? NUM_FOR_EDICT(player) : 0,
                     false,
                     toProp,
                     -(toProp * p.pos),
                     h.prop.lo,
                     h.prop.hi,
                     &h.prop.vertices,
                     move))
    {
        // A broad collision hull can enclose empty space (e.g. behind a
        // shoulder). Keep the wrist close enough to wrap the drawn surface.
        if (freeGrip(h.prop))
            move *= za::min(1.f, 0.025f * units::metresToUnits() / za::max(1e-5f, glm::length(move)));
        p.pos -= p.rot * move;
    }
}

// freeGrip, and a cut-off limb however wide the part held is (an enforcer's upper arm in its shoulder's plate, 41 cm
// each way, was taken for a load like a crate: torn off, it stayed as it hung, the fingers in it).
[[nodiscard]] bool laidFreely(const Prop& prop)
{
    return freeGrip(prop) || (prop.own > 0 && settingsOf(prop.slot, false).mode != Mode::Fixed);
}

// How a flat-screen player holds a gib, a head or a limb too big to lie in the palm: one way for its shape, however it
// lay (flatgrab): its long axis along the grip channel, the most of it on the thumb's side, its thin side to the palm;
// the fist at the part held, of a single piece at the thinner end (a round one: at its middle).
Place shapedPlace(const Prop& prop, const HandFrame& frame)
{
    const auto shapeOf = [](za::Span<const glm::vec3> of, glm::vec3& mean) // the way it is longest (its variance's)
    {
        mean = glm::vec3{0.f};
        for (const glm::vec3& v : of)
        {
            mean += v / static_cast<float>(of.size());
        }
        glm::mat3 m{0.f};
        for (const glm::vec3& v : of)
        {
            m += glm::outerProduct(v - mean, v - mean);
        }
        return m;
    };
    const auto longest = [](const glm::mat3& m)
    {
        const int k = m[0][0] >= m[1][1] && m[0][0] >= m[2][2] ? 0 : m[1][1] >= m[2][2] ? 1 : 2;
        glm::vec3 a = m[k];
        for (int i = 0; i < 64; i++)
        {
            const glm::vec3 next = m * a;
            const float     size = glm::length(next);
            if (size < 1e-9f)
            {
                break;
            }
            a = next / size;
        }
        return glm::normalize(a);
    };
    const za::Span<const glm::vec3> all{prop.vertices.data(), prop.vertices.size()};
    glm::vec3                       mean;
    const glm::mat3                 m    = shapeOf(all, mean);
    glm::vec3                       a    = longest(m);
    const glm::mat3                 rest = m - glm::outerProduct(a, a) * glm::dot(a, m * a);
    const glm::vec3                 seed = longest(rest);
    const glm::vec3                 b    = glm::normalize(seed - a * glm::dot(seed, a));
    float                           lo = 1e9f, hi = -1e9f, wideLo = 1e9f, wideHi = -1e9f;
    for (const glm::vec3& v : all)
    {
        lo     = za::min(lo, glm::dot(v - mean, a));
        hi     = za::max(hi, glm::dot(v - mean, a));
        wideLo = za::min(wideLo, glm::dot(v - mean, b));
        wideHi = za::max(wideHi, glm::dot(v - mean, b));
    }
    const float len = hi - lo;
    float       at  = (lo + hi) * 0.5f;
    if (prop.own > 0)
    {
        glm::vec3 own;
        (void)shapeOf(heldVertices(prop), own);
        at = za::clamp(glm::dot(own - mean, a), lo + 0.15f * len, hi - 0.15f * len);
    }
    else if (len > 1.5f * (wideHi - wideLo))
    {
        float across[2]{0.f, 0.f};
        for (const glm::vec3& v : all)
        {
            const float     t   = glm::dot(v - mean, a);
            const glm::vec3 off = v - mean - a * t;
            if (t < lo + 0.35f * len || t > hi - 0.35f * len)
            {
                float& most = across[t > hi - 0.35f * len ? 1 : 0];
                most        = za::max(most, glm::length(off));
            }
        }
        at = across[0] <= across[1] ? lo + 0.25f * len : hi - 0.25f * len;
    }
    // The middle of what is drawn there.
    glm::vec3 sideLo{1e9f}, sideHi{-1e9f};
    for (const glm::vec3& v : heldVertices(prop))
    {
        if (za::fabs(glm::dot(v - mean, a) - at) < 0.2f * len)
        {
            sideLo = glm::min(sideLo, v);
            sideHi = glm::max(sideHi, v);
        }
    }
    const glm::vec3 centre = sideLo.x <= sideHi.x ? (sideLo + sideHi) * 0.5f : mean;
    const glm::vec3 held   = centre + a * (at - glm::dot(centre - mean, a));
    if (at > (lo + hi) * 0.5f)
    {
        a = -a;
    }
    const glm::vec3 cd   = glm::normalize(frame.channelDir);
    const glm::vec3 n    = glm::normalize(frame.palmNormal - cd * glm::dot(frame.palmNormal, cd));
    const glm::vec3 thin = glm::cross(a, b);
    const glm::mat3 r = glm::mat3{cd, n, glm::cross(cd, n)} * glm::transpose(glm::mat3{a, thin, glm::cross(a, thin)});
    return {frame.channelPoint - r * held, orthonormal(r)};
}

// Laid in the hand by what is drawn of it (gripfit::seat); what that can't place, moved out of the hand (fitPlace).
// `how`: how well it lies (gripfit::seat's).
void settle(int num, edict_t* player, int hand, const Held& h, float turnMost, bool torn, Place& p, float* how = nullptr, bool ownOnly = false)
{
    // (by its handle: it stays in the fist's channel, and its hull, wide round its head, says nothing of the handle)
    const bool  handle = settingsOf(h.prop.slot, h.left).mode == Mode::Handle;
    const float across = handle ? 3.f : 4.5f; // cm
    if (gripfit::seat(hand,
                      player ? NUM_FOR_EDICT(player) : 0,
                      h.frame.palmNormal,
                      h.prop.vertices,
                      h.prop.own,
                      across,
                      turnMost,
                      p.rot,
                      p.pos,
                      how,
                      ownOnly))
    {
        return;
    }
    if (!handle && !torn) // (torn off: in the hand that was closed on it already)
    {
        fitPlace(num, player, hand, h, p);
    }
}

// What is drawn of `e` into `prop` (of a jointed cut-off limb its part `part`: box3d::limbGrip), and its box.
void surfaceOf(edict_t* e, int part, Prop& prop)
{
    prop.own = 0;
    if (!held::drawnVertices(e, prop.vertices, part, &prop.own) || prop.vertices.empty())
    {
        prop.vertices.clear();
        prop.lo = geom::vec(e->v.mins);
        prop.hi = geom::vec(e->v.maxs);
        return;
    }
    if (const qmodel_t* model = modelOf(e); !prop.own && model && ZA_STRSTR(model->name, limbmodel::suffix))
    {
        // (a cut-off limb of one part, a head: all of it is held; a death knight's, wide with its helm, was a load like
        // a crate, and its neck's edge was all the hand had)
        prop.own = static_cast<int>(prop.vertices.size());
    }
    prop.lo = glm::vec3{1e9f};
    prop.hi = glm::vec3{-1e9f};
    for (const glm::vec3& v : heldVertices(prop))
    {
        prop.lo = glm::min(prop.lo, v);
        prop.hi = glm::max(prop.hi, v);
    }
}

} // namespace

glm::vec3 serverTake(edict_t*         e,
                     edict_t*         player,
                     int              hand,
                     bool             left,
                     const float*     handAngles,
                     const glm::vec3& offset,
                     bool             fit,
                     bool             caught,
                     bool             torn)
{
    const qmodel_t* model = modelOf(e);
    const int       num   = NUM_FOR_EDICT(e);
    Held            h;
    h.model      = model;
    h.hand       = hand;
    h.left       = left;
    h.frame      = handFrameOf(player, hand, left); // (each player's own: B3d)
    h.prop.brush = model && model->type == mod_brush;
    h.prop.slot  = model ? props::slotForModel(model) : -1;
    surfaceOf(e, static_cast<int>(e->v.frame), h.prop); // (a jointed limb: the part it holds)
    const glm::mat3 handAxes = held::axesFromAngles(handAngles, true);
    h.taken.pos              = {offset.x, -offset.y, offset.z};
    h.taken.rot              = glm::transpose(handAxes) * held::axesFromAngles(e->v.angles, h.prop.brush);
    bool byHandle            = false;
    // (bayonet5, his flat note vrtesthall_2026-12-03_23-40-45: a loose bayonet held "floating", handle up beside the
    // fist. A flat-screen player's hand never closes where it chose to: H's take, a stuck blade pulled out back into
    // the hand, a pickup's take all kept the prop's turn as it lay, the handle 9.5 cm off the fist. His every take of a
    // thing with a handle is by its handle, as a force grab's catch; not an as-held one, `fit` false: the skewer's.)
    const bool flat = player && !player->free && fit &&
                      progs::fieldFloatOr(player, progs::fields().vr_flatscreen, 0.f) != 0.f;
    if ((caught || flat) && h.prop.slot >= 0)
    {
        const Settings s = settingsOf(h.prop.slot, left);
        if (s.handleFrom != s.handleTo)
        {
            h.taken  = caughtPlace(h.prop, s, h.frame, h.taken); // (a force grab's catch: by its handle)
            byHandle = true;
        }
    }
    if (torn)
    {
        h.taken = tornPlace(h.prop, h.frame, h.taken);
        if (vr_grip_seat_reach.value > 0.f)
        {
            outOfPalm(h.prop, h.frame, h.taken);
        }
    }
    // (flatgrab: flat play's hand never chose how it has it)
    const float shapedLeast = 0.01f * za::max(0.f, vr_flat_bulk_least.value) * units::metresToUnits();
    const bool  shaped = flat && !torn && !byHandle && !h.prop.vertices.empty() &&
                         progs::fieldFloatOr(e, progs::fields().vr_gib, 0.f) != 0.f &&
                         settingsOf(h.prop.slot, left).mode == Mode::WhereTaken && vr_grip_seat_reach.value > 0.f &&
                         (h.prop.own > 0 || glm::distance(h.prop.lo, h.prop.hi) > shapedLeast);
    if (shaped)
    {
        h.taken = shapedPlace(h.prop, h.frame);
        outOfPalm(h.prop, h.frame, h.taken);
        h.kept     = true;
        h.keptMode = Mode::WhereTaken;
    }
    // (a big thing too: held by the part the hand is at, not by where its box lets the fist)
    const bool big = vr_grip_seat_reach.value > 0.f && settingsOf(h.prop.slot, left).mode == Mode::WhereTaken &&
                     !torn && props::value(h.prop.slot, props::Key::FingerManual) < 0.5f;
    if (torn && vr_grip_seat_reach.value > 0.f && fit && laidFreely(h.prop))
    {
        h.kept     = true;
        h.keptMode = settingsOf(h.prop.slot, left).mode;
    }
    else if (fit && !caught && !flat && (big || freeGrip(h.prop)))
    {
        const int pos = progs::handFields(hand).pos;
        if (player && pos >= 0 && !torn)
            h.taken.pos = glm::transpose(handAxes) * (geom::vec(e->v.origin) - progs::fieldVec(player, pos));
        h.taken.pos = surfacePlace(h.prop, h.frame, h.taken);
        h.kept      = true;
        h.keptMode  = settingsOf(h.prop.slot, left).mode;
    }
    placeNow(h);
    const bool fits = fitsMode(static_cast<int>(za::lround(props::value(h.prop.slot, props::Key::GripMode))));
    if (byHandle && fits)
    {
        // Caught by its handle and placed by its grip (In the Palm: its middle on the palm's skin, its offsets; its
        // turn kept): moved so that its handle's middle is in the fist's grip channel, as a hand closed on it holds it,
        // and kept so (with the grip fit's move, if the fingers still sink in too deep: placeNow adds it again).
        const Settings s    = settingsOf(h.prop.slot, left);
        const Handle   hd   = handleOf(h.prop, s);
        glm::vec3      grip = middleOf(h.prop);
        grip[hd.k]          = (hd.from + hd.to) * 0.5f;
        h.fit               = h.frame.channelPoint - (h.now.pos + h.now.rot * grip);
        h.now.pos += h.fit;
    }
    // The grip fit (vr_gripfit.hpp): the hand's spheres into the prop's frame where it is now placed in the hand; moved
    // out of the hand if they sink in too deep, and kept so (placeNow adds it again when its settings change).
    if (fit && !(model && !ZA_STRCMP(model->name, "progs/vr_spillpad.mdl")) && (fits || (h.kept && !byHandle)) &&
        (!torn || (h.kept && vr_grip_seat_reach.value > 0.f)))
    {
        const auto initial = h.now.pos;
        if (byHandle)
            fitPlace(num, player, hand, h, h.now);
        else
        {
            // (turned to lie flat; a place of its settings, not at all)
            const glm::mat3 turned = h.now.rot;
            const float     most   = h.kept ? za::max(vr_grip_seat_turn.value, 0.f) : 0.f;
            const Place     from   = h.now;
            float           best   = -1e9f;
            const bool loosed = caught && !flat && !torn &&
                                settingsOf(h.prop.slot, left).mode == Mode::WhereTaken; // (as it flew in, any way round)
            settle(num, player, hand, h, most, torn || shaped, h.now, &best, loosed);
            // (flatgrab: caught, a thing's origin is at the hand's, further off the palm than a small thing reaches: a
            // chunk of brain, a tooth, a scrap of meat was laid nowhere and floated by the fist, a grunt's arm hung
            // from two fingertips. Its surface is brought to the palm. A big thing that lies on it somewhere stays
            // there) (gripgap: a headset's stays only if it lies well: an ogre's head had the fingers 5 cm in it)
            constexpr float poor  = 1.f; // (seat's value: hardly on the hand)
            const bool      bring = (h.prop.own > 0 && !shaped) || (caught && !flat) ||
                                    glm::distance(h.prop.lo, h.prop.hi) < 0.15f * units::metresToUnits();
            // (a flat player sees nothing of what is that small in the fist: held up at its thumb's side, by finger and thumb)
            const bool pinched = flat && !torn && !shaped && progs::fieldFloatOr(e, progs::fields().vr_gib, 0.f) != 0.f &&
                                 glm::distance(h.prop.lo, h.prop.hi) < 0.10f * units::metresToUnits() &&
                                 settingsOf(h.prop.slot, left).mode == Mode::WhereTaken;
            if (pinched || ((caught || flat) && !torn && best < (bring ? poor : -1e8f) &&
                            settingsOf(h.prop.slot, left).mode == Mode::WhereTaken))
            {
                Place p{surfacePlace(h.prop, h.frame, from), from.rot};
                float how = -1e9f;
                settle(num, player, hand, h, za::max(vr_grip_seat_turn.value, 0.f), true, p, &how, loosed);
                if (pinched)
                {
                    const glm::vec3 cd = glm::normalize(h.frame.channelDir);
                    const glm::vec3 at = p.pos + p.rot * middleOf(h.prop) - h.frame.channelPoint;
                    p.pos += cd * (0.01f * vr_flat_pinch_up.value * units::metresToUnits() - glm::dot(at, cd));
                }
                if (pinched || how > best)
                {
                    best  = how;
                    h.now = p;
                }
            }
            constexpr float fair = 4.5f; // (of the 7 there is at most)
            if (((torn || shaped || h.prop.own > 0) && best < fair) || (loosed && best < poor))
            {
                // A limb, it lies ill in the hand that way round (an enforcer's arm: the fingers in its shoulder's
                // plate): rolled in the fist, the least that is better.
                const float     rollCost = loosed ? 0.005f : 0.015f; // a degree
                const glm::vec3 cp       = h.frame.channelPoint;
                Place           rolled   = from; // (the best roll, before it was settled)
                float           cost     = 0.f;  // (and what is taken off it for the roll)
                const auto      consider = [&](const Place& at, float roll, float turnMost)
                {
                    Place p   = at;
                    float how = -1e9f;
                    settle(num, player, hand, h, turnMost, torn || shaped, p, &how, loosed);
                    if (how - roll > best)
                    {
                        best   = how - roll;
                        h.now  = p;
                        rolled = at;
                        cost   = roll;
                    }
                    return how;
                };
                for (const float roll : {45.f, -45.f, 90.f, -90.f, 135.f, -135.f, 180.f})
                {
                    const glm::mat3 by = glm::mat3_cast(
                        glm::angleAxis(glm::radians(roll), glm::normalize(h.frame.channelDir)));
                    Place p{cp + by * (from.pos - cp), by * from.rot};
                    outOfPalm(h.prop, h.frame, p);
                    if (consider(p, rollCost * za::fabs(roll), most) < poor && loosed)
                    {
                        // (its origin is at the hand's, its surface out of the seat's reach)
                        p.pos = surfacePlace(h.prop, h.frame, p);
                        (void)consider(p, rollCost * za::fabs(roll), most);
                    }
                    if (best >= fair)
                    {
                        break;
                    }
                }
                if (loosed && best < fair)
                {
                    (void)consider(rolled, cost, za::max(vr_grip_seat_turn.value, 0.f)); // (the turns cost the most: one)
                }
            }
            h.taken.rot = h.now.rot * glm::transpose(turned) * h.taken.rot;
        }
        if (h.kept)
            h.taken.pos += h.now.pos - initial;
        else
            h.fit += h.now.pos - initial;
    }
    physics::setCarryTurn(e, handAngles, h.now.rot);
    h.lastOffset = toFRU(h.now.pos);
    logPlace("taken", num, h);
    if ((developer.value || vr_debug_carry.value) && h.prop.slot >= 0)
    {
        // A thing with a handle: how far its handle is from the fist's grip channel (bayograb's measure: ~0 in the hand).
        const Settings s = settingsOf(h.prop.slot, left);
        if (s.handleFrom != s.handleTo)
        {
            const Handle hd = handleOf(h.prop, s);
            glm::vec3    a = middleOf(h.prop), b = a;
            a[hd.k]            = hd.from;
            b[hd.k]            = hd.to;
            const glm::vec3 p0 = h.now.pos + h.now.rot * a;
            const glm::vec3 p1 = h.now.pos + h.now.rot * b;
            const glm::vec3 cp = h.frame.channelPoint;
            const float t = za::clamp(glm::dot(cp - p0, p1 - p0) / za::max(glm::dot(p1 - p0, p1 - p0), 1e-6f), 0.f, 1.f);
            const float across = glm::dot(glm::normalize(p1 - p0), glm::normalize(h.frame.channelDir));
            Con_Printf("grip: %s %d's handle %.2f cm from the grip channel's point, along it %.2f\n",
                       caught     ? "caught"
                       : byHandle ? "taken by its handle"
                                  : "taken",
                       num,
                       glm::distance(cp, p0 + (p1 - p0) * t) / units::metresToUnits() * 100.f,
                       across);
        }
    }
    const glm::vec3 out = h.lastOffset;
    heldProps[num]      = ZA_MOVE(h);
    return out;
}

namespace
{
// Held from `current` in the hand: what it was taken at is there, its offset taken off (placeNow puts it back on).
void keepAt(Held& h, const Place& current)
{
    const Settings s     = settingsOf(h.prop.slot, h.left);
    glm::vec3      pivot = h.frame.palm;
    if (s.mode == Mode::Palm)
    {
        pivot = current.pos + current.rot * (middleOf(h.prop) + s.com) - s.move;
    }
    else if (s.mode == Mode::Handle)
    {
        pivot = h.frame.channelPoint;
    }
    const float     angles[3]{-s.turn.x, s.turn.y, s.turn.z};
    const glm::mat3 mt = glm::transpose(held::axesFromAngles(angles, true));
    h.taken            = {pivot + mt * (current.pos - s.move - pivot), orthonormal(mt * current.rot)};
    h.kept             = true;
    h.keptMode         = s.mode;
    if (s.mode == Mode::Fixed)
    {
        h.now        = current; // until a setting changes
        h.generation = props::settingsGeneration();
    }
    else
    {
        placeNow(h);
    }
}

// The hand from the body it is on, and its axes.
void slackHand(const Held& h, const float* handAngles, glm::vec3& at, glm::mat3& axes)
{
    edict_t* player = EDICT_NUM(h.slackOf);
    at              = progs::fieldVec(player, progs::handFields(h.hand).pos) - geom::vec(player->v.origin);
    axes            = held::axesFromAngles(handAngles, true);
}

// The slack goes as the hand moves: all of it over slackTravel times its length, at least slackLeast.
void slackFrame(Held& h, const float* handAngles)
{
    constexpr float slackTravel = 2.f;
    constexpr float slackLeast  = 0.1f;  // m
    constexpr float arm         = 0.15f; // m: a turn of the hand counts as a move at this distance
    glm::vec3       at;
    glm::mat3       axes;
    slackHand(h, handAngles, at, axes);
    const float m2u    = units::metresToUnits();
    const auto  turned = [&](const glm::quat& q) { return 2.f * za::acos(za::min(za::fabs(q.w), 1.f)) * arm * m2u; };
    const float went   = glm::distance(at, h.slackAt) + turned(glm::quat_cast(glm::transpose(h.slackAxes) * axes));
    h.slackAt          = at;
    h.slackAxes        = axes;
    if (went < 0.001f * m2u) // (held still: nothing at all moves)
    {
        return;
    }
    const float length   = glm::length(h.slackPos) + turned(h.slackTurn);
    h.slack              = za::max(0.f, h.slack - went / za::max(length * slackTravel, slackLeast * m2u));
    const glm::mat3 turn = glm::mat3_cast(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, h.slackTurn, h.slack));
    keepAt(h, {turn * h.rest.pos + h.slackPos * h.slack, orthonormal(turn * h.rest.rot)});
    h.turnStale = true;
}
} // namespace

glm::vec3 serverFrame(edict_t* e, const float* handAngles, const glm::vec3& offset)
{
    const int  num = NUM_FOR_EDICT(e);
    const auto it  = heldProps.find(num);
    // None, another model, or its place in the hand set by something else since (QC): as QC has it.
    if (it == heldProps.end() || it->second.model != modelOf(e) ||
        glm::any(glm::greaterThan(glm::abs(offset - it->second.lastOffset), glm::vec3{1e-3f})))
    {
        if (it != heldProps.end())
        {
            heldProps.erase(it);
        }
        physics::carryAngles(e, handAngles, false, e->v.angles);
        return offset;
    }
    Held& h = it->second;
    if (h.slack > 0.f)
    {
        slackFrame(h, handAngles);
    }
    if (stale(h))
    {
        placeNow(h);
        h.turnStale = true;
        logPlace("placed again", num, h);
    }
    if (h.turnStale)
    {
        physics::setCarryTurn(e, handAngles, h.now.rot);
        h.turnStale = false;
    }
    else
    {
        physics::carryAngles(e, handAngles, false, e->v.angles);
    }
    h.lastOffset = toFRU(h.now.pos);
    return h.lastOffset;
}

void serverKeep(edict_t* e, const float* handAngles, const glm::vec3& offset)
{
    const int  num = NUM_FOR_EDICT(e);
    const auto it  = heldProps.find(num);
    if (it == heldProps.end() || it->second.model != modelOf(e))
    {
        return;
    }
    Held& h = it->second;
    h.pouch = false;          // (regripped: held where it is, the pouch's turn in it)
    h.fit   = glm::vec3{0.f}; // (where it is has it)
    keepAt(h,
           {{offset.x, -offset.y, offset.z},
            glm::transpose(held::axesFromAngles(handAngles, true)) * held::axesFromAngles(e->v.angles, h.prop.brush)});
    if (h.slack > 0.f)
    {
        slackHand(h, handAngles, h.slackAt, h.slackAxes);
    }
    h.turnStale  = false;
    h.lastOffset = offset;
    logPlace("kept", num, h);
}

glm::vec3 serverFromPouch(edict_t* e, const float* handAngles, const glm::vec3& offset, bool front)
{
    const int  num = NUM_FOR_EDICT(e);
    const auto it  = heldProps.find(num);
    if (it == heldProps.end() || it->second.model != modelOf(e))
    {
        return offset;
    }
    Held& h      = it->second;
    h.pouch      = true;
    h.frontPouch = front;
    // Taken at the same place in the hand every time (NOTES.md vrfiringrange_2026-09-30_00-09-12): its origin at the
    // hand's, its axes the hand's (forward, left, up), whatever the hand's turn as it reached in. It was taken as it
    // spawned, at the hand's angles, which a model turns with the pitch the other way (held::axesFromAngles): the hand's
    // pitch and roll tipped it in the hand, so that it came out much the same way in the world, however the hand was.
    // Now the grip (In the Palm) and vr_grenade_pouch_hold_* alone place it in the hand.
    // Its long axis along the hand's forward, as progs/grenade.mdl's (x) is: the mission pack's multi-grenade
    // (progs/mervup.mdl) stands along its z, its top then forward, and comes out held as the grenade does.
    const glm::vec3 size = h.prop.hi - h.prop.lo;
    glm::mat3       turn{1.f};
    if (size.z > size.x && size.z >= size.y)
    {
        turn = glm::mat3{glm::vec3{0.f, 0.f, -1.f}, glm::vec3{0.f, 1.f, 0.f}, glm::vec3{1.f, 0.f, 0.f}};
    }
    else if (size.y > size.x)
    {
        turn = glm::mat3{glm::vec3{0.f, -1.f, 0.f}, glm::vec3{1.f, 0.f, 0.f}, glm::vec3{0.f, 0.f, 1.f}};
    }
    h.taken = {glm::vec3{0.f}, turn};
    h.kept  = false;
    h.fit   = glm::vec3{0.f}; // (a pouch's place is its own)
    placeNow(h);
    physics::setCarryTurn(e, handAngles, h.now.rot);
    h.turnStale  = false;
    h.lastOffset = toFRU(h.now.pos);
    logPlace(front ? "from the ammo pouch" : "from the pouch", num, h);
    return h.lastOffset;
}

int serverHand(int num)
{
    const auto it = heldProps.find(num);
    return it == heldProps.end() ? -1 : it->second.hand;
}

glm::vec3 fistPoint(edict_t* player, int hand)
{
    const progs::HandFields& f    = progs::handFields(hand);
    const auto               turn = progs::fieldVec(player, f.rot);
    const HandFrame          at   = handFrameOf(player, hand, hand == 0);
    return progs::fieldVec(player, f.pos) + held::axesFromAngles(&turn[0], true) * at.channelPoint;
}


bool palmShift(edict_t* ent, edict_t* player, int hand, const Place& current, glm::vec3& shift, float* fitLimit, glm::mat3* turn)
{
    const auto it = heldProps.find(NUM_FOR_EDICT(ent));
    if (it == heldProps.end() || it->second.model != modelOf(ent))
    {
        return false;
    }
    const Held& h = it->second;
    if (h.pouch || !laidFreely(h.prop))
        return false;
    const bool left   = hand == h.hand ? h.left : !h.left;
    const auto frame  = handFrameOf(player, hand, left);
    const bool handle = settingsOf(h.prop.slot, left).mode == Mode::Handle;
    Prop       limb; // (a jointed cut-off limb: the part under this hand, as it hangs now)
    if (box3d::limbSerial(NUM_FOR_EDICT(ent)))
    {
        limb.slot  = h.prop.slot;
        limb.brush = h.prop.brush;
        surfaceOf(ent, box3d::limbPartAt(ent, fistPoint(player, hand)), limb);
    }
    const Prop& prop = limb.slot >= 0 ? limb : h.prop;
    Place       p{surfacePlace(prop, frame, current), current.rot};
    bool        laid = false;
    if (turn)
    {
        // Laid on it as it takes it, as the first hand's thing is on its palm: the hand goes to the thing here.
        laid  = gripfit::seat(hand,
                              NUM_FOR_EDICT(player),
                              frame.palmNormal,
                              prop.vertices,
                              prop.own,
                              handle ? 3.f : 4.5f,
                              za::max(vr_grip_seat_turn.value, 0.f),
                              p.rot,
                              p.pos);
        *turn = current.rot * glm::transpose(p.rot);
    }
    if (fitLimit)
        *fitLimit = laid || handle ? 0.f : 0.01f * units::metresToUnits();
    shift = current.pos - (turn ? *turn * p.pos : p.pos);
    return true;
}

bool handOff(int num, edict_t* player, int hand, Place& current, const glm::mat3& recorded)
{
    const auto it = heldProps.find(num);
    if (it == heldProps.end())
        return false;
    Held&      h       = it->second;
    const bool changed = h.hand != hand;
    if (changed)
    {
        h.hand  = hand;
        h.left  = !h.left;
        h.frame = handFrameOf(player, hand, h.left);
    }
    if (box3d::limbSerial(num))
    {
        edict_t* const ent = EDICT_NUM(num);
        surfaceOf(ent, static_cast<int>(ent->v.frame), h.prop); // (the part this hand holds, not the other's)
    }
    if (h.pouch || !laidFreely(h.prop))
        return false;
    // Keep the relative pose recorded at pickup. Only refit after twisting the
    // controller away from that grip, and keep the new orientation in that case.
    if (glm::abs(glm::dot(glm::quat_cast(current.rot), glm::quat_cast(recorded))) > glm::cos(glm::radians(8.f) * 0.5f))
        return false;
    current.pos = surfacePlace(h.prop, h.frame, current);
    if (settingsOf(h.prop.slot, h.left).mode != Mode::Handle)
        fitPlace(num, player, hand, h, current);
    return true;
}

void slacken(int num, edict_t* player, const Place& at, const Place& rest)
{
    const auto it = heldProps.find(num);
    if (it == heldProps.end())
    {
        return;
    }
    Held&           h    = it->second;
    const glm::mat3 turn = orthonormal(at.rot * glm::transpose(rest.rot));
    h.slack              = 1.f;
    h.slackOf            = NUM_FOR_EDICT(player);
    h.rest               = rest;
    h.slackPos           = at.pos - turn * rest.pos;
    h.slackTurn          = glm::quat_cast(turn);
    if (h.slackTurn.w < 0.f)
    {
        h.slackTurn = -h.slackTurn; // (the short way round)
    }
}

bool handSlack(int num, glm::vec3& pos, glm::quat& turn)
{
    const auto it = heldProps.find(num);
    if (it == heldProps.end() || it->second.slack <= 0.f)
    {
        return false;
    }
    const Held& h = it->second;
    pos           = h.slackPos * h.slack;
    turn          = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, h.slackTurn, h.slack);
    return true;
}

void forget(int num)
{
    heldProps.erase(num);
}

void resetServer()
{
    heldProps.clear();
}

bool serverPlace(int num, Place& out)
{
    if (!sv.active)
    {
        return false;
    }
    const auto it = heldProps.find(num);
    if (it == heldProps.end())
    {
        return false;
    }
    Held& h = it->second;
    if (stale(h))
    {
        placeNow(h);
        h.turnStale = true;
        logPlace("placed again (client)", num, h);
    }
    out = h.now;
    return true;
}

bool handleEnds(edict_t* e, glm::vec3& from, glm::vec3& to)
{
    const qmodel_t* model = e ? modelOf(e) : nullptr;
    const int       slot  = model ? props::slotForModel(model) : -1;
    if (slot < 0)
    {
        return false;
    }
    const Settings s = settingsOf(slot, false);
    if (s.handleFrom == s.handleTo)
    {
        return false;
    }
    Prop prop;
    prop.slot = slot;
    if (held::drawnVertices(e, prop.vertices) && !prop.vertices.empty())
    {
        prop.lo = glm::vec3{1e9f};
        prop.hi = glm::vec3{-1e9f};
        for (const glm::vec3& v : prop.vertices)
        {
            prop.lo = glm::min(prop.lo, v);
            prop.hi = glm::max(prop.hi, v);
        }
    }
    else
    {
        prop.lo = geom::vec(e->v.mins);
        prop.hi = geom::vec(e->v.maxs);
    }
    const Handle hd = handleOf(prop, s);
    from            = middleOf(prop);
    to              = from;
    from[hd.k]      = hd.from;
    to[hd.k]        = hd.to;
    return true;
}

bool serverTakeFrame(int num, HandFrame& out)
{
    const auto it = heldProps.find(num);
    if (it == heldProps.end())
    {
        return false;
    }
    out = it->second.frame;
    return true;
}

} // namespace qvr::grip

namespace qvr::gripfit
{
void setPlayerRig(int slot, int hand, const PlayerRig& rig)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD && (hand == 0 || hand == 1))
    {
        if (rig.valid)
            (void)rigPointCount(); // Warm the server's sampled mesh before the first grab for either transport.
        grip::playerHands.get(slot).rigs[hand] = rig;
    }
}

PlayerRig playerRig(int slot, int hand)
{
    return slot >= 0 && slot < MAX_SCOREBOARD && (hand == 0 || hand == 1)
               ? grip::playerHands.get(slot).rigs[hand]
               : PlayerRig{};
}

} // namespace qvr::gripfit

namespace qvr::held
{
const za::Vector<glm::vec4>  empty;
const za::Vector<glm::vec4>& fistOf(const edict_t* player, int hand)
{
    const int slot = progs::clientSlot(player);
    return slot >= 0 && (hand == 0 || hand == 1) ? grip::playerHands.get(slot).fists[hand] : empty;
}
void setPlayerFist(int slot, int hand, const za::Vector<glm::vec4>& spheres)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD && (hand == 0 || hand == 1))
        grip::playerHands.get(slot).fists[hand] = spheres;
}
int playerFistGrabs(int slot)
{
    return slot >= 0 && slot < MAX_SCOREBOARD ? grip::playerHands.get(slot).grabs : 0;
}
void countFistGrab(int slot)
{
    ++grip::playerHands.get(slot).grabs;
}
} // namespace qvr::held
