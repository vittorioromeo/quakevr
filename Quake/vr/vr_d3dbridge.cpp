// vr_d3dbridge.cpp -- the D3D11 bridge: a D3D11 device and DXGI flip swapchain beside GL (vr_d3dbridge.hpp,
// docs/vr-port/TEMPORAL.md 9a.2).

#include "vr_d3dbridge.hpp"

#if defined(_WIN32) && !defined(__ANDROID__)
#include "q_windows.h"
#include <d3d11.h>
#include <dxgi1_5.h>
#include "SDL_syswm.h"
#define QVR_D3DBRIDGE 1
#endif

#include "q_defs.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "vid.h"
#include "q_gl.h"
#include "console.h"
#include "glquake.h"
#include "cvars/vr_cvars_misc_n.hpp"
#include "Zancle/Container/Vector.hpp"

#include <string.h>
#include <stdlib.h>

namespace qvr::d3dbridge
{

#ifdef QVR_D3DBRIDGE

namespace
{

// WGL_NV_DX_interop2
using DXOpenDeviceFn = HANDLE(WINAPI*)(void* dxDevice);
using DXRegisterObjectFn = HANDLE(WINAPI*)(HANDLE device, void* dxObject, GLuint name, GLenum type, GLenum access);
using DXUnregisterObjectFn = BOOL(WINAPI*)(HANDLE device, HANDLE object);
using DXLockObjectsFn = BOOL(WINAPI*)(HANDLE device, GLint count, HANDLE* objects);
using GetExtensionsStringFn = const char*(WINAPI*)(HDC dc);
constexpr GLenum kAccessWriteDiscard = 0x0002; // WGL_ACCESS_WRITE_DISCARD_NV
constexpr GLenum kAccessReadWrite = 0x0001;    // WGL_ACCESS_READ_WRITE_NV
constexpr UINT kNvidiaVendor = 0x10DE;

struct Interop
{
    DXOpenDeviceFn open = nullptr;
    DXRegisterObjectFn registerObject = nullptr;
    DXUnregisterObjectFn unregisterObject = nullptr;
    DXLockObjectsFn lock = nullptr;
    DXLockObjectsFn unlock = nullptr;
};

struct Bridge
{
    bool probed = false;
    const char* probeWhy = nullptr;
    bool tried = false;
    bool failed = false;
    char why[192] = {};
    Interop wgl;
    HWND hwnd = nullptr;
    ID3D11Device* dev = nullptr;
    ID3D11DeviceContext* ctx = nullptr;
    IDXGISwapChain1* swap = nullptr; // (null until something presents through it: Reflex)
    IDXGIFactory2* factory2 = nullptr;
    bool tearing = false;
    bool swapTried = false;
    HANDLE interop = nullptr;
    ID3D11Texture2D* tex = nullptr; // the window's image, shared with GL
    HANDLE texObject = nullptr;
    GLuint glTex = 0;
    GLuint fbo = 0;
    int w = 0;
    int h = 0;
    unsigned presents = 0;
    bool checkWanted = false;
    bool checked = false;
    int differing = 0;
};
Bridge bridge; // seat-shared: the one window's D3D11 device and swapchain

void fail(const char* what, long code)
{
    bridge.failed = true;
    if(code)
    {
        q_snprintf(bridge.why, sizeof(bridge.why), "Couldn't present through Direct3D 11: %s (0x%08lX).", what,
            static_cast<unsigned long>(code));
    }
    else
    {
        q_snprintf(bridge.why, sizeof(bridge.why), "Couldn't present through Direct3D 11: %s.", what);
    }
    Con_Printf("d3dbridge: %s\n", bridge.why);
}

template <typename T>
void release(T*& p)
{
    if(p)
    {
        p->Release();
        p = nullptr;
    }
}

[[nodiscard]] HWND windowHandle()
{
    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    if(SDL_GetWindowWMInfo(static_cast<SDL_Window*>(VID_GetWindow()), &info) != SDL_TRUE)
    {
        return nullptr;
    }
    return info.info.win.window;
}

[[nodiscard]] bool loadInterop()
{
    bridge.wgl.open = reinterpret_cast<DXOpenDeviceFn>(wglGetProcAddress("wglDXOpenDeviceNV"));
    bridge.wgl.registerObject = reinterpret_cast<DXRegisterObjectFn>(wglGetProcAddress("wglDXRegisterObjectNV"));
    bridge.wgl.unregisterObject = reinterpret_cast<DXUnregisterObjectFn>(wglGetProcAddress("wglDXUnregisterObjectNV"));
    bridge.wgl.lock = reinterpret_cast<DXLockObjectsFn>(wglGetProcAddress("wglDXLockObjectsNV"));
    bridge.wgl.unlock = reinterpret_cast<DXLockObjectsFn>(wglGetProcAddress("wglDXUnlockObjectsNV"));
    return bridge.wgl.open && bridge.wgl.registerObject && bridge.wgl.unregisterObject && bridge.wgl.lock &&
           bridge.wgl.unlock;
}

[[nodiscard]] bool hasInteropExtension()
{
    const auto getExtensions =
        reinterpret_cast<GetExtensionsStringFn>(wglGetProcAddress("wglGetExtensionsStringARB"));
    const char* exts = getExtensions ? getExtensions(wglGetCurrentDC()) : nullptr;
    return exts && strstr(exts, "WGL_NV_DX_interop2") && loadInterop();
}

// The window's image texture at w x h, registered with GL and attached to the blit's framebuffer.
[[nodiscard]] bool makeTarget(int w, int h)
{
    if(bridge.texObject)
    {
        bridge.wgl.unregisterObject(bridge.interop, bridge.texObject);
        bridge.texObject = nullptr;
    }
    release(bridge.tex);

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = static_cast<UINT>(w);
    desc.Height = static_cast<UINT>(h);
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    HRESULT hr = bridge.dev->CreateTexture2D(&desc, nullptr, &bridge.tex);
    if(FAILED(hr))
    {
        fail("CreateTexture2D", hr);
        return false;
    }
    if(!bridge.glTex)
    {
        glGenTextures(1, &bridge.glTex);
    }
    bridge.texObject =
        bridge.wgl.registerObject(bridge.interop, bridge.tex, bridge.glTex, GL_TEXTURE_2D, kAccessWriteDiscard);
    if(!bridge.texObject)
    {
        fail("wglDXRegisterObjectNV", static_cast<long>(GetLastError()));
        return false;
    }
    if(!bridge.fbo)
    {
        GL_GenFramebuffersFunc(1, &bridge.fbo);
    }
    bridge.wgl.lock(bridge.interop, 1, &bridge.texObject);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, bridge.fbo);
    GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, bridge.glTex, 0);
    const GLenum status = GL_CheckFramebufferStatusFunc(GL_FRAMEBUFFER);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
    bridge.wgl.unlock(bridge.interop, 1, &bridge.texObject);
    if(status != GL_FRAMEBUFFER_COMPLETE)
    {
        fail("the shared texture's framebuffer is incomplete", static_cast<long>(status));
        return false;
    }
    bridge.w = w;
    bridge.h = h;
    return true;
}

