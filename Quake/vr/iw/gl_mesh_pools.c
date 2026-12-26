// QVR: questopt5-12: the alias models' mesh pools.
// Moved as it was out of gl_mesh.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
QVR (questopt5-12): the alias models' mesh pools

Every alias model's vertices (its poses, texture coordinates, dequantised offsets or bone poses) and indices in a block
of one of a few large buffers, so that consecutive batches keep the same vertex and index buffer and the same vertex
attributes: R_FlushAliasInstances draws them by base vertex (the shader's BatchBaseVertex taken off gl_VertexIndex). A
block's offsets are kept to MESH_ALIGN and the vertex strides (r_alias_pool 0: each model its own two buffers,
as before; changing it uploads the loaded models again). A model too big for a pool, or with no room left, gets its own.
================
*/
#define MESHPOOL_MAX		8
#define MESHPOOL_SIZE		(64 * 1024 * 1024)
#define MESHPOOL_FREE_MAX	512
#define MESH_ALIGN			256	// what a range bound as storage starts at (the most that a device may ask for)
#define MESHPOOL_RESTING_MAX	512

qmodel_t *Mod_KnownModel (int i); // gl_model.c

typedef struct
{
	int		ofs;
	int		size;
} meshrange_t;

typedef struct
{
	qvk_buffer	buffer;
	int			size;
	int			used;		// bytes in blocks
	int			blocks;
	int			numfree;
	meshrange_t	free[MESHPOOL_FREE_MAX]; // in offset order, none touching
} meshpool_t;

static meshpool_t	meshpools[MESHPOOL_MAX];	// seat-shared: the device's buffers, as the models' own
static int			nummeshpools;				// seat-shared: (meshpools)
static int			meshpool_own;				// seat-shared: models uploaded to their own buffers (r_alias_pool 0, too big, no room)
static int			meshpool_lost;				// seat-shared: bytes lost to a full free list

// QVR (geomodquest2): a block's bytes are copied before all of a frame's passes (qvk_buffer_write), after the frames
// before are done with them. What this frame has already drawn from a block would draw what is written there next: a
// freed block rests until the frame's end. All are given back at once when the list is full or the map's models are all
// freed: nothing of theirs is drawn again.
typedef struct
{
	int		pool;
	int		ofs;
	int		size;
	uint64_t	frame;		// qvk_frame_number when freed
} meshresting_t;

static meshresting_t	meshresting[MESHPOOL_RESTING_MAX];	// seat-shared: oldest first
static int				nummeshresting;						// seat-shared: (meshresting)

cvar_t r_alias_pool = {"r_alias_pool", "1", CVAR_NONE}; // QVR (questopt5-12)

static size_t GLMesh_Align (size_t ofs) { return (ofs + MESH_ALIGN - 1) & ~(size_t) (MESH_ALIGN - 1); }

static int GLMesh_PoolAlign (void)
{
	int a = MESH_ALIGN, b = (int) sizeof (iqmvert_t), x = a, y = b;
	while (y) // (the vertex strides 8 and 32: a common multiple of them and the alignment)
	{
		int t = x % y;
		x = y;
		y = t;
	}
	return a / x * b;
}

static void GLMesh_PoolFree (int pool, int ofs, int size)
{
	meshpool_t *p = &meshpools[pool];
	int i, j;

	p->used -= size;
	p->blocks--;
	for (i = 0; i < p->numfree && p->free[i].ofs < ofs; i++)
		;
	if (i > 0 && p->free[i - 1].ofs + p->free[i - 1].size == ofs) // joins the one before
	{
		p->free[i - 1].size += size;
		if (i < p->numfree && ofs + size == p->free[i].ofs) // and the one after
		{
			p->free[i - 1].size += p->free[i].size;
			for (j = i; j < p->numfree - 1; j++)
				p->free[j] = p->free[j + 1];
			p->numfree--;
		}
		return;
	}
	if (i < p->numfree && ofs + size == p->free[i].ofs) // joins the one after
	{
		p->free[i].ofs = ofs;
		p->free[i].size += size;
		return;
	}
	if (p->numfree == MESHPOOL_FREE_MAX)
	{
		meshpool_lost += size;
		return;
	}
	for (j = p->numfree; j > i; j--)
		p->free[j] = p->free[j - 1];
	p->free[i].ofs = ofs;
	p->free[i].size = size;
	p->numfree++;
}

