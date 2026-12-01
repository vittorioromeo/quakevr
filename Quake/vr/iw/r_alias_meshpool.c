// QVR: questopt5-12: the alias mesh pools' draws (base vertex, attributes; R_AliasDrawSurf, R_AliasMeshBase, R_AliasMeshAttribs).
// Moved as it was out of r_alias.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR (questopt5-12): the alias mesh pools' draws (gl_mesh.c, r_alias_pool): the batch's base vertex (0: drawn by the
// attributes at its offsets, as before), and the attributes last set at a pool's start (its buffer, IQM's or the others'
// format, gl_attribserial after), kept while nothing else sets any. r_perf_off 1048576: every batch by its offsets (A/B).
static GLint aliasbasevertex; // seat-shared: the batch being drawn
// QVR (questopt5-13, r_perf_off 4194304: a measure, the pictures wrong): the view (r_framecount) whose first batch bound
// its textures; the later batches of that view bind none (what the binds cost the batches, the most texture arrays
// could take off)
static int aliastexmeasureview = -1; // seat-shared
static struct
{
	GLuint		buffer;
	int			iqm;
	unsigned	serial;
} aliaspoolattribs; // seat-shared: the GL context's attributes

static void R_AliasDrawSurf (const aliashdr_t *hdr, int count)
{
	if (aliasbasevertex)
		GL_DrawElementsInstancedBaseVertexFunc (GL_TRIANGLES, hdr->numindexes, GL_UNSIGNED_SHORT, (void*)hdr->eboofs, count, aliasbasevertex);
	else
		GL_DrawElementsInstancedFunc (GL_TRIANGLES, hdr->numindexes, GL_UNSIGNED_SHORT, (void*)hdr->eboofs, count);
}

// the batch's base vertex (aliasbasevertex; its first vertex's offset: 0 when drawn by its own offsets)
static intptr_t R_AliasMeshBase (const qmodel_t *model, const aliashdr_t *mainhdr, int poseverttype)
{
	const qboolean iqm = poseverttype == PV_IQM;
	const intptr_t first = iqm ? mainhdr->vbovertofs : mainhdr->vbostofs;
	const intptr_t stride = iqm ? (intptr_t) sizeof (iqmvert_t) : (intptr_t) sizeof (meshst_t);
	const intptr_t base = model->meshpool && GL_DrawElementsInstancedBaseVertexFunc && !((int) r_perf_off.value & 1048576) &&
		first % stride == 0 ? first : 0;

	aliasbasevertex = (GLint) (base / stride);
	return base;
}

// the model's vertex attributes: at the pool's start (drawn by base vertex: base its first vertex's offset), set only
// when they are not already, or at its own offsets (base 0)
static void R_AliasMeshAttribs (const qmodel_t *model, const aliashdr_t *mainhdr, int poseverttype, intptr_t base)
{
	const qboolean iqm = poseverttype == PV_IQM;
	const intptr_t first = iqm ? mainhdr->vbovertofs : mainhdr->vbostofs;

	if (base &&aliaspoolattribs.buffer == model->meshvbo && aliaspoolattribs.iqm == iqm && aliaspoolattribs.serial == gl_attribserial)
		return;
	GL_BindBuffer (GL_ARRAY_BUFFER, model->meshvbo);
	if (iqm)
	{
		GL_VertexAttribPointerFunc (0, 3, GL_FLOAT, GL_FALSE, sizeof (iqmvert_t), (void*)(first - base + offsetof (iqmvert_t, xyz)));
		GL_VertexAttribPointerFunc (1, 4, GL_BYTE, GL_TRUE, sizeof (iqmvert_t), (void*)(first - base + offsetof (iqmvert_t, norm)));
		GL_VertexAttribPointerFunc (2, 2, GL_FLOAT, GL_FALSE, sizeof (iqmvert_t), (void*)(first - base + offsetof (iqmvert_t, st)));
		GL_VertexAttribPointerFunc (3, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof (iqmvert_t), (void*)(first - base + offsetof (iqmvert_t, weight)));
		GL_VertexAttribIPointerFunc (4, 4, GL_UNSIGNED_BYTE, sizeof (iqmvert_t), (void*)(first - base + offsetof (iqmvert_t, idx)));
	}
	else // PV_QUAKE1 || PV_MD3
		GL_VertexAttribPointerFunc (0, 2, GL_FLOAT, GL_FALSE, sizeof (meshst_t), (void*)(first - base));
	aliaspoolattribs.buffer = base ? model->meshvbo : 0;
	aliaspoolattribs.iqm = iqm;
	aliaspoolattribs.serial = gl_attribserial;
}
