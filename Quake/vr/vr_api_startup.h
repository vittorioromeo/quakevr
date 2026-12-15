#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
    void VR_QCCpp_Init(void);
    int  VR_AllowLatePrecache(void); // nonzero if precaches are allowed after map load
#ifdef __cplusplus
}
#endif
