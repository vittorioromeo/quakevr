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
// gl_mesh.c: triangle model functions

// QVR BEGIN: includes (includes rounds: quakedef.h split)
#include "q_defs.h"
#include <string.h>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "vr/vr_alloccount.h"
#include "q_gl.h"
#include "console.h"
#include "cmd.h"
#include "vr/vr_tracy.h" // QVR: profiling scopes (compiled out of normal builds)
#include "vr/vr_api_proto.h"
#include "cvar.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
// QVR END


/*
=================================================================

ALIAS MODEL DISPLAY LIST GENERATION

=================================================================
*/

/*
================
GL_MakeAliasModelDisplayLists

Saves data needed to build the VBO for this model on the hunk. Afterwards this
is copied to Mod_Extradata.

Original code by MH from RMQEngine
================
*/
void GL_MakeAliasModelDisplayLists (qmodel_t *aliasmodel, aliashdr_t *paliashdr)
{
	VR_TRACY_SCOPE ("alias draw lists"); // QVR: profiling builds only
	int i, j;
	int mark;
	trivertx_t *verts;
	unsigned short *indexes;
	unsigned short *remap;
	aliasmesh_t *desc;

	// first, copy the verts onto the hunk
	verts = (trivertx_t *) Hunk_Alloc (paliashdr->numposes * paliashdr->numverts * sizeof(trivertx_t)); // QVR: was Hunk_AllocNoFill (zone.c has none)
	paliashdr->vertexes = (byte *)verts - (byte *)paliashdr;
	for (i=0 ; i<paliashdr->numposes ; i++)
		for (j=0 ; j<paliashdr->numverts ; j++)
			verts[i*paliashdr->numverts + j] = poseverts[i][j];

	// QVR BEGIN: room for each vertex's path along its animations dequantised (vr/vr_mdldequant.cpp), computed
	// by the first upload (GLMesh_LoadVertexBuffer): the positions' offsets, then the normals
	paliashdr->dequant = (byte *) Hunk_Alloc (paliashdr->numposes * paliashdr->numverts * 2 * sizeof (unsigned)) - (byte *)paliashdr;
	paliashdr->dequantready = 0;
	// QVR END

	// there can never be more than this number of verts and we just put them all on the hunk
	// (each vertex can be used twice, once with the original UVs and once with the seam adjustment)
	desc = (aliasmesh_t *) Hunk_Alloc (sizeof (aliasmesh_t) * pheader->numverts * 2);

	// there will always be this number of indexes
	indexes = (unsigned short *) Hunk_Alloc (sizeof (unsigned short) * pheader->numtris * 3);

	pheader->indexes = (intptr_t) indexes - (intptr_t) pheader;
	pheader->meshdesc = (intptr_t) desc - (intptr_t) pheader;
	pheader->numindexes = 0;
	pheader->numverts_vbo = 0;

	mark = Hunk_LowMark ();

	// each pair of elements in the remap array corresponds to one source vertex
	// each value is the final index + 1, or 0 if the corresponding vertex hasn't been emitted yet
	remap = (unsigned short *) Hunk_Alloc (paliashdr->numverts * 2 * sizeof (remap[0]));

	for (i = 0; i < pheader->numtris; i++)
	{
		for (j = 0; j < 3; j++)
		{
			// index into hdr->vertexes
			unsigned short vertindex = triangles[i].vertindex[j];

			// index into remap table
			int v = vertindex * 2;

			// check for back side
			if (!triangles[i].facesfront && stverts[vertindex].onseam)
				v++;

			// emit new vertex if it doesn't already exist
			if (!remap[v])
			{
				// basic s/t coords
				int s = stverts[vertindex].s;
				int t = stverts[vertindex].t;

				// check for back side and adjust texcoord s
				if (v & 1)
					s += paliashdr->skinwidth / 2;

				desc[pheader->numverts_vbo].vertindex = vertindex;
				desc[pheader->numverts_vbo].st[0] = s;
				desc[pheader->numverts_vbo].st[1] = t;

				remap[v] = ++pheader->numverts_vbo;
			}

			// emit index
			indexes[pheader->numindexes++] = remap[v] - 1;
		}
	}

	// free temporary data
	Hunk_FreeToLowMark (mark);

	// upload immediately
	GLMesh_LoadVertexBuffer (aliasmodel, pheader);
}

