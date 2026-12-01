// QVR: SV_HeldUntilSpawned: (test scripts) a player cheat sent before the spawn is held until then.
// Moved as it was out of host_cmd.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==================
SV_HeldUntilSpawned

QVR: a player cheat (god, notarget, noclip, fly, give, setpos) the client sent before it spawned: Host_Spawn_f clears its
edict and PutClientInServer sets it up afresh, so the command would be lost (a test script's "map x; god" reaches the server
with the signon). Kept and run once the client has spawned (Host_Begin_f). True: held.
==================
*/
static qboolean SV_HeldUntilSpawned (void)
{
	if (host_client->spawned)
		return false;
	q_strlcat (host_client->heldcmds, Cmd_Argv (0), sizeof (host_client->heldcmds));
	q_strlcat (host_client->heldcmds, " ", sizeof (host_client->heldcmds));
	q_strlcat (host_client->heldcmds, Cmd_Args () ? Cmd_Args () : "", sizeof (host_client->heldcmds));
	q_strlcat (host_client->heldcmds, "\n", sizeof (host_client->heldcmds));
	return true;
}
