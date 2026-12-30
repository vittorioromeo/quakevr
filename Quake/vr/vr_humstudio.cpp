// vr_humstudio.cpp -- the Texture Studio (Debug > Tools > Texture Studio; vr_humlook.hpp): the armed humanoids'
// recolours edited live. His words (2026-11-21): "An in-game tool to tweak the recoloring and masks would also be
// good". The page picks a row of the table (type, weapon category, part); its sliders (vr_humstudio_*) are laid into
// the table as they move and the row of humanoids lined up ahead (Line Up: QC VR_HUM_LineupKind, one per category)
// shows them at once. The masks: each palette row of the skin edited counted as clothes, pack or none (the kind's rows,
// or the skin's own), and texels painted by hand where you point at an armed humanoid (VR: either hand's ray, its
// trigger paints, its grip erases, B/Y undoes; flat: the view's centre, attack paints) -- the same strokes in both,
// only the ray differs. Undo, the masks shown (overlay), Save writes humlook.txt and humlook_masks.txt.

#include "vr_studio_world.hpp"
#include "vr_humstudio_lineup.hpp"
#include "vr_svstatus.hpp"
#include "vr_seat_observations.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "keys_seat.h"
#include <stdlib.h>
#include "vr_humlook.hpp"

#include "vr_api_client.h"
#include "cvars/vr_cvars_humstudio.hpp"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "edict.h"
#include "console.h"
#include "screen.h"
#include "draw.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "keys.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_avatar.hpp"
#include "vr_gfx.hpp"
#include "vr_hands.hpp"
#include "vr_hitmodel.hpp"
#include "vr_hue.hpp"
#include "vr_main.hpp"
#include "vr_modelcollide.hpp"
#include "vr_posing.hpp"
#include "vr_ragdoll.hpp"
#include "vr_region_shared.h"
#include "vr_rig2.hpp"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "vr_cvars_util.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>

#include <cstdio>

