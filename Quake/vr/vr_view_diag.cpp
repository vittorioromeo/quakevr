#include "vr_pose_hosts.hpp"
// vr_view_diag.cpp -- the view's debug and test commands: model reload, grasp dump, bench and sweep, the ragdoll hand
// probe, hotspot fit and checks, anchorWhere, the posing checks, dumpView.
// Split from vr_view.cpp (a pure move); what they share is in vr_view_internal.hpp.

#include "vr_local_events.hpp"
#include "vr_svstatus.hpp"
#include "vr_seat_observations.hpp"
#include "vr_view_observations.hpp"
#include "q_types.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_defs.h"
#include <stdio.h>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Replace.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "vr_engine_render.hpp"
#include "vr_anchor.hpp"
#include "vr_avatar.hpp"
#include "vr_backend.hpp"
#include "vr_body.hpp"
#include "vr_bodyblood.hpp"
#include "vr_flashlight.hpp"
#include "vr_grasp.hpp"
#include "vr_handrig.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_holsterzones.hpp"
#include "vr_jobs.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_modelcollide.hpp"
#include "vr_move.hpp"
#include "vr_posing.hpp"
#include "vr_pouchitems.hpp"
#include "vr_protocol.hpp"
#include "vr_render.hpp"
#include "vr_selfcollide.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapon_geometry.hpp"
#include "tunables/vr_tunables_misc_r.hpp"
#include "vr_weapons.hpp"
#include "vr_view_internal.hpp"
#include "vr_testkit.hpp"
#include "vr_held_place.hpp"
#include "vr_admelee.hpp"
#include "vr_attach.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_geom.hpp"
#include "vr_sightalign.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"


namespace qvr::view
{
namespace
{
int netModelIndex[2]{0, 0}; // netHands: each hand's weapon's model_precache index last found
} // namespace

void setGhost(int hand, qmodel_t* model, const glm::vec3& pos, const glm::vec3& rot, float alpha)
{
    if (hand < 0 || hand > 1)
    {
        return;
    }
    ghostRequests[hand] = {model, pos, rot, alpha, host_framecount};
}

float fingerCurl(int hand, int finger)
{
    if (hand < 0 || hand > 1 || finger < 0 || finger > 4)
    {
        return 0.f;
    }
    // As drawn without a grasp: the curl (frames 0..5) with a held weapon's finger tweak.
    return rigCurl(hand, FingerThumb + finger) / 5.f;
}

bool onFlatPole(int hand)
{
    return flatplay::active() && hand >= 0 && hand < 2 && flatsight::pinShare(hand) > 0.f &&
           twohand::poleWeapon(weapons::heldSlot(1 - hand));
}

float drawnGripCurl(int hand)
{
    if (hand < 0 || hand > 1 || !rigHands()[hand].drawn)
    {
        return -1.f;
    }
    float sum = 0.f;
    for (int f = handrig::Index; f < handrig::FingerCount; f++)
    {
        for (int j = 0; j < handrig::jointsPerFinger; j++)
        {
            sum += rigHands()[hand].pose.curl[f][j];
        }
    }
    return sum / (4.f * static_cast<float>((handrig::FingerCount - handrig::Index) * handrig::jointsPerFinger));
}

bool drawnHandDiag(int hand, DrawnHandDiag& out)
{
    if (hand < 0 || hand > 1 || !rigHands()[hand].drawn || !entities().hand[hand].ent.model)
    {
        return false;
    }
    const RigHand&  rh = rigHands()[hand];
    const entity_t& e  = entities().hand[hand].ent;
    out.origin         = glm::vec3{e.origin[0], e.origin[1], e.origin[2]};
    out.angles         = glm::vec3{e.angles[0], e.angles[1], e.angles[2]};
    out.palmMove       = glm::length(rh.palm);
    out.palmTurn       = glm::degrees(glm::angle(rh.turn));
    out.wraps          = rh.held.ent != nullptr;
    out.wrapsWeapon    = rh.held.ent != nullptr && rh.held.weapon;
    for (int f = 0; f < handrig::FingerCount && f < 5; f++)
    {
        float sum = 0.f;
        for (int j = 0; j < handrig::jointsPerFinger; j++)
        {
            sum += rh.pose.curl[f][j];
        }
        out.curl[f] = sum / (4.f * static_cast<float>(handrig::jointsPerFinger));
    }
    return true;
}

void resetCaches()
{
    za::fill(viewModels, ViewModelEntry{});
    for (RigHand& rh : rigHands())
    {
        rh.drawn = false;
        rh.held  = Held{};
        rh.grasp = Grasp{};
    }
    handrig::reset();
    grasp::reset();
}

namespace
{
qvr::mem::Reset viewModelSlotsReset{"view", qvr::mem::ResetEvent::ModelSlots, qvr::mem::ResetPhase::State, &resetCaches};
} // namespace

namespace
{
// A model name as the engine knows it: progs/<name>.mdl (a body's .md5mesh is its .mdl's enhanced replacement).
[[nodiscard]] za::String modelPath(const char* arg)
{
    za::String name = arg;
    za::replace(name.begin(), name.end(), '\\', '/');
    if (name.find('/') == za::StringView::nPos)
    {
        name = "progs/" + name;
    }
    const za::SizeT dot = name.rfind('.');
    if (dot == za::StringView::nPos || dot < name.rfind('/'))
    {
        name += ".mdl";
    }
    else if (!q_strcasecmp(name.cStr() + dot, ".md5mesh") || !q_strcasecmp(name.cStr() + dot, ".md5anim"))
    {
        name = name.substrByPosLen(0, dot) + ".mdl";
    }
    return name;
}

struct ReloadMatch
{
    za::Vector<za::String> names; // empty: the editable ones
    za::Vector<za::String> done;
};

int reloadMatch(const char* name, void* ctx)
{
    auto& m   = *static_cast<ReloadMatch*>(ctx);
    bool  yes = false;
    if (m.names.empty())
    {
        const char* base = ZA_STRRCHR(name, '/');
        base             = base ? base + 1 : name;
        // The models the Blender add-on edits (docs/vr-port/MODELS_IN_BLENDER.md).
        static constexpr const char* prefixes[] =
            {"v_", "vrbody", "vrgadget", "vrflashlight", "vrpauldron", "legholster", "vr_shell", "wpnbutton"};
        yes = !q_strncasecmp(name, "progs/", 6) &&
              za::anyOf(prefixes, prefixes + za::getArraySize(prefixes), [&](const char* p) {
            return !q_strncasecmp(base, p, ZA_STRLEN(p));
        });
    }
    else
    {
        yes = za::anyOf(m.names.begin(), m.names.end(), [&](const za::String& n) {
            return !q_strcasecmp(n.cStr(), name);
        });
    }
    if (yes)
    {
        m.done.emplaceBack(name);
    }
    return yes ? 1 : 0;
}

} // namespace

void modelReload_f()
{
    za::Vector<za::String> names;
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        names.pushBack(modelPath(Cmd_Argv(i)));
    }
    reloadModels(names);
}

void reloadModels(const za::Vector<za::String>& names)
{
    ReloadMatch m;
    m.names = names;
    Mod_ReloadAliasModels(reloadMatch, &m);
    for (const za::String& n : m.names)
    {
        if (za::find(m.done.begin(), m.done.end(), n) == m.done.end())
        {
            Con_Printf("vr_model_reload: %s isn't loaded (it is read when it's first drawn)\n", n.cStr());
        }
    }
    if (m.done.empty())
    {
        return;
    }
    // What was worked out from the old files: forgotten, worked out again from the new ones as they are drawn.
    anchor::onGameDirChanged(); // the anchors' bindings (vr_anchor.cpp): by model, and a reloaded model keeps its slot
    grasp::reset();
    modelcollide::reset();
    selfcollide::reset();
    weapons::resetCaches();
    avatar::reset();
    flashlight::onModelsReloaded(za::find(m.done.begin(), m.done.end(), "progs/vrflashlight.mdl") != m.done.end());
    localEvents::modelsReloaded(); // the registered caches of models' data (vr_mem.hpp)
    // Each model named, or (all of them) one line, and the body's check.
    const bool each = !m.names.empty();
    bool       body = false;
    za::String list;
    for (const za::String& n : m.done)
    {
        qmodel_t* model = Mod_ForName(n.cStr(), false);
        if (!model || model->type != mod_alias)
        {
            continue;
        }
        const auto* hdr    = static_cast<const aliashdr_t*>(Mod_Extradata(model));
        const bool  isBody = ZA_STRSTR(n.cStr(), "vrbody") != nullptr;
        body               = body || isBody;
        list += (list.empty() ? "" : ", ") + n.substrByPosLen(n.rfind('/') + 1);
        if (hdr->poseverttype == aliashdr_t::PV_QUAKE1)
        {
            if (each)
            {
                Con_Printf("vr_model_reload: %s: %d vertices, %d triangles, %d frames\n",
                           n.cStr(),
                           hdr->numverts,
                           hdr->numtris,
                           hdr->numframes);
            }
        }
        else
        {
            const bool usable = !isBody || avatar::usable(model);
            if (each || !usable)
            {
                Con_Printf("vr_model_reload: %s: its enhanced replacement (%d vertices, %d bones)%s\n",
                           n.cStr(),
                           hdr->numverts_vbo,
                           hdr->numbones,
                           usable ? "" : ": NOT usable as the body (see above)");
            }
        }
    }
    if (!each)
    {
        Con_Printf("vr_model_reload: %d models read again: %s\n", static_cast<int>(m.done.size()), list.cStr());
    }
    if (body)
    {
        bodyblood::clear(); // the wounds painted on the old mesh
    }
}

void woundTargets(entity_t* out[3])
{
    out[0] = entities().body.visible && entities().body.ent.model ? &entities().body.ent : nullptr;
    for (int hand = 0; hand < 2; hand++)
    {
        out[1 + hand] = rigHands()[hand].drawn && entities().hand[hand].ent.model ? &entities().hand[hand].ent : nullptr;
    }
}

int handBonePoses(const entity_t* e, const float** matrices)
{
    for (int hand = 0; hand < 2; hand++)
    {
        if (rigHands()[hand].drawn && (e == &entities().hand[hand].ent || e == &entities().ghostHand[hand].ent))
        {
            if (matrices)
            {
                *matrices = rigHands()[hand].skin.data();
            }
            return handrig::data::numJoints;
        }
    }
    return 0;
}

glm::vec3 netDrawnShift(const glm::vec3& origin)
{
    return seatView().drawnFromValid ? origin - seatView().drawnFrom : glm::vec3{0.f};
}

void netHands(VrDrawnHand out[2])
{
    // A model's model_precache index (the last one found per hand kept: a pointer test a frame).
    const auto precacheIndex = [](int hand, const qmodel_t* model)
    {
        int& last = netModelIndex[hand];
        if (last > 0 && last < MAX_MODELS && cl.model_precache[last] == model)
        {
            return last;
        }
        last = 0;
        for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
        {
            if (cl.model_precache[i] == model)
            {
                last = i;
                break;
            }
        }
        return last;
    };
    for (int hand = 0; hand < 2; hand++)
    {
        VrDrawnHand& h       = out[hand];
        h                    = VrDrawnHand{};
        const ViewEntity& he = entities().hand[hand];
        if (rigHands()[hand].drawn && he.visible && he.ent.model)
        {
            h.flags |= VrDrawnHand::handBit | (he.mirrored ? VrDrawnHand::handMirrorBit : 0);
            h.handOrigin = vec3Of(he.ent.origin);
            h.handAngles = vec3Of(he.ent.angles);
            for (int f = 0; f < VrDrawnHand::fingers; f++)
            {
                for (int j = 0; j < VrDrawnHand::joints; j++)
                {
                    h.curl[f][j] = rigHands()[hand].pose.curl[f][j];
                }
            }
            h.thumb = rigHands()[hand].pose.metacarpal;
        }
        const ViewEntity& we = entities().weapon[hand];
        if (we.visible && we.ent.model && !isHandModel(we.ent.model))
        {
            if (const int index = precacheIndex(hand, we.ent.model); index > 0)
            {
                h.flags |= VrDrawnHand::weaponBit | (we.mirrored ? VrDrawnHand::weaponMirrorBit : 0);
                h.weaponModel = static_cast<za::U16>(index);
                // (a pose drawn over its frame -- the Widowmaker's and Rotary Shotgun's barrels turning, the AD crossbow's
                // string: vr_adweapons.cpp spinFrame, VR_AliasPoseOverride -- the nearer of its two: wpnsync)
                const int frame = we.poseFrame[0] < 0                          ? we.ent.frame
                                  : we.poseBlend < 0.5f || we.poseFrame[1] < 0 ? we.poseFrame[0]
                                                                               : we.poseFrame[1];
                h.weaponFrame   = static_cast<za::U8>(za::clamp(frame, 0, 255));
                h.weaponSkin    = static_cast<za::U8>(za::clamp(we.ent.skinnum, 0, 255));
                h.weaponOrigin  = vec3Of(we.ent.origin);
                h.weaponAngles  = vec3Of(we.ent.angles);
            }
        }
    }
}

void remoteHandPose(const ViewEntity& hand, avatar::HandPose& out)
{
    out = handPoseOf(hand, true);
}

void printHands(const char*        what,
                int                ent,
                const ViewEntity   hand[2],
                const float* const skin[2],
                const ViewEntity   weapon[2],
                const ViewEntity*  holster,
                int                numHolsters)
{
    const auto line = [&](const char* kind, int index, const ViewEntity& ve, const float* bones)
    {
        if (!ve.visible || !ve.ent.model)
        {
            return;
        }
        // (the jointed hand's skinning matrices summed, each weighted by its place: one number for its pose)
        double sum = 0.0;
        for (int i = 0; bones && i < handrig::data::numJoints * 12; i++)
        {
            sum += static_cast<double>(bones[i]) * static_cast<double>(i % 97 + 1);
        }
        Con_Printf(
            "%s: ent=%d kind=%s index=%d model=%s mirrored=%d frame=%d skin=%d at=%.3f %.3f %.3f ang=%.3f %.3f %.3f "
            "bones=%.4f\n",
            what,
            ent,
            kind,
            index,
            ve.ent.model->name,
            ve.mirrored ? 1 : 0,
            ve.ent.frame,
            ve.ent.skinnum,
            ve.ent.origin[0],
            ve.ent.origin[1],
            ve.ent.origin[2],
            ve.ent.angles[0],
            ve.ent.angles[1],
            ve.ent.angles[2],
            sum);
    };
    for (int side = 0; side < 2; side++)
    {
        line("hand", side, hand[side], skin[side]);
        line("weapon", side, weapon[side], nullptr);
    }
    for (int i = 0; i < numHolsters; i++)
    {
        line("holster", i, holster[i], nullptr);
    }
}

void printOwnHands(int ent)
{
    const float* const skin[2]   = {rigHands()[0].drawn ? rigHands()[0].skin.data() : nullptr,
                                    rigHands()[1].drawn ? rigHands()[1].skin.data() : nullptr};
    ViewEntity         weapon[2] = {entities().weapon[0], entities().weapon[1]};
    for (ViewEntity& w : weapon)
    {
        w.visible = w.visible && w.ent.model && !isHandModel(w.ent.model); // (the empty hand's "weapon": none)
    }
    printHands("mp_hands_own", ent, entities().hand, skin, weapon, entities().holster, HolsterCount);
}

