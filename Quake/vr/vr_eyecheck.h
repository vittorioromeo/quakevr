// vr_eyecheck.h -- the eye check's C side (vr_eyecheck.cpp).
#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

    // GL_Init, the limits read: the way that gave this chip and app version a picture, if one is remembered.
    void VR_EyeCheckStart(const char* renderer, const char* version);
    // A pass of the frame begins (its name) or ends (null): the GL errors since the last call, said with the pass they
    // came from. Only while the check looks.
    void VR_EyeCheckPass(const char* name);
    // Every GL error waiting, said with `where` (each pair once a run, a few in all).
    void VR_GLErrorsSay(const char* where);
    // VR_ClientInit: vr_eyecheck, vr_eyecheck_test.
    void VR_EyeCheckInit(void);

#ifdef __cplusplus
}
#endif
