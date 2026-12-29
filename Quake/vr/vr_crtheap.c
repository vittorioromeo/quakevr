// The process's C heap: mimalloc (external/mimalloc/README.md) in place of the C runtime's, for the engine and every
// library linked into the executable. malloc, calloc, realloc, free, _msize, _expand, _recalloc, the _aligned_* family,
// strdup and wcsdup are defined here; operator new and delete (vr_alloccount.cpp) call malloc/free and
// _aligned_malloc/_aligned_free, so they come here too.
//
// How (Windows, the static C runtime /MT and /MTd): the linker takes an object's definition over a library's, so the
// C runtime's own malloc.obj, free.obj and the rest are never taken from libucrt.lib. Three of its objects hold a
// public function and the runtime's inner one together (_msize/_msize_base, _recalloc/_recalloc_base,
// _expand/_expand_base): something in the runtime asks for the inner one, which would bring the public one in a second
// time, so those inner ones are defined here too, as the runtime has them (on the process heap).
//
// What it does not cover: the DLLs (SDL2, the OpenXR loader, Steam Audio) and the C runtime's own functions, which
// allocate with the runtime's inner functions (_malloc_base: the process heap; Debug: its debug heap over it). A block
// allocated that way and freed by the engine is not mimalloc's: free, realloc,
// _msize and the rest send any block mimalloc does not own (mi_is_in_heap_region, a page-map lookup) to the C runtime's
// inner function, and count it (VR_CrtHeapForeignCalls, `vr_heap`). The other way, a mimalloc block freed by a DLL,
// would corrupt its heap: the engine gives none of them a block to free (audited: SDL memory is freed with SDL_free,
// Steam Audio has no allocator callbacks set; archive/ROUND21.md, "mimalloc").
//
// No C runtime header here: they declare these functions their own way.
//
// A/B: the C runtime's heap at run time with -nomimalloc on the command line or QVR_MIMALLOC=0 in the environment
// (read at the first allocation, before main), every call then the C runtime's inner function; or a build without it
// (CMake's QVR_MIMALLOC=OFF: this file then only reports that).

#include "vr_crtheap.h"

#if defined(QVR_MIMALLOC) && defined(_WIN32)

    #if defined(_DLL)
        #error "vr_crtheap.c: the static C runtime only (/MT, /MTd: CMAKE_MSVC_RUNTIME_LIBRARY), or build without QVR_MIMALLOC"
    #endif

    #include "mimalloc.h"

// kernel32, declared here (no <windows.h>: it would bring the C runtime's headers in).
__declspec(dllimport) unsigned long __stdcall GetEnvironmentVariableW(const wchar_t* name, wchar_t* buffer, unsigned long size);
__declspec(dllimport) wchar_t* __stdcall GetCommandLineW(void);

// ---- The C runtime's own heap: for blocks mimalloc does not own, and for everything when it is off ----------------

// The C runtime's inner functions (corecrt_malloc.h): its own allocations, and ours when mimalloc is off.
void* __cdecl _malloc_base(size_t size);
void* __cdecl _calloc_base(size_t count, size_t size);
void* __cdecl _realloc_base(void* p, size_t size);
void __cdecl  _free_base(void* p);

// kernel32's process heap: where the C runtime's inner functions allocate.
__declspec(dllimport) void* __stdcall  GetProcessHeap(void);
__declspec(dllimport) size_t __stdcall HeapSize(void* heap, unsigned long flags, const void* p);
__declspec(dllimport) void* __stdcall  HeapReAlloc(void* heap, unsigned long flags, void* p, size_t size);

// The inner functions whose libucrt.lib objects hold the public one as well (see the top): defined here, as they are there.
size_t __cdecl _msize_base(void* p)
{
    return p ? HeapSize(GetProcessHeap(), 0, p) : (size_t)-1;
}

void* __cdecl _expand_base(void* p, size_t size)
{
    return p ? HeapReAlloc(GetProcessHeap(), 0x10, p, size ? size : 1) : 0; // HEAP_REALLOC_IN_PLACE_ONLY
}

// count * size, or 0 in *ok when it does not fit.
static size_t qvrProduct(size_t count, size_t size, int* ok)
{
    size_t bytes = 0;
    *ok          = !__builtin_mul_overflow(count, size, &bytes);
    return bytes;
}