qmodel_t* bodyModel(int build, bool bare)
{
    // (setupBody's choice: the build's bare model, its own, the athletic one)
    if (qmodel_t* m = bare ? viewModel(bodyModelName(build, true)) : nullptr; m && avatar::usable(m))
    {
        return m;
    }
    if (qmodel_t* m = viewModel(bodyModelName(build, false)); avatar::usable(m))
    {
        return m;
    }
    qmodel_t* m = viewModel("progs/vrbody.mdl");
    return avatar::usable(m) ? m : nullptr;
}

// seat-shared: scratch, filled and read in one call (handSinkCm's drawn hand vertices, their parts)
za::Vector<glm::vec4> sinkVerts;
za::Vector<HandPart>  sinkParts; // seat-shared: likewise

// flatgrabhands: how deep the drawn hand `hand`'s mesh is in `shape` (drawn with `toWorld`): its deepest vertex under
// the surface (cm; 0: none in it), that vertex's part of the hand, and how many vertices are in it. (Only vertices
// within 20 cm of its surface count: a vertex "in" a far triangle's back is no depth.)
[[nodiscard]] float handSinkCm(int hand, const grasp::Shape& shape, const glm::mat4& toWorld, const char*& part, int& inside)
{
    const float cm = 100.f / units::metresToUnits();
    part           = "-";
    inside         = 0;
    float worst    = 0.f;
    if (shape.tris.empty() || !drawnHandSurface(hand, sinkVerts, &sinkParts))
    {
        return 0.f;
    }
    glm::vec3 centre{0.f};
    for (const grasp::Triangle& t : shape.tris)
    {
        centre += (t.p[0] + t.p[1] + t.p[2]) / 3.f;
    }
    centre = glm::vec3{toWorld * glm::vec4{centre / static_cast<float>(shape.tris.size()), 1.f}};
    for (za::SizeT i = 0; i < sinkVerts.size(); i++)
    {
        const glm::vec3 v{sinkVerts[i]};
        glm::vec3       at;
        bool            in = false;
        const float     d  = grasp::surfaceDistance(shape, toWorld, v, 20.f / cm, at, in);
        if (d < 0.f || !in)
        {
            continue;
        }
        // (In it only if the way out, away from its middle, leaves it first: a vertex past a limb's open end, facing a
        // triangle's back, is out.)
        glm::vec3 out = v - centre;
        out           = glm::length(out) > 1e-4f ? glm::normalize(out) : glm::vec3{0.f, 0.f, 1.f};
        glm::vec3 hit, normal;
        bool      entering = false;
        if (!grasp::rayHit(shape, toWorld, v, v + out * (200.f / cm), hit, normal, entering) || entering)
        {
            continue;
        }
        inside++;
        if (d * cm > worst)
        {
            worst = d * cm;
            part  = i < sinkParts.size() ? handPartName(sinkParts[i]) : "-";
        }
    }
    return worst;
}

// grabrepose: vr_flat_grab_repose_probe: each hand laid on what it holds with Grab, since this last ran (then
// cleared): the frames and re-poses (vr_flat_grab_repose), its turn off the hold pose at most, its palm's facing away
// from the eyes (1 away, -1 towards) at least and on average, its palm off the surface at most, and a frame's move and
// turn on the thing at most (grabrepose_test.sh).
void flatGrabReposeProbe_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "move"))
    {
        // (A test aid: the next frame each laid hand moves to its best other place, whatever its margin.)
        limbEase()[0].layForce = limbEase()[1].layForce = true;
        Con_Printf("flat grab repose: moving\n");
        return;
    }
    for (int hand = 0; hand < 2; hand++)
    {
        LimbEase&   e    = limbEase()[hand];
        const char* name = hand == HAND_MAIN ? "main" : "off";
        if (e.probeFrames <= 0)
        {
            Con_Printf("flat grab repose: %s hand: not laid\n", name);
        }
        else
        {
            Con_Printf("flat grab repose: %s hand: %d frames laid, %d re-poses; wrist %.1f deg; palm away %.2f (mean %.2f)\n",
                       name,
                       e.probeFrames,
                       e.probeMoves,
                       e.probeWrist,
                       e.probePalm,
                       e.probePalmSum / e.probeFrames);
            Con_Printf("flat grab repose: %s hand: gap %.2f cm; jump %.2f cm %.1f deg\n",
                       name,
                       e.probeGap,
                       e.probeJump,
                       e.probeJumpTurn);
        }
        e.probeFrames = e.probeMoves = 0;
        e.probeWrist = e.probeGap = e.probeJump = e.probeJumpTurn = 0.f;
        e.probePalm                                               = 2.f;
        e.probePalmSum                                            = 0.0;
    }
}

// The drawn hand's fit on the mesh `shape` drawn with `toWorld`: its palm and fingertips to the surface (cm; negative:
// in it), its fingers' closure and how many of them the grasp stopped on it. A limb's, or a carried thing's.
void printGraspFit(const RigHand& rh, const grasp::Shape& shape, const glm::mat4& now)
{
    // (Where it was drawn with the hand, not where it has got to since: a yank moves it 8 cm a frame.)
    const glm::mat4& toWorld = rh.held.shape ? rh.held.toWorld : now;
    const float      cm      = 100.f / units::metresToUnits();
    const auto       off     = [&](const glm::vec3& rigPoint)
    {
        const glm::vec3 p{rh.rigToWorld * glm::vec4{drawnInRig(rh, rigPoint), 1.f}};
        glm::vec3       at;
        bool            in = false;
        const float     d  = grasp::surfaceDistance(shape, toWorld, p, 64.f, at, in);
        return d < 0.f ? 999.f : (in ? -d : d) * cm;
    };
    glm::vec3 tips[handrig::FingerCount];
    grasp::fingertips(rh.pose, tips);
    const Grasp& g    = rh.grasp;
    int          met  = 0;
    float        curl = 0.f;
    for (int f = 0; f < handrig::FingerCount; f++)
    {
        met += g.valid && (g.solution.finger[f].met || g.solution.finger[f].fromClosed) ? 1 : 0;
        for (int j = 0; j < handrig::jointsPerFinger; j++)
        {
            curl += rh.joints[f][j];
        }
    }
    Con_Printf(
        "  grasp %s (%s, part %d), %d of 5 fingers met it; drawn curl %.2f (0 open .. 4 fist); palm %.1f cm from "
        "the limb's surface; fingertips %.1f %.1f %.1f %.1f %.1f cm; the fit moved the palm %.1f cm\n",
        g.valid ? "solved" : "none",
        rh.held.shape ? "its limb" : "not the limb",
        rh.held.frame,
        met,
        curl / static_cast<float>(handrig::FingerCount * handrig::jointsPerFinger),
        off(grasp::palmCentre()),
        off(tips[0]),
        off(tips[1]),
        off(tips[2]),
        off(tips[3]),
        off(tips[4]),
        glm::distance(glm::vec3{rh.rigToWorld * glm::vec4{grasp::palmCentre(), 1.f}},
                      glm::vec3{rh.rigToWorld * glm::vec4{drawnInRig(rh, grasp::palmCentre()), 1.f}}) *
            cm);
}

void ragdollHandProbe_f()
{
    const float cm = 100.f / units::metresToUnits();
    // ("quiet": only the tests' readings, vr_agrunt_tug_hand_gap and vr_agrunt_tug_hand_reach, for the main hand.)
    const bool quiet = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "quiet");
    Cvar_SetValueQuick(&vr_agrunt_tug_hand_gap, 999.f);
    Cvar_SetValueQuick(&vr_agrunt_tug_hand_reach, 999.f);
    Cvar_SetValueQuick(&vr_agrunt_tug_hand_palm, 999.f);
    Cvar_SetValueQuick(&vr_agrunt_tug_hand_channel, 999.f);
    Cvar_SetValueQuick(&vr_agrunt_tug_hand_index, -1.f);
    bool any = false;
    for (int hand = 1; hand >= 0; hand--)
    {
        LimbHold limb;
        if (!limbHold(hand, limb))
        {
            // flatgrabhands: a prop carried (in both hands: flat Grab's crate or barrel lifted): the hand's mesh in it.
            const int       ent = held::heldEntity(hand);
            const entity_t* pe  = ent > 0 && ent < cl.num_entities ? &cl_entities[ent] : nullptr;
            if (const grasp::Shape* shape = !quiet && pe && pe->model ? grasp::shapeOf(*pe, pe->frame) : nullptr)
            {
                any                = true;
                const char* part   = "-";
                int         inside = 0;
                const float sink   = handSinkCm(hand, *shape, grasp::shapeToWorld(*pe, false), part, inside);
                Con_Printf("ragdoll hand %s carries edict %d (%s); grasp %s\n",
                           hand == HAND_MAIN ? "main" : "off",
                           ent,
                           pe->model->name,
                           rigHands()[hand].grasp.valid ? "solved" : "none");
                Con_Printf("ragdoll hand %s sink: the hand's mesh %.2f cm in it at the deepest (%s), %d vertices in it\n",
                           hand == HAND_MAIN ? "main" : "off",
                           sink,
                           part,
                           inside);
                printGraspFit(rigHands()[hand], *shape, grasp::shapeToWorld(*pe, false));
            }
            continue;
        }
        any               = true;
        const RigHand& rh = rigHands()[hand];
        // The drawn index finger's curl (0 open .. 4 closed: its joints' mean).
        float index = 0.f;
        for (int j = 0; j < handrig::jointsPerFinger; j++)
        {
            index += rh.joints[handrig::Index][j] / static_cast<float>(handrig::jointsPerFinger);
        }
        if (hand == HAND_MAIN)
        {
            Cvar_SetValueQuick(&vr_agrunt_tug_hand_index, index);
        }
        // A tug-of-war (an armed monster's weapon in its hand): the drawn hand and its controller to where it took hold
        // of the weapon, on the weapon as drawn, and the drawn palm to the drawn weapon's surface.
        const LimbEase& le = limbEase()[hand];
        if (TugGrab tg; tugGrab(hand, limb, tg))
        {
            // (the hold's place: its palm's rest on the weapon taken out)
            const float     gap   = glm::distance(le.drawnPos - le.rest * le.blend, tg.at) * cm;
            const float     reach = glm::distance(hands::current().pos[hand], tg.at) * cm;
            float           palm = 999.f, grab = 999.f;
            const entity_t& we = cl_entities[tg.prop];
            if (const grasp::Shape* shape = rh.drawn ? grasp::shapeOf(we, we.frame) : nullptr)
            {
                const auto off = [&](const glm::vec3& p)
                {
                    glm::vec3   at;
                    bool        in = false;
                    const float d  = grasp::surfaceDistance(*shape, grasp::shapeToWorld(we, false), p, 64.f, at, in);
                    return d < 0.f ? 999.f : (in ? -d : d) * cm;
                };
                palm = off(glm::vec3{rh.rigToWorld * glm::vec4{drawnInRig(rh, grasp::palmCentre()), 1.f}});
                grab = off(tg.at);
            }
            if (hand == HAND_MAIN)
            {
                Cvar_SetValueQuick(&vr_agrunt_tug_hand_gap, gap);
                Cvar_SetValueQuick(&vr_agrunt_tug_hand_reach, reach);
                Cvar_SetValueQuick(&vr_agrunt_tug_hand_palm, palm);
                Cvar_SetValueQuick(&vr_agrunt_tug_hand_channel, le.gapAfter < 900.f ? le.gapAfter * cm : 999.f);
            }
            if (!quiet)
            {
                Con_Printf(
                    "ragdoll hand %s tug: the drawn hand %.1f cm from its grab on the weapon (as drawn), the controller "
                    "%.1f cm; the drawn weapon %.1f cm from the server's; the palm %.1f cm off the weapon's surface (the "
                    "grab %.1f), the index finger curled %.2f\n",
                    hand == HAND_MAIN ? "main" : "off",
                    gap,
                    reach,
                    tg.drawnOff * cm,
                    palm,
                    grab,
                    index);
            }
        }
        if (quiet)
        {
            continue;
        }
        const char*     name = hand == HAND_MAIN ? "main" : "off";
        const float     lag  = qvr::localpose::host().view.reach(CL_SeatIndex(), hand);
        const LimbEase& e    = limbEase()[hand];
        Con_Printf(
            "ragdoll hand %s: edict %d part %d; the limb's held point %.1f cm from the hand (the spring's lag and sag); "
            "the hand drawn %.1f cm and %.0f degrees (of %.0f) off its controller (eased %.2f)\n",
            name,
            limb.num,
            limb.part,
            lag * cm,
            glm::length(e.offset * e.blend) * cm,
            glm::degrees(glm::angle(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, e.turn, e.blend))),
            e.unclamped,
            e.blend);
        Con_Printf(
            "ragdoll hand %s rest: the palm %.1f cm from the limb's mesh as held, %.1f cm rested on it (slid %.1f cm; "
            "negative: in it; vr_ragdoll_hand_rest)\n",
            name,
            e.gapBefore * cm,
            e.gapAfter * cm,
            glm::length(e.rest) * cm);
        if (!rh.drawn || !limb.shape)
        {
            Con_Printf("  (the hand isn't drawn, or the limb has no shape)\n");
            continue;
        }
        {
            glm::vec3 mid{0.f};
            for (const grasp::Triangle& t : limb.shape->tris)
            {
                mid += (t.p[0] + t.p[1] + t.p[2]) / 3.f;
            }
            mid /= static_cast<float>(za::max<za::SizeT>(limb.shape->tris.size(), 1));
            glm::vec3   at;
            bool        in = false;
            const float d  = grasp::surfaceDistance(*limb.shape, limb.toWorld, limb.pos, 64.f, at, in);
            Con_Printf(
                "  the limb's mesh: %d triangles, its middle %.1f cm from where the hand holds it, %.1f cm from its "
                "surface%s\n",
                static_cast<int>(limb.shape->tris.size()),
                glm::distance(glm::vec3{limb.toWorld * glm::vec4{mid, 1.f}}, limb.pos) * cm,
                d * cm,
                in ? " (in it)" : "");
        }
        printGraspFit(rh, *limb.shape, limb.toWorld);
        const auto toLimb = [&](const glm::vec3& rigPoint)
        {
            const glm::vec3 p{rh.rigToWorld * glm::vec4{drawnInRig(rh, rigPoint), 1.f}};
            glm::vec3       at;
            bool            in = false;
            const float     d  = grasp::surfaceDistance(*limb.shape, limb.toWorld, p, 64.f, at, in);
            return d < 0.f ? 999.f : (in ? -d : d) * cm;
        };
        // flatgrabhands: the drawn hand's mesh in the held thing's (cm: its deepest vertex under the surface, 0 none in it).
        const char* part   = "-";
        int         inside = 0;
        const float sink = handSinkCm(hand, *limb.shape, rh.held.shape ? rh.held.toWorld : limb.toWorld, part, inside);
        const glm::vec3 unfit{rh.rigToWorld * glm::vec4{grasp::palmCentre(), 1.f}};
        Con_Printf("ragdoll hand %s sink: the hand's mesh %.2f cm in it at the deepest (%s), %d vertices in it; laid %d; the palm "
                   "before the grasp's fit %.1f cm off the limb's surface (the fit moved it %.1f cm); channel %.0f deg off its length\n",
            name, sink, part, inside, e.laid ? 1 : 0,toLimb(grasp::palmCentre()) < 900.f ? [&] {
                glm::vec3 at;
                bool in = false;
                const float d = grasp::surfaceDistance(*limb.shape, limb.toWorld, unfit, 64.f, at, in);
                return d < 0.f ? 999.f : (in ? -d : d) * cm;
            }() : 999.f,
            glm::distance(unfit, glm::vec3{rh.rigToWorld * glm::vec4{drawnInRig(rh, grasp::palmCentre()), 1.f}}) * cm, e.layAxis);
    }
    if (!any && !quiet)
    {
        Con_Printf("vr_ragdoll_hand_probe: no hand holds a ragdoll's limb\n");
    }
}

