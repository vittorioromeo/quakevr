#pragma once

#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server-only header included by client code"
#endif

namespace qvr::toolgun
{
// sysaudit2: client slot `slot` left the server (VR_ClientReset): what his physgun held let go of (else a prop he held
// stayed pinned in the air, and a ragdoll on his spring).
void clientDropped(int slot);
} // namespace qvr::toolgun
