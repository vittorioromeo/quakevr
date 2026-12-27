// vr_stumpjet.cpp -- see vr_stumpjet.hpp.

#include "vr_stumpjet.hpp"

#include "q_types.h"
#include "client.h"
#include "render.h"
#include "console.h"
#include "gl_model.h"
#include "sys.h"
#include "vr_anchor.hpp"
#include "vr_anchor_mesh.hpp"
#include "vr_bloodflow.hpp"
#include "vr_client_scene.hpp"
#include "vr_decals.hpp"
#include "vr_derived_models.hpp"
#include "vr_gore.hpp"
#include "vr_gravity.hpp"
#include "vr_limbmodel.hpp"
#include "vr_lines.hpp"
#include "vr_particles.hpp"
#include "vr_profile.hpp"
#include "vr_ragdoll.hpp"
#include "vr_random.hpp"
#include "vr_render.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_framestep.hpp"
#include "vr_trace_client.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "tunables/vr_tunables_misc_l.hpp"

#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"

namespace qvr::stumpjet
{
namespace
{

constexpr int    maxJets     = 24; // (12 stumps, and 8 cut-off limbs pouring with some whose last blood still falls)
constexpr int    maxPoints   = 80;
constexpr float  emitRate    = 60.f;  // points a second
constexpr float  arcStep     = 0.1f;  // seconds between the landing's arc samples,
constexpr int    arcSteps    = 14;    // so many
constexpr double arcInterval = 0.08;  // seconds between a jet's landing traces
constexpr double wordLasts   = 0.3;   // seconds a jet pours on after its last word
constexpr float  slowSpeed   = 35.f;  // units/s it leaves the stump at between two beats,
constexpr float  beatSpeed   = 230.f; // and so much faster at a full one
constexpr float  neckWidth   = 2.8f;  // units across, at a full beat (1 unit: 3.8 cm),
constexpr float  limbWidth   = 2.f;   // and a limb's
constexpr float  leastFlow   = 0.05f; // weaker than this nothing leaves it: the beats are apart
constexpr float  longestLink = 30.f;  // units: two points farther apart are not joined
constexpr float  partSpeed   = 13.f;  // units/s its strands part at as they fly
constexpr int    limbEndBone = -2;    // (Jet::bone) not a body's stump: the cut end of the limb that is the entity
constexpr float  limbSlow    = 14.f;  // units/s a limb's blood leaves its cut end at when almost none is left
constexpr float  limbInherit = 0.6f;  // of the cut end's own motion (waved, thrown), in the blood leaving it: a limb's,
constexpr float  bodyInherit = 0.35f; // and a stump's
constexpr float  limbMarks   = 0.55f; // a limb's marks, pools and drops to a stump's,
constexpr float  limbLoose   = 0.25f; // and how far its strands stray (it is slow: a stump's would zigzag)

struct Point
{
    glm::vec3 pos{0.f}, vel{0.f};
    glm::vec3 part{0.f}; // the way its strands part
    glm::vec3 land{0.f}, landN{0.f, 0.f, 1.f};
    float     age = 0.f, life = 0.f, width = 0.f, strength = 0.f;
    bool      cut   = false; // not joined to the point before it
    bool      marks = false; // marks what it lands on
};

struct Jet
{
    bool      used = false;
    int       ent = 0, bone = -1;
    double    lastWord = 0.0;
    float     target = 0.f, strength = 0.f; // as last sent, and now
    glm::vec3 at{0.f}, lastAt{0.f};
    glm::vec3 bodyVel{0.f};
    bool      hasLast = false;
    float     emitAcc = 0.f, dropAcc = 0.f, phase = 0.f;
    int       made      = 0;
    bool      restarted = true; // the next point starts a new piece
    double    nextArc   = 0.0;
    bool      lands     = false;
    float     landTime  = 1.f;
    glm::vec3 land{0.f}, landN{0.f, 0.f, 1.f};
    glm::vec3 color{0.33f, 0.015f, 0.011f};
    Point     pts[maxPoints];
    int       head = -1, count = 0;
    // A cut-off limb's (limbEndBone): its cut end as the server has it, and as its model has it (its cap's middle),
    // with the way out of the limb there; the model's own space.
    glm::vec3       sent{0.f}, end{0.f}, endOut{0.f, 0.f, 1.f};
    const qmodel_t* model = nullptr; // what they are of (null: not looked for yet)

