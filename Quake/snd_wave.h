/* WAV streaming music support. */

#if !defined(_SND_WAVE_H_)
#define _SND_WAVE_H_

#include "snd_codec.h" // QVR: the includes rounds (the header split)

#if defined(USE_CODEC_WAVE)

extern snd_codec_t wav_codec;

#endif	/* USE_CODEC_WAVE */

#endif	/* ! _SND_WAVE_H_ */

