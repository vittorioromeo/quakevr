// QVR: Mod_FileDamage, a model file's own numbers checked before anything is loaded from it. gl_model.c includes this file
// (one translation unit; not compiled on its own: Quake/vr/iw/README.md; IRONWAIL_DIFF.md).
//
// The game downloads community maps, and Quake's loaders follow the counts, offsets and indexes of a .bsp, .mdl, .spr or
// .md3 as they stand: a cut off or hostile file reads (or, by a triangle's vertex number, writes) outside its buffers. So
// everything a loader or a hull trace would follow is checked here, once, on the file as read. Only what would leave the
// file's or the model's own arrays is refused: maps in the wild break many smaller rules, and those still load.

static const char *Mod_Damage (const char *what, int index)
{
	return va ("%s (%d)", what, index);
}

// `count` records of `size` bytes at `ofs` lie inside `length` bytes (none: anywhere)
static qboolean Mod_Inside (int64_t ofs, int64_t count, int64_t size, int64_t length)
{
	return !count || (ofs >= 0 && count > 0 && ofs <= length && count <= (length - ofs) / size);
}

static int Mod_ReadInt (const byte *p)
{
	int v;
	memcpy (&v, p, sizeof (v));
	return LittleLong (v);
}

static int Mod_ReadShort (const byte *p)
{
	short v;
	memcpy (&v, p, sizeof (v));
	return LittleShort (v);
}

typedef struct
{
	const byte *nodes;
	int size, count;	// a record's bytes, how many
	int version;		// 0: shorts (BSP29, Quake 64), 1: 2PSB, 2: BSP2
	qboolean clip;		// clipnodes: a child below 0 is a contents, else a leaf
} mod_checktree_t;

// a node's child as the loaders read it: a node's number, or below 0 for a leaf or contents
static int Mod_CheckChild (const mod_checktree_t *t, int node, int side)
{
	const byte *p = t->nodes + (size_t)node * t->size + 4; // (after planenum)
	if (t->version)
		return Mod_ReadInt (p + side * 4);
	{
		const int v = (unsigned short)Mod_ReadShort (p + side * 2);
		return v < t->count ? v : v - 65536;
	}
}

// Every child a node or a way out, and no way back to a node above (the loaders and the traces would never end).
static const char *Mod_TreeDamage (const mod_checktree_t *t, const char *badchild, const char *loop)
{
	enum { NEW, OPEN, DONE };
	const char *bad = NULL;
	byte *state;
	int *stack;
	int root, depth;

	if (!t->count)
		return NULL;
	state = (byte *)VR_HeapCalloc (t->count, 1);
	stack = (int *)VR_HeapCalloc (t->count, sizeof (int)); // (a path without a loop is no longer than this)
	if (!state || !stack)
		Sys_Error ("Mod_TreeDamage: out of memory (%d nodes)", t->count);

	for (root = 0; root < t->count && !bad; root++)
	{
		if (state[root] != NEW)
			continue;
		stack[0] = root;
		state[root] = OPEN;
		for (depth = 1; depth && !bad;)
		{
			const int node = stack[depth - 1];
			int side, next = -1;
			for (side = 0; side < 2 && next < 0 && !bad; side++)
			{
				const int child = Mod_CheckChild (t, node, side);
				if (child >= t->count)
					bad = Mod_Damage (badchild, node);
				else if (child >= 0 && state[child] == OPEN)
					bad = Mod_Damage (loop, node);
				else if (child >= 0 && state[child] == NEW)
					next = child;
			}
			if (next >= 0)
			{
				state[next] = OPEN;
				stack[depth++] = next;
			}
			else
			{
				state[node] = DONE;
				depth--;
			}
		}
	}
	VR_HeapFree (stack);
	VR_HeapFree (state);
	return bad;
}

static const char *Mod_TexturesDamage (const byte *lump, int length)
{
	int i, count;

	if (!length)
		return NULL;
	if (length < 4 || !Mod_Inside (4, count = Mod_ReadInt (lump), 4, length))
		return Mod_Damage ("more textures than the file holds", length < 4 ? 0 : count);
	for (i = 0; i < count; i++)
	{
		const int ofs = Mod_ReadInt (lump + 4 + i * 4);
		if (ofs == -1)
			continue;
		if (!Mod_Inside (ofs, 1, sizeof (miptex_t), length))
			return Mod_Damage ("a texture outside the file", i);
		if ((unsigned)Mod_ReadInt (lump + ofs + 16) > 16384 || (unsigned)Mod_ReadInt (lump + ofs + 20) > 16384)
			return Mod_Damage ("a texture of an impossible size", i);
	}
	return NULL;
}

