// Quake/vk/vk_core.h -- what the core's files share beside the contract of vk_local.h: what of the table the device has, the
// validation layer's count, memory in numbers, the seams of piece B2 (passes) and B3 (checker, reads), the self-tests' tools.
#pragma once
#include "vk_local.h"
#include "../q_defs.h"

#ifndef QVR_RELEASE
#define VK_DEVELOPER 1 // new images and buffers are filled with what nobody takes for a picture, objects have their names
#else
#define VK_DEVELOPER 0
#endif

// ---- vk_device.c
extern bool		vk_validating;	 // the layer is on
extern bool		vk_named;		 // VK_EXT_debug_utils: names and labels reach the layer and RenderDoc
extern bool		vk_on11;		 // asked for as Vulkan 1.1: every Quest, -vkmobile
extern bool		vk_lost;		 // the device is gone
extern bool		vk_lose_planted; // or a test says so (vr_vk_lose): the driver isn't asked why
extern uint32_t vk_tablemax;	 // places in the texture table: 65536 where the device has them
bool vk_has (const char *extension); // it is on
void vk_name (VkObjectType type, uint64_t handle, const char *name);
void vk_must (VkResult result, const char *what); // anything but success ends the game with a message; a lost device with its report
void vk_crumb (const char *name); // the last 24 are in a lost device's report: a pass's begin, a dispatch, a submit
bool vk_format_fits (VkFormat format, VkImageType type, VkImageUsageFlags usage, VkImageCreateFlags flags, int samples);

// The layer's messages. They come on any thread, are counted at once and printed by the main thread.
void	 vk_validation_print (void);
uint32_t vk_validation_errors (void);						  // without those counted apart and the expected ones
uint32_t vk_validation_apart_count (void);
void	 vk_validation_apart (const char *pass, const char *image); // a step that writes the stencil while it reads the depth (DESIGN.md, 8): READ_AFTER_WRITE that names both is counted apart
void	 vk_expect (const char *part);						  // a deliberate fault: messages with this text are expected from now on
uint32_t vk_expect_end (void);								  // how many came

// ---- vk_check.c. vk_error (vk_local.h) ends a developer build but for a self-test and with -vkgoon
extern uint32_t vk_errors;
extern char		vk_errortext[1024]; // the last one
extern bool		vk_errors_expected; // counted and kept, neither printed nor a developer build's end: the self-tests' deliberate faults
extern bool		vk_checking;		// developer builds without -vknocheck
void vk_check_open (void);
void vk_check_close (void);
void vk_check_stencil (qvk_cmd *c, uint8_t stencil);														// qvk_stencil_default (vk_pass.c)
typedef enum { VK_READS, VK_WRITES, VK_CLEARS } vk_touch;
void vk_check_image (const qvk_cmd *c /* NULL: the uploads */, qvk_image i, int level /* -1: all */, int layer /* -1: all */, const qvk_rect *r /* NULL: all of it */, vk_touch how,
					 const char *what); // a copy, an upload, a vendor's
void vk_check_buffer_write (qvk_range r, const char *what);													// the uploads
void vk_check_round (void);																					// what was recorded is submitted

// ---- vk_memory.c
typedef struct {
	uint64_t blockbytes, usedbytes;
	uint32_t blocks, pieces, allocations /* vkAllocateMemory calls so far */;
} vk_memory_numbers;
vk_memory_numbers vk_memory_count (void);
void			  vk_memory_trim (void); // empty blocks go back; one of each kind is kept otherwise
void			  vk_memory_close (void);
bool			  vk_memory_lazy (const vk_memory *m); // the tile's own: no bytes behind it