namespace qvr::humlook
{
namespace
{
constexpr int         undoMax         = 24;
constexpr const char* rowClassNames[] = {"None", "Clothes", "Pack"};

// An undo step: the rows edited (a key's or a skin's own) and a skin's painted texels, as they were.
struct UndoStep
{
    int                       skin{-1}; // its index in allSkins() (-1: a key's rows only)
    int                       key{0};
    bool                      ownRows{false};
    unsigned char             rows[16]{};
    za::Vector<unsigned char> paint;
};

// An armed humanoid's (or a pack's) model as drawn this frame: its triangles in the world, three corners each, in its
// .mdl's order (`hdr`: their skin coordinates), and its mask.
struct Drawn
{
    int                   num{0};
    Skin*                 skin{nullptr};
    const aliashdr_t*     hdr{nullptr};
    const qmodel_t*       model{nullptr}; // the entity's model as drawn (its rig: the triangles' body parts)
    za::Vector<glm::vec3> tris;
    za::Vector<glm::vec2> st; // its corners' skin coordinates in its mask's texels (empty: the .mdl's, stAt): a player body's
};

// What the ray met: the skin, the entity, the triangle (its index), the skin coordinates and texel there, the point.
struct Hit
{
    Skin*     skin{nullptr};
    int       num{0};
    int       tri{-1};
    float     s{0.f}, t{0.f};
    int       texel{0};
    glm::vec3 point{0.f};
};

// vr_humstudio_picktest's state: the kinds lined up in turn, each tested once drawn.
struct PickTest
{
    bool           on{false};
    int            kind{0};     // the kind lined up now
    int            lastKind{3}; // the last tested
    int            frames{0};   // frames waited for the row to be drawn
    int            settled{0};  // ... and since all of it was
    testkit::Tally tally;
    int            skipped{0};
};

struct Studio
{
    int   sel[3]{-1, -1, -1}; // the row whose values the sliders show (kind, category, part)
    float vals[6]{};          // the sliders as last laid into the table
    int   skin{-1};           // the skin edited (its index in allSkins(); the last painted, else the first of its key)
    int   stroke{0};          // 1 painting, -1 erasing, 0 none
    int   strokeHand{1};
    bool  strokeUndone{false};
    bool  unsaved{false};
    za::Vector<UndoStep>      undo;
    Drawn                     hit, cand;   // the ray's model (the brush's footprint reads it), and the one being tested
    za::Vector<int>           brushTexels; // the brush's texels now (the cursor's)
    za::Vector<unsigned char> mark;        // (footprint's: a texel taken already)
    int                       cursorSkin{-1}; // the skin showing the cursor (its index in allSkins(); -1 none)
    float                     turn{0.f};      // vr_humstudio_turn as last laid on the lineup
    PickTest                  pick;
    gfx::Picture              pictures[numKeys]; // each key's skin view
    za::Vector<unsigned char> rgba;              // (the skin view's pixels)
};
// seat-shared: the Texture Studio, one editor (seat 1's mouse and headset)
Studio st;
// seat-shared: with st
char statusText[256];
// seat-shared: with st
char rowText[96];

cvar_t* const valueCvars[6] =
    {&vr_humstudio_r, &vr_humstudio_g, &vr_humstudio_b, &vr_humstudio_strength, &vr_humstudio_light, &vr_humstudio_tint};

// clothhue2: the lineup of player bodies (Type: Player Body): Quake VR's body in its own (only) pose, its clothes in a
// colour each (the first the Player Effects Colour, live: the studio's preview; then red, blue, green, yellow), drawn
// as the frame's extra entities (studioAddEntities), fixed where they were lined up, facing you.
constexpr int   bodyFigures           = 5;
constexpr float bodyHues[bodyFigures] = {-1.f, 0.f, 240.f, 120.f, 60.f}; // (-1: yours)
constexpr float bodySpacing           = 40.f;                            // units between them
constexpr float bodyAhead             = 96.f;                            // ... and ahead of you
struct BodyLineup
{
    bool      on{false};
    entity_t  ent[bodyFigures]{};
    qmodel_t* world{nullptr}; // (the map they were lined up in)
    int       drawnFrame{-10};
    glm::vec3 centre{0.f};
    float     yaw{0.f}; // (facing: towards where you stood)
};
// seat-shared: the studio's one lineup of player bodies (with st)
BodyLineup bodies;

// Preserve the studio's existing player selection (6). The new entry 7 edits armed rig 6.
[[nodiscard]] int studioKind(int choice)
{
    return choice == 6 ? kindPlayer : choice == 7 ? 6 : choice;
}

[[nodiscard]] int selKind()
{
    return studioKind(za::clamp(static_cast<int>(vr_humstudio_kind.value), 0, kindPlayer));
}
[[nodiscard]] int selCat()
{
    return za::clamp(static_cast<int>(vr_humstudio_cat.value), 1, maxCategories - 1);
}
[[nodiscard]] int selPart()
{
    return selKind() != kindPlayer && vr_humstudio_part.value > 0.5f ? 1 : 0; // (a player body: its clothes alone)
}
[[nodiscard]] int selKey()
{
    return selKind() == kindPlayer ? keyPlayer : selPart() ? keyPack : selKind();
}
[[nodiscard]] int bodySkin()
{
    return za::clamp(static_cast<int>(vr_humstudio_bodyskin.value), 0, 3);
}

// The skin edited: the last painted if it is of the key picked, else the first read of that key (nullptr: none drawn
// yet). The player body's: the skin picked (Body Skin), seeded from its generated mask (its rows; nothing painted yet).
[[nodiscard]] Skin* editedSkin()
{
    if (selKey() == keyPlayer)
    {
        Skin* s = playerSkin(bodySkin());
        st.skin = s ? static_cast<int>(s - allSkins().data()) : -1;
        return s;
    }
    za::Vector<Skin>& skins = allSkins();
    if (st.skin >= 0 && st.skin < static_cast<int>(skins.size()) &&
        skins[static_cast<za::SizeT>(st.skin)].key == selKey() && !skins[static_cast<za::SizeT>(st.skin)].texels.empty())
    {
        return &skins[static_cast<za::SizeT>(st.skin)];
    }
    for (za::SizeT i = 0; i < skins.size(); i++)
    {
        if (skins[i].key == selKey() && !skins[i].texels.empty())
        {
            st.skin = static_cast<int>(i);
            return &skins[i];
        }
    }
    return nullptr;
}

void markKeyDirty(int key)
{
    for (Skin& s : allSkins())
    {
        s.dirty = s.dirty || s.key == key;
    }
}

void pushUndo(Skin* s, int key)
{
    UndoStep u;
    u.key = key;
    if (s)
    {
        u.skin    = static_cast<int>(s - allSkins().data());
        u.ownRows = s->ownRows;
        ZA_MEMCPY(u.rows, s->ownRows ? s->rows : keyRows(key), sizeof(u.rows));
        u.paint = s->paint;
    }
    else
    {
        ZA_MEMCPY(u.rows, keyRows(key), sizeof(u.rows));
    }
    if (static_cast<int>(st.undo.size()) >= undoMax)
    {
        st.undo.erase(st.undo.begin());
    }
    st.undo.pushBack(static_cast<UndoStep&&>(u));
    st.unsaved = true;
}

void undo_f()
{
    if (st.undo.empty())
    {
        Con_Printf("humstudio: nothing to undo\n");
        return;
    }
    UndoStep u = static_cast<UndoStep&&>(st.undo.back());
    st.undo.popBack();
    za::Vector<Skin>& skins = allSkins();
    Skin* s = u.skin >= 0 && u.skin < static_cast<int>(skins.size()) ? &skins[static_cast<za::SizeT>(u.skin)] : nullptr;
    if (s)
    {
        s->ownRows = u.ownRows;
        ZA_MEMCPY(s->ownRows ? s->rows : keyRows(u.key), u.rows, sizeof(u.rows));
        s->paint = static_cast<za::Vector<unsigned char>&&>(u.paint);
        s->dirty = true;
    }
    else
    {
        ZA_MEMCPY(keyRows(u.key), u.rows, sizeof(u.rows));
    }
    markKeyDirty(u.key);
    Con_Printf("humstudio: undone (%d left)\n", static_cast<int>(st.undo.size()));
}

// The sliders against the table: a new row picked shows its values; a slider moved is laid into the row (set).
void syncSliders()
{
    const int sel[3] = {selKind(), selCat(), selPart()};
    if (sel[0] == kindPlayer)
    {
        return; // (a player body has no table row: its colour is the player's)
    }
    Spec* s = spec(sel[0], sel[1], sel[2]);
    if (!s)
    {
        return;
    }
    if (ZA_MEMCMP(sel, st.sel, sizeof(sel)) != 0)
    {
        ZA_MEMCPY(st.sel, sel, sizeof(sel));
        const Spec  shown = s->set ? *s : Spec{};
        const float v[6]  = {shown.rgb[0], shown.rgb[1], shown.rgb[2], shown.strength, shown.light, shown.tint};
        for (int i = 0; i < 6; i++)
        {
            Cvar_SetValueQuick(valueCvars[i], v[i]);
            st.vals[i] = valueCvars[i]->value;
        }
        return;
    }
    if (cvars::slidersReset(valueCvars, st.vals, 6))
    {
        // (the row's values shown again. Laid in, the defaults' strength 0 undyed the row picked: the grunt's explosive
        // clothes)
        st.sel[0] = -1;
        return;
    }
    bool moved = false;
    for (int i = 0; i < 6; i++)
    {
        moved      = moved || valueCvars[i]->value != st.vals[i];
        st.vals[i] = valueCvars[i]->value;
    }
    if (moved)
    {
        s->set = true;
        for (int i = 0; i < 3; i++)
        {
            s->rgb[i] = za::clamp(st.vals[i], 0.f, 1.f);
        }
        s->strength = za::clamp(st.vals[3], 0.f, 1.f);
        s->light    = za::clamp(st.vals[4], 0.f, 4.f);
        s->tint     = za::clamp(st.vals[5], 0.f, 1.f);
        st.unsaved  = true;
    }
}

// The ray painting: VR the hand's aim, flat the view's centre (the crosshair).
[[nodiscard]] bool aimRay(int hand, glm::vec3& from, glm::vec3& dir)
{
    if (vrActive() && hand < 2) // (2: the view's centre in the headset too: vr_humstudio_stroke's tests)
    {
        const hands::State& s = hands::current();
        if (!s.valid)
        {
            return false;
        }
        const int h = za::clamp(hand, 0, 1);
        from        = s.pos[h];
        dir         = hands::forward(s.aimRot[h]);
        return true;
    }
    vec3_t f, r, u;
    AngleVectors(r_refdef.viewangles, f, r, u);
    from = glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    dir  = glm::vec3{f[0], f[1], f[2]};
    return true;
}

// What the ray paints on (vr_humstudio_target): 1 bodies, 2 packs, 3 either; 0 the part picked's (clothes: the bodies,
// the packs passed through: a pack never takes a stroke meant for its wearer's head or back).
[[nodiscard]] int targetMode()
{
    const int t = za::clamp(static_cast<int>(vr_humstudio_target.value), 0, 3);
    return t != 0 ? t : selPart() ? 2 : 1;
}

// `num`'s model as drawn this frame, if it is an armed humanoid (or its pack) the ray may paint on (`mode`:
// targetMode's): its triangles in the world (modelcollide::drawnTriangles: a live one's on its authored rig as its arms
// are solved, a ragdoll's as its parts carry it, else its frames' lerp), its .mdl's (their skin coordinates, in the
// same order) and its mask. False: none such.
// clothhue2: a negative `num` is the lineup's player body -1 - num: its triangles skinned as the renderer does with the
// model's own pose (no bones given: VR_AliasBonePoses has none for it), turned by its yaw; its corners' skin coordinates
// (the MD5's, 0..1 of its 512 x 2048 image) in its mask's texels (256 x 1024: a texel's middle at whole numbers).
bool bodyDrawnOf(int i, Drawn& d)
{
    const entity_t& e    = bodies.ent[za::clamp(i, 0, bodyFigures - 1)];
    Skin*           sk   = i >= 0 && i < bodyFigures && bodies.on && e.model && host_framecount - bodies.drawnFrame <= 1
                               ? playerSkin(e.skinnum)
                               : nullptr;
    const auto*     main = sk ? static_cast<const aliashdr_t*>(Mod_Extradata(e.model)) : nullptr;
    if (!main || main->poseverttype != aliashdr_t::PV_IQM || main->numposes <= 0 || main->numframes <= 0)
    {
        return false;
    }
    const int       pose = main->frames[za::clamp(e.frame, 0, main->numframes - 1)].firstpose;
    const float*    skin = reinterpret_cast<const float*>(reinterpret_cast<const byte*>(main) + main->boneposedata) +
                           static_cast<za::SizeT>(pose) * static_cast<za::SizeT>(main->numbones) * 12;
    const float     yaw  = glm::radians(e.angles[1]);
    const float     c = glm::cos(yaw), s = glm::sin(yaw);
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    d.tris.clear();
    d.st.clear();
    for (const aliashdr_t* hdr = main; hdr; hdr = Mod_NextSurface(const_cast<aliashdr_t*>(hdr)))
    {
        if (hdr->poseverttype != aliashdr_t::PV_IQM)
        {
            continue;
        }
        const auto* v   = reinterpret_cast<const iqmvert_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
        const auto* idx = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
        const int   corners = hdr->numindexes / 3 * 3; // (every corner of its whole triangles: gemrev2 1.1)
        for (int k = 0; k < corners; k++)
        {
            const iqmvert_t& q = v[idx[k]];
            glm::vec3        p{0.f};
            for (int w = 0; w < 4; w++)
            {
                const float* m     = skin + q.idx[w] * 12;
                const float  share = static_cast<float>(q.weight[w]) / 255.f;
                for (int row = 0; q.weight[w] && row < 3; row++)
                {
                    p[row] += share * (m[row * 4] * q.xyz[0] + m[row * 4 + 1] * q.xyz[1] + m[row * 4 + 2] * q.xyz[2] +
                                       m[row * 4 + 3]);
                }
            }
            d.tris.pushBack(origin + glm::vec3{p.x * c - p.y * s, p.x * s + p.y * c, p.z});
            d.st.pushBack(glm::vec2{q.st[0] * static_cast<float>(sk->w) - 0.5f, q.st[1] * static_cast<float>(sk->h) - 0.5f});
        }
    }
    d.num   = -1 - i;
    d.skin  = sk;
    d.hdr   = main;
    d.model = e.model;
    return !d.tris.empty();
}

bool drawnOf(int num, int mode, Drawn& d)
{
    if (num < 0)
    {
        return mode != 2 && bodyDrawnOf(-1 - num, d);
    }
    d.st.clear();
    entity_t* e   = &cl_entities[num];
    const int key = keyOf(lookOf(num));
    if (key < 0 || !e->model || e->model->type != mod_alias || e->msgtime != cl.mtime[0] ||
        (mode != 3 && (mode == 2) != (key == keyPack)))
    {
        return false;
    }
    const qmodel_t* src = ragdoll::sourceModel(e); // (the .mdl a derived model is drawn from: its triangles' order)
    src                 = src ? src : rig2::sourceModel(e);
    src                 = src ? src : e->model;
    const auto* hdr     = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(src)));
    Skin*       sk      = skinFor(e->model, e->skinnum, key);
    if (!sk || sk->texels.empty() || !hdr || hdr->skinwidth != sk->w || hdr->skinheight != sk->h ||
        !modelcollide::drawnTriangles(*e, num, d.tris) || d.tris.size() != static_cast<za::SizeT>(hdr->numindexes / 3 * 3))
    {
        return false;
    }
    d.num   = num;
    d.skin  = sk;
    d.hdr   = hdr;
    d.model = e->model;
    return true;
}