static const char *Mod_LeafsDamage (const byte *leafs, int size, int count, int version, int nummarks)
{
	int i;

	if (!count)
		return Mod_Damage ("no leaves", 0);
	for (i = 0; i < count; i++)
	{
		const byte *leaf = leafs + (size_t)i * size;
		const byte *marks = leaf + (version == 2 ? 32 : 20); // (after contents, visofs and the bounds)
		const int first = version ? Mod_ReadInt (marks) : (unsigned short)Mod_ReadShort (marks);
		const int num = version ? Mod_ReadInt (marks + 4) : (unsigned short)Mod_ReadShort (marks + 2);
		if (Mod_ReadInt (leaf) >= 0) // (it would be taken for a node)
			return Mod_Damage ("a leaf without contents", i);
		if (Mod_ReadInt (leaf + 4) < -1)
			return Mod_Damage ("a leaf's visibility before the file's", i);
		if (!Mod_Inside (first, num, 1, nummarks))
			return Mod_Damage ("a leaf's faces past the list's end", i);
	}
	return NULL;
}

// a lump's record in each version: BSP29 and Quake 64, 2PSB, BSP2 (1: counted in bytes)
static const byte mod_lumpsize[3][HEADER_LUMPS] = {
	// entities, planes, textures, vertexes, vis, nodes, texinfo, faces, light, clipnodes, leafs, marks, edges, surfedges, models
	{1, sizeof (dplane_t), 1, sizeof (dvertex_t), 1, sizeof (dsnode_t), sizeof (texinfo_t), sizeof (dsface_t), 1,
	 sizeof (dsclipnode_t), sizeof (dsleaf_t), 2, sizeof (dsedge_t), 4, sizeof (dmodel_t)},
	{1, sizeof (dplane_t), 1, sizeof (dvertex_t), 1, sizeof (dl1node_t), sizeof (texinfo_t), sizeof (dlface_t), 1,
	 sizeof (dlclipnode_t), sizeof (dl1leaf_t), 4, sizeof (dledge_t), 4, sizeof (dmodel_t)},
	{1, sizeof (dplane_t), 1, sizeof (dvertex_t), 1, sizeof (dl2node_t), sizeof (texinfo_t), sizeof (dlface_t), 1,
	 sizeof (dlclipnode_t), sizeof (dl2leaf_t), 4, sizeof (dledge_t), 4, sizeof (dmodel_t)},
};

