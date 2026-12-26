/* qvr_dlss_abi.h -- the engine's interface to the optional DLSS module, qvr_dlss.dll (docs/vr-port/TEMPORAL.md 9a.3, 9a.7,
 * 9b).
 *
 * The module is only our own source (Quake/vr/dlss/qvr_dlss_module.cpp, MIT; since dlssgpl no NVIDIA SDK at build time:
 * it loads the driver's NGX core at run time, TEMPORAL.md 3.3b; Quake/vr/vr.cmake, qvr_dlss): the engine
 * never links NVIDIA's code, and runs without the module. The module finds NVIDIA's nvngx_dlss.dll (and nvngx_dlssg.dll for frame
 * generation) next to the exe (never shipped by us: the RTX SDK licence, TEMPORAL.md section 12 question 9). The engine
 * loads the module with LoadLibrary and asks it for this table (QvrDlssGetApi). Both sides use the same C ABI.
 * Version 5 passes Vulkan devices, command buffers and views directly. */

#ifndef QVR_DLSS_ABI_H
#define QVR_DLSS_ABI_H

#define QVR_DLSS_ABI_VERSION 5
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

/* Vulkan handles on 64-bit Windows. The engine owns the device, command
   buffer, all image storage and transitions into and out of evaluation. */
typedef struct QvrDlssDevice
{
    void *instance, *physical, *device;
    void *instanceProcAddr, *deviceProcAddr;
} QvrDlssDevice;

typedef struct QvrDlssImage
{
    void *view, *image;
    unsigned int aspect, mip, levels, layer, layers, format, width, height;
} QvrDlssImage;
typedef struct QvrDlssEval
{
    void *commandList;  /* VkCommandBuffer */
    QvrDlssImage color, depth, motion, mask, output;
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

/* The matrices and motion use the images' row order. The first row is
   at positive clip Y. Hardware depth is in the range [0,1]. */
typedef struct QvrDlssFgEval
{
    void *commandList;
    QvrDlssImage backbuffer, hudless, depth, motion, output;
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
    /* Returns 0 on success and otherwise supplies a reason for the menu. */
    int (*init)(const QvrDlssDevice *device, const wchar_t *dllDir, char *why, int whyLen);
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
