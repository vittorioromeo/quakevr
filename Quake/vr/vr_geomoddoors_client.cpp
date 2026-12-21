#include "stdlib.h"
#include "string.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "client.h"
#include "gl_model.h"
#include "vr_testkit.hpp"
#include "vr_brush_view.hpp"
#include "vr_geomoddoors_frac.hpp"
#include "vr_geomoddoors.hpp"
namespace qvr::geomoddoors
{
namespace
{
// vr_geomod_doors_cl <model> | models: this client's entities drawing brush model <model> ("*5") in the last message:
// where (the multiplayer test's: a remote client sees the door's body move and the door itself gone).
QVR_DEBUG_CMD void doorsClient_f()
{
    if (Cmd_Argc() < 2 || cls.state != ca_connected || !cl_entities)
    {
        Con_Printf("vr_geomod_doors_cl <model>: connected\n");
        return;
    }
    const char* name  = Cmd_Argv(1);
    int         drawn = 0;
    if (!strcmp(name, "models"))
    {
        // vr_geomod_doors_cl models: how far this client's list of the server's models goes, and the gaps in it
        int last = 0, held = 0;
        for (int i = 1; i < MAX_MODELS; i++)
        {
            last = brushview::modelName(i) ? i : last;
            held += brushview::modelName(i) ? 1 : 0;
        }
        Con_Printf("geomoddoors_cl: models=%d missing=%d\n", last, last - held);
        return;
    }
    for (int i = 1; i < cl.num_entities; i++)
    {
        const entity_t& e = cl_entities[i];
        frac::Recipe    r; // (geomoddoors2: "*1" counts the pieces of door *1 too)
        if (!e.model || e.msgtime != cl.mtime[0] ||
            (strcmp(e.model->name, name) != 0 &&
             !(name[0] == '*' && frac::parse(e.model->name, r) && r.sub == atoi(name + 1))))
        {
            continue;
        }
        drawn++;
        Con_Printf("geomoddoors_cl: %s on entity %d at %.1f %.1f %.1f angles %.1f %.1f %.1f\n",
                   e.model->name,
                   i,
                   e.origin[0],
                   e.origin[1],
                   e.origin[2],
                   e.angles[0],
                   e.angles[1],
                   e.angles[2]);
    }
    Con_Printf("geomoddoors_cl: %s drawn by %d entities\n", name, drawn);
}

} // namespace
void registerClientCommands()
{
    Cmd_AddCommand("vr_geomod_doors_cl", doorsClient_f);
}
} // namespace qvr::geomoddoors
