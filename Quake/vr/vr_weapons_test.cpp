// vr_weapons_test.cpp -- the weapon settings' one rule for reads and writes, proven (weaponslots, 2026-12-12; his note
// start_2026-12-12_17-07-34: the drill's posed grips and offsets went to the chainsaw's slot while the drill read its
// own). Two commands (Debug > Info), Misc/quakevr/weaponslots_test.sh:
//   vr_wofs_check  a weapon whose model is truly another one inherits nothing: every slot that inherits is a look of
//                  its parent's mesh (a gun variant, vr_gunvariants.inc, or a twin listed here), and where both models
//                  are installed their meshes are the same size. A new weapon with its own model that is given
//                  `inherit` in weapons.txt fails it.
//   vr_wofs_test   over EVERY weapon slot and every number of its settings, by each editing path (the canonical
//                  setValue: the hotspot at the hand, the sight alignment, the studio; the posing mode's write; the
//                  stand-in's own name: the console, the config, the promote tools; the menus' rows, built for the
//                  slot; a whole hotspot; the page's reset): the edit reads back on that weapon, it wrote one value,
//                  and no weapon outside its family (the looks of one mesh) changed. Every setting is put back.
//   vr_wofs_test spot <n>  where the held weapon's hotspot n is drawn (Misc/quakevr/weaponpose_test.sh: the posing
//                  mode end to end with the mock's hands).
#include "vr_weapons.hpp"

#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "vr_gunvariants.hpp"
#include "vr_hands.hpp"
#include "vr_menu_internal.hpp"
#include "vr_posing.hpp"
#include "vr_testkit.hpp"
#include "vr_view.hpp"

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/String/String.hpp"

#include <cstdlib>
#include <glm/vec3.hpp>

namespace qvr::weapons
{
namespace
{

constexpr int numKeys = static_cast<int>(Key::Count);

// Looks of one mesh that are not gun variants (vr_gunvariants.inc): a model of the pack's own, the same triangles.
struct Twin
{
    const char* look;
    const char* base;
};
constexpr Twin twins[] = {
    // Dawn of the Machine's Super Axe, glowing: MG3's own second model of it (weapons.txt slot 25).
    {"owned/mg3/progs/v_hammer_glow.mdl", "owned/mg3/progs/v_hammer.mdl"},
};

[[nodiscard]] bool used(int slot)
{
    const char* id = cvar(slot, Key::ID)->string;
    return id[0] && ZA_STRCMP(id, "-1") != 0 && ZA_STRCMP(id, "0") != 0;
}

[[nodiscard]] bool lookOf(const char* look, const char* parent)
{
    const char* base = gunvariants::base(look);
    return (base && !ZA_STRCMP(base, parent)) ||
           za::anyOf(twins, twins + sizeof(twins) / sizeof(twins[0]), [&](const Twin& t) {
        return !ZA_STRCMP(t.look, look) && !ZA_STRCMP(t.base, parent);
    });
}

// The model's first surface's size (false: not installed here, or not a model with triangles).
[[nodiscard]] bool meshSize(const char* name, int& verts, int& tris)
{
    if (!COM_FileExists(name, nullptr))
    {
        return false;
    }
    qmodel_t* model = Mod_ForName(name, false);
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const aliashdr_t* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(model));
    verts                 = hdr->numverts;
    tris                  = hdr->numtris;
    return true;
}

[[nodiscard]] bool isNumber(const char* text)
{
    char* end = nullptr;
    (void)strtod(text, &end);
    return end != text && !*end;
}

[[nodiscard]] bool tested(Key key, const cvar_t& var)
{
    return key != Key::ID && key != Key::InheritFrom && isNumber(var.default_string) && isNumber(var.string);
}

[[nodiscard]] bool near(float a, float b)
{
    return za::fabs(a - b) <= 1e-4f * za::fmax(1.f, za::fabs(b));
}

// The run's failures: the first few printed, all counted.
struct Run
{
    testkit::Tally         t;
    int                    printed = 0;
    za::Vector<za::String> start; // every stand-in's text as the run began (put back after each step)
    za::Vector<float>      startValue;
    int                    perPath[6]{};

    void fail(const char* path, int slot, Key key, const char* what)
    {
        t.check(false);
        if (printed++ < 16)
        {
            Con_Printf("wofs_test: FAIL %s: slot %d (%s) %s: %s\n", path, slot, cvar(slot, Key::ID)->string, keyName(key), what);
        }
    }

