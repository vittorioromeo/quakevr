// RenderDoc and the OpenXR worker own the graphics context. Shared platform code never imports WGL.
#include "vr_platform.h"
#ifdef _WIN32
    #include "q_windows.h"
#endif
namespace qvr::plat
{
#ifdef _WIN32
void* glCurrentContext()
{
    return wglGetCurrentContext();
}

bool glMakeCurrent(void* dc, void* context)
{
    return wglMakeCurrent(static_cast<HDC>(dc), static_cast<HGLRC>(context)) != FALSE;
}

#else
void* glCurrentContext()
{
    return nullptr;
}

bool glMakeCurrent(void*, void*)
{
    return false;
}

#endif
} // namespace qvr::plat
