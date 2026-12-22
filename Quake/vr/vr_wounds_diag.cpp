#include "vr_pose_hosts.hpp"
// vr_wounds_diag.cpp -- the wounds' tests and reports: vr_wounds_test, vr_wounds_dump, vr_wounds_info, vr_gore_hands_test,
// vr_wrist_blood_test, vr_gore_wash_test, vr_gore_hands_info and vr_gore_spatter_test.
// Split from vr_wounds.cpp (a pure move); what they share is in vr_wounds_internal.hpp.

#include "vr_wound_hosted.hpp"
#include "vr_seat_dispatch.hpp"
#include "q_types.h"
#include "vr_modelmetadata.hpp"
#include "vr_geom.hpp"
#include "vr_wounds_internal.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include "q_defs.h"
#include <stdlib.h>
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "image.h"
#include "glquake.h"
#include "vr_engine_render.hpp"
#include "vr_wounds.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "vr_modelcollide.hpp"
#include "vr_protocol.hpp"
#include "vr_view.hpp"
#include "vr_avatar.hpp"
#include "vr_client.hpp"
#include "vr_held.hpp"
#include "vr_rangerhead.hpp"
#include "vr_testkit.hpp"
#include "vr_drips.hpp"
#include "vr_rainmap.hpp"
#include "vr_weather.hpp"
#include "vr_weather_test.hpp"
#include "pr_comp.h"
#include "edict.h"
#include "world.h"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_host.h"
#include "q_gltypes.h"


namespace qvr::wounds
{
using namespace detail;

namespace
{

// A brush model's box mask (`layer`): the texels with blood in each of its six cells (+x -x +y -y +z -z, the model's
// own axes), and the cell of the side facing `from` (the world).
int boxCells(int layer, int cells[6], const glm::vec3& from)
{
    const Mask&      m = masks[static_cast<za::SizeT>(layer)];
    za::Vector<byte> rgba(static_cast<za::SizeT>(m.w) * static_cast<za::SizeT>(m.h) * 4);
    GLint            previous = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previous);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, fbo);
    attach(GL_READ_FRAMEBUFFER, layer);
    glReadPixels(0, 0, m.w, m.h, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previous));
    for (int i = 0; i < 6; i++)
    {
        cells[i] = 0;
    }
    for (int y = 0; y < m.h; y++)
    {
        for (int x = 0; x < m.w; x++)
        {
            if (rgba[(static_cast<za::SizeT>(y) * static_cast<za::SizeT>(m.w) + static_cast<za::SizeT>(x)) * 4] > 0)
            {
                cells[za::min(y * 2 / za::max(m.h, 1), 1) * 3 + za::min(x * 3 / za::max(m.w, 1), 2)]++;
            }
        }
    }
    // The side facing `from`: its way in the model's frame (its axes as a held brush model's are placed: vr_held.cpp).
    const entity_t& e     = *m.ent;
    const glm::vec3 local = glm::transpose(held::axesFromAngles(e.angles, true)) * (from - thingCentre(e));
    const glm::vec3 a     = glm::abs(local);
    const int       axis  = a.x >= a.y && a.x >= a.z ? 0 : a.y >= a.z ? 1 : 2;
    return axis * 2 + (local[axis] >= 0.f ? 0 : 1);
}

} // namespace

namespace
{

// The view masks' blood (off hand, main hand, body): texels with any (-1: no mask), and their blood summed (1 a texel
// full).
void viewBlood(int count[3], double sum[3])
{
    entity_t* own[3]{};
    view::woundTargets(own);
    const za::SizeT  side = static_cast<za::SizeT>(za::max(layerSize, fineSize));
    za::Vector<byte> rgba(side * side * 4);
    GLint            previous = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previous);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, fbo);
    for (int part = 0; part < 3; part++)
    {
        entity_t* e     = own[part < 2 ? 1 + part : 0];
        count[part]     = -1;
        sum[part]       = 0.0;
        const int layer = e && array ? acquire(e, true, false) : -1;
        if (layer < 0)
        {
            continue;
        }
        const Mask& m = masks[static_cast<za::SizeT>(layer)];
        count[part]   = 0;
        int              in[2], side[2];
        const int        n = layersOf(layer, in, side);
        za::Vector<byte> other(static_cast<za::SizeT>(m.w) * static_cast<za::SizeT>(m.h), 0);
        for (int k = 0; k < n; k++) // (your body's: both sides; the blood on it not yours too)
        {
            if (hasOther(layer))
            {
                attachBlood(GL_READ_FRAMEBUFFER, in[k]);
                glPixelStorei(GL_PACK_ALIGNMENT, 1); // (rows of any width)
                glReadPixels(0, 0, m.w, m.h, GL_RED, GL_UNSIGNED_BYTE, other.data());
                glPixelStorei(GL_PACK_ALIGNMENT, 4);
            }
            attach(GL_READ_FRAMEBUFFER, in[k]);
            glReadPixels(0, 0, m.w, m.h, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
            for (int p = 0; p < m.w * m.h; p++)
            {
                const int r = za::max<int>(rgba[static_cast<za::SizeT>(p) * 4], other[static_cast<za::SizeT>(p)]);
                count[part] += r > 0 ? 1 : 0;
                sum[part] += r / 255.0;
            }
        }
    }
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previous));
}

void printBoxCells(int layer, const glm::vec3& from, const char* fromName)
{
    int                          cells[6];
    const int                    facing   = boxCells(layer, cells, from);
    static constexpr const char* names[6] = {"+x", "-x", "+y", "-y", "+z", "-z"};
    Con_Printf("    its sides: +x %d, -x %d, +y %d, -y %d, +z %d, -z %d; facing %s: %s (%d texels)\n",
               cells[0],
               cells[1],
               cells[2],
               cells[3],
               cells[4],
               cells[5],
               fromName,
               names[facing],
               cells[facing]);
}

} // namespace


// vr_gore_hands_test [off|main] [amount]: a gib's blood on a hand, as taking one (the main hand; vr_gore_hands).
void handsTest_f()
{
    const int   hand   = Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "off") == 0 ? 0 : 1;
    const float amount = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : za::max(0.25f, vr_gore_hands.value);
    if (!vr_wounds.value)
    {
        Con_Printf("vr_gore_hands_test: dynamic wounds disabled\n");
        return;
    }
    if (!ensureTexture())
    {
        return;
    }
    smearHand(hand, za::max(1, static_cast<int>(amount * 4.f + 0.5f)), amount);
    end();
    Con_Printf("vr_gore_hands_test: a gib's blood on the %s hand\n", hand ? "main" : "off");
}