// QVR (geomodquest2): the blocks that have rested given back (all: this frame's too)
static void GLMesh_PoolSettle (qboolean all)
{
	int i, n;

	if (!nummeshresting)
		return;
	for (n = 0; n < nummeshresting && (all || meshresting[n].frame != qvk_frame_number ()); n++)
		GLMesh_PoolFree (meshresting[n].pool, meshresting[n].ofs, meshresting[n].size);
	for (i = n; i < nummeshresting; i++)
		meshresting[i - n] = meshresting[i];
	nummeshresting -= n;
}

// QVR (geomodquest2): a block freed: it rests before it is given back (meshresting_t)
static void GLMesh_PoolRest (int pool, int ofs, int size)
{
	if (nummeshresting == MESHPOOL_RESTING_MAX)
		GLMesh_PoolSettle (true);
	meshresting[nummeshresting].pool = pool;
	meshresting[nummeshresting].ofs = ofs;
	meshresting[nummeshresting].size = size;
	meshresting[nummeshresting].frame = qvk_frame_number ();
	nummeshresting++;
}

static qboolean GLMesh_PoolAlloc (int size, int *pool, int *ofs)
{
	int i, j;
	const int align = GLMesh_PoolAlign ();
	qboolean bound = false;

	size = (size + align - 1) / align * align;
	GLMesh_PoolSettle (false); // QVR (geomodquest2)
	for (i = 0; ; i++)
	{
		meshpool_t *p;
		if (i == nummeshpools)
		{
			if (bound || nummeshpools == MESHPOOL_MAX || size > MESHPOOL_SIZE)
				return false;
			p = &meshpools[nummeshpools++];
			memset (p, 0, sizeof (*p));
			p->size = MESHPOOL_SIZE;
			p->buffer = qvk_buffer_create (va ("alias mesh pool %d", i), (uint32_t) p->size, NULL);
			p->numfree = 1;
			p->free[0].ofs = 0;
			p->free[0].size = p->size;
		}
		p = &meshpools[i];
		// Alias draws bind the whole pool for poses and vertices. A model loaded lazily between
		// views gets its own buffers if every pool with room has been bound. Do not grow the
		// pool by another 64 MB for a transient conflict.
		if (qvk_buffer_used_this_frame (p->buffer))
		{
			bound = true;
			continue;
		}
		for (j = 0; j < p->numfree; j++)
		{
			if (p->free[j].size < size)
				continue;
			*pool = i;
			*ofs = p->free[j].ofs;
			p->free[j].ofs += size;
			p->free[j].size -= size;
			if (!p->free[j].size)
			{
				for (; j < p->numfree - 1; j++)
					p->free[j] = p->free[j + 1];
				p->numfree--;
			}
			p->used += size;
			p->blocks++;
			return true;
		}
	}
}

// the model's buffers given back: its pool block freed (to rest first: geomodquest2), or its own buffers deleted
static void GLMesh_ReleaseBuffers (qmodel_t *m)
{
	if (m->meshpool)
	{
		GLMesh_PoolRest (m->meshpool - 1, m->meshpoolofs, m->meshpoolsize);
		m->meshpool = 0;
	}
	else
	{
		if (m->meshvbo.id)
			qvk_buffer_destroy (&m->meshvbo);
		if (m->meshindexesvbo.id)
			qvk_buffer_destroy (&m->meshindexesvbo);
	}
	m->meshvbo.id = 0;
	m->meshindexesvbo.id = 0;
}

