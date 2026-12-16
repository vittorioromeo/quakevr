#include "vr_map_resources.hpp"
// vr_props.cpp -- see vr_props.hpp.

#include "cvar_type.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include "q_defs.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "host.h"
#include "vr_ragdoll_settings.hpp"
#include "vr_asset_cache.hpp"
#include "vr_process.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_props.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_misc_r.hpp"
#include "vr_slottable.hpp"
#include "vr_protocol.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_api_core.h"

#include <stdlib.h>

namespace qvr::props
{
namespace
{

constexpr int numKeys = static_cast<int>(Key::Count);

constexpr const char* keyNames[numKeys] = {
#define QVR_PROP_KEY(e, k) k,
#include "vr_props.inc"
#undef QVR_PROP_KEY
};

// vr_props_version says which changes a config has seen (as vr_wofs_version for the weapons). 68 is 1.0.0's: the
// changes before it were dropped with the configs older than 1.0.0 (vr_cvars.cpp resetOldConfig resets those). A config
// still below it (a first start's 50, saved before anything asked for a slot) has 1.0.0's shipped values, today's: it
// only takes the version. Configs are sparse since configVersion 218 (a slot's line only when changed from its
// default), so a changed shipped default needs no step; one that transforms values would be a `{version, step}` table
// as vr_weapons.cpp's (CODE_STYLE.md, "Settings and the config").
constexpr int settingsVersion = 68;

// Model name -> slot (-1: none), and model -> slot, found again whenever a vr_prop_id_NN changes. By name: looked up
// by a model's name without making a za::String of it (a transparent hash).
struct NameHash
{
    using is_transparent = void;
    [[nodiscard]] za::SizeT operator()(za::StringView s) const
    {
        return ankerl::unordered_dense::hash<za::StringView>{}(s);
    }
};
struct NameEqual
{
    using is_transparent = void;
    [[nodiscard]] bool operator()(za::StringView a, za::StringView b) const
    {
        return a == b;
    }
};
// Which of the models drawn at their own sizes a model is (ownScale): Quake's grenades, the rocket and the nails in
// flight.
enum class Own : za::U8
{
    None,
    Prox,
    Grenade,
    Rocket,
    Nail,
};

// Which of them the model `name` is.
[[nodiscard]] Own ownOf(const char* name)
{
    if (!name)
    {
        return Own::None;
    }
    // The nails in flight (vr_nail_scale): Quake's, Dissolution of Eternity's lava nails and, AD support, AD's.
    if (!ZA_STRCMP(name, "progs/spike.mdl") || !ZA_STRCMP(name, "progs/s_spike.mdl") ||
        !ZA_STRCMP(name, "progs/lspike.mdl") || !ZA_STRCMP(name, "progs/proj_ng.mdl") ||
        !ZA_STRCMP(name, "progs/proj_ngred.mdl") || !ZA_STRCMP(name, "progs/proj_sng.mdl"))
    {
        return Own::Nail;
    }
    if (!ZA_STRCMP(name, "progs/proxbomb.mdl"))
    {
        return Own::Prox;
    }
    if (!ZA_STRCMP(name, "progs/grenade.mdl") || !ZA_STRCMP(name, "progs/mervup.mdl"))
    {
        return Own::Grenade;
    }
    return !ZA_STRCMP(name, "progs/missile.mdl") ? Own::Rocket : Own::None;
}

// keyByName's last few names (QC's propvalue: the same literals every frame), by their text.
struct RecentName
{
    char name[32]{};
    Key  key{Key::Count};
};

struct PropSettings
{
    // Every slot's values, from quakevr/data/props.txt (registerCvars), with the player's changes over them (the
    // config's vr_prop_<key>_NN lines): stand-ins, not cvars.
    cvar_t                            standIns[numSlots * numKeys]{};
    DataTable<Key, numSlots, numKeys> slots{standIns};

    // Recomputed on load and whenever a prop ID changes.
    za::Array<Own, numSlots> slotOwn{};