typedef struct {
	uint32_t next;
	uint16_t generation;
	bool	 used;
} vk_slot_state;
typedef struct { // objects with handles of 20 bits of index and 12 of generation, which never move
	uint32_t	   bytes; // of one
	byte		 **pages;
	vk_slot_state *state;
	uint32_t	   count, live, firstfree, lastfree;
} vk_slots;
void *vk_slot_new (vk_slots *s, uint32_t *id);						// zeroed
void *vk_slot_of (const vk_slots *s, uint32_t id);					// NULL: stale
void *vk_slot_last (const vk_slots *s, uint32_t id);				// whatever is or was there, for its name
void *vk_slot_each (const vk_slots *s, uint32_t *i, uint32_t *id);	// from i = 0 on, till NULL
void  vk_slot_renew (vk_slots *s, uint32_t *id);					// the same object under a new handle
void  vk_slot_free (vk_slots *s, uint32_t id);
void  vk_slots_close (vk_slots *s);

// ---- vk_image.c
void	 vk_images_open (void); // table, samplers, dummies
void	 vk_images_close (void);
void	 vk_images_settle (VkCommandBuffer cb, const VkMemoryBarrier2 *others); // all that was written or made this round goes home: the uploads' last command, with this one in it
void	 vk_images_frame (void);  // a frame opens: the settings' samplers
uint32_t vk_images_live (void);
qvk_tex	 vk_dummy (qvk_kind kind, int number /* VK_NUMBER_* */, bool ms, bool shadow); // what a block's empty field reads: (0,0,0,1), a shadow map's is all lit
bool	 vk_place_at (uint32_t place, qvk_image *i, qvk_view_of *v);					// what a qvk_tex shows (its low 20 bits); the image may be gone
int		 vk_samplers (void);
qvk_sampler	   vk_sampler_at (uint32_t place); // a qvk_tex's high 12 bits
bool		   vk_image_alive (qvk_image i);   // a stale handle is no error here
vk_image_slot *vk_image_each (uint32_t *at, qvk_image *i); // from *at = 0 on, till NULL
#define VK_FIRST_PLACE 32 // of the images that aren't the dummies: a recorded frame's places mean the same on every device
void	 vk_sampler_settings_now (int *filtermode, float *anisotropy, float *worldbias, float *canvasbias);
void	 vk_places_from (uint32_t first);													// the replayer: new images have no place below this one,
void	 vk_place_show (uint32_t place, qvk_image i, const qvk_view_of *v);					// where it puts what the recorded frame had there
VkFormat vk_format (qvk_format f);														// the device's: D24_S8 is D32F_S8 where there is none
bool	 vk_has_stencil (qvk_format f);
uint32_t vk_texel_bytes (qvk_format f); // in a buffer; of a depth format: of its depth
void	 vk_image_level_size (const qvk_image_desc *d, int level, int *w, int *h, int *depth);
int		 vk_image_layers (const qvk_image_desc *d); // array layers of the VkImage: 6 a cube
void	 vk_convert (qvk_format from, const void *src, qvk_format to, void *dst, uint32_t count);

// ---- vk_buffer.c
void			vk_buffers_open (void);
void			vk_buffers_clean (void);
void			vk_buffers_close (void);
uint32_t		vk_buffers_live (void);
bool			vk_buffer_alive (qvk_buffer b);
bool			vk_buffer_mapped (qvk_buffer b); // memory that the CPU writes by qvk_ptr: a frame's
vk_buffer_slot *vk_buffer_each (uint32_t *at, qvk_buffer *b);
vk_buffer_slot *vk_buffer_slot_of (qvk_buffer b, const char *what); // NULL and an error for a stale handle
qvk_buffer		vk_chunk_create (const char *name, uint32_t size, vk_memkind kind);
void			vk_ring_end (void);
void			vk_ring_open (int frame);
void			vk_ring_trim (void);
extern uint32_t vk_ring_most[2]; // bytes that a frame took at most since vr_vk_memory last asked: uploads, the GPU's
void			vk_buffers_report (void (*line) (void *ctx, const char *name, qvk_image image, uint64_t bytes, uint32_t frame), void *ctx);