static const char *Mod_BrushFileDamage (const byte *file, int64_t length)
{
	const byte *lump[HEADER_LUMPS];
	int num[HEADER_LUMPS];
	mod_checktree_t tree;
	const char *bad;
	int i, j, version;

	if (length < (int64_t)sizeof (dheader_t))
		return Mod_Damage ("cut off", (int)length);
	switch (Mod_ReadInt (file))
	{
	case BSP2VERSION_2PSB: version = 1; break;
	case BSP2VERSION_BSP2: version = 2; break;
	case BSPVERSION: case BSPVERSION_QUAKE64: version = 0; break;
	default: return NULL; // (Mod_LoadBrushModel tells which versions it knows)
	}
	for (i = 0; i < HEADER_LUMPS; i++)
	{
		const int ofs = Mod_ReadInt (file + 4 + i * 8), len = Mod_ReadInt (file + 8 + i * 8);
		if (len % mod_lumpsize[version][i])
			return Mod_Damage ("a part of an odd size", i);
		if (!Mod_Inside (ofs, len, 1, length))
			return Mod_Damage ("cut off: a part past the file's end", i);
		lump[i] = file + (len ? ofs : 0);
		num[i] = len / mod_lumpsize[version][i];
	}
	if (!num[LUMP_MODELS] || !num[LUMP_PLANES] || !num[LUMP_NODES])
		return Mod_Damage ("no model, planes or nodes", num[LUMP_MODELS]);

	if ((bad = Mod_TexturesDamage (lump[LUMP_TEXTURES], num[LUMP_TEXTURES])) != NULL)
		return bad;
	for (i = 0; i < num[LUMP_EDGES] * 2; i++)
	{
		const int v = version ? Mod_ReadInt (lump[LUMP_EDGES] + i * 4) : (unsigned short)Mod_ReadShort (lump[LUMP_EDGES] + i * 2);
		if (v < 0 || v >= num[LUMP_VERTEXES])
			return Mod_Damage ("an edge's vertex is not there", i / 2);
	}
	for (i = 0; i < num[LUMP_SURFEDGES]; i++)
	{
		const int e = Mod_ReadInt (lump[LUMP_SURFEDGES] + i * 4);
		if (e >= num[LUMP_EDGES] || e <= -num[LUMP_EDGES])
			return Mod_Damage ("a face's edge is not there", i);
	}
	for (i = 0; i < num[LUMP_FACES]; i++)
	{
		const byte *f = lump[LUMP_FACES] + (size_t)i * mod_lumpsize[version][LUMP_FACES];
		const int plane = version ? Mod_ReadInt (f) : Mod_ReadShort (f);
		const int first = Mod_ReadInt (f + (version ? 8 : 4));
		const int edges = version ? Mod_ReadInt (f + 12) : Mod_ReadShort (f + 8);
		const int texinfo = version ? Mod_ReadInt (f + 16) : Mod_ReadShort (f + 10);
		if (!Mod_Inside (plane, 1, 1, num[LUMP_PLANES]))
			return Mod_Damage ("a face's plane is not there", i);
		if (!Mod_Inside (texinfo, 1, 1, num[LUMP_TEXINFO]))
			return Mod_Damage ("a face's texture is not there", i);
		if (edges > 0 && !Mod_Inside (first, edges, 1, num[LUMP_SURFEDGES]))
			return Mod_Damage ("a face's edges are not there", i);
	}
	for (i = 0; i < num[LUMP_MARKSURFACES]; i++)
	{
		const byte *m = lump[LUMP_MARKSURFACES];
		if (!Mod_Inside (version ? Mod_ReadInt (m + i * 4) : (unsigned short)Mod_ReadShort (m + i * 2), 1, 1, num[LUMP_FACES]))
			return Mod_Damage ("a leaf's face is not there", i);
	}
	if ((bad = Mod_LeafsDamage (lump[LUMP_LEAFS], mod_lumpsize[version][LUMP_LEAFS], num[LUMP_LEAFS], version, num[LUMP_MARKSURFACES])) != NULL)
		return bad;

	tree.version = version;
	for (i = 0; i < num[LUMP_NODES]; i++)
	{
		const byte *n = lump[LUMP_NODES] + (size_t)i * mod_lumpsize[version][LUMP_NODES];
		const byte *faces = n + (version == 2 ? 36 : version ? 24 : 20);
		const int first = version ? Mod_ReadInt (faces) : (unsigned short)Mod_ReadShort (faces);
		const int count = version ? Mod_ReadInt (faces + 4) : (unsigned short)Mod_ReadShort (faces + 2);
		if (!Mod_Inside (Mod_ReadInt (n), 1, 1, num[LUMP_PLANES]))
			return Mod_Damage ("a node's plane is not there", i);
		if (!Mod_Inside (first, count, 1, num[LUMP_FACES]))
			return Mod_Damage ("a node's faces are not there", i);
	}
	tree.nodes = lump[LUMP_NODES];
	tree.size = mod_lumpsize[version][LUMP_NODES];
	tree.count = num[LUMP_NODES];
	if ((bad = Mod_TreeDamage (&tree, "a node's child is not there", "a node leads back to itself")) != NULL)
		return bad;
	tree.nodes = lump[LUMP_CLIPNODES];
	tree.size = mod_lumpsize[version][LUMP_CLIPNODES];
	tree.count = num[LUMP_CLIPNODES];
	if ((bad = Mod_TreeDamage (&tree, "a clipnode's child is not there", "a clipnode leads back to itself")) != NULL)
		return bad;

	for (i = 0; i < num[LUMP_MODELS]; i++)
	{
		const byte *m = lump[LUMP_MODELS] + (size_t)i * sizeof (dmodel_t);
		if (Mod_ReadInt (m + 36) >= num[LUMP_NODES])
			return Mod_Damage ("a brush model's nodes are not there", i);
		for (j = 1; j < 3 && num[LUMP_CLIPNODES]; j++) // (hulls 1 and 2, the ones used; a map without clipnodes has 0 there)
			if (Mod_ReadInt (m + 36 + j * 4) >= num[LUMP_CLIPNODES])
				return Mod_Damage ("a brush model's clipnodes are not there", i);
		if (!Mod_Inside (1, Mod_ReadInt (m + 52), 1, num[LUMP_LEAFS]))
			return Mod_Damage ("a brush model's leaves are not there", i);
		if (!Mod_Inside (Mod_ReadInt (m + 56), Mod_ReadInt (m + 60), 1, num[LUMP_FACES]))
			return Mod_Damage ("a brush model's faces are not there", i);
	}
	return NULL;
}

