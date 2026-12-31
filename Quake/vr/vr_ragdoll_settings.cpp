// Shared by rigid body simulation and prop previews. No physics world or player required.
#include "vr_ragdoll_settings.hpp"
#include "vr_ad_monsters.hpp"
#include "vr_monstervalues.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::box3d
{
using namespace detail;
namespace
{
struct RagdollClass
{
    const char* classname;
    // The head its QC throws (ThrowHead): its prop's Mass -1 weighs what this class's head cut off its ragdoll does
    // (headPropMass). The mummy's is the zombie's model, weighed as the zombie's.
    const char*   head;
    const cvar_t& mass; // kg; negative: vr_ragdoll_mass
};

const RagdollClass ragdollClasses[] = {
    {"monster_army", "progs/h_guard.mdl", vr_ragdoll_army_mass},
    {"monster_knight", "progs/h_knight.mdl", vr_ragdoll_knight_mass},
    {"monster_ogre", "progs/h_ogre.mdl", vr_ragdoll_ogre_mass},
    {"monster_ogre_marksman", "progs/h_ogre.mdl", vr_ragdoll_ogre_mass},
    {"monster_enforcer", "progs/h_mega.mdl", vr_ragdoll_enforcer_mass},
    {"monster_hell_knight", "progs/h_hellkn.mdl", vr_ragdoll_hknight_mass},
    {"monster_dog", "progs/h_dog.mdl", vr_ragdoll_dog_mass},
    {"monster_wizard", "progs/h_wizard.mdl", vr_ragdoll_wizard_mass},
    {"monster_zombie", "progs/h_zombie.mdl", vr_ragdoll_zombie_mass},
    {"monster_demon1", "progs/h_demon.mdl", vr_ragdoll_demon_mass},
    {"monster_shambler", "progs/h_shams.mdl", vr_ragdoll_shambler_mass},
    {"monster_gremlin", "progs/h_grem.mdl", vr_ragdoll_gremlin_mass},
    // Dawn of the Machine's ranged knight (QC vr_mg3_rknight.qc): a death knight's build, the death knight's mass.
    {"monster_ranged_knight", "progs/h_hellkn.mdl", vr_ragdoll_hknight_mass},
    {"monster_mummy", nullptr, vr_ragdoll_mummy_mass},
    {"monster_shalrath", "progs/h_shal.mdl", vr_ragdoll_vore_mass},
    // Dawn of the Machine's super shambler: the shambler's mass and head gib.
    {"monster_super_shambler", "progs/h_shams.mdl", vr_ragdoll_shambler_mass},
    {"monster_scourge", "progs/h_scourg.mdl", vr_ragdoll_centroid_mass},
};

[[nodiscard]] float massOf(const RagdollClass* c)
{
    return za::max(c && c->mass.value >= 0.f ? c->mass.value : vr_ragdoll_mass.value, 1.f);
}
} // namespace

float detail::classMass(const char* name)
{
    const char* classname = ad::vrClass(name); // AD support: AD's monsters as their nearest class
    for (const RagdollClass& c : ragdollClasses)
    {
        if (!ZA_STRCMP(classname, c.classname))
        {
            return massOf(&c);
        }
    }
    return massOf(nullptr);
}
namespace
{
[[nodiscard]] const RagdollClass* headClass(const char* model)
{
    for (const RagdollClass& c : ragdollClasses)
    {
        if (model && c.head && !ZA_STRCMP(model, c.head))
        {
            return &c;
        }
    }
    // AD support: AD's heads, as their monster's nearest class (h_dknight.mdl the death knight's, monster_hell_knight)
    if (const char* classname = ad::headVrClass(model))
    {
        for (const RagdollClass& c : ragdollClasses)
        {
            if (!ZA_STRCMP(classname, c.classname))
            {
                return &c;
            }
        }
    }
    return nullptr;
}
} // namespace

bool monsterHead(const char* model)
{
    return headClass(model) != nullptr;
}

float headPropMass(const char* model)
{
    // As a head cut off its ragdoll (limbPiece, then the QC's VR_Limb_SetMass): the class's mass times the head's
    // share (every rig's head and jaw: headShare) times vr_limbs_mass_scale (at least 0.05: its 0, the pieces weighed
    // by their volume as before, retired in round 23).
    const RagdollClass* c     = headClass(model);
    const float         scale = za::max(vr_limbs_mass_scale.value, 0.05f);
    if (!c)
    {
        return 0.f;
    }
    return za::max(massOf(c) * headShare * scale, 0.05f);
}


} // namespace qvr::box3d
