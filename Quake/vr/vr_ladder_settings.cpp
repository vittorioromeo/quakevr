// Shared by the preview, the spawn request and server-side validation.
#include "vr_ladder_pose.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::ladders
{
[[nodiscard]] Params clamped(Params p)
{
    p.length  = za::clamp(p.length, 32.f, 1024.f);
    p.width   = za::clamp(p.width, 8.f, 96.f);
    p.spacing = za::clamp(p.spacing, 12.f, 40.f);
    p.rail    = za::clamp(p.rail, 1.f, 8.f);
    p.rung    = za::clamp(p.rung, 1.f, 6.f);
    return p;
}

bool isClass(const char* classname)
{
    return classname && !ZA_STRCMP(classname, className);
}

Params fromCvars()
{
    Params p;
    p.length  = vr_ladder_spawn_length.value;
    p.width   = vr_ladder_spawn_width.value;
    p.spacing = vr_ladder_spawn_spacing.value;
    p.rail    = vr_ladder_spawn_rail.value;
    p.rung    = vr_ladder_spawn_rung.value;
    p.metal   = vr_ladder_spawn_metal.value != 0.f;
    return clamped(p);
}

void toNumbers(const Params& p, float* out)
{
    out[0] = p.length;
    out[1] = p.width;
    out[2] = p.spacing;
    out[3] = p.rail;
    out[4] = p.rung;
    out[5] = p.metal ? 1.f : 0.f;
}

Params fromNumbers(const float* in)
{
    Params p;
    p.length  = in[0];
    p.width   = in[1];
    p.spacing = in[2];
    p.rail    = in[3];
    p.rung    = in[4];
    p.metal   = in[5] != 0.f;
    return clamped(p);
}

int rungCount(const Params& p)
{
    int n = 0;
    while (rungHeight(p, n + 1) <= p.length - 0.5f * p.rung - 1.f)
    {
        n++;
    }
    return n;
}

} // namespace qvr::ladders
