// vr_d3dbridge.cpp -- the D3D12 bridge: a D3D12 device and DXGI flip swapchain beside GL, textures shared over
// GL_EXT_memory_object_win32 and GL_EXT_semaphore_win32 (vr_d3dbridge.hpp, docs/vr-port/TEMPORAL.md 9b.2).

#include "vr_d3dbridge.hpp"
#include "vr_imgui.hpp"
#include "vr_reflex.hpp"
#include "vr_dlss.hpp"
#include "vr_dlssfg.hpp"
#include "vr_flathdr.hpp"
#include "vr_testkit.hpp"
#include "vr_tracy.h"

#if defined(_WIN32) && !defined(__ANDROID__)
    #include "q_windows.h"
    #include <d3d12.h>
    #include <dxgi1_5.h>
    #include "SDL_syswm.h"
    #include "dlss/qvr_present_shaders.h"
    #define QVR_D3DBRIDGE 1
#endif

#include "q_defs.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "vid.h"
#include "q_gl.h"
#include "console.h"
#include "host.h"
#include "glquake.h"
#include "gl_texmgr.h"
#include "cvars/vr_cvars_misc_n.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include <glm/packing.hpp>
#include <glm/vec2.hpp>

#include "Zancle/Math/Fabs.hpp"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

namespace qvr::d3dbridge
{

#ifdef QVR_D3DBRIDGE

namespace
{

// GL_EXT_memory_object(_win32), GL_EXT_semaphore(_win32)
using CreateMemoryObjectsFn     = void(APIENTRY*)(GLsizei n, GLuint* objects);
using DeleteMemoryObjectsFn     = void(APIENTRY*)(GLsizei n, const GLuint* objects);
using MemoryObjectParameterivFn = void(APIENTRY*)(GLuint object, GLenum pname, const GLint* params);
using ImportMemoryWin32HandleFn = void(APIENTRY*)(GLuint memory, GLuint64 size, GLenum handleType, void* handle);
using TexStorageMem2DFn         = void(
    APIENTRY*)(GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLuint memory, GLuint64 offset);
using GenSemaphoresFn              = void(APIENTRY*)(GLsizei n, GLuint* semaphores);
using ImportSemaphoreWin32HandleFn = void(APIENTRY*)(GLuint semaphore, GLenum handleType, void* handle);
using SemaphoreParameterui64vFn    = void(APIENTRY*)(GLuint semaphore, GLenum pname, const GLuint64* params);
using SemaphoreOpFn                = void(APIENTRY*)(
    GLuint        semaphore,
    GLuint        numBuffers,
    const GLuint* buffers,
    GLuint        numTextures,
    const GLuint* textures,
    const GLenum* layouts);
using GetUnsignedBytevFn              = void(APIENTRY*)(GLenum pname, GLubyte* data);
constexpr GLenum kHandleD3D12Resource = 0x958A; // GL_HANDLE_TYPE_D3D12_RESOURCE_EXT
constexpr GLenum kHandleD3D12Fence    = 0x9594; // GL_HANDLE_TYPE_D3D12_FENCE_EXT
constexpr GLenum kD3D12FenceValue     = 0x9595; // GL_D3D12_FENCE_VALUE_EXT
constexpr GLenum kDedicatedMemory     = 0x9581; // GL_DEDICATED_MEMORY_OBJECT_EXT
constexpr GLenum kDeviceLuid          = 0x9599; // GL_DEVICE_LUID_EXT
constexpr UINT   kNvidiaVendor        = 0x10DE;
constexpr int    kAllocators          = 3;
constexpr int    kJobs                = 8;
constexpr int    kTimes               = 512;
constexpr int    kMaxImages           = 4;
constexpr UINT   kQueuedPairs         = 2;    // images in the swapchain's queue at most, with frame generation
constexpr UINT   kQueuedAlone         = 3;    // ... and without it, DXGI's own (2 made the longest frames longer)
constexpr int    kViews               = 3;    // an image's textures: real, HUD-less, generated
constexpr int    kSpans               = 32;   // a queue's timed command lists in flight
constexpr int    kKeptSpans           = 4096; // keepGpuSpans: the newest kept
constexpr const char* kWorkNames[] = {"D3D12: dlss", "D3D12: frame generation", "D3D12: present generated", "D3D12: present real"};
static_assert(sizeof(kWorkNames) / sizeof(kWorkNames[0]) == static_cast<size_t>(Work::Count));

struct Gl
{
    CreateMemoryObjectsFn        createMemoryObjects     = nullptr;
    DeleteMemoryObjectsFn        deleteMemoryObjects     = nullptr;
    MemoryObjectParameterivFn    memoryObjectParameteriv = nullptr;
    ImportMemoryWin32HandleFn    importMemory            = nullptr;
    TexStorageMem2DFn            texStorageMem2D         = nullptr;
    GenSemaphoresFn              genSemaphores           = nullptr;
    ImportSemaphoreWin32HandleFn importSemaphore         = nullptr;
    SemaphoreParameterui64vFn    semaphoreParameter      = nullptr;
    SemaphoreOpFn                signal                  = nullptr;
    SemaphoreOpFn                wait                    = nullptr;
    GetUnsignedBytevFn           getUnsignedBytev        = nullptr;
};

// A recorder's timestamps: two a command list, read once its fence has passed (never waited for). Only while something
// looks (timing()).
struct Timers
{
    ID3D12QueryHeap* heap           = nullptr;
    ID3D12Resource*  buf            = nullptr; // the readback buffer, mapped for good
    const UINT64*    ticks          = nullptr;
    UINT64           frequency      = 1;
    UINT64           value[kSpans]  = {}; // the fence value its list ends with
    Work             work[kSpans]   = {};
    double           began[kSpans]  = {}; // a presented image's: GpuSpan
    double           called[kSpans] = {};
    unsigned         head           = 0; // recorded
    unsigned         tail           = 0; // read
    bool             open           = false;
    bool             failed         = false;
};

// A command list with a ring of allocators, recycled behind a CPU fence (one per thread that records)
struct Recorder
{
    ID3D12CommandAllocator*    alloc[kAllocators]      = {};
    UINT64                     allocValue[kAllocators] = {};
    ID3D12GraphicsCommandList* list                    = nullptr;
    ID3D12CommandQueue*        queue                   = nullptr; // (not owned: the work queue or the present queue)
    ID3D12Fence*               fence                   = nullptr;
    HANDLE                     event                   = nullptr;
    UINT64                     value                   = 0;
    int                        cur                     = 0;
    bool                       open                    = false;
    bool                       lost = false; // a signal failed or a wait ran out: no more lists (the bridge fails)
    Timers                     timers;
    ID3D12DescriptorHeap*      views   = nullptr; // drawInto's: three textures an allocator
    ID3D12DescriptorHeap*      targets = nullptr; // ... and its render target
};

// drawInto's pipelines (dlss/qvr_present.hlsl), made by the main thread before the first job
struct Painter
{
    ID3D12RootSignature* root       = nullptr;
    ID3D12PipelineState* pipe[2][2] = {}; // [HDR output][a generated frame]
    UINT                 viewStep   = 0;
    UINT                 targetStep = 0;
    bool                 failed     = false;
};

struct Job
{
    Image  images[kMaxImages] = {};
    int    count              = 0;
    int    interval           = 0;
    double spacing            = 0.0;
    double began              = 0.0; // when its frame began (the bench's lag)
    UINT64 ready = 0; // the work queue's `ready` value after which the images are written (the present queue waits on it)
    unsigned id = 0;
};

struct Times
{
    double   t[kTimes]         = {};
    bool     generated[kTimes] = {};
    unsigned n                 = 0;   // since the last reset
    double   callSeconds       = 0.0; // the present calls' total (the copy's recording and Present)
};

// A signal on a queue, by what waits for it (vr_d3dbridge_fail has one of them fail, or all)
enum class Signals : LONG
{
    None,
    Main,    // the main recorder's lists
    Present, // the present recorder's
    Ready,   // the images written, for the present queue
    Shared,  // ... and D3D's work done, for GL
    Idle,    // flushQueue's
    All
};

struct Bridge
{
    bool          probed   = false;
    const char*   probeWhy = nullptr;
    bool          tried    = false;
    bool          failed   = false;
    char          why[192] = {};
    Gl            gl;
    HWND          hwnd = nullptr;
    ID3D12Device* dev  = nullptr;
    // Two queues (fgperf, 2026-12-01): the work queue (NGX, the hand-overs with GL: it waits on GL's semaphore while GL
    // draws) and the present queue (the swapchain's: the copies into its back buffers and the presents). On one queue a
    // present queued behind the hand-over's wait for GL's whole next frame: the presents bunched after GL's frames.
    ID3D12CommandQueue* queue        = nullptr; // the work queue
    ID3D12CommandQueue* presentQueue = nullptr; // the present queue
    ID3D12Fence*        ready = nullptr; // the work queue's: an image handed over by GL (the present queue waits on it)
    UINT64              readyValue    = 0;
    ID3D12Fence*        idleFence     = nullptr; // (the main thread's flushQueue)
    HANDLE              idleEvent     = nullptr;
    UINT64              idleValue     = 0;
    volatile LONG64  presentSubmitted = 0; // the present recorder's fence value after its last copy (GL waits for it)
    IDXGISwapChain3* swap             = nullptr; // (null until something presents through it: Reflex, frame generation)
    HANDLE           slot             = nullptr; // set while the swapchain's queue has room (waitSlot)
    UINT             queued           = 0;       // the images it takes
    IDXGIFactory2*   factory2         = nullptr;
    bool             tearing          = false;
    bool             swapTried        = false;
    ID3D12Fence*     shared           = nullptr; // GL's semaphore and the queue's fence: the hand-overs
    GLuint           semaphore        = 0;
    UINT64           sharedValue      = 0;
    Painter          painter;
    Recorder         main;   // the work queue's (the main thread)
    Recorder         thread; // the present queue's (the present thread's; the main thread's before that thread starts)
    Shared           image;  // the window's image the main thread presents (GL's back buffer, the right way up)
    GLuint           fbo         = 0;
    int              w           = 0;
    int              h           = 0;
    volatile LONG    presents    = 0;
    bool             checkWanted = false;
    bool             checked     = false;
    int              differing   = 0;
    // dlsscpu: what GL's last wait (lockForGL) covered: the work queue's submissions and the present queue's copies
    bool   glWaited        = false;
    UINT64 glWaitedMain    = 0;
    LONG64 glWaitedPresent = 0;
    // the present thread
    HANDLE             threadHandle = nullptr;
    HANDLE             beatTimer    = nullptr; // the present thread's high-resolution waitable timer (nullptr: Sleep's)
    HANDLE             aheadEvent   = nullptr; // set as each job's images are made: one behind this beat is waiting
    CRITICAL_SECTION   lock{};
    CONDITION_VARIABLE changed{};
    Job                jobs[kJobs];
    LONG64             ended[kJobs]   = {}; // presentSubmitted at each job's end
    unsigned           submitted      = 0;  // jobs handed over
    unsigned           done           = 0;  // jobs presented
    bool               threadFailed   = false;
    bool               threadQuit     = false; // splitfix: the present thread asked to end (letGo)
    bool               letGone        = false; // splitfix: the swapchain released after a failure: GL presents again
    bool               windowReplaced = false; // d3dfail: and GL moved to a new window (VID_ReplaceWindow)
    bool               hdrWanted      = false; // flathdr: the swapchain wanted in scRGB (setHdr)
    bool               hdr            = false; // and it is (its buffers and the image R16G16B16A16_FLOAT)
    Times              times;
    double             qpcPeriod  = 0.0;
    double             held       = 0.0;     // the main thread's waits for jobs, seconds
    volatile LONG      keepSpans  = 0;       // keepGpuSpans
    GpuSpan*           spans      = nullptr; // a ring of kKeptSpans (`lock`)
    unsigned           spansIn    = 0;
    unsigned           spansOut   = 0;
    bool               unfinished = false; // the GPU may still use what was handed to it (gpuDone): kept, not freed
    int                kept       = 0;     // the textures so kept
    int                letGoTries = 0;
    volatile LONG      failing    = 0;       // the test's: the Signals that fail from now on
    ID3D12Fence*       late       = nullptr; // ... and a queue held back until this fence is signalled
};
Bridge bridge; // seat-shared: the one window's D3D12 device and swapchain

void fail(const char* what, long code)
{
    bridge.failed = true;
    if (code)
    {
        q_snprintf(bridge.why,
                   sizeof(bridge.why),
                   "Couldn't present through Direct3D 12: %s (0x%08lX).",
                   what,
                   static_cast<unsigned long>(code));
    }
    else
    {
        q_snprintf(bridge.why, sizeof(bridge.why), "Couldn't present through Direct3D 12: %s.", what);
    }
    Con_Printf("d3dbridge: %s\n", bridge.why);
}

template <typename T>
void release(T*& p)
{
    if (p)
    {
        p->Release();
        p = nullptr;
    }
}

[[nodiscard]] double now()
{
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return static_cast<double>(c.QuadPart) * bridge.qpcPeriod;
}

[[nodiscard]] HWND windowHandle()
{
    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    if (SDL_GetWindowWMInfo(static_cast<SDL_Window*>(VID_GetWindow()), &info) != SDL_TRUE)
    {
        return nullptr;
    }
    return info.info.win.window;
}

template <typename F>
[[nodiscard]] bool getGl(F& f, const char* name)
{
    f = reinterpret_cast<F>(wglGetProcAddress(name));
    return f != nullptr;
}

[[nodiscard]] bool hasExtension(const char* name)
{
    GLint n = 0;
    glGetIntegerv(GL_NUM_EXTENSIONS, &n);
    for (GLint i = 0; i < n; i++)
    {
        const char* ext = reinterpret_cast<const char*>(GL_GetStringiFunc(GL_EXTENSIONS, static_cast<GLuint>(i)));
        if (ext && strcmp(ext, name) == 0)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool hasInterop()
{
    if (!hasExtension("GL_EXT_memory_object_win32") || !hasExtension("GL_EXT_semaphore_win32"))
    {
        return false;
    }
    Gl& g = bridge.gl;
    (void)getGl(g.getUnsignedBytev, "glGetUnsignedBytevEXT"); // (optional: the LUID)
    return getGl(g.createMemoryObjects, "glCreateMemoryObjectsEXT") &&
           getGl(g.deleteMemoryObjects, "glDeleteMemoryObjectsEXT") &&
           getGl(g.memoryObjectParameteriv, "glMemoryObjectParameterivEXT") &&
           getGl(g.importMemory, "glImportMemoryWin32HandleEXT") && getGl(g.texStorageMem2D, "glTexStorageMem2DEXT") &&
           getGl(g.genSemaphores, "glGenSemaphoresEXT") && getGl(g.importSemaphore, "glImportSemaphoreWin32HandleEXT") &&
           getGl(g.semaphoreParameter, "glSemaphoreParameterui64vEXT") && getGl(g.signal, "glSignalSemaphoreEXT") &&
           getGl(g.wait, "glWaitSemaphoreEXT");
}

[[nodiscard]] GLenum glFormatOf(int dxgiFormat)
{
    switch (dxgiFormat)
    {
        case DXGI_FORMAT_R16G16B16A16_FLOAT:
            return GL_RGBA16F;
        case DXGI_FORMAT_R32_FLOAT:
            return GL_R32F;
        case DXGI_FORMAT_R16G16_FLOAT:
            return GL_RG16F;
        case DXGI_FORMAT_R8_UNORM:
            return GL_R8;
        default:
            return GL_RGBA8;
    }
}

[[nodiscard]] bool makeRecorder(Recorder& r, ID3D12CommandQueue* queue)
{
    r.queue = queue;
    for (ID3D12CommandAllocator*& a : r.alloc)
    {
        if (FAILED(bridge.dev->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT,
                                                      __uuidof(ID3D12CommandAllocator),
                                                      reinterpret_cast<void**>(&a))))
        {
            return false;
        }
    }
    if (FAILED(bridge.dev->CreateCommandList(0,
                                             D3D12_COMMAND_LIST_TYPE_DIRECT,
                                             r.alloc[0],
                                             nullptr,
                                             __uuidof(ID3D12GraphicsCommandList),
                                             reinterpret_cast<void**>(&r.list))))
    {
        return false;
    }
    r.list->Close();
    D3D12_DESCRIPTOR_HEAP_DESC hd = {};
    hd.Type                       = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
    hd.NumDescriptors             = kAllocators * kViews;
    hd.Flags                      = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
    if (FAILED(bridge.dev->CreateDescriptorHeap(&hd, __uuidof(ID3D12DescriptorHeap), reinterpret_cast<void**>(&r.views))))
    {
        return false;
    }
    hd.Type           = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    hd.NumDescriptors = kAllocators;
    hd.Flags          = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
    if (FAILED(bridge.dev->CreateDescriptorHeap(&hd, __uuidof(ID3D12DescriptorHeap), reinterpret_cast<void**>(&r.targets))))
    {
        return false;
    }
    r.event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    return r.event &&
           SUCCEEDED(
               bridge.dev->CreateFence(0, D3D12_FENCE_FLAG_NONE, __uuidof(ID3D12Fence), reinterpret_cast<void**>(&r.fence)));
}

[[nodiscard]] bool timing()
{
    return bridge.keepSpans != 0 || VR_TracyConnected() != 0;
}

[[nodiscard]] long long ticksToNs(UINT64 ticks, UINT64 frequency)
{
    constexpr UINT64 second = 1000000000;
    return static_cast<long long>(ticks / frequency * second + ticks % frequency * second / frequency);
}

// The work queue's GPU clock and the CPU's at the same moment
[[nodiscard]] bool clocks(long long& gpuNs, long long& cpuTicks)
{
    UINT64 gpu = 0;
    UINT64 cpu = 0;
    UINT64 f   = 0;
    if (FAILED(bridge.queue->GetTimestampFrequency(&f)) || !f || FAILED(bridge.queue->GetClockCalibration(&gpu, &cpu)))
    {
        return false;
    }
    gpuNs    = ticksToNs(gpu, f);
    cpuTicks = static_cast<long long>(cpu);
    return true;
}

[[nodiscard]] bool makeTimers(Recorder& r)
{
    Timers& t = r.timers;
    if (t.heap || t.failed)
    {
        return !t.failed;
    }
    D3D12_QUERY_HEAP_DESC qd = {};
    qd.Type                  = D3D12_QUERY_HEAP_TYPE_TIMESTAMP;
    qd.Count                 = kSpans * 2;
    D3D12_HEAP_PROPERTIES hp = {};
    hp.Type                  = D3D12_HEAP_TYPE_READBACK;
    D3D12_RESOURCE_DESC bd   = {};
    bd.Dimension             = D3D12_RESOURCE_DIMENSION_BUFFER;
    bd.Width                 = sizeof(UINT64) * kSpans * 2;
    bd.Height                = 1;
    bd.DepthOrArraySize      = 1;
    bd.MipLevels             = 1;
    bd.SampleDesc.Count      = 1;
    bd.Layout                = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    void* mapped             = nullptr;
    t.failed = FAILED(r.queue->GetTimestampFrequency(&t.frequency)) || !t.frequency ||
               FAILED(bridge.dev->CreateQueryHeap(&qd, __uuidof(ID3D12QueryHeap), reinterpret_cast<void**>(&t.heap))) ||
               FAILED(bridge.dev->CreateCommittedResource(&hp,
                                                          D3D12_HEAP_FLAG_NONE,
                                                          &bd,
                                                          D3D12_RESOURCE_STATE_COPY_DEST,
                                                          nullptr,
                                                          __uuidof(ID3D12Resource),
                                                          reinterpret_cast<void**>(&t.buf))) ||
               FAILED(t.buf->Map(0, nullptr, &mapped));
    t.ticks  = static_cast<const UINT64*>(mapped);
    return !t.failed;
}

// The finished command lists' times: to Tracy's lane of the queue, and kept for keepGpuSpans
void collectSpans(Recorder& r)
{
    Timers& t = r.timers;
    while (t.tail != t.head && r.fence->GetCompletedValue() >= t.value[t.tail % kSpans])
    {
        const unsigned slot = t.tail++ % kSpans;
        const GpuSpan  span = {t.work[slot],
                               ticksToNs(t.ticks[slot * 2], t.frequency),
                               ticksToNs(t.ticks[slot * 2 + 1], t.frequency),
                               t.began[slot],
                               t.called[slot]};
        VR_TracyGpuZone(&r == &bridge.main ? 0 : 1, kWorkNames[static_cast<int>(span.work)], span.begin, span.end);
        if (bridge.keepSpans)
        {
            EnterCriticalSection(&bridge.lock);
            if (bridge.spans)
            {
                bridge.spans[bridge.spansIn++ % kKeptSpans] = span;
            }
            LeaveCriticalSection(&bridge.lock);
        }
    }
}

void beginSpan(Recorder& r, Work work)
{
    Timers& t = r.timers;
    collectSpans(r);
    if (t.open || !timing() || t.head - t.tail >= kSpans || !makeTimers(r))
    {
        return;
    }
    t.open                  = true;
    t.work[t.head % kSpans] = work;
    r.list->EndQuery(t.heap, D3D12_QUERY_TYPE_TIMESTAMP, (t.head % kSpans) * 2);
}

void endSpan(Recorder& r)
{
    Timers& t = r.timers;
    if (!t.open)
    {
        return;
    }
    const UINT slot = t.head++ % kSpans;
    t.open          = false;
    t.value[slot]   = r.value + 1; // (execute's signal)
    r.list->EndQuery(t.heap, D3D12_QUERY_TYPE_TIMESTAMP, slot * 2 + 1);
    r.list->ResolveQueryData(t.heap, D3D12_QUERY_TYPE_TIMESTAMP, slot * 2, 2, t.buf, sizeof(UINT64) * slot * 2);
}

// The image of the last list on `r` presented just now, of a frame begun at `began`
void notePresented(Recorder& r, double began)
{
    const unsigned slot   = (r.timers.head - 1) % kSpans;
    r.timers.began[slot]  = began;
    r.timers.called[slot] = now();
}

void freeRecorder(Recorder& r)
{
    release(r.views);
    release(r.targets);
    release(r.timers.heap);
    release(r.timers.buf);
    for (ID3D12CommandAllocator*& a : r.alloc)
    {
        release(a);
    }
    release(r.list);
    release(r.fence);
    if (r.event)
    {
        CloseHandle(r.event);
    }
    r = Recorder{};
}

[[nodiscard]] HRESULT signal(Signals which, ID3D12CommandQueue* q, ID3D12Fence* fence, UINT64 value)
{
    const LONG failing = bridge.failing;
    const bool test    = failing == static_cast<LONG>(which) || failing == static_cast<LONG>(Signals::All);
    return test ? E_FAIL : q->Signal(fence, value);
}

[[nodiscard]] HRESULT signalDone(Recorder& r)
{
    return signal(&r == &bridge.main ? Signals::Main : Signals::Present, r.queue, r.fence, r.value);
}

[[nodiscard]] bool waitFence(ID3D12Fence* fence, HANDLE event, UINT64 v, DWORD ms)
{
    if (fence->GetCompletedValue() >= v)
    {
        return true;
    }
    if (FAILED(fence->SetEventOnCompletion(v, event)))
    {
        return false;
    }
    // (The event can also come from an earlier wait that ran out, its value reached since: waited on then.)
    const double end = now() + ms * 0.001;
    while (fence->GetCompletedValue() < v)
    {
        const double left = end - now();
        if (left <= 0.0 || WaitForSingleObject(event, static_cast<DWORD>(left * 1000.0) + 1) != WAIT_OBJECT_0)
        {
            return fence->GetCompletedValue() >= v;
        }
    }
    return true;
}

[[nodiscard]] bool waitValue(Recorder& r, UINT64 v, DWORD ms = 5000)
{
    return waitFence(r.fence, r.event, v, ms);
}

[[nodiscard]] ID3D12GraphicsCommandList* record(Recorder& r)
{
    if (r.open)
    {
        return r.list;
    }
    if (r.lost)
    {
        return nullptr;
    }
    r.cur = (r.cur + 1) % kAllocators;
    if (!waitValue(r, r.allocValue[r.cur]))
    {
        r.lost = true; // The allocator and its descriptor slots can still be in use.
        return nullptr;
    }
    if (FAILED(r.alloc[r.cur]->Reset()) || FAILED(r.list->Reset(r.alloc[r.cur], nullptr)))
    {
        return nullptr;
    }
    r.open = true;
    return r.list;
}

[[nodiscard]] bool execute(Recorder& r)
{
    if (!r.open)
    {
        return true;
    }
    r.open = false;
    endSpan(r);
    if (FAILED(r.list->Close()))
    {
        return false;
    }
    ID3D12CommandList* lists[] = {r.list};
    r.queue->ExecuteCommandLists(1, lists);
    r.value++;
    r.allocValue[r.cur] = r.value;
    const bool ok       = SUCCEEDED(signalDone(r));
    r.lost              = r.lost || !ok; // (the value may never come)
    if (ok && &r == &bridge.thread)
    {
        InterlockedExchange64(&bridge.presentSubmitted, static_cast<LONG64>(r.value));
    }
    return ok;
}

// Everything submitted so far finished (the check's readback); false: not known to be
[[nodiscard]] bool flush(Recorder& r)
{
    r.value++;
    return SUCCEEDED(signalDone(r)) && waitValue(r, r.value);
}

// A queue's work so far finished (the main thread only); false: not known to be, within `ms`
[[nodiscard]] bool flushQueue(ID3D12CommandQueue* q, DWORD ms)
{
    bridge.idleValue++;
    return SUCCEEDED(signal(Signals::Idle, q, bridge.idleFence, bridge.idleValue)) &&
           waitFence(bridge.idleFence, bridge.idleEvent, bridge.idleValue, ms);
}

// Both queues' work so far finished, before something they may use is freed or resized. False: not known to be; what is
// freed then is kept instead (freeShared), until a later call finds the GPU done.
[[nodiscard]] bool gpuDone(DWORD ms)
{
    bridge.unfinished = bridge.idleFence && bridge.idleEvent &&
                        !(flushQueue(bridge.queue, ms) && flushQueue(bridge.presentQueue, ms));
    return !bridge.unfinished;
}

// The images GL just handed over (unlockForD3D) are ready for the present queue at the returned value of `ready`. 0:
// they never will be (the bridge failed): nothing may be queued to wait for them.
[[nodiscard]] UINT64 markReady()
{
    const HRESULT hr = signal(Signals::Ready, bridge.queue, bridge.ready, bridge.readyValue + 1);
    if (FAILED(hr))
    {
        fail("the signal that an image is ready", hr);
        return 0;
    }
    return ++bridge.readyValue;
}

[[nodiscard]] DXGI_FORMAT presentFormat(bool hdr)
{
    return hdr ? DXGI_FORMAT_R16G16B16A16_FLOAT : DXGI_FORMAT_R8G8B8A8_UNORM;
}

void change(ID3D12GraphicsCommandList* list, ID3D12Resource* back, D3D12_RESOURCE_STATES from, D3D12_RESOURCE_STATES to)
{
    D3D12_RESOURCE_BARRIER b = {};
    b.Type                   = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    b.Transition.pResource   = back;
    b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    b.Transition.StateBefore = from;
    b.Transition.StateAfter  = to;
    list->ResourceBarrier(1, &b);
}

[[nodiscard]] bool makePainter()
{
    Painter& p = bridge.painter;
    if (p.root || p.failed)
    {
        return !p.failed;
    }
    p.failed = true; // (until it's all made)

    D3D12_DESCRIPTOR_RANGE range                  = {};
    range.RangeType                               = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
    range.NumDescriptors                          = kViews;
    D3D12_ROOT_PARAMETER params[2]                = {};
    params[0].ParameterType                       = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    params[0].DescriptorTable.NumDescriptorRanges = 1;
    params[0].DescriptorTable.pDescriptorRanges   = &range;
    params[0].ShaderVisibility                    = D3D12_SHADER_VISIBILITY_PIXEL;
    params[1].ParameterType                       = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
    params[1].Constants.Num32BitValues            = 2; // (Height, Gain)
    params[1].ShaderVisibility                    = D3D12_SHADER_VISIBILITY_PIXEL;
    D3D12_ROOT_SIGNATURE_DESC rd                  = {};
    rd.NumParameters                              = 2;
    rd.pParameters                                = params;
    const HMODULE d3d12                           = GetModuleHandleA("d3d12.dll");
    const auto    serialize                       = d3d12 ? reinterpret_cast<PFN_D3D12_SERIALIZE_ROOT_SIGNATURE>(
                                                                GetProcAddress(d3d12, "D3D12SerializeRootSignature"))
                                                          : nullptr;
    ID3DBlob*     blob                            = nullptr;
    if (!serialize || FAILED(serialize(&rd, D3D_ROOT_SIGNATURE_VERSION_1, &blob, nullptr)))
    {
        return false;
    }
    const HRESULT hr = bridge.dev->CreateRootSignature(0,
                                                       blob->GetBufferPointer(),
                                                       blob->GetBufferSize(),
                                                       __uuidof(ID3D12RootSignature),
                                                       reinterpret_cast<void**>(&p.root));
    release(blob);
    if (FAILED(hr))
    {
        return false;
    }
    for (int i = 0; i < 4; i++)
    {
        const bool                         generated = (i & 1) != 0;
        D3D12_GRAPHICS_PIPELINE_STATE_DESC d         = {};
        d.pRootSignature                             = p.root;
        d.VS                                         = {kPresentVS, sizeof(kPresentVS)};
        d.PS = generated ? D3D12_SHADER_BYTECODE{kPresentGeneratedPS, sizeof(kPresentGeneratedPS)}
                         : D3D12_SHADER_BYTECODE{kPresentRealPS, sizeof(kPresentRealPS)};
        d.BlendState.RenderTarget[0].RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
        d.SampleMask                                       = 0xFFFFFFFFu;
        d.RasterizerState.FillMode                         = D3D12_FILL_MODE_SOLID;
        d.RasterizerState.CullMode                         = D3D12_CULL_MODE_NONE;
        d.PrimitiveTopologyType                            = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        d.NumRenderTargets                                 = 1;
        d.RTVFormats[0]                                    = presentFormat(i >= 2);
        d.SampleDesc.Count                                 = 1;
        if (FAILED(bridge.dev->CreateGraphicsPipelineState(&d,
                                                           __uuidof(ID3D12PipelineState),
                                                           reinterpret_cast<void**>(&p.pipe[i / 2][i & 1]))))
        {
            return false;
        }
    }
    p.viewStep   = bridge.dev->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    p.targetStep = bridge.dev->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    p.failed     = false;
    return true;
}

// An image drawn over the whole target (in the RENDER_TARGET state), as Image says (r's list open, once a list)
void drawInto(Recorder& r, ID3D12Resource* target, const Image& image)
{
    const Painter&            p    = bridge.painter;
    const D3D12_RESOURCE_DESC desc = target->GetDesc();
    const bool                made = image.generated != nullptr;
    void* const from[] = {image.real, made ? image.hudless : image.real, made ? image.generated : image.real};
    static_assert(sizeof(from) / sizeof(from[0]) == kViews);
    const UINT                  first = static_cast<UINT>(r.cur * kViews) * p.viewStep;
    D3D12_CPU_DESCRIPTOR_HANDLE view  = r.views->GetCPUDescriptorHandleForHeapStart();
    view.ptr += first;
    for (void* texture : from)
    {
        bridge.dev->CreateShaderResourceView(static_cast<ID3D12Resource*>(texture), nullptr, view);
        view.ptr += p.viewStep;
    }
    D3D12_CPU_DESCRIPTOR_HANDLE rtv = r.targets->GetCPUDescriptorHandleForHeapStart();
    rtv.ptr += static_cast<UINT>(r.cur) * p.targetStep;
    bridge.dev->CreateRenderTargetView(target, nullptr, rtv);
    D3D12_GPU_DESCRIPTOR_HANDLE table = r.views->GetGPUDescriptorHandleForHeapStart();
    table.ptr += first;

    struct
    {
        UINT  height;
        float gain;
    } const constants = {desc.Height, image.gain};
    const D3D12_VIEWPORT viewport = {0.f, 0.f, static_cast<float>(desc.Width), static_cast<float>(desc.Height), 0.f, 1.f};
    const D3D12_RECT scissor = {0, 0, static_cast<LONG>(desc.Width), static_cast<LONG>(desc.Height)};
    r.list->SetDescriptorHeaps(1, &r.views);
    r.list->SetGraphicsRootSignature(p.root);
    r.list->SetGraphicsRootDescriptorTable(0, table);
    r.list->SetGraphicsRoot32BitConstants(1, 2, &constants, 0);
    r.list->SetPipelineState(p.pipe[desc.Format == presentFormat(true) ? 1 : 0][made ? 1 : 0]);
    r.list->RSSetViewports(1, &viewport);
    r.list->RSSetScissorRects(1, &scissor);
    r.list->OMSetRenderTargets(1, &rtv, FALSE, nullptr);
    r.list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    r.list->DrawInstanced(3, 1, 0, 0);
}

void closeSlot()
{
    if (bridge.slot)
    {
        CloseHandle(bridge.slot);
        bridge.slot = nullptr;
    }
}

// Room in the swapchain's queue waited for, before an image is drawn. A Present that finds the queue full blocks inside the
// driver until the next refresh and holds up every other thread's calls into it (GL's semaphores, the work queue's submissions):
// with the presents at the display's rate the game's frames came out as whole refreshes, 2.8, 5.6 or 8.3 ms.
void waitSlot(UINT queued)
{
    if (bridge.slot)
    {
        if (bridge.queued != queued)
        {
            // (DXGI frees a slot for each image more, but takes none back for each one less: those are waited for here.
            // Left in, every switch of frame generation off and on made the queue, and the lag, an image longer.)
            bridge.swap->SetMaximumFrameLatency(queued);
            for (; bridge.queued > queued; bridge.queued--)
            {
                WaitForSingleObjectEx(bridge.slot, 1000, FALSE);
            }
            bridge.queued = queued;
        }
        WaitForSingleObjectEx(bridge.slot, 1000, FALSE);
    }
}

// One image into the swapchain's current back buffer and presented (`r` the calling thread's recorder)
// (`queued` images in the swapchain's queue at most)
[[nodiscard]] HRESULT presentImage(Recorder& r, const Image& image, int interval, UINT64 ready, Work work, UINT queued)
{
    if (r.lost)
    {
        return E_FAIL;
    }
    waitSlot(queued);
    if (ready && FAILED(r.queue->Wait(bridge.ready, ready))) // (the image written, on the work queue)
    {
        return E_FAIL;
    }
    ID3D12Resource* back = nullptr;
    HRESULT         hr   = bridge.swap->GetBuffer(bridge.swap->GetCurrentBackBufferIndex(),
                                                  __uuidof(ID3D12Resource),
                                                  reinterpret_cast<void**>(&back));
    if (FAILED(hr))
    {
        return hr;
    }
    ID3D12GraphicsCommandList* list = record(r);
    if (!list)
    {
        release(back);
        return E_FAIL;
    }
    beginSpan(r, work);
    const D3D12_RESOURCE_STATES state = image.upright ? D3D12_RESOURCE_STATE_COPY_DEST : D3D12_RESOURCE_STATE_RENDER_TARGET;
    change(list, back, D3D12_RESOURCE_STATE_PRESENT, state);
    if (image.upright)
    {
        list->CopyResource(back, static_cast<ID3D12Resource*>(image.real));
    }
    else
    {
        drawInto(r, back, image);
    }
    change(list, back, state, D3D12_RESOURCE_STATE_PRESENT);
    release(back);
    if (!execute(r))
    {
        return E_FAIL;
    }
    const int sync = q_min(abs(interval), 4);
    hr = bridge.swap->Present(static_cast<UINT>(sync), sync == 0 && bridge.tearing ? DXGI_PRESENT_ALLOW_TEARING : 0);
    if (SUCCEEDED(hr))
    {
        InterlockedIncrement(&bridge.presents);
    }
    return hr;
}

// The window's image texture at w x h and the blit's framebuffer
// The swapchain's colour space for its format (flathdr): scRGB's linear Rec.709, else sRGB's.
void applyColorSpace()
{
    const DXGI_COLOR_SPACE_TYPE cs      = bridge.hdr ? DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_P709
                                                     : DXGI_COLOR_SPACE_RGB_FULL_G22_NONE_P709;
    UINT                        support = 0;
    if (SUCCEEDED(bridge.swap->CheckColorSpaceSupport(cs, &support)) &&
        (support & DXGI_SWAP_CHAIN_COLOR_SPACE_SUPPORT_FLAG_PRESENT))
    {
        const HRESULT hr = bridge.swap->SetColorSpace1(cs);
        if (FAILED(hr))
        {
            Con_Printf("d3dbridge: SetColorSpace1 (%d): 0x%08lX\n", static_cast<int>(cs), static_cast<unsigned long>(hr));
        }
    }
    Con_DPrintf("d3dbridge: presenting %s\n", bridge.hdr ? "scRGB (HDR)" : "SDR");
}

[[nodiscard]] bool makeTarget(int w, int h)
{
    if (!makeShared(bridge.image, w, h, presentFormat(bridge.hdr)))
    {
        fail("the shared window image", 0);
        return false;
    }
    if (!bridge.fbo)
    {
        GL_GenFramebuffersFunc(1, &bridge.fbo);
    }
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, bridge.fbo);
    GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, bridge.image.gl, 0);
    const GLenum status = GL_CheckFramebufferStatusFunc(GL_FRAMEBUFFER);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
    if (status != GL_FRAMEBUFFER_COMPLETE)
    {
        fail("the shared texture's framebuffer is incomplete", static_cast<long>(status));
        return false;
    }
    bridge.w = w;
    bridge.h = h;
    return true;
}

[[nodiscard]] IDXGIAdapter1* findAdapter(IDXGIFactory1* factory)
{
    GLubyte luid[8]  = {};
    bool    haveLuid = false;
    if (bridge.gl.getUnsignedBytev)
    {
        while (glGetError() != GL_NO_ERROR)
        {
        }
        bridge.gl.getUnsignedBytev(kDeviceLuid, luid);
        haveLuid = glGetError() == GL_NO_ERROR;
    }
    IDXGIAdapter1* found       = nullptr;
    IDXGIAdapter1* firstNvidia = nullptr;
    for (UINT i = 0; !found; i++)
    {
        IDXGIAdapter1* a = nullptr;
        if (factory->EnumAdapters1(i, &a) == DXGI_ERROR_NOT_FOUND)
        {
            break;
        }
        DXGI_ADAPTER_DESC1 desc;
        if (SUCCEEDED(a->GetDesc1(&desc)) && desc.VendorId == kNvidiaVendor && !(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE))
        {
            if (haveLuid && memcmp(&desc.AdapterLuid, luid, sizeof(luid)) == 0)
            {
                found = a;
                continue;
            }
            if (!firstNvidia)
            {
                firstNvidia = a;
                continue;
            }
        }
        a->Release();
    }
    if (found)
    {
        release(firstNvidia);
        return found;
    }
    return firstNvidia; // (no LUID from GL: the first NVIDIA adapter, as 9a.2)
}

[[nodiscard]] bool createDevice()
{
    using CreateFactoryFn = HRESULT(WINAPI*)(REFIID, void**);
    HMODULE dxgi          = LoadLibraryA("dxgi.dll");
    HMODULE d3d12         = LoadLibraryA("d3d12.dll");
    const auto createFactory = dxgi ? reinterpret_cast<CreateFactoryFn>(GetProcAddress(dxgi, "CreateDXGIFactory1")) : nullptr;
    const auto createDevice = d3d12 ? reinterpret_cast<PFN_D3D12_CREATE_DEVICE>(GetProcAddress(d3d12, "D3D12CreateDevice"))
                                    : nullptr;
    if (!createFactory || !createDevice)
    {
        fail("dxgi.dll or d3d12.dll missing", 0);
        return false;
    }
    IDXGIFactory1* factory = nullptr;
    HRESULT        hr      = createFactory(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(&factory));
    if (FAILED(hr))
    {
        fail("CreateDXGIFactory1", hr);
        return false;
    }
    IDXGIAdapter1* adapter = findAdapter(factory);
    if (!adapter)
    {
        release(factory);
        fail("no NVIDIA adapter in DXGI", 0);
        return false;
    }
    hr = createDevice(adapter, D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device), reinterpret_cast<void**>(&bridge.dev));
    release(adapter);
    if (FAILED(hr))
    {
        release(factory);
        fail("D3D12CreateDevice", hr);
        return false;
    }
    D3D12_COMMAND_QUEUE_DESC qd = {};
    qd.Type                     = D3D12_COMMAND_LIST_TYPE_DIRECT;
    hr = bridge.dev->CreateCommandQueue(&qd, __uuidof(ID3D12CommandQueue), reinterpret_cast<void**>(&bridge.queue));
    if (SUCCEEDED(hr))
    {
        hr = bridge.dev->CreateCommandQueue(&qd, __uuidof(ID3D12CommandQueue), reinterpret_cast<void**>(&bridge.presentQueue));
    }
    if (SUCCEEDED(hr))
    {
        hr = bridge.dev->CreateFence(0, D3D12_FENCE_FLAG_NONE, __uuidof(ID3D12Fence), reinterpret_cast<void**>(&bridge.ready));
    }
    if (SUCCEEDED(hr))
    {
        hr = bridge.dev->CreateFence(0, D3D12_FENCE_FLAG_NONE, __uuidof(ID3D12Fence), reinterpret_cast<void**>(&bridge.idleFence));
    }
    bridge.idleEvent = SUCCEEDED(hr) ? CreateEventW(nullptr, FALSE, FALSE, nullptr) : nullptr;
    if (FAILED(hr) || !bridge.idleEvent)
    {
        release(factory);
        fail("CreateCommandQueue", hr);
        return false;
    }

