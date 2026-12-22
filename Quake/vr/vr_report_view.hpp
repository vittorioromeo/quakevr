#pragma once
#include "Zancle/String/String.hpp"

namespace qvr::runlogs
{
// Optional hooks needed before VR_ServerInit, including a standalone -bugreport.
struct ReportView
{
    void (*appendXR)(za::String& summary, bool lastRun);
    void (*saved)(const char* path);
};
void attachReportView(ReportView view);
} // namespace qvr::runlogs
