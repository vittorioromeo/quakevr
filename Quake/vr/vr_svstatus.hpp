#pragma once
#if defined(QVR_SHARED_TU)
    #error "Unavailable in this module"
#endif
#include "vr_host_info.hpp"
namespace qvr::svstatus
{
[[nodiscard]] Status         local();
[[nodiscard]] const Queries& queries();
} // namespace qvr::svstatus
