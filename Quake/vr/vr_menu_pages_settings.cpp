// vr_menu_pages_settings.cpp -- the VR menu's settings pages (vr_menu_pages.inc): menu, crosshair, particles,
// locomotion, calibration, melee and aiming, reloading, graphics, HUD and holsters.
// Split from vr_menu.cpp (a move); what they share is in vr_menu_internal.hpp. VR Settings itself and Stealth:
// vr_menu_pages_vrsettings.cpp; the props' pages and Weapon Offsets: vr_menu_pages_props.cpp.

#include "vr_api.h"
#include "cmd.h"               // (its .inc files)
#include "common.h"            // (its .inc files)
#include "console.h"           // (its .inc files)
#include "cvar.h"              // (its .inc files)
#include "q_sound.h"           // (its .inc files)
#include "vr_backend.hpp"      // (its .inc files)
#include "vr_gfxpresets.hpp"   // (its .inc files)
#include "vr_hands.hpp"        // (its .inc files)
#include "vr_main.hpp"         // (its .inc files)
#include "vr_gatepictures.hpp" // (its .inc files)
#include "vr_relight.hpp"      // (its .inc files)
#include "vr_relight_tool.hpp" // (its .inc files)
#include "vr_retro.hpp"        // (its .inc files)
#include "vr_units.hpp"        // (its .inc files)
#include "vr_view.hpp"         // (its .inc files)
#include "vr_flatplay.hpp"
#include "vr_fontstyle.hpp"
#include "vr_meleeroom.hpp" // (its .inc files)
#include "vr_menu_internal.hpp"
#include "cvars/vr_cvars_lighter.hpp"
#include "vr_cvars.hpp"
#include "vr_weaponvalues.hpp"
#include "Zancle/Container/Vector.hpp" // (its .inc pieces, included inside a namespace)
#include "Zancle/Math/Round.hpp"       // (its .inc pieces, included inside a namespace)

namespace menu_detail
{

#include "vr_menu_pages.inc"

} // namespace menu_detail
