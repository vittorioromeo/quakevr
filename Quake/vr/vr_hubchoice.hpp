#pragma once

#include "vr_api_content.h"
#include "vr_svstatus.hpp"
#include "cvars/vr_cvars_misc_a.hpp"

namespace qvr::hubmark
{
// Local server's selection for the buttons, replicated stat and listen-host display. -1 outside the hub.
[[nodiscard]] inline int chosenHere()
{
    const auto status = svstatus::local();
    return status.active && status.onMap(VR_HubMap()) ? static_cast<int>(vr_activestartpaknameidx.value) : -1;
}
} // namespace qvr::hubmark