[[nodiscard]] bool createDevice()
{
    using CreateFactoryFn = HRESULT(WINAPI*)(REFIID, void**);
    HMODULE dxgi = LoadLibraryA("dxgi.dll");
    HMODULE d3d11 = LoadLibraryA("d3d11.dll");
    const auto createFactory =
        dxgi ? reinterpret_cast<CreateFactoryFn>(GetProcAddress(dxgi, "CreateDXGIFactory1")) : nullptr;
    const auto createDevice =
        d3d11 ? reinterpret_cast<PFN_D3D11_CREATE_DEVICE>(GetProcAddress(d3d11, "D3D11CreateDevice")) : nullptr;
    if(!createFactory || !createDevice)
    {
        fail("dxgi.dll or d3d11.dll missing", 0);
        return false;
    }
    IDXGIFactory1* factory = nullptr;
    HRESULT hr = createFactory(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(&factory));
    if(FAILED(hr))
    {
        fail("CreateDXGIFactory1", hr);
        return false;
    }
    IDXGIAdapter1* adapter = nullptr;
    for(UINT i = 0; !adapter; i++)
    {
        IDXGIAdapter1* a = nullptr;
        if(factory->EnumAdapters1(i, &a) == DXGI_ERROR_NOT_FOUND)
        {
            break;
        }
        DXGI_ADAPTER_DESC1 desc;
        if(SUCCEEDED(a->GetDesc1(&desc)) && desc.VendorId == kNvidiaVendor && !(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE))
        {
            adapter = a;
        }
        else
        {
            a->Release();
        }
    }
    if(!adapter)
    {
        release(factory);
        fail("no NVIDIA adapter in DXGI", 0);
        return false;
    }
    const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
    hr = createDevice(adapter, D3D_DRIVER_TYPE_UNKNOWN, nullptr, 0, levels, 2, D3D11_SDK_VERSION, &bridge.dev, nullptr,
        &bridge.ctx);
    release(adapter);
    if(FAILED(hr))
    {
        release(factory);
        fail("D3D11CreateDevice", hr);
        return false;
    }

    IDXGIFactory5* factory5 = nullptr;
    if(SUCCEEDED(factory->QueryInterface(__uuidof(IDXGIFactory5), reinterpret_cast<void**>(&factory5))))
    {
        BOOL allow = FALSE;
        bridge.tearing = SUCCEEDED(factory5->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING, &allow,
                             sizeof(allow))) &&
                         allow;
        release(factory5);
    }
    hr = factory->QueryInterface(__uuidof(IDXGIFactory2), reinterpret_cast<void**>(&bridge.factory2));
    release(factory);
    if(FAILED(hr))
    {
        fail("IDXGIFactory2", hr);
        return false;
    }
    return true;
}