// vr_hold_arm_probe [1|2|0|report] (flathold3; Debug menu: Held Hands on Arms): while a hand is drawn on a held limb or
// a dragged prop, every frame, how far its wrist was past its arm's reach and how far the drawn hand was pulled in to
// its arm, and (flatdrag) how far it left a smooth path and slid on the held thing as drawn; 2 prints each frame too
// (holdjit:); the report prints the most since the last one (and begins anew).
void holdArmProbe_f()
{
    const char*   a = Cmd_Argc() > 1 ? Cmd_Argv(1) : "report";
    HoldArmTrack& t = holdArmTrack;
    if (!q_strcasecmp(a, "report"))
    {
        Con_Printf(
            "holdarm: report %d frames held, wrist past its arm at most %.2f cm, pulled in to its arm on %d frames (at most "
            "%.1f cm)\n",
            t.frames,
            t.gapHi,
            t.pulled,
            t.pulledHi);
        // (flatdrag: the drawn hands' smoothness on what they hold.)
        // (Short: the console wraps long lines. Off its path: the hand off a smooth one; slid: on the held thing, a frame.)
        Con_Printf("holdarm: jitter %d frames, off its path at most %.2f cm (mean %.3f), slid at most %.2f cm (%d frames)\n",
                   t.jitFrames,
                   t.jitHi,
                   t.jitFrames > 0 ? t.jitSum / static_cast<float>(t.jitFrames) : 0.f,
                   t.slideHi,
                   t.slideFrames);
        const bool on = t.on, log = t.log;
        t     = HoldArmTrack{};
        t.on  = on;
        t.log = log;
        return;
    }
    t     = HoldArmTrack{};
    t.on  = Q_atoi(a) != 0;
    t.log = Q_atoi(a) >= 2;
    Con_Printf("holdarm: %s\n", t.on ? (t.log ? "on, each frame logged" : "on") : "off");
}

// vr_agrunt_weapon_probe: each armed monster's held weapon (QC vr_ag_weapon) as the client draws it (on its drawn
// hands: vr_hitreact.cpp) against where the server has it (its grabs, its tug's hold: QC VR_AG_PlaceProp,
// VR_AG_RagProp): the origins apart (cm) and the turn between them (degrees). Listen server only.
void agruntWeaponProbe_f()
{
    if (!svstatus::local().active)
    {
        Con_Printf("vr_agrunt_weapon_probe: no local server\n");
        return;
    }
    const float cm = 100.f / units::metresToUnits();
    int         n = 0, undrawn = 0;
    qvr::localpose::host().view.weapons([&](const observations::Weapon& item)
    {
        const int i = item.num;
        if (i >= cl.num_entities)
        {
            undrawn++;
            n++;
            Con_Printf("agweapon %d (%s): NOT DRAWN (the client has no such entity yet)\n", i, item.model);
            return;
        }
        entity_t pose{};
        VectorCopy(&item.angles.x, pose.angles);
        const entity_t& ce = cl_entities[i];
        const glm::mat3 a = entityTurn(pose), b = entityTurn(ce);
        const float     turn = glm::degrees(za::acos(
            za::clamp((a[0][0] * b[0][0] + a[0][1] * b[0][1] + a[0][2] * b[0][2] + a[1][0] * b[1][0] + a[1][1] * b[1][1] +
                       a[1][2] * b[1][2] + a[2][0] * b[2][0] + a[2][1] * b[2][1] + a[2][2] * b[2][2] - 1.f) *
                          0.5f,
                      -1.f,
                      1.f)));
        const glm::vec3 so   = item.origin, co{ce.origin[0], ce.origin[1], ce.origin[2]};
        // Drawn last frame: in the frame's list of entities to draw (cl_visedicts), its model the server's, not hidden.
        bool listed = false;
        for (int v = 0; v < cl_numvisedicts && !listed; v++)
        {
            listed = cl_visedicts[v] == &ce;
        }
        const bool sameModel = ce.model && !ZA_STRCMP(ce.model->name, item.model);
        const bool drawn     = listed && sameModel && ce.alpha != ENTALPHA_ZERO && glm::distance(so, co) < 64.f;
        undrawn += drawn ? 0 : 1;
        Con_Printf(
            "agweapon %d (%s, held by %d): drawn %.1f cm and %.0f degrees off the server's; %s (client model %s, "
            "updated %s, alpha %d)\n",
            i,
            item.model,
            item.owner,
            glm::distance(so, co) * cm,
            turn,
            drawn ? "drawn" : "NOT DRAWN",
            ce.model ? ce.model->name : "none",
            ce.msgtime == cl.mtime[0] ? "now" : "stale",
            static_cast<int>(ce.alpha));
        n++;
    });
    Cvar_SetValueQuick(&vr_agrunt_weapon_undrawn, static_cast<float>(undrawn));
    if (n == 0)
    {
        Con_Printf("vr_agrunt_weapon_probe: no armed monster's weapon\n");
    }
}

// vr_grasp_dump <main|off> <file>: the hand as drawn (its triangles, in its model space: hand_base.mdl's) and what it
// holds, in the same space, as an .obj ("o hand", "o held") in the game folder, to look at from any side
// (Misc/quakevr tools, round 21's composites).
void graspBench_f()
{
    const int runs = Cmd_Argc() > 1 ? CLAMP(1, Q_atoi(Cmd_Argv(1)), 100000) : 1000;
    for (int hand = 0; hand < 2; hand++)
    {
        const RigHand& rh = rigHands()[hand];
        if (!rh.drawn || !rh.held.ent || !rh.held.ent->model)
        {
            continue;
        }
        const int           frame = rh.held.frame >= 0 ? rh.held.frame : rh.held.ent->frame;
        const grasp::Shape* shape = heldShape(rh.held, frame);
        if (!shape)
        {
            continue;
        }
        const glm::mat4       inRig    = glm::inverse(rh.solveRig) * heldToWorld(rh.held);
        const grasp::Settings settings = graspSettings(rh.held, rh.rigUnit);
        za::Vector<double>    us;
        grasp::Solution       s;
        for (int i = 0; i < runs; i++)
        {
            const auto t0 = za::Clock::nowNanoseconds();
            grasp::solve(rh.pose, *shape, inRig, settings, rh.grasp.valid ? &rh.grasp.solution : nullptr, s);
            us.pushBack(za::nanosecondsToMicroseconds(za::Clock::nowNanoseconds() - t0));
        }
        za::quickSort(us.begin(), us.end());
        // Solved afresh (as when first taken) and again with the solve before (as each frame it moves in the hand).
        grasp::Solution first;
        grasp::forgetSolves(); // a real solve, not a remembered one
        const auto t0 = za::Clock::nowNanoseconds();
        grasp::solve(rh.pose, *shape, inRig, settings, nullptr, first);
        const double firstUs = za::nanosecondsToMicroseconds(za::Clock::nowNanoseconds() - t0);

        Con_Printf(
            "vr_grasp_bench: %s hand, %s (%d triangles): afresh %.1f us (%d probes, %d places); again, %d times: min "
            "%.1f us, median %.1f us, max %.1f us (%d probes)\n",
            hand == HAND_MAIN ? "main" : "off",
            rh.held.ent->model->name,
            s.triangles,
            firstUs,
            first.probes,
            first.places,
            runs,
            us.front(),
            us[us.size() / 2],
            us.back(),
            s.probes);
        // Where the fingers stopped (afresh | again), to compare solvers.
        za::String stops;
        for (const grasp::Solution* sol : {&first, &s})
        {
            for (int f = 0; f < handrig::FingerCount; f++)
            {
                char                     b[64];
                const grasp::FingerStop& st = sol->finger[f];
                q_snprintf(b,
                           sizeof(b),
                           " %.2f/%.2f/%.2f%s%s%s",
                           st.stop[0],
                           st.stop[1],
                           st.stop[2],
                           st.met ? "m" : "",
                           st.startsInside ? "i" : "",
                           st.fromClosed ? "c" : "");
                stops += b;
                q_snprintf(b, sizeof(b), "(%d)", sol->fingerProbes[f]);
                stops += b;
            }
            stops += sol == &first ? " |" : "";
        }
        Con_Printf("vr_grasp_bench: stops%s\n", stops.cStr());
    }
}

// vr_grasp_sweep [runs]: each hand's grasp of what it holds solved afresh at 7 places in the hand (as held; moved 0.3
// hand units along x, y, z; turned 4 degrees about x, z) and 8 kinds of solve (as held; again with the solve before;
// the place searched wider; the palm given; the thumb's style swapped; the thenar swapped and a deeper overlap; a
// prop's fit, turned to face and flush; cupped by the other hand, when drawn): one line each with the whole result, to
// the last bit ("gsweep ...": Misc/quakevr/grasp_compare.py compares two runs' lines), then the afresh solve as held
// timed `runs` times (default 20; its median, ms).
void graspSweep_f()
{
    const int  runs = Cmd_Argc() > 1 ? CLAMP(1, Q_atoi(Cmd_Argv(1)), 10000) : 20;
    const auto text = [](int hand, const char* model, int variant, int place, const grasp::Solution& s)
    {
        za::String t = va("gsweep h%d %s v%d p%d palm %.9g %.9g %.9g turn %.9g %.9g %.9g %.9g thumb %d %.9g %.9g %.9g %.9g",
                          hand,
                          model,
                          variant,
                          place,
                          s.palm.x,
                          s.palm.y,
                          s.palm.z,
                          s.palmTurn.w,
                          s.palmTurn.x,
                          s.palmTurn.y,
                          s.palmTurn.z,
                          s.thumbChoice,
                          s.thumbTurn.w,
                          s.thumbTurn.x,
                          s.thumbTurn.y,
                          s.thumbTurn.z);
        for (int f = 0; f < handrig::FingerCount; f++)
        {
            const grasp::FingerStop& st = s.finger[f];
            t += va(" f%d %.9g %.9g %.9g %d%d%d%d",
                    f,
                    st.stop[0],
                    st.stop[1],
                    st.stop[2],
                    st.met ? 1 : 0,
                    st.startsInside ? 1 : 0,
                    st.fromClosed ? 1 : 0,
                    st.leastInside ? 1 : 0);
        }
        t += va(" probes %d places %d\n", s.probes, s.places);
        return t;
    };
    for (int hand = 0; hand < 2; hand++)
    {
        const RigHand& rh = rigHands()[hand];
        if (!rh.drawn || !rh.held.ent || !rh.held.ent->model)
        {
            continue;
        }
        const int           frame = rh.held.frame >= 0 ? rh.held.frame : rh.held.ent->frame;
        const grasp::Shape* shape = heldShape(rh.held, frame);
        if (!shape)
        {
            continue;
        }
        const char* model = COM_SkipPath(rh.held.ent->model->name);
        // Where it rests in the hand (its place from the settings: the same every run), else where it is now.
        const glm::mat4 inRig = rh.held.canonical ? rh.held.canonicalInRig : glm::inverse(rh.solveRig) * heldToWorld(rh.held);
        const grasp::Settings base = graspSettings(rh.held, rh.rigUnit);

        // The other hand as drawn, for the cup (as updateGrasp makes it).
        const RigHand& other = rigHands()[1 - hand];
        grasp::Shape   otherShape;
        if (other.drawn)
        {
            const glm::mat4       otherInRig = glm::inverse(rh.solveRig) * other.rigToWorld;
            za::Vector<glm::vec3> posed;
            handrig::vertices(other.posed, posed);
            za::Vector<grasp::Triangle> tris;
            const auto                  at = [&](const glm::vec3& p)
            { return glm::vec3{otherInRig * glm::vec4{drawnInRig(other, p), 1.f}}; };
            for (const auto& tri : handrig::rig().triangles)
            {
                tris.pushBack({{at(posed[tri[0]]), at(posed[tri[1]]), at(posed[tri[2]])}});
            }
            grasp::makeShape(tris, otherShape);
        }

        const glm::mat4 places[7] = {glm::mat4{1.f},
                                     glm::translate(glm::mat4{1.f}, glm::vec3{0.3f, 0.f, 0.f}),
                                     glm::translate(glm::mat4{1.f}, glm::vec3{0.f, 0.3f, 0.f}),
                                     glm::translate(glm::mat4{1.f}, glm::vec3{0.f, 0.f, 0.3f}),
                                     glm::rotate(glm::mat4{1.f}, glm::radians(4.f), glm::vec3{1.f, 0.f, 0.f}),
                                     glm::rotate(glm::mat4{1.f}, glm::radians(4.f), glm::vec3{0.f, 0.f, 1.f}),
                                     glm::rotate(glm::translate(glm::mat4{1.f}, glm::vec3{-0.3f, -0.2f, 0.2f}),
                                                 glm::radians(-4.f),
                                                 glm::vec3{0.f, 1.f, 0.f})};
        int             solves = 0, identical = 0;
        float           maxDiff = 0.f;
        for (int p = 0; p < 7; p++)
        {
            const glm::mat4 m = places[p] * inRig;
            grasp::Solution first;
            for (int v = 0; v < 8; v++)
            {
                grasp::Settings        s        = base;
                const grasp::Solution* previous = nullptr;
                grasp::Shape*          extra    = nullptr;
                switch (v)
                {
                    case 1:
                        previous = &first;
                        break;
                    case 2:
                        s.searchPlace   = true;
                        s.palmTurnLimit = 0.f;
                        s.palmLimit     = za::fmax(base.palmLimit, 1.f) * 1.5f;
                        break;
                    case 3:
                        s.fixedPalm    = true;
                        s.palmMove     = first.palm;
                        s.palmTurnMove = first.palmTurn;
                        break;
                    case 4:
                        s.thumbTop = !base.thumbTop;
                        break;
                    case 5:
                        s.thenar  = !base.thenar;
                        s.overlap = base.overlap * 1.5f + 0.05f;
                        break;
                    case 6:
                        s.searchPlace   = false;
                        s.fixedPalm     = false;
                        s.palmTurnLimit = 20.f;
                        s.palmLimit     = za::fmax(base.palmLimit, 1.f);
                        break;
                    case 7:
                        if (!other.drawn)
                        {
                            continue;
                        }
                        extra = &otherShape;
                        break;
                    default:
                        break;
                }
                grasp::forgetSolves(); // a real solve, not a remembered one
                grasp::Solution out;
                grasp::solve(rh.pose, *shape, m, s, previous, out, extra, glm::mat4{1.f}, extra ? 0.1f : 0.f);
                if (v == 0)
                {
                    first = out;
                }
                const za::String printed = text(hand, model, v, p, out);
                Con_Printf("%s", printed.cStr());
                solves++;
                // Solved again on this thread alone (vr_jobs_parallel 0): the same, to the last bit?
                jobs::setParallel(!jobs::parallel());
                grasp::forgetSolves();
                grasp::Solution other;
                grasp::solve(rh.pose, *shape, m, s, previous, other, extra, glm::mat4{1.f}, extra ? 0.1f : 0.f);
                jobs::setParallel(!jobs::parallel());
                identical += text(hand, model, v, p, other) == printed ? 1 : 0;
                for (int f = 0; f < handrig::FingerCount; f++)
                {
                    for (int j = 0; j < handrig::jointsPerFinger; j++)
                    {
                        maxDiff = za::fmax(maxDiff, za::fabs(other.finger[f].stop[j] - out.finger[f].stop[j]));
                    }
                }
            }
        }
        // The afresh solve as held timed on the pool's threads and on this one alone.
        const bool        was = jobs::parallel();
        double            median[2]{}, least[2]{};
        const jobs::Stats before = jobs::stats();
        jobs::Stats       after;
        for (int mode = 0; mode < 2; mode++)
        {
            if (mode == 1)
            {
                after = jobs::stats();
            }
            jobs::setParallel(mode == 0);
            za::Vector<double> ms;
            for (int i = 0; i < runs; i++)
            {
                grasp::forgetSolves();
                grasp::Solution out;
                const auto      t0 = za::Clock::nowNanoseconds();
                grasp::solve(rh.pose, *shape, inRig, base, nullptr, out);
                ms.pushBack(za::nanosecondsToMilliseconds(za::Clock::nowNanoseconds() - t0));
            }
            za::quickSort(ms.begin(), ms.end());
            median[mode] = ms[ms.size() / 2];
            least[mode]  = ms.front();
        }
        jobs::setParallel(was);
        Con_Printf(
            "gsweep time h%d %s: %d solves (%d the same on one thread, largest curl difference %g); afresh as held, "
            "%d times: pool (%d workers; the caller ran %zu chunks, helpers %zu) min %.3f median %.3f ms, one thread min %.3f median %.3f ms\n",
            hand,
            model,
            solves,
            identical,
            maxDiff,
            runs,
            jobs::workers(),
            after.chunksCaller - before.chunksCaller,
            after.chunksHelpers - before.chunksHelpers,
            least[0],
            median[0],
            least[1],
            median[1]);
    }
}