    [[nodiscard]] bool limb() const
    {
        return bone == limbEndBone;
    }
};

struct State
{
    Jet                  jets[maxJets];
    za::FastNonCryptoRng rng{0x57a3bee5ull};
    double               busy       = 0.0; // s spent on the jets since vr_limb_streams last asked, over so many frames
    int                  busyFrames = 0;
};
mem::ClientScene<State> scene{"stump jets"};

[[nodiscard]] bool enabled()
{
    return vr_gore_streams.value != 0.f && gore::level() > 0;
}

[[nodiscard]] bool inLiquid(const glm::vec3& p)
{
    return worldtrace::isLiquid(worldtrace::clientContents(p));
}

// The cut's middle and the way out of it, as the body is drawn now (the server's ragdollCut 4 and 5).
[[nodiscard]] bool stump(const Jet& j, glm::vec3& at, glm::vec3& out, bool& neck)
{
    glm::quat           rot;
    glm::vec3           pos;
    float               scale = 1.f;
    const ragdoll::Rig* rig   = nullptr;
    if (!ragdoll::drawnPart(j.ent, 0, rot, pos, scale, &rig) || !rig)
    {
        return false;
    }
    const int bone = j.bone < 0 ? rig->head : j.bone;
    if (bone < 0 || bone >= rig->numBones || ragdoll::partShown(j.ent, bone))
    {
        return false;
    }
    int parent = rig->bones[bone].parent;
    while (parent >= 0 && !ragdoll::partShown(j.ent, parent))
    {
        parent = rig->bones[parent].parent;
    }
    if (parent < 0 || !ragdoll::drawnPart(j.ent, parent, rot, pos, scale))
    {
        return false;
    }
    const ragdoll::Bone& piece = rig->bones[bone];
    const glm::vec3      d     = piece.end - piece.pivot;
    at                         = rot * (piece.pivot * scale) + pos;
    out                        = rot * (glm::length(d) > 1e-3f ? glm::normalize(d) : glm::vec3{0.f, 0.f, 1.f});
    neck                       = bone == rig->head;
    return true;
}

// Entity `ent` as any of the local players sees it now (null: none does).
[[nodiscard]] const entity_t* seenNow(int ent)
{
    const entity_t* seen = nullptr;
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        const client_state_t& c = ctx.client();
        const entity_t*       e = !seen && ent > 0 && ent < c.num_entities ? &ctx.entities()[ent] : nullptr;
        if (e && e->model && e->model->type == mod_alias && e->msgtime >= c.mtime[1] - 0.3)
        {
            seen = e;
        }
    });
    return seen;
}

// A vertex as the .mdl packs it, in its model's space.
[[nodiscard]] glm::vec3 unpacked(const aliashdr_t& hdr, const glm::vec3& v)
{
    return v * glm::vec3{hdr.scale[0], hdr.scale[1], hdr.scale[2]} +
           glm::vec3{hdr.scale_origin[0], hdr.scale_origin[1], hdr.scale_origin[2]};
}

// Where limb `e` was cut: the middle of its model's cap, the way out along the cut bone. A head of the game's own model
// has no cap: where the server has its neck, out from the model's middle.
void findEnd(Jet& j, const entity_t& e, qmodel_t& model, const aliashdr_t& hdr)
{
    // (its own model at rest: while a frame is made a jointed limb has its skinned copy, bent)
    entity_t rest = e;
    rest.model    = &model;
    rest.frame    = 0;
    j.model       = &model;
    j.end         = j.sent;
    const glm::vec3  mid{0.5f * (model.mins[0] + model.maxs[0]),
                         0.5f * (model.mins[1] + model.maxs[1]),
                         0.5f * (model.mins[2] + model.maxs[2])};
    glm::vec3        way = j.sent - mid;
    limbmodel::Piece piece;
    if (derivedModels::limbPiece(model.name, piece) && piece.rig && piece.bone >= 0 && piece.bone < piece.rig->numBones)
    {
        way = piece.rig->bones[piece.bone].pivot - piece.rig->bones[piece.bone].end;
        for (za::SizeT v = 0; v < piece.source.size() && static_cast<int>(v) < hdr.numverts; v++)
        {
            if (piece.source[v] < 0)
            {
                j.end = unpacked(hdr, anchor::posedVertex(rest, static_cast<int>(v), 0.f));
            }
        }
    }
    const float l = glm::length(way);
    j.endOut      = l > 1e-3f ? way / l : glm::vec3{0.f, 0.f, -1.f};
}

