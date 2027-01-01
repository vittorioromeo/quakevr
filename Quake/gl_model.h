/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/

#ifndef GL_MODEL_H
#define GL_MODEL_H

// QVR BEGIN: includes (includes rounds: quakedef.h split)
#include "q_limits.h"
#include "bspfile.h"
#include "zone.h"
#include "vk/qvk.h"
// QVR END

#include "modelgen.h"
#include "spritegn.h"

// QVR BEGIN: C linkage for the C++ files
#ifdef __cplusplus
extern "C" {
#endif

#define NUMVERTEXNORMALS	162
extern const float	r_avertexnormals[NUMVERTEXNORMALS][3];

// QVR END

/*

d*_t structures are on-disk representations
m*_t structures are in-memory

*/

/*
==============================================================================

BRUSH MODELS

==============================================================================
*/


//
// in memory representation
//
// !!! if this is changed, it must be changed in asm_draw.h too !!!
typedef struct
{
	vec3_t		position;
} mvertex_t;

#define	SIDE_FRONT	0
#define	SIDE_BACK	1
#define	SIDE_ON		2


// plane_t structure
// !!! if this is changed, it must be changed in asm_i386.h too !!!
typedef struct mplane_s
{
	vec3_t	normal;
	float	dist;
	byte	type;			// for texture axis selection and fast side tests
	byte	signbits;		// signx + signy<<1 + signz<<1
	byte	pad[2];
} mplane_t;

typedef enum {
	TEXTYPE_DEFAULT,
	TEXTYPE_CUTOUT,
	TEXTYPE_SKY,
	TEXTYPE_LAVA,
	TEXTYPE_SLIME,
	TEXTYPE_TELE,
	TEXTYPE_WATER,

	TEXTYPE_COUNT,

	TEXTYPE_FIRSTLIQUID = TEXTYPE_LAVA,
	TEXTYPE_LASTLIQUID = TEXTYPE_WATER,
	TEXTYPE_NUMLIQUIDS = TEXTYPE_LASTLIQUID + 1 - TEXTYPE_FIRSTLIQUID,
} textype_t;

#define TEXTYPE_ISLIQUID(x) ((unsigned)((x) - TEXTYPE_FIRSTLIQUID) < (unsigned)TEXTYPE_NUMLIQUIDS)

typedef struct texture_s
{
	char				name[16];
	unsigned			width, height;
	unsigned			shift;		// Q64
	textype_t			type;
	struct gltexture_s	*gltexture; //johnfitz -- pointer to gltexture
	struct gltexture_s	*fullbright; //johnfitz -- fullbright mask texture
	int					anim_total;				// total tenths in sequence ( 0 = no)
	int					anim_min, anim_max;		// time for this frame min <=time< max
	struct texture_s	*anim_next;		// in the animation sequence
	struct texture_s	*alternate_anims;	// bmodels in frmae 1 use these
	// QVR BEGIN: a texture's VR data: item box clamps, an external pack's maps (vr/vr_extmaps.cpp)
	float				uvclamp[4];	// QVR: the part of it an item box's faces show (VR_ItemTextureClamp): s and t from .xy to .zw, repeating; none on an axis whose .z <= .x
	struct gltexture_s	*extnormal;	// QVR: an external pack's normal map (vr/vr_extmaps.cpp), beside the made one
	struct gltexture_s	*extspec;	// QVR: ... its specular map
	float				extmat[4];	// QVR: ... its .mat's numbers: 1, specularity, hardness, 0
	qboolean			extluma;	// QVR: fullbright is the pack's glow map
	qboolean			stripped;	// QVR: no authored BSP pixels (a local replacement cannot determine gameplay)
	struct texture_s	*surface;	// QVR: an animation's frame drawn with another frame's surface (normal map, heights, specular map, detail: VR_AnimSurfaces); NULL: its own
	// QVR END
} texture_t;


#define	SURF_PLANEBACK		2
#define	SURF_DRAWSKY		4
#define SURF_DRAWSPRITE		8
#define SURF_DRAWTURB		0x10
#define SURF_DRAWTILED		0x20
#define SURF_DRAWBACKGROUND	0x40
#define SURF_UNDERWATER		0x80
#define SURF_NOTEXTURE		0x100 //johnfitz
#define SURF_DRAWFENCE		0x200
#define SURF_DRAWLAVA		0x400
#define SURF_DRAWSLIME		0x800
#define SURF_DRAWTELE		0x1000
#define SURF_DRAWWATER		0x2000

// !!! if this is changed, it must be changed in asm_draw.h too !!!
typedef struct
{
	unsigned int	v[2];
} medge_t;

typedef struct
{
	float		vecs[2][4];
	int			texnum;
	int			flags;
} mtexinfo_t;

typedef struct glvert_s {
	vec3_t		pos;
	float		st[4];
	float		lmofs;
	unsigned	styles;
	float		swellpin; // QVR: zero on ordinary BSP faces
	vec3_t		centre; // QVR: teleporter visual scaling pivot
	float		grime[4]; // QVR: the permanent decals' layer (vr/vr_permdecals.cpp): its texel on the face, the face's first page, its pages; zero: none
} glvert_t;

typedef struct msurface_s
{
	mplane_t	*plane;
	float		mins[3];		// johnfitz -- for frustum culling
	float		maxs[3];		// johnfitz -- for frustum culling
	int			flags;

	int			vbo_firstvert;		// index of this surface's first vert in the VBO
	int			firstedge;			// look up in model->surfedges[], negative numbers
	short		numedges;			// are backwards edges

	short		lightmaptexturenum;
	short		extents[2];
	short		light_s, light_t;	// gl lightmap coordinates

	byte		styles[MAXLIGHTMAPS];
	int			lightofs;		// QVR: sample index in the owning BSP's lighting lump, -1 if unlit
	byte		*samples;			// [numstyles*surfsize]
	byte		*luxsamples;		// QVR: the light's directions (.lux, deluxemaps): [numstyles*surfsize*3], or NULL

	int			texturemins[2];
	mtexinfo_t	*texinfo;
} msurface_t;

typedef struct mnode_s
{
// common with leaf
	int			contents;		// 0, to differentiate from leafs
	int			visframe;		// node needs to be traversed if current

	float		minmaxs[6];		// for bounding box culling

	struct mnode_s	*parent;

// node specific
	mplane_t	*plane;
	struct mnode_s	*children[2];

	unsigned int		firstsurface;
	unsigned int		numsurfaces;
} mnode_t;



typedef struct mleaf_s
{
// common with node
	int			contents;		// wil be a negative contents number
	int			visframe;		// node needs to be traversed if current

	float		minmaxs[6];		// for bounding box culling

	struct mnode_s	*parent;

// leaf specific
	byte		*compressed_vis;

	int			*firstmarksurface;
	int			nummarksurfaces;
	int			key;			// BSP sequence number for leaf's contents
	byte		ambient_sound_level[NUM_AMBIENTS];
	byte		tele_liquid;	// QVR: set at the load by VR_MarkTeleporterLeaves (0 no teleporter, 1 near its faces, 2 all of the leaf)
} mleaf_t;

//johnfitz -- for clipnodes>32k
typedef struct mclipnode_s
{
	int			planenum;
	int			children[2]; // negative numbers are contents
} mclipnode_t;
//johnfitz

// !!! if this is changed, it must be changed in asm_i386.h too !!!
typedef struct
{
	mclipnode_t	*clipnodes; //johnfitz -- was dclipnode_t
	mplane_t	*planes;
	int			firstclipnode;
	int			lastclipnode;
	vec3_t		clip_mins;
	vec3_t		clip_maxs;
} hull_t;

/*
==============================================================================

SPRITE MODELS

==============================================================================
*/


// FIXME: shorten these?
typedef struct mspriteframe_s
{
	int					width, height;
	float				up, down, left, right;
	float				smax, tmax; //johnfitz -- image might be padded
	struct gltexture_s	*gltexture;
} mspriteframe_t;

typedef struct
{
	int				numframes;
	float			*intervals;
	mspriteframe_t	*frames[1];
} mspritegroup_t;

typedef struct
{
	spriteframetype_t	type;
	mspriteframe_t		*frameptr;
} mspriteframedesc_t;

typedef struct
{
	int					type;
	int					maxwidth;
	int					maxheight;
	int					numframes;
	mspriteframedesc_t	frames[1];
} msprite_t;


/*
==============================================================================

ALIAS MODELS

Alias models are position independent, so the cache manager can move them.
==============================================================================
*/

//-- from RMQEngine
// split out to keep vertex sizes down
typedef struct aliasmesh_s
{
	short st[2];
	unsigned short vertindex;
} aliasmesh_t;

typedef struct meshxyz_s
{
	byte xyz[4];
	signed char normal[4];
} meshxyz_t;

typedef struct meshst_s
{
	float st[2];
} meshst_t;
//--

typedef struct
{
	int					firstpose;
	int					numposes;
	float				interval;
	trivertx_t			bboxmin;
	trivertx_t			bboxmax;
	int					frame;
	char				name[16];
} maliasframedesc_t;

#define	MAX_SKINS	32
typedef struct aliashdr_t { // QVR: forward-declared for shared rig interfaces
	int			ident;
	int			version;
	vec3_t		scale;
	vec3_t		scale_origin;
	float		boundingradius;
	vec3_t		eyeposition;
	int			numskins;
	int			skinwidth;
	int			skinheight;
	int			numverts;
	int			numtris;
	int			numframes;
	synctype_t	synctype;
	int			flags;
	float		size;

	//ericw -- used to populate vbo
	int			numverts_vbo;   // number of verts with unique x,y,z,s,t
	intptr_t		meshdesc;       // offset into extradata: numverts_vbo aliasmesh_t
	int			numindexes;
	intptr_t		indexes;        // offset into extradata: numindexes unsigned shorts
	intptr_t		vertexes;       // offset into extradata: numposes*vertsperframe trivertx_t
	intptr_t		dequant;        // QVR: offset into extradata (0 none): numposes*vertsperframe unsigned, each axis' dequantised offset from its byte (snorm8 / 254 steps), then as many smoothed normals (snorm8 * 127, as the VBO holds them; vr/vr_mdldequant.cpp)
	int				dequantready;   // QVR: ... computed (by the first upload)

	intptr_t	vbovertofs;
	intptr_t	vbostofs;
	intptr_t	vboposeofs;
	intptr_t	eboofs;
	intptr_t	vbofracofs;     // QVR: PV_QUAKE1: the dequantised offsets in the VBO (numposes*numverts_vbo unsigned: the shader's PoseFrac)
	//ericw --

	int					numposes;
	intptr_t			nextsurface;		//spike
	int					numbones;			//spike -- for iqm
	intptr_t			boneinfo;			//spike -- for iqm, boneinfo_t[numbones]
	intptr_t			bindpose;			//      -- for iqm, bonepose_t[numbones]
	intptr_t			boneposedata;		//spike -- for iqm, bonepose_t[numboneposes*numbones]
	enum
	{
		PV_QUAKE1,		//trivertx_t
		PV_IQM,			//iqmvert_t
		PV_MD3
	} poseverttype;	//spike
	struct gltexture_s	*gltextures[MAX_SKINS][4]; //johnfitz
	struct gltexture_s	*fbtextures[MAX_SKINS][4]; //johnfitz
	intptr_t			texels[MAX_SKINS];	// only for player skins (QVR: intptr_t: an offset to another heap block, archive/ROUND25.md "nohunk")
	maliasframedesc_t	frames[1];	// variable sized
} aliashdr_t;

static inline aliashdr_t *Mod_NextSurface (aliashdr_t *hdr) { return hdr->nextsurface ? (aliashdr_t*)((byte*)hdr + hdr->nextsurface) : NULL; }

typedef struct
{
	float		xyz[3];
	int8_t		norm[4];
	float		st[2];
	uint8_t		weight[4];
	uint8_t		idx[4];
} iqmvert_t;
typedef struct
{
	float mat[12];
} bonepose_t; //pose data for a single bone.
typedef struct
{
	int parent; //-1 for a root bone
	char name[32];
	bonepose_t inverse;
} boneinfo_t;
typedef struct
{
	uint16_t	xyz[3];
	uint8_t		normal[2]; // spherical coords
} md3pose_t; // Total size is now 8 bytes
#define	MAXALIASVERTS		0x7fff //16-bit index buffer + onseam duplication
#define	MAXALIASVERTS_QS	2000 //johnfitz -- was 1024
#define	MAXALIASFRAMES		1024 //spike -- was 256
#define	MAXALIASTRIS_QS		4096 //ericw -- was 2048
// QVR: pose and mesh input belongs to a single model load.

//===================================================================

//
// Whole model
//

typedef enum {mod_brush, mod_alias, mod_sprite, mod_numtypes} modtype_t;

#define	EF_ROCKET	1			// leave a trail
#define	EF_GRENADE	2			// leave a trail
#define	EF_GIB		4			// leave a trail
#define	EF_ROTATE	8			// rotate (bonus items)
#define	EF_TRACER	16			// green split trail
#define	EF_ZOMGIB	32			// small blood trail
#define	EF_TRACER2	64			// orange split trail + rotate
#define	EF_TRACER3	128			// purple trail
#define	MF_HOLEY	(1u<<14)		// MarkV/QSS -- make index 255 transparent on mdl's

//johnfitz -- extra flags for rendering
#define	MOD_NOLERP		256		//don't lerp when animating
#define	MOD_NOSHADOW	512		//don't cast a shadow
#define	MOD_FBRIGHTHACK	1024	//when fullbrights are disabled, use a hack to render this model brighter
//johnfitz

//
// Entity sort keys (20 bits)
// 19.....4 | 3....0
// model:16 | anim:4
//
enum
{
	MODSORT_FRAMEBITS			= 4,
	MODSORT_MODELBITS			= 16,
	MODSORT_BITS				= MODSORT_FRAMEBITS + MODSORT_MODELBITS,
	MODSORT_FRAMEMASK			= (1 << MODSORT_FRAMEBITS) - 1,
	MODSORT_MODELMASK			= (1 << MODSORT_MODELBITS) - 1,
	MODSORT_MASK				= (1 << MODSORT_BITS) - 1,
	MODSORT_ALIAS_ALPHATEST		= 1 << (MODSORT_BITS - 1),
};

// QVR BEGIN: brush_kind_t for O(1) brush model classification instead of parsing model->name
typedef enum {
	MOD_BRUSH_NONE = 0,		// non-brush, world, or external .bsp (e.g. ammo box)
	MOD_BRUSH_SUBMODEL,		// inline BSP submodel ("*1", "*2", ...)
	MOD_BRUSH_RUNTIME,		// runtime brush ("*qvrbrush/<id>")
	MOD_BRUSH_RUNTIME_GROUP,	// runtime carved cell group ("*qvrgroup/<n>")
	MOD_BRUSH_RUNTIME_WATER,	// runtime carved water flood/cascade ("*qvrflood/", "*qvrfall/")
} brush_kind_t;
// QVR END

typedef struct qmodel_s
{
	char		name[MAX_QPATH];
	unsigned int	path_id;		// path id of the game directory
							// that this model came from
	qboolean	needload;		// bmodels and sprites don't cache normally

	modtype_t	type;
	int			numframes;
	synctype_t	synctype;

	int			flags;
	uint32_t	sortkey;
	int			lastmap;	// QVR (modknown): the map change after which it was last asked for by name (Mod_FindName)
	qboolean	dropped;	// QVR (modknown): going at this map change (vr/iw/gl_model_slots.c)
	uint32_t	vrdrawprog;	// QVR (questopt5-8): the program its last opaque batch was shaded by (R_AliasSortByProgram)

//
// volume occupied by the model graphics
//
	vec3_t		mins, maxs;
	vec3_t		ymins, ymaxs; //johnfitz -- bounds for entities with nonzero yaw
	vec3_t		rmins, rmaxs; //johnfitz -- bounds for entities with nonzero pitch or roll
	//johnfitz -- removed float radius;

//
// solid volume for clipping
//
	qboolean	clipbox;
	vec3_t		clipmins, clipmaxs;

//
// brush model
//
	brush_kind_t brush_kind; // QVR: typed brush classification (avoids model->name string parsing)
	int			brush_id; // QVR: BSP submodel index (1..N), runtime brush/group id, or -1

	int			firstmodelsurface, nummodelsurfaces;

	int			numsubmodels;
	dmodel_t	*submodels;

	int			numplanes;
	mplane_t	*planes;

	int			numleafs;		// number of visible leafs, not counting 0
	mleaf_t		*leafs;

	int			numvertexes;
	mvertex_t	*vertexes;

	int			numedges;
	medge_t		*edges;

	int			numnodes;
	mnode_t		*nodes;

	int			numtexinfo;
	mtexinfo_t	*texinfo;

	int			numsurfaces;
	msurface_t	*surfaces;

	int			numsurfedges;
	int			*surfedges;

	int			numclipnodes;
	mclipnode_t	*clipnodes; //johnfitz -- was dclipnode_t

	int			nummarksurfaces;
	int			*marksurfaces;

	hull_t		hulls[MAX_MAP_HULLS];

	int			numtextures;
	texture_t	**textures;
	int			firstcmd; // index of first indirect draw command
	int			texofs[TEXTYPE_COUNT + 1]; // index of first texture of the given type in the usedtextures array
	int			*usedtextures;

	byte		*visdata;
	int			visdatasize;	// QVR: its bytes (Mod_DecompressVis reads no further: a map's last rows can be cut short)
	int			numlightsamples; // QVR: RGB triples in lightdata and, when present, luxdata
	byte		*lightdata;
	byte		*luxdata;	// QVR: the light's directions at each luxel (a .lux beside the .lit; deluxemaps), or NULL
	char		*entities;

	qboolean	litfile;
	qboolean	viswarn; // for Mod_DecompressVis()

	int			bspversion;
	int			contentstransparent;	//spike -- added this so we can disable glitchy wateralpha where its not supported.
	qboolean	haslitwater;

//
// alias model
//

	qvk_buffer	meshvbo;
	qvk_buffer	meshindexesvbo;
	// QVR BEGIN (questopt5-12): its vertices and indices in a shared buffer (gl_mesh.c's pools, r_alias_pool): 1 + the pool (0:
	// its own two buffers), the block's offset and size in it; meshvbo and meshindexesvbo are then the pool's buffer, its
	// surfaces' vbo and ebo offsets within the pool
	int			meshpool;
	int			meshpoolofs;
	int			meshpoolsize;
	// QVR END

//
// additional model data
//
	cache_user_t	cache;		// only access through Mod_Extradata

} qmodel_t;

//
// MD3 structs
//
#define MD3_IDENT			('I' + ('D' << 8) + ('P' << 16) + ('3' << 24))
#define MD3_VERSION			15
#define MD3_XYZ_SCALE		(1.0/64.0)
	typedef struct { int ident, version; char name[MAX_QPATH]; int flags; int numFrames, numTags, numSurfaces, numSkins; int ofsFrames, ofsTags, ofsSurfaces, ofsEnd; } md3Header_t;
	typedef struct { int ident; char name[MAX_QPATH]; int flags; int numFrames, numShaders, numVerts, numTriangles; int ofsTriangles, ofsShaders, ofsSt, ofsXyzNormal, ofsEnd; } md3Surface_t;
	typedef struct { int indexes[3]; } md3Triangle_t;
	typedef struct { float st[2]; } md3TexCoord_t;
	typedef struct { short xyz[3]; unsigned char normal[2]; } md3Vertex_t;

//============================================================================

void	Mod_Init (void);
byte	*Mod_BindSurfaceLighting (const qmodel_t *model, msurface_t *surf); // QVR: checked BSP light and direction samples
void	Mod_ClearAll (void);
void	Mod_ResetAll (void); // for gamedir changes (Host_Game_f)
qmodel_t *Mod_ForName (const char *name, qboolean crash);
void	*Mod_Extradata (qmodel_t *mod);	// handles caching
void	Mod_UploadMesh (qmodel_t *mod, aliashdr_t *hdr); // QVR: notify the optional local renderer after CPU mesh changes
void	Mod_ReloadAliasModel (qmodel_t *mod); // QVR: vr_hand_reload
void	Mod_TouchModel (const char *name);
qboolean Mod_AliasResident (const char *name); // QVR: prebuilt limbs across maps

#define VIS_ALIGN			16						// vis buffer size alignment (in bytes)
#define VIS_ALIGN_MASK		(VIS_ALIGN - 1)			// alignment - 1, to simplify alignment code

mleaf_t *Mod_PointInLeaf (vec3_t p, qmodel_t *model);
byte	*Mod_LeafPVS (mleaf_t *leaf, qmodel_t *model);
byte	*Mod_NoVisPVS (qmodel_t *model);

void Mod_SetExtraFlags (qmodel_t *mod);
size_t Mod_SanitizeMapDescription (char *dst, size_t dstsize, const char *src);
qboolean Mod_LoadMapDescription (char *desc, size_t maxchars, const char *map);

// QVR BEGIN: O(1) brush model kind helpers
static inline qboolean Mod_IsBspSubmodel (const qmodel_t *m)
{
	return m && m->brush_kind == MOD_BRUSH_SUBMODEL;
}

static inline qboolean Mod_IsRuntimeBrush (const qmodel_t *m)
{
	return m && (m->brush_kind == MOD_BRUSH_RUNTIME || m->brush_kind == MOD_BRUSH_RUNTIME_GROUP);
}

static inline qboolean Mod_IsInlineBrush (const qmodel_t *m)
{
	return m && m->brush_kind != MOD_BRUSH_NONE;
}
// QVR END

#ifdef __cplusplus // QVR: C linkage for the C++ files
}
#endif
#endif	/* GL_MODEL_H */
