// Quake/r_passes_local.h -- between r_passes.c, its test r_passes_test.c, and gl_rmain.c. Nobody else includes it.
#pragma once
#include "q_defs.h"
#include "r_passes.h"
#ifndef QVR_RELEASE
bool R_TestPostInputs (void);
bool R_TestClusterSelection (void);
bool R_TestAliasOIT (void);
#endif

// What runs between the scene's passes, each with a hook of its own in r_passes.h.
typedef enum { R_IN_DISTANCES, R_IN_OPAQUE, R_IN_HALFSUN, R_IN_HALFPARTICLES, R_IN_HAZE, R_IN_TRAILS, R_IN_UNDER, R_IN_TEMPORAL, R_IN_BLOOM, R_IN_COUNT } r_between_t;
// Whose turn it is to draw a mark: the scene's passes and a direct view's steps by their number from 0 on, then these.
enum { R_MARK_OIT = 8, R_MARK_WASH, R_MARK_POST };

// -vkallpasses (developer builds). Every pass of every view exists then: what nobody really wants, the test does in its place.
// bare: a view that the test made up itself. No hook is called for it, `want` says which passes it has.
typedef struct
{
	bool bare;
	uint32_t want;												 // bits of r_between_t, and:
	bool foam, late, oit, wash;
	void (*between) (r_view_t *v, r_between_t what);			 // instead of a hook that wasn't asked for
	void (*mark) (qvk_cmd *c, const r_view_t *v, int number, int tile_reads); // the pass's test triangle, last in it; tile_reads: qvk_pass's
	void (*turn) (const char *hook);							 // bare: this one's NAME_Draw would be called now
} r_passtest_t;
extern const r_passtest_t *r_passtest; // NULL: play

qboolean R_IsViewModelVisible (void);
void R_PassesTestInit (void);  // the command and the switch
void R_PassesTestFrame (void); // once, before the first view is drawn
int R_PassesTestGates (const r_view_t *of, r_view_t *out, int max); // `vr_allpasses gates`: a gate for each eye that is none of the map's (VR_PortalViews asks)
void R_FreeSideTargets (void); // all of r_passes.c's own; the next view makes what it needs
#define R_IDLE_FRAMES 300	   // a target that no view used for so long goes. Not at once: a flash of damage, a seat under water come and go
void R_TrimSideTargets (void); // R_TrimTargets' part of r_passes.c
extern bool r_passlisting;
void R_PassListPrint (bool on); // each pass that begins from now on, a line
