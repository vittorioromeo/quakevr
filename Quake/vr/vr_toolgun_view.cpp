
#include "vr_body_queries.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_toolgun_session.hpp"
#include "vr_toolgun_local.hpp"
#include "vr_toolgun_roster.hpp"
#include "vr_map_authority.h"
#include "q_types.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include "q_limits.h"
#include "q_items.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "pr_comp.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "keys.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "vr_hands.hpp"
#include "vr_posing.hpp"
#include "vr_agaltammo.hpp"
#include "vr_agpose_shared.h"
#include "vr_seat.hpp"
#include "vr_mem.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun.hpp"
#include "vr_toolgun_icons.hpp"
#include "vr_climbrope.hpp"
#include "vr_permanent.hpp"
#include "vr_ladder_pose.hpp"
#include "vr_toolgun_brush.hpp"

#include "vr_ad.hpp" // AD support
#include "vr_backend.hpp"
#include "vr_beastarmour.hpp"
#include "vr_box3d.hpp"
#include "vr_brushes.hpp"
#include "vr_bullettime.hpp"
#include "vr_client.hpp"
#include "cvars/vr_cvars_agarmor.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_toolgun.hpp"
#include "cvars/vr_cvars_rope.hpp"
#include "vr_input.hpp"
#include "vr_held.hpp"
#include "vr_setup_hosted.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_protocol.hpp"
#include "vr_text3d.hpp"
#include "vr_toolact.hpp"
#include "vr_throw.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"


#include <stdio.h>
#include "vr_geom.hpp"
#include "vr_toolgun_geometry.hpp"
#include "vr_pickup_pose.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_i.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "tunables/vr_tunables_misc_i.hpp"
#include "vr_trace_client.hpp"

#include "vr_api_phys.h"   // (VR_GeomodClipEntity)
#include "vr_api_render.h" // (VR_IsRuntimeBrushModel)

using namespace qvr;

using qvr::toolgun::Tool;
namespace qvr::toolgun::brushtool
{
brushes::TextureChoice* commandTexture(int index)
{
    brushes::TextureChoice* choice = nullptr;
    seat::withLocalSeat(index, [&](const SeatCtx& ctx) { choice = &editorTexture(ctx.mutableSeat()); });
    return choice;
}
} // namespace qvr::toolgun::brushtool

namespace qvr::toolgun::local
{
struct SeatGhosts : Ghosts
{
    client::EntityVr transform;
};
// splitscreen (SPLITSCREEN.md, phase 4b): the current seat's (seat::Part::Toolgun)
[[nodiscard]] seat::Seat& toolSeat()
{
    return seat::current();
}
[[nodiscard]] ToolgunState& tg(seat::Seat& s)
{
    return seat::part<ToolgunState>(s, seat::Part::Toolgun);
}
[[nodiscard]] ToolgunState& tg()
{
    return tg(toolSeat());
}
// splitscreen (SPLITSCREEN.md, phase 4b): the current seat's (seat::Part::ToolgunGhosts)
[[nodiscard]] SeatGhosts& seatGhosts(seat::Seat& s)
{
    return seat::part<SeatGhosts>(s, seat::Part::ToolgunGhosts);
}
[[nodiscard]] SeatGhosts& seatGhosts()
{
    return seatGhosts(toolSeat());
}
// (toolsync) Seat 1's tool and joint are the cvars (the config's, the menus', the tests'); another seat's its own.
Ghosts& gh()
{
    return seatGhosts();
}
[[nodiscard]] bool firstSeat()
{
    return toolSeat().index == 0;
}

[[nodiscard]] Tool currentTool()
{
    const int own = firstSeat() || tg().tool < 0 ? static_cast<int>(vr_toolgun_tool.value) : tg().tool;
    return static_cast<Tool>(za::clamp(own, 0, static_cast<int>(Tool::Count) - 1));
}

[[nodiscard]] bool ghostShowing()
{
    return tg().hand >= 0 && tg().aim.valid && tg().sel.valid && !tg().picking && currentTool() == Tool::Spawn;
}
[[nodiscard]] bool physgunHolds()
{
    return tg().drag.num != 0 && currentTool() == Tool::Physgun;
}

// A/X held on the gun's hand gives it the sticks, except with the spawn tool (its ghost takes none: ghostHoldFrame).
[[nodiscard]] bool adjustTakesSticks()
{
    return tg().adjust && currentTool() != Tool::Spawn;
}
// (toolsync) A remote client's aim: the world as its client has it (the map's hull 0: where and on what face the aim
// meets it) and the entities as its client draws them (their models' boxes; not the players, not its own); no ropes
// or ladders of the server's.
void remoteAim(Aim& a, const vec3_t start, const vec3_t end, float range)
{
    if (!cl.worldmodel)
    {
        return;
    }
    const trace_t tr = worldtrace::worldOnly(geom::vec(start), geom::vec(end)); // (a carve's hole open: geomodcltrace)
    a.worldDistance  = range * tr.fraction;
    a.end            = a.from + a.dir * a.worldDistance;
    if (tr.fraction < 1.f)
    {
        a.normal = geom::vec(tr.plane.normal);
    }
    a.targetDistance = a.worldDistance;
    for (int i = cl.maxclients + 1; i < cl.num_entities; i++)
    {
        const entity_t& e = cl_entities[i];
        if (!e.model || e.msgtime != cl.mtime[0] || i == cl.viewentity)
        {
            continue;
        }
        const glm::vec3 lo  = geom::vec(e.origin) + geom::vec(e.model->mins) - glm::vec3{1.f};
        const glm::vec3 hi  = geom::vec(e.origin) + geom::vec(e.model->maxs) + glm::vec3{1.f};
        float           t   = 0.f;
        bool            met = false;
        // (geomodtraces: the carve's pieces and a brush tool's brushes by their shapes, not their boxes)
        if (const za::Optional<float> shape = runtimeShapeHit(e.model, geom::vec(e.origin), a.from, a.dir, a.targetDistance))
        {
            t   = *shape;
            met = t >= 0.f;
        }
        else
        {
            met = rayBox(a.from, a.dir, lo, hi, t);
        }
        if (met && t < a.targetDistance && t > 0.f)
        {
            a.targetDistance = t;
            a.target         = i;
        }
    }
}

// vr_toolgun_test_aim <x y z | off>: the current seat's beam turned to a point (toolsync2: the sync tests aim each seat's
// toolgun as a hand would, its actions built and sent the seat's own way). `ahead <distance> <up>`: that far along the
// view's yaw from the seat's player as this client has him, that much up (mp_test toolsync: a remote client's).
// `wobble <units>`: the point sways up and down that far (a hand never quite still: a remote physgun's streamed moves);
// `dropout <frames>`: no aim for that many frames (a hand's tracking lost mid-drag). Both: mp_test toolsync, review H2/H3.
void testAim_f()
{
    if (Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(1), "wobble"))
    {
        toolgun::testAimWobble(Q_atof(Cmd_Argv(2)));
        return;
    }
    if (Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(1), "dropout"))
    {
        toolgun::testAimDropout(Q_atoi(Cmd_Argv(2)));
        return;
    }
    if (Cmd_Argc() == 4 && !q_strcasecmp(Cmd_Argv(1), "ahead"))
    {
        if (cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
        {
            return;
        }
        const float     yaw = DEG2RAD(cl.viewangles[YAW]);
        const float     far = Q_atof(Cmd_Argv(2));
        const glm::vec3 me  = geom::vec(cl_entities[cl.viewentity].origin);
        const glm::vec3 at  = me + glm::vec3{za::cos(yaw) * far, za::sin(yaw) * far, Q_atof(Cmd_Argv(3))};
        Con_Printf("toolgun: test aim %.0f %.0f %.0f\n", at.x, at.y, at.z);
        toolgun::testAim(true, at);
        return;
    }
    if (Cmd_Argc() == 4)
    {
        toolgun::testAim(true, glm::vec3{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))});
        return;
    }
    toolgun::testAim(false, glm::vec3{0.f});
}

