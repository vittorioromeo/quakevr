#include "vr_menu_server.hpp"
// vr_menu_pages_debug.cpp -- the VR menu's Debug pages: Recording, Cheats, the ragdoll tests, Arcane Dimensions'
// monsters, Debug, its Tests and Automation. Split from vr_menu.cpp (a move); what they share is in
// vr_menu_internal.hpp.

#include "q_stdinc.h" /* (the C library its included pieces call) */
#include "vr_menu_internal.hpp"
#include "vr_poselineup.hpp"
#include "cmd.h"          // (its .inc files)
#include "common.h"       // (its .inc files)
#include "console.h"      // (its .inc files)
#include "cvar.h"         // (its .inc files)
#include "vr_animrec.hpp" // (its .inc files)
#include "vr_cheats.hpp"  // (its .inc files)
#include "vr_reflex.hpp"  // (the Profiling page's Reflex readout)
#include "vr_dlssfg.hpp"  // (... and Frame Generation's)
#include "vr_fatigue.hpp" // (its .inc files)
#include "vr_main.hpp"    // (the Recording page: vrActive)
#include "vr_mirrorcap.hpp"
#include "vr_obs.hpp"          // (its .inc files)
#include "vr_ragtest.hpp"      // (its .inc files)
#include "vr_recbutton.hpp"    // (its .inc files)
#include "vr_toolgun.hpp"      // (its .inc files)
#include "vr_tunables_api.hpp" // (its .inc files)
#include "vr_warmup.hpp"       // (its .inc files)
#include "vr_weight.hpp"       // (its .inc files)
#include "vr_armourstudio.hpp"
#include "vr_amb_flies.hpp" // (Debug > Ambient: its status lines)
#include "vr_amb_webs.hpp"
#include "vr_amb_moss.hpp"  // (Debug > Ambient > Moss: its status lines)
#include "vr_amb_fx.hpp"    // (Debug > Ambient > Embers, Steam and Drips: its status lines)
#include "vr_amb_motes.hpp" // (Debug > Ambient: the stats lines)
#include "vr_humlook.hpp"
#include "vr_cvars.hpp"
#include "vr_takes.hpp"
#include "vr_tunables.hpp"
#include "vr_soundmix.hpp"             // (vr_menu_soundmix.inc)
#include "Zancle/Container/Vector.hpp" // (its .inc pieces, included inside a namespace)
#include "Zancle/Math/MinMax.hpp"      // (vr_menu_debug_tests.inc: za::max)
#include "Zancle/Math/Clamp.hpp"       // (vr_menu_soundmix.inc)

namespace menu_detail
{

#include "vr_menu_recording.inc"
#include "vr_menu_cheats.inc"
#include "vr_menu_ragtests.inc"
#include "vr_menu_ad_monsters.inc"
#include "vr_menu_debug.inc"
#include "vr_menu_debug_tests.inc"
#include "vr_menu_tunables.inc"
#include "vr_menu_soundmix.inc"

} // namespace menu_detail

#ifndef QVR_RELEASE
void qvr::menu::tunablesTree_f()
{
    menu_detail::tunablesTreeCheck_f();
}
#endif