// The window's flip swapchain (the present path: Reflex)
[[nodiscard]] bool createSwapchain()
{
    IDXGIFactory2* factory2 = bridge.factory2;
    HRESULT hr = S_OK;
    int w = 0;
    int h = 0;
    VID_LoadingSize(&w, &h);
    DXGI_SWAP_CHAIN_DESC1 sd = {};
    sd.Width = static_cast<UINT>(q_max(w, 1));
    sd.Height = static_cast<UINT>(q_max(h, 1));
    sd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.SampleDesc.Count = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2;
    sd.Scaling = DXGI_SCALING_STRETCH;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sd.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
    sd.Flags = bridge.tearing ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0;
    hr = factory2->CreateSwapChainForHwnd(bridge.dev, bridge.hwnd, &sd, nullptr, nullptr, &bridge.swap);
    if(SUCCEEDED(hr))
    {
        factory2->MakeWindowAssociation(bridge.hwnd, DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_WINDOW_CHANGES);
    }
    if(FAILED(hr))
    {
        fail("CreateSwapChainForHwnd", hr);
        return false;
    }
    bridge.w = static_cast<int>(sd.Width);
    bridge.h = static_cast<int>(sd.Height);
    return true;
}

void teardown()
{
    if(bridge.texObject)
    {
        bridge.wgl.unregisterObject(bridge.interop, bridge.texObject);
        bridge.texObject = nullptr;
    }
    release(bridge.tex);
    release(bridge.swap);
    release(bridge.factory2);
    release(bridge.ctx);
    release(bridge.dev);
    bridge.interop = nullptr; // (its device is gone: the handle with it)
}

// The image just presented against GL's window back buffer (vr_d3dbridge_check): the D3D texture's rows run top-down,
// GL's bottom-up.
void compareImages()
{
    const int w = bridge.w;
    const int h = bridge.h;
    D3D11_TEXTURE2D_DESC desc;
    bridge.tex->GetDesc(&desc);
    desc.Usage = D3D11_USAGE_STAGING;
    desc.BindFlags = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ID3D11Texture2D* staging = nullptr;
    D3D11_MAPPED_SUBRESOURCE mapped;
    if(FAILED(bridge.dev->CreateTexture2D(&desc, nullptr, &staging)))
    {
        bridge.differing = -1;
        return;
    }
    bridge.ctx->CopyResource(staging, bridge.tex);
    if(FAILED(bridge.ctx->Map(staging, 0, D3D11_MAP_READ, 0, &mapped)))
    {
        release(staging);
        bridge.differing = -1;
        return;
    }
    za::Vector<unsigned char> gl;
    gl.resize(static_cast<size_t>(w) * static_cast<size_t>(h) * 4);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, gl.data());
    int differ = 0;
    for(int y = 0; y < h; y++)
    {
        const unsigned char* d3dRow = static_cast<const unsigned char*>(mapped.pData) + mapped.RowPitch * y;
        const unsigned char* glRow = gl.data() + static_cast<size_t>(h - 1 - y) * w * 4;
        for(int x = 0; x < w; x++)
        {
            // (alpha ignored: the window's is undefined)
            if(memcmp(d3dRow + x * 4, glRow + x * 4, 3) != 0)
            {
                differ++;
            }
        }
    }
    bridge.ctx->Unmap(staging, 0);
    release(staging);
    bridge.differing = differ;
    Con_Printf("d3dbridge_check: %dx%d, %d pixels differ\n", w, h, differ);
}

} // namespace