// vr_toolgun_seen <entity>: this client's copy of an entity (the sync tests: what every player sees of a tool's
// change): "toolgun_seen: ent=N there=0|1 org=x,y,z" (there: in the latest update from the server).
void seen_f()
{
    const int    n     = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 0;
    const bool   there = n > 0 && n < cl.num_entities && cl_entities[n].model && cl_entities[n].msgtime == cl.mtime[0];
    const float* o     = there ? cl_entities[n].origin : vec3_origin;
    Con_Printf("toolgun_seen: ent=%d there=%d org=%.1f,%.1f,%.1f\n", n, there ? 1 : 0, o[0], o[1], o[2]);
}


namespace
{
void clearLocalTools(const SeatCtx& ctx)
{
    ToolgunState& own = tg(ctx.mutableSeat());
    own.pendingArmed  = false;
    own.nextRoster = own.nextPose = 0;
    panel::invalidateArmedLists();
    own.drag       = {};
    own.gizmo      = {};
    own.jointFirst = 0;
    own.glowNum = own.glow2 = 0;
    own.ghost               = false;
    own.aim                 = {};
    own.ghostEnt            = nullptr;
    own.ghostParts[0] = own.ghostParts[1] = nullptr;
    own.ghostLooked                       = false;
    own.sentTo = own.sentAngles = own.sentPoint         = {};
    own.moveStream                                      = {};
    own.scaleStream                                     = {};
    static_cast<Ghosts&>(seatGhosts(ctx.mutableSeat())) = {};
    own.twoSet                                          = false;
    toolgun::brushtool::reset();
}
mem::Reset toolSeatReset{"toolgun seat",
                         mem::ResetEvent::ClientState,
                         mem::ResetPhase::State,
                         &clearLocalTools}; // seat-shared: registration
} // namespace

#ifndef QVR_NO_TESTS
bool checkMapReset(const SeatCtx& ctx)
{
    auto& local    = tg(ctx.mutableSeat());
    local.drag.num = local.gizmo.num = local.jointFirst = 71;
    local.moveStream.pending = local.scaleStream.pending = local.twoSet = true;
    toolSeatReset.run(-1, &ctx);
    return !local.drag.num && !local.gizmo.num && !local.jointFirst && !local.twoSet && !local.moveStream.pending &&
           !local.scaleStream.pending;
}
#endif

void forgetLocal(int num)
{
    seat::forEachLocalSeat([num](const SeatCtx& ctx)
    {
        auto& state = seat::part<ToolgunState>(ctx.mutableSeat(), seat::Part::Toolgun);
        if (state.drag.num == num)
        {
            state.drag = {};
        }
        if (state.gizmo.num == num)
        {
            state.gizmo = {};
        }
        if (state.jointFirst == num)
        {
            state.jointFirst = 0;
        }
    });
}
int activeSeat()
{
    return CL_SeatIndex();
}
double replicaTime()
{
    return cl.time;
}
bool signedOn()
{
    return cls.signon == SIGNONS;
}
int signonStage()
{
    return cls.signon;
}
void testAngles(float pitch, float yaw)
{
    cl.viewangles[PITCH] = pitch;
    cl.viewangles[YAW]   = yaw;
    cl.viewangles[ROLL]  = 0;
}
bool replicaEntity(int num, EntityRead& r)
{
    if (num <= 0 || num >= cl.num_entities || !cl_entities[num].model)
    {
        return false;
    }
    const entity_t& ce = cl_entities[num];
    r.origin           = geom::vec(ce.origin);
    r.angles           = geom::vec(ce.angles);
    r.brush            = ce.model->type == mod_brush;
    return true;
}

bool replicaProp(int num, PropRead& r)
{
    const client::EntityVr* net = num > 0 && num < cl.num_entities ? client::entityVr(num) : nullptr;
    if (!net || !net->noRotate || !cl_entities[num].model)
    {
        return false;
    }
    const entity_t& ce = cl_entities[num];
    r.model            = ce.model;
    r.origin           = geom::vec(ce.origin);
    r.angles           = geom::vec(ce.angles);
    r.scale            = glm::vec3{1.f} + net->scale;
    r.scaleOrigin      = net->scaleOrigin;
    return true;
}

const char* replicaLook(int num)
{
    const entity_t* ce = num < cl_max_edicts ? &cl_entities[num] : nullptr;
    if (!ce || !ce->model)
    {
        return "invisible (no model on the client)";
    }
    if (client::lateBrushModel(ce->model))
    {
        return "invisible (a brush model loaded after the map)";
    }
    return "drawn";
}


const char* replicaModel(int num, const char* fallback)
{
    const entity_t* ce = num > 0 && num < cl.num_entities ? &cl_entities[num] : nullptr;
    return ce && ce->model ? ce->model->name : fallback;
}
float replicaScale(int num)
{
    const auto* cv = client::entityVr(num);
    return cv ? 1.f + cv->scale.x : 1.f;
}
bool modelMatches(int i, const char* name)
{
    const auto* m = cl.model_precache[i];
    return m && !ZA_STRCMP(m->name, name);
}
const char* soundName(int i)
{
    const auto* s = cl.sound_precache[i];
    return s ? s->name : nullptr;
}
} // namespace qvr::toolgun::local
bool qvr::toolgun::controllerFrame(const hands::State& s, int hand, glm::vec3& origin, glm::vec3& fwd, glm::vec3& right, glm::vec3& up)
{
    const TrackingState& t = tracking();
    if (!s.valid || !t.head.valid || !t.hands[hand].valid)
    {
        return false;
    }
    using geom::quakeFromTracking;
    const float     turn = hands::playSpaceYaw();
    const glm::quat aim  = hands::aimedController(t.hands[hand].orientation, hand);
    origin = s.head +
             hands::rotateYaw(quakeFromTracking(t.hands[hand].position - t.head.position) * units::metresToUnits(), turn);
    fwd   = glm::normalize(hands::rotateYaw(quakeFromTracking(aim * glm::vec3{0.f, 0.f, -1.f}), turn));
    right = glm::normalize(hands::rotateYaw(quakeFromTracking(aim * glm::vec3{1.f, 0.f, 0.f}), turn));
    up    = glm::normalize(hands::rotateYaw(quakeFromTracking(aim * glm::vec3{0.f, 1.f, 0.f}), turn));
    return true;
}

