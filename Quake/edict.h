// edict.h -- the entity types (eval_t, edict_t), split from progs.h for the many files that only hold or read entities:
// progs.h (which includes this) adds the QuakeC VM, its macros and its calls, and an edit there recompiles only its own
// includers. A header that names edict_t includes this one. The types are Ironwail's, as they were.
#ifndef QUAKE_EDICT_H
#define QUAKE_EDICT_H

#include "common.h"   /* link_t */
#include "protocol.h" /* entity_state_t */
#include "progdefs.h" /* entvars_t; string_t, func_t (pr_comp.h) */

typedef union eval_s
{
	string_t	string;
	float		_float;
	float		vector[3];
	func_t		function;
	int		_int;
	int		edict;
} eval_t;

#define	MAX_ENT_LEAFS	32
typedef struct edict_s
{
	qboolean	free;			/* don't modify directly, use ED_AddToFreeList/ED_RemoveFromFreeList */
	link_t		freechain;
	link_t		area;			/* linked to a division node or leaf */
	int		areanode, areaslot;	/* QVR: and where in that node's array (world.c, SV_AreaEdictsUnordered) */

	int		num_leafs;
	int		leafnums[MAX_ENT_LEAFS];

	entity_state_t	baseline;
	unsigned char	alpha;			/* johnfitz -- hack to support alpha since it's not part of entvars_t */
	unsigned char	scale;			/* Quakespasm: added for model scale support. */
	qboolean	forcewater;			/* mod overrides waterlevel */
	qboolean	sendforcewater;		/* waterlevel override has changed and needs to be sent over to the client */
	qboolean	sendinterval;		/* johnfitz -- send time until nextthink to client for better lerp timing */
	float		oldframe;
	float		oldthinktime;

	// QVR: debug queries leave simulation state untouched

	float		freetime;		/* sv.time when the object was freed */
	unsigned int	vr_life;	/* QVR: which entity this is of all that ever had an edict (ED_NewLife; vr/vr_entref.hpp) */
	double		thinkcount;		/* QVR: its thinks run (SV_RunThink; the game's thinkcount: the armed grunts' census) */
	unsigned char	thinkdefer;	/* QVR: server frames its due think has waited (vr_think_spread: VR_ThinkSpreadDefer) */
	// QVR BEGIN: self-validating cached classname classification (vr_entclass.hpp)
	string_t	vr_cls_str;
	unsigned int	vr_cls_gen;
	unsigned char	vr_cls_kind;
	unsigned char	vr_cls_flags;
	// QVR END
	entvars_t	v;			/* C exported fields from progs */

	/* other fields from progs come immediately after */
} edict_t;

#define	EDICT_FROM_AREA(l)	STRUCT_FROM_LINK(l,edict_t,area)

#endif /* QUAKE_EDICT_H */
