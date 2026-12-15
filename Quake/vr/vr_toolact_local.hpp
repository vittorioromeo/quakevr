#pragma once
#include "vr_toolact.hpp"
namespace qvr::toolact
{
Result submitFrom(const Action& a, bool host);
bool   deliver(const Action& a, void (*handler)(const Action&), bool network);
void   forwardRequest(const char* text);
} // namespace qvr::toolact