// vr_humstudio_picktest's timeout: why `num` (a body of the kind tested) is not one drawnOf takes.
[[nodiscard]] const char* drawnWhyNot(int num)
{
    entity_t* e = &cl_entities[num];
    if (!e->model || e->model->type != mod_alias || e->msgtime != cl.mtime[0])
    {
        return "not drawn this frame";
    }
    const qmodel_t* src = ragdoll::sourceModel(e);
    src                 = src ? src : rig2::sourceModel(e);
    src                 = src ? src : e->model;
    const auto* hdr     = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(src)));
    Skin*       sk      = skinFor(e->model, e->skinnum, keyOf(lookOf(num)));
    if (!sk || sk->texels.empty())
    {
        return va("%s: no 8-bit skin read", e->model->name);
    }
    if (!hdr || hdr->skinwidth != sk->w || hdr->skinheight != sk->h)
    {
        return va("%s: its skin %dx%d, %s's %dx%d",
                  e->model->name,
                  sk->w,
                  sk->h,
                  src->name,
                  hdr ? hdr->skinwidth : 0,
                  hdr ? hdr->skinheight : 0);
    }
    if (!modelcollide::drawnTriangles(*e, num, st.cand.tris))
    {
        return va("%s: no drawn triangles", e->model->name);
    }
    return va("%s: %d drawn triangles, %s has %d",
              e->model->name,
              static_cast<int>(st.cand.tris.size() / 3),
              src->name,
              hdr->numindexes / 3);
}

// Corner `idx` (an index of the .mdl's triangle list) of a triangle: its skin coordinates (a texel's middle at whole numbers).
[[nodiscard]] glm::vec2 stAt(const aliashdr_t* hdr, int idx)
{
    const auto* base    = reinterpret_cast<const byte*>(hdr);
    const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    return glm::vec2{static_cast<float>(mesh[indexes[idx]].st[0]), static_cast<float>(mesh[indexes[idx]].st[1])};
}

// A triangle corner's skin coordinates (a texel's middle at whole numbers): the player body's own, else the .mdl's.
[[nodiscard]] glm::vec2 cornerSt(const Drawn& d, int idx)
{
    return !d.st.empty() ? d.st[static_cast<za::SizeT>(idx)] : stAt(d.hdr, idx);
}

// The texel at skin coordinates `uv` (y * w + x).
[[nodiscard]] int texelAt(const Skin& s, glm::vec2 uv)
{
    const int x = za::clamp(static_cast<int>(uv.x + 0.5f), 0, s.w - 1);
    const int y = za::clamp(static_cast<int>(uv.y + 0.5f), 0, s.h - 1);
    return y * s.w + x;
}

// Where the ray from `o` along `d` crosses triangle (a, b, c): its distance along it and the place on it (b's share, c's).
[[nodiscard]] bool crossing(
    const glm::vec3& o,
    const glm::vec3& d,
    const glm::vec3& a,
    const glm::vec3& b,
    const glm::vec3& c,
    float&           t,
    float&           bu,
    float&           bv)
{
    const glm::vec3 e1 = b - a, e2 = c - a, p = glm::cross(d, e2);
    const float     det = glm::dot(e1, p);
    if (det > -1e-9f && det < 1e-9f)
    {
        return false;
    }
    const glm::vec3 q  = o - a;
    bu                 = glm::dot(q, p) / det;
    const glm::vec3 qq = glm::cross(q, e1);
    bv                 = glm::dot(d, qq) / det;
    t                  = glm::dot(e2, qq) / det;
    return bu >= 0.f && bv >= 0.f && bu + bv <= 1.f && t > 0.f;
}

// The nearest armed humanoid's (or pack's: `mode`) triangle on the ray, as drawn this frame, and its skin's texel there
// (from the place on the triangle: its corners' skin coordinates); its model kept in st.hit for the brush.
[[nodiscard]] Hit hitTest(const glm::vec3& from, const glm::vec3& dir, int mode)
{
    Hit best;
    st.hit.skin = nullptr;
    if (!cl_entities)
    {
        return best;
    }
    float bestT = 1e30f, bestU = 0.f, bestV = 0.f;
    for (int i = -bodyFigures; i < cl.num_entities && i < cl_max_edicts; i++) // (negative: the player bodies lined up)
    {
        if (!drawnOf(i, mode, st.cand))
        {
            continue;
        }
        bool nearer = false;
        for (za::SizeT k = 0; k + 2 < st.cand.tris.size(); k += 3)
        {
            float t, bu, bv;
            if (crossing(from, dir, st.cand.tris[k], st.cand.tris[k + 1], st.cand.tris[k + 2], t, bu, bv) && t < bestT)
            {
                bestT    = t;
                bestU    = bu;
                bestV    = bv;
                best.tri = static_cast<int>(k / 3);
                nearer   = true;
            }
        }
        if (nearer)
        {
            za::genericSwap(st.hit, st.cand);
            best.num = i;
        }
    }
    if (best.tri < 0 || !st.hit.skin)
    {
        return best;
    }
    const int       k  = best.tri * 3;
    const glm::vec2 uv = cornerSt(st.hit, k) * (1.f - bestU - bestV) + cornerSt(st.hit, k + 1) * bestU +
                         cornerSt(st.hit, k + 2) * bestV;
    best.skin          = st.hit.skin;
    best.s             = uv.x;
    best.t             = uv.y;
    best.texel         = texelAt(*best.skin, uv);
    best.point         = from + dir * bestT;
    return best;
}

