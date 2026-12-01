// QVR: SV_SignonReplyStale: a signon reply that answers the level before is ignored.
// Moved as it was out of host_cmd.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==================
SV_SignonReplyStale -- QVR

A signon reply (prespawn, spawn, begin) read while this level's svc_serverinfo is still in the client's .message (not
sent yet: SV_SendServerinfo, SV_SendClientMessages) answers the level before. A changelevel in the frames of the
client's signon (`map e1m1; wait3; changelevel e1m2`) found its "begin" queued, the new level took it, the client was
sent datagrams before it had the new serverinfo, and its cleared state read them as "Illegible server message 39"
(svc_quakevr; archive/ROUND24.md, "The changelevel error"). Ignored: the new serverinfo starts the client's signon again.
==================
*/
static qboolean SV_SignonReplyStale (const char *cmd)
{
	if (!host_client->serverinfo_unsent)
		return false;
	Con_DPrintf ("%s from %s ignored: sent before the level's serverinfo\n", cmd, host_client->name);
	return true;
}
