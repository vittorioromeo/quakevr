// The server side of runtime brush edits. Geometry and replica publication
// live in vr_brush_runtime.cpp.
#include "vr_brush_runtime.hpp"
#include "vr_engine_render.hpp"
#include "vr_alloccount.h"
#include "vr_api_runtime.h"
#include "vr_brush_view.hpp"
#include "vr_geomoddoors_frac.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "vr_brushes.hpp"
#include "vr_brush_materials.hpp"
#include "vr_brush_query_internal.hpp"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_trace_server.hpp"

#include "vr_box3d.hpp"
#include "vr_brushbake.hpp"
#include "vr_carveperf.hpp"
#include "vr_jobs.hpp" // (geomodperf2: the light laid out on the pool)
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "vr_files.hpp"
#include "vr_ledges.hpp"
#include "vr_mem.hpp"
#include "vr_nav.hpp"
#include "vr_geomod.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_api_fs.h"
#include "vr_api_progs.h"
#include "vr_api_proto.h"
#include "progdefs.h"
#include "q_gltypes.h"

#include <stdio.h>
#include <stdlib.h>
namespace qvr::brushes
{
using namespace detail;

namespace
{
// An edit undone by vr_brush_undo: a brush made (undone: removed), changed or removed (undone: back as it was before).
struct UndoStep
{
    enum class Kind : int
    {
        Made,
        Changed,
        Removed
    } kind{Kind::Made};
    int   id{0};
    Brush before;
};
constexpr za::SizeT undoDepth = 64;

struct Editor
{
    za::Vector<UndoStep> undo;           // oldest first, up to undoDepth
    bool                 undoing{false}; // (an undo's own edits not recorded)
    bool          sweep{false};      // a world began: its brush entities without a brush removed (a saved game's), once
    int           lastSpawned{0};    // vr_brush_spawn's last thing (vr_brush_ent last)
    TextureChoice consoleTexture;    // dedicated console only
    bool          loadedSave{false}; // this world is a saved game's (its brushes from it: no brush file loaded for it)
    int           roomFrame{-1};
    int           room{0};
    int           brushNames{0};
};
Editor registry;

// A saved game's brush lines, read before its load (VR_ReadSaveInfo) for after it (VR_OnLoadGame); the text a save
// writes (saveLines). The main thread's.
struct SaveState
{
    za::String pending; // the loading save's brushes' text (allToText's)
    bool       have{false};
    za::String lines; // saveLines' last
};
SaveState saveState;

// The steps of the brush that has id `id` now, newest first (an id is the first free one: a Removed step ends them,
// those before it are another brush's), each given to `fn`.
template <typename Fn>
void stepsOf(int id, Fn&& fn)
{
    for (za::SizeT i = registry.undo.size(); i > 0; --i)
    {
        UndoStep& s = registry.undo[i - 1];
        if (s.id != id)
        {
            continue;
        }
        if (s.kind == UndoStep::Kind::Removed)
        {
            return;
        }
        fn(i - 1);
    }
}

void recordUndo(UndoStep::Kind kind, int id, const Brush* before)
{
    if (registry.undoing)
    {
        return;
    }
    if (gameEditing())
    {
        // (a carve's: no step; a brush of the player's it takes goes with its steps, or they would undo whichever piece
        // gets its id next)
        if (kind == UndoStep::Kind::Removed)
        {
            stepsOf(id, [](za::SizeT i) { registry.undo.erase(registry.undo.begin() + static_cast<za::PtrDiffT>(i)); });
        }
        return;
    }
    if (registry.undo.size() >= undoDepth)
    {
        registry.undo.erase(registry.undo.begin());
    }
    UndoStep s;
    s.kind = kind;
    s.id   = id;
    if (before)
    {
        s.before = *before;
    }
    registry.undo.pushBack(ZA_MOVE(s));
}
constexpr int roomMargin = 128;
// geomodcap: the brush ids the models' lists have room for (each id its own model, `*qvrbrush/<id>`: a precache slot
// and a known model): theirs less the other models' and roomMargin; and as many as the server info's message has room
// for (a saved game's, a joining client's: every model's and sound's name in one reliable message, MAX_MSGLEN; a
// brush's name about nameBytes), less the other names and serverInfoMargin. Worked out once a host frame.
constexpr int nameBytes        = 16;
constexpr int serverInfoMargin = 16384;

[[nodiscard]] int modelRoom()
{
    if (registry.roomFrame == host_framecount)
    {
        return registry.room;
    }
    int other = 0, names = 0; // (the precache list's models that aren't brushes': the server's, else the client's)
    registry.brushNames = 0;
    for (int i = 1; i < MAX_MODELS; i++)
    {
        const char* name = sv.active ? sv.model_precache[i]
                                     : (brushview::current() ? brushview::current()->modelName(i) : nullptr);
        if (!name)
        {
            break;
        }
        const bool brush = isBrushName(name);
        other += brush ? 0 : 1;
        registry.brushNames += brush ? 1 : 0;
        // (a broken door's pieces' not counted: names that don't fit follow the message, VR_SendModelNames)
        names += brush || geomoddoors::frac::isModel(name) ? 0 : static_cast<int>(ZA_STRLEN(name)) + 1;
    }
    for (int i = 1; sv.active && i < MAX_SOUNDS && sv.sound_precache[i]; i++)
    {
        names += static_cast<int>(ZA_STRLEN(sv.sound_precache[i])) + 1;
    }
    const int message = (MAX_MSGLEN - serverInfoMargin - names) / nameBytes;
    int       known   = 0; // (the known models that aren't brushes')
    for (int i = 0; i < Mod_KnownCount(); i++)
    {
        const qmodel_t* m = Mod_KnownModel(i);
        known += m && m->name[0] && !isBrushName(m->name) ? 1 : 0;
    }
    registry.room = za::max(za::min(za::min(MAX_MODELS - 1 - other, Mod_KnownMax() - known) - roomMargin, message), 0);
    registry.roomFrame = host_framecount;
    return registry.room;
}

} // namespace
void reserveStats(ReserveStats& out)
{
    out           = {};
    out.maxSlots  = capacity();
    out.modelRoom = modelRoom();
    out.slotBytes = slotBytes(false);
    if (const auto* view = brushview::current())
        view->slots.stats(out);
}

namespace
{
// Whether two brushes' faces have the same texture alignment (their lightmaps' luxels in the same places).
[[nodiscard]] bool sameAlignment(const Brush& a, const Brush& b)
{
    if (a.faces.size() != b.faces.size())
    {
        return false;
    }
    for (za::SizeT i = 0; i < a.faces.size(); i++)
    {
        const Face& f = a.faces[i];
        const Face& g = b.faces[i];
        if (f.uAxis != g.uAxis || f.vAxis != g.vAxis || f.uOffset != g.uOffset || f.vOffset != g.vOffset ||
            f.scaleU != g.scaleU || f.scaleV != g.scaleV)
        {
            return false;
        }
    }
    return true;
}

// Whether two brushes have the same planes, in the same order (only their textures may differ).
[[nodiscard]] bool sameShape(const Brush& a, const Brush& b)
{
    if (a.faces.size() != b.faces.size())
    {
        return false;
    }
    for (za::SizeT i = 0; i < a.faces.size(); i++)
    {
        if (a.faces[i].normal != b.faces[i].normal || a.faces[i].dist != b.faces[i].dist)
        {
            return false;
        }
    }
    return true;
}

// The group's entity (made if it has none: SOLID_BSP at the origin) and model (`*qvrgroup/<k + 1>`, precached once).
void placeGroupEntity(Group& g, int k)
{
    const progs::ServerVm vm;
    if (!g.model)
    {
        char name[MAX_QPATH];
        q_snprintf(name, sizeof(name), "%s%d", groupPrefix, k + 1);
        int index = -1;
        for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
        {
            if (!ZA_STRCMP(sv.model_precache[i], name))
            {
                index = i;
                break;
            }
        }
        if (index < 0)
        {
            index = VR_LatePrecacheModel(Hunk_Strdup(name, "qvrgroup")); // (the list keeps the pointer)
            registry.brushNames++;
        }
        if (index <= 0 || !sv.models[index])
        {
            Con_Printf("brush: no model slot for %s\n", name);
            return;
        }
        g.model      = sv.models[index];
        g.modelIndex = index;
    }
    apply(g.model, g.built.get(), 0x7000 + k, MOD_BRUSH_RUNTIME_GROUP, k);
    if (auto* view = brushview::current())
        view->slots.bind(g);
    edict_t* ed = g.edict > 0 ? EDICT_NUM(g.edict) : nullptr;
    if (!ed || ed->free)
    {
        ed               = ED_Alloc();
        g.edict          = NUM_FOR_EDICT(ed);
        ed->v.classname  = PR_SetConstEngineString(className); // (geomodperf4: indexed under its text)
        ed->v.movetype   = MOVETYPE_PUSH;
        ed->v.takedamage = 0.f;
        VR_EdictIndex_Touch(ed);
    }
    const bool any   = !g.built->surfaces.empty();
    ed->v.solid      = any ? SOLID_BSP : SOLID_NOT;
    ed->v.model      = any ? PR_SetEngineString(sv.model_precache[g.modelIndex]) : 0;
    ed->v.modelindex = any ? static_cast<float>(g.modelIndex) : 0.f;
    VR_EdictIndex_FieldStored(ed, static_cast<int>(offsetof(entvars_t, modelindex) / 4));
    for (int i = 0; i < 3; i++)
    {
        ed->v.origin[i]   = 0.f;
        ed->v.mins[i]     = g.model->clipmins[i];
        ed->v.maxs[i]     = g.model->clipmaxs[i];
        ed->v.size[i]     = g.model->clipmaxs[i] - g.model->clipmins[i];
        ed->v.angles[i]   = 0.f;
        ed->v.velocity[i] = 0.f;
    }
    if (any)
    {
        SV_LinkEdict(ed, false);
    }
    else
    {
        SV_UnlinkEdict(ed);
    }
}

bool placeBrush(Entry& e, const char* name)
{
    const progs::ServerVm vm;
    int                   index = -1;
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        if (!ZA_STRCMP(sv.model_precache[i], name))
        {
            index = i;
            break;
        }
    }
    if (index < 0)
    {
        const int room = modelRoom(); // (geomodcap2: the brush names precached counted with it)
        if (registry.brushNames >= room)
        {
            Con_Printf("brush: not made: the models' lists have room for %d brush names\n", room);
            return false;
        }
        index = VR_LatePrecacheModel(Hunk_Strdup(name, "qvrbrush")); // (the list keeps the pointer; made by Mod_LoadModel)
        registry.brushNames++;
    }
    if (index <= 0 || !sv.models[index])
    {
        Con_Printf("brush: no model slot for %s\n", name);
        return false;
    }
    qmodel_t* mod = sv.models[index];
    if (e.model != mod)
    {
        e.model = mod;
        apply(mod, e.built.get(), e.brush.id, MOD_BRUSH_RUNTIME, e.brush.id);
    }
    e.modelIndex = index;
    edict_t* ed  = e.edict > 0 ? EDICT_NUM(e.edict) : nullptr;
    if (!ed || ed->free)
    {
        ed               = ED_Alloc();
        e.edict          = NUM_FOR_EDICT(ed);
        ed->v.classname  = PR_SetConstEngineString(className); // (geomodperf4: indexed under its text, not volatile)
        ed->v.solid      = SOLID_BSP;
        ed->v.movetype   = MOVETYPE_PUSH;
        ed->v.takedamage = 0.f;  // (DAMAGE_NO)
        VR_EdictIndex_Touch(ed); // (the edict index: a classname set in C)
    }
    // (hidden: no model, so never sent nor drawn, and not linked below: show() gives it both. Not solid either: a
    // force_retouch (a teleport, a player's spawn) links every entity, and a clip met a SOLID_BSP with no model: a
    // Host_Error, geomodsave)
    // (a ghost: a func_illusionary's carved piece, drawn and never solid: vr_geomod.hpp "Static brush entities")
    if (e.hidden || geomod::isGhostPiece(e.brush.group))
    {
        ed->v.solid = SOLID_NOT;
    }
    ed->v.model      = e.hidden ? 0 : PR_SetEngineString(sv.model_precache[index]);
    ed->v.modelindex = e.hidden ? 0.f : static_cast<float>(index);
    VR_EdictIndex_FieldStored(ed, static_cast<int>(offsetof(entvars_t, modelindex) / 4)); // (the edict index)
    for (int i = 0; i < 3; i++)
    {
        ed->v.origin[i] = e.built->origin[i];
        // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): mod: the brush's model, loaded before it spawns
        ed->v.mins[i]     = mod->clipmins[i];
        ed->v.maxs[i]     = mod->clipmaxs[i];
        ed->v.size[i]     = mod->clipmaxs[i] - mod->clipmins[i];
        ed->v.angles[i]   = 0.f;
        ed->v.velocity[i] = 0.f;
    }
    if (!e.hidden)
    {
        SV_LinkEdict(ed, false);
    }
    return true;
}

void freeEntity(int num)
{
    const progs::ServerVm vm;
    edict_t*              ed = EDICT_NUM(num);
    if (!ed->free)
        ED_Free(ed);
}

void made(const Brush& brush, const glm::vec3* mins, const glm::vec3* maxs)
{
    recordUndo(UndoStep::Kind::Made, brush.id, nullptr);
    nav::addBrushObstacle(brush, mins, maxs);
}

void removing(const Brush& brush)
{
    nav::removeBrushObstacle(brush.id);
    recordUndo(UndoStep::Kind::Removed, brush.id, &brush);
}

// ---------------------------------------------------------------------------------------------------------------------
// Commands.

} // namespace
namespace detail
{
[[nodiscard]] bool serverReady()
{
    if (!sv.active || !sv.worldmodel)
    {
        Con_Printf("brush: no local game\n");
        return false;
    }
    return true;
}
} // namespace detail
namespace
{

// A local command edits the same selection as its seat's tool panel.
TextureChoice& commandTexture()
{
    const int   seat = Cmd_LocalSeat();
    const auto* view = materialView();
    if (seat >= 0 && view)
        if (auto* choice = view->editorTexture(seat))
            return *choice;
    return registry.consoleTexture;
}

// vr_brush_box <x y z> <X Y Z> [texture]: a box from corner to corner.
void box_f()
{
    glm::dvec3 a, c;
    if (!parseVec(1, a) || !parseVec(4, c))
    {
        Con_Printf("usage: vr_brush_box <x y z> <X Y Z> [texture]\n");
        return;
    }
    if (!serverReady())
    {
        return;
    }
    const int id = create(box(glm::min(a, c), glm::max(a, c), Cmd_Argc() > 7 ? Cmd_Argv(7) : commandTexture().name()));
    if (id)
    {
        Con_Printf("brush: made %d (entity %d)\n", id, entityOf(id));
    }
}

// vr_brush_here [size] [height] [texture] [distance]: a box `size` wide (64) and `height` tall (size) on the floor
// ahead of the player, its middle `distance` away (half its size and 48 more).
void here_f()
{
    if (!serverReady())
    {
        return;
    }
    const double          size     = Cmd_Argc() > 1 ? za::max(Q_atof(Cmd_Argv(1)), 1.0f) : 64.0;
    const double          height   = Cmd_Argc() > 2 ? za::max(Q_atof(Cmd_Argv(2)), 1.0f) : size;
    const double          distance = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : size * 0.5 + 48.0;
    const progs::ServerVm vm;
    edict_t*              player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player)
    {
        Con_Printf("vr_brush_here: no player\n");
        return;
    }
    const double     yaw = glm::radians(static_cast<double>(player->v.angles[1]));
    const glm::dvec3 fwd{za::cos(yaw), za::sin(yaw), 0.0};
    glm::dvec3      centre = glm::dvec3{player->v.origin[0], player->v.origin[1], player->v.origin[2]} + fwd * distance;
    const glm::vec3 start{centre};
    const trace_t   tr  = worldtrace::serverLine(start, start - glm::vec3{0.f, 0.f, 512.f}, player);
    const double floorZ = tr.fraction < 1.f && tr.plane.normal[2] > 0.999f ? tr.plane.dist
                                                                           : tr.endpos[2]; // (the floor's plane: on it)
    centre.x            = za::round(centre.x / 8.0) * 8.0;
    centre.y            = za::round(centre.y / 8.0) * 8.0;
    const glm::dvec3 lo{centre.x - size * 0.5, centre.y - size * 0.5, za::round(floorZ)};
    const int        id = create(
        box(lo, lo + glm::dvec3{size, size, height}, Cmd_Argc() > 3 ? Cmd_Argv(3) : commandTexture().name()));
    if (id)
    {
        Con_Printf("brush: made %d (entity %d) at %.0f %.0f %.0f\n", id, entityOf(id), lo.x, lo.y, lo.z);
    }
}

