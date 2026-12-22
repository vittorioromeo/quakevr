#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "progs_private.h"
#include "server.h"
#include "vr_limits.hpp"
namespace qvr::limits
{
namespace
{
int precacheCount(const char* const* list, int max)
{
    int n = 1; // 0 is none
    while (n < max && list[n])
    {
        n++;
    }
    return n;
}

} // namespace
ServerUsage serverUsage()
{
    ServerUsage out;
    if (sv.active)
    {
        out.active     = true;
        const auto& vm = sv.qcvm;
        out.edicts     = vm.num_edicts;
        out.maxEdicts  = vm.max_edicts;
        out.models     = precacheCount(sv.model_precache, MAX_MODELS);
        out.sounds     = precacheCount(sv.sound_precache, MAX_SOUNDS);
        for (const char* s : sv.lightstyles)
            out.styles += s && s[0];
        out.buffers    = sv.num_signon_buffers;
        out.maxBuffers = MAX_SIGNON_BUFFERS;
        if (vm.progs)
        {
            out.hasProgs   = true;
            out.strings    = QCVM_PRIVATE(&vm)->numknownstrings;
            out.maxStrings = QCVM_PRIVATE(&vm)->maxknownstrings;
            out.fields     = vm.progs->entityfields;
            out.globals    = vm.progs->numglobals;
        }
    }
    return out;
}
} // namespace qvr::limits
