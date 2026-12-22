#include "vr_world_probes.hpp"
#include "vr_interactive_fixtures.hpp"

#include "console.h"
#include "cmd.h"
#include "vr_handpose.hpp"
#include "vr_geom.hpp"
#include "vr_seat_observations.hpp"
#include "q_types.h"
#include <string.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/matrix.hpp>
#include "common.h"
#include "mathlib.h"
#include "client.h"
#include "render.h"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_backend.hpp"
#include "vr_blastcarve.hpp"
#include "vr_decals.hpp"
#include "vr_drill.hpp"
#include "vr_drillfx.hpp"
#include "vr_drillsound.hpp"
#include "vr_drillspin.hpp"
#include "vr_gunfx.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_flatplay.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_weapon_names.hpp"
#include "vr_testkit.hpp"
#include "vr_twohand.hpp"
#include "vr_seat.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapon_ids.h"
#include "vr_weapons.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "tunables/vr_tunables_drill.hpp"
#include "vr_drill_test_view.hpp"
namespace qvr::drill::probe
{
// The model's points (models_src/drill/README.md): the handlebar's tube's axis (radius 1.15), from its left foot up,
// over the top and down to its right foot; the pilot's tip.
constexpr glm::vec3 bar[]{{24.6f, 6.5f, -3.6f}, {26.8f, 5.4f, 14.2f}, {31.2f, -5.4f, 14.2f}, {33.4f, -6.5f, -1.6f}};
constexpr glm::vec3 pilotTip{69.4f, 0.f, -3.f};
[[nodiscard]] float distToSegment(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 ab = b - a;
    const float     t  = glm::clamp(glm::dot(p - a, ab) / za::max(glm::dot(ab, ab), 1e-6f), 0.f, 1.f);
    return glm::distance(p, a + ab * t);
}
// How far `p` is off the handlebar's axis, `along` the way the bar runs there.
[[nodiscard]] float offBar(const glm::vec3& p, glm::vec3& along)
{
    float best = 1e9f;
    for (int i = 0; i < 3; i++)
    {
        const float d = distToSegment(p, bar[i], bar[i + 1]);
        if (d < best)
        {
            best  = d;
            along = glm::normalize(bar[i + 1] - bar[i]);
        }
    }
    return best;
}
// The held drill as drawn: its model point `p` in the world, and back.
struct DrawnFrame
{
    glm::vec3 o{0.f};
    glm::mat3 m{1.f};
};
[[nodiscard]] DrawnFrame drawnFrame(const view::ViewEntity& ve)
{
    DrawnFrame f;
    f.o = view::modelPoint(ve, glm::vec3{0.f});
    f.m = glm::mat3{view::modelPoint(ve, {1.f, 0.f, 0.f}) - f.o,
                    view::modelPoint(ve, {0.f, 1.f, 0.f}) - f.o,
                    view::modelPoint(ve, {0.f, 0.f, 1.f}) - f.o};
    return f;
}

void measure(testkit::Tally& t, const char* name, bool sb, const glm::vec3& hand, const glm::vec3& tip)
{
    const view::ViewEntity* ve = view::heldWeapon(HAND_MAIN);
    if (!t.check(ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill), name, "the drill drawn"))
    {
        return;
    }
    const DrawnFrame df = drawnFrame(*ve);
    const float      kc = glm::length(df.m[0]);
    const float      ks = unitsPerModelUnit(sb ? glm::distance(hand, tip) : 0.f);
    Con_Printf("drill_measure: a model unit is drawn %.4f units (the client), %.4f (the server's bore)\n", kc, ks);
    t.check(za::abs(kc - ks) < 0.02f * kc, name, "the server's scale the drawn drill's");
    int            n  = 0;
    const BitStep* st = bitSteps(n);
    for (int i = 0; i < n; i++)
    {
        Con_Printf(
            "drill_measure: step %d: %.1f..%.1f back from the tip, radius %.2f (model) = %.2f units, %.1f cm "
            "across\n",
            i,
            st[i].from,
            st[i].to,
            st[i].radius,
            st[i].radius * ks,
            st[i].radius * ks * 2.f / units::metresToUnits() * 100.f);
    }
    if (sb)
    {
        const float off = glm::distance(tip, view::modelPoint(*ve, pilotTip));
        Con_Printf("drill_measure: the server's muzzle %.2f units from the drawn pilot's tip\n", off);
        t.check(off < 1.5f, name, "the muzzle at the drawn pilot's tip");
    }
    // The hotspots: where the other hand's point goes, posed so its fist closes on the handlebar (the point itself is a
    // hand's offset from the bar: offgrip measures the fist).
    const glm::mat3 inv   = glm::inverse(df.m);
    int             grips = 0;
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        const view::WeaponHotspot h = view::weaponHotspot(HAND_MAIN, i);
        if (!h.type)
        {
            continue;
        }
        const glm::vec3 pm = inv * (h.pos - df.o);
        glm::vec3       along{0.f};
        const float     off = offBar(pm, along);
        Con_Printf("drill_measure: hotspot %d (type %d) at %.2f %.2f %.2f (model), %.2f off the handlebar's axis\n",
                   i + 1,
                   h.type,
                   pm.x,
                   pm.y,
                   pm.z,
                   off);
        grips++;
    }
    t.check(grips >= 1, name, "a hotspot on the drill");
    // The holding fist on the rear D-handle: its drawn fist on the grip bar's axis (x 0, y 0 in the model, the bar
    // radius 1.4), between its ends (z -4.4 .. 4.4).
    view::WeaponFrame   wf;
    const hands::State& hs = hands::current();
    if (t.check(hs.valid && view::weaponFrame(hs, HAND_MAIN, wf), name, "the main hand's weapon frame"))
    {
        const glm::vec3 fm{glm::inverse(wf.modelToWorld) * glm::vec4{wf.fist, 1.f}};
        const float     off = glm::length(glm::vec2{fm.x, fm.y});
        Con_Printf("drill_measure: the fist at %.2f %.2f %.2f (model), %.2f off the rear grip's axis\n", fm.x, fm.y, fm.z, off);
        t.check(off < 1.4f && za::abs(fm.z) < 4.4f, name, "the fist on the rear D-handle's grip");
    }
}

