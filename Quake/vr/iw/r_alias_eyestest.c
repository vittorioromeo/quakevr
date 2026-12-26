// QVR: vr_alias_eyes (developer builds): the view just drawn, drawn again for two eyes in one pass, then for each eye alone,
// and the pictures compared; and VR_AliasNearEye asked about two places at once.
// Included by r_alias.c (one translation unit). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).
#ifndef QVR_RELEASE

bool vk_pipelines_patient (bool on); // vk/vk_core.h, which needs Vulkan's headers: a pipeline that is missing is waited for

static float aliaseyestest; // seat-shared: a developer's test: the distance between the eyes to draw next, 0 nothing to do

static void R_AliasEyesTest_f (void)
{
	aliaseyestest = Cmd_Argc () > 1 ? (float) atof (Cmd_Argv (1)) : 2.6f;
}

// The view of an eye beside `of`'s: the same projection from another place.
static void R_AliasEyeBeside (r_view_t *v, int eye, const r_view_t *of, float aside)
{
	int i;

	for (i = 0; i < 3; i++)
		v->origin[eye][i] = of->origin[0][i] + aside * of->axes[1][i];
	memcpy (v->viewproj[eye], of->viewproj[0], sizeof (v->viewproj[eye]));
	for (i = 0; i < 4; i++)
		v->viewproj[eye][12 + i] -= aside * (of->viewproj[0][i] * of->axes[1][0] + of->viewproj[0][4 + i] * of->axes[1][1] + of->viewproj[0][8 + i] * of->axes[1][2]);
}

static float *R_AliasTestPicture (const r_view_t *of, r_targets_t *t, const float *aside, int eyes, int count[2])
{
	r_view_t v = {.kind = of->kind, .seat = of->seat, .eyes = eyes, .samples = of->samples, .stream = QVK_VIEWS, .width = of->width, .height = of->height,
				  .area = {0, 0, of->width, of->height}};
	const size_t size = (size_t) of->width * (size_t) of->height * 4;
	float *pixels = (float *) malloc (size * (size_t) eyes * sizeof (float));
	int i;

	if (!pixels)
		Sys_Error ("vr_alias_eyes: out of memory");
	for (i = 0; i < eyes; i++)
		R_AliasEyeBeside (&v, i, of, aside[i]);
	if (!R_ViewFrustum (&v))
		Con_SafePrintf ("ALIASEYES no frustum\n");
	R_ViewTargets (&v, t, of->width, of->height, QVK_RGBA16F, 0);
	count[0] = rs_aliaspasses;
	R_DrawRound (&v, 1);
	count[0] = rs_aliaspasses - count[0];
	for (i = 0; i < eyes; i++)
		if (!qvk_read (v.composite, 0, i, v.area, QVK_RGBA32F, pixels + size * (size_t) i))
			Con_SafePrintf ("ALIASEYES nothing read\n");
	return pixels;
}

