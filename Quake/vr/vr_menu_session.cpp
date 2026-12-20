// Bound once during host initialization. Never retain a client slot or VM pointer.
#include "vr_menu_server.hpp"
#include "vr_run_choices.hpp"
#include "vr_local_sink.hpp"
#include "vr_game_settings.h"
#include "cvar_type.h"
namespace qvr::menuserver
{
namespace
{
seat::LocalSink<Queries> menuQueries;
}
void bind(const Queries& value)
{
    menuQueries.attach(value);
}
const Queries& local()
{
    return *menuQueries.get();
}
} // namespace qvr::menuserver
bool qvr::menuserver::deathmatchGame()
{
    return deathmatch.value != 0.f;
}

namespace qvr::runsetup
{
namespace
{
seat::LocalSink<LocalRun>   localRun;
seat::LocalSink<bool (*)()> localPanel;
} // namespace
void bindPanel(bool (*shown)())
{
    localPanel.attach(shown);
}
bool panelShown()
{
    const auto* const shown = localPanel.get();
    return shown && (*shown)();
}
void bind(const LocalRun& value)
{
    localRun.attach(value);
}
const LocalRun& session()
{
    return *localRun.get();
}
} // namespace qvr::runsetup