// ---- vk_frame.c
void	 vk_frame_open (void); // the first one, by qvk_init
void	 vk_frame_close (void);
uint64_t vk_submitted (void); // the last value that a submit signals
void	 vk_wait_for (uint64_t value);
bool vk_reflex_wanted (void);
void vk_reflex_attach (VkSwapchainKHR chain);
void vk_reflex_close (void);
void vk_reflex_refused (const char *why);
const void *vk_reflex_submission (void);
void vk_submit_shown (VkSemaphore wait, VkSemaphore signal); // vk_window.c: submits the draw into the screen's image, whose colour output waits for `wait`
void	 vk_stream_begin (qvk_cmd *c); // its command buffer, if it has none. First in whatever records into a qvk_cmd: a qvk_read or qvk_submit since the caller got it has taken c->cb
void	 vk_trim (void);			  // tests, a map's end (outside passes): waits, frees all that was destroyed, and gives back every chunk and block that nobody uses
uint64_t vk_uploads_epoch (void);	  // copies of one epoch have no barrier between them, and no order: begins the round, if none is open
// Copies are gathered: one command for all that go from one staging buffer into one image or buffer, one barrier for all that they
// wait for. vk_uploads () records what was gathered, so whoever records there himself comes after it.
void	 vk_uploads_move (const VkImageMemoryBarrier2 *b); // before this epoch's copies
void	 vk_uploads_to_image (VkImage to, VkBuffer from, const VkBufferImageCopy2 *part);
void	 vk_uploads_to_buffer (VkBuffer to, VkBuffer from, const VkBufferCopy2 *part);
void	 vk_uploads_again (void);	  // a barrier between the copies before and those after: a new epoch
void	 vk_run_now (void (*record) (VkCommandBuffer cb, void *ctx), void *ctx); // the recorder: a command buffer of its own, before what the streams have recorded; waits for it
void	 vk_uploads_older (void);	  // once a round: what is written next may still be read by frames that run
qvk_cmd *vk_stream (qvk_stream s);	  // as it is, with or without a command buffer, a pass open or not

// ---- vk_thread.c: the driver's recording calls and submits, on a thread of their own (-vknothread: at once)
void	 vk_thread_open (void);	 // the device's functions are loaded: those that record lead to the thread from now on
void	 vk_thread_close (void); // and to the driver again
void	 vk_thread_drain (void); // all that was called so far has been done. Nothing on another thread than the main one
bool	 vk_thread_on (void);
double	 vk_thread_waited (void); // seconds that vk_thread_drain took in all
VkResult vk_thread_submit (const VkSubmitInfo2 *s); // later; what is told is vk_thread_result
VkResult vk_thread_result (void);					// the first submit's that failed
VkResult vk_queue_submit_now (const VkSubmitInfo2 *s); // vk_device.c: the submit itself, under the lock

static inline void vk_spin_pause (void)
{
#if defined(__x86_64__) || defined(_M_X64)
	__builtin_ia32_pause ();
#elif defined(__aarch64__)
	__asm__ volatile ("yield");
#endif
}

// ---- vk_copy.c
extern double vk_ticketpatience; // seconds after which a ticket that nobody freed is an error (a self-test's: none)
bool		  vk_can_scale (qvk_format to, qvk_format from, bool linear); // qvk_scale and (to itself, linear) qvk_mips: lavapipe can't R11G11B10F
void		  vk_image_plant (qvk_cmd *c, qvk_image i, int level, int layer, qvk_format as, const void *rows); // a whole level, depth and stencil too
void		  vk_copies_frame (void); // a frame opens
void		  vk_copies_trim (void);
void		  vk_copies_close (void);

// ---- vk_dump.c
void	 vk_dump_commands (void);			  // vr_dump, vr_dump_test
int		 vk_dump_test (const char *folder);	  // how many checks failed
uint64_t vk_fnv (const void *data, size_t size); // FNV-1a