    IDXGIFactory5* factory5 = nullptr;
    if (SUCCEEDED(factory->QueryInterface(__uuidof(IDXGIFactory5), reinterpret_cast<void**>(&factory5))))
    {
        BOOL allow = FALSE;
        bridge.tearing = SUCCEEDED(factory5->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING, &allow, sizeof(allow))) &&
                         allow;
        release(factory5);
    }
    hr = factory->QueryInterface(__uuidof(IDXGIFactory2), reinterpret_cast<void**>(&bridge.factory2));
    release(factory);
    if (FAILED(hr))
    {
        fail("IDXGIFactory2", hr);
        return false;
    }
    if (!makeRecorder(bridge.main, bridge.queue) || !makeRecorder(bridge.thread, bridge.presentQueue))
    {
        fail("the command lists", 0);
        return false;
    }

    // the hand-overs' fence, GL's semaphore over it
    hr = bridge.dev->CreateFence(0, D3D12_FENCE_FLAG_SHARED, __uuidof(ID3D12Fence), reinterpret_cast<void**>(&bridge.shared));
    HANDLE handle = nullptr;
    if (SUCCEEDED(hr))
    {
        hr = bridge.dev->CreateSharedHandle(bridge.shared, nullptr, GENERIC_ALL, nullptr, &handle);
    }
    if (FAILED(hr))
    {
        fail("the shared fence", hr);
        return false;
    }
    while (glGetError() != GL_NO_ERROR)
    {
    }
    bridge.gl.genSemaphores(1, &bridge.semaphore);
    bridge.gl.importSemaphore(bridge.semaphore, kHandleD3D12Fence, handle); // (the handle kept open: the session's)
    const GLenum err = glGetError();
    if (err != GL_NO_ERROR)
    {
        fail("glImportSemaphoreWin32HandleEXT", static_cast<long>(err));
        return false;
    }
    LARGE_INTEGER f;
    QueryPerformanceFrequency(&f);
    bridge.qpcPeriod = 1.0 / static_cast<double>(f.QuadPart);
    InitializeCriticalSection(&bridge.lock);
    InitializeConditionVariable(&bridge.changed);
    return true;
}