namespace qvr::toolgun
{
using namespace local;
int heldHand()
{
    if (!toolact::online() || cl.stats[STAT_HEALTH] <= 0)
    {
        return -1;
    }
    if (cl.stats[protocol::STAT_QVR_WEAPON] == weaponId)
    {
        return HAND_MAIN;
    }
    if (cl.stats[protocol::STAT_QVR_WEAPON2] == weaponId)
    {
        return HAND_OFF;
    }
    return -1;
}

bool button(int hand, posing::Button b, bool down)
{
    const int bi = static_cast<int>(b);
    if (hand < 0 || hand >= HAND_COUNT || bi < 0 || bi >= 6)
    {
        return false;
    }
    bool& taken = tg().taken[hand][bi];
    if (!down)
    {
        if (!taken)
        {
            return false;
        }
        taken = false;
        if (b == posing::Button::Primary)
        {
            tg().adjust = false;
            if (gh().ghostHold.turn == hand)
            {
                gh().ghostHold.turn = -1;
            }
            if (gh().ghostHold.move == hand)
            {
                gh().ghostHold.move = -1;
            }
        }
        else if (b == posing::Button::Trigger && hand == tg().hand)
        {
            tg().trigger = false;
        }
        else if (b == posing::Button::Trigger)
        {
            (void)panel::trigger(hand, false); // (the panel's click let go, if it was one)
        }
        return true;
    }
    const int gun = heldHand();
    if (gun < 0)
    {
        return false;
    }
    tg().hand = gun;
    if (hand == gun)
    {
        switch (b)
        {
            case posing::Button::Secondary:
                if (panel::shown() || key_dest == key_game)
                {
                    panel::toggle();
                }
                taken = true;
                return true;
            case posing::Button::Primary:
                // Held: the sticks' (the physgun's snap, the scale tool's); with the spawn tool's ghost showing it
                // turns the ghost instead (its yaw, ghostHoldFrame) and the sticks stay the player's.
                tg().adjust = key_dest == key_game;
                taken       = true;
                return true;
            case posing::Button::Trigger:
                if (key_dest == key_game)
                {
                    tg().trigger     = true;
                    tg().firePressed = true;
                }
                taken = true;
                return true;
            case posing::Button::StickClick:
                // The next tool (X/A held: the one before), unless bullet time has this stick's press. While the physgun
                // holds something the stick is the prop's: a press is it pushed hard, swallowed (bullet time's too).
                if (key_dest == key_game && physgunHolds())
                {
                    taken = true;
                    return true;
                }
                if (key_dest != key_game || bullettime::ownsStick(hand))
                {
                    return false;
                }
                // While the trigger holds something (the physgun's prop, Scale's gizmo, a box being made or moved), a
                // press is the stick pushed hard while adjusting: swallowed, else the tool change would drop the hold.
                if (tg().trigger)
                {
                    taken = true;
                    return true;
                }
                setTool((static_cast<int>(currentTool()) + (tg().adjust ? -1 : 1) + static_cast<int>(Tool::Count)) %
                        static_cast<int>(Tool::Count));
                taken = true;
                return true;
            default:
                return false;
        }
    }
    // The other hand's A/X held while the spawn tool's ghost shows: that hand moves the ghost. Its press and its
    // release are the tool's, so no key reaches the game: neither its jump nor the hook's unreel while it is held.
    if (b == posing::Button::Primary && key_dest == key_game && ghostShowing())
    {
        gh().ghostHold.move = hand;
        gh().ghostHold.seen = glm::vec3{0.f};
        taken               = true;
        return true;
    }
    // The other hand's trigger: a click on the panel, where its laser meets it; else what the physgun holds frozen there.
    if (b == posing::Button::Trigger && panel::trigger(hand, true))
    {
        taken = true;
        return true;
    }
    if (b == posing::Button::Trigger && key_dest == key_game && tg().drag.num)
    {
        tg().freezePressed = true;
        taken              = true;
        return true;
    }
    // The other stick's press while the physgun holds something: that stick moves the prop, a press is it pushed hard
    // (not a run, a reload or bullet time).
    if (b == posing::Button::StickClick && key_dest == key_game && physgunHolds())
    {
        taken = true;
        return true;
    }
    return false;
}

bool sticksTaken()
{
    return (adjustTakesSticks() || physgunHolds()) && heldHand() >= 0 && key_dest == key_game;
}

void sticks(const glm::vec2& off, const glm::vec2& main)
{
    tg().stick[HAND_OFF]  = off;
    tg().stick[HAND_MAIN] = main;
}

bool flatSlide(float side, float lift)
{
    if (!tg().drag.num || heldHand() < 0 || key_dest != key_game)
    {
        return false;
    }
    tg().flatSlide += glm::vec2{side, lift};
    return true;
}

bool flatNudge(float push, float turn)
{
    if (!adjustTakesSticks() || heldHand() < 0 || key_dest != key_game)
    {
        return false;
    }
    tg().flatPush += push;
    tg().flatTurn += turn;
    return true;
}

// Never run a spawn function to measure a preview. The selected model and
// pickup rules give us its draw transform without allocating a server edict.
static glm::vec3 itemPreview(const Selection& sel, const qmodel_t& model)
{
    auto& vr           = seatGhosts().transform;
    vr                 = {};
    const glm::vec3 lo = geom::vec(model.mins), hi = geom::vec(model.maxs);
    glm::vec3       delta{0.f, 0.f, -sel.lift - 1.f};
    if (model.type == mod_brush)
    {
        const bool health = !ZA_STRCMP(sel.classname, "item_health");
        if (health ? vr_forcegrabbable_health_boxes.value : vr_forcegrabbable_ammo_boxes.value)
        {
            const float scale = vr_forcegrabbable_box_scale.value > 0 ? vr_forcegrabbable_box_scale.value : 1.f;
            const auto  box   = pickup::box(lo, hi, scale);
            vr.scale          = glm::vec3{scale - 1.f};
            vr.offset         = -box.centre;
            delta += glm::vec3{box.centre.x, box.centre.y, box.lift};
        }
        return delta;
    }
    const bool  armour = !ZA_STRNCMP(sel.classname, "item_armor", 10);
    const bool  object = armour ? vr_armor_wear.value != 0
                                : vr_item_objects.value != 0 && (!ZA_STRNCMP(sel.classname, "item_key", 8) ||
                                                                 !ZA_STRCMP(sel.classname, "item_artifact_envirosuit"));
    const float size   = armour && object ? vr_armor_scale.value : vr_pickup_scale.value;
    const float scale  = size > 0.f ? size : 1.f;
    vr.scale           = glm::vec3{scale - 1.f};
    const float height = vr_item_float_height.value;
    delta.z += object ? pickup::objectLift(lo.z * scale, hi.z * scale, height) : za::max(0.f, height) - lo.z * scale;
    return delta;
}

void tempEntities()
{
    const auto modelNamed = [](const char* name, bool precached = false) -> qmodel_t*
    {
        qmodel_t* model = nullptr;
        for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
        {
            if (!ZA_STRCMP(cl.model_precache[i]->name, name))
            {
                model = cl.model_precache[i];
                break;
            }
        }
        const za::SizeT n     = ZA_STRLEN(name);
        const bool derivedGun = ZA_STRSTR(name, ".mdl#") != nullptr; // AD support: an AD soldier's gun (vr_adguns.cpp)
        if (!precached && !model && ((n > 4 && !q_strcasecmp(name + n - 4, ".mdl")) || derivedGun))
        {
            model = Mod_ForName(name, false);
        }
        return model && !client::lateBrushModel(model) ? model : nullptr;
    };
    if (const auto* host = mapui::local(); host && host->monsters && heldHand() >= 0)
    {
        host->monsters([&](const char* name, const glm::vec3& at, const glm::vec3& angles)
        {
            if (auto* model = modelNamed(name, true))
            {
                if (auto* marker = CL_NewPreviewEntity())
                {
                    marker->model = model;
                    for (int k = 0; k < 3; ++k)
                    {
                        marker->origin[k] = at[k];
                        marker->angles[k] = angles[k];
                    }
                    marker->alpha = static_cast<byte>(ENTALPHA_ENCODE(0.25f));
                }
            }
        });
    }
    tg().ghostEnt      = nullptr;
    tg().ghostParts[0] = tg().ghostParts[1] = nullptr;
    if (!tg().ghost || !tg().sel.valid || !tg().sel.model[0] || ladders::isClass(tg().sel.classname) ||
        climbrope::isRopeClass(tg().sel.classname))
    {
        return; // (a ladder's ghost is drawn as it: ladders::presentPreview; a rope's too: climbrope::presentPreview)
    }
    qmodel_t* model = modelNamed(tg().sel.model);
    if (!model)
    {
        return;
    }
    // An armed monster's held weapons (ArmedGhost: where the layer's pose holds them on the body standing, turned with
    // the ghost).
    const ArmedGhost& ag = gh().armed;
    if (tg().sel.armed && ag.kind == tg().sel.kind && ag.code == tg().sel.value && ag.code2 == tg().sel.value2)
    {
        const glm::mat3 body = held::axesFromAngles(&tg().ghostAngles[0], false);
        for (int h = 0; h < ag.count; h++)
        {
            qmodel_t* wm = ag.model[h][0] ? modelNamed(ag.model[h]) : nullptr;
            entity_t* we = wm ? CL_NewPreviewEntity() : nullptr;
            if (!we)
            {
                continue;
            }
            const glm::vec3 at   = tg().ghostOrigin + body * ag.origin[h];
            const glm::mat3 turn = body * held::axesFromAngles(&ag.angles[h][0], false);
            held::anglesFromAxes(turn, we->angles, false);
            for (int k = 0; k < 3; k++)
            {
                we->origin[k] = at[k];
            }
            we->model          = wm;
            we->alpha          = static_cast<byte>(ENTALPHA_ENCODE(0.45f));
            tg().ghostParts[h] = we;
        }
    }
    entity_t* ent = CL_NewPreviewEntity();
    if (!ent)
    {
        return;
    }
    const bool      looked = itemChoice(tg().sel);
    const glm::vec3 origin = tg().ghostOrigin + (looked ? itemPreview(tg().sel, *model) : glm::vec3{0.f});
    const glm::vec3 angles = tg().ghostAngles;
    for (int k = 0; k < 3; k++)
    {
        ent->origin[k] = origin[k];
        ent->angles[k] = angles[k];
    }
    ent->model       = model;
    ent->skinnum     = tg().sel.skin;
    ent->frame       = model->numframes > 0 ? za::clamp(tg().sel.frame, 0, model->numframes - 1) : 0;
    ent->alpha       = static_cast<byte>(ENTALPHA_ENCODE(0.45f));
    tg().ghostEnt    = ent;
    tg().ghostLooked = looked;
}

const client::EntityVr* ghostVr(const entity_t* e)
{
    if (!e || e != tg().ghostEnt || !tg().ghostLooked)
        return nullptr;
    return &seatGhosts().transform;
}

float entityGlow(const entity_t* e)
{
    if (e && (e == tg().ghostEnt || e == tg().ghostParts[0] || e == tg().ghostParts[1]))
    {
        return 0.7f; // (the ghost: a hologram in the tool's hue)
    }
    if (!e || (!tg().glowNum && !tg().glow2) || e < cl_entities || e >= cl_entities + cl.num_entities)
    {
        return 0.f;
    }
    const int num = static_cast<int>(e - cl_entities);
    if (num == tg().glowNum)
    {
        return tg().glow;
    }
    return num == tg().glow2 ? 0.6f : 0.f;
}

} // namespace qvr::toolgun

