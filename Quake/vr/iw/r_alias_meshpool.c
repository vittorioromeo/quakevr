// QVR: a batch's draws: its mesh in its pool (questopt5-12), its instances' textures, its surfaces.
// Included by r_alias.c (one translation unit). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// A batch's draw: its state and what it reads, the same for all its surfaces but for the instances' textures
enum { ALIASBIND_INSTANCES, ALIASBIND_POSES, ALIASBIND_FRACS, ALIASBIND_REST, ALIASBIND_SWINGS, ALIASBIND_DENTS, ALIASBIND_BARRELS, ALIASBIND_HUM,
	ALIASBIND_MOTIONCUR, ALIASBIND_MOTIONPREV, ALIASBIND_FACES, ALIASBIND_COUNT };
static const uint8_t aliasslots[ALIASBIND_COUNT] = {1, 2, 11, 8, 9, 12, 15, 4, 13, 14, 7}; // alias.vert's and alias.frag's numbers
typedef struct
{
	qvk_cmd			*c;
	qvk_state		state;
	bool			motionPending; // the shaded pass writes motion, possibly after a depth prepass
	qvk_draw_desc	d;
	qvk_bind		binds[ALIASBIND_COUNT];
	float			clip[4];	// every alias program's whole block: ShadowClip
} aliasdraw_t;

// Every model is drawn from its buffer's start by base vertex, a pool's or its own (gl_mesh.c): consecutive batches of one
// pool keep the vertices, the indices and the poses bound.
static void R_AliasMesh (const qmodel_t *model, const aliashdr_t *mainhdr, int poseverttype, aliasdraw_t *a)
{
	const qboolean iqm = poseverttype == PV_IQM;

	a->state.vertex = iqm ? QVK_V_IQM : QVK_V_MDL;
	a->d.vertices[0] = qvk_all (model->meshvbo);
	a->d.indices = qvk_all (model->meshindexesvbo);
	a->d.indexbytes = sizeof (unsigned short);
	a->d.base = (int32_t) (iqm ? mainhdr->vbovertofs / (intptr_t) sizeof (iqmvert_t) : mainhdr->vbostofs / (intptr_t) sizeof (meshst_t));
}

// A vertex-animated model's poses: the whole buffer, read from their first element (BatchPoseBase, BatchFracBase)
static void R_AliasPoses (const aliashdr_t *mainhdr, int poseverttype, aliasdraw_t *a, unsigned *posebase, unsigned *fracbase)
{
	a->binds[ALIASBIND_POSES].r = a->d.vertices[0]; // R_AliasMesh already looked up the whole buffer
	*posebase = (unsigned) (mainhdr->vbovertofs / (intptr_t) sizeof (meshxyz_t));
	if (poseverttype != PV_QUAKE1)
		return;
	a->binds[ALIASBIND_FRACS].r = a->d.vertices[0]; // the dequantised offsets (vr/vr_mdldequant.cpp)
	*fracbase = (unsigned) (mainhdr->vbofracofs / (intptr_t) sizeof (unsigned));
}

static void R_AliasDrawSurf (aliasdraw_t *a, const aliashdr_t *hdr)
{
	a->d.first = (uint32_t) (hdr->eboofs / (intptr_t) sizeof (unsigned short));
	a->d.count = (uint32_t) hdr->numindexes;
	qvk_draw (a->c, &a->d);
}

// QVR: a surface's skin (NULL: it isn't drawn)
static gltexture_t *R_AliasSkinTexture (const entity_t *e, const aliashdr_t *hdr, int anim)
{
	int skinnum = e->skinnum;
	if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
	return hdr->gltextures[skinnum][anim];
}

