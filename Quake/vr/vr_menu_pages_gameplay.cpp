// vr_menu_pages_gameplay.cpp -- the VR menu's gameplay pages: Options > Gameplay (and Arcane Dimensions' guns).
// Split from vr_menu.cpp (a move); what they share is in vr_menu_internal.hpp. The body and gore pages:
// vr_menu_pages_body.cpp; physics: vr_menu_pages_physics.cpp.

#include "vr_menu_internal.hpp"
#include "common.h" // (its .inc files)
#include "cvar.h"   // (its .inc files)
#include "vr_agholds.hpp"
#include "vr_aggrip.hpp"     // (its .inc files)
#include "vr_geomod.hpp"     // (its .inc files)
#include "vr_agpose.hpp"     // (its .inc files)
#include "vr_menu.hpp"       // (its .inc files)
#include "vr_mgroups.hpp"    // (its .inc files)
#include "vr_posestudio.hpp" // (its .inc files)
#include "vr_cvars.hpp"

namespace menu_detail
{

#include "vr_menu_gameplay.inc"

} // namespace menu_detail