namespace qvr::toolgun::local
{
using geom::yawOf;

// How much of a change in a hand's (Euler) yaw counts as its way turning: all of it while it points within 60 degrees
// of level, none past 80 (near straight up or down its yaw and roll trade off: a small tilt or twist swings the yaw, by
// a half turn as it goes over the top), and between the two a share.
[[nodiscard]] float handTurnWeight(float pitch)
{
    constexpr float none = 0.17365f; // cos 80
    constexpr float all  = 0.5f;     // cos 60
    return za::clamp((za::cos(glm::radians(pitch)) - none) / (all - none), 0.f, 1.f);
}
void traceAim(int seat, Aim& a)
{
    const float range = za::max(vr_toolgun_range.value, 64.f);
    vec3_t      start, end;
    for (int k = 0; k < 3; k++)
    {
        start[k] = a.from[k];
        end[k]   = a.from[k] + a.dir[k] * range;
    }
    if (toolact::hosting())
        queries().hostedAim(seat, a, start, end, range);
    else
        remoteAim(a, start, end, range);
}
bool readEntity(int num, EntityRead& r)
{
    return toolact::hosting() ? queries().hostedEntity(num, r) : replicaEntity(num, r);
}
bool readProp(int num, PropRead& r)
{
    return toolact::hosting() ? queries().hostedProp(num, r) : replicaProp(num, r);
}
// The prop's scale now (1: unread).
[[nodiscard]] glm::vec3 propScale(int num)
{
    PropRead r;
    return readProp(num, r) ? r.scale : glm::vec3{1.f};
}


constexpr float twoPointShortest = 16.f;   // units between the ends: a shorter one is refused (the first point kept)
constexpr float twoPointLongest  = 2048.f; // a rope's length at most (climbrope's make(): its slack included)

// Where the aim meets the world (a wall, a floor, a ceiling, a brush entity: a door, a func_wall, a Brush tool box):
// that point and its way out. A thing before it (a monster, a prop, a rope) is looked past: the ends go on the world.
[[nodiscard]] bool twoPointAim(const Aim& a, glm::vec3& at, glm::vec3& normal)
{
    if (!a.valid || a.normal == glm::vec3{0.f})
    {
        return false;
    }
    at     = a.end;
    normal = a.normal;
    return true;
}

[[nodiscard]] bool twoPointPole()
{
    return !ZA_STRCMP(tg().sel.classname, "vr_pole");
}

// Whether ends `a` and `b` make a rope or pole the toolgun strings (not too short, not longer than a rope can be).
[[nodiscard]] bool twoPointFits(const glm::vec3& a, const glm::vec3& b, bool pole)
{
    const float d = glm::distance(a, b);
    return d >= twoPointShortest &&
           d * (1.f + (pole ? 0.f : za::clamp(vr_rope_spawn_slack.value, 0.f, 2.f))) <= twoPointLongest;
}

// The preview from end `a` to end `b`: (toolpreview) the rope or pole as it will be made, its thickness and length
// (climbrope::placement::preview: a pole straight, a rope sagging, a curve as long as the rope: vr_rope_spawn_slack
// longer than the line); a red line when it doesn't fit.
void twoPointPreview(climbrope::Preview& preview, const glm::vec3& a, const glm::vec3& b, bool pole)
{
    if (!twoPointFits(a, b, pole))
    {
        const glm::vec4 red{1.f, 0.25f, 0.2f, 1.f};
        lines::sceneLine(a, b, 1.5f, red, red);
        return;
    }
    preview = {tg().sel.classname, a, b, 0.f, true};
}

// The second end shot: the rope or pole made from the first (tg().twoAt) to `at`, strung, kept if Permanent is lit.
void twoPointPlace(const glm::vec3& at, const glm::vec3& normal)
{
    const Selection& sel = tg().sel;
    if (sel.entry >= 0 && !toolgun::spawnableAvailable(sel.entry))
    {
        return;
    }
    const bool      pole = twoPointPole();
    const glm::vec3 a    = climbrope::strungEnd(tg().twoAt, tg().twoNormal, pole);
    const glm::vec3 b    = climbrope::strungEnd(at, normal, pole);
    if (!twoPointFits(a, b, pole))
    {
        Con_Printf("toolgun: %s %.0f units long: shoot its other end %s (the first end kept)\n",
                   sel.label,
                   glm::distance(a, b),
                   glm::distance(a, b) < twoPointShortest ? "farther from it" : "nearer to it");
        return;
    }
    toolact::Action act = spawnAction(sel, a, glm::vec3{0.f});
    act.flags |= toolact::spawnStrung;
    act.c                   = b;
    const toolact::Result r = toolact::submit(act);
    tg().twoSet             = false;
    if (r.ok)
    {
        tg().madeRope = r.num;
        tg().madeCount++;
    }
}

// The spawn tool's frame with a two-point tile chosen (no ghost): the aimed point lit, the first end and the line to
// the aim drawn, the trigger taking the first end then the second.
void twoPointFrame(bool fire, climbrope::Preview& preview)
{
    glm::vec3       at{0.f}, normal{0.f};
    const bool      aimed = twoPointAim(tg().aim, at, normal);
    const bool      pole  = twoPointPole();
    const glm::vec4 mark{0.4f, 1.f, 0.4f, 1.f};
    if (aimed)
    {
        lines::glowPoint(at, 1.2f, mark);
    }
    if (tg().twoSet)
    {
        lines::glowPoint(tg().twoAt, 1.2f, mark);
        if (aimed)
        {
            twoPointPreview(preview,
                            climbrope::strungEnd(tg().twoAt, tg().twoNormal, pole),
                            climbrope::strungEnd(at, normal, pole),
                            pole);
        }
    }
    if (!fire)
    {
        return;
    }
    if (!aimed)
    {
        Con_Printf("toolgun: aim at a wall, a floor or a ceiling for the %s end\n", tg().twoSet ? "other" : "first");
        return;
    }
    if (!tg().twoSet)
    {
        tg().twoSet    = true;
        tg().twoAt     = at;
        tg().twoNormal = normal;
        Con_Printf("toolgun: %s's first end at %.1f %.1f %.1f: shoot its other end (the toolgun's menu button cancels)\n",
                   tg().sel.label,
                   at.x,
                   at.y,
                   at.z);
        return;
    }
    twoPointPlace(at, normal);
}


// The seat's pick of entity `num` (its aim's): asked of the server, its answer the seat's choice (replied::pick).
void pick(int num)
{
    toolact::Action a;
    a.op  = toolact::Op::Pick;
    a.num = num;
    (void)toolact::submit(a);
}

// The ghost is showing: the spawn tool in hand, something chosen, the aim known, not picking it from the world. Its
// hold (ghostHold) is only for this: A/X elsewhere is the sticks' as ever.

// The aim meets a wall (the world's or a brush entity's, such as a func_wall: not a thing before it; not a floor or a
// ceiling) and the choice hangs on one (a wall torch).
[[nodiscard]] bool wallAim(const Aim& a)
{
    const bool thingFirst = a.target && a.target != a.hitEntity && a.targetDistance < a.worldDistance;
    return tg().sel.wall && !thingFirst && a.normal != glm::vec3{0.f} && za::fabs(a.normal.z) < 0.7f;
}

// The point the ghost stands on before its offsets: what the gun points at (lifted onto a floor; out from a wall or a
// ceiling; a wall torch hung on the wall).
[[nodiscard]] glm::vec3 ghostPoint(const Aim& a)
{
    if (wallAim(a))
    {
        return a.end + glm::normalize(glm::vec3{a.normal.x, a.normal.y, 0.f}) * tg().sel.wallOff;
    }
    const float     distance = a.target ? za::min(a.targetDistance, a.worldDistance) : a.worldDistance;
    glm::vec3       point    = a.from + a.dir * distance;
    const glm::vec3 normal   = a.target && a.targetDistance < a.worldDistance ? -a.dir : a.normal;
    if (normal.z > 0.7f)
    {
        point.z += tg().sel.lift + 1.f;
    }
    else if (normal != glm::vec3{0.f})
    {
        point += normal * 16.f; // (off a wall or a ceiling: its box out of it, near enough)
    }
    return point;
}

// The aim's way the ghost goes by: the aim's, or the one it had when the turn's hold fixed the ghost.
[[nodiscard]] const glm::vec3& ghostDir()
{
    return gh().ghostHold.fixed ? gh().ghostHold.dir : tg().aim.dir;
}


// Where the ghost stands: on ghostPoint (or where it was fixed), moved by the offsets along the gun's level way, facing
// you, turned by the turn.
void updateGhost()
{
    tg().ghost = false;
    if (!ghostShowing())
    {
        return;
    }
    const glm::vec3  point = gh().ghostHold.fixed ? gh().ghostHold.point : ghostPoint(tg().aim);
    const glm::vec3& dir   = ghostDir();
    glm::vec3        fwd, right;
    levelAxes(dir, fwd, right);
    tg().ghostOrigin = point + fwd * tg().offset.x + right * tg().offset.y + glm::vec3{0.f, 0.f, tg().offset.z};
    tg().ghostAngles = glm::vec3{tg().turn.x, yawOf(dir) + 180.f + tg().turn.y, tg().turn.z};
    if (!gh().ghostHold.fixed && wallAim(tg().aim))
    {
        tg().ghostAngles.y = yawOf(tg().aim.normal) + tg().turn.y; // a wall torch faces out of its wall
    }
    tg().ghostWall = false;
    if (ladders::isClass(tg().sel.classname))
    {
        // A ladder: against the wall aimed at (its foot on the floor under the aim, facing out of it; the offsets on
        // top), else standing where the ghost stands, facing you (vr_ladders.cpp placeAt).
        const Aim& a          = tg().aim;
        const bool thingFirst = a.target && a.target != a.hitEntity && a.targetDistance < a.worldDistance;
        if (toolact::hosting() && !gh().ghostHold.fixed && !thingFirst && a.normal != glm::vec3{0.f} &&
            za::fabs(a.normal.z) < 0.7f)
        {
            glm::vec3 foot{0.f};
            float     yaw = 0.f;
            queries().hostedLadder(a.end, a.normal, tg().ghostAngles.y, foot, yaw, tg().ghostWall);
            tg().ghostOrigin = foot + fwd * tg().offset.x + right * tg().offset.y + glm::vec3{0.f, 0.f, tg().offset.z};
            tg().ghostAngles = glm::vec3{0.f, yaw + tg().turn.y, 0.f};
        }
    }
    tg().ghost = true;
    if (tg().sel.armed && VR_HostsWorld())
    {
        armed::refresh();
        queries().armedGhostRefresh(tg().sel, gh().armed);
    }
}


void spawnHere()
{
    if (!tg().ghost)
    {
        Con_Printf("toolgun: nothing to spawn (choose it on the panel, or pick it)\n");
        return;
    }
    const Selection& sel = tg().sel;
    if (sel.entry >= 0 && !toolgun::spawnableAvailable(sel.entry))
    {
        return;
    } // AD support
    toolact::Action a = spawnAction(sel, tg().ghostOrigin, tg().ghostAngles);
    a.flags |= tg().ghostWall ? toolact::spawnWall : 0;
    (void)toolact::submit(a);
}

void spawnStep(bool fire, climbrope::Preview& preview)
{
    const auto& a = tg().aim;
    if (tg().picking)
    {
        tg().glowNum = a.target;
        tg().glow    = 0.8f;
        if (fire && a.target)
        {
            pick(a.target);
            tg().picking = false;
        }
        return;
    }
    updateGhost();
    if (tg().ghost && climbrope::isRopeClass(tg().sel.classname))
        preview = {tg().sel.classname, tg().ghostOrigin, {}, tg().ghostAngles.y};
    if (fire)
    {
        spawnHere();
    }
}
void drawJoints(bool jointTool)
{
    if (toolact::hosting())
    {
        bodyview::local().forEachToolJoint([jointTool](const glm::vec3& atA, const glm::vec3& atB, box3d::ToolJoint kind)
        {
            if (kind == box3d::ToolJoint::Rope || kind == box3d::ToolJoint::Spring)
            {
                const glm::vec4 c = kind == box3d::ToolJoint::Rope ? glm::vec4{0.45f, 0.32f, 0.18f, 1.f}
                                                                   : glm::vec4{0.6f, 0.62f, 0.66f, 1.f};
                lines::sceneLine(atA, atB, 0.8f, c, c);
            }
            if (jointTool)
            {
                lines::glowPoint(atA, 1.2f, glm::vec4{0.4f, 1.f, 0.4f, 1.f});
                lines::glowPoint(atB, 1.2f, glm::vec4{0.4f, 1.f, 0.4f, 1.f});
            }
        });
    }
}

void updateAim(const hands::State& s)
{
    Aim& a = tg().aim;
    a      = {};
    if (tg().hand < 0 || !s.valid)
    {
        return;
    }
    if (tg().testDropout > 0)
    {
        tg().testDropout--; // (vr_toolgun_test_aim dropout: no aim, as a hand's tracking lost)
        return;
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.rot[tg().hand], fwd, right, up);
    a.valid = true;
    a.from  = s.muzzleValid[tg().hand] ? s.muzzle[tg().hand] : s.pos[tg().hand];
    a.dir   = fwd;
#ifndef QVR_DEDICATED
    twoPointTestAim(a);
#endif
    const glm::vec3 testAt = tg().testAimAt +
                             glm::vec3{0.f, 0.f, tg().testWobble * za::sin(static_cast<float>(realtime) * 3.f)};
    if (tg().testAim && glm::length(testAt - a.from) > 1.f)
    {
        a.dir = glm::normalize(testAt - a.from); // (vr_toolgun_test_aim: the sync tests')
    }
    traceAim(activeSeat(), a);
}


#include "vr_toolgun_drag.inc"
void drawLook(const hands::State& s)
{
    const Aim& a = tg().aim;
    if (!a.valid)
    {
        return;
    }
    const glm::vec4 c        = toolgun::toolColor(currentTool());
    const float     distance = tg().drag.num ? tg().drag.distance : a.target ? a.targetDistance : a.worldDistance;
    const glm::vec4 faint{c.r, c.g, c.b, 0.12f};
    lines::glow(a.from, a.from + a.dir * distance, tg().drag.num ? 0.35f : 0.12f, glm::vec4{c.r, c.g, c.b, 0.5f}, faint);
    lines::glowPoint(a.from + a.dir * distance, 0.8f, c);
    if (tg().ghost)
    {
        lines::glowPoint(tg().ghostOrigin, 1.f, c);
    }
    EntityRead first{};
    if (tg().jointFirst && readEntity(tg().jointFirst, first))
    {
        const glm::vec3 atA = first.origin + held::axesFromAngles(&first.angles[0], false) * tg().jointLocal;
        lines::line(atA, a.from + a.dir * distance, 0.15f, c, c);
    }
    if (currentTool() == Tool::Scale)
    {
        drawGizmo(tg().gizmo);
    }

    // The gun's screen: the tool (and the spawn tool's choice, the joint tool's joint) over the back of the gun, a
    // small screen as the ammo counters' (vr_toolgun_screen_scale: its letters' size), facing you.
    if (vr_toolgun_screen_scale.value > 0.f)
    {
        glm::vec3 fwd, right, up;
        hands::angleVectors(s.rot[tg().hand], fwd, right, up);
        const glm::vec3 at = s.pos[tg().hand] + up * vr_toolgun_screen_up.value - fwd * 1.f;
        text3d::queue(toolgun::screenText(),
                      at,
                      hands::anglesFromVectors(fwd, up),
                      text3d::Align::Centre,
                      vr_toolgun_screen_scale.value,
                      true);
    }
}


} // namespace qvr::toolgun::local
using namespace qvr::toolgun::local;
// The seat's side of the Pick: the server's answer its choice to spawn.
void qvr::toolact::replied::pick(const Action& r)
{
    if (!r.kind)
    {
        Con_Printf("toolgun: %s can't be made again (no spawn function)\n", r.classname);
        return;
    }
    Selection& sel  = tg().sel;
    sel             = {};
    sel.valid       = true;
    sel.value       = r.value;
    sel.weaponFlags = r.weaponFlags;
    sel.lift        = r.distance;
    sel.wallOff     = r.range;
    sel.skin        = static_cast<int>(r.a.x);
    sel.frame       = static_cast<int>(r.a.y);
    sel.setModel    = (r.flags & spawnSetModel) != 0;
    sel.wall        = (r.flags & spawnWall) != 0;
    q_strlcpy(sel.classname, r.classname, sizeof(sel.classname));
    q_strlcpy(sel.model, r.model, sizeof(sel.model));
    q_strlcpy(sel.key, r.key, sizeof(sel.key));
    q_snprintf(sel.label, sizeof(sel.label), "%s (picked)", sel.classname);
    Con_Printf("toolgun: picked %s (%s)\n", sel.classname, sel.model);
}

