// vr_eyecheck.h -- the eye check's C side (vr_eyecheck.cpp).
#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

    // VID_Init, the device open: the way that gave this chip and app version a picture, if one is remembered.
    void VR_EyeCheckStart(const char* renderer, const char* version);
    // Nothing any more (gl_null.c): the files that aren't ported yet name OpenGL's passes and errors.
    void VR_EyeCheckPass(const char* name);
    void VR_GLErrorsSay(const char* where);
    // VR_ClientInit: vr_eyecheck, vr_eyecheck_test.
    void VR_EyeCheckInit(void);

#ifdef __cplusplus
}
#endif