// An eye in the middle of a held item's bounds, another far away: inside for one is inside for both.
static void R_AliasNearEyesTest (void)
{
	const int wanted[4] = {3, 3, 3, 1};
	float matrix[16] = {0}, places[4][2][3];
	int i, k, count, got[4], asked = 0, wrong = 0;
	entity_t **ents = R_GetVisEntities (mod_alias, false, &count);

	for (i = 0; i < count; i++)
	{
		const entity_t *e = ents[i];
		const aliashdr_t *hdr;
		if (!VR_IsViewEntity (e) || !VR_AliasNearEye (e, matrix, Mod_Extradata (e->model), NULL, 0))
			continue;
		hdr = (const aliashdr_t *) Mod_Extradata (e->model);
		memset (matrix, 0, sizeof (matrix));
		memset (places, 0, sizeof (places));
		for (k = 0; k < 3; k++) // the model's packed vertices as they are, 100 units along
		{
			const float middle = ((e->model->mins[k] + e->model->maxs[k]) * 0.5f - hdr->scale_origin[k]) / hdr->scale[k];
			matrix[k * 5] = 1.f;
			matrix[12 + k] = 100.f;
			places[0][0][k] = places[0][1][k] = places[1][0][k] = places[2][1][k] = middle + 100.f;
			places[1][1][k] = places[2][0][k] = places[3][0][k] = places[3][1][k] = middle + 100000.f;
		}
		matrix[15] = 1.f;
		for (k = 0; k < 4; k++)
			got[k] = VR_AliasNearEye (e, matrix, hdr, (const float (*)[3]) places[k], 2);
		if (got[0] != 3) // (your own body: never drawn from inside)
			continue;
		asked++;
		for (k = 0; k < 4; k++)
			wrong += got[k] != wanted[k];
		if (asked == 1 || memcmp (got, wanted, sizeof (got)))
			Con_SafePrintf ("ALIASEYES near %s: both inside %d, the first %d, the second %d, none %d\n", e->model->name, got[0], got[1], got[2], got[3]);
	}
	Con_SafePrintf ("ALIASEYES near: %d models asked, %d answers wrong\n", asked, wrong);
}

void R_AliasEyesTestFrame (const r_view_t *of)
{
	const float half = aliaseyestest * 0.5f, asides[2] = {-half, half};
	const size_t size = (size_t) of->width * (size_t) of->height * 4;
	r_targets_t targets[2] = {{{0}}, {{0}}};
	float *both, *one[2];
	int eye, draws[3][2];
	bool ok = true;

	if (!aliaseyestest || of->kind != R_VIEW_FLAT)
		return;
	aliaseyestest = 0.f;
	vk_pipelines_patient (true);
	R_AliasNearEyesTest ();
	both = R_AliasTestPicture (of, &targets[0], asides, 2, draws[0]);
	for (eye = 0; eye < 2; eye++)
		one[eye] = R_AliasTestPicture (of, &targets[1], asides + eye, 1, draws[1 + eye]);
	for (eye = 0; eye < 2; eye++)
	{
		const float *a = both + size * (size_t) eye, *b = one[eye], *other = one[!eye];
		int covered = 0, differ = 0, sides = 0;
		float most = 0.f;
		size_t i, k;
		for (i = 0; i < size; i += 4)
		{
			float d = 0.f, s = 0.f, c = 0.f;
			for (k = 0; k < 3; k++)
			{
				d = q_max (d, fabsf (a[i + k] - b[i + k]));
				s = q_max (s, fabsf (a[i + k] - other[i + k]));
				c = q_max (c, fabsf (b[i + k] - r_clearvalue[k]));
			}
			covered += c > 1.f / 64.f;
			differ += d > 2.f / 255.f;
			sides += s > 2.f / 255.f;
			most = q_max (most, d);
		}
		ok = ok && covered && differ * 1000 <= covered;
		Con_SafePrintf ("ALIASEYES eye %d: %d pixels drawn, %d of them another in the pass of both (most %.4f); %d differ from the other eye's picture\n", eye, covered, differ, most, sides);
	}
	Con_SafePrintf ("ALIASEYES %s: %dx%d, samples %d, %d triangles for both, %d and %d for one\n", ok ? "OK" : "FAILED", of->width, of->height, of->samples, draws[0][0], draws[1][0], draws[2][0]);
	free (both);
	free (one[0]);
	free (one[1]);
	R_FreeTargets (&targets[0]);
	R_FreeTargets (&targets[1]);
	{
		r_view_t again = *of; // (what follows the view reads its globals)
		R_SetupView (&again);
	}
}

void R_AliasEyesTestInit (void) { Cmd_AddCommand ("vr_alias_eyes", R_AliasEyesTest_f); }

#else

void R_AliasEyesTestInit (void) {}
void R_AliasEyesTestFrame (const r_view_t *of) { (void) of; }

#endif