// vr_brush_set <id> <x y z> <X Y Z>: its box (a box brush) changed.
void set_f()
{
    glm::dvec3 a, c;
    const int  id = idArg(1);
    if (!id || !parseVec(2, a) || !parseVec(5, c))
    {
        if (id)
        {
            Con_Printf("usage: vr_brush_set <id> <x y z> <X Y Z>\n");
        }
        return;
    }
    // (any shape: stretched from its bounds to these)
    Brush      b = *find(id);
    glm::dvec3 lo, hi;
    if (!bounds(b, lo, hi))
    {
        return;
    }
    scaleTo(b, lo, hi, glm::min(a, c), glm::max(a, c));
    if (change(id, b))
    {
        Con_Printf("brush: %d is %.0f %.0f %.0f .. %.0f %.0f %.0f\n", id, a.x, a.y, a.z, c.x, c.y, c.z);
    }
}

// vr_brush_move <id> <dx dy dz>
void move_f()
{
    glm::dvec3 d;
    const int  id = idArg(1);
    if (!id || !parseVec(2, d))
    {
        return;
    }
    Brush b = *find(id);
    translate(b, d);
    if (change(id, b))
    {
        Con_Printf("brush: %d moved %.0f %.0f %.0f\n", id, d.x, d.y, d.z);
    }
}