// A local seam wound starting on either model, for both-direction regression and the in-game Debug page.
// vr_wrist_blood_test hand|arm [main|off]: one wound at the shared hand/arm seam.
void wristTest_f()
{
    const int        hand = Cmd_Argc() > 2 && ZA_STRCMP(Cmd_Argv(2), "off") == 0 ? 0 : 1;
    const bool       arm  = Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "arm") == 0;
    entity_t*        own[3]{};
    avatar::Skeleton sk;
    view::woundTargets(own);
    if (!vr_wounds.value || !own[0] || !own[hand + 1] || !avatar::skeleton(sk) || !ensureTexture())
    {
        Con_Printf("wrist blood: enable Dynamic Wounds and the body with jointed hands\n");
        return;
    }
    entity_t* source = own[arm ? 0 : hand + 1];
    const int layer  = acquire(source, true, true);
    if (layer < 0)
    {
        return;
    }
    const glm::vec3   axis = glm::normalize(sk.wrist[hand] - sk.elbow[hand]);
    za::Vector<Splat> splats;
    splats.pushBack(
        woundSplat(sk.wrist[hand], 0.12f * sk.m2w, glm::vec3{0.f, 0.f, 1.f}, axis, 1.f, 0.12f * sk.m2w, -1.f, 0.f, paintBlood));
    int before[2]{};
    for (int i = 0; i < 2; i++)
    {
        const int l = acquire(own[i == 0 ? 0 : hand + 1], true, true);
        double    sum;
        if (l >= 0)
        {
            int       in[2], side[2];
            const int n = layersOf(l, in, side);
            for (int j = 0; j < n; j++)
            {
                int count;
                maskBlood(in[j], count, sum, l);
                before[i] += count;
            }
        }
    }
    paint(layer, source, splats);
    bridgeOwnWound(source, splats);
    end();
    int after[2]{};
    for (int i = 0; i < 2; i++)
    {
        const int l = acquire(own[i == 0 ? 0 : hand + 1], true, false);
        double    sum;
        if (l >= 0)
        {
            int       in[2], side[2];
            const int n = layersOf(l, in, side);
            for (int j = 0; j < n; j++)
            {
                int count;
                maskBlood(in[j], count, sum, l);
                after[i] += count;
            }
        }
    }
    Con_Printf("wrist blood: from %s %s, body %d -> %d, hand %d -> %d texels\n",
               arm ? "arm" : "hand",
               hand ? "main" : "off",
               before[0],
               after[0],
               before[1],
               after[1]);
}

// vr_gore_wash_test [amount]: `amount` (0.25) of the blood washed off your hands and body at once, as water over them
// would (each texel once: washUnder's stencil).
void washTest_f()
{
    const float amount = Cmd_Argc() > 1 ? static_cast<float>(atof(Cmd_Argv(1))) : 0.25f;
    if (!vr_wounds.value || !ensureTexture())
    {
        return;
    }
    entity_t* own[3]{};
    view::woundTargets(own);
    int washed = 0;
    for (entity_t* e : own)
    {
        const int layer = e ? acquire(e, true, false) : -1;
        if (layer >= 0)
        {
            washUnder(layer, e, e->origin[2] + 256.f, za::clamp(amount, 0.f, 1.f));
            washed++;
        }
    }
    end();
    if (washed && cl.stats[STAT_HEALTH] > 0)
    {
        markWashed(); // as a wash: your wounds re-open after (vr_gore_reopen_delay), bleeding back in
    }
    Con_Printf("vr_gore_wash_test: %.2f washed off %d of your masks (%s)\n",
               static_cast<double>(amount),
               washed,
               "each texel once");
}

// vr_gore_hands_info: the player's wounds kept to re-open, the wash, the blood on the hands and the body (texels), and
// on your gear (vr_gore_gear: the weapons and props you hold or held).
void handsInfo_f()
{
    const double now = cl.time;
    Con_Printf("gore hands: %d wounds kept, %s, last wash %.1f s ago, re-open %s",
               static_cast<int>(playerWounds.size()),
               lastWash > -1e8 && now - lastWash < 0.25 ? "washing" : "dry",
               lastWash > -1e8 ? now - lastWash : -1.0,
               !reopenPending      ? "none"
               : reopenStart < 0.0 ? "pending"
                                   : "under way");
    if (reopenPending && reopenStart < 0.0)
    {
        Con_Printf(" (in %.1f s)", static_cast<double>(vr_gore_reopen_delay.value) - (now - lastWash));
    }
    else if (reopenPending && !playerWounds.empty())
    {
        double bled = 0.0; // (each wound's blood back, vr_gore_reopen_fade: the mean)
        for (const LoggedWound& w : playerWounds)
        {
            bled += static_cast<double>(w.bled);
        }
        Con_Printf(" (blood back %.2f, %d smears)", bled / static_cast<double>(playerWounds.size()), reopenSmears);
    }
    const int carried[2]{cl.stats[protocol::STAT_QVR_CARRYOFF], cl.stats[protocol::STAT_QVR_CARRYMAIN]};
    Con_Printf(", carried %d %s, %d %s\n",
               carried[0],
               isGib(carried[0]) ? "(a gib)" : "",
               carried[1],
               isGib(carried[1]) ? "(a gib)" : "");
    if (vr_wounds.value && array)
    {
        int    count[3];
        double sum[3];
        viewBlood(count, sum);
        static constexpr const char* names[3] = {"off hand", "main hand", "body"};
        for (int i = 0; i < 3; i++)
        {
            if (count[i] < 0)
            {
                Con_Printf("  %s: no mask\n", names[i]);
            }
            else
            {
                Con_Printf("  %s: blood on %d texels (%.1f)\n", names[i], count[i], sum[i]);
            }
        }
    }
    // Your gear's blood (vr_gore_gear): held, lying about, kept for a hand.
    for (int i = 0; i < maskCount() && array; i++)
    {
        const Mask& m = masks[static_cast<za::SizeT>(i)];
        if (!m.gear || !m.ent)
        {
            continue;
        }
        int    count;
        double sum;
        maskBlood(i, count, sum);
        entity_t* inHolster[protocol::numHolsters];
        int       holsterWeapon[protocol::numHolsters];
        holstered(inHolster, holsterWeapon);
        const char* where = parkIndex(m.ent) >= 0 ? "kept"
                            : m.ent == gearOf(0)  ? "in the off hand"
                            : m.ent == gearOf(1)  ? "in the main hand"
                            : inWorld(m.ent) ? va("in the world (entity %d)", static_cast<int>(m.ent - cl_entities))
                                             : "holstered";
        for (int stat = 0; stat < protocol::numHolsters; stat++)
        {
            where = m.ent == inHolster[stat] ? va("in holster %d", stat) : where;
        }
        Con_Printf("  gear #%d %s %s: blood on %d texels (%.1f)\n", m.weapon, m.model ? m.model->name : "?", where, count, sum);
        if (m.model && m.model->type == mod_brush && parkIndex(m.ent) < 0)
        {
            printBoxCells(i, geom::vec(r_refdef.vieworg), "you");
        }
    }
}