void graspDump_f()
{
    const int      hand = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "off") ? HAND_OFF : HAND_MAIN;
    const RigHand& rh   = rigHands()[hand];
    if (!rh.drawn)
    {
        Con_Printf("vr_grasp_dump: the %s hand's jointed hand is not drawn\n", hand == HAND_MAIN ? "main" : "off");
        return;
    }
    char path[MAX_OSPATH];
    q_snprintf(path, sizeof(path), "%s/%s", com_gamedir, Cmd_Argc() >= 3 ? Cmd_Argv(2) : "grasp_dump.obj");
    FILE* f = fopen(path, "w");
    if (!f)
    {
        Con_Printf("vr_grasp_dump: can't write %s\n", path);
        return;
    }
    // The hand's mesh (handrig::rig(): the file's, split at the skin's seams), posed.
    int                   base = 1;
    za::Vector<glm::vec3> posed;
    const auto            mesh = [&](const RigHand& which, const glm::mat4& toThis, const char* name)
    {
        handrig::vertices(which.posed, posed);
        fprintf(f, "o %s\n", name);
        for (const glm::vec3& v : posed)
        {
            const glm::vec3 p{toThis * glm::vec4{drawnInRig(which, v), 1.f}};
            fprintf(f, "v %f %f %f\n", p.x, p.y, p.z);
        }
        for (const auto& tri : handrig::rig().triangles)
        {
            fprintf(f, "f %d %d %d\n", base + tri[0], base + tri[1], base + tri[2]);
        }
        base += static_cast<int>(posed.size());
    };
    mesh(rh, glm::mat4{1.f}, "hand");

    // The other hand, when this one cups it.
    const RigHand& otherHand = rigHands()[1 - hand];
    if (rh.held.cup && otherHand.drawn)
    {
        mesh(otherHand, glm::inverse(rh.rigToWorld) * otherHand.rigToWorld, "other");
    }

    // The spheres the solver tests the hand as, each an octahedron.
    za::Vector<glm::vec4> spheres;
    grasp::posedSpheres(rh.pose, spheres);
    fprintf(f, "o spheres\n");
    for (const glm::vec4& s : spheres)
    {
        const glm::vec3 c{s};
        for (const glm::vec3 d :
             {glm::vec3{1, 0, 0},
              glm::vec3{-1, 0, 0},
              glm::vec3{0, 1, 0},
              glm::vec3{0, -1, 0},
              glm::vec3{0, 0, 1},
              glm::vec3{0, 0, -1}})
        {
            const glm::vec3 p = drawnInRig(rh, c + d * s.w);
            fprintf(f, "v %f %f %f\n", p.x, p.y, p.z);
        }
        constexpr int faces[8][3] = {{0, 2, 4}, {2, 1, 4}, {1, 3, 4}, {3, 0, 4}, {2, 0, 5}, {1, 2, 5}, {3, 1, 5}, {0, 3, 5}};
        for (const auto& t : faces)
        {
            fprintf(f, "f %d %d %d\n", base + t[0], base + t[1], base + t[2]);
        }
        base += 6;
    }
    za::Vector<grasp::Triangle> tris;
    if (rh.held.shape) // (a ragdoll's limb: its own shape)
    {
        const glm::mat4 m = rh.held.toWorld;
        for (const grasp::Triangle& t : rh.held.shape->tris)
        {
            tris.pushBack({{glm::vec3{m * glm::vec4{t.p[0], 1.f}},
                            glm::vec3{m * glm::vec4{t.p[1], 1.f}},
                            glm::vec3{m * glm::vec4{t.p[2], 1.f}}}});
        }
    }
    if (rh.held.ent && rh.held.ent->model &&
        (!tris.empty() || grasp::worldTriangles(*rh.held.ent, rh.held.mirrored, rh.held.frame, tris)))
    {
        const glm::mat4 toRig = glm::inverse(rh.rigToWorld);
        fprintf(f, "o held\n");
        for (const grasp::Triangle& t : tris)
        {
            for (const glm::vec3& p : t.p)
            {
                const glm::vec3 q{toRig * glm::vec4{p, 1.f}};
                fprintf(f, "v %f %f %f\n", q.x, q.y, q.z);
            }
        }
        for (za::SizeT i = 0; i < tris.size(); i++)
        {
            fprintf(f,
                    "f %d %d %d\n",
                    base + static_cast<int>(3 * i),
                    base + static_cast<int>(3 * i + 1),
                    base + static_cast<int>(3 * i + 2));
        }
    }
    fclose(f);
    Con_Printf("vr_grasp_dump: %s\n", path);
}

bool hotspotAt(int hand, const glm::vec3& p, glm::vec3& out)
{
    const ViewEntity& ve   = entities().weapon[hand];
    const int         slot = weapons::slotForModel(ve.ent.model);
    if (!ve.ent.model || slot < 0 || slot == weapons::fistSlot())
    {
        return false;
    }
    out = glm::vec3{glm::inverse(hotspotFrame(ve.ent, ve.mirrored)) * glm::vec4{p, 1.f}};
    return true;
}

const DrawnWeapon& drawnWeapon(int hand)
{
    return drawnWeapons()[hand == 0 ? 0 : 1];
}

const DrawnWeapon& drawnWeaponOf(int seatIndex, int hand)
{
    return seatViewOf(seatIndex).drawnWeapons[hand == 0 ? 0 : 1];
}

bool drawnWeaponPlace(int hand, const qmodel_t* model, glm::vec3& origin, glm::vec3& angles)
{
    return drawnWeaponPlaceOf(-1, hand, model, origin, angles);
}

bool drawnWeaponPlaceOf(int seatIndex, int hand, const qmodel_t* model, glm::vec3& origin, glm::vec3& angles)
{
    if (hand < 0 || hand >= HAND_COUNT || !model)
    {
        return false;
    }
    const entity_t& e = seatViewOf(seatIndex).entities.weapon[hand].ent;
    if (e.model != model)
    {
        return false;
    }
    origin = glm::vec3{e.origin[0], e.origin[1], e.origin[2]};
    angles = glm::vec3{e.angles[0], e.angles[1], e.angles[2]};
    return true;
}

bool drawnIndexTip(int hand, glm::vec3& local)
{
    if (hand != 0 && hand != 1)
    {
        return false;
    }
    const IndexTip& t = indexTips()[hand];
    if (t.frame < 0 || host_framecount - t.frame > 2 || !rigHands()[hand].drawn)
    {
        return false;
    }
    local = t.local;
    return true;
}

bool drawnIndexTipStraight(int hand, glm::vec3& local)
{
    if (!drawnIndexTip(hand, local))
    {
        return false;
    }
    local = indexTips()[hand].straight;
    return true;
}

bool drawnFingerPoints(int hand, int finger, glm::vec3 out[4], glm::vec3& palm)
{
    if ((hand != 0 && hand != 1) || finger < 0 || finger >= handrig::FingerCount || !rigHands()[hand].drawn)
    {
        return false;
    }
    const RigHand& rh = rigHands()[hand];
    glm::vec3      points[4];
    grasp::fingerPoints(rh.pose, finger, rh.pose.curl[finger], points);
    for (int i = 0; i < 4; i++)
    {
        out[i] = glm::vec3{rh.rigToWorld * glm::vec4{drawnInRig(rh, points[i]), 1.f}};
    }
    palm = glm::vec3{rh.rigToWorld * glm::vec4{drawnInRig(rh, grasp::palmCentre()), 1.f}};
    return true;
}

const char* handPartName(HandPart part)
{
    constexpr const char* names[] = {"hand", "palm", "back of the hand", "knuckles", "fingers", "fingertips", "thumb"};
    const int             i       = static_cast<int>(part);
    return i >= 0 && i < static_cast<int>(sizeof(names) / sizeof(names[0])) ? names[i] : "hand";
}

namespace
{
// A rest vertex's part of the jointed hand: by the joint it follows most (the thumb's, a finger's knuckle ring, its
// last segment: the fingertips, the rest of a finger) or, on the palm, by its side (the palm's spheres' side: the palm;
// the other: the back of the hand). `palmMid`, `palmWay`: the palm's vertices' middle and the way to its palm side.
[[nodiscard]] int mainJoint(const handrig::Vertex& v)
{
    int best = 0;
    for (int i = 1; i < v.count && i < 4; i++)
    {
        best = v.weight[i] > v.weight[best] ? i : best;
    }
    return v.joint[best];
}

[[nodiscard]] HandPart restPart(const handrig::Vertex& v, const glm::vec3& palmMid, const glm::vec3& palmWay)
{
    const int j = mainJoint(v);
    if (j > 0 && j < handrig::data::numJoints)
    {
        const handrig::data::Joint& joint = handrig::data::joints[j];
        if (joint.finger == 0)
        {
            return HandPart::Thumb;
        }
        if (joint.kind == handrig::data::PartJoint && joint.index == 0)
        {
            return HandPart::Knuckles;
        }
        return joint.kind == handrig::data::SegmentJoint && joint.index == 3 ? HandPart::Fingertips : HandPart::Fingers;
    }
    return glm::dot(v.pos - palmMid, palmWay) >= 0.f ? HandPart::Palm : HandPart::Back;
}

// drawnHandSurface's parts of the jointed hand's vertices (restPart: the rig's at rest), for the rig's generation.
struct HandPartsCache
{
    bool                 made       = false;
    unsigned             generation = 0;
    za::Vector<HandPart> parts;
    auto                 members()
    {
        return mem::list(made, generation, parts);
    }
};
mem::Cache<HandPartsCache> handPartsCache{"view hand parts", mem::GameDirChange | mem::ModelSlots | mem::ModelReload};

} // namespace

int twoHandSpot(const hands::State& s, int hand, glm::vec3& at)
{
    const glm::vec3 fwd       = hands::forward(s.rot[hand]);
    int             best      = -1;
    bool            bestAims  = false;
    float           bestAlong = 0.f;
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        const WorldHotspot& w = worldHotspots()[hand][i];
        if (!weapons::isGripType(w.type) || i == magSpot()[hand])
        {
            continue;
        }
        const bool  aims  = w.type == weapons::HotspotType::Grip || w.def.cupAim;
        const float along = glm::dot(w.pos - s.pos[hand], fwd);
        if (best < 0 || (aims && !bestAims) || (aims == bestAims && along > bestAlong))
        {
            best      = i;
            bestAims  = aims;
            bestAlong = along;
        }
    }
    if (best >= 0)
    {
        at = worldHotspots()[hand][best].pos;
    }
    return best;
}

int chosenGripSpot(int hand, int& type)
{
    type = 0;
    if (hand < 0 || hand >= HAND_COUNT || chosenGrip()[hand] < 0 || chosenGrip()[hand] >= weapons::maxHotspots)
    {
        return -1;
    }
    type = static_cast<int>(worldHotspots()[hand][chosenGrip()[hand]].type);
    return chosenGrip()[hand];
}

glm::vec3 embedPinSeen(int hand)
{
    return embedPinSeenOf(hand);
}

glm::vec3 embedPinLead(int hand)
{
    return embedPinLeadOf(hand);
}

bool embedEasing(int hand)
{
    return embedPinEasingOf(hand);
}

bool onHeldBody(int hand)
{
    return limbEase()[hand].blend > 0.f;
}

bool drawnHandPose(int hand, glm::vec3& pos, glm::vec3& rot)
{
    const GhostDrawn& d = ghostDrawn()[hand];
    if (host_framecount - d.frame > 1)
    {
        return false;
    }
    pos = d.pos;
    rot = d.rot;
    return true;
}

bool drawnGripChannel(int hand, glm::vec3& centre, glm::vec3& dir)
{
    if (hand != 0 && hand != 1)
    {
        return false;
    }
    const RigHand& rh = rigHands()[hand];
    glm::vec3      cp, cd;
    float          radius = 0.f;
    if (!rh.drawn || !grasp::gripChannel(rh.pose, cp, cd, radius))
    {
        return false;
    }
    centre            = glm::vec3{rh.rigToWorld * glm::vec4{cp, 1.f}};
    const glm::vec3 d = glm::mat3{rh.rigToWorld} * cd;
    dir               = glm::length(d) > 1e-6f ? glm::normalize(d) : glm::vec3{0.f, 0.f, 1.f};
    return true;
}

bool drawnGrip(int hand, DrawnGrip& out)
{
    if ((hand != 0 && hand != 1) || !rigHands()[hand].drawn)
    {
        return false;
    }
    const RigHand& rh = rigHands()[hand];
    static_assert(handrig::FingerCount == 5 && handrig::jointsPerFinger == 3);
    for (int f = 0; f < handrig::FingerCount; f++)
    {
        for (int j = 0; j < handrig::jointsPerFinger; j++)
        {
            out.curl[f][j] = rh.pose.curl[f][j];
        }
    }
    out.thumb = rh.pose.metacarpal;
    out.held  = rh.held.shape != nullptr;
    if (out.held)
    {
        out.heldAt = glm::vec3{rh.held.toWorld[3]};
        out.heldUp = glm::normalize(glm::vec3{rh.held.toWorld[2]});
    }
    return true;
}