static const char *Mod_AliasFileDamage (const byte *file, int64_t length)
{
	const byte *end = file + length, *p = file + sizeof (mdl_t);
	const mdl_t *m = (const mdl_t *)file;
	int64_t skin, pose;
	int i, j, numverts, numtris, numskins, numframes, poses = 0;

	if (length < (int64_t)sizeof (mdl_t))
		return Mod_Damage ("cut off", (int)length);
	if (LittleLong (m->version) != ALIAS_VERSION)
		return NULL; // (Mod_LoadAliasModel's own message)
	numskins = LittleLong (m->numskins);
	numverts = LittleLong (m->numverts);
	numtris = LittleLong (m->numtris);
	numframes = LittleLong (m->numframes);
	if (numskins < 1 || numskins > MAX_SKINS)
		return Mod_Damage ("an impossible number of skins", numskins);
	if (numverts < 1 || numverts > MAXALIASVERTS)
		return Mod_Damage ("an impossible number of vertices", numverts);
	if (numtris < 1 || numframes < 1 || numframes > MAXALIASFRAMES)
		return Mod_Damage ("no triangles, or an impossible number of frames", numframes);
	if (LittleLong (m->skinwidth) < 1 || LittleLong (m->skinwidth) > 16384 || LittleLong (m->skinheight) < 1 || LittleLong (m->skinheight) > 16384)
		return Mod_Damage ("a skin of an impossible size", LittleLong (m->skinwidth));
	skin = (int64_t)LittleLong (m->skinwidth) * LittleLong (m->skinheight);
	pose = sizeof (daliasframe_t) + (int64_t)numverts * sizeof (trivertx_t);

	for (i = 0; i < numskins; i++)
	{
		int count = 1;
		if (end - p < 8)
			return Mod_Damage ("cut off in its skins", i);
		if (Mod_ReadInt (p) != ALIAS_SKIN_SINGLE)
		{
			count = Mod_ReadInt (p + 4);
			p += sizeof (daliasskingroup_t);
			if (count < 1 || !Mod_Inside (sizeof (daliasskintype_t), count, sizeof (daliasskininterval_t), end - p))
				return Mod_Damage ("cut off in its skins", i);
			p += (int64_t)count * sizeof (daliasskininterval_t);
		}
		p += sizeof (daliasskintype_t);
		if (!Mod_Inside (0, count, skin, end - p))
			return Mod_Damage ("cut off in its skins", i);
		p += count * skin;
	}
	if (!Mod_Inside (0, numverts, sizeof (stvert_t), end - p))
		return Mod_Damage ("cut off in its vertices", numverts);
	p += (int64_t)numverts * sizeof (stvert_t);
	if (!Mod_Inside (0, numtris, sizeof (dtriangle_t), end - p))
		return Mod_Damage ("cut off in its triangles", numtris);
	for (i = 0; i < numtris; i++, p += sizeof (dtriangle_t))
		for (j = 1; j < 4; j++)
			if (!Mod_Inside (Mod_ReadInt (p + j * 4), 1, 1, numverts))
				return Mod_Damage ("a triangle's vertex is not there", i);
	for (i = 0; i < numframes; i++)
	{
		int count = 1;
		if (end - p < 8)
			return Mod_Damage ("cut off in its frames", i);
		if (Mod_ReadInt (p) != ALIAS_SINGLE)
		{
			count = Mod_ReadInt (p + 4);
			p += sizeof (daliasgroup_t);
			if (count < 1 || !Mod_Inside (sizeof (daliasframetype_t), count, sizeof (daliasinterval_t), end - p))
				return Mod_Damage ("cut off in its frames", i);
			p += (int64_t)count * sizeof (daliasinterval_t);
		}
		p += sizeof (daliasframetype_t);
		if (!Mod_Inside (0, count, pose, end - p) || (poses += count) > MAXALIASFRAMES)
			return Mod_Damage ("cut off in its frames, or too many", i);
		p += count * pose;
	}
	return NULL;
}

