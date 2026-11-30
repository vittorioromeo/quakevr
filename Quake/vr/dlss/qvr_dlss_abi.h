/* qvr_dlss_abi.h -- the engine's interface to the optional DLSS module, qvr_dlss.dll (docs/vr-port/TEMPORAL.md 9a.3, 9a.7).
 *
 * The module is our own source (Quake/vr/dlss/qvr_dlss_module.cpp, MIT) built against NVIDIA's DLSS SDK only when the
 * SDK is on the build machine (DLSS_SDK_DIR; Windows/VisualStudio/qvr_dlss.vcxproj): the engine never links NVIDIA's
 * code, and runs without the module. The module finds NVIDIA's nvngx_dlss.dll next to the exe (never shipped by us:
 * the RTX SDK licence, TEMPORAL.md section 12 question 9). The engine loads the module with LoadLibrary and asks it for
 * this table (QvrDlssGetApi). A plain C interface: the two sides may be built apart. */

#ifndef QVR_DLSS_ABI_H
#define QVR_DLSS_ABI_H

#define QVR_DLSS_ABI_VERSION 1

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

typedef struct QvrDlssEval
{
    void *context;      /* ID3D11DeviceContext* (the immediate one) */
    void *color;        /* ID3D11Resource*: the scene, linear, renderWidth x renderHeight from the corner */
    void *depth;        /* R32_FLOAT: the hardware depth */
    void *motion;       /* R16G16_FLOAT: uv one frame ago minus uv now (scaled by mvScale to render pixels) */
    void *mask;         /* R8_UNORM: bias towards the current colour (translucency, particles); may be NULL */
    void *output;       /* the result, outputWidth x outputHeight (needs D3D11_BIND_UNORDERED_ACCESS) */
    int renderWidth, renderHeight;
    int outputWidth, outputHeight;
    float jitterX, jitterY; /* the sample's offset in render pixels */
    float mvScaleX, mvScaleY;
    int reset;          /* no history: a cut */
    int mode;           /* QVR_DLSS_* */
    int hdr;            /* the colour is linear HDR (floats), else LDR */
    int depthInverted;  /* reversed Z: 1 near, 0 far */
} QvrDlssEval;

typedef struct QvrDlssApi
{
    int version; /* QVR_DLSS_ABI_VERSION */
    /* NGX started on the device (an ID3D11Device*), nvngx_dlss.dll searched first in `dllDir`; 0 when DLSS runs, else
       nonzero and `why` a line for the menu. */
    int (*init)(void *device, const wchar_t *dllDir, char *why, int whyLen);
    /* The render size DLSS wants for an output size and mode (NGX's optimal settings); 0 ok. */
    int (*renderSize)(int outputWidth, int outputHeight, int mode, int *renderWidth, int *renderHeight);
    /* One frame: the feature made (again) for these sizes, mode and flags, then evaluated; 0 ok, else `why`. */
    int (*evaluate)(const QvrDlssEval *eval, char *why, int whyLen);
    /* The feature released and NGX shut down (the device is the engine's). */
    void (*shutdown)(void);
} QvrDlssApi;

typedef const QvrDlssApi *(*QvrDlssGetApiFn)(void);

#ifdef __cplusplus
}
#endif

#endif /* QVR_DLSS_ABI_H */
