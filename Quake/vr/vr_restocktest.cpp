// vr_restocktest.cpp -- vr_restock_test (vr_restocktest.hpp; his words 2026-12-01, words_1201t 14: "there were hundreds of
// swords on the table. Something is spawining them continuously ... regardless the swords should not spawn forever").
// The cause: weapon_dagger spawned with no flags (a knight's sword: the conversion read a stale OFS_RETURN), so the
// dagger restock never saw its dagger and made one every 6 seconds (QC VR_Restock_Put, now also bounded by its pile).
//
// The test lets the game run `seconds` of game time (default 60: ten of vrtutorial's 6-second restocks), counted by the
// server's clock (fast mode: no wall-clock wait), counting what lies near each func_vr_restock half way and at the end:
// none more at the end than half way (or than its `count`: stocked, then left alone), and a weapon's (lying as a thrown
// weapon) one at least and at most its `count` (its own recognised, as the dagger's was not).

#include "vr_restocktest.hpp"

#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Container/Vector.hpp"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"

namespace qvr::restocktest
{
namespace
{

constexpr const char* testName = "restock_test";

struct RestocktestTest
{
    bool            on{false};
    double          until{0.0};
    double          half{0.0};
    bool            halfDone{false};
    za::Vector<int> halfCounts; // by the restocks' order
    testkit::Tally  tally;
};
RestocktestTest test; // seat-shared: the server's map

[[nodiscard]] const char* stringField(edict_t* e, const char* name)
{
    const eval_t* v = GetEdictFieldValueByName(e, name);
    return v ? PR_GetString(v->string) : "";
}

[[nodiscard]] float floatField(edict_t* e, const char* name)
{
    const eval_t* v = GetEdictFieldValueByName(e, name);
    return v ? v->_float : 0.f;
}

[[nodiscard]] bool named(const char* a, const char* b)
{
    return !q_strcasecmp(a, b);
}

// The things of restock `r`'s class (a weapon's: its class or any thrown weapon; a debris piece's: rocks and bricks)
// within its distance, as QC VR_Restock_Near measures (the middle of the box).
[[nodiscard]] int near(edict_t* r, const char* contents, float distance)
{
    const bool weapon = !q_strncasecmp(contents, "weapon_", 7);
    const bool debris = named(contents, "vr_debris_piece");
    int        n      = 0;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || e == r || !e->v.modelindex)
        {
            continue;
        }
        const char* classname = PR_GetString(e->v.classname);
        const bool  kind      = weapon   ? named(classname, "thrown_weapon") || named(classname, contents)
                                : debris ? named(classname, "vr_rock") || named(classname, "vr_brick")
                                         : named(classname, contents);
        if (!kind)
        {
            continue;
        }
        vec3_t mid, d;
        for (int k = 0; k < 3; k++)
        {
            mid[k] = (e->v.absmin[k] + e->v.absmax[k]) * 0.5f;
            d[k]   = mid[k] - r->v.origin[k];
        }
        n += VectorLength(d) <= distance ? 1 : 0;
    }
    return n;
}

void end()
{
    test.on = false;
    test.tally.verdict(testName);
}

void restocktestTest_f()
{
    test = RestocktestTest{};
    if (!sv.active)
    {
        test.tally.check(false, testName, "no map running");
        end();
        return;
    }
    const double seconds = Cmd_Argc() > 1 ? q_max(Q_atof(Cmd_Argv(1)), 2.0) : 60.0;
    test.until           = sv.qcvm.time + seconds;
    test.half            = sv.qcvm.time + seconds * 0.5;
    test.on              = true;
    Con_Printf("%s: started (%.0f s of game time)\n", testName, seconds);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_restock_test", restocktestTest_f);
}

void frame()
{
    if (!test.on)
    {
        return;
    }
    if (!sv.active)
    {
        test.tally.check(false, testName, "the map ended before the check");
        end();
        return;
    }
    const bool atHalf = !test.halfDone && sv.qcvm.time >= test.half;
    if (!atHalf && sv.qcvm.time < test.until)
    {
        return;
    }
    const progs::ServerVm vm;
    int                   restocks = 0;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* r = EDICT_NUM(i);
        if (r->free || !named(PR_GetString(r->v.classname), "func_vr_restock"))
        {
            continue;
        }
        restocks++;
        const char* contents = stringField(r, "contents");
        const int   count    = q_max(static_cast<int>(floatField(r, "count")), 1);
        const float distance = floatField(r, "distance");
        const float wait     = floatField(r, "wait");
        const int   n        = near(r, contents, distance);
        if (atHalf)
        {
            test.halfCounts.pushBack(n);
            continue;
        }
        const int    half = restocks - 1 < static_cast<int>(test.halfCounts.size()) ? test.halfCounts[restocks - 1] : 0;
        const float* o    = r->v.origin;
        test.tally
            .check(n <= q_max(half, count),
                   testName,
                   va("%s at %.0f %.0f %.0f: %d near, %d half way (count %d): still made", contents, o[0], o[1], o[2], n, half, count));
        // (A weapon's own seen and kept to its count: the dagger's flags. One that only makes when used needs none.)
        if (wait > 0.f && !q_strncasecmp(contents, "weapon_", 7))
        {
            test.tally.check(n >= 1 && n <= count,
                             testName,
                             va("%s at %.0f %.0f %.0f: %d near, of %d", contents, o[0], o[1], o[2], n, count));
        }
        Con_DPrintf("%s: %s at %.0f %.0f %.0f: %d near (of %d)\n",
                    testName,
                    contents,
                    r->v.origin[0],
                    r->v.origin[1],
                    r->v.origin[2],
                    n,
                    count);
    }
    if (atHalf)
    {
        test.halfDone = true;
        return;
    }
    test.tally.check(restocks > 0 && restocks == static_cast<int>(test.halfCounts.size()),
                     testName,
                     va("the map's restocks: %d (%d half way)", restocks, static_cast<int>(test.halfCounts.size())));
    end();
}

} // namespace qvr::restocktest