[[nodiscard]] UINT swapFlags()
{
    return DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT | (bridge.tearing ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0);
}

// The window's flip swapchain (the present path: Reflex, frame generation)
[[nodiscard]] bool createSwapchain()
{
    int w = 0;
    int h = 0;
    VID_LoadingSize(&w, &h);
    DXGI_SWAP_CHAIN_DESC1 sd = {};
    sd.Width                 = static_cast<UINT>(q_max(w, 1));
    sd.Height                = static_cast<UINT>(q_max(h, 1));
    sd.Format                = presentFormat(bridge.hdrWanted);
    sd.SampleDesc.Count      = 1;
    sd.BufferUsage           = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount           = 3; // (frame generation presents two images a frame)
    sd.Scaling               = DXGI_SCALING_STRETCH;
    sd.SwapEffect            = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sd.AlphaMode             = DXGI_ALPHA_MODE_IGNORE;
    sd.Flags                 = swapFlags();
    IDXGISwapChain1* swap1   = nullptr;
    HRESULT hr = bridge.factory2->CreateSwapChainForHwnd(bridge.presentQueue, bridge.hwnd, &sd, nullptr, nullptr, &swap1);
    if (SUCCEEDED(hr))
    {
        bridge.factory2->MakeWindowAssociation(bridge.hwnd, DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_WINDOW_CHANGES);
        hr = swap1->QueryInterface(__uuidof(IDXGISwapChain3), reinterpret_cast<void**>(&bridge.swap));
        release(swap1);
    }
    if (FAILED(hr))
    {
        fail("CreateSwapChainForHwnd", hr);
        return false;
    }
    bridge.queued = 0; // (waitSlot sets it)
    bridge.slot   = bridge.swap->GetFrameLatencyWaitableObject();
    bridge.w      = static_cast<int>(sd.Width);
    bridge.h      = static_cast<int>(sd.Height);
    bridge.hdr    = bridge.hdrWanted;
    applyColorSpace();
    return true;
}

