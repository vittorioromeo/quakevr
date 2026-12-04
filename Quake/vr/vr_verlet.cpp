// vr_verlet.cpp -- see vr_verlet.hpp. (Moved out of vr_rope.cpp stepChain, unchanged, to be shared with the magnetic
// holsters' tether.)

#include "vr_verlet.hpp"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "world.h"
#include "Zancle/Base/SizeT.hpp"

#include "vr_trace.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Container/Vector.hpp"


namespace qvr::verlet
{

void fall(glm::vec3* p, glm::vec3* prev, const char* pinned, za::SizeT n, float dt, float lastDt, float drag, float gravity)
{
    const float     keep = za::exp(-drag * dt) * (lastDt > 0.f ? dt / lastDt : 1.f);
    const glm::vec3 down{0.f, 0.f, -gravity * dt * dt};
    for (za::SizeT i = 0; i < n; i++)
    {
        if (!pinned[i])
        {
            const glm::vec3 v = (p[i] - prev[i]) * keep;
            prev[i]           = p[i];
            p[i] += v + down;
        }
    }
}

void holdLengths(glm::vec3* p, const char* pinned, za::SizeT n, const float* rest, int iterations, float stiffness)
{
    for (int it = 0; it < iterations; it++)
    {
        for (za::SizeT j = 0; j + 1 < n; j++)
        {
            glm::vec3&      a   = p[j];
            glm::vec3&      b   = p[j + 1];
            const float     wa  = pinned[j] ? 0.f : 1.f;
            const float     wb  = pinned[j + 1] ? 0.f : 1.f;
            const glm::vec3 d   = b - a;
            const float     len = glm::length(d);
            if (len <= rest[j] || wa + wb <= 0.f)
            {
                continue;
            }
            const glm::vec3 corr = d * ((len - rest[j]) / (len * (wa + wb))) * stiffness;
            a += corr * wa;
            b -= corr * wb;
        }
    }
}

namespace
{

// `q` moved along the line from `at` to within lo .. hi of `at`, `prevQ` with it (the move gives it no speed).
// `fallback`: the way to go when the two are on the same spot. False when it was within them.
bool keepWithin(const glm::vec3& at, glm::vec3& q, glm::vec3& prevQ, float lo, float hi, const glm::vec3& fallback)
{
    const glm::vec3 d   = q - at;
    const float     len = glm::length(d);
    if (len >= lo && len <= hi)
    {
        return false;
    }
    const glm::vec3 next = at + (len > 1e-4f ? d / len : fallback) * za::clamp(len, lo, hi);
    prevQ += next - q;
    q = next;
    return true;
}

} // namespace

void limitPieces(glm::vec3* p, glm::vec3* prev, const char* pinned, za::SizeT n, const float* rest, float share, int rounds)
{
    if (n < 3)
    {
        return;
    }
    const glm::vec3 chord    = p[n - 1] - p[0];
    const float     chordLen = glm::length(chord);
    const glm::vec3 way      = chordLen > 1e-4f ? chord / chordLen : glm::vec3{0.f, 0.f, -1.f};
    for (int round = 0; round < rounds; round++)
    {
        bool moved = false;
        // (From the last point back, then from the first on: each pass moves only the point it comes to, so a limit an
        // end's move broke is passed along the chain in one go.)
        for (za::SizeT j = n - 1; j > 0; j--)
        {
            if (!pinned[j - 1])
            {
                moved = keepWithin(p[j], p[j - 1], prev[j - 1], rest[j - 1] * (1.f - share), rest[j - 1] * (1.f + share), -way) ||
                        moved;
            }
        }
        for (za::SizeT j = 0; j + 1 < n; j++)
        {
            if (!pinned[j + 1])
            {
                moved = keepWithin(p[j], p[j + 1], prev[j + 1], rest[j] * (1.f - share), rest[j] * (1.f + share), way) ||
                        moved;
            }
        }
        if (!moved)
        {
            return;
        }
    }
}

void collide(glm::vec3*       p,
             glm::vec3*       prev,
             const glm::vec3* from,
             const char*      pinned,
             za::SizeT        n,
             float            rad,
             float            slide,
             int*             traces,
             char*            touching,
             bool             serverWorld)
{
    int        count = 0;
    const auto touch = [&](za::SizeT i)
    {
        if (touching)
        {
            touching[i] = 1;
        }
    };
    if (touching)
    {
        for (za::SizeT i = 0; i < n; i++)
        {
            touching[i] = 0;
        }
    }
    const auto trace = [&](const glm::vec3& a, const glm::vec3& b)
    {
        count++;
        return serverWorld ? worldtrace::serverLine(a, b, nullptr) : worldtrace::world(a, b);
    };
    for (za::SizeT i = 0; i < n; i++)
    {
        if (pinned[i])
        {
            continue;
        }
        // Lying on the floor: held its thickness over it, its speed into it gone and some of its speed along it lost.
        // (A point moved only by the trace below sank through the thickness each frame and was put back on top: the
        // slack on the floor bounced by the thickness, many times a second.)
        const auto settle = [&]
        {
            const trace_t down = trace(p[i], p[i] - glm::vec3{0.f, 0.f, rad});
            if (down.startsolid || down.allsolid || down.fraction >= 1.f)
            {
                return;
            }
            const glm::vec3 nrm = worldtrace::normal(down);
            if (nrm.z < 0.3f)
            {
                return;
            }
            touch(i);
            const glm::vec3 on = worldtrace::endPos(down) + nrm * rad;
            const float     up = glm::dot(on - p[i], nrm);
            if (up <= 0.f || trace(p[i], on).fraction < 1.f)
            {
                return;
            }
            glm::vec3 v = p[i] - prev[i];
            v -= nrm * za::min(0.f, glm::dot(v, nrm));
            v -= (v - nrm * glm::dot(v, nrm)) * (1.f - slide);
            p[i] += nrm * up;
            prev[i] = p[i] - v;
        };
        const auto pushOut = [&](const glm::vec3& pos, const glm::vec3& nrm) -> glm::vec3
        {
            const glm::vec3 out = pos + nrm * rad;
            const trace_t   chk = trace(pos, out);
            return (!chk.startsolid && !chk.allsolid && chk.fraction >= 1.f) ? out : pos;
        };
        if (glm::distance(from[i], p[i]) < 1e-4f)
        {
            settle();
            continue;
        }
        const glm::vec3 was = from[i], to = p[i];
        const trace_t   tr = trace(was, to);
        if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
        {
            if (tr.startsolid || tr.allsolid)
            {
                // (ropecollidefix) A point that started in solid (e.g. a corner push or fast swing): pull it back to
                // the clear side of the face met from its previous neighbor instead of leaving it trapped in solid.
                if (i > 0)
                {
                    const trace_t rec = trace(p[i - 1], p[i]);
                    if (!rec.startsolid && !rec.allsolid && rec.fraction < 1.f)
                    {
                        const glm::vec3 safe = pushOut(worldtrace::endPos(rec), worldtrace::normal(rec));
                        prev[i] += safe - p[i];
                        p[i] = safe;
                        touch(i);
                    }
                }
            }
            else
            {
                settle();
            }
            continue;
        }
        touch(i);
        const glm::vec3 nrm  = worldtrace::normal(tr);
        const glm::vec3 at   = pushOut(worldtrace::endPos(tr), nrm);
        glm::vec3       rest = to - at;
        rest -= nrm * glm::dot(rest, nrm);
        const trace_t tr2 = trace(at, at + rest);
        if (tr2.startsolid)
        {
            p[i] = at;
        }
        else if (tr2.fraction < 1.f)
        {
            p[i] = pushOut(worldtrace::endPos(tr2), worldtrace::normal(tr2));
        }
        else
        {
            p[i] = at + rest;
        }
        glm::vec3 along = to - was;
        along -= nrm * glm::dot(along, nrm);
        prev[i] = p[i] - along * slide;
        settle();
    }
    const auto pushOutSeg = [&](const glm::vec3& pos, const glm::vec3& nrm) -> glm::vec3
    {
        const glm::vec3 out = pos + nrm * rad;
        const trace_t   chk = trace(pos, out);
        return (!chk.startsolid && !chk.allsolid && chk.fraction >= 1.f) ? out : pos;
    };
    for (int pass = 0; pass < 2; pass++)
    {
        bool anyHit = false;
        for (za::SizeT i = 0; i + 1 < n; i++)
        {
            if (pinned[i] && pinned[i + 1])
            {
                continue;
            }
            const trace_t tr = trace(p[i], p[i + 1]);
            if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
            {
                continue;
            }
            anyHit                = true;
            const glm::vec3 nrm   = worldtrace::normal(tr);
            const glm::vec3 hit   = worldtrace::endPos(tr);
            bool            moved = false;
            for (const za::SizeT j : {i, i + 1})
            {
                if (pinned[j])
                {
                    continue;
                }
                const float under = glm::dot(hit - p[j], nrm) + rad;
                if (under > 0.f)
                {
                    const glm::vec3 to  = p[j] + nrm * under;
                    const trace_t   chk = trace(p[j], to);
                    if (!chk.startsolid && !chk.allsolid && chk.fraction >= 1.f)
                    {
                        p[j] = to;
                        prev[j] += nrm * under; // (no speed from it)
                        touch(j);
                        moved = true;
                    }
                }
            }
            // (ropecollidefix) Endpoints on opposite sides of a ledge/wall corner: the normal push above couldn't
            // cross through the solid slab, leaving the segment cutting across it. Bring the unpinned endpoint onto
            // the clear face met from the other endpoint (preferring p[i+1] so the free tail follows the upper rope).
            if (!moved || trace(p[i], p[i + 1]).fraction < 1.f)
            {
                if (!pinned[i + 1])
                {
                    const glm::vec3 safe = pushOutSeg(hit, nrm);
                    prev[i + 1] += safe - p[i + 1];
                    p[i + 1] = safe;
                    touch(i + 1);
                }
                else if (!pinned[i])
                {
                    const trace_t trRev = trace(p[i + 1], p[i]);
                    if (!trRev.startsolid && !trRev.allsolid && trRev.fraction < 1.f)
                    {
                        const glm::vec3 safe = pushOutSeg(worldtrace::endPos(trRev), worldtrace::normal(trRev));
                        prev[i] += safe - p[i];
                        p[i] = safe;
                        touch(i);
                    }
                }
            }
        }
        if (!anyHit)
        {
            break;
        }
    }
    if (traces)
    {
        *traces += count;
    }
}

void resample(const glm::vec3* pts, int count, int n, za::Vector<glm::vec3>& out)
{
    float total = 0.f;
    for (int i = 1; i < count; i++)
    {
        total += glm::distance(pts[i - 1], pts[i]);
    }
    out.pushBack(pts[0]);
    int   seg      = 1;
    float segStart = 0.f;
    for (int k = 1; k < n; k++)
    {
        const float want = total * static_cast<float>(k) / static_cast<float>(n);
        while (seg + 1 < count && segStart + glm::distance(pts[seg - 1], pts[seg]) < want)
        {
            segStart += glm::distance(pts[seg - 1], pts[seg]);
            seg++;
        }
        const float len = count > 1 ? glm::distance(pts[seg - 1], pts[seg]) : 0.f;
        const float t   = len > 1e-4f ? za::clamp((want - segStart) / len, 0.f, 1.f) : 0.f;
        out.pushBack(count > 1 ? glm::mix(pts[seg - 1], pts[seg], t) : pts[0]);
    }
    out.pushBack(pts[count - 1]);
}

} // namespace qvr::verlet
