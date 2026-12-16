// Borrowed for the duration of one server dispatch. No implicit current player:
// player-specific work receives its client or edict separately.
#pragma once

#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server-only header included by client code"
#endif

struct qmodel_s;
struct sizebuf_s;
extern "C" void VR_BroadcastClear();
extern "C" void VR_BroadcastWritten(sizebuf_s*);
namespace qc
{
void VR_WallTorch_Think();
void VR_Debris_Frame();
void VR_Crates_Frame();
} // namespace qc

namespace qvr
{
class ServerCtx final
{
    friend void ::qc::VR_WallTorch_Think();
    friend void ::qc::VR_Debris_Frame();
    friend void ::qc::VR_Crates_Frame();
    friend void ::VR_BroadcastClear();
    friend void ::VR_BroadcastWritten(sizebuf_s*);

    ServerCtx();

public:
    ServerCtx(const ServerCtx&)            = delete;
    ServerCtx& operator=(const ServerCtx&) = delete;

    qmodel_s* const   world;
    const char* const mapName;
    const double      time;
};
} // namespace qvr