bool drawnHandSurface(int hand, za::Vector<glm::vec4>& out, za::Vector<HandPart>* parts, za::SizeT stride)
{
    out.clear();
    if (parts)
    {
        parts->clear();
    }
    if (hand != 0 && hand != 1)
    {
        return false;
    }
    const RigHand& rh = rigHands()[hand];
    if (rh.drawn)
    {
        // The mesh's vertices as drawn (as the index fingertip: view::drawnIndexTip).
        za::Vector<glm::vec3>& posed = scratch.surfaceVerts;
        handrig::vertices(rh.posed, posed, parts ? 1 : stride);
        for (const glm::vec3& p : posed)
        {
            out.pushBack(glm::vec4{glm::vec3{rh.rigToWorld * glm::vec4{drawnInRig(rh, p), 1.f}}, 0.f});
        }
        if (parts)
        {
            // Each vertex's part is the rig's at rest: found once per rig (its generation), not every frame.
            HandPartsCache& c = handPartsCache;
            if (!c.made || c.generation != handrig::generation() || c.parts.size() != posed.size())
            {
                c.made       = true;
                c.generation = handrig::generation();
                c.parts.clear();
                const handrig::Rig& rig = handrig::rig();
                glm::vec3           palmMid{0.f}, sphereMid{0.f};
                int                 n = 0;
                for (const handrig::Vertex& v : rig.vertices)
                {
                    if (mainJoint(v) == 0)
                    {
                        palmMid += v.pos;
                        n++;
                    }
                }
                palmMid /= static_cast<float>(za::max(n, 1));
                for (const handrig::Sphere& sp : rig.palmSpheres)
                {
                    sphereMid += sp.c;
                }
                sphereMid /= static_cast<float>(za::max(static_cast<int>(rig.palmSpheres.size()), 1));
                const glm::vec3 palmWay = sphereMid - palmMid;
                for (za::SizeT i = 0; i < posed.size(); i++)
                {
                    c.parts.pushBack(i < rig.vertices.size() ? restPart(rig.vertices[i], palmMid, palmWay) : HandPart::Hand);
                }
            }
            for (const HandPart p : c.parts)
            {
                parts->pushBack(p);
            }
        }
        return !out.empty();
    }
    const view::ViewEntity& he = entities().hand[hand];
    const hands::State&     s  = hands::current();
    if (!he.visible || !he.ent.model || !s.valid)
    {
        return false;
    }
    // The old models: three spheres along the hand (as vr_body_collide's: selfCollideDrawn).
    const avatar::HandPose hp = drawnHand(s, hand);
    const float            k  = units::metresToUnits() * units::bodyScale();
    for (const float along : {0.035f, 0.065f, 0.095f})
    {
        out.pushBack(glm::vec4{hp.wrist + hp.forward * (along * k), 0.032f * k});
        if (parts)
        {
            parts->pushBack(HandPart::Hand);
        }
    }
    return true;
}

glm::vec3 handPress(int hand)
{
    return hand == 0 || hand == 1 ? weaponPressed()[hand] : glm::vec3{0.f};
}

glm::vec3 takePropPush(int hand, const entity_t& prop)
{
    if (hand != 0 && hand != 1)
        return glm::vec3{0.f};
    auto& rh = rigHands()[hand];
    if (rh.propAgainst != &prop)
        return glm::vec3{0.f};
    const auto offset = rh.pushed;
    rh.pushed         = glm::vec3{0.f};
    rh.propAgainst    = nullptr;
    return offset;
}

glm::vec3 heldOutOf(int hand, int ent)
{
    if ((hand != 0 && hand != 1) || ent <= 0 || ent >= cl_max_edicts || !vr_hand_collide_props_keep_out.value ||
        held::heldAlone(1 - hand) != ent)
    {
        return glm::vec3{0.f};
    }
    const RigHand& rh = rigHands()[hand];
    if (rh.propAgainst != &cl_entities[ent] || !rh.weaponTouching)
    {
        return glm::vec3{0.f};
    }
    return rh.pushed - weaponPressed()[1 - hand]; // (the hand off the prop as drawn: each moved apart)
}

WeaponHotspot weaponHotspot(int hand, int index)
{
    if (hand < 0 || hand > 1 || index < 0 || index >= weapons::maxHotspots || !entities().weapon[hand].visible)
    {
        return {};
    }
    const WorldHotspot& w   = worldHotspots()[hand][index];
    const glm::vec3     pos = w.type == weapons::HotspotType::Blade ? glm::mix(w.pos, w.end, 0.5f) : w.pos;
    return {static_cast<int>(w.type), pos, w.bias, w.share};
}

// vr_admelee_spine: an AD sword in a hand (vr_admelee.cpp: a curved one's points, QC VR_Melee_At): its blade's spine as
// drawn, in the world, at shares 0.27, 0.57, 0.86 and 1 of the line from the hand to its tip ("admelee spine:" lines;
// QC's own points for the same shares: vr_ad_test 126).
void adMeleeSpine_f()
{
    const hands::State& s = hands::current();
    for (int hand = 0; hand < 2; hand++)
    {
        WeaponFrame wf;
        if (!s.valid || !weaponFrame(s, hand, wf) || !wf.model)
        {
            continue;
        }
        for (const float f : {0.27f, 0.57f, 0.86f, 1.f})
        {
            glm::vec3 p, l;
            if (!admelee::spineAt(wf.model->name, f, p, l))
            {
                Con_Printf("admelee spine: hand %d: %s is not an AD sword\n", hand, wf.model->name);
                break;
            }
            const glm::vec3 w{wf.modelToWorld * glm::vec4{p, 1.f}};
            const glm::vec3 off = w - glm::vec3{wf.modelToWorld * glm::vec4{l, 1.f}};
            Con_Printf("admelee spine: hand %d %.2f drawn at %.2f %.2f %.2f, off its line %.2f %.2f %.2f\n",
                       hand,
                       f,
                       w.x,
                       w.y,
                       w.z,
                       off.x,
                       off.y,
                       off.z);
        }
    }
}

void hotspotFit_f()
{
    const hands::State& s = hands::current();
    WeaponFrame         wf;
    if (!s.valid || !weaponFrame(s, HAND_MAIN, wf))
    {
        Con_Printf("vr_hotspot_fit: hold a weapon in the main hand\n");
        return;
    }
    const glm::mat4 inv = glm::inverse(wf.modelToWorld);
    const glm::vec3 hand{inv * glm::vec4{s.pos[HAND_MAIN], 1.f}};
    const glm::vec3 fist{inv * glm::vec4{wf.fist, 1.f}};
    const float     m = units::metresToUnits();
    Con_Printf("vr_hotspot_fit: %s: the hand at %.2f %.2f %.2f, the drawn fist at %.2f %.2f %.2f (model)\n",
               wf.model->name,
               hand.x,
               hand.y,
               hand.z,
               fist.x,
               fist.y,
               fist.z);
    if (s.muzzleValid[HAND_MAIN])
    {
        const glm::vec3 tip{inv * glm::vec4{s.muzzle[HAND_MAIN], 1.f}};
        Con_Printf("vr_hotspot_fit: the tip at %.2f %.2f %.2f (model), %.1f cm from the hand, %.1f from the fist\n",
                   tip.x,
                   tip.y,
                   tip.z,
                   glm::distance(s.muzzle[HAND_MAIN], s.pos[HAND_MAIN]) / m * 100.f,
                   glm::distance(s.muzzle[HAND_MAIN], wf.fist) / m * 100.f);
    }
    glm::vec3 fwd, right, up;
    // The tracking space's axes (the play space's yaw, not the view's): the mock's.
    hands::angleVectors(glm::vec3{0.f, hands::playSpaceYaw(), 0.f}, fwd, right, up);
    const auto report = [&](int i, const char* what, const glm::vec3& at)
    {
        const glm::vec3 d = (at - s.pos[HAND_OFF]) / m;
        const glm::vec3 mp{inv * glm::vec4{at, 1.f}};
        Con_Printf(
            "vr_hotspot_fit: hotspot %d %s at %.2f %.2f %.2f (model); from the off hand: right %.3f up %.3f "
            "back %.3f m\n",
            i + 1,
            what,
            mp.x,
            mp.y,
            mp.z,
            glm::dot(d, right),
            glm::dot(d, up),
            -glm::dot(d, fwd));
    };
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        const WorldHotspot& w = worldHotspots()[HAND_MAIN][i];
        if (w.type == weapons::HotspotType::Blade)
        {
            report(i, "(blade) its near end", w.pos);
            report(i, "(blade) its middle", glm::mix(w.pos, w.end, 0.5f));
            report(i, "(blade) its far end", w.end);
        }
        else if (w.type != weapons::HotspotType::None)
        {
            report(i, w.type == weapons::HotspotType::Cup ? "(cup)" : "(grip)", w.pos);
        }
    }
}

void hotspotHere_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_weapon_hotspot_here <1..4> [<type 0..3>] [main|off]\n");
        return;
    }
    const int index = CLAMP(1, Q_atoi(Cmd_Argv(1)), weapons::maxHotspots) - 1;
    const int type  = Cmd_Argc() >= 3 ? CLAMP(0, Q_atoi(Cmd_Argv(2)), 3) : 1;
    const int hand  = Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(3), "off") ? HAND_OFF : HAND_MAIN;
    const int slot  = weapons::slotForModel(entities().weapon[hand].ent.model);
    glm::vec3 p;
    // A cup is where the other hand's palm is (round 21, third pass).
    const glm::vec3 at = type == static_cast<int>(weapons::HotspotType::Cup)
                             ? hands::palmPoint(hands::current(), 1 - hand)
                             : hands::current().pos[1 - hand];
    if (slot < 0 || !hotspotAt(hand, at, p))
    {
        Con_Printf("vr_weapon_hotspot_here: no weapon in the %s hand\n", hand == HAND_MAIN ? "main" : "off");
        return;
    }
    weapons::Hotspot h = weapons::hotspot(slot, index);
    h.type             = static_cast<weapons::HotspotType>(type);
    h.pos              = type ? p : glm::vec3{0.f};
    weapons::setHotspot(slot, index, h);
    Con_Printf("vr_weapon_hotspot_here: %s hotspot %d: type %d at %.2f %.2f %.2f\n",
               entities().weapon[hand].ent.model->name,
               index + 1,
               type,
               p.x,
               p.y,
               p.z);
}

// vr_anchor_where: each hand's weapon as drawn this frame, its anchors (the muzzle, the ammo button and screen with
// their offsets) and its magazine's and well's places (moved by their mount's anchor), in the world and in the gun's
// own frame (its drawn matrix undone: what the anchors alone decide, the gun's motion taken out). For comparing builds
// and checking a model edit in the game (Debug > Reports > Weapon Anchors).
void anchorWhere_f()
{
    for (int hand = 0; hand < 2; hand++)
    {
        const ViewEntity& ve   = entities().weapon[hand];
        const int         slot = ve.ent.model ? weapons::slotForModel(ve.ent.model) : -1;
        if (!ve.visible || slot < 0 || ve.ent.model->type != mod_alias)
        {
            Con_Printf("anchors hand %d: no weapon\n", hand);
            continue;
        }
        float m[16];
        render::anchorMatrix(ve, glm::vec3{0.f}, m);
        const glm::mat4 toLocal = glm::inverse(
            glm::mat4{glm::vec4{m[0], m[1], m[2], m[3]},
                      glm::vec4{m[4], m[5], m[6], m[7]},
                      glm::vec4{m[8], m[9], m[10], m[11]},
                      glm::vec4{m[12], m[13], m[14], m[15]}});
        const auto print = [&](const char* what, const glm::vec3& w)
        {
            const glm::vec3 l{toLocal * glm::vec4{w, 1.f}};
            Con_Printf("anchors hand %d %s frame %d %s %.4f %.4f %.4f local %.4f %.4f %.4f\n",
                       hand,
                       ve.ent.model->name,
                       ve.ent.frame,
                       what,
                       w.x,
                       w.y,
                       w.z,
                       l.x,
                       l.y,
                       l.z);
        };
        print("muzzle",
              anchorPosition(ve,
                             weapons::anchor(slot, Key::MuzzleAnchor),
                             weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ)));
        print("button",
              anchorPosition(ve,
                             weapons::anchor(slot, Key::WpnButtonAnchor),
                             weapons::vec(slot, Key::WpnButtonX, Key::WpnButtonY, Key::WpnButtonZ)));
        print("text",
              screenPosition(ve,
                             weapons::anchor(slot, Key::WpnTextAnchor),
                             weapons::vec(slot, Key::WpnTextX, Key::WpnTextY, Key::WpnTextZ)));
        for (const ViewEntity* part : {&entities().mag[hand], &entities().well[hand]})
        {
            if (part->visible && part->ent.model)
            {
                print(part->ent.model->name, geom::vec(part->ent.origin));
            }
        }
    }
}
// vr_dumpview: lists the VR view entities.
void holsterPoseCheck(weapons::HolsterKind kind,
                      const qmodel_t*      model,
                      const glm::vec3&     inPos,
                      const glm::vec3&     inFwd,
                      const glm::vec3&     inUp)
{
    if (posing::active())
    {
        Con_Printf("vr_pose_check: leave the posing mode first\n");
        return;
    }
    static constexpr const char* names[HolsterCount] =
        {"left hip", "right hip", "left upper", "right upper", "left shoulder", "right shoulder"};
    const int  slot   = weapons::slotForModel(model);
    const auto turnOf = [](const glm::vec3& f, const glm::vec3& u)
    {
        const glm::vec3 x = glm::normalize(f);
        const glm::vec3 z = glm::normalize(u - x * glm::dot(u, x));
        return glm::mat3{x, glm::cross(z, x), z};
    };
    int found = 0;
    for (int h = 0; h < HolsterCount; h++)
    {
        const HolsterSeen& seen = holsterSeen()[h];
        if (!seen.valid || seen.floating || seen.kind != kind || seen.slot != slot || slot < 0)
        {
            continue;
        }
        const glm::vec3 pos   = inHolsterFrame(seen.frame, seen.weaponPos - seen.pivot);
        const glm::mat3 now   = turnOf(inHolsterFrame(seen.frame, seen.weaponTurn[0]),
                                       inHolsterFrame(seen.frame, seen.weaponTurn[2]));
        const glm::quat q     = glm::quat_cast(glm::transpose(turnOf(inFwd, inUp)) * now);
        const float     angle = glm::degrees(2.f * za::atan2(glm::length(glm::vec3{q.x, q.y, q.z}), za::fabs(q.w)));
        Con_Printf(
            "vr_pose_check: %s holster: the weapon %.4f units and %.4f degrees from the pose set (at %.2f %.2f %.2f "
            "in it; set at %.2f %.2f %.2f)\n",
            names[h],
            static_cast<double>(glm::distance(pos, inPos)),
            static_cast<double>(angle),
            static_cast<double>(pos.x),
            static_cast<double>(pos.y),
            static_cast<double>(pos.z),
            static_cast<double>(inPos.x),
            static_cast<double>(inPos.y),
            static_cast<double>(inPos.z));
        found++;
    }
    if (!found)
    {
        Con_Printf("vr_pose_check: no holster of the kind posed holds %s now: holster it there\n",
                   model ? model->name : "it");
    }
}