// The cut end of the limb that is `j`'s entity and the way out of it, as it is drawn now: in a hand, flying, lying.
[[nodiscard]] bool limbEnd(Jet& j, glm::vec3& at, glm::vec3& out)
{
    const entity_t*   e   = seenNow(j.ent);
    qmodel_t*         own = e ? ragdoll::ownModel(*e) : nullptr;
    const aliashdr_t* hdr = own ? anchor::quakeHeader(own) : nullptr;
    if (!hdr)
    {
        return false;
    }
    if (j.model != own)
    {
        findEnd(j, *e, *own, *hdr);
    }
    glm::quat           rot;
    glm::vec3           pos;
    float               scale = 1.f;
    const ragdoll::Rig* rig   = nullptr;
    if (ragdoll::drawnPart(j.ent, 0, rot, pos, scale, &rig) && rig && rig->piece)
    {
        at  = rot * (j.end * scale) + pos; // (a jointed limb: its first part is the one that was cut)
        out = rot * j.endOut;
        return true;
    }
    float m[16];
    render::drawnEntityMatrix(*e, e->scale ? e->scale : ENTSCALE_DEFAULT, m);
    const auto placed = [&](const glm::vec3& p)
    {
        const glm::vec3 v = (p - glm::vec3{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]}) /
                            glm::max(glm::vec3{hdr->scale[0], hdr->scale[1], hdr->scale[2]}, glm::vec3{1e-6f});
        return glm::vec3{m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12],
                         m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13],
                         m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]};
    };
    at                = placed(j.end);
    const glm::vec3 d = placed(j.end + j.endOut) - at;
    out               = glm::length(d) > 1e-4f ? glm::normalize(d) : glm::vec3{0.f, 0.f, 1.f};
    return true;
}