#include "vr/iw/gl_mesh_pools.c" // QVR: questopt5-12: the alias models' mesh pools (moved out as it was)

/*
================
GLMesh_LoadVertexBuffer

Upload the given alias model's mesh to a VBO

Original code by MH from RMQEngine
================
*/
void GLMesh_LoadVertexBuffer (qmodel_t *m, aliashdr_t *mainhdr)
{
	VR_TRACY_SCOPE ("alias mesh upload"); // QVR: profiling builds only
	int totalvbosize = 0;
	byte *ebodata;
	byte *vbodata;
	int f, v;
	aliashdr_t *hdr;
	unsigned int numindexes, numverts;
	intptr_t vertofs;

	if (isDedicated)
		return;

	//count how much space we're going to need.
	for(hdr = mainhdr, numverts = 0, numindexes = 0; hdr; hdr = Mod_NextSurface (hdr))
	{
		switch(hdr->poseverttype)
		{
		case PV_QUAKE1:
			totalvbosize += hdr->numposes * hdr->numverts_vbo * sizeof (meshxyz_t); // ericw -- what RMQEngine called nummeshframes is called numposes in QuakeSpasm
			break;
		case PV_IQM:
			totalvbosize += hdr->numverts_vbo * sizeof (iqmvert_t);
			break;
		case PV_MD3:
			totalvbosize += hdr->numposes * hdr->numverts_vbo * sizeof (md3pose_t);
			break;
		default:
			Sys_Error ("Bad vert type %i for %s", hdr->poseverttype, m->name);
			break;
		}

		numverts += hdr->numverts_vbo;
		numindexes += hdr->numindexes;
	}

	// Note: 65535, not 65536, so that we can safely add 1 in remapping code
	if (numverts >= 65535)
		Sys_Error ("Model %s has too many verts (%d)", m->name, numverts);

	if (mainhdr->poseverttype == PV_QUAKE1) // QVR: the dequantised offsets after the poses (PoseFrac)
		totalvbosize = GL_AlignSSBO (totalvbosize) + mainhdr->numposes * numverts * sizeof (unsigned);
	totalvbosize = GL_AlignSSBO (totalvbosize);
	if (mainhdr->poseverttype == PV_QUAKE1 || mainhdr->poseverttype == PV_MD3)
		totalvbosize += numverts * sizeof (meshst_t);
	else
		totalvbosize += mainhdr->numposes * mainhdr->numbones * sizeof (bonepose_t);

	if (!totalvbosize) return;
	if (!numindexes) return;

	// create an elements buffer
	ebodata = (byte *) VR_HeapMalloc(numindexes * sizeof(unsigned short)); // QVR: the engine's counted heap (vr/vr_alloccount.h)
	if (!ebodata)
		return;	//fatal

	// create the vertex buffer (empty)
	vbodata = (byte *) VR_HeapMalloc(totalvbosize); // QVR: the engine's counted heap
	if (!vbodata)
	{	//fatal
		VR_HeapFree(ebodata); // QVR: the engine's counted heap
		return;
	}
	memset(vbodata, 0, totalvbosize);

	// fill in index data
	for (hdr = mainhdr, numverts = 0, numindexes = 0; hdr; hdr = Mod_NextSurface (hdr))
	{
		unsigned short *dstidx;
		const unsigned short *srcidx;

		hdr->eboofs = numindexes * sizeof (unsigned short);
		dstidx = (unsigned short *) (ebodata + hdr->eboofs);
		srcidx = (const unsigned short *) ((byte *) hdr + hdr->indexes);
		for (f = 0; f < hdr->numindexes; f++)
			dstidx[f] = srcidx[f] + numverts;
		numindexes += hdr->numindexes;
		numverts += hdr->numverts;
	}

	vertofs = 0;
	for (hdr = mainhdr; hdr; hdr = Mod_NextSurface (hdr))
		hdr->vbovertofs = vertofs;

	if (mainhdr->poseverttype == PV_QUAKE1 || mainhdr->poseverttype == PV_MD3)
	{
		// QVR BEGIN: a view model's muzzle flash vertices, each with the gun vertex it rides on (vr/vr_render.cpp)
		unsigned short *flamerefs = NULL;
		// QVR: the model's own occlusion per pose and vertex (vr/vr_ao.cpp), in each position's spare 4th byte
		const unsigned char *vertexao = mainhdr->poseverttype == PV_QUAKE1 ? VR_AliasVertexAO (m, mainhdr) : NULL;
		// QVR: the poses dequantised (vr/vr_mdldequant.cpp: their offsets and normals)
		const qboolean dequant = mainhdr->poseverttype == PV_QUAKE1;
		if (mainhdr->poseverttype == PV_QUAKE1 && !Mod_NextSurface (mainhdr))
		{
			flamerefs = (unsigned short *) VR_HeapMalloc (mainhdr->numverts_vbo * sizeof (unsigned short));
			if (flamerefs)
				VR_AliasFlameRefs (mainhdr, flamerefs);
		}

		// QVR: the dequantised offsets and normals (vr/vr_mdldequant.cpp), computed by the first upload
		for (hdr = mainhdr; dequant && hdr; hdr = Mod_NextSurface (hdr))
		{
			if (hdr->dequant && !hdr->dequantready)
			{
				VR_TRACY_SCOPE ("alias dequant"); // QVR: profiling builds only
				VR_MdlDequantCompute (m->name, hdr, (unsigned *) ((byte *) hdr + hdr->dequant));
				hdr->dequantready = 1;
			}
		}
		// QVR END

		// fill in pose data
		for (f = 0; f < mainhdr->numposes; f++)
		{
			for (hdr = mainhdr; hdr; hdr = Mod_NextSurface (hdr))
			{
				if (mainhdr->poseverttype == PV_QUAKE1)
				{
					// grab the pointers to data in the extradata
					const aliasmesh_t *desc = (aliasmesh_t *) ((byte *) hdr + hdr->meshdesc);
					const trivertx_t *tv = (const trivertx_t *) ((byte *)hdr + hdr->vertexes) + hdr->numverts * f;
					meshxyz_t *xyz = (meshxyz_t *) (vbodata + vertofs);
					// QVR: the dequantised normals (smoothed along the animations within the table's step), packed as below
					const unsigned *smoothnormals = dequant && hdr->dequantready ?
						(const unsigned *) ((byte *) hdr + hdr->dequant) + hdr->numposes * hdr->numverts + hdr->numverts * f : NULL;

					for (v = 0; v < hdr->numverts_vbo; v++)
					{
						trivertx_t trivert = tv[desc[v].vertindex];

						xyz[v].xyz[0] = trivert.v[0];
						xyz[v].xyz[1] = trivert.v[1];
						xyz[v].xyz[2] = trivert.v[2];
						xyz[v].xyz[3] = 1;	// need w 1 for 4 byte vertex compression

						// map the normal coordinates in [-1..1] to [-127..127] and store in an unsigned char.
						// this introduces some error (less than 0.004), but the normals were very coarse
						// to begin with
						xyz[v].normal[0] = 127 * r_avertexnormals[trivert.lightnormalindex][0];
						xyz[v].normal[1] = 127 * r_avertexnormals[trivert.lightnormalindex][1];
						xyz[v].normal[2] = 127 * r_avertexnormals[trivert.lightnormalindex][2];
						xyz[v].normal[3] = 0;	// unused; for 4-byte alignment
						// QVR BEGIN: smoothed normals, the model's own occlusion and a muzzle flash's gun vertex in the spare bytes
						if (smoothnormals)
						{
							const unsigned packed = smoothnormals[desc[v].vertindex];
							xyz[v].normal[0] = (signed char) (packed & 255u);
							xyz[v].normal[1] = (signed char) ((packed >> 8) & 255u);
							xyz[v].normal[2] = (signed char) ((packed >> 16) & 255u);
						}
						// QVR: the model's own occlusion (255 open; the shader's PoseAO)
						xyz[v].xyz[3] = hdr == mainhdr && vertexao ? vertexao[f * hdr->numverts + desc[v].vertindex] : 255;

						// QVR: a muzzle flash's vertex: the gun vertex it rides on in the 4th bytes, the flag in the top bit
						if (flamerefs && hdr == mainhdr && flamerefs[v])
						{
							xyz[v].xyz[3] = (byte) ((flamerefs[v] - 1) & 255);
							xyz[v].normal[3] = (signed char) (unsigned char) (0x80 | ((flamerefs[v] - 1) >> 8));
						}
						// QVR END
					}

					vertofs += hdr->numverts_vbo * sizeof (meshxyz_t);
				}
				else // PV_MD3
				{
					size_t posesize = hdr->numverts_vbo * sizeof (md3pose_t);
					memcpy (vbodata + vertofs, (byte*)hdr + hdr->vertexes + f * posesize, posesize);
					vertofs += posesize;
				}
			}
		}
		// QVR BEGIN: the flame refs freed; the dequantised offsets (vr/vr_mdldequant.cpp)
		VR_HeapFree (flamerefs); // QVR

		// QVR: the dequantised offsets (vr/vr_mdldequant.cpp), in the poses' order
		if (mainhdr->poseverttype == PV_QUAKE1)
		{
			unsigned *frac;
			vertofs = GL_AlignSSBO (vertofs);
			for (hdr = mainhdr; hdr; hdr = Mod_NextSurface (hdr))
				hdr->vbofracofs = vertofs;
			frac = (unsigned *) (vbodata + vertofs);
			for (f = 0; f < mainhdr->numposes; f++)
			{
				for (hdr = mainhdr; hdr; hdr = Mod_NextSurface (hdr))
				{
					const aliasmesh_t *desc = (aliasmesh_t *) ((byte *) hdr + hdr->meshdesc);
					const unsigned *src = dequant && hdr->dequantready ? (const unsigned *) ((byte *) hdr + hdr->dequant) + hdr->numverts * f : NULL;
					for (v = 0; v < hdr->numverts_vbo; v++)
						*frac++ = src ? src[desc[v].vertindex] : 0;
				}
			}
			vertofs = (byte *) frac - vbodata;
		}
		// QVR END
	}
	else // PV_IQM
	{
		// copy vertices
		for (hdr = mainhdr; hdr; hdr = Mod_NextSurface (hdr))
		{
			memcpy (vbodata + vertofs, (byte *)hdr + hdr->vertexes, hdr->numverts_vbo * sizeof (iqmvert_t));
			vertofs += hdr->numverts_vbo * sizeof (iqmvert_t);
		}

		// copy bone poses
		vertofs = GL_AlignSSBO (vertofs);
		for (hdr = mainhdr; hdr; hdr = Mod_NextSurface (hdr))
			hdr->vboposeofs = vertofs;
		memcpy (vbodata + mainhdr->vboposeofs, (byte *)mainhdr + mainhdr->boneposedata, mainhdr->numposes * mainhdr->numbones * sizeof (bonepose_t));
	}

	vertofs = GL_AlignSSBO (vertofs);

	// fill in the ST coords at the end of the buffer
	if (mainhdr->poseverttype == PV_QUAKE1 || mainhdr->poseverttype == PV_MD3)
	{
		meshst_t *st = (meshst_t *) (vbodata + vertofs);
		for (hdr = mainhdr, numverts = 0; hdr; hdr = Mod_NextSurface (hdr))
		{
			const aliasmesh_t *desc = (aliasmesh_t *) ((byte *) hdr + hdr->meshdesc);

			//johnfitz -- padded skins
			float hscale = 1.0f / (float)TexMgr_PadConditional(hdr->skinwidth);
			float vscale = 1.0f / (float)TexMgr_PadConditional(hdr->skinheight);
			//johnfitz

			hdr->vbostofs = vertofs;
			for (f = 0; f < hdr->numverts_vbo; f++, st++) {
				st->st[0] = hscale * ((float)desc[f].st[0] + 0.5f);
				st->st[1] = vscale * ((float)desc[f].st[1] + 0.5f);
			}
		}
	}

	// QVR BEGIN: questopt5-12: its old block or buffers released; into a pool, or its own buffers
	GLMesh_ReleaseBuffers (m); // QVR (questopt5-12): its block in a pool, or its own buffers

	// QVR (questopt5-12): into a pool: the vertices at the block's start, the indices after them; every offset made the pool's
	if (r_alias_pool.value && GLMesh_PoolAlloc ((int) GL_AlignSSBO (totalvbosize) + (int) (numindexes * sizeof (unsigned short)), &m->meshpool, &m->meshpoolofs))
	{
		const meshpool_t *p = &meshpools[m->meshpool];
		const intptr_t base = m->meshpoolofs, idxbase = base + (intptr_t) GL_AlignSSBO (totalvbosize);
		const int align = GLMesh_PoolAlign ();

		m->meshpoolsize = ((int) GL_AlignSSBO (totalvbosize) + (int) (numindexes * sizeof (unsigned short)) + align - 1) / align * align;
		m->meshpool++;
		for (hdr = mainhdr; hdr; hdr = Mod_NextSurface (hdr))
		{
			hdr->vbovertofs += base;
			if (mainhdr->poseverttype == PV_IQM)
				hdr->vboposeofs += base;
			else
				hdr->vbostofs += base;
			if (mainhdr->poseverttype == PV_QUAKE1)
				hdr->vbofracofs += base;
			hdr->eboofs += idxbase;
		}
		GL_BindBuffer (GL_ARRAY_BUFFER, p->buffer);
		GL_WriteBufferRange (GL_ARRAY_BUFFER, base, totalvbosize, vbodata); // QVR (geomodquest2): a rested block (gl_mesh_pools.c)
		GL_WriteBufferRange (GL_ARRAY_BUFFER, idxbase, numindexes * sizeof (unsigned short), ebodata);
		m->meshvbo = m->meshindexesvbo = p->buffer;
		VR_HeapFree (vbodata);
		VR_HeapFree (ebodata);
		return;
	}
	meshpool_own++;
	// QVR END

	// upload indexes buffer
	// QVR: was GL_DeleteBuffer (m->meshindexesvbo): GLMesh_ReleaseBuffers above
	m->meshindexesvbo = GL_CreateBuffer (GL_ELEMENT_ARRAY_BUFFER, GL_STATIC_DRAW, va ("%s indices", m->name), numindexes * sizeof (unsigned short), ebodata);

	// upload vertexes buffer
	// QVR: was GL_DeleteBuffer (m->meshvbo): GLMesh_ReleaseBuffers above
	m->meshvbo = GL_CreateBuffer (GL_ARRAY_BUFFER, GL_STATIC_DRAW, va ("%s vertices", m->name), totalvbosize, vbodata);

	VR_HeapFree (vbodata); // QVR: the engine's counted heap
	VR_HeapFree (ebodata); // QVR: the engine's counted heap
}

