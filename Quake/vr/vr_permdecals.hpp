// vr_permdecals.hpp -- the permanent decals: blood, scorches and chips baked for good into a layer of
// the map's own faces, so that they never go and cost the same however many there are.
//
// Each lit face of the map (the world's and its brush models': doors, lifts, plats) has a grid of pages over it, in its
// own plane, vr_permdecal_density units a texel (read at the map's load), 30 x 30 texels a page. A page takes a slot of
// an atlas (vr_permdecal_atlas: 32 x 32 texels a slot, its page's and a texel of its neighbours' round it for the
// filtering; 4 mip levels) the first time a mark lands on it; when the atlas is full it grows a layer or more (a 2D
// array texture, up to vr_permdecal_atlas_max MB), and only full at that does the page baked least recently give its
// slot up. A mark that has settled (vr_decals.cpp: shown, spread and darkened) is drawn once into each page
// under it on the GPU, multiplied in as the live marks multiply what is under them, and leaves the live ring: the live
// cap (vr_decal_max) no longer limits what stays. The world's shader reads the layer before the texture's light
// (PermDecalsLook in shaders/world/permdecals.glsl): a page table lookup and one filtered read a pixel, whatever the
// number of marks. A brush model's faces are laid out in its own space, so a mark on a door moves with it (baked at
// once: the live marks are the static world's). Not on sky, liquids or fences, nor on the boxes made in the game
// (vr_brushes.cpp: their marks stay live) or the models of their own files (b_*.bsp items: one model for every box).
//
// What was baked is kept as a list of stamps (each mark in its model's space), for the saves to bake again.

#pragma once

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/Span.hpp"

#include <glm/vec3.hpp>

#include "vk/qvk.h"

struct qmodel_s;

namespace qvr::permdecals
{

// A mark to bake: on model `model` (0 the world, n its brush model *n), in that model's space.
struct Stamp
{
    glm::vec3 centre;
    glm::vec3 u, v;   // half its length and width, along the surface
    glm::vec3 normal; // the surface's it was laid on
    float     depth;  // how far from its plane a face takes it
    float     dark;   // its colour's share (1 - how much it darkened)
    int       cell;   // its cell in the decals' atlas (vr_decals.cpp)
    int       model;
};

// Whether `cell` of the marks' atlas is blood (merged with other blood, wet: DecalsAt in shaders/world/decals.glsl has the same test).
[[nodiscard]] constexpr bool isBloodCell(int cell)
{
    return cell >= 0 && (cell < 8 || (cell >= 16 && cell <= 28) || cell >= 31);
}

// Whether blood has been baked since the layer was cleared (a save's too).
[[nodiscard]] bool anyBlood();

// The layer on (with vr_decals: off hides what was baked) and the map laid out for it. Off (no map, or not laid out):
// the marks live only, the newest vr_decal_max (vr_decals.cpp).
[[nodiscard]] bool on();
// Pages the bakes since the last flush draw into (bakeSettled's budget: vr_permdecal_bake_max).
[[nodiscard]] int pendingPages();

// Stamp `s` (in the world's space, its model ignored) baked on the static world's faces under it; how many faces.
int bakeWorld(const Stamp& s);
// ... on the faces of the brush models in the map that it lies on (doors, lifts, plats: each in its own space).
// A mark that shows later (`due`, on cl.time: the gore's flying blood) waits, laid in the model's space as it is now,
// and is baked when it shows (bakeDue), as the world's live marks show then.
int bakeEntities(const Stamp& s, double due = 0.0);
// Once a frame (vr_decals.cpp's bakeSettled, the layer on): the brush models' marks due by now baked; how many.
int bakeDue();
// The brush models' marks not shown yet appended to `out` (the saves: baked at once after the load).
void waitingStamps(za::Vector<Stamp>& out);

// Once a frame, before the world draws (VR_DecalBakes_Frame): what was baked drawn into the atlas; `decalAtlas`
// the marks' (vr_decals.cpp).
void flush(qvk_tex decalAtlas);

// The permanent layer's atlas and page table for the world's shader.
void gather(qvk_view& set);

// All gone (a new map, vr_cheats' clean up).
void clear();

// Promoted runtime brushes (geomod destruction, vr_brush_upload.cpp): find the static world surface coplanar with
// a rebuilt brush face (`worldCentre`, outward `normal`) so untouched exterior faces around a carved hole keep their
// baked permanent decals seamlessly right up to the hole's edge (-1 if none, e.g. newly carved interior rock).
// The pool searches only the immutable BSP. Upload checks the winner against the current atlas.
// A search that found no surface (-1) is conclusive. Only an unprepared face needs a full search.
inline constexpr int noWorldHint = -2;
[[nodiscard]] int    worldSurfaceHint(const qmodel_s* world, const glm::vec3& worldCentre, const glm::vec3& normal);
[[nodiscard]] int    worldSurfaceForFace(const glm::vec3& worldCentre, const glm::vec3& normal, int hint = noWorldHint);
void                 vertexForWorldSurface(int worldSurf, const glm::vec3& worldPos, float out[4]);
// The carved world's pieces' other faces (a crater's inside; a piece's face over several of the world's): pages of
// their own while GPU slot `slot` holds them. pieceFace: face `k` of the slot's brush (`poly` in world space, `normal`
// out of it) as it is uploaded: its place for vertexForPieceFace until the next call, the marks kept in its plane baked
// on it; -1: none (`worldSurf` holds all of it, or no pages left). releasePiece: the slot's faces from `first` on gone.
[[nodiscard]] int pieceFace(int slot, int k, za::Span<const glm::vec3> poly, const glm::vec3& normal, int worldSurf);
void              vertexForPieceFace(int face, const glm::vec3& worldPos, float out[4]);
void              releasePiece(int slot, int first = 0);
// Whether a mark baked on piece face `poly` shows there: it has pages of its own, or one world surface's hold it all.
[[nodiscard]] bool pieceFaceShows(za::Span<const glm::vec3> poly, const glm::vec3& normal);

// vr_permdecal_info: the layer's pages, atlas and stamps.
void info_f();

// The map's faces with a page baked, a bit a surface, into `bits` (`words` of them; VR_WorldMarkedSurfaces).
void markedFaces(unsigned* bits, int words);

// Saves: the stamps, then `live` (the live ring's marks not among them, settled), as the save's comment lines
// (VR_SaveDecalLines; valid until the next call); a save's read before its load (VR_ReadSaveInfo), baked again once its
// map has loaded (restore, once a frame: 1 if it baked them).
[[nodiscard]] const char* saveLines(const za::Vector<Stamp>& live);
void                      readSaveLines(const char* text);
int                       restore();

} // namespace qvr::permdecals