// ---- vk_record.c. vk_record.h: the file
extern bool vk_recording; // this frame's calls go into a file
void		vk_record_commands (void);			 // vr_record_frame
bool		vk_record_ask (const char *path);	 // the next frame, from this one's end on
bool		vk_record_good (void);				 // the last one was written, whole
void		vk_record_frame (bool opens);		 // a frame has opened; it was submitted, and all it used is still there
void		vk_record_round (const char *inpass); // what is recorded will be submitted next; inpass: the open pass that this interrupts, or NULL
void		vk_record_left_out (const char *what); // a call that the file can't hold
void		vk_record_gone (qvk_image i); // it is being destroyed: what this frame drew may still name its places
void		vk_record_viewports (qvk_cmd *c, const qvk_rect *r, int count);
void		vk_record_clear (qvk_cmd *c, int target, qvk_rect r, const float value[4]);
void		vk_record_copy (qvk_cmd *c, qvk_image to, int tolevel, int tolayer, qvk_rect tr, qvk_image from, int fromlevel, int fromlayer, qvk_rect fr, int how); // VKR_*
void		vk_record_mips (qvk_cmd *c, qvk_image i, int layer);
void		vk_record_upload (qvk_image i, qvk_buffer b); // one of them is written before this round's passes
void		vk_record_pass (qvk_cmd *c, bool begin);
void		vk_record_stencil (qvk_cmd *c, uint8_t stencil);
void		vk_record_draw (qvk_cmd *c, const qvk_draw_desc *d);
void		vk_record_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d);

// ---- vk_query.c. Where a pass begins and ends (vk_pass.c): vk_pass_time (c, true) before its render pass, vk_pass_time (c, false) behind it
void		vk_query_leave (qvk_cmd *c, bool jumped);	 // before every step's end, the last one's too; jumped: qvk_passes_abort
void		vk_query_abort (qvk_cmd *c);				 // qvk_passes_abort, for every stream, once its pass has ended
void		vk_query_break (qvk_cmd *c, bool inpass);  // vk_passes_break (c, true), before it ends the render pass
void		vk_query_resume (qvk_cmd *c, bool inpass); // vk_passes_resume (c, true), once the render pass is open again
void        vk_query_stream_end (qvk_cmd *c);
void        vk_query_batch_start (VkCommandBuffer cb, int rank);
void        vk_query_batch_end (qvk_cmd *last, bool present);
void        vk_query_close (void);
const char *vk_label (const qvk_cmd *c); // the innermost open one, or NULL

// ---- the passes' side of a read in the middle of one (piece B2: vk_pass.c; till then the stub, whose passes record nothing)
void vk_passes_break (void);  // ends what is open, its targets stored and home
void vk_passes_resume (void); // opens it again, loaded: in a new command buffer (qvk_stream_cmd)

// ---- vk_pass.c
#define VK_READS_OWN 0x10
typedef struct {
	uint8_t color[4], depth, samples; // qvk_format
	uint8_t reads, resolves;		  // bits 0-3 the colours, 7 the depth. reads, VK_READS_OWN: the colour it reads is one that it draws into, too
} vk_stepshape;
typedef struct { // what a pipeline must know of a pass: any render pass object of the same shape will do
	vk_stepshape step[4];
	uint8_t		 steps, views, map, rate; // rate: 0 or vk_pass.c's word for the texel size of the shading rate image, which such passes must share
	VkRenderPass renderpass; // one of them; 0: none was made yet
} vk_shape;
#define VK_RATE_ANY 1 // a vk_shape_find's rate: the size that most cards have alone
const vk_shape *vk_shape_of (uint32_t signature); // qvk_cmd.signature is the shape's number << 2 | the step
uint32_t		vk_shape_find (const vk_shape *want); // the signature of its step 0; makes a render pass of it if there is none
void			vk_passes_open (void);
void			vk_passes_close (void);
void			vk_view_gone (VkImageView view); // it is destroyed: its framebuffers go, the frame's descriptor sets are found no more
VkRect2D		vk_pass_rect (const qvk_cmd *c, qvk_rect r);
int				vk_pass_tiles (const qvk_cmd *c); // hardware passes that the driver makes of the open one; -1: it doesn't say
uint64_t		vk_hash (const void *data, size_t size); // whole words

