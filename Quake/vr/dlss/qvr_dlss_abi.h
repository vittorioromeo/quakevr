/* qvr_dlss_abi.h -- the engine's interface to the optional DLSS module, qvr_dlss.dll (docs/vr-port/TEMPORAL.md 9a.3, 9a.7,
 * 9b).
 *
 * The module is only our own source (Quake/vr/dlss/qvr_dlss_module.cpp, MIT; since dlssgpl no NVIDIA SDK at build time:
 * it loads the driver's NGX core at run time, TEMPORAL.md 3.3b; Quake/vr/vr.cmake, qvr_dlss): the engine
 * never links NVIDIA's code, and runs without the module. The module finds NVIDIA's nvngx_dlss.dll (and nvngx_dlssg.dll for frame
 * generation) next to the exe (never shipped by us: the RTX SDK licence, TEMPORAL.md section 12 question 9). The engine
 * loads the module with LoadLibrary and asks it for this table (QvrDlssGetApi). A plain C interface: the two sides may
 * be built apart. Version 2 (dlssfg, 2026-12-01): Direct3D 12 (the D3D12 bridge), and frame generation. Version 3
 * (splitdlss, 2026-12-01): QvrDlssEval.view, a feature (and its history) per splitscreen seat's view. Version 4
 * (flathdr2, 2026-12-10): QvrDlssFgEval.hdr, frame generation on HDR output's scRGB images. */

#ifndef QVR_DLSS_ABI_H
#define QVR_DLSS_ABI_H

#define QVR_DLSS_ABI_VERSION 4
#define QVR_DLSS_MAX_VIEWS 4 /* QvrDlssEval.view's range: splitscreen's seats (MAX_SPLITSEATS) */

#ifdef __cplusplus
extern "C" {
#endif

/* DLSS modes (vr_flat_dlss_mode) */
enum
{
    QVR_DLSS_DLAA = 0,
    QVR_DLSS_QUALITY = 1,
    QVR_DLSS_BALANCED = 2,
    QVR_DLSS_PERFORMANCE = 3,
    QVR_DLSS_ULTRA_PERFORMANCE = 4
};

/* Every resource is an ID3D12Resource* in D3D12_RESOURCE_STATE_COMMON (made with ALLOW_SIMULTANEOUS_ACCESS); the module
   records its barriers on the command list and leaves them in COMMON. */
typedef struct QvrDlssEval
{
    void *commandList;  /* ID3D12GraphicsCommandList*, open (the engine executes it) */
    void *color;        /* the scene, linear, renderWidth x renderHeight from the corner */
    void *depth;        /* R32_FLOAT: the hardware depth */
    void *motion;       /* R16G16_FLOAT: uv one frame ago minus uv now (scaled by mvScale to render pixels) */
    void *mask;         /* R8_UNORM: bias towards the current colour (translucency, particles); may be NULL */
    void *output;       /* the result, outputWidth x outputHeight (made with ALLOW_UNORDERED_ACCESS) */
    int renderWidth, renderHeight;
    int outputWidth, outputHeight;
    float jitterX, jitterY; /* the sample's offset in render pixels */
    float mvScaleX, mvScaleY;
    int reset;          /* no history: a cut */
    int mode;           /* QVR_DLSS_* */
    int hdr;            /* the colour is linear HDR (floats), else LDR */
    int depthInverted;  /* reversed Z: 1 near, 0 far */
    int view;           /* 0 .. QVR_DLSS_MAX_VIEWS - 1: the view's own feature and history (a splitscreen seat's tile) */
} QvrDlssEval;

/* One generated frame (DLSS Frame Generation, NGX's DLSS-G). The images are the window's, in the rows' memory order
   (GL's: bottom-up), as are depth and motion; the matrices are row-major for row vectors (GL's column-major arrays as
   they are), already in D3D's clip conventions (y towards the first row, z 0..1). */
typedef struct QvrDlssFgEval
{
    void *commandList;  /* ID3D12GraphicsCommandList*, open */
    void *backbuffer;   /* the finished frame (R8G8B8A8_UNORM), width x height */
    void *hudless;      /* the same before the HUD and menus (may be NULL) */
    void *depth;        /* as QvrDlssEval's, renderWidth x renderHeight */
    void *motion;
    void *output;       /* the generated frame (ALLOW_UNORDERED_ACCESS), as the backbuffer */
    int width, height;
    int renderWidth, renderHeight;
    int count;          /* frames generated between two real ones (1: 2x .. 3: 4x) */
    int index;          /* this one, 1 .. count */
    int reset;
    int depthInverted;
    float mvScaleX, mvScaleY;
    float jitterX, jitterY;
    float viewToClip[16], clipToView[16], clipToPrevClip[16], prevClipToClip[16];
    float pos[3], up[3], right[3], fwd[3];
    float nearPlane, farPlane, fovY, aspect;
    int hdr;            /* the images are R16G16B16A16_FLOAT, scRGB (linear, 1.0 = 80 nits: flat HDR output), else
                           R8G8B8A8_UNORM (version 4) */
} QvrDlssFgEval;

typedef struct QvrDlssApi
{
    int version; /* QVR_DLSS_ABI_VERSION */
    /* NGX started on the device (an ID3D12Device*), nvngx_dlss.dll searched first in `dllDir`; 0 when DLSS runs, else
       nonzero and `why` a line for the menu. */
    int (*init)(void *device, const wchar_t *dllDir, char *why, int whyLen);
    /* The render size DLSS wants for an output size and mode (NGX's optimal settings); 0 ok. */
    int (*renderSize)(int outputWidth, int outputHeight, int mode, int *renderWidth, int *renderHeight);
    /* One frame of a view: its feature made (again) for these sizes, mode and flags, then evaluated; 0 ok, else `why`. */
    int (*evaluate)(const QvrDlssEval *eval, char *why, int whyLen);
    /* The features released and NGX shut down (the device is the engine's). */
    void (*shutdown)(void);
    /* Frame generation here (after init): 0 and *maxCount the most frames it makes between two real ones (1: 2x only),
       else nonzero and `why` (not an RTX 40 card or newer, nvngx_dlssg.dll missing, the driver too old). */
    int (*fgAvailable)(int *maxCount, char *why, int whyLen);
    /* One generated frame (the feature made again for a new size); 0 ok, else `why`. */
    int (*fgEvaluate)(const QvrDlssFgEval *eval, char *why, int whyLen);
} QvrDlssApi;

typedef const QvrDlssApi *(*QvrDlssGetApiFn)(void);

#ifdef __cplusplus
}
#endif

#endif /* QVR_DLSS_ABI_H */