// vr_gore_spatter_test [blow|saw|shot|gib] [distance]: blood thrown onto you as by a blow `distance` units ahead of
// what the main hand holds (6), a chainsaw's cut there, a shot hitting `distance` ahead of the eyes (40), a gib
// striking the main hand (vr_gore_spatter*; archive/ROUND21.md, "Blood on you, your weapons and props"). `arm
// [main|off] [count]`: `count` (3) bleeding marks on that forearm alone, as wounds spread them (one arm's never on the
// other: archive/ROUND21.md, "Chunky arms on their own texels").
void spatterTest_f()
{
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "blow";
    if (!vr_wounds.value || !ensureTexture())
    {
        Con_Printf("vr_gore_spatter_test: Dynamic Wounds are off\n");
        return;
    }
    if (ZA_STRCMP(what, "arm") == 0)
    {
        const int hand = Cmd_Argc() > 2 && ZA_STRCMP(Cmd_Argv(2), "off") == 0 ? 0 : 1;
        armMarks(hand, Cmd_Argc() > 3 ? atoi(Cmd_Argv(3)) : 3, 1.f, 0.f, true);
        end();
        Con_Printf("vr_gore_spatter_test: bleeding marks on the %s forearm\n", hand ? "main" : "off");
        return;
    }
    entity_t* own[3]{};
    view::woundTargets(own);
    vec3_t fwd, right, upv;
    AngleVectors(r_refdef.viewangles, fwd, right, upv);
    const glm::vec3 ahead{fwd[0], fwd[1], fwd[2]};
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const bool      offProp = ZA_STRCMP(what, "propoff") == 0; // (as prop, on what the off hand holds)
    entity_t*       g       = gearOf(offProp ? 0 : 1);
    const glm::vec3 hand    = g ? originOf(*g) : own[2] ? originOf(*own[2]) : eye + ahead * 16.f;
    const bool shot = ZA_STRCMP(what, "shot") == 0, gib = ZA_STRCMP(what, "gib") == 0, saw = ZA_STRCMP(what, "saw") == 0;
    const bool propblow = ZA_STRCMP(what, "propblow") == 0;
    const bool prop     = ZA_STRCMP(what, "prop") == 0 || propblow || offProp;
    if (ZA_STRCMP(what, "burst") == 0) // a gibbing `distance` units ahead (48), a little under your eyes: on what lies near
    {
        const float     d  = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : 48.f;
        const glm::vec3 at = eye + glm::normalize(glm::vec3{ahead.x, ahead.y, 0.f}) * d - glm::vec3{0.f, 0.f, 24.f};
        const float     org[3]{at.x, at.y, at.z};
        burst(org, Cmd_Argc() > 3 ? static_cast<float>(atof(Cmd_Argv(3))) : 2.f);
        Con_Printf("vr_gore_spatter_test: a gibbing at %.0f %.0f %.0f (%d splashes)\n",
                   at.x,
                   at.y,
                   at.z,
                   static_cast<int>(splashes.size()));
        return;
    }
    if (ZA_STRCMP(what, "holster") == 0) // a hit's blood just out from holster `slot`'s weapon (2: the left hip; 0..5)
    {
        const int stat = Cmd_Argc() > 2 ? za::clamp(atoi(Cmd_Argv(2)), 0, protocol::numHolsters - 1) : 2;
        entity_t* inHolster[protocol::numHolsters];
        int       holsterWeapon[protocol::numHolsters];
        holstered(inHolster, holsterWeapon);
        if (!inHolster[stat])
        {
            Con_Printf("vr_gore_spatter_test: holster %d draws no weapon (id %d)\n", stat, holsterWeapon[stat]);
            return;
        }
        const glm::vec3   at = originOf(*inHolster[stat]) + glm::normalize(glm::vec3{ahead.x, ahead.y, 0.f}) * 8.f;
        za::Vector<Splat> splats;
        splats.pushBack(spatterSplat(at, 26.f, 1.5f, 8.f, 0.3f, 1.f));
        paintOnYou(splats, at, 26.f, true);
        end();
        Con_Printf("vr_gore_spatter_test: blood just out from holster %d's weapon #%d\n", stat, holsterWeapon[stat]);
        return;
    }
    const float dist = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : shot ? 40.f : gib ? 0.f : 6.f;
    Event       ev;
    ev.num    = 0;
    ev.dir    = ahead;
    ev.amount = 30;
    ev.kind   = shot ? KindShot : KindMelee;
    ev.org    = shot ? eye + ahead * dist : hand + ahead * dist;
    if (prop) // a blow on what the main hand holds, on its side facing you (`distance` units past its bounding sphere, -4 by default): the blood seen on it
    {
        if (!g)
        {
            Con_Printf("vr_gore_spatter_test: the %s hand holds nothing\n", offProp ? "off" : "main");
            return;
        }
        glm::vec3 mid = originOf(*g);
        if (g->model && g->model->type == mod_brush)
        {
            float c[3];
            R_BModelCentre(g, c);
            mid = geom::vec(c);
        }
        const glm::vec3 toEye = glm::normalize(eye - mid);
        ev.org = mid + toEye * (modelRadius(g->model) + (Cmd_Argc() > 2 ? dist : -4.f)); // (just past its corners)
        ev.dir = toEye; // (struck there: the blow going your way)
        if (propblow)
        {
            // Swung away from you into a monster (vr_gore_spatter_test propblow): the blow's contact as the server
            // finds it, inside what struck, on your side of its middle; the far side struck.
            ev.org = mid + toEye * (modelRadius(g->model) * 0.3f);
            ev.dir = -toEye;
        }
    }
    if (gib)
    {
        const glm::vec3 at = (own[2] ? originOf(*own[2]) : hand) + ahead * dist;
        gibStrike(at, 3.f, vr_gore_spatter_gibs.value);
        Con_Printf("vr_gore_spatter_test: a gib struck at %.0f %.0f %.0f\n", at.x, at.y, at.z);
    }
    else
    {
        clearSpattered();
        spatterFrom(ev, shot ? -1 : saw ? 1 : 0);
        Con_Printf("vr_gore_spatter_test: a %s's blood from %.0f %.0f %.0f\n",
                   shot   ? "shot"
                   : saw  ? "chainsaw cut"
                   : prop ? "blow on your prop"
                          : "blow",
                   ev.org.x,
                   ev.org.y,
                   ev.org.z);
    }
    end();
    if (prop && g && g->model && g->model->type == mod_brush)
    {
        if (const int layer = acquire(g, false, false); layer >= 0)
        {
            printBoxCells(layer, eye, "you");
        }
    }
}

