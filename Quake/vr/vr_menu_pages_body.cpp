// vr_menu_pages_body.cpp -- the VR menu's body and gore pages (split from vr_menu_pages_gameplay.cpp for the build's
// speed); what they share is in vr_menu_internal.hpp.

#include "vr_menu_internal.hpp"
#include "cvars/vr_cvars_magholster.hpp"
#include "cvars/vr_cvars_lighter.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvar.h"           // (its .inc files)
#include "vr_bodycal.hpp"   // (its .inc files)
#include "vr_bodytrack.hpp" // (its .inc files)
#include "vr_menu.hpp"      // (its .inc files)
#include "vr_slimelegs.hpp"
#include "vr_seated.hpp" // (its .inc files)
#include "cvars/vr_cvars_ammo.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_bodytrack.hpp"
#include "cvars/vr_cvars_decap.hpp"
#include "cvars/vr_cvars_flashlight.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_q.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_misc_u.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "cvars/vr_cvars_smallgibs.hpp"
#include "cvars/vr_cvars_water.hpp"
#include "vr_monstervalues.hpp"

namespace menu_detail
{

#include "vr_menu_body.inc"
#include "vr_menu_gore.inc"

} // namespace menu_detail
