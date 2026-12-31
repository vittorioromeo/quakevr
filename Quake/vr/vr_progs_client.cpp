#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "client.h"
#include "console.h"
#include "vr_seat.hpp"
#include "vr_api_proto.h"
#include "gl_model.h"
#include "vr_clientworld.hpp"
#include "vr_clientprefs.hpp"
#include "vr_display_notice.hpp"
#include "vr_brushlight.hpp"
#include "vr_brushes.hpp"
#include "vr_water.hpp"
#include "vr_permdecals.hpp"
#include "vr_drips.hpp"
#include "vr_savefx.hpp"
#include "vr_rigstudio.hpp"
#include "vr_motion.hpp"
#include "vr_audio_loops.hpp"
#include "vr_weaponstudio.hpp"
#include "vr_api_fs.h"
#include "vr_api_content.h"
#include "vr_api_client.h"
#include "vr_svstatus.hpp"
#include "vr_gear_net.hpp"
#include "Zancle/Base/Strcmp.hpp"
namespace qvr::clientworld
{
namespace
{
void beforeSpawn()
{
    weaponstudio::beforeLoad();
    rigstudio::beforeLoad();
}

void readVisuals(const char* text)
{
    permdecals::readSaveLines(text);
    drips::readSaveLines(text);
    savefx::readSaveLines(text);
}

void saveVisuals(const char** decals, const char** wet, const char** fx)
{
    *decals = VR_SaveDecalLines();
    *wet    = VR_SaveWetLines();
    *fx     = VR_SaveFxLines();
}

void restoreVisuals()
{
    for (const auto& gear : gearNet::table)
        if (gear.state.restoreField)
            gear.state.restoreField();
    drips::onLoadGame();
    savefx::onLoadGame();
}
void clearClients()
{
    // Every seat's client (splitscreen), each in its own scope: the other seats' were reset after the free, reading the
    // freed world through their cl.worldmodel (the crash of 2026-12-12 at a changelevel: archive/ROUND28.md, "splitcrash").
    // A seat that has had no world since the last clear has nothing of it to forget (an unused seat's client is made too).
    const int current = CL_SeatIndex();
    for (int s = 0; s < qvr::seat::maxSeats; ++s)
    {
        if (!CL_SeatNetIfMade(s))
        {
            continue;
        }
        const qvr::seat::Scope in(s);
        if (s == current || cl.worldmodel || cl_entities)
        {
            VR_OnClientClearState();
        }
    }
}
void compareModels(const char* const* names, int models, bool verbose, const char* summary)
{
    int clientWrong = -1; // (no client)
    if (cls.state == ca_connected && cls.signon == SIGNONS)
    {
        clientWrong = 0;
        for (int i = 1; i <= models; i++)
        {
            const qmodel_t* m = cl.model_precache[i];
            if (!m || ZA_STRCMP(m->name, names[i]) != 0)
            {
                clientWrong++;
                if (verbose)
                {
                    Con_Printf("  model %d: server %s, client %s\n", i, names[i], m ? m->name : "(none)");
                }
            }
        }
    }
    Con_Printf("%s; client: %d wrong\n", summary, clientWrong);
}
void finishLighting()
{
    brushes::syncLayouts();
    brushlight::sync();
}
} // namespace

void attachLocalView()
{
    attach({rigstudio::serverFrame,
            motion::serverFrame,
            VR_ClientReliableStats,
            audio::reportLoops,
            clientprefs::joined,
            finishLighting,
            water::finishLoads,
            clearClients,
            beforeSpawn,
            rigstudio::beforeSave,
            rigstudio::afterLoad,
            savefx::capturePlayer,
            readVisuals,
            restoreVisuals,
            saveVisuals,
            SCR_CenterPrint,
            compareModels});
}
} // namespace qvr::clientworld

extern "C" void VR_ShowLoadNotice()
{
    const char* text = qvr::svstatus::local().active ? qvr::clientworld::takeLoadNotice() : nullptr;
    if (!text)
        text = VR_GameDataMissingNotice();
    if (!text)
        text = VR_AndroidDataNotice();
    if (text)
        SCR_CenterPrint(text);
}

namespace
{
// Fresh starts include seats that played earlier and still own gear.
template <typename F>
void forEachGearSeat(F fn)
{
    for (int i = 0; i < CL_SeatCount(); i++)
    {
        auto& owner = qvr::seat::at(i);
        bool  worn  = false;
        for (const auto& gear : qvr::gearNet::table)
            worn |= owner.parts[static_cast<int>(gear.owner)] != nullptr;
        if (i == 0 || (qvr::seat::netIfMade(i) && (qvr::seat::plays(i) || worn)))
        {
            const qvr::seat::Scope scope{owner};
            fn();
        }
    }
}
} // namespace

extern "C" void VR_SaveEquipment(int levelChange)
{
    const auto save = [levelChange]
    {
        for (const auto& gear : qvr::gearNet::table)
            if (gear.state.saveField)
                gear.state.saveField(levelChange != 0);
    };
    if (levelChange)
        forEachGearSeat(save);
    else
        save();
}

extern "C" void VR_OnFreshStart()
{
    forEachGearSeat([]
    {
        for (const auto& gear : qvr::gearNet::table)
            gear.state.reset();
    });
}
