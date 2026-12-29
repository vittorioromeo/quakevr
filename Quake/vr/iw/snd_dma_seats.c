// QVR: splitscreen: the seats' listeners and the desk player's spatialization.
// Moved as it was out of snd_dma.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: splitscreen: the drawn seats' listeners (seats in tiles: CL_SeatListeners, set by S_Update; 0 or 1: the one
// listener above, as before). A channel is spatialized from each and keeps the loudest (SND_Spatialize); a seat's own
// player's sounds are full volume, as the one player's are.
// seat-shared: the mix's, every seat's listener (S_Update)
static int		snd_seatlisteners;
// seat-shared: (the same)
static vec3_t	snd_seatorg[MAX_SPLITSEATS];
// seat-shared: (the same)
static vec3_t	snd_seatright[MAX_SPLITSEATS];
// seat-shared: (the same)
static int		snd_seatent[MAX_SPLITSEATS];
// QVR: seatlocal: each listener's seat (channel_t's seat: the seat hearing it best, whose controller its level rumbles)
// seat-shared: (the same)
static int		snd_seatidx[MAX_SPLITSEATS];
// QVR: splitscreen phase 8: each listener under water (its leaf's contents; seat 0's cl.forceunderwater too): the channels
// it hears best are muffled alone (channel_t's seatwater: snd_mix.c paints them apart and filters them).
// seat-shared: (the same)
static int		snd_seatwater[MAX_SPLITSEATS];

int S_SeatListeners (void)
{
	return snd_seatlisteners;
}

// QVR: mixedseats phase 4: the desk player's listener (CL_DeskListener) and how his sound is heard (q_sound.h snd_deskmode)
// seat-shared: the mix's (S_Update sets it; the pool's mix reads it between S_MixKick and S_MixJoin)
int		snd_deskmode;
// seat-shared: the desk listener (S_Update)
static struct
{
	vec3_t	org, right;
	int		ent;
	float	level; // shared: his listener's share
	int		water; // own output: desk listener under water
} snd_desk;

int S_DeskUnderwater (void)
{
	return snd_deskmode == 2 ? snd_desk.water : 0;
}

// QVR: a channel's volumes from the desk player's listener (channel_t's deskleft, deskright), as Quake spatializes from
// the one listener: his own player's sounds full. Shared (snd_deskmode 1): at vr_coop_flatseat_audio_level, less what
// the headset's listener already hears (leftvol, rightvol, just set): a sound both hear is not doubled, one only he is
// near is added (the splitscreen rule's nearest listener, kept off the headset's own mix and its spatial voices).
static void S_SpatializeDesk (channel_t *ch)
{
	vec3_t	v;
	float	l, r;
	if (!snd_deskmode || ch->entchannel < 0)
	{
		ch->deskleft = ch->deskright = 0;
		return;
	}
	if (ch->entnum > 0 && ch->entnum == snd_desk.ent)
		l = r = (float) ch->master_vol;
	else
	{
		float dist, dot;
		VectorSubtract (ch->origin, snd_desk.org, v);
		dist = VectorNormalize (v) * ch->dist_mult * VR_SndFalloffScale ();
		dot = shm && shm->channels == 1 ? 0.f : DotProduct (snd_desk.right, v);
		l = (float) ch->master_vol * (1.f - dist) * (1.f - dot);
		r = (float) ch->master_vol * (1.f - dist) * (1.f + dot);
	}
	l *= ch->mixgain; // QVR: soundmix: its category's gain (SND_Spatialize set it just before)
	r *= ch->mixgain;
	if (snd_deskmode == 1)
	{
		l = l * snd_desk.level - (float) ch->leftvol;
		r = r * snd_desk.level - (float) ch->rightvol;
	}
	ch->deskleft = l > 0.f ? (int) l : 0;
	ch->deskright = r > 0.f ? (int) r : 0;
}