// vr_brush_texture <id> <texture> [face]: every face's (or one's) texture.
void texture_f()
{
    const int id = idArg(1);
    if (!id || Cmd_Argc() < 3)
    {
        return;
    }
    if (!usableTexture(worldTexture(Cmd_Argv(2))))
    {
        Con_Printf("brush: the map has no texture %s a brush can have\n", Cmd_Argv(2));
        return;
    }
    Brush     b    = *find(id);
    const int face = Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : -1;
    for (za::SizeT i = 0; i < b.faces.size(); i++)
    {
        if (face < 0 || face == static_cast<int>(i))
        {
            q_strlcpy(b.faces[i].texture, Cmd_Argv(2), sizeof(b.faces[i].texture));
        }
    }
    if (change(id, b))
    {
        Con_Printf("brush: %d textured %s\n", id, Cmd_Argv(2));
    }
}

// vr_brush_delete <id | all>
void delete_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "all"))
    {
        int n = 0;
        for (za::SizeT i = 0; i < liveBrushes.entries.size(); i++)
        {
            if (liveBrushes.entries[i] && remove(static_cast<int>(i) + 1))
            {
                n++;
            }
        }
        Con_Printf("brush: removed %d\n", n);
        return;
    }
    const int id = idArg(1);
    if (id && remove(id))
    {
        Con_Printf("brush: removed %d\n", id);
    }
}