    float      keyDefaultValues[numKeys]{};
    unsigned   generation = 1;
    RecentName recentNames[4]{};
    int        recentNamesNext{};
    mem::Reset serverWorldReset{"props", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &resetModelCache};
};
mem::Process<PropSettings> store;

// A remote client can change maps without a local server reset. A model address
// can then refer to a different file.
struct ModelSlots
{
    ankerl::unordered_dense::map<za::String, int, NameHash, NameEqual> slotCache;
    ankerl::unordered_dense::map<const qmodel_t*, int>                 modelSlotCache;

    auto members()
    {
        return mem::list(slotCache, modelSlotCache);
    }
};
mem::AssetCache<ModelSlots> lookups{"prop model slots", mem::MapChange};

[[nodiscard]] cvar_t& cvarAt(int slot, Key key)
{
    return store.slots.at(slot, key);
}

void findSlotOwn()
{
    for (int slot = 0; slot < numSlots; slot++)
    {
        store.slotOwn[static_cast<za::SizeT>(slot)] = ownOf(cvarAt(slot, Key::ID).string);
    }
}

void clearSlotCaches()
{
    lookups.slotCache.clear();
    lookups.modelSlotCache.clear();
    findSlotOwn();
    store.generation++;
}

// Any setting's change: what was made from the settings is looked at again; an ID's: the slots are found again.
void onChanged(cvar_t* var)
{
    store.generation++;
    if ((vr_debug_carry.value || developer.value) && host_initialized)
    {
        Con_Printf("props: %s %s (generation %u, frame %d)\n", var->name, var->string, store.generation, host_framecount);
    }
    if (store.slots.keyOf(var) == static_cast<int>(Key::ID))
    {
        clearSlotCaches();
    }
}

[[nodiscard]] bool freeId(const char* id)
{
    return !id[0] || !ZA_STRCMP(id, "-1");
}

void resetSlot(int slot)
{
    for (int key = 0; key < numKeys; key++)
    {
        cvar_t& var = cvarAt(slot, static_cast<Key>(key));
        Cvar_SetQuick(&var, var.default_string);
    }
}

// The configs are read before anything asks for a slot.
void migrate()
{
    if (vr_props_version.value < settingsVersion)
    {
        Cvar_SetValueQuick(&vr_props_version, settingsVersion);
    }
}

// Two settings' values the same (as numbers when both are).
[[nodiscard]] bool sameValue(const char* s, const char* d)
{
    char*        endS;
    char*        endD;
    const double x = strtod(s, &endS);
    const double y = strtod(d, &endD);
    if (endS != s && !*endS && endD != d && !*endD)
    {
        return za::fabs(x - y) < 1e-6;
    }
    return !ZA_STRCMP(s, d);
}

// A setting at a key's own default: untouched by its config.
[[nodiscard]] bool atKeyDefault(int slot, int key)
{
    return sameValue(cvarAt(slot, static_cast<Key>(key)).string, store.slots.keyDefault(key));
}

// The slots given shipped defaults since a config version (quakevr/data/props.txt): {the configVersion that gives it, the slot}.
struct ShippedSlot
{
    int version;
    int slot;
};
constexpr ShippedSlot shippedSlots[] = {
    {183, 62}, // AD's health vial (progs/health_5.mdl): in the palm
    {187, 64}, // AD's death fury's head (progs/h_dfury.mdl): 0.65 of its size
    {200, 56}, // the nail pistol's magazine (progs/vr_mag_npistol.mdl): held as the nailgun's
    // 202: AD's heads the author held, at his sizes (his config's slots; the hunter ogre's past where 201 moved it)
    {202, 32}, // progs/h_dknight.mdl
    {202, 57}, // progs/h_dcrossbow.mdl
    {202, 58}, // progs/h_soldier.mdl
    {202, 59}, // progs/h_enforcer.mdl
    {202, 61}, // progs/h_hogreham.mdl
    {202, 63}, // progs/h_dguard.mdl
    {202, 70}, // progs/h_hogre.mdl
    {230, 72}, // progs/vr_dynamite.mdl
    {230, 73}, // progs/vr_dynbundle.mdl
};

// configVersion 201: a shipped slot that another model had taken (the slots shipped since 1.0.1 were free before, and a
// model a hand takes claims the first free slot: claimSlot) moves that model to another slot, so that the shipped
// model, which then had a free slot with the keys' defaults, gets its slot's tuning.
constexpr int squatterMovedVersion = 201;

// configVersion 228 (bayonet7, his flat notes vrtesthall_2026-12-04_10-37-35 / 10-38-30): every shipped slot not listed
// above that another model had taken moves that model too. His config had the axe's view model in slot 71, claimed while
// it was free; the loose bayonet shipped there later (unlisted), so his bayonet claimed slot 79 with the keys' defaults:
// no handle (a force grab's catch held it as it flew in, off the fist) and no tip (its blows judged as the fist's).
constexpr int unlistedSquattersVersion = 228;

[[nodiscard]] bool listedShipped(int slot)
{
    for (const ShippedSlot& s : shippedSlots)
    {
        if (s.slot == slot)
        {
            return true;
        }
    }
    return false;
}

// The values a player chose for a model in a slot (each key off its key's default; the ID not): a chosen Grip Mode
// brings the slot's Grip X..Roll with it (the shipped ones are for the shipped mode).
struct Chosen
{
    za::Array<za::String, numKeys> value;
    za::Array<bool, numKeys>       set{};
};

[[nodiscard]] Chosen chosenIn(int slot)
{
    Chosen c;
    for (int key = 0; key < numKeys; key++)
    {
        c.set[static_cast<za::SizeT>(key)]   = key != static_cast<int>(Key::ID) && !atKeyDefault(slot, key);
        c.value[static_cast<za::SizeT>(key)] = cvarAt(slot, static_cast<Key>(key)).string;
    }
    if (c.set[static_cast<za::SizeT>(Key::GripMode)])
    {
        for (const Key key : {Key::GripX, Key::GripY, Key::GripZ, Key::GripPitch, Key::GripYaw, Key::GripRoll})
        {
            c.set[static_cast<za::SizeT>(key)] = true;
        }
    }
    return c;
}

// The other slot holding `model` that the menu or a hand gave it (a free slot's defaults; -1: none).
[[nodiscard]] int otherSlotOf(int shipped, const char* model)
{
    for (int other = 0; other < numSlots; other++)
    {
        if (other != shipped && !ZA_STRCMP(cvarAt(other, Key::ID).string, model) &&
            freeId(cvarAt(other, Key::ID).default_string))
        {
            return other;
        }
    }
    return -1;
}

int setChosen(int slot, const Chosen& c)
{
    int n = 0;
    for (int key = 0; key < numKeys; key++)
    {
        if (c.set[static_cast<za::SizeT>(key)])
        {
            Cvar_SetQuick(&cvarAt(slot, static_cast<Key>(key)), c.value[static_cast<za::SizeT>(key)].cStr());
            n++;
        }
    }
    return n;
}

// The shipped slot `s` held by another model: that model and all its settings move to the shipped model's other slot
// (or the first free one), the shipped slot takes its defaults and the values chosen for its model in that other slot.
void moveSquatter(const ShippedSlot& s)
{
    const za::String model         = cvarAt(s.slot, Key::ID).default_string;
    const za::String squatterModel = cvarAt(s.slot, Key::ID).string;
    const int        other         = otherSlotOf(s.slot, model.cStr());
    int              to            = other;
    for (int slot = 0; slot < numSlots && to < 0; slot++)
    {
        if (slot != s.slot && freeId(cvarAt(slot, Key::ID).string) && freeId(cvarAt(slot, Key::ID).default_string))
        {
            to = slot;
        }
    }
    if (to < 0)
    {
        Con_DPrintf("props: slot %d is %s's, no free slot to move it to: %s keeps its settings elsewhere\n",
                    s.slot,
                    squatterModel.cStr(),
                    model.cStr());
        return;
    }
    // The squatter takes its ID and the values its config gave it (those off the shipped slot's defaults); a setting at
    // the slot's default was the shipped model's (bayonet7b: the axe took the loose bayonet's mass, tip and heat), so
    // it gets the key's default, as in any free slot.
    Chosen squatter;
    for (int key = 0; key < numKeys; key++)
    {
        const cvar_t& var                           = cvarAt(s.slot, static_cast<Key>(key));
        squatter.set[static_cast<za::SizeT>(key)]   = key == static_cast<int>(Key::ID) ||
                                                      !sameValue(var.string, var.default_string);
        squatter.value[static_cast<za::SizeT>(key)] = var.string;
    }
    Chosen chosen;
    if (other >= 0)
    {
        chosen = chosenIn(other);
    }
    resetSlot(s.slot);
    const int kept = setChosen(s.slot, chosen);
    resetSlot(to);
    setChosen(to, squatter);
    Con_DPrintf("props: slot %d's %s moved to slot %d\n", s.slot, squatterModel.cStr(), to);
    Con_DPrintf("props: slot %d takes %s's defaults, %d values chosen in slot %d\n", s.slot, model.cStr(), kept, other);
}

} // namespace

void takeShippedSlots(int fromConfigVersion)
{
    for (const ShippedSlot& s : shippedSlots)
    {
        cvar_t& id = cvarAt(s.slot, Key::ID);
        if (!freeId(id.string) && ZA_STRCMP(id.string, id.default_string) != 0)
        {
            // Another model's (claimed by the config): before 201 it was kept there, and the shipped model claimed
            // another slot with the keys' defaults. (A slot shipped later moves it at its own version.)
            // Some 230 configs still had view models in the dynamite slots, with the stick
            // and bundle in other slots. Retry just those occupied slots, leaving correctly
            // assigned slots alone (including deliberate zero values for grip or mass).
            const bool displaced = fromConfigVersion == 230 && s.version == 230;
            if (displaced || fromConfigVersion < s.version || fromConfigVersion < squatterMovedVersion)
            {
                moveSquatter(s);
            }
            continue;
        }
        if (fromConfigVersion >= s.version)
        {
            continue;
        }
        const za::String model = id.default_string;
        // The model claimed by another slot before (by a hand or the menu): the values chosen there move here, that
        // slot freed, so this one is found.
        const int other = otherSlotOf(s.slot, model.cStr());
        Chosen    chosen;
        if (other >= 0)
        {
            chosen = chosenIn(other);
        }
        // The slot: each setting the config left at its key's default takes the slot's own (a free slot: all of them).
        for (int key = 0; key < numKeys; key++)
        {
            if (key == static_cast<int>(Key::ID) || atKeyDefault(s.slot, key))
            {
                cvar_t& var = cvarAt(s.slot, static_cast<Key>(key));
                Cvar_SetQuick(&var, var.default_string);
            }
        }
        const int kept = setChosen(s.slot, chosen);
        if (other >= 0)
        {
            resetSlot(other);
        }
        Con_DPrintf("props: slot %d (%s) takes its shipped defaults (%d values chosen in slot %d)\n",
                    s.slot,
                    model.cStr(),
                    kept,
                    other);
    }
    if (fromConfigVersion >= unlistedSquattersVersion)
    {
        return;
    }
    for (int slot = 0; slot < numSlots; slot++)
    {
        const cvar_t& id = cvarAt(slot, Key::ID);
        if (!listedShipped(slot) && !freeId(id.default_string) && !freeId(id.string) &&
            ZA_STRCMP(id.string, id.default_string) != 0)
        {
            moveSquatter(ShippedSlot{unlistedSquattersVersion, slot});
        }
    }
}

void registerCvars()
{
    // Every slot's values from quakevr/data/props.txt (the defaults; the config's lines go over them).
    const DataFileSpec spec{"data/props.txt", "prop", "vr_props.inc", numSlots, keyNames};
    if (!store.slots.load(spec, "vr_prop_", onChanged))
    {
        Con_Printf("\x02No %s in the game folder: every held object's settings are 0 (reinstall the game)\n", spec.path);
    }
    // The grenade pouch's turn in the hand (vr_grip.cpp) places a held grenade as these settings do: its changes count
    // as theirs, so that the drawn grenade is placed again at once too (vr_held.cpp), not at its next take.
    for (cvar_t* var : {&vr_grenade_pouch_hold_pitch, &vr_grenade_pouch_hold_yaw, &vr_grenade_pouch_hold_roll})
    {
        Cvar_SetCallback(var, [](cvar_t*) { store.generation++; });
    }
    for (int key = 0; key < numKeys; key++)
    {
        store.keyDefaultValues[key] = static_cast<float>(atof(store.slots.keyDefault(key)));
    }
    findSlotOwn(); // (the IDs as read: a change from now on calls onChanged)
}

cvar_t* findStandIn(const char* name)
{
    return q_strncasecmp(name, "vr_prop_", 8) == 0 ? store.slots.find(name) : nullptr;
}

bool setStandIn(cvar_t* var, const char* value)
{
    return store.slots.set(var, value);
}

za::Span<cvar_t> standIns()
{
    return {store.slots.begin(), static_cast<za::SizeT>(store.slots.end() - store.slots.begin())};
}

int slotsUsed()
{
    int n = 0;
    for (int slot = 0; slot < numSlots; slot++)
    {
        const char* id = cvarAt(slot, Key::ID).string;
        n += id[0] && ZA_STRCMP(id, "-1") != 0;
    }
    return n;
}

int slotForModel(const char* model)
{
    if (!model || !model[0])
    {
        return -1;
    }
    migrate();
    if (const auto it = lookups.slotCache.find(za::StringView{model}); it != lookups.slotCache.end())
    {
        return it->second;
    }
    int found = -1;
    for (int slot = 0; slot < numSlots; slot++)
    {
        if (!ZA_STRCMP(cvarAt(slot, Key::ID).string, model))
        {
            found = slot;
            break;
        }
    }
    lookups.slotCache.emplace(model, found);
    return found;
}

int slotForModel(const qmodel_t* model)
{
    if (!model)
    {
        return -1;
    }
    migrate();
    if (const auto it = lookups.modelSlotCache.find(model); it != lookups.modelSlotCache.end())
    {
        return it->second;
    }
    const int found = slotForModel(model->name);
    lookups.modelSlotCache.emplace(model, found);
    return found;
}

void resetModelCache()
{
    clearSlotCaches();
}

unsigned settingsGeneration()
{
    return store.generation;
}

float value(int slot, Key key)
{
    if (slot < 0 || slot >= numSlots)
    {
        return store.keyDefaultValues[static_cast<int>(key)];
    }
    const float v = cvarAt(slot, key).value;
    if (key == Key::Mass && v < 0.f)
    {
        return box3d::headPropMass(cvarAt(slot, Key::ID).string); // (-1: a monster's head, its ragdoll's share)
    }
    return v;
}

float valueFor(const char* model, Key key)
{
    return value(slotForModel(model), key);
}

float valueFor(const qmodel_t* model, Key key)
{
    return value(slotForModel(model), key);
}

namespace
{

// Which of them a loaded model is, by its identity (modelmeta: the same names, kept per model until a map or game
// directory change or its reload).
[[nodiscard]] Own ownOf(const qmodel_t* model)
{
    const modelmeta::ModelMetadata& m = modelmeta::get(model);
    if (m.is(modelmeta::Id::Proxbomb))
    {
        return Own::Prox;
    }
    if (m.is(modelmeta::Id::Grenade) || m.is(modelmeta::Id::Mervup))
    {
        return Own::Grenade;
    }
    if (m.is(modelmeta::Id::Spike) || m.is(modelmeta::Id::SSpike) || m.is(modelmeta::Id::Lspike) ||
        m.is(modelmeta::Id::AdProjNg) || m.is(modelmeta::Id::AdProjNgRed) ||
        m.is(modelmeta::Id::AdProjSng)) // (AD support: AD's)
    {
        return Own::Nail;
    }
    return m.is(modelmeta::Id::Missile) ? Own::Rocket : Own::None;
}

// A model's own size, as a Size (times its slot's): Quake's grenades (vr_grenade_scale: the grenade, the multi-grenade;
// vr_prox_scale: the proximity grenade) and the rocket in flight (vr_rocket_scale). (By name, four string compares,
// until 2026-10-12: a slot's is kept by slot, a model's by modelmeta.)
[[nodiscard]] float ownScale(Own own)
{
    switch (own)
    {
        case Own::Prox:
            return za::clamp(vr_prox_scale.value, 0.2f, 2.f);
        case Own::Grenade:
            return za::clamp(vr_grenade_scale.value, 0.25f, 2.f);
        case Own::Rocket:
            return za::clamp(vr_rocket_scale.value, 0.25f, 2.f);
        case Own::Nail:
            return za::clamp(vr_nail_scale.value, 0.25f, 2.f);
        default:
            return 1.f;
    }
}

} // namespace

float size(int slot)
{
    const float own = slot >= 0 && slot < numSlots ? ownScale(store.slotOwn[static_cast<za::SizeT>(slot)]) : 1.f;
    return za::clamp(value(slot, Key::Size), 0.05f, 10.f) * own;
}

float drawnSize(const qmodel_t* model)
{
    if (!model || (model->type != mod_alias && model->type != mod_brush) || !mapresources::vrModels())
    {
        return 1.f;
    }
    // Quake's grenades and the rocket in flight at their own sizes too (ownScale: in size() for a model with a slot):
    // everything drawn or made from their drawn shape takes it, as a Size.
    const int slot = slotForModel(model);
    return slot >= 0 ? size(slot) : size(slot) * ownScale(ownOf(model));
}

bool lengthKey(Key key)
{
    switch (key)
    {
        case Key::ComX:
        case Key::ComY:
        case Key::ComZ:
        case Key::TipX:
        case Key::TipY:
        case Key::TipZ:
        case Key::ButtX:
        case Key::ButtY:
        case Key::ButtZ:
        case Key::HandleFrom:
        case Key::HandleTo:
            return true;
        default:
            return false;
    }
}

float scaledValue(int slot, Key key)
{
    const float v = value(slot, key);
    return lengthKey(key) ? v * size(slot) : v;
}

cvar_t* cvar(int slot, Key key)
{
    return slot >= 0 && slot < numSlots ? &cvarAt(slot, key) : nullptr;
}

Key keyByName(const char* name)
{
    // The last few names asked (QC's propvalue: the same literals every frame, "forcegrab" for every prop in a force
    // grab's reach), by their text; else the keys' names in turn.
    for (const RecentName& r : store.recentNames)
    {
        if (r.name[0] && !ZA_STRCMP(r.name, name))
        {
            return r.key;
        }
    }
    Key found = Key::Count;
    for (int key = 0; key < numKeys; key++)
    {
        if (!q_strcasecmp(keyNames[key], name))
        {
            found = static_cast<Key>(key);
            break;
        }
    }
    if (ZA_STRLEN(name) < sizeof(store.recentNames[0].name))
    {
        RecentName& r         = store.recentNames[store.recentNamesNext];
        store.recentNamesNext = (store.recentNamesNext + 1) %
                                static_cast<int>(sizeof(store.recentNames) / sizeof(store.recentNames[0]));
        q_strlcpy(r.name, name, sizeof(r.name));
        r.key = found;
    }
    return found;
}

int claimSlot(const char* model)
{
    if (!model || !model[0])
    {
        return -1;
    }
    if (const int slot = slotForModel(model); slot >= 0)
    {
        return slot;
    }
    for (int slot = 0; slot < numSlots; slot++)
    {
        if (freeId(cvarAt(slot, Key::ID).string))
        {
            resetSlot(slot); // (a free slot's other keys at their defaults)
            Cvar_SetQuick(&cvarAt(slot, Key::ID), model);
            return slot;
        }
    }
    // None free: a slot the menu gave another model that was never changed (its page opened, nothing set: every key at
    // its default) is given to this one. (Opening the pages with weapons in hand claims a slot for each.)
    for (int slot = 0; slot < numSlots; slot++)
    {
        if (!freeId(cvarAt(slot, Key::ID).default_string))
        {
            continue; // a shipped prop's
        }
        bool untouched = true;
        for (int key = 0; key < numKeys && untouched; key++)
        {
            const cvar_t& var = cvarAt(slot, static_cast<Key>(key));
            untouched         = static_cast<Key>(key) == Key::ID || !ZA_STRCMP(var.string, var.default_string);
        }
        if (untouched)
        {
            Cvar_SetQuick(&cvarAt(slot, Key::ID), model);
            return slot;
        }
    }
    return -1;
}

bool weightKey(Key key)
{
    switch (key)
    {
        case Key::Mass:
        case Key::Inertia:
        case Key::ComX:
        case Key::ComY:
        case Key::ComZ:
        case Key::Throw:
        case Key::SpringStiffness:
        case Key::SpringDamping:
        case Key::SpringStrength:
        case Key::SpringSag:
        case Key::SpringSwing:
        case Key::SpringTwoHanded:
        case Key::SpringSnap:
        case Key::MeleeDamage:
        case Key::ThrowDamage:
        case Key::SpinAlign:
        case Key::MassScale:
            return true;
        default:
            return false;
    }
}

namespace
{
// (The ID is in both: the model a slot is for.)
[[nodiscard]] bool inPart(Key key, Part part)
{
    return part == Part::All || key == Key::ID || (part == Part::Weights) == weightKey(key);
}
} // namespace

void resetSlotToDefaults(int slot, Part part)
{
    if (slot < 0 || slot >= numSlots)
    {
        return;
    }
    // A slot the menu gave a model keeps it (its defaults are a free slot's: every key at the key's default).
    const za::String id = cvarAt(slot, Key::ID).string;
    if (part == Part::All)
    {
        resetSlot(slot);
    }
    else
    {
        for (int key = 0; key < numKeys; key++)
        {
            if (static_cast<Key>(key) != Key::ID && inPart(static_cast<Key>(key), part))
            {
                cvar_t& var = cvarAt(slot, static_cast<Key>(key));
                Cvar_SetQuick(&var, var.default_string);
            }
        }
    }
    if (freeId(cvarAt(slot, Key::ID).string))
    {
        Cvar_SetQuick(&cvarAt(slot, Key::ID), id.cStr());
    }
}

void printSlot(int slot, Part part)
{
    if (slot < 0 || slot >= numSlots)
    {
        return;
    }
    Con_Printf(
        "// %s (slot %d, vr_prop_*_%02d): the settings changed from quakevr/data/props.txt, as lines of its block "
        "\"prop %d\"\n",
        cvarAt(slot, Key::ID).string,
        slot,
        slot + 1,
        slot);
    for (int key = 0; key < numKeys; key++)
    {
        const cvar_t& var = cvarAt(slot, static_cast<Key>(key));
        if (inPart(static_cast<Key>(key), part) && ZA_STRCMP(var.string, var.default_string) != 0)
        {
            Con_Printf("    %s \"%s\" // was \"%s\"\n", keyNames[key], var.string, var.default_string);
        }
    }
}

void heads_f()
{
    int n = 0;
    for (int slot = 0; slot < numSlots; slot++)
    {
        const char* id = cvarAt(slot, Key::ID).string;
        if (!ZA_STRNCMP(id, "progs/h_", 8))
        {
            Con_Printf("prop head slot %d (_%02d) %s: Mass \"%s\" -> %.3g kg%s\n",
                       slot,
                       slot + 1,
                       id,
                       cvarAt(slot, Key::Mass).string,
                       value(slot, Key::Mass),
                       value(slot, Key::Mass) > 0.f ? "" : " (0: estimated from its size)");
            n++;
        }
    }
    Con_Printf("prop heads: %d slots\n", n);
}

void dump_f()
{
    if (Cmd_Argc() < 2)
    {
        int n = 0;
        for (int slot = 0; slot < numSlots; slot++)
        {
            if (freeId(cvarAt(slot, Key::ID).string))
            {
                continue;
            }
            int changed = 0;
            for (int key = 0; key < numKeys; key++)
            {
                const cvar_t& var = cvarAt(slot, static_cast<Key>(key));
                changed += ZA_STRCMP(var.string, var.default_string) != 0;
            }
            Con_Printf("prop slot %d (_%02d) %s: %d changed\n", slot, slot + 1, cvarAt(slot, Key::ID).string, changed);
            n++;
        }
        Con_Printf("props: %d slots used (vr_prop_dump <slot> ... | all prints a slot's values)\n", n);
        return;
    }
    const bool all = !ZA_STRCMP(Cmd_Argv(1), "all");
    for (int arg = 1; arg < (all ? 2 : Cmd_Argc()); arg++)
    {
        const int from = all ? 0 : Q_atoi(Cmd_Argv(arg));
        const int to   = all ? numSlots : from + 1;
        for (int slot = za::max(from, 0); slot < za::min(to, numSlots); slot++)
        {
            for (int key = 0; key < numKeys; key++)
            {
                const cvar_t& var = cvarAt(slot, static_cast<Key>(key));
                Con_Printf("prop %d %s \"%s\" (default \"%s\")\n", slot, keyNames[key], var.string, var.default_string);
            }
        }
    }
}

float stoneDensity(const qmodel_t* model)
{
    if (!model || model->type != mod_alias)
    {
        return 0.f;
    }
    const auto& info = modelmeta::get(model);
    if (info.has(modelmeta::Trait::Rock))
    {
        return 2600.f; // granite, sandstone: 2300-2700
    }
    if (info.has(modelmeta::Trait::Brick))
    {
        return 1900.f; // fired clay brick: 1800-2000 (a whole one, 19 x 9 x 6 cm: 1.9 kg)
    }
    return 0.f;
}

float density(const qmodel_t* model, bool weaponLike)
{
    if (!model)
    {
        return 1000.f;
    }
    if (model->type == mod_brush)
    {
        return 400.f; // ammo and health boxes (full of shells, nails, cells, medkits), crates
    }
    if (const float stone = stoneDensity(model); stone > 0.f)
    {
        return stone;
    }
    const auto& info = modelmeta::get(model);
    if (weaponLike || info.has(modelmeta::Trait::WorldWeapon) || info.has(modelmeta::Trait::WeaponItem) ||
        info.has(modelmeta::Trait::ContainsKey) || info.has(modelmeta::Trait::ViewWeapon))
    {
        return 700.f; // guns and blades (their hulls are partly air), keys
    }
    if (info.has(modelmeta::Trait::ContainsArmor))
    {
        return 600.f;
    }
    if (info.has(modelmeta::Trait::ContainsBackpack))
    {
        return 250.f;
    }
    return 1000.f; // gibs and heads: flesh
}

float estimateMass(const qmodel_t* model, const glm::vec3& boxSize)
{
    const float     u2m = 1.f / za::max(units::metresToUnits(), 1.f);
    const glm::vec3 m   = glm::max(boxSize, glm::vec3{0.5f}) * u2m;
    // A brush model is its box; an alias model's hull fills about half of it (Box3D's hulls of the gibs and the
    // backpack: 45 to 60%).
    const float fill = model && model->type == mod_brush ? 1.f : 0.5f;
    return m.x * m.y * m.z * fill * density(model, false) * massScale(model);
}

float massScale(const qmodel_t* model)
{
    return za::max(valueFor(model, Key::MassScale), 0.f);
}

float throwScale(int slot, float /*mass*/)
{
    const float own = value(slot, Key::Throw);
    return own > 0.f ? own : 1.f; // (0: throws by weight limit it by its mass, weight::throwVelocity)
}

} // namespace qvr::props
