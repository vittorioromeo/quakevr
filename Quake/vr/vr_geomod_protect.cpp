// vr_geomod_protect.cpp -- protected progression's zones (geomodprotect; vr_geomod.hpp, "Protected progression"): the
// map's progression elements read off the world model's entity lump, so a server and a remote client replaying its
// carves find the same ones. The list (id1, the mission packs and Arcane Dimensions share these classnames and keys):
//   func_door with a key   -- spawnflags 8 (gold) or 16 (silver), or AD's "customkey"; the box and its slide (its
//                             "angle": -1 up, -2 down, else that yaw; as far as its size that way, less its "lip").
//   func_door_secret       -- the box and its way (fd_secret_use: aside or down by t_width, then along by t_length).
//   func_plat              -- the box and its way down ("height", else its height less 8): the shaft.
//   func_train             -- the box at every path corner it goes to (its absmin at each, as Quake's train_next puts
//                             it): its whole way, a lift's shaft included.
//   func_button            -- the box and its press (as a door's slide, "lip" 4).
//   func_episodegate,
//   func_bossgate          -- the box.
// Not on the list: plain doors (no gate: blasting round one skips nothing), triggers (trigger_changelevel, teleporters:
// volumes, no wall of theirs; a wall round one is protected only when an element above is near).
// A door's, button's or gate's zone (an upright panel: thinAxis) is grown by the radius along its wall and only
// vr_geomod_protect_across through it (geomodprotect2): its frame, not the walls facing it across a room. Lifts and
// trains take the radius all round (their shafts).

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "mathlib.h"
#include "gl_model.h"
#include "strl_fn.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_geomod.hpp"
#include "vr_geom.hpp"
#include "tunables/vr_tunables_geomod.hpp"