void* __cdecl _recalloc_base(void* p, size_t count, size_t size)
{
    int          ok;
    const size_t bytes = qvrProduct(count, size, &ok);
    if (!ok)
    {
        return 0;
    }
    const size_t old   = p ? _msize_base(p) : 0;
    char*        block = _realloc_base(p, bytes);
    if (block && old < bytes)
    {
        __builtin_memset(block + old, 0, bytes - old);
    }
    return block;
}

    #if defined(_DEBUG)
// Debug: the C runtime's functions allocate in its debug heap (a header before each block), so those blocks go back there.
void* __cdecl  _malloc_dbg(size_t size, int use, const char* file, int line);
void* __cdecl  _calloc_dbg(size_t count, size_t size, int use, const char* file, int line);
void* __cdecl  _realloc_dbg(void* p, size_t size, int use, const char* file, int line);
void* __cdecl  _recalloc_dbg(void* p, size_t count, size_t size, int use, const char* file, int line);
void* __cdecl  _expand_dbg(void* p, size_t size, int use, const char* file, int line);
void __cdecl   _free_dbg(void* p, int use);
size_t __cdecl _msize_dbg(void* p, int use);

        // (1: _NORMAL_BLOCK)
        #define QVR_CRT_MALLOC(size)             _malloc_dbg((size), 1, 0, 0)
        #define QVR_CRT_CALLOC(count, size)      _calloc_dbg((count), (size), 1, 0, 0)
        #define QVR_CRT_REALLOC(p, size)         _realloc_dbg((p), (size), 1, 0, 0)
        #define QVR_CRT_RECALLOC(p, count, size) _recalloc_dbg((p), (count), (size), 1, 0, 0)
        #define QVR_CRT_EXPAND(p, size)          _expand_dbg((p), (size), 1, 0, 0)
        #define QVR_CRT_FREE(p)                  _free_dbg((p), 1)
        #define QVR_CRT_MSIZE(p)                 _msize_dbg((p), 1)
    #else
        #define QVR_CRT_MALLOC(size)             _malloc_base(size)
        #define QVR_CRT_CALLOC(count, size)      _calloc_base((count), (size))
        #define QVR_CRT_REALLOC(p, size)         _realloc_base((p), (size))
        #define QVR_CRT_RECALLOC(p, count, size) _recalloc_base((p), (count), (size))
        #define QVR_CRT_EXPAND(p, size)          _expand_base((p), (size))
        #define QVR_CRT_FREE(p)                  _free_base(p)
        #define QVR_CRT_MSIZE(p)                 _msize_base(p)
    #endif

// Aligned blocks with mimalloc off (the C runtime's functions allocate none, so no other block comes here): a block of
// the C runtime's heap, its address kept just before the aligned one.
static void* qvrCrtAlignedRaw(const void* p)
{
    void* raw;
    __builtin_memcpy(&raw, (const char*)p - sizeof(raw), sizeof(raw));
    return raw;
}

static size_t qvrCrtAlignedSize(const void* p)
{
    char* raw = qvrCrtAlignedRaw(p);
    return QVR_CRT_MSIZE(raw) - (size_t)((const char*)p - raw);
}

static void* qvrCrtAlignedMalloc(size_t size, size_t alignment, size_t offset)
{
    const size_t align = alignment < sizeof(void*) ? sizeof(void*) : alignment;
    size_t       total = 0;
    if ((align & (align - 1)) != 0 || __builtin_add_overflow(size, align + sizeof(void*), &total))
    {
        return 0;
    }
    char* raw = QVR_CRT_MALLOC(total);
    if (!raw)
    {
        return 0;
    }
    char*        p    = raw + sizeof(void*);
    const size_t past = ((size_t)p + offset) & (align - 1);
    p += past ? align - past : 0;
    __builtin_memcpy(p - sizeof(raw), &raw, sizeof(raw));
    return p;
}

static void qvrCrtAlignedFree(void* p)
{
    QVR_CRT_FREE(qvrCrtAlignedRaw(p));
}

// The block moved to one of `size` bytes (0: freed); what it gained zeroed when asked.
static void* qvrCrtAlignedRealloc(void* p, size_t size, size_t alignment, size_t offset, int zero)
{
    char* block = size ? qvrCrtAlignedMalloc(size, alignment, offset) : 0;
    if (size && !block)
    {
        return 0;
    }
    const size_t old = p ? qvrCrtAlignedSize(p) : 0;
    if (p && block)
    {
        __builtin_memcpy(block, p, old < size ? old : size);
    }
    if (zero && block && old < size)
    {
        __builtin_memset(block + old, 0, size - old);
    }
    if (p)
    {
        qvrCrtAlignedFree(p);
    }
    return block;
}