void teardown()
{
    if (!gpuDone(5000))
    {
        return; // (the failed bridge's objects stay to the session's end: the GPU may still use them)
    }
    freeShared(bridge.image);
    closeSlot();
    release(bridge.swap);
    release(bridge.factory2);
    release(bridge.shared);
    bridge.glWaited = false; // (the next device's first lockForGL waits)
    freeRecorder(bridge.main);
    freeRecorder(bridge.thread);
    for (auto& pipes : bridge.painter.pipe)
    {
        release(pipes[0]);
        release(pipes[1]);
    }
    release(bridge.painter.root);
    bridge.painter = Painter{};
    release(bridge.ready);
    release(bridge.idleFence);
    if (bridge.idleEvent)
    {
        CloseHandle(bridge.idleEvent);
        bridge.idleEvent = nullptr;
    }
    release(bridge.presentQueue);
    release(bridge.queue);
    release(bridge.dev);
}

// flathdr's check: the scRGB image read back (`rows`, `pitch` bytes a row of half floats) against GL's float target
// mapped on the CPU (flathdr::scRgb), within the half floats' and the GPU's precision. -1: no target of the image's size.
[[nodiscard]] int compareHdr(const unsigned char* rows, UINT pitch)
{
    const int             w      = bridge.w;
    const int             h      = bridge.h;
    const qvk_image       source = flathdr::source();
    const qvk_image_desc* made   = qvk_image_info(source);
    if (!source.id || made->width != w || made->height != h)
    {
        return -1;
    }
    za::Vector<float> gl;
    gl.resize(static_cast<size_t>(w) * static_cast<size_t>(h) * 4);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0); // (the source: no name of OpenGL's)
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_FLOAT, gl.data());
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);
    int differ = 0;
    for (int y = 0; y < h; y++)
    {
        const auto*  d3dRow = reinterpret_cast<const uint16_t*>(rows + static_cast<size_t>(pitch) * y);
        const float* glRow  = gl.data() + static_cast<size_t>(h - 1 - y) * w * 4;
        for (int x = 0; x < w; x++)
        {
            float want[3];
            flathdr::scRgb(glRow + x * 4, want);
            const uint16_t* px     = d3dRow + x * 4;
            const glm::vec2 rg     = glm::unpackHalf2x16(px[0] | (static_cast<glm::uint>(px[1]) << 16));
            const float     got[3] = {rg.x, rg.y, glm::unpackHalf2x16(px[2]).x};
            for (int c = 0; c < 3; c++)
            {
                if (za::fabs(got[c] - want[c]) > 0.004f + 0.004f * want[c])
                {
                    differ++;
                    break;
                }
            }
        }
    }
    return differ;
}

