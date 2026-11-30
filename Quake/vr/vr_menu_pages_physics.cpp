// vr_menu_pages_physics.cpp -- the VR menu's physics pages (split from vr_menu_pages_gameplay.cpp for the build's
// speed); what they share is in vr_menu_internal.hpp.

#include "vr_menu_internal.hpp"
#include "vr_mgroups.hpp" // (its .inc files)
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_burn.hpp"
#include "cvars/vr_cvars_climb.hpp"
#include "cvars/vr_cvars_embed.hpp"
#include "cvars/vr_cvars_misc_2.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_i.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_prop.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "vr_monstervalues.hpp"

namespace menu_detail
{

#include "vr_menu_physics.inc"

} // namespace menu_detail