// (systool) The seat's side of the DragStart: what the server took, held as the server holds it. A remote client's
// copy has no prop or ragdoll flags (before: every prop held as a monster is, turned about up only) and aimed at a
// ladder's rail it held the rail: now the ladder, as the host's seat does. Refused: let go.
void qvr::toolact::replied::dragStart(const Action& r)
{
    Drag& d = tg().drag;
    if (!d.num || d.num != r.num2)
    {
        return; // (let go meanwhile, or another taken since)
    }
    if (!r.num)
    {
        d = {};
        return;
    }
    d.num     = r.num;
    d.prop    = (r.flags & 1) != 0;
    d.ragdoll = (r.flags & 2) != 0;
    d.brush   = (r.flags & 4) != 0;
    d.offset  = r.a;
    d.angles  = r.c;
    d.axes0   = held::axesFromAngles(&d.angles[0], d.brush);
    d.along   = r.value;
}


namespace qvr::toolgun
{
// A first end taken is dropped when the tool, the tile or the pick changes, or the panel, the menu or the console opens.
void local::cancelPoint(Tool tool)
{
    if (tg().twoSet && (tool != Tool::Spawn || !tg().sel.valid || !tg().sel.twoPoint || tg().picking ||
                        toolgun::panel::shown() || key_dest != key_game))
    {
        tg().twoSet = false;
        Con_Printf("toolgun: two-point first end cancelled\n");
    }
}
namespace
{
// Only query while holding the tool. A pose is fetched once per choice,
// never per frame. Old hosts ignore the unknown verb, so back off.
void pollArmed()
{
    auto&           t = tg();
    const auto&     g = gh().armed;
    toolact::Action a{};
    a.op   = toolact::Op::Armed;
    a.num  = armed::generation();
    a.kind = -1;
    if (a.num && t.sel.armed && t.sel.value > 0.f &&
        (g.generation != a.num || g.kind != t.sel.kind || g.code != t.sel.value || g.code2 != t.sel.value2))
    {
        if (realtime < t.nextPose)
            return;
        t.nextPose = realtime + 0.25;
        a.kind     = t.sel.kind;
        a.num2     = static_cast<int>(t.sel.value);
        a.flags    = static_cast<int>(t.sel.value2);
    }
    else if (realtime < t.nextRoster || (a.num && !panel::shown()))
        return;
    t.nextRoster = realtime + (t.nextRoster ? 5. : 1.);
    (void)toolact::submit(a);
}
} // namespace
void frame(const hands::State& s)
{
    pollSpawnChecks();
#ifndef QVR_DEDICATED
    twoPointTestFrame();
#endif
    tg().hand = heldHand();
    if (tg().hand >= 0 && !VR_HostsWorld())
        pollArmed();
    panel::frame(s);
    if (tg().hand >= 0)
    {
        tg().handRot = s.rot[tg().hand];
    }
    permanent::labels(s); // (the permanent entities' labels, with the toolgun out: vr_permanent.cpp)
    // The joints: a rope and a spring drawn always (a rope's brown, a spring's steel), the others' points while the
    // joint tool is in hand.
    const bool jointTool = tg().hand >= 0 && currentTool() == Tool::Joint && key_dest == key_game;
    drawJoints(jointTool);
    tg().glowNum = 0;
    tg().glow2   = 0;
    tg().ghost   = false;
    if (tg().hand < 0)
    {
        // Put down (or dead, or no game): what the physgun held falls, the tool's holds end.
        if (tg().drag.num)
        {
            dragEnd(false); // (a remote client: its DragEnd sent, else the host kept the prop pinned for good)
        }
        tg().drag   = {};
        tg().gizmo  = {};
        tg().adjust = tg().trigger = tg().firePressed = tg().freezePressed = false;
        tg().aim                                                           = {};
        gh().ghostHold                                                     = {};
        tg().twoSet                                                        = false;
        toolgun::brushtool::reset();
        return;
    }
    const float dt = static_cast<float>(za::clamp(host_frametime, 0.0, 0.1));
    updateAim(s);
    ghostHoldFrame(s, dt);
    sticksFrame(dt);
    const bool fire   = tg().firePressed;
    const bool freeze = tg().freezePressed;
    tg().firePressed = tg().freezePressed = false;
    const Aim& a                          = tg().aim;
    const Tool tool                       = currentTool();
    if (tool != Tool::Spawn)
    {
        gh().ghostHold = {}; // (another tool: its A/X is the sticks' again)
    }
    if (tool != Tool::Physgun && tg().drag.num)
    {
        dragEnd(false);
    }
    if (tool != Tool::Scale)
    {
        flushStream(tg().scaleStream); // (a remote client's last scale held back: sent, not lost with the tool)
        tg().gizmo = {};
    }
    if (tool != Tool::Joint)
    {
        tg().jointFirst = 0;
    }
    cancelPoint(tool);
    if (tool != Tool::Brush && tg().lastTool == Tool::Brush)
    {
        toolgun::brushtool::reset();
    }
    tg().lastTool = tool;
    // (toolsync3) A remote client's scale gizmo reads the prop as his client has it (readProp: its replicated scale)
    // and a pick asks the server (the Pick action, answered). The Brush tool waits for the boxes' own networking: a
    // remote client has no copy of the boxes at all (BRUSH_TOOL.md, "Coop / multiplayer": a QVR_SVC_BRUSH to come).
    if (!toolact::hosting() && tool == Tool::Brush)
    {
        if (fire)
        {
            Con_Printf(
                "toolgun: the Brush tool works on the host's game only: the boxes are not sent to other players "
                "yet\n");
        }
        drawLook(s);
        return;
    }
    switch (tool)
    {
        case Tool::Spawn:
        {
            climbrope::Preview preview;
            if (!tg().picking && tg().sel.valid && tg().sel.twoPoint)
                twoPointFrame(fire, preview);
            else
                spawnStep(fire, preview);
            if (preview.classname)
                climbrope::presentPreview(toolSeat(), preview);
            else if (tg().ghost && ladders::isClass(tg().sel.classname))
            {
                const auto& state = tg();
                auto        p     = ladders::fromCvars();
                p.wall            = state.ghostWall;
                seat::withLocalSeat(toolSeat().index, [&](const SeatCtx& ctx) {
                    ladders::presentPreview(ctx, {state.ghostOrigin, state.ghostAngles.y, p});
                });
            }
            break;
        }
        case Tool::Remove:
            tg().glowNum = a.target;
            tg().glow    = 2.9f; // (red)
            if (fire && a.target)
            {
                toolact::Action act;
                act.op  = toolact::Op::Remove;
                act.num = a.target;
                (void)toolact::submit(act);
                updateAim(s);
            }
            break;
        case Tool::Physgun:
            if (fire && !tg().drag.num && a.target)
            {
                dragStart(a.target);
            }
            if (tg().drag.num && freeze)
            {
                // (toolsync2: a remote client's copy has no prop flag: it asks, the server freezes a prop, lets go else)
                if (tg().drag.prop || !toolact::hosting())
                {
                    dragEnd(true);
                }
                else
                {
                    Con_Printf("toolgun: only physics props freeze\n");
                }
            }
            else if (tg().drag.num && !tg().trigger)
            {
                dragEnd(false);
            }
            dragFrame(dt);
            tg().glowNum = tg().drag.num ? tg().drag.num : a.target;
            tg().glow    = 0.9f;
            break;
        case Tool::Scale:
            if (!tg().trigger)
            {
                tg().gizmo.held = -1;
            }
            scaleFrame();
            if (fire)
            {
                scaleGrab();
            }
            tg().glowNum = tg().gizmo.num;
            tg().glow    = 0.5f;
            break;
        case Tool::Joint:
            tg().glowNum = a.target;
            tg().glow    = 0.8f;
            tg().glow2   = tg().jointFirst;
            if (fire && a.target)
            {
                glm::vec3 normal = -a.dir; // (a remote client: no server box; the face it meets, roughly)
                if (toolact::hosting())
                {
                    normal = queries().jointNormal(a);
                }
                jointShot(a.target, a.from + a.dir * a.targetDistance, normal);
            }
            break;
        case Tool::Brush:
        {
            toolgun::brushtool::Input in;
            in.valid          = a.valid;
            in.from           = a.from;
            in.dir            = a.dir;
            in.worldDistance  = a.worldDistance;
            in.normal         = a.normal;
            in.hitEntity      = a.hitEntity;
            in.target         = a.target;
            in.targetDistance = a.targetDistance;
            in.trigger        = tg().trigger;
            in.fire           = fire;
            in.head           = s.head;
            in.handRot        = tg().handRot;
            toolgun::brushtool::frame(in);
            tg().glowNum = toolgun::brushtool::glowEntity(tg().glow);
            break;
        }
        case Tool::Liquid:
        {
            if ((fire || tg().trigger) && a.valid && (fire || realtime >= tg().nextLiquidPour))
            {
                constexpr int   kContents[3] = {CONTENTS_WATER, CONTENTS_SLIME, CONTENTS_LAVA};
                const int       idx          = za::clamp(tg().liquidKind, 0, 2);
                const float     dist         = za::min(a.worldDistance, a.targetDistance);
                toolact::Action act;
                act.op   = toolact::Op::LiquidPour;
                act.a    = a.from + a.dir * za::max(0.f, dist - 8.f);
                act.kind = kContents[idx];
                act.num  = 192;
                (void)toolact::submit(act);
                tg().nextLiquidPour = realtime + 0.15;
            }
            break;
        }
        default:
            break;
    }
    if (tg().hand >= 0 && key_dest == key_game)
    {
        drawLook(s);
    }
}
void testAim(bool on, const glm::vec3& at)
{
    tg().testAim   = on;
    tg().testAimAt = at;
    if (!on)
    {
        tg().testWobble  = 0.f;
        tg().testDropout = 0;
    }
}

float testAimReach(const glm::vec3& from, const glm::vec3& dir, int& target)
{
    Aim a;
    a.valid = true;
    a.from  = from;
    a.dir   = glm::normalize(dir);
    traceAim(activeSeat(), a);
    target = a.target;
    return a.target ? za::min(a.targetDistance, a.worldDistance) : a.worldDistance;
}

void testAimWobble(float units)
{
    tg().testWobble = units;
}

void testAimDropout(int frames)
{
    tg().testDropout = za::max(frames, 0);
}

void testTrigger(bool down)
{
    const int gun = heldHand();
    if (down && key_dest == key_console)
    {
        key_dest = key_game; // (a test client's console up, as at start: the press is the game's, as with the console shut)
    }
    if (gun >= 0)
    {
        (void)toolgun::button(gun, posing::Button::Trigger, down);
    }
    Con_DPrintf("toolgun: test trigger %d (hand %d, key_dest %d)\n", down ? 1 : 0, gun, static_cast<int>(key_dest));
}

int physgunHeld()
{
    return tg().drag.num;
}

bool physgunHeldProp()
{
    return tg().drag.num && tg().drag.prop;
}


} // namespace qvr::toolgun