void held(testkit::Tally& t, const char* name, float weapon, int flags)
{
    const view::ViewEntity* ve = view::heldWeapon(HAND_MAIN);
    t.check(ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill), name, "drawn as progs/v_drill.mdl");
    t.check(!(ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VChainsaw)), name, "not the chainsaw");
    t.check(!strcmp(notectx::weaponName(WID_CHAINSAW, flags), "drill") &&
                !strcmp(notectx::weaponName(WID_CHAINSAW, 0), "chainsaw"),
            name,
            "named the drill in the holsters (the chainsaw still the chainsaw)");
    Con_Printf("drill_held: weapon %.0f flags %d, drawn %s\n",
               weapon,
               flags,
               ve && ve->ent.model ? ve->ent.model->name : "nothing");
}

bool bit(bool axis, glm::vec3& grip, glm::vec3& tip)
{
    const auto* ve = view::heldWeapon(HAND_MAIN);
    if (!ve)
        return false;
    grip = view::modelPoint(*ve, axis ? glm::vec3{pilotTip.x - 40.f, 0.f, pilotTip.z} : glm::vec3{0.f});
    tip  = view::modelPoint(*ve, pilotTip);
    return true;
}
float wallOffset()
{
    return glm::length(handpose::wallPush(HAND_MAIN));
}
void crosshair(glm::vec3& org, glm::vec3& dir)
{
    flatplay::crosshairRay(hands::current(), geom::vec(cl.viewangles), org, dir);
}
bool flat()
{
    return flatplay::active();
}
bool pit(float& radius, float& depth, float& spin)
{
    return decals::drillPitNow(cl.viewentity * 2 + HAND_MAIN, radius, depth, spin);
}
bool viewTest(testkit::Tally& t, const char* name, const char* phase, int& fxCarves)
{
    if (!strcmp(phase, "remote"))
    {
        // Multiplayer, on a remote client: another player's drill seen boring (his avatar's gun's flags), its debris.
        const ViewStats& rs = viewStats();
        Con_Printf("drill_remote: %d frames another player's drill bored, %d of its debris thrown here\n",
                   rs.remoteBoring,
                   rs.remoteDebris);
        t.check(rs.remoteBoring > 0, name, "another player's drill seen boring");
        t.check(rs.remoteDebris > 0, name, "its debris thrown here");
        // drillfx: his drill's grinding effects, the hole's carves' bursts and his bit's heat, here.
        const drillfx::Stats& f = drillfx::stats();
        Con_Printf("drill_remote: fx %d frames, %d made, %d bursts (%d made), his bit's heat %.2f\n",
                   f.remoteFrames,
                   f.remoteMade,
                   f.bursts,
                   f.burstMade,
                   f.peakRemoteHeat);
        t.check(f.remoteFrames > 0 && f.remoteMade > 0, name, "his drill's grinding effects made here");
        t.check(f.bursts > 0 && f.burstMade > 0, name, "his hole's carves burst here");
        t.check(f.peakRemoteHeat > 0.f, name, "his drill's bit heated here");
        // drillsound: his drill's motor and grind heard from him (its layers up, here)
        const drillsound::Probe ds = drillsound::probe(HAND_MAIN);
        Con_Printf("drill_remote: %d frames another player's drill's layers up, %d grinding\n",
                   ds.remoteFrames,
                   ds.remoteGrind);
        t.check(ds.remoteFrames > 0, name, "another player's drill's motor heard here");
        t.check(ds.remoteGrind > 0, name, "... and its grind on the wall");
        // drillfeel: his spiral bit seen turning here
        float turned = 0.f;
        for (int e = 1; e <= cl.maxclients && e <= MAX_SCOREBOARD; e++)
        {
            turned += e != cl.viewentity ? drillspin::probe(e, HAND_MAIN).turned + drillspin::probe(e, HAND_OFF).turned : 0.f;
        }
        Con_Printf("drill_remote: another player's bit turned %.0f degrees here\n", turned);
        t.check(turned > 360.f, name, "another player's bit seen turning");
        t.verdict(name);
        return true;
    }
    if (!strcmp(phase, "pit"))
    {
        const char* what = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        if (!strcmp(what, "hole") || !strcmp(what, "end"))
        {
            // drillfloor f1 (the picture of the moment the hole takes the pit's place): `pit hole` bores the
            // drill's sphere where `vr_decal_carve_test pit <progress>` laid its pit; `pit end` takes that pit
            // away as the drill does once the wall's face is gone.
            glm::vec3 centre, normal;
            if (!decals::carveTestSpot(centre, normal))
            {
                Con_Printf("drill_pit: vr_decal_carve_test pit <progress> first\n");
                return true;
            }
            if (what[0] == 'e')
            {
                decals::drillPitEnd(-9, true);
                return true;
            }
            interactive::tests().bore(centre, normal);
            return true;
        }
        // mp_drill, on the host and on a remote client: the pits the held spots were given here (your own bit's,
        // another player's copy's), gone with their holes; the last one's place (the same on every client).
        const drillfx::Stats& f = drillfx::stats();
        Con_Printf("drill_pit: %d frames, %d left, %d gone, the last at %.1f %.1f %.1f\n",
                   f.pitFrames,
                   f.pitLeft,
                   f.pitGone,
                   f.pitAt[0],
                   f.pitAt[1],
                   f.pitAt[2]);
        t.check(f.pitFrames > 0, name, "a held spot's pit laid here");
        t.check(f.pitGone >= 1, name, "a pit gone with the wall's face (the hole in its place)");
        t.verdict(name);
        return true;
    }
    if (!strcmp(phase, "offgrip"))
    {
        // The other hand holding a hotspot (the script takes it): its drawn fist's hole round the handlebar (its top or a
        // side) -- the bar's axis within the tube's radius and a little of the fist's middle, the fist's hole along it.
        const view::ViewEntity* ve = view::heldWeapon(HAND_MAIN);
        glm::vec3               centre, dir;
        const bool              drill = ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill);
        if (t.check(drill, name, "the drill drawn") &&
            t.check(twohand::helping(HAND_OFF), name, "the other hand holds the drill") &&
            t.check(view::drawnGripChannel(HAND_OFF, centre, dir), name, "the other hand's fist drawn"))
        {
            const DrawnFrame df  = drawnFrame(*ve);
            const glm::mat3  inv = glm::inverse(df.m);
            const glm::vec3  pm  = inv * (centre - df.o);
            glm::vec3        along{0.f};
            const float      off   = offBar(pm, along);
            const float      turn  = za::abs(glm::dot(glm::normalize(inv * dir), along));
            const float      angle = glm::degrees(glm::acos(za::min(turn, 1.f)));
            Con_Printf(
                "drill_offgrip: the other fist at %.2f %.2f %.2f (model), %.2f off the handlebar's axis, %.0f "
                "degrees across it\n",
                pm.x,
                pm.y,
                pm.z,
                off,
                angle);
            t.check(off < 1.6f, name, "the other fist on the handlebar");
            t.check(angle < 35.f, name, "the other fist closed along the bar");
        }
        t.verdict(name);
        return true;
    }
    if (!strcmp(phase, "spin"))
    {
        // drillfeel: the main hand's spiral bit turning as drawn (vr_drillspin.cpp). `spin reset`: from here; `spin
        // run`: at its speed, drawn between two of its spin frames, never far in a frame; `spin bore`: a wall pushed
        // into slowed it since; `spin rest`: let go, it ran down and stopped where its still frame has it.
        const char*             what = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        const drillspin::Probe  sp   = drillspin::probe(cl.viewentity, HAND_MAIN);
        const float             rate = vr_drill_spin_rate.value;
        const view::ViewEntity* ve   = view::heldWeapon(HAND_MAIN);
        Con_Printf("drill_spin: %s: %.0f degrees a second at %.0f, %.0f in %d frames, %.1f at most in one, slowest %.0f\n",
                   what,
                   sp.speed,
                   sp.turn,
                   sp.turned,
                   sp.frames,
                   sp.mostStep,
                   sp.slowest < 1e8f ? sp.slowest : 0.f);
        if (!strcmp(what, "run"))
        {
            t.check(sp.speed > rate * 0.45f && sp.speed < rate * 1.01f, name, "the bit turning at its speed");
            t.check(sp.mostStep > 0.f && sp.mostStep <= 60.f, name, "never far enough in a frame to seem to turn back");
            t.check(ve && ve->poseFrame[0] >= 11 && ve->poseFrame[1] >= 11 && ve->poseFrame[0] != ve->poseFrame[1],
                    name,
                    "drawn between two of its spin frames");
        }
        else if (!strcmp(what, "bore"))
        {
            t.check(sp.slowest < rate * 0.97f, name, "the wall's load slowed it");
        }
        else if (!strcmp(what, "rest"))
        {
            const float half = sp.turn / 180.f;
            t.check(sp.speed <= 0.f, name, "let go, it stopped");
            t.check(za::abs(half - static_cast<float>(static_cast<int>(half + 0.5f))) < 0.001f, name, "at its still frame");
        }
        else
        {
            drillspin::resetProbe(cl.viewentity, HAND_MAIN);
            t.check(!strcmp(what, "reset"), name, "spin reset, run, bore or rest");
        }
        t.verdict(name);
        return true;
    }
    if (!strcmp(phase, "fxreset") || !strcmp(phase, "fx") || !strcmp(phase, "fxcool"))
    {
        // drillfx: the drill's grinding effects (vr_drillfx.cpp), your main hand's.
        drillfx::Stats& f = drillfx::stats();
        if (!strcmp(phase, "fxreset"))
        {
            fxCarves = qvr::seatobs::fixture().world.carve.carved();
            f        = drillfx::Stats{};
            t.check(true, name, "the drill's effects' counts reset");
            t.verdict(name);
            return true;
        }
        const gunfx::BarrelHeat h = gunfx::barrelHeat(HAND_MAIN, weapons::heldSlot(HAND_MAIN));
        if (!strcmp(phase, "fxcool"))
        {
            Con_Printf("drill_fxcool: heat %.3f (peak %.3f)\n", h.heat, f.peakHeat);
            t.check(f.peakHeat > 0.f && h.heat < f.peakHeat * 0.8f, name, "the bit cooled once it stopped grinding");
            t.verdict(name);
            return true;
        }
        const bool  carved = Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "carved");
        const bool  flat   = flatplay::active();
        const float secs   = static_cast<float>(f.frames) / 72.f;
        const int   made   = f.sparks + f.dust + f.chips + f.smoke + f.glow;
        Con_Printf(
            "drill_fx: %d frames grinding (material %d, strength %.2f): sparks %d dust %d chips %d smoke %d glow %d "
            "chunks %d; bursts %d (%d made); heat %.2f (now %.2f, glow %.2f); shake %.2f mm; flat view %.2f deg; "
            "buzzes %d; capped %d\n",
            f.frames,
            f.material,
            f.strength,
            f.sparks,
            f.dust,
            f.chips,
            f.smoke,
            f.glow,
            f.chunks,
            f.bursts,
            f.burstMade,
            f.peakHeat,
            h.heat,
            h.glow,
            f.peakShake,
            f.peakFlat,
            f.haptics,
            f.capped);
        t.check(f.frames > 0, name, "the bit seen grinding a wall");
        if (carved)
        {
            // (the bore's own run: its carves' bursts; the rest is the held grind's, `fx`)
            t.check(f.bursts > 0 && f.burstMade > 0, name, "each carve burst out of the hole");
            t.check(f.bursts == qvr::seatobs::fixture().world.carve.carved() - fxCarves, name, "one burst per committed bore");
            t.verdict(name);
            return true;
        }
        t.check(f.bursts == 0, name, "grinding alone made no burst");
        if (f.material == 0)
        {
            t.check(f.sparks > f.frames / 4, name, "metal: many sparks");
        }
        else if (f.material == 1)
        {
            t.check(f.sparks > 0 && f.dust > 0 && f.chips > 0, name, "stone: sparks, dust and chips");
        }
        else
        {
            t.check(f.sparks == 0 && f.chips > 0, name, "wood or dirt: chips, no sparks");
        }
        t.check(f.glow > 0 && f.smoke > 0, name, "the grinding glow and smoke");
        t.check(f.peakHeat >= 0.15f && h.glow > 0.f, name, "the bit heated, glowing");
        t.check(f.peakShake >= za::max(0.f, vr_drill_shake_mm.value) * 0.2f, name, "the drill shook as it ground");
        if (flat)
        {
            t.check(f.peakFlat > 0.f, name, "flat: the view shook a little");
        }
        else
        {
            t.check(f.peakFlat == 0.f, name, "in a headset the view never shakes");
            t.check(f.haptics > 0, name, "the controllers buzzed");
        }
        // A second idle seat must never inherit the first one's shake.
        if (seat::inPlay() == 1 && seat::current().index == 0)
        {
            const seat::Scope other(seat::at(1));
            glm::vec3         pos, angles;
            drillfx::handShake(HAND_MAIN, 0.f, pos, angles);
            t.check(pos == glm::vec3{0.f} && angles == glm::vec3{0.f}, name, "no shake in the other seat");
        }
        const float cap = za::max(0.f, vr_drill_fx_cap.value);
        t.check(static_cast<float>(made) <= cap * secs + cap, name, "within the particle budget");
        t.verdict(name);
        return true;
    }
    if (!strcmp(phase, "sound"))
    {
        // drillsound: the main hand's drill's layers (vr_drillsound.cpp). `sound spin`: running, the trigger held: the
        // motor up, flat out over its idle (then the peaks reset); `sound bore`: since then the bit ground a wall
        // (a material's layer up) and was pushed into it (a load); `sound old`: vr_drill_sound_old 1: none of it.
        const char*             what       = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        const drillsound::Probe ds         = drillsound::probe(HAND_MAIN);
        constexpr const char*   surfaces[] = {"idle", "run", "stone", "metal", "wood"};
        Con_Printf(
            "drill_sound: %s: motor %.2f spin %.2f load %.2f (peak %.2f), surface %s, layers %.2f %.2f %.2f %.2f %.2f "
            "(peaks %.2f %.2f %.2f %.2f %.2f), %d playing\n",
            what,
            ds.motor,
            ds.spin,
            ds.load,
            ds.peakLoad,
            surfaces[ds.surface],
            ds.level[0],
            ds.level[1],
            ds.level[2],
            ds.level[3],
            ds.level[4],
            ds.peakLevel[0],
            ds.peakLevel[1],
            ds.peakLevel[2],
            ds.peakLevel[3],
            ds.peakLevel[4],
            ds.playing);
        if (!strcmp(what, "spin"))
        {
            t.check(ds.motor > 0.9f, name, "the motor running (its loops in)");
            t.check(ds.spin > 0.9f, name, "the bit spun up");
            t.check(ds.level[drillsound::Run] > ds.level[drillsound::Idle], name, "the flat-out loop over the idle");
            t.check(ds.playing >= 1 || !ds.mixer, name, "a layer playing (a sound device)");
            drillsound::resetProbe();
        }
        else if (!strcmp(what, "bore"))
        {
            const float grind = za::max(ds.peakLevel[drillsound::Stone],
                                        za::max(ds.peakLevel[drillsound::Metal], ds.peakLevel[drillsound::Wood]));
            t.check(grind > 0.1f, name, "a wall's grind layer up");
            t.check(ds.peakLoad > 0.05f, name, "the bit pushed into the wall (a load)");
        }
        else if (!strcmp(what, "old"))
        {
            t.check(ds.playing == 0 && ds.motor <= 0.f, name, "vr_drill_sound_old 1: no layer of the client's");
        }
        else
        {
            t.check(false, name, "sound spin, bore or old");
        }
        t.verdict(name);
        return true;
    }

    return false;
}
} // namespace qvr::drill::probe