// vr_brush_duplicate <id> <dx dy dz>
void duplicate_f()
{
    glm::dvec3 d;
    const int  id = idArg(1);
    if (!id || !parseVec(2, d))
    {
        return;
    }
    Brush b = *find(id);
    translate(b, d);
    const int made = create(b);
    if (made)
    {
        Con_Printf("brush: %d copied as %d (entity %d)\n", id, made, entityOf(made));
    }
}

void list_f()
{
    ReserveStats rs;
    reserveStats(rs);
    Con_Printf(
        "brushes: %d of %d (slots %d of %d at most, %.1f MB; models' room %d; grown %d times, %.0f ms; the last: "
        "rebuild %.1f, slots %.1f)\n",
        count(),
        capacity(),
        rs.slots,
        rs.maxSlots,
        static_cast<double>(rs.slots) * rs.slotBytes / 1048576.0,
        rs.modelRoom,
        rs.grown,
        rs.grownMs,
        rs.rebuildMs,
        rs.slotsMs);
    forEach([](const Brush& b)
    {
        glm::dvec3   lo, hi;
        const bool   ok   = bounds(b, lo, hi);
        const Entry* e    = entryOf(b.id);
        const auto*  view = brushview::current();
        const int marks = ok && view
                              ? view->surfaces.marks(b.id, glm::vec3{lo} - glm::vec3{2.f}, glm::vec3{hi} + glm::vec3{2.f})
                              : 0;
        Con_Printf("  %d: entity %d, group %x, rev %u, %d faces, %s, %.0f %.0f %.0f .. %.0f %.0f %.0f, %d decals%s\n",
                   b.id,
                   e ? e->edict : 0,
                   b.group,
                   b.rev,
                   static_cast<int>(b.faces.size()),
                   b.faces.empty() ? "-" : b.faces[0].texture,
                   lo.x,
                   lo.y,
                   lo.z,
                   hi.x,
                   hi.y,
                   hi.z,
                   marks,
                   ok ? "" : " (no volume)");
    });
}

// vr_brush_groups: the groups (geomodcap2) -- the pieces in them, the ones in none, the members not built in world
// space (their group would draw them off: geomodfix); each group's cell, members, command run, model and whether the
// client's entity draws it.
void groups_f()
{
    int all = 0, grouped = 0, loose = 0, offWorld = 0;
    // (questbugs) each kind's pieces, faces and triangles: world, bedrock, core, other
    int kindCount[4]{}, kindFaces[4]{}, kindTris[4]{};
    for (const auto& e : liveBrushes.entries)
    {
        if (!e)
        {
            continue;
        }
        ++all;
        grouped += e->group >= 0 ? 1 : 0;
        loose += e->group < 0 && groupable(e->brush) ? 1 : 0;
        offWorld += e->group >= 0 && e->built && !e->built->worldSpace ? 1 : 0;
        const int kind = e->brush.group == geomod::worldGroup     ? 0
                         : e->brush.group == geomod::bedrockGroup ? 1
                         : e->brush.group == geomod::coreGroup    ? 2
                                                                  : 3;
        ++kindCount[kind];
        if (e->built)
        {
            for (const msurface_t& s : e->built->surfaces)
            {
                ++kindFaces[kind];
                kindTris[kind] += za::max(s.numedges - 2, 0);
            }
        }
    }
    Con_Printf("brush groups: %d brushes, %d in groups, %d groupable in none, %d not in world space\n",
               all,
               grouped,
               loose,
               offWorld);
    Con_Printf("brush kinds: world %d (%d faces, %d tris), bedrock %d (%d, %d), core %d (%d, %d), other %d (%d, %d)\n",
               kindCount[0],
               kindFaces[0],
               kindTris[0],
               kindCount[1],
               kindFaces[1],
               kindTris[1],
               kindCount[2],
               kindFaces[2],
               kindTris[2],
               kindCount[3],
               kindFaces[3],
               kindTris[3]);
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "kinds"))
    {
        return;
    }
    for (za::SizeT k = 0; k < liveBrushes.groups.size(); k++)
    {
        const Group* g = liveBrushes.groups[k].get();
        if (!g)
        {
            continue;
        }
        const char* status = brushview::current() ? brushview::current()->modelStatus(g->edict, g->model) : "no client entity";
        Con_Printf("  group %d: cell %d %d %d, %d members (%d drawn), run %d+%d%s, %s %d surfaces, entity %d (%s)\n",
                   static_cast<int>(k),
                   g->cell.x,
                   g->cell.y,
                   g->cell.z,
                   static_cast<int>(g->members.size()),
                   static_cast<int>(g->parts.size()),
                   g->cmdFirst,
                   g->cmdCount,
                   g->cmdDirty ? " dirty" : "",
                   g->model ? g->model->name : "-",
                   g->model ? g->model->nummodelsurfaces : 0,
                   g->edict,
                   status);
    }
}

// vr_brush_text <id>: its .map text.
void text_f()
{
    const int id = idArg(1);
    if (!id)
    {
        return;
    }
    za::String text;
    toText(*find(id), text);
    Con_Printf("%s", text.cStr());
}

// vr_brush_spawn <classname> <x y z> [yaw] [drop] (tests): a thing made there by its spawn function (as the toolgun's
// Spawn tool: a monster on a box); "drop": a prop let fall from there (its bottom at z: a crate dropped onto a box).
void spawn_f()
{
    glm::dvec3 at;
    if (Cmd_Argc() < 5 || !parseVec(2, at))
    {
        Con_Printf("usage: vr_brush_spawn <classname> <x y z> [yaw]\n");
        return;
    }
    if (!serverReady())
    {
        return;
    }
    const float yaw = Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 0.f;
    edict_t*    e   = box3d::spawnClass(Cmd_Argv(1), glm::vec3{at}, glm::vec3{0.f, yaw, 0.f}, nullptr, nullptr, 0.f);
    if (e)
    {
        const progs::ServerVm vm;
        registry.lastSpawned = NUM_FOR_EDICT(e);
        Con_Printf("brush: spawned %d %s\n", registry.lastSpawned, Cmd_Argv(1));
        if (Cmd_Argc() > 6 && !q_strcasecmp(Cmd_Argv(6), "drop"))
        {
            // (a prop made there lies still, asleep, where its placing put it: held there awake, its bottom at z, it falls)
            Cbuf_InsertText(va("vr_physics_stack %d 1 %g %g %g\n", registry.lastSpawned, at.x, at.y, at.z));
        }
    }
}

