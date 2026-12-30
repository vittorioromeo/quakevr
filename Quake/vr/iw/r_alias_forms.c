// QVR: whose pass a list of models draws into, the models' forms and their settings, the shadow maps' clip plane.
// Included by r_alias.c (one translation unit). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
R_AliasPassBegin -- QVR

A list of models begins: whose pass it draws into, and the settings that hold for it (VR_ShaderSettings reads many cvars)
=================
*/
static const r_view_t	*aliasview; // seat-shared: whose pass is drawn into (NULL: no view's, or no pass is open)
static int				aliaslite; // seat-shared: VR_ShaderSettings's bits
static qvk_zrange		aliaszrange; // seat-shared: the view model's part of the depth, the triangles' in front of it all
static qboolean			aliasoitpass; // seat-shared: V4 is drawn (R_AliasTranslucent_Draw)
static void R_AliasPassBegin (void)
{
	if (!R_OpenPass (&aliasview))
		aliasview = NULL;
	aliaslite = VR_ShaderSettings ();
}

// QVR: the settings word stays at 0 outside the models' draws: whoever wants another sets it for its own
static void R_AliasPassEnd (void)
{
	aliasview = NULL;
	qvk_constants (0);
}

/*
=================
R_AliasFormsOn, R_AliasSettings, R_AliasForm -- QVR

The models' forms that leave out what no instance of a batch needs (VR_AliasPlainNeeds): each is the shader without discard,
with another settings word, by which the driver compiles the unused parts away (glquake.h, ALIASFORM_*)
=================
*/
#define ALIASFEATURES ((aliaslite >> 9) & 1023) // the settings' bits 9 to 18 (QVK_SET_MODEL_NO_*): what a form may leave out

static qboolean R_AliasFormsOn (void) { return VR_LiteForms (VR_SHADER_PCFORM_MODELS) && ALIASFEATURES != 0; }

static uint32_t R_AliasSettings (void) // every alias program's
{
	const uint32_t lights = QVK_SET_NO_DLIGHT_FALLOFF | QVK_SET_SHADOW_FILTER_FIXED | QVK_SET_SHADOW_FILTER (3) | QVK_SET_ONE_FILTER | QVK_SET_PLAIN_LIGHTS;
	if (!(aliaslite & 256)) // (vr_gl_alias_lite 0)
		return 0;
	return ((uint32_t) aliaslite & (lights | QVK_SET_NO_PARALLAX | QVK_SET_NO_RETROLIGHT | QVK_SET_NO_RETRO)) | (aliaslite & 8 ? QVK_SET_MODEL_NO_AO : 0);
}

static uint16_t R_AliasForm (const entity_t *e, int mode, int poseverttype, int variant, uint32_t *settings, int *formid)
{
	uint32_t	word = 0;
	uint16_t	program;
	int			keep; // the features kept (VR_AliasPlainNeeds' bits)

	*formid = 2;
	if (!R_AliasFormsOn ())
		return QVK_ALIAS_OPAQUE_AT (mode, poseverttype);
	variant &= (aliaslite & VR_SHADER_LITE_NOFB_BIT ? ALIASVAR_NOFB : 0) | (aliaslite & VR_SHADER_LITE_FLAT_BIT ? ALIASVAR_FLAT : 0);
	if (VR_AliasLeanWanted () && VR_AliasLeanUse (e, aliasneeds)) // QVR (questspikes3): the world's models' lean form (vr_models_lean)
	{
		*formid = 7;
		program = QVK_ALIAS_LEAN_AT (mode, poseverttype);
		word = QVK_SET_MODEL_NO_SKIN | QVK_SET_MODEL_NO_DENTS | QVK_SET_MODEL_NO_STUMP | QVK_SET_MODEL_NO_BUMP | QVK_SET_MODEL_NO_MORPH | QVK_SET_MODEL_NO_AO |
			(VR_AliasLeanVertexLight () ? QVK_SET_MODEL_VERTEX_LIGHT : 0);
	}
	else
	{
		if (VR_AliasPlainUse (aliasneeds))
			*formid = 3, keep = 0, program = QVK_ALIAS_PLAIN_AT (mode, poseverttype);
		else if (VR_AliasGoreUse (aliasneeds))
		{
			// A reflective or elite monster still uses the gore shader. Keep its rim
			// when needed without adding the full model shader to the whole batch.
			*formid = 4;
			keep = VR_ALIAS_GORE_NEEDS | (aliasneeds & VR_ALIAS_RIM_NEED);
			program = QVK_ALIAS_GORE_AT (mode, poseverttype);
		}
		else if (VR_AliasSkinUse (aliasneeds))
			*formid = 5, keep = VR_ALIAS_SKIN_NEEDS, program = QVK_ALIAS_SKIN_AT (mode, poseverttype);
		else
			return QVK_ALIAS_OPAQUE_AT (mode, poseverttype);
		word = (uint32_t) (ALIASFEATURES & ~keep) << 9 | ((uint32_t) aliaslite & QVK_SET_MODEL_VERTEX_LIGHT);
	}
	*settings |= word | (variant & ALIASVAR_NOFB ? QVK_SET_MODEL_NO_FULLBRIGHT : 0) | (variant & ALIASVAR_FLAT ? QVK_SET_MODEL_NO_DLIGHTS : 0);
	*formid |= variant << 3;
	return program;
}

/*
=================
R_AliasShadowClip -- QVR

The shadow maps' casters drawn from now on are cut by the plane where the light comes out of a teleporter (NULL: none)
=================
*/
static float aliasshadowclip[4]; // seat-shared
static qboolean aliasshadowclipped; // seat-shared
void R_AliasShadowClip (const float plane[4])
{
	aliasshadowclipped = plane != NULL;
	if (plane)
		memcpy (aliasshadowclip, plane, sizeof (aliasshadowclip));
}

// The triangles shown (r_showtris): in front of everything, or each where its model is
static qvk_zrange R_AliasTrianglesRange (const entity_t *e)
{
	return r_showtris.value == 1.f ? QVK_RANGE_NEAR : e == &cl.viewent ? QVK_RANGE_VIEWMODEL : QVK_RANGE_FULL;
}