namespace qvr::toolgun
{
[[nodiscard]] int jointChoice()
{
    const int own = firstSeat() || tg().joint < 0 ? static_cast<int>(vr_toolgun_joint.value) : tg().joint;
    return za::clamp(own, 0, jointCount() - 1);
}
void setTool(int tool)
{
    tool = za::clamp(tool, 0, static_cast<int>(Tool::Count) - 1);
    if (firstSeat())
    {
        Cvar_SetValueQuick(&vr_toolgun_tool, static_cast<float>(tool));
    }
    tg().tool = tool;
    Con_Printf("toolgun: tool %s\n", toolName(tool));
    haptics::pulse(heldHand(), 0.02f, 0.25f, 200.f);
}

// The gun's screen's text: one short line.
const char* screenText()
{
    char (&text)[96] = tg().screen;
    // The trigger fires nothing while the panel is open (key_dest is the menu's): say so, not a silent START.
    if (currentTool() == Tool::Spawn && !tg().picking && tg().sel.valid && toolgun::panel::shown())
    {
        q_snprintf(text, sizeof(text), "CLOSE MENU TO PLACE");
        return text;
    }
    switch (currentTool())
    {
        case Tool::Spawn:
            q_snprintf(text,
                       sizeof(text),
                       "%s%s",
                       tg().picking     ? "PICK"
                       : tg().sel.valid ? tg().sel.label
                                        : "SPAWN",
                       !tg().picking && tg().sel.valid && tg().sel.twoPoint ? (tg().twoSet ? ": END" : ": START") : "");
            break;
        case Tool::Remove:
            q_snprintf(text, sizeof(text), "REMOVE");
            break;
        case Tool::Physgun:
            q_snprintf(text, sizeof(text), "PHYSGUN");
            break;
        case Tool::Scale:
            q_snprintf(text, sizeof(text), "SCALE");
            break;
        case Tool::Joint:
            q_snprintf(text, sizeof(text), "%s%s", jointName(jointChoice()), tg().jointFirst ? " 1/2" : "");
            break;
        case Tool::Brush:
            q_snprintf(text, sizeof(text), "%s", toolgun::brushtool::screenText());
            break;
        case Tool::Liquid:
            q_snprintf(text, sizeof(text), "LIQUID %s", liquidName(tg().liquidKind));
            break;
        default:
            text[0] = '\0';
            break;
    }
    return text;
}

int liquidKind()
{
    return za::clamp(tg().liquidKind, 0, 2);
}

void setLiquidKind(int kind)
{
    tg().liquidKind = za::clamp(kind, 0, 2);
}

const char* liquidName(int kind)
{
    constexpr const char* names[3] = {"Water", "Slime", "Lava"};
    return names[za::clamp(kind, 0, 2)];
}

void clearPouredLiquids()
{
    toolact::Action act;
    act.op  = toolact::Op::LiquidPour;
    act.num = 0;
    (void)toolact::submit(act);
}

} // namespace qvr::toolgun