// The brush's texels about hit `h` (st.hit's model): the texel hit, and every texel within vr_humstudio_brush (cm) of
// the point hit on the model's surface, on whichever triangles carry it (each triangle near the point walked over in
// its skin coordinates: a texel's middle inside it placed on the model). A texel some far triangle also carries (a
// skin's shared texels) is changed there too: the cursor shows it on the whole model.
void footprint(const Hit& h, za::Vector<int>& out)
{
    out.clear();
    if (!h.skin)
    {
        return;
    }
    const Skin& s = *h.skin;
    out.pushBack(h.texel);
    const float r = za::max(vr_humstudio_brush.value, 0.f) * 0.01f * units::metresToUnits();
    if (r <= 0.f)
    {
        return;
    }
    st.mark.resize(static_cast<za::SizeT>(s.w * s.h), 0);
    st.mark[static_cast<za::SizeT>(h.texel)] = 1;
    const za::Vector<glm::vec3>& tris        = st.hit.tris;
    for (za::SizeT k = 0; k + 2 < tris.size(); k += 3)
    {
        const glm::vec3 &a = tris[k], &b = tris[k + 1], &c = tris[k + 2];
        const glm::vec3 lo = glm::min(a, glm::min(b, c)) - glm::vec3{r}, hi = glm::max(a, glm::max(b, c)) + glm::vec3{r};
        if (glm::any(glm::lessThan(h.point, lo)) || glm::any(glm::greaterThan(h.point, hi)))
        {
            continue;
        }
        const int       idx = static_cast<int>(k);
        const glm::vec2 ta = cornerSt(st.hit, idx), tb = cornerSt(st.hit, idx + 1), tc = cornerSt(st.hit, idx + 2);
        const glm::vec2 v0 = tb - ta, v1 = tc - ta;
        const float     den = v0.x * v1.y - v1.x * v0.y;
        if (den > -1e-6f && den < 1e-6f)
        {
            continue;
        }
        const glm::vec2 slo = glm::min(ta, glm::min(tb, tc)), shi = glm::max(ta, glm::max(tb, tc));
        for (int y = za::max(static_cast<int>(slo.y) - 1, 0); y <= za::min(static_cast<int>(shi.y) + 1, s.h - 1); y++)
        {
            for (int x = za::max(static_cast<int>(slo.x) - 1, 0); x <= za::min(static_cast<int>(shi.x) + 1, s.w - 1); x++)
            {
                const glm::vec2 v2 = glm::vec2{static_cast<float>(x), static_cast<float>(y)} - ta;
                const float     u = (v2.x * v1.y - v1.x * v2.y) / den, v = (v0.x * v2.y - v2.x * v0.y) / den;
                if (u < -1e-4f || v < -1e-4f || u + v > 1.0001f)
                {
                    continue;
                }
                const glm::vec3 p = a + (b - a) * u + (c - a) * v;
                const int       t = y * s.w + x;
                if (glm::dot(p - h.point, p - h.point) <= r * r && !st.mark[static_cast<za::SizeT>(t)])
                {
                    st.mark[static_cast<za::SizeT>(t)] = 1;
                    out.pushBack(t);
                }
            }
        }
    }
    for (const int t : out)
    {
        st.mark[static_cast<za::SizeT>(t)] = 0;
    }
}

// The brush's texels painted the class picked (or erased: their row's again). The texels changed.
int brush(Skin& s, const za::Vector<int>& texels, int value)
{
    int changed = 0;
    for (const int t : texels)
    {
        unsigned char& p = s.paint[static_cast<za::SizeT>(t)];
        if (p != value)
        {
            if (!st.strokeUndone)
            {
                pushUndo(&s, s.key);
                st.strokeUndone = true;
            }
            p = static_cast<unsigned char>(value);
            changed++;
        }
    }
    s.dirty = s.dirty || changed > 0;
    return changed;
}

// The cursor shown on skin `s` (nullptr: none): the brush's texels now.
void setCursor(Skin* s, const za::Vector<int>& texels)
{
    za::Vector<Skin>& skins = allSkins();
    const int         idx   = s ? static_cast<int>(s - skins.data()) : -1;
    if (st.cursorSkin >= 0 && st.cursorSkin < static_cast<int>(skins.size()) && st.cursorSkin != idx)
    {
        Skin& old = skins[static_cast<za::SizeT>(st.cursorSkin)];
        old.cursor.clear();
        old.dirty = true;
    }
    st.cursorSkin = idx;
    if (s && !(s->cursor.size() == texels.size() &&
               ZA_MEMCMP(s->cursor.data(), texels.data(), texels.size() * sizeof(int)) == 0))
    {
        s->cursor = texels;
        s->dirty  = true;
    }
}

// This frame's ray: the cursor where it meets an armed humanoid, and the stroke's paint; what it did (the tests' line).
const char* strokeFrame()
{
    const bool cursor = vr_humstudio_cursor.value != 0.f;
    if (vr_humstudio_paint.value == 0.f || key_dest != key_game || (st.stroke == 0 && !cursor))
    {
        setCursor(nullptr, st.brushTexels);
        return st.stroke == 0 || vr_humstudio_paint.value == 0.f ? "no stroke" : "not in the game (a menu or the console up)";
    }
    glm::vec3 from, dir;
    if (!aimRay(st.strokeHand, from, dir))
    {
        setCursor(nullptr, st.brushTexels);
        return "no ray";
    }
    const Hit h = hitTest(from, dir, targetMode());
    if (!h.skin)
    {
        setCursor(nullptr, st.brushTexels);
        return va("no armed humanoid on the ray from %.0f %.0f %.0f along %.2f %.2f %.2f",
                  from.x,
                  from.y,
                  from.z,
                  dir.x,
                  dir.y,
                  dir.z);
    }
    footprint(h, st.brushTexels);
    setCursor(cursor ? h.skin : nullptr, st.brushTexels);
    if (st.stroke == 0)
    {
        return "no stroke";
    }
    const int value   = st.stroke > 0 ? za::clamp(static_cast<int>(vr_humstudio_class.value), 0, 3) : ClassNone;
    const int changed = brush(*h.skin, st.brushTexels, value);
    st.skin           = static_cast<int>(h.skin - allSkins().data());
    return va("%s texel %d %d: %d changed", h.skin->model.cStr(), h.texel % h.skin->w, h.texel / h.skin->w, changed);
}

// The lineup's options (QC VR_HUM_LineupKind's bits): 1 no backpacks, 2 no armour, 4 no weapons drawn, 8 a pack on its
// stand, 16 turned (vr_humstudio_turn).
[[nodiscard]] int lineupOptions()
{
    return (vr_humstudio_nopack.value != 0.f ? 1 : 0) | (vr_humstudio_noarmour.value != 0.f ? 2 : 0) |
           (vr_humstudio_noweapon.value != 0.f ? 4 : 0) | (vr_humstudio_packstand.value != 0.f ? 8 : 0) | 16;
}

// QC `name`(player, kind, options, turn): the lineup made, or turned. False: no map with you in it, or no such function.
bool callLineup(const char* name, int kind)
{
    if (seat::devToolRefused("humstudio lineup") || !qvr::studio::canOpen("humstudio lineup"))
    {
        return false;
    }
    if (!svstatus::local().active)
    {
        Con_Printf("humstudio: a map with you in it is needed\n");
        return false;
    }
    const float turn  = vr_humstudio_turn.value;
    const auto* local = qvr::studio::local();
    if (!local || !local->arrangeLineup(CL_SeatIndex(), name, kind, lineupOptions(), turn))
        return false;
    st.turn = turn;
    return true;
}