// vr_brush_ent <entity> (tests): where it is, what it stands on (a brush's: its id) and whether it lives.
void ent_f()
{
    if (!serverReady() || Cmd_Argc() < 2)
    {
        return;
    }
    const progs::ServerVm vm;
    const int             num = !q_strcasecmp(Cmd_Argv(1), "last") ? registry.lastSpawned : Q_atoi(Cmd_Argv(1));
    if (num <= 0 || num >= qcvm->num_edicts)
    {
        Con_Printf("brush ent: no entity %d\n", num);
        return;
    }
    edict_t* e = EDICT_NUM(num);
    const int ground = (static_cast<int>(e->v.flags) & FL_ONGROUND) ? NUM_FOR_EDICT(PROG_TO_EDICT(e->v.groundentity)) : -1;
    Con_Printf("brush ent: %d %s at %.1f %.1f %.1f, %s, ground %d%s, health %.0f, enemy %d\n",
               num,
               e->free ? "(free)" : PR_GetString(e->v.classname),
               e->v.origin[0],
               e->v.origin[1],
               e->v.origin[2],
               (static_cast<int>(e->v.flags) & FL_ONGROUND) ? "on ground" : "in the air",
               ground,
               ground > 0 && ofEntity(ground) ? va(" (brush %d)", ofEntity(ground)) : "",
               e->v.health,
               e->v.enemy ? NUM_FOR_EDICT(PROG_TO_EDICT(e->v.enemy)) : 0);
}

void textures_f()
{
    Con_Printf("brush textures: %d (current %s)\n", textureCount(), commandTexture().name());
    if (!q_strcasecmp(Cmd_Argv(1), "summary"))
    {
        return;
    }
    for (int i = 0; i < textureCount(); i++)
    {
        const texture_t* t = textureAt(i);
        Con_Printf("  %d: %s %ux%u%s\n", i, t->name, t->width, t->height, t->type == TEXTYPE_CUTOUT ? " (fence)" : "");
    }
}

// vr_brush_shape <box | wedge | cylinder | pyramid> <x y z> <X Y Z> [sides] [up] [rise] [texture]: a shape filling the box
// from corner to corner; `up` and `rise` an axis with its way (z, -z, x, ...: the default z, the wedge rising along x).
[[nodiscard]] bool parseAxis(const char* s, int& axis, double& sign)
{
    sign         = s[0] == '-' ? -1.0 : 1.0;
    const char c = s[s[0] == '-' || s[0] == '+' ? 1 : 0];
    axis         = c == 'x' || c == 'X' ? 0 : c == 'y' || c == 'Y' ? 1 : c == 'z' || c == 'Z' ? 2 : -1;
    return axis >= 0;
}

void shape_f()
{
    glm::dvec3 a, c;
    if (Cmd_Argc() < 8 || !parseVec(2, a) || !parseVec(5, c))
    {
        Con_Printf(
            "usage: vr_brush_shape <box | wedge | cylinder | pyramid> <x y z> <X Y Z> [sides] [up] [rise] [texture]\n");
        return;
    }
    if (!serverReady())
    {
        return;
    }
    int    up = 2, rise = 0;
    double upSign = 1.0, riseSign = 1.0;
    if (Cmd_Argc() > 9 && !parseAxis(Cmd_Argv(9), up, upSign))
    {
        up = 2;
    }
    if (Cmd_Argc() > 10 && !parseAxis(Cmd_Argv(10), rise, riseSign))
    {
        rise = 0;
    }
    const Shape s     = shapeFromName(Cmd_Argv(1));
    const int   sides = Cmd_Argc() > 8 ? Q_atoi(Cmd_Argv(8)) : 8;
    const int   id    = create(
        shape(s,
              glm::min(a, c),
              glm::max(a, c),
              up,
              upSign,
              rise,
              riseSign,
              sides,
              Cmd_Argc() > 11 ? Cmd_Argv(11) : commandTexture().name()));
    if (id)
    {
        Con_Printf("brush: made %d, a %s of %d faces (entity %d)\n",
                   id,
                   shapeName(s),
                   static_cast<int>(find(id)->faces.size()),
                   entityOf(id));
    }
}

// vr_brush_rotate <id> <pitch yaw roll> [lock]: turned about its bounds' middle (lock 0: the textures stay the world's).
void rotate_f()
{
    glm::dvec3 ang;
    const int  id = idArg(1);
    if (!id || !parseVec(2, ang))
    {
        return;
    }
    Brush      b = *find(id);
    glm::dvec3 lo, hi;
    if (!bounds(b, lo, hi))
    {
        return;
    }
    const glm::dmat3 r = turnFromAngles(ang);
    rotate(b, r, glm::floor((lo + hi) * 0.5 + 0.5), Cmd_Argc() > 5 ? Q_atoi(Cmd_Argv(5)) != 0 : true);
    if (change(id, b))
    {
        glm::dvec3 l2, h2;
        (void)bounds(b, l2, h2);
        Con_Printf("brush: %d turned %.0f %.0f %.0f, %.1f %.1f %.1f .. %.1f %.1f %.1f\n",
                   id,
                   ang.x,
                   ang.y,
                   ang.z,
                   l2.x,
                   l2.y,
                   l2.z,
                   h2.x,
                   h2.y,
                   h2.z);
    }
}

void undo_f()
{
    if (serverReady())
    {
        (void)undo();
    }
}

// vr_brush_align <id> <face | all> <reset | shift du dv | scale su sv | turn degrees>: a face's texture alignment.
void align_f()
{
    const int id = idArg(1);
    if (!id || Cmd_Argc() < 4)
    {
        if (id)
        {
            Con_Printf("usage: vr_brush_align <id> <face | all> <reset | shift du dv | scale su sv | turn degrees>\n");
        }
        return;
    }
    Brush        b    = *find(id);
    const bool   all  = !q_strcasecmp(Cmd_Argv(2), "all");
    const int    face = all ? -1 : Q_atoi(Cmd_Argv(2));
    const char*  op   = Cmd_Argv(3);
    const double x = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 0.0, y = Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : x;
    for (za::SizeT i = 0; i < b.faces.size(); i++)
    {
        if (!all && face != static_cast<int>(i))
        {
            continue;
        }
        Face& f = b.faces[i];
        if (!q_strcasecmp(op, "reset"))
        {
            defaultAlignment(f);
        }
        else if (!q_strcasecmp(op, "shift"))
        {
            f.uOffset += x;
            f.vOffset += y;
        }
        else if (!q_strcasecmp(op, "scale") && x != 0.0 && y != 0.0)
        {
            f.scaleU = x;
            f.scaleV = y;
        }
        else if (!q_strcasecmp(op, "turn"))
        {
            // The axes turned about the face's normal (Valve 220's rotation: the number kept with them).
            const glm::dmat3 r = glm::mat3_cast(glm::angleAxis(glm::radians(x), f.normal));
            f.uAxis            = r * f.uAxis;
            f.vAxis            = r * f.vAxis;
            f.rotation         = za::remainder(f.rotation + x, 360.0);
        }
    }
    if (change(id, b))
    {
        Con_Printf("brush: %d aligned (%s %s)\n", id, Cmd_Argv(2), op);
    }
}