/*
================
GLMesh_LoadVertexBuffers

Loop over all precached alias models, and upload each one to a VBO.
================
*/
void GLMesh_LoadVertexBuffers (void)
{
	int j;
	qmodel_t *m;
	aliashdr_t *hdr;

	for (j = 1; j < MAX_MODELS; j++)
	{
		if (!(m = cl.model_precache[j])) break;
		if (m->type != mod_alias) continue;

		hdr = (aliashdr_t *) Mod_Extradata (m);
		
		GLMesh_LoadVertexBuffer (m, hdr);
	}
}

/*
================
GLMesh_DeleteVertexBuffers

Delete VBOs for all loaded alias models
================
*/
// QVR BEGIN: one model's buffers freed (Mod_ReloadAliasModel)
void GLMesh_DeleteVertexBuffer (qmodel_t *m) // QVR: one model's (Mod_ReloadAliasModel)
{
	if (isDedicated)
		return;
	// QVR (questopt5-8): through GL_DeleteBuffer, so that no cached binding keeps the name (GL_BindBufferRange);
	// questopt5-12: or its pool block freed
	GLMesh_ReleaseBuffers (m);
}
// QVR END

void GLMesh_DeleteVertexBuffers (void)
{
	int j;
	qmodel_t *m;
	
	if (isDedicated)
		return;

	for (j = 1; j < MAX_MODELS; j++)
	{
		if (!(m = cl.model_precache[j])) break;
		if (m->type != mod_alias) continue;
		if (VR_ModelKept (m)) continue; // QVR: a campaign switch keeps it (vr_modelkeep.cpp)
		
		if (m->meshpool) // QVR BEGIN (questopt5-12): its pool block freed
		{
			GLMesh_ReleaseBuffers (m);
			continue;
		}
		// QVR END
		GL_DeleteBuffersFunc (1, &m->meshvbo);
		m->meshvbo = 0;

		GL_DeleteBuffersFunc (1, &m->meshindexesvbo);
		m->meshindexesvbo = 0;
	}
	GLMesh_PoolSettle (true); // QVR (geomodquest2): the map's blocks given back at once (a load: the GPU waited for)

	GL_ClearBufferBindings ();
}