// vr_wounds_test <entity|self|ahead|nearest> <kind> [amount] [right] [up]: a wound as the server would send it, on
// entity number n (or the player; the model nearest the view's line; the monster model nearest the view), from the view
// (the player: from ahead), kind QVR_WOUND_* (1 shot .. 9 liquid), `right`/`up` units off the model's middle (a liquid:
// `up` is its surface's height over the model's feet).
void test_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf(
            "vr_wounds_test <entity number | self | ahead | nearest> <kind 1 shot, 2 nail, 3 melee, 4 blast, 5 burn, 6 zap, 7 lava, 8 slime, "
            "9 liquid> [amount] [right] [up] [extra]\n");
        return;
    }
    if (ZA_STRCMP(Cmd_Argv(1), "all") == 0) // every model drawn with an alias model (monsters, corpses, items): a stress test
    {
        char args[256];
        q_snprintf(args,
                   sizeof(args),
                   "%s %s %s %s %s",
                   Cmd_Argc() > 2 ? Cmd_Argv(2) : "1",
                   Cmd_Argc() > 3 ? Cmd_Argv(3) : "20",
                   Cmd_Argc() > 4 ? Cmd_Argv(4) : "0",
                   Cmd_Argc() > 5 ? Cmd_Argv(5) : "0",
                   Cmd_Argc() > 6 ? Cmd_Argv(6) : "0");
        int n = 0;
        for (int i = 1; i < cl.num_entities; i++)
        {
            const entity_t& c = cl_entities[i];
            if (i != cl.viewentity && c.model && c.model->type == mod_alias && c.msgtime >= cl.mtime[1] - 0.2 &&
                !modelmeta::has(c.model, modelmeta::Trait::ViewWeapon))
            {
                Cbuf_InsertText(va("vr_wounds_test %d %s\n", i, args));
                n++;
            }
        }
        Con_Printf("vr_wounds_test: %d models\n", n);
        return;
    }
    Event      ev;
    const bool self = ZA_STRCMP(Cmd_Argv(1), "self") == 0;
    ev.num          = self ? cl.viewentity : atoi(Cmd_Argv(1));
    if (ZA_STRCMP(Cmd_Argv(1), "ahead") == 0) // the model nearest the view's line, ahead
    {
        const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
        vec3_t          fwd, right, upv;
        AngleVectors(r_refdef.viewangles, fwd, right, upv);
        float best = 0.6f;
        for (int i = 1; i < cl.num_entities; i++)
        {
            const entity_t& c = cl_entities[i];
            if (i == cl.viewentity || !c.model || c.model->type != mod_alias || c.msgtime < cl.mtime[1] - 0.2)
            {
                continue;
            }
            const glm::vec3 to   = geom::vec(c.origin) - eye;
            const float     cosA = glm::dot(glm::normalize(to), geom::vec(fwd));
            if (vr_wounds_debug.value)
            {
                Con_Printf("  %d %s cos %.2f dist %.0f\n", i, c.model->name, cosA, glm::length(to));
            }
            if (cosA > best && glm::length(to) < 1000.f)
            {
                best   = cosA;
                ev.num = i;
            }
        }
        if (ev.num > 0)
        {
            const entity_t& c = cl_entities[ev.num];
            Con_Printf("vr_wounds_test: entity %d (%s) at %.0f %.0f %.0f\n",
                       ev.num,
                       c.model->name,
                       c.origin[0],
                       c.origin[1],
                       c.origin[2]);
        }
    }
    if (ZA_STRCMP(Cmd_Argv(1), "nearest") ==
        0) // the monster model nearest the view (its .mdl: progs/, not an item, a weapon, a gib)
    {
        const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
        float           best = 1000.f;
        for (int i = 1; i < cl.num_entities; i++)
        {
            const entity_t& c = cl_entities[i];
            if (i == cl.viewentity || !c.model || c.model->type != mod_alias || c.msgtime < cl.mtime[1] - 0.2 ||
                !modelmeta::has(c.model, modelmeta::Trait::Progs) || modelmeta::has(c.model, modelmeta::Trait::ViewWeapon) ||
                modelmeta::has(c.model, modelmeta::Trait::Gib) || modelmeta::has(c.model, modelmeta::Trait::Hand) ||
                modelmeta::has(c.model, modelmeta::Trait::Body) || ZA_STRNCMP(c.model->name, "progs/vr_", 9) == 0)
            {
                continue;
            }
            const float d = glm::distance(geom::vec(c.origin), eye);
            if (d < best)
            {
                best   = d;
                ev.num = i;
            }
        }
    }
    ev.kind           = atoi(Cmd_Argv(2));
    ev.amount         = Cmd_Argc() > 3 ? atoi(Cmd_Argv(3)) : 20;
    const float right = Cmd_Argc() > 4 ? static_cast<float>(atof(Cmd_Argv(4))) : 0.f;
    const float up    = Cmd_Argc() > 5 ? static_cast<float>(atof(Cmd_Argv(5))) : 0.f;
    ev.extra          = Cmd_Argc() > 6 ? atoi(Cmd_Argv(6)) : 0;
    if (ev.num <= 0 || ev.num >= cl.num_entities || !cl_entities[ev.num].model)
    {
        Con_Printf("vr_wounds_test: no entity %d\n", ev.num);
        return;
    }
    const entity_t& e = cl_entities[ev.num];
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    const glm::vec3 mid = origin + glm::vec3{(e.model->mins[0] + e.model->maxs[0]) * 0.5f,
                                             (e.model->mins[1] + e.model->maxs[1]) * 0.5f,
                                             (e.model->mins[2] + e.model->maxs[2]) * 0.5f};
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    glm::vec3       dir;
    if (self)
    {
        const float yaw = glm::radians(cl.viewangles[YAW]);
        dir             = -glm::vec3{za::cos(yaw), za::sin(yaw), 0.f}; // from ahead
    }
    else
    {
        dir = glm::normalize(mid - eye);
    }
    glm::vec3 side = glm::cross(dir, glm::vec3{0.f, 0.f, 1.f});
    side           = glm::length(side) > 0.1f ? glm::normalize(side) : glm::vec3{1.f, 0.f, 0.f};
    ev.dir         = dir;
    ev.org         = (self ? origin + glm::vec3{0.f, 0.f, 4.f} : mid) + side * right + glm::vec3{0.f, 0.f, up};
    if (ev.kind == KindBlast)
    {
        ev.org = mid - dir * 40.f + side * right + glm::vec3{0.f, 0.f, up};
    }
    if (ev.kind >= KindLava)
    {
        ev.org = origin + glm::vec3{0.f, 0.f, e.model->mins[2] + up}; // the surface: `up` over the feet
    }
    events.pushBack(ev);
}

namespace
{

constexpr float headWoundR = 1.5f;    // the test's wounds' radius (units)
constexpr float headWoundNear = 1.5f; // the blood on the head (mapped back onto it) its middle this near the point struck
constexpr float headWoundReach = 5.f; // ... and none of it farther than this (the splat's reach and its ragged edge)
constexpr int   headWoundTexel = 24;  // a texel this red (of 255) has blood

// Your body's mask (both sides' layers: the most of each texel) read back, red only.
void readOwnMask(int layer, za::Vector<byte>& out)
{
    const Mask& m = masks[static_cast<za::SizeT>(layer)];
    out.clear();
    out.resize(static_cast<za::SizeT>(m.w) * static_cast<za::SizeT>(m.h), 0);
    za::Vector<byte> one(out.size(), 0);
    int              in[2], side[2];
    const int        n        = layersOf(layer, in, side);
    GLint            previous = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previous);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, fbo);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    for (int k = 0; k < n; k++)
    {
        attach(GL_READ_FRAMEBUFFER, in[k]);
        glReadPixels(0, 0, m.w, m.h, GL_RED, GL_UNSIGNED_BYTE, one.data());
        for (za::SizeT p = 0; p < out.size(); p++)
        {
            out[p] = za::max(out[p], one[p]);
        }
    }
    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previous));
}

} // namespace