void posingCheck(bool             weaponTarget,
                 int              weaponHand,
                 const glm::mat4& rigInWeapon,
                 const glm::vec3* palmInWeapon,
                 const glm::mat4& rigWorld)
{
    const int         hand   = weaponTarget ? weaponHand : 1 - weaponHand;
    const ViewEntity& weapon = entities().weapon[weaponHand];
    const RigHand&    rh     = rigHands()[hand];
    if (!weapon.visible || !rh.drawn || posing::active())
    {
        Con_Printf("vr_pose_check: hold the weapon in the %s hand (out of the posing mode)\n",
                   weaponHand == HAND_MAIN ? "main" : "off");
        return;
    }
    const glm::mat4  hs        = hotspotFrame(weapon.ent, weapon.mirrored);
    const glm::mat4  predicted = hs * rigInWeapon;
    const glm::mat4& actual    = rh.rigToWorld;
    const auto       turnOf    = [](const glm::mat4& m)
    {
        return glm::mat3{glm::normalize(glm::vec3{m[0]}), glm::normalize(glm::vec3{m[1]}), glm::normalize(glm::vec3{m[2]})};
    };
    const glm::quat q     = glm::quat_cast(glm::transpose(turnOf(predicted)) * turnOf(actual));
    const float     angle = glm::degrees(2.f * za::atan2(glm::length(glm::vec3{q.x, q.y, q.z}), za::fabs(q.w)));
    const float     moved = glm::distance(glm::vec3{predicted[3]}, glm::vec3{actual[3]});
    const glm::vec3 palm{actual * glm::vec4{drawnInRig(rh, grasp::palmCentre()), 1.f}};
    const float palmMoved = palmInWeapon ? glm::distance(glm::vec3{hs * glm::vec4{*palmInWeapon, 1.f}}, palm) : -1.f;
    // The weapon where the pose puts it from the hand: its muzzle (its far end) against where it is.
    const hands::State& s           = hands::current();
    float               muzzleMoved = -1.f;
    if (s.muzzleValid[weaponHand])
    {
        const glm::mat4 weaponFromHand = actual * glm::inverse(rigInWeapon);
        const glm::vec3 muzzleInWeapon{glm::inverse(hs) * glm::vec4{s.muzzle[weaponHand], 1.f}};
        muzzleMoved = glm::distance(glm::vec3{weaponFromHand * glm::vec4{muzzleInWeapon, 1.f}}, s.muzzle[weaponHand]);
    }
    Con_Printf("pose check (%s, %s hand%s): hand %.4f units %.4f deg from the pose, muzzle %.4f units, drawn palm %s\n",
               weaponTarget ? "the weapon" : "a hotspot",
               hand == HAND_MAIN ? "main" : "off",
               weaponTarget || twohand::helping(hand) ? "" : ", NOT holding a hotspot",
               moved,
               angle,
               muzzleMoved,
               palmInWeapon ? va("%.4f units", palmMoved) : "not compared (the hand wasn't seen solved after the set)");
    // Where the weapon's hand is drawn in the world against where it was while posing (the same only with the
    // controller, and the player, where they were: the weapon's angle offsets are Euler angles added to the hand's, so
    // the hand and weapon together sit a little differently on a tilted controller).
    if (!weaponTarget)
    {
        return;
    }
    const glm::quat w = glm::quat_cast(glm::transpose(turnOf(rigWorld)) * turnOf(actual));
    Con_Printf("  in the world: %.4f units %.4f deg from where it was drawn while posing\n",
               glm::distance(glm::vec3{rigWorld[3]}, glm::vec3{actual[3]}),
               glm::degrees(2.f * za::atan2(glm::length(glm::vec3{w.x, w.y, w.z}), za::fabs(w.w))));
}

void dumpView_f()
{
    const hands::State& s = hands::current();
    Con_Printf("hands valid %d  player (%.1f %.1f %.1f)  main (%.1f %.1f %.1f)  off (%.1f %.1f %.1f)%s\n",
               s.valid,
               s.playerOrigin.x,
               s.playerOrigin.y,
               s.playerOrigin.z,
               s.pos[1].x,
               s.pos[1].y,
               s.pos[1].z,
               s.pos[0].x,
               s.pos[0].y,
               s.pos[0].z,
               twohand::helping(HAND_OFF) ? ", the off hand helping" : "");

    for (int h = 0; h < 2; h++)
    {
        Con_Printf("%s hand at (%.4f %.4f %.4f) angles (%.4f %.4f %.4f), controller at (%.4f %.4f %.4f) aim (%.4f %.4f %.4f)\n",
                   h == HAND_MAIN ? "main" : "off",
                   s.pos[h].x,
                   s.pos[h].y,
                   s.pos[h].z,
                   s.rot[h].x,
                   s.rot[h].y,
                   s.rot[h].z,
                   s.controllerPos[h].x,
                   s.controllerPos[h].y,
                   s.controllerPos[h].z,
                   s.aimRot[h].x,
                   s.aimRot[h].y,
                   s.aimRot[h].z);
        Con_Printf("%s grip (Show Controller) at (%.4f %.4f %.4f) angles (%.4f %.4f %.4f), %.2f cm from the controller\n",
                   h == HAND_MAIN ? "main" : "off",
                   s.gripPos[h].x,
                   s.gripPos[h].y,
                   s.gripPos[h].z,
                   s.gripRot[h].x,
                   s.gripRot[h].y,
                   s.gripRot[h].z,
                   glm::distance(s.gripPos[h], s.controllerPos[h]) / (0.01f * units::metresToUnits()));
        if (rigHands()[h].drawn)
        {
            const glm::vec3 palm{rigHands()[h].rigToWorld * glm::vec4{drawnInRig(rigHands()[h], grasp::palmCentre()), 1.f}};
            Con_Printf("%s drawn palm at (%.4f %.4f %.4f)\n", h == HAND_MAIN ? "main" : "off", palm.x, palm.y, palm.z);
        }
        // The grab test's fist, and the open hand, in the hand's frame (cm from its point: forward, left, up): how far
        // each reaches along each axis.
        za::Vector<glm::vec4> fist, open;
        if (emptyHandSpheres(s, h, true, fist) && emptyHandSpheres(s, h, false, open))
        {
            const float cm = 100.f / units::metresToUnits();
            for (const auto& [name, spheres] : {za::Pair{"fist", &fist}, za::Pair{"open hand", &open}})
            {
                glm::vec3 lo{1e9f}, hi{-1e9f};
                for (const glm::vec4& sp : *spheres)
                {
                    lo = glm::min(lo, glm::vec3{sp} - sp.w);
                    hi = glm::max(hi, glm::vec3{sp} + sp.w);
                }
                Con_Printf("%s %s: %d spheres, forward %.1f..%.1f cm, left %.1f..%.1f, up %.1f..%.1f of the hand's point\n",
                           h == HAND_MAIN ? "main" : "off",
                           name,
                           static_cast<int>(spheres->size()),
                           lo.x * cm,
                           hi.x * cm,
                           lo.y * cm,
                           hi.y * cm,
                           lo.z * cm,
                           hi.z * cm);
            }
            const glm::vec3 palm{
                glm::transpose(held::axesFromAngles(&s.rot[h][0], true)) *
                (glm::vec3{rigPlacement(h,
                                        s.pos[h],
                                        basisAngles(anglesBasis(s.rot[h]) *
                                                    anglesBasis(weaponAngleOffsets(weapons::fistSlot(), h == HAND_OFF))),
                                        h == HAND_OFF,
                                        nullptr) *
                           glm::vec4{grasp::palmCentre(), 1.f}} -
                 s.pos[h])};
            Con_Printf("%s palm's middle: forward %.1f cm, left %.1f, up %.1f of the hand's point\n",
                       h == HAND_MAIN ? "main" : "off",
                       palm.x * cm,
                       palm.y * cm,
                       palm.z * cm);
        }
        if (s.grip2HValid[h])
        {
            Con_Printf("%s weapon foregrip (%.1f %.1f %.1f)\n",
                       h == HAND_MAIN ? "main" : "off",
                       s.grip2H[h].x,
                       s.grip2H[h].y,
                       s.grip2H[h].z);
        }
        Con_Printf("%s hand: two-handed %.2f, virtual stock %.2f, helping %d, empty %d, weapon %d clip %d, flick reload %s\n",
                   h == HAND_MAIN ? "main" : "off",
                   twohand::transition(h),
                   twohand::stock(h),
                   twohand::helping(h) ? 1 : 0,
                   held::handEmpty(h) ? 1 : 0,
                   cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPON : protocol::STAT_QVR_WEAPON2],
                   cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONCLIP : protocol::STAT_QVR_WEAPONCLIP2],
                   twohand::flickAllowed(h) ? "allowed" : "not allowed");
        if (s.muzzleValid[h])
        {
            Con_Printf("%s weapon muzzle (%.4f %.4f %.4f), %.1f units from the hand%s\n",
                       h == HAND_MAIN ? "main" : "off",
                       s.muzzle[h].x,
                       s.muzzle[h].y,
                       s.muzzle[h].z,
                       glm::distance(s.muzzle[h], s.pos[h]),
                       twohand::bladeGrip(h) ? ", held two-handed by its blade" : "");
        }
        const HandInput& in = tracking().input.hands[h];
        Con_Printf("%s hand: trigger %.2f grip %.2f thumb %d, curls %.1f %.1f %.1f %.1f %.1f\n",
                   h == HAND_MAIN ? "main" : "off",
                   in.triggerValue,
                   in.gripValue,
                   in.thumbTouch,
                   fingerFrames()[h][FingerThumb],
                   fingerFrames()[h][FingerIndex],
                   fingerFrames()[h][FingerMiddle],
                   fingerFrames()[h][FingerRing],
                   fingerFrames()[h][FingerPinky]);
        Con_Printf("  finger tweaks %+.2f %+.2f %+.2f %+.2f %+.2f\n",
                   fingerBias()[h][FingerThumb],
                   fingerBias()[h][FingerIndex],
                   fingerBias()[h][FingerMiddle],
                   fingerBias()[h][FingerRing],
                   fingerBias()[h][FingerPinky]);
    }

    if (body::pouchEnabled())
    {
        const glm::vec3 pouch = body::pouchPosition(s);
        Con_Printf("grenade pouch at (%.2f %.2f %.2f), reach %.1f: main hand %.1f units off (hotspot %d), off hand %.1f (%d)\n",
                   pouch.x,
                   pouch.y,
                   pouch.z,
                   body::pouchReach(),
                   glm::distance(s.pos[HAND_MAIN], pouch),
                   s.hotspot[HAND_MAIN],
                   glm::distance(s.pos[HAND_OFF], pouch),
                   s.hotspot[HAND_OFF]);
    }

    if (body::ammoPouchEnabled())
    {
        const glm::vec3 pouch = body::ammoPouchPosition(s);
        Con_Printf("ammo pouch at (%.2f %.2f %.2f), reach %.1f: main hand %.1f units off (hotspot %d), off hand %.1f (%d)\n",
                   pouch.x,
                   pouch.y,
                   pouch.z,
                   body::ammoPouchReach(),
                   glm::distance(s.pos[HAND_MAIN], pouch),
                   s.hotspot[HAND_MAIN],
                   glm::distance(s.pos[HAND_OFF], pouch),
                   s.hotspot[HAND_OFF]);
        // What it holds (vr_pouchitems.cpp): its leather's frame, the rounds placed in it, the first one's skin and model.
        const int       rounds = ammoPouchItemCount();
        const entity_t& first  = entities().ammoPouchItem[0].ent;
        const glm::vec3 lag    = pouchitems::wobble();
        Con_Printf("ammo pouch: frame %d rounds %d skin %d %s wobble %.3f %.3f %.3f\n",
                   entities().ammoPouch.ent.frame,
                   rounds,
                   rounds ? first.skinnum : 0,
                   rounds && first.model ? first.model->name : "-",
                   lag.x,
                   lag.y,
                   lag.z);
        // The nail magazines' top nails (vr_view.cpp magFrame: 0 two, 1 one, 2 none): the first and last in the pouch,
        // and the ones seated in the hands' guns.
        const entity_t&         last   = entities().ammoPouchItem[za::max(rounds - 1, 0)].ent;
        const view::ViewEntity* seated = entities().mag;
        Con_Printf("magazine frames: pouch first %d last %d, seated main %d (%s) off %d (%s)\n",
                   rounds ? first.frame : -1,
                   rounds ? last.frame : -1,
                   seated[HAND_MAIN].visible ? seated[HAND_MAIN].ent.frame : -1,
                   seated[HAND_MAIN].visible ? seated[HAND_MAIN].ent.model->name : "-",
                   seated[HAND_OFF].visible ? seated[HAND_OFF].ent.frame : -1,
                   seated[HAND_OFF].visible ? seated[HAND_OFF].ent.model->name : "-");
        // Each round in the pouch, frame/skin (a split pouch's halves told apart by their skins: ammomags).
        Con_Printf("ammo pouch items:");
        for (int i = 0; i < rounds; ++i)
        {
            Con_Printf(" %d/%d", entities().ammoPouchItem[i].ent.frame, entities().ammoPouchItem[i].ent.skinnum);
        }
        Con_Printf("\n");
        glm::vec3 centre;
        if (ammoPouchCentre(centre))
        {
            Con_Printf("ammo pouch collection centre (%.3f %.3f %.3f), %.3f units from reach point\n",
                       centre.x,
                       centre.y,
                       centre.z,
                       glm::distance(centre, pouch));
        }
    }

    int i = 0;
    forEachEntity([&](ViewEntity& ve)
    {
        const entity_t& e = ve.ent;
        Con_Printf("%2d %-24s vis %d mir %d frame %d skin %d org (%.3f %.3f %.3f) ang (%.0f %.0f %.0f)\n",
                   i++,
                   e.model ? e.model->name : "-",
                   ve.visible,
                   ve.mirrored,
                   e.frame,
                   e.skinnum,
                   e.origin[0],
                   e.origin[1],
                   e.origin[2],
                   e.angles[0],
                   e.angles[1],
                   e.angles[2]);
    });
}

bool previewGripMove(const hands::State& s, int hand, glm::vec3& worldMove)
{
    glm::vec3 cp, cd;
    float     radius;
    if (!s.valid || !handrig::usable(viewModel(handrig::modelName())) || !rigHands()[hand].drawn ||
        !grasp::gripChannel(rigHands()[hand].pose, cp, cd, radius))
    {
        return false;
    }
    // The empty hand as it is drawn on the calibrated controller (with the fist's own Hand and Weapon Together offset),
    // whatever the hand holds now.
    const bool mirrored = hand == HAND_OFF;
    const int  fist     = weapons::fistSlot();
    glm::vec3  pos = s.calibratedPos[hand], rot = s.calibratedRot[hand];
    glm::mat3  turn{1.f};
    hands::wholeOffset(fist, hand, pos, rot, turn);
    const glm::vec3 handRot = basisAngles(anglesBasis(rot) * anglesBasis(weaponAngleOffsets(fist, mirrored)));
    const glm::vec3 channel{rigPlacement(hand, pos, handRot, mirrored, nullptr) * glm::vec4{cp, 1.f}};
    glm::vec3       c;
    glm::mat3       b;
    controllerPreviewPose(s, hand, c, b);
    worldMove = c - channel;
    return true;
}