// The image just presented against GL's window back buffer (vr_d3dbridge_check): D3D's rows run top-down, GL's
// bottom-up. D3D's copy read back through a readback buffer.
void compareImages()
{
    const int                          w     = bridge.w;
    const int                          h     = bridge.h;
    auto*                              tex   = static_cast<ID3D12Resource*>(bridge.image.d3d);
    const D3D12_RESOURCE_DESC          desc  = tex->GetDesc();
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT fp    = {};
    UINT64                             total = 0;
    bridge.dev->GetCopyableFootprints(&desc, 0, 1, 0, &fp, nullptr, nullptr, &total);
    D3D12_HEAP_PROPERTIES hp        = {};
    hp.Type                         = D3D12_HEAP_TYPE_READBACK;
    D3D12_RESOURCE_DESC bd          = {};
    bd.Dimension                    = D3D12_RESOURCE_DIMENSION_BUFFER;
    bd.Width                        = total;
    bd.Height                       = 1;
    bd.DepthOrArraySize             = 1;
    bd.MipLevels                    = 1;
    bd.SampleDesc.Count             = 1;
    bd.Layout                       = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    ID3D12Resource*            buf  = nullptr;
    ID3D12GraphicsCommandList* list = nullptr;
    if (FAILED(bridge.dev->CreateCommittedResource(&hp,
                                                   D3D12_HEAP_FLAG_NONE,
                                                   &bd,
                                                   D3D12_RESOURCE_STATE_COPY_DEST,
                                                   nullptr,
                                                   __uuidof(ID3D12Resource),
                                                   reinterpret_cast<void**>(&buf))) ||
        !(list = record(bridge.main)))
    {
        release(buf);
        bridge.differing = -1;
        return;
    }
    D3D12_TEXTURE_COPY_LOCATION dst = {};
    dst.pResource                   = buf;
    dst.Type                        = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
    dst.PlacedFootprint             = fp;
    D3D12_TEXTURE_COPY_LOCATION src = {};
    src.pResource                   = tex;
    src.Type                        = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
    src.SubresourceIndex            = 0;
    list->CopyTextureRegion(&dst, 0, 0, 0, &src, nullptr);
    void*      mapped = nullptr;
    const bool done   = execute(bridge.main) && flush(bridge.main);
    if (!done || FAILED(buf->Map(0, nullptr, &mapped)))
    {
        if (done)
        {
            release(buf);
        }
        else
        {
            bridge.main.lost = true; // (the buffer kept, the GPU may still write it: once, the bridge fails now)
        }
        bridge.differing = -1;
        return;
    }
    if (bridge.hdr)
    {
        bridge.differing = compareHdr(static_cast<const unsigned char*>(mapped) + fp.Offset, fp.Footprint.RowPitch);
        buf->Unmap(0, nullptr);
        release(buf);
        Con_Printf("d3dbridge_check: %dx%d scRGB, %d pixels differ from GL's float target mapped\n", w, h, bridge.differing);
        return;
    }
    za::Vector<unsigned char> gl;
    gl.resize(static_cast<size_t>(w) * static_cast<size_t>(h) * 4);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, gl.data());
    int differ = 0;
    for (int y = 0; y < h; y++)
    {
        const unsigned char* d3dRow = static_cast<const unsigned char*>(mapped) + fp.Offset + fp.Footprint.RowPitch * y;
        const unsigned char* glRow  = gl.data() + static_cast<size_t>(h - 1 - y) * w * 4;
        for (int x = 0; x < w; x++)
        {
            // (alpha ignored: the window's is undefined)
            if (memcmp(d3dRow + x * 4, glRow + x * 4, 3) != 0)
            {
                differ++;
            }
        }
    }
    buf->Unmap(0, nullptr);
    release(buf);
    bridge.differing = differ;
    Con_Printf("d3dbridge_check: %dx%d, %d pixels differ\n", w, h, differ);
}

// The images of the job after `job` are made already
[[nodiscard]] bool nextMade(unsigned job)
{
    EnterCriticalSection(&bridge.lock);
    const bool made = bridge.submitted != job && bridge.ready->GetCompletedValue() >= bridge.jobs[(job + 1) % kJobs].ready;
    LeaveCriticalSection(&bridge.lock);
    return made;
}

// The present thread: each job's images presented in order, evenly spaced. Its waits on its own high-resolution
// waitable timer, to 0.3 ms before the time, then a spin: Sleep wakes on the system timer's ticks, 15.6 ms apart while
// Windows 11 ignores the process's 1 ms timer resolution (its window covered or hidden; vr_sleep.cpp), longer than
// the beat (fgperf).
// The beat's wait, in `job`. Cut short once the GPU has made the next job's images: the beat is then longer than the
// frames are, and the main thread would wait on it for its image sets (after a slow stretch it did for about 25 frames,
// each as long as the beat the last ones had set). With the GPU the limit the next images come a whole frame after
// these, the beat's waits are over by then.
void waitUntil(double t, unsigned job)
{
    for (;;)
    {
        const double left = t - now();
        if (left <= 0.0 || nextMade(job))
        {
            return;
        }
        if (left > 0.0006 && bridge.beatTimer)
        {
            LARGE_INTEGER due;
            due.QuadPart = -static_cast<LONGLONG>((left - 0.0003) * 1e7); // (relative, 100 ns units)
            if (SetWaitableTimer(bridge.beatTimer, &due, 0, nullptr, nullptr, FALSE))
            {
                const HANDLE either[2] = {bridge.beatTimer, bridge.aheadEvent};
                WaitForMultipleObjects(bridge.aheadEvent ? 2 : 1, either, FALSE, 100);
                continue;
            }
        }
        if (left > 0.002 && !bridge.beatTimer)
        {
            Sleep(static_cast<DWORD>((left - 0.0015) * 1000.0));
        }
        else
        {
            SwitchToThread();
        }
    }
}

