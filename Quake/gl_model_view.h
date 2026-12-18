// Synchronous presentation hooks for the model loader. No renderer on dedicated hosts.
#pragma once
#include "gl_model.h"
typedef struct model_view_s
{
    void (*pump) (void);
    void (*uploadMesh) (qmodel_t *model, aliashdr_t *hdr);
    void (*releaseBuffers) (void);
    void (*releaseBuffer) (qmodel_t *model);
    void (*releaseTextures) (qmodel_t *model);
    void (*translateSkins) (void);
    void (*prefetch) (qmodel_t *model, dmiptexlump_t *textures, int count);
    void (*upload) (qmodel_t *model, texture_t *texture, int pixels, const char *path, size_t offset);
    void (*endPrefetch) (void);
    void (*animate) (qmodel_t *model);
    void (*clamp) (qmodel_t *model);
    qboolean (*noVis) (void);
    void (*modelFlags) (qmodel_t *model);
    void (*sprite) (qmodel_t *, mspriteframe_t *, int, byte *, const byte *);
    int (*padSkin) (int size);
    char *(*gloveShells) (const char *, const char *);
    int (*synthetic) (qmodel_t *);
    qmodel_t *(*skinSource) (const char *);
    void (*skinEdges) (const char *, int, int, int, const int *, int, const int *, int);
    void (*skinNormals) (qmodel_t *, void *, const stvert_t *, const dtriangle_t *);
    const aliashdr_t *(*beginSkins) (qmodel_t *, qmodel_t *, const aliashdr_t *);
    void (*skin) (qmodel_t *, aliashdr_t *, const aliashdr_t *, int, int, byte *, size_t);
    int (*md3Skins) (qmodel_t *, aliashdr_t *, size_t, md3Header_t *, const texture_t *);
    void (*md5Skins) (qmodel_t *, aliashdr_t *, const char *);
    qmodel_t *(*skinOwner) (const aliashdr_t *); // QVR: the model whose textures its skins are (its own, or Mod_SharedSkins'), or NULL
    void (*releaseOwnersTextures) (qboolean (*match) (const qmodel_t *owner)); // QVR (modknown)
} model_view_t;

extern const model_view_t gl_model_view;
textype_t Mod_TextureTypeFromName (const char *name);
qboolean Mod_CheckFullbrights (byte *pixels, int count);