// vr_body_head_wound_test [keep]: your body's head (the ranger's, either: vr_body_ranger_head) given a small wound at
// five points of it as the mirror draws it (its front, left, right, back and crown: the head's triangle farthest that
// way), each painted alone into your body's mask (as a blow's) and read back: the blood in the head's texels, mapped
// back onto the head as posed, must be there (its middle within headWoundNear of the point, none farther than
// headWoundReach); and a wound on the chest must leave the head's texels clean. Verdict "head_wound_test: N passed, M
// failed". Clears your body's mask (keep: then the five head wounds painted on together, to look at in a mirror).
void headWoundTest_f()
{
    testkit::Tally tally;
    const auto     expect = [&](bool ok, const char* what) { tally.check(ok, "head_wound_test", what); };
    float          lo[2], hi[2];
    entity_t*      own[3]{};
    view::woundTargets(own);
    za::Vector<glm::vec3>     verts;
    za::Vector<unsigned>      tris;
    za::Vector<unsigned char> parts;
    za::Vector<glm::vec2>     st;
    const bool                head = rangerhead::headBlock(lo, hi);
    const bool posedOk = own[0] && avatar::posedEntity() == own[0] && avatar::posedMesh(verts, tris, parts, true, &st);
    expect(head, "a ranger's head on the body");
    expect(posedOk, "your body posed");
    const int layer = head && posedOk ? acquire(own[0], true, true) : -1;
    expect(layer >= 0, "your body's wound mask");
    if (layer < 0)
    {
        tally.verdict("head_wound_test");
        return;
    }
    const auto inBlock = [&](const glm::vec2& p) { return p.x >= lo[0] && p.x <= hi[0] && p.y >= lo[1] && p.y <= hi[1]; };
    za::Vector<za::SizeT> headTris; // (the first index of each)
    glm::vec3             centre{0.f};
    for (za::SizeT t = 0; t + 2 < tris.size(); t += 3)
    {
        if (inBlock(st[tris[t]]) && inBlock(st[tris[t + 1]]) && inBlock(st[tris[t + 2]]))
        {
            headTris.pushBack(t);
            centre += (verts[tris[t]] + verts[tris[t + 1]] + verts[tris[t + 2]]) / 3.f;
        }
    }
    expect(headTris.size() >= 12, "the head's triangles in the head block");
    if (headTris.empty())
    {
        tally.verdict("head_wound_test");
        return;
    }
    centre /= static_cast<float>(headTris.size());
    const Mask& m = masks[static_cast<za::SizeT>(layer)];
    Con_Printf("head_wound_test: %d head triangles, the head's middle %.1f %.1f %.1f, the mask %d x %d\n",
               static_cast<int>(headTris.size()),
               centre.x,
               centre.y,
               centre.z,
               m.w,
               m.h);

    // The blood in the head's texels: its middle on the head as posed (by each texel's triangle there), how far its
    // farthest is from `at`, and how many texels.
    za::Vector<byte> red;
    const auto       headBlood = [&](const glm::vec3& at, glm::vec3& middle, float& farthest)
    {
        readOwnMask(layer, red);
        int        count  = 0;
        double     weight = 0.0;
        glm::dvec3 sum{0.0};
        farthest = 0.f;
        for (int y = 0; y < m.h; y++)
        {
            for (int x = 0; x < m.w; x++)
            {
                const byte r = red[static_cast<za::SizeT>(y) * static_cast<za::SizeT>(m.w) + static_cast<za::SizeT>(x)];
                const glm::vec2 p{(static_cast<float>(x) + 0.5f) / static_cast<float>(m.w),
                                  (static_cast<float>(y) + 0.5f) / static_cast<float>(m.h)};
                if (r < headWoundTexel || !inBlock(p))
                {
                    continue;
                }
                for (const za::SizeT t : headTris)
                {
                    const glm::vec2 a = st[tris[t]], b = st[tris[t + 1]], c = st[tris[t + 2]];
                    const float     d = (b.y - c.y) * (a.x - c.x) + (c.x - b.x) * (a.y - c.y);
                    if (za::fabs(d) < 1e-12f)
                    {
                        continue;
                    }
                    const float w0 = ((b.y - c.y) * (p.x - c.x) + (c.x - b.x) * (p.y - c.y)) / d;
                    const float w1 = ((c.y - a.y) * (p.x - c.x) + (a.x - c.x) * (p.y - c.y)) / d;
                    const float w2 = 1.f - w0 - w1;
                    if (w0 < -0.02f || w1 < -0.02f || w2 < -0.02f)
                    {
                        continue;
                    }
                    const glm::vec3 q = verts[tris[t]] * w0 + verts[tris[t + 1]] * w1 + verts[tris[t + 2]] * w2;
                    sum += glm::dvec3{q} * static_cast<double>(r);
                    weight += static_cast<double>(r);
                    farthest = za::max(farthest, glm::distance(q, at));
                    count++;
                    break;
                }
            }
        }
        middle = weight > 0.0 ? glm::vec3{sum / weight} : glm::vec3{0.f};
        return count;
    };

    const float                  yaw = glm::radians(own[0]->angles[YAW]);
    const glm::vec3              fwd{za::cos(yaw), za::sin(yaw), 0.f};
    const glm::vec3              left{-za::sin(yaw), za::cos(yaw), 0.f};
    const glm::vec3              ways[5]  = {fwd, left, -left, -fwd, glm::vec3{0.f, 0.f, 1.f}};
    static constexpr const char* names[5] = {"front", "left", "right", "back", "crown"};
    za::Vector<Splat>            splats;
    za::Vector<Splat>            kept; // (the five, for "keep")
    char                         what[160];
    for (int w = 0; w < 5; w++)
    {
        za::SizeT best    = headTris[0];
        float     bestOut = -1e30f;
        for (const za::SizeT t : headTris)
        {
            const float out = glm::dot((verts[tris[t]] + verts[tris[t + 1]] + verts[tris[t + 2]]) / 3.f - centre, ways[w]);
            if (out > bestOut)
            {
                bestOut = out;
                best    = t;
            }
        }
        const glm::vec3 at = (verts[tris[best]] + verts[tris[best + 1]] + verts[tris[best + 2]]) / 3.f;
        glm::vec3 n = glm::cross(verts[tris[best + 1]] - verts[tris[best]], verts[tris[best + 2]] - verts[tris[best]]);
        n           = glm::length(n) > 1e-6f ? glm::normalize(n) : ways[w];
        n           = glm::dot(n, at - centre) < 0.f ? -n : n;
        clearMask(layer);
        splats.clear();
        splats.pushBack(woundSplat(at, headWoundR, n, -n, 1.f, headWoundR * 0.9f + 1.f, -0.25f, 0.f, paintBlood));
        kept.pushBack(splats[0]);
        paint(layer, own[0], splats);
        end();
        glm::vec3   middle;
        float       farthest = 0.f;
        const int   count    = headBlood(at, middle, farthest);
        const float off      = glm::distance(middle, at);
        Con_Printf("head_wound_test: %s at %.1f %.1f %.1f: %d texels of blood on the head, their middle %.2f from it, the farthest %.2f\n",
                   names[w],
                   at.x,
                   at.y,
                   at.z,
                   count,
                   off,
                   farthest);
        q_snprintf(what,
                   sizeof(what),
                   "the %s wound on the head where it was struck (%d texels, %.2f off, farthest %.2f)",
                   names[w],
                   count,
                   off,
                   farthest);
        expect(count > 0 && off <= headWoundNear && farthest <= headWoundReach, what);
    }

    // A wound on the chest (the body's triangle out of the head block nearest a point a head's height under the head's
    // middle, ahead): no blood in the head's texels.
    const glm::vec3 chestAim  = centre - glm::vec3{0.f, 0.f, 14.f} + fwd * 4.f;
    za::SizeT       chest     = 0;
    float           chestBest = 1e30f;
    for (za::SizeT t = 0; t + 2 < tris.size(); t += 3)
    {
        const glm::vec3 c = (verts[tris[t]] + verts[tris[t + 1]] + verts[tris[t + 2]]) / 3.f;
        if (!inBlock(st[tris[t]]) && glm::distance(c, chestAim) < chestBest)
        {
            chestBest = glm::distance(c, chestAim);
            chest     = t;
        }
    }
    const glm::vec3 chestAt = (verts[tris[chest]] + verts[tris[chest + 1]] + verts[tris[chest + 2]]) / 3.f;
    clearMask(layer);
    splats.clear();
    splats.pushBack(woundSplat(chestAt, 3.f, fwd, -fwd, 1.f, 3.7f, -0.25f, 0.f, paintBlood));
    paint(layer, own[0], splats);
    end();
    glm::vec3 middle;
    float     farthest  = 0.f;
    const int onHead    = headBlood(chestAt, middle, farthest);
    int       bodyCount = 0;
    for (const byte r : red)
    {
        bodyCount += r >= headWoundTexel ? 1 : 0;
    }
    Con_Printf("head_wound_test: chest at %.1f %.1f %.1f: %d texels of blood, %d of them on the head\n",
               chestAt.x,
               chestAt.y,
               chestAt.z,
               bodyCount,
               onHead);
    expect(bodyCount > 0, "the chest's wound painted");
    expect(onHead == 0, "the chest's wound leaves the head clean");
    clearMask(layer);
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "keep")) // (to look at: the five head wounds left on, together)
    {
        paint(layer, own[0], kept);
    }
    end();
    tally.verdict("head_wound_test");
}

