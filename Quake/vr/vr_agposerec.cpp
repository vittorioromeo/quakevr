// vr_agposerec.cpp -- the armed humanoids' pose builtins recorded (vr_agposerec.hpp).

#include "vr_agposerec.hpp"
#include "vr_diskcache.hpp"
#include "q_defs.h"
#include "progs.h"
#include "console.h"

namespace qvr::agposerec
{
namespace
{

constexpr za::U64 fnvStart = 14695981039346656037ull;

struct Recorder
{
    bool   on{false};
    Counts counts{};
};
Recorder rec; // seat-shared: the server's builtins (one server), a test aid

void fold(const void* p, za::SizeT n)
{
    rec.counts.hash = diskcache::fnv(rec.counts.hash, p, n);
}

} // namespace

bool on()
{
    return rec.on;
}

void start()
{
    rec.counts      = Counts{};
    rec.counts.hash = fnvStart;
    rec.on          = true;
}

void stop()
{
    rec.on = false;
}

const Counts& counts()
{
    return rec.counts;
}

void agpose(edict_t* g, edict_t* p, int source, int klass, float answer)
{
    Counts& c = rec.counts;
    c.agpose++;
    c.agposeDone += answer != 0.f ? 1 : 0;
    if (source >= 0 && source < Sources && klass >= 0 && klass < classes)
    {
        c.bySource[source][klass]++;
    }
    // (the question: whose pose and its place; the answer: the prop's place and angles as posed, its left one's)
    const int nums[2] = {NUM_FOR_EDICT(g), p ? NUM_FOR_EDICT(p) : 0};
    fold(nums, sizeof nums);
    fold(&answer, sizeof answer);
    fold(g->v.origin, sizeof g->v.origin);
    fold(g->v.angles, sizeof g->v.angles);
    fold(&g->v.frame, sizeof g->v.frame);
    if (p)
    {
        fold(p->v.origin, sizeof p->v.origin);
        fold(p->v.angles, sizeof p->v.angles);
        fold(p->v.v_angle, sizeof p->v.v_angle);
    }
}

void disarmhull(edict_t* e, int what, const glm::vec3& a, const glm::vec3& b, float grow, const float* answer)
{
    Counts& c = rec.counts;
    c.disarmhull++;
    c.disarmhullMet += answer[2] != 0.f ? 1 : 0;
    c.byWhat[what == 0 ? 0 : (what == 1 || what == 2) ? 1 : (what >= 30 && what <= 32) ? 2 : 3]++;
    const int num = e ? NUM_FOR_EDICT(e) : -1;
    fold(&num, sizeof num);
    fold(&what, sizeof what);
    fold(&a, sizeof a);
    fold(&b, sizeof b);
    fold(&grow, sizeof grow);
    fold(answer, 3 * sizeof(float));
}

void print(const char* label)
{
    const Counts& c = rec.counts;
    static constexpr const char* sourceNames[Sources] = {"dead", "knockdown", "pickup", "tugged", "act", "aim", "run", "idle"};
    Con_Printf("agposerec %s: agpose %d (%d posed), disarmhull %d (%d met; path %d, hand %d, box %d, other %d), digest %016llx\n",
               label,
               c.agpose,
               c.agposeDone,
               c.disarmhull,
               c.disarmhullMet,
               c.byWhat[0],
               c.byWhat[1],
               c.byWhat[2],
               c.byWhat[3],
               static_cast<unsigned long long>(c.hash));
    for (int s = 0; s < Sources; s++)
    {
        Con_Printf("agposerec %s: %-9s fists %d, melee %d, gun %d\n",
                   label,
                   sourceNames[s],
                   c.bySource[s][0],
                   c.bySource[s][1],
                   c.bySource[s][2]);
    }
}

} // namespace qvr::agposerec