typedef struct {
	uint64_t object; // a buffer's handle; VkImageView
	uint32_t ofs, size; // an image's layout and 0
} vk_given;
typedef struct { // what a stream's command buffer has bound. Worthless while qvk_cmd.sent.pipeline is 0
	VkDescriptorSet viewset, ownset, drawset;
	uint32_t		offsets[QVK_VIEW_BLOCKS];
	bool			table;
	uint32_t		pushed; // valid bytes of qvk_cmd.sent.push
	vk_given		give[32]; // set 2, by binding
	uint32_t		has, given, fresh; // of them: bound, this draw's, this draw's that weren't
	qvk_range		vertices[2], indices;
	qvk_state		state;
	uint32_t		serial; // of the viewports
	uint8_t			stencilref, zrange, indexbytes, flags; // flags: 1 vk_one_vertex is bound, 2 the depth bias is on, 4 that has been said
	int8_t			cull, front, topology, ztest, zwrite, zop, stest, fullrate;
	int32_t			spreset;
	float			units, slope;
	VkRect2D		scissor;
	int32_t			blend, masks;
} vk_bound;

typedef struct { // beside qvk_cmd, which is contract: a stream's pass, view and what is bound
	int				width, height; // of the first target
	qvk_rect		area, viewports[16];
	int				numviewports, colors;
	bool			flipped, hasdepth, hasstencil, readonly;
	uint8_t			stencil; // qvk_stencil_default
	uint32_t		serial;	 // counts up when viewports, the default stencil or the pass change
	VkImageView		inputs[2]; // read in the tile: the colour, the depth
	VkImageLayout	inputlayouts[2];
	qvk_view		view; // the caller's, kept
	VkDescriptorSet viewset;
	uint32_t		viewkey[64];
	bool			viewknown;	// viewkey and viewset belong together, this frame
	bool			dispatched; // since the last pass or the command buffer's begin
	// the last pipeline
	qvk_state  state;
	uint32_t   signature, epoch, many;
	VkPipeline pipeline;
	vk_bound   b;
} vk_stream_state;
extern vk_stream_state vk_states[QVK_STREAMS];

// ---- vk_draw.c
VkPipelineStageFlags2 vk_dispatch_waits (const qvk_cmd *c, const qvk_dispatch_desc *d); // whose reading a dispatch waits for, for the self-test

// ---- vk_descriptor.c
// Shared by the set builders, their pools and the device limit checks.
enum { QVK_TABLE_SAMPLERS = 64, QVK_DRAW_BUFFERS = 16, QVK_DRAW_IMAGES = 8, QVK_DRAW_INPUTS = 2,
       QVK_DRAW_DESCRIPTORS = QVK_DRAW_BUFFERS + QVK_DRAW_IMAGES + QVK_DRAW_INPUTS + 1 };
uint32_t vk_sets_prepare (void); // maximum combined samplers of set 3 across the active shader pack
uint32_t vk_layout_limits (const VkPhysicalDeviceLimits *limits, const VkPhysicalDeviceDescriptorIndexingProperties *indexing,
                           bool mobile, uint32_t pushed, uint32_t own, char *lacks, size_t size);
void vk_sets_open (void);
void vk_sets_close (void);
void vk_sets_frame (int frame);	// a frame opens: its sets are free
void vk_sets_forget (void);
void vk_bind_view (qvk_cmd *c, VkPipelineBindPoint point);							  // set 0 and the table, when they aren't bound
void vk_bind_own (qvk_cmd *c, VkPipelineBindPoint point, uint16_t program, const void *block); // set 3: a pack of own textures
void vk_give_buffer (qvk_cmd *c, uint32_t binding, qvk_range r); // set 2: everything that the program has there, for each draw
void vk_give_image (qvk_cmd *c, uint32_t binding, VkImageView view, VkImageLayout layout);
void vk_bind_given (qvk_cmd *c, VkPipelineBindPoint point); // pushes what differs; on a 1.1 device binds a set with it, if anything differs
void vk_bind_table (qvk_cmd *c, VkPipelineBindPoint point);
qvk_range vk_one_vertex (void); // (0,0,0,1): the attributes that a layout has as `z`

