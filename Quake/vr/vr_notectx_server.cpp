// Pull world details only for the local seat that began recording.
#include "vr_notectx.hpp"
#include "vr_weapon_names.hpp"
#include "vr_hand.hpp"
#include "vr_box3d.hpp"
#include "vr_engine_server.hpp"
#include "vr_foegrab.hpp"
#include "vr_progs.hpp"
#include "vr_units.hpp"
#include "vr_weapons.hpp"
#include "vr_svstatus.hpp"
#include "common.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include <glm/geometric.hpp>

namespace qvr::notectx
{
namespace
{
constexpr float     nearbyMetres = 5.f;
[[nodiscard]] float fieldByName(edict_t* e, const char* name, float fallback)
{
    const int ofs = ED_FindFieldOffset(name);
    return ofs >= 0 ? progs::fieldFloat(e, ofs) : fallback;
}

// A hand's lines: "main hand: ...", "main held: ...", ...
void describeHand(za::String& out, edict_t* player, int hand)
{
    const auto& f        = progs::fields();
    const bool  main     = hand == HAND_MAIN;
    const char* h        = main ? "main" : "off";
    const int   wid      = static_cast<int>(main ? player->v.weapon : progs::fieldFloatOr(player, f.weapon2, 0.f));
    const int   flags    = static_cast<int>(progs::fieldFloatOr(player, main ? f.weaponflags : f.weaponflags2, 0.f));
    const float clipSize = progs::fieldFloatOr(player, main ? f.weaponclipsize : f.weaponclipsize2, 0.f);
    const float ammo     = main ? player->v.currentammo : progs::fieldFloatOr(player, f.currentammo2, 0.f);
    const float counter  = progs::fieldFloatOr(player, main ? f.ammocounter : f.ammocounter2, 0.f);
    const int   instOfs  = main ? f.weaponinst : f.weaponinst2;
    edict_t*    inst     = instOfs >= 0 ? progs::edictFromReference(progs::fieldInt(player, instOfs)) : nullptr;
    const char* model    = main ? PR_GetString(player->v.weaponmodel)
                                : (f.weaponmodel2 >= 0 ? PR_GetString(progs::fieldInt(player, f.weaponmodel2)) : "");
    out += va("%s hand: weapon %d %s, model %s, offsets slot %d, flags %d",
              h,
              wid,
              weaponName(wid),
              model && *model ? model : "-",
              model && *model ? weapons::slotForName(model) : -1,
              flags);
    if (inst)
    {
        out += va(", clip %.0f/%.0f", progs::fieldFloatOr(inst, f.wi_clip, 0.f), clipSize);
        if (progs::fieldFloatOr(inst, f.vr_depleted, 0.f) != 0.f)
        {
            out += ", spent (depleted)";
        }
    }
    out += va(", ammo %.0f (counter %.0f)\n", ammo, counter);

    if (edict_t* held = progs::edictFromReference(progs::fieldInt(player, progs::handFields(main).held)))
    {
        out += va("%s held: %s (%s) #%d\n", h, progs::modelNameOf(held), PR_GetString(held->v.classname), NUM_FOR_EDICT(held));
    }
    if (const za::String enemy = foegrab::noteHand(player, hand); !enemy.empty())
    {
        out += za::String{h} + " enemy: " + enemy + "\n";
    }
    if (const za::String limb = box3d::noteRagdollHold(NUM_FOR_EDICT(player), hand); !limb.empty())
    {
        out += za::String{h} + " ragdoll: " + limb + "\n";
    }
    const int fgOfs = main ? f.mainhand_fgtarget : f.offhand_fgtarget;
    if (edict_t* fg = fgOfs >= 0 ? progs::edictFromReference(progs::fieldInt(player, fgOfs)) : nullptr)
    {
        const float locked = progs::fieldFloatOr(player, main ? f.mainhand_fglocked : f.offhand_fglocked, 0.f);
        const float pulled = progs::fieldFloatOr(player, main ? f.mainhand_fgpulled : f.offhand_fgpulled, 0.f);
        out += va("%s force grab: %s (%s) #%d%s%s\n",
                  h,
                  progs::modelNameOf(fg),
                  PR_GetString(fg->v.classname),
                  NUM_FOR_EDICT(fg),
                  locked != 0.f ? ", locked" : "",
                  pulled != 0.f ? ", pulled" : "");
    }
}

// The monsters within nearbyMetres, the nearest first: "nearby: ..." lines.
void describeNearby(za::String& out, edict_t* player)
{
    const auto&                      f     = progs::fields();
    const float                      reach = nearbyMetres * units::metresToUnits();
    const glm::vec3                  from{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    za::Vector<za::Pair<float, int>> closeBy;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (!(static_cast<int>(e->v.flags) & FL_MONSTER))
        {
            return;
        }
        const glm::vec3 mid{e->v.origin[0] + (e->v.mins[0] + e->v.maxs[0]) * 0.5f,
                            e->v.origin[1] + (e->v.mins[1] + e->v.maxs[1]) * 0.5f,
                            e->v.origin[2] + (e->v.mins[2] + e->v.maxs[2]) * 0.5f};
        if (const float d = glm::distance(mid, from); d <= reach)
        {
            closeBy.pushBack({d, NUM_FOR_EDICT(e)});
        }
    });
    za::quickSort(closeBy.begin(), closeBy.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    const int agOfs = progs::fields().vr_ag;
    for (const auto& [d, i] : closeBy)
    {
        edict_t*    e         = EDICT_NUM(i);
        const char* thinkName = progs::functionName(e->v.think);
        out += va("nearby: %s #%d at %.1f m, health %.0f, think %s, frame %.0f",
                  PR_GetString(e->v.classname),
                  i,
                  d / units::metresToUnits(),
                  e->v.health,
                  thinkName,
                  e->v.frame);
        if (edict_t* enemy = progs::edictFromReference(e->v.enemy))
        {
            out += va(", enemy %s #%d", PR_GetString(enemy->v.classname), NUM_FOR_EDICT(enemy));
        }
        if (agOfs >= 0 && progs::fieldFloat(e, agOfs) != 0.f)
        {
            const int wid = static_cast<int>(fieldByName(e, "vr_ag_wid", -1.f));
            out += wid < 0
                       ? za::String{", armed: fists (disarmed)"}
                       : za::String{
                             va(", armed: %s (%d), reserve %.0f", weaponName(wid), wid, fieldByName(e, "vr_ag_reserve", 0.f))};
        }
        if (const float k = progs::fieldFloatOr(e, f.vr_knockdown, 0.f); k != 0.f)
        {
            out += va(", knocked down (%g)", k);
        }
        if (const float c = progs::fieldFloatOr(e, f.vr_corpse, 0.f); c != 0.f)
        {
            out += c >= 2.f ? ", a corpse" : ", dying";
        }
        if (const float hold = progs::fieldFloatOr(e, f.vr_foegrab_hold, 0.f); hold > 0.f)
        {
            out += va(", held %.2f", hold);
        }
        if (progs::fieldFloatOr(e, f.vr_headless, 0.f) != 0.f)
        {
            out += ", headless";
        }
        if (const za::String rag = box3d::noteRagdoll(i); !rag.empty())
        {
            out += ", " + rag;
        }
        out += "\n";
    }
    if (closeBy.empty())
    {
        out += va("nearby: no monster within %.0f m\n", nearbyMetres);
    }
}

} // namespace

void describeServer(za::String& out, int seatIndex)
{
    if (!svstatus::local().active)
        return;
    if (edict_t* player = progs::loopbackPlayer(seatIndex))
    {
        const progs::ServerVm serverVm;
        describeHand(out, player, HAND_MAIN);
        describeHand(out, player, HAND_OFF);
        describeNearby(out, player);
    }
}
} // namespace qvr::notectx
