// vr_gorepresets.cpp -- the Gore preset (vr_gorepresets.hpp).

#include "vr_gorepresets.hpp"
#include "cvar_type.h"
#include "cvars/vr_cvars_decap.hpp"
#include "cvars/vr_cvars_blood.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_smallgibs.hpp"
#include "vr_bloodstream.hpp"
#include "vr_decals.hpp"
#include <glm/vec3.hpp>
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "vr_gore.hpp"
#include "vr_particles.hpp"
#include "vr_presets.hpp"
#include "vr_testkit.hpp"


namespace qvr::gorepresets
{
namespace
{

[[nodiscard]] int differing(int choice, bool print)
{
    return kind().differing(choice - choiceFull, print);
}

void onChoice(cvar_t* var)
{
    if (applyingChoice())
    {
        return;
    }
    const int choice = static_cast<int>(var->value);
    if (choice >= choiceFull && choice <= choiceOff)
    {
        apply(choice);
    }
}

void statusCmd()
{
    kind().printStatus();
}

// vr_gore_preset_test: the preset sets its rows and shows Custom after a change by hand; Minimal's hit still bleeds a
// little and leaves no stain; Off bleeds not at all. Needs a map (a world to mark).
void testCmd()
{
    testkit::Tally        t;
    constexpr const char* name = "gorepreset";
    if (!cl.worldmodel || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        Con_Printf("gorepreset: needs a map\n");
        testkit::verdict(name, 0, 1);
        return;
    }
    const entity_t& pl = cl_entities[cl.viewentity];
    const glm::vec3 dir{1.f, 0.f, 0.f};
    const glm::vec3 org{pl.origin[0] + 48.f, pl.origin[1], pl.origin[2]};
    kind().useTestFile(true); // (the player's own My Settings untouched)

    // Minimal: every row at its value, and the choice shown.
    Cvar_SetValue("vr_gore_preset", static_cast<float>(choiceMinimal));
    t.check(differing(choiceMinimal, false) == 0, name, "Minimal sets every row");
    t.check(matching() == choiceMinimal, name, "Minimal matches");
    // Changed by hand: Custom.
    Cvar_SetValue("vr_gore_spray", 1.f);
    t.check(matching() == choiceCustom, name, "a change by hand shows Custom");
    sync();
    t.check(vr_gore_preset.value == 0.f, name, "the choice shown reads Custom");
    Cvar_SetValue("vr_gore_preset", static_cast<float>(choiceMinimal));

    // A shot: Minimal bleeds a little, and leaves no stain or stream.
    decals::clear();
    const int   stainsBefore = decals::liveCount();
    const float tallyBefore  = vr_blood_tally.value;
    (void)particles::spawn(org, dir, particles::Preset::Blood, 20);
    const float minimalBlood = vr_blood_tally.value - tallyBefore;
    (void)gore::event(org, dir, gore::EventHit, 40);
    (void)gore::event(org, dir, gore::EventBurst, 20);
    (void)gore::event(org, dir, gore::EventCorpse, 0);
    const int afterEvents = decals::liveCount(); // (the gore events: sprays, pools, runs; none at vr_gore 0)
    decals::fromEffect(org, dir, particles::Preset::Blood, 20); // (the hit's own small splats: kept)
    Con_Printf("gorepreset: Minimal: %.0f blood particles, stains %d -> %d -> %d, vr_gore_streams %.0f\n",
               minimalBlood,
               stainsBefore,
               afterEvents,
               decals::liveCount(),
               vr_gore_streams.value);
    t.check(minimalBlood > 0.f, name, "Minimal: a hit still bleeds");
    t.check(afterEvents == stainsBefore && decals::liveCount() - stainsBefore <= 2,
            name,
            "Minimal: no blood stain, only the hit's small splats");
    t.check(vr_gore_streams.value == 0.f && bloodstream::ownStreams() == 0, name, "Minimal: no blood stream");
    t.check(vr_smallgibs.value == 0.f && vr_smallgibs_brains.value == 0.f && vr_decap.value == 0.f && vr_limbs.value == 0.f,
            name,
            "Minimal: no small gibs, brain chunks, beheading or limbs");
    t.check(vr_gore_dents.value == 0.f, name, "Minimal: no model dents");

    // Full: back to the defaults, and a hit bleeds in full.
    Cvar_SetValue("vr_gore_preset", static_cast<float>(choiceFull));
    t.check(matching() == choiceFull, name, "Full matches the defaults");
    const float fullBefore = vr_blood_tally.value;
    (void)particles::spawn(org, dir, particles::Preset::Blood, 20);
    const float fullBlood = vr_blood_tally.value - fullBefore;
    t.check(fullBlood > minimalBlood, name, "Full bleeds more than Minimal");
    t.check(vr_gore_dents.value != 0.f, name, "Full: model dents on");

    // Off: no blood at all.
    Cvar_SetValue("vr_gore_preset", static_cast<float>(choiceOff));
    t.check(matching() == choiceOff, name, "Off matches");
    const float offBefore = vr_blood_tally.value;
    (void)particles::spawn(org, dir, particles::Preset::Blood, 20);
    t.check(vr_blood_tally.value == offBefore, name, "Off: no blood at all");
    t.check(vr_gore_dents.value == 0.f, name, "Off: no model dents");
    Con_Printf("gorepreset: blood particles: Full %.0f, Minimal %.0f, Off %.0f\n",
               fullBlood,
               minimalBlood,
               vr_blood_tally.value - offBefore);

    Cvar_SetValue("vr_gore_preset", static_cast<float>(choiceFull)); // (as shipped again)
    kind().useTestFile(false);
    t.verdict(name);
}

} // namespace

void init()
{
    Cvar_SetCallback(&vr_gore_preset, onChoice);
    Cmd_AddCommand("vr_gore_preset_status", statusCmd);
    Cmd_AddCommand("vr_gore_preset_test", testCmd);
}

} // namespace qvr::gorepresets