// ---- vk_pipeline.c
extern uint32_t vk_pipelines_epoch; // counts up when pipelines are dropped or the settings word changes
void			vk_pipelines_open (void);
int				vk_pipelines_finish (void); // a quit, before the close: the file written, the compiles waited for, not for ever. How many still run: then no close
void			vk_pipelines_close (void);
bool			vk_pipelines_patient (bool on); // a missing one is made at once and waited for: tests, -vkrecordpipelines, the window. Says what it was
bool			vk_pipelines_reload (const char *path); // vk_pack_load, and the pipelines of vk_pack_changed's programs are dropped
void            vk_pipeline_times (void);
uint32_t		vk_pipelines_missed (void);		// so far
bool			vk_pipelines_cached (void);		// this start took the file
uint32_t		vk_pipelines_saves (double *seconds, uint32_t *skipped); // writes, seconds spent saving, writes skipped at the same size
uint32_t		vk_settings_word (void);		// qvk_constants', for the recorder
uint32_t		vk_vertex_buffers (uint8_t vertex, uint16_t program); // that its attributes come from: bits 0 and 1 the draw's, 2 vk_one_vertex
uint32_t		vk_masks (const qvk_state *s, int colors);			  // what it writes, four bits a target
bool			vk_blends (int blend, int target);
VkColorBlendEquationEXT vk_blend_equation (int blend, int target);

// ---- vk_image.c, for them
void		   vk_tex_info (qvk_tex t, VkDescriptorImageInfo *out); // what lies at its place, and its sampler
VkAccessFlags2 vk_image_access (const vk_image_slot *slot);			// at home

// ---- vk_window.c
typedef struct {
	uint32_t	chains, shown, skipped, lost; // swapchains made; frames shown; presents left out; surfaces lost
	int			width, height;				  // of the last swapchain
	const char *how;						  // its present mode
} vk_window_numbers;
extern bool		  vk_fresh; // the pipelines' file isn't read (vk_pipeline.c)
void			  vk_window_open (const qvk_init_desc *d, bool bysdl);
void			  vk_window_close (void);
vk_window_numbers vk_window_count (void);
// Tests:
#define VK_CORNERS_WIDTH  80
#define VK_CORNERS_HEIGHT 60
extern bool		  vk_window_small;		 // as if it were minimised
extern bool vk_window_mirror; // exercise a headset mirror in the window self-test
extern uint32_t	  vk_window_without;	 // present modes (a bit each) that the driver has and the window is told it hasn't
extern bool		  vk_window_watch;		 // what is shown is read back:
extern uint32_t	  vk_window_ticket;		 // qvk_read_later's, of the last frame shown
void			  vk_window_lose (void); // as if the system had taken the surface back
void			  vk_window_runtimes (void (*draw) (qvk_image to), const byte *rows, int w, int h, int wrong[3]); // vk_selftest_window.c, for vr_load_panel_wrapped
void			  vk_window_corners (byte *rows); // vk_selftest_window.c: a picture with a number in each corner, RGBA

// ---- vk_selftest.c
typedef struct {
	const char *name;
	void (*run) (void);
	void *(*window) (void); // makes a hidden SDL_Window for it, or NULL
} vk_selftest;
void vk_selftest_objects (void); // vk_selftest_objects.c
void vk_selftest_copies (void);	 // vk_selftest_copies.c
void vk_selftest_queries (void); // vk_selftest_queries.c
void vk_selftest_checker (void); // vk_selftest_checker.c
void vk_selftest_dump (void);	 // vk_dump.c
void vk_selftest_record (void);	 // vk_selftest_record.c

void vk_selftest_draws (void);
void vk_selftest_speed (void);	 // vk_selftest_speed.c
void vk_selftest_window (void);	 // vk_selftest_window.c
void *vk_selftest_window_make (void);
void vk_check (bool good, const char *fmt, ...) FUNC_PRINTF (2, 3); // one check of the running self-test
