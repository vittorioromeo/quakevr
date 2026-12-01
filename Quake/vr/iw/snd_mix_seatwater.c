// QVR: splitscreen: a seat under water hears its sounds muffled.
// Moved as it was out of snd_mix.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: splitscreen phase 8: the channels heard best by a seat under water (channel_t's seatwater; several listeners)
// painted apart, muffled at full strength (snd_waterfx) and added to the others: the seat in the water hears its sounds
// muffled, the seat on land its own clear (one listener: the whole mix filtered by S_UnderwaterFilter, as before).
// seat-shared: the mix's (its pool thread, after S_Update)
static struct {
	portable_samplepair_t	buffer[PAINTBUFFER_SIZE];
	float	accum[2];
} seatwet;

static void S_SeatWaterBus (int count)
{
	int i;
	const float alpha = exp (-CLAMP (0.f, snd_waterfx.value, 2.f) * log (12.f));
	for (i = 0; i < count; i++)
	{
		seatwet.accum[0] += alpha * (paintbuffer[i].left  - seatwet.accum[0]);
		seatwet.accum[1] += alpha * (paintbuffer[i].right - seatwet.accum[1]);
		seatwet.buffer[i].left  = (int) seatwet.accum[0];
		seatwet.buffer[i].right = (int) seatwet.accum[1];
	}
	memset (paintbuffer, 0, count * sizeof (portable_samplepair_t));
}