// clothhue2: the player bodies lined up bodyAhead ahead of you, bodySpacing apart, on the floor under you, facing you
// (turned by the Turntable), in the Body Skin picked. False: no map.
bool placeBodies()
{
    qmodel_t* model = view::bodyModel(avatar::bodyBuild(), false);
    if (cls.state != ca_connected || !cl.worldmodel || !model || cl.viewentity <= 0)
    {
        Con_Printf("humstudio: a map with you in it is needed\n");
        return false;
    }
    const entity_t& you = cl_entities[cl.viewentity];
    const float     yaw = glm::radians(cl.viewangles[1]);
    const glm::vec3 fwd{glm::cos(yaw), glm::sin(yaw), 0.f}, right{glm::sin(yaw), -glm::cos(yaw), 0.f};
    bodies.centre = glm::vec3{you.origin[0], you.origin[1], you.origin[2] - 24.f} + fwd * bodyAhead; // (the floor: mins -24)
    bodies.yaw   = cl.viewangles[1] + 180.f;
    bodies.world = cl.worldmodel;
    bodies.on    = true;
    st.turn      = vr_humstudio_turn.value;
    for (int i = 0; i < bodyFigures; i++)
    {
        entity_t& e = bodies.ent[i];
        e           = entity_t{};
        e.model     = model;
        e.lerpflags |= LERP_RESETANIM;
        e.colormap         = vid.colormap;
        e.scale            = ENTSCALE_DEFAULT;
        e.alpha            = ENTALPHA_DEFAULT;
        e.skinnum          = bodySkin();
        const glm::vec3 at = bodies.centre + right * (static_cast<float>(i - bodyFigures / 2) * bodySpacing);
        for (int k = 0; k < 3; k++)
        {
            e.origin[k] = at[k];
        }
        e.angles[1] = bodies.yaw + st.turn;
    }
    Con_Printf("humstudio: %d player bodies lined up (skin %d)\n", bodyFigures, bodySkin());
    return true;
}

// The kind's lineup: QC's (the armed humanoids) or the player bodies.
bool lineUp(int kind)
{
    return kind == kindPlayer ? placeBodies() : callLineup("VR_HUM_LineupKind", kind);
}

void lineup_f()
{
    (void)lineUp(Cmd_Argc() > 1 ? studioKind(za::clamp(atoi(Cmd_Argv(1)), 0, kindPlayer)) : selKind());
}

// ---- vr_humstudio_picktest: the pick against known texels ----
//
// Each kind lined up in turn (the options as set: the test script keeps the packs on), and once its five are drawn, on
// each of them rays aimed at known places of the model as drawn: its hand (the arm's triangle farthest from its
// middle), its forearm (the arm's middle one), the back of its head (the head's rearmost: a ray from behind, level, as
// a hand behind it aims) and its back beside the pack (the body's rearmost below the head: a level ray from behind).
// Each must paint the texel under that triangle's middle (its corners' skin coordinates), whatever is in the way (a
// pack, a gun). The first hand also takes a stroke (the brush's footprint holds the texel; one undo step puts the paint
// back). "humstudio_picktest: N passed, M failed" ends it.

constexpr int pickWaitFrames   = 400; // (a safety net: a row drawn in a few frames)
constexpr int pickSettleFrames = 36;  // frames its five are drawn before the cases (its spawn's turn and arms settled)

// The triangles of `d` of body part `region` (VR_REGION_*) with their middles at most `maxUp` above `origin`, the
// farthest along `axis` from it first (none: no such part, no rig fits).
void candidates(const Drawn& d, int region, const glm::vec3& origin, const glm::vec3& axis, float maxUp, za::Vector<int>& out)
{
    const auto*           base    = reinterpret_cast<const byte*>(d.hdr);
    const auto*           mesh    = reinterpret_cast<const aliasmesh_t*>(base + d.hdr->meshdesc);
    const auto*           indexes = reinterpret_cast<const unsigned short*>(base + d.hdr->indexes);
    za::Vector<glm::vec2> found; // (along, triangle)
    for (za::SizeT k = 0; k + 2 < d.tris.size(); k += 3)
    {
        const int       r   = hitmodel::detail::cornersRegion(d.model,
                                                              d.hdr->numverts,
                                                              mesh[indexes[k]].vertindex,
                                                              mesh[indexes[k + 1]].vertindex,
                                                              mesh[indexes[k + 2]].vertindex);
        const glm::vec3 mid = (d.tris[k] + d.tris[k + 1] + d.tris[k + 2]) / 3.f;
        const glm::vec3 n   = glm::cross(d.tris[k + 1] - d.tris[k], d.tris[k + 2] - d.tris[k]);
        if (r != region || mid.z - origin.z > maxUp || glm::dot(n, n) < 0.05f)
        {
            continue;
        }
        found.pushBack(glm::vec2{-glm::dot(mid - origin, axis), static_cast<float>(k / 3)});
    }
    for (za::SizeT i = 1; i < found.size(); i++) // (insertion sort: a few hundred at most)
    {
        for (za::SizeT j = i; j > 0 && found[j - 1].x > found[j].x; j--)
        {
            za::genericSwap(found[j - 1], found[j]);
        }
    }
    out.clear();
    for (const glm::vec2& f : found)
    {
        out.pushBack(static_cast<int>(f.y));
    }
}

// The first of `d`'s own triangles on the ray (-1 none): a case's triangle is one nothing of its own model hides.
[[nodiscard]] int firstOwn(const Drawn& d, const glm::vec3& from, const glm::vec3& dir)
{
    int   best  = -1;
    float bestT = 1e30f;
    for (za::SizeT k = 0; k + 2 < d.tris.size(); k += 3)
    {
        float t, bu, bv;
        if (crossing(from, dir, d.tris[k], d.tris[k + 1], d.tris[k + 2], t, bu, bv) && t < bestT)
        {
            bestT = t;
            best  = static_cast<int>(k / 3);
        }
    }
    return best;
}

// One case: the ray from `from` along `dir` must paint the texel under triangle `tri`'s middle on `num`'s skin.
bool pickCase(const char* what, int num, int tri, const glm::vec3& from, const glm::vec3& dir, bool stroke)
{
    if (tri < 0)
    {
        st.pick.skipped++;
        Con_Printf("humstudio_picktest: entity %d %s: no case found (no such part, or no pack worn: skipped)\n", num, what);
        return true;
    }
    if (!drawnOf(num, 3, st.cand))
    {
        st.pick.tally.check(false);
        Con_Printf("humstudio_picktest: FAIL entity %d %s: not drawn\n", num, what);
        return false;
    }
    const glm::vec2 uv = (cornerSt(st.cand, tri * 3) + cornerSt(st.cand, tri * 3 + 1) + cornerSt(st.cand, tri * 3 + 2)) / 3.f;
    Skin*      want      = st.cand.skin;
    const int  wantTexel = texelAt(*want, uv);
    const Hit  any       = hitTest(from, dir, 3); // (what is first on the ray, a pack too: whether one is in the way)
    const bool packFirst = any.skin && any.skin->key == keyPack;
    const Hit  h         = hitTest(from, dir, targetMode());
    const bool ok        = h.skin == want && h.num == num && h.texel == wantTexel;
    st.pick.tally.check(ok);
    Con_Printf("humstudio_picktest: %s entity %d %s: entity %d texel %d %d (want %d %d)%s\n",
               ok ? "ok" : "FAIL",
               num,
               what,
               h.num,
               h.skin ? h.texel % h.skin->w : -1,
               h.skin ? h.texel / h.skin->w : -1,
               wantTexel % want->w,
               wantTexel / want->w,
               packFirst ? ", a pack first on the ray (passed through)" : "");
    if (ok && stroke)
    {
        const za::Vector<unsigned char> before = want->paint;
        footprint(h, st.brushTexels);
        bool holds = false;
        for (const int t : st.brushTexels)
        {
            holds = holds || t == wantTexel;
        }
        st.strokeUndone      = false;
        const int undoBefore = static_cast<int>(st.undo.size());
        // (never, or clothes where the texel is painted never already: the shipped masks' faces and bare arms)
        const bool alreadyNever = wantTexel >= 0 && wantTexel < static_cast<int>(want->paint.size()) &&
                                  want->paint[static_cast<za::SizeT>(wantTexel)] == ClassNever;
        const int  changed      = brush(*want, st.brushTexels, alreadyNever ? ClassClothes : ClassNever);
        const int  steps        = static_cast<int>(st.undo.size()) - undoBefore;
        undo_f();
        const bool same     = want->paint.size() == before.size() &&
                              ZA_MEMCMP(want->paint.data(), before.data(), before.size()) == 0;
        const bool strokeOk = holds && changed > 0 && steps == 1 && same;
        st.pick.tally.check(strokeOk);
        Con_Printf("humstudio_picktest: %s entity %d stroke: %d texels in the brush, %d changed, %d undo step, undone %s\n",
                   strokeOk ? "ok" : "FAIL",
                   num,
                   static_cast<int>(st.brushTexels.size()),
                   changed,
                   steps,
                   same ? "to the paint before" : "NOT to the paint before");
    }
    return ok;
}

