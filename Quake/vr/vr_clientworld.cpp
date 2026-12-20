#include "vr_clientworld.hpp"
#include "vr_local_sink.hpp"
#include "vr_load_notice.hpp"
#include "vr_process.hpp"
#include "common.h"
namespace
{
qvr::seat::LocalSink<qvr::clientworld::Hooks> localWorld;

} // namespace
void qvr::clientworld::loadError(const char* text)
{
    if (const auto* view = localWorld.get())
        view->notice(text);
}

const qvr::clientworld::Hooks* qvr::clientworld::local()
{
    return localWorld.get();
}

void qvr::clientworld::attach(const Hooks& hooks)
{
    localWorld.attach(hooks);
}

void qvr::clientworld::joined(int localSeat, int slot)
{
    if (const auto* view = localWorld.get())
        view->joined(localSeat, slot);
}


namespace
{
qvr::mem::Process<qvr::clientworld::LoadNotices> pending;
}
qvr::clientworld::LoadNotices& qvr::clientworld::notices()
{
    return pending;
}
const char* qvr::clientworld::takeLoadNotice()
{
    za::String& notice = !pending.savedGame.empty() ? pending.savedGame : pending.gameCode;
    if (notice.empty())
        return nullptr;
    const char* text = va("%s", notice.cStr());
    notice.clear();
    return text;
}