/*
=================
R_AliasTextures -- QVR

What the surface's instances sample (instances.glsl, ALIAS_TEX_*): each its own skin. True when it isn't what they have
=================
*/
static qboolean R_AliasTextures (const aliashdr_t *mainhdr, const aliashdr_t *hdr, int anim, qboolean showtris)
{
	const qboolean	bare = showtris || aliasxray || r_lightmap_cheatsafe;
	const entity_t	*last = NULL;
	uint32_t		textures[8] = {0};
	qboolean		changed = false;
	int				i, skinnum;

	for (i = 0; i < ibuf.count; i++)
	{
		const entity_t *e = aliasinstents[i];
		const qboolean player = hdr == mainhdr && e->colormap != vid.colormap && !gl_nocolors.value && CL_IsPlayerEnt (e);
		if (!last || last->skinnum != e->skinnum || player) // (the same model with the same skin: what the instance before it has)
		{
			gltexture_t *skin, *fullbright, *skinmask = blacktexture, *glovepaint[3] = {greytexture, greytexture, blacktexture};
			skinnum = e->skinnum;
			if ((skinnum >= hdr->numskins) || (skinnum < 0)) skinnum = 0;
			skin = hdr->gltextures[skinnum][anim];
			fullbright = hdr->fbtextures[skinnum][anim];
			textures[2] = TexMgr_Use (TexMgr_NormalMap (bare ? NULL : skin)); // QVR
			if (player)
				skin = playertextures[e - cl_entities - 1];
			if (!gl_fullbrights.value || !fullbright) fullbright = blacktexture;
			if (r_lightmap_cheatsafe) { skin = greytexture; fullbright = blacktexture; }
			if (showtris) { skin = blacktexture; fullbright = whitetexture; }
			if (aliasxray) { skin = blacktexture; fullbright = blacktexture; } // QVR: its glow only (the rest black: adds nothing)
			if (aliasneeds & 1) // VR_AliasPlainNeeds: only the skin branch in alias/light.glsl reads these four
			{
				if (!bare)
					skinmask = VR_AliasSkinMask (e);
				VR_AliasGlovePaint (e, glovepaint);
			}
			if (vr_sightprobe && !i) // QVR (sightmixed): the test's probe of the sights' images each view binds
				VR_SightProbeBound (skin, fullbright);
			textures[0] = TexMgr_Use (skin);
			textures[1] = TexMgr_Use (fullbright);
			textures[3] = TexMgr_Use (skinmask);
			textures[4] = TexMgr_Use (glovepaint[0]);
			textures[5] = TexMgr_Use (glovepaint[1]);
			textures[6] = TexMgr_Use (glovepaint[2]);
			last = player ? NULL : e;
		}
		changed = changed || memcmp (ibuf.inst[i].textures, textures, sizeof (textures));
		memcpy (ibuf.inst[i].textures, textures, sizeof (textures));
	}
	return changed;
}

