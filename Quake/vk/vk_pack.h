// Quake/vk/vk_pack.h -- what the shader pack knows of a program beyond vk_program (vk_local.h): for the pipelines, the descriptors and the checker.
#pragma once
#include "vk_local.h"

enum { VK_STAGE_VS = 1, VK_STAGE_FS = 2, VK_STAGE_CS = 4 }; // vk_program.stages, vk_field.stages. code[0] is VS or CS, code[1] FS
enum { VK_NUMBER_FLOAT, VK_NUMBER_INT, VK_NUMBER_UINT };
enum { VK_FIELD_MS = 1, VK_FIELD_SHADOW = 2 /* its sampler has QVK_SHADOW */ };
enum { VK_FIELD_UNUSED = 255 }; // a kind: no stage samples it

// A texture in a program's block: at `offset` lie `count` qvk_tex.
typedef struct {
	const char *name;
	uint16_t    offset, count;
	uint8_t     kind, number, flags; // qvk_kind or VK_FIELD_UNUSED, VK_NUMBER_*, VK_FIELD_*
	uint8_t     stages;              // that sample it
	uint8_t     binding;             // of its sampler in set 3 when the pack's textures have a set of their own; else 0
} vk_field;

enum {
	VK_USES_FLIPPED = 1, // reads QVR_FLIPPED: a flipped pass needs a pipeline of its own for more than the front face
	VK_USES_TILE = 2,    // reads the pixel's colour or depth in the tile: only in a chain's later step
	VK_USES_RECORDS = 4, // samples textures whose indices aren't the block's: from a buffer or a varying
	VK_BIG_BLOCK = 8,    // the block is set 2, binding 31, not push constants
	VK_USES_VIEWPORTS = 16, // writes gl_ViewportIndex or gl_Layer: only where qvk_caps.viewport_index (a PC's pack may run with -vkmobile)
};

typedef struct {
	uint32_t viewimages, settings;                // QVK_VI_* that it samples; the settings word's bits that it reads: a pipeline's key needs no others
	uint8_t  viewblocks, viewstorages;            // QVK_VB_*, QVK_VS_*
	uint8_t  planes;                              // the clip planes that it knows
	uint8_t  uses;                                // VK_USES_*, VK_BIG_BLOCK
	uint8_t  outputs;                             // colour targets that it writes
	uint8_t  imagesread;                          // storage images that it loads from (vk_program.images: bit N is there, bit 8 + N is written)
	uint8_t  attributes[16];                      // the vertex's: number of components, 0x10 for uint; 0 is none
	uint16_t locations, integers;              // active locations and those with unsigned inputs
	uint16_t localsize[3];                        // a compute program's group
} vk_program_more;

typedef struct {
	uint8_t kind, number, flags; // as a field's
} vk_view_image_kind;

// A program that this platform has no code for (`only pc` in the Quest's pack) has its name and no stages.
// The first call opens the pack (the main thread's, at start); after it any thread may ask.
const vk_field           *vk_fields (void);                      // from vk_program.firstfield on, vk_program.fields of them
const vk_program_more    *vk_more (uint16_t program);
const vk_view_image_kind *vk_view_image_kinds (void);            // QVK_VIEW_IMAGES of them
uint32_t                  vk_view_block_size (int block);        // the most that any program reads of QVK_VB_*
const uint32_t           *vk_pack_code (uint16_t program, int stage /* 0 or 1 */, uint32_t settings, uint32_t *size); // the settings' own copy where the pack has one, else code[stage]
uint16_t                  vk_pack_find (const char *name);       // "world MODE=1 MARKS=0"; 0: not there
uint64_t                  vk_pack_hash (void);                   // names the pipeline cache's file with it
bool                      vk_pack_own_textures (void);           // made with --textures own
bool                      vk_pack_load (const char *path);       // developer builds: another whole pack from a file (pack.py run again). False, and nothing changed: it can't be used, for
                                                                 // instance because a block is another one now. After it: is vk_pack_own_textures what the layouts were made for?
bool                      vk_pack_changed (uint16_t program);    // by the last vk_pack_load: its pipelines are out of date