// The cases on one lined-up humanoid.
void pickEntity(int num)
{
    if (!drawnOf(num, 1, st.hit))
    {
        return;
    }
    const entity_t& e   = cl_entities[num];
    vec3_t          ang = {0.f, e.angles[1], 0.f}, f, r, u;
    AngleVectors(ang, f, r, u);
    const glm::vec3 fwd{f[0], f[1], f[2]}, origin{e.origin[0], e.origin[1], e.origin[2]};
    glm::vec3       mid{0.f};
    for (const glm::vec3& v : st.hit.tris)
    {
        mid += v;
    }
    mid /= static_cast<float>(za::max(st.hit.tris.size(), static_cast<za::SizeT>(1)));
    const Drawn d = st.hit; // (hitTest replaces st.hit)
    // A case: of the candidates (from `rank` of the way down their list on), the first whose ray (`ray`: from its
    // middle, along its outward normal, or level from behind) meets it before anything else of its own model.
    za::Vector<int> list;
    // `throughPack`: only one with a pack first on its ray (passed through: the stroke is the body's).
    auto run = [&](const char* what, float rank, bool behind, bool stroke, bool throughPack = false)
    {
        const za::SizeT first = static_cast<za::SizeT>((1.f - rank) * static_cast<float>(list.size()));
        for (za::SizeT i = first; i < list.size() && (throughPack || i < first + 40); i++)
        {
            const int tri = list[i];
            const glm::vec3 a = d.tris[static_cast<za::SizeT>(tri * 3)], b = d.tris[static_cast<za::SizeT>(tri * 3 + 1)],
                            c    = d.tris[static_cast<za::SizeT>(tri * 3 + 2)];
            const glm::vec3 p    = (a + b + c) / 3.f;
            glm::vec3       n    = glm::normalize(glm::cross(b - a, c - a));
            n                    = glm::dot(n, p - mid) < 0.f ? -n : n; // (outwards: away from the body's middle)
            const glm::vec3 from = behind ? p - fwd * 40.f : p + n * 8.f, dir = behind ? fwd : -n;
            if (firstOwn(d, from, dir) == tri && (!throughPack || [&]
            {
                const Hit any = hitTest(from, dir, 3);
                return any.skin && any.skin->key == keyPack;
            }()))
            {
                (void)pickCase(what, num, tri, from, dir, stroke);
                return;
            }
        }
        (void)pickCase(what, num, -1, origin, fwd, false);
    };
    const glm::vec3 right = glm::normalize(glm::vec3{r[0], r[1], r[2]});
    // A hand: the arm's triangles farthest out to its side; the forearm: three quarters of the way out.
    candidates(d, VR_REGION_ARM, mid, right, 1e30f, list);
    run("right hand", 1.f, false, true);
    run("forearm", 0.75f, false, false);
    candidates(d, VR_REGION_ARM, mid, -right, 1e30f, list);
    run("left hand", 1.f, false, false);
    // The back of the head: its rearmost triangles, a level ray from behind (as a hand behind it aims).
    candidates(d, VR_REGION_HEAD, origin, -fwd, 1e30f, list);
    run("back of the head", 1.f, true, false);
    // Beside the pack: the body's rearmost triangles below the head's height (where a pack sits on the back).
    candidates(d, VR_REGION_BODY, origin, -fwd, 20.f, list);
    run("back beside the pack", 1.f, true, false);
    // Behind the pack: the body's triangles a pack hides from a level ray from behind (none: no pack worn).
    candidates(d, VR_REGION_BODY, origin, -fwd, 1e30f, list); // (a grunt's pack sits high: its shoulders too)
    run("back behind the pack", 1.f, true, false, true);
}

// clothhue2: the cases on a lined-up player body (figure `i`): its chest, belly and thigh from in front (rays level,
// towards it), its back from behind; each the triangle most to that side in a band of height whose own ray meets it
// first. The chest's also takes a stroke (one undo step back).
void pickBody(int i)
{
    if (!drawnOf(-1 - i, 1, st.hit))
    {
        return;
    }
    const Drawn d = st.hit; // (hitTest replaces st.hit)
    // gemrev2 1.1: every whole triangle of each of its surfaces taken, in order (a corner short: the rest shifted).
    za::SizeT corners = 0;
    for (const aliashdr_t* hdr = d.hdr; hdr; hdr = Mod_NextSurface(const_cast<aliashdr_t*>(hdr)))
    {
        corners += hdr->poseverttype == aliashdr_t::PV_IQM ? static_cast<za::SizeT>(hdr->numindexes / 3 * 3) : 0;
    }
    st.pick.tally.check(d.tris.size() == corners && d.st.size() == corners);
    Con_Printf("humstudio_picktest: %s entity %d: %d of its surfaces' %d corners taken\n",
               d.tris.size() == corners && d.st.size() == corners ? "ok" : "FAIL",
               -1 - i,
               static_cast<int>(d.tris.size()),
               static_cast<int>(corners));
    const entity_t&   e   = bodies.ent[i];
    const float       yaw = glm::radians(e.angles[1]);
    const glm::vec3   fwd{glm::cos(yaw), glm::sin(yaw), 0.f}, origin{e.origin[0], e.origin[1], e.origin[2]};
    za::Vector<int>   list;
    za::Vector<float> score;
    const auto        run = [&](const char* what, float height, bool behind, bool stroke)
    {
        list.clear();
        score.clear();
        const glm::vec3 side = behind ? -fwd : fwd;
        for (za::SizeT k = 0; k + 2 < d.tris.size(); k += 3)
        {
            const glm::vec3 p = (d.tris[k] + d.tris[k + 1] + d.tris[k + 2]) / 3.f;
            if (za::abs(p.z - origin.z - height) <= 3.f)
            {
                list.pushBack(static_cast<int>(k / 3));
                score.pushBack(glm::dot(p - origin, side));
            }
        }
        for (int tries = 0; tries < 40 && !list.empty(); tries++)
        {
            za::SizeT best = 0;
            for (za::SizeT k = 1; k < score.size(); k++)
            {
                best = score[k] > score[best] ? k : best;
            }
            const int tri        = list[best];
            score[best]          = -1e30f;
            const auto      sz   = static_cast<za::SizeT>(tri * 3);
            const glm::vec3 p    = (d.tris[sz] + d.tris[sz + 1] + d.tris[sz + 2]) / 3.f;
            const glm::vec3 from = p + side * 40.f, dir = -side;
            if (firstOwn(d, from, dir) == tri)
            {
                (void)pickCase(what, -1 - i, tri, from, dir, stroke);
                return;
            }
        }
        (void)pickCase(what, -1 - i, -1, origin, fwd, false);
    };
    run("chest", 44.f, false, true);
    run("belly", 32.f, false, false);
    run("thigh", 14.f, false, false);
    run("back", 42.f, true, false);
}

