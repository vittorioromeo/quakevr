// What r_brush.c makes of a map's brush models for whoever draws, culls or lights them: the kept buffers and the
// lightmap pages. Building batches needs no more of the renderer than this.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include "../vk/qvk.h"
#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct bmodel_draw_indirect_s
    {
        uint32_t count;
        uint32_t instanceCount;
        uint32_t firstIndex;
        uint32_t baseVertex;
        uint32_t baseInstance;
    } bmodel_draw_indirect_t;

    // ---- The buffers. Made at a map's load (R_NewMap), larger in place as runtime brushes come (R_RuntimeBrushRebuild): a new handle
    // then, so nobody keeps one from frame to frame. id 0: no map. All of a frame's writes to them run before its passes.
    //   vertices  glvert_t (vertex layouts WORLD, WORLD_WIND, WORLD_DECALS): the map's, then QVR_BRUSH_SLOT_VERTS a runtime slot
    //   indices   uint32_t: the map's (the world's whole list first), the slots', room for the lit commands'; then a region a view
    //             that its cull fills (R_WorldIndexRegions)
    //   commands  bmodel_draw_indirect_t: the world's, the still brush models', the others', the slots', the groups', the lit ones.
    //             No cull writes here: a view's culled commands are its own (qvk_gpu_space), made from these
    //   surfaces  bmodel_gpu_surf_t, the world model's; the cull marks in them what it has drawn (`framecount`: a new number a view)
    //   marks     bmodel_gpu_marksurf_t: the leaves' faces, then the still brush models'
    //   vertex commands  uint32_t a vertex: its command (R_WorldInArrays; else id 0)
    extern qvk_buffer gl_bmodel_vbo, gl_bmodel_ibo, gl_bmodel_indirect_buffer, gl_bmodel_surf_buffer,
        gl_bmodel_marksurf_buffer, gl_bmodel_vertcmd_buffer;
    extern size_t gl_bmodel_vbo_size, gl_bmodel_ibo_size /* without the views' regions */,
        gl_bmodel_indirect_buffer_size; // bytes
    extern uint32_t gl_bmodel_marksurf_buffer_size;
    extern int      gl_bmodel_buildserial; // counts what moves the commands: a load, a growth

    // The world's lit commands (C4v: a second one for each of its solid and fence textures); first -1: none (R_WorldSplitForms).
    extern int gl_bmodel_litcmd_first, gl_bmodel_litcmd_count;

    // The commands as they are in the buffer, and each one's most indices (-1: a slot's or a group's, its count the
    // copy's). NULL without R_WorldInArrays.
    extern bmodel_draw_indirect_t* gl_bmodel_cmds;
    extern int*                    gl_bmodel_cmdcap;
    extern int                     gl_bmodel_cmds_count, gl_bmodel_numcmds;

    // The map's textures may be drawn from arrays, many calls a draw (the Quest, -vkmobile): the vertex commands are made.
    bool R_WorldInArrays(void);
    // The cull sends the faces a light touches to commands of their own, and the still brush models through it too (the
    // Quest, -vkmobile; the PC with vr_gl_pc_forms 4). What the map's buffers were made for: the setting counts from the next load.
    bool R_WorldSplitForms(void);

    // ---- The views' index regions. A region holds every index the cull can write: the world's, the still brush
    // models', the lit ones. It is written anew each time its view is drawn: the next frame uses it again, its cull
    // behind this one's draws (the core waits). Room for `views` of them, once a frame before the first of its culls:
    // more than there were makes the index buffer again.
    void R_WorldIndexRegions(int views);
    typedef struct qvr_index_region_s
    {
        uint32_t culled;      // added to a culled command's firstIndex (the world's, the still brush models')
        uint32_t lit;         // ... and to a lit one's
        uint32_t first, size; // its place in the buffer, in indexes: from a multiple of 64 (256 bytes: a storage binding's)
    } qvr_index_region_t;
    qvr_index_region_t R_WorldIndexRegion(int view);
    void               R_WorldIndexRegions_f(void); // vr_brush_regions [views], for tests

    // ---- The lightmap pages: all of a map's lightmaps in one image each. QVK_RGBA8, one level, linear, clamped; Ironwail's packed
    // styles side by side (r_lightbuffer.lightstyles weighs them in the shader: a flickering light writes no texel).
    extern struct gltexture_s* lightmap_texture;
    extern struct gltexture_s* lux_texture;   // the light's directions, laid out alike; NULL without
    extern unsigned*           lightmap_data; // lightmap_texture's texels, always up to date
    extern int                 lightmap_width, lightmap_height;
    void                       R_LightmapCheck_f(void); // vr_lightmap_check: the pages on the GPU against their copies

#ifdef __cplusplus
}
#endif