[[nodiscard]] za::String brushFile(const char* name); // (below)

// vr_brush_save [name]: this map's brushes to <game folder>/brushes/<map>[-name].brushes.
void save_f()
{
    if (!serverReady())
    {
        return;
    }
    const za::String path = brushFile(Cmd_Argc() > 1 ? Cmd_Argv(1) : "");
    za::String       text;
    allToText(text);
    (void)files::createDirectories(za::String{files::parentPath(path)}.cStr());
    if (!files::writeText(path.cStr(), text))
    {
        Con_Printf("brush: couldn't write %s\n", path.cStr());
        return;
    }
    Con_Printf("brush: %d brushes saved to %s\n", count(), path.cStr());
}

// vr_brush_load [name] [add]: the brushes of <game folder>/brushes/<map>[-name].brushes made (the map's removed first,
// unless "add").
void load_f()
{
    if (!serverReady())
    {
        return;
    }
    const char*      name = Cmd_Argc() > 1 && q_strcasecmp(Cmd_Argv(1), "add") ? Cmd_Argv(1) : "";
    const bool       add  = !q_strcasecmp(Cmd_Argv(Cmd_Argc() - 1), "add");
    const za::String path = brushFile(name);
    za::String       text, warning;
    if (!files::readText(path.cStr(), text))
    {
        Con_Printf("brush: no brush file %s\n", path.cStr());
        return;
    }
    const int made = fromAllText(text, !add, warning);
    Con_Printf("brush: %d brushes made from %s%s%s\n", made, path.cStr(), warning.empty() ? "" : ": ", warning.cStr());
}

// vr_brush_bake_write <name> [fake <level>] (tests): the full bake's input without light: this map with its brushes
// as submodels, solid (func_wall entities), their notes in its entities, each face lit `level` if given (the light read
// back without light.exe), written to <game folder>/maps/<name>.bsp. `map <name>` loads it.
void bakeWrite_f()
{
    if (!serverReady() || Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_brush_bake_write <name> [fake <level>]\n");
        return;
    }
    const char* name = Cmd_Argv(1);
    for (const char* p = name; *p; ++p)
    {
        if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == '_' || *p == '-'))
        {
            Con_Printf("brush: invalid output map name\n");
            return;
        }
    }
    if (!name[0] || !q_strcasecmp(name, sv.name) || COM_FileExists(va("maps/%s.bsp", name), nullptr))
    {
        Con_Printf("brush: output must be a new map; existing maps are never overwritten\n");
        return;
    }
    unsigned int pathId = 0;
    byte*        data   = COM_LoadMallocFile(va("maps/%s.bsp", sv.name), &pathId);
    if (!data)
    {
        Con_Printf("brush: maps/%s.bsp can't be read\n", sv.name);
        return;
    }
    brushbake::Options o;
    o.classname      = "func_wall";
    o.entitiesIn     = true;
    o.sourceEntities = sv.worldmodel ? sv.worldmodel->entities : nullptr;
    o.fakeLight = Cmd_Argc() > 3 && !q_strcasecmp(Cmd_Argv(2), "fake") ? za::clamp(Q_atoi(Cmd_Argv(3)), 0, 255) : -1;
    za::Vector<unsigned char> out;
    za::String                entities, notes, error;
    const bool ok = brushbake::augment(data, static_cast<za::SizeT>(com_filesize), out, entities, notes, error, o);
    VR_HeapFree(data);
    if (!ok)
    {
        Con_Printf("brush: not written: %s\n", error.cStr());
        return;
    }
    const za::String path{va("%s/maps/%s.bsp", com_gamedir, Cmd_Argv(1))};
    if (!files::writeBytes(path.cStr(), out.data(), out.size()))
    {
        Con_Printf("brush: can't write %s\n", path.cStr());
        return;
    }
    VR_FileCacheForget();
    Con_Printf("brush: %s written (%d brushes as submodels, %d bytes)\n", path.cStr(), count(), static_cast<int>(out.size()));
}

// vr_brush_texture_set <name>: the texture new brushes get.
void textureSet_f()
{
    auto& choice = commandTexture();
    if (Cmd_Argc() >= 2)
        choice.select(Cmd_Argv(1));
    Con_Printf("brush: new brushes get %s\n", choice.name());
}

} // namespace

bool undo()
{
    if (registry.undo.empty())
    {
        Con_Printf("brush: nothing to undo\n");
        return false;
    }
    const UndoStep s = registry.undo.back();
    registry.undo.popBack();
    registry.undoing = true;
    bool ok          = false;
    switch (s.kind)
    {
        case UndoStep::Kind::Made:
            ok = remove(s.id);
            Con_Printf("brush: undone: %d made%s\n", s.id, ok ? " (removed)" : " (already gone)");
            break;
        case UndoStep::Kind::Changed:
            ok = change(s.id, s.before);
            Con_Printf("brush: undone: %d changed%s\n", s.id, ok ? " (as it was)" : " (gone)");
            break;
        case UndoStep::Kind::Removed:
        {
            const int id = create(s.before, s.id);
            ok           = id != 0;
            if (ok && id != s.id)
            {
                // (its id taken since, by a carve's piece: its earlier steps are the new one's)
                stepsOf(s.id, [id](za::SizeT i) { registry.undo[i].id = id; });
            }
            Con_Printf("brush: undone: %d removed (back as %d)\n", s.id, id);
            break;
        }
    }
    registry.undoing = false;
    return ok;
}

