// Shared GPU command layout. Building batches does not require the OpenGL API.
#pragma once
#include "q_gltypes.h"
typedef struct bmodel_draw_indirect_s
{
    GLuint count;
    GLuint instanceCount;
    GLuint firstIndex;
    GLuint baseVertex;
    GLuint baseInstance;
} bmodel_draw_indirect_t;