DWORD WINAPI presentThread(void*)
{
    double last = 0.0;
    for (;;)
    {
        EnterCriticalSection(&bridge.lock);
        while (bridge.done == bridge.submitted && !bridge.threadQuit)
        {
            SleepConditionVariableCS(&bridge.changed, &bridge.lock, INFINITE);
        }
        if (bridge.threadQuit) // (letGo: the jobs left unpresented, the swapchain about to be released)
        {
            bridge.done = bridge.submitted;
            WakeAllConditionVariable(&bridge.changed);
            LeaveCriticalSection(&bridge.lock);
            return 0;
        }
        const Job job = bridge.jobs[(bridge.done + 1) % kJobs];
        LeaveCriticalSection(&bridge.lock);
        // The beat: the job's first image (a generated one) on arrival, each next one `spacing` (the real frames'
        // interval / the images) after the one before, the real one last. A job so takes count / (count + 1) of a real
        // frame's interval and the thread waits out the rest for the next one: it never holds the main thread back.
        // (The first image used to wait for the last present + spacing: the main thread then waited on the thread, its
        // frame interval became the jobs' length and fed the spacing back: the frame rate ratcheted down to ~10 real
        // frames a second, fgperf 2026-12-01.) The first image not sooner than half a spacing after the last present
        // (a job that came early, right after the last real image). Times are the presents' starts (a Present that
        // blocks doesn't shift the beat).
        for (int i = 0; i < job.count; i++)
        {
            const double target = last + (i == 0 ? 0.5 : 1.0) * job.spacing;
            waitUntil(target, job.id);
            last                  = now(); // (not `target`: a wait cut short ends before it)
            const unsigned before = bridge.thread.timers.head;
            const HRESULT  hr     = presentImage(bridge.thread,
                                                 job.images[i],
                                                 job.interval,
                                                 job.ready,
                                                 i < job.count - 1 ? Work::PresentGenerated : Work::PresentReal,
                                                 job.count > 1 ? kQueuedPairs : kQueuedAlone);
            if (bridge.thread.timers.head != before)
            {
                notePresented(bridge.thread, job.began);
            }
            const double called = now() - last;
            EnterCriticalSection(&bridge.lock);
            bridge.times.callSeconds += called;
            if (FAILED(hr))
            {
                bridge.threadFailed = true;
            }
            Times& t                  = bridge.times;
            t.t[t.n % kTimes]         = last;
            t.generated[t.n % kTimes] = i < job.count - 1;
            t.n++;
            LeaveCriticalSection(&bridge.lock);
        }
        EnterCriticalSection(&bridge.lock);
        bridge.ended[job.id % kJobs] = InterlockedCompareExchange64(&bridge.presentSubmitted, 0, 0);
        bridge.done                  = job.id;
        WakeAllConditionVariable(&bridge.changed);
        LeaveCriticalSection(&bridge.lock);
    }
}

// The window's size followed (the swapchain's buffers and the shared image made again); no job in flight
[[nodiscard]] bool followWindow()
{
    int w = 0;
    int h = 0;
    VID_LoadingSize(&w, &h);
    if (w <= 0 || h <= 0)
    {
        return false;
    }
    if (w == bridge.w && h == bridge.h && bridge.image.d3d && bridge.hdr == bridge.hdrWanted)
    {
        return true;
    }
    if (bridge.threadHandle)
    {
        waitJob(bridge.submitted);
    }
    if (!gpuDone(5000))
    {
        fail("the GPU still busy at the window's new size", 0);
        return false;
    }
    freeShared(bridge.image);
    const HRESULT hr = bridge.swap->ResizeBuffers(0,
                                                  static_cast<UINT>(w),
                                                  static_cast<UINT>(h),
                                                  presentFormat(bridge.hdrWanted),
                                                  swapFlags());
    if (FAILED(hr))
    {
        fail("ResizeBuffers", hr);
        return false;
    }
    if (bridge.hdr != bridge.hdrWanted)
    {
        bridge.hdr = bridge.hdrWanted;
        applyColorSpace();
    }
    return makeTarget(w, h);
}

} // namespace

const char* probe()
{
    if (vr_nvidia_force_unavailable.value == 1.f)
    {
        return "Not an NVIDIA graphics card.";
    }
    if (vr_nvidia_force_unavailable.value == 2.f)
    {
        return "The graphics driver lacks GL_EXT_memory_object_win32 / GL_EXT_semaphore_win32 (update the NVIDIA driver).";
    }
    if (!bridge.probed)
    {
        bridge.probed      = true;
        const char* vendor = reinterpret_cast<const char*>(glGetString(GL_VENDOR));
        if (!vendor || !strstr(vendor, "NVIDIA"))
        {
            bridge.probeWhy = "Not an NVIDIA graphics card.";
        }
        else if (!hasInterop())
        {
            bridge.probeWhy = "The graphics driver lacks GL_EXT_memory_object_win32 / GL_EXT_semaphore_win32 (update the NVIDIA driver).";
        }
    }
    return bridge.probeWhy;
}

bool startDevice()
{
    if (bridge.dev && bridge.semaphore && !bridge.failed)
    {
        return true;
    }
    if (bridge.tried || probe())
    {
        return false;
    }
    bridge.tried = true;
    bridge.hwnd  = windowHandle();
    if (!bridge.hwnd)
    {
        fail("no window handle", 0);
        return false;
    }
    if (!createDevice())
    {
        teardown();
        return false;
    }
    Con_DPrintf("d3dbridge: a D3D12 device beside GL\n");
    return true;
}

bool start()
{
    if (bridge.swap && !bridge.failed)
    {
        return true;
    }
    if (!startDevice() || bridge.swapTried)
    {
        return false;
    }
    bridge.swapTried = true;
    if (!createSwapchain() || !makeTarget(bridge.w, bridge.h))
    {
        teardown();
        return false;
    }
    Con_DPrintf("d3dbridge: presenting through a DXGI flip swapchain, %dx%d%s\n",
                bridge.w,
                bridge.h,
                bridge.tearing ? ", tearing allowed" : "");
    return true;
}

bool running()
{
    return bridge.swap && !bridge.failed;
}

const char* failure()
{
    return bridge.failed ? bridge.why : nullptr;
}

void* device()
{
    return bridge.dev && bridge.semaphore && !bridge.failed ? bridge.dev : nullptr;
}

void* queue()
{
    return device() ? bridge.queue : nullptr;
}

void* commands(Work work)
{
    ID3D12GraphicsCommandList* const list = device() ? record(bridge.main) : nullptr;
    if (list)
    {
        constexpr auto now = []() -> long long
        {
            long long gpu = 0;
            long long cpu = 0;
            return clocks(gpu, cpu) ? gpu : 0;
        };
        VR_TracyGpuLane(0, "Quake VR Direct3D 12 work", now);
        VR_TracyGpuLane(1, "Quake VR Direct3D 12 present", now);
        beginSpan(bridge.main, work);
    }
    else if (bridge.main.lost && !bridge.failed)
    {
        fail("the GPU still busy with earlier commands", 0);
    }
    return list;
}

bool submit()
{
    if (!device())
    {
        return false;
    }
    const bool ok = execute(bridge.main);
    if (bridge.main.lost)
    {
        fail("the signal after a command list", 0);
    }
    return ok;
}

bool makeShared(Shared& s, int w, int h, int dxgiFormat, bool uav)
{
    freeShared(s);
    if (!device())
    {
        return false;
    }
    D3D12_HEAP_PROPERTIES hp = {};
    hp.Type                  = D3D12_HEAP_TYPE_DEFAULT;
    D3D12_RESOURCE_DESC rd   = {};
    rd.Dimension             = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    rd.Width                 = static_cast<UINT64>(w);
    rd.Height                = static_cast<UINT>(h);
    rd.DepthOrArraySize      = 1;
    rd.MipLevels             = 1;
    rd.Format                = static_cast<DXGI_FORMAT>(dxgiFormat);
    rd.SampleDesc.Count      = 1;
    rd.Layout                = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    // (simultaneous access: GL and D3D take turns, the resource always back in COMMON between command lists)
    rd.Flags               = D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS | D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET |
                             (uav ? D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS : D3D12_RESOURCE_FLAG_NONE);
    ID3D12Resource* tex    = nullptr;
    HRESULT         hr     = bridge.dev->CreateCommittedResource(&hp,
                                                                 D3D12_HEAP_FLAG_SHARED,
                                                                 &rd,
                                                                 D3D12_RESOURCE_STATE_COMMON,
                                                                 nullptr,
                                                                 __uuidof(ID3D12Resource),
                                                                 reinterpret_cast<void**>(&tex));
    HANDLE          handle = nullptr;
    if (SUCCEEDED(hr))
    {
        hr = bridge.dev->CreateSharedHandle(tex, nullptr, GENERIC_ALL, nullptr, &handle);
    }
    if (FAILED(hr))
    {
        Con_Printf("d3dbridge: a shared texture (format %d, %dx%d): 0x%08lX\n",
                   dxgiFormat,
                   w,
                   h,
                   static_cast<unsigned long>(hr));
        release(tex);
        if (hr == DXGI_ERROR_DEVICE_REMOVED) // (splitfix: why, and the bridge failed: letGo gives GL the window back)
        {
            fail("the device removed", static_cast<long>(bridge.dev->GetDeviceRemovedReason()));
        }
        return false;
    }
    const D3D12_RESOURCE_ALLOCATION_INFO info = bridge.dev->GetResourceAllocationInfo(0, 1, &rd);
    while (glGetError() != GL_NO_ERROR)
    {
    }
    GLuint memory = 0;
    bridge.gl.createMemoryObjects(1, &memory);
    const GLint dedicated = GL_TRUE;
    bridge.gl.memoryObjectParameteriv(memory, kDedicatedMemory, &dedicated);
    bridge.gl.importMemory(memory, info.SizeInBytes, kHandleD3D12Resource, handle);
    GLuint gl = 0;
    glGenTextures(1, &gl);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, gl);
    bridge.gl.texStorageMem2D(GL_TEXTURE_2D, 1, glFormatOf(dxgiFormat), w, h, memory, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    const GLenum err = glGetError();
    if (err != GL_NO_ERROR)
    {
        Con_Printf("d3dbridge: GL's import of a shared texture (format %d, %dx%d): GL error 0x%04X\n", dxgiFormat, w, h, err);
        GL_DeleteNativeTexture(gl);
        bridge.gl.deleteMemoryObjects(1, &memory);
        CloseHandle(handle);
        release(tex);
        return false;
    }
    s.d3d    = tex;
    s.handle = handle; // (GL may import it later than the call: its driver thread; closed with the texture)
    s.gl     = gl;
    s.memory = memory;
    s.w      = w;
    s.h      = h;
    return true;
}

void freeShared(Shared& s)
{
    if (bridge.unfinished)
    {
        bridge.kept += s.d3d ? 1 : 0;
        s = Shared{};
        return;
    }
    if (s.gl)
    {
        GL_DeleteNativeTexture(s.gl);
    }
    if (s.memory && bridge.gl.deleteMemoryObjects)
    {
        bridge.gl.deleteMemoryObjects(1, &s.memory);
    }
    if (s.d3d)
    {
        static_cast<ID3D12Resource*>(s.d3d)->Release();
    }
    if (s.handle)
    {
        CloseHandle(s.handle);
    }
    s = Shared{};
}

