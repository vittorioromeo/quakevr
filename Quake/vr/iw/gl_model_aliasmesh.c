// QVR: CPU mesh construction from gl_mesh.c (original by MH from RMQEngine).
// Keep the same indexed geometry in the model cache on both client and server.
static void Mod_BuildAliasMesh (qmodel_t *model, aliashdr_t *pheader, const stvert_t *stverts,
                                const dtriangle_t *triangles, trivertx_t *const *poseverts)
{
	VR_TRACY_SCOPE ("alias draw lists"); // QVR: profiling builds only
	int i, j;
	int mark;
	trivertx_t *verts;
	unsigned short *indexes;
	unsigned short *remap;
	aliasmesh_t *desc;

	// first, copy the verts onto the hunk
	verts = (trivertx_t *) Hunk_Alloc (pheader->numposes * pheader->numverts * sizeof(trivertx_t)); // QVR: was Hunk_AllocNoFill (zone.c has none)
	pheader->vertexes = (byte *)verts - (byte *)pheader;
	for (i=0 ; i<pheader->numposes ; i++)
		for (j=0 ; j<pheader->numverts ; j++)
			verts[i*pheader->numverts + j] = poseverts[i][j];

	// QVR BEGIN: room for each vertex's path along its animations dequantised (vr/vr_mdldequant.cpp), computed
	// by the first upload (GLMesh_LoadVertexBuffer): the positions' offsets, then the normals
	pheader->dequant = (byte *) Hunk_Alloc (pheader->numposes * pheader->numverts * 2 * sizeof (unsigned)) - (byte *)pheader;
	pheader->dequantready = 0;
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
	remap = (unsigned short *) Hunk_Alloc (pheader->numverts * 2 * sizeof (remap[0]));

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
					s += pheader->skinwidth / 2;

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
	if (Mod_View ())
		Mod_View ()->uploadMesh (model, pheader);
}