    // Every stand-in that differs from the run's start put back; how many `allowed(index)` did not cover.
    template <typename Allowed>
    [[nodiscard]] int restore(Allowed&& allowed)
    {
        int             foreign = 0;
        const auto      all     = standIns();
        const za::SizeT n       = all.size();
        for (za::SizeT i = 0; i < n; i++)
        {
            if (all[i].value != startValue[i] || ZA_STRCMP(all[i].string, start[i].cStr()) != 0)
            {
                foreign += allowed(static_cast<int>(i)) ? 0 : 1;
                Cvar_SetQuick(&all[i], start[i].cStr());
            }
        }
        return foreign;
    }
};

[[nodiscard]] int indexOf(const cvar_t* var)
{
    return static_cast<int>(var - standIns().data());
}

// One edit of `slot`'s `key` to `v` by `path` (`write`), read back on that weapon, counted, undone.
template <typename Write>
void step(Run& run, int pathIndex, const char* path, int slot, Key key, float v, Write&& write)
{
    cvar_t* const    own    = cvar(slot, key);
    cvar_t* const    owner  = editCvar(slot, key);
    const za::String ownWas = own->string, ownerWas = owner->string;
    const unsigned   before = settingsGeneration();
    write();
    const unsigned writes = settingsGeneration() - before;
    const bool     read   = near(value(slot, key), v);
    const bool     where  = near(editCvar(slot, key)->value, v);
    Cvar_SetQuick(own, ownWas.cStr());
    Cvar_SetQuick(owner, ownerWas.cStr());
    run.perPath[pathIndex]++;
    if (!read || !where)
    {
        run.fail(path, slot, key, "the edit does not read back on the weapon edited");
    }
    else if (writes != 1)
    {
        run.fail(path, slot, key, "the edit changed more than the one value the weapon reads");
    }
    else
    {
        run.t.check(true);
    }
}

void testSlot(Run& run, int slot)
{
    // 1-3: each number by the canonical setter, the posing mode's write and the stand-in's own name.
    for (int k = 0; k < numKeys; k++)
    {
        const Key     key   = static_cast<Key>(k);
        const cvar_t& owner = *editCvar(slot, key);
        if (!tested(key, owner))
        {
            continue;
        }
        float v = owner.value + 0.25f; // (never the slot's own default: a value written as it gives way by design)
        if (near(v, static_cast<float>(atof(cvar(slot, key)->default_string))))
        {
            v += 0.25f;
        }
        step(run, 0, "setValue", slot, key, v, [&] { setValue(slot, key, v); });
        step(run, 1, "posing", slot, key, v, [&] { posing::writeForTest(slot, key, v); });
        step(run, 2, "stand-in", slot, key, v, [&] { Cvar_SetValueQuick(cvar(slot, key), v); });
    }

    // 4: the menus' rows, built for this slot: each binds the stand-in the weapon reads.
    za::Vector<cvar_t*> rows;
    menu_detail::wofsRowCvars(slot, rows);
    int rowsTested = 0;
    for (cvar_t* row : rows)
    {
        const int index = indexOf(row);
        const Key key   = static_cast<Key>(index % numKeys);
        if (index < 0 || index >= numSlots * numKeys || !tested(key, *row))
        {
            continue;
        }
        rowsTested++;
        if (row != editCvar(slot, key))
        {
            run.fail("menu row", slot, key, "the page's row edits another stand-in than the weapon reads");
            continue;
        }
        const float v = row->value + 0.25f +
                        (near(row->value + 0.25f, static_cast<float>(atof(cvar(slot, key)->default_string))) ? 0.25f : 0.f);
        step(run, 3, "menu row", slot, key, v, [&] { Cvar_SetValueQuick(row, v); });
    }
    if (slot != fistSlot() && rowsTested < 20)
    {
        run.fail("menu row", slot, Key::ID, "the weapon's pages have fewer than 20 rows of its settings");
    }

    // 5: a whole hotspot (the hotspot at the hand, a hotspot removed, the posing mode's): only its own values, where
    // the weapon reads them.
    for (int h = 0; h < maxHotspots; h++)
    {
        za::Vector<int> mine;
        for (int f = 0; f < 26; f++)
        {
            mine.pushBack(indexOf(editCvar(slot, hotspotKey(h, f))));
        }
        Hotspot hs = hotspot(slot, h);
        hs.type    = HotspotType::Grip;
        hs.pos += glm::vec3{0.5f, -0.75f, 1.25f};
        hs.angles += glm::vec3{3.f, -4.f, 5.f};
        hs.sticky += 0.25f;
        setHotspot(slot, h, hs);
        const Hotspot back    = hotspot(slot, h);
        const bool    read    = back.type == hs.type && near(back.pos.x, hs.pos.x) && near(back.pos.y, hs.pos.y) &&
                                near(back.pos.z, hs.pos.z) && near(back.angles.x, hs.angles.x) &&
                                near(back.angles.y, hs.angles.y) && near(back.angles.z, hs.angles.z) &&
                                near(back.sticky, hs.sticky);
        const int     foreign = run.restore([&](int i)
        { return za::anyOf(mine.begin(), mine.end(), [&](int m) { return m == i; }); });
        run.perPath[4]++;
        if (!read || foreign)
        {
            run.fail("hotspot",
                     slot,
                     hotspotKey(h, 1),
                     !read ? "the hotspot set does not read back" : "setting it changed other values");
        }
        else
        {
            run.t.check(true);
        }
    }

    // 6: the page's reset: three placements changed, then back as shipped; nothing outside the weapon's family moved.
    const Key placed[] = {Key::OffsetX, hotspotKey(0, 1), holsteredKey(HolsterKind::Hip, 0)};
    for (const Key key : placed)
    {
        setValue(slot, key, value(slot, key) + 0.5f);
    }
    resetSlotToDefaults(slot, Part::Offsets);
    bool shipped = true;
    for (const Key key : placed)
    {
        const cvar_t& var = *editCvar(slot, key);
        shipped           = shipped && !ZA_STRCMP(var.string, var.default_string);
    }
    const int foreign = run.restore([&](int i) { return sharesWith(slot, i / numKeys); });
    run.perPath[5]++;
    if (!shipped || foreign)
    {
        run.fail("reset",
                 slot,
                 Key::OffsetX,
                 !shipped ? "a reset value is not the shipped one" : "the reset changed another weapon's values");
    }
    else
    {
        run.t.check(true);
    }
}

} // namespace

