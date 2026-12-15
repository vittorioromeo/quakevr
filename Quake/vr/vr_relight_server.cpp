#include "vr_relight_hosted.hpp"
#include "common.h"
#include "cmd.h"
#include "server.h"
#include "gl_model.h"
#include "Zancle/Base/Strcmp.hpp"
namespace qvr::relight
{
bool loadedEntities(za::String& out)
{
    if (!sv.active || !sv.worldmodel || !sv.worldmodel->entities)
        return false;
    out = sv.worldmodel->entities;
    return true;
}
bool saveForReload()
{
    if (!sv.active || sv.nomonsters || svs.maxclients != 1 || !svs.clients)
        return false;
    const auto& c = *svs.clients;
    if (c.active && (!c.edict || c.edict->v.health <= 0))
        return false;
    sv.lastsave[0] = 0;
    Cmd_ExecuteString("save \"autosave/relight\" 0", src_command);
    return !ZA_STRCMP(sv.lastsave, "autosave/relight.sav");
}
} // namespace qvr::relight
