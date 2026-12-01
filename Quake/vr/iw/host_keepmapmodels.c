// QVR: the item boxes' brush models kept over map changes.
// Moved as it was out of host.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
Host_KeepMapModels -- QVR: the item boxes' brush models (vr/vr_modelkeep.cpp VR_MapModelsLoad) loaded, if none are
kept, right after Host_ClearMemory: host_hunklevel raised over them, so that every map's Host_ClearMemory keeps them
(with their textures) until a file of theirs changes
================
*/
void Host_KeepMapModels (void)
{
	if (VR_MapModelsLoad ())
		host_hunklevel = Hunk_LowMark ();
}