static void* qvrCrtAlignedRecalloc(void* p, size_t count, size_t size, size_t alignment, size_t offset)
{
    int          ok;
    const size_t bytes = qvrProduct(count, size, &ok);
    return ok ? qvrCrtAlignedRealloc(p, bytes, alignment, offset, 1) : 0;
}

// 0: not yet decided (the first call decides), 1: mimalloc, 2: the C runtime's heap. Written once (each racing first
// call writes the same values), before any thread but the main one exists.
enum
{
    modeUnset    = 0,
    modeMimalloc = 1,
    modeCrt      = 2
};
static int                qvrHeapMode;
static const char*        qvrHeapOffReason = "";
static unsigned long long qvrForeignCalls;

// The command line has the word (whole, case as given).
static int qvrCommandLineHas(const wchar_t* word)
{
    const wchar_t* line = GetCommandLineW();
    for (const wchar_t* at = line; at && *at; at++)
    {
        if (at != line && at[-1] != L' ' && at[-1] != L'\t' && at[-1] != L'"')
        {
            continue;
        }
        int i = 0;
        while (word[i] && at[i] == word[i])
        {
            i++;
        }
        if (!word[i] && (at[i] == 0 || at[i] == L' ' || at[i] == L'\t' || at[i] == L'"'))
        {
            return 1;
        }
    }
    return 0;
}

static __declspec(noinline) int qvrHeapInit(void)
{
    int                 mode = modeMimalloc;
    wchar_t             value[8];
    const unsigned long length = GetEnvironmentVariableW(L"QVR_MIMALLOC", value, 8);
    if (length == 1 && value[0] == L'0')
    {
        mode             = modeCrt;
        qvrHeapOffReason = "QVR_MIMALLOC=0";
    }
    if (qvrCommandLineHas(L"-nomimalloc"))
    {
        mode             = modeCrt;
        qvrHeapOffReason = "-nomimalloc";
    }
    if (mode == modeMimalloc)
    {
        VR_CrtHeapHooks(); // its messages and errors counted (vr_crtheap_info.c)
        // Freed memory goes back to the system at once (mimalloc's default: after a second, and only when some
        // thread next allocates: the pool's idle workers kept 0.3 to 1 GB after warden's load). The environment's
        // MIMALLOC_PURGE_DELAY still wins; vr_heap_purge_delay changes it in game. archive/ROUND21.md, "mimalloc".
        mi_option_set_default(mi_option_purge_delay, 0);
        // A partially used size class can otherwise commit several MB for a single live
        // block on each worker. Grow those pages as needed across level changes.
        // MIMALLOC_PAGE_COMMIT_ON_DEMAND=0 restores eager page commitment.
        mi_option_set_default(mi_option_page_commit_on_demand, 1);
    }
    __atomic_store_n(&qvrHeapMode, mode, __ATOMIC_RELEASE);
    return mode;
}

static inline int qvrMode(void)
{
    const int mode = __atomic_load_n(&qvrHeapMode, __ATOMIC_ACQUIRE);
    return __builtin_expect(mode != modeUnset, 1) ? mode : qvrHeapInit();
}

// mimalloc serves new blocks.
static inline int qvrUseMi(void)
{
    return qvrMode() == modeMimalloc;
}

// A block mimalloc does not own (the C runtime's, or everything with mimalloc off): counted, for the C runtime.
static inline int qvrForeign(const void* p)
{
    if (qvrMode() != modeMimalloc) // off from the first call: every block its
    {
        return 1;
    }
    if (mi_is_in_heap_region(p))
    {
        return 0;
    }
    __atomic_fetch_add(&qvrForeignCalls, 1, __ATOMIC_RELAXED);
    return 1;
}

// ---- The live-block trace (vr_heap_sites; VR_CrtHeapSetTrace) -------------------------------------------------------

static VR_CrtHeapTraceFn qvrTrace; // (null: off; one load a call)

void VR_CrtHeapSetTrace(VR_CrtHeapTraceFn fn)
{
    __atomic_store_n(&qvrTrace, fn, __ATOMIC_RELEASE);
}

