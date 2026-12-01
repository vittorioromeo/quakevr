// QVR: snd_cutoffs, the sounds a new one cut off.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: the sounds still playing that a new one cut off (snd_cutoffs; archive/ROUND22.md, "Sounds cutting each other off"):
// replaced on their entity's own channel, or taken as the oldest when no channel was free (and of those, the player's).
static int cutSameChannel, cutNoFreeChannel, cutPlayer;
static qboolean cutLog;

static void S_CountCutoff (const channel_t *ch, int entnum, int entchannel, const sfx_t *by)
{
	const qboolean same = !S_AUTOCHANNEL (entchannel) && ch->entnum == entnum &&
		(ch->entchannel == entchannel || entchannel == -1); // (-1: a local sound, which took any of the entity's before)
	if (same)
		cutSameChannel++;
	else
		cutNoFreeChannel++;
	if (ch->entnum == cl.viewentity)
		cutPlayer++;
	if (cutLog)
		Con_Printf ("snd_cutoffs: %s (entity %d channel %d) cut off by %s (%s)\n", ch->sfx->name, ch->entnum, ch->entchannel,
			by->name, entchannel == -1 && same ? "a local sound" : same ? "same channel" : "no free channel");
}

// snd_cutoffs [reset | log]: the counts; "reset" zeroes them; "log" prints each cut-off from now on (again: stops).
static void S_Cutoffs_f (void)
{
	if (Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "reset"))
	{
		cutSameChannel = cutNoFreeChannel = cutPlayer = 0;
		Con_Printf ("snd_cutoffs: reset\n");
		return;
	}
	if (Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "log"))
	{
		cutLog = !cutLog;
		Con_Printf ("snd_cutoffs: logging %s\n", cutLog ? "on" : "off");
		return;
	}
	Con_Printf ("snd_cutoffs: %d same channel, %d no free channel, %d of them the player's\n", cutSameChannel,
		cutNoFreeChannel, cutPlayer);
}
