#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
    // Mounted game's 256 RGB triples, also used to build models without a video device.
    void                 VR_LoadBasePalette(void);
    const unsigned char* VR_BasePalette(void);
#ifdef __cplusplus
}
#endif
