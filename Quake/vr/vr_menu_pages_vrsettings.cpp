// vr_menu_pages_vrsettings.cpp -- the VR menu's Stealth and VR Settings pages (split from vr_menu_pages_settings.cpp
// for the build's speed); what they share is in vr_menu_internal.hpp.

#include "vr_deskaudio.hpp"
#include "vr_flatplay.hpp"
#include "vid.h"
#include "cvar.h"                 // (its .inc files)
#include "vr_gameplaypresets.hpp" // (its .inc files)
#include "vr_xr_runtime.hpp"      // (its .inc files)
#include "vr_foveated.hpp"
#include "vr_reflex.hpp"     // (the Desktop Screen part's NVIDIA Reflex row)
#include "vr_flathdr.hpp"    // (the Desktop Screen part's HDR Output rows)
#include "vr_dlss.hpp"       // (the Scaling part's DLSS Mode row)
#include "vr_dlssfg.hpp"     // (... and its Frame Generation row; the Reflex row it forces on)
#include "vr_temporal.hpp"   // (the Antialiasing rows dimmed: msaaRowsOff)
#include "vr_main.hpp"       // (vrActive: msaaRowsOff, flatDlssOn)
#include "vr_amb_shafts.hpp" // (the Light Shafts row greyed where not allowed: ambshafts::allowed)
#include "vr_gfxpresets.hpp" // (vrstart's Graphics panel: the presets' buttons)
#include "vr_startmode.hpp"  // (its .inc files)
#include "vr_menu_internal.hpp"
#include "cvars/vr_cvars_lighter.hpp"
#include "vr_cvars.hpp"
#include "vr_api.h" // (VR_Android: the Scaling page's foveation rows)

namespace menu_detail
{

#include "vr_menu_stealth.inc"
#include "vr_menu_settings.inc"
#include "vr_menu_startmode.inc"

} // namespace menu_detail
