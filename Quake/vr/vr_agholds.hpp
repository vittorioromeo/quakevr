#pragma once
#include "cvar_type.h"

// Armed humanoids' weapon holds (vr_agholds.inc; Combat > Armed Grunts > Weapon Holds; QC vr_armedgrunt_pose.qc
// VR_AGH_Hands, through weapondrawnpose(world, kind * 1000 + code, 24)): one or both hands on each weapon, per kind.
namespace qvr::agholds
{

inline constexpr int      numKinds = 2;                 // 0 the grunt, 1 the enforcer (QC VR_AM_*)
[[nodiscard]] int         count();                      // the rows (vr_agholds.inc's, in its order)
[[nodiscard]] const char* label(int row);               // its weapon's name
[[nodiscard]] const char* key(int row);                 // its settings' suffix
[[nodiscard]] int         code(int row);                // QC's code for its weapon
[[nodiscard]] cvar_t&     setting(int kind, int row);   // 0 Auto, 1 One-Handed, 2 Two-Handed
[[nodiscard]] int         autoHands(int kind, int row); // Auto's: 1 or 2
// The hands kind `kind` holds weapon `code` with (1 or 2; 0: no row for it, QC's own rule), and its setting (0 Auto).
[[nodiscard]] int hands(int kind, int code, int* settingOut);
// The gun pose categories (QVR_AGGUN rows): whether row `row` is a gun's; its Pose Category setting for kind `kind`
// (0 Auto, 1.. agpose::gunCategories; a melee row: its hold's, never asked); its Auto (an agpose::Class); and the class
// kind `kind`'s poses take for weapon `code` (agpose::Gun for a gun with no row) and its setting (0 Auto).
[[nodiscard]] bool        isGun(int row);
[[nodiscard]] const char* poseLabel(int row); // its Pose Category row's ("Nail Pistol: Poses"; "" a melee row)
[[nodiscard]] cvar_t&     categorySetting(int kind, int row);
[[nodiscard]] int         autoClass(int row);
[[nodiscard]] int         poseClass(int kind, int code, int* settingOut);
// Every setting (holds and pose categories) back to Auto.
void reset();
// vr_agholds_info: the table (each kind's setting and hands per weapon); vr_agholds_report: each armed humanoid in view
// as drawn lately: its kind, weapon, the hold asked and the off hand's (on a second grip, cupping, free).
void registerCommands();

} // namespace qvr::agholds
