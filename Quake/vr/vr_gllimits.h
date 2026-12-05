// vr_gllimits.h -- the driver's shader storage limits, and the optional features that need more than it offers
// (ssbo16, 2026-12-05: an Intel Iris Plus, 16 storage bindings, refused the alias shader's bindings 16 and 17).
#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

// The storage buffer bindings of the alias shader's optional masks (vr_glsl_alias.h: keep them in step).
// The hot barrels' triangles (vr_barrelmask.cpp): free in the alias programs (the TAA stats' in a compute pass).
#define QVR_SSBO_BINDING_BARRELMASK 15
// The armed humanoids' recolours (vr_humlook.cpp): the world's DecalGrid's in its own (bound again before it draws).
#define QVR_SSBO_BINDING_HUMMASK 4

    // The features the limits can turn off (VR_GLFeatureOn).
    enum
    {
        QVR_GLFEAT_BARRELMASK, // QVR_NO_SSBO_BARRELMASK: barrels glow whole
        QVR_GLFEAT_HUMMASK,    // QVR_NO_SSBO_HUMMASK: no recolours
        QVR_GLFEAT_COUNT
    };

    // GL_Init, after GL_CheckExtensions: the limits read ("-gllimits <bindings> <blocks per stage>" lowers them, a test
    // of a smaller GPU), the features that would not fit turned off, each said in the console and gl_startup.log.
    void VR_GLLimitsDecide(void);
    // Whether a feature fits (1 before VR_GLLimitsDecide).
    int VR_GLFeatureOn(int feature);
    // The shaders' defines for the features turned off ("" when none): GL_ShaderStrings adds them to every stage.
    const char* VR_GLLimitDefines(void);

#ifdef __cplusplus
}
#endif