bool change(int id, const Brush& b)
{
    QVR_CARVE_PERF(Create);
    Entry* e = entryOf(id);
    if (!e)
    {
        return false;
    }
    if (const char* why = invalid(b))
    {
        Con_Printf("brush: %d not changed: %s\n", id, why);
        return false;
    }
    const za::U32 rev     = e->brush.rev;
    const bool    painted = e->built && !e->built->surfaces.empty() && sameShape(e->brush, b);
    const bool    aligned = sameAlignment(e->brush, b);
    recordUndo(UndoStep::Kind::Changed, id, &e->brush);
    e->brush     = b;
    e->brush.id  = id;
    e->brush.rev = rev + 1;
    nav::addBrushObstacle(e->brush); // (M3: the footprint follows the change; the old mark's tiles dirty with it)
    rebuild(*e, false, painted);
    if (painted && !aligned)
    {
        // (its textures moved on its faces: its luxels with them; its shadows on others the same)
        e->lightReady = false;
        e->baked      = false;
        e->lightSerial++;
        if (const auto* view = brushview::current())
            view->cancel(id);
    }
    return placeEntity(*e);
}

void show(int id)
{
    Entry* e = entryOf(id);
    if (!e || !e->hidden)
    {
        return;
    }
    e->hidden = false;
    if (e->own) // (geomodcap2: a world piece: into its group's model now)
    {
        (void)placeEntity(*e);
        return;
    }
    if (!sv.active || e->edict <= 0 || e->modelIndex <= 0 || !sv.model_precache[e->modelIndex])
    {
        (void)placeEntity(*e);
        return;
    }
    const progs::ServerVm vm;
    edict_t*              ed = EDICT_NUM(e->edict);
    if (ed->free)
    {
        (void)placeEntity(*e);
        return;
    }
    ed->v.solid      = geomod::isGhostPiece(e->brush.group) ? SOLID_NOT : SOLID_BSP;
    ed->v.model      = PR_SetEngineString(sv.model_precache[e->modelIndex]);
    ed->v.modelindex = static_cast<float>(e->modelIndex);
    VR_EdictIndex_FieldStored(ed, static_cast<int>(offsetof(entvars_t, modelindex) / 4)); // (the edict index)
    SV_LinkEdict(ed, false);
}

// ---------------------------------------------------------------------------------------------------------------------
// Keeping them.

namespace
{

// The map's shape (its planes: a relit copy has the same), as a brush file names it.
[[nodiscard]] unsigned mapHash()
{
    unsigned        h = 2166136261u;
    const qmodel_t* w = sv.worldmodel;
    if (!w || !w->planes)
    {
        return 0u;
    }
    const unsigned char* bytes = nullptr;
    for (za::SizeT i = 0; i < static_cast<za::SizeT>(w->numplanes); i++)
    {
        const mplane_t& p    = w->planes[i];
        const float     v[4] = {p.normal[0], p.normal[1], p.normal[2], p.dist};
        bytes                = reinterpret_cast<const unsigned char*>(v);
        // NOLINTNEXTLINE(bugprone-sizeof-expression): hashes the array's bytes
        for (za::SizeT k = 0; k < sizeof(v); k++)
        {
            // NOLINTNEXTLINE(clang-analyzer-core.UndefinedBinaryOperatorResult): hashes bytes the caller filled
            h = (h ^ bytes[k]) * 16777619u;
        }
    }
    return h;
}

// The brushes in a text: each "{ ... }" with the lines before it (its header) since the last.
bool parseAll(za::StringView text, za::Vector<Brush>& out, za::String& error)
{
    out.clear();
    za::SizeT start = 0, at = 0;
    while (at < text.size())
    {
        za::SizeT end = at;
        while (end < text.size() && text[end] != '\n')
        {
            end++;
        }
        // (a line that is "}" alone, spaces aside, ends a brush)
        za::SizeT a = at, z = end;
        while (a < z && (text[a] == ' ' || text[a] == '\t' || text[a] == '\r'))
        {
            a++;
        }
        while (z > a && (text[z - 1] == ' ' || text[z - 1] == '\t' || text[z - 1] == '\r'))
        {
            z--;
        }
        if (z - a == 1 && text[a] == '}')
        {
            Brush      b;
            za::String why;
            if (!fromText(za::StringView{text.data() + start, end - start}, b, why))
            {
                error = va("brush %d: %s", static_cast<int>(out.size()) + 1, why.cStr());
                return false;
            }
            out.pushBack(ZA_MOVE(b));
            start = end + 1;
        }
        at = end + 1;
    }
    return true;
}

// The brush file's path for `name` (empty: the map's own): <game folder>/brushes/<map>[-name].brushes.
[[nodiscard]] za::String brushFile(const char* name)
{
    if (name && name[0] == '@')
    {
        return za::String{va("%s/brushes/%s.brushes", com_gamedir, name + 1)}; // (another map's: @<map>[-name])
    }
    return za::String{va("%s/brushes/%s%s%s.brushes", com_gamedir, sv.name, name && name[0] ? "-" : "", name ? name : "")};
}

} // namespace

void allToText(za::String& out)
{
    out.clear();
    out += va("// qvrbrushes 1 map %s bsp %08x\n", sv.name, mapHash());
    za::String one;
    for (const auto& e : liveBrushes.entries)
    {
        if (e && !e->hidden) // (a crater's pieces not shown yet: its box is not saved either)
        {
            toText(e->brush, one);
            out += one;
        }
    }
}

int fromAllText(za::StringView text, bool replace, za::String& warning)
{
    warning.clear();
    za::Vector<Brush> list;
    za::String        error;
    if (!parseAll(text, list, error))
    {
        warning = error;
        return 0;
    }
    char             map[64] = "";
    unsigned         hash    = 0;
    const za::String copy{text.data(), text.size()};
    const char*      header = ZA_STRSTR(copy.cStr(), "// qvrbrushes ");
    if (header && sscanf(header, "// qvrbrushes %*d map %63s bsp %x", map, &hash) == 2 &&
        (q_strcasecmp(map, sv.name) || hash != mapHash()))
    {
        warning = va("made for %s (bsp %08x), this is %s (bsp %08x)", map, hash, sv.name, mapHash());
    }
    if (replace)
    {
        for (za::SizeT i = 0; i < liveBrushes.entries.size(); i++)
        {
            if (liveBrushes.entries[i])
            {
                remove(static_cast<int>(i) + 1);
            }
        }
    }
    int made = 0;
    for (const Brush& b : list)
    {
        made += create(b, b.id) ? 1 : 0;
    }
    return made;
}

const char* saveLines()
{
    SaveState& s = saveState;
    s.lines.clear();
    if (!count())
    {
        return "";
    }
    za::String all;
    allToText(all);
    za::SizeT at = 0;
    while (at < all.size())
    {
        za::SizeT end = at;
        while (end < all.size() && all[end] != '\n')
        {
            end++;
        }
        s.lines += "// qvrb ";
        s.lines += za::StringView{all.data() + at, end - at};
        s.lines += '\n';
        at = end + 1;
    }
    return s.lines.cStr();
}

