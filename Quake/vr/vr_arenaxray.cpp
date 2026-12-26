// vr_arenaxray.cpp -- see vr_arenaxray.hpp.

#include "vr_arenaxray.hpp"
#include "q_types.h"

#include "vr_api_content.h"
#include "vr_api_render.h"
#include "cvars/vr_cvars_arena.hpp"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "r_passes.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_protocol.hpp"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::arenaxray
{
namespace
{
// The outline's colour (the alias shader's coded glow: 16 levels a channel, r + 16g + 256b) -- a hot red-orange, the
// colour of a threat, apart from the loot beams' hues and the player's own -- and its strength (0..2): a pulse round
// `strength`, faded in over `fadeIn` units past the distance so a foe crossing it does not pop.
constexpr float colourCode = 15.f + 16.f * 4.f + 256.f * 2.f;
constexpr float strength   = 1.55f;
constexpr float pulse      = 0.25f;
constexpr float pulseHz    = 0.8f;
constexpr float fadeIn     = 96.f;
constexpr int   maxShown   = 64; // the foes outlined in one view at most (a wave's last few: a handful)

za::Vector<unsigned char> marked; // the client's: per entity, marked by the server
int                       numMarked = 0;
entity_t*                 shown[maxShown];           // this view's outlined foes (VR_ArenaXray_Draw)
int                       lastLog[3] = {-1, -1, -1}; // the developer line's last numbers: marked, in the view, outlined

[[nodiscard]] bool markedOn(int num)
{
    return num >= 0 && num < static_cast<int>(marked.size()) && marked[static_cast<za::SizeT>(num)] != 0;
}
} // namespace

void parseEvent()
{
    const int           num = MSG_ReadShort();
    const unsigned char on  = MSG_ReadByte() != 0 ? 1 : 0;
    if (num < 0)
    {
        marked.clear();
        numMarked = 0;
        return;
    }
    if (num >= static_cast<int>(marked.size()))
    {
        marked.resize(static_cast<za::SizeT>(num + 1), 0);
    }
    unsigned char& m = marked[static_cast<za::SizeT>(num)];
    numMarked += on - m;
    m = on;
}

} // namespace qvr::arenaxray


// R_DrawAliasModel_Real's outline pass: the glow a marked foe is drawn with (the alias shader's coded rim, a power-up
// glow's code: -2 - 2 x colour - strength), pulsing, faded in past the distance.
extern "C" float VR_ArenaXrayGlow(const entity_t* e)
{
    using namespace qvr;
    using namespace qvr::arenaxray;
    vec3_t delta;
    VectorSubtract(e->origin, r_refdef.vieworg, delta);
    const float past = VectorLength(delta) - CLAMP(0.f, vr_arena_xray_distance.value, 100000.f);
    const float in   = vr_arena_xray_distance.value > 0.f ? za::clamp(past / fadeIn, 0.f, 1.f) : 1.f;
    const float s    = in * (strength + pulse * za::sin(static_cast<float>(cl.time) * pulseHz * 6.2831853f));
    return -2.f - 2.f * colourCode - za::clamp(s, 0.f, 1.95f);
}

// R_RenderScene, after the scene's translucent draws: each marked foe this view has, farther from its eyes than the
// distance, drawn again as its outline through whatever stands in front of it.
extern "C" void VR_ArenaXray_Draw(qvk_cmd* c, const r_view_t*)
{
    using namespace qvr;
    using namespace qvr::arenaxray;
    int n      = 0;
    int inView = 0;
    if (vr_arena_xray.value != 0.f && numMarked > 0 && cls.state == ca_connected && cl_entities)
    {
        const float dist = CLAMP(0.f, vr_arena_xray_distance.value, 100000.f);
        for (int i = 0; i < cl_numvisedicts && n < maxShown; i++)
        {
            entity_t* e = cl_visedicts[i];
            if (!e || !e->model || e->model->type != mod_alias || e < cl_entities || e >= cl_entities + cl_max_edicts ||
                !markedOn(static_cast<int>(e - cl_entities)))
            {
                continue;
            }
            inView++;
            vec3_t delta;
            VectorSubtract(e->origin, r_refdef.vieworg, delta);
            if (VectorLength(delta) > dist)
            {
                shown[n++] = e;
            }
        }
        if (n > 0)
        {
            qvk_label_begin(c, "arena xray");
            R_DrawAliasModels_Xray(shown, n);
            qvk_label_end(c);
        }
    }
    if (vr_arena_xray_shown.value != static_cast<float>(n))
    {
        Cvar_SetROM(vr_arena_xray_shown.name, va("%d", n)); // (read-only to the console)
    }
    if (numMarked != lastLog[0] || inView != lastLog[1] || n != lastLog[2]) // (developer: what changed, once)
    {
        lastLog[0] = numMarked;
        lastLog[1] = inView;
        lastLog[2] = n;
        Con_DPrintf("arena xray: %d marked, %d of them drawn in this view, %d outlined\n", numMarked, inView, n);
    }
}