/*
=================
R_AliasDrawSurfs -- QVR

The batch's surfaces with solid skins, those with blended texels (TEXPREF_ALPHAPIXELS), or all. `textured`: their skins are
sampled, so a surface with others than the instances have now takes a copy of them
=================
*/
enum { ALIASSKINS_SOLID = 1, ALIASSKINS_BLENDED = 2, ALIASSKINS_ALL = 3 };
static int R_AliasDrawSurfs (aliasdraw_t *a, aliashdr_t *mainhdr, int which, qboolean textured, qboolean showtris, int anim)
{
	aliashdr_t *hdr;
	int drawn = 0;
	// gl_mesh.c offsets each surface's indices by the preceding packed vertex counts.
	// All surfaces of an instance use the same motion buffer range, each its own vertices.
	bool separate = false;
	for (hdr = VR_AliasSurfaceFirst (ibuf.ent, mainhdr); hdr; hdr = VR_AliasSurfaceNext (ibuf.ent, mainhdr, hdr)) // QVR: a glove's shell first
	{
		const gltexture_t *skin = R_AliasSkinTexture (ibuf.ent, hdr, anim);
		if (!skin || !(which & (skin->flags & TEXPREF_ALPHAPIXELS ? ALIASSKINS_BLENDED : ALIASSKINS_SOLID)))
			continue;
		if (a->motionPending && which == ALIASSKINS_SOLID)
		{
			// Only book slots for surfaces the shaded pass will draw. Its depth prepass
			// selects the same solid skins and can share the instance upload.
			a->motionPending = false;
			VR_TemporalPositions (aliasinstents, ibuf.inst[0].motion, (int) sizeof (ibuf.inst[0]), ibuf.count,
				&a->binds[ALIASBIND_MOTIONCUR].r, &a->binds[ALIASBIND_MOTIONPREV].r);
		}
		if (!drawn && mainhdr->nextsurface && (a->state.flags & QVK_MOTION))
			separate = qvk_label_disjoint_vertices (a->c, a->binds[ALIASBIND_MOTIONCUR].r);
		// A single surface's depth prepass already filled the textures for the shaded draw.
		if ((textured && (mainhdr->nextsurface || !a->binds[ALIASBIND_INSTANCES].r.size) && R_AliasTextures (mainhdr, hdr, anim, showtris))
			|| !a->binds[ALIASBIND_INSTANCES].r.size)
			a->binds[ALIASBIND_INSTANCES].r = qvk_upload (&ibuf.global, (uint32_t) (sizeof (ibuf.global) + sizeof (ibuf.inst[0]) * ibuf.count));
		R_AliasDrawSurf (a, hdr);
		drawn++;
	}
	if (separate)
		qvk_label_end (a->c);
	return drawn;
}

// Consecutive single-surface opaque casters from the same mesh pool. Each light still selects
// its faces. Its commands point into one list of (pose base, fraction base, instance/face ...).
// Only the instance rows span lights, and only while R_AliasDepthCacheBegin's entries are valid.
typedef struct {
	uint32_t count, instances, first;
	int32_t base;
	uint32_t firstinstance;
} alias_shadow_cmd_t;
_Static_assert (sizeof (alias_shadow_cmd_t) == 20, "indexed indirect command");

typedef struct alias_shadow_group_s {
	aliasdraw_t draw;
	alias_shadow_cmd_t commands[64];
	int count, words;
	struct {
		float viewproj[6][16];
		uint32_t data[2 + 6 * MAX_ALIAS_INSTANCES];
	} faces;
} alias_shadow_group_t;

static void R_AliasSubmitShadows (void)
{
	alias_shadow_group_t *g = aliasfacebuf.group;
	aliasdraw_t *a;
	if (!g || !g->count)
		return;

	a = &g->draw;
	a->d.state = &a->state;
	a->d.block = a->clip;
	a->d.storage = a->binds;
	a->binds[ALIASBIND_INSTANCES].r = aliasfacebuf.instances;
	a->binds[ALIASBIND_INSTANCES].r.size = (uint32_t) (sizeof (aliasglobal_t) + aliasfacebuf.rows * sizeof (aliasinstance_t));
	a->binds[ALIASBIND_FACES].r = qvk_upload (&g->faces, (uint32_t) (sizeof (g->faces.viewproj) + g->words * sizeof (uint32_t)));
	if (g->count == 1)
	{
		a->d.count = g->commands[0].count;
		a->d.first = g->commands[0].first;
		a->d.firstinstance = g->commands[0].firstinstance;
	}
	else
	{
		a->d.indirect = qvk_upload (g->commands, (uint32_t) (g->count * sizeof (g->commands[0])));
		a->d.numindirect = (uint32_t) g->count;
	}
	qvk_constants (QVK_SET_NO_MOTION);
	qvk_draw (a->c, &a->d);
	aliasfacebuf.commands += g->count;
	aliasfacebuf.submits++;
	g->count = g->words = 0;
}

