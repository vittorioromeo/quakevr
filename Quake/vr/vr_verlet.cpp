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
    limitPieces(p, prev, pinned, n, rest, share, share, rounds);
}

void limitPieces(glm::vec3* p, glm::vec3* prev, const char* pinned, za::SizeT n, const float* rest, float shorter, float longer, int rounds)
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
                moved = keepWithin(p[j], p[j - 1], prev[j - 1], rest[j - 1] * (1.f - shorter), rest[j - 1] * (1.f + longer), -way) ||
                        moved;
            }
        }
        for (za::SizeT j = 0; j + 1 < n; j++)
        {
            if (!pinned[j + 1])
            {
                moved = keepWithin(p[j], p[j + 1], prev[j + 1], rest[j] * (1.f - shorter), rest[j] * (1.f + longer), way) ||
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
    // A point at `pos` on a face (its normal `nrm`) held `rad` clear of it, if that way is clear.
    const auto pushOut = [&](const glm::vec3& pos, const glm::vec3& nrm) -> glm::vec3
    {
        const glm::vec3 out = pos + nrm * rad;
        const trace_t   chk = trace(pos, out);
        return (!chk.startsolid && !chk.allsolid && chk.fraction >= 1.f) ? out : pos;
    };
    for (za::SizeT i = 0; i < n; i++)
    {
        if (pinned[i])
        {
            continue;
        }
        // Lying on a floor or pressed against a wall: held its thickness clear of it, its speed into it gone and
        // static + kinetic friction applied along it.
        // (A point moved only by the trace below sank through the thickness each frame and was put back on top: the
        // slack on the floor or a point leaning on a wall bounced by the thickness, many times a second.)
        const auto settleDir = [&](const glm::vec3& dir, float minNrmZ)
        {
            constexpr float probePad = 0.0625f; // past Quake's 1/32 DIST_EPSILON so a resting point still sees its face
            const trace_t   tr       = trace(p[i], p[i] + dir * (rad + probePad));
            if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
            {
                return;
            }
            const glm::vec3 nrm = worldtrace::normal(tr);
            if (nrm.z < minNrmZ)
            {
                return;
            }
            touch(i);
            const glm::vec3 on   = worldtrace::endPos(tr) + nrm * rad;
            const float     push = glm::dot(on - p[i], nrm);
            glm::vec3       v    = p[i] - prev[i];
            if (push > 0.f)
            {
                const glm::vec3 dst = p[i] + nrm * push;
                if (trace(p[i], dst).fraction < 1.f)
                {
                    return;
                }
                p[i] = dst;
            }
            const float vn = glm::dot(v, nrm);
            const float jn = za::max(0.f, push) + za::max(0.f, -vn);
            v -= nrm * za::min(0.f, vn);
            const glm::vec3 vt   = v - nrm * glm::dot(v, nrm);
            const glm::vec3 disp = p[i] - from[i];
            const glm::vec3 dtan = disp - nrm * glm::dot(disp, nrm);
            // PBD Coulomb static friction: if tangential creep is inside the friction cone, resist the slide
            // completely; otherwise apply kinetic friction (`slide`).
            if (glm::length(vt) <= jn * 0.5f && glm::length(dtan) <= jn * 0.5f)
            {
                if (glm::length(dtan) > 1e-6f && trace(p[i], p[i] - dtan).fraction >= 1.f)
                {
                    p[i] -= dtan;
                }
                v -= vt;
            }
            else
            {
                v -= vt * (1.f - slide);
            }
            prev[i] = p[i] - v;
        };
        const auto settle = [&]
        {
            settleDir(glm::vec3{0.f, 0.f, -1.f}, 0.3f);
            const glm::vec3 moved = p[i] - from[i];
            const glm::vec3 horiz{moved.x, moved.y, 0.f};
            if (const float hlen = glm::length(horiz); hlen > 1e-5f)
            {
                settleDir(horiz / hlen, -1.f);
            }
            if (i > 0 && pinned[i - 1])
            {
                const glm::vec3 toPin{p[i - 1].x - p[i].x, p[i - 1].y - p[i].y, 0.f};
                if (const float plen = glm::length(toPin); plen > 1e-5f)
                {
                    settleDir(toPin / plen, -1.f);
                }
            }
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
        // Use 1-substep velocity (to - prev[i]), not multi-substep frame displacement (to - was): when the caller
        // substeps (e.g. vr_climbrope at steps > 1), `to - was` is `steps`x larger than a single substep and injects
        // energy on every wall/floor hit.
        glm::vec3 along = to - prev[i];
        along -= nrm * glm::dot(along, nrm);
        prev[i] = p[i] - along * slide;
        settle();
    }
    for (int pass = 0; pass < 4; pass++)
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
                // (ropecutsettle) Proactive segment settle: a segment spanning a protruding ledge/bracket (with both
                // endpoints clear above/below it) would otherwise drift across its `rad` buffer and snap back by `rad`
                // once its zero-radius centerline hits. Sweep the segment shifted by `rad + probePad` along its
                // horizontal drift direction; if it clips an obstacle, hold the segment `rad` clear of that face.
                if (pass == 0 && !tr.startsolid && !tr.allsolid)
                {
                    constexpr float probePad = 0.0625f;
                    const glm::vec3 dMid     = 0.5f * ((p[i] - from[i]) + (p[i + 1] - from[i + 1]));
                    const glm::vec3 dh{dMid.x, dMid.y, 0.f};
                    if (const float hlen = glm::length(dh); hlen > 1e-5f)
                    {
                        const glm::vec3 off   = (dh / hlen) * (rad + probePad);
                        const trace_t   trPad = trace(p[i] + off, p[i + 1] + off);
                        if (trPad.startsolid || trPad.allsolid || trPad.fraction < 1.f)
                        {
                            float tMid = 0.f;
                            if (!trPad.startsolid && !trPad.allsolid)
                            {
                                const trace_t trPadRev = trace(p[i + 1] + off, p[i] + off);
                                tMid                   = (trPadRev.startsolid || trPadRev.allsolid)
                                                             ? 1.f
                                                             : 0.5f * (trPad.fraction + (1.f - trPadRev.fraction));
                            }
                            const glm::vec3 segPt  = glm::mix(p[i], p[i + 1], tMid);
                            const trace_t   trFace = trace(segPt, segPt + off);
                            if (!trFace.startsolid && !trFace.allsolid && trFace.fraction < 1.f)
                            {
                                const glm::vec3 nrm  = worldtrace::normal(trFace);
                                const glm::vec3 on   = worldtrace::endPos(trFace) + nrm * rad;
                                const float     push = glm::dot(on - segPt, nrm);
                                for (const za::SizeT j : {i, i + 1})
                                {
                                    if (pinned[j])
                                    {
                                        continue;
                                    }
                                    if (push > 0.f && push <= rad)
                                    {
                                        const glm::vec3 dst = p[j] + nrm * push;
                                        if (trace(p[j], dst).fraction >= 1.f)
                                        {
                                            p[j] = dst;
                                            prev[j] += nrm * push;
                                            anyHit = true;
                                        }
                                    }
                                    glm::vec3   v  = p[j] - prev[j];
                                    const float vn = glm::dot(v, nrm);
                                    const float jn = za::max(0.f, push) + za::max(0.f, -vn);
                                    v -= nrm * za::min(0.f, vn);
                                    const glm::vec3 vt = v - nrm * glm::dot(v, nrm);
                                    if (glm::length(vt) <= jn * 0.5f)
                                    {
                                        v -= vt;
                                    }
                                    else
                                    {
                                        v -= vt * (1.f - slide);
                                    }
                                    prev[j] = p[j] - v;
                                    touch(j);
                                }
                            }
                        }
                    }
                }
                continue;
            }
            anyHit = true;
            // (ropecutsettle) When a segment clips a 90-degree corner (e.g. a protruding wall bracket or ledge), the
            // forward trace may hit the top face (requiring a huge vertical push) while the reverse trace hits the
            // front face (requiring a tiny horizontal push to drape smoothly around the corner). Evaluate both faces
            // and try the one with the smaller total push distance first.
            struct SegFace
            {
                glm::vec3 hit;
                glm::vec3 nrm;
                float     cost;
                bool      valid;
            };
            const auto evalFace = [&](const trace_t& t) -> SegFace
            {
                if (t.startsolid || t.allsolid || t.fraction >= 1.f)
                {
                    return {glm::vec3{0.f}, glm::vec3{0.f}, 1e9f, false};
                }
                const glm::vec3 h = worldtrace::endPos(t);
                const glm::vec3 n = worldtrace::normal(t);
                float           c = 0.f;
                for (const za::SizeT j : {i, i + 1})
                {
                    const float under = glm::dot(h - p[j], n) + rad;
                    if (under > 0.f)
                    {
                        if (pinned[j])
                        {
                            // A pinned endpoint sits deep behind this plane: pushing the other endpoint alone won't
                            // clear the segment along this normal unless the pinned end is within `rad`.
                            c += under > rad * 1.5f ? 1e6f : under;
                        }
                        else
                        {
                            c += under;
                        }
                    }
                }
                return {h, n, c, true};
            };
            SegFace f0 = evalFace(tr);
            SegFace f1 = evalFace(trace(p[i + 1], p[i]));
            if (f1.valid && f1.cost < f0.cost)
            {
                const SegFace tmp = f0;
                f0                = f1;
                f1                = tmp;
            }
            const auto tryPushFace = [&](const SegFace& f) -> bool
            {
                if (!f.valid)
                {
                    return false;
                }
                bool pushed = false;
                for (const za::SizeT j : {i, i + 1})
                {
                    if (pinned[j])
                    {
                        continue;
                    }
                    const float under = glm::dot(f.hit - p[j], f.nrm) + rad;
                    if (under > 0.f)
                    {
                        const glm::vec3 to  = p[j] + f.nrm * under;
                        const trace_t   chk = trace(p[j], to);
                        if (!chk.startsolid && !chk.allsolid && chk.fraction >= 1.f)
                        {
                            // Never push the upper endpoint `p[i]` in a way that re-breaks the already-cleared
                            // upper segment `(p[i - 1], p[i])` (prevents ping-ponging across a corner).
                            if (j == i && i > 0)
                            {
                                const trace_t up = trace(p[i - 1], to);
                                if (up.startsolid || up.allsolid || up.fraction < 1.f)
                                {
                                    continue;
                                }
                            }
                            p[j] = to;
                            prev[j] += f.nrm * under; // (no speed from it)
                            glm::vec3 v = p[j] - prev[j];
                            v -= f.nrm * za::min(0.f, glm::dot(v, f.nrm));
                            prev[j] = p[j] - v;
                            touch(j);
                            pushed = true;
                        }
                    }
                }
                return pushed && trace(p[i], p[i + 1]).fraction >= 1.f;
            };
            bool cleared = tryPushFace(f0);
            if (!cleared && f1.valid)
            {
                cleared = tryPushFace(f1);
            }
            // (ropecollidefix) Endpoints on opposite sides of a ledge/wall corner: the normal push above couldn't
            // cross through the solid slab, leaving the segment cutting across it. Bring the unpinned endpoint onto
            // the clear face met from the other endpoint (preferring p[i+1] so the free tail follows the upper rope).
            if (!cleared)
            {
                const trace_t trNow = trace(p[i], p[i + 1]);
                if (!trNow.startsolid && !trNow.allsolid && trNow.fraction < 1.f)
                {
                    const glm::vec3 nrm = worldtrace::normal(trNow);
                    const glm::vec3 hit = worldtrace::endPos(trNow);
                    if (!pinned[i + 1])
                    {
                        const glm::vec3 safe = pushOut(hit, nrm);
                        prev[i + 1] += safe - p[i + 1];
                        p[i + 1]    = safe;
                        glm::vec3 v = p[i + 1] - prev[i + 1];
                        v -= nrm * za::min(0.f, glm::dot(v, nrm));
                        prev[i + 1] = p[i + 1] - v;
                        touch(i + 1);
                    }
                    else if (!pinned[i])
                    {
                        const trace_t trRev = trace(p[i + 1], p[i]);
                        if (!trRev.startsolid && !trRev.allsolid && trRev.fraction < 1.f)
                        {
                            const glm::vec3 rNrm = worldtrace::normal(trRev);
                            const glm::vec3 safe = pushOut(worldtrace::endPos(trRev), rNrm);
                            prev[i] += safe - p[i];
                            p[i]        = safe;
                            glm::vec3 v = p[i] - prev[i];
                            v -= rNrm * za::min(0.f, glm::dot(v, rNrm));
                            prev[i] = p[i] - v;
                            touch(i);
                        }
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