const char* probe()
{
    if(vr_nvidia_force_unavailable.value == 1.f)
    {
        return "Not an NVIDIA graphics card.";
    }
    if(vr_nvidia_force_unavailable.value == 2.f)
    {
        return "The graphics driver lacks WGL_NV_DX_interop2 (update the NVIDIA driver).";
    }
    if(!bridge.probed)
    {
        bridge.probed = true;
        const char* vendor = reinterpret_cast<const char*>(glGetString(GL_VENDOR));
        if(!vendor || !strstr(vendor, "NVIDIA"))
        {
            bridge.probeWhy = "Not an NVIDIA graphics card.";
        }
        else if(!hasInteropExtension())
        {
            bridge.probeWhy = "The graphics driver lacks WGL_NV_DX_interop2 (update the NVIDIA driver).";
        }
    }
    return bridge.probeWhy;
}

bool startDevice()
{
    if(bridge.dev && bridge.interop && !bridge.failed)
    {
        return true;
    }
    if(bridge.tried || probe())
    {
        return false;
    }
    bridge.tried = true;
    bridge.hwnd = windowHandle();
    if(!bridge.hwnd)
    {
        fail("no window handle", 0);
        return false;
    }
    if(!createDevice())
    {
        teardown();
        return false;
    }
    bridge.interop = bridge.wgl.open(bridge.dev);
    if(!bridge.interop)
    {
        fail("wglDXOpenDeviceNV", static_cast<long>(GetLastError()));
        teardown();
        return false;
    }
    Con_DPrintf("d3dbridge: a D3D11 device beside GL\n");
    return true;
}

