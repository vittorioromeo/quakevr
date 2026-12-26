// Quake/r_hooks_stub.c -- an empty function for every hook of r_passes.h, for as long as the Vulkan port runs. Whoever writes the
// real one deletes its line here (one line a function, by the piece that owns it: DESIGN.md, 2 and 11). At the end the file goes.
#include <stdbool.h>
#include <string.h>
#include "r_passes.h"
// ---- C1
void R_Uploads_Frame (const r_view_t *views, int count) { (void) views, (void) count; }
void R_DebugLines_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void R_DrawView (r_view_t *v) { (void) v; }
void VR_PostDraw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
// ---- D1
bool R_World_Gather (r_view_t *v) { (void) v; return false; }
void R_WorldPrepass_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void R_World_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void R_WaterOpaque_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void R_WaterTranslucent_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
// ---- D2
void VR_RuntimeBrushes_Frame (const r_view_t *views, int count) { (void) views, (void) count; }
bool R_Clusters_Gather (r_view_t *v) { (void) v; return false; }
// ---- D3
bool R_Alias_Gather (r_view_t *v) { (void) v; return false; }
void R_Alias_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void R_AliasTranslucent_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void R_ViewModel_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
// ---- D4
bool R_Sprites_Gather (r_view_t *v) { (void) v; return false; }
bool R_Particles_Gather (r_view_t *v) { (void) v; return false; }
bool R_Sky_Gather (r_view_t *v) { (void) v; return false; }
void R_Sprites_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void R_Particles_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void R_Sky_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void R_ParticlesTranslucent_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
// ---- E1
bool VR_SceneText_Gather (r_view_t *v) { (void) v; return false; }
bool VR_Particles_Gather (r_view_t *v) { (void) v; return false; }
void VR_SceneOpaque_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void VR_SceneEffects_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void VR_SceneTranslucent_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void VR_ParticlesHalf_Between (r_view_t *v) { (void) v; }
// ---- E2
void VR_HiddenArea_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void VR_UiDraw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
// ---- E4
void VR_TemporalResolve_Between (r_view_t *v) { (void) v; }
void VR_Upscale_Between (r_view_t *v) { (void) v; }
// ---- E5
bool VR_Haze_Gather (r_view_t *v) { (void) v; return false; }
bool VR_BulletTrails_Gather (r_view_t *v) { (void) v; return false; }
void VR_Haze_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void VR_BulletTrails_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void VR_Bloom_Between (r_view_t *v) { (void) v; }
void VR_Haze_Between (r_view_t *v) { (void) v; }
void VR_BulletTrails_Between (r_view_t *v) { (void) v; }
// ---- E6
void VR_ShadowMaps_Frame (const r_view_t *views, int count) { (void) views, (void) count; }
// ---- E7
void VR_EnvCubes_Frame (const r_view_t *views, int count) { (void) views, (void) count; }
// ---- E8
bool VR_Water_Gather (r_view_t *v) { (void) v; return false; }
void VR_WaterDistances_Between (r_view_t *v) { (void) v; }
void VR_WaterOpaqueCopy_Between (r_view_t *v) { (void) v; }
// ---- E9
bool VR_Weather_Gather (r_view_t *v) { (void) v; return false; }
// ---- E10
bool VR_Portals_Gather (r_view_t *v) { (void) v; return false; }
bool VR_Wash_Gather (r_view_t *v) { (void) v; return false; }
void VR_PortalMask_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void VR_Wash_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
int VR_PortalViews (const r_view_t *of, r_view_t *out, int max) { (void) of, (void) out, (void) max; return 0; }
bool R_ViewFrustum (r_view_t *v) // r_passes.c's. Planes of zeros hold everything: nothing is culled; the axes are the world's
{
	int e, i;
	memset (v->frustum, 0, sizeof (v->frustum));
	memset (v->axes, 0, sizeof (v->axes));
	for (i = 0; i < 3; i++)
	{
		for (e = 0, v->middle[i] = 0.f; e < v->eyes; e++)
			v->middle[i] += v->origin[e][i] / (float) v->eyes;
		v->axes[i][i] = 1.f;
	}
	return true;
}
// ---- F1
bool VR_Grass_Gather (r_view_t *v) { (void) v; return false; }
// ---- F2
bool VR_Moss_Gather (r_view_t *v) { (void) v; return false; }
bool VR_Webs_Gather (r_view_t *v) { (void) v; return false; }
bool VR_Shafts_Gather (r_view_t *v) { (void) v; return false; }
bool VR_SunVolume_Gather (r_view_t *v) { (void) v; return false; }
void VR_SunVolume_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
void VR_SunVolume_Between (r_view_t *v) { (void) v; }
// ---- F3
void VR_DecalBakes_Frame (const r_view_t *views, int count) { (void) views, (void) count; }
bool VR_Decals_Gather (r_view_t *v) { (void) v; return false; }
void VR_ArenaXray_Draw (qvk_cmd *c, const r_view_t *v) { (void) c, (void) v; }
// ---- F4
void VR_WoundBakes_Frame (const r_view_t *views, int count) { (void) views, (void) count; }
// ---- G4
void VR_Dlss_Between (r_view_t *v) { (void) v; }
