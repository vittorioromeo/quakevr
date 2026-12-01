/* module tracker decoding support using libxmp */
#if !defined(_SND_XMP_H_)
#define _SND_XMP_H_

#include "snd_codec.h" // QVR: the includes rounds (the header split)

#if defined(USE_CODEC_XMP)

extern snd_codec_t xmp_codec;

#endif	/* USE_CODEC_XMP */

#endif	/* ! _SND_XMP_H_ */

