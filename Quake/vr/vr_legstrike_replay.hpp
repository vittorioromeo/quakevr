#pragma once

#include "vr_legstrike.hpp"

namespace qvr::legstrike
{

struct Cooldown // seconds after a strike
{
    float kick{}, sweep{};
};

// Prints a table and "vr_slime_replay: N passed, M failed" (a check a take, as recorded).
void replay(const char* path, const Settings& settings, const Cooldown& cooldown);

} // namespace qvr::legstrike