static qboolean R_AliasShadowCompatible (const aliasdraw_t *a, const aliasdraw_t *b)
{
	int i;
	if (a->c != b->c || a->d.zrange != b->d.zrange || memcmp (&a->state, &b->state, sizeof (a->state)) ||
		memcmp (a->clip, b->clip, sizeof (a->clip)) || a->d.vertices[0].buf.id != b->d.vertices[0].buf.id ||
		a->d.indices.buf.id != b->d.indices.buf.id)
		return false; // R_AliasMesh binds the entire vertex and index buffers
	for (i = ALIASBIND_POSES; i < ALIASBIND_FACES; i++)
		if (memcmp (&a->binds[i].r, &b->binds[i].r, sizeof (qvk_range)))
			return false;
	return true;
}

static qboolean R_AliasGroupShadow (aliasdraw_t *a, const aliashdr_t *hdr, int anim)
{
	alias_shadow_group_t *g = aliasfacebuf.group;
	int i, need = 0;
	uint32_t first;
	byte *dst;

	// A single mesh with a skin draws once, in either the solid or blended depth pass.
	// Keep IQM, per-batch swing offsets, missing cache entries and the overflow path unchanged.
	if (!g || ibuf.posed || (hdr->poseverttype != PV_QUAKE1 && hdr->poseverttype != PV_MD3) ||
		hdr->nextsurface || !R_AliasSkinTexture (ibuf.ent, hdr, anim))
		return false;
	for (i = 0; i < ibuf.count; i++)
	{
		const aliasdepthentry_t *s = aliasfacebuf.slots[i];
		if (!s || s->gen != aliasdepthgen || s->ent != aliasinstents[i] || !s->instok || s->smoothrows ||
			!ENTALPHA_OPAQUE (aliasinstents[i]->alpha))
			return false;
		need += !s->gpurow;
	}
	if (aliasfacebuf.rows + need > aliasfacebuf.capacity)
		return false;

	if (g->count && (g->count == countof (g->commands) || g->words + 2 + a->d.instances > countof (g->faces.data) ||
		!R_AliasShadowCompatible (&g->draw, a)))
		R_AliasSubmitShadows ();
	if (need)
	{
		// Append only. Earlier commands bind just the prefix that existed at their submission.
		if (!aliasfacebuf.rows)
			aliasfacebuf.instances = qvk_upload (NULL, (uint32_t) (sizeof (aliasglobal_t) + aliasfacebuf.capacity * sizeof (aliasinstance_t)));
		dst = (byte *) qvk_ptr (aliasfacebuf.instances);
		if (!dst)
			return false;
		if (!aliasfacebuf.rows)
			memset (dst, 0, sizeof (aliasglobal_t)); // mesh offsets come from the command and face list
		for (i = 0; i < ibuf.count; i++)
		{
			aliasdepthentry_t *s = aliasfacebuf.slots[i];
			if (!s->gpurow)
			{
				memcpy (dst + sizeof (aliasglobal_t) + aliasfacebuf.rows * sizeof (aliasinstance_t), &ibuf.inst[i], sizeof (aliasinstance_t));
				s->gpurow = ++aliasfacebuf.rows;
			}
		}
	}

	aliasfacebuf.uses += ibuf.count;
	if (!g->count)
		g->draw = *a; // rebind its self-pointers at submission
	g->faces.data[g->words++] = ibuf.global.posebase;
	g->faces.data[g->words++] = ibuf.global.fracbase;
	first = (uint32_t) g->words;
	for (i = 0; i < (int) a->d.instances; i++)
	{
		uint32_t face = aliasfacebuf.draws[i];
		g->faces.data[g->words++] = (face & 0xffff0000u) | (uint32_t) (aliasfacebuf.slots[face & 0xffffu]->gpurow - 1);
	}
	g->commands[g->count++] = (alias_shadow_cmd_t) {
		(uint32_t) hdr->numindexes, a->d.instances, (uint32_t) (hdr->eboofs / (intptr_t) sizeof (unsigned short)), a->d.base, first};
	return true;
}
