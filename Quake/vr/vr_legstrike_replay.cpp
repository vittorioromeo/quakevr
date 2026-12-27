// vr_legstrike_replay.cpp -- vr_slime_replay <file>: recorded leg takes (Misc/quakevr/slimelegs/takes.txt) through the
// strike detector the game uses (vr_legstrike.cpp), without a headset or a map: what each take should give against what
// it gives, then how many still come out right mirrored, slower, faster, at other rates, with noise, one after another,
// and with the calves only. Misc/quakevr/slimelegs_replay.py runs it.

#include "vr_legstrike_replay.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>

#include <cstdio>
#include <cstdlib>

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "common.h"
#include "sys.h"
#include "vr_geom.hpp"
#include "vr_testkit.hpp"

namespace qvr::legstrike
{
namespace
{

using V = glm::vec3;

struct Row
{
    double sent{}, arrived{}; // seconds
    float  drop{}, yaw{};
    V      thigh[2]{}, shin[2]{}, toes[2]{}; // the headset's frame
};

struct Take
{
    char            name[64]{};
    int             wanted[4]{};
    int             wants{};
    za::Vector<Row> rows;
};

// A way to play a take that has to give the same strikes.
struct Variant
{
    const char* name;
    float       pace{1.f};
    float       hz{};
    float       jitter{};   // s of the updates' times, and that share of a radian of each direction
    float       clock{1.f}; // the game's time scale
    bool        mirror{};
    bool        calves{};
};

constexpr Variant variants[] = {
    {"as recorded"},
    {.name = "mirrored", .mirror = true},
    {.name = "0.75x speed", .pace = 0.75f},
    {.name = "1.3x speed", .pace = 1.3f},
    {.name = "45 Hz", .hz = 45.f},
    {.name = "120 Hz", .hz = 120.f},
    {.name = "noise", .jitter = 0.004f},
    {.name = "45 Hz, 1.3x, noise, mirrored", .pace = 1.3f, .hz = 45.f, .jitter = 0.004f, .mirror = true},
    {.name = "120 Hz, 0.75x, noise", .pace = 0.75f, .hz = 120.f, .jitter = 0.004f},
    {.name = "slow motion", .clock = 0.25f},
    {.name = "slow motion, 0.5x speed", .pace = 0.5f, .clock = 0.25f},
    {.name = "calves only", .calves = true},
};

struct Hit
{
    double time{};
    Strike strike;
    int    side{};
    float  afterPeak{}; // s from the foot's fastest moment to the strike
};

const char* kindName(int impulse)
{
    switch (static_cast<StrikeImpulse>(impulse))
    {
        case StrikeImpulse::kick:
            return "kick";
        case StrikeImpulse::sweep:
            return "sweep";
        case StrikeImpulse::stomp:
            return "stomp";
    }
    return "?";
}

bool readTakes(const char* path, za::Vector<Take>& out)
{
    FILE* f = Sys_fopen(path, "r");
    if (!f)
        return false;
    char line[512];
    while (fgets(line, sizeof(line), f))
    {
        if (!ZA_STRNCMP(line, "take ", 5))
        {
            Take& t = out.emplaceBack();
            sscanf(line, "take %63s %d %d %d %d", t.name, &t.wanted[0], &t.wanted[1], &t.wanted[2], &t.wanted[3]);
            while (t.wants < 4 && t.wanted[t.wants])
                t.wants++;
            continue;
        }
        if (line[0] == '#' || out.empty())
            continue;
        float v[20]{};
        char* p = line;
        for (float& x : v)
            x = static_cast<float>(strtol(p, &p, 10)) * 0.001f;
        Row& r    = out.back().rows.emplaceBack();
        r.sent    = v[0];
        r.arrived = v[1];
        r.drop    = v[2];
        r.yaw     = v[3] * 10.f;
        for (int i = 0; i < 2; i++)
        {
            const float* leg = v + 4 + 8 * i;
            r.thigh[i]       = {leg[0], leg[1], leg[2]};
            r.shin[i]        = {leg[3], leg[4], leg[5]};
            r.toes[i]        = {leg[6], leg[7], 0.f};
        }
    }
    fclose(f);
    return !out.empty();
}

Row between(const Row& a, const Row& b, float t)
{
    Row r     = a;
    r.sent    = a.sent + (b.sent - a.sent) * t;
    r.arrived = r.sent;
    r.drop    = glm::mix(a.drop, b.drop, t);
    r.yaw     = a.yaw + geom::wrap180(b.yaw - a.yaw) * t;
    for (int i = 0; i < 2; i++)
    {
        r.thigh[i] = glm::normalize(glm::mix(a.thigh[i], b.thigh[i], t));
        r.shin[i]  = glm::normalize(glm::mix(a.shin[i], b.shin[i], t));
        r.toes[i]  = glm::mix(a.toes[i], b.toes[i], t);
    }
    return r;
}

// Even noise in -1..1, the same in every run.
struct Noise
{
    unsigned state{12345u};
    float    next()
    {
        state = state * 1664525u + 1013904223u;
        return static_cast<float>(state >> 8) / 8388608.f - 1.f;
    }
};

za::Vector<Row> shaped(const za::Vector<Row>& rows, const Variant& how)
{
    za::Vector<Row> out;
    if (how.hz > 0.f)
    {
        za::SizeT at = 0;
        for (double t = rows[0].sent; at + 1 < rows.size(); t += how.pace / how.hz)
        {
            while (at + 1 < rows.size() && rows[at + 1].sent <= t)
                at++;
            if (at + 1 < rows.size())
                out.pushBack(between(rows[at],
                                     rows[at + 1],
                                     static_cast<float>((t - rows[at].sent) / (rows[at + 1].sent - rows[at].sent))));
        }
    }
    else
        for (const Row& r : rows)
            out.pushBack(r);
    Noise noise;
    for (Row& r : out)
    {
        r.sent /= how.pace;
        r.arrived /= how.pace;
        if (how.mirror)
        {
            r.yaw            = -r.yaw;
            V* const parts[] = {r.thigh, r.shin, r.toes};
            for (V* pair : parts)
            {
                const V left = pair[0];
                pair[0]      = V{pair[1].x, -pair[1].y, pair[1].z};
                pair[1]      = V{left.x, -left.y, left.z};
            }
        }
        if (how.jitter > 0.f)
        {
            r.sent += noise.next() * how.jitter * 0.5f;
            r.arrived += noise.next() * how.jitter;
            for (int i = 0; i < 2; i++)
            {
                r.thigh[i] = glm::normalize(r.thigh[i] + V{noise.next(), noise.next(), noise.next()} * how.jitter);
                r.shin[i]  = glm::normalize(r.shin[i] + V{noise.next(), noise.next(), noise.next()} * how.jitter);
            }
        }
    }
    return out;
}

// The rows through the detector as slimelegs::frame() does it, with the game's cooldown after each strike.
za::Vector<Hit> play(const za::Vector<Row>& rows, const Variant& how, const Settings& settings, const Cooldown& cooldown)
{
    struct Speed
    {
        float across{}, down{};
    };
    za::Vector<Hit>   hits;
    za::Vector<Speed> speeds[2];
    Foot              feet[2];
    double            ready = -1.;
    for (za::SizeT n = 0; n < rows.size(); n++)
    {
        const Row& r      = rows[n];
        bool       struck = false;
        for (int i = 0; i < 2; i++)
        {
            Sample in;
            in.shin     = turned(r.shin[i], -r.yaw);
            in.thigh    = how.calves ? guessedThigh(in.shin, turned(r.toes[i], -r.yaw)) : turned(r.thigh[i], -r.yaw);
            in.thighs   = !how.calves;
            in.clock    = how.clock;
            in.dt       = n ? static_cast<float>(r.sent - rows[n - 1].sent) : 0.f;
            in.now      = r.arrived;
            in.toHead   = r.yaw;
            in.standing = feet[1 - i].at.z;
            in.drop     = r.drop;
            in.allowed  = !struck && r.arrived >= ready;
            Strike strike;
            if (feed(feet[i], in, settings, strike))
            {
                struck = true;
                ready  = r.arrived + (strike.kind == StrikeImpulse::sweep ? cooldown.sweep : cooldown.kick) / how.clock;
                hits.pushBack(Hit{.time = r.arrived, .strike = strike, .side = i});
            }
            speeds[i].pushBack(Speed{glm::length(glm::vec2{feet[i].velocity}), -feet[i].velocity.z});
        }
    }
    for (Hit& h : hits)
    {
        float  best = 0.f;
        double at   = h.time;
        for (za::SizeT n = 0; n < rows.size(); n++)
        {
            const Speed s = speeds[h.side][n];
            const float v = h.strike.kind == StrikeImpulse::stomp ? s.down : s.across;
            if (rows[n].arrived > h.time - 0.3 && rows[n].arrived < h.time + 0.3 && v > best)
            {
                best = v;
                at   = rows[n].arrived;
            }
        }
        h.afterPeak = static_cast<float>(h.time - at);
    }
    return hits;
}

bool right(const Take& take, const za::Vector<Hit>& hits, double from, double to)
{
    int n = 0;
    for (const Hit& h : hits)
    {
        if (h.time < from || h.time >= to)
            continue;
        if (n >= take.wants || static_cast<int>(h.strike.kind) != take.wanted[n])
            return false;
        n++;
    }
    return n == take.wants;
}

void printTake(const Take& take, const za::Vector<Hit>& hits, bool ok)
{
    char text[400]{};
    int  used = 0;
    for (const Hit& h : hits)
        used += snprintf(text + used,
                         used < 390 ? sizeof(text) - used : 0,
                         " %s %.2fs %s speed %.1f power %.2f height %.2f after peak %+.0f ms;",
                         kindName(static_cast<int>(h.strike.kind)),
                         h.time + take.rows[0].arrived,
                         h.side ? "right" : "left",
                         h.strike.speed,
                         h.strike.power,
                         h.strike.height,
                         h.afterPeak * 1000.f);
    Con_Printf("slime take %-28s wants %d %-6s %s%s\n",
               take.name,
               take.wants,
               take.wants ? kindName(take.wanted[0]) : "none",
               ok ? "ok   " : "WRONG",
               hits.empty() ? " nothing" : text);
}

using Notes = char[1600];

// What a take gave instead, after the notes so far.
void note(Notes& text, za::SizeT& used, const Take& take, const za::Vector<Hit>& hits, double from, double to)
{
    const auto add = [&](const char* piece)
    {
        if (used + ZA_STRLEN(piece) < sizeof(text))
            used += snprintf(text + used, sizeof(text) - used, "%s", piece);
    };
    add(va(" %s (", take.name));
    for (const Hit& h : hits)
        if (h.time >= from && h.time < to)
            add(va(" %s %.2fs %.1f m/s", kindName(static_cast<int>(h.strike.kind)), h.time - za::max(from, 0.), h.strike.speed));
    add(" )");
}

// Every take after another in an order of its own, 0.4 s from the last pose to the next: what one leaves behind
// must not change the next.
int playGlued(const za::Vector<Take>& takes, const Settings& settings, const Cooldown& cooldown, Notes& missed)
{
    za::Vector<Row>       rows;
    za::Vector<double>    starts;
    za::Vector<za::SizeT> order;
    for (za::SizeT i = 0; i < takes.size(); i++)
        order.pushBack(i * 7 % takes.size());
    if (takes.size() % 7 == 0)
        for (za::SizeT i = 0; i < takes.size(); i++)
            order[i] = i;
    double end = 0.;
    for (const za::SizeT which : order)
    {
        const auto& src = takes[which].rows;
        if (!rows.empty())
        {
            const Row last  = rows.back();
            Row       first = src[0];
            first.sent = first.arrived = last.sent + 0.4;
            for (int k = 1; k < 16; k++)
                rows.pushBack(between(last, first, static_cast<float>(k) / 16.f));
            end = first.sent;
        }
        starts.pushBack(end);
        for (Row r : src)
        {
            r.sent += end - src[0].sent;
            r.arrived += end - src[0].arrived;
            rows.pushBack(r);
        }
    }
    starts.pushBack(1e9);
    const auto hits = play(rows, variants[0], settings, cooldown);
    int        good = 0;
    za::SizeT  used = 0;
    for (za::SizeT i = 0; i < order.size(); i++)
    {
        if (right(takes[order[i]], hits, starts[i], starts[i + 1]))
            good++;
        else
            note(missed, used, takes[order[i]], hits, starts[i], starts[i + 1]);
    }
    return good;
}

} // namespace

void replay(const char* path, const Settings& settings, const Cooldown& cooldown)
{
    testkit::Tally   tally;
    za::Vector<Take> takes;
    if (!readTakes(path, takes))
    {
        tally.check(false, "vr_slime_replay", va("no takes in %s", path));
        tally.verdict("vr_slime_replay");
        return;
    }
    Notes missed;
    for (const Variant& how : variants)
    {
        int       good = 0;
        za::SizeT used = 0;
        missed[0]      = 0;
        for (const Take& take : takes)
        {
            const auto hits = play(shaped(take.rows, how), how, settings, cooldown);
            const bool ok   = right(take, hits, -1e9, 1e9);
            good += ok;
            if (&how == variants)
            {
                printTake(take, hits, ok);
                tally.check(ok);
            }
            if (!ok)
                note(missed, used, take, hits, -1e9, 1e9);
        }
        Con_Printf("slime rate %-30s %d of %d%s%s\n",
                   how.name,
                   good,
                   static_cast<int>(takes.size()),
                   missed[0] ? ", wrong:" : "",
                   missed);
    }
    missed[0]      = 0;
    const int good = playGlued(takes, settings, cooldown, missed);
    Con_Printf("slime rate %-30s %d of %d%s%s\n",
               "one after another",
               good,
               static_cast<int>(takes.size()),
               missed[0] ? ", wrong:" : "",
               missed);
    tally.verdict("vr_slime_replay");
}

} // namespace qvr::legstrike