bool lockForGL()
{
    if (!device())
    {
        return false;
    }
    // (the present queue's copies submitted so far read images GL may now write: the window image, a set's)
    const LONG64 copied = InterlockedCompareExchange64(&bridge.presentSubmitted, 0, 0);
    // dlsscpu: neither queue given work since GL's last wait (DLSS's inputs after the last frame's output, a seat's
    // after the seat before's, frame generation's after DLSS's): GL's commands already follow all of D3D's. Each GL
    // semaphore call has NVIDIA's threaded GL driver catch up with the main thread, so a hand-over skipped saves that
    // round trip (and the queue's signal); the first call of the frame still pays the driver's backlog.
    if (bridge.glWaited && bridge.glWaitedMain == bridge.main.value && bridge.glWaitedPresent == copied)
    {
        return true;
    }
    HRESULT hr = copied ? bridge.queue->Wait(bridge.thread.fence, static_cast<UINT64>(copied)) : S_OK;
    if (SUCCEEDED(hr))
    {
        hr = signal(Signals::Shared, bridge.queue, bridge.shared, bridge.sharedValue + 1);
    }
    if (FAILED(hr)) // (GL must not wait for it: it would for good)
    {
        fail("the hand-over to OpenGL", hr);
        return false;
    }
    bridge.sharedValue++;
    bridge.glWaited        = true;
    bridge.glWaitedMain    = bridge.main.value;
    bridge.glWaitedPresent = copied;
    bridge.gl.semaphoreParameter(bridge.semaphore, kD3D12FenceValue, &bridge.sharedValue);
    bridge.gl.wait(bridge.semaphore, 0, nullptr, 0, nullptr, nullptr);
    return true;
}

bool lockForGLAfter(unsigned job)
{
    waitJob(job);
    if (!device())
    {
        return false;
    }
    LONG64 end = 0;
    if (job && bridge.threadHandle)
    {
        EnterCriticalSection(&bridge.lock);
        end = bridge.submitted - job < kJobs ? bridge.ended[job % kJobs]
                                             : InterlockedCompareExchange64(&bridge.presentSubmitted, 0, 0);
        LeaveCriticalSection(&bridge.lock);
    }
    if (bridge.glWaited && bridge.glWaitedMain == bridge.main.value && bridge.glWaitedPresent >= end)
    {
        return true;
    }
    return lockForGL();
}

void unlockForD3D()
{
    if (!device())
    {
        return;
    }
    bridge.sharedValue++;
    bridge.gl.semaphoreParameter(bridge.semaphore, kD3D12FenceValue, &bridge.sharedValue);
    bridge.gl.signal(bridge.semaphore, 0, nullptr, 0, nullptr, nullptr);
    glFlush(); // (the signal sent before the queue waits on it)
    const HRESULT hr = bridge.queue->Wait(bridge.shared, bridge.sharedValue);
    if (FAILED(hr))
    {
        fail("the hand-over from OpenGL", hr);
    }
}

bool present(int interval)
{
    if (!running() || !followWindow())
    {
        return false;
    }
    const int w = bridge.w;
    const int h = bridge.h;
    if (bridge.threadHandle) // (frame generation started: every present through its thread, in order)
    {
        waitJob(bridge.submitted);
    }

    // GL's window back buffer into the shared texture, upside down (GL's rows run bottom-up, D3D's top-down)
    if (!lockForGL())
    {
        return false;
    }
    if (bridge.hdr) // (flathdr: the frame's float target mapped to scRGB, the right way up)
    {
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, bridge.fbo);
        flathdr::drawForPresent(nullptr, w, h);
    }
    else
    {
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, bridge.fbo);
        GL_BlitFramebufferFunc(0, 0, w, h, 0, h, w, 0, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
    }
    unlockForD3D();

    if (bridge.checkWanted)
    {
        bridge.checkWanted = false;
        compareImages();
        bridge.checked = true;
    }

    Image window;
    window.real    = bridge.image.d3d;
    window.upright = true;
    if (bridge.threadHandle)
    {
        (void)presentFrames(&window, 1, interval, 0.0);
        return !bridge.failed;
    }
    // (the present recorder: the present thread's once it starts, the main thread's until then)
    const UINT64 ready = bridge.failed ? 0 : markReady();
    if (!ready)
    {
        return false;
    }
    const HRESULT hr = presentImage(bridge.thread, window, interval, ready, Work::PresentReal, kQueuedAlone);
    if (FAILED(hr))
    {
        fail("Present", hr);
        return false;
    }
    return true;
}

unsigned presentFrames(const Image* images, int count, int interval, double spacing, double began)
{
    if (!running() || count <= 0 || (!images[0].upright && !makePainter()))
    {
        return 0;
    }
    if (!bridge.threadHandle)
    {
        // (the main thread's presents were on the same present recorder and queue: the thread's follow in order)
        bridge.beatTimer = CreateWaitableTimerExW(nullptr,
                                                  nullptr,
                                                  0x00000002 /* CREATE_WAITABLE_TIMER_HIGH_RESOLUTION */,
                                                  TIMER_ALL_ACCESS);
        if (!bridge.aheadEvent)
        {
            bridge.aheadEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        }
        bridge.threadHandle = CreateThread(nullptr, 0, presentThread, nullptr, 0, nullptr);
        if (!bridge.threadHandle)
        {
            fail("the present thread", static_cast<long>(GetLastError()));
            return 0;
        }
        SetThreadPriority(bridge.threadHandle, THREAD_PRIORITY_ABOVE_NORMAL);
        Con_DPrintf("d3dbridge: presenting from a present thread\n");
    }
    EnterCriticalSection(&bridge.lock);
    while (bridge.submitted - bridge.done >= kJobs - 1)
    {
        SleepConditionVariableCS(&bridge.changed, &bridge.lock, INFINITE);
    }
    Job& job  = bridge.jobs[(bridge.submitted + 1) % kJobs];
    job.count = q_min(count, kMaxImages);
    for (int i = 0; i < job.count; i++)
    {
        job.images[i] = images[i];
    }
    job.interval = interval;
    job.spacing  = spacing;
    job.began    = began;
    job.ready    = markReady(); // (the caller handed the images over: unlockForD3D)
    if (!job.ready)
    {
        LeaveCriticalSection(&bridge.lock);
        return 0;
    }
    if (bridge.aheadEvent)
    {
        bridge.ready->SetEventOnCompletion(job.ready, bridge.aheadEvent);
    }
    job.id = ++bridge.submitted;
    WakeAllConditionVariable(&bridge.changed);
    const bool threadFailed = bridge.threadFailed;
    LeaveCriticalSection(&bridge.lock);
    if (threadFailed)
    {
        fail("Present (the present thread)", 0);
    }
    return job.id;
}

bool drawImage(Shared& target, const Image& image)
{
    ID3D12GraphicsCommandList* const list = target.d3d && makePainter() ? record(bridge.main) : nullptr;
    if (!list)
    {
        return false;
    }
    auto* const texture = static_cast<ID3D12Resource*>(target.d3d);
    change(list, texture, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_RENDER_TARGET);
    drawInto(bridge.main, texture, image);
    change(list, texture, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COMMON);
    return execute(bridge.main);
}

void waitJob(unsigned job)
{
    if (!bridge.threadHandle)
    {
        return;
    }
    const double started = now();
    EnterCriticalSection(&bridge.lock);
    while (static_cast<int>(bridge.done - job) < 0)
    {
        SleepConditionVariableCS(&bridge.changed, &bridge.lock, 1000);
    }
    LeaveCriticalSection(&bridge.lock);
    bridge.held += now() - started;
}

double heldSeconds()
{
    return bridge.held;
}

long long cpuClockOffset()
{
    long long gpu = 0;
    long long cpu = 0;
    if (!device() || !clocks(gpu, cpu))
    {
        return 0;
    }
    return static_cast<long long>(static_cast<double>(cpu) * bridge.qpcPeriod * 1e9) - gpu;
}

// (Also once the bridge has failed: its last work may still be on the GPU.)
void idle()
{
    waitJob(bridge.submitted);
    if (!gpuDone(bridge.failed ? 1000 : 5000) && !bridge.failed)
    {
        fail("the GPU didn't finish its work", 0);
    }
}

bool letGo()
{
    if (!bridge.failed || !bridge.swap)
    {
        return false;
    }
    // splitfix: the swapchain holds the window: with the bridge failed (the device removed) nothing GL presents showed
    // (his frozen splitscreen game, its sound and menus going on). The present thread ended, the swapchain and the
    // window's image released: GL's own present shows the frames again (the bridge stays failed: Reflex and DLSS off).
    const double started = now();
    if (bridge.threadHandle)
    {
        EnterCriticalSection(&bridge.lock);
        bridge.threadQuit = true;
        WakeAllConditionVariable(&bridge.changed);
        LeaveCriticalSection(&bridge.lock);
        if (WaitForSingleObject(bridge.threadHandle, 2000) != WAIT_OBJECT_0)
        {
            return false; // (still in a Present: the next frame tries again)
        }
        CloseHandle(bridge.threadHandle);
        bridge.threadHandle = nullptr;
    }
    // d3dfail: both queues' work finished first: the swapchain released with presents still queued held the main
    // thread ~5.2 s (the picture still for 5 s after the failure, before and after the new window); flushed: ~10 ms.
    // (A removed device's fences complete at once. A GPU still busy is asked again for the next frames; then what it
    // may use is kept, not freed.)
    if (!gpuDone(2000) && ++bridge.letGoTries < 4)
    {
        return false;
    }
    const double joined = now();
    freeShared(bridge.image);
    closeSlot();
    if (bridge.unfinished)
    {
        bridge.swap = nullptr;
    }
    release(bridge.swap);
    bridge.letGone        = true;
    const double released = now();
    // d3dfail: a window that held a flip swapchain keeps its last flipped image on screen: GL's SwapBuffers into it
    // never showed (his frozen picture after Debug > Splitscreen: Fail the Direct3D 12 Present, 2026-12-04, flat, split
    // and single alike). GL's context moves to a new window (same size, place, fullscreen state); the old one goes.
    bridge.hwnd           = nullptr;
    bridge.windowReplaced = VID_ReplaceWindow() != 0;
    if (bridge.windowReplaced)
    {
        imgui::windowReplaced();
    }
    const double done = now();
    Con_Printf(
        "d3dbridge: the window's Direct3D 12 present let go after \"%s\": GL presents %s (%.0f ms: the thread and queues "
        "%.0f, the swapchain %.0f, the window %.0f), %d textures kept\n",
        bridge.why,
        bridge.windowReplaced ? "into a new window" : "into the old window (no new window: it may stay frozen)",
        (done - started) * 1000.0,
        (joined - started) * 1000.0,
        (released - joined) * 1000.0,
        (done - released) * 1000.0,
        bridge.kept);
    return true;
}

bool letGone()
{
    return bridge.letGone;
}

bool windowReplaced()
{
    return bridge.windowReplaced;
}

void failForTest()
{
    if (running())
    {
        fail("a failure for the test (vr_split_hotplug_test)", 0);
    }
}

