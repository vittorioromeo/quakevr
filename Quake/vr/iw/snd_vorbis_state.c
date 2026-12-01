// QVR: the streams' decoder state and choice (libvorbisfile or stb_vorbis).
// Moved as it was out of snd_vorbis.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/* QVR: one stream's decoder state (stream->priv) */
typedef struct
{
#if VORBIS_HAVE_LIB
	OggVorbis_File ov;
#endif
#if VORBIS_HAVE_STB
	stb_vorbis *stb;	/* non-NULL: this stream is stb_vorbis's */
#endif
	int channels;
} vorbis_stream_t;

/* QVR: whether new streams decode with stb_vorbis */
static qboolean S_VORBIS_UseStb (void)
{
#if !VORBIS_HAVE_LIB
	return true;
#elif VORBIS_HAVE_STB
	return VR_Android () != 0;
#else
	return false;
#endif
}

const char *S_VORBIS_DecoderName (void)
{
	if (S_VORBIS_UseStb ())
		return "stb_vorbis";
#if defined(VORBIS_USE_TREMOR)
	return "tremor";
#else
	return "libvorbisfile";
#endif
}
