// vr_box3d_gundropstest.cpp -- vr_gun_drops_test: every weapon the map can give is dropped, then a weapon's size is
// changed, and no gun's convex pieces are cut or read in play. One verdict line ("gundrops: N passed, M failed").
// A test file: not in a release (QVR_NO_TESTS).

#ifndef QVR_NO_TESTS

    #include "vr_api_progs.h"
    #include <glm/geometric.hpp>
    #include <glm/vec3.hpp>
    #include "q_defs.h"
    #include "common.h"
    #include "cmd.h"
    #include "cvar.h"
    #include "progs.h"
    #include "server.h"
    #include "console.h"
    #include "Zancle/Algorithm/AnyOf.hpp"
    #include "Zancle/Base/SizeT.hpp"
    #include "Zancle/Base/Strcmp.hpp"
    #include "Zancle/Container/Array.hpp"
    #include "Zancle/Container/Vector.hpp"
    #include "Zancle/String/String.hpp"
    #include "vr_box3d_internal.hpp"
    #include "vr_progs.hpp"
    #include "vr_shared_world.hpp"
    #include "vr_testkit.hpp"
    #include "vr_weapon_ids.h"
    #include "vr_weapons.hpp"

namespace box3d::detail
{
namespace
{
constexpr const char* dropsTestName  = "gundrops";
constexpr const char* scaledGun      = "progs/v_shot.mdl"; // (its size changed: held in a hand too)
constexpr float       scaledBy       = 1.25f;
constexpr int         dropWaitFrames = 60; // (server frames for a gun's body, or a changed setting's)
constexpr int         swordKinds     = 13; // (the game's VR_SWORDKIND_SPEAR, the last)

// The test under way: each weapon id with each of its flags in turn, then the size of the shotgun dropped.
struct GunDropsTest
{
    bool                    on{false};
    int                     player{0}; // who dropped them, and holds a shotgun
    int                     next{0};   // the next weapon (dropWeapon)
    int                     gun{0};    // the one dropped, looked at next frame
    int                     scaled{0}; // the lying shotgun
    int                     frames{0};
    int                     made{0}; // guns' pieces cut or read before
    int                     guns{0};
    za::Vector<za::String>  dropped; // (models' names)
    za::Array<glm::vec3, 2> size{};  // the shotgun's extents before: lying, held
    za::String              scale;   // its scale before ("": not changed yet)
    testkit::Tally          tally;
};
// (edict numbers of the server's map: gone with it)
qvr::seat::SharedWorld<GunDropsTest, qvr::seat::Replication::Authoritative> dropsTestState{"box3d gun drops test"};

[[nodiscard]] GunDropsTest& dropsTestNow()
{
    return dropsTestState.get();
}

[[nodiscard]] const Slot* dropsSlot(int num)
{
    const edict_t* e = num > 0 && num < static_cast<int>(world->slots.size()) ? progs::edictAt(num) : nullptr;
    if (!e || e->free)
    {
        return nullptr;
    }
    const Slot& s = world->slots[static_cast<za::SizeT>(num)];
    return s.kind == Kind::Prop && B3_IS_NON_NULL(s.body) && b3Body_IsValid(s.body) ? &s : nullptr;
}

void dropsCheck(bool ok, const char* what)
{
    dropsTestNow().tally.check(ok);
    Con_Printf("%s: %s %s\n", dropsTestName, ok ? "PASS" : "FAIL", what);
}

[[nodiscard]] int gunPiecesMade()
{
    return gunPiecesDisk.read.loadSeqCst() + gunPiecesDisk.cut.loadSeqCst();
}

// The `k`th weapon there is: each id with and without its second model's flag, then the sword's kinds. False: no more.
[[nodiscard]] bool dropWeapon(int k, float& wid, float& flags)
{
    if (k < WID_LAST * 2)
    {
        wid   = static_cast<float>(1 + k / 2);
        flags = static_cast<float>(k % 2);
        return true;
    }
    k -= WID_LAST * 2;
    if (k >= swordKinds)
    {
        return false;
    }
    wid                = static_cast<float>(WID_SWORD);
    G_FLOAT(OFS_PARM0) = static_cast<float>(k + 1);
    PR_ExecuteProgram(findFunction("VR_ADMelee_Flags"));
    flags = G_FLOAT(OFS_RETURN);
    return true;
}

// The size (units) of the shotgun's body: lying, and in the hand that holds one ({0}: none).
[[nodiscard]] za::Array<glm::vec3, 2> scaledSizes()
{
    za::Array<glm::vec3, 2> sizes{};
    glm::vec3               lo, hi;
    if (const Slot* s = dropsSlot(dropsTestNow().scaled); s && hullExtents(s->body, lo, hi, nullptr, nullptr))
    {
        sizes[0] = hi - lo;
    }
    for (const World::HandBody& hb : world->hands[static_cast<za::SizeT>(dropsTestNow().player)])
    {
        if (B3_IS_NON_NULL(hb.reach) && hb.key.what == World::ReachKey::Weapon &&
            !ZA_STRCMP(hb.key.model->name, scaledGun) && hullExtents(hb.reach, lo, hi, nullptr, nullptr))
        {
            sizes[1] = hi - lo;
        }
    }
    return sizes;
}

[[nodiscard]] cvar_t* scaleSetting()
{
    return weapons::findStandIn(va("vr_wofs_scale_%02d", weapons::slotForName(scaledGun) + 1));
}

void dropsFinish()
{
    GunDropsTest& t = dropsTestNow();
    if (!t.scale.empty())
    {
        weapons::setStandIn(scaleSetting(), t.scale.cStr());
    }
    t.tally.verdict(dropsTestName);
    t.on = false;
}

[[nodiscard]] bool near(const glm::vec3& a, const glm::vec3& b)
{
    return glm::distance(a, b) < 0.02f * glm::length(b);
}
} // namespace

// vr_gun_drops_test (a map in play, a shotgun in a hand): each weapon whose model the map precached is dropped as a
// monster drops it, and gets its body with no gun's pieces cut nor read since the load; then the shotgun's Scale is
// changed, and the lying one's and the held one's bodies follow, again with none made.
void gunDropsTest_f()
{
    if (!world)
    {
        Con_Printf("%s: FAIL needs a map\n", dropsTestName);
        testkit::verdict(dropsTestName, 0, 1);
        return;
    }
    const progs::ServerVm vm;
    dropsTestNow()  = GunDropsTest{};
    edict_t* player = progs::placementPlayer(Cmd_LocalSeat());
    if (!findFunction("VR_PickupTest_Drop") || !player)
    {
        dropsCheck(false, "a player and a build with the tests");
        dropsTestNow().tally.verdict(dropsTestName);
        return;
    }
    joinHeldGuns(nullptr, true); // (the load's own, on the pool)
    dropsTestNow().player = NUM_FOR_EDICT(player);
    dropsTestNow().made   = gunPiecesMade();
    dropsTestNow().on     = true;
}

void gunDropsTestFrame()
{
    GunDropsTest& t = dropsTestNow();
    if (!t.on || !world)
    {
        return;
    }
    if (t.gun)
    {
        const Slot* s = dropsSlot(t.gun);
        if (!s && ++t.frames < dropWaitFrames)
        {
            return;
        }
        const int made = gunPiecesMade() - t.made;
        dropsCheck(s && !made,
                   va("%s dropped: %d shapes, %d guns' pieces made in play",
                      t.dropped.back().cStr(),
                      s ? b3Body_GetShapeCount(s->body) : 0,
                      made));
        t.made += made;
        t.scaled = !ZA_STRCMP(t.dropped.back().cStr(), scaledGun) ? t.gun : t.scaled;
        t.gun    = 0;
        t.guns++;
    }
    if (!t.scale.empty())
    {
        const za::Array<glm::vec3, 2> now  = scaledSizes();
        const bool                    done = near(now[0], t.size[0] * scaledBy) && near(now[1], t.size[1] * scaledBy);
        if (!done && ++t.frames < dropWaitFrames)
        {
            return;
        }
        for (int i = 0; i < 2; i++)
        {
            const auto k = static_cast<za::SizeT>(i);
            dropsCheck(t.size[k].x > 0.f && near(now[k], t.size[k] * scaledBy),
                       va("the %s shotgun drawn x%.2f: its body %.2f x %.2f x %.2f units, before %.2f x %.2f x %.2f",
                          i ? "held" : "lying",
                          scaledBy,
                          now[k].x,
                          now[k].y,
                          now[k].z,
                          t.size[k].x,
                          t.size[k].y,
                          t.size[k].z));
        }
        const int made = gunPiecesMade() - t.made;
        dropsCheck(!made, va("no gun's pieces made for the new size (%d)", made));
        dropsFinish();
        return;
    }
    const QcCallGuard guard;
    float             wid = 0.f, flags = 0.f;
    while (dropWeapon(t.next, wid, flags))
    {
        t.next++;
        G_FLOAT(OFS_PARM0) = wid;
        G_FLOAT(OFS_PARM1) = flags;
        PR_ExecuteProgram(findFunction("WeaponIdToModel"));
        const char* name = PR_GetString(G_INT(OFS_RETURN));
        if (!precachedModel(name) ||
            za::anyOf(t.dropped.begin(), t.dropped.end(), [&](const za::String& m) { return !ZA_STRCMP(m.cStr(), name); }))
        {
            continue;
        }
        G_INT(OFS_PARM0)   = EDICT_TO_PROG(EDICT_NUM(t.player));
        G_FLOAT(OFS_PARM1) = wid;
        G_FLOAT(OFS_PARM2) = flags;
        PR_ExecuteProgram(findFunction("VR_PickupTest_Drop"));
        t.gun    = NUM_FOR_EDICT(PROG_TO_EDICT(G_INT(OFS_RETURN)));
        t.frames = 0;
        if (t.gun)
        {
            t.dropped.pushBack(za::String{name});
            return;
        }
    }
    dropsCheck(t.guns > 20, va("weapons dropped: %d", t.guns));
    t.size          = scaledSizes();
    cvar_t* setting = scaleSetting();
    if (!setting)
    {
        dropsCheck(false, "the shotgun's Scale setting");
        dropsFinish();
        return;
    }
    t.scale  = setting->string;
    t.frames = 0;
    weapons::setStandIn(setting, va("%g", setting->value * scaledBy));
}
} // namespace box3d::detail

#endif // QVR_NO_TESTS
