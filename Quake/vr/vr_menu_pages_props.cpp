// vr_menu_pages_props.cpp -- the VR menu's props pages and Weapon Offsets (split from vr_menu_pages_settings.cpp for
// the build's speed); what they share is in vr_menu_internal.hpp.

#include "q_stdinc.h" /* (the C library its included pieces call) */
#include "vr_menu_internal.hpp"
#include "client.h"          // (its .inc files)
#include "cmd.h"             // (its .inc files)
#include "common.h"          // (its .inc files)
#include "console.h"         // (its .inc files)
#include "cvar.h"            // (its .inc files)
#include "gl_model.h"        // (its .inc files)
#include "vr_backend.hpp"    // (its .inc files)
#include "vr_barrelmask.hpp" // (its .inc files)
#include "vr_bladeedit.hpp"  // (its .inc files)
#include "vr_ragdoll_settings.hpp"
#include "vr_box3d.hpp"         // (its .inc files)
#include "vr_flashlight.hpp"    // (its .inc files)
#include "vr_hands.hpp"         // (its .inc files)
#include "vr_held.hpp"          // (its .inc files)
#include "vr_main.hpp"          // (its .inc files)
#include "vr_menu.hpp"          // (its .inc files)
#include "vr_modelmetadata.hpp" // (its .inc files)
#include "vr_posing.hpp"        // (its .inc files)
#include "vr_props.hpp"         // (its .inc files)
#include "vr_sightalign.hpp"    // (its .inc files)
#include "vr_twohand.hpp"       // (its .inc files)
#include "vr_units.hpp"         // (its .inc files)
#include "vr_view.hpp"          // (its .inc files)
#include "vr_weapons.hpp"       // (its .inc files)
#include "vr_weight.hpp"        // (its .inc files)
#include "vr_attach.hpp"
#include "cvars/vr_cvars_attach.hpp"
#include "cvars/vr_cvars_misc_2.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_misc_w.hpp"
#include "Zancle/Container/Vector.hpp"  // (its .inc pieces, included inside a namespace)
#include "Zancle/String/String.hpp"     // (its .inc pieces, included inside a namespace)
#include "Zancle/String/StringView.hpp" // (its .inc pieces, included inside a namespace)
#include "Zancle/String/ToString.hpp"   // (its .inc pieces, included inside a namespace)
#include "Zancle/Algorithm/AnyOf.hpp"   // (vr_menu_wofs.inc)

namespace menu_detail
{

#include "vr_menu_props.inc"
#include "vr_menu_wofs.inc"

} // namespace menu_detail
