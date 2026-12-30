// A group of linked collision bounds. Keeping each coordinate contiguous lets the
// compiler test a whole group with vector comparisons before following any edict.
#ifndef QVR_BOXPACK_H
#define QVR_BOXPACK_H

enum
{
    VR_BOX_LANES = 16
};

typedef struct
{
    float lo[3][VR_BOX_LANES], hi[3][VR_BOX_LANES];
} vr_boxpack_t;

static inline void VR_BoxPackSet(vr_boxpack_t* group, int lane, const float* lo, const float* hi)
{
    for (int k = 0; k < 3; k++)
    {
        group->lo[k][lane] = lo[k];
        group->hi[k][lane] = hi[k];
    }
}

// One bit per overlap. Only ordered separation excludes a box, so touching
// bounds and NaNs pass the same conservative test as a single linked box.
// Callers initialize padding and mask out the unused lanes at the end.
static inline unsigned VR_BoxPackHits(const vr_boxpack_t* group, const float* lo, const float* hi)
{
    unsigned mask = 0;
#if defined(__clang__) && defined(__aarch64__)
    #pragma clang loop vectorize_width(4) interleave_count(4)
#endif
    for (int i = 0; i < VR_BOX_LANES; ++i)
    {
        const int apart = (group->lo[0][i] > hi[0]) | (group->lo[1][i] > hi[1]) | (group->lo[2][i] > hi[2]) |
                          (group->hi[0][i] < lo[0]) | (group->hi[1][i] < lo[1]) | (group->hi[2][i] < lo[2]);
        mask |= (!apart) << i;
    }
    return mask;
}

#endif
