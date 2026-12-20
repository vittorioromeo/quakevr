// Workbench scripts and parameter descriptions shared by the console and menu.
// Adding a behaviour: a row in `behaviours` (its steps: the game's own calls, at times from the run's start). Adding a
// setting to the registry: a row in `params` (its group, its cvar, its slider's range). The menu (vr_menu_ragtool.inc),
// the console lists and the presets follow.

#include "vr_ragtool.hpp"
#include "vr_ragtool_script.hpp"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::ragtool
{
namespace script
{
const Behaviour behaviours[] = {
    {"stand",
     "Stand (Idle)",
     "Spawned fresh and left standing: the start of every other run.",
     2.f,
     {{0.f, Op::End, 0.f, nullptr}}},
    {"stagger",
     "Shove Stagger and Balance Walk",
     "vr_ragdoll_act stagger: a living stagger from a shove, his balance walk, then recovered.",
     0.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act stagger %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"stagger_fall",
     "Stagger and Fall",
     "vr_ragdoll_act stagger_fall: a stagger he loses: down, then up again.",
     7.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act stagger_fall %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"shove1",
     "One-Hand Shove (Direction)",
     "vr_knockdown_test 21 from Push From: the game's own open-palm shove (its push, stagger and chance).",
     0.f,
     {{0.1f, Op::Place, 0.f, nullptr}, {0.2f, Op::Cmd, 0.f, "vr_knockdown_test 21"}, {0.f, Op::End, 0.f, nullptr}}},
    {"shove2",
     "Two-Hand Shove (Direction)",
     "vr_knockdown_test 22 from Push From: the two-handed shove.",
     0.f,
     {{0.1f, Op::Place, 0.f, nullptr}, {0.2f, Op::Cmd, 0.f, "vr_knockdown_test 22"}, {0.f, Op::End, 0.f, nullptr}}},
    {"knockdown",
     "Knockdown Fall (Direction)",
     "vr_knockdown_test 0 from Push From: knocked down whatever the chance.",
     6.f,
     {{0.1f, Op::Place, 0.f, nullptr}, {0.2f, Op::Cmd, 0.f, "vr_knockdown_test 0"}, {0.f, Op::End, 0.f, nullptr}}},
    {"getup",
     "Knocked Down, Then Get Up",
     "vr_ragdoll_act getup: down, and up again by the get-up's drive.",
     8.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act getup %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"rollover",
     "Face Down: Roll Over and Get Up",
     "Knocked down from behind Push From (on his face), then up at once (vr_knockdown_test 1): the get-up's roll over.",
     9.f,
     {{0.1f, Op::Place, 180.f, nullptr},
      {0.2f, Op::Cmd, 0.f, "vr_knockdown_test 0"},
      {2.5f, Op::Cmd, 0.f, "vr_knockdown_test 1"},
      {0.f, Op::End, 0.f, nullptr}}},
    {"crawl",
     "Dying Crawl",
     "vr_ragdoll_act crawl: shot down, he crawls away.",
     8.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act crawl %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"crawl_legless",
     "Both Legs Cut Off: Crawl",
     "vr_ragdoll_act cut_legs: no legs, he crawls on his arms.",
     8.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act cut_legs %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"death",
     "Death: Shot in the Body",
     "vr_ragdoll_act death_body: the death drive as he falls.",
     0.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act death_body %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"stumble",
     "Death: Stumbling On",
     "vr_ragdoll_act stumble: dying on the run.",
     0.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act stumble %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"flinch",
     "Flinch (Body)",
     "vr_ragdoll_act hit_body: a living hit's reaction.",
     3.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act hit_body %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"knee",
     "Knee Buckle and Limp",
     "vr_ragdoll_act hit_leg: a shot in his leg that doesn't kill.",
     0.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act hit_leg %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"hit_stagger",
     "Hit Stagger: Strong Blow (Direction)",
     "vr_knockdown_test 42 from Push From: a strong blow's stagger (Hits Unbalance), no damage.",
     0.f,
     {{0.1f, Op::Place, 0.f, nullptr}, {0.2f, Op::Cmd, 0.f, "vr_knockdown_test 42"}, {0.f, Op::End, 0.f, nullptr}}},
    {"parry",
     "Parry Stagger (Direction)",
     "QC's VR_Parry_Ragdoll from Push From: a parried enemy's ragdoll stagger back (vr_parry_stagger s).",
     0.f,
     {{0.1f, Op::Place, 0.f, nullptr}, {0.2f, Op::Parry, 0.f, nullptr}, {0.f, Op::End, 0.f, nullptr}}},
    {"struggle",
     "Struggle in the Hand (Hold)",
     "Knocked down, then held by the virtual hand at Hold: his struggle (swats, squirm, the head hold's arms over his "
     "head, upright on an arm drag). Move the hand: the arrows, Page Up and Down.",
     10.f,
     {{0.1f, Op::Place, 0.f, nullptr},
      {0.2f, Op::Cmd, 0.f, "vr_knockdown_test 0"},
      {1.6f, Op::Hold, -1.f, nullptr},
      {0.f, Op::End, 0.f, nullptr}}},
    {"lift",
     "Lifted by the Hand (Hold)",
     "As Struggle, the hand then lifting him 40 units.",
     10.f,
     {{0.1f, Op::Place, 0.f, nullptr},
      {0.2f, Op::Cmd, 0.f, "vr_knockdown_test 0"},
      {1.6f, Op::Hold, -1.f, nullptr},
      {2.2f, Op::Lift, 40.f, nullptr},
      {0.f, Op::End, 0.f, nullptr}}},
    {"drag",
     "Dragged by the Hand (Hold)",
     "As Struggle, the hand then dragging him 64 units towards you (Hold: Arm for the arm drag's upright).",
     10.f,
     {{0.1f, Op::Place, 0.f, nullptr},
      {0.2f, Op::Cmd, 0.f, "vr_knockdown_test 0"},
      {1.6f, Op::Hold, -1.f, nullptr},
      {2.2f, Op::Drag, 64.f, nullptr},
      {0.f, Op::End, 0.f, nullptr}}},
    {"flail",
     "Lifted: Flail",
     "Knocked down, taken by the chest and lifted: his flail in the hands (box3d::ragdollFlail).",
     8.f,
     {{0.1f, Op::Place, 0.f, nullptr},
      {0.2f, Op::Cmd, 0.f, "vr_knockdown_test 0"},
      {1.6f, Op::Hold, 0.f, nullptr},
      {1.7f, Op::Flail, 0.f, nullptr},
      {1.7f, Op::Lift, 48.f, nullptr},
      {0.f, Op::End, 0.f, nullptr}}},
    {"guard",
     "Guard the Head",
     "vr_ragdoll_act guard: his arms up over his head.",
     4.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act guard %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"lava",
     "Lava: Dying Flail",
     "vr_ragdoll_act swim_lava: his flail in lava (forced on dry land).",
     6.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act swim_lava %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"drown",
     "Drowning: Paddle",
     "vr_ragdoll_act swim_water: his paddle (forced on dry land).",
     6.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act swim_water %d"}, {0.f, Op::End, 0.f, nullptr}}},
    {"throw",
     "Two-Hand Throw (Judo)",
     "vr_ragdoll_act throw: thrown over, then on his feet again.",
     8.f,
     {{0.2f, Op::Cmd, 0.f, "vr_ragdoll_act throw %d"}, {0.f, Op::End, 0.f, nullptr}}},
};
constexpr int behaviourTotal = static_cast<int>(sizeof(behaviours) / sizeof(behaviours[0]));

} // namespace script
using namespace script;
namespace
{


enum Group : int
{
    GroupMotors,
    GroupJoints,
    GroupStagger,
    GroupShove,
    GroupGetUp,
    GroupDeath,
    GroupStruggle,
    GroupParry,
    GroupFlail,
    GroupTotal
};
constexpr const char* groupNames[GroupTotal] =
    {"Motors",
     "Joint Groups",
     "Stagger and Balance",
     "Shove",
     "Knockdown and Get-Up",
     "Death and Crawl",
     "Struggle",
     "Parry and Hit Stagger",
     "Flail, Liquids and Hand"};

const ragtool::Param params[] = {
    {GroupMotors, "vr_ragdoll_active_strength", "Strength", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupMotors, "vr_ragdoll_active_hertz", "Spring Rate (Hz)", 0.f, 20.f, 0.5f, "%.1f", false},
    {GroupMotors, "vr_ragdoll_active_damping", "Damping", 0.f, 4.f, 0.05f, "%.2f", false},
    {GroupMotors, "vr_ragdoll_active_torque", "Max Force", 0.f, 10.f, 0.1f, "%.1f", false},
    {GroupMotors, "vr_ragdoll_active_fade", "Strength Lasts", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupMotors, "vr_ragdoll_joint_friction", "Joint Friction", 0.f, 10.f, 0.1f, "%.1f", false},
    {GroupMotors, "vr_ragdoll_damping", "Body Damping", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupMotors, "vr_ragdoll_limits", "Joint Limits (All)", 0.25f, 2.f, 0.05f, "%.2f", true},
    {GroupMotors, "vr_raggoals_gun_damping", "Downed Aim Damping", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupMotors, "vr_raggoals_gun_follow", "Downed Aim Speed (Hz)", 0.f, 5.f, 0.1f, "%.1f", false},
    {GroupJoints, "vr_ragdoll_active_hertz_legs", "Legs: Spring", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_active_damping_legs", "Legs: Damping", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_active_torque_legs", "Legs: Max Force", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_limits_legs", "Legs: Limits", 0.25f, 2.f, 0.05f, "%.2fx", true},
    {GroupJoints, "vr_ragdoll_active_hertz_torso", "Torso: Spring", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_active_damping_torso", "Torso: Damping", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_active_torque_torso", "Torso: Max Force", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_limits_torso", "Torso: Limits", 0.25f, 2.f, 0.05f, "%.2fx", true},
    {GroupJoints, "vr_ragdoll_active_hertz_arms", "Arms: Spring", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_active_damping_arms", "Arms: Damping", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_active_torque_arms", "Arms: Max Force", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_limits_arms", "Arms: Limits", 0.25f, 2.f, 0.05f, "%.2fx", true},
    {GroupJoints, "vr_ragdoll_active_hertz_head", "Head: Spring", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_active_damping_head", "Head: Damping", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_active_torque_head", "Head: Max Force", 0.f, 4.f, 0.05f, "%.2fx", false},
    {GroupJoints, "vr_ragdoll_limits_head", "Head: Limits", 0.25f, 2.f, 0.05f, "%.2fx", true},
    {GroupStagger, "vr_ragdoll_active_stagger", "Stagger (Switch)", 0.f, 1.f, 1.f, "%.0f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_lean", "Lean (deg)", 0.f, 60.f, 1.f, "%.0f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_push", "Push", 0.f, 5.f, 0.1f, "%.1f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_travel", "Travel", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_pin", "Pelvis Pin", 0.f, 5.f, 0.1f, "%.1f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_blend", "Blend (s)", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_settle", "Settle", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_settle_time", "Settle Time (s)", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_drop", "Drop (%)", 0.f, 60.f, 1.f, "%.0f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_steps", "Most Steps", 0.f, 12.f, 1.f, "%.0f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_lift", "Step Lift", 0.f, 0.6f, 0.02f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_crouch", "Crouch", 0.f, 0.25f, 0.01f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_arms", "Arm Flail", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_legs", "Legs Bear Weight", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_stride", "Stride", 0.3f, 1.6f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_counterlean", "Counter-Lean (deg)", 0.f, 45.f, 1.f, "%.0f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_head", "Head Steady", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_regrip", "Off Hand Regrip", 0.f, 0.8f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_width", "Step Width", 0.4f, 1.2f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_widen", "Step Widening", 0.f, 0.6f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_stagger_spread", "Feet Apart (shoulders)", 0.f, 2.5f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_balance_time", "Balance Time (s)", 0.f, 4.f, 0.05f, "%.2f", false},
    {GroupStagger, "vr_ragdoll_active_balance_lean", "Balance Lean (deg)", 0.f, 45.f, 1.f, "%.0f", false},
    {GroupShove, "vr_knockdown_chance", "Knockdown Chance", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_knockdown_onehand", "One-Hand Strength", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_knockdown_twohand", "Two-Hand Strength", 0.f, 4.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_knockdown_push", "Push", 0.f, 4.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_shove_push_onehand", "One-Hand Push", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_shove_push_twohand", "Two-Hand Push", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_knockdown_shove_travel", "Shove Travel", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_knockdown_shove_topple_angle", "Topple Angle (deg)", 0.f, 180.f, 5.f, "%.0f", false},
    {GroupShove, "vr_knockdown_shove_topple_time", "Topple Time (s)", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_knockdown_shove_feet_lag", "Feet Lag (s)", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_knockdown_shove_max_spin", "Most Spin (deg/s)", 0.f, 720.f, 10.f, "%.0f", false},
    {GroupShove, "vr_knockdown_shove_ledge_topple", "Ledge Topple (deg/s)", 0.f, 600.f, 10.f, "%.0f", false},
    {GroupShove, "vr_knockdown_shove_ledge_push", "Ledge Push", 0.f, 1.5f, 0.05f, "%.2f", false},
    {GroupShove, "vr_knockdown_shove_ledge_over", "Ledge Carry Past Edge", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_ragdoll_active_launch_spin", "Launch Spin", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_ragdoll_active_air_flail", "Airborne Flail", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupShove, "vr_ragdoll_active_ledge_hit", "Ledge: Hits Knock Hands Off", 0.f, 1.f, 1.f, "%.0f", false},
    {GroupShove, "vr_ragdoll_active_ledge_hit_radius", "Ledge: Hand Hit Radius (u)", 0.f, 32.f, 1.f, "%.0f", false},
    {GroupShove, "vr_ragdoll_active_ledge_hit_min", "Ledge: Least Hit (N s)", 0.f, 10.f, 0.1f, "%.1f", false},
    {GroupShove, "vr_ragdoll_active_ledge_hit_cooldown", "Ledge: Regrab Cooldown (s)", 0.f, 5.f, 0.1f, "%.1f", false},
    {GroupShove, "vr_ragdoll_active_ledge_hit_jerk", "Ledge: Hand Jerk (m/s)", 0.f, 5.f, 0.1f, "%.1f", false},
    {GroupGetUp, "vr_knockdown_time_min", "Down at Least (s)", 0.f, 10.f, 0.25f, "%.2f", false},
    {GroupGetUp, "vr_knockdown_time_max", "Down at Most (s)", 0.f, 10.f, 0.25f, "%.2f", false},
    {GroupGetUp, "vr_knockdown_blend", "Blend (s)", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupGetUp, "vr_knockdown_getup_speed", "Get-Up Speed", 0.1f, 3.f, 0.05f, "%.2f", false},
    {GroupGetUp, "vr_knockdown_getup_force", "Get-Up Force", 0.f, 10.f, 0.1f, "%.1f", false},
    {GroupGetUp, "vr_knockdown_getup_slope", "Get-Up Slope (deg)", 0.f, 60.f, 1.f, "%.0f", false},
    {GroupGetUp, "vr_ragdoll_active_getup", "Active Get-Up (Switch)", 0.f, 1.f, 1.f, "%.0f", false},
    {GroupGetUp, "vr_ragdoll_active_getup_pin", "Get-Up Pin", 0.f, 5.f, 0.1f, "%.1f", false},
    {GroupGetUp, "vr_ragdoll_active_getup_blend", "Get-Up Blend (s)", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupGetUp, "vr_ragdoll_active_getup_pace", "Get-Up Pace", 0.1f, 3.f, 0.05f, "%.2f", false},
    {GroupGetUp, "vr_knockdown_wiggle", "Struggling Strength", 0.f, 3.f, 0.1f, "%.1f", false},
    {GroupGetUp, "vr_knockdown_wiggle_frequency", "Struggling Rate (Hz)", 0.f, 4.f, 0.1f, "%.1f", false},
    {GroupDeath, "vr_ragdoll_active_pin", "Death Pin", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_pin_time", "Pin Time (s)", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_stumble", "Stumble From (u/s)", 0.f, 400.f, 10.f, "%.0f", false},
    {GroupDeath, "vr_ragdoll_active_wound", "Hold the Wound (Chance)", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_crawl", "Crawl (Chance)", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_crawl_time", "Crawl Time (s)", 0.f, 10.f, 0.25f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_crawl_back", "Crawl on the Back", 0.f, 1.f, 1.f, "%.0f", false},
    {GroupDeath, "vr_ragdoll_active_crawl_force", "Crawl Force", 0.f, 4.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_writhe", "Writhe", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_dismember_time", "Dismembered Time (s)", 0.f, 10.f, 0.25f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_baked", "Death Animation (Chance)", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_proc_push", "Topple Push (m/s)", 0.f, 8.f, 0.1f, "%.1f", false},
    {GroupDeath, "vr_ragdoll_active_proc_steps", "Stumble Steps", 0.f, 6.f, 1.f, "%.0f", false},
    {GroupDeath, "vr_ragdoll_active_proc_collapse", "Collapse Time", 0.2f, 3.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_proc_light", "Force: Nails, Small Hits", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_proc_shot", "Force: Shotguns", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_proc_blast", "Force: Explosions", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_proc_melee", "Force: Blunt Melee", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_proc_blade", "Force: Blades", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_proc_stagger", "Steps: Stagger's Balance", 0.f, 1.f, 1.f, "%.0f", false},
    {GroupDeath, "vr_ragdoll_active_death_flail", "Dying Flail", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_death_air", "Falling Flail", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_twitch_chance", "Twitch (Chance)", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_twitch", "Twitches", 0.f, 8.f, 1.f, "%.0f", false},
    {GroupDeath, "vr_ragdoll_active_twitch_strength", "Twitch Strength", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_fire_death", "Burning Death", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupDeath, "vr_ragdoll_active_poison_death", "Poison Death", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_strength", "Strength", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_speed", "Speed", 0.2f, 3.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_variation", "Variation", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_fatigue", "Fatigue (s)", 0.f, 60.f, 1.f, "%.0f", false},
    {GroupStruggle, "vr_struggle_tired", "Tired Strength", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_bursts", "Bursts", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_blend", "Blend (s)", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_held_share", "Held Part's Share", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_swat", "Swats", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_squirm", "Squirm", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_look", "Look at You", 0.f, 1.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_look_strength", "Look Strength", 0.f, 0.9f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_upright", "Upright on Arm Drag", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_frantic", "Frantic", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_flail", "Flail", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupStruggle, "vr_struggle_arm_reach", "Arm Reach (deg)", 0.f, 180.f, 5.f, "%.0f", false},
    {GroupParry, "vr_parry_stagger", "Parry Stagger (s)", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupParry, "vr_parry_stagger_min", "Stagger at Least", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupParry, "vr_parry_stagger_max", "Stagger at Most", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupParry, "vr_parry_stagger_heavy", "Heavy Stagger", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupParry, "vr_parry_wobble", "Wobble", 0.f, 2.f, 0.05f, "%.2f", false},
    {GroupParry, "vr_hit_react_strength", "Hit Reaction Strength", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupParry, "vr_hit_react_time", "Hit Reaction Time", 0.f, 3.f, 0.05f, "%.2f", false},
    {GroupFlail, "vr_ragdoll_active_flail", "Flail", 0.f, 4.f, 0.05f, "%.2f", false},
    {GroupFlail, "vr_ragdoll_active_paddle", "Paddle", 0.f, 10.f, 0.1f, "%.1f", false},
    {GroupFlail, "vr_toolgun_physgun_ragdoll_force", "Virtual Hand's Pull", 0.f, 10.f, 0.25f, "%.2f", false},
};
constexpr int paramTotal = static_cast<int>(sizeof(params) / sizeof(params[0]));

} // namespace

int behaviourCount()
{
    return behaviourTotal;
}

const char* behaviourLabel(int i)
{
    return i >= 0 && i < behaviourTotal ? behaviours[i].label : "?";
}

int groupCount()
{
    return GroupTotal;
}

const char* groupName(int g)
{
    return g >= 0 && g < GroupTotal ? groupNames[g] : "?";
}

int paramCount()
{
    return paramTotal;
}

const Param& param(int i)
{
    return params[za::clamp(i, 0, paramTotal - 1)];
}


namespace physics
{
const char* holdName(Hold h)
{
    constexpr const char* names[] = {"chest", "head", "arm", "leg", "pelvis"};
    const int             i       = static_cast<int>(h);
    return i >= 0 && i < static_cast<int>(Hold::Count) ? names[i] : "?";
}

} // namespace physics
} // namespace qvr::ragtool
