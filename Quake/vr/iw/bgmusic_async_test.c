// Included from bgmusic.c in test builds. Drive the real decode job, ring and EOF handling with one marker.
#include "snd_codeci.h"

static int BGM_TestRead (snd_stream_t *stream, int bytes, void *data)
{
	int *reads = stream->priv;
	if ((*reads)++ || !bytes)
		return 0;
	*(byte *)data = 129;
	return 1;
}

static void BGM_TestClose (snd_stream_t *stream)
{
	(void)stream; // stack fixture
}

static int BGM_StreamTest (void)
{
	snd_codec_t codec = {0};
	snd_stream_t probe = {0};
	int reads = 0, index;
	qboolean pause, marker, tail, ended, chunks = true;
	int i, count;
	byte signal[] = {128, 132, 124, 127, 131, 130, 126};
	portable_samplepair_t whole[16];

	S_MixJoin ();
	if (!shm || shm->speed <= 0 || bgmstream || bgmsource.pausemask || bgmvolume.value <= 0.f)
	{
		Con_Printf ("music stream: FAIL requires an idle sound device and positive bgmvolume\n");
		return 0;
	}
	codec.codec_read = BGM_TestRead;
	codec.codec_close = BGM_TestClose;
	probe.codec = &codec;
	probe.priv = &reads;
	probe.status = STREAM_PLAY;
	probe.info.rate = shm->speed;
	probe.info.channels = probe.info.width = 1;
	bgmstream = &probe;
	BGM_Pause ();
	BGM_PauseFor (BGM_PAUSE_GAME);
	BGM_ResumeFor (BGM_PAUSE_GAME);
	pause = BGM_DesiredGain () == 0.f;
	BGM_Resume ();
	pause = pause && BGM_DesiredGain () > 0.f;

	index = paintedtime & (MAX_RAW_SAMPLES - 1);
	s_rawend = paintedtime;
	marker = VR_MusicAsyncKick (bgmstream, 1, BGM_DecodeChunk, 0);
	VR_MusicAsyncWait (); // a wait (e.g. a loop change) must not discard the result
	BGM_UpdateStreamAsync ();
	marker = marker && s_rawend == paintedtime + 1 && s_rawsamples[index].left == 65536;
	VR_MusicAsyncWait ();
	if (bgmstream)
		BGM_UpdateStreamAsync ();
	tail = bgmstream && bgmsource.draining && s_rawend == paintedtime + 1 && reads == 2;
	s_rawend = paintedtime; // mixer consumed the tail
	if (bgmstream)
		BGM_UpdateStreamAsync ();
	ended = !bgmstream;
	BGM_Stop ();

	// The phase and previous sample across arbitrarily short decoder reads must match a single read.
	s_rawend = paintedtime;
	S_RawSamples (countof(signal), shm->speed * 2 / 3, 1, 1, signal, 1.f);
	count = s_rawend - paintedtime;
	chunks = count > (int)countof(signal) && count <= (int)countof(whole);
	for (i = 0; chunks && i < count; ++i)
		whole[i] = s_rawsamples[(index + i) & (MAX_RAW_SAMPLES - 1)];
	S_RawClear ();
	s_rawend = paintedtime;
	for (i = 0; i < (int)countof(signal); ++i)
		S_RawSamples (1, shm->speed * 2 / 3, 1, 1, signal + i, 1.f);
	chunks = chunks && s_rawend - paintedtime == count;
	for (i = 0; chunks && i < count; ++i)
	{
		const portable_samplepair_t *p = &s_rawsamples[(index + i) & (MAX_RAW_SAMPLES - 1)];
		chunks = abs (whole[i].left - p->left) <= 1 && abs (whole[i].right - p->right) <= 1;
	}
	s_rawend = 0;
	S_RawClear ();
	Con_Printf ("music stream: %s pause %d marker %d tail %d end %d split %d\n",
		pause && marker && tail && ended && chunks ? "PASS" : "FAIL", pause, marker, tail, ended, chunks);
	return pause + marker + tail + ended + chunks;
}
