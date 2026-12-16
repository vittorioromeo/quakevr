// Shared by rigid body simulation and prop previews. No physics world or player required.
#include "vr_ragdoll_settings.hpp"
#include "vr_ad_monsters.hpp"
#include "vr_monstervalues.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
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
    const char*                                             head;
    za::Array<cvar_t*, static_cast<za::SizeT>(Tune::Count)> own;
};

// The global values the classes' own fall back to (their values: the settings' and the tuning constants' alike).
const za::Array<const float*, static_cast<za::SizeT>(Tune::Count)>
    ragdollGlobals{&vr_ragdoll_start.value,
                   &vr_ragdoll_mass.value,
                   &vr_ragdoll_friction.value,
                   &vr_ragdoll_joint_friction.value,
                   &vr_ragdoll_joint_stiffness.value,
                   &vr_ragdoll_limits.value,
                   &vr_ragdoll_damping.value,
                   &vr_ragdoll_blast.value,
                   &vr_ragdoll_inherit.value};

const RagdollClass ragdollClasses[] = {
    {"monster_army",
     "progs/h_guard.mdl",
     {&vr_ragdoll_army_start,
      &vr_ragdoll_army_mass,
      &vr_ragdoll_army_friction,
      &vr_ragdoll_army_joint_friction,
      &vr_ragdoll_army_joint_stiffness,
      &vr_ragdoll_army_limits,
      &vr_ragdoll_army_damping,
      &vr_ragdoll_army_blast,
      &vr_ragdoll_army_inherit}},
    {"monster_knight",
     "progs/h_knight.mdl",
     {&vr_ragdoll_knight_start,
      &vr_ragdoll_knight_mass,
      &vr_ragdoll_knight_friction,
      &vr_ragdoll_knight_joint_friction,
      &vr_ragdoll_knight_joint_stiffness,
      &vr_ragdoll_knight_limits,
      &vr_ragdoll_knight_damping,
      &vr_ragdoll_knight_blast,
      &vr_ragdoll_knight_inherit}},
    {"monster_ogre",
     "progs/h_ogre.mdl",
     {&vr_ragdoll_ogre_start,
      &vr_ragdoll_ogre_mass,
      &vr_ragdoll_ogre_friction,
      &vr_ragdoll_ogre_joint_friction,
      &vr_ragdoll_ogre_joint_stiffness,
      &vr_ragdoll_ogre_limits,
      &vr_ragdoll_ogre_damping,
      &vr_ragdoll_ogre_blast,
      &vr_ragdoll_ogre_inherit}},
    {"monster_ogre_marksman",
     "progs/h_ogre.mdl",
     {&vr_ragdoll_ogre_start,
      &vr_ragdoll_ogre_mass,
      &vr_ragdoll_ogre_friction,
      &vr_ragdoll_ogre_joint_friction,
      &vr_ragdoll_ogre_joint_stiffness,
      &vr_ragdoll_ogre_limits,
      &vr_ragdoll_ogre_damping,
      &vr_ragdoll_ogre_blast,
      &vr_ragdoll_ogre_inherit}},
    {"monster_enforcer",
     "progs/h_mega.mdl",
     {&vr_ragdoll_enforcer_start,
      &vr_ragdoll_enforcer_mass,
      &vr_ragdoll_enforcer_friction,
      &vr_ragdoll_enforcer_joint_friction,
      &vr_ragdoll_enforcer_joint_stiffness,
      &vr_ragdoll_enforcer_limits,
      &vr_ragdoll_enforcer_damping,
      &vr_ragdoll_enforcer_blast,
      &vr_ragdoll_enforcer_inherit}},
    {"monster_hell_knight",
     "progs/h_hellkn.mdl",
     {&vr_ragdoll_hknight_start,
      &vr_ragdoll_hknight_mass,
      &vr_ragdoll_hknight_friction,
      &vr_ragdoll_hknight_joint_friction,
      &vr_ragdoll_hknight_joint_stiffness,
      &vr_ragdoll_hknight_limits,
      &vr_ragdoll_hknight_damping,
      &vr_ragdoll_hknight_blast,
      &vr_ragdoll_hknight_inherit}},
    {"monster_dog",
     "progs/h_dog.mdl",
     {&vr_ragdoll_dog_start,
      &vr_ragdoll_dog_mass,
      &vr_ragdoll_dog_friction,
      &vr_ragdoll_dog_joint_friction,
      &vr_ragdoll_dog_joint_stiffness,
      &vr_ragdoll_dog_limits,
      &vr_ragdoll_dog_damping,
      &vr_ragdoll_dog_blast,
      &vr_ragdoll_dog_inherit}},
    {"monster_wizard",
     "progs/h_wizard.mdl",
     {&vr_ragdoll_wizard_start,
      &vr_ragdoll_wizard_mass,
      &vr_ragdoll_wizard_friction,
      &vr_ragdoll_wizard_joint_friction,
      &vr_ragdoll_wizard_joint_stiffness,
      &vr_ragdoll_wizard_limits,
      &vr_ragdoll_wizard_damping,
      &vr_ragdoll_wizard_blast,
      &vr_ragdoll_wizard_inherit}},
    {"monster_zombie",
     "progs/h_zombie.mdl",
     {&vr_ragdoll_zombie_start,
      &vr_ragdoll_zombie_mass,
      &vr_ragdoll_zombie_friction,
      &vr_ragdoll_zombie_joint_friction,
      &vr_ragdoll_zombie_joint_stiffness,
      &vr_ragdoll_zombie_limits,
      &vr_ragdoll_zombie_damping,
      &vr_ragdoll_zombie_blast,
      &vr_ragdoll_zombie_inherit}},
    {"monster_demon1",
     "progs/h_demon.mdl",
     {&vr_ragdoll_demon_start,
      &vr_ragdoll_demon_mass,
      &vr_ragdoll_demon_friction,
      &vr_ragdoll_demon_joint_friction,
      &vr_ragdoll_demon_joint_stiffness,
      &vr_ragdoll_demon_limits,
      &vr_ragdoll_demon_damping,
      &vr_ragdoll_demon_blast,
      &vr_ragdoll_demon_inherit}},
    {"monster_shambler",
     "progs/h_shams.mdl",
     {&vr_ragdoll_shambler_start,
      &vr_ragdoll_shambler_mass,
      &vr_ragdoll_shambler_friction,
      &vr_ragdoll_shambler_joint_friction,
      &vr_ragdoll_shambler_joint_stiffness,
      &vr_ragdoll_shambler_limits,
      &vr_ragdoll_shambler_damping,
      &vr_ragdoll_shambler_blast,
      &vr_ragdoll_shambler_inherit}},
    {"monster_gremlin",
     "progs/h_grem.mdl",
     {&vr_ragdoll_gremlin_start,
      &vr_ragdoll_gremlin_mass,
      &vr_ragdoll_gremlin_friction,
      &vr_ragdoll_gremlin_joint_friction,
      &vr_ragdoll_gremlin_joint_stiffness,
      &vr_ragdoll_gremlin_limits,
      &vr_ragdoll_gremlin_damping,
      &vr_ragdoll_gremlin_blast,
      &vr_ragdoll_gremlin_inherit}},
    // Dawn of the Machine's ranged knight (QC vr_mg3_rknight.qc): a death knight's build, the death knight's settings.
    {"monster_ranged_knight",
     "progs/h_hellkn.mdl",
     {&vr_ragdoll_hknight_start,
      &vr_ragdoll_hknight_mass,
      &vr_ragdoll_hknight_friction,
      &vr_ragdoll_hknight_joint_friction,
      &vr_ragdoll_hknight_joint_stiffness,
      &vr_ragdoll_hknight_limits,
      &vr_ragdoll_hknight_damping,
      &vr_ragdoll_hknight_blast,
      &vr_ragdoll_hknight_inherit}},
    {"monster_mummy",
     nullptr,
     {&vr_ragdoll_mummy_start,
      &vr_ragdoll_mummy_mass,
      &vr_ragdoll_mummy_friction,
      &vr_ragdoll_mummy_joint_friction,
      &vr_ragdoll_mummy_joint_stiffness,
      &vr_ragdoll_mummy_limits,
      &vr_ragdoll_mummy_damping,
      &vr_ragdoll_mummy_blast,
      &vr_ragdoll_mummy_inherit}},
    {"monster_shalrath",
     "progs/h_shal.mdl",
     {&vr_ragdoll_vore_start,
      &vr_ragdoll_vore_mass,
      &vr_ragdoll_vore_friction,
      &vr_ragdoll_vore_joint_friction,
      &vr_ragdoll_vore_joint_stiffness,
      &vr_ragdoll_vore_limits,
      &vr_ragdoll_vore_damping,
      &vr_ragdoll_vore_blast,
      &vr_ragdoll_vore_inherit}},
    // Dawn of the Machine's super shambler: the shambler's settings (Ragdoll Settings > Shambler) and head gib.
    {"monster_super_shambler",
     "progs/h_shams.mdl",
     {&vr_ragdoll_shambler_start,
      &vr_ragdoll_shambler_mass,
      &vr_ragdoll_shambler_friction,
      &vr_ragdoll_shambler_joint_friction,
      &vr_ragdoll_shambler_joint_stiffness,
      &vr_ragdoll_shambler_limits,
      &vr_ragdoll_shambler_damping,
      &vr_ragdoll_shambler_blast,
      &vr_ragdoll_shambler_inherit}},
    {"monster_scourge",
     "progs/h_scourg.mdl",
     {&vr_ragdoll_centroid_start,
      &vr_ragdoll_centroid_mass,
      &vr_ragdoll_centroid_friction,
      &vr_ragdoll_centroid_joint_friction,
      &vr_ragdoll_centroid_joint_stiffness,
      &vr_ragdoll_centroid_limits,
      &vr_ragdoll_centroid_damping,
      &vr_ragdoll_centroid_blast,
      &vr_ragdoll_centroid_inherit}},
};

} // namespace

float detail::classSetting(const char* name, Tune t)
{
    const auto  i         = static_cast<za::SizeT>(t);
    const char* classname = ad::vrClass(name); // AD support: AD's monsters as their nearest class
    for (const RagdollClass& c : ragdollClasses)
    {
        if (!ZA_STRCMP(classname, c.classname) && c.own[i]->value >= 0.f)
        {
            return c.own[i]->value;
        }
    }
    return *ragdollGlobals[i];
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
    const auto  i    = static_cast<za::SizeT>(Tune::Mass);
    const float mass = za::max(c->own[i]->value >= 0.f ? c->own[i]->value : *ragdollGlobals[i], 1.f);
    return za::max(mass * headShare * scale, 0.05f);
}


} // namespace qvr::box3d