static inline void* qvrTraced(void* p, size_t size)
{
    const VR_CrtHeapTraceFn fn = __atomic_load_n(&qvrTrace, __ATOMIC_RELAXED);
    if (__builtin_expect(fn != 0, 0) && p)
    {
        fn(p, size);
    }
    return p;
}

static inline void qvrTraceFree(void* p)
{
    const VR_CrtHeapTraceFn fn = __atomic_load_n(&qvrTrace, __ATOMIC_RELAXED);
    if (__builtin_expect(fn != 0, 0))
    {
        fn(p, 0);
    }
}

// ---- The overrides ------------------------------------------------------------------------------------------------

void* __cdecl malloc(size_t size)
{
    return qvrTraced(qvrUseMi() ? mi_malloc(size) : QVR_CRT_MALLOC(size), size);
}

void* __cdecl calloc(size_t count, size_t size)
{
    return qvrTraced(qvrUseMi() ? mi_calloc(count, size) : QVR_CRT_CALLOC(count, size), count * size);
}

void __cdecl free(void* p)
{
    if (!p)
    {
        return;
    }
    qvrTraceFree(p);
    if (qvrForeign(p))
    {
        QVR_CRT_FREE(p);
        return;
    }
    mi_free(p);
}

// realloc(p, 0) frees p and returns null (the C runtime's behaviour; mimalloc's would keep a minimal block).
void* __cdecl realloc(void* p, size_t size)
{
    if (!p)
    {
        return malloc(size);
    }
    if (qvrForeign(p))
    {
        return QVR_CRT_REALLOC(p, size);
    }
    qvrTraceFree(p);
    if (size == 0)
    {
        mi_free(p);
        return 0;
    }
    return qvrTraced(mi_realloc(p, size), size);
}

size_t __cdecl _msize(void* p)
{
    return p && qvrForeign(p) ? QVR_CRT_MSIZE(p) : mi_usable_size(p);
}

void* __cdecl _expand(void* p, size_t size)
{
    return p && qvrForeign(p) ? QVR_CRT_EXPAND(p, size) : mi_expand(p, size);
}

void* __cdecl _recalloc(void* p, size_t count, size_t size)
{
    if (!p)
    {
        return calloc(count, size);
    }
    if (qvrForeign(p))
    {
        return QVR_CRT_RECALLOC(p, count, size);
    }
    if (count == 0 || size == 0)
    {
        mi_free(p);
        return 0;
    }
    return mi_recalloc(p, count, size);
}

void* __cdecl _aligned_malloc(size_t size, size_t alignment)
{
    return qvrTraced(qvrUseMi() ? mi_malloc_aligned(size, alignment) : qvrCrtAlignedMalloc(size, alignment, 0), size);
}

void* __cdecl _aligned_offset_malloc(size_t size, size_t alignment, size_t offset)
{
    return qvrUseMi() ? mi_malloc_aligned_at(size, alignment, offset) : qvrCrtAlignedMalloc(size, alignment, offset);
}

void __cdecl _aligned_free(void* p)
{
    if (!p)
    {
        return;
    }
    if (qvrForeign(p))
    {
        qvrCrtAlignedFree(p);
        return;
    }
    qvrTraceFree(p);
    mi_free(p);
}

void* __cdecl _aligned_realloc(void* p, size_t size, size_t alignment)
{
    if (!p)
    {
        return _aligned_malloc(size, alignment);
    }
    if (qvrForeign(p))
    {
        return qvrCrtAlignedRealloc(p, size, alignment, 0, 0);
    }
    qvrTraceFree(p);
    if (size == 0)
    {
        mi_free(p);
        return 0;
    }
    return qvrTraced(mi_realloc_aligned(p, size, alignment), size);
}

void* __cdecl _aligned_offset_realloc(void* p, size_t size, size_t alignment, size_t offset)
{
    if (!p)
    {
        return _aligned_offset_malloc(size, alignment, offset);
    }
    if (qvrForeign(p))
    {
        return qvrCrtAlignedRealloc(p, size, alignment, offset, 0);
    }
    if (size == 0)
    {
        mi_free(p);
        return 0;
    }
    return mi_realloc_aligned_at(p, size, alignment, offset);
}

