#pragma once

// The D3D12 bridge (docs/vr-port/TEMPORAL.md 9b.2; it replaced 9a.2's D3D11 one, dlssfg 2026-12-01): a Direct3D 12 device
// on the GL context's NVIDIA GPU, sharing textures with GL through GL_EXT_memory_object_win32 (committed resources made
// shared, imported by their NT handles) and ordering the two through GL_EXT_semaphore_win32 (one shared D3D12 fence),
// and a DXGI flip-model swapchain on the game's window. While it presents, GL draws the frame as always (its window back
// buffer, never swapped), which is blitted into a shared texture, copied into the swapchain's back buffer and presented.
// NVIDIA Reflex needs this (NVAPI's sleep mode and markers take the device that presents: vr_reflex.cpp); DLSS and its
// Frame Generation run on its device (vr_dlss.cpp, vr_dlssfg.cpp). Frame generation presents from a present thread
// (presentFrames) so the generated and real frames go out evenly spaced. Windows only; elsewhere it never starts. Once
// started it runs to the end of the session (a window that had a flip swapchain is not handed back to GL's own present).
namespace qvr::d3dbridge
{

// The cheap checks, without starting anything (GL context current): nullptr when the bridge can run as far as they go,
// else the reason: not an NVIDIA graphics card, no GL_EXT_memory_object_win32 / GL_EXT_semaphore_win32
// (vr_nvidia_force_unavailable 1, 2 force these).
[[nodiscard]] const char* probe();

// Starts the bridge on the window (GL context current, the main thread); false when it can't (failure() says why).
[[nodiscard]] bool        start();
[[nodiscard]] bool        running();
[[nodiscard]] const char* failure(); // the last start's or present's failure (nullptr: none)

// The device alone, without the swapchain (DLSS: the window keeps GL's present unless Reflex is on); false when it
// can't (failure() says why).
[[nodiscard]] bool startDevice();
// The ID3D12Device and its direct queue (nullptr while not started).
[[nodiscard]] void* device();
[[nodiscard]] void* queue();

// What a command list does (its GPU time: GpuSpan, and Tracy's Direct3D 12 lanes)
enum class Work
{
    Dlss,
    FrameGen,
    PresentGenerated, // a generated frame into the swapchain
    PresentReal,
    Count
};

// The main thread's command list, open (an ID3D12GraphicsCommandList*; nullptr: failed), and its submission.
[[nodiscard]] void* commands(Work work = Work::Dlss);
[[nodiscard]] bool  submit();

// A texture both APIs use: the ID3D12Resource (ALLOW_SIMULTANEOUS_ACCESS: it is always in COMMON between command
// lists), the GL texture name over the same memory, its memory object.
struct Shared
{
    void*    d3d    = nullptr;
    unsigned gl     = 0;
    unsigned memory = 0;
    void*    handle = nullptr; // (the NT handle GL imported: kept open while GL uses the memory)
    int      w      = 0;
    int      h      = 0;
};
// (s freed first; `uav`: D3D may write it as an unordered-access view; false: failed, printed)
[[nodiscard]] bool makeShared(Shared& s, int w, int h, int dxgiFormat, bool uav = false);
void               freeShared(Shared& s);
// The hand-overs: lockForGL before GL touches shared textures (GL's commands wait for D3D's submitted so far),
// unlockForD3D after (D3D's queue waits for GL's so far). Neither waits for the GPU, but each GL semaphore call waits
// for NVIDIA's threaded GL driver to catch up with the main thread (dlsscpu, ROUND28); lockForGL with no D3D work
// submitted since the last one costs nothing.
[[nodiscard]] bool lockForGL();
void               unlockForD3D();
// lockForGL for the images of a presentFrames job (waited for first): nothing to do when GL's last wait already covers
// the job and everything submitted on the work queue (the rule: the job is two frames old).
[[nodiscard]] bool lockForGLAfter(unsigned job);

// The window's GL back buffer copied into the swapchain and presented, `interval` the vsync interval (0: none, tearing
// allowed when the system has it). False when not running or it failed (the caller presents through GL instead).
[[nodiscard]] bool present(int interval);

// An image to present, from window-sized shared textures (ID3D12Resource*). `upright`: `real` as it is, copied. Else
// its rows are GL's (bottom first) and it is drawn the right way up, its colours times `gain` (dlss/qvr_present.hlsl);
// with `generated` that frame, under the pixels where `real` differs from `hudless` (the real frame's HUD).
struct Image
{
    void* real      = nullptr;
    void* hudless   = nullptr;
    void* generated = nullptr;
    float gain      = 1.f;
    bool  upright   = false;
};

// Frame generation's present (the present thread, started on the first call): `images` presented in order, the first at
// once and each next `spacing` seconds after the previous one, all behind the work queue's submissions so far. Returns
// the job's number; a texture of a job may be written again once jobDone(number) and lockForGLAfter(number).
// `began`: when the frame began (Sys_DoubleTime), for the bench's lag.
[[nodiscard]] unsigned presentFrames(const Image* images, int count, int interval, double spacing, double began = 0.0);
// The same drawing into a shared texture of the swapchain's format (the tests' look at what is presented).
[[nodiscard]] bool drawImage(Shared& target, const Image& image);
[[nodiscard]] bool jobDone(unsigned job);
void               waitJob(unsigned job);
[[nodiscard]] bool threadRunning();
// Every job presented and the GPU idle (before shared textures are freed).
void idle();
// splitfix: the bridge failed while its swapchain held the window (the device removed): the present thread ended and
// the swapchain released and (d3dfail) GL moved to a new window (the old one, having held a flip swapchain, never
// showed GL's frames again), so GL's own present shows the frames again. True when it let go now.
bool               letGo();
[[nodiscard]] bool letGone();        // it has (since the session's start)
[[nodiscard]] bool windowReplaced(); // d3dfail: and GL presents into a new window
void               failForTest();    // vr_split_hotplug_test: the bridge failed as by a removed device (its letGo then)
// The window's size the bridge presents at (resized at the next present when the window changed).
void windowSize(int& w, int& h);

// flathdr (vr_flathdr.cpp): the swapchain and the window's image in scRGB (R16G16B16A16_FLOAT, linear Rec.709) or SDR
// (R8G8B8A8_UNORM), as wanted; set before start() or between presents (the next present makes its buffers again). In
// scRGB a present doesn't blit GL's back buffer: flathdr::drawForPresent writes the image. hdr(): presenting scRGB now.
void               setHdr(bool on);
[[nodiscard]] bool hdr();
// The game window's native handle (an HWND; nullptr off Windows).
[[nodiscard]] void* nativeWindow();

// The presents' timings (the present thread's; the tests and the Debug readout): since the last reset, frames presented
// by kind, and the mean and spread of the gaps between presents (ms).
struct PresentStats
{
    unsigned real            = 0;
    unsigned generated       = 0;
    double   meanGapMs       = 0.0;
    double   spreadGapMs     = 0.0; // standard deviation
    double   meanGenToRealMs = 0.0; // a generated frame to the real one after it
    double   meanRealToGenMs = 0.0;
    double   meanCallMs      = 0.0; // the present thread's time in a present (the copy's recording and Present)
};
[[nodiscard]] PresentStats presentStats();
void                       resetPresentStats();

// The command lists' times on the GPU, kept while keepGpuSpans is on (vr_dlssfg_bench): taken by the main thread,
// oldest first of each queue. Nanoseconds on Direct3D's GPU clock; gpuClockOffset() is that clock less GL_TIMESTAMP's.
struct GpuSpan
{
    Work      work   = Work::Dlss;
    long long begin  = 0;
    long long end    = 0;
    double    began  = 0.0; // a presented image's frame began (presentFrames)
    double    called = 0.0; // ... and its Present returned (Sys_DoubleTime's clock)
};
void                    keepGpuSpans(bool on);
[[nodiscard]] int       takeGpuSpans(GpuSpan* out, int max);
[[nodiscard]] long long gpuClockOffset();
// A moment of Sys_DoubleTime's clock, less the GPU clock's (ns): taken once, good for the seconds of a bench.
[[nodiscard]] long long cpuClockOffset();
// The main thread's time spent waiting for jobs so far (s).
[[nodiscard]] double heldSeconds();

// The next present compares the D3D image it presents with GL's window back buffer (vr_d3dbridge_check, the tests):
// checked() true once done, differing() the pixels that differ (0: the same image).
void               requestCheck();
[[nodiscard]] bool checked();
[[nodiscard]] int  differing();

// Presents so far (every image presented, generated ones too).
[[nodiscard]] unsigned presents();

void registerCommands();

} // namespace qvr::d3dbridge
