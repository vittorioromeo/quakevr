#include "vr_modelkeep.hpp"
#include "q_types.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "render.h"
#include "vr_scenario.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"

// questcrash: an entity drawn with a model slot that holds no model (Mod_ResetAll empties a slot at a campaign switch:
// no name, needload; Mod_ClearAll frees a brush model's data with its map) is not drawn: one that kept the pointer
// drew whatever the slot held next, and a brush model's freed textures crashed R_TextureAnimation (the Quest, after
// ~435 scene loads: the shoulder joins' cache, vr_shoulderjoin.cpp). vr_model_slot_test: scenes across a campaign
// switch and back, every drawn entity's model and its brush textures' chains checked.

namespace
{

struct SlotGuard
{
    int             skipped{0};     // entities not drawn (vr_model_keep_info)
    const qmodel_t* noted{nullptr}; // the last slot reported (once each)
    // vr_model_slot_test
    bool testing{false};
    int  step{0};       // the scene under way (scenes[step])
    bool placed{false}; // its things placed (scenario::active)
    int  frames{0};     // frames since, or since its start while loading (the give-up)
    int  entities{0}, stale{0}, badChains{0}, shoulders{0}; // this scene's, from the views' entity lists
    int  passed{0}, failed{0};
};
SlotGuard slotGuard; // seat-shared: the guard's counts and the test

void info_f()
{
    qvr::modelkeep::printInfo();
    if (Cmd_Argc() <= 1)
        Con_Printf("vr_model_keep: %d entities not drawn: their model slot empty (questcrash)\n", slotGuard.skipped);
}

// A scene, a campaign switch to the mission pack (its first map) and back: the switch empties the made models' slots
// (vr_shoulderjoin.cpp's joins: the crash), the next scene's new models take them.
constexpr const char* slotScenes[]   = {"sword_multi", "campaign_music", "sword_multi"};
constexpr int         SLOT_FRAMES    = 72;      // frames of each scene looked at, once placed (one second of play)
constexpr int         SLOT_GIVE_UP   = 72 * 90; // frames to wait for a scene's map and things (a safety net)
constexpr const char* SLOT_TEST_NAME = "vr_model_slot_test";

[[nodiscard]] bool within(const texture_t* t, const qmodel_t* m)
{
    for (int i = 0; i < m->numtextures; i++)
    {
        if (m->textures[i] == t)
        {
            return true;
        }
    }
    return false;
}

// A brush model's textures as drawn: each used one there, its animation's and alternates' chains inside the model's own.
[[nodiscard]] bool chainsOk(const qmodel_t* m)
{
    if (m->numtextures < 0 || (m->numtextures > 0 && !m->textures))
    {
        return false;
    }
    for (int j = 0; j < m->texofs[TEXTYPE_COUNT]; j++)
    {
        const int u = m->usedtextures[j];
        if (u < 0 || u >= m->numtextures || !m->textures[u])
        {
            return false;
        }
    }
    for (int i = 0; i < m->numtextures; i++)
    {
        const texture_t* t = m->textures[i];
        if (!t)
        {
            continue;
        }
        if (t->alternate_anims && !within(t->alternate_anims, m))
        {
            return false;
        }
        int n = 0;
        for (const texture_t* a = t->anim_next; a && a != t && n <= 100; a = a->anim_next, n++)
        {
            if (!within(a, m))
            {
                return false;
            }
        }
        if (n > 100)
        {
            return false;
        }
    }
    return true;
}

void slotCheck(bool ok, const char* what)
{
    if (ok)
    {
        slotGuard.passed++;
        return;
    }
    slotGuard.failed++;
    Con_Printf("%s: FAIL %s (scene %d %s)\n", SLOT_TEST_NAME, what, slotGuard.step + 1, slotScenes[slotGuard.step]);
}

void slotStartScene()
{
    slotGuard.placed   = false;
    slotGuard.frames   = 0;
    slotGuard.entities = slotGuard.stale = slotGuard.badChains = slotGuard.shoulders = 0;
    if (!qvr::scenario::start(slotScenes[slotGuard.step]))
    {
        slotCheck(false, "the scene did not start");
        slotGuard.frames = SLOT_GIVE_UP; // (the next frame moves on)
    }
}

void slotTest_f()
{
    const int skipped = slotGuard.skipped;
    slotGuard         = SlotGuard{};
    slotGuard.skipped = skipped;
    slotGuard.testing = true;
    Con_Printf("%s: %d scenes (a campaign switch and back), each drawn entity's model checked\n",
               SLOT_TEST_NAME,
               static_cast<int>(sizeof(slotScenes) / sizeof(slotScenes[0])));
    slotStartScene();
}

} // namespace

namespace qvr::modelkeep
{

void init()
{
    Cmd_AddCommand("vr_model_keep_info", info_f);
    Cmd_AddCommand("vr_model_slot_test", slotTest_f);
}

void testFrame()
{
    SlotGuard& g = slotGuard;
    if (!g.testing)
    {
        return;
    }
    g.frames++;
    if (!g.placed && scenario::active())
    {
        g.placed   = true;
        g.frames   = 0;
        g.entities = g.stale = g.badChains = g.shoulders = 0;
        return;
    }
    const bool gaveUp = !g.placed && g.frames >= SLOT_GIVE_UP;
    if (!gaveUp && !(g.placed && g.frames >= SLOT_FRAMES))
    {
        return;
    }
    if (gaveUp)
    {
        slotCheck(false, "timed out waiting for the scene");
    }
    else
    {
        Con_Printf(
            "%s: scene %d %s: %d entities drawn, %d with an empty slot, %d brush models with broken texture "
            "chains, %d shoulder joins\n",
            SLOT_TEST_NAME,
            g.step + 1,
            slotScenes[g.step],
            g.entities,
            g.stale,
            g.badChains,
            g.shoulders);
        slotCheck(g.entities > 0, "no entity drawn");
        slotCheck(g.stale == 0, "an entity drawn with an emptied or freed model slot");
        slotCheck(g.badChains == 0, "a brush model's textures or their chains outside the model");
        slotCheck(qvr::vr_body_shoulders.value == 0.f || g.shoulders > 0, "the shoulder joins not drawn with their model");
    }
    if (++g.step < static_cast<int>(sizeof(slotScenes) / sizeof(slotScenes[0])))
    {
        slotStartScene();
        return;
    }
    g.testing = false;
    scenario::stop();
    testkit::verdict(SLOT_TEST_NAME, g.passed, g.failed);
}

} // namespace qvr::modelkeep

extern "C" int VR_EntityModelStale(const entity_t* e)
{
    const qmodel_t* m     = e->model;
    const bool      stale = !m->name[0] || (m->type == mod_brush && m->needload);
    SlotGuard&      g     = slotGuard;
    if (stale)
    {
        g.skipped++;
        if (g.noted != m)
        {
            g.noted = m;
            Con_DPrintf("vr_model_keep: an entity's model slot is empty (%s): not drawn\n",
                        m->name[0] ? m->name : "no name");
        }
    }
    if (g.testing && g.placed)
    {
        g.entities++;
        if (stale)
        {
            g.stale++;
        }
        else if (m->type == mod_brush && !chainsOk(m))
        {
            g.badChains++;
        }
        const za::SizeT n = ZA_STRLEN(m->name);
        g.shoulders += n > 9 && !q_strcasecmp(m->name + n - 9, "#shoulder") ? 1 : 0;
    }
    return stale ? 1 : 0;
}