void* __cdecl _aligned_recalloc(void* p, size_t count, size_t size, size_t alignment)
{
    if (!p)
    {
        return qvrUseMi() ? mi_calloc_aligned(count, size, alignment) : qvrCrtAlignedRecalloc(0, count, size, alignment, 0);
    }
    if (qvrForeign(p))
    {
        return qvrCrtAlignedRecalloc(p, count, size, alignment, 0);
    }
    if (count == 0 || size == 0)
    {
        mi_free(p);
        return 0;
    }
    return mi_recalloc_aligned(p, count, size, alignment);
}

void* __cdecl _aligned_offset_recalloc(void* p, size_t count, size_t size, size_t alignment, size_t offset)
{
    if (!p)
    {
        return qvrUseMi() ? mi_calloc_aligned_at(count, size, alignment, offset)
                          : qvrCrtAlignedRecalloc(0, count, size, alignment, offset);
    }
    if (qvrForeign(p))
    {
        return qvrCrtAlignedRecalloc(p, count, size, alignment, offset);
    }
    if (count == 0 || size == 0)
    {
        mi_free(p);
        return 0;
    }
    return mi_recalloc_aligned_at(p, count, size, alignment, offset);
}

size_t __cdecl _aligned_msize(void* p, size_t alignment, size_t offset)
{
    return p && qvrForeign(p) ? qvrCrtAlignedSize(p) : mi_usable_size(p);
}

char* __cdecl _strdup(const char* s)
{
    if (qvrUseMi())
    {
        return mi_strdup(s);
    }
    const size_t bytes = s ? __builtin_strlen(s) + 1 : 0;
    char*        copy  = s ? malloc(bytes) : 0;
    return copy ? __builtin_memcpy(copy, s, bytes) : 0;
}

char* __cdecl strdup(const char* s)
{
    return _strdup(s);
}

wchar_t* __cdecl _wcsdup(const wchar_t* s)
{
    if (qvrUseMi())
    {
        return mi_wcsdup(s);
    }
    const size_t bytes = s ? (__builtin_wcslen(s) + 1) * sizeof(wchar_t) : 0;
    wchar_t*     copy  = s ? malloc(bytes) : 0;
    return copy ? __builtin_memcpy(copy, s, bytes) : 0;
}

wchar_t* __cdecl wcsdup(const wchar_t* s)
{
    return _wcsdup(s);
}

// ---- What the console reports (vr_crtheap.h; the statistics: vr_crtheap_info.c) -----------------------------------

int VR_CrtHeapIsMimalloc(void)
{
    return qvrUseMi();
}

const char* VR_CrtHeapOffReason(void)
{
    qvrMode();
    return qvrHeapOffReason;
}

int VR_CrtHeapOwns(const void* p)
{
    return p && mi_is_in_heap_region(p);
}

unsigned long long VR_CrtHeapForeignCalls(void)
{
    return __atomic_load_n(&qvrForeignCalls, __ATOMIC_RELAXED);
}

#elif defined(QVR_MIMALLOC) // elsewhere: mimalloc's own override (MI_MALLOC_OVERRIDE, vr.cmake) defines malloc and the rest

    #include "mimalloc.h"

int VR_CrtHeapIsMimalloc(void)
{
    return 1;
}

const char* VR_CrtHeapOffReason(void)
{
    return "";
}

int VR_CrtHeapOwns(const void* p)
{
    return p && mi_is_in_heap_region(p);
}

unsigned long long VR_CrtHeapForeignCalls(void)
{
    return 0;
}

#else // !QVR_MIMALLOC: the C runtime's heap, untouched

int VR_CrtHeapIsMimalloc(void)
{
    return 0;
}

const char* VR_CrtHeapOffReason(void)
{
    return "a build without mimalloc";
}

int VR_CrtHeapOwns(const void* p)
{
    (void)p;
    return 0;
}

unsigned long long VR_CrtHeapForeignCalls(void)
{
    return 0;
}

#endif

#ifdef _WIN32
    #ifndef QVR_MIMALLOC
        #include <stdlib.h>
    #endif

void* VR_CrtHeapTestBlock(size_t size)
{
    #ifdef QVR_MIMALLOC
    return QVR_CRT_MALLOC(size);
    #else
    return malloc(size);
    #endif
}
#endif

#if !(defined(QVR_MIMALLOC) && defined(_WIN32))
void VR_CrtHeapSetTrace(VR_CrtHeapTraceFn fn)
{
    (void)fn; // (no override of ours to call it from)
}
#endif
