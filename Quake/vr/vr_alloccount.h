#pragma once
#include <stddef.h>
#ifdef __cplusplus
extern "C"
{
#endif
    void VR_AllocationFrameEnd(void);
    /* Engine-owned CRT calls. Compatible with ordinary CRT pointers; no ownership header.
       Counts are per thread. Third-party DLL allocations are outside this wrapper. */
    void* VR_HeapMalloc(size_t size);
    void* VR_HeapCalloc(size_t count, size_t size);
    void* VR_HeapRealloc(void* pointer, size_t size);
    char* VR_HeapStrdup(const char* string); // strdup, counted (freed with VR_HeapFree)
    void  VR_HeapFree(void* pointer);
    /* Aligned allocations must be paired with the aligned free (Box3D callbacks). */
    void* VR_HeapAlignedAlloc(size_t size, size_t alignment);
    void  VR_HeapAlignedFree(void* pointer);
    /* zone.c's -memguard: a zeroed block on pages of its own; its free decommits them, never reused (a use after free faults). */
    void* VR_PageGuardAlloc(size_t size);
    void  VR_PageGuardFree(void* pointer, size_t size);
#ifdef __cplusplus
}
#endif
