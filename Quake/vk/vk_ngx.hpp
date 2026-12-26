// The optional Windows DLSS module sees only the views in an evaluation.
#pragma once
#include "qvk.h"
#include "vr/dlss/qvr_dlss_abi.h"

namespace qvr::ngx
{
[[nodiscard]] const char* unavailable();
[[nodiscard]] QvrDlssDevice device();
[[nodiscard]] bool evaluate(const QvrDlssApi& api, QvrDlssEval& params, qvk_cmd* cmd,
                            qvk_image color, qvk_image depth, qvk_image motion, qvk_image mask,
                            qvk_image output, char* why, int len);
[[nodiscard]] bool generate(const QvrDlssApi& api, QvrDlssFgEval& params, qvk_cmd* cmd,
                            qvk_image color, qvk_image hudless, qvk_image depth, qvk_image motion,
                            qvk_image output, char* why, int len);
}