void across(const glm::vec3& a, glm::vec3& u, glm::vec3& w)
{
    u = glm::normalize(glm::cross(a, za::fabs(a.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    w = glm::cross(a, u);
}

void traceArc(Jet& j, const glm::vec3& v0, float g)
{
    glm::vec3 prev = j.at;
    j.lands        = false;
    j.landTime     = arcStep * arcSteps;
    for (int i = 1; i <= arcSteps; i++)
    {
        const float     t = arcStep * static_cast<float>(i);
        const glm::vec3 p = j.at + v0 * t + glm::vec3{0.f, 0.f, -0.5f * g * t * t};
        float           f = 1.f;
        if (decals::trace(prev, p, j.land, j.landN, f))
        {
            j.lands    = true;
            j.landTime = za::max(0.02f, t - arcStep * (1.f - f));
            return;
        }
        prev = p;
    }
}

// A piece of it lands: the pool or the run it feeds, drops thrown up.
void landed(State& st, const Jet& j, const Point& p)
{
    if (inLiquid(p.land + p.landN * 2.f))
    {
        return;
    }
    if (p.marks)
    {
        const float size = za::clamp(vr_gore_size.value, 0.25f, 4.f) * (j.limb() ? limbMarks : 1.f);
        particles::bloodSpecks(p.land, p.landN, 2, j.color);
        if (bloodflow::enabled())
        {
            bloodflow::feedStream(p.land, p.landN, za::max(0.4f, 1.6f * p.strength) * size, p.vel);
        }
        decals::MarkOptions o;
        o.along    = glm::vec3{p.vel.x, p.vel.y, p.landN.z > 0.6f ? 0.f : p.vel.z};
        o.aspect   = vrand::range(st.rng, 1.2f, 2.2f);
        o.grow     = 0.15f;
        o.growFrom = 0.2f;
        o.darken   = 0.25f;
        decals::place(decals::Mark::Splatter, p.land, p.landN, (7.f + 12.f * p.strength) * size, o);
    }
    if (p.strength > 0.2f)
    {
        glm::vec3 u, w;
        across(p.landN, u, w);
        const glm::vec3 side = u * vrand::range(st.rng, -1.f, 1.f) + w * vrand::range(st.rng, -1.f, 1.f);
        particles::bloodDroplet(p.land + p.landN * 0.4f,
                                p.landN * vrand::range(st.rng, 25.f, 90.f) + side * vrand::range(st.rng, 20.f, 65.f),
                                vrand::range(st.rng, 0.18f, 0.4f),
                                vrand::range(st.rng, 0.15f, 0.4f),
                                j.color,
                                p.landN.z > 0.6f ? p.land.z - 0.3f : p.land.z - 256.f);
    }
}

void emit(State& st, Jet& j, const glm::vec3& out, bool neck, float dt, float g)
{
    auto& rng = st.rng;
    // Its way out sways a little, slowly: not a pipe's jet.
    glm::vec3 u, w;
    across(out, u, w);
    j.phase += dt;
    const glm::vec3 way = glm::normalize(
        out + u * (0.09f * za::sin(j.phase * 7.3f)) + w * (0.09f * za::sin(j.phase * 5.1f + 1.7f)));
    const float     speed = j.limb() ? limbSlow + za::max(vr_limbs_end_stream_speed.value, 0.f) * j.strength
                                     : slowSpeed + beatSpeed * j.strength;
    const glm::vec3 v0    = way * speed + j.bodyVel * (j.limb() ? limbInherit : bodyInherit);
    if (j.nextArc <= 0.0)
    {
        j.nextArc = arcInterval;
        traceArc(j, v0, g);
        j.color = gore::bloodColorAt(j.at);
    }
    j.nextArc -= dt;
    if (j.strength < leastFlow || inLiquid(j.at)) // (under water the particles' clouds alone)
    {
        j.restarted = true;
        j.emitAcc   = 0.f;
        return;
    }
    j.emitAcc += dt * emitRate;
    const int n      = za::min(8, static_cast<int>(j.emitAcc));
    j.emitAcc        = za::min(j.emitAcc - static_cast<float>(n), 1.f);
    const float most = j.limb() ? za::clamp(vr_limbs_end_stream_width.value, 0.f, 8.f) : neck ? neckWidth : limbWidth;
    const float width = most * za::clamp(vr_gore_streams_width.value, 0.05f, 4.f) * (0.22f + 0.78f * za::sqrt(j.strength));
    const float loose = j.limb() ? limbLoose : 1.f;
    for (int k = 0; k < n; k++)
    {
        const float back = static_cast<float>(n - 1 - k) / static_cast<float>(n);
        j.head           = (j.head + 1) % maxPoints;
        j.count          = za::min(j.count + 1, maxPoints);
        Point& p         = j.pts[j.head];
        p                = Point{};
        p.vel = v0 + glm::vec3{vrand::range(rng, -5.f, 5.f), vrand::range(rng, -5.f, 5.f), vrand::range(rng, -5.f, 5.f)} *
                         loose;
        p.age      = back * dt;
        p.pos      = glm::mix(j.at, j.lastAt, back) + p.vel * p.age;
        p.part     = (u * vrand::range(rng, 0.6f, 1.1f) + w * vrand::range(rng, -0.4f, 0.4f)) * loose;
        p.life     = j.landTime;
        p.width    = width * vrand::range(rng, 0.85f, 1.15f);
        p.strength = j.strength;
        p.cut      = j.restarted;
        if (j.lands)
        {
            p.land  = j.land;
            p.landN = j.landN;
            p.marks = j.made % 9 == 0;
        }
        else
        {
            p.strength = 0.f; // (lands on nothing)
        }
        j.made++;
        j.restarted = false;
    }
    // Drops torn off it as it leaves.
    j.dropAcc += dt * 70.f * j.strength * (j.limb() ? limbMarks : 1.f);
    for (; j.dropAcc >= 1.f; j.dropAcc -= 1.f)
    {
        const glm::vec3 off = u * vrand::range(rng, -1.f, 1.f) + w * vrand::range(rng, -1.f, 1.f);
        particles::bloodDroplet(j.at + off * width * 0.4f,
                                v0 * vrand::range(rng, 0.6f, 1.1f) + off * vrand::range(rng, 10.f, 45.f),
                                vrand::range(rng, 0.2f, 0.45f),
                                vrand::range(rng, 0.25f, 0.6f),
                                j.color,
                                j.lands && j.landN.z > 0.6f ? j.land.z + 0.2f : j.at.z - 512.f);
    }
}

void draw(const Jet& j)
{
    const float  sheen = za::clamp(vr_gore_sheen.value, 0.f, 1.f);
    const Point* newer = nullptr;
    for (int k = 0; k < j.count; k++)
    {
        const Point& p = j.pts[(j.head - k + maxPoints) % maxPoints];
        if (p.age >= p.life)
        {
            newer = nullptr;
            continue;
        }
        const float len = newer ? glm::distance(newer->pos, p.pos) : 0.f;
        if (newer && !newer->cut && len < longestLink)
        {
            // Thinner as it is drawn out and as it falls; from its middle on, two thinner strands leave the main one.
            const float     fade = za::clamp((longestLink - len) / (0.5f * longestLink), 0.f, 1.f);
            const float     thin = za::clamp(1.15f - 0.6f * p.age, 0.45f, 1.f) * (0.4f + 0.6f * fade);
            const float     w    = p.width * thin;
            const glm::vec4 c{j.color * 0.9f, 0.96f * fade};
            lines::sceneLine(newer->pos, p.pos, w, c, c);
            const glm::vec3 a = newer->part * (newer->age * partSpeed), b = p.part * (p.age * partSpeed);
            lines::sceneLine(newer->pos + a, p.pos + b, w * 0.42f, c, c);
            lines::sceneLine(newer->pos - a * 0.7f, p.pos - b * 0.7f, w * 0.34f, c, c);
            if (sheen > 0.f)
            {
                const glm::vec3 hi = glm::min(j.color * 1.28f + glm::vec3{0.03f, 0.008f, 0.006f}, glm::vec3{0.9f});
                const glm::vec4 ch{hi, 0.28f * fade * sheen};
                lines::sceneLine(newer->pos, p.pos, w * 0.32f, ch, ch);
            }
        }
        newer = &p;
    }
}

} // namespace

namespace
{
// Entity `ent`'s jet at `bone`, new if there was none (null: too many), poured at `strength` now.
Jet* pour(int ent, int bone, float strength)
{
    if (!enabled() || ent <= 0)
    {
        return nullptr;
    }
    Jet* slot = nullptr;
    for (Jet& j : scene.get().jets)
    {
        if (j.used && j.ent == ent && j.bone == bone)
        {
            slot = &j;
            break;
        }
        if (!j.used && !slot)
        {
            slot = &j;
        }
    }
    if (!slot)
    {
        return nullptr; // (its particles alone)
    }
    if (!slot->used)
    {
        *slot          = Jet{};
        slot->used     = true;
        slot->ent      = ent;
        slot->bone     = bone;
        slot->strength = strength;
    }
    slot->target   = za::clamp(strength, 0.f, 1.f);
    slot->lastWord = -1.0; // (its time: the next frame's)
    return slot;
}
} // namespace

void word(int ent, int bone, float strength)
{
    (void)pour(ent, za::max(bone, -1), strength);
}

void limbWord(int ent, const glm::vec3& end, float strength)
{
    if (Jet* j = pour(ent, limbEndBone, strength); j && glm::distance(j->sent, end) > 0.01f)
    {
        j->sent  = end;
        j->model = nullptr; // (another limb with its number)
    }
}

// Each limb pouring: where its blood starts and the way it leaves, against its model's vertices as drawn.
void info_f()
{
    State&                st = scene.get();
    int                   n  = 0;
    za::Vector<glm::vec3> verts;
    for (Jet& j : st.jets)
    {
        glm::vec3       at, out;
        const entity_t* e = j.used && j.limb() ? seenNow(j.ent) : nullptr;
        if (!e || !limbEnd(j, at, out))
        {
            continue;
        }
        n++;
        const qmodel_t&   model = *ragdoll::ownModel(*e);
        const aliashdr_t* hdr   = anchor::quakeHeader(&model);
        verts.clear();
        if (!ragdoll::skinnedVertices(j.ent, verts, nullptr, true))
        {
            float m[16];
            render::drawnEntityMatrix(*e, e->scale ? e->scale : ENTSCALE_DEFAULT, m);
            for (int v = 0; v < hdr->numverts; v++)
            {
                const glm::vec3 p = anchor::posedVertex(*e, v, 0.f);
                verts.pushBack({m[0] * p.x + m[4] * p.y + m[8] * p.z + m[12],
                                m[1] * p.x + m[5] * p.y + m[9] * p.z + m[13],
                                m[2] * p.x + m[6] * p.y + m[10] * p.z + m[14]});
            }
        }
        float off = 1e30f, before = 0.f, beyond = 0.f;
        for (const glm::vec3& v : verts)
        {
            off               = za::min(off, glm::distance(v, at));
            const float along = glm::dot(v - at, out);
            before            = za::max(before, -along);
            beyond            = za::max(beyond, along);
        }
        const Point* first = j.count > 0 ? &j.pts[j.head] : nullptr;
        // (as it left: without what it has fallen since, and the limb's own motion)
        const glm::vec3 fell{0.f, 0.f, first ? za::max(100.f, sv_gravity.value) * first->age : 0.f};
        const glm::vec3 left = first ? first->vel + fell - j.bodyVel * limbInherit : glm::vec3{0.f};
        const float     went = glm::length(left);
        Con_Printf(
            "limb stream %d %s: strength %.2f, %d points, starts %.2f units off the limb, the limb %.1f behind it and "
            "%.1f before it, %.1f units/s, along the way out %.2f, lands %d\n",
            j.ent,
            model.name,
            j.strength,
            j.count,
            off,
            before,
            beyond,
            went,
            went > 1.f ? glm::dot(left / went, out) : 0.f,
            j.lands ? 1 : 0);
    }
    Con_Printf("limb streams: %d, all jets %.1f us a frame over %d frames\n",
               n,
               st.busyFrames ? st.busy * 1e6 / st.busyFrames : 0.0,
               st.busyFrames);
    st.busy       = 0.0;
    st.busyFrames = 0;
}

void draw()
{
    State&       st = scene.get();
    const double t0 = Sys_DoubleTime();
    for (const Jet& j : st.jets)
    {
        if (j.used)
        {
            draw(j);
        }
    }
    st.busy += Sys_DoubleTime() - t0;
}

void step(const WorldStep& frame)
{
    QVR_PROFILE("stump jets");
    State&       st  = scene.get();
    const double now = frame.now();
    const float  dt  = frame.seconds(0.1);
    const float  g   = za::max(100.f, sv_gravity.value);
    const double t0  = Sys_DoubleTime();
    bool         any = false;
    for (Jet& j : st.jets)
    {
        if (!j.used)
        {
            continue;
        }
        any = true;
        if (j.lastWord < 0.0 || j.lastWord > now)
        {
            j.lastWord = now;
        }
        glm::vec3  out{0.f, 0.f, 1.f};
        bool       neck    = false;
        const bool pouring = enabled() && now - j.lastWord < wordLasts &&
                             (j.limb() ? limbEnd(j, j.at, out) : stump(j, j.at, out, neck));
        if (pouring && dt > 0.f)
        {
            j.strength += (j.target - j.strength) * (1.f - za::exp(-dt * 30.f));
            if (j.hasLast)
            {
                glm::vec3   v = (j.at - j.lastAt) / dt;
                const float l = glm::length(v);
                v *= l > 400.f ? 400.f / l : 1.f;
                j.bodyVel += (v - j.bodyVel) * (1.f - za::exp(-dt * 8.f));
            }
            else
            {
                j.lastAt = j.at;
            }
            if (glm::distance(j.at, j.lastAt) > 24.f) // (a jump, not a motion)
            {
                j.lastAt    = j.at;
                j.restarted = true;
            }
            emit(st, j, out, neck, dt, g);
            j.lastAt  = j.at;
            j.hasLast = true;
        }
        for (int k = 0; k < j.count; k++)
        {
            Point&     p     = j.pts[(j.head - k + maxPoints) % maxPoints];
            const bool flies = p.age < p.life;
            p.age += dt;
            p.pos += p.vel * dt;
            p.vel.z -= g * dt;
            if (flies && p.age >= p.life && p.strength > 0.f)
            {
                landed(st, j, p);
            }
        }
        while (j.count > 0)
        {
            const Point& oldest = j.pts[(j.head - j.count + 1 + maxPoints) % maxPoints];
            if (oldest.age < oldest.life)
            {
                break;
            }
            j.count--;
        }
        if (j.count == 0 && now - j.lastWord >= wordLasts)
        {
            j.used = false;
        }
    }
    if (any)
    {
        st.busy += Sys_DoubleTime() - t0;
        st.busyFrames++;
    }
}

} // namespace qvr::stumpjet
