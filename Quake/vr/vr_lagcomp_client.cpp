#include "vr_lagcomp.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_netsnap_client.hpp"
#include "vr_client.hpp"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "console.h"
#include "cmd.h"
#include "Zancle/Math/Clamp.hpp"
namespace qvr::lagcomp
{
namespace
{
// "vr_mp_punch <entity>": on a remote server, a test punch (vr_lagcomp_punch): a fist's 32-unit line ending 8 units
// into entity's middle as drawn now, from your eyes' side.
void punchAt_f()
{
    if (Cmd_Argc() != 2 || cls.state != ca_connected || cls.signon != SIGNONS)
    {
        Con_Printf("vr_mp_punch <entity>: a test punch at it as drawn (the server reports what it met, lag compensated)\n");
        return;
    }
    const auto ctx = seat::currentCtx({});
    const int  ent = Q_atoi(Cmd_Argv(1));
    if (ent <= 0 || ent >= ctx.client().num_entities || ctx.viewEntity() <= 0 ||
        ctx.viewEntity() >= ctx.client().num_entities || !ctx.entities())
    {
        return;
    }
    const float* me = ctx.entities()[ctx.viewEntity()].origin;
    const float* at = ctx.entities()[ent].origin;
    vec3_t       dir{at[0] - me[0], at[1] - me[1], 0.f};
    VectorNormalize(dir);
    const vec3_t mid{at[0], at[1], at[2] + 8.f};
    const double back = netsnap::interpActive() ? za::clamp(ctx.client().mtime[0] - netsnap::interpTime(), 0.0, 1.0) : 0.0;
    char      text[200];
    const int n = q_snprintf(text,
                             sizeof(text),
                             "vr_lagcomp_punch %.2f %.2f %.2f %.2f %.2f %.2f %.4f %.4f",
                             mid[0] - dir[0] * 24.f,
                             mid[1] - dir[1] * 24.f,
                             mid[2],
                             mid[0] + dir[0] * 8.f,
                             mid[1] + dir[1] * 8.f,
                             mid[2],
                             ctx.client().mtime[0],
                             back);
    if (n > 0 && n < static_cast<int>(sizeof(text)) && client::roomForCommand(n))
    {
        MSG_WriteByte(&cls.message, clc_stringcmd);
        MSG_WriteString(&cls.message, text);
        Con_Printf("mp_punch: ent=%d at=%.1f %.1f %.1f\n", ent, at[0], at[1], at[2]);
    }
}

// "vr_mp_shoot <entity>": on a remote server, a test shot (vr_lagcomp_shot) from your eyes at entity's middle as drawn now.
void shoot_f()
{
    if (Cmd_Argc() != 2 || cls.state != ca_connected || cls.signon != SIGNONS)
    {
        Con_Printf("vr_mp_shoot <entity>: a test shot at it as drawn (the server reports what it hit, lag compensated)\n");
        return;
    }
    const auto ctx = seat::currentCtx({});
    const int  ent = Q_atoi(Cmd_Argv(1));
    if (ent <= 0 || ent >= ctx.client().num_entities || ctx.viewEntity() <= 0 ||
        ctx.viewEntity() >= ctx.client().num_entities || !ctx.entities())
    {
        return;
    }
    const float* me = ctx.entities()[ctx.viewEntity()].origin;
    const float* at = ctx.entities()[ent].origin;
    vec3_t       from{me[0], me[1], me[2] + 22.f}, dir{at[0] - from[0], at[1] - from[1], at[2] - from[2]};
    VectorNormalize(dir);
    const double back = netsnap::interpActive() ? za::clamp(ctx.client().mtime[0] - netsnap::interpTime(), 0.0, 1.0) : 0.0;
    char      text[200];
    const int n = q_snprintf(text,
                             sizeof(text),
                             "vr_lagcomp_shot %.2f %.2f %.2f %.2f %.2f %.2f %.4f %.4f %d %.2f %.2f %.2f",
                             from[0],
                             from[1],
                             from[2],
                             from[0] + dir[0] * 2048.f,
                             from[1] + dir[1] * 2048.f,
                             from[2] + dir[2] * 2048.f,
                             ctx.client().mtime[0],
                             back,
                             ent,
                             at[0],
                             at[1],
                             at[2]);
    if (n > 0 && n < static_cast<int>(sizeof(text)) && client::roomForCommand(n))
    {
        MSG_WriteByte(&cls.message, clc_stringcmd);
        MSG_WriteString(&cls.message, text);
        Con_Printf("mp_shoot: ent=%d at=%.1f %.1f %.1f\n", ent, at[0], at[1], at[2]);
    }
}

} // namespace
void initClient()
{
    Cmd_AddCommand("vr_mp_shoot", shoot_f);
    Cmd_AddCommand("vr_mp_punch", punchAt_f);
}
} // namespace qvr::lagcomp