// vr_wounds_dump: every mask in use written to <gamedir>/wounds/mask_<layer>_<model>.png (r blood, g char, b wetness,
// heat as white), laid out as its skin.
void dump_f()
{
    if (!array)
    {
        Con_Printf("vr_wounds_dump: no masks\n");
        return;
    }
    const za::SizeT  side = static_cast<za::SizeT>(za::max(layerSize, fineSize));
    za::Vector<byte> rgba(side * side * 4);
    za::Vector<byte> rgb(side * side * 3);
    Sys_mkdir(va("%s/wounds", com_gamedir));
    GLint previous = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previous);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, fbo);
    for (int i = 0; i < maskCount(); i++)
    {
        const Mask& m = masks[static_cast<za::SizeT>(i)];
        if (!m.ent)
        {
            continue;
        }
        int       in[2], side[2];
        const int n = layersOf(i, in, side);
        for (int k = 0; k < n; k++) // (your body's: its left side and middle, then its right side)
        {
            attach(GL_READ_FRAMEBUFFER, in[k]);
            glReadPixels(0, 0, m.w, m.h, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
            for (int p = 0; p < m.w * m.h; p++)
            {
                // r blood, g char, b wetness; heat shown as white over them
                const int heat = rgba[static_cast<za::SizeT>(p) * 4 + 3];
                for (int c = 0; c < 3; c++)
                {
                    rgb[static_cast<za::SizeT>(p) * 3 + c] = static_cast<byte>(
                        za::max<int>(rgba[static_cast<za::SizeT>(p) * 4 + c], heat));
                }
            }
            const char* slash = ZA_STRRCHR(m.model->name, '/');
            char        name[MAX_OSPATH];
            q_snprintf(name,
                       sizeof(name),
                       "wounds/mask_%02d_%s%s.png",
                       i,
                       slash ? slash + 1 : m.model->name,
                       side[k] == 1 ? "_right" : "");
            Image_WritePNG(name, rgb.data(), m.w, m.h, 24, true);
            Con_Printf("vr_wounds_dump: %s (%dx%d)\n", name, m.w, m.h);
        }
    }
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previous));
}

// vr_wounds_info: the pool (layers used, what they are on) and the last paint's cost.
void info_f()
{
    int used = 0;
    for (const Mask& m : masks)
    {
        used += m.ent ? 1 : 0;
    }
    Con_Printf(
        "wounds: %d of %d masks used (%dx%d layers, %.1f MB; yours %dx%d, %.1f MB), %d paints so far, last frame's work "
        "%.3f ms (CPU)\n",
        used,
        maskCount(),
        layerSize,
        layerSize,
        static_cast<double>(layers) * layerSize * layerSize * 4.0 / (1024.0 * 1024.0),
        fineSize,
        fineSize,
        static_cast<double>(maskCount() - layers) * fineSize * fineSize * 5.0 / (1024.0 * 1024.0),
        paintsTotal,
        static_cast<double>(lastPaintMs));
    Con_Printf("wounds: own resolution hands %d body %d (shared array %d)\n", ownRes(), bodyRes(), fineSize);
    queueInfo();
    for (int i = 0; i < maskCount(); i++)
    {
        const Mask& m = masks[static_cast<za::SizeT>(i)];
        if (m.ent)
        {
            Con_Printf("  %2d %s%s %dx%d, foreign blood slot %d, drawn %.1f s ago%s%s\n",
                       i,
                       m.model ? m.model->name : "?",
                       m.view ? (isFine(i) ? " (you, fine)" : " (you)") : "",
                       m.w,
                       m.h,
                       bloodLayerOf(i),
                       vr_gametime - m.lastDrawn,
                       m.wetLeft > 0.f ? ", wet" : "",
                       m.hotLeft > 0.f ? ", hot" : "");
        }
    }
    wetInfo();
}

// vr_gore_gibrest_test <spawn|begin|end> (rvrag H1, Misc/quakevr/gib_rest_test.sh): a gib lying still against you
// strikes you once, not every frame. spawn: a gib put at the player's middle, still (no toss: it rests there); begin:
// the gib strikes so far noted; end, a second later (72 fixed frames): the strikes in that second, verdict
// "gib_rest_test: N passed, M failed".
namespace
{
seat::PerSeat<int, seat::Lifetime::Client, seat::Replication::Local> restBase{"resting gib strikes"};
} // namespace
void gibRestTest_f()
{
    const char* what     = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    int         spatters = 0, hits = 0;
    const auto  ctx         = seat::currentCtx({});
    int&        gibRestBase = restBase.get(ctx);
    seatBloodCounts(ctx.index(), spatters, hits);
    if (ZA_STRCMP(what, "spawn") == 0)
    {
        qvr::localpose::host().wounds.spawnRestGib(ctx.index());
        return;
    }
    if (ZA_STRCMP(what, "begin") == 0)
    {
        gibRestBase = hits;
        Con_Printf("gib_rest_test: %d gib strikes so far\n", hits);
        return;
    }
    if (ZA_STRCMP(what, "end") == 0)
    {
        const int inSecond = hits - gibRestBase;
        Con_Printf("gib_rest_test: %d strikes in all, %d in the last second\n", hits, inSecond);
        testkit::Tally tally;
        tally.check(hits >= 1, "gib_rest_test", "the gib struck you at all");
        tally.check(inSecond <= 1, "gib_rest_test", "a gib lying still strikes you at most once a second");
        tally.verdict("gib_rest_test");
        return;
    }
    Con_Printf("vr_gore_gibrest_test <spawn|begin|end>\n");
}