// vr_d3dbridge_fail's kinds (d3dfail_test.sh): a Signals' name: those signals fail from now on ("idle" and the bridge
// with them); "late" / "latepresent" <ms>: the work / present queue stands still that long. False: no such kind.
bool failForTest(const char* kind, int ms)
{
    constexpr const char* const names[] = {"", "main", "present", "ready", "shared", "idle", "all"};
    for (LONG i = 1; i < static_cast<LONG>(za::getArraySize(names)); i++)
    {
        if (strcmp(kind, names[i]) == 0)
        {
            InterlockedExchange(&bridge.failing, i);
            if (i == static_cast<LONG>(Signals::Idle))
            {
                failForTest();
            }
            return true;
        }
    }
    const bool present = strcmp(kind, "latepresent") == 0;
    if ((!present && strcmp(kind, "late") != 0) || bridge.late ||
        FAILED(bridge.dev->CreateFence(0, D3D12_FENCE_FLAG_NONE, __uuidof(ID3D12Fence), reinterpret_cast<void**>(&bridge.late))))
    {
        return false;
    }
    (present ? bridge.presentQueue : bridge.queue)->Wait(bridge.late, 1);
    za::Thread{[ms, fence = bridge.late]
    {
        Sleep(static_cast<DWORD>(ms));
        fence->Signal(1);
    }}.detach();
    return true;
}

// vr_d3dbridge_fencetest: a wait that runs out, its value reached after it, then a wait for the next value: that one
// must last until its own value is there.
void testFenceWait()
{
    Recorder r;
    bool     ranOut = false, waited = false;
    double   took = 0.0;
    if (SUCCEEDED(
            bridge.dev->CreateFence(0, D3D12_FENCE_FLAG_NONE, __uuidof(ID3D12Fence), reinterpret_cast<void**>(&r.fence))))
    {
        r.event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        ranOut  = !waitValue(r, 1, 30);
        r.fence->Signal(1);
        za::Thread   late{[fence = r.fence]
        {
            Sleep(60);
            fence->Signal(2);
        }};
        const double start = now();
        waited             = waitValue(r, 2, 2000);
        took               = (now() - start) * 1000.0;
        late.join();
    }
    freeRecorder(r);
    testkit::Tally t;
    (void)t.check(ranOut && waited && took > 30.0,
                  "vr_d3dbridge_fencetest",
                  va("ran out %d, the second wait saw its value %d, after %.0f ms", ranOut ? 1 : 0, waited ? 1 : 0, took));
    t.verdict("vr_d3dbridge_fencetest");
}

void setHdr(bool on)
{
    bridge.hdrWanted = on;
}

bool hdr()
{
    return running() && bridge.hdr;
}

void* nativeWindow()
{
    return windowHandle();
}

void windowSize(int& w, int& h)
{
    w = bridge.w;
    h = bridge.h;
}

PresentStats presentStats()
{
    PresentStats s;
    if (!bridge.threadHandle)
    {
        return s;
    }
    EnterCriticalSection(&bridge.lock);
    const Times t = bridge.times;
    LeaveCriticalSection(&bridge.lock);
    const unsigned n     = q_min(t.n, static_cast<unsigned>(kTimes));
    const unsigned first = t.n - n;
    double         sum = 0.0, sum2 = 0.0, g2r = 0.0, r2g = 0.0;
    int            gaps = 0, nG2r = 0, nR2g = 0;
    for (unsigned i = first; i < t.n; i++)
    {
        const bool gen = t.generated[i % kTimes];
        s.generated += gen ? 1 : 0;
        s.real += gen ? 0 : 1;
        if (i == first)
        {
            continue;
        }
        const double gap     = 1000.0 * (t.t[i % kTimes] - t.t[(i - 1) % kTimes]);
        const bool   prevGen = t.generated[(i - 1) % kTimes];
        sum += gap;
        sum2 += gap * gap;
        gaps++;
        if (prevGen && !gen)
        {
            g2r += gap;
            nG2r++;
        }
        else if (!prevGen && gen)
        {
            r2g += gap;
            nR2g++;
        }
    }
    if (gaps)
    {
        s.meanGapMs   = sum / gaps;
        s.spreadGapMs = za::sqrt(q_max(0.0, sum2 / gaps - s.meanGapMs * s.meanGapMs));
    }
    s.meanGenToRealMs = nG2r ? g2r / nG2r : 0.0;
    s.meanCallMs      = t.n ? 1000.0 * t.callSeconds / t.n : 0.0;
    s.meanRealToGenMs = nR2g ? r2g / nR2g : 0.0;
    return s;
}

void resetPresentStats()
{
    if (!bridge.threadHandle)
    {
        return;
    }
    EnterCriticalSection(&bridge.lock);
    bridge.times.n           = 0;
    bridge.times.callSeconds = 0.0;
    LeaveCriticalSection(&bridge.lock);
}

void keepGpuSpans(bool on)
{
    if (!device())
    {
        return;
    }
    EnterCriticalSection(&bridge.lock);
    if (on && !bridge.spans)
    {
        bridge.spans = new GpuSpan[kKeptSpans]; // (kept for the session: a bench asked for it)
    }
    bridge.spansIn = bridge.spansOut = 0;
    LeaveCriticalSection(&bridge.lock);
    InterlockedExchange(&bridge.keepSpans, on ? 1 : 0);
}

int takeGpuSpans(GpuSpan* out, int max)
{
    if (!bridge.spans)
    {
        return 0;
    }
    EnterCriticalSection(&bridge.lock);
    if (bridge.spansIn - bridge.spansOut > kKeptSpans)
    {
        bridge.spansOut = bridge.spansIn - kKeptSpans;
    }
    int n = 0;
    while (n < max && bridge.spansOut != bridge.spansIn)
    {
        out[n++] = bridge.spans[bridge.spansOut++ % kKeptSpans];
    }
    LeaveCriticalSection(&bridge.lock);
    return n;
}

long long gpuClockOffset()
{
    long long gpu = 0;
    long long cpu = 0;
    if (!device() || !clocks(gpu, cpu))
    {
        return 0;
    }
    // (both clocks against the CPU's counter: GL's read between two of its reads)
    LARGE_INTEGER a;
    LARGE_INTEGER b;
    GLint64       gl                                = 0;
    void(APIENTRY * getInteger64)(GLenum, GLint64*) = nullptr;
    if (!getGl(getInteger64, "glGetInteger64v"))
    {
        return 0;
    }
    glFinish();
    QueryPerformanceCounter(&a);
    getInteger64(GL_TIMESTAMP, &gl);
    QueryPerformanceCounter(&b);
    const double middle = 0.5 * static_cast<double>((a.QuadPart - cpu) + (b.QuadPart - cpu));
    return gpu + static_cast<long long>(middle * bridge.qpcPeriod * 1e9) - static_cast<long long>(gl);
}

void requestCheck()
{
    bridge.checkWanted = true;
    bridge.checked     = false;
    bridge.differing   = 0;
}

bool checked()
{
    return bridge.checked;
}

int differing()
{
    return bridge.differing;
}

unsigned presents()
{
    return static_cast<unsigned>(bridge.presents);
}

#else // not Windows: never runs

const char* probe()
{
    return "Windows only.";
}
bool start()
{
    return false;
}
bool startDevice()
{
    return false;
}
void* queue()
{
    return nullptr;
}
void* commands(Work)
{
    return nullptr;
}
bool submit()
{
    return false;
}
bool makeShared(Shared&, int, int, int, bool)
{
    return false;
}
void freeShared(Shared& s)
{
    s = Shared{};
}
bool lockForGL()
{
    return false;
}
void unlockForD3D()
{
}
bool lockForGLAfter(unsigned)
{
    return false;
}
bool running()
{
    return false;
}
const char* failure()
{
    return nullptr;
}
void* device()
{
    return nullptr;
}
bool present(int)
{
    return false;
}
unsigned presentFrames(const Image*, int, int, double, double)
{
    return 0;
}
bool drawImage(Shared&, const Image&)
{
    return false;
}
void waitJob(unsigned)
{
}
void idle()
{
}
bool letGo()
{
    return false;
}
bool letGone()
{
    return false;
}
bool windowReplaced()
{
    return false;
}
void failForTest()
{
}
void windowSize(int& w, int& h)
{
    w = h = 0;
}
void setHdr(bool)
{
}
bool hdr()
{
    return false;
}
void* nativeWindow()
{
    return nullptr;
}
PresentStats presentStats()
{
    return {};
}
void resetPresentStats()
{
}
void keepGpuSpans(bool)
{
}
int takeGpuSpans(GpuSpan*, int)
{
    return 0;
}
double heldSeconds()
{
    return 0.0;
}

long long cpuClockOffset()
{
    return 0;
}

long long gpuClockOffset()
{
    return 0;
}
void requestCheck()
{
}
bool checked()
{
    return false;
}
int differing()
{
    return 0;
}
unsigned presents()
{
    return 0;
}

#endif

void registerCommands()
{
    Cmd_AddCommand("vr_d3dbridge_check",
                   []
    {
        // d3dfail: the state line (d3dfail_test.sh reads it before and after vr_d3dbridge_fail)
        Con_Printf("d3dbridge_check: frame %d, %.1f s, running %d, let go %d, new window %d, reflex %d, dlss %d, fg %dx\n",
                   host_framecount,
                   Sys_DoubleTime(),
                   running() ? 1 : 0,
                   letGone() ? 1 : 0,
                   windowReplaced() ? 1 : 0,
                   reflex::active() ? 1 : 0,
                   dlss::active() ? 1 : 0,
                   dlssfg::multiplier());
        if (!running())
        {
            Con_Printf("d3dbridge_check: not running (%s)\n",
                       failure() ? failure()
                       : probe() ? probe()
                                 : "not started");
#ifdef QVR_D3DBRIDGE
            Con_Printf("d3dbridge_check: %d textures kept\n", bridge.kept);
#endif
            return;
        }
        requestCheck();
    });
    // vr_d3dbridge_fail (splitfix; the Debug menu): the window's Direct3D 12 present failed as by a removed device:
    // it lets the window go and GL presents it (the picture must keep moving; Reflex, DLSS and frame generation off)
    Cmd_AddCommand("vr_d3dbridge_fail",
                   []
    {
        if (!running())
        {
            Con_Printf("d3dbridge_fail: not running (%s)\n", failure() ? failure() : "not started");
            return;
        }
#ifdef QVR_D3DBRIDGE
        if (Cmd_Argc() > 1)
        {
            if (!failForTest(Cmd_Argv(1), Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 7000))
            {
                Con_Printf("vr_d3dbridge_fail [main|present|ready|shared|idle|all] or late|latepresent <ms>\n");
            }
            return;
        }
#endif
        failForTest();
    });
#ifdef QVR_D3DBRIDGE
    Cmd_AddCommand("vr_d3dbridge_fencetest",
                   []
    {
        if (device())
        {
            testFenceWait();
        }
    });
    // vr_d3dbridge_resize <w> <h> (tests): the window resized as a player's drag would (run.sh's -width/-height lock
    // vid_width): the swapchain's buffers and the shared texture made again at the next present
    Cmd_AddCommand("vr_d3dbridge_resize",
                   []
    {
        if (Cmd_Argc() > 2)
        {
            SDL_SetWindowSize(static_cast<SDL_Window*>(VID_GetWindow()), atoi(Cmd_Argv(1)), atoi(Cmd_Argv(2)));
        }
    });
#endif
}

} // namespace qvr::d3dbridge
