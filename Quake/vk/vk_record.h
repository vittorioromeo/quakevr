// Quake/vk/vk_record.h -- a recorded frame's file: written by vk_record.c, read by Misc/quakevr/vulkan/replay/replay.c.
// Chunks, little endian, each with its head; the first is VKR_HEAD, the last VKR_END, the rest in any order but this: what the
// images and buffers hold when a round begins comes before the round's calls. All structs are the core's own, so a file is good
// for builds of one version of qvk.h (vkr_head.structs); handles in them are the file's numbers (1 is the first, 0 is none),
// pointers are 0, programs the numbers of the file's VKR_PROGRAM chunks. Textures keep the place they had in the table.
#pragma once
#include "vk_core.h"

#define VKR_MAGIC	0x52564B51u // "QKVR"
#define VKR_VERSION 3
#define VKR_STRUCTS VKR_STRUCTS_FOR (VKR_VERSION)
#define VKR_STRUCTS_FOR(version)                                                                                                                                                  \
	((uint32_t) ((version) * 1000003u ^ sizeof (qvk_pass) * 8191u ^ sizeof (qvk_draw_desc) * 131u ^ sizeof (qvk_dispatch_desc) * 17u ^ sizeof (qvk_view) ^ QVK_V_COUNT << 20 ^ \
				 QVK_FMT_COUNT << 25 ^ sizeof (vkr_head) << 5))

typedef enum {
	VKR_HEAD = 1, // vkr_head
	VKR_PROGRAM,  // vkr_program
	VKR_IMAGE,	  // vkr_image
	VKR_BUFFER,	  // vkr_buffer
	VKR_PLACE,	  // vkr_place[]
	VKR_TEXELS,	  // of `index`: vkr_texels, then the rows of a whole level of a layer
	VKR_BYTES,	  // of `index`: vkr_bytes, then the bytes
	VKR_CALLS,	  // of round `index`: vkr_call, its payload, and so on
	VKR_RESULT,	  // as VKR_TEXELS: what the frame left
	VKR_RESULT_BYTES, // as VKR_BYTES: what its shaders wrote into a buffer
	VKR_END,
} vkr_type;

typedef struct {
	uint32_t type, index;
	uint64_t bytes; // that follow
} vkr_chunk;

typedef struct {
	uint32_t	magic, structs;
	uint64_t	pack;	  // vk_pack_hash
	uint32_t	settings; // qvk_constants
	uint32_t	rounds;	  // command buffers' submits: one, and one more for each qvk_submit
	uint8_t		tiler, whole /* the file was finished */, pad[2];
	int32_t		filtermode; // qvk_sampler_settings
	float		anisotropy, worldbias, canvasbias;
	uint32_t	numsamplers;
	qvk_sampler samplers[64]; // in the table's order
	char		device[64];
} vkr_head;

typedef struct {
	char	 name[128];
	uint32_t blocksize;
} vkr_program;

typedef struct {
	qvk_image_desc desc; // its name is 0
	char		   name[48];
	uint8_t		   ours, written, pad[2]; // written: by this frame's passes, dispatches, copies
	int32_t		   home;				  // a runtime's: the layout that it is handed over in
} vkr_image;

typedef struct {
	char	 name[48];
	uint32_t size;
	uint8_t	 mapped, written, pad[2];
} vkr_buffer;

typedef struct {
	uint32_t	place, image;
	qvk_view_of view;
} vkr_place;

typedef struct {
	uint32_t round;
	int32_t	 level, layer, as /* the rows' qvk_format; R8UI of an image with depth: its stencil */, width, height;
	uint32_t pad[2];
} vkr_texels;

typedef struct {
	uint32_t round, ofs, size, pad;
} vkr_bytes;

typedef enum {
	VKR_PASS = 1, // vkr_step[count]
	VKR_NEXT,
	VKR_PASS_END, // from whatever step it stands at
	VKR_VIEWPORTS, // qvk_rect[count]
	VKR_CLEAR,	  // vkr_clear
	VKR_STENCIL,  // the draws' default from now on: `count`
	VKR_VIEW,	  // qvk_view
	VKR_DRAW,	  // vkr_draw, the block, qvk_bind[numstorage]: each from a multiple of 8 on
	VKR_DISPATCH, // qvk_dispatch_desc, the block, qvk_bind[numstorage], qvk_bind_image[numimages]
	VKR_COPY,	  // vkr_copy
	VKR_SCALE,
	VKR_SCALE_LINEAR,
	VKR_MIPS, // vkr_copy: its `to`, tolayer
} vkr_op;

typedef struct {
	uint16_t op, count;
	uint32_t stream, bytes /* of the payload, a multiple of 16 */, settings; // v3: active qvk_constants for each draw and dispatch
} vkr_call;

typedef struct {
	qvk_pass pass;
	char	 name[48];
} vkr_step;

typedef struct {
	int32_t	 target;
	qvk_rect r;
	float	 value[4];
} vkr_clear;

typedef struct {
	qvk_draw_desc d;
	qvk_state	  state;
} vkr_draw;

typedef struct {
	uint32_t to, from;
	int32_t	 tolevel, tolayer, fromlevel, fromlayer;
	qvk_rect tr, fr;
} vkr_copy;

#define VKR_ALIGN(n, a) (((n) + (a) - 1u) & ~((a) - 1u))