void readSaveLines(const char* saveText)
{
    SaveState& s = saveState;
    s.pending.clear();
    s.have = false;
    for (const char* p = saveText ? ZA_STRSTR(saveText, "\n// qvrb ") : nullptr; p; p = ZA_STRSTR(p + 1, "\n// qvrb "))
    {
        const char*     line = p + 9;
        const za::SizeT n    = ZA_STRCSPN(line, "\r\n");
        s.pending += za::StringView{line, n};
        s.pending += '\n';
        s.have = true;
    }
}

void restoreAfterLoad()
{
    SaveState& s        = saveState;
    registry.loadedSave = true;
    if (!s.have)
    {
        return;
    }
    s.have = false;
    za::Vector<Brush> list;
    za::String        error;
    if (!parseAll(s.pending, list, error))
    {
        Con_Printf("brush: the saved game's brushes can't be read (%s)\n", error.cStr());
        return;
    }
    const progs::ServerVm vm;
    // geomodcap2: the saved groups' entities let go (the groups are made again from their pieces below; an older
    // save's world pieces' own entities are let go as their pieces are made: placePiece)
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* ed = EDICT_NUM(i);
        if (!ed->free && !ZA_STRCMP(PR_GetString(ed->v.classname), className) &&
            !ZA_STRNCMP(PR_GetString(ed->v.model), groupPrefix, ZA_STRLEN(groupPrefix)) && !ofEntity(i))
        {
            ED_Free(ed);
        }
    }
    const GroupBatch batch;
    registry.undoing = true;
    int made         = 0;
    for (const Brush& b : list)
    {
        // Its entity: the one whose model is its own.
        char name[MAX_QPATH];
        q_snprintf(name, sizeof(name), "%s%d", modelPrefix, b.id);
        int num = 0;
        for (int i = 1; i < qcvm->num_edicts && !num; i++)
        {
            edict_t* ed = EDICT_NUM(i);
            if (!ed->free && !ZA_STRCMP(PR_GetString(ed->v.classname), className) &&
                !ZA_STRCMP(PR_GetString(ed->v.model), name) && !ofEntity(i))
            {
                num = i;
            }
        }
        made += installBrush(b, b.id, false, num) ? 1 : 0;
    }
    registry.undoing = false;
    s.pending.clear();
    Con_Printf("brush: %d brushes of the saved game made again\n", made);
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): the boxes made in the game, the map's.
void resetServerWorld()
{
    reset();
    registry.undo.clear();
    registry.roomFrame  = -1;
    registry.brushNames = 0;
    registry.sweep      = true;
    registry.loadedSave = false;
}
mem::Reset serverWorldReset{"brushes", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &resetServerWorld};
} // namespace

void edictFreed(int num)
{
    for (za::SizeT k = 0; k < liveBrushes.groups.size(); k++) // (geomodcap2: a group's: made again at the next sync)
    {
        Group* g = liveBrushes.groups[k].get();
        if (g && g->edict == num && num > 0)
        {
            g->edict     = 0;
            g->hullDirty = true;
            return;
        }
    }
    const int id = ofEntity(num);
    if (!id)
    {
        return;
    }
    Entry* e = entryOf(id);
    e->edict = 0; // (being freed: not again)
    remove(id);
}

void updateWorld()
{
    if (registry.sweep && sv.active && sv.state == ss_active)
    {
        registry.sweep = false;
        const progs::ServerVm vm;
        int                   strays = 0;
        progs::forEachEdict(svs.maxclients + 1,
                            [&](edict_t* ed)
        {
            if (!ZA_STRCMP(PR_GetString(ed->v.classname), className) && !ofEntity(NUM_FOR_EDICT(ed)))
            {
                ED_Free(ed);
                strays++;
            }
        });
        if (strays)
        {
            Con_Printf("brush: %d brush entities without their brush left out (a save of a build that didn't keep them)\n",
                       strays);
        }
        // A new map (not a saved game's): its brush file's brushes, if it has one and vr_brush_autoload is on.
        if (!registry.loadedSave && vr_brush_autoload.value != 0.f && files::exists(brushFile("").cStr()))
        {
            za::String text, warning;
            if (files::readText(brushFile("").cStr(), text))
            {
                registry.undoing = true;
                const int made   = fromAllText(text, false, warning);
                registry.undoing = false;
                Con_Printf("brush: %d brushes made from %s%s%s\n",
                           made,
                           brushFile("").cStr(),
                           warning.empty() ? "" : ": ",
                           warning.cStr());
            }
        }
    }
    prepareGroups(); // (geomodcap2: a group whose entity something freed: made again)
}

void registerCommands()
{
    attachAuthority({placeGroupEntity, placeBrush, freeEntity, made, removing});
    Cmd_AddCommand("vr_brush_box", box_f);
    Cmd_AddCommand("vr_brush_here", here_f);
    Cmd_AddCommand("vr_brush_set", set_f);
    Cmd_AddCommand("vr_brush_move", move_f);
    Cmd_AddCommand("vr_brush_texture", texture_f);
    Cmd_AddCommand("vr_brush_texture_set", textureSet_f);
    Cmd_AddCommand("vr_brush_delete", delete_f);
    Cmd_AddCommand("vr_brush_duplicate", duplicate_f);
    Cmd_AddCommand("vr_brush_list", list_f);
    Cmd_AddCommand("vr_brush_groups", groups_f);
    Cmd_AddCommand("vr_brush_text", text_f);
    Cmd_AddCommand("vr_brush_textures", textures_f);
    registerDiagCommands(); // vr_brush_selftest, vr_brush_trace (vr_brushes_diag.cpp)
    Cmd_AddCommand("vr_brush_spawn", spawn_f);
    Cmd_AddCommand("vr_brush_ent", ent_f);
    Cmd_AddCommand("vr_brush_shape", shape_f);
    Cmd_AddCommand("vr_brush_rotate", rotate_f);
    Cmd_AddCommand("vr_brush_undo", undo_f);
    Cmd_AddCommand("vr_brush_align", align_f);
    Cmd_AddCommand("vr_brush_save", save_f);
    Cmd_AddCommand("vr_brush_load", load_f);
    Cmd_AddCommand("vr_brush_bake_write", bakeWrite_f);
}

} // namespace qvr::brushes
extern "C" const char* VR_SaveBrushLines(void)
{
    return qvr::geomod::saveLines(qvr::brushes::saveLines()); // (and the carved world's boxes after them: vr_geomod.cpp)
}