// vr_gore_rain_test [open | dry | bloody]: the rain washing the blood off you (a map with rain and a roof: vrstart).
// Bloody (wounds of yours, your hands smeared, your weapon): under a roof it stays; in the open it goes, slower than
// under water, some of it sooner than the rest; while it rains on you your wounds stay washed, and bleed again once you
// are dry and the delay is over; healed before that, they don't; with Water Washes Blood off nothing goes. With a word,
// only that: you moved to the test's place in the open or under a roof, or its blood put on you (to look at).
namespace
{

constexpr const char* rainTestName  = "rain_wash_test";
constexpr float       rainTestDelay = 1.f;  // s: the test's vr_gore_reopen_delay
constexpr double      rainTestMost  = 60.0; // s of any step

struct RainTest
{
    int            step{0}, frames{0};
    double         began{0.0}; // cl.time of this step
    double         at{0.0};    // ... of what it waits for
    double         half{0.0};  // s in the rain until half the blood was off
    double         start{0.0}; // the blood put on, summed
    int            texels{0}, texelsHalf{0};
    double         gear{0.0}; // ... on your weapon
    float          rain{1.f}, drips{1.f}, wash{1.f}, reopen{1.f}, delay{0.f}, spread{0.f}, fade{0.f}; // his settings
    testkit::Tally tally;
};
RainTest rainTest; // seat-shared: one test at a time

void rainNext()
{
    rainTest.step++;
    rainTest.frames = 0;
    rainTest.began  = cl.time;
    rainTest.at     = 0.0;
}

void rainCheck(bool ok, const char* what)
{
    rainTest.tally.check(ok, rainTestName, what);
}

// The blood on your hands and body, summed, and its texels; on your gear.
double rainBlood(int& texels, double& gear)
{
    int    count[3];
    double sum[3];
    viewBlood(count, sum);
    texels = za::max(0, count[0]) + za::max(0, count[1]) + za::max(0, count[2]);
    gear   = 0.0;
    for (int i = 0; i < maskCount(); i++)
    {
        const Mask& m = masks[static_cast<za::SizeT>(i)];
        if (m.gear && m.ent)
        {
            int    n = 0;
            double s = 0.0;
            maskBlood(i, n, s);
            gear += s;
        }
    }
    return sum[0] + sum[1] + sum[2];
}

void rainGo(bool open)
{
    glm::vec3  at;
    const bool found = open ? weathertest::openPlace(at) : weathertest::dryPlace(at);
    rainCheck(found, open ? "a place in the open" : "a dry room");
    if (found)
    {
        Cbuf_InsertText(va("god 1;noclip 1;setpos %.1f %.1f %.1f\n",
                           static_cast<double>(at.x),
                           static_cast<double>(at.y),
                           static_cast<double>(at.z)));
    }
}

void rainBloody()
{
    Cbuf_InsertText(
        "vr_wounds_test self 3 40\nvr_wounds_test self 1 30 6 8\nvr_wounds_test self 3 40 -5 -6\n"
        "vr_gore_hands_test main 2\nvr_gore_hands_test off 2\nvr_gore_spatter_test prop\n");
}

// Your wettest of body and hands.
float rainWet()
{
    entity_t* own[3]{};
    view::woundTargets(own);
    float wet = 0.f;
    for (const entity_t* e : own)
    {
        wet = za::max(wet, e ? drips::wetOf(e) : 0.f);
    }
    return wet;
}

void rainFinish()
{
    RainTest& t = rainTest;
    Cvar_SetValueQuick(&vr_rain, t.rain);
    Cvar_SetValueQuick(&vr_drips, t.drips);
    Cvar_SetValueQuick(&vr_gore_wash, t.wash);
    Cvar_SetValueQuick(&vr_gore_reopen, t.reopen);
    Cvar_SetValueQuick(&vr_gore_reopen_delay, t.delay);
    Cvar_SetValueQuick(&vr_gore_reopen_time, t.spread);
    Cvar_SetValueQuick(&vr_gore_reopen_fade, t.fade);
    Cbuf_AddText("god 0;noclip 0\n");
    t.step = 0;
    t.tally.verdict(rainTestName);
}

void rainTest_f()
{
    if (!cl.worldmodel || cls.signon != SIGNONS || cls.demoplayback || !vr_wounds.value || !ensureTexture())
    {
        Con_Printf("vr_gore_rain_test: a map of your own first, with Wounds on\n");
        testkit::Tally t;
        t.check(false, rainTestName, "no map");
        t.verdict(rainTestName);
        return;
    }
    const char* only = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (ZA_STRCMP(only, "bloody") == 0)
    {
        rainBloody();
        return;
    }
    if (ZA_STRCMP(only, "open") == 0 || ZA_STRCMP(only, "dry") == 0)
    {
        rainGo(only[0] == 'o');
        return;
    }
    rainTest        = RainTest{};
    rainTest.rain   = vr_rain.value;
    rainTest.drips  = vr_drips.value;
    rainTest.wash   = vr_gore_wash.value;
    rainTest.reopen = vr_gore_reopen.value;
    rainTest.delay  = vr_gore_reopen_delay.value;
    rainTest.spread = vr_gore_reopen_time.value;
    rainTest.fade   = vr_gore_reopen_fade.value;
    Cvar_SetValueQuick(&vr_rain, 1.f);
    Cvar_SetValueQuick(&vr_drips, 1.f);
    Cvar_SetValueQuick(&vr_gore_wash, 1.f);
    Cvar_SetValueQuick(&vr_gore_reopen, 1.f);
    Cvar_SetValueQuick(&vr_gore_reopen_delay, rainTestDelay);
    Cvar_SetValueQuick(&vr_gore_reopen_time, 0.f);
    Cvar_SetValueQuick(&vr_gore_reopen_fade, 0.f);
    rainNext();
}

} // namespace