// vr_reload_pouch_mags (Debug > Tests; pouch reloading's magazine guns, vr_reload_pouch_mag_*): each magazine the ammo
// pouch shows, its top as drawn (its mesh) against where the reload finds it (ammoPouchMagSlots: QC's way) and against the
// rounds' row's top middle (the old target, vr_reload_pouch_mag_slots 0), in cm out of the body, to the left and up; and
// each hand's gun's load point against the nearest one drawn (across it, over its top, the well's cosine along it).
void pouchMags_f()
{
    glm::vec3 drawn[pouchitems::magsMost], found[pouchitems::magsMost], box[4], up, foundUp;
    if (!ammoPouchRounds(box))
    {
        Con_Printf("pouchmags: no ammo pouch\n");
        return;
    }
    const int   n  = ammoPouchMags(drawn, up);
    const int   m  = ammoPouchMagSlots(found, foundUp);
    const float cm = 100.f / units::metresToUnits();
    glm::vec3   ax[3];
    for (int i = 0; i < 3; i++)
    {
        ax[i] = glm::length(box[i + 1]) > 1e-6f ? glm::normalize(box[i + 1]) : glm::vec3{0.f};
    }
    const auto parts = [&](const glm::vec3& d)
    { return glm::vec3{glm::dot(d, ax[0]), glm::dot(d, ax[1]), glm::dot(d, ax[2])} * cm; };
    Con_Printf("pouchmags: kind %d, %d left, frame %d: %d drawn, %d found\n",
               cl.stats[protocol::STAT_QVR_POUCHKIND],
               cl.stats[protocol::STAT_QVR_POUCHCOUNT],
               entities().ammoPouch.ent.frame,
               n,
               m);
    const glm::vec3 old = box[0] + box[3];
    for (int j = 0; j < n; j++)
    {
        const glm::vec3 a = j < m ? parts(found[j] - drawn[j]) : glm::vec3{0.f};
        const glm::vec3 b = parts(old - drawn[j]);
        Con_Printf(
            "pouchmags: magazine %d at %.2f %.2f %.2f: found off it %.2f %.2f %.2f cm (%.2f); the row's top middle "
            "%.2f %.2f %.2f cm (%.2f)\n",
            j,
            drawn[j].x,
            drawn[j].y,
            drawn[j].z,
            a.x,
            a.y,
            a.z,
            glm::length(a),
            b.x,
            b.y,
            b.z,
            glm::length(b));
    }
    const hands::State& s = hands::current();
    for (int h = 0; h < 2; h++)
    {
        if (!s.loadPortValid[h] || n == 0)
        {
            continue;
        }
        int   best  = 0;
        float bestD = 1e9f, across = 0.f, over = 0.f;
        for (int j = 0; j < n; j++)
        {
            const glm::vec3 d   = s.loadPort[h] - drawn[j];
            const float     hgt = glm::dot(d, up);
            const float     acr = glm::length(d - up * hgt);
            if (za::max(acr, za::fabs(hgt)) < bestD)
            {
                bestD  = za::max(acr, za::fabs(hgt));
                best   = j;
                across = acr;
                over   = hgt;
            }
        }
        Con_Printf(
            "pouchmags: hand %d's load point at magazine %d: %.2f cm across it, %.2f cm over its top, cosine %.2f "
            "along it\n",
            h,
            best,
            across * cm,
            over * cm,
            glm::dot(s.loadPortAxis[h], up));
    }
}
// vr_aim_check: per armed hand, where its shots go against its drawn barrel and the controller's calibrated aim (the
// Show Controller Laser's red, green and white, in degrees), with each one's pitch, and the wrist's bend (the drawn
// hand's forward against the forearm's, as last posed). The shots are the move's (weapons::shotAngles of the hand).
void aimCheck_f()
{
    const hands::State& s   = hands::current();
    const auto          deg = [](const glm::vec3& a, const glm::vec3& b)
    { return glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(a), glm::normalize(b)), -1.f, 1.f))); };
    const auto pitchOf = [](const glm::vec3& d) { return glm::degrees(za::asin(za::clamp(d.z, -1.f, 1.f))); };
    for (int h = 0; h < 2; h++)
    {
        const int            slot = weapons::heldSlot(h);
        const char*          name = h == HAND_MAIN ? "main" : "off";
        float                bend = -1.f;
        avatar::ForearmFrame ff;
        if (avatar::forearmFrame(h, 1.f, ff))
        {
            bend = deg(ff.axes[0], ff.hand[0]);
        }
        if (slot < 0 || slot == weapons::fistSlot() || !s.muzzleValid[h])
        {
            Con_Printf("aim_check: %s hand unarmed, wrist bend %.1f\n", name, bend);
            continue;
        }
        const glm::vec3 shot   = hands::forward(weapons::shotAngles(s.rot[h], slot, h == HAND_OFF));
        const glm::vec3 aim    = hands::forward(s.aimRot[h]);
        const glm::vec3 barrel = glm::normalize(glm::vec3{hotspotFrame(entities().weapon[h].ent, h == HAND_OFF)[0]});
        Con_Printf(
            "aim_check: %s hand slot %d: shot-barrel %.2f deg, shot-aim %.2f, barrel-aim %.2f; pitch shot %.2f "
            "barrel %.2f aim %.2f; wrist bend %.1f\n",
            name,
            slot,
            deg(shot, barrel),
            deg(shot, aim),
            deg(barrel, aim),
            pitchOf(shot),
            pitchOf(barrel),
            pitchOf(aim),
            bend);
        // Each direction in the frame of the hand the weapon was drawn from this frame (drawnAs: forward, left, up; the
        // hand still moving, hands::State::rot is a frame on), as up and left angles: the shots (from that hand), the
        // barrel and the sight line (rear to front sight, as drawn). All rigid with the hand: the same whatever its roll.
        const glm::vec3 drawnRot  = drawnAs()[h].rot;
        const glm::mat3 hb        = hands::basisOf(drawnRot);
        const glm::vec3 drawnShot = hands::forward(weapons::shotAngles(drawnRot, slot, h == HAND_OFF));
        const auto      local     = [&](const glm::vec3& d)
        {
            const glm::vec3 l = glm::transpose(hb) * glm::normalize(d);
            return glm::vec2{glm::degrees(za::asin(za::clamp(l.z, -1.f, 1.f))), glm::degrees(za::atan2(l.y, l.x))};
        };
        glm::vec3         sight{0.f};
        view::WeaponFrame wf;
        if (const sightalign::SightLine line = view::weaponFrame(s, h, wf) ? sightalign::sightLine(wf.model)
                                                                           : sightalign::SightLine{};
            line.valid)
        {
            sight = glm::vec3{wf.modelToWorld * glm::vec4{line.front, 1.f}} -
                    glm::vec3{wf.modelToWorld * glm::vec4{line.rear, 1.f}};
        }
        const bool      hasSight = sight != glm::vec3{0.f};
        const glm::vec2 ls = local(drawnShot), lb = local(barrel), lv = hasSight ? local(sight) : glm::vec2{0.f};
        Con_Printf(
            "aim_check: %s hand in the hand's frame (up, left): shot %.2f %.2f barrel %.2f %.2f sight %.2f %.2f%s; "
            "shot-barrel %.2f shot-sight %.2f\n",
            name,
            ls.x,
            ls.y,
            lb.x,
            lb.y,
            lv.x,
            lv.y,
            hasSight ? "" : " (none)",
            deg(drawnShot, barrel),
            hasSight ? deg(drawnShot, sight) : 0.f);
    }
}

// vr_hand_check: per hand (armed, a melee weapon or empty), what is drawn against the controller's own grip pose as the
// runtime gives it (hands::State::gripRot, gripPos: the pose Show Controller's ghost is drawn from, its preview offsets
// composed on it): the hand's aim frame (hands::State::rot), the drawn weapon's turn (its model's axes) and the drawn
// jointed hand's, as angles in the grip's frame (pitch up, yaw left, roll), and the hand's point, the weapon's origin
// and the drawn hand's origin in it (units: forward, left, up). Everything rigid with the controller: the same numbers
// at any pose of it ("hand_check:" lines).
void handCheck_f()
{
    const hands::State& s = hands::current();
    for (int h = 0; h < 2; h++)
    {
        const char*     name = h == HAND_MAIN ? "main" : "off";
        const glm::mat3 g    = hands::basisOf(s.gripRot[h]);
        const glm::mat3 unmirror{1.f, 0.f, 0.f, 0.f, h == HAND_OFF ? -1.f : 1.f, 0.f, 0.f, 0.f, 1.f};
        const auto      turnIn = [&](const glm::mat3& m)
        {
            const glm::mat3 n{glm::normalize(m[0]), glm::normalize(m[1]), glm::normalize(m[2])};
            const glm::mat3 l = glm::transpose(g) * n;
            const glm::vec3 a = hands::anglesFromVectors(glm::normalize(l[0]), glm::normalize(l[2]));
            return glm::vec3{-a.x, a.y, a.z};
        };
        const auto              placeIn = [&](const glm::vec3& p) { return glm::transpose(g) * (p - s.gripPos[h]); };
        const glm::vec3         aim = turnIn(hands::basisOf(s.rot[h])), at = placeIn(s.pos[h]);
        const view::ViewEntity& we    = entities().weapon[h];
        const bool              armed = we.visible && we.ent.model;
        const glm::mat4         hs    = armed ? hotspotFrame(we.ent, we.mirrored) : glm::mat4{1.f};
        const glm::vec3 wt = armed ? turnIn(glm::mat3{hs} * (we.mirrored ? unmirror : glm::mat3{1.f})) : glm::vec3{0.f};
        const glm::vec3 wo = armed ? placeIn(glm::vec3{hs[3]}) : glm::vec3{0.f};
        const RigHand&  rh = rigHands()[h];
        // (The hand's entity as drawn: the palm's fit to what it holds and the firing motion in.)
        float hm[16];
        render::entityMatrix(entities().hand[h].ent, h == HAND_OFF, ENTSCALE_DEFAULT, glm::vec3{0.f}, hm);
        const glm::mat4 handToWorld = glm::make_mat4(hm);
        const glm::vec3 ht          = rh.drawn ? turnIn(glm::mat3{handToWorld} * unmirror) : glm::vec3{0.f};
        const glm::vec3 ho          = rh.drawn ? placeIn(glm::vec3{handToWorld[3]}) : glm::vec3{0.f};
        // (One line each: the console wraps long lines.)
        Con_Printf("hand_check: %s aim %.2f %.2f %.2f at %.2f %.2f %.2f slot %d\n",
                   name,
                   aim.x,
                   aim.y,
                   aim.z,
                   at.x,
                   at.y,
                   at.z,
                   weapons::heldSlot(h));
        if (armed)
        {
            Con_Printf("hand_check: %s weapon %.2f %.2f %.2f at %.2f %.2f %.2f\n", name, wt.x, wt.y, wt.z, wo.x, wo.y, wo.z);
        }
        if (rh.drawn)
        {
            Con_Printf("hand_check: %s hand %.2f %.2f %.2f at %.2f %.2f %.2f\n", name, ht.x, ht.y, ht.z, ho.x, ho.y, ho.z);
        }
    }
}

// vr_hold_place: for each hand, what it holds and its place in the hand as drawn (its origin, its x and its z axis in
// the hand's frame), then the hand's own place as drawn in the view (from the eye; the view's forward, left, up), cm.
void holdPlace_f()
{
    const float     cm  = 0.01f * units::metresToUnits();
    const glm::mat3 eye = held::axesFromAngles(&hands::current().headAngles[0], true);
    for (const int h : {HAND_OFF, HAND_MAIN})
    {
        const char* const name = h == HAND_MAIN ? "main" : "off";
        glm::vec3         origin{0.f}, other{0.f}, pos{0.f}, rot{0.f};
        glm::mat3         axes{1.f};
        bool              both = false;
        const int         ent  = held::placeInHand(h, origin, axes, both, other);
        if (ent <= 0 || !drawnHandPose(h, pos, rot))
        {
            Con_Printf("hold place: %s nothing\n", name);
            continue;
        }
        origin /= cm;
        const glm::mat3 turn = glm::transpose(eye) * held::axesFromAngles(&rot[0], true);
        const glm::vec3 at   = glm::transpose(eye) * (pos - hands::current().head) / cm;
        Con_Printf("hold place: %s %d%s\n", name, ent, both ? " (both)" : "");
        const auto line = [&](const char* what, const glm::vec3& o, const glm::mat3& m)
        {
            Con_Printf("hold %s %s: %.2f %.2f %.2f x %.4f %.4f %.4f z %.4f %.4f %.4f\n",
                       name,
                       what,
                       o.x,
                       o.y,
                       o.z,
                       m[0].x,
                       m[0].y,
                       m[0].z,
                       m[2].x,
                       m[2].y,
                       m[2].z);
        };
        line("thing", origin, axes);
        line("hand", at, turn);
    }
}

