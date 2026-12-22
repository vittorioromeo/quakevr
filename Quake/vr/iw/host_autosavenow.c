// QVR: vr_autosave_now, the debug menu's autosave.
// Moved as it was out of host.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==================
Host_AutosaveNow_f

QVR: vr_autosave_now (Debug > Tests > Saves): the autosave the game makes as a level starts or at a quiet moment
(Host_CheckAutosave), made now: the same name (VR_AutosaveName: autosave/<map>, <folder>~<map> for the other campaigns,
<package>~<map> for a Map Library package) and rotation (vr_autosave_slots), whatever sv_autosave, the score, the cheats
or the safety wait say. Refused where the game makes none: a multiplayer game (co-op or deathmatch: saves are single
player only), Quake VR's own maps (the hub, the tutorial), an Ironman run, the intermission.
==================
*/
static void Host_AutosaveNow_f (void)
{
	char autosavename[MAX_QPATH];

	if (!sv.active || !Host_HasClient () || !svs.clients || !svs.clients->active)
	{
		Con_Printf ("vr_autosave_now: no game running here\n");
		return;
	}
	if (svs.maxclients != 1)
	{
		Con_Printf ("vr_autosave_now: none in a multiplayer game (%d players: co-op and deathmatch make no autosaves)\n", svs.maxclients);
		return;
	}
	if (VR_ArenaNoSave ()) // (Arena Mode: never an autosave, his call 2026-11-15; an arena on another map neither)
	{
		Con_Printf ("vr_autosave_now: none in Arena Mode (the arena never autosaves)\n");
		return;
	}
	if (!VR_AutosaveAllowed (sv.name))
	{
		Con_Printf ("vr_autosave_now: none on Quake VR's own maps (%s)\n", sv.name);
		return;
	}
	if (VR_RunIronman ())
	{
		Con_Printf ("vr_autosave_now: none in an Ironman run\n");
		return;
	}
	if (VR_ServerIntermission ())
	{
		Con_Printf ("vr_autosave_now: none at the intermission\n");
		return;
	}
	VR_AutosaveName (sv.name, autosavename, sizeof (autosavename));
	sv.autosave.time = sv.qcvm.time;
	sv.autosave.cheat = 0;
	sv.autosave.level_started = true; // (this is the level's start one, if it had not come yet)
	sv.autosave.wait_since = 0.;
	sv.autosave.wait_reason = NULL;
	Con_Printf ("vr_autosave_now: %s%s\n", autosavename, sv_autosave.value ? "" : " (sv_autosave is 0: the game makes none itself)");
	Cbuf_InsertText (va ("save %s 0 rotate\n", Cmd_Quote (autosavename))); // (next, before any queued command)
}
