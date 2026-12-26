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
	for (hdr = VR_AliasSurfaceFirst (ibuf.ent, mainhdr); hdr; hdr = VR_AliasSurfaceNext (ibuf.ent, mainhdr, hdr)) // QVR: a glove's shell first
	{
		const gltexture_t *skin = R_AliasSkinTexture (ibuf.ent, hdr, anim);
		if (!skin || !(which & (skin->flags & TEXPREF_ALPHAPIXELS ? ALIASSKINS_BLENDED : ALIASSKINS_SOLID)))
			continue;
		// A single surface's depth prepass already filled the textures for the shaded draw.
		if ((textured && (mainhdr->nextsurface || !a->binds[ALIASBIND_INSTANCES].r.size) && R_AliasTextures (mainhdr, hdr, anim, showtris))
			|| !a->binds[ALIASBIND_INSTANCES].r.size)
			a->binds[ALIASBIND_INSTANCES].r = qvk_upload (&ibuf.global, (uint32_t) (sizeof (ibuf.global) + sizeof (ibuf.inst[0]) * ibuf.count));
		R_AliasDrawSurf (a, hdr);
		drawn++;
	}
	return drawn;
}
