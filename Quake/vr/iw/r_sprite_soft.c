// QVR: soft sprites: R_SoftSpritesPending, R_DrawSpriteModelsSoft (vr/vr_particles.cpp).
// Moved as it was out of r_sprite.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
R_SoftSpritesPending -- QVR

Whether sprites were left for R_DrawSpriteModelsSoft this view.
=================
*/
qboolean R_SoftSpritesPending (void)
{
	return numsoftsprites > 0;
}

/*
=================
R_DrawSpriteModelsSoft -- QVR

The sprites R_DrawSpriteModels left, after the translucent pass (vr/vr_particles.cpp): fading out close in front of
the opaque scene, its distances along the view `distances` (0: none, drawn hard).
=================
*/
void R_DrawSpriteModelsSoft (GLuint distances)
{
	int i;
	if (!numsoftsprites)
		return;
	softpass = true;
	softdistances = distances;
	for (i = 0; i < numsoftsprites; i++)
		R_DrawSpriteModelCopies (softsprites[i], false);
	R_FlushSpriteInstances ();
	softpass = false;
	numsoftsprites = 0;
}
