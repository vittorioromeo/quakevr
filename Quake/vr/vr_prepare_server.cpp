#include "vr_prepare_hosted.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "common.h"
#include "zone.h"
#include "server.h"
#include "gl_model.h"
#include "vr_hull.hpp"
#include "vr_hull_internal.hpp"
#include "vr_box3d.hpp"
#include "vr_nav.hpp"
#include "vr_limbmodel.hpp"
#include "vr_progs.hpp"
#include "vr_ragdoll.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "vr_api_progs.h"
#include "vr_api_content.h"
namespace qvr::prepare
{
namespace
{
void writeAllTrees()
{
    hull::setWriteEveryTree(true);
}
void finishMap()
{
    hull::finishLoads(false);
    nav::finishBuilds();
}
bool finishHulls(char (&key)[24])
{
    hull::finishLoads(false); // deferred world trees must be written before we enumerate the warm files

    if (!sv.active || !sv.worldmodel || sv.worldmodel->type != mod_brush)
        return false;
    q_snprintf(key, sizeof(key), "%016llx", static_cast<unsigned long long>(hull::detail::keyOf(sv.worldmodel)));
    return true;
}
Precached precache(const za::Vector<za::String>& names, bool all)
{
    Precached  p;
    const auto has = [](const char* name)
    {
        for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
        {
            if (!ZA_STRCMP(sv.model_precache[i], name))
            {
                return true;
            }
        }
        return false;
    };
    for (const za::String& name : names)
    {
        if (!has(name.cStr()))
        {
            // (sv.model_precache keeps the pointer: the map's hunk holds the name, as a QC string would)
            (void)VR_LatePrecacheModel(Hunk_Strdup(name.cStr(), "vr_prepare_models"));
            p.models++;
        }
    }
    // The whole limbs of every monster's model (vr_limbs_prebuild's, for each kind a map spawns): each a ragdoll rig's
    // limb joint that is not the head's.
    if (vr_limbs.value)
    {
        za::Vector<qmodel_t*> rigged;
        for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
        {
            qmodel_t* model = sv.models[i];
            // (a game folder's: its own models' limbs only)
            const bool named = all || za::findIf(names.begin(), names.end(), [i](const za::String& n) {
                return !q_strcasecmp(n.cStr(), sv.model_precache[i]);
            }) != names.end();
            if (model && named && model->type == mod_alias && !ZA_STRCHR(sv.model_precache[i], '#') &&
                ragdoll::eligible(model))
            {
                rigged.pushBack(model);
            }
        }
        ragdoll::warmRigs(rigged.data(), static_cast<int>(rigged.size()));
        for (qmodel_t* model : rigged)
        {
            const ragdoll::Rig* rig = ragdoll::rigFor(model);
            if (!rig)
            {
                continue;
            }
            const za::U32 head = ragdoll::headBones(*rig);
            for (int bone = 0; bone < rig->numBones && bone < 32; bone++)
            {
                if (ragdoll::limbJoint(*rig, bone) && (bone == rig->head || !(head & (1u << bone))) &&
                    limbmodel::available(model->name, bone))
                {
                    const char* limb = limbmodel::keptName(model->name, bone, 0);
                    if (!has(limb))
                    {
                        (void)VR_LatePrecacheModel(limb);
                        p.limbs++;
                    }
                }
            }
        }
    }
    return p;
}
// Every weapon model the game has precached and its convex pieces cut (or read) and written: a map precaches most of
// them, the game lists the rest (VR_GunPrep_Model). Those whose file is not there are passed over.
void prepareGuns()
{
    const progs::ServerVm vm;
    const func_t          count   = progs::findFunction("VR_GunPrep_Count");
    const func_t          modelOf = progs::findFunction("VR_GunPrep_Model");
    if (!count || !modelOf)
    {
        return;
    }
    PR_ExecuteProgram(count);
    const int n = static_cast<int>(G_FLOAT(OFS_RETURN));
    for (int k = 0; k < n; k++)
    {
        G_FLOAT(OFS_PARM0) = static_cast<float>(k);
        PR_ExecuteProgram(modelOf);
        char name[MAX_QPATH]; // (a copy: the string does not outlive the next call)
        q_strlcpy(name, PR_GetString(G_INT(OFS_RETURN)), sizeof(name));
        char file[MAX_QPATH];
        q_strlcpy(file, name, sizeof(file));
        if (char* made = ZA_STRCHR(file, '#')) // (a model made from another's: that one's file)
        {
            *made = 0;
        }
        if (file[0] && COM_FileExists(file, nullptr))
        {
            (void)VR_LatePrecacheModel(Hunk_Strdup(name, "vr_prepare_guns"));
        }
    }
    box3d::finishGuns();
}
} // namespace
void registerCacheJobs()
{
    static constexpr CacheJobs jobs{writeAllTrees, finishMap, finishHulls, prepareGuns, box3d::gunPiecesCount, precache};
    attach(jobs);
}
} // namespace qvr::prepare