static const char *Mod_SpriteFileDamage (const byte *file, int64_t length)
{
	const byte *end = file + length, *p = file + sizeof (dsprite_t);
	int i, j, numframes;

	if (length < (int64_t)sizeof (dsprite_t))
		return Mod_Damage ("cut off", (int)length);
	if (Mod_ReadInt (file + 4) != SPRITE_VERSION)
		return NULL; // (Mod_LoadSpriteModel's own message)
	numframes = LittleLong (((const dsprite_t *)file)->numframes);
	if (numframes < 1 || numframes > length)
		return Mod_Damage ("an impossible number of frames", numframes);
	for (i = 0; i < numframes; i++)
	{
		int count = 1;
		if (end - p < 8)
			return Mod_Damage ("cut off in its frames", i);
		if (Mod_ReadInt (p) != SPR_SINGLE)
		{
			count = Mod_ReadInt (p + 4);
			p += sizeof (dspritegroup_t);
			if (count < 1 || !Mod_Inside (sizeof (dspriteframetype_t), count, sizeof (dspriteinterval_t), end - p))
				return Mod_Damage ("cut off in its frames", i);
			p += (int64_t)count * sizeof (dspriteinterval_t);
		}
		p += sizeof (dspriteframetype_t);
		for (j = 0; j < count; j++)
		{
			int width, height;
			if (end - p < (int64_t)sizeof (dspriteframe_t))
				return Mod_Damage ("cut off in its frames", i);
			width = Mod_ReadInt (p + 8);
			height = Mod_ReadInt (p + 12);
			p += sizeof (dspriteframe_t);
			if (width < 1 || width > 16384 || height < 1 || height > 16384 || !Mod_Inside (0, (int64_t)width * height, 1, end - p))
				return Mod_Damage ("cut off in its pictures", i);
			p += (int64_t)width * height;
		}
	}
	return NULL;
}

static const char *Mod_MD3FileDamage (const byte *file, int64_t length)
{
	md3Header_t h;
	int64_t at;
	int i, j;

	if (length < (int64_t)sizeof (h))
		return Mod_Damage ("cut off", (int)length);
	memcpy (&h, file, sizeof (h));
	h.numFrames = LittleLong (h.numFrames);
	h.numSurfaces = LittleLong (h.numSurfaces);
	if (h.numFrames < 1 || h.numFrames > MAXALIASFRAMES || h.numSurfaces < 1)
		return Mod_Damage ("an impossible number of frames or surfaces", h.numFrames);
	at = LittleLong (h.ofsSurfaces);
	for (i = 0; i < h.numSurfaces; i++)
	{
		md3Surface_t s;
		int64_t left;
		int verts, tris;
		if (!Mod_Inside (at, 1, sizeof (s), length))
			return Mod_Damage ("cut off in its surfaces", i);
		memcpy (&s, file + at, sizeof (s));
		left = length - at;
		verts = LittleLong (s.numVerts);
		tris = LittleLong (s.numTriangles);
		if (verts < 1 || verts > 65535 || !Mod_Inside (LittleLong (s.ofsTriangles), tris, sizeof (md3Triangle_t), left) ||
			!Mod_Inside (LittleLong (s.ofsSt), verts, sizeof (md3TexCoord_t), left) ||
			!Mod_Inside (LittleLong (s.ofsXyzNormal), (int64_t)verts * h.numFrames, sizeof (md3Vertex_t), left) ||
			!Mod_Inside (LittleLong (s.ofsShaders), LittleLong (s.numShaders), MAX_QPATH + 4, left))
			return Mod_Damage ("cut off in a surface", i);
		for (j = 0; j < tris * 3; j++)
			if (!Mod_Inside (Mod_ReadInt (file + at + LittleLong (s.ofsTriangles) + (int64_t)j * 4), 1, 1, verts))
				return Mod_Damage ("a triangle's vertex is not there", j / 3);
		if (LittleLong (s.ofsEnd) < 0)
			return Mod_Damage ("a surface before the last", i);
		at += LittleLong (s.ofsEnd);
	}
	return NULL;
}

/*
=================
Mod_FileDamage

What is wrong with a model file's numbers (the first thing found), or NULL: it can be loaded. `file` as read, not swapped.
=================
*/
static const char *Mod_FileDamage (const byte *file, int64_t length)
{
	if (length < 8)
		return Mod_Damage ("cut off", (int)length);
	switch (Mod_ReadInt (file))
	{
	case IDPOLYHEADER: return Mod_AliasFileDamage (file, length);
	case IDSPRITEHEADER: return Mod_SpriteFileDamage (file, length);
	case MD3_IDENT: return Mod_MD3FileDamage (file, length);
	default: return Mod_BrushFileDamage (file, length);
	}
}
