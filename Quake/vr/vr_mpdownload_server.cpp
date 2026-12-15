#include "common.h"
#include "server.h"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_fs.h"
#include "vr_api_content.h"
#include "vr_active_package.hpp"
#include "vr_protocol.hpp"
using namespace qvr;

extern "C" void VR_MpWritePackage(struct sizebuf_s* msg)
{
    if (!(sv.protocolflags & PRFL_QUAKEVR))
    {
        return;
    }
    // (mpcampaign) the campaign first: a client switching to it may mount the package after
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_CAMPAIGN);
    MSG_WriteString(msg, VR_QuakeVRMounted() ? VR_CampaignFolder(VR_ActiveCampaign()) : "");
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_PACKAGE);
    MSG_WriteString(msg, mapinstall::active().cStr());
}
