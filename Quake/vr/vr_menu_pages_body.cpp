// vr_menu_pages_body.cpp -- the VR menu's body and gore pages (split from vr_menu_pages_gameplay.cpp for the build's
// speed); what they share is in vr_menu_internal.hpp.

#include "vr_menu_internal.hpp"
#include "cvar.h" // (its .inc files)
#include "vr_bodycal.hpp" // (its .inc files)
#include "vr_bodytrack.hpp" // (its .inc files)
#include "vr_menu.hpp" // (its .inc files)
#include "vr_seated.hpp" // (its .inc files)
#include "vr_cvars.hpp"
#include "vr_monstervalues.hpp"

namespace menu_detail
{

#include "vr_menu_body.inc"
#include "vr_menu_gore.inc"

} // namespace menu_detail
