// Shared by the layered shadow selector and the alias depth renderer.
#pragma once

#ifdef __cplusplus
extern "C"
{
#endif
    typedef struct
    {
        struct entity_s* e;
        unsigned char    bits;  // bit f selects viewport and projection f
        unsigned char    posed; // ordinary pose lookup, before any shadow-only head or armour substitution
        unsigned char    cube;  // cubeViews: x, y and w use distinct world axes
    } alias_caster_t;

    void R_DrawAliasModelsDepthLayered(const alias_caster_t* casters, int count, const float* faceviewproj);
#ifdef __cplusplus
}
#endif