namespace qvr::geomod
{
namespace
{

// One entity of the lump: the keys the zones need.
struct LumpEnt
{
    char       classname[64]{}, target[64]{}, targetname[64]{};
    int        model     = -1; // *N
    int        flags     = 0;
    int        customkey = 0;
    double     angle = 0.0, lip = -1.0, height = 0.0;
    double     tWidth = 0.0, tLength = 0.0; // a secret door's own moves (0: its size)
    bool       hasAngle = false;
    bool       alpha    = false; // an "alpha" key under 1 (geomodents: drawn see-through)
    glm::dvec3 origin{0.0};
};

void readLump(const char* data, za::Vector<LumpEnt>& out)
{
    char key[64];
    while (data && (data = COM_Parse(data)) && com_token[0] == '{')
    {
        LumpEnt e;
        while ((data = COM_Parse(data)) && com_token[0] != '}')
        {
            q_strlcpy(key, com_token, sizeof(key));
            if (!(data = COM_Parse(data)))
            {
                break;
            }
            const char* v = com_token;
            if (!strcmp(key, "classname"))
            {
                q_strlcpy(e.classname, v, sizeof(e.classname));
            }
            else if (!strcmp(key, "target"))
            {
                q_strlcpy(e.target, v, sizeof(e.target));
            }
            else if (!strcmp(key, "targetname"))
            {
                q_strlcpy(e.targetname, v, sizeof(e.targetname));
            }
            else if (!strcmp(key, "model") && v[0] == '*')
            {
                e.model = atoi(v + 1);
            }
            else if (!strcmp(key, "spawnflags"))
            {
                e.flags = atoi(v);
            }
            else if (!strcmp(key, "customkey"))
            {
                e.customkey = atoi(v);
            }
            else if (!strcmp(key, "angle"))
            {
                e.angle    = atof(v);
                e.hasAngle = true;
            }
            else if (!strcmp(key, "angles") && !e.hasAngle)
            {
                float p = 0.f, y = 0.f, r = 0.f;
                if (sscanf(v, "%f %f %f", &p, &y, &r) >= 2)
                {
                    e.angle    = y;
                    e.hasAngle = true;
                }
            }
            else if (!strcmp(key, "lip"))
            {
                e.lip = atof(v);
            }
            else if (!strcmp(key, "t_width"))
            {
                e.tWidth = atof(v);
            }
            else if (!strcmp(key, "t_length"))
            {
                e.tLength = atof(v);
            }
            else if (!strcmp(key, "height"))
            {
                e.height = atof(v);
            }
            else if (!strcmp(key, "alpha"))
            {
                const double a = atof(v);
                e.alpha        = a > 0.0 && a < 1.0;
            }
            else if (!strcmp(key, "origin"))
            {
                float x = 0.f, y = 0.f, z = 0.f;
                if (sscanf(v, "%f %f %f", &x, &y, &z) == 3)
                {
                    e.origin = glm::dvec3{x, y, z};
                }
            }
        }
        out.pushBack(e);
    }
}

// Quake's SetMovedir from the "angle" key: -1 up, -2 down, else that yaw.
[[nodiscard]] glm::dvec3 moveDir(const LumpEnt& e)
{
    if (e.angle == -1.0)
    {
        return {0.0, 0.0, 1.0};
    }
    if (e.angle == -2.0)
    {
        return {0.0, 0.0, -1.0};
    }
    double s = 0.0, c = 0.0; // (portable: a server's and a remote client's zones the same numbers)
    geom::portableSinCos(glm::radians(e.angle), s, c);
    return {za::abs(c) < 1e-6 ? 0.0 : c, za::abs(s) < 1e-6 ? 0.0 : s, 0.0};
}

// The box lo..hi and the same box moved along `dir` as far as its size that way less `lip`.
void slide(glm::dvec3& lo, glm::dvec3& hi, const glm::dvec3& dir, double lip)
{
    const glm::dvec3 size = hi - lo;
    const double     far  = za::max(0.0, za::abs(glm::dot(dir, size)) - lip);
    const glm::dvec3 move = dir * far;
    lo                    = glm::min(lo, lo + move);
    hi                    = glm::max(hi, hi + move);
}

// A secret door's way (Quake's fd_secret_use, makevectors of its "angle" yaw): aside by t_width (its size along v_right,
// to the left with spawnflags 2; down along v_up with 4), then along v_forward by t_length; the box over all three.
void secretSweep(glm::dvec3& lo, glm::dvec3& hi, const LumpEnt& e)
{
    double s = 0.0, c = 0.0;
    geom::portableSinCos(glm::radians(e.hasAngle ? e.angle : 0.0), s, c);
    const glm::dvec3 size = hi - lo;
    const glm::dvec3 fwd{za::abs(c) < 1e-6 ? 0.0 : c, za::abs(s) < 1e-6 ? 0.0 : s, 0.0};
    const glm::dvec3 right{fwd.y, -fwd.x, 0.0}, up{0.0, 0.0, 1.0};
    const bool       down  = (e.flags & 4) != 0;
    const double     width = e.tWidth > 0.0 ? e.tWidth : za::abs(glm::dot(down ? up : right, size));
    const double     len   = e.tLength > 0.0 ? e.tLength : za::abs(glm::dot(fwd, size));
    const glm::dvec3 d1    = down ? -up * width : right * (width * ((e.flags & 2) ? -1.0 : 1.0));
    const glm::dvec3 d2    = d1 + fwd * len;
    lo                     = glm::min(lo, glm::min(lo + d1, lo + d2));
    hi                     = glm::max(hi, glm::max(hi + d1, hi + d2));
}

// The axis an upright panel (a door, a button, a gate) is thin across: 0 x, 1 y; -1 none (a block, a lift). Its zone
// spreads the radius along its wall (the frame round it) and only vr_geomod_protect_across through it, so a wall facing
// it across a room is not reinforced (geomodprotect2: e1m1's green armour's wall, 130 units from the secret door *23,
// was inside the door's box grown by its own size and the radius).
[[nodiscard]] int thinAxis(const glm::dvec3& size)
{
    const double thin = za::min(size.x, size.y), face = za::max(za::max(size.x, size.y), size.z);
    if (thin > 64.0 || thin > 0.5 * face)
    {
        return -1;
    }
    return size.x <= size.y ? 0 : 1;
}

} // namespace

const char* protectKindName(ProtectKind k)
{
    constexpr const char* names[] = {"key door", "secret door", "lift", "train", "button", "gate"};
    const int             i       = static_cast<int>(k);
    return i >= 0 && i < static_cast<int>(ProtectKind::Count) ? names[i] : "?";
}

void staticEntities(const ::qmodel_s* world, za::Vector<StaticEntity>& out)
{
    out.clear();
    if (!world || !world->entities || !world->submodels)
    {
        return;
    }
    za::Vector<LumpEnt> ents;
    readLump(world->entities, ents);
    for (const LumpEnt& e : ents)
    {
        const bool wall = !strcmp(e.classname, "func_wall"), ghost = !strcmp(e.classname, "func_illusionary");
        if ((!wall && !ghost) || e.model <= 0 || e.model >= world->numsubmodels || e.targetname[0] || e.alpha ||
            e.origin != glm::dvec3{0.0})
        {
            continue;
        }
        // The hub packs several pines per illusionary model. Their cut-out
        // cards have no solid interior to remesh. treeboughs moves them and
        // their supporting twigs as one crown when the real trunk is severed.
        if (ghost && world->surfaces && world->textures && !q_strcasecmp(world->name, "maps/vrstart.bsp"))
        {
            const auto& sub  = world->submodels[e.model];
            bool        pine = false;
            for (int i = 0; i < sub.numfaces; ++i)
            {
                const auto* t = world->textures[world->surfaces[sub.firstface + i].texinfo->texnum];
                if (t && (!q_strcasecmp(t->name, "{qvr_pinebough") || !q_strcasecmp(t->name, "{qvr_pinetwig")))
                {
                    pine = true;
                    break;
                }
            }
            if (pine)
                continue;
        }
        out.pushBack(StaticEntity{e.model, ghost});
    }
}

void protectZones(const ::qmodel_s* world, double radius, za::Vector<ProtectZone>& out)
{
    out.clear();
    if (!world || !world->entities || !world->submodels)
    {
        return;
    }
    za::Vector<LumpEnt> ents;
    readLump(world->entities, ents);
    const auto findCorner = [&](const char* name) -> const LumpEnt*
    {
        for (const LumpEnt& c : ents)
        {
            if (name[0] && !strcmp(c.targetname, name) && !strcmp(c.classname, "path_corner"))
            {
                return &c;
            }
        }
        return nullptr;
    };
    for (const LumpEnt& e : ents)
    {
        if (e.model <= 0 || e.model >= world->numsubmodels)
        {
            continue;
        }
        const dmodel_t&  m = world->submodels[e.model];
        glm::dvec3       lo{m.mins[0], m.mins[1], m.mins[2]}, hi{m.maxs[0], m.maxs[1], m.maxs[2]};
        const glm::dvec3 size = hi - lo;
        ProtectKind      kind = ProtectKind::Count;
        const int        thin = thinAxis(size); // (its panel as it stands, before its way is added)
        if (!strcmp(e.classname, "func_door") && ((e.flags & (8 | 16)) || e.customkey > 0))
        {
            kind = ProtectKind::KeyDoor;
            slide(lo, hi, moveDir(e), e.lip >= 0.0 ? e.lip : 8.0);
        }
        else if (!strcmp(e.classname, "func_door_secret"))
        {
            kind = ProtectKind::SecretDoor;
            secretSweep(lo, hi, e);
        }
        else if (!strcmp(e.classname, "func_plat"))
        {
            kind = ProtectKind::Lift;
            lo.z -= e.height > 0.0 ? e.height : za::max(0.0, size.z - 8.0);
        }
        else if (!strcmp(e.classname, "func_train"))
        {
            kind                 = ProtectKind::Train;
            const LumpEnt* first = nullptr;
            const char*    name  = e.target;
            for (int n = 0; n < 256 && name[0]; ++n)
            {
                const LumpEnt* c = findCorner(name);
                if (!c || c == first)
                {
                    break;
                }
                first = first ? first : c;
                lo    = glm::min(lo, c->origin);
                hi    = glm::max(hi, c->origin + size);
                name  = c->target;
            }
        }
        else if (!strcmp(e.classname, "func_button"))
        {
            kind = ProtectKind::Button;
            slide(lo, hi, moveDir(e), e.lip >= 0.0 ? e.lip : 4.0);
        }
        else if (!strcmp(e.classname, "func_episodegate") || !strcmp(e.classname, "func_bossgate"))
        {
            kind = ProtectKind::Gate;
        }
        if (kind == ProtectKind::Count)
        {
            continue;
        }
        glm::dvec3 pad{radius};
        if (thin >= 0 && kind != ProtectKind::Lift && kind != ProtectKind::Train)
        {
            pad[thin] = za::min(radius, za::max(0.0, static_cast<double>(vr_geomod_protect_across.value)));
        }
        ProtectZone z;
        z.lo    = lo - pad;
        z.hi    = hi + pad;
        z.kind  = kind;
        z.model = e.model;
        out.pushBack(z);
    }
}

} // namespace qvr::geomod