void detail::rainTestFrame()
{
    RainTest& t = rainTest;
    if (t.step == 0)
    {
        return;
    }
    if (!cl.worldmodel || cls.signon != SIGNONS || cl.time - t.began > rainTestMost || cl.time < t.began)
    {
        Con_Printf("rain_wash_test: step %d took too long, or the map went\n", t.step);
        rainCheck(false, "every step done");
        rainFinish();
        return;
    }
    const int    f      = t.frames++;
    const double since  = cl.time - t.began;
    int          texels = 0;
    double       gear   = 0.0;
    switch (t.step)
    {
        case 1: // the rain map made: under a roof, hurt
            if (f > 20 && rainmap::ready() && rainmap::stats().waiting == 0)
            {
                rainCheck(weather::raining(), "rain here");
                rainGo(false);
                Cbuf_AddText("give h 50\n");
                rainNext();
            }
            break;
        case 2: // dry there: bloody
            if (f > 30 && rainWet() <= 0.f)
            {
                rainBloody();
                rainNext();
            }
            break;
        case 3:
            if (f == 20)
            {
                t.start = rainBlood(t.texels, t.gear);
                Con_Printf("rain_wash_test: blood %.0f on %d texels of you, %.0f on your gear, %d wounds\n",
                           t.start,
                           t.texels,
                           t.gear,
                           static_cast<int>(playerWounds.size()));
                rainCheck(t.start > 50.0 && playerWounds.size() >= 3, "bloody, with wounds of your own");
            }
            if (f > 20 && since > 3.0)
            {
                const double now = rainBlood(texels, gear);
                rainCheck(now >= t.start - 0.5 && gear >= t.gear - 0.5, "under a roof nothing is washed");
                rainGo(true);
                rainNext();
            }
            break;
        case 4: // in the rain, until it is all off
            if (f < 5 || f % 6 != 0)
            {
                break;
            }
            {
                const double now = rainBlood(texels, gear);
                t.at             = t.at == 0.0 && now < t.start - 0.5 ? cl.time : t.at;
                if (vr_wounds_debug.value && f % 36 == 0)
                {
                    Con_Printf("rain_wash_test: %.1f s: %.0f on %d texels of you, %.0f on your gear\n", since, now, texels, gear);
                    for (int i = 0; i < maskCount(); i++)
                    {
                        const Mask& m = masks[static_cast<za::SizeT>(i)];
                        if (m.gear && m.ent)
                        {
                            const glm::vec3 o = originOf(*m.ent);
                            Con_Printf("rain_wash_test:   gear %d (weapon %d%s) at %.0f %.0f %.0f: %.2f left, drawn %.1f s ago, %s\n",
                                       i,
                                       m.weapon,
                                       parkIndex(m.ent) >= 0 ? ", parked" : "",
                                       o.x,
                                       o.y,
                                       o.z,
                                       static_cast<double>(m.rainLeft),
                                       vr_gametime - m.lastDrawn,
                                       rainmap::rainsAt(o + glm::vec3{0.f, 0.f, 4.f}) ? "rained on" : "dry");
                        }
                    }
                }
                if (t.half == 0.0 && now <= t.start * 0.5)
                {
                    t.half       = cl.time - t.began;
                    t.texelsHalf = texels;
                }
                if (now <= 0.0 && gear <= 0.0)
                {
                    const double took = cl.time - t.at;
                    Con_Printf(
                        "rain_wash_test: in the rain (%.2f): half off after %.1f s (%d of %d texels still bloody), all after %.1f s; "
                        "under water %.1f s\n",
                        static_cast<double>(weather::now().rain),
                        t.half,
                        t.texelsHalf,
                        t.texels,
                        took,
                        static_cast<double>(vr_gore_wash_time.value));
                    rainCheck(t.half > 0.0 && t.texelsHalf > 0 && t.texelsHalf < t.texels,
                              "some of it off sooner than the rest");
                    rainCheck(took > 2.0 * static_cast<double>(vr_gore_wash_time.value), "slower than under water");
                    rainNext();
                }
            }
            break;
        case 5: // longer in it than the delay: still clean
            if (since > static_cast<double>(rainTestDelay) + 2.0)
            {
                rainCheck(rainBlood(texels, gear) <= 0.0 && reopenPending && reopenStart < 0.0,
                          "in the rain your wounds stay washed");
                rainGo(false);
                rainNext();
            }
            break;
        case 6: // under the roof: clean while wet, then the delay, then they bleed
            if (f < 5)
            {
                break;
            }
            if (t.at == 0.0 && rainWet() <= 0.f)
            {
                t.at = cl.time;
                Con_Printf("rain_wash_test: dry after %.1f s\n", since);
                rainCheck(rainBlood(texels, gear) <= 0.0, "washed as long as you are wet");
                rainCheck(since > static_cast<double>(rainTestDelay), "dry later than the delay alone");
            }
            if (f % 3 == 0 && rainBlood(texels, gear) > 0.0)
            {
                const double after = t.at > 0.0 ? cl.time - t.at : -1.0;
                Con_Printf("rain_wash_test: the wounds bleed again %.1f s after that\n", after);
                rainCheck(after > static_cast<double>(rainTestDelay) - 0.2 &&
                              after < static_cast<double>(rainTestDelay) + 1.0,
                          "dry for the delay, your wounds bleed again");
                int    count[3];
                double sum[3];
                viewBlood(count, sum);
                Con_Printf("rain_wash_test: back on the off hand %d texels, the main hand %d, the body %d\n",
                           count[0],
                           count[1],
                           count[2]);
                rainCheck(count[2] > 0 && za::max(count[0], count[1]) > 0, "... on your body and your hands");
                rainGo(true);
                rainNext();
            }
            break;
        case 7: // washed again, then healed
            if (f > 30 && f % 6 == 0 && rainBlood(texels, gear) <= 0.0)
            {
                rainCheck(!playerWounds.empty() && reopenPending, "washed again, the wounds kept");
                Cbuf_AddText("give h 100\n");
                rainGo(false);
                rainNext();
            }
            break;
        case 8: // dry, and well past the delay: nothing back
            if (f > 5 && t.at == 0.0 && rainWet() <= 0.f)
            {
                t.at = cl.time;
            }
            if (t.at > 0.0 && cl.time - t.at > static_cast<double>(rainTestDelay) + 2.0)
            {
                rainCheck(rainBlood(texels, gear) <= 0.0 && playerWounds.empty(), "healed wounds don't come back");
                Cvar_SetValueQuick(&vr_gore_wash, 0.f);
                rainBloody();
                rainNext();
            }
            break;
        case 9: // the switch off
            if (f == 20)
            {
                t.start = rainBlood(t.texels, t.gear);
                rainGo(true);
            }
            if (f > 20 && since > 3.0)
            {
                const double now = rainBlood(texels, gear);
                rainCheck(t.start > 50.0 && now >= t.start - 0.5, "Water Washes Blood off: nothing is washed in the rain");
                Cbuf_AddText("vr_gore_wash_test 1\n");
                rainFinish();
            }
            break;
        default:
            break;
    }
}

void registerDiagCommands()
{
    Cmd_AddCommand("vr_gore_rain_test", rainTest_f);
    Cmd_AddCommand("vr_gore_gibrest_test", gibRestTest_f);
    Cmd_AddCommand("vr_wounds_test", test_f);
    Cmd_AddCommand("vr_wounds_info", info_f);
    Cmd_AddCommand("vr_gore_hands_test", handsTest_f);
    Cmd_AddCommand("vr_wrist_blood_test", wristTest_f);
    Cmd_AddCommand("vr_gore_wash_test", washTest_f);
    Cmd_AddCommand("vr_gore_hands_info", handsInfo_f);
    Cmd_AddCommand("vr_gore_spatter_test", spatterTest_f);
    Cmd_AddCommand("vr_wounds_dump", dump_f);
    Cmd_AddCommand("vr_body_head_wound_test", headWoundTest_f);
}

} // namespace qvr::wounds