void check_f()
{
    testkit::Tally t;
    int            inheriting = 0, compared = 0;
    for (int slot = 0; slot < numSlots; slot++)
    {
        const int from = inheritsFrom(slot);
        if (from < 0)
        {
            continue;
        }
        inheriting++;
        const char* id     = cvar(slot, Key::ID)->string;
        const char* parent = cvar(from, Key::ID)->string;
        if (!lookOf(id, parent))
        {
            t.check(false);
            Con_Printf(
                "wofs_check: FAIL slot %d (%s) inherits slot %d (%s) but is not a look of its mesh: a model of its "
                "own takes a full block of its own in weapons.txt (no `inherit`)\n",
                slot,
                id,
                from,
                parent);
            continue;
        }
        t.check(inheritsFrom(from) < 0, "wofs_check", "a look inherits a weapon that itself inherits");
        int v = 0, tr = 0, pv = 0, ptr = 0;
        if (meshSize(id, v, tr) && meshSize(parent, pv, ptr))
        {
            compared++;
            if (!t.check(v == pv && tr == ptr))
            {
                Con_Printf(
                    "wofs_check: FAIL slot %d (%s: %d vertices, %d triangles) inherits slot %d (%s: %d, %d): another "
                    "mesh\n",
                    slot,
                    id,
                    v,
                    tr,
                    from,
                    parent,
                    pv,
                    ptr);
            }
        }
        Con_Printf("wofs_check: slot %d (%s) shares slot %d's (%s)\n", slot, id, from, parent);
    }
    Con_Printf("wofs_check: %d slots inherit, each a look of its parent's mesh (%d pairs' meshes compared)\n",
               inheriting,
               compared);
    t.verdict("wofs_check");
}

void test_f()
{
    // vr_wofs_test spot <1..4> (weaponpose_test.sh): the main hand's weapon's hotspot as drawn, from that hand (world
    // units; the same controller pose gives the same numbers: before and after a weapon switch or a restart).
    if (Cmd_Argc() >= 3 && !ZA_STRCMP(Cmd_Argv(1), "spot"))
    {
        const int                 index = atoi(Cmd_Argv(2)) - 1;
        const int                 slot  = heldSlot(HAND_MAIN);
        const view::WeaponHotspot h     = view::weaponHotspot(HAND_MAIN, index);
        const glm::vec3           d     = h.pos - hands::current().pos[HAND_MAIN];
        Con_Printf("wofs_spot: slot %d (%s) hotspot %d type %d at %.3f %.3f %.3f from the hand\n",
                   slot,
                   slot >= 0 ? cvar(slot, Key::ID)->string : "none",
                   index + 1,
                   h.type,
                   d.x,
                   d.y,
                   d.z);
        return;
    }
    Run run;
    for (const cvar_t& var : standIns())
    {
        run.start.pushBack(za::String{var.string});
        run.startValue.pushBack(var.value);
    }
    int slots = 0;
    for (int slot = 0; slot < numSlots; slot++)
    {
        if (used(slot))
        {
            testSlot(run, slot);
            slots++;
        }
    }
    const int left = run.restore([](int) { return false; });
    run.t.check(left == 0, "wofs_test", "a setting was left changed by the test");
    Con_Printf(
        "wofs_test: %d weapons: %d edits by setValue, %d by the posing mode, %d by name, %d menu rows, %d hotspots, "
        "%d resets\n",
        slots,
        run.perPath[0],
        run.perPath[1],
        run.perPath[2],
        run.perPath[3],
        run.perPath[4],
        run.perPath[5]);
    run.t.verdict("wofs_test");
}

} // namespace qvr::weapons