// a pooled model's parts, where they are and how long: what vr_dump's bytes of the pool are, to compare with OpenGL's
static void GLMesh_PoolParts (qmodel_t *m)
{
	const aliashdr_t *main = (const aliashdr_t *) Mod_Extradata (m);
	aliashdr_t *hdr;

#define PART(what, ofs, count, type) Con_SafePrintf ("alias mesh part %d %d %d %s %s\n", m->meshpool - 1, (int) (ofs), (int) ((count) * (int) sizeof (type)), what, m->name)
	for (hdr = (aliashdr_t *) Mod_Extradata (m); hdr; hdr = Mod_NextSurface (hdr))
	{
		const int posed = hdr->numposes * hdr->numverts_vbo;
		if (main->poseverttype == PV_IQM)
			PART ("vertices", hdr->vbovertofs, hdr->numverts_vbo, iqmvert_t);
		else
		{
			if (main->poseverttype == PV_QUAKE1)
			{
				PART ("vertices", hdr->vbovertofs, posed, meshxyz_t);
				PART ("offsets", hdr->vbofracofs, posed, unsigned);
			}
			else
				PART ("vertices", hdr->vbovertofs, posed, md3pose_t);
			PART ("coordinates", hdr->vbostofs, hdr->numverts_vbo, meshst_t);
		}
		PART ("indices", hdr->eboofs, hdr->numindexes, unsigned short);
	}
	if (main->poseverttype == PV_IQM)
		PART ("bones", main->vboposeofs, main->numposes * main->numbones, bonepose_t);
#undef PART
}

/*
================
GLMesh_PoolInfo_f

r_alias_pool_info [parts]: the pools' use; with an argument each model's parts in them too
================
*/
void GLMesh_PoolInfo_f (void)
{
	int i, j, models = 0, pooled = 0, bytes = 0;
	qmodel_t *m;

	for (i = 0; i < nummeshpools; i++)
	{
		const meshpool_t *p = &meshpools[i];
		int largest = 0;
		for (j = 0; j < p->numfree; j++)
			largest = q_max (largest, p->free[j].size);
		Con_Printf ("alias mesh pool %d: %d blocks, %.2f of %.2f MB used, %d free ranges (largest %.2f MB)\n", i, p->blocks,
			p->used / 1048576.0, p->size / 1048576.0, p->numfree, largest / 1048576.0);
	}
	for (i = 1; i < MAX_MODELS; i++)
	{
		if (!(m = cl.model_precache[i]))
			break;
		if (m->type != mod_alias || !m->meshvbo.id)
			continue;
		models++;
		if (m->meshpool)
		{
			pooled++;
			bytes += m->meshpoolsize;
			if (Cmd_Argc () > 1)
				GLMesh_PoolParts (m);
		}
	}
	Con_Printf ("alias mesh pools: r_alias_pool %g, %d pools, this map's %d models, %d pooled (%.2f MB); %d uploads to own buffers, %d bytes lost, %d blocks resting\n",
		r_alias_pool.value, nummeshpools, models, pooled, bytes / 1048576.0, meshpool_own, meshpool_lost, nummeshresting);
}

// r_alias_pool changed: the loaded models uploaded again, to the pools or to their own buffers
static void GLMesh_PoolMode_f (cvar_t *var)
{
	int i;
	qmodel_t *m;

	(void) var;
	if (isDedicated)
		return;
	for (i = 0; (m = Mod_KnownModel (i)) != NULL; i++)
	{
		if (m->type != mod_alias || m->needload || !m->meshvbo.id || (!m->meshpool == !r_alias_pool.value))
			continue;
		GLMesh_LoadVertexBuffer (m, (aliashdr_t *) Mod_Extradata (m));
	}
}

void GLMesh_PoolInit (void)
{
	Cvar_RegisterVariable (&r_alias_pool);
	Cvar_SetCallback (&r_alias_pool, GLMesh_PoolMode_f);
	Cmd_AddCommand ("r_alias_pool_info", GLMesh_PoolInfo_f);
	R_AliasEyesTestInit ();
}
