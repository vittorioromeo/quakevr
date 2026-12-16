#include "vr_predict_internal.hpp"
#include "vr_process.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"

namespace qvr::predict
{
namespace
{
// vr_mp_predict_tracelog <move>: every trace the moves make for that move number (the client's replays of it, the
// server's run of it), bit for bit ("mp_tracelog:"), to find where a replay leaves the server's result (B14b). 0 off.
struct TraceSelection
{
    za::U32 move{};
};
constinit mem::Process<TraceSelection> selection;
} // namespace
void initMoveTrace()
{
    Cmd_AddCommand("vr_mp_predict_tracelog",
                   []
    {
        selection.move = Cmd_Argc() > 1 ? static_cast<za::U32>(Q_atoi(Cmd_Argv(1))) : 0u;
        Con_Printf("vr_mp_predict_tracelog: %s\n", selection.move != 0 ? va("move %u", selection.move) : "off");
    });
}
void MoveTrace::select(za::U32 seq)
{
    now = selection.move != 0 && selection.move == seq;
}
void MoveTrace::logTrace(const char* what, const float* start, const float* end, const trace_t& t) const
{
    if (!now)
    {
        return;
    }
    Con_Printf("mp_tracelog: %s %s s=%.9g %.9g %.9g e=%.9g %.9g %.9g f=%.9g ep=%.9g %.9g %.9g n=%.6g %.6g %.6g ss=%d as=%d\n",
               side,
               what,
               start[0],
               start[1],
               start[2],
               end[0],
               end[1],
               end[2],
               t.fraction,
               t.endpos[0],
               t.endpos[1],
               t.endpos[2],
               t.plane.normal[0],
               t.plane.normal[1],
               t.plane.normal[2],
               t.startsolid ? 1 : 0,
               t.allsolid ? 1 : 0);
}
} // namespace qvr::predict