// studioFrame: the test under way.
void pickFrame()
{
    PickTest& t = st.pick;
    if (!t.on)
    {
        return;
    }
    const int       key = studioKind(t.kind);
    za::Vector<int> row;
    const int       first = key == kindPlayer ? -bodyFigures : 1;
    const int       end   = key == kindPlayer ? 0 : za::min(cl.num_entities, cl_max_edicts);
    for (int i = first; i < end; i++)
    {
        if ((i < 0 || keyOf(lookOf(i)) == key) && drawnOf(i, 1, st.cand))
        {
            row.pushBack(i);
        }
    }
    if (static_cast<int>(row.size()) < 5)
    {
        t.settled = 0;
        if (++t.frames > pickWaitFrames)
        {
            t.tally.check(false);
            Con_Printf("humstudio_picktest: FAIL kind %d: timed out (%d of its five drawn)\n",
                       t.kind,
                       static_cast<int>(row.size()));
            for (int i = 1, shown = 0; i < cl.num_entities && i < cl_max_edicts && shown < 6; i++)
            {
                if (keyOf(lookOf(i)) == key && !drawnOf(i, 1, st.cand))
                {
                    Con_Printf("humstudio_picktest:   entity %d: %s\n", i, drawnWhyNot(i));
                    shown++;
                }
            }
            t.frames = 0;
            t.kind   = t.lastKind + 1; // (ends it)
        }
        else
        {
            return;
        }
    }
    else if (++t.settled < pickSettleFrames)
    {
        return;
    }
    else
    {
        Con_Printf("humstudio_picktest: kind %d drawn after %d frames\n", t.kind, t.frames);
        t.settled = 0;
        for (const int num : row)
        {
            if (num < 0)
            {
                pickBody(-1 - num);
            }
            else
            {
                pickEntity(num);
            }
        }
        t.frames = 0;
        t.kind++;
    }
    if (t.kind > t.lastKind || !lineUp(studioKind(t.kind)))
    {
        t.on = false;
        Con_Printf("humstudio_picktest: %d cases skipped (no such part on the rig)\n", t.skipped);
        t.tally.verdict("humstudio_picktest");
    }
}

// vr_humstudio_picktest [first [last]]: the kinds (0 grunt .. 3 death knight; 4 AD's death guard, 5 its crossbow
// knight, 6 player, 7 ogre) lined up and picked in turn. As made: 0 .. 3.
void pickTest_f()
{
    st.pick      = PickTest{};
    st.pick.kind = Cmd_Argc() > 1 ? za::clamp(atoi(Cmd_Argv(1)), 0, kindPlayer) : 0;
    st.pick.lastKind = Cmd_Argc() > 2 ? za::clamp(atoi(Cmd_Argv(2)), st.pick.kind, kindPlayer) : za::max(st.pick.kind, 3);
    st.pick.on = lineUp(studioKind(st.pick.kind));
    if (!st.pick.on)
    {
        st.pick.tally.check(false, "humstudio_picktest", "no lineup");
        st.pick.tally.verdict("humstudio_picktest");
    }
}

void save_f()
{
    const bool a = saveTable();
    const bool b = saveMasks();
    st.unsaved   = !(a && b);
    Con_Printf("humstudio: %s %s, %s %s\n", tableName(), a ? "saved" : "NOT saved", masksName(), b ? "saved" : "NOT saved");
}

void ownRows_f()
{
    Skin* s = editedSkin();
    if (!s)
    {
        Con_Printf("humstudio: no skin of that kind drawn yet (Line Up first)\n");
        return;
    }
    pushUndo(s, s->key);
    if (!s->ownRows)
    {
        ZA_MEMCPY(s->rows, keyRows(s->key), sizeof(s->rows));
    }
    s->ownRows = !s->ownRows;
    s->dirty   = true;
    Con_Printf("humstudio: %s skin %d: %s\n", s->model.cStr(), s->skin, s->ownRows ? "its own rows" : "its kind's rows");
}

void clearPaint_f()
{
    Skin* s = editedSkin();
    if (!s)
    {
        return;
    }
    pushUndo(s, s->key);
    for (unsigned char& p : s->paint)
    {
        p = ClassNone;
    }
    s->dirty = true;
}

// vr_humstudio_stroke <1|-1|0> [hand]: a stroke begun (painting, erasing) or ended: a key bound to it, the tests (hand
// 0 the off hand's ray, 1 the main hand's, 2 the view's centre; flat: always the view's).
void stroke_f()
{
    st.stroke        = Cmd_Argc() > 1 ? za::clamp(atoi(Cmd_Argv(1)), -1, 1) : 0;
    st.strokeHand    = Cmd_Argc() > 2 ? za::clamp(atoi(Cmd_Argv(2)), 0, 2) : 1;
    st.strokeUndone  = false;
    const char* what = strokeFrame();
    Con_Printf("humstudio_stroke %d: %s, undo steps %d\n", st.stroke, what, static_cast<int>(st.undo.size()));
}

// vr_humstudio_check: the masks against the skins, a line: per mask its clothes and pack texels, and how many of them
// are on the flesh's and blood's rows (7, 4) by their rows (a texel painted by hand is meant: not counted):
// "humstudio_check: N masks, M on flesh" (the tests' verdict reads it).
void check_f()
{
    int masks = 0, flesh = 0, bare = 0;
    for (const Skin& s : allSkins())
    {
        if (s.texels.empty())
        {
            continue;
        }
        masks++;
        int dyed = 0;
        for (int t = 0; t < s.w * s.h; t++)
        {
            dyed += classAt(s, t) != 0 ? 1 : 0;
        }
        bare += dyed == 0 ? 1 : 0;
        int n[3] = {}, f = 0;
        for (int t = 0; t < s.w * s.h; t++)
        {
            const unsigned c = classAt(s, t);
            n[c]++;
            const int row = s.texels[static_cast<za::SizeT>(t)] >> 4;
            f += c != 0 && s.paint[static_cast<za::SizeT>(t)] == ClassNone && (row == 7 || row == 4)
                     ? 1
                     : 0; // (painted: meant)
        }
        flesh += f;
        Con_Printf("humstudio_check: %s skin %d %s: clothes %d pack %d left %d, on flesh rows %d\n",
                   s.model.cStr(),
                   s.skin,
                   s.key == keyPack ? "pack" : "body",
                   n[1],
                   n[2],
                   n[0],
                   f);
    }
    const int want = Cmd_Argc() > 1 ? atoi(Cmd_Argv(1)) : 1;
    Con_Printf("humstudio_check: %d masks (want %d), %d on flesh, %d dyeing nothing: %s\n",
               masks,
               want,
               flesh,
               bare,
               masks >= want && flesh == 0 && bare == 0 ? "PASS" : "FAIL");
}

} // namespace

void studioInit()
{
    Cmd_AddCommand("vr_humstudio_lineup", lineup_f);
    Cmd_AddCommand("vr_humstudio_save", save_f);
    Cmd_AddCommand("vr_humstudio_undo", undo_f);
    Cmd_AddCommand("vr_humstudio_ownrows", ownRows_f);
    Cmd_AddCommand("vr_humstudio_clearpaint", clearPaint_f);
    Cmd_AddCommand("vr_humstudio_stroke", stroke_f);
    Cmd_AddCommand("vr_humstudio_check", check_f);
    Cmd_AddCommand("vr_humstudio_picktest", pickTest_f);
}

void studioFrame()
{
    if (cls.state != ca_connected)
    {
        st.stroke  = 0;
        st.pick.on = false;
        return;
    }
    syncSliders();
    if (vr_humstudio_turn.value != st.turn && svstatus::local().active &&
        selKind() != kindPlayer) // (the player bodies turn live)
    {
        (void)callLineup("VR_HUM_LineupTurn", selKind()); // (the turntable: the lineup turned in place)
    }
    pickFrame();
    strokeFrame();
}

void studioAddEntities()
{
    // (gone with the map, or once another Type is picked: none outside the studio's Player Body)
    if (bodies.on && (cls.state != ca_connected || cl.worldmodel != bodies.world ||
                      (selKind() != kindPlayer && !(st.pick.on && studioKind(st.pick.kind) == kindPlayer))))
    {
        bodies.on = false;
    }
    if (!bodies.on)
    {
        return;
    }
    for (entity_t& e : bodies.ent)
    {
        e.skinnum   = bodySkin(); // (Body Skin, live)
        e.angles[1] = bodies.yaw + vr_humstudio_turn.value;
        if (cl_numvisedicts < MAX_VISEDICTS)
        {
            cl_visedicts[cl_numvisedicts++] = &e;
        }
    }
    bodies.drawnFrame = host_framecount;
}