// vr_flat_pose_probe [tag]: your own arms and weapons as drawn last frame, in the view's frame (r_refdef: right, up,
// forward, units from the eye): per hand the hand's point (hands::State::pos), the drawn jointed hand's origin, the
// held weapon's grip (its hotspot frame) and its muzzle, and the posed body's shoulder, elbow and wrist
// ("flatpose:" lines; flatposecheck, 2026-12-04: the flat player's arms compared across commits).
void flatPoseProbe_f()
{
    const char*         tag = Cmd_Argc() > 1 ? Cmd_Argv(1) : "-";
    const hands::State& s   = hands::current();
    vec3_t              fq, rq, uq;
    AngleVectors(r_refdef.viewangles, fq, rq, uq);
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 f{fq[0], fq[1], fq[2]}, r{rq[0], rq[1], rq[2]}, u{uq[0], uq[1], uq[2]};
    const auto      v = [&](const glm::vec3& p)
    {
        const glm::vec3 d = p - eye;
        return glm::vec3{glm::dot(d, r), glm::dot(d, u), glm::dot(d, f)};
    };
    avatar::Skeleton sk;
    const bool       posed = avatar::skeleton(sk);
    Con_Printf("flatpose: %s fov %.2f %.2f view %.1f %.1f %.1f posed %d\n",
               tag,
               r_refdef.fov_x,
               r_refdef.fov_y,
               r_refdef.viewangles[0],
               r_refdef.viewangles[1],
               r_refdef.viewangles[2],
               posed ? 1 : 0);
    for (int h = 0; h < 2; h++)
    {
        const char*             name  = h == HAND_MAIN ? "R" : "L";
        const view::ViewEntity& we    = entities().weapon[h];
        const bool              armed = we.visible && we.ent.model;
        const glm::vec3         pos   = v(s.pos[h]);
        float                   hm[16];
        render::entityMatrix(entities().hand[h].ent, h == HAND_OFF, ENTSCALE_DEFAULT, glm::vec3{0.f}, hm);
        const glm::vec3 ho = v(glm::vec3{glm::make_mat4(hm)[3]});
        Con_Printf("flatpose: %s %s slot %d pos %.2f %.2f %.2f hand %.2f %.2f %.2f drawn %d\n",
                   tag,
                   name,
                   weapons::heldSlot(h),
                   pos.x,
                   pos.y,
                   pos.z,
                   ho.x,
                   ho.y,
                   ho.z,
                   rigHands()[h].drawn ? 1 : 0);
        if (armed)
        {
            const glm::vec3 wo = v(vec3Of(we.ent.origin));
            const glm::vec3 wg = v(glm::vec3{hotspotFrame(we.ent, we.mirrored)[3]});
            const glm::vec3 mz = s.muzzleValid[h] ? v(s.muzzle[h]) : glm::vec3{0.f};
            Con_Printf("flatpose: %s %s weapon %s org %.2f %.2f %.2f grip %.2f %.2f %.2f muzzle %.2f %.2f %.2f\n",
                       tag,
                       name,
                       we.ent.model->name,
                       wo.x,
                       wo.y,
                       wo.z,
                       wg.x,
                       wg.y,
                       wg.z,
                       mz.x,
                       mz.y,
                       mz.z);
        }
        if (posed)
        {
            const glm::vec3 sh = v(sk.shoulder[h]), el = v(sk.elbow[h]), wr = v(sk.wrist[h]);
            Con_Printf("flatpose: %s %s arm shoulder %.2f %.2f %.2f elbow %.2f %.2f %.2f wrist %.2f %.2f %.2f\n",
                       tag,
                       name,
                       sh.x,
                       sh.y,
                       sh.z,
                       el.x,
                       el.y,
                       el.z,
                       wr.x,
                       wr.y,
                       wr.z);
        }
    }
}
#ifndef QVR_NO_TESTS
// vr_holster_dump <label>: the hip and chest holsters, the guns in them and their zones, and your drawn arms, in the
// world, written to holster_<label>.txt in the game folder for holsterstrap_test.py (the straps against the arms).
static void holsterDump_f()
{
    za::Vector<glm::vec3>     verts;
    za::Vector<unsigned>      tris;
    za::Vector<unsigned char> parts;
    avatar::Skeleton          k;
    FILE* const f = fopen(va("%s/holster_%s.txt", com_gamedir, Cmd_Argc() > 1 ? Cmd_Argv(1) : "dump"), "w");
    if (!f || !avatar::skeleton(k) || !avatar::posedMesh(verts, tris, parts))
    {
        Con_Printf("vr_holster_dump: no body\n");
        if (f)
        {
            fclose(f);
        }
        return;
    }
    fprintf(f, "m2w %.4f\n", k.m2w);
    for (int hand = 0; hand < 2; hand++)
    {
        const glm::vec3 &a = k.shoulder[hand], &b = k.elbow[hand], &c = k.wrist[hand];
        fprintf(f, "arm %d %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f\n", hand, a.x, a.y, a.z, b.x, b.y, b.z, c.x, c.y, c.z);
    }
    constexpr int zoneOf[LeftShoulder]{body::LeftHip, body::RightHip, body::LeftUpper, body::RightUpper};
    for (int h = 0; h < LeftShoulder; h++)
    {
        for (const ViewEntity* ve : {&entities().holsterSlot[h], &entities().holster[h]})
        {
            if (!ve->visible || !ve->ent.model)
            {
                continue;
            }
            const glm::mat4 m = grasp::shapeToWorld(ve->ent, ve->mirrored);
            fprintf(f, "gear %d %s %d", h, ve->ent.model->name, ve->ent.frame);
            for (int c = 0; c < 4; c++)
            {
                fprintf(f, " %.5f %.5f %.5f", m[c].x, m[c].y, m[c].z);
            }
            fprintf(f, "\n");
        }
        zones::Box box;
        if (zones::boxNow(hands::current(), zoneOf[h], box))
        {
            fprintf(f,
                    "zone %d %.4f %.4f %.4f %.4f %.4f %.4f\n",
                    h,
                    box.centre.x,
                    box.centre.y,
                    box.centre.z,
                    box.half.x,
                    box.half.y,
                    box.half.z);
        }
    }
    for (const glm::vec3& v : verts)
    {
        fprintf(f, "v %.4f %.4f %.4f\n", v.x, v.y, v.z);
    }
    for (za::SizeT i = 0; i < parts.size(); i++)
    {
        if (parts[i] == 2)
        {
            fprintf(f, "t %u %u %u\n", tris[3 * i], tris[3 * i + 1], tris[3 * i + 2]);
        }
    }
    fclose(f);
}

// Compare the simulation's authored placement with the normal render path.
static void modelSpaceTest_f()
{
    constexpr auto name = "vr_model_space_test";
    testkit::Tally tally;
    int            models = 0, ports = 0, magazines = 0;
    for (int slot = 0; slot < weapons::numSlots; ++slot)
    {
        const auto* id    = weapons::cvar(slot, Key::ID);
        auto*       model = id && id->string[0] ? Mod_ForName(id->string, false) : nullptr;
        if (!model || model->type != mod_alias || slot == weapons::fistSlot())
            continue;
        ++models;
        ViewEntity gun;
        auto&      e = gun.ent;
        e.model      = model;
        e.scale      = ENTSCALE_DEFAULT;
        gun.visible  = true;
        const glm::vec3 origin{121.f, -75.f, 44.f};
        const glm::vec3 angles{-18.f, 37.f, 69.f};
        geom::store(origin, e.origin);
        geom::store(angles, e.angles);
        const auto same = [&](glm::vec3 a, glm::vec3 b) { tally.check(glm::length(a - b) < 0.001f, name, model->name); };
        same(lyingModelPoint(model, origin, angles, {3.f, 5.f, -7.f}), modelPoint(gun, {3.f, 5.f, -7.f}));
        for (int i = 0; i < 2; ++i)
            same(modelspace::muzzle(model, slot, origin, angles, i != 0),
                 anchorPosition(e,
                                i != 0,
                                1.f,
                                weapons::anchor(slot, Key::MuzzleAnchor),
                                weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ)));
        for (int h = 0; h < 2; ++h)
        {
            HeldPlace place;
            if (!placeHeld(model, h, origin, angles, place))
            {
                tally.check(isHandModel(model) || weapons::slotForModel(model) < 0 ||
                                weapons::slotForModel(model) == weapons::fistSlot(),
                            name,
                            model->name);
                continue;
            }
            const auto turn = weaponTurn(angles, place.slot, h == HAND_OFF, 0.f);
            same(place.angles, {-turn.x, turn.y, turn.z});
            float cosine{};
            tally.check(reverseGripChoiceAt(model, e.origin, e.angles, h, angles, false, cosine) == -1 && cosine == 1.f,
                        name,
                        model->name);
            const int choice = reverseGripChoiceAt(model, e.origin, e.angles, h, angles, true, cosine);
            if (weapons::value(place.slot, Key::RevGrip) >= 0.5f)
            {
                const auto blade = anchorPosition(e,
                                                  false,
                                                  1.f,
                                                  weapons::anchor(place.slot, Key::MuzzleAnchor),
                                                  weapons::vec(place.slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ)) -
                                   origin;
                const auto  thumb    = anglesBasis(turn) *
                                       (glm::transpose(anglesBasis({-angles.x, angles.y, angles.z})) * blade);
                const float len      = glm::length(blade) * glm::length(thumb);
                const float expected = len > 1e-4f ? glm::dot(blade, thumb) / len : 1.f;
                tally.check(choice == (expected < 0.f ? 1 : 0) && glm::abs(cosine - expected) < 1e-5f, name, model->name);
                glm::vec3  shift;
                const auto release = leavingTurn(model, place.slot, h == HAND_OFF, 1.f, angles, shift);
                same(release, weaponTurn(angles, place.slot, h == HAND_OFF, 1.f));
                same(shift, reverseShift(place.slot, h == HAND_OFF, 1.f, angles));
                glm::vec3 axis, pivot;
                if (tally.check(handleLine(place.slot, axis, pivot), name, model->name) && vr_revgrip_pivot.value &&
                    handrig::usable(viewModel(handrig::modelName())))
                {
                    // Independent reference from the actual jointed hand with its authored offsets.
                    const glm::vec3 zero{0.f};
                    glm::vec3       pos{0.f};
                    auto rotation = attachedTurn(zero, place.slot, false, weaponAngleOffsets(weapons::fistSlot(), false));
                    moveDrawnHand(HAND_MAIN,
                                  false,
                                  attachedTurn(zero, place.slot, false, zero),
                                  weapons::vec(place.slot, Key::HandOnlyX, Key::HandOnlyY, Key::HandOnlyZ),
                                  weapons::vec(place.slot, Key::HandOnlyPitch, Key::HandOnlyYaw, Key::HandOnlyRoll),
                                  false,
                                  pos,
                                  rotation);
                    const auto o    = weaponAngleOffsets(place.slot, false);
                    const auto palm = glm::transpose(anglesBasis({-o.x, o.y, o.z})) *
                                      palmAt(HAND_MAIN, pos, rotation, false);
                    tally.check(glm::abs(glm::dot(pivot - palm, axis) - vr_revgrip_pivot_shift.value) < 0.001f,
                                name,
                                model->name);
                }
            }
            else
                tally.check(choice == -1 && cosine == 1.f, name, model->name);
            geom::store(place.angles, e.angles);
            same(place.muzzle,
                 anchorPosition(e,
                                h == HAND_OFF,
                                1.f,
                                weapons::anchor(place.slot, Key::MuzzleAnchor),
                                weapons::vec(place.slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ)));
            geom::store(angles, e.angles);
        }
        glm::vec3 p, a, f, w, axis, face;
        if (modelLoadPort(model, 30.f, p, a, f))
        {
            ++ports;
            if (tally.check(lyingLoadPort(model, origin, angles, 30.f, w, axis, face), name, model->name))
            {
                const auto at = modelPoint(gun, p);
                same(w, at);
                same(axis, glm::normalize(modelPoint(gun, p + a) - at));
                same(face, glm::normalize(modelPoint(gun, p + f) - at));
            }
        }
        if (const MagMount* mount = magMountFor(model))
        {
            ++magazines;
            glm::vec3 box[4];
            if (tally.check(lyingMagBox(model, origin, angles, box), name, model->name))
                same(box[0], modelPoint(gun, magShapeCentre(*mount)));
        }
    }
    tally.check(models > 0 && ports > 0 && magazines > 0, name, "missing model coverage");
    Con_Printf("%s: %d models, %d ports, %d magazines\n", name, models, ports, magazines);
    tally.verdict(name);
}
// Sample the rendered skin independently of the fit's sparse hull probes.
// Distances in cm, thumb through little finger, then the palm side only: the nearest skin's, the deepest's when some is
// in it. `vr_grip_contacts [reach]`: up to that many cm (6), said for a part with nothing nearer.
static void gripContacts_f()
{
    const float cm    = units::metresToUnits() * 0.01f;
    const float reach = Cmd_Argc() > 1 ? CLAMP(1.f, static_cast<float>(Q_atof(Cmd_Argv(1))), 100.f) : 6.f;
    for (int h = 0; h < 2; ++h)
    {
        const RigHand& rh = rigHands()[h];
        if (!rh.drawn || !rh.held.ent || !rh.held.ent->model)
            continue;
        const auto*           shape = heldShape(rh.held, rh.held.frame >= 0 ? rh.held.frame : rh.held.ent->frame);
        za::Vector<glm::vec4> points;
        za::Vector<HandPart>  parts;
        if (!shape || !drawnHandSurface(h, points, &parts))
            continue;
        const auto world = heldToWorld(rh.held);
        float      gap[6]{reach, reach, reach, reach, reach, reach};
        for (za::SizeT i = 0; i < points.size(); ++i)
        {
            int f = 5;
            if (parts[i] != HandPart::Palm)
            {
                if (parts[i] != HandPart::Thumb && parts[i] != HandPart::Fingers && parts[i] != HandPart::Fingertips)
                    continue;
                f = handrig::data::joints[mainJoint(handrig::rig().vertices[i])].finger;
                if (f < 0 || f >= 5)
                    continue;
            }
            float     d;
            glm::vec3 at, n;
            if (grasp::signedDistance(*shape, world, glm::vec3{points[i]}, cm * reach, d, at, n))
            {
                // At corners the nearest triangle may face away from an
                // outside vertex. A deep interior point must also meet
                // outward faces in multiple independent directions.
                if (d < -0.1f * cm)
                {
                    const glm::vec3 p{points[i]};
                    int             exits = 0;
                    for (int axis = 0; axis < 3; ++axis)
                    {
                        bool            entering = false;
                        glm::vec3       hit;
                        const glm::vec3 dir = glm::normalize(glm::vec3{world[axis]});
                        if (grasp::rayHit(*shape, world, p, p + dir * 100.f * cm, hit, n, entering) && !entering)
                            ++exits;
                    }
                    if (exits < 2)
                        d = -d;
                }
                gap[f] = za::min(gap[f], d / cm);
            }
        }
        Con_Printf("GQA %d %s %.2f %.2f %.2f %.2f %.2f %.2f\n",
                   h,
                   rh.held.ent->model->name,
                   gap[0],
                   gap[1],
                   gap[2],
                   gap[3],
                   gap[4],
                   gap[5]);
        Con_Printf("arm: %s hand %.1f cm past its arm's end, stretched %.2f\n",
                   h == HAND_OFF ? "off" : "main",
                   avatar::embedArmGapCm(h),
                   avatar::armStretched(h));
    }
}
#endif
} // namespace qvr::view


void qvr::view::registerDiagCommands()
{
    Cmd_AddCommand("vr_aim_check", aimCheck_f);
    Cmd_AddCommand("vr_attach_report", printDrawnAttachments); // the attachments drawn last frame (mp_test.py attach)
    attach::registerCommands();                                // vr_attach_mdl_dump (bayomounts)
    Cmd_AddCommand("vr_hand_check", handCheck_f);
    Cmd_AddCommand("vr_flat_pose_probe", flatPoseProbe_f); // flat arms in the view's frame (flatposecheck)
    Cmd_AddCommand("vr_dumpview", dumpView_f);
    Cmd_AddCommand("vr_grasp_dump", graspDump_f);
    Cmd_AddCommand("vr_grasp_bench", graspBench_f);
#ifndef QVR_NO_TESTS
    Cmd_AddCommand("vr_model_space_test", modelSpaceTest_f);
    Cmd_AddCommand("vr_holster_dump", holsterDump_f);
    Cmd_AddCommand("vr_grip_contacts", gripContacts_f);
    Cmd_AddCommand("vr_hold_place", holdPlace_f);
#endif
    Cmd_AddCommand("vr_ragdoll_hand_probe", ragdollHandProbe_f);
    Cmd_AddCommand("vr_flat_grab_repose_probe", flatGrabReposeProbe_f); // flat H hands re-posed on what they hold (grabrepose)
    Cmd_AddCommand("vr_hold_arm_probe",
                   holdArmProbe_f); // hands on held limbs and dragged props kept on their arms (flathold3)
    Cmd_AddCommand("vr_agrunt_weapon_probe", agruntWeaponProbe_f);
    Cmd_AddCommand("vr_grasp_sweep", graspSweep_f);
    Cmd_AddCommand("vr_model_reload", modelReload_f);
    Cmd_AddCommand("vr_anchor_where", anchorWhere_f);
    Cmd_AddCommand("vr_weapon_hotspot_here", hotspotHere_f);
    Cmd_AddCommand("vr_hotspot_fit", hotspotFit_f);
    Cmd_AddCommand("vr_admelee_spine", adMeleeSpine_f);
    Cmd_AddCommand("vr_reload_pouch_mags", pouchMags_f);
}
