#pragma once
struct cvar_s;
namespace qvr::notectx
{
void testRun(const char* scenario);
void settingChanged(cvar_s* var, const char* value);
} // namespace qvr::notectx