bool studioBodyColour(const entity_t* e, float hsl[3])
{
    for (int i = 0; bodies.on && i < bodyFigures; i++)
    {
        if (e == &bodies.ent[i])
        {
            const bool yours = bodyHues[i] < 0.f; // (the Player Effects Colour: the studio's live preview)
            hsl[0]           = yours ? hue::playerHue() : bodyHues[i];
            hsl[1]           = yours ? hue::playerSaturation() : 1.f;
            hsl[2]           = yours ? hue::playerLightness() : hue::lightnessAsMade;
            return true;
        }
    }
    return false;
}

bool studioOverlay()
{
    return vr_humstudio_overlay.value != 0.f;
}

bool studioCursorOn()
{
    return st.cursorSkin >= 0;
}

// The skin view: the skin edited (the cursor's, else the last painted or its type's first) flat in the top right, its
// texels in their colours, the clothes' tinted green, the pack's blue, the brush's yellow: where the cursor's texels
// lie on the skin (a texel shared by triangles far apart shows once here, and on each of them on the model).
void studioDraw2D()
{
    if (vr_humstudio_paint.value == 0.f || vr_humstudio_cursor.value == 0.f || cls.state != ca_connected ||
        key_dest != key_game)
    {
        return;
    }
    za::Vector<Skin>& skins = allSkins();
    Skin*             s     = st.cursorSkin >= 0 && st.cursorSkin < static_cast<int>(skins.size())
                                  ? &skins[static_cast<za::SizeT>(st.cursorSkin)]
                                  : editedSkin();
    if (!s || s->texels.empty() || s->key < 0 || s->key >= numKeys)
    {
        return;
    }
    static constexpr const char* names[] =
        {"humstudio_grunt",
         "humstudio_enforcer",
         "humstudio_knight",
         "humstudio_dknight",
         "humstudio_dguard",
         "humstudio_dcrossbow",
         "humstudio_ogre",
         "humstudio_pack",
         "humstudio_player"};
    static_assert(sizeof(names) / sizeof(names[0]) == numKeys);
    gfx::Picture& pic = st.pictures[s->key];
    gfx::ensurePicture(pic, s->w, s->h, names[s->key]);
    if (!pic.texture)
    {
        return;
    }
    st.mark.resize(static_cast<za::SizeT>(s->w * s->h), 0);
    for (const int t : s->cursor)
    {
        st.mark[static_cast<za::SizeT>(t)] = 1;
    }
    st.rgba.resize(static_cast<za::SizeT>(pic.width * pic.height * 4));
    for (int y = 0; y < pic.height; y++)
    {
        for (int x = 0; x < pic.width; x++)
        {
            const int      t      = (y * s->h / pic.height) * s->w +
                                    x * s->w / pic.width; // (another skin of its key's size: stretched)
            const unsigned c      = d_8to24table[s->texels[static_cast<za::SizeT>(t)]];
            float          rgb[3] = {static_cast<float>(c & 255u),
                                     static_cast<float>((c >> 8) & 255u),
                                     static_cast<float>((c >> 16) & 255u)};
            if (!s->colour.empty()) // (Quake VR's body: its image's colours, clothhue2)
            {
                for (int k = 0; k < 3; k++)
                {
                    rgb[k] = static_cast<float>(s->colour[static_cast<za::SizeT>(t * 3 + k)]);
                }
            }
            const unsigned klass      = classAt(*s, t);
            const float    tint[3][3] = {{0.f, 0.f, 0.f}, {30.f, 230.f, 60.f}, {50.f, 100.f, 255.f}};
            const float    k          = st.mark[static_cast<za::SizeT>(t)] ? 0.8f : klass != 0 ? 0.4f : 0.f;
            for (int i = 0; i < 3; i++)
            {
                const float to = st.mark[static_cast<za::SizeT>(t)] ? (i == 2 ? 30.f : 240.f) : tint[klass][i];
                rgb[i]         = rgb[i] + (to - rgb[i]) * k;
            }
            unsigned char* px = &st.rgba[static_cast<za::SizeT>((y * pic.width + x) * 4)];
            px[0]             = static_cast<unsigned char>(rgb[0]);
            px[1]             = static_cast<unsigned char>(rgb[1]);
            px[2]             = static_cast<unsigned char>(rgb[2]);
            px[3]             = 255;
        }
    }
    for (const int t : s->cursor)
    {
        st.mark[static_cast<za::SizeT>(t)] = 0;
    }
    gfx::updatePicture(pic, st.rgba.data());
    Draw_SetCanvas(CANVAS_TOPRIGHT);
    // (a tall skin, Quake VR's body's 256 x 1024, fitted to 170 high)
    const float w = za::min(150.f, 170.f * static_cast<float>(s->w) / static_cast<float>(s->h)),
                h = w * static_cast<float>(s->h) / static_cast<float>(s->w), x = 320.f - 4.f - w, y = 16.f;
    const float frame[3] = {0.f, 0.f, 0.f};
    Draw_FillEx(x - 1.f, y - 1.f, w + 2.f, h + 2.f, frame, 0.8f);
    Draw_TextureRect(x, y, w, h, static_cast<gltexture_t*>(pic.texture), 1.f);
    Draw_StringEx(x, y + h + 2.f, 6.f, va("%s %d texels", s->model.cStr(), static_cast<int>(s->cursor.size())));
}

const char* studioStatus()
{
    const Skin* s = editedSkin();
    q_snprintf(statusText,
               sizeof(statusText),
               "%s%s%s; undo %d%s",
               s ? s->model.cStr() : "no skin of this kind drawn yet",
               s && s->key == keyPlayer ? va(" skin %d", s->skin) : "",
               s ? (s->ownRows ? " (its own rows)" : " (its kind's rows)") : "",
               static_cast<int>(st.undo.size()),
               st.unsaved ? "; not saved" : "");
    return statusText;
}

const char* studioRowText(int row)
{
    Skin*                s     = editedSkin();
    const unsigned char* rows  = s && s->ownRows ? s->rows : keyRows(selKey());
    int                  count = 0;
    for (za::SizeT t = 0; s && t < s->texels.size(); t++)
    {
        count += (s->texels[t] >> 4) == row ? 1 : 0;
    }
    q_snprintf(rowText,
               sizeof(rowText),
               "Row %d (%d-%d): %s, %d texels",
               row,
               row * 16,
               row * 16 + 15,
               rows ? rowClassNames[za::min(static_cast<int>(rows[row]), 2)] : "?",
               count);
    return rowText;
}

void studioRowPick(int row)
{
    Skin*          s    = editedSkin();
    const int      key  = selKey();
    unsigned char* rows = s && s->ownRows ? s->rows : keyRows(key);
    if (!rows || row < 0 || row > 15)
    {
        return;
    }
    pushUndo(s, key);
    rows[row] = static_cast<unsigned char>((rows[row] + 1) % 3);
    markKeyDirty(key);
}

bool studioButton(int hand, int button, bool down)
{
    if (vr_humstudio_paint.value == 0.f || (down && key_dest != key_game))
    {
        return false;
    }
    const auto b = static_cast<posing::Button>(button);
    if (b == posing::Button::Trigger || b == posing::Button::Grip)
    {
        st.stroke       = down ? (b == posing::Button::Trigger ? 1 : -1) : 0;
        st.strokeHand   = hand;
        st.strokeUndone = false;
        return true;
    }
    if (b == posing::Button::Secondary)
    {
        if (down)
        {
            undo_f();
        }
        return true;
    }
    return false;
}

bool studioAttack(bool down)
{
    if (vr_humstudio_paint.value == 0.f || vrActive() || (down && key_dest != key_game))
    {
        return false;
    }
    st.stroke       = down ? 1 : 0;
    st.strokeHand   = 1;
    st.strokeUndone = false;
    return true;
}

} // namespace qvr::humlook

extern "C" void VR_HumStudioDraw2D(void)
{
    qvr::humlook::studioDraw2D();
}

extern "C" int VR_HumStudioAttack(int down)
{
    return qvr::humlook::studioAttack(down != 0) ? 1 : 0;
}