bool start()
{
    if(bridge.swap && !bridge.failed)
    {
        return true;
    }
    if(!startDevice() || bridge.swapTried)
    {
        return false;
    }
    bridge.swapTried = true;
    if(!createSwapchain() || !makeTarget(bridge.w, bridge.h))
    {
        teardown();
        return false;
    }
    Con_DPrintf("d3dbridge: presenting through a DXGI flip swapchain, %dx%d%s\n", bridge.w, bridge.h,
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
    return bridge.dev && bridge.interop && !bridge.failed ? bridge.dev : nullptr;
}

void* context()
{
    return device() ? bridge.ctx : nullptr;
}

bool makeShared(Shared& s, int w, int h, int dxgiFormat)
{
    freeShared(s);
    if(!device())
    {
        return false;
    }
    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = static_cast<UINT>(w);
    desc.Height = static_cast<UINT>(h);
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = static_cast<DXGI_FORMAT>(dxgiFormat);
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    ID3D11Texture2D* tex = nullptr;
    const HRESULT hr = bridge.dev->CreateTexture2D(&desc, nullptr, &tex);
    if(FAILED(hr))
    {
        Con_Printf("d3dbridge: CreateTexture2D (format %d, %dx%d): 0x%08lX\n", dxgiFormat, w, h,
            static_cast<unsigned long>(hr));
        return false;
    }
    GLuint gl = 0;
    glGenTextures(1, &gl);
    // (read and written by both: GL writes the inputs and reads the output, D3D the other way)
    const HANDLE handle = bridge.wgl.registerObject(bridge.interop, tex, gl, GL_TEXTURE_2D, kAccessReadWrite);
    if(!handle)
    {
        Con_Printf("d3dbridge: wglDXRegisterObjectNV (format %d): %lu\n", dxgiFormat, GetLastError());
        glDeleteTextures(1, &gl);
        tex->Release();
        return false;
    }
    s.d3d = tex;
    s.gl = gl;
    s.handle = handle;
    s.w = w;
    s.h = h;
    return true;
}

void freeShared(Shared& s)
{
    if(s.handle && bridge.interop)
    {
        bridge.wgl.unregisterObject(bridge.interop, s.handle);
    }
    if(s.gl)
    {
        glDeleteTextures(1, &s.gl);
    }
    if(s.d3d)
    {
        static_cast<ID3D11Texture2D*>(s.d3d)->Release();
    }
    s = Shared{};
}

bool lockForGL(void** handles, int count)
{
    return device() && bridge.wgl.lock(bridge.interop, count, handles);
}

void unlockForD3D(void** handles, int count)
{
    if(device())
    {
        bridge.wgl.unlock(bridge.interop, count, handles);
    }
}

bool present(int interval)
{
    if(!running())
    {
        return false;
    }
    int w = 0;
    int h = 0;
    VID_LoadingSize(&w, &h);
    if(w <= 0 || h <= 0)
    {
        return false;
    }
    if(w != bridge.w || h != bridge.h)
    {
        if(bridge.texObject)
        {
            bridge.wgl.unregisterObject(bridge.interop, bridge.texObject);
            bridge.texObject = nullptr;
        }
        release(bridge.tex);
        const HRESULT hr = bridge.swap->ResizeBuffers(0, static_cast<UINT>(w), static_cast<UINT>(h),
            DXGI_FORMAT_UNKNOWN, bridge.tearing ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0);
        if(FAILED(hr))
        {
            fail("ResizeBuffers", hr);
            return false;
        }
        if(!makeTarget(w, h))
        {
            return false;
        }
    }

    // GL's window back buffer into the shared texture, upside down (GL's rows run bottom-up, D3D's top-down)
    bridge.wgl.lock(bridge.interop, 1, &bridge.texObject);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, bridge.fbo);
    GL_BlitFramebufferFunc(0, 0, w, h, 0, h, w, 0, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
    bridge.wgl.unlock(bridge.interop, 1, &bridge.texObject);

    if(bridge.checkWanted)
    {
        bridge.checkWanted = false;
        compareImages();
        bridge.checked = true;
    }

    ID3D11Texture2D* back = nullptr;
    HRESULT hr = bridge.swap->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&back));
    if(FAILED(hr))
    {
        fail("GetBuffer", hr);
        return false;
    }
    bridge.ctx->CopyResource(back, bridge.tex);
    release(back);
    const int sync = q_min(abs(interval), 4);
    hr = bridge.swap->Present(static_cast<UINT>(sync), sync == 0 && bridge.tearing ? DXGI_PRESENT_ALLOW_TEARING : 0);
    if(FAILED(hr))
    {
        fail("Present", hr);
        return false;
    }
    bridge.presents++;
    return true;
}

void requestCheck()
{
    bridge.checkWanted = true;
    bridge.checked = false;
    bridge.differing = 0;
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
    return bridge.presents;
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
void* context()
{
    return nullptr;
}
bool makeShared(Shared&, int, int, int)
{
    return false;
}
void freeShared(Shared& s)
{
    s = Shared{};
}
bool lockForGL(void**, int)
{
    return false;
}
void unlockForD3D(void**, int) {}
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
void requestCheck() {}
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
    Cmd_AddCommand("vr_d3dbridge_check", [] {
        if(!running())
        {
            Con_Printf("d3dbridge_check: not running (%s)\n", failure() ? failure() : probe() ? probe() : "not started");
            return;
        }
        requestCheck();
    });
#ifdef QVR_D3DBRIDGE
    // vr_d3dbridge_resize <w> <h> (tests): the window resized as a player's drag would (run.sh's -width/-height lock
    // vid_width): the swapchain's buffers and the shared texture made again at the next present
    Cmd_AddCommand("vr_d3dbridge_resize", [] {
        if(Cmd_Argc() > 2)
        {
            SDL_SetWindowSize(static_cast<SDL_Window*>(VID_GetWindow()), atoi(Cmd_Argv(1)), atoi(Cmd_Argv(2)));
        }
    });
#endif
}

} // namespace qvr::d3dbridge
