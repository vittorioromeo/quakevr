// QVR: an image file's bytes decoded on the prefetch threads (vr_imgprefetch.cpp).
// Moved as it was out of image.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

static byte *Image_LoadImageRun (const char *name, int *width, int *height, enum srcformat *fmt);

/*
============
Image_DecodeMemory -- QVR: an image file's bytes decoded (stb_image, RGBA; malloc'd, NULL if it can't): the worker
threads' decoding ahead (vr_imgprefetch.cpp)
============
*/
unsigned char *Image_DecodeMemory (const unsigned char *bytes, int length, int *width, int *height)
{
	return stbi_load_from_memory (bytes, length, width, height, NULL, 4);
}

/*
============
Image_InfoMemory -- QVR: an image file's size read from its header without decoding it (0 if it can't): the map
library's downloaded screenshots are looked at before they are decoded (vr_slipseer.cpp)
============
*/
int Image_InfoMemory (const unsigned char *bytes, int length, int *width, int *height)
{
	int comp;
	return stbi_info_from_memory (bytes, length, width, height, &comp);
}