namespace qvr::toolgun::armed
{
namespace
{
template <za::SizeT N>
void readField(char (&dst)[N])
{
    if (q_strlcpy(dst, MSG_ReadString(), N) >= N || msg_badread)
        Host_Error("Invalid tool catalogue string");
}
void readModel(char (&model)[64])
{
    readField(model);
    if (ZA_STRNCMP(model, "progs/", 6) || ZA_STRSTR(model, "..") || ZA_STRCHR(model, '\\') || ZA_STRCHR(model, ':'))
        Host_Error("Invalid tool catalogue model");
}
} // namespace
void parseCatalogue()
{
    const int gen  = MSG_ReadLong();
    const int kind = MSG_ReadByte();
    if (gen <= 0 || kind < 0)
        Host_Error("Invalid tool catalogue header");
    if (kind == 255)
    {
        ArmedRoster c{};
        c.generation  = gen;
        c.kindCount   = MSG_ReadByte();
        const int n   = MSG_ReadByte();
        c.infectCount = MSG_ReadByte();
        if (msg_badread || c.kindCount < 0 || c.kindCount > armedMaxKinds || n < 0 || n > armedMaxWeapons ||
            c.infectCount < 0 || c.infectCount > armedMaxInfect)
            Host_Error("Invalid tool catalogue counts");
        for (int i = 0; i < c.kindCount; i++)
        {
            ArmedKind& row = c.kinds[i];
            readField(row.name);
            readField(row.spawn);
            readModel(row.model);
            row.frame = MSG_ReadShort();
            if (row.frame < 0 || ZA_STRNCMP(row.spawn, "monster_", 8))
                Host_Error("Invalid tool catalogue row");
        }
        for (int i = 0; i < n; i++)
        {
            ArmedWeapon w{};
            w.code = MSG_ReadByte();
            if (w.code <= 0 || w.code >= armedCodeTop)
                Host_Error("Invalid tool catalogue weapon");
            readField(w.name);
            for (int j = 0; j < c.kindCount; j++)
                w.fits[j] = MSG_ReadByte();
            c.weapons.pushBack(w);
        }
        for (int i = 0; i < c.infectCount; i++)
            readField(c.infect[i]);
        if (msg_badread)
            Host_Error("Short tool catalogue");
        if (!VR_HostsWorld())
        {
            c.valid = true;
            publishRoster(c);
            gh().armed = {};
            if (tg().pendingArmed || tg().sel.armed)
            {
                tg().pendingArmed = false;
                tg().sel          = {};
                if (armedChoose(tg().sel))
                    tg().picking = false;
            }
        }
        return;
    }
    ArmedGhost g{};
    g.generation = gen;
    g.kind       = kind;
    g.code       = static_cast<float>(MSG_ReadByte());
    g.code2      = static_cast<float>(MSG_ReadByte());
    g.count      = MSG_ReadByte();
    if (kind >= armedMaxKinds || g.count < 0 || g.count > 2)
        Host_Error("Invalid tool pose");
    for (int i = 0; i < g.count; i++)
    {
        readModel(g.model[i]);
        for (int j = 0; j < 3; j++)
        {
            g.origin[i][j] = MSG_ReadFloat();
            g.angles[i][j] = MSG_ReadFloat();
            if (!(za::fabs(g.origin[i][j]) < 4096.f && za::fabs(g.angles[i][j]) < 4096.f))
                Host_Error("Invalid tool pose transform");
        }
    }
    if (msg_badread)
        Host_Error("Short tool pose");
    const auto& sel = tg().sel;
    if (!VR_HostsWorld() && generation() == gen && sel.armed && sel.kind == kind && sel.value == g.code &&
        sel.value2 == g.code2)
        gh().armed = g;
}
const char* ghostModel(int hand)
{
    const ArmedGhost& g = gh().armed;
    return hand >= 0 && hand < g.count && chosen() && g.kind == tg().sel.kind && g.code == tg().sel.value &&
                   g.code2 == tg().sel.value2
               ? g.model[hand]
               : "";
}
} // namespace qvr::toolgun::armed
