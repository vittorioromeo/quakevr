// vr_arena_test.cpp -- the game code of QuakeC's vr_arena_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_arena.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg3.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_arena_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_host_status.h" // (VR_ArenaNoSave)
#include "Zancle/Math/Fmin.hpp" // (za::fmin: the t6 drops probe)
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int VR_INFECT_ROWS_ = 22171;
constexpr int VR_WAVE_KINDS_ = 38256;
constexpr int VR_AT_CVARS_ = 45444;
} // namespace g
namespace fld
{
constexpr int ar_slot = 4240;
constexpr int classname = 28;
constexpr int ar_drop = 4246;
constexpr int ar_expiring = 4249;
constexpr int vr_at_gunbad = 4266;
constexpr int flags = 76;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AT_Save = 21355;
constexpr int VR_AT_Restore = 21356;
constexpr int VR_AT_SetSkill = 21357;
constexpr int VR_AT_SetDefaults = 21358;
constexpr int VR_AT_Check = 21359;
constexpr int VR_AT_Classic = 21360;
constexpr int VR_AT_DirBack = 21361;
constexpr int VR_AT_End = 21362;
constexpr int VR_AT_CountKind = 21363;
constexpr int VR_AT_IsHumanoid = 21364;
constexpr int VR_AT_HumanoidMaxTier = 21365;
constexpr int VR_AT_HumanoidCount = 21366;
constexpr int VR_AT_BossCount = 21367;
constexpr int VR_AT_GunCount = 21368;
constexpr int VR_AT_OffSchedule = 21370;
constexpr int VR_AT_GunSum = 21371;
constexpr int VR_AT_Plans = 21372;
constexpr int VR_AT_InUse = 21373;
constexpr int VR_AT_HookCheck = 21374;
constexpr int VR_AT2_Begin = 21375;
constexpr int VR_AT_KillOne = 21376;
constexpr int VR_AT2_Frame = 21377;
constexpr int VR_AT3_Begin = 21378;
constexpr int VR_AT3_Frame = 21379;
constexpr int VR_AT_FloorUnder = 21380;
constexpr int VR_AT4_Begin = 21381;
constexpr int VR_AT4_Frame = 21382;
constexpr int VR_AT5_Factor = 21383;
constexpr int VR_AT5_FactorAt = 21384;
constexpr int VR_AT5_PlanSize = 21385;
constexpr int VR_AT5_PlanSizes = 21386;
constexpr int VR_AT5_Caps = 21387;
constexpr int VR_AT5_Gate = 21388;
constexpr int VR_AT5_Unarmed = 21389;
constexpr int VR_AT5_Early = 21390;
constexpr int VR_AT5_Bestiary = 21391;
constexpr int VR_AT5_ObeyGates = 21392;
constexpr int VR_AT5_PlanBosses = 21393;
constexpr int VR_AT5_BossPlan = 21394;
constexpr int VR_AT5_Bosses = 21395;
constexpr int VR_AT5_ArmourGap = 21396;
constexpr int VR_AT5_OfferDupes = 21397;
constexpr int VR_AT5_Supplies = 21398;
constexpr int VR_AT5_BossWave = 21399;
constexpr int VR_AT5_Frame = 21400;
constexpr int VR_AT5_Scaling = 21401;
constexpr int VR_AT5_Begin = 21402;
constexpr int VR_AT_LyingBodies = 21403;
constexpr int VR_AT_FoeGuns = 21404;
constexpr int VR_AT_Live = 21405;
constexpr int VR_AT6_Edicts = 21406;
constexpr int VR_AT6_CountClass = 21407;
constexpr int VR_AT6_Drops = 21408;
constexpr int VR_AT6_Bodies = 21409;
constexpr int VR_AT6_Stuck = 21410;
constexpr int VR_AT6_Passing = 21411;
constexpr int VR_AT_GunBad = 21412;
constexpr int VR_AT_GunScan = 21413;
constexpr int VR_AT6_KillOne = 21414;
constexpr int VR_AT6_Begin = 21415;
constexpr int VR_AT6_Finish = 21416;
constexpr int VR_AT6_Frame = 21417;
constexpr int VR_AT7_Body = 21418;
constexpr int VR_AT7_Drop = 21419;
constexpr int VR_AT7_Gun = 21420;
constexpr int VR_AT7_PutAway = 21421;
constexpr int VR_AT7_Guns = 21422;
constexpr int VR_AT7_Begin = 21423;
constexpr int VR_AT7_Frame = 21424;
constexpr int VR_AT8_Bodies = 21425;
constexpr int VR_AT8_Begin = 21426;
constexpr int VR_AT8_Frame = 21427;
constexpr int VR_AT9_Wave = 21428;
constexpr int VR_AT9_Next = 21429;
constexpr int VR_AT9_Begin = 21430;
constexpr int VR_AT9_Frame = 21431;
constexpr int VR_AT10_Plates = 21432;
constexpr int VR_AT10_Cell = 21433;
constexpr int VR_AT10_Gates = 21434;
constexpr int VR_AT10_Tables = 21435;
constexpr int VR_AT10_Begin = 21436;
constexpr int VR_AT10_Frame = 21437;
constexpr int VR_AT11_Wid = 21438;
constexpr int VR_AT11_Name = 21439;
constexpr int VR_AT11_Lying = 21440;
constexpr int VR_AT11_Clear = 21441;
constexpr int VR_AT11_Foe = 21442;
constexpr int VR_AT11_Eligible = 21443;
constexpr int VR_AT11_Drops = 21444;
constexpr int VR_AT11_Plans = 21445;
constexpr int VR_AT11_Begin = 21446;
constexpr int VR_AT11_Frame = 21447;
constexpr int VR_AT12_SkillBegin = 21448;
constexpr int VR_AT12_Count = 21449;
constexpr int VR_AT12_Seed = 21450;
constexpr int VR_AT12_Finish = 21451;
constexpr int VR_AT12_SkillAt = 21452;
constexpr int VR_AT12_Run = 21453;
constexpr int VR_AT12_Frame = 21454;
constexpr int VR_AT13_Wave = 21455;
constexpr int VR_AT13_Blocker = 21456;
constexpr int VR_AT13_Next = 21457;
constexpr int VR_AT13_Begin = 21458;
constexpr int VR_AT13_Frame = 21459;
constexpr int VR_AT14_Begin = 21460;
constexpr int VR_AT14_Frame = 21461;
constexpr int VR_AT15_Picks = 21462;
constexpr int VR_AT15_OnPlace = 21463;
constexpr int VR_AT15_Places = 21464;
constexpr int VR_AT15_Clear = 21465;
constexpr int VR_AT15_Begin = 21466;
constexpr int VR_AT15_Frame = 21467;
constexpr int VR_AT16_Marks = 21468;
constexpr int VR_AT16_Begin = 21469;
constexpr int VR_AT16_Frame = 21470;
constexpr int VR_AT17_Wall = 21471;
constexpr int VR_AT17_Run = 21472;
constexpr int VR_AT18_Check = 21473;
constexpr int VR_AT18_Frame = 21474;
constexpr int VR_AT19_Begin = 21475;
constexpr int VR_AT19_Frame = 21476;
constexpr int VR_AT30_Begin = 21477;
constexpr int VR_AT30_Frame = 21478;
constexpr int VR_AT31_Run = 21479;
constexpr int VR_AT32_ClassRow = 21480;
constexpr int VR_AT32_Begin = 21481;
constexpr int VR_AT32_Frame = 21482;
constexpr int VR_AT33_Run = 21483;
constexpr int VR_AT34_Run = 21484;
constexpr int VR_AT35_Block = 21485;
constexpr int VR_AT35_Spawn = 21486;
constexpr int VR_AT35_Next = 21487;
constexpr int VR_AT35_Begin = 21488;
constexpr int VR_AT35_Frame = 21489;
constexpr int VR_AT36_Kind = 21490;
constexpr int VR_AT36_Floor = 21491;
constexpr int VR_AT36_Where = 21492;
constexpr int VR_AT36_Begin = 21493;
constexpr int VR_AT36_Spawn = 21494;
constexpr int VR_AT36_Close = 21495;
constexpr int VR_AT36_Frame = 21496;
constexpr int VR_AT41_Kind = 21497;
constexpr int VR_AT41_Top = 21499;
constexpr int VR_AT41_Floor = 21500;
constexpr int VR_AT41_SkipKinds = 21501;
constexpr int VR_AT41_Begin = 21502;
constexpr int VR_AT41_Spawn = 21503;
constexpr int VR_AT41_Close = 21504;
constexpr int VR_AT41_Frame = 21505;
constexpr int VR_AT43_Crate = 21506;
constexpr int VR_AT43_Clear = 21507;
constexpr int VR_AT43_Pile = 21508;
constexpr int VR_AT43_Props = 21509;
constexpr int VR_AT43_Marks = 21510;
constexpr int VR_AT43_Spawn = 21511;
constexpr int VR_AT43_Close = 21512;
constexpr int VR_AT43_Begin = 21513;
constexpr int VR_AT43_Frame = 21514;
constexpr int VR_Infect_TestOne = 21515;
constexpr int VR_AT37_Hold = 21516;
constexpr int VR_AT37_Row = 21517;
constexpr int VR_AT38_Board = 21518;
constexpr int VR_AT38_Text = 21519;
constexpr int VR_AT38_Fight = 21520;
constexpr int VR_AT38_Read = 21521;
constexpr int VR_AT38_Wave = 21522;
constexpr int VR_AT38_Mid = 21523;
constexpr int VR_AT38_Time = 21524;
constexpr int VR_AT38_Score = 21525;
constexpr int VR_AT38_Bar = 21526;
constexpr int VR_AT38_Keep = 21527;
constexpr int VR_AT38_Begin = 21528;
constexpr int VR_AT37_Begin = 21530;
constexpr int VR_AT37_Finish = 21531;
constexpr int VR_AT37_Frame = 21532;
constexpr int VR_AT39_Read = 21533;
constexpr int VR_AT39_Hand = 21534;
constexpr int VR_AT39_Shown = 21535;
constexpr int VR_AT39_Begin = 21536;
constexpr int VR_AT39_Frame = 21537;
constexpr int VR_AT42_Begin = 21538;
constexpr int VR_AT42_Frame = 21539;
constexpr int VR_AT40_Next = 21540;
constexpr int VR_AT40_ClearDrops = 21541;
constexpr int VR_AT40_Begin = 21542;
constexpr int VR_AT40_Frame = 21543;
constexpr int VR_ARENA_Test_Frame = 21544;
constexpr int FoundTarget = 629;
constexpr int PlaceItem = 803;
constexpr int BackpackTouch = 875;
constexpr int SUB_Null = 879;
constexpr int wpnthrow_handtouch = 3022;
constexpr int VR_EnemyWeapons_FadeThink = 3536;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_banner_placed_off_the_arena {74912}; // "a banner placed off the arena is no board (%g)"
constexpr game::StrImm a_boss_clear_offers_g_cards {74412}; // "a boss clear offers %g cards at skill %g"
constexpr game::StrImm a_boss_every_g_waves_at {74372}; // "a boss every %g waves at skill %g"
constexpr game::StrImm a_boss_fall_is_scored_four {74275}; // "a boss fall is scored four of its tier"
constexpr game::StrImm a_boss_is_never_left_with {74402}; // "a boss is never left with no bulk"
constexpr game::StrImm a_boss_kill_is_four_of {74239}; // "a boss kill is four of its tier"
constexpr game::StrImm a_boss_s_bulk_at_skill {74396}; // "a boss's bulk at skill %g is %g"
constexpr game::StrImm a_boss_wave_has_one_boss {74302}; // "a boss wave has one boss"
constexpr game::StrImm a_boss_wave_s_countdown_names {74676}; // "a boss wave's countdown names its boss"
constexpr game::StrImm a_death_knight_boss_from_wave {74348}; // "a death knight boss from wave 16 at Normal"
constexpr game::StrImm a_death_knight_boss_from_wave_2 {74354}; // "a death knight boss from wave 12 at Nightmare"
constexpr game::StrImm a_death_knight_from_wave_12 {74352}; // "a death knight from wave 12 at Nightmare"
constexpr game::StrImm a_death_knight_from_wave_16 {74346}; // "a death knight from wave 16 at Normal"
constexpr game::StrImm a_death_knight_is_worth_the {74259}; // "a death knight is worth the third rung"
constexpr game::StrImm a_death_knight_not_before_wave {74358}; // "a death knight not before wave 19 at Easy"
constexpr game::StrImm a_delayed_entry_waits_in_at {74780}; // "a delayed entry waits: in at %g s"
constexpr game::StrImm a_dog_from_wave_2_at {74349}; // "a dog from wave 2 at Nightmare"
constexpr game::StrImm a_dog_from_wave_6_at {74342}; // "a dog from wave 6 at Normal"
constexpr game::StrImm a_dog_not_before_wave_9 {74355}; // "a dog not before wave 9 at Easy"
constexpr game::StrImm a_drop_s_place_with_a {74668}; // "a drop's place with a thing on it is stepped round"
constexpr game::StrImm a_factor_of_0_leaves_the {74457}; // "a factor of 0 leaves the field's cap at one"
constexpr game::StrImm a_factor_of_0_leaves_the_2 {74465}; // "a factor of 0 leaves the beats as the knobs set them"
constexpr game::StrImm a_fall {74981}; // "a fall"
constexpr game::StrImm a_fall_is_counted_once {74271}; // "a fall is counted once"
constexpr game::StrImm a_fallen_monster_is_not_alive {74273}; // "a fallen monster is not alive"
constexpr game::StrImm a_fiend_from_wave_12_at {74345}; // "a fiend from wave 12 at Normal"
constexpr game::StrImm a_fiend_from_wave_8_at {74351}; // "a fiend from wave 8 at Nightmare"
constexpr game::StrImm a_fiend_is_worth_the_second {74258}; // "a fiend is worth the second rung"
constexpr game::StrImm a_first_rung_boss_is_scored {74215}; // "a first rung boss is scored four of its rung"
constexpr game::StrImm a_first_rung_kill_is_100 {74236}; // "a first rung kill is 100"
constexpr game::StrImm a_first_rung_kill_is_worth {74406}; // "a first rung kill is worth %g at skill %g"
constexpr game::StrImm a_foe_down_s_wanted_s {74939}; // "a foe down: [%s], wanted [%s]"
constexpr game::StrImm a_foe_put_on_a_ground {74312}; // "a foe put on a ground place has ground under it"
constexpr game::StrImm a_foe_put_on_a_high {74313}; // "a foe put on a high place has ground to drop onto"
constexpr game::StrImm a_foe_s_held_weapon_its {74490}; // "a foe's held weapon its holder no longer holds"
constexpr game::StrImm a_grunt_outside_the_waves_rolls {74605}; // "a grunt outside the waves rolls the skill's armour as before"
constexpr game::StrImm a_gun_joining_the_pool_starts {74660}; // "a gun joining the pool starts rarer than it gets"
constexpr game::StrImm a_gun_on_its_trickle_is {74662}; // "a gun on its trickle is not in the pool, then is only the..."
constexpr game::StrImm a_kill_is_never_worth_nothing {74425}; // "a kill is never worth nothing"
constexpr game::StrImm a_knight {74990}; // "a knight"
constexpr game::StrImm a_knight_from_wave_2_and {74350}; // "a knight from wave 2 and an ogre from wave 4 at Nightmare"
constexpr game::StrImm a_knight_from_wave_4_at {74343}; // "a knight from wave 4 at Normal"
constexpr game::StrImm a_knight_from_wave_7_at {74356}; // "a knight from wave 7 at Easy"
constexpr game::StrImm a_map_with_high_places_has {74315}; // "a map with high places has ground places too"
constexpr game::StrImm a_nail_gun_is_the_second {74254}; // "a nail gun is the second rung"
constexpr game::StrImm a_nail_pistol_is_the_first {74251}; // "a nail pistol is the first rung"
constexpr game::StrImm a_nightmare_boss_clear_never_offers {74426}; // "a Nightmare boss clear never offers more than the pool's ..."
constexpr game::StrImm a_nightmare_boss_wave_has_its {74438}; // "a Nightmare boss wave has its two big ones in the field (%g)"
constexpr game::StrImm a_nightmare_clear_thins_even_vr {74418}; // "a Nightmare clear thins even vr_arena_medkits_after 4 (to 3)"
constexpr game::StrImm a_nightmare_gap_never_stretches_past {74421}; // "a Nightmare gap never stretches past vr_arena_armor_every..."
constexpr game::StrImm a_nightmare_wave_40_is_planned {74556}; // "a Nightmare wave 40 is planned whole, under the plan's cap"
constexpr game::StrImm a_perk_s_cards_are_up {74977}; // "a perk's cards are up (%g)"
constexpr game::StrImm a_perk_taken {74979}; // "a perk taken"
constexpr game::StrImm a_place_already_holding_a_foe {74319}; // "a place already holding a foe is passed over"
constexpr game::StrImm a_player {74753}; // "a player"
constexpr game::StrImm a_prop_in_its_hand {74992}; // "a prop in its hand"
constexpr game::StrImm a_rocket_launcher_is_the_third {74256}; // "a rocket launcher is the third rung"
constexpr game::StrImm a_second_rung_fall_is_scored {74270}; // "a second rung fall is scored 200"
constexpr game::StrImm a_second_rung_kill_is_200 {74237}; // "a second rung kill is 200"
constexpr game::StrImm a_shot_meets_the_rail_itself {74754}; // "a shot meets the rail itself at %s (%g out; want 8)"
constexpr game::StrImm a_shotgun_is_the_first_rung {74250}; // "a shotgun is the first rung"
constexpr game::StrImm a_stalled_wave_s_clear_leaves {74276}; // "a stalled wave's clear leaves an older wave's body"
constexpr game::StrImm a_stalled_wave_s_clear_takes {74277}; // "a stalled wave's clear takes its foe still up"
constexpr game::StrImm a_stalled_wave_s_foe_in {74278}; // "a stalled wave's foe in a hand is let go of first"
constexpr game::StrImm a_stopped_gun_fade_is_taken {74508}; // "a stopped gun fade is taken up again, a long overdue one ..."
constexpr game::StrImm a_super_shotgun_is_the_second {74253}; // "a super shotgun is the second rung"
constexpr game::StrImm a_thing_standing_on_a_spawn {74666}; // "a thing standing on a spawn place takes it"
constexpr game::StrImm a_third_rung_boss_is_1200 {74240}; // "a third rung boss is 1200"
constexpr game::StrImm a_third_rung_boss_is_worth {74407}; // "a third rung boss is worth %g at skill %g"
constexpr game::StrImm a_third_rung_kill_is_300 {74238}; // "a third rung kill is 300"
constexpr game::StrImm a_wave_clear_drops_g_medkits {74403}; // "a wave clear drops %g medkits at skill %g"
constexpr game::StrImm a_wave_clear_is_250_times {74242}; // "a wave clear is 250 times the wave"
constexpr game::StrImm a_wave_clear_s_bonus_is {74411}; // "a wave clear's bonus is %g at skill %g"
constexpr game::StrImm a_wave_clear_s_drops_go {74503}; // "a wave clear's drops go vr_arena_item_waves clears on"
constexpr game::StrImm a_wave_clear_s_medkits_do {74244}; // "a wave clear's medkits do not thin out"
constexpr game::StrImm a_wave_clear_still_gives_at {74419}; // "a wave clear still gives at least one medkit"
constexpr game::StrImm a_wave_is_planned_1_to {74222}; // "a wave is planned 1 to the cap"
constexpr game::StrImm a_wave_re_planned_is_the {74269}; // "a wave re-planned is the same wave"
constexpr game::StrImm a_wave_s_enforcers_are_capped {74224}; // "a wave's enforcers are capped"
constexpr game::StrImm a_wave_s_foes_never_come {74464}; // "a wave's foes never come in faster than its beat"
constexpr game::StrImm a_wave_s_grunts_are_capped {74223}; // "a wave's grunts are capped"
constexpr game::StrImm across {74865}; // "across"
constexpr game::StrImm all_its_foes_are_left_g {74933}; // "all its foes are left (%g of %g)"
constexpr game::StrImm all_three_waves_came_one_riser {74776}; // "all three waves came, one riser (%g, %g); ARENA CLEARED"
constexpr game::StrImm an_armed_grunt_holds_the_rocket {74624}; // "an armed grunt holds the rocket launcher it was given, al..."
constexpr game::StrImm an_armour_after_every_4_waves {74245}; // "an armour after every 4 waves"
constexpr game::StrImm an_armour_chance_of_0_nobody {74592}; // "an armour chance of 0: nobody armoured"
constexpr game::StrImm an_armour_chance_of_2_20 {74593}; // "an armour chance of 2: 20% at its first wave"
constexpr game::StrImm an_armour_every_g_waves_at {74405}; // "an armour every %g waves at skill %g"
constexpr game::StrImm an_armoured_kill_1_25_1 {74595}; // "an armoured kill: 1.25 / 1.5 / 1.75"
constexpr game::StrImm an_axe_is_the_first_rung {74252}; // "an axe is the first rung"
constexpr game::StrImm an_easy_clear_never_drops_more {74417}; // "an Easy clear never drops more than vr_arena_medkits_afte..."
constexpr game::StrImm an_easy_one_offers_four_of {74428}; // "an Easy one offers four of them"
constexpr game::StrImm an_enforcer {72330}; // "an enforcer"
constexpr game::StrImm an_ogre {72331}; // "an ogre"
constexpr game::StrImm an_ogre_boss_from_wave_10 {74347}; // "an ogre boss from wave 10 at Normal"
constexpr game::StrImm an_ogre_boss_from_wave_6 {74353}; // "an ogre boss from wave 6 at Nightmare"
constexpr game::StrImm an_ogre_boss_not_before_wave {74359}; // "an ogre boss not before wave 13 at Easy"
constexpr game::StrImm an_ogre_from_wave_8_at {74344}; // "an ogre from wave 8 at Normal"
constexpr game::StrImm an_ogre_is_worth_the_second {74257}; // "an ogre is worth the second rung"
constexpr game::StrImm an_ogre_not_before_wave_11 {74357}; // "an ogre not before wave 11 at Easy"
constexpr game::StrImm an_unarmed_fall_is_worth_100 {74290}; // "an unarmed fall is worth 100"
constexpr game::StrImm an_unset_tier_counts_as_the {74241}; // "an unset tier counts as the first rung"
constexpr game::StrImm and_at_nightmare {74379}; // "and at Nightmare"
constexpr game::StrImm and_at_nightmare_75 {74424}; // "and at Nightmare 75"
constexpr game::StrImm and_it_is_gone {74913}; // "and it is gone"
constexpr game::StrImm and_its_offer_is_a_different {74427}; // "and its offer is a different perk on each card"
constexpr game::StrImm and_its_second_half_that_g {74397}; // "and its second half that (%g) at skill %g"
constexpr game::StrImm and_its_second_one_half_that {74401}; // "and its second one half that"
constexpr game::StrImm and_its_window_reaches_wave_7 {74337}; // "and its window reaches wave 7 at Easy, wave 4 at Normal, ..."
constexpr game::StrImm and_nothing_is_offered_twice_there {74429}; // "and nothing is offered twice there either"
constexpr game::StrImm and_on_wave_12_a_boss {74377}; // "and on wave 12 (a boss every 6 there)"
constexpr game::StrImm and_the_heavier_one_still_from {74416}; // "and the heavier one still from wave 12 on"
constexpr game::StrImm and_the_next_still_the_one {74387}; // "and the next, still the one it had"
constexpr game::StrImm and_those_guns_are_props_in {74634}; // "and those guns are props in their hands, not a number in ..."
constexpr game::StrImm another_seed_draws_another_ladder {74268}; // "another seed draws another ladder"
constexpr game::StrImm arena {75016}; // "arena"
constexpr game::StrImm arena37_row_g_s_g_boxes {74960}; // "arena37: row %g (%s): %g boxes, %g nail pistols, %g revol..."
constexpr game::StrImm arena_0f_0f_0f_0f_0f {72401}; // "{arena:%.0f %.0f %.0f %.0f %.0f %.0f %.0f}"
constexpr game::StrImm arena_t10_live_wave_5_g {74598}; // "arena: t10 live wave 5: %g of %g planned armoured, %g wea..."
constexpr game::StrImm arena_t10_outside_grunt_type_g {74606}; // "arena: t10 outside grunt: type %g pieces %g\n"
constexpr game::StrImm arena_t10_s_chance_g_got {74570}; // "arena: t10 %s: chance %g got %g, best %g, plates %g\n"
constexpr game::StrImm arena_t11_grunt_kind_g_wid {74623}; // "arena: t11 grunt: kind %g, wid %g, in hand %g, reserve %g\n"
constexpr game::StrImm arena_t11_live_wave_g_g {74630}; // "arena: t11 live wave %g: %g armed humanoids (%g holding a..."
constexpr game::StrImm arena_t11_plans_18_30_g {74625}; // "arena: t11 plans 18..30: %g humanoids, %g at tier 2, %g a..."
constexpr game::StrImm arena_t12_skill_g_row_g {74645}; // "arena: t12 skill %g row %g %s tier %g ok %g "
constexpr game::StrImm arena_t12_skill_g_seed_g {74640}; // "arena: t12 skill %g seed %g wave %g short: %g carriers, %..."
constexpr game::StrImm arena_t12_skill_g_seed_g_2 {74644}; // "arena: t12 skill %g seed %g wave %g row %g (%s): %g carri..."
constexpr game::StrImm arena_t12_skill_g_trickle_waves {74657}; // "arena: t12 skill %g trickle waves %g, short %g\n"
constexpr game::StrImm arena_t13_player_on_s_g {74670}; // "arena: t13 player on %s, %g medkits laid on the item poin..."
constexpr game::StrImm arena_t13_wave_g_g_foes {74671}; // "arena: t13 wave %g: %g foes in, %g felled, %g medkits %g ..."
constexpr game::StrImm arena_t14_skill_g_countdown_sounds {74682}; // "arena: t14 skill %g countdown sounds %g\n"
constexpr game::StrImm arena_t14_skill_g_wave_g {74677}; // "arena: t14 skill %g wave %g clear, rest %g s (table %g)\n"
constexpr game::StrImm arena_t14_skill_g_wave_g_2 {74679}; // "arena: t14 skill %g wave %g countdown %g s, %g lines\n"
constexpr game::StrImm arena_t15_a_place_on_a {74697}; // "arena: t15 a place on a cover's top %s\n"
constexpr game::StrImm arena_t15_bad_place_s_inside {74690}; // "arena: t15 bad place %s: inside %g floor %g\n"
constexpr game::StrImm arena_t15_bad_supply_s_at {74702}; // "arena: t15 bad supply %s at %s: inside %g floor %g dry %g..."
constexpr game::StrImm arena_t15_g_walkable_places_g {74691}; // "arena: t15 %g walkable places (%g high), %g bad, highest ..."
constexpr game::StrImm arena_t15_seed_g_picks_s {74689}; // "arena: t15 seed %g picks %s %s %s ... (%g up high)\n"
constexpr game::StrImm arena_t15_wave_g_clear_g {74703}; // "arena: t15 wave %g clear: %g supplies (%g medkits, %g sha..."
constexpr game::StrImm arena_t2_foe_health_g_slot {74287}; // "arena: t2 foe health %g slot %g tier %g takedamage %g cla..."
constexpr game::StrImm arena_t2_kills_g_score_g {74288}; // "arena: t2 kills %g score %g wave %g alive %g\n"
constexpr game::StrImm arena_t40_g_codes_tried_g {75004}; // "arena: t40 %g codes tried, %g taken and held\n"
constexpr game::StrImm arena_t40_row_g_s_code {75006}; // "arena: t40 row %g (%s) code %g: grunt holds %g (%s)\n"
constexpr game::StrImm arena_t40_s_fired_g_g {75009}; // "arena: t40 %s: fired, %g -> %g rounds\n"
constexpr game::StrImm arena_t40_s_taken_with_g {75013}; // "arena: t40 %s: taken with %g rounds in it\n"
constexpr game::StrImm arena_t42_lying_s_weapon_g {75000}; // "arena: t42 lying %s (weapon %g) at %.0f / %.0f / %.0f fro..."
constexpr game::StrImm arena_t4_foes_in_the_field {74322}; // "arena: t4 foes in the field %g, tilted %g\n"
constexpr game::StrImm arena_t4_ground_place_g_g {74310}; // "arena: t4 ground place %g %g %g, %g down\n"
constexpr game::StrImm arena_t4_high_place_g_g {74311}; // "arena: t4 high place %g %g %g, %g down\n"
constexpr game::StrImm arena_t4_past_a_taken_place {74318}; // "arena: t4 past a taken place: %g %g %g\n"
constexpr game::StrImm arena_t4_places_ground_g_high {74309}; // "arena: t4 places: ground %g high %g\n"
constexpr game::StrImm arena_t4_places_nl {74308}; // "arena: t4 places\n"
constexpr game::StrImm arena_t4_s_tilted_pitch_g {74321}; // "arena: t4 %s tilted: pitch %g roll %g\n"
constexpr game::StrImm arena_t5_a_nightmare_boss_wave {74395}; // "arena: t5 a Nightmare boss wave plans kind %g (boss %g) a..."
constexpr game::StrImm arena_t5_at_skill_g_g {74413}; // "arena: t5 at skill %g: %g medkits, an armour every %g wav..."
constexpr game::StrImm arena_t5_beats_wave_delay_8 {74466}; // "arena: t5 beats: wave delay 8 6 4.8 4 and spawn gap 2 1.5..."
constexpr game::StrImm arena_t5_boss_bulk_at_skill {74398}; // "arena: t5 boss bulk at skill %g -> %g and %g\n"
constexpr game::StrImm arena_t5_boss_gap_at_skill {74374}; // "arena: t5 boss gap at skill %g -> every %g waves, %g big ..."
constexpr game::StrImm arena_t5_boss_kinds_an_ogre {74360}; // "arena: t5 boss kinds: an ogre boss from wave 13 / 10 / 6 ..."
constexpr game::StrImm arena_t5_boss_wave_nightmare_nl {74437}; // "arena: t5 boss wave (Nightmare)\n"
constexpr game::StrImm arena_t5_cap_of_knob_g {74332}; // "arena: t5 cap of knob %g at skill %g -> %g up at once\n"
constexpr game::StrImm arena_t5_gates_at_skill_g {74368}; // "arena: t5 gates at skill %g: second rung %g, third rung %..."
constexpr game::StrImm arena_t5_impact_g_skill_g {74328}; // "arena: t5 impact %g skill %g factor %g\n"
constexpr game::StrImm arena_t5_live_boss_wave_g {74443}; // "arena: t5 live boss wave %g: bulk %g and %g, tiers %g and..."
constexpr game::StrImm arena_t5_s_at_skill_g {74334}; // "arena: t5 %s at skill %g -> wave %g\n"
constexpr game::StrImm arena_t5_s_skill_g_g {74330}; // "arena: t5 %s skill %g -> %g foes\n"
constexpr game::StrImm arena_t5_s_wave_g_at {74371}; // "arena: t5 %s: wave %g at skill %g -> %g foes, %g of them ..."
constexpr game::StrImm arena_t5_unarmed_share_g_g {74341}; // "arena: t5 unarmed share %g %g %g %g (Easy Normal Hard Nig..."
constexpr game::StrImm arena_t5_wave_1_g_g {74447}; // "arena: t5 wave 1 -> %g %g %g foes (Easy Normal Nightmare)\n"
constexpr game::StrImm arena_t6_bodies_g_guns_g {74496}; // "arena: t6 bodies %g guns %g (stuck %g) longest wave %g s\n"
constexpr game::StrImm arena_t6_broken_gun_g_s {74484}; // "arena: t6 broken gun #%g: %s %s at %v: %s;"
constexpr game::StrImm arena_t6_floor_g_g_over {74495}; // "arena: t6 floor %g -> %g over %g waves\n"
constexpr game::StrImm arena_t6_gun_scan_g_weapons {74504}; // "arena: t6 gun scan: %g weapons scanned, %g broken, %g fad..."
constexpr game::StrImm arena_t6_left_out_of_the {74497}; // "arena: t6 left out of the floor at the end: %g passing, %..."
constexpr game::StrImm arena_t6_wave_g_edicts_g {74512}; // "arena: t6 wave %g edicts %g drops %g bodies %g guns %g (s..."
constexpr game::StrImm arena_t6_wave_g_g_staying {74511}; // "arena: t6 wave %g: %g staying (left out: %g passing, %g t..."
constexpr game::StrImm arena_t6_waves_g_edicts_g {74494}; // "arena: t6 waves %g edicts %g -> %g (peak %g) drops %g -> ..."
constexpr game::StrImm arena_t8_bodies_g_g_after {74545}; // "arena: t8 bodies %g -> %g after %g s, marked by the arena..."
constexpr game::StrImm arena_t9_table_wave_g_total {74549}; // "arena: t9 table wave %g total %g (size 1: %g) pool %g\n"
constexpr game::StrImm arena_t9_wave_40_at_nightmare {74555}; // "arena: t9 wave 40 at Nightmare plans %g\n"
constexpr game::StrImm arena_t9_wave_g_gap_range {74559}; // "arena: t9 wave %g gap range %g..%g s (allowed %g..%g), to..."
constexpr game::StrImm arena_t9_wave_g_total_g {74558}; // "arena: t9 wave %g total %g spawned %g felled %g pool %g p..."
constexpr game::StrImm arena_test_10_live_wave_5 {74597}; // "arena: test 10 live wave 5\n"
constexpr game::StrImm arena_test_11_live_wave_20 {74629}; // "arena: test 11 live wave 20\n"
constexpr game::StrImm arena_test_2_waves_nl {74280}; // "arena: test 2 waves\n"
constexpr game::StrImm arena_test_39_s_on_the {74969}; // "arena: test 39: %s on the wrist (ink %g, %g frames)\n"
constexpr game::StrImm arena_test_3_boss_nl {74297}; // "arena: test 3 boss\n"
constexpr game::StrImm arena_test_6_soak_to_wave {74493}; // "arena: test 6 soak to wave %g\n"
constexpr game::StrImm arena_test_7_cleanup_nl {74533}; // "arena: test 7 cleanup\n"
constexpr game::StrImm arena_test_8_felled_g_monsters {74544}; // "arena: test 8 felled %g monsters\n"
constexpr game::StrImm arena_test_9_the_wave_flow {74557}; // "arena: test 9 the wave flow\n"
constexpr game::StrImm arena_test_g_begin_s_director {75017}; // "arena: test %g begin (%s director)\n"
constexpr game::StrImm arena_test_place {74317}; // "arena_test_place"
constexpr game::StrImm arena_test_stopped_nl {75015}; // "arena: test stopped\n"
constexpr game::StrImm arenapath_s_s_slot_g_size {74844}; // "arenapath: %s %s slot %g size %g: level %.1f there %.1f%s"
constexpr game::StrImm arenapath_sum_s_s_level_1f {74847}; // "arenapath: SUM %s %s: level %.1f there %.1f stall %.1f ca..."
constexpr game::StrImm arenaplan_skill_g_wave_g_foes {74764}; // "arenaplan skill %g wave %g foes %g hash %g\n"
constexpr game::StrImm armed_kind_g_row_s_room {74793}; // "armed kind %g row %s room %g"
constexpr game::StrImm armed_knight {72218}; // "armed_knight"
constexpr game::StrImm armour_from_wave_8_none_at {74594}; // "armour from wave 8: none at 7"
constexpr game::StrImm at_easy_its_armour_comes_on {74414}; // "at Easy its armour comes on wave 3, not 4"
constexpr game::StrImm at_easy_the_arena_waits_longer {74459}; // "at Easy the arena waits longer between waves and between ..."
constexpr game::StrImm at_hard_they_are_shorter {74462}; // "at Hard they are shorter"
constexpr game::StrImm at_impact_0_a_boss_clear {74434}; // "at impact 0 a boss clear offers vr_arena_perk_count's 3"
constexpr game::StrImm at_impact_0_a_boss_is {74399}; // "at impact 0 a boss is vr_arena_boss_health's own bulk at ..."
constexpr game::StrImm at_impact_0_a_boss_wave {74381}; // "at impact 0 a boss wave brings the one it always had"
constexpr game::StrImm at_impact_0_a_clear_is {74433}; // "at impact 0 a clear is 250 times the wave"
constexpr game::StrImm at_impact_0_a_kill_is {74432}; // "at impact 0 a kill is vr_arena_score_kill's 100"
constexpr game::StrImm at_impact_0_a_wave_clear {74430}; // "at impact 0 a wave clear drops vr_arena_medkits_after's 2"
constexpr game::StrImm at_impact_0_an_armour_comes {74431}; // "at impact 0 an armour comes every vr_arena_armor_every's 4"
constexpr game::StrImm at_impact_0_the_gap_is {74380}; // "at impact 0 the gap is vr_arena_boss_every at every skill"
constexpr game::StrImm at_nightmare_it_waits_until_wave {74415}; // "at Nightmare it waits until wave 6"
constexpr game::StrImm at_nightmare_shortest {74463}; // "at Nightmare shortest"
constexpr game::StrImm at_normal_the_beats_are_the {74460}; // "at Normal the beats are the knobs themselves"
constexpr game::StrImm at_normal_wave_5_as_the {74378}; // "at Normal wave 5 as the knob says"
constexpr game::StrImm barrel {61311}; // "barrel"
constexpr game::StrImm barrel_it_went_round_the_barrel {74881}; // "barrel: it went round the barrel (nearest %.1f, touching ..."
constexpr game::StrImm barrel_no_stall_1f_s {74882}; // "barrel: no stall (%.1f s)"
constexpr game::StrImm before_the_run_s_wanted_s {74919}; // "before the run: [%s], wanted [%s]"
constexpr game::StrImm blocked {58493}; // "blocked"
constexpr game::StrImm blocked_it_kept_off_the_east {74879}; // "blocked: it kept off the east flight the crates block"
constexpr game::StrImm boards_differ {74905}; // "(boards differ)"
constexpr game::StrImm bodies_held_it_outlives_its_time {74534}; // "bodies: held, it outlives its time, seen whole"
constexpr game::StrImm bodies_one_held_is_kept_the {74528}; // "bodies: one held is kept, the next oldest fades"
constexpr game::StrImm bodies_one_s_time_is_vr {74529}; // "bodies: one's time is vr_arena_corpse_fade give or take a..."
constexpr game::StrImm bodies_past_vr_arena_corpse_max {74527}; // "bodies: past vr_arena_corpse_max the oldest fades"
constexpr game::StrImm bodies_pulled_by_a_force_grab {74535}; // "bodies: pulled by a force grab, it outlives its time"
constexpr game::StrImm bodies_still_dying_it_outlives_its {74536}; // "bodies: still dying, it outlives its time"
constexpr game::StrImm boss {74568}; // " boss"
constexpr game::StrImm boss_wave {74569}; // " (boss wave)"
constexpr game::StrImm both_of_them_armed_humanoids {74439}; // "both of them armed humanoids"
constexpr game::StrImm both_worth_a_boss_s_tier {74440}; // "both worth a boss's tier"
constexpr game::StrImm budget {75018}; // "budget"
constexpr game::StrImm bullethole {62105}; // "bullethole"
constexpr game::StrImm capped {74845}; // " CAPPED"
constexpr game::StrImm capped_at {74876}; // "CAPPED at"
constexpr game::StrImm classic {75019}; // "classic"
constexpr game::StrImm cleared {58773}; // "cleared"
constexpr game::StrImm combat_qc_s_hook_counted_the {74289}; // "combat.qc's hook counted the fall"
constexpr game::StrImm dais_side {74827}; // "dais side"
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm down {54440}; // "down"
constexpr game::StrImm drops_one_clear_old_it_lies {74538}; // "drops: one clear old, it lies on"
constexpr game::StrImm drops_one_picked_up_goes_at {74531}; // "drops: one picked up goes at the next clear"
constexpr game::StrImm drops_pulled_by_a_force_grab {74537}; // "drops: pulled by a force grab, it outlives its time"
constexpr game::StrImm drops_two_clears_old_they_fade {74532}; // "drops: two clears old they fade, one clear old not"
constexpr game::StrImm e1m1 {56156}; // "e1m1"
constexpr game::StrImm each_felled_dropped_its_gun_by {75001}; // "each felled dropped its gun by it (%g of 3)"
constexpr game::StrImm each_row_of_the_weapon_schedule {74658}; // "each row of the weapon schedule is its own code, the rows..."
constexpr game::StrImm easy_armour_from_wave_7 {74575}; // "Easy: armour from wave 7"
constexpr game::StrImm easy_holds_its_boss_wave_back {74383}; // "Easy holds its boss wave back"
constexpr game::StrImm easy_s_boss_wave_a_wave {74384}; // "Easy's boss wave, a wave later"
constexpr game::StrImm easy_s_next_one {74385}; // "Easy's next one"
constexpr game::StrImm easy_softer_hard_and_nightmare_harder {74472}; // "Easy softer, Hard and Nightmare harder"
constexpr game::StrImm easy_yellow_from_15_red_from {74576}; // "Easy: yellow from 15, red from 25"
constexpr game::StrImm eligible_g_pool_from_g_first {74646}; // "eligible %g pool from %g first seen %g trickle %g pool %g\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm every_foe_s_armour_is_the {74600}; // "every foe's armour is the one the arena gave it"
constexpr game::StrImm every_spawn_was_scanned_g {74673}; // "every spawn was scanned (%g)"
constexpr game::StrImm every_walkable_place_has_the_player {74694}; // "every walkable place has the player's room and floor unde..."
constexpr game::StrImm every_weapon_of_the_schedule_a {75005}; // "every weapon of the schedule a foe drops is the player's ..."
constexpr game::StrImm fists_are_the_first_rung {74249}; // "fists are the first rung"
constexpr game::StrImm fists_in_both_hands {74758}; // "fists in both hands"
constexpr game::StrImm five_messages_seen_on_the_wrist {74982}; // "five messages seen on the wrist (%g)"
constexpr game::StrImm floor {61084}; // "floor"
constexpr game::StrImm foes_left_falls_g_from_g {74937}; // "foes left falls (%g from %g)"
constexpr game::StrImm g_bad_the_line_s_nl {74704}; // "%g bad; the line: %s\n"
constexpr game::StrImm g_big_ones_on_a_boss {74373}; // "%g big ones on a boss wave at skill %g"
constexpr game::StrImm guns_a_foe_s_drop_is {74518}; // "guns: a foe's drop is counted"
constexpr game::StrImm guns_a_foe_s_drop_made {74517}; // "guns: a foe's drop made"
constexpr game::StrImm guns_and_takes_nothing_s_place {74522}; // "guns: and takes nothing's place"
constexpr game::StrImm guns_one_pulled_is_spared_the {74520}; // "guns: one pulled is spared, the next oldest fades"
constexpr game::StrImm guns_one_the_player_dropped_is {74521}; // "guns: one the player dropped is never counted"
constexpr game::StrImm guns_past_vr_arena_gun_max {74519}; // "guns: past vr_arena_gun_max the oldest fades"
constexpr game::StrImm guns_spoils_gone_the_cap_is {74524}; // "guns: Spoils gone, the cap is vr_arena_gun_max again"
constexpr game::StrImm guns_spoils_keeps_twice_vr_arena {74523}; // "guns: Spoils keeps twice vr_arena_gun_max"
constexpr game::StrImm hard_from_wave_2_at_12 {74581}; // "Hard: from wave 2 at 12.5%"
constexpr game::StrImm hard_s {74388}; // "Hard's"
constexpr game::StrImm hard_yellow_from_10_red_from {74582}; // "Hard: yellow from 10, red from 20"
constexpr game::StrImm impact_0 {74468}; // "impact 0"
constexpr game::StrImm impact_1 {74467}; // "impact 1"
constexpr game::StrImm impact_2 {74469}; // "impact 2"
constexpr game::StrImm in_the_run_a_foe_s {74617}; // "in the run a foe's rocket launcher falls: the ogres the w..."
constexpr game::StrImm in_the_run_a_soldier_s {74615}; // "in the run a soldier's launcher this pack has not is out ..."
constexpr game::StrImm in_the_run_an_ammo_box {74618}; // "in the run an ammo box's lightning gun falls"
constexpr game::StrImm in_the_run_mg3_s_super {74616}; // "in the run MG3's super axe follows the pack, not the run"
constexpr game::StrImm in_the_run_s_is_eligible {74614}; // "in the run %s is eligible with the player holding none of it"
constexpr game::StrImm in_view_no_more_buzzes_g {74980}; // "in view: no more buzzes (%g)"
constexpr game::StrImm infect_test_row_g_s_health {74891}; // "infect test: row %g: %s health %g\n"
constexpr game::StrImm info_arena_banner {72402}; // "info_arena_banner"
constexpr game::StrImm info_arena_item {72278}; // "info_arena_item"
constexpr game::StrImm isarenamap_refuses_e1m1 {74908}; // "isarenamap refuses e1m1"
constexpr game::StrImm isarenamap_refuses_no_name {74909}; // "isarenamap refuses no name"
constexpr game::StrImm isarenamap_takes_vrarena {74907}; // "isarenamap takes vrarena"
constexpr game::StrImm item_armor_shard {53901}; // "item_armor_shard"
constexpr game::StrImm its_fade_stalled {74487}; // "its fade stalled"
constexpr game::StrImm its_first_wave_as_written {74791}; // "its first wave as written"
constexpr game::StrImm its_humanoids_hold_its_g_tier {74633}; // "its humanoids hold its %g tier-2 and tier-3 guns (%g hold..."
constexpr game::StrImm its_medkits_do_not_thin_out {74404}; // "its medkits do not thin out with the wave (skill %g)"
constexpr game::StrImm its_preset_loaded_g_waves {74790}; // "its preset loaded (%g waves)"
constexpr game::StrImm its_second_big_one_is_the {74392}; // "its second big one is the flagged half one"
constexpr game::StrImm late {74873}; // "late"
constexpr game::StrImm late_on_its_way_when_the {74880}; // "late: on its way when the crates came, it found another way"
constexpr game::StrImm let_go_of_they_fade_out {74540}; // "let go of, they fade out and go"
constexpr game::StrImm lightning_is_the_third_rung {74255}; // "lightning is the third rung"
constexpr game::StrImm monster {57159}; // "monster_"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm more_of_the_first_waves_humanoids {74335}; // "more of the first waves' humanoids come unarmed at Easy, ..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n10 {58874}; // "10"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm n12 {74191}; // "12"
constexpr game::StrImm n1_25 {74190}; // "1.25"
constexpr game::StrImm n1_75 {74492}; // "1.75"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n2031 {74267}; // "2031"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n32 {74719}; // "32"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm n4242 {74763}; // "4242"
constexpr game::StrImm n5 {60847}; // "5"
constexpr game::StrImm n50 {63538}; // "50"
constexpr game::StrImm n5000 {74721}; // "5000"
constexpr game::StrImm n7 {58852}; // "7"
constexpr game::StrImm n8 {56223}; // "8"
constexpr game::StrImm n99 {74455}; // "99"
constexpr game::StrImm nail_box_drops_disabled {74902}; // "nail box, drops disabled"
constexpr game::StrImm nail_box_nailgun {74894}; // "nail box, nailgun"
constexpr game::StrImm nail_box_nailgun_and_super_nailgun {74896}; // "nail box, nailgun and super nailgun"
constexpr game::StrImm nail_box_no_nail_weapon {74892}; // "nail box, no nail weapon"
constexpr game::StrImm navprops_phase_g_g_props_blocking {74885}; // "navprops: phase %g: %g props blocking, settled in %.2f s\n"
constexpr game::StrImm navprops_room_g_crates_blocking_in {74886}; // "navprops: room: %g crates blocking in %g batches; rebuild..."
constexpr game::StrImm navprops_room_g_rebuilds_in_the {74889}; // "navprops: room: %g rebuilds in the quiet 5 s\n"
constexpr game::StrImm navprops_s_s_1f_s_east {74874}; // "navprops: %s: %s %.1f s, east flight %g, nearest the barr..."
constexpr game::StrImm nextthink_in_g_born_g_now {74486}; // " nextthink in %g, born %g, now %g\n"
constexpr game::StrImm nightmare_3_plates_at_4_all {74585}; // "Nightmare: 3 plates at 4, all ten at 18"
constexpr game::StrImm nightmare_brings_two_at_once {74389}; // "Nightmare brings two at once"
constexpr game::StrImm nightmare_from_wave_2_at_15 {74583}; // "Nightmare: from wave 2 at 15%"
constexpr game::StrImm nightmare_yellow_from_8_red_from {74584}; // "Nightmare: yellow from 8, red from 18"
constexpr game::StrImm no_ammunition_at_the_start_shells {74756}; // "no ammunition at the start (shells %g, nails %g, rockets ..."
constexpr game::StrImm no_arena_runs_in_e1m1 {74910}; // "no arena runs in e1m1"
constexpr game::StrImm no_armour_between {74246}; // "no armour between"
constexpr game::StrImm no_board {74904}; // "(no board)"
constexpr game::StrImm no_boss_wave_on_wave_5 {74375}; // "no boss wave on wave 5 at Easy"
constexpr game::StrImm no_broken_guns_no_body_not {74509}; // "no broken guns (no body, not to be taken, a stalled fade,..."
constexpr game::StrImm no_death_knight_before_wave_16 {74232}; // "no death knight before wave 16"
constexpr game::StrImm no_death_knight_before_wave_g {74365}; // "no death knight before wave %g at skill %g"
constexpr game::StrImm no_dog_before_wave_6 {74229}; // "no dog before wave 6"
constexpr game::StrImm no_dog_before_wave_g_at {74362}; // "no dog before wave %g at skill %g"
constexpr game::StrImm no_fiend_before_wave_12 {74231}; // "no fiend before wave 12"
constexpr game::StrImm no_fiend_before_wave_g_at {74364}; // "no fiend before wave %g at skill %g"
constexpr game::StrImm no_knight_before_wave_4 {74228}; // "no knight before wave 4"
constexpr game::StrImm no_more_bodies_lie_than_vr {74501}; // "no more bodies lie than vr_arena_corpse_max"
constexpr game::StrImm no_more_of_the_foes_guns {74502}; // "no more of the foes' guns lie than vr_arena_gun_max"
constexpr game::StrImm no_ogre_before_wave_8 {74230}; // "no ogre before wave 8"
constexpr game::StrImm no_ogre_before_wave_g_at {74363}; // "no ogre before wave %g at skill %g"
constexpr game::StrImm no_place_on_top_of_a {74698}; // "no place on top of a 48-high cover (%g)"
constexpr game::StrImm no_rigid_body {74489}; // "no rigid body"
constexpr game::StrImm no_spawn_overlapped_anything_g_did {74674}; // "no spawn overlapped anything (%g did)"
constexpr game::StrImm no_such_arena_test {75020}; // "no such arena test"
constexpr game::StrImm no_unarmed_grunt_at_wave_3 {74338}; // "no unarmed grunt at wave 3 at Nightmare"
constexpr game::StrImm no_unarmed_grunt_at_wave_4 {74339}; // "no unarmed grunt at wave 4 at Nightmare"
constexpr game::StrImm no_wave_stalled {74499}; // "no wave stalled"
constexpr game::StrImm no_zombie_before_wave_2 {74227}; // "no zombie before wave 2"
constexpr game::StrImm none_is_outlined_nearer_than_5000 {74722}; // "none is outlined nearer than 5000 (%g)"
constexpr game::StrImm normal_0_at_3_10_at {74578}; // "Normal: 0 at 3, 10% at 4, 34% at 12, 58% at 20, the cap b..."
constexpr game::StrImm normal_armour_from_wave_4 {74577}; // "Normal: armour from wave 4"
constexpr game::StrImm normal_is_always_as_the_knobs {74470}; // "Normal is always as the knobs say"
constexpr game::StrImm normal_no_trickle_wave_is_short {74656}; // "Normal: no trickle wave is short of humanoids"
constexpr game::StrImm normal_plates_2_at_4_3 {74580}; // "Normal: plates 2 at 4, 3 at 7, 4 at 10, all ten from 28"
constexpr game::StrImm normal_s_boss_wave {74386}; // "Normal's boss wave"
constexpr game::StrImm normal_wave_5_s_enforcer_boss {74589}; // "Normal: wave 5's enforcer boss wears yellow, 6 plates"
constexpr game::StrImm normal_yellow_from_12_red_from {74579}; // "Normal: yellow from 12, red from 22"
constexpr game::StrImm not_to_be_taken_no_hand {74488}; // "not to be taken (no hand touch or force grab), not fading"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm nothing_in_the_hands_counter {74757}; // "nothing in the hands' counter"
constexpr game::StrImm nothing_past_the_bottom_rungs_before {74226}; // "nothing past the bottom rungs before wave 3"
constexpr game::StrImm off_every_message_in_the_view {74983}; // "off: every message in the view (%g of %g)"
constexpr game::StrImm off_no_foe_is_marked {74723}; // "off: no foe is marked"
constexpr game::StrImm off_no_image_kept {74946}; // "off: no image kept"
constexpr game::StrImm off_none_is_outlined_g {74724}; // "off: none is outlined (%g)"
constexpr game::StrImm off_none_on_the_wrist_g {74984}; // "off: none on the wrist (%g)"
constexpr game::StrImm off_the_arena_the_cleanup_marks {74547}; // "off the arena the cleanup marks nothing"
constexpr game::StrImm off_the_boards_are_empty_s {74945}; // "off: the boards are empty: [%s]"
constexpr game::StrImm on_again_s_wanted_s {74947}; // "on again: [%s], wanted [%s]"
constexpr game::StrImm on_an_arena_message_showed_in {74971}; // "on: an arena message showed in the middle of the view (%g)"
constexpr game::StrImm one_boss_on_a_boss_wave {74234}; // "one boss on a boss wave"
constexpr game::StrImm only_what_it_can_make_a {74788}; // "only what it can make: a dog (%g foes)"
constexpr game::StrImm open {74872}; // "open"
constexpr game::StrImm out_of_the_run_a_foe {74622}; // "out of the run a foe keeps its launcher to itself until a..."
constexpr game::StrImm out_of_the_run_the_rocket {74621}; // "out of the run the rocket launcher is owned-or-nothing again"
constexpr game::StrImm out_of_view_the_clear_buzzed {74974}; // "out of view: the clear buzzed once (%g)"
constexpr game::StrImm out_of_view_the_clear_not {74975}; // "out of view: the clear not shown (%g frames)"
constexpr game::StrImm owner_s_health_g_alpha_g {74485}; // " owner %s (health %g), alpha %g, fade %g, flags %g, solid..."
constexpr game::StrImm past_its_end_its_last_wave {74774}; // "past its end: its last wave"
constexpr game::StrImm perk_s {74931}; // "perk: [%s]"
constexpr game::StrImm phase_g_the_mesh_never_settled {74884}; // "phase %g: the mesh never settled (%g blocking, %g left to..."
constexpr game::StrImm pixels_and_not_red_g {74955}; // "pixels: and not red (%g)"
constexpr game::StrImm pixels_and_the_frame_g {74952}; // "pixels: and the frame (%g)"
constexpr game::StrImm pixels_cleared_is_up_g {74954}; // "pixels: CLEARED is up (%g)"
constexpr game::StrImm pixels_drawn_again {74948}; // "pixels: drawn again"
constexpr game::StrImm pixels_no_foes_bar_between_waves {74925}; // "pixels: no foes' bar between waves (%g)"
constexpr game::StrImm pixels_nor_the_score_s {74929}; // "pixels: nor the score's"
constexpr game::StrImm pixels_nothing_runs_over_between_the {74924}; // "pixels: nothing runs over between the tiles (%g)"
constexpr game::StrImm pixels_the_bar_falls_g_from {74942}; // "pixels: the bar falls (%g from %g)"
constexpr game::StrImm pixels_the_foes_bar_is_full {74936}; // "pixels: the foes' bar is full (%g)"
constexpr game::StrImm pixels_the_foes_number_changes {74940}; // "pixels: the foes' number changes"
constexpr game::StrImm pixels_the_frame_is_lit_g {74921}; // "pixels: the frame is lit (%g)"
constexpr game::StrImm pixels_the_middle_changes_with_the {74927}; // "pixels: the middle changes with the seconds"
constexpr game::StrImm pixels_the_middle_has_its_seconds {74923}; // "pixels: the middle has its seconds (%g)"
constexpr game::StrImm pixels_the_middle_has_its_word {74932}; // "pixels: the middle has its word (%g)"
constexpr game::StrImm pixels_the_score_s_does {74941}; // "pixels: the score's does"
constexpr game::StrImm pixels_the_time_s_row_changes {74944}; // "pixels: the time's row changes"
constexpr game::StrImm pixels_the_wave_s_tile_changes {74950}; // "pixels: the wave's tile changes"
constexpr game::StrImm pixels_the_wave_s_tile_doesn {74928}; // "pixels: the wave's tile doesn't"
constexpr game::StrImm pixels_the_wave_s_tile_has {74922}; // "pixels: the wave's tile has its dashes (%g)"
constexpr game::StrImm pixels_the_wave_s_tile_has_2 {74935}; // "pixels: the wave's tile has its number"
constexpr game::StrImm pixels_you_fell_is_red_g {74951}; // "pixels: YOU FELL is red (%g)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_w_medkit_mdl {74530}; // "progs/w_medkit.mdl"
constexpr game::StrImm room_no_rebuild_while_the_crates {74888}; // "room: no rebuild while the crates lie (%g)"
constexpr game::StrImm room_the_main_thread_s_part {74887}; // "room: the main thread's part of a rebuild under 2 ms (%.2f)"
constexpr game::StrImm s_armed_and_armoured_armed_g {74812}; // "%s: armed and armoured (armed %g, type %g)"
constexpr game::StrImm s_arrives_at_wave_g_at {74333}; // "%s arrives at wave %g at skill %g (got %g)"
constexpr game::StrImm s_at_easy {74324}; // "%s at Easy"
constexpr game::StrImm s_at_hard {74326}; // "%s at Hard"
constexpr game::StrImm s_at_nightmare {74327}; // "%s at Nightmare"
constexpr game::StrImm s_at_normal {74325}; // "%s at Normal"
constexpr game::StrImm s_at_skill_g_plans_g {74329}; // "%s at skill %g plans %g foes (want %g)"
constexpr game::StrImm s_code_g_a_grunt_given {75007}; // "%s (code %g): a grunt given it holds it"
constexpr game::StrImm s_code_g_dropped_it_lies {75011}; // "%s (code %g): dropped, it lies on the floor"
constexpr game::StrImm s_code_g_its_grunt_felled {75008}; // "%s (code %g): its grunt felled (health %g)"
constexpr game::StrImm s_code_g_taken_the_main {75012}; // "%s (code %g): taken, the main hand holds it (weapon %g fl..."
constexpr game::StrImm s_every_armour_the_cuirass_the {74573}; // "%s: every armour the cuirass, the helmet and %g plates in..."
constexpr game::StrImm s_every_type_within_the_table {74572}; // "%s: every type within the table's (best %g)"
constexpr game::StrImm s_fired_its_weapon_g_at {74997}; // "%s fired its weapon %g at the player (%g shots)"
constexpr game::StrImm s_fires_in_the_player_s {75010}; // "%s fires in the player's hand (%g -> %g rounds)"
constexpr game::StrImm s_g_armoured_the_table_says {74571}; // "%s: %g armoured, the table says %g"
constexpr game::StrImm s_given_weapon_g_holds_it {74989}; // "%s given weapon %g holds it (%g, %s)"
constexpr game::StrImm s_his_plates_shed {74814}; // "%s: his plates shed"
constexpr game::StrImm s_his_weapon_fell_the_armed {74813}; // "%s: his weapon fell, the armed layer gone (look %g)"
constexpr game::StrImm s_is_an_arena_map {74916}; // "%s is an arena map"
constexpr game::StrImm s_it_came_up_the_east {74878}; // "%s: it came up the east flight"
constexpr game::StrImm s_it_comes_loaded_g {75014}; // "%s: it comes loaded (%g)"
constexpr game::StrImm s_its_plan_of_g_foes {74370}; // "%s: its plan of %g foes stays under the cap"
constexpr game::StrImm s_its_words_in_the_hologram {74968}; // "%s: its words in the hologram's image (ink %g)"
constexpr game::StrImm s_nail_pistol_g_in_g {74962}; // "%s: nail pistol %g in %g boxes (expected %g)"
constexpr game::StrImm s_no_nail_pistol_g {74961}; // "%s: no nail pistol (%g)"
constexpr game::StrImm s_no_revolver_g {74963}; // "%s: no revolver (%g)"
constexpr game::StrImm s_no_room_he_doesn_t {74815}; // "%s: no room: he doesn't rise, counted (health %g, kills +%g)"
constexpr game::StrImm s_revolver_g_in_g_boxes {74964}; // "%s: revolver %g in %g boxes (expected %g)"
constexpr game::StrImm s_rose_as_s_s_health {74816}; // "%s: rose as %s (%s, health %g, kills +%g)"
constexpr game::StrImm s_runs_the_arena_its_name {74789}; // "%s runs the arena: its name is assigned"
constexpr game::StrImm s_s_all_got_to_him {74849}; // "%s %s: all got to him inside %g s (%g did not)"
constexpr game::StrImm s_s_all_reached_his_level {74848}; // "%s %s: all reached his level inside %g s (%g did not)"
constexpr game::StrImm s_s_stops_g_out_of {74726}; // "%s: %s stops %g out of the wall (at %g up; want 16)"
constexpr game::StrImm s_the_best_type_turns_up {74574}; // "%s: the best type turns up"
constexpr game::StrImm s_the_knight_reached_him_inside {74877}; // "%s: the knight reached him inside %g s"
constexpr game::StrImm s_up_and_running_a_moment {74817}; // "%s: up and running a moment later (%s health %g solid %g ..."
constexpr game::StrImm s_wave_g_at_skill_g {74369}; // "%s: wave %g at skill %g plans %g bosses (want %g)"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm seed_g_pick_g_found_a {74684}; // "seed %g: pick %g found a place"
constexpr game::StrImm seed_g_pick_g_off_the {74685}; // "seed %g: pick %g off the player"
constexpr game::StrImm seed_g_picks_g_and_g {74688}; // "seed %g: picks %g and %g apart"
constexpr game::StrImm shambler {55683}; // "shambler"
constexpr game::StrImm shell_box_a_revolver_only {74901}; // "shell box, a revolver only"
constexpr game::StrImm shell_box_always_nothing_held {74903}; // "shell box, always, nothing held"
constexpr game::StrImm shell_box_no_super_shotgun_no {74898}; // "shell box, no super shotgun, no revolver"
constexpr game::StrImm shell_box_super_shotgun {74899}; // "shell box, super shotgun"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm skill_g_each_of_its_g {74588}; // "skill %g: each of its %g humanoid bosses a type above its..."
constexpr game::StrImm skill_g_every_humanoid_s_gun {74653}; // "skill %g: every humanoid's gun is one of the table's (%g ..."
constexpr game::StrImm skill_g_every_trickle_wave_carries {74654}; // "skill %g: every trickle wave carries the table's count (%..."
constexpr game::StrImm skill_g_no_gun_before_its {74652}; // "skill %g: no gun before its wave (%g seen)"
constexpr game::StrImm skill_g_no_plan_armours_a {74586}; // "skill %g: no plan armours a foe before wave %g"
constexpr game::StrImm skill_g_only_grunts_and_enforcers {74587}; // "skill %g: only grunts and enforcers are armoured"
constexpr game::StrImm skill_g_s_a_bottom_rung {74649}; // "skill %g: %s (a bottom rung) comes"
constexpr game::StrImm skill_g_s_first_at_wave {74648}; // "skill %g: %s first at wave %g, the table's %g"
constexpr game::StrImm skill_g_s_not_in_this {74647}; // "skill %g: %s (not in this game) never comes"
constexpr game::StrImm skill_g_the_bosses_keep_their {74655}; // "skill %g: the bosses keep their own picks"
constexpr game::StrImm skill_g_the_countdown_beeped_6 {74683}; // "skill %g: the countdown beeped 6 times"
constexpr game::StrImm skill_g_the_countdown_is_5 {74680}; // "skill %g: the countdown is 5 s"
constexpr game::StrImm skill_g_the_countdown_said_5 {74681}; // "skill %g: the countdown said 5 lines"
constexpr game::StrImm skill_g_the_nail_pistol_first {74650}; // "skill %g: the nail pistol first at wave 2 (its own plan)"
constexpr game::StrImm skill_g_the_rest_is_g {74678}; // "skill %g: the rest is %g s"
constexpr game::StrImm skill_g_the_shotgun_first_at {74651}; // "skill %g: the shotgun first at wave 3"
constexpr game::StrImm skill_g_wave_g_s_s {74567}; // "skill %g wave %g%s%s"
constexpr game::StrImm some_picks_land_up_high_g {74700}; // "some picks land up high (%g of 18)"
constexpr game::StrImm stair {74824}; // "stair"
constexpr game::StrImm stair_foot {74825}; // "stair foot"
constexpr game::StrImm stall_1f_last_at_v_ended {74867}; // " stall %.1f last at %v ended %v\n"
constexpr game::StrImm stall_1f_last_at_v_s {74846}; // " stall %.1f last at %v (%s) ended %v\n"
constexpr game::StrImm still_none_until_a_hand_takes {74761}; // "still none until a hand takes some"
constexpr game::StrImm test_10_needs_the_arena_vrarena {74596}; // "test 10 needs the arena (vrarena, or vr_arena 1)"
constexpr game::StrImm test_11_needs_a_map_that {74620}; // "test 11 needs a map that is not an arena map: its name al..."
constexpr game::StrImm test_11_needs_a_player {74628}; // "test 11 needs a player"
constexpr game::StrImm test_11_needs_the_arena_running {74627}; // "test 11 needs the arena running (vrtesthall with vr_arena 1)"
constexpr game::StrImm test_13_needs_the_arena_vrarena {74664}; // "test 13 needs the arena (vrarena)"
constexpr game::StrImm test_13_needs_vrarena_s_places {74665}; // "test 13 needs vrarena's places and a player"
constexpr game::StrImm test_14_needs_the_arena {74675}; // "test 14 needs the arena"
constexpr game::StrImm test_15_needs_the_arena_vrarena {74712}; // "test 15 needs the arena (vrarena)"
constexpr game::StrImm test_16_needs_the_arena_vrarena {74713}; // "test 16 needs the arena (vrarena)"
constexpr game::StrImm test_17_needs_the_arena_vrarena {74727}; // "test 17 needs the arena (vrarena)"
constexpr game::StrImm test_19_needs_the_arena_vrarena {74759}; // "test 19 needs the arena (vrarena)"
constexpr game::StrImm test_2_needs_a_player_in {74281}; // "test 2 needs a player in the map"
constexpr game::StrImm test_2_needs_the_arena_on {74279}; // "test 2 needs the arena on (vr_arena 1)"
constexpr game::StrImm test_36_needs_the_arena_on {74828}; // "test 36 needs the arena on (map vrarena)"
constexpr game::StrImm test_37_lost_its_player {74959}; // "test 37 lost its player"
constexpr game::StrImm test_37_needs_a_player {74956}; // "test 37 needs a player"
constexpr game::StrImm test_37_runs_off_the_arena {74957}; // "test 37 runs off the arena (map e1m1)"
constexpr game::StrImm test_38_needs_an_arena_map {74915}; // "test 38 needs an arena map"
constexpr game::StrImm test_39_needs_an_arena_map {74970}; // "test 39 needs an arena map"
constexpr game::StrImm test_3_needs_the_arena_on {74296}; // "test 3 needs the arena on (vr_arena 1)"
constexpr game::StrImm test_40_needs_a_player {75003}; // "test 40 needs a player"
constexpr game::StrImm test_40_needs_the_arena_running {75002}; // "test 40 needs the arena running (vrarena)"
constexpr game::StrImm test_41_needs_the_arena_on {74856}; // "test 41 needs the arena on (map vrarena)"
constexpr game::StrImm test_42_needs_the_arena_running {74985}; // "test 42 needs the arena running (vrarena) and a player"
constexpr game::StrImm test_43_needs_the_arena_on {74883}; // "test 43 needs the arena on (map vrarena)"
constexpr game::StrImm test_4_needs_the_arena_on {74307}; // "test 4 needs the arena on (vr_arena 1)"
constexpr game::StrImm test_5_s_live_boss_wave {74435}; // "test 5's live boss wave needs the arena on (vr_arena 1)"
constexpr game::StrImm test_6_needs_the_arena_vrarena {74510}; // "test 6 needs the arena (vrarena, or vr_arena 1)"
constexpr game::StrImm test_7_needs_a_player {74526}; // "test 7 needs a player"
constexpr game::StrImm test_7_needs_the_arena_vrarena {74525}; // "test 7 needs the arena (vrarena, or vr_arena 1)"
constexpr game::StrImm test_8_needs_a_map_with {74541}; // "test 8 needs a map with no arena (e1m1)"
constexpr game::StrImm test_8_needs_a_player {74542}; // "test 8 needs a player"
constexpr game::StrImm test_9_needs_the_arena_vrarena {74548}; // "test 9 needs the arena (vrarena, or vr_arena 1)"
constexpr game::StrImm test_g_over {72487}; // "test %g over:"
constexpr game::StrImm the_ammo_box_chance_multiplier_is {74958}; // "the ammo box chance multiplier is at its default 1 (a tun..."
constexpr game::StrImm the_arena_jumped_to_its_boss {74298}; // "the arena jumped to its boss wave"
constexpr game::StrImm the_arena_s_walkable_places_found {74692}; // "the arena's walkable places found (%g)"
constexpr game::StrImm the_arena_went_on_to_wave {74294}; // "the arena went on to wave 2"
constexpr game::StrImm the_armour_never_moves_the_plan {74591}; // "the armour never moves the plan's guns (its own stream)"
constexpr game::StrImm the_armoured_boss_s_kill_pays {74604}; // "the armoured boss's kill pays %g (got %g)"
constexpr game::StrImm the_bad_preset_still_plays_waves {74787}; // "the bad preset still plays: waves %g, skipped %g, foes %g"
constexpr game::StrImm the_boss_cadence {74233}; // "the boss cadence"
constexpr game::StrImm the_boss_came_in_after_the {74301}; // "the boss came in after the foes planned ahead of it"
constexpr game::StrImm the_boss_enforcer_in_yellow_6 {74603}; // "the boss enforcer in yellow, 6 plates"
constexpr game::StrImm the_boss_holds_a_gun {74305}; // "the boss holds a gun"
constexpr game::StrImm the_boss_is_an_armed_humanoid {74303}; // "the boss is an armed humanoid"
constexpr game::StrImm the_boss_is_worth_a_boss {74304}; // "the boss is worth a boss's tier"
constexpr game::StrImm the_boss_wave_comes_on_wave {74376}; // "the boss wave comes on wave 6 at Easy"
constexpr game::StrImm the_boss_wave_respects_the_field {74306}; // "the boss wave respects the field's cap"
constexpr game::StrImm the_boss_waves_are_the_ones {74772}; // "the boss waves are the ones with a boss"
constexpr game::StrImm the_cards_up_the_board_says {74930}; // "the cards up: the board says so"
constexpr game::StrImm the_clock_stopped {74953}; // "the clock stopped"
constexpr game::StrImm the_countdown {74972}; // "the countdown"
constexpr game::StrImm the_countdown_falls_s {74926}; // "the countdown falls: [%s]"
constexpr game::StrImm the_death_knight_boss {74991}; // "the death knight boss"
constexpr game::StrImm the_death_knight_boss_wears_red {74993}; // "the death knight boss wears red armour (type %g)"
constexpr game::StrImm the_death_knights {74479}; // "the death knights"
constexpr game::StrImm the_death_knights_at_impact_2 {74482}; // "the death knights at impact 2"
constexpr game::StrImm the_death_knights_at_impact_4 {74483}; // "the death knights at impact 4 (wave 2 is the floor)"
constexpr game::StrImm the_dogs {74476}; // "the dogs"
constexpr game::StrImm the_factor_is_never_below_0 {74471}; // "the factor is never below 0"
constexpr game::StrImm the_fall_s_monster_stops_being {74272}; // "the fall's monster stops being counted"
constexpr game::StrImm the_felled_monsters_left_bodies {74546}; // "the felled monsters left bodies"
constexpr game::StrImm the_field_s_cap_held_across {74295}; // "the field's cap held across the waves"
constexpr game::StrImm the_field_s_cap_is_held {74286}; // "the field's cap is held"
constexpr game::StrImm the_fiends {74478}; // "the fiends"
constexpr game::StrImm the_fiends_at_impact_0 {74481}; // "the fiends at impact 0"
constexpr game::StrImm the_first_card_taken {74978}; // "the first card taken"
constexpr game::StrImm the_grenade_launcher {74609}; // "the grenade launcher"
constexpr game::StrImm the_heavier_armour_from_wave_12 {74247}; // "the heavier armour from wave 12"
constexpr game::StrImm the_high_places_are_above_the {74316}; // "the high places are above the ground ones"
constexpr game::StrImm the_high_places_are_walked_to {74695}; // "the high places are walked to (%g)"
constexpr game::StrImm the_infected_enforcer_rose_a_shambler {74781}; // "the infected enforcer rose a shambler, the same foe, no k..."
constexpr game::StrImm the_knights {74475}; // "the knights"
constexpr game::StrImm the_ladder_s_second_rung {74473}; // "the ladder's second rung"
constexpr game::StrImm the_ladder_s_third_rung {74474}; // "the ladder's third rung"
constexpr game::StrImm the_light_armour_still_comes {74248}; // "the light armour still comes"
constexpr game::StrImm the_lightning_gun {74611}; // "the lightning gun"
constexpr game::StrImm the_map_grows_no_faster_than {74500}; // "the map grows no faster than a wave clear's drops"
constexpr game::StrImm the_map_places_banners_g {74918}; // "the map places banners (%g)"
constexpr game::StrImm the_map_s_list_of_texts {74914}; // "the map's list of texts is empty: nothing to draw (next h..."
constexpr game::StrImm the_map_s_monsters_felled {74543}; // "the map's monsters felled"
constexpr game::StrImm the_medkits_are_in_the_map {74292}; // "the medkits are in the map"
constexpr game::StrImm the_nail_gun {74607}; // "the nail gun"
constexpr game::StrImm the_new_rows_tiers_the_revolver {74659}; // "the new rows' tiers: the revolver and the rifles the seco..."
constexpr game::StrImm the_next_wave_s_seconds_g {74920}; // "the next wave's seconds (%g)"
constexpr game::StrImm the_ogres {74477}; // "the ogres"
constexpr game::StrImm the_picks_differ_seed_to_seed {74699}; // "the picks differ seed to seed (%g of 12 the same)"
constexpr game::StrImm the_place_it_fell_back_to {74320}; // "the place it fell back to has ground under it"
constexpr game::StrImm the_player_died {74994}; // "the player died"
constexpr game::StrImm the_pool_at_easy_is_the {74553}; // "the pool at Easy is the difficulty's share of it (6 is 4)"
constexpr game::StrImm the_pool_at_nightmare_is_the {74554}; // "the pool at Nightmare is the difficulty's share of it (6 ..."
constexpr game::StrImm the_pool_grows_6_7_8 {74551}; // "the pool grows 6, 7, 8 and stops at the field's cap"
constexpr game::StrImm the_preset_s_waves_g_skipped {74766}; // "the preset's waves %g, skipped %g, foes %g"
constexpr game::StrImm the_riser_s_fall_is_the {74779}; // "the riser's fall is the kill"
constexpr game::StrImm the_rocket_launcher {74610}; // "the rocket launcher"
constexpr game::StrImm the_run_leaves_the_player_with {74613}; // "the run leaves the player with no %s (its map has no pick..."
constexpr game::StrImm the_same_death_knight_twice_where {74394}; // "the same death knight twice where its boss is one"
constexpr game::StrImm the_same_fall_is_not_scored {74274}; // "the same fall is not scored twice"
constexpr game::StrImm the_same_kind_of_big_one {74441}; // "the same kind of big one"
constexpr game::StrImm the_same_ogre_twice {74393}; // "the same ogre twice"
constexpr game::StrImm the_same_place_empty_is_free {74667}; // "the same place empty is free"
constexpr game::StrImm the_same_seed_draws_the_same {74266}; // "the same seed draws the same ladder twice"
constexpr game::StrImm the_same_seed_picks_the_same {74701}; // "the same seed picks the same places"
constexpr game::StrImm the_score_rises_g_from_g {74938}; // "the score rises (%g from %g)"
constexpr game::StrImm the_second_rung_arrives_at_wave {74366}; // "the second rung arrives at wave %g (its gate %g) at skill %g"
constexpr game::StrImm the_shotgun_fades_from_the_pool {74661}; // "the shotgun fades from the pool as the waves go, never to..."
constexpr game::StrImm the_skill_s_own_roll_was {74601}; // "the skill's own roll was held for every wave foe (no doub..."
constexpr game::StrImm the_soak_reached_its_last_wave {74498}; // "the soak reached its last wave"
constexpr game::StrImm the_soak_s_blow {74491}; // "the soak's blow"
constexpr game::StrImm the_step_s_box_is_clear {74669}; // "the step's box is clear"
constexpr game::StrImm the_super_nail_gun {74608}; // "the super nail gun"
constexpr game::StrImm the_super_shotgun {60091}; // "the super shotgun"
constexpr game::StrImm the_test_timed_out {75021}; // "the test timed out"
constexpr game::StrImm the_third_rung_arrives_too_at {74367}; // "the third rung arrives too at skill %g"
constexpr game::StrImm the_third_rung_comes_once_the {74235}; // "the third rung comes once the waves reach it"
constexpr game::StrImm the_tower_tops_and_the_wall {74696}; // "the tower tops and the wall walk are among them (highest %g)"
constexpr game::StrImm the_two_kinds_of_place_are {74314}; // "the two kinds of place are not the same place"
constexpr game::StrImm the_unarmed_share_stays_a_share {74336}; // "the unarmed share stays a share"
constexpr game::StrImm the_unarmed_window_of_the_early {74480}; // "the unarmed window of the early waves"
constexpr game::StrImm the_walk_ended_before_its_cap {74693}; // "the walk ended before its cap"
constexpr game::StrImm the_wave_changes_s_wanted_s {74949}; // "the wave changes: [%s], wanted [%s]"
constexpr game::StrImm the_wave_clear_made_its_medkits {74291}; // "the wave clear made its medkits"
constexpr game::StrImm the_wave_clear_s_bonus_was {74293}; // "the wave clear's bonus was paid"
constexpr game::StrImm the_wave_s_foes_come_in {74323}; // "the wave's foes come in upright (no pitch, no roll)"
constexpr game::StrImm the_wave_waits_for_the_riser {74782}; // "the wave waits for the riser"
constexpr game::StrImm the_waves_from_18_on_bring {74626}; // "the waves from 18 on bring %g tier-2 and %g tier-3 humano..."
constexpr game::StrImm their_bulk_g_and_g_want {74442}; // "their bulk %g and %g (want 151 and 76)"
constexpr game::StrImm there_in {74875}; // "there in"
constexpr game::StrImm there_is_a_player {74755}; // "there is a player"
constexpr game::StrImm three_of_the_wave_left_g {74714}; // "three of the wave left (%g)"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm time_runs_s_wanted_s {74943}; // "time runs: [%s], wanted [%s]"
constexpr game::StrImm top {58652}; // "top"
constexpr game::StrImm towerpath_capped_g_of_g_nl {74869}; // "towerpath: capped %g of %g\n"
constexpr game::StrImm towerpath_s_s_tower_g_size {74866}; // "towerpath: %s %s tower %g size %g: level %.1f there %.1f%s"
constexpr game::StrImm towerpath_sum_s_s_level_1f {74868}; // "towerpath: SUM %s %s: level %.1f there %.1f stall %.1f ca..."
constexpr game::StrImm two_clears_supplies_land_apart {74711}; // "two clears' supplies land apart"
constexpr game::StrImm two_even_where_its_boss_is {74391}; // "two even where its boss is a death knight"
constexpr game::StrImm two_medkits_after_a_wave {74243}; // "two medkits after a wave"
constexpr game::StrImm two_of_the_wave_left_g {74717}; // "two of the wave left (%g)"
constexpr game::StrImm two_on_every_boss_wave_there {74390}; // "two on every boss wave there"
constexpr game::StrImm up {54791}; // "up"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
constexpr game::StrImm vr_agarmor_skill1 {51200}; // "vr_agarmor_skill1"
constexpr game::StrImm vr_agrunt_flaregun {51280}; // "vr_agrunt_flaregun"
constexpr game::StrImm vr_ammobox_drops {51552}; // "vr_ammobox_drops"
constexpr game::StrImm vr_ar_debris {57979}; // "vr_ar_debris"
constexpr game::StrImm vr_arena {51555}; // "vr_arena"
constexpr game::StrImm vr_arena_alive_grow {51557}; // "vr_arena_alive_grow"
constexpr game::StrImm vr_arena_alive_grow_0_the {74552}; // "vr_arena_alive_grow 0: the pool never grows"
constexpr game::StrImm vr_arena_alive_max {51558}; // "vr_arena_alive_max"
constexpr game::StrImm vr_arena_armor_every {51559}; // "vr_arena_armor_every"
constexpr game::StrImm vr_arena_armor_every_0_no {74265}; // "vr_arena_armor_every 0: no armour"
constexpr game::StrImm vr_arena_armor_every_0_no_2 {74422}; // "vr_arena_armor_every 0: no armour at any skill"
constexpr game::StrImm vr_arena_banners {51560}; // "vr_arena_banners"
constexpr game::StrImm vr_arena_boss_every {51561}; // "vr_arena_boss_every"
constexpr game::StrImm vr_arena_boss_every_0_means {74382}; // "vr_arena_boss_every 0 means no boss waves at any skill"
constexpr game::StrImm vr_arena_boss_every_0_no {74260}; // "vr_arena_boss_every 0: no boss waves"
constexpr game::StrImm vr_arena_boss_every_3_wave {74261}; // "vr_arena_boss_every 3: wave 3 has a boss"
constexpr game::StrImm vr_arena_boss_every_3_wave_2 {74262}; // "vr_arena_boss_every 3: wave 4 has none"
constexpr game::StrImm vr_arena_boss_health {51562}; // "vr_arena_boss_health"
constexpr game::StrImm vr_arena_boss_health_2_times {74400}; // "vr_arena_boss_health 2 times Nightmare's 1.5"
constexpr game::StrImm vr_arena_burst {51563}; // "vr_arena_burst"
constexpr game::StrImm vr_arena_corpse_fade {51564}; // "vr_arena_corpse_fade"
constexpr game::StrImm vr_arena_corpse_max {51565}; // "vr_arena_corpse_max"
constexpr game::StrImm vr_arena_countdown {51566}; // "vr_arena_countdown"
constexpr game::StrImm vr_arena_foe_armor {51569}; // "vr_arena_foe_armor"
constexpr game::StrImm vr_arena_foe_armor_0_nobody {74590}; // "vr_arena_foe_armor 0: nobody armoured"
constexpr game::StrImm vr_arena_foe_armor_from {51570}; // "vr_arena_foe_armor_from"
constexpr game::StrImm vr_arena_foe_armor_scale {51571}; // "vr_arena_foe_armor_scale"
constexpr game::StrImm vr_arena_gun_max {51573}; // "vr_arena_gun_max"
constexpr game::StrImm vr_arena_item_waves {51574}; // "vr_arena_item_waves"
constexpr game::StrImm vr_arena_max_alive {51575}; // "vr_arena_max_alive"
constexpr game::StrImm vr_arena_max_alive_0_plays {74454}; // "vr_arena_max_alive 0 plays by its clamp (one foe up at once)"
constexpr game::StrImm vr_arena_max_alive_99_plays {74456}; // "vr_arena_max_alive 99 plays by its clamp (AR_FIELD_MAX)"
constexpr game::StrImm vr_arena_max_alive_g_at {74331}; // "vr_arena_max_alive %g at skill %g is the field's cap %g (..."
constexpr game::StrImm vr_arena_medkits_after {51576}; // "vr_arena_medkits_after"
constexpr game::StrImm vr_arena_medkits_after_0_no {74264}; // "vr_arena_medkits_after 0: no medkits"
constexpr game::StrImm vr_arena_medkits_after_0_no_2 {74420}; // "vr_arena_medkits_after 0: no medkits at any skill"
constexpr game::StrImm vr_arena_on_refuses_e1m1 {74911}; // "VR_ARENA_On refuses e1m1"
constexpr game::StrImm vr_arena_on_takes_it {74917}; // "VR_ARENA_On takes it"
constexpr game::StrImm vr_arena_perk_count {51578}; // "vr_arena_perk_count"
constexpr game::StrImm vr_arena_perks {51579}; // "vr_arena_perks"
constexpr game::StrImm vr_arena_score_kill {51583}; // "vr_arena_score_kill"
constexpr game::StrImm vr_arena_score_kill_50_a {74263}; // "vr_arena_score_kill 50: a second rung kill is 100"
constexpr game::StrImm vr_arena_score_kill_50_at {74423}; // "vr_arena_score_kill 50 at Easy is 38"
constexpr game::StrImm vr_arena_seed {51584}; // "vr_arena_seed"
constexpr game::StrImm vr_arena_skill_impact {51586}; // "vr_arena_skill_impact"
constexpr game::StrImm vr_arena_skill_impact_0_leaves {74340}; // "vr_arena_skill_impact 0 leaves the early waves as the kno..."
constexpr game::StrImm vr_arena_test {51588}; // "vr_arena_test"
constexpr game::StrImm vr_arena_wave_rest {51590}; // "vr_arena_wave_rest"
constexpr game::StrImm vr_arena_wave_size {51591}; // "vr_arena_wave_size"
constexpr game::StrImm vr_arena_wrist {74193}; // "vr_arena_wrist"
constexpr game::StrImm vr_arena_xray {51592}; // "vr_arena_xray"
constexpr game::StrImm vr_arena_xray_distance {74192}; // "vr_arena_xray_distance"
constexpr game::StrImm vr_at11_foe {74612}; // "vr_at11_foe"
constexpr game::StrImm vr_at13_blocker {74663}; // "vr_at13_blocker"
constexpr game::StrImm vr_at35_block {74792}; // "vr_at35_block"
constexpr game::StrImm vr_at7_body {74514}; // "vr_at7_body"
constexpr game::StrImm vr_at7_drop {74515}; // "vr_at7_drop"
constexpr game::StrImm vr_at7_foe {74516}; // "vr_at7_foe"
constexpr game::StrImm vr_blow {54352}; // "vr_blow"
constexpr game::StrImm vr_crate {55168}; // "vr_crate"
constexpr game::StrImm vr_enemy_drops {52121}; // "vr_enemy_drops"
constexpr game::StrImm vr_enemy_drops_never_not_in {74619}; // "vr_enemy_drops never: not in a run either"
constexpr game::StrImm vr_limb {57281}; // "vr_limb"
constexpr game::StrImm vr_limb_fountain {57848}; // "vr_limb_fountain"
constexpr game::StrImm vr_mock_hand_off_0_05 {74965}; // "vr_mock_hand off -0.05 1.40 -0.35 0 -80 0\n"
constexpr game::StrImm vr_mock_hand_off_0_05_2 {74966}; // "vr_mock_hand off -0.05 1.40 -0.35 0 90 0\n"
constexpr game::StrImm vr_physics_mem_nl {74513}; // "vr_physics_mem\n"
constexpr game::StrImm vr_smallgib {55205}; // "vr_smallgib"
constexpr game::StrImm vr_wornpack {58772}; // "vr_wornpack"
constexpr game::StrImm vrarena {74906}; // "vrarena"
constexpr game::StrImm wave_1 {74973}; // "wave 1"
constexpr game::StrImm wave_10_brings_the_first_grenade {74218}; // "wave 10 brings the first grenade launcher, no rockets yet"
constexpr game::StrImm wave_10_s_boss_is_an {74217}; // "wave 10's boss is an ogre"
constexpr game::StrImm wave_11 {74449}; // "wave 11"
constexpr game::StrImm wave_14 {74450}; // "wave 14"
constexpr game::StrImm wave_15_a_boss_wave {74451}; // "wave 15 (a boss wave)"
constexpr game::StrImm wave_15_s_boss_is_an {74219}; // "wave 15's boss is an ogre"
constexpr game::StrImm wave_1_a_grunt_s_nailgun {74768}; // "wave 1: a grunt's nailgun %g, green %g, chest and helmet ..."
constexpr game::StrImm wave_1_at_easy_is_a {74444}; // "wave 1 at Easy is a single unarmed grunt"
constexpr game::StrImm wave_1_at_nightmare_is_not {74446}; // "wave 1 at Nightmare is not thinner than at Normal"
constexpr game::StrImm wave_1_at_normal_is_one {74445}; // "wave 1 at Normal is one or two grunts"
constexpr game::StrImm wave_1_clear_the_wrist_raised {74976}; // "wave 1 clear, the wrist raised"
constexpr game::StrImm wave_1_comes_by_itself {74760}; // "wave 1 comes by itself"
constexpr game::StrImm wave_1_has_no_boss {74200}; // "wave 1 has no boss"
constexpr game::StrImm wave_1_is_grunts_only {74198}; // "wave 1 is grunts only"
constexpr game::StrImm wave_1_puts_1_to_2 {74282}; // "wave 1 puts 1 to 2 foes in the field"
constexpr game::StrImm wave_1_s_foes_are_armed {74284}; // "wave 1's foes are armed humanoids"
constexpr game::StrImm wave_1_s_foes_are_at {74285}; // "wave 1's foes are at their fists"
constexpr game::StrImm wave_1_s_plan_is_in {74283}; // "wave 1's plan is in the field"
constexpr game::StrImm wave_1_size {74197}; // "wave 1 size"
constexpr game::StrImm wave_1_two_grunts_and_a {74767}; // "wave 1: two grunts and a zombie (%g foes)"
constexpr game::StrImm wave_1_unarmed {74199}; // "wave 1 unarmed"
constexpr game::StrImm wave_20_reaches_the_third_rung {74221}; // "wave 20 reaches the third rung"
constexpr game::StrImm wave_20_s_boss_is_a {74220}; // "wave 20's boss is a death knight"
constexpr game::StrImm wave_2_brings_a_nail_pistol {74203}; // "wave 2 brings a nail pistol"
constexpr game::StrImm wave_2_keeps_an_unarmed_grunt {74202}; // "wave 2 keeps an unarmed grunt"
constexpr game::StrImm wave_2_s_pool {74775}; // "wave 2's pool"
constexpr game::StrImm wave_2_size {74201}; // "wave 2 size"
constexpr game::StrImm wave_2_stays_on_the_first {74204}; // "wave 2 stays on the first rung"
constexpr game::StrImm wave_2_the_armed_knight_axes {74771}; // "wave 2: the armed knight: axes %g %g, boss %g, yellow %g"
constexpr game::StrImm wave_2_the_enforcer_fists_g {74769}; // "wave 2: the enforcer: fists %g, red %g, full %g, infected %g"
constexpr game::StrImm wave_2_two_of_id_s {74770}; // "wave 2: two of id's grunts"
constexpr game::StrImm wave_3_a_dog {74773}; // "wave 3: a dog"
constexpr game::StrImm wave_3_brings_a_zombie {74206}; // "wave 3 brings a zombie"
constexpr game::StrImm wave_3_brings_one_super_shotgun {74207}; // "wave 3 brings one super shotgun, the rest the bottom rungs"
constexpr game::StrImm wave_3_grunt_count {74205}; // "wave 3 grunt count"
constexpr game::StrImm wave_4_brings_a_knight {74208}; // "wave 4 brings a knight"
constexpr game::StrImm wave_4_brings_one_super_shotgun {74210}; // "wave 4 brings one super shotgun again, no nailgun yet"
constexpr game::StrImm wave_4_grunt_count {74209}; // "wave 4 grunt count"
constexpr game::StrImm wave_4_monster_mix {74211}; // "wave 4 monster mix"
constexpr game::StrImm wave_5_has_one_boss {74212}; // "wave 5 has one boss"
constexpr game::StrImm wave_5_is_a_boss_wave {74436}; // "wave 5 is a boss wave at Nightmare"
constexpr game::StrImm wave_5_s_boss_comes_in {74300}; // "wave 5's boss comes in after the opening burst"
constexpr game::StrImm wave_5_s_boss_holds_a {74214}; // "wave 5's boss holds a first rung gun"
constexpr game::StrImm wave_5_s_boss_is_an {74213}; // "wave 5's boss is an enforcer"
constexpr game::StrImm wave_5_s_foes_wear_the {74599}; // "wave 5's foes wear the plan's armour (%g, %g planned)"
constexpr game::StrImm wave_5_s_plan_has_its {74299}; // "wave 5's plan has its boss, an enforcer"
constexpr game::StrImm wave_5_two_super_shotguns_and {74216}; // "wave 5: two super shotguns and the first nailgun, nothing..."
constexpr game::StrImm wave_6 {74448}; // "wave 6"
constexpr game::StrImm wave_6_s_first_foes_in {74765}; // "wave 6's first foes in"
constexpr game::StrImm wave_g_1_or_2_shards {74705}; // "wave %g: 1 or 2 shards (%g)"
constexpr game::StrImm wave_g_a_fallen_foe_s {74762}; // "wave %g: a fallen foe's pack gives ammunition (shells %g,..."
constexpr game::StrImm wave_g_arrives_with_the_player {74631}; // "wave %g arrives with the player owning none of its humano..."
constexpr game::StrImm wave_g_at_nightmare_plans_within {74452}; // "wave %g at Nightmare plans within the cap"
constexpr game::StrImm wave_g_at_normal_plans_within {74453}; // "wave %g at Normal plans within the cap"
constexpr game::StrImm wave_g_came_as_written_field {74785}; // "wave %g came as written: field %g: %g, written %g"
constexpr game::StrImm wave_g_ended_not_stalled {74564}; // "wave %g ended, not stalled"
constexpr game::StrImm wave_g_ended_with_every_one {74561}; // "wave %g ended with every one of its foes felled"
constexpr game::StrImm wave_g_every_supply_lies_there {74707}; // "wave %g: every supply lies there"
constexpr game::StrImm wave_g_every_supply_on_a {74708}; // "wave %g: every supply on a random place"
constexpr game::StrImm wave_g_every_supply_on_a_2 {74709}; // "wave %g: every supply on a walkable place, on its floor, ..."
constexpr game::StrImm wave_g_filled_its_pool_or {74563}; // "wave %g filled its pool (or nearly)"
constexpr game::StrImm wave_g_g_kills_g_foes {74786}; // "wave %g: %g kills, %g foes"
constexpr game::StrImm wave_g_is_bigger_at_wave {74550}; // "wave %g is bigger at wave size 1.75 than at 1"
constexpr game::StrImm wave_g_its_medkits {74706}; // "wave %g: its medkits"
constexpr game::StrImm wave_g_its_supplies_line_said {74710}; // "wave %g: its supplies' line said"
constexpr game::StrImm wave_g_never_had_more_up {74562}; // "wave %g never had more up than its pool"
constexpr game::StrImm wave_g_no_gun_before_the {74225}; // "wave %g: no gun before the schedule's wave for it"
constexpr game::StrImm wave_g_no_gun_before_the_2 {74361}; // "wave %g: no gun before the schedule's wave for it at skil..."
constexpr game::StrImm wave_g_put_its_whole_plan {74560}; // "wave %g put its whole plan in the field"
constexpr game::StrImm wave_g_s_gaps_are_within {74566}; // "wave %g's gaps are within vr_arena_spawn_gap's range"
constexpr game::StrImm wave_g_s_medkits_all_found {74672}; // "wave %g's medkits all found room beside the ones lying there"
constexpr game::StrImm wave_g_s_plan_has_strong {74632}; // "wave %g's plan has strong guns for its humanoids (%g of t..."
constexpr game::StrImm wave_g_still_plans_a_foe {74458}; // "wave %g still plans a foe at a factor of 0"
constexpr game::StrImm wave_g_trickled_in_after_its {74565}; // "wave %g trickled in after its burst"
constexpr game::StrImm wave_on_s_wanted_s {74934}; // "wave on: [%s], wanted [%s]"
constexpr game::StrImm with_the_skill_s_roll_certain {74602}; // "with the skill's roll certain, the wave still has bare fo..."
constexpr game::StrImm with_three_left_no_foe_is {74715}; // "with three left no foe is marked"
constexpr game::StrImm with_three_left_none_is_outlined {74716}; // "with three left none is outlined (%g)"
constexpr game::StrImm with_two_left_both_are_outlined {74720}; // "with two left both are outlined beyond 32 (%g of %g)"
constexpr game::StrImm with_two_left_every_foe_up {74718}; // "with two left every foe up is marked"
constexpr game::StrImm you_fell_at_wave_g_nl {72339}; // "YOU FELL AT WAVE %g\n\nscore %g\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;

// arenafix: hand-written check texts (an engine string points at them until the map changes: file scope)
char vr_at11_fallen_msg[192];
char vr_at6_drops_msg[256];
char vr_at10_boss_msg[256];
} // namespace

namespace qc
{


// vr_arena_test.qc:132
void VR_AT_Save ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Save);
	// for(i = 0; i < VR_AT_NCVARS; i++) { vr_at_keep[i] = cvar(VR_AT_CVARS[i].name); }
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AT_NCVARS))
	{
		game::ref (G->vr_at_keep, i) = bi::cvar (Str (QI (F (g::VR_AT_CVARS_ + game::arrayIndex (i * 2.0f, 72)))));
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:138
void VR_AT_Restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Restore);
	// for(i = 0; i < VR_AT_NCVARS; i++) { cvar_set(VR_AT_CVARS[i].name, ftos(vr_at_keep[i])); }
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AT_NCVARS))
	{
		int t90 = I (g::VR_AT_CVARS_ + game::arrayIndex (i * 2.0f, 72));
		float t0 = QF (t90);
		bi::cvar_set (Str (QI (t0)), Str (QI (bi::ftos (game::at (G->vr_at_keep, i)).bits ())));
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:146
void VR_AT_SetSkill (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_SetSkill);
	bi::cvar_set (qstr::skill, Str (QI (bi::ftos (xSkill).bits ())));
	G->skill = xSkill;
}

// vr_arena_test.qc:153
void VR_AT_SetDefaults ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_SetDefaults);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AT_NCVARS))
	{
		// if(VR_AT_CVARS[i].value != "") { cvar_set(VR_AT_CVARS[i].name, VR_AT_CVARS[i].value); }
		if (QCPP_SNE (I (g::VR_AT_CVARS_ + game::arrayIndex ((i * 2.0f) + 1.0f, 72)), qstr::empty))
		{
			int t90 = I (g::VR_AT_CVARS_ + game::arrayIndex (i * 2.0f, 72));
			F (OFS_PARM0) = (i * 2.0f) + 1.0f;
			bi::cvar_set (Str (t90), Str (I (g::VR_AT_CVARS_ + game::arrayIndex (F (OFS_PARM0), 72))));
		}
		i = i + 1.0f;
	}
	// (Normal, where the skill's factor is exactly 1: every family's own numbers mean the cvars)
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:162
void VR_AT_Check (float ok, Str what)
{
	const FnFrame frame (fnum::VR_AT_Check);
	// void(float ok, string what) VR_AT_Check = { VR_Test_Check(ok, what); }; // (`arena: FAIL <what>`)
	qc::VR_Test_Check (ok, what);
}

// vr_arena_test.qc:167
float VR_AT_Classic (float c)
{
	const FnFrame frame (fnum::VR_AT_Classic);
	// float(float c) VR_AT_Classic = { return c != 6 && c != 42; } (44: vr_arena_coop_test.cpp)
	return (c != 6.0f) && (c != 42.0f) && (c != 44.0f) && (c != 46.0f);
}

// vr_arena_test.qc:168
void VR_AT_DirBack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_DirBack);
	// void() VR_AT_DirBack = { ar_dir = vr_at_dir0; }
	G->ar_dir = G->vr_at_dir0;
}

// vr_arena_test.qc:171
void VR_AT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_End);
	bi::sprintf (qstr::test_g_over, G->vr_at_case);
	qc::VR_Test_VerdictPart (Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Restore ();
	qc::VR_AT_DirBack ();
	qc::VR_AT_SetSkill (G->vr_at_skill0);
	bi::cvar_set (qstr::vr_arena_test, qstr::n0);
	G->vr_at_case = 0.0f;
}

// vr_arena_test.qc:185
float VR_AT_CountKind (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_CountKind);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_kind, i) == xKind)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:192
float VR_AT_IsHumanoid (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_IsHumanoid);
	// float(float xKind) VR_AT_IsHumanoid = { return xKind == AR_SP_GRUNT || xKind == AR_SP_ENFORCER; }
	return (xKind == qk::AR_SP_GRUNT) || (xKind == qk::AR_SP_ENFORCER);
}

// vr_arena_test.qc:196
float VR_AT_HumanoidMaxTier ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HumanoidMaxTier);
	float m = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (!QI (qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i))))
		{
		}
		else
		{
			float t0 = game::at (G->ar_plan_kind, i);
			float t90 = game::at (G->ar_plan_gun, i);
			float t = qc::VR_ARENA_WeaponTier (t0, t90);
			if (t > m)
			{
				m = t;
			}
		}
		i = i + 1.0f;
	}
	return m;
}

// vr_arena_test.qc:209
float VR_AT_HumanoidCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HumanoidCount);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		float t90 = game::at (G->ar_plan_kind, i);
		if (t90 == qk::AR_SP_GRUNT)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:217
float VR_AT_BossCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_BossCount);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_boss, i) != 0.0f)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:226
float VR_AT_GunCount (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunCount);
	float n = 0.0f;
	float j = 0.0f;
	while (frame.turn () && (j < G->ar_plan_n))
	{
		float t0 = qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, j));
		bool t1 = (t0 != 0.0f) && !game::at (G->ar_plan_boss, j);
		if (t0 && t1 && (game::at (G->ar_plan_gun, j) == xWid))
		{
			n = n + 1.0f;
		}
		j = j + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:251
float VR_AT_OffSchedule (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_OffSchedule);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float bad = 0.0f;
	float j = 0.0f;
	while (frame.turn () && (j < G->ar_plan_n))
	{
		bool t0 = !qc::VR_AT_IsHumanoid ((F (OFS_RETURN) = game::at (G->ar_plan_kind, j)));
		if (!t0)
		{
			F (OFS_RETURN) = game::at (G->ar_plan_boss, j);
		}
		t0 = t0 || F (OFS_RETURN);
		if (!t0)
		{
			t1 = game::at (G->ar_plan_gun, j) == qk::AR_FIST;
		}
		if (t0 || t1)
		{
		}
		else
		{
			t0 = xWave == 2.0f;
			if (t0)
			{
				t1 = game::at (G->ar_plan_gun, j) == WID_NAILPISTOL;
			}
			if (t0 && t1)
			{
			}
			else
			{
				float ok = 0.0f;
				float i = qc::VR_ARENA_GunRow (game::at (G->ar_plan_gun, j));
				t0 = i >= 0.0f;
				if (t0)
				{
					t1 = xWave >= qc::VR_ARENA_GunEligible (i);
				}
				if (t0 && t1)
				{
					ok = 1.0f;
				}
				if (!QI (ok))
				{
					bad = bad + 1.0f;
				}
			}
		}
		j = j + 1.0f;
	}
	return bad;
}

// vr_arena_test.qc:268
float VR_AT_GunSum ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunSum);
	float s = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		s = s + (game::at (G->ar_plan_gun, i) * (i + 1.0f));
		i = i + 1.0f;
	}
	return s;
}

// vr_arena_test.qc:276
void VR_AT_Plans ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Plans);
	qc::VR_ARENA_Plan (1.0f);
	bool t1 = G->ar_plan_n <= 2.0f;
	qc::VR_AT_Check (float ((G->ar_plan_n >= 1.0f) && t1), qstr::wave_1_size);
	F (OFS_RETURN) = qc::VR_AT_HumanoidCount ();
	qc::VR_AT_Check (float (F (OFS_RETURN) == G->ar_plan_n), qstr::wave_1_is_grunts_only);
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		F (OFS_RETURN) = game::at (G->ar_plan_gun, i);
		qc::VR_AT_Check (float (F (OFS_RETURN) == qk::AR_FIST), qstr::wave_1_unarmed);
		i = i + 1.0f;
	}
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 0.0f), qstr::wave_1_has_no_boss);
	qc::VR_ARENA_Plan (2.0f);
	qc::VR_AT_Check (float (G->ar_plan_n == 2.0f), qstr::wave_2_size);
	float fists = 0.0f;
	float nailp = 0.0f;
	i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		F (OFS_RETURN) = game::at (G->ar_plan_gun, i);
		if (F (OFS_RETURN) == qk::AR_FIST)
		{
			fists = fists + 1.0f;
		}
		if (game::at (G->ar_plan_gun, i) == WID_NAILPISTOL)
		{
			nailp = nailp + 1.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_AT_Check (float (fists == 1.0f), qstr::wave_2_keeps_an_unarmed_grunt);
	qc::VR_AT_Check (float (nailp == 1.0f), qstr::wave_2_brings_a_nail_pistol);
	qc::VR_AT_Check (float (qc::VR_AT_HumanoidMaxTier () == 1.0f), qstr::wave_2_stays_on_the_first);
	qc::VR_ARENA_Plan (3.0f);
	qc::VR_AT_Check (float ((qc::VR_AT_HumanoidCount () >= 3.0f) && (qc::VR_AT_HumanoidCount () <= 4.0f)),
	                 qstr::wave_3_grunt_count);
	qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_ZOMBIE) == 1.0f), qstr::wave_3_brings_a_zombie);
	qc::VR_AT_Check (float ((qc::VR_AT_GunCount (WID_SUPER_SHOTGUN) == 1.0f) &&
	                        (qc::VR_AT_HumanoidMaxTier () <= 2.0f) && (qc::VR_AT_OffSchedule (3.0f) == 0.0f)),
	                 qstr::wave_3_brings_one_super_shotgun);
	qc::VR_ARENA_Plan (4.0f);
	qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_KNIGHT) == 1.0f), qstr::wave_4_brings_a_knight);
	qc::VR_AT_Check (float (qc::VR_AT_HumanoidCount () == 4.0f), qstr::wave_4_grunt_count);
	qc::VR_AT_Check (float ((qc::VR_AT_GunCount (WID_SUPER_SHOTGUN) == 1.0f) &&
	                        (qc::VR_AT_GunCount (WID_NAILGUN) == 0.0f) && (qc::VR_AT_OffSchedule (4.0f) == 0.0f)),
	                 qstr::wave_4_brings_one_super_shotgun);
	qc::VR_AT_Check (float ((qc::VR_AT_CountKind (qk::AR_SP_OGRE) == 0.0f) && (qc::VR_AT_CountKind (qk::AR_SP_FIEND) == 0.0f) &&
	                        (qc::VR_AT_CountKind (qk::AR_SP_HKNIGHT) == 0.0f) &&
	                        (qc::VR_AT_CountKind (qk::AR_SP_DOG) == 0.0f)),
	                 qstr::wave_4_monster_mix);
	qc::VR_ARENA_Plan (5.0f);
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 1.0f), qstr::wave_5_has_one_boss);
	qc::VR_AT_Check (float (G->ar_plan_boss[0] && (G->ar_plan_kind[0] == qk::AR_SP_ENFORCER)), qstr::wave_5_s_boss_is_an);
	qc::VR_AT_Check (float (G->ar_plan_tier[0] == 1.0f), qstr::wave_5_s_boss_holds_a);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (G->ar_plan_tier[0], 1.0f) == 400.0f), qstr::a_first_rung_boss_is_scored);
	qc::VR_AT_Check (float ((qc::VR_AT_GunCount (WID_SUPER_SHOTGUN) == 2.0f) &&
	                        (qc::VR_AT_GunCount (WID_NAILGUN) == 1.0f) && (qc::VR_AT_HumanoidMaxTier () <= 2.0f)),
	                 qstr::wave_5_two_super_shotguns_and);
	qc::VR_ARENA_Plan (10.0f);
	float t0 = qc::VR_AT_BossCount () == 1.0f;
	t1 = G->ar_plan_kind[0] == qk::AR_SP_OGRE;
	qc::VR_AT_Check (float (t0 && t1), qstr::wave_10_s_boss_is_an);
	qc::VR_AT_Check (float ((qc::VR_AT_GunCount (WID_GRENADE_LAUNCHER) == 1.0f) &&
	                        (qc::VR_AT_GunCount (WID_ROCKET_LAUNCHER) == 0.0f)),
	                 qstr::wave_10_brings_the_first_grenade);
	qc::VR_ARENA_Plan (15.0f);
	qc::VR_AT_Check (float ((qc::VR_AT_BossCount () == 1.0f) && (G->ar_plan_kind[0] == qk::AR_SP_OGRE)),
	                 qstr::wave_15_s_boss_is_an);
	qc::VR_ARENA_Plan (20.0f);
	qc::VR_AT_Check (float ((qc::VR_AT_BossCount () == 1.0f) && (G->ar_plan_kind[0] == qk::AR_SP_HKNIGHT)),
	                 qstr::wave_20_s_boss_is_a);
	qc::VR_AT_Check (float (qc::VR_AT_HumanoidMaxTier () <= 3.0f), qstr::wave_20_reaches_the_third_rung);
	float w = 1.0f;
	while (frame.turn () && (w <= 24.0f))
	{
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, "a wave is planned 1 to the cap");
		qc::VR_AT_Check (float ((G->ar_plan_n >= 1.0f) && (G->ar_plan_n <= 40.0f)), qstr::a_wave_is_planned_1_to);
		qc::VR_AT_Check (float (qc::VR_AT_HumanoidCount () <= 7.0f), qstr::a_wave_s_grunts_are_capped);
		qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_ENFORCER) <= 4.0f), qstr::a_wave_s_enforcers_are_capped);
		t0 = qc::VR_AT_OffSchedule (w) == 0.0f;
		bi::sprintf (qstr::wave_g_no_gun_before_the, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w < qk::AR_GUN_FIRST)
		{
			qc::VR_AT_Check (float (qc::VR_AT_HumanoidMaxTier () <= 1.0f), qstr::nothing_past_the_bottom_rungs_before);
		}
		if (w < qk::AR_W_ZOMBIE)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_ZOMBIE) == 0.0f), qstr::no_zombie_before_wave_2);
		}
		if (w < 4.0f)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_KNIGHT) == 0.0f), qstr::no_knight_before_wave_4);
		}
		if (w < qk::AR_W_DOG)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_DOG) == 0.0f), qstr::no_dog_before_wave_6);
		}
		if (w < qk::AR_W_OGRE)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_OGRE) == 0.0f), qstr::no_ogre_before_wave_8);
		}
		if (w < qk::AR_W_FIEND)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_FIEND) == 0.0f), qstr::no_fiend_before_wave_12);
		}
		if (w < qk::AR_W_HKNIGHT)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (qk::AR_SP_HKNIGHT) == 0.0f), qstr::no_death_knight_before_wave_16);
		}
		float boss = qc::VR_ARENA_IsBossWave (w);
		qc::VR_AT_Check (float (boss == float (qc::VR_ARENA_Mod (w, 5.0f) == 0.0f)), qstr::the_boss_cadence);
		int ternary = boss != 0.0f ? QI (qc::VR_AT_BossCount () == 1.0f) : QI (qc::VR_AT_BossCount () == 0.0f);
		qc::VR_AT_Check (QF (ternary), qstr::one_boss_on_a_boss_wave);
		w = w + 1.0f;
	}
	float tier3 = 0.0f;
	w = 19.0f;
	while (frame.turn () && (w <= 24.0f))
	{
		qc::VR_ARENA_Plan (w);
		if (qc::VR_AT_HumanoidMaxTier () == 3.0f)
		{
			tier3 = 1.0f;
		}
		w = w + 1.0f;
	}
	qc::VR_AT_Check (float (tier3 == 1.0f), qstr::the_third_rung_comes_once_the);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 100.0f), qstr::a_first_rung_kill_is_100);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (2.0f, 0.0f) == 200.0f), qstr::a_second_rung_kill_is_200);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (3.0f, 0.0f) == 300.0f), qstr::a_third_rung_kill_is_300);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 1.0f) == 400.0f), qstr::a_boss_kill_is_four_of);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (3.0f, 1.0f) == 1200.0f), qstr::a_third_rung_boss_is_1200);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (0.0f, 0.0f) == 100.0f), qstr::an_unset_tier_counts_as_the);
	qc::VR_AT_Check (float (qc::VR_ARENA_WaveBonus (3.0f) == 750.0f), qstr::a_wave_clear_is_250_times);
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (1.0f) == 2.0f), qstr::two_medkits_after_a_wave);
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (9.0f) == 2.0f), qstr::a_wave_clear_s_medkits_do);
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (4.0f) == 1.0f), qstr::an_armour_after_every_4_waves);
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (5.0f) == 0.0f), qstr::no_armour_between);
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (12.0f) == 2.0f), qstr::the_heavier_armour_from_wave_12);
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (16.0f) == 1.0f), qstr::the_light_armour_still_comes);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, qk::AR_FIST) == 1.0f), qstr::fists_are_the_first_rung);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_SHOTGUN) == 1.0f),
	                 qstr::a_shotgun_is_the_first_rung);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_NAILPISTOL) == 1.0f),
	                 qstr::a_nail_pistol_is_the_first);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_AXE) == 1.0f), qstr::an_axe_is_the_first_rung);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_SUPER_SHOTGUN) == 2.0f),
	                 qstr::a_super_shotgun_is_the_second);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_NAILGUN) == 2.0f), qstr::a_nail_gun_is_the_second);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_LIGHTNING) == 3.0f),
	                 qstr::lightning_is_the_third_rung);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_ROCKET_LAUNCHER) == 3.0f),
	                 qstr::a_rocket_launcher_is_the_third);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_OGRE, 0.0f) == 2.0f), qstr::an_ogre_is_worth_the_second);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_FIEND, 0.0f) == 2.0f), qstr::a_fiend_is_worth_the_second);
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (qk::AR_SP_HKNIGHT, 0.0f) == 3.0f), qstr::a_death_knight_is_worth_the);
	bi::cvar_set (qstr::vr_arena_boss_every, qstr::n0);
	float anyboss = 0.0f;
	w = 1.0f;
	while (frame.turn () && (w <= 20.0f))
	{
		qc::VR_ARENA_Plan (w);
		if (qc::VR_AT_BossCount () != 0.0f)
		{
			anyboss = 1.0f;
		}
		w = w + 1.0f;
	}
	qc::VR_AT_Check (float (anyboss == 0.0f), qstr::vr_arena_boss_every_0_no);
	bi::cvar_set (qstr::vr_arena_boss_every, qstr::n3);
	qc::VR_ARENA_Plan (3.0f);
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 1.0f), qstr::vr_arena_boss_every_3_wave);
	qc::VR_ARENA_Plan (4.0f);
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 0.0f), qstr::vr_arena_boss_every_3_wave_2);
	bi::cvar_set (qstr::vr_arena_boss_every, qstr::n5);
	bi::cvar_set (qstr::vr_arena_score_kill, qstr::n50);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (2.0f, 0.0f) == 100.0f), qstr::vr_arena_score_kill_50_a);
	bi::cvar_set (qstr::vr_arena_score_kill, qstr::n100);
	bi::cvar_set (qstr::vr_arena_medkits_after, qstr::n0);
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 0.0f), qstr::vr_arena_medkits_after_0_no);
	bi::cvar_set (qstr::vr_arena_medkits_after, qstr::n2);
	bi::cvar_set (qstr::vr_arena_armor_every, qstr::n0);
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (4.0f) == 0.0f), qstr::vr_arena_armor_every_0_no);
	bi::cvar_set (qstr::vr_arena_armor_every, qstr::n4);
	bi::cvar_set (qstr::vr_arena_seed, qstr::n7);
	qc::VR_ARENA_Plan (7.0f);
	G->vr_at_a[0] = qc::VR_AT_GunSum ();
	G->vr_at_a[3] = G->ar_plan_n;
	qc::VR_ARENA_Plan (11.0f);
	G->vr_at_a[1] = qc::VR_AT_GunSum ();
	G->vr_at_a[4] = G->ar_plan_n;
	qc::VR_ARENA_Plan (19.0f);
	G->vr_at_a[2] = qc::VR_AT_GunSum ();
	G->vr_at_a[5] = G->ar_plan_n;
	qc::VR_ARENA_Plan (7.0f);
	G->vr_at_b[0] = qc::VR_AT_GunSum ();
	G->vr_at_b[3] = G->ar_plan_n;
	qc::VR_ARENA_Plan (11.0f);
	G->vr_at_b[1] = qc::VR_AT_GunSum ();
	G->vr_at_b[4] = G->ar_plan_n;
	qc::VR_ARENA_Plan (19.0f);
	G->vr_at_b[2] = qc::VR_AT_GunSum ();
	G->vr_at_b[5] = G->ar_plan_n;
	qc::VR_AT_Check (float ((G->vr_at_a[0] == G->vr_at_b[0]) && (G->vr_at_a[1] == G->vr_at_b[1]) &&
	                        (G->vr_at_a[2] == G->vr_at_b[2]) && (G->vr_at_a[3] == G->vr_at_b[3]) &&
	                        (G->vr_at_a[4] == G->vr_at_b[4]) && (G->vr_at_a[5] == G->vr_at_b[5])),
	                 qstr::the_same_seed_draws_the_same);
	bi::cvar_set (qstr::vr_arena_seed, qstr::n2031);
	qc::VR_ARENA_Plan (7.0f);
	G->vr_at_b[0] = qc::VR_AT_GunSum ();
	qc::VR_ARENA_Plan (11.0f);
	G->vr_at_b[1] = qc::VR_AT_GunSum ();
	qc::VR_ARENA_Plan (19.0f);
	G->vr_at_b[2] = qc::VR_AT_GunSum ();
	qc::VR_AT_Check (float ((G->vr_at_b[0] != G->vr_at_a[0]) || (G->vr_at_b[1] != G->vr_at_a[1]) ||
	                        (G->vr_at_b[2] != G->vr_at_a[2])),
	                 qstr::another_seed_draws_another_ladder);
	bi::cvar_set (qstr::vr_arena_seed, qstr::n7);
	qc::VR_ARENA_Plan (13.0f);
	G->vr_at_a[0] = qc::VR_AT_GunSum ();
	float n13 = G->ar_plan_n;
	qc::VR_ARENA_Plan (13.0f);
	float t90 = qc::VR_AT_GunSum ();
	qc::VR_AT_Check (float ((G->vr_at_a[0] == t90) && (n13 == G->ar_plan_n)), qstr::a_wave_re_planned_is_the);
}

// vr_arena_test.qc:454
float VR_AT_InUse (Ent xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_InUse);
	int e = bi::findflags (G->world, fld::ar_slot, E (xEnt)->ar_slot).ofs ();
	while (frame.turn () && e)
	{
		if (e == xEnt.ofs ())
		{
			return 1.0f;
		}
		e = bi::findflags (Ent (e), fld::ar_slot, E (xEnt)->ar_slot).ofs ();
	}
	return 0.0f;
}

// vr_arena_test.qc:465
void VR_AT_HookCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HookCheck);
	int save = G->self.ofs ();
	int mgr0 = G->ar_mgr.ofs ();
	float wave0 = G->ar_wave;
	float score0 = G->ar_score;
	float kills0 = G->ar_kills;
	// (the hook's own gate: the arena runs)
	if (!G->ar_mgr)
	{
		G->ar_mgr = Ent (bi::spawn ().ofs ());
	}
	G->ar_wave = 3.0f;
	G->ar_score = 0.0f;
	G->ar_kills = 0.0f;
	int dummy = bi::spawn ().ofs ();
	G->self = Ent (dummy);
	Ent (dummy).set (&qfields::classname, qstr::monster_army);
	Ent (dummy).set (&qfields::ar_slot, 3.0f);
	Ent (dummy).set (&qfields::ar_tier, 2.0f);
	qc::VR_ARENA_MonsterDie (game::self ());
	qc::VR_AT_Check (float (G->ar_score == 200.0f), qstr::a_second_rung_fall_is_scored);
	qc::VR_AT_Check (float (G->ar_kills == 1.0f), qstr::a_fall_is_counted_once);
	qc::VR_AT_Check (float (E (dummy)->ar_slot == -3.0f), qstr::the_fall_s_monster_stops_being);
	qc::VR_AT_Check (float (qc::VR_ARENA_CountAlive () == 0.0f), qstr::a_fallen_monster_is_not_alive);
	qc::VR_ARENA_MonsterDie (game::self ());
	qc::VR_AT_Check (float ((G->ar_score == 200.0f) && (G->ar_kills == 1.0f)), qstr::the_same_fall_is_not_scored);
	Ent (dummy).set (&qfields::ar_slot, 3.0f);
	// dummy.ar_tier = 2 + AR_BOSS_MARK;
	Ent (dummy).set (&qfields::ar_tier, 10.0f);
	qc::VR_ARENA_MonsterDie (game::self ());
	qc::VR_AT_Check (float (G->ar_score == 1000.0f), qstr::a_boss_fall_is_scored_four);
	int body = bi::spawn ().ofs ();
	Ent (body).set (&qfields::classname, qstr::monster_army);
	Ent (body).set (&qfields::ar_slot, -1.0f);
	int foe = bi::spawn ().ofs ();
	Ent (foe).set (&qfields::classname, qstr::monster_army);
	Ent (foe).set (&qfields::ar_slot, 5.0f);
	Ent (foe).set (&qfields::health, 30.0f);
	int holder = qc::VR_PlayerAlive ().ofs ();
	int held0 = G->world.ofs ();
	if (holder)
	{
		held0 = E (holder)->mainhand_held.ofs ();
		qc::VR_Hand_Take (Ent (holder), qk::cVR_MainHand, Ent (foe));
		Ent (foe).set (&qfields::carry_player, Ent (holder));
	}
	qc::VR_ARENA_ClearField (5.0f);
	qc::VR_AT_Check (qc::VR_AT_InUse (Ent (body)), qstr::a_stalled_wave_s_clear_leaves);
	qc::VR_AT_Check (float (!qc::VR_AT_InUse (Ent (foe))), qstr::a_stalled_wave_s_clear_takes);
	if (holder)
	{
		qc::VR_AT_Check (float (E (holder)->mainhand_held == G->world), qstr::a_stalled_wave_s_foe_in);
		qc::VR_Hand_Take (Ent (holder), qk::cVR_MainHand, Ent (held0));
	}
	if (qc::VR_AT_InUse (Ent (foe)) != 0.0f)
	{
		bi::remove (Ent (foe));
	}
	if (qc::VR_AT_InUse (Ent (body)) != 0.0f)
	{
		bi::remove (Ent (body));
	}
	bi::remove (Ent (dummy));
	G->self = Ent (save);
	if (!mgr0)
	{
		bi::remove (G->ar_mgr);
	}
	G->ar_mgr = Ent (mgr0);
	G->ar_wave = wave0;
	G->ar_score = score0;
	G->ar_kills = kills0;
}

// vr_arena_test.qc:534
void VR_AT2_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT2_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = qstr::test_2_needs_the_arena_on.id ();
		QCPP_CALL (752708, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	// (the field's cap, small enough for the waves to have to respect it)
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n2);
	G->vr_at_until = G->time + 60.0f;
	bi::dprint (qstr::arena_test_2_waves_nl);
}

// vr_arena_test.qc:545
float VR_AT_KillOne (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_KillOne);
	int p = qc::VR_PlayerAlive ().ofs ();
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	int e = bi::findflags (G->world, fld::ar_slot, xWave).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_slot, xWave).ofs ();
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + 100.0f);
			return 1.0f;
		}
		e = next;
	}
	return 0.0f;
}

// vr_arena_test.qc:564
void VR_AT2_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT2_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int e;
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, qstr::test_2_needs_a_player_in);
		qc::VR_AT_End ();
		return;
	}
	// (wave 1: its foes, all of them unarmed grunts)
	if (G->vr_at_step == 0.0f)
	{
		if ((G->ar_wave < 1.0f) || (G->ar_plan_live < G->ar_plan_n))
		{
			return;
		}
		float armed = 0.0f;
		float fists = 0.0f;
		float up = 0.0f;
		e = bi::findflags (G->world, fld::ar_slot, 1.0f).ofs ();
		while (frame.turn () && e)
		{
			if (E (e)->health > 0.0f)
			{
				up = up + 1.0f;
				if (E (e)->vr_ag != 0.0f)
				{
					armed = armed + 1.0f;
				}
				if (E (e)->vr_ag_code == qk::AR_FIST)
				{
					fists = fists + 1.0f;
				}
			}
			e = bi::findflags (Ent (e), fld::ar_slot, 1.0f).ofs ();
		}
		qc::VR_AT_Check (float ((G->ar_plan_n >= 1.0f) && (G->ar_plan_n <= 2.0f)), qstr::wave_1_puts_1_to_2);
		qc::VR_AT_Check (float (up == G->ar_plan_n), qstr::wave_1_s_plan_is_in);
		qc::VR_AT_Check (float (armed == up), qstr::wave_1_s_foes_are_armed);
		qc::VR_AT_Check (float (fists == up), qstr::wave_1_s_foes_are_at);
		qc::VR_AT_Check (float (G->ar_alive_peak <= 2.0f), qstr::the_field_s_cap_is_held);
		G->vr_at_kills0 = G->ar_kills;
		G->vr_at_score0 = G->ar_score;
		G->vr_at_step = 1.0f;
		G->vr_at_until = G->time + 60.0f;
		return;
	}
	// (one fall: the score's path through combat.qc)
	if (G->vr_at_step == 1.0f)
	{
		if (!QI (qc::VR_AT_KillOne (1.0f)))
		{
			return;
		}
		G->vr_at_step = 2.0f;
		G->vr_at_until = G->time + 60.0f;
		return;
	}
	// (that fall was scored the way the arena says)
	if (G->vr_at_step == 2.0f)
	{
		int d = bi::findflags (G->world, fld::ar_slot, 1.0f).ofs ();
		// (what the blow left behind, so a miss here says where it went)
		while (frame.turn () && d)
		{
			bi::dprint (bi::sprintf (qstr::arena_t2_foe_health_g_slot,
			                         E (d)->health,
			                         E (d)->ar_slot,
			                         E (d)->ar_tier,
			                         E (d)->takedamage,
			                         E (d)->classname.bits ()));
			d = bi::findflags (Ent (d), fld::ar_slot, 1.0f).ofs ();
		}
		float t90 = qc::VR_ARENA_CountAlive ();
		bi::dprint (bi::sprintf (qstr::arena_t2_kills_g_score_g, G->ar_kills, G->ar_score, G->ar_wave, t90));
		qc::VR_AT_Check (float ((G->ar_kills - G->vr_at_kills0) == 1.0f), qstr::combat_qc_s_hook_counted_the);
		qc::VR_AT_Check (float ((G->ar_score - G->vr_at_score0) == 100.0f), qstr::an_unarmed_fall_is_worth_100);
		G->vr_at_step = 3.0f;
		return;
	}
	// (the rest of the wave goes: its clear drops the medkits)
	if (G->vr_at_step == 3.0f)
	{
		qc::VR_AT_KillOne (1.0f);
		if (G->ar_wave >= 2.0f)
		{
			float kits = 0.0f;
			int it = bi::findflags (G->world, fld::ar_drop, 1.0f).ofs ();
			while (frame.turn () && it)
			{
				kits = kits + 1.0f;
				it = bi::findflags (Ent (it), fld::ar_drop, 1.0f).ofs ();
			}
			float t91 = qc::VR_ARENA_MedkitCount (1.0f);
			qc::VR_AT_Check (float (G->ar_drop_health == t91), qstr::the_wave_clear_made_its_medkits);
			qc::VR_AT_Check (float (kits >= 1.0f), qstr::the_medkits_are_in_the_map);
			qc::VR_AT_Check (float (G->ar_score >= 350.0f), qstr::the_wave_clear_s_bonus_was);
			G->vr_at_step = 4.0f;
			G->vr_at_until = G->time + 60.0f;
		}
		return;
	}
	// (wave 2: the ladder's next rung, a nail pistol)
	if (G->vr_at_step == 4.0f)
	{
		if (G->ar_plan_live < G->ar_plan_n)
		{
			return;
		}
		float got = 0.0f;
		e = bi::findflags (G->world, fld::ar_slot, 2.0f).ofs ();
		while (frame.turn () && e)
		{
			// if(e.health > 0 && e.vr_ag_code == WID_NAILPISTOL) { got = 1; }
			float t0 = E (e)->health > 0.0f;
			if (QI (t0))
			{
				t1 = E (e)->vr_ag_code == 29.0f;
			}
			if (t0 && t1)
			{
				got = 1.0f;
			}
			e = bi::findflags (Ent (e), fld::ar_slot, 2.0f).ofs ();
		}
		qc::VR_AT_Check (float (G->ar_wave == 2.0f), qstr::the_arena_went_on_to_wave);
		qc::VR_AT_Check (float (got == 1.0f), qstr::wave_2_brings_a_nail_pistol);
		qc::VR_AT_Check (float (G->ar_alive_peak <= 2.0f), qstr::the_field_s_cap_held_across);
		qc::VR_AT_End ();
		return;
	}
}

// vr_arena_test.qc:666
void VR_AT3_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT3_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = qstr::test_3_needs_the_arena_on.id ();
		QCPP_CALL (752941, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_ARENA_FastForward (5.0f);
	G->vr_at_until = G->time + 40.0f;
	bi::dprint (qstr::arena_test_3_boss_nl);
}

// vr_arena_test.qc:674
void VR_AT3_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT3_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t0;
	if (G->vr_at_step == 0.0f)
	{
		if (G->ar_wave < 5.0f)
		{
			return;
		}
		int boss = G->world.ofs ();
		int e = bi::findflags (G->world, fld::ar_slot, 5.0f).ofs ();
		while (frame.turn () && e)
		{
			t0 = E (e)->health > 0.0f;
			if (QI (t0))
			{
				t1 = E (e)->ar_tier >= qk::AR_BOSS_MARK;
			}
			if (t0 && t1)
			{
				boss = e;
			}
			e = bi::findflags (Ent (e), fld::ar_slot, 5.0f).ofs ();
		}
		// (it comes in halfway through its wave, after the opening burst and its warning)
		if (!boss)
		{
			return;
		}
		qc::VR_AT_Check (float (G->ar_wave == 5.0f), qstr::the_arena_jumped_to_its_boss);
		float ib = 0.0f;
		while (frame.turn ())
		{
			t0 = ib < G->ar_plan_n;
			if (QI (t0))
			{
				t1 = !game::at (G->ar_plan_boss, ib);
			}
			if (!(t0 && t1))
				break;
			ib = ib + 1.0f;
		}
		qc::VR_AT_Check (float ((ib < G->ar_plan_n) && (game::at (G->ar_plan_kind, ib) == qk::AR_SP_ENFORCER)),
		                 qstr::wave_5_s_plan_has_its);
		float t90 = qc::VR_ARENA_Opt_Burst ();
		qc::VR_AT_Check (float (ib >= qbi::min_ (t90, G->ar_plan_n - 1.0f)), qstr::wave_5_s_boss_comes_in);
		qc::VR_AT_Check (float (G->ar_plan_live > ib), qstr::the_boss_came_in_after_the);
		qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 1.0f), qstr::a_boss_wave_has_one_boss);
		qc::VR_AT_Check (float (E (boss)->vr_ag == 1.0f), qstr::the_boss_is_an_armed_humanoid);
		// VR_AT_Check(boss.ar_tier == 1 + AR_BOSS_MARK, "the boss is worth a boss's tier");
		qc::VR_AT_Check (float (E (boss)->ar_tier == 9.0f), qstr::the_boss_is_worth_a_boss);
		qc::VR_AT_Check (float (E (boss)->vr_ag_code > 0.0f), qstr::the_boss_holds_a_gun);
		float t91 = qc::VR_ARENA_FieldCap ();
		qc::VR_AT_Check (float (G->ar_alive_peak <= t91), qstr::the_boss_wave_respects_the_field);
		qc::VR_AT_End ();
		return;
	}
}

// vr_arena_test.qc:712
float VR_AT_FloorUnder (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_FloorUnder);
	// (TRUE: its own foes are not what is being looked for)
	bi::traceline (p + glm::vec3 (0.0f, 0.0f, 4.0f), p + glm::vec3 (0.0f, 0.0f, -600.0f), 1.0f, G->world);
	if ((G->trace_allsolid || G->trace_startsolid) || (G->trace_fraction >= 1.0f))
	{
		return 9999.0f;
	}
	return p.z - G->trace_endpos.z;
}

// vr_arena_test.qc:719
void VR_AT4_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT4_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = qstr::test_4_needs_the_arena_on.id ();
		QCPP_CALL (753051, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	G->vr_at_step = 0.0f;
	G->vr_at_until = G->time + 60.0f;
	bi::dprint (qstr::arena_t4_places_nl);
}

// vr_arena_test.qc:727
void VR_AT4_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT4_Frame);
	float t10 = F (87717); // (read before written on a path: the VM's slot)
	if (G->vr_at_step == 0.0f)
	{
		if (G->ar_wave < 1.0f)
		{
			return;
		}
		float ground = qc::VR_ARENA_SpotCount (1.0f);
		float high = qc::VR_ARENA_SpotCount (2.0f);
		bi::dprint (bi::sprintf (qstr::arena_t4_places_ground_g_high, ground, high));
		glm::vec3 g_ = qc::VR_ARENA_SpawnPlace (0.0f);
		glm::vec3 h = qc::VR_ARENA_SpawnPlace (1.0f);
		float fg = qc::VR_AT_FloorUnder (g_);
		float fh = qc::VR_AT_FloorUnder (h);
		bi::dprint (bi::sprintf (qstr::arena_t4_ground_place_g_g, g_.x, g_.y, g_.z, fg));
		bi::dprint (bi::sprintf (qstr::arena_t4_high_place_g_g, h.x, h.y, h.z, fh));
		qc::VR_AT_Check (float (fg < 300.0f), qstr::a_foe_put_on_a_ground);
		qc::VR_AT_Check (float (fh < 300.0f), qstr::a_foe_put_on_a_high);
		qc::VR_AT_Check (float (qbi::vlen (g_ - h) > 1.0f), qstr::the_two_kinds_of_place_are);
		if (high > 0.0f)
		{
			qc::VR_AT_Check (float (ground > 0.0f), qstr::a_map_with_high_places_has);
			qc::VR_AT_Check (float (h.z > g_.z), qstr::the_high_places_are_above_the);
		}
		int dummy = bi::spawn ().ofs ();
		Ent (dummy).set (&qfields::classname, qstr::arena_test_place);
		Ent (dummy).set (&qfields::origin, g_);
		// (a place only counts as held while something live is standing on it)
		Ent (dummy).set (&qfields::health, 1.0f);
		Ent (dummy).set (&qfields::ar_slot, G->ar_wave);
		glm::vec3 next = qc::VR_ARENA_SpawnPlace (0.0f);
		bi::dprint (bi::sprintf (qstr::arena_t4_past_a_taken_place, next.x, next.y, next.z));
		qc::VR_AT_Check (float (qbi::vlen (next - g_) > 1.0f), qstr::a_place_already_holding_a_foe);
		qc::VR_AT_Check (float (qc::VR_AT_FloorUnder (next) < 600.0f), qstr::the_place_it_fell_back_to);
		bi::remove (Ent (dummy));
		G->vr_at_step = 1.0f;
		return;
	}
	float nfoes = 0.0f;
	float ntilted = 0.0f;
	int f = bi::nextent (G->world).ofs ();
	while (frame.turn () && f)
	{
		float t0 = E (f)->ar_slot > 0.0f;
		if (QI (t0))
		{
			t10 = E (f)->health > 0.0f;
		}
		t0 = t0 && t10;
		if (QI (t0))
		{
			t10 = (float)((int)E (f)->flags & (int)qk::FL_MONSTER);
		}
		if (t0 && t10)
		{
			nfoes = nfoes + 1.0f;
			t0 = qbi::fabs (E (f)->angles.x) > 0.00999999978f;
			if (!QI (t0))
			{
				t10 = qbi::fabs (E (f)->angles.z) > 0.00999999978f;
			}
			if (t0 || t10)
			{
				ntilted = ntilted + 1.0f;
				bi::dprint (bi::sprintf (qstr::arena_t4_s_tilted_pitch_g,
				                         E (f)->classname.bits (),
				                         E (f)->angles.x,
				                         E (f)->angles.z));
			}
		}
		f = bi::nextent (Ent (f)).ofs ();
	}
	if (nfoes < qbi::min_ (2.0f, G->ar_plan_n))
	{
		return;
	}
	bi::dprint (bi::sprintf (qstr::arena_t4_foes_in_the_field, nfoes, ntilted));
	qc::VR_AT_Check (float (ntilted == 0.0f), qstr::the_wave_s_foes_come_in);
	qc::VR_AT_End ();
}

// vr_arena_test.qc:806
float VR_AT5_Factor ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Factor);
	// float() VR_AT5_Factor = { return VR_ARENA_Skill(VR_AT5_EASY, VR_AT5_HARD, VR_AT5_NIGHTMARE); }
	return qc::VR_ARENA_Skill (qk::VR_AT5_EASY, qk::VR_AT5_HARD, qk::VR_AT5_NIGHTMARE);
}

// vr_arena_test.qc:811
void VR_AT5_FactorAt (float xImpact, float xEasy, float xHard, float xNight, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_FactorAt);
	bi::cvar_set (qstr::vr_arena_skill_impact, Str (QI (bi::ftos (xImpact).bits ())));
	qc::VR_AT_SetSkill (0.0f);
	float t0 = qc::VR_AT5_Factor () == xEasy;
	bi::sprintf (qstr::s_at_easy, xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_SetSkill (1.0f);
	t0 = qc::VR_AT5_Factor () == 1.0f;
	bi::sprintf (qstr::s_at_normal, xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_SetSkill (2.0f);
	t0 = qc::VR_AT5_Factor () == xHard;
	bi::sprintf (qstr::s_at_hard, xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_SetSkill (3.0f);
	t0 = qc::VR_AT5_Factor () == xNight;
	bi::sprintf (qstr::s_at_nightmare, xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_skill_impact);
		bi::dprint (bi::sprintf (qstr::arena_t5_impact_g_skill_g, t0, sk, qc::VR_AT5_Factor ()));
		sk = sk + 1.0f;
	}
}

// vr_arena_test.qc:828
float VR_AT5_PlanSize (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_PlanSize);
	// float(float xWave) VR_AT5_PlanSize = { VR_ARENA_Plan(xWave); return ar_plan_n; }
	qc::VR_ARENA_Plan (xWave);
	return G->ar_plan_n;
}

// vr_arena_test.qc:832
void VR_AT5_PlanSizes (float xWave, float xEasy, float xNormal, float xHard, float xNight, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_PlanSizes);
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		float want = sk == 0.0f ? xEasy : (sk == 1.0f ? xNormal : (sk == 2.0f ? xHard : xNight));
		qc::VR_AT_SetSkill (sk);
		float got = qc::VR_AT5_PlanSize (xWave);
		float t0 = got == want;
		bi::sprintf (qstr::s_at_skill_g_plans_g, xWhat, sk, got, want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::dprint (bi::sprintf (qstr::arena_t5_s_skill_g_g, xWhat, sk, got));
		sk = sk + 1.0f;
	}
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:848
void VR_AT5_Caps (float xKnob, float xEasy, float xNormal, float xHard, float xNight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Caps);
	bi::cvar_set (qstr::vr_arena_max_alive, Str (QI (bi::ftos (xKnob).bits ())));
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		float want = sk == 0.0f ? xEasy : (sk == 1.0f ? xNormal : (sk == 2.0f ? xHard : xNight));
		qc::VR_AT_SetSkill (sk);
		float got = qc::VR_ARENA_FieldCap ();
		// VR_AT_Check(got == want && got >= 1 && got <= AR_FIELD_MAX,
		float t0 = (got == want) && (got >= 1.0f) && (got <= 16.0f);
		bi::sprintf (qstr::vr_arena_max_alive_g_at, xKnob, sk, want, got);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::dprint (bi::sprintf (qstr::arena_t5_cap_of_knob_g, xKnob, sk, got));
		sk = sk + 1.0f;
	}
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n8);
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:868
void VR_AT5_Gate (float xGate, float xEasy, float xNormal, float xHard, float xNight, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Gate);
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		float want = sk == 0.0f ? xEasy : (sk == 1.0f ? xNormal : (sk == 2.0f ? xHard : xNight));
		qc::VR_AT_SetSkill (sk);
		float got = qc::VR_ARENA_WaveAdj (xGate);
		float t0 = (got == want) && (got >= 2.0f);
		bi::sprintf (qstr::s_arrives_at_wave_g_at, xWhat, want, sk, got);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::dprint (bi::sprintf (qstr::arena_t5_s_at_skill_g, xWhat, sk, got));
		sk = sk + 1.0f;
	}
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:883
float VR_AT5_Unarmed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Unarmed);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i)) && (game::at (G->ar_plan_gun, i) == qk::AR_FIST))
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:896
void VR_AT5_Early ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Early);
	qc::VR_AT_SetSkill (0.0f);
	float e = qc::VR_ARENA_EarlyUnarmed ();
	float ew = qc::VR_ARENA_WaveAdj (4.0f);
	qc::VR_AT_SetSkill (1.0f);
	float n = qc::VR_ARENA_EarlyUnarmed ();
	float nw = qc::VR_ARENA_WaveAdj (4.0f);
	qc::VR_AT_SetSkill (2.0f);
	float h = qc::VR_ARENA_EarlyUnarmed ();
	qc::VR_AT_SetSkill (3.0f);
	float m = qc::VR_ARENA_EarlyUnarmed ();
	float mw = qc::VR_ARENA_WaveAdj (4.0f);
	qc::VR_AT_Check (float ((e > n) && (n > h) && (h > m)), qstr::more_of_the_first_waves_humanoids);
	qc::VR_AT_Check (float ((m > 0.0f) && (e <= 0.5f)), qstr::the_unarmed_share_stays_a_share);
	bool t0 = (ew == 7.0f) && (nw == 4.0f);
	bool t1 = mw == 2.0f;
	qc::VR_AT_Check (float (t0 && t1), qstr::and_its_window_reaches_wave_7);
	qc::VR_ARENA_Plan (3.0f);
	qc::VR_AT_Check (float (qc::VR_AT5_Unarmed () == 0.0f), qstr::no_unarmed_grunt_at_wave_3);
	qc::VR_ARENA_Plan (4.0f);
	qc::VR_AT_Check (float (qc::VR_AT5_Unarmed () == 0.0f), qstr::no_unarmed_grunt_at_wave_4);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_EarlyUnarmed () == 0.200000003f) && (qc::VR_ARENA_WaveAdj (4.0f) == 4.0f)),
	                 qstr::vr_arena_skill_impact_0_leaves);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	bi::dprint (bi::sprintf (qstr::arena_t5_unarmed_share_g_g, e, n, h, m, ew, nw, mw));
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:922
void VR_AT5_Bestiary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Bestiary);
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (5.0f, 1.0f) == qk::AR_SP_ZOMBIE) &&
	                        (qc::VR_ARENA_ClassicKind (6.0f, 1.0f) == qk::AR_SP_DOG)),
	                 qstr::a_dog_from_wave_6_at);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (3.0f, 2.0f) == qk::AR_SP_ZOMBIE) &&
	                        (qc::VR_ARENA_ClassicKind (4.0f, 2.0f) == qk::AR_SP_KNIGHT)),
	                 qstr::a_knight_from_wave_4_at);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (7.0f, 2.0f) == qk::AR_SP_KNIGHT) &&
	                        (qc::VR_ARENA_ClassicKind (8.0f, 2.0f) == qk::AR_SP_OGRE)),
	                 qstr::an_ogre_from_wave_8_at);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (11.0f, 3.0f) == qk::AR_SP_KNIGHT) &&
	                        (qc::VR_ARENA_ClassicKind (12.0f, 3.0f) == qk::AR_SP_FIEND)),
	                 qstr::a_fiend_from_wave_12_at);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (15.0f, 3.0f) == qk::AR_SP_FIEND) &&
	                        (qc::VR_ARENA_ClassicKind (16.0f, 3.0f) == qk::AR_SP_HKNIGHT)),
	                 qstr::a_death_knight_from_wave_16);
	qc::VR_AT_Check (float ((qc::VR_ARENA_BossKind (9.0f) == qk::AR_SP_ENFORCER) &&
	                        (qc::VR_ARENA_BossKind (10.0f) == qk::AR_SP_OGRE)),
	                 qstr::an_ogre_boss_from_wave_10);
	qc::VR_AT_Check (float ((qc::VR_ARENA_BossKind (15.0f) == qk::AR_SP_OGRE) &&
	                        (qc::VR_ARENA_BossKind (16.0f) == qk::AR_SP_HKNIGHT)),
	                 qstr::a_death_knight_boss_from_wave);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (1.0f, 1.0f) == qk::AR_SP_ZOMBIE) &&
	                        (qc::VR_ARENA_ClassicKind (2.0f, 1.0f) == qk::AR_SP_DOG)),
	                 qstr::a_dog_from_wave_2_at);
	// VR_AT_Check(VR_ARENA_ClassicKind(3, 2) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(4, 2) == AR_SP_OGRE, "a knight from wave 2 and an ogre from wave 4 at Nightmare")
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (3.0f, 2.0f) == qk::AR_SP_KNIGHT) &&
	                        (qc::VR_ARENA_ClassicKind (4.0f, 2.0f) == qk::AR_SP_OGRE)),
	                 qstr::a_knight_from_wave_2_and);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (7.0f, 3.0f) == qk::AR_SP_KNIGHT) &&
	                        (qc::VR_ARENA_ClassicKind (8.0f, 3.0f) == qk::AR_SP_FIEND)),
	                 qstr::a_fiend_from_wave_8_at);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (11.0f, 3.0f) == qk::AR_SP_FIEND) &&
	                        (qc::VR_ARENA_ClassicKind (12.0f, 3.0f) == qk::AR_SP_HKNIGHT)),
	                 qstr::a_death_knight_from_wave_12);
	qc::VR_AT_Check (float ((qc::VR_ARENA_BossKind (5.0f) == qk::AR_SP_ENFORCER) &&
	                        (qc::VR_ARENA_BossKind (6.0f) == qk::AR_SP_OGRE)),
	                 qstr::an_ogre_boss_from_wave_6);
	qc::VR_AT_Check (float ((qc::VR_ARENA_BossKind (11.0f) == qk::AR_SP_OGRE) &&
	                        (qc::VR_ARENA_BossKind (12.0f) == qk::AR_SP_HKNIGHT)),
	                 qstr::a_death_knight_boss_from_wave_2);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (8.0f, 1.0f) == qk::AR_SP_ZOMBIE) &&
	                        (qc::VR_ARENA_ClassicKind (9.0f, 1.0f) == qk::AR_SP_DOG)),
	                 qstr::a_dog_not_before_wave_9);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (3.0f, 2.0f) == qk::AR_SP_ZOMBIE) &&
	                        (qc::VR_ARENA_ClassicKind (7.0f, 2.0f) == qk::AR_SP_KNIGHT)),
	                 qstr::a_knight_from_wave_7_at);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (10.0f, 2.0f) == qk::AR_SP_KNIGHT) &&
	                        (qc::VR_ARENA_ClassicKind (11.0f, 2.0f) == qk::AR_SP_OGRE)),
	                 qstr::an_ogre_not_before_wave_11);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ClassicKind (18.0f, 3.0f) == qk::AR_SP_FIEND) &&
	                        (qc::VR_ARENA_ClassicKind (19.0f, 3.0f) == qk::AR_SP_HKNIGHT)),
	                 qstr::a_death_knight_not_before_wave);
	float t124 = qc::VR_ARENA_BossKind (12.0f);
	qc::VR_AT_Check (float ((t124 == qk::AR_SP_ENFORCER) && (qc::VR_ARENA_BossKind (13.0f) == qk::AR_SP_OGRE)),
	                 qstr::an_ogre_boss_not_before_wave);
	bi::dprint (qstr::arena_t5_boss_kinds_an_ogre);
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:954
void VR_AT5_ObeyGates (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_ObeyGates);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t0;
	float seen2 = 0.0f;
	float seen3 = 0.0f;
	float first2 = 0.0f;
	qc::VR_AT_SetSkill (xSkill);
	float g2 = qc::VR_ARENA_WaveAdj (qk::AR_W_TIER2);
	float g3 = qc::VR_ARENA_WaveAdj (qk::AR_W_TIER3);
	float gd = qc::VR_ARENA_WaveAdj (qk::AR_W_DOG);
	float go = qc::VR_ARENA_WaveAdj (qk::AR_W_OGRE);
	float gf = qc::VR_ARENA_WaveAdj (qk::AR_W_FIEND);
	float gh = qc::VR_ARENA_WaveAdj (qk::AR_W_HKNIGHT);
	float w = 1.0f;
	while (frame.turn () && (w <= 34.0f))
	{
		qc::VR_ARENA_Plan (w);
		t0 = qc::VR_AT_OffSchedule (w) == 0.0f;
		bi::sprintf (qstr::wave_g_no_gun_before_the_2, w, xSkill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// (the second rung's first gun, the super shotgun)
		g2 = qc::VR_ARENA_GunEligible (3.0f);
		// (the third rung's first gun, the grenade launcher)
		g3 = qc::VR_ARENA_GunEligible (6.0f);
		if (w < gd)
		{
			t0 = qc::VR_AT_CountKind (qk::AR_SP_DOG) == 0.0f;
			bi::sprintf (qstr::no_dog_before_wave_g_at, gd, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (w < go)
		{
			t0 = qc::VR_AT_CountKind (qk::AR_SP_OGRE) == 0.0f;
			bi::sprintf (qstr::no_ogre_before_wave_g_at, go, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (w < gf)
		{
			t0 = qc::VR_AT_CountKind (qk::AR_SP_FIEND) == 0.0f;
			bi::sprintf (qstr::no_fiend_before_wave_g_at, gf, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (w < gh)
		{
			t0 = qc::VR_AT_CountKind (qk::AR_SP_HKNIGHT) == 0.0f;
			bi::sprintf (qstr::no_death_knight_before_wave_g, gh, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		t0 = w >= g2;
		if (QI (t0))
		{
			t1 = qc::VR_AT_HumanoidMaxTier () >= 2.0f;
		}
		if (t0 && t1)
		{
			seen2 = 1.0f;
			if (!QI (first2))
			{
				first2 = w;
			}
		}
		t0 = w >= g3;
		if (QI (t0))
		{
			t1 = qc::VR_AT_HumanoidMaxTier () >= 3.0f;
		}
		if (t0 && t1)
		{
			seen3 = 1.0f;
		}
		w = w + 1.0f;
	}
	t0 = (seen2 && (first2 >= g2)) && first2 <= (g2 + 6.0f);
	bi::sprintf (qstr::the_second_rung_arrives_at_wave, first2, g2, xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::sprintf (qstr::the_third_rung_arrives_too_at, xSkill);
	qc::VR_AT_Check (seen3, Str (QI (F (OFS_RETURN))));
	bi::dprint (bi::sprintf (qstr::arena_t5_gates_at_skill_g, xSkill, g2, g3, gd, go, gf, gh));
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:1000
float VR_AT5_PlanBosses (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_PlanBosses);
	float n = 0.0f;
	qc::VR_ARENA_Plan (xWave);
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_boss, i) != 0.0f)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:1010
void VR_AT5_BossPlan (float xWave, float xSkill, float xWant, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_BossPlan);
	qc::VR_AT_SetSkill (xSkill);
	float got = qc::VR_AT5_PlanBosses (xWave);
	float sz = qc::VR_AT5_PlanSize (xWave);
	float t0 = got == xWant;
	bi::sprintf (qstr::s_wave_g_at_skill_g, xWhat, xWave, xSkill, got, xWant);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(sz >= 1 && sz <= AR_PLAN_MAX, sprintf("%s: its plan of %g foes stays under the cap", xWhat, sz));
	t0 = (sz >= 1.0f) && (sz <= 40.0f);
	bi::sprintf (qstr::s_its_plan_of_g_foes, xWhat, sz);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::dprint (bi::sprintf (qstr::arena_t5_s_wave_g_at, xWhat, xWave, xSkill, sz, got));
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:1022
void VR_AT5_Bosses ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Bosses);
	float t0;
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		float wantEvery = sk < 1.0f ? 6.0f : 5.0f;
		float wantTwice = sk >= 3.0f ? 1.0f : 0.0f;
		t0 = qc::VR_ARENA_BossEvery () == wantEvery;
		bi::sprintf (qstr::a_boss_every_g_waves_at, wantEvery, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_BossTwice () == wantTwice;
		bi::sprintf (qstr::g_big_ones_on_a_boss, 1.0f + wantTwice, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_BossEvery ();
		bi::dprint (bi::sprintf (qstr::arena_t5_boss_gap_at_skill, sk, t0, 1.0f + qc::VR_ARENA_BossTwice ()));
		sk = sk + 1.0f;
	}
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (!qc::VR_ARENA_IsBossWave (5.0f)), qstr::no_boss_wave_on_wave_5);
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (6.0f), qstr::the_boss_wave_comes_on_wave);
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (12.0f), qstr::and_on_wave_12_a_boss);
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_IsBossWave (5.0f) && !qc::VR_ARENA_IsBossWave (6.0f)),
	                 qstr::at_normal_wave_5_as_the);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (5.0f), qstr::and_at_nightmare);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float (qc::VR_ARENA_BossEvery () == 5.0f), qstr::at_impact_0_the_gap_is);
		qc::VR_AT_Check (float (!qc::VR_ARENA_BossTwice ()), qstr::at_impact_0_a_boss_wave);
		sk = sk + 1.0f;
	}
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	bi::cvar_set (qstr::vr_arena_boss_every, qstr::n0);
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float ((qc::VR_ARENA_BossEvery () == 0.0f) && !qc::VR_ARENA_IsBossWave (5.0f) &&
		                        !qc::VR_ARENA_IsBossWave (6.0f)),
		                 qstr::vr_arena_boss_every_0_means);
		sk = sk + 1.0f;
	}
	bi::cvar_set (qstr::vr_arena_boss_every, qstr::n5);
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT5_BossPlan (5.0f, 0.0f, 0.0f, qstr::easy_holds_its_boss_wave_back);
	qc::VR_AT5_BossPlan (6.0f, 0.0f, 1.0f, qstr::easy_s_boss_wave_a_wave);
	qc::VR_AT5_BossPlan (12.0f, 0.0f, 1.0f, qstr::easy_s_next_one);
	qc::VR_AT5_BossPlan (5.0f, 1.0f, 1.0f, qstr::normal_s_boss_wave);
	qc::VR_AT5_BossPlan (10.0f, 1.0f, 1.0f, qstr::and_the_next_still_the_one);
	qc::VR_AT5_BossPlan (5.0f, 2.0f, 1.0f, qstr::hard_s);
	qc::VR_AT5_BossPlan (5.0f, 3.0f, 2.0f, qstr::nightmare_brings_two_at_once);
	qc::VR_AT5_BossPlan (10.0f, 3.0f, 2.0f, qstr::two_on_every_boss_wave_there);
	qc::VR_AT5_BossPlan (15.0f, 3.0f, 2.0f, qstr::two_even_where_its_boss_is);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_ARENA_Plan (10.0f);
	qc::VR_AT_Check (float ((G->ar_plan_boss[0] == 1.0f) && (G->ar_plan_boss[1] == 2.0f)), qstr::its_second_big_one_is_the);
	qc::VR_AT_Check (float ((G->ar_plan_kind[0] == qk::AR_SP_OGRE) && (G->ar_plan_kind[1] == qk::AR_SP_OGRE)),
	                 qstr::the_same_ogre_twice);
	qc::VR_ARENA_Plan (15.0f);
	float t1 = G->ar_plan_kind[1] == qk::AR_SP_HKNIGHT;
	qc::VR_AT_Check (float ((G->ar_plan_kind[0] == qk::AR_SP_HKNIGHT) && t1), qstr::the_same_death_knight_twice_where);
	bi::dprint (bi::sprintf (qstr::arena_t5_a_nightmare_boss_wave,
	                         G->ar_plan_kind[0],
	                         G->ar_plan_boss[0],
	                         G->ar_plan_kind[1],
	                         G->ar_plan_boss[1]));
	qc::VR_AT_SetSkill (1.0f);
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		float want1 = sk < 1.0f ? 76.0f : (sk < 2.0f ? 101.0f : (sk < 3.0f ? 126.0f : 151.0f));
		float want2 = sk < 1.0f ? 38.0f : (sk < 2.0f ? 51.0f : (sk < 3.0f ? 63.0f : 76.0f));
		t0 = qc::VR_ARENA_BossHealth (80.0f, 1.0f) == want1;
		bi::sprintf (qstr::a_boss_s_bulk_at_skill, sk, want1);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_BossHealth (80.0f, 2.0f) == want2;
		bi::sprintf (qstr::and_its_second_half_that_g, want2, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_BossHealth (80.0f, 1.0f);
		F (OFS_RETURN) = qc::VR_ARENA_BossHealth (80.0f, 2.0f);
		bi::dprint (bi::sprintf (qstr::arena_t5_boss_bulk_at_skill, sk, t0, F (OFS_RETURN)));
		sk = sk + 1.0f;
	}
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float ((qc::VR_ARENA_BossHealth (80.0f, 1.0f) == 101.0f) &&
		                        (qc::VR_ARENA_BossHealth (80.0f, 2.0f) == 51.0f)),
		                 qstr::at_impact_0_a_boss_is);
		sk = sk + 1.0f;
	}
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	qc::VR_AT_SetSkill (3.0f);
	bi::cvar_set (qstr::vr_arena_boss_health, qstr::n2);
	qc::VR_AT_Check (float (qc::VR_ARENA_BossHealth (80.0f, 1.0f) == 241.0f), qstr::vr_arena_boss_health_2_times);
	qc::VR_AT_Check (float (qc::VR_ARENA_BossHealth (80.0f, 2.0f) == 121.0f), qstr::and_its_second_one_half_that);
	bi::cvar_set (qstr::vr_arena_boss_health, qstr::n1_25);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n4);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_BossHealth (80.0f, 1.0f) == 1.0f) &&
	                        (qc::VR_ARENA_BossHealth (80.0f, 2.0f) == 1.0f)),
	                 qstr::a_boss_is_never_left_with);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:1129
float VR_AT5_ArmourGap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_ArmourGap);
	float first = 0.0f;
	float w = 1.0f;
	while (frame.turn () && (w <= 24.0f))
	{
		if (!QI (qc::VR_ARENA_ArmourKind (w)))
		{
		}
		else if (!QI (first))
		{
			first = w;
		}
		else
		{
			return w - first;
		}
		w = w + 1.0f;
	}
	return 0.0f;
}

// vr_arena_test.qc:1143
float VR_AT5_OfferDupes (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_OfferDupes);
	float dup = 0.0f;
	qc::VR_ARK_Choose (xWave);
	float i = 0.0f;
	while (frame.turn () && (i < G->ark_offer_n))
	{
		float j = i + 1.0f;
		while (frame.turn () && (j < G->ark_offer_n))
		{
			float t0 = game::at (G->ark_offer_bit, i);
			if (t0 == game::at (G->ark_offer_bit, j))
			{
				dup = dup + 1.0f;
			}
			j = j + 1.0f;
		}
		i = i + 1.0f;
	}
	return dup;
}

// vr_arena_test.qc:1159
void VR_AT5_Supplies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Supplies);
	float sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		float want = sk < 1.0f ? 3.0f : (sk < 2.0f ? 2.0f : (sk < 3.0f ? 2.0f : 1.0f));
		float t0 = qc::VR_ARENA_MedkitCount (3.0f) == want;
		bi::sprintf (qstr::a_wave_clear_drops_g_medkits, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_MedkitCount (9.0f) == want;
		bi::sprintf (qstr::its_medkits_do_not_thin_out, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		want = sk < 1.0f ? 3.0f : (sk < 2.0f ? 4.0f : (sk < 3.0f ? 5.0f : 6.0f));
		t0 = qc::VR_AT5_ArmourGap () == want;
		bi::sprintf (qstr::an_armour_every_g_waves_at, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		want = sk < 1.0f ? 75.0f : (sk < 2.0f ? 100.0f : (sk < 3.0f ? 125.0f : 150.0f));
		t0 = qc::VR_ARENA_KillScore (1.0f, 0.0f) == want;
		bi::sprintf (qstr::a_first_rung_kill_is_worth, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		want = sk < 1.0f ? 900.0f : (sk < 2.0f ? 1200.0f : (sk < 3.0f ? 1500.0f : 1800.0f));
		t0 = qc::VR_ARENA_KillScore (3.0f, 1.0f) == want;
		bi::sprintf (qstr::a_third_rung_boss_is_worth, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		want = sk < 1.0f ? 563.0f : (sk < 2.0f ? 750.0f : (sk < 3.0f ? 938.0f : 1125.0f));
		t0 = qc::VR_ARENA_WaveBonus (3.0f) == want;
		bi::sprintf (qstr::a_wave_clear_s_bonus_is, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		want = sk < 1.0f ? 2.0f : (sk < 2.0f ? 3.0f : (sk < 3.0f ? 4.0f : 5.0f));
		t0 = qc::VR_ARK_Opt_Count () == want;
		bi::sprintf (qstr::a_boss_clear_offers_g_cards, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_ARENA_MedkitCount (3.0f);
		float t1 = qc::VR_AT5_ArmourGap ();
		float t2 = qc::VR_ARENA_KillScore (1.0f, 0.0f);
		float t3 = qc::VR_ARENA_WaveBonus (3.0f);
		F (OFS_RETURN) = qc::VR_ARK_Opt_Count ();
		bi::dprint (bi::sprintf (qstr::arena_t5_at_skill_g_g, sk, t0, t1, t2, t3, F (OFS_RETURN)));
		sk = sk + 1.0f;
	}
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourKind (3.0f) == 1.0f) && (qc::VR_ARENA_ArmourKind (4.0f) == 0.0f)),
	                 qstr::at_easy_its_armour_comes_on);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourKind (4.0f) == 0.0f) && (qc::VR_ARENA_ArmourKind (6.0f) == 1.0f)),
	                 qstr::at_nightmare_it_waits_until_wave);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourKind (12.0f) != 0.0f) && (qc::VR_ARENA_ArmourKind (18.0f) == 2.0f)),
	                 qstr::and_the_heavier_one_still_from);
	qc::VR_AT_SetSkill (1.0f);
	bi::cvar_set (qstr::vr_arena_medkits_after, qstr::n4);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == qk::AR_KIT_MAX), qstr::an_easy_clear_never_drops_more);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 3.0f), qstr::a_nightmare_clear_thins_even_vr);
	bi::cvar_set (qstr::vr_arena_medkits_after, qstr::n1);
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) >= 1.0f), qstr::a_wave_clear_still_gives_at);
		sk = sk + 1.0f;
	}
	bi::cvar_set (qstr::vr_arena_medkits_after, qstr::n0);
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 0.0f), qstr::vr_arena_medkits_after_0_no_2);
		sk = sk + 1.0f;
	}
	bi::cvar_set (qstr::vr_arena_armor_every, qstr::n12);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_AT5_ArmourGap () == qk::AR_ARMOR_MAX), qstr::a_nightmare_gap_never_stretches_past);
	bi::cvar_set (qstr::vr_arena_armor_every, qstr::n0);
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float (qc::VR_AT5_ArmourGap () == 0.0f), qstr::vr_arena_armor_every_0_no_2);
		sk = sk + 1.0f;
	}
	bi::cvar_set (qstr::vr_arena_score_kill, qstr::n50);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 38.0f), qstr::vr_arena_score_kill_50_at);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 75.0f), qstr::and_at_nightmare_75);
	bi::cvar_set (qstr::vr_arena_score_kill, qstr::n1);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) >= 1.0f), qstr::a_kill_is_never_worth_nothing);
	bi::cvar_set (qstr::vr_arena_score_kill, qstr::n100);
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n5);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_ARK_Opt_Count () == qk::ARK_POOL_N), qstr::a_nightmare_boss_clear_never_offers);
	qc::VR_AT_Check (float (qc::VR_AT5_OfferDupes (5.0f) == 0.0f), qstr::and_its_offer_is_a_different);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARK_Opt_Count () == 4.0f), qstr::an_easy_one_offers_four_of);
	qc::VR_AT_Check (float (qc::VR_AT5_OfferDupes (10.0f) == 0.0f), qstr::and_nothing_is_offered_twice_there);
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n3);
	// (the knobs back to their defaults first: this block reads vr_arena_medkits_after 2 ...)
	qc::VR_AT_SetDefaults ();
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	sk = 0.0f;
	while (frame.turn () && (sk <= 3.0f))
	{
		qc::VR_AT_SetSkill (sk);
		qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 2.0f), qstr::at_impact_0_a_wave_clear);
		qc::VR_AT_Check (float (qc::VR_AT5_ArmourGap () == 4.0f), qstr::at_impact_0_an_armour_comes);
		qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 100.0f), qstr::at_impact_0_a_kill_is);
		qc::VR_AT_Check (float (qc::VR_ARENA_WaveBonus (3.0f) == 750.0f), qstr::at_impact_0_a_clear_is);
		qc::VR_AT_Check (float (qc::VR_ARK_Opt_Count () == 3.0f), qstr::at_impact_0_a_boss_clear);
		sk = sk + 1.0f;
	}
	// (the knobs back to their defaults, the skill back to Normal)
	qc::VR_AT_SetDefaults ();
}

// vr_arena_test.qc:1259
void VR_AT5_BossWave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_BossWave);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = qstr::test_5_s_live_boss_wave.id ();
		QCPP_CALL (754756, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (5.0f), qstr::wave_5_is_a_boss_wave);
	qc::VR_ARENA_FastForward (5.0f);
	G->vr_at_step = 1.0f;
	G->vr_at_until = G->time + 90.0f;
	bi::dprint (qstr::arena_t5_boss_wave_nightmare_nl);
}

// vr_arena_test.qc:1275
// A boss's health with an elite's health factor taken out (VR_Attr_Gain's ceil(health * h) undone: h >= 1).
static float VR_AT5_PlanBulk (int b)
{
	const float health = E (b)->health;
	if (!(int (E (b)->vr_attrs) & int (2.0f))) // (VR_ATTR_ELITE)
		return health;
	const float h = qc::VR_Attr_StatOf (2.0f, 9.0f); // (VR_ATTR_ST_HEALTH)
	return h > 1.0f ? qbi::floor (health / h + 0.001f) : health;
}

void VR_AT5_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t0;
	int boss1 = G->world.ofs ();
	int boss2 = G->world.ofs ();
	float n = 0.0f;
	if (G->vr_at_step != 1.0f)
	{
		return;
	}
	// (its jump has not landed yet)
	if (G->ar_wave < 5.0f)
	{
		return;
	}
	int e = bi::findflags (G->world, fld::ar_slot, 5.0f).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t1 = E (e)->ar_tier >= qk::AR_BOSS_MARK;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
			if (boss1 == G->world.ofs ())
			{
				boss1 = e;
			}
			else if (boss2 == G->world.ofs ())
			{
				boss2 = e;
			}
		}
		e = bi::findflags (Ent (e), fld::ar_slot, 5.0f).ofs ();
	}
	// (its second big one comes a beat after the first)
	if (n < 2.0f)
	{
		return;
	}
	t0 = n == 2.0f;
	bi::sprintf (qstr::a_nightmare_boss_wave_has_its, n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Check (float ((E (boss1)->vr_ag == 1.0f) && (E (boss2)->vr_ag == 1.0f)), qstr::both_of_them_armed_humanoids);
	// VR_AT_Check(boss1.ar_tier == 1 + AR_BOSS_MARK && boss2.ar_tier == 1 + AR_BOSS_MARK, "both worth a boss's tier");
	qc::VR_AT_Check (float ((E (boss1)->ar_tier == 9.0f) && (E (boss2)->ar_tier == 9.0f)), qstr::both_worth_a_boss_s_tier);
	qc::VR_AT_Check (float (QCPP_SEQ (E (boss1)->classname, E (boss2)->classname)), qstr::the_same_kind_of_big_one);
	// (An elite's bulk is its plan's times the elite's health factor, ceil'd: taken out again here. The arena makes its
	// armed humanoids elites from vr_elite_arena_wave 4 by a hash of wave and index (ROUND26 "Enemy attributes; the
	// elite"): wave 5's second big one is one, 76 * 1.5 = 114; testfix1.)
	// hi = max(VR_AT5_PlanBulk(boss1), VR_AT5_PlanBulk(boss2));
	float hi = qbi::max_ (VR_AT5_PlanBulk (boss1), VR_AT5_PlanBulk (boss2));
	// lo = min(VR_AT5_PlanBulk(boss1), VR_AT5_PlanBulk(boss2));
	float lo = qbi::min_ (VR_AT5_PlanBulk (boss1), VR_AT5_PlanBulk (boss2));
	t0 = (hi == 151.0f) && (lo == 76.0f);
	bi::sprintf (qstr::their_bulk_g_and_g_want, hi, lo);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::dprint (bi::sprintf (qstr::arena_t5_live_boss_wave_g,
	                         G->ar_wave,
	                         hi,
	                         lo,
	                         E (boss1)->ar_tier,
	                         E (boss2)->ar_tier,
	                         E (boss1)->classname.bits ()));
	G->vr_at_step = 0.0f;
	qc::VR_AT_End ();
}

// vr_arena_test.qc:1317
void VR_AT5_Scaling ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Scaling);
	float t0;
	qc::VR_AT_SetSkill (0.0f);
	float w1easy = qc::VR_AT5_PlanSize (1.0f);
	qc::VR_AT_SetSkill (1.0f);
	float w1norm = qc::VR_AT5_PlanSize (1.0f);
	qc::VR_AT_SetSkill (3.0f);
	float w1night = qc::VR_AT5_PlanSize (1.0f);
	qc::VR_AT_Check (float (w1easy == 1.0f), qstr::wave_1_at_easy_is_a);
	bool t1 = w1norm <= 2.0f;
	qc::VR_AT_Check (float ((w1norm >= 1.0f) && t1), qstr::wave_1_at_normal_is_one);
	qc::VR_AT_Check (float (w1night >= w1norm), qstr::wave_1_at_nightmare_is_not);
	bi::dprint (bi::sprintf (qstr::arena_t5_wave_1_g_g, w1easy, w1norm, w1night));
	qc::VR_AT5_PlanSizes (6.0f, 5.0f, 5.0f, 5.0f, 6.0f, qstr::wave_6);
	qc::VR_AT5_PlanSizes (11.0f, 5.0f, 7.0f, 8.0f, 10.0f, qstr::wave_11);
	qc::VR_AT5_PlanSizes (14.0f, 5.0f, 6.0f, 7.0f, 8.0f, qstr::wave_14);
	qc::VR_AT5_PlanSizes (15.0f, 5.0f, 6.0f, 7.0f, 8.0f, qstr::wave_15_a_boss_wave);
	qc::VR_AT5_Caps (8.0f, 6.0f, 8.0f, 10.0f, 12.0f);
	// (16 at Nightmare: AR_FIELD_MAX holds)
	qc::VR_AT5_Caps (12.0f, 9.0f, 12.0f, 15.0f, 16.0f);
	float w = 1.0f;
	while (frame.turn () && (w <= 40.0f))
	{
		qc::VR_AT_SetSkill (3.0f);
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, sprintf("wave %g at Nightmare plans within the cap", w));
		t0 = (G->ar_plan_n >= 1.0f) && (G->ar_plan_n <= 40.0f);
		bi::sprintf (qstr::wave_g_at_nightmare_plans_within, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_SetSkill (1.0f);
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, sprintf("wave %g at Normal plans within the cap", w));
		t1 = G->ar_plan_n <= 40.0f;
		t0 = (G->ar_plan_n >= 1.0f) && t1;
		bi::sprintf (qstr::wave_g_at_normal_plans_within, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		w = w + 1.0f;
	}
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n0);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_FieldCap () == 1.0f), qstr::vr_arena_max_alive_0_plays);
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n99);
	// VR_AT_Check(VR_ARENA_FieldCap() == AR_FIELD_MAX, "vr_arena_max_alive 99 plays by its clamp (AR_FIELD_MAX)");
	qc::VR_AT_Check (float (qc::VR_ARENA_FieldCap () == 16.0f), qstr::vr_arena_max_alive_99_plays);
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n8);
	qc::VR_AT_SetSkill (1.0f);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n4);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_FieldCap () == 1.0f), qstr::a_factor_of_0_leaves_the);
	w = 1.0f;
	while (frame.turn () && (w <= 20.0f))
	{
		qc::VR_ARENA_Plan (w);
		t0 = G->ar_plan_n >= 1.0f;
		bi::sprintf (qstr::wave_g_still_plans_a_foe, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		w = w + 1.0f;
	}
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT_SetSkill (0.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 8.0f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = qk::AR_TICK;
		QCPP_CALL (755034, 2, game::entry<qc::VR_ARENA_SkillTime>);
		t1 = F (OFS_RETURN) == 2.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::at_easy_the_arena_waits_longer);
	qc::VR_AT_SetSkill (1.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 6.0f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = qk::AR_TICK;
		QCPP_CALL (755049, 2, game::entry<qc::VR_ARENA_SkillTime>);
		t1 = F (OFS_RETURN) == 1.5f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::at_normal_the_beats_are_the);
	qc::VR_AT_SetSkill (2.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 4.80000019f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = qk::AR_TICK;
		QCPP_CALL (755064, 2, game::entry<qc::VR_ARENA_SkillTime>);
		t1 = F (OFS_RETURN) == 1.20000005f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::at_hard_they_are_shorter);
	qc::VR_AT_SetSkill (3.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 4.0f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = qk::AR_TICK;
		QCPP_CALL (755079, 2, game::entry<qc::VR_ARENA_SkillTime>);
		t1 = F (OFS_RETURN) == 1.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::at_nightmare_shortest);
	F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
	F (OFS_PARM1) = qk::AR_TICK;
	QCPP_CALL (755087, 2, game::entry<qc::VR_ARENA_SkillTime>);
	qc::VR_AT_Check (float (F (OFS_RETURN) >= qk::AR_TICK), qstr::a_wave_s_foes_never_come);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n4);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 6.0f), qstr::a_factor_of_0_leaves_the_2);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	bi::dprint (qstr::arena_t5_beats_wave_delay_8);
	qc::VR_AT_SetSkill (1.0f);
}

// vr_arena_test.qc:1395
void VR_AT5_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Begin);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// the table's own steps
	qc::VR_AT5_FactorAt (1.0f, qk::VR_AT5_EASY, qk::VR_AT5_HARD, qk::VR_AT5_NIGHTMARE, qstr::impact_1);
	// the skill changes nothing
	qc::VR_AT5_FactorAt (0.0f, 1.0f, 1.0f, 1.0f, qstr::impact_0);
	// the deviation from 1 doubled
	qc::VR_AT5_FactorAt (2.0f, 0.5f, 1.5f, 2.0f, qstr::impact_2);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n10);
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_Skill (0.0f, 5.0f, 9.0f) == 1.0f), qstr::normal_is_always_as_the_knobs);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_Skill (0.0f, 2.0f, 3.0f) == 0.0f), qstr::the_factor_is_never_below_0);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	qc::VR_AT_SetSkill (0.0f);
	float soft = qc::VR_AT5_Factor ();
	qc::VR_AT_SetSkill (2.0f);
	float hard = qc::VR_AT5_Factor ();
	qc::VR_AT_SetSkill (3.0f);
	float worst = qc::VR_AT5_Factor ();
	qc::VR_AT_Check (float ((soft < 1.0f) && (hard > 1.0f) && (worst > hard)), qstr::easy_softer_hard_and_nightmare_harder);
	// (what the factor does to a wave: its counts, the field's cap, the arena's beats)
	qc::VR_AT5_Scaling ();
	qc::VR_AT5_Gate (qk::AR_W_TIER2, 13.0f, 10.0f, 8.0f, 6.0f, qstr::the_ladder_s_second_rung);
	qc::VR_AT5_Gate (qk::AR_W_TIER3, 21.0f, 18.0f, 16.0f, 14.0f, qstr::the_ladder_s_third_rung);
	qc::VR_AT5_Gate (qk::AR_W_KNIGHT, 7.0f, 4.0f, 2.0f, 2.0f, qstr::the_knights);
	qc::VR_AT5_Gate (qk::AR_W_DOG, 9.0f, 6.0f, 4.0f, 2.0f, qstr::the_dogs);
	qc::VR_AT5_Gate (qk::AR_W_OGRE, 11.0f, 8.0f, 6.0f, 4.0f, qstr::the_ogres);
	qc::VR_AT5_Gate (qk::AR_W_FIEND, 15.0f, 12.0f, 10.0f, 8.0f, qstr::the_fiends);
	qc::VR_AT5_Gate (qk::AR_W_HKNIGHT, 19.0f, 16.0f, 14.0f, 12.0f, qstr::the_death_knights);
	qc::VR_AT5_Gate (4.0f, 7.0f, 4.0f, 2.0f, 2.0f, qstr::the_unarmed_window_of_the_early);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	qc::VR_AT5_Gate (qk::AR_W_FIEND, 12.0f, 12.0f, 12.0f, 12.0f, qstr::the_fiends_at_impact_0);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n2);
	qc::VR_AT5_Gate (qk::AR_W_HKNIGHT, 22.0f, 16.0f, 12.0f, 8.0f, qstr::the_death_knights_at_impact_2);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n4);
	qc::VR_AT5_Gate (qk::AR_W_HKNIGHT, 28.0f, 16.0f, 8.0f, 2.0f, qstr::the_death_knights_at_impact_4);
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// (the first waves' unarmed share and its window)
	qc::VR_AT5_Early ();
	// (which species, and which boss, from which wave)
	qc::VR_AT5_Bestiary ();
	// (the live plans obey the gates at Normal ...)
	qc::VR_AT5_ObeyGates (1.0f);
	// (... and at Nightmare, where everything arrives early)
	qc::VR_AT5_ObeyGates (3.0f);
	// (a boss wave's gap, how many big ones it brings, and how big they are)
	qc::VR_AT5_Bosses ();
	// (a wave clear's medkits and armour, a kill's and a clear's score, a boss clear's offers)
	qc::VR_AT5_Supplies ();
	qc::VR_AT5_BossWave ();
}

// vr_arena_test.qc:1456
float VR_AT_LyingBodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_LyingBodies);
	float n = 0.0f;
	int e = bi::findflags (G->world, fld::ar_expiring, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		n = n + qc::VR_ARENA_BodyLies (Ent (e));
		e = bi::findflags (Ent (e), fld::ar_expiring, 1.0f).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1465
float VR_AT_FoeGuns ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_FoeGuns);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		n = n + qc::VR_EnemyWeapons_CountedIn (Ent (e), 1.0f);
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1474
float VR_AT_Live (Ent xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Live);
	if (xEnt == G->world)
	{
		return 0.0f;
	}
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (e == xEnt.ofs ())
		{
			return 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return 0.0f;
}

// vr_arena_test.qc:1509
float VR_AT6_Edicts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Edicts);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1517
float VR_AT6_CountClass (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_CountClass);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, xClass).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1525
float VR_AT6_Drops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Drops);
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		// (a drop still lying there: not picked up)
		float t0 = E (e)->ar_drop > 0.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (e)->model, qstr::empty));
		}
		if (t0 && QF (t1))
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1537
float VR_AT6_Bodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Bodies);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->ar_slot < 0.0f)
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1550
float VR_AT6_Stuck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Stuck);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (QCPP_SNE (E (e)->model, qstr::empty));
		if (t0)
		{
			F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (Ent (e));
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1564
float VR_AT6_Passing (float xKept)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Passing);
	float t0;
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (xKept != 0.0f)
		{
			t0 = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon);
			if (QI (t0))
			{
				t1 = QI (QCPP_SNE (E (e)->model, qstr::empty));
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (!E (e)->vr_drop_fade);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (qc::VR_AxeStick_IsStuck (Ent (e)) || (E (e)->vr_monster_drop <= 0.0f));
			}
			if (t0 && QF (t1))
			{
				t1 = QI (E (e)->weaponinst != G->world);
				n = (n + 1.0f) + QF (t1);
			}
		}
		else
		{
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			t1 = QI ((t0 != 0.0f) && (E (e)->health > 0.0f));
			t0 = t0 && QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_smallgib));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_limb));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_limb_fountain));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_ar_debris));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_blow));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::bullethole));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_wornpack));
			}
			if (t0 || QF (t1))
			{
				n = n + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1597
void VR_AT_GunBad (Ent e, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunBad);
	if (E (e)->vr_at_gunbad == 1.0f)
	{
		return;
	}
	e.set (&qfields::vr_at_gunbad, 1.0f);
	G->vr_at6_gunbad = G->vr_at6_gunbad + 1.0f;
	if (G->vr_at6_gunbad <= 8.0f)
	{
		bi::dprint (bi::sprintf (qstr::arena_t6_broken_gun_g_s,
		                         G->vr_at6_gunbad,
		                         E (e)->classname.bits (),
		                         E (e)->netname.bits (),
		                         E (e)->origin,
		                         xWhy));
		bi::dprint (bi::sprintf (qstr::owner_s_health_g_alpha_g,
		                         E (E (e)->owner)->classname.bits (),
		                         E (E (e)->owner)->health,
		                         E (e)->alpha,
		                         E (e)->vr_drop_fade,
		                         E (e)->flags,
		                         E (e)->solid,
		                         E (e)->movetype));
		bi::dprint (bi::sprintf (qstr::nextthink_in_g_born_g_now, E (e)->nextthink - G->time, E (e)->vr_drop_born, G->time));
	}
}

// vr_arena_test.qc:1612
void VR_AT_GunScan ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunScan);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int t0;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		if (QCPP_SEQ (E (e)->model, qstr::empty))
		{
		}
		else
		{
			G->vr_at6_gunscans = G->vr_at6_gunscans + 1.0f;
			if (E (e)->vr_drop_fade != 0.0f)
			{
				if (G->time > ((E (e)->vr_drop_fade + qk::VR_DROPCAP_FADE) + 0.5f))
				{
					qc::VR_AT_GunBad (Ent (e), qstr::its_fade_stalled);
				}
			}
			else
			{
				if ((E (e)->carry_player == G->world) && (E (e)->fg_state == 0.0f) &&
				    ((E (e)->solid == qk::SOLID_NOT) || (E (e)->handtouch != game::Fn (fnum::wpnthrow_handtouch))))
				{
					qc::VR_AT_GunBad (Ent (e), qstr::not_to_be_taken_no_hand);
				}
				t0 = QI (E (e)->vr_rigid);
				t1 = (QF (t0) != 0.0f) && (E (e)->carry_player == G->world);
				t0 = QI (QF (t0) && t1);
				if (t0)
				{
					t1 = !qc::VR_AxeStick_IsStuck (Ent (e));
				}
				t0 = QI (QF (t0) && t1);
				if (t0)
				{
					t1 = !bi::physicsdamp (Ent (e), glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f, 1.0f, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
				}
				if (QF (t0) && t1)
				{
					if (E (e)->vr_at_gunbad == 0.0f)
					{
						Ent (e).set (&qfields::vr_at_gunbad, 2.0f);
					}
					else if (E (e)->vr_at_gunbad >= 2.0f)
					{
						t1 = QF (QCPP_ADDRESS (e, fld::vr_at_gunbad, 755594));
						QCPP_STOREP (QI (t1), QI (E (e)->vr_at_gunbad + 1.0f));
					}
					if (E (e)->vr_at_gunbad >= 4.0f)
					{
						qc::VR_AT_GunBad (Ent (e), qstr::no_rigid_body);
					}
				}
				else if (E (e)->vr_at_gunbad >= 2.0f)
				{
					Ent (e).set (&qfields::vr_at_gunbad, 0.0f);
				}
			}
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	e = bi::find (G->world, fld::classname, qstr::vr_ag_weapon).ofs ();
	while (frame.turn () && e)
	{
		G->vr_at6_gunscans = G->vr_at6_gunscans + 1.0f;
		int g_ = E (e)->owner.ofs ();
		t0 = QI (QCPP_SNE (E (e)->model, qstr::empty));
		if (t0)
		{
			t1 = (g_ == G->world.ofs ()) || ((E (g_)->vr_ag_prop.ofs () != e) && (E (g_)->vr_ag_prop2.ofs () != e));
		}
		if (QF (t0) && t1)
		{
			qc::VR_AT_GunBad (Ent (e), qstr::a_foe_s_held_weapon_its);
		}
		e = bi::find (Ent (e), fld::classname, qstr::vr_ag_weapon).ofs ();
	}
}

// vr_arena_test.qc:1660
float VR_AT6_KillOne (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_KillOne);
	int p = qc::VR_PlayerAlive ().ofs ();
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	int e = bi::findflags (G->world, fld::ar_slot, xWave).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_slot, xWave).ofs ();
		if ((E (e)->health > 0.0f) && E (e)->takedamage && (E (e)->ar_slot == xWave) && (G->time >= E (e)->vr_at6_spare))
		{
			G->vr_at6_blows = G->vr_at6_blows + 1.0f;
			float mode = qc::VR_ARENA_Mod (G->vr_at6_blows, 3.0f);
			if ((mode == 2.0f) && E (e)->vr_ag_prop.bits () && !E (e)->vr_at6_spare)
			{
				bi::makevectors (E (e)->angles);
				qc::VR_AG_Disarm (Ent (e), (G->v_right * qc::crandom ()) - G->v_forward, 150.0f, qstr::the_soak_s_blow);
				Ent (e).set (&qfields::vr_at6_spare, G->time + qk::AR_T6_SPARE);
				return 1.0f;
			}
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + (mode == 0.0f ? 100.0f : 1.0f));
			return 1.0f;
		}
		e = next;
	}
	return 0.0f;
}

// vr_arena_test.qc:1687
void VR_AT6_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Begin);
	G->vr_at6_gunbad = 0.0f;
	G->vr_at6_blows = 0.0f;
	G->vr_at6_gunscans = 0.0f;
	F (OFS_PARM0) = G->cvarh_vr_arena_wave_rest;
	QCPP_BUILTIN (755722, 1, 241); // cvar_hget
	G->vr_at6_delay = F (OFS_RETURN);
	bi::cvar_set (qstr::vr_arena_wave_rest, qstr::n1);
	// (the soak: no countdown either; VR_AT_End puts it back)
	bi::cvar_set (qstr::vr_arena_countdown, qstr::n0);
	// (the default's bigger waves: the soak is bounded with them)
	bi::cvar_set (qstr::vr_arena_wave_size, qstr::n1_75);
	G->vr_at6_wave = G->ar_wave;
	G->vr_at6_e0 = 0.0f;
	G->vr_at6_lo0 = 100000.0f;
	G->vr_at6_lo1 = 100000.0f;
	G->vr_at6_peak = 0.0f;
	G->vr_at6_long = 0.0f;
	G->vr_at_until = G->time + 400.0f;
	bi::sprintf (qstr::arena_test_6_soak_to_wave, qk::AR_T6_WAVES);
	bi::dprint (Str (QI (F (OFS_RETURN))));
}

// vr_arena_test.qc:1706
void VR_AT6_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Finish);
	int w;
	float e1 = qc::VR_AT6_Edicts ();
	float d1 = qc::VR_AT6_Drops ();
	float waves = G->ar_wave - G->vr_at6_w0;
	// float span = (AR_T6_WAVES - AR_T6_FROM) - (AR_T6_SPAN - 1);
	float span = 13.0f;
	float grow = G->vr_at6_lo1 - G->vr_at6_lo0;
	bi::dprint (bi::sprintf (qstr::arena_t6_waves_g_edicts_g, waves, G->vr_at6_e0, e1, G->vr_at6_peak, G->vr_at6_d0, d1));
	bi::dprint (bi::sprintf (qstr::arena_t6_floor_g_g_over, G->vr_at6_lo0, G->vr_at6_lo1, span));
	float t0 = qc::VR_AT6_Bodies ();
	float t1 = qc::VR_AT6_CountClass (qstr::thrown_weapon);
	float t90 = qc::VR_AT6_Stuck ();
	bi::dprint (bi::sprintf (qstr::arena_t6_bodies_g_guns_g, t0, t1, t90, G->vr_at6_long));
	t0 = qc::VR_AT6_Passing (0.0f);
	bi::dprint (bi::sprintf (qstr::arena_t6_left_out_of_the, t0, qc::VR_AT6_Passing (1.0f)));
	qc::VR_AT_Check (float (G->ar_wave >= qk::AR_T6_WAVES), qstr::the_soak_reached_its_last_wave);
	qc::VR_AT_Check (float (G->vr_at6_long < qk::AR_STALL), qstr::no_wave_stalled);
	// VR_AT_Check(grow <= AR_T6_LEAK * span, "the map grows no faster than a wave clear's drops");
	qc::VR_AT_Check (float (grow <= span), qstr::the_map_grows_no_faster_than);
	t0 = qc::VR_AT_LyingBodies ();
	qc::VR_AT_Check (float (t0 <= qbi::cvar_hget (G->cvarh_vr_arena_corpse_max)), qstr::no_more_bodies_lie_than_vr);
	t0 = qc::VR_AT_FoeGuns ();
	qc::VR_AT_Check (float (t0 <= qbi::cvar_hget (G->cvarh_vr_arena_gun_max)), qstr::no_more_of_the_foes_guns);
	// arenafix (2026-12-04): the check was "d1 <= 5 * (vr_arena_item_waves + 1)", a count from before the budget
	// director: its clears drop up to ~14 supplies (2 medkits, armour, up to 9 shards, ammo, a power-up), so 15 lying
	// was crossed on vrtesthall (18: clears 30 and 31 only, the expiry right) on 2026-12-02's next as on today's. What it
	// stands for, checked directly: no supply older than vr_arena_item_waves clears still lies there (fading is going).
	float oldest = 100000.0f;
	{
		// what lies at the end, by the clear that dropped it ("w<wave>:<n>", fading ones apart)
		int byWave[64] = {};
		int fading = 0;
		for (int d = bi::nextent (G->world).ofs (); d; d = bi::nextent (Ent (d)).ofs ())
		{
			if (E (d)->ar_drop <= 0.0f || !QCPP_SNE (E (d)->model, qstr::empty))
				continue;
			if (E (d)->ar_expiring > 0.0f)
				fading++;
			else
			{
				byWave[int (E (d)->ar_drop_wave) & 63]++;
				oldest = za::fmin (oldest, E (d)->ar_drop_wave);
			}
		}
		int at = q_snprintf (vr_at6_drops_msg, sizeof vr_at6_drops_msg, "arena: t6 drops lying at wave %g:", G->ar_wave);
		for (int w = 0; w < 64 && at > 0 && at < int (sizeof vr_at6_drops_msg) - 16; w++)
			if (byWave[w])
				at += q_snprintf (vr_at6_drops_msg + at, sizeof vr_at6_drops_msg - at, " w%d:%d", w, byWave[w]);
		q_snprintf (vr_at6_drops_msg + at, sizeof vr_at6_drops_msg - at, " (fading %d)\n", fading);
		bi::dprint (Str (PR_SetEngineString (vr_at6_drops_msg)));
	}
	// (was: VR_AT_Check(d1 <= AR_T6_DROPS * (cvar_hget(cvarh_vr_arena_item_waves) + 1), "a wave clear's drops go vr_arena_item_waves clears on");)
	// The last clear was wave ar_wave - 1 (or ar_wave, between its clear and the next wave): its expiry fades the
	// clears up to (that wave - item_waves), so what lies is from ar_wave - item_waves on.
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_item_waves);
	qc::VR_AT_Check (float (t0 <= 0.0f || oldest >= G->ar_wave - t0), qstr::a_wave_clear_s_drops_go);
	bi::dprint (bi::sprintf (qstr::arena_t6_gun_scan_g_weapons, G->vr_at6_gunscans, G->vr_at6_gunbad, G->vr_dropcap_mended));
	int pl = qc::VR_PlayerAlive ().ofs ();
	// entity w = CreateThrownWeapon(pl, WID_SHOTGUN, 0, world, pl.origin + '64 0 16', '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	w = QCALLI (qc::CreateThrownWeapon,
	            pl,
	            4.0f,
	            0.0f,
	            G->world,
	            E (pl)->origin + glm::vec3 (64.0f, 0.0f, 16.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::VR_EnemyWeapons_Fade (Ent (w));
	Ent (w).set (&qfields::think, game::Fn (fnum::SUB_Null));
	qc::VR_EnemyWeapons_MendFades ();
	float on = E (w)->think == game::Fn (fnum::VR_EnemyWeapons_FadeThink);
	Ent (w).set (&qfields::think, game::Fn (fnum::SUB_Null));
	Ent (w).set (&qfields::vr_drop_fade, G->time - 5.0f);
	qc::VR_EnemyWeapons_MendFades ();
	qc::VR_AT_Check (float (on && !qc::VR_AT_Live (Ent (w))), qstr::a_stopped_gun_fade_is_taken);
	qc::VR_AT_Check (float ((G->vr_at6_gunscans > 0.0f) && (G->vr_at6_gunbad == 0.0f)), qstr::no_broken_guns_no_body_not);
	bi::cvar_set (qstr::vr_arena_wave_rest, Str (QI (bi::ftos (G->vr_at6_delay).bits ())));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:1747
void VR_AT6_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Frame);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_6_needs_the_arena_vrarena);
		qc::VR_AT6_Finish ();
		return;
	}
	// (a new wave: count what the last one left)
	if (G->ar_wave != G->vr_at6_wave)
	{
		G->vr_at6_wave = G->ar_wave;
		G->vr_at_until = G->time + 400.0f;
		float n = qc::VR_AT6_Edicts ();
		if (n > G->vr_at6_peak)
		{
			G->vr_at6_peak = n;
		}
		if (G->ar_wave == qk::AR_T6_FROM)
		{
			G->vr_at6_e0 = n;
			G->vr_at6_d0 = qc::VR_AT6_Drops ();
			G->vr_at6_w0 = G->ar_wave;
		}
		float passing = qc::VR_AT6_Passing (0.0f);
		float kept = qc::VR_AT6_Passing (1.0f);
		float net = ((n - qc::VR_AT6_Drops ()) - passing) - kept;
		// if((ar_wave >= AR_T6_FROM && ar_wave < AR_T6_FROM + AR_T6_SPAN) || ar_wave > AR_T6_WAVES - AR_T6_SPAN)
		if (((G->ar_wave >= qk::AR_T6_FROM) && (G->ar_wave < 20.0f)) || (G->ar_wave > 28.0f))
		{
			bi::dprint (bi::sprintf (qstr::arena_t6_wave_g_g_staying, G->ar_wave, net, passing, kept));
		}
		// if(ar_wave >= AR_T6_FROM && ar_wave < AR_T6_FROM + AR_T6_SPAN && net < vr_at6_lo0) { vr_at6_lo0 = net; }
		if ((G->ar_wave >= qk::AR_T6_FROM) && (G->ar_wave < 20.0f) && (net < G->vr_at6_lo0))
		{
			G->vr_at6_lo0 = net;
		}
		// if(ar_wave > AR_T6_WAVES - AR_T6_SPAN && net < vr_at6_lo1) { vr_at6_lo1 = net; }
		if ((G->ar_wave > 28.0f) && (net < G->vr_at6_lo1))
		{
			G->vr_at6_lo1 = net;
		}
		if (qc::VR_ARENA_Mod (G->ar_wave, 4.0f) == 0.0f)
		{
			float t0 = qc::VR_AT6_Drops ();
			float t1 = qc::VR_AT6_Bodies ();
			float t2 = qc::VR_AT6_CountClass (qstr::thrown_weapon);
			float t90 = qc::VR_AT6_Stuck ();
			bi::dprint (bi::sprintf (qstr::arena_t6_wave_g_edicts_g, G->ar_wave, n, t0, t1, t2, t90, G->ar_score));
			// (Box3D's memory as the soak goes: its contact manifolds' pools, MP_PLAN B21)
			bi::localcmd (qstr::vr_physics_mem_nl);
		}
		if (G->ar_wave >= qk::AR_T6_WAVES)
		{
			qc::VR_AT6_Finish ();
			return;
		}
	}
	if (G->ar_wave >= 1.0f && (G->time - G->ar_wave_at) > G->vr_at6_long)
	{
		G->vr_at6_long = G->time - G->ar_wave_at;
	}
	qc::VR_AT_GunScan ();
	qc::VR_AT6_KillOne (G->ar_wave);
}

// vr_arena_test.qc:1796
Ent VR_AT7_Body ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Body);
	int b = bi::spawn ().ofs ();
	Ent (b).set (&qfields::classname, qstr::vr_at7_body);
	Ent (b).set (&qfields::health, -10.0f);
	Ent (b).set (&qfields::ar_slot, -1.0f);
	qc::VR_ARENA_BodyDown (Ent (b));
	return Ent (b);
}

// vr_arena_test.qc:1806
Ent VR_AT7_Drop (float xWave, Str xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Drop);
	int d = bi::spawn ().ofs ();
	Ent (d).set (&qfields::classname, qstr::vr_at7_drop);
	Ent (d).set (&qfields::ar_drop, 1.0f);
	Ent (d).set (&qfields::ar_drop_wave, xWave);
	Ent (d).set (&qfields::model, xModel);
	return Ent (d);
}

// vr_arena_test.qc:1816
Ent VR_AT7_Gun (Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Gun);
	// entity g = CreateThrownWeapon(xBy, WID_SHOTGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_SHOTGUN)),
	int t90 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (4.0f)).ofs ();
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	int g_ = QCALLI (qc::CreateThrownWeapon,
	                 xBy,
	                 4.0f,
	                 0.0f,
	                 QF (t90),
	                 E (xBy)->origin + glm::vec3 (0.0f, 0.0f, 24.0f),
	                 glm::vec3 (0.0f, 0.0f, 0.0f),
	                 glm::vec3 (0.0f, 0.0f, 0.0f),
	                 glm::vec3 (0.0f, 0.0f, 0.0f));
	return Ent (g_);
}

// vr_arena_test.qc:1824
void VR_AT7_PutAway (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_PutAway);
	if (g_ != G->world && !E (g_)->vr_drop_fade)
	{
		qc::VR_Carry_Forget (g_);
		bi::remove (g_);
	}
}

// vr_arena_test.qc:1830
void VR_AT7_Guns (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Guns);
	float g0 = qc::VR_AT_FoeGuns ();
	float taken0 = E (G->ar_mgr)->ark_taken;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	bi::cvar_set (qstr::vr_arena_gun_max, Str (QI (bi::ftos (g0 + 2.0f).bits ())));
	int m = bi::spawn ().ofs ();
	Ent (m).set (&qfields::classname, qstr::vr_at7_foe);
	Ent (m).set (&qfields::flags, qk::FL_MONSTER);
	bi::setorigin (Ent (m), E (p)->origin);
	int g1 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	int g2 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	qc::VR_AT_Check (float ((g1 != G->world.ofs ()) && (g2 != G->world.ofs ())), qstr::guns_a_foe_s_drop_made);
	if ((g1 == G->world.ofs ()) || (g2 == G->world.ofs ()))
	{
		bi::remove (Ent (m));
		G->ar_mgr.set (&qfields::ark_taken, taken0);
		return;
	}
	qc::VR_AT_Check (qc::VR_EnemyWeapons_CountedIn (Ent (g1), 1.0f), qstr::guns_a_foe_s_drop_is);
	// (pulled by a force grab: spared)
	Ent (g1).set (&qfields::fg_state, 1.0f);
	int g3 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	qc::VR_AT_Check (float (qc::VR_AT_FoeGuns () == (g0 + 2.0f)), qstr::guns_past_vr_arena_gun_max);
	qc::VR_AT_Check (float (!E (g1)->vr_drop_fade && E (g2)->vr_drop_fade), qstr::guns_one_pulled_is_spared_the);
	int gp = qc::VR_AT7_Gun (p).ofs ();
	qc::VR_AT_Check (float (!qc::VR_EnemyWeapons_CountedIn (Ent (gp), 1.0f)), qstr::guns_one_the_player_dropped_is);
	qc::VR_AT_Check (float ((qc::VR_AT_FoeGuns () == (g0 + 2.0f)) && !E (g3)->vr_drop_fade),
	                 qstr::guns_and_takes_nothing_s_place);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_SPOIL);
	int g4 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	int g5 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	qc::VR_AT_Check (float ((qc::VR_AT_FoeGuns () == (g0 + 4.0f)) && !E (g3)->vr_drop_fade),
	                 qstr::guns_spoils_keeps_twice_vr_arena);
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	int g6 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	qc::VR_AT_Check (float ((qc::VR_AT_FoeGuns () == (g0 + 2.0f)) && !E (g1)->vr_drop_fade),
	                 qstr::guns_spoils_gone_the_cap_is);
	Ent (g1).set (&qfields::fg_state, 0.0f);
	qc::VR_AT7_PutAway (Ent (g1));
	qc::VR_AT7_PutAway (Ent (g2));
	qc::VR_AT7_PutAway (Ent (g3));
	qc::VR_AT7_PutAway (Ent (g4));
	qc::VR_AT7_PutAway (Ent (g5));
	qc::VR_AT7_PutAway (Ent (g6));
	qc::VR_AT7_PutAway (Ent (gp));
	bi::remove (Ent (m));
	G->ar_mgr.set (&qfields::ark_taken, taken0);
}

// vr_arena_test.qc:1871
void VR_AT7_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_7_needs_the_arena_vrarena);
		qc::VR_AT_End ();
		return;
	}
	int p = qc::VR_PlayerAlive ().ofs ();
	if (p == G->world.ofs ())
	{
		qc::VR_AT_Check (0.0f, qstr::test_7_needs_a_player);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT7_Guns (Ent (p));
	float n0 = qc::VR_AT_LyingBodies ();
	bi::cvar_set (qstr::vr_arena_corpse_fade, qstr::n2);
	bi::cvar_set (qstr::vr_arena_corpse_max, Str (QI (bi::ftos (n0 + 3.0f).bits ())));
	G->vr_at7_held0 = E (p)->mainhand_held;
	G->vr_at7_b0 = qc::VR_AT7_Body ();
	// (a hand on it)
	qc::VR_Hand_Take (Ent (p), qk::cVR_MainHand, G->vr_at7_b0);
	G->vr_at7_b1 = qc::VR_AT7_Body ();
	G->vr_at7_b2 = qc::VR_AT7_Body ();
	G->vr_at7_b3 = qc::VR_AT7_Body ();
	qc::VR_AT_Check (float (qc::VR_AT_LyingBodies () == (n0 + 3.0f)), qstr::bodies_past_vr_arena_corpse_max);
	qc::VR_AT_Check (float (qc::VR_ARENA_BodyLies (G->vr_at7_b0) && !qc::VR_ARENA_BodyLies (G->vr_at7_b1)),
	                 qstr::bodies_one_held_is_kept_the);
	qc::VR_AT_Check (float ((E (G->vr_at7_b2)->ar_expire >= ((G->time + 1.5f) - 0.00999999978f)) &&
	                        (E (G->vr_at7_b2)->ar_expire <= ((G->time + 2.5f) + 0.00999999978f))),
	                 qstr::bodies_one_s_time_is_vr);
	bi::cvar_set (qstr::vr_arena_corpse_max, qstr::n0);
	G->vr_at7_b4 = qc::VR_AT7_Body ();
	// (still dying)
	G->vr_at7_b4.set (&qfields::vr_corpse, 1.0f);
	G->vr_at7_b5 = qc::VR_AT7_Body ();
	// (pulled by a force grab)
	G->vr_at7_b5.set (&qfields::fg_state, 1.0f);
	bi::cvar_set (qstr::vr_arena_item_waves, qstr::n2);
	G->vr_at7_d1 = qc::VR_AT7_Drop (1.0f, qstr::progs_w_medkit_mdl);
	G->vr_at7_d2 = qc::VR_AT7_Drop (2.0f, qstr::progs_w_medkit_mdl);
	int d3 = qc::VR_AT7_Drop (2.0f, qstr::empty).ofs ();
	G->vr_at7_d4 = qc::VR_AT7_Drop (1.0f, qstr::progs_w_medkit_mdl);
	G->vr_at7_d4.set (&qfields::fg_state, 1.0f);
	qc::VR_ARENA_DropsExpire (3.0f);
	qc::VR_AT_Check (float (!qc::VR_AT_Live (Ent (d3))), qstr::drops_one_picked_up_goes_at);
	qc::VR_AT_Check (float (E (G->vr_at7_d1)->ar_expiring && !E (G->vr_at7_d2)->ar_expiring),
	                 qstr::drops_two_clears_old_they_fade);
	G->vr_at_step = 1.0f;
	G->vr_at_until = G->time + 20.0f;
	bi::dprint (qstr::arena_test_7_cleanup_nl);
}

// vr_arena_test.qc:1914
void VR_AT7_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Frame);
	float t0;
	int p = qc::VR_PlayerAlive ().ofs ();
	if (G->vr_at_step == 1.0f)
	{
		// (held: taken again every beat, as a held ragdoll's limb is)
		if (p)
		{
			qc::VR_Hand_Take (Ent (p), qk::cVR_MainHand, G->vr_at7_b0);
		}
		qc::VR_ARENA_Leftovers ();
		t0 = qc::VR_AT_Live (G->vr_at7_b1);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_AT_Live (G->vr_at7_b2);
		}
		if (((t0 || F (OFS_RETURN)) || qc::VR_AT_Live (G->vr_at7_b3)) || qc::VR_AT_Live (G->vr_at7_d1))
		{
			return;
		}
		qc::VR_AT_Check (float (qc::VR_AT_Live (G->vr_at7_b0) && (E (G->vr_at7_b0)->alpha == 0.0f)),
		                 qstr::bodies_held_it_outlives_its_time);
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_b5), qstr::bodies_pulled_by_a_force_grab);
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_b4), qstr::bodies_still_dying_it_outlives_its);
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_d4), qstr::drops_pulled_by_a_force_grab);
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_d2), qstr::drops_one_clear_old_it_lies);
		if (p)
		{
			qc::VR_Hand_Take (Ent (p), qk::cVR_MainHand, G->vr_at7_held0);
		}
		G->vr_at7_b5.set (&qfields::fg_state, 0.0f);
		G->vr_at7_d4.set (&qfields::fg_state, 0.0f);
		G->vr_at7_b4.set (&qfields::vr_corpse, 2.0f);
		G->vr_at7_let = G->time;
		G->vr_at_step = 2.0f;
		return;
	}
	t0 = qc::VR_AT_Live (G->vr_at7_b0);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_AT_Live (G->vr_at7_b5);
	}
	if (((t0 || F (OFS_RETURN)) || qc::VR_AT_Live (G->vr_at7_b4)) || qc::VR_AT_Live (G->vr_at7_d4))
	{
		return;
	}
	// VR_AT_Check(time - vr_at7_let <= AR_HELD_GRACE + 0.1, "let go of, they fade out and go");
	qc::VR_AT_Check (float ((G->time - G->vr_at7_let) <= 3.0999999f), qstr::let_go_of_they_fade_out);
	bi::remove (G->vr_at7_d2);
	qc::VR_AT_End ();
}

// vr_arena_test.qc:1951
float VR_AT8_Bodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT8_Bodies);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (QCPP_SEQ (bi::substring (E (e)->classname, 0.0f, 8.0f).id (), qstr::monster) && E (e)->health <= 0.0f)
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_test.qc:1963
void VR_AT8_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT8_Begin);
	if (G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_8_needs_a_map_with);
		qc::VR_AT_End ();
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		qc::VR_AT_Check (0.0f, qstr::test_8_needs_a_player);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT_Check (VR_ArenaNoSave () == 0 ? 1.0f : 0.0f, Str::engine ("the same map saves with no arena"));
	float n = 0.0f;
	int e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + 1.0f);
			n = n + 1.0f;
		}
		e = next;
	}
	qc::VR_AT_Check (float (n > 0.0f), qstr::the_map_s_monsters_felled);
	G->vr_at8_n0 = -1.0f;
	G->vr_at8_t0 = G->time;
	G->vr_at_until = (G->time + qk::AR_T8_WAIT) + 10.0f;
	bi::dprint (bi::sprintf (qstr::arena_test_8_felled_g_monsters, n));
}

// vr_arena_test.qc:1983
void VR_AT8_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT8_Frame);
	// (a frame on: their deaths through)
	if (G->vr_at8_n0 < 0.0f)
	{
		G->vr_at8_n0 = qc::VR_AT8_Bodies ();
		return;
	}
	if (G->time < (G->vr_at8_t0 + qk::AR_T8_WAIT))
	{
		return;
	}
	float n1 = qc::VR_AT8_Bodies ();
	float marked = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->ar_expiring || E (e)->ar_fell || E (e)->ar_expire)
		{
			marked = marked + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::dprint (bi::sprintf (qstr::arena_t8_bodies_g_g_after, G->vr_at8_n0, n1, G->time - G->vr_at8_t0, marked));
	qc::VR_AT_Check (float (G->vr_at8_n0 > 0.0f), qstr::the_felled_monsters_left_bodies);
	qc::VR_AT_Check (float (marked == 0.0f), qstr::off_the_arena_the_cleanup_marks);
	qc::VR_AT_End ();
}

// vr_arena_test.qc:2024
float VR_AT9_Wave (float i)
{
	const FnFrame frame (fnum::VR_AT9_Wave);
	if (i == 0.0f)
	{
		return 1.0f;
	}
	if (i == 1.0f)
	{
		return 5.0f;
	}
	if (i == 2.0f)
	{
		return 10.0f;
	}
	return 20.0f;
}

// vr_arena_test.qc:2033
void VR_AT9_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT9_Next);
	G->vr_at9_target = qc::VR_AT9_Wave (G->vr_at9_n);
	qc::VR_ARENA_FastForward (G->vr_at9_target);
	G->vr_at9_peak = 0.0f;
	G->vr_at9_kill = G->time + qk::AR_T9_KILL;
	G->vr_at_until = G->time + 200.0f;
}

// vr_arena_test.qc:2042
void VR_AT9_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT9_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_9_needs_the_arena_vrarena);
		qc::VR_AT_End ();
		return;
	}
	float i = 0.0f;
	while (frame.turn () && (i < qk::AR_T9_WAVES))
	{
		float w = qc::VR_AT9_Wave (i);
		bi::cvar_set (qstr::vr_arena_wave_size, qstr::n1);
		qc::VR_ARENA_Plan (w);
		float n1 = G->ar_plan_n;
		bi::cvar_set (qstr::vr_arena_wave_size, qstr::n1_75);
		qc::VR_ARENA_Plan (w);
		F (OFS_RETURN) = qc::VR_ARENA_Pool (w);
		bi::dprint (bi::sprintf (qstr::arena_t9_table_wave_g_total, w, G->ar_plan_n, n1, F (OFS_RETURN)));
		float t0 = G->ar_plan_n > n1;
		bi::sprintf (qstr::wave_g_is_bigger_at_wave, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		i = i + 1.0f;
	}
	qc::VR_AT_Check (float ((qc::VR_ARENA_Pool (1.0f) == 6.0f) && (qc::VR_ARENA_Pool (5.0f) == 7.0f) &&
	                        (qc::VR_ARENA_Pool (9.0f) == 8.0f) && (qc::VR_ARENA_Pool (20.0f) == 8.0f)),
	                 qstr::the_pool_grows_6_7_8);
	bi::cvar_set (qstr::vr_arena_alive_grow, qstr::n0);
	qc::VR_AT_Check (float (qc::VR_ARENA_Pool (20.0f) == 6.0f), qstr::vr_arena_alive_grow_0_the);
	bi::cvar_set (qstr::vr_arena_alive_grow, qstr::n4);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_Pool (1.0f) == 4.0f), qstr::the_pool_at_easy_is_the);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_Pool (1.0f) == 9.0f), qstr::the_pool_at_nightmare_is_the);
	qc::VR_ARENA_Plan (40.0f);
	bi::dprint (bi::sprintf (qstr::arena_t9_wave_40_at_nightmare, G->ar_plan_n));
	// VR_AT_Check(ar_plan_n < AR_PLAN_MAX, "a Nightmare wave 40 is planned whole, under the plan's cap");
	qc::VR_AT_Check (float (G->ar_plan_n < 40.0f), qstr::a_nightmare_wave_40_is_planned);
	qc::VR_AT_SetSkill (1.0f);
	G->vr_at9_n = 0.0f;
	qc::VR_AT9_Next ();
	bi::dprint (qstr::arena_test_9_the_wave_flow);
}

// vr_arena_test.qc:2080
void VR_AT9_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT9_Frame);
	// (its jump: the wave has not begun yet)
	if (G->ar_wave != G->vr_at9_target)
	{
		return;
	}
	float up = qc::VR_ARENA_CountAlive ();
	if (up > G->vr_at9_peak)
	{
		G->vr_at9_peak = up;
	}
	// (the wave is over: its clear ran, the next one waits for its rest)
	if (qc::VR_ARENA_Between () != 0.0f)
	{
		float w = G->ar_wave;
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = qk::AR_TICK;
		QCPP_CALL (756644, 2, game::entry<qc::VR_ARENA_SkillTime>);
		float lo = F (OFS_RETURN);
		bi::dprint (bi::sprintf (qstr::arena_t9_wave_g_total_g,
		                         w,
		                         G->ar_plan_n,
		                         G->ar_plan_live,
		                         G->ar_wave_kills,
		                         G->ar_pool,
		                         G->ar_wave_peak,
		                         G->ar_gap_n));
		bi::dprint (
		    bi::sprintf (qstr::arena_t9_wave_g_gap_range, w, G->ar_gap_lo, G->ar_gap_hi, lo, 2.0f * lo, G->time - G->ar_wave_at));
		float t0 = (G->ar_plan_left == 0.0f) && (G->ar_plan_live == G->ar_plan_n);
		bi::sprintf (qstr::wave_g_put_its_whole_plan, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->ar_wave_kills == G->ar_plan_n;
		bi::sprintf (qstr::wave_g_ended_with_every_one, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->ar_wave_peak <= G->ar_pool) && float (G->vr_at9_peak <= G->ar_pool);
		bi::sprintf (qstr::wave_g_never_had_more_up, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qbi::min_ (G->ar_pool, G->ar_plan_n) - 1.0f;
		t0 = G->ar_wave_peak >= t0;
		bi::sprintf (qstr::wave_g_filled_its_pool_or, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->time - G->ar_wave_at) < qk::AR_STALL;
		bi::sprintf (qstr::wave_g_ended_not_stalled, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		F (OFS_RETURN) = qc::VR_ARENA_Opt_Burst ();
		if (G->ar_plan_n > F (OFS_RETURN))
		{
			t0 = G->ar_gap_n >= 1.0f;
			bi::sprintf (qstr::wave_g_trickled_in_after_its, w);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (G->ar_gap_n > 0.0f)
		{
			// VR_AT_Check(ar_gap_lo >= lo - AR_T9_EPS && ar_gap_hi <= 2 * lo + AR_T9_EPS,
			t0 = G->ar_gap_lo >= (lo - 0.0500000007f) && G->ar_gap_hi <= ((2.0f * lo) + 0.0500000007f);
			bi::sprintf (qstr::wave_g_s_gaps_are_within, w);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		G->vr_at9_n = G->vr_at9_n + 1.0f;
		if (G->vr_at9_n >= qk::AR_T9_WAVES)
		{
			qc::VR_AT_End ();
			return;
		}
		qc::VR_AT9_Next ();
		return;
	}
	if ((G->time >= G->vr_at9_kill) && (up > 0.0f))
	{
		qc::VR_AT_KillOne (G->ar_wave);
		G->vr_at9_kill = G->time + qk::AR_T9_KILL;
	}
}

// vr_arena_test.qc:2132
float VR_AT10_Plates (float xMask)
{
	const FnFrame frame (fnum::VR_AT10_Plates);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 10.0f))
	{
		if ((float)((int)xMask & (int)qc::VR_AgArmor_Bit (i)))
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_test.qc:2141
void VR_AT10_Cell (float xWave, float xBoss, float xBossWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Cell);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t0;
	float c = qc::VR_ARENA_ArmourChance (xWave);
	float best = qc::VR_ARENA_ArmourBest (xWave);
	float pcs = qc::VR_ARENA_ArmourPieces (xWave);
	float want = c;
	float wtype = 0.0f;
	float wpcs = pcs;
	if (xBoss != 0.0f)
	{
		want = c > 0.0f ? 1.0f : 0.0f;
		wtype = qbi::min_ (3.0f, best + 1.0f);
		wpcs = qbi::min_ (10.0f, pcs + qk::AR_ARM_BOSS_PCS);
	}
	else if (xBossWave && (c > 0.0f))
	{
		want = qc::clamp (c + qk::AR_ARM_GUARD, 0.0f, qk::AR_ARM_CAP);
	}
	float n = 0.0f;
	float okType = 1.0f;
	float okMask = 1.0f;
	float seenBest = 0.0f;
	qc::VR_ARENA_ArmourSeed (xWave);
	float k = 0.0f;
	while (frame.turn () && (k < qk::AR_T10_N))
	{
		qc::VR_ARENA_ArmourRoll (xWave, xBoss, xBossWave);
		if (G->ar_arm_type <= 0.0f)
		{
			if (G->ar_arm_mask != 0.0f)
			{
				okMask = 0.0f;
			}
		}
		else
		{
			n = n + 1.0f;
			if (xBoss && (G->ar_arm_type != wtype))
			{
				okType = 0.0f;
			}
			t0 = !xBoss;
			if (QI (t0))
			{
				t1 = (G->ar_arm_type < 1.0f) || (G->ar_arm_type > best);
			}
			if (t0 && t1)
			{
				okType = 0.0f;
			}
			if (G->ar_arm_type == best)
			{
				seenBest = 1.0f;
			}
			t0 = (float)((int)G->ar_arm_mask & (int)3.0f) != 3.0f;
			if (!QI (t0))
			{
				t1 = qc::VR_AT10_Plates (G->ar_arm_mask) != wpcs;
			}
			if (t0 || t1)
			{
				okMask = 0.0f;
			}
		}
		k = k + 1.0f;
	}
	float share = n / qk::AR_T10_N;
	F (OFS_RETURN) = qc::VR_ARENA_SkillLevel ();
	int where = bi::sprintf (qstr::skill_g_wave_g_s_s,
	                         F (OFS_RETURN),
	                         xWave,
	                         xBoss != 0.0f ? qstr::boss.id () : qstr::empty.id (),
	                         xBossWave != 0.0f ? qstr::boss_wave.id () : qstr::empty.id ())
	                .id ();
	bi::dprint (bi::sprintf (qstr::arena_t10_s_chance_g_got, where, want, share, xBoss != 0.0f ? wtype : best, wpcs));
	// VR_AT_Check(fabs(share - want) <= AR_T10_TOL, sprintf("%s: %g armoured, the table says %g", where, share, want));
	t0 = qbi::fabs (share - want) <= 0.0299999993f;
	bi::sprintf (qstr::s_g_armoured_the_table_says, where, share, want);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::sprintf (qstr::s_every_type_within_the_table, where, best);
	qc::VR_AT_Check (okType, Str (QI (F (OFS_RETURN))));
	bi::sprintf (qstr::s_every_armour_the_cuirass_the, where, wpcs);
	qc::VR_AT_Check (okMask, Str (QI (F (OFS_RETURN))));
	if ((n > 0.0f) && (!xBoss) && (best > 1.0f))
	{
		bi::sprintf (qstr::s_the_best_type_turns_up, where);
		qc::VR_AT_Check (seenBest, Str (QI (F (OFS_RETURN))));
	}
}

// vr_arena_test.qc:2185
void VR_AT10_Gates ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Gates);
	qc::VR_AT_SetSkill (0.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourFrom () == 7.0f), qstr::easy_armour_from_wave_7);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourBest (14.0f) == 1.0f) && (qc::VR_ARENA_ArmourBest (15.0f) == 2.0f) &&
	                        (qc::VR_ARENA_ArmourBest (25.0f) == 3.0f)),
	                 qstr::easy_yellow_from_15_red_from);
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourFrom () == 4.0f), qstr::normal_armour_from_wave_4);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourChance (3.0f) == 0.0f) &&
	                        (qbi::fabs (qc::VR_ARENA_ArmourChance (4.0f) - 0.100000001f) < 0.00100000005f) &&
	                        (qbi::fabs (qc::VR_ARENA_ArmourChance (12.0f) - 0.340000004f) < 0.00100000005f) &&
	                        (qbi::fabs (qc::VR_ARENA_ArmourChance (20.0f) - 0.579999983f) < 0.00100000005f) &&
	                        (qc::VR_ARENA_ArmourChance (40.0f) == qk::AR_ARM_CAP)),
	                 qstr::normal_0_at_3_10_at);
	// VR_AT_Check(VR_ARENA_ArmourBest(11) == 1 && VR_ARENA_ArmourBest(12) == 2 && VR_ARENA_ArmourBest(21) == 2 && VR_ARENA_ArmourBest(22) == 3, "Normal: yellow from 1
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourBest (11.0f) == 1.0f) && (qc::VR_ARENA_ArmourBest (12.0f) == 2.0f) &&
	                        (qc::VR_ARENA_ArmourBest (21.0f) == 2.0f) && (qc::VR_ARENA_ArmourBest (22.0f) == 3.0f)),
	                 qstr::normal_yellow_from_12_red_from);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourPieces (4.0f) == 2.0f) && (qc::VR_ARENA_ArmourPieces (7.0f) == 3.0f) &&
	                        (qc::VR_ARENA_ArmourPieces (10.0f) == 4.0f) && (qc::VR_ARENA_ArmourPieces (28.0f) == 10.0f) &&
	                        (qc::VR_ARENA_ArmourPieces (40.0f) == 10.0f)),
	                 qstr::normal_plates_2_at_4_3);
	qc::VR_AT_SetSkill (2.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourFrom () == 2.0f) &&
	                        (qbi::fabs (qc::VR_ARENA_ArmourChance (2.0f) - 0.125f) < 0.00100000005f)),
	                 qstr::hard_from_wave_2_at_12);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourBest (10.0f) == 2.0f) && (qc::VR_ARENA_ArmourBest (20.0f) == 3.0f) &&
	                        (qc::VR_ARENA_ArmourBest (9.0f) == 1.0f)),
	                 qstr::hard_yellow_from_10_red_from);
	qc::VR_AT_SetSkill (3.0f);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourFrom () == 2.0f) &&
	                        (qbi::fabs (qc::VR_ARENA_ArmourChance (2.0f) - 0.150000006f) < 0.00100000005f)),
	                 qstr::nightmare_from_wave_2_at_15);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourBest (8.0f) == 2.0f) && (qc::VR_ARENA_ArmourBest (18.0f) == 3.0f) &&
	                        (qc::VR_ARENA_ArmourBest (7.0f) == 1.0f)),
	                 qstr::nightmare_yellow_from_8_red_from);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourPieces (4.0f) == 3.0f) && (qc::VR_ARENA_ArmourPieces (18.0f) == 10.0f)),
	                 qstr::nightmare_3_plates_at_4_all);
}

// vr_arena_test.qc:2207
void VR_AT10_Tables (float xPart)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Tables);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float i, bare;
	float sk = xPart - 1.0f;
	if (xPart == 0.0f)
	{
		qc::VR_AT10_Gates ();
		return;
	}
	if (xPart <= 4.0f)
	{
		qc::VR_AT_SetSkill (sk);
		float from = qc::VR_ARENA_ArmourFrom ();
		// (none before the first wave)
		qc::VR_AT10_Cell (from - 1.0f, 0.0f, 0.0f);
		qc::VR_AT10_Cell (from, 0.0f, 0.0f);
		qc::VR_AT10_Cell (12.0f, 0.0f, 0.0f);
		qc::VR_AT10_Cell (24.0f, 0.0f, 0.0f);
		qc::VR_AT10_Cell (36.0f, 0.0f, 0.0f);
		// (a boss before the first wave: bare)
		qc::VR_AT10_Cell (from - 1.0f, 1.0f, 1.0f);
		F (OFS_PARM0) = qbi::max_ (from, 5.0f);
		F (OFS_PARM1) = 1.0f;
		F (OFS_PARM2) = 1.0f;
		QCPP_CALL (757136, 3, game::entry<qc::VR_AT10_Cell>);
		qc::VR_AT10_Cell (24.0f, 1.0f, 1.0f);
		qc::VR_AT10_Cell (15.0f, 0.0f, 1.0f);
		bare = 1.0f;
		float onlyHum = 1.0f;
		float bossOk = 1.0f;
		float bosses = 0.0f;
		float w = 1.0f;
		while (frame.turn () && (w <= 30.0f))
		{
			qc::VR_ARENA_Plan (w);
			i = 0.0f;
			while (frame.turn () && (i < G->ar_plan_n))
			{
				float t0 = game::at (G->ar_plan_armour, i) > 0.0f;
				if (QI (t0))
				{
					t1 = w < qc::VR_ARENA_ArmourFrom ();
				}
				if (t0 && t1)
				{
					bare = 0.0f;
				}
				t0 = game::at (G->ar_plan_armour, i) > 0.0f;
				if (QI (t0))
				{
					t1 = !qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i));
				}
				if (t0 && t1)
				{
					onlyHum = 0.0f;
				}
				t0 = game::at (G->ar_plan_boss, i) > 0.0f && qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i));
				if (QI (t0))
				{
					t1 = w >= qc::VR_ARENA_ArmourFrom ();
				}
				if (t0 && t1)
				{
					bosses = bosses + 1.0f;
					t0 = game::at (G->ar_plan_armour, i);
					t1 = qc::VR_ARENA_ArmourBest (w) + 1.0f;
					if (t0 != qbi::min_ (3.0f, t1))
					{
						bossOk = 0.0f;
					}
				}
				i = i + 1.0f;
			}
			w = w + 1.0f;
		}
		F (OFS_RETURN) = qc::VR_ARENA_ArmourFrom ();
		bi::sprintf (qstr::skill_g_no_plan_armours_a, sk, F (OFS_RETURN));
		qc::VR_AT_Check (bare, Str (QI (F (OFS_RETURN))));
		bi::sprintf (qstr::skill_g_only_grunts_and_enforcers, sk);
		qc::VR_AT_Check (onlyHum, Str (QI (F (OFS_RETURN))));
		bi::sprintf (qstr::skill_g_each_of_its_g, sk, bosses);
		qc::VR_AT_Check (bossOk, Str (QI (F (OFS_RETURN))));
		return;
	}
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_ARENA_Plan (5.0f);
	float boss5 = -1.0f;
	i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_boss, i) > 0.0f)
		{
			boss5 = i;
		}
		i = i + 1.0f;
	}
	qc::VR_AT_Check (float ((boss5 >= 0.0f) && (game::at (G->ar_plan_armour, boss5) == 2.0f) &&
	                        (qc::VR_AT10_Plates (game::at (G->ar_plan_amask, boss5)) == 6.0f)),
	                 qstr::normal_wave_5_s_enforcer_boss);
	bi::cvar_set (qstr::vr_arena_foe_armor, qstr::n0);
	qc::VR_ARENA_Plan (20.0f);
	float gunsOff = qc::VR_AT_GunSum ();
	bare = 1.0f;
	i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_armour, i) > 0.0f)
		{
			bare = 0.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_AT_Check (float (bare && (qc::VR_ARENA_ArmourChance (30.0f) == 0.0f)), qstr::vr_arena_foe_armor_0_nobody);
	bi::cvar_set (qstr::vr_arena_foe_armor, qstr::n1);
	qc::VR_ARENA_Plan (20.0f);
	qc::VR_AT_Check (float (qc::VR_AT_GunSum () == gunsOff), qstr::the_armour_never_moves_the_plan);
	bi::cvar_set (qstr::vr_arena_foe_armor_scale, qstr::n0);
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourChance (30.0f) == 0.0f), qstr::an_armour_chance_of_0_nobody);
	bi::cvar_set (qstr::vr_arena_foe_armor_scale, qstr::n2);
	qc::VR_AT_Check (float (qbi::fabs (qc::VR_ARENA_ArmourChance (4.0f) - 0.200000003f) < 0.00100000005f),
	                 qstr::an_armour_chance_of_2_20);
	bi::cvar_set (qstr::vr_arena_foe_armor_scale, qstr::n1);
	bi::cvar_set (qstr::vr_arena_foe_armor_from, qstr::n8);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourChance (7.0f) == 0.0f) && (qc::VR_ARENA_ArmourChance (8.0f) > 0.0f)),
	                 qstr::armour_from_wave_8_none_at);
	bi::cvar_set (qstr::vr_arena_foe_armor_from, qstr::n4);
	qc::VR_AT_Check (float ((qc::VR_ARENA_ArmourWorth (100.0f, 1.0f) == 125.0f) &&
	                        (qc::VR_ARENA_ArmourWorth (100.0f, 2.0f) == 150.0f) &&
	                        (qc::VR_ARENA_ArmourWorth (400.0f, 3.0f) == 700.0f) &&
	                        (qc::VR_ARENA_ArmourWorth (100.0f, 0.0f) == 100.0f)),
	                 qstr::an_armoured_kill_1_25_1);
}

// vr_arena_test.qc:2288
void VR_AT10_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = qstr::test_10_needs_the_arena_vrarena.id ();
		QCPP_CALL (757361, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	G->vr_at10_part = 0.0f;
	G->vr_at_until = G->time + 60.0f;
}

// vr_arena_test.qc:2295
void VR_AT10_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Frame);
	float t0;
	int boss = G->world.ofs ();
	if (G->vr_at10_part < qk::AR_T10_PARTS)
	{
		qc::VR_AT10_Tables (G->vr_at10_part);
		G->vr_at10_part = G->vr_at10_part + 1.0f;
		if (G->vr_at10_part < qk::AR_T10_PARTS)
		{
			return;
		}
		qc::VR_AT_SetSkill (1.0f);
		bi::cvar_set (qstr::vr_agarmor_skill1, qstr::n1);
		G->vr_at10_seq = G->vr_ar_seq;
		qc::VR_ARENA_FastForward (5.0f);
		G->vr_at_until = G->time + 60.0f;
		bi::dprint (qstr::arena_test_10_live_wave_5);
		return;
	}
	if (G->vr_at_step == 0.0f)
	{
		// (the whole wave in, its boss too)
		float t1 = G->ar_plan_left > 0.0f;
		if ((G->ar_wave < 5.0f) || t1)
		{
			return;
		}
		float planned = 0.0f;
		float worn = 0.0f;
		float match = 1.0f;
		float i = 0.0f;
		while (frame.turn () && (i < G->ar_plan_n))
		{
			if (game::at (G->ar_plan_armour, i) > 0.0f)
			{
				planned = planned + 1.0f;
			}
			i = i + 1.0f;
		}
		int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
		while (frame.turn () && e)
		{
			t0 = E (e)->ar_slot == G->ar_wave;
			if (QI (t0))
			{
				t1 = E (e)->health > 0.0f;
			}
			if (t0 && t1)
			{
				if (E (e)->vr_ar_type > 0.0f)
				{
					worn = worn + 1.0f;
				}
				t1 = E (e)->ar_armour;
				if (E (e)->vr_ar_type != t1)
				{
					match = 0.0f;
				}
				if (E (e)->ar_tier >= qk::AR_BOSS_MARK)
				{
					boss = e;
				}
			}
			e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
		}
		bi::dprint (bi::sprintf (qstr::arena_t10_live_wave_5_g, planned, G->ar_plan_n, worn, G->vr_ar_seq - G->vr_at10_seq));
		t0 = worn == planned;
		bi::sprintf (qstr::wave_5_s_foes_wear_the, worn, planned);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (match, qstr::every_foe_s_armour_is_the);
		qc::VR_AT_Check (float (G->vr_ar_seq == G->vr_at10_seq), qstr::the_skill_s_own_roll_was);
		qc::VR_AT_Check (float (worn < G->ar_plan_n), qstr::with_the_skill_s_roll_certain);
		qc::VR_AT_Check (float ((boss != G->world.ofs ()) && (E (boss)->vr_ar_type == 2.0f) &&
		                        (qc::VR_AT10_Plates (E (boss)->vr_ar_mask) == 6.0f)),
		                 qstr::the_boss_enforcer_in_yellow_6);
		if (boss != G->world.ofs ())
		{
			int p = qc::VR_PlayerAlive ().ofs ();
			G->vr_at10_score = G->ar_score;
			// arenafix (2026-12-04): under vr_agarmor_rule 1 (the default since 2026-10-30) a plate stops a whole hit
			// until its pool is gone, and the boss wears all 6: when only plated pieces face the player, one blow of
			// health + 1000 is stopped whole (seen in ~2 of 30 runs: health 101 -> 101, the kill paying 0). The check is
			// the kill's pay, so the blow repeats (each one breaks the plates it struck) until the boss falls.
			const float hp0 = E (boss)->health;
			float blows = 0.0f, plated0 = 0.0f;
			while (E (boss)->health > 0.0f && blows < 8.0f)
			{
				qc::T_Damage (Ent (boss), Ent (p), Ent (p), E (boss)->health + 1000.0f);
				if (blows == 0.0f)
					plated0 = G->vr_ar_last_save;
				blows = blows + 1.0f;
			}
			q_snprintf (vr_at10_boss_msg,
			            sizeof vr_at10_boss_msg,
			            "arena: t10 boss: health %g -> %g in %g blows (the first's plates took %g), score %g -> %g\n",
			            hp0,
			            E (boss)->health,
			            blows,
			            plated0,
			            G->vr_at10_score,
			            G->ar_score);
			bi::dprint (Str (PR_SetEngineString (vr_at10_boss_msg)));
			float want = qc::VR_ARENA_ArmourWorth (qc::VR_ARENA_KillScore (qc::VR_ARENA_TierOf (E (boss)->ar_tier), 1.0f),
			                                       2.0f);
			t0 = (G->ar_score - G->vr_at10_score) == want;
			bi::sprintf (qstr::the_armoured_boss_s_kill_pays, want, G->ar_score - G->vr_at10_score);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		int keep = G->self.ofs ();
		float seq = G->vr_ar_seq;
		int g_ = bi::spawn ().ofs ();
		G->self = Ent (g_);
		Ent (g_).set (&qfields::classname, qstr::monster_army);
		// (out of the way; it is removed at once)
		bi::setorigin (Ent (g_), E (qc::VR_PlayerAlive ())->origin + glm::vec3 (0.0f, 0.0f, 4096.0f));
		qc::monster_vr_grunt ();
		G->self = Ent (keep);
		qc::VR_AT_Check (float ((G->vr_ar_seq == (seq + 1.0f)) && (E (g_)->vr_ar_type > 0.0f) && (E (g_)->ar_armour == 0.0f)),
		                 qstr::a_grunt_outside_the_waves_rolls);
		bi::dprint (bi::sprintf (qstr::arena_t10_outside_grunt_type_g, E (g_)->vr_ar_type, E (g_)->vr_ar_mask));
		bi::remove (Ent (g_));
		qc::VR_AT_End ();
	}
}

// vr_arena_test.qc:2383
float VR_AT11_Wid (float i)
{
	const FnFrame frame (fnum::VR_AT11_Wid);
	if (i == 0.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	if (i == 1.0f)
	{
		return WID_NAILGUN;
	}
	if (i == 2.0f)
	{
		return WID_SUPER_NAILGUN;
	}
	if (i == 3.0f)
	{
		return WID_GRENADE_LAUNCHER;
	}
	if (i == 4.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	return WID_LIGHTNING;
}

// vr_arena_test.qc:2393
Str VR_AT11_Name (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Name);
	if (wid == WID_SUPER_SHOTGUN)
	{
		return qstr::the_super_shotgun;
	}
	if (wid == WID_NAILGUN)
	{
		return qstr::the_nail_gun;
	}
	if (wid == WID_SUPER_NAILGUN)
	{
		return qstr::the_super_nail_gun;
	}
	if (wid == WID_GRENADE_LAUNCHER)
	{
		return qstr::the_grenade_launcher;
	}
	if (wid == WID_ROCKET_LAUNCHER)
	{
		return qstr::the_rocket_launcher;
	}
	return qstr::the_lightning_gun;
}

// vr_arena_test.qc:2404
float VR_AT11_Lying (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Lying);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->weapon == wid)
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return n;
}

// vr_arena_test.qc:2416
void VR_AT11_Clear (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Clear);
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		if (E (e)->weapon == wid)
		{
			bi::remove (Ent (e));
		}
		e = nx;
	}
}

// vr_arena_test.qc:2429
Ent VR_AT11_Foe (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Foe);
	int f = bi::spawn ().ofs ();
	Ent (f).set (&qfields::classname, qstr::vr_at11_foe);
	bi::setorigin (Ent (f), at);
	return Ent (f);
}

// vr_arena_test.qc:2437
void VR_AT11_Eligible (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Eligible);
	float t0;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AT11_N))
	{
		float wid = qc::VR_AT11_Wid (i);
		qc::VR_WeaponUtil_EntDelWeapon (p, wid);
		t0 = !qc::VR_WeaponUtil_EntHasWeapon (p, wid);
		I (OFS_RETURN) = qc::VR_AT11_Name (wid).id ();
		bi::sprintf (qstr::the_run_leaves_the_player_with, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		i = i + 1.0f;
	}
	i = 0.0f;
	while (frame.turn () && (i < qk::VR_AT11_N))
	{
		float wid_77502 = qc::VR_AT11_Wid (i);
		t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, wid_77502);
		I (OFS_RETURN) = qc::VR_AT11_Name (wid_77502).id ();
		bi::sprintf (qstr::in_the_run_s_is_eligible, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		i = i + 1.0f;
	}
	// VR_AT_Check(VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_ADROCKET) == VR_Pack_WeaponAvailable(WID_ADROCKET),
	t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, 20.0f);
	qc::VR_AT_Check (float (t0 == qc::VR_Pack_WeaponAvailable (20.0f)), qstr::in_the_run_a_soldier_s);
	// VR_AT_Check(VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_SUPERAXE) == VR_Pack_WeaponAvailable(WID_SUPERAXE),
	t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, 18.0f);
	qc::VR_AT_Check (float (t0 == qc::VR_Pack_WeaponAvailable (18.0f)), qstr::in_the_run_mg3_s_super);
}

// vr_arena_test.qc:2460
void VR_AT11_Drops (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Drops);
	int foe = qc::VR_AT11_Foe (E (p)->origin + glm::vec3 (0.0f, 0.0f, 4096.0f)).ofs ();
	float n = qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER);
	qc::VR_AT_Check (float (qc::TryEnemyDrop (Ent (foe), p, WID_ROCKET_LAUNCHER, 1.0f) &&
	                        (qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER) == (n + 1.0f))),
	                 qstr::in_the_run_a_foe_s);
	qc::VR_AT11_Clear (WID_ROCKET_LAUNCHER);
	n = qc::VR_AT11_Lying (WID_LIGHTNING);
	qc::VR_AT_Check (float (qc::TryAmmoBoxDrop (Ent (foe), p, WID_LIGHTNING, 1.0f) &&
	                        (qc::VR_AT11_Lying (WID_LIGHTNING) == (n + 1.0f))),
	                 qstr::in_the_run_an_ammo_box);
	qc::VR_AT11_Clear (WID_LIGHTNING);
	bi::cvar_set (qstr::vr_enemy_drops, Str (QI (bi::ftos (qk::QVR_ENEMYDROPS_DISABLE).bits ())));
	n = qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER);
	qc::VR_AT_Check (float (!qc::TryEnemyDrop (Ent (foe), p, WID_ROCKET_LAUNCHER, 1.0f) &&
	                        (qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER) == n)),
	                 qstr::vr_enemy_drops_never_not_in);
	bi::cvar_set (qstr::vr_enemy_drops, Str (QI (bi::ftos (qk::QVR_ENEMYDROPS_WHENELIGIBLE).bits ())));
	bi::cvar_set (qstr::vr_arena, qstr::n0);
	if (qc::VR_ARK_Running () != 0.0f)
	{
		qc::VR_AT_Check (0.0f, qstr::test_11_needs_a_map_that);
		// VR_AT_Check(!VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_ROCKET_LAUNCHER),
	}
	else
	{
		qc::VR_AT_Check (float (!qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, 10.0f)), qstr::out_of_the_run_the_rocket);
		n = qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER);
		qc::VR_AT_Check (float (!qc::TryEnemyDrop (Ent (foe), p, WID_ROCKET_LAUNCHER, 1.0f) &&
		                        (qc::VR_AT11_Lying (WID_ROCKET_LAUNCHER) == n)),
		                 qstr::out_of_the_run_a_foe);
	}
	bi::cvar_set (qstr::vr_arena, qstr::n1);
	int keep = G->self.ofs ();
	int g_ = bi::spawn ().ofs ();
	G->self = Ent (g_);
	Ent (g_).set (&qfields::classname, qstr::monster_army);
	bi::setorigin (Ent (g_), E (p)->origin + glm::vec3 (0.0f, 0.0f, 4096.0f));
	Ent (g_).set (&qfields::weapon, WID_ROCKET_LAUNCHER);
	// (as VR_ARENA_SpawnMonster holds a wave foe's armour roll, and its gun, to itself)
	G->vr_ar_hold_roll = 1.0f;
	qc::monster_vr_grunt ();
	G->vr_ar_hold_roll = 0.0f;
	G->self = Ent (keep);
	bi::dprint (bi::sprintf (qstr::arena_t11_grunt_kind_g_wid,
	                         E (g_)->vr_ag_kind,
	                         E (g_)->vr_ag_wid,
	                         float (E (g_)->vr_ag_prop != G->world),
	                         E (g_)->vr_ag_reserve));
	qc::VR_AT_Check (float ((E (g_)->vr_ag_wid == WID_ROCKET_LAUNCHER) && (E (g_)->vr_ag_prop != G->world)),
	                 qstr::an_armed_grunt_holds_the_rocket);
	bi::remove (Ent (g_));
}

// vr_arena_test.qc:2519
void VR_AT11_Plans ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Plans);
	float t0;
	float hums = 0.0f;
	float t2 = 0.0f;
	float t3 = 0.0f;
	float w = 18.0f;
	while (frame.turn () && (w <= 30.0f))
	{
		qc::VR_ARENA_Plan (w);
		float i = 0.0f;
		while (frame.turn () && (i < G->ar_plan_n))
		{
			if (!QI (qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i))))
			{
			}
			else
			{
				hums = hums + 1.0f;
				t0 = game::at (G->ar_plan_kind, i);
				F (OFS_RETURN) = game::at (G->ar_plan_gun, i);
				float t = qc::VR_ARENA_WeaponTier (t0, F (OFS_RETURN));
				if (t == 2.0f)
				{
					t2 = t2 + 1.0f;
				}
				if (t == 3.0f)
				{
					t3 = t3 + 1.0f;
				}
			}
			i = i + 1.0f;
		}
		w = w + 1.0f;
	}
	bi::dprint (bi::sprintf (qstr::arena_t11_plans_18_30_g, hums, t2, t3));
	t0 = ((t2 + t3) > 0.0f) && (t3 > 0.0f);
	bi::sprintf (qstr::the_waves_from_18_on_bring, t2, t3);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_arena_test.qc:2542
void VR_AT11_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_11_needs_the_arena_running);
		qc::VR_AT_End ();
		return;
	}
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, qstr::test_11_needs_a_player);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT_Check (VR_ArenaNoSave () != 0 ? 1.0f : 0.0f, Str::engine ("no saving while an arena runs on an ordinary map"));
	bi::cvar_set (qstr::vr_enemy_drops, Str (QI (bi::ftos (qk::QVR_ENEMYDROPS_WHENELIGIBLE).bits ())));
	bi::cvar_set (qstr::vr_ammobox_drops, Str (QI (bi::ftos (qk::QVR_AMMOBOXDROPS_WHENELIGIBLE).bits ())));
	qc::VR_AT11_Eligible (Ent (p));
	qc::VR_AT11_Drops (Ent (p));
	qc::VR_AT11_Plans ();
	qc::VR_ARENA_FastForward (20.0f);
	G->vr_at_until = G->time + 90.0f;
	bi::dprint (qstr::arena_test_11_live_wave_20);
}

// vr_arena_test.qc:2562
void VR_AT11_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Frame);
	float t0;
	// (the whole wave in, as test 10 waits for it)
	float t1 = G->ar_plan_left > 0.0f;
	if ((G->ar_wave < 20.0f) || t1)
	{
		return;
	}
	int p = qc::VR_PlayerAlive ().ofs ();
	float planned = 0.0f;
	float worn = 0.0f;
	float hums = 0.0f;
	float held = 0.0f;
	float owns = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		t0 = qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, i));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = game::at (G->ar_plan_kind, i);
			F (OFS_RETURN) = game::at (G->ar_plan_gun, i);
			t1 = qc::VR_ARENA_WeaponTier (t1, F (OFS_RETURN)) >= 2.0f;
		}
		if (t0 && t1)
		{
			planned = planned + 1.0f;
		}
		i = i + 1.0f;
	}
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->ar_slot != G->ar_wave;
		if (!QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// (a grunt or an enforcer: what the waves send in armed)
		}
		else if (!QI (E (e)->vr_ag))
		{
		}
		else
		{
			hums = hums + 1.0f;
			if (E (e)->vr_ag_prop != G->world)
			{
				held = held + 1.0f;
			}
			float code = E (e)->vr_ag_wid;
			t0 = qc::VR_AG_Decode (E (e)->vr_ag_code);
			t1 = (t0 != 0.0f) && (G->vr_ag_dec_wid == E (e)->vr_ag_wid);
			if (t0 && t1)
			{
				code = E (e)->vr_ag_code;
			}
			float tier = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, code);
			if (tier >= 2.0f)
			{
				worn = worn + 1.0f;
			}
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	float i_77509 = 0.0f;
	while (frame.turn () && (i_77509 < qk::VR_AT11_N))
	{
		F (OFS_RETURN) = qc::VR_AT11_Wid (i_77509);
		if (qc::VR_WeaponUtil_EntHasWeapon (Ent (p), F (OFS_RETURN)) != 0.0f)
		{
			owns = owns + 1.0f;
		}
		i_77509 = i_77509 + 1.0f;
	}
	bi::dprint (bi::sprintf (qstr::arena_t11_live_wave_g_g, G->ar_wave, hums, held, worn, planned, owns, qk::VR_AT11_N));
	t0 = owns == 0.0f;
	bi::sprintf (qstr::wave_g_arrives_with_the_player, G->ar_wave);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = planned > 0.0f;
	bi::sprintf (qstr::wave_g_s_plan_has_strong, G->ar_wave, planned);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// arenafix (2026-12-04): the count is taken once the whole wave is in, and its first arrivals have fought by then
	// (the god player draws their fire; a stray shot, a grenade or a rocket can kill a humanoid of the wave). Without
	// sv_random_seed 1 that happened in about half the runs, on 2026-12-02's next as on today's: "4 of 5". A humanoid
	// that fell before the count may have been a strong one: each of the wave's fallen (ar_wave_kills) may stand in
	// for one, never more than planned, and most of the wave must be alive to count.
	{
		const float fallen = G->ar_wave_kills;
		const bool ok = worn <= planned && worn + fallen >= planned && fallen <= hums;
		if (fallen == 0.0f)
		{
			bi::sprintf (qstr::its_humanoids_hold_its_g_tier, planned, worn);
			qc::VR_AT_Check (float (ok), Str (QI (F (OFS_RETURN))));
		}
		else
		{
			q_snprintf (vr_at11_fallen_msg,
			            sizeof vr_at11_fallen_msg,
			            "its humanoids hold its %g tier-2 and tier-3 guns (%g hold one; %g of the wave fell before the count)",
			            planned,
			            worn,
			            fallen);
			qc::VR_AT_Check (float (ok), Str (PR_SetEngineString (vr_at11_fallen_msg)));
		}
	}
	qc::VR_AT_Check (float (held >= worn), qstr::and_those_guns_are_props_in);
	qc::VR_AT_End ();
}

// vr_arena_test.qc:2627
void VR_AT12_SkillBegin (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_SkillBegin);
	qc::VR_AT_SetSkill (xSkill);
	// for(i = 0; i < AR_T12_ROWS; i++) { vr_at12_first[i] = 0; vr_at12_ntr[i] = 0; vr_at12_npool[i] = 0; }
	float i = 0.0f;
	while (frame.turn () && (i < 34.0f))
	{
		game::ref (G->vr_at12_first, i) = 0.0f;
		game::ref (G->vr_at12_ntr, i) = 0.0f;
		game::ref (G->vr_at12_npool, i) = 0.0f;
		i = i + 1.0f;
	}
	G->vr_at12_early = 0.0f;
	G->vr_at12_bad = 0.0f;
	G->vr_at12_short = 0.0f;
	G->vr_at12_trickled = 0.0f;
	G->vr_at12_bossDealt = 0.0f;
	G->vr_at12_offrow = 0.0f;
}

// vr_arena_test.qc:2641
void VR_AT12_Count ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Count);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	// for(i = 0; i < AR_T12_ROWS; i++) { vr_at12_cnt[i] = 0; }
	float i = 0.0f;
	while (frame.turn () && (i < 34.0f))
	{
		game::ref (G->vr_at12_cnt, i) = 0.0f;
		i = i + 1.0f;
	}
	float j = 0.0f;
	while (frame.turn () && (j < G->ar_plan_n))
	{
		float t0 = !qc::VR_AT_IsHumanoid ((F (OFS_RETURN) = game::at (G->ar_plan_kind, j)));
		if (!QI (t0))
		{
			F (OFS_RETURN) = game::at (G->ar_plan_boss, j);
		}
		t0 = t0 || F (OFS_RETURN);
		if (!QI (t0))
		{
			t1 = game::at (G->ar_plan_gun, j) == qk::AR_FIST;
		}
		if (t0 || t1)
		{
		}
		else
		{
			i = qc::VR_ARENA_GunRow (game::at (G->ar_plan_gun, j));
			if (i < 0.0f)
			{
				G->vr_at12_offrow = G->vr_at12_offrow + 1.0f;
			}
			else
			{
				t0 = game::at (G->vr_at12_cnt, i) + 1.0f;
				game::ref (G->vr_at12_cnt, i) = t0;
			}
		}
		j = j + 1.0f;
	}
}

// vr_arena_test.qc:2655
void VR_AT12_Seed (float xSkill, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Seed);
	float t0;
	bi::cvar_set (qstr::vr_arena_seed, Str (QI (bi::ftos (s).bits ())));
	float w = 1.0f;
	while (frame.turn () && (w <= qk::AR_T12_LAST))
	{
		qc::VR_ARENA_Plan (w);
		qc::VR_AT12_Count ();
		float free = 0.0f;
		float j = 0.0f;
		while (frame.turn () && (j < G->ar_plan_n))
		{
			if (qc::VR_AT_IsHumanoid (game::at (G->ar_plan_kind, j)) && !game::at (G->ar_plan_boss, j))
			{
				free = free + 1.0f;
			}
			t0 = (F (OFS_RETURN) = game::at (G->ar_plan_boss, j));
			if (t0 != 0.0f)
			{
				F (OFS_RETURN) = game::at (G->ar_plan_dealt, j);
			}
			if (t0 && F (OFS_RETURN))
			{
				G->vr_at12_bossDealt = G->vr_at12_bossDealt + 1.0f;
			}
			j = j + 1.0f;
		}
		float need = 0.0f;
		// for(i = 0; i < AR_T12_ROWS; i++) { need = need + VR_ARENA_GunCarriers(i, w); }
		float i = 0.0f;
		while (frame.turn () && (i < 34.0f))
		{
			need = need + qc::VR_ARENA_GunCarriers (i, w);
			i = i + 1.0f;
		}
		bool t1 = xSkill == 1.0f;
		if ((need > free) && t1)
		{
			bi::dprint (bi::sprintf (qstr::arena_t12_skill_g_seed_g, xSkill, s, w, need, free));
		}
		// for(i = 0; i < AR_T12_ROWS; i++)
		i = 0.0f;
		while (frame.turn () && (i < 34.0f))
		{
			float n = game::at (G->vr_at12_cnt, i);
			t0 = n > 0.0f;
			if (QI (t0))
			{
				t1 = game::at (G->vr_at12_first, i) == 0.0f || w < game::at (G->vr_at12_first, i);
			}
			if (t0 && t1)
			{
				game::ref (G->vr_at12_first, i) = w;
			}
			if (w >= qc::VR_ARENA_GunPoolFrom (i))
			{
				t0 = game::at (G->vr_at12_npool, i) + n;
				game::ref (G->vr_at12_npool, i) = t0;
			}
			else
			{
				if (w >= qc::VR_ARENA_GunEligible (i))
				{
					t0 = game::at (G->vr_at12_ntr, i) + n;
					game::ref (G->vr_at12_ntr, i) = t0;
				}
			}
			if (qc::VR_ARENA_GunFrom (i) <= 0.0f)
			{
			}
			else
			{
				t0 = w < qc::VR_ARENA_GunEligible (i);
				t1 = n > 0.0f;
				if (t0 && t1)
				{
					G->vr_at12_early = G->vr_at12_early + 1.0f;
				}
				float c = qc::VR_ARENA_GunCarriers (i, w);
				if (c <= 0.0f)
				{
				}
				else if (need > free)
				{
					G->vr_at12_short = G->vr_at12_short + 1.0f;
				}
				else
				{
					G->vr_at12_trickled = G->vr_at12_trickled + 1.0f;
					if (n != c)
					{
						G->vr_at12_bad = G->vr_at12_bad + 1.0f;
						I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
						bi::dprint (bi::sprintf (qstr::arena_t12_skill_g_seed_g_2, xSkill, s, w, i, F (OFS_RETURN), n, c));
					}
				}
			}
			i = i + 1.0f;
		}
		w = w + 1.0f;
	}
}

// vr_arena_test.qc:2701
void VR_AT12_Finish (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Finish);
	float t0;
	// for(i = 0; i < AR_T12_ROWS; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 34.0f))
	{
		float from = qc::VR_ARENA_GunFrom (i);
		int t90 = qc::VR_ARENA_GunName (i).id ();
		t0 = QF (t90);
		float t1 = qc::VR_ARENA_GunTier (i);
		bi::dprint (bi::sprintf (qstr::arena_t12_skill_g_row_g, xSkill, i, t0, t1, qc::VR_ARENA_GunOk (i)));
		t0 = qc::VR_ARENA_GunEligible (i);
		t1 = qc::VR_ARENA_GunPoolFrom (i);
		float t2 = game::at (G->vr_at12_first, i);
		float t3 = game::at (G->vr_at12_ntr, i);
		float t95 = game::at (G->vr_at12_npool, i);
		bi::dprint (bi::sprintf (qstr::eligible_g_pool_from_g_first, t0, t1, t2, t3, t95));
		if (!QI (qc::VR_ARENA_GunOk (i)))
		{
			t0 = game::at (G->vr_at12_first, i) == 0.0f;
			I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
			bi::sprintf (qstr::skill_g_s_not_in_this, xSkill, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else if (from > 0.0f)
		{
			t0 = game::at (G->vr_at12_first, i);
			t0 = t0 == qc::VR_ARENA_GunEligible (i);
			int t96 = qc::VR_ARENA_GunName (i).id ();
			t1 = QF (t96);
			t2 = game::at (G->vr_at12_first, i);
			F (OFS_RETURN) = qc::VR_ARENA_GunEligible (i);
			bi::sprintf (qstr::skill_g_s_first_at_wave, xSkill, t1, t2, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = game::at (G->vr_at12_first, i) > 0.0f;
			I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
			bi::sprintf (qstr::skill_g_s_a_bottom_rung, xSkill, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		i = i + 1.0f;
	}
	t0 = G->vr_at12_first[1] == 2.0f;
	bi::sprintf (qstr::skill_g_the_nail_pistol_first, xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_at12_first[0] == qk::AR_GUN_FIRST;
	bi::sprintf (qstr::skill_g_the_shotgun_first_at, xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_at12_early == 0.0f;
	bi::sprintf (qstr::skill_g_no_gun_before_its, xSkill, G->vr_at12_early);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_at12_offrow == 0.0f;
	bi::sprintf (qstr::skill_g_every_humanoid_s_gun, xSkill, G->vr_at12_offrow);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->vr_at12_bad == 0.0f) && (G->vr_at12_trickled > 0.0f);
	bi::sprintf (qstr::skill_g_every_trickle_wave_carries, xSkill, G->vr_at12_bad, G->vr_at12_trickled);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_at12_bossDealt == 0.0f;
	bi::sprintf (qstr::skill_g_the_bosses_keep_their, xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	if (xSkill == 1.0f)
	{
		qc::VR_AT_Check (float (G->vr_at12_short == 0.0f), qstr::normal_no_trickle_wave_is_short);
	}
	bi::dprint (bi::sprintf (qstr::arena_t12_skill_g_trickle_waves, xSkill, G->vr_at12_trickled, G->vr_at12_short));
}

// vr_arena_test.qc:2738
float VR_AT12_SkillAt (float k)
{
	const FnFrame frame (fnum::VR_AT12_SkillAt);
	// float(float k) VR_AT12_SkillAt = { if(k == 0) { return 1; } if(k == 1) { return 0; } return k; }
	if (k == 0.0f)
	{
		return 1.0f;
	}
	if (k == 1.0f)
	{
		return 0.0f;
	}
	return k;
}

// vr_arena_test.qc:2741
void VR_AT12_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Run);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float t0;
	float sng = qc::VR_ARENA_GunRow (WID_SUPER_NAILGUN);
	float pf = qc::VR_ARENA_GunPoolFrom (sng);
	float rowsOk = 1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::AR_GUN_N))
	{
		if (qc::VR_ARENA_GunRow (qc::VR_ARENA_GunWid (i)) != i)
		{
			rowsOk = 0.0f;
		}
		t0 = i > 0.0f;
		if (QI (t0))
		{
			t1 = qc::VR_ARENA_GunFrom (i);
			t1 = t1 < qc::VR_ARENA_GunFrom (i - 1.0f);
		}
		if (t0 && t1)
		{
			rowsOk = 0.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_AT_Check (rowsOk, qstr::each_row_of_the_weapon_schedule);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_REVOLVER) == 2 && VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_ENFRIFLE) == 2 &&
	t0 = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_REVOLVER) == 2.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, 16.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_ADPYRO) == 3 && VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_CROWBAR) == 1 &&
		t1 = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, WID_ADPYRO) == 3.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, 17.0f) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_ARENA_WeaponTier(AR_SP_GRUNT, VR_AG_CODE_ADMELEE + VR_ADMELEE_DKNIGHT) == 2,
		t1 = qc::VR_ARENA_WeaponTier (qk::AR_SP_GRUNT, 112.0f) == 2.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::the_new_rows_tiers_the_revolver);
	t0 = qc::VR_ARENA_GunWeight (sng, pf) > 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_GunWeight (sng, pf);
		F (OFS_PARM0) = sng;
		F (OFS_PARM1) = pf + 4.0f;
		t1 = F (OFS_RETURN);
		QCPP_CALL (758518, 2, game::entry<qc::VR_ARENA_GunWeight>);
		t1 = t1 < F (OFS_RETURN);
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_gun_joining_the_pool_starts);
	t0 = qc::VR_ARENA_GunWeight (0.0f, 25.0f);
	qc::VR_AT_Check (float ((t0 < qc::VR_ARENA_GunWeight (0.0f, 5.0f)) && (qc::VR_ARENA_GunWeight (0.0f, 60.0f) > 0.0f)),
	                 qstr::the_shotgun_fades_from_the_pool);
	qc::VR_AT_Check (float ((qc::VR_ARENA_GunWeight (sng, pf - 1.0f) == 0.0f) &&
	                        (qc::VR_ARENA_GunCarriers (sng, pf - 1.0f) == 2.0f) &&
	                        (qc::VR_ARENA_GunCarriers (sng, pf) == 0.0f)),
	                 qstr::a_gun_on_its_trickle_is);
	G->vr_at12_k = 0.0f;
	G->vr_at12_s = 1.0f;
	qc::VR_AT12_SkillBegin (qc::VR_AT12_SkillAt (0.0f));
	G->vr_at_until = G->time + 120.0f;
}

// vr_arena_test.qc:2772
void VR_AT12_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Frame);
	float sk = qc::VR_AT12_SkillAt (G->vr_at12_k);
	qc::VR_AT12_Seed (sk, G->vr_at12_s);
	G->vr_at12_s = G->vr_at12_s + 1.0f;
	if (G->vr_at12_s <= qk::AR_T12_SEEDS)
	{
		return;
	}
	qc::VR_AT12_Finish (sk);
	G->vr_at12_k = G->vr_at12_k + 1.0f;
	G->vr_at12_s = 1.0f;
	if (G->vr_at12_k >= 4.0f)
	{
		qc::VR_AT_SetSkill (1.0f);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT12_SkillBegin (qc::VR_AT12_SkillAt (G->vr_at12_k));
}

// vr_arena_test.qc:2795
float VR_AT13_Wave (float i)
{
	const FnFrame frame (fnum::VR_AT13_Wave);
	// float(float i) VR_AT13_Wave = { if(i == 0) { return 8; } if(i == 1) { return 12; } return 16; }
	if (i == 0.0f)
	{
		return 8.0f;
	}
	if (i == 1.0f)
	{
		return 12.0f;
	}
	return 16.0f;
}

// vr_arena_test.qc:2798
Ent VR_AT13_Blocker (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Blocker);
	int b = bi::spawn ().ofs ();
	Ent (b).set (&qfields::classname, qstr::vr_at13_blocker);
	bi::setmodel (Ent (b), qstr::progs_player_mdl);
	Ent (b).set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setsize (Ent (b), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	bi::setorigin (Ent (b), xAt);
	return Ent (b);
}

// vr_arena_test.qc:2809
void VR_AT13_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Next);
	G->vr_at13_target = qc::VR_AT13_Wave (G->vr_at13_n);
	qc::VR_ARENA_FastForward (G->vr_at13_target);
	G->vr_at13_kill = G->time + qk::AR_T13_KILL;
	G->vr_at_until = G->time + 240.0f;
}

// vr_arena_test.qc:2817
void VR_AT13_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_13_needs_the_arena_vrarena);
		qc::VR_AT_End ();
		return;
	}
	int g_ = qc::VR_ARENA_SpawnSpot (1.0f, 0.0f).ofs ();
	int it = qc::VR_ARENA_ItemSpot (0.0f).ofs ();
	int p = qc::VR_PlayerAlive ().ofs ();
	if (QCPP_ENOT (g_) || QCPP_ENOT (it) || QCPP_ENOT (p))
	{
		qc::VR_AT_Check (0.0f, qstr::test_13_needs_vrarena_s_places);
		qc::VR_AT_End ();
		return;
	}
	int b = qc::VR_AT13_Blocker (E (g_)->origin + glm::vec3 (0.0f, 0.0f, 8.0f)).ofs ();
	qc::VR_AT_Check (qc::VR_ARENA_PlaceTaken (E (g_)->origin), qstr::a_thing_standing_on_a_spawn);
	bi::remove (Ent (b));
	qc::VR_AT_Check (float (!qc::VR_ARENA_PlaceTaken (E (g_)->origin)), qstr::the_same_place_empty_is_free);
	b = qc::VR_AT13_Blocker (E (it)->origin + glm::vec3 (0.0f, 0.0f, 8.0f)).ofs ();
	glm::vec3 f = qc::VR_ARENA_FreeNear (E (it)->origin);
	qc::VR_AT_Check (float (G->ar_place_ok && (G->ar_place_ok != 0.0f) && qvne (f, E (it)->origin)),
	                 qstr::a_drop_s_place_with_a);
	int t90 = qc::VR_ARENA_BoxBlocker (f + glm::vec3 (-16.0f, -16.0f, 8.0f), f + glm::vec3 (32.0f, 32.0f, 64.0f), G->world)
	              .ofs ();
	qc::VR_AT_Check (float (t90 == G->world.ofs ()), qstr::the_step_s_box_is_clear);
	bi::remove (Ent (b));
	bi::setorigin (Ent (p), E (g_)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	float total = 0.0f;
	int s = bi::find (G->world, fld::classname, qstr::info_arena_item).ofs ();
	while (frame.turn () && s)
	{
		total = total + 1.0f;
		s = bi::find (Ent (s), fld::classname, qstr::info_arena_item).ofs ();
	}
	float i = 0.0f;
	while (frame.turn () && (i < total))
	{
		qc::VR_ARENA_SpawnDrop (1.0f, E (qc::VR_ARENA_ItemSpot (i))->origin);
		i = i + 1.0f;
	}
	G->ar_overlaps = 0.0f;
	G->ar_spawn_scans = 0.0f;
	G->vr_at13_planned = 0.0f;
	G->vr_at13_n = 0.0f;
	qc::VR_AT13_Next ();
	bi::dprint (bi::sprintf (qstr::arena_t13_player_on_s_g, bi::vtos (E (g_)->origin).bits (), total));
}

// vr_arena_test.qc:2852
void VR_AT13_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Frame);
	if (G->ar_wave != G->vr_at13_target)
	{
		return;
	}
	// (its clear ran: its drops are down)
	if (qc::VR_ARENA_Between () != 0.0f)
	{
		G->vr_at13_planned = G->vr_at13_planned + G->ar_plan_n;
		bi::dprint (bi::sprintf (qstr::arena_t13_wave_g_g_foes,
		                         G->ar_wave,
		                         G->ar_plan_live,
		                         G->ar_wave_kills,
		                         G->ar_drop_health,
		                         G->ar_drop_armour,
		                         G->ar_spawn_scans,
		                         G->ar_overlaps));
		float t0 = G->ar_plan_live == G->ar_plan_n;
		bi::sprintf (qstr::wave_g_put_its_whole_plan, G->ar_wave);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		F (OFS_RETURN) = qc::VR_ARENA_MedkitCount (G->ar_wave);
		t0 = G->ar_drop_health == F (OFS_RETURN);
		bi::sprintf (qstr::wave_g_s_medkits_all_found, G->ar_wave);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at13_n = G->vr_at13_n + 1.0f;
		if (G->vr_at13_n >= 3.0f)
		{
			t0 = G->ar_spawn_scans >= G->vr_at13_planned;
			bi::sprintf (qstr::every_spawn_was_scanned_g, G->ar_spawn_scans);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = G->ar_overlaps == 0.0f;
			bi::sprintf (qstr::no_spawn_overlapped_anything_g_did, G->ar_overlaps);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_AT_End ();
			return;
		}
		qc::VR_AT13_Next ();
		return;
	}
	if (G->time >= G->vr_at13_kill && qc::VR_ARENA_CountAlive () > 0.0f)
	{
		qc::VR_AT_KillOne (G->ar_wave);
		G->vr_at13_kill = G->time + qk::AR_T13_KILL;
	}
}

// vr_arena_test.qc:2892
void VR_AT14_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT14_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_14_needs_the_arena);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT_Check (float (QCPP_SEQ (qc::VR_ARENA_BossName (5.0f), qstr::an_enforcer) &&
	                        QCPP_SEQ (qc::VR_ARENA_BossName (6.0f), qstr::empty)),
	                 qstr::a_boss_wave_s_countdown_names);
	G->vr_at14_from = 4.0f;
	G->vr_at14_state = 0.0f;
	qc::VR_ARENA_FastForward (G->vr_at14_from);
	G->vr_at_until = G->time + 200.0f;
}

// vr_arena_test.qc:2902
void VR_AT14_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT14_Frame);
	float t0;
	// (the wave cleared by the test, a foe at a time)
	if (G->vr_at14_state == 0.0f)
	{
		if (G->ar_wave != G->vr_at14_from || qc::VR_ARENA_Between ())
		{
			return;
		}
		if ((G->ar_plan_left == 0.0f) && (qc::VR_ARENA_CountAlive () > 0.0f))
		{
			qc::VR_AT_KillOne (G->ar_wave);
		}
		else
		{
			if (qc::VR_ARENA_CountAlive () > 0.0f)
			{
				qc::VR_AT_KillOne (G->ar_wave);
			}
		}
		if ((G->ar_plan_left == 0.0f) && (qc::VR_ARENA_CountAlive () == 0.0f))
		{
			G->vr_at14_state = 1.0f;
		}
		return;
	}
	// (the rest: until the countdown begins)
	if (G->vr_at14_state == 1.0f)
	{
		if (G->ar_count_at <= 0.0f)
		{
			return;
		}
		G->vr_at14_count_at = G->ar_count_at;
		// (the countdown's first tick came with its start)
		G->vr_at14_sounds = G->ar_count_sounds - 1.0f;
		float rest = G->ar_count_at - G->ar_rest_at;
		float t90 = qc::VR_ARENA_RestTime ();
		bi::dprint (bi::sprintf (qstr::arena_t14_skill_g_wave_g, G->skill, G->vr_at14_from, rest, t90));
		// VR_AT_Check(fabs(rest - VR_ARENA_RestTime()) < AR_T14_EPS, sprintf("skill %g: the rest is %g s", skill, VR_ARENA_RestTime()));
		float t91 = qbi::fabs (rest - qc::VR_ARENA_RestTime ());
		t0 = t91 < 0.0500000007f;
		F (OFS_RETURN) = qc::VR_ARENA_RestTime ();
		bi::sprintf (qstr::skill_g_the_rest_is_g, G->skill, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at14_state = 2.0f;
		return;
	}
	// (the countdown: until the next wave begins)
	if (G->vr_at14_state == 2.0f)
	{
		if (G->ar_wave != (G->vr_at14_from + 1.0f))
		{
			return;
		}
		float cd = G->ar_wave_at - G->vr_at14_count_at;
		bi::dprint (bi::sprintf (qstr::arena_t14_skill_g_wave_g_2, G->skill, G->ar_wave, cd, G->ar_count_said));
		// VR_AT_Check(fabs(cd - 5) < AR_T14_EPS, sprintf("skill %g: the countdown is 5 s", skill));
		t0 = qbi::fabs (cd - 5.0f) < 0.0500000007f;
		bi::sprintf (qstr::skill_g_the_countdown_is_5, G->skill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->ar_count_said == 5.0f;
		bi::sprintf (qstr::skill_g_the_countdown_said_5, G->skill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::dprint (
		    bi::sprintf (qstr::arena_t14_skill_g_countdown_sounds, G->skill, G->ar_count_sounds - G->vr_at14_sounds));
		t0 = (G->ar_count_sounds - G->vr_at14_sounds) == 6.0f;
		bi::sprintf (qstr::skill_g_the_countdown_beeped_6, G->skill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->skill >= 2.0f)
		{
			qc::VR_AT_End ();
			return;
		}
		qc::VR_AT_SetSkill (2.0f);
		G->vr_at14_from = G->ar_wave;
		G->vr_at14_state = 0.0f;
		return;
	}
}

// vr_arena_test.qc:2956
void VR_AT15_Picks (float xSeed, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Picks);
	float t0;
	bi::cvar_set (qstr::vr_arena_seed, Str (QI (bi::ftos (xSeed).bits ())));
	qc::VR_ARENA_ScatterBegin (4.0f);
	int p = qc::VR_PlayerAlive ().ofs ();
	// for(i = 0; i < AR_T15_PICKS; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 6.0f))
	{
		glm::vec3 f = qc::VR_ARENA_ScatterPlace ();
		bi::sprintf (qstr::seed_g_pick_g_found_a, xSeed, i);
		qc::VR_AT_Check (G->ar_place_ok, Str (QI (F (OFS_RETURN))));
		t0 = QCPP_ENOT (p) || (qbi::vlen ((f + glm::vec3 (0.0f, 0.0f, 24.0f)) - E (p)->origin) >= qk::AR_SCATTER_NEAR);
		bi::sprintf (qstr::seed_g_pick_g_off_the, xSeed, i);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_at15_pick[xRow * AR_T15_PICKS + i] = f;
		game::ref (G->vr_at15_pick, (((xRow * 6.0f) + i) * 3.0f) / 3.0f) = f;
		float j = 0.0f;
		while (frame.turn () && (j < i))
		{
			// VR_AT_Check(vlen(vr_at15_pick[xRow * AR_T15_PICKS + j] - f) >= AR_SCATTER_GAP,
			F (OFS_RETURN) = qbi::vlen (game::at (G->vr_at15_pick, (((xRow * 6.0f) + j) * 3.0f) / 3.0f) - f);
			t0 = F (OFS_RETURN) >= qk::AR_SCATTER_GAP;
			bi::sprintf (qstr::seed_g_picks_g_and_g, xSeed, j, i);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			j = j + 1.0f;
		}
		i = i + 1.0f;
	}
	G->vr_at15_high = G->vr_at15_high + G->ar_sc_high;
	// dprint(sprintf("arena: t15 seed %g picks %s %s %s ... (%g up high)\n", xSeed, vtos(vr_at15_pick[xRow * AR_T15_PICKS]),
	bi::vtos (game::at (G->vr_at15_pick, ((xRow * 6.0f) * 3.0f) / 3.0f));
	// vtos(vr_at15_pick[xRow * AR_T15_PICKS + 1]), vtos(vr_at15_pick[xRow * AR_T15_PICKS + 2]), ar_sc_high));
	F (OFS_PARM0) = (((xRow * 6.0f) + 1.0f) * 3.0f) / 3.0f;
	t0 = F (OFS_RETURN);
	QSETV (OFS_RETURN, game::at (G->vr_at15_pick, F (OFS_PARM0)));
	bi::vtos (QV (OFS_RETURN));
	F (OFS_PARM0) = (((xRow * 6.0f) + 2.0f) * 3.0f) / 3.0f;
	float t1 = F (OFS_RETURN);
	QSETV (OFS_RETURN, game::at (G->vr_at15_pick, F (OFS_PARM0)));
	bi::dprint (
	    bi::sprintf (qstr::arena_t15_seed_g_picks_s, xSeed, t0, t1, bi::vtos (QV (OFS_RETURN)).bits (), G->ar_sc_high));
}

// vr_arena_test.qc:2981
float VR_AT15_OnPlace (glm::vec3 f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_OnPlace);
	float k = 0.0f;
	while (frame.turn () && (k < G->ar_nav_n))
	{
		glm::vec3 v0 = bi::navplace (k) - glm::vec3 (0.0f, 0.0f, 24.0f);
		glm::vec3 d = v0 - f;
		if (qbi::fabs (d.z) < 24.0f && qbi::vlen (d - (d.z * glm::vec3 (0.0f, 0.0f, 1.0f))) < 40.0f)
		{
			return 1.0f;
		}
		k = k + 1.0f;
	}
	return 0.0f;
}

// vr_arena_test.qc:2992
void VR_AT15_Places ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Places);
	float t4 = F (87717); // (read before written on a path: the VM's slot)
	glm::vec3 v0 = QV (77522); // (read before written on a path: the VM's slot)
	float bad = 0.0f;
	float top = 0.0f;
	float k = 0.0f;
	while (frame.turn ())
	{
		v0.x = k < G->ar_nav_n;
		if (!QI (v0.x))
			break;
		glm::vec3 o = bi::navplace (k);
		bi::tracebox (o, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, o, 1.0f, G->world);
		float inside = G->trace_startsolid;
		// (his box stands on it: on a stair's edge too)
		bi::tracebox (o, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, o - glm::vec3 (0.0f, 0.0f, 4.0f), 1.0f, G->world);
		v0.x = G->trace_fraction < 1.0f;
		t4 = !G->trace_startsolid;
		float floored = v0.x && t4;
		v0.x = !floored;
		v0.x = inside || v0.x;
		if (QI (v0.x))
		{
			v0.x = bad < 4.0f;
			if (QI (v0.x))
			{
				bi::dprint (bi::sprintf (qstr::arena_t15_bad_place_s_inside, bi::vtos (o).bits (), inside, floored));
			}
			bad = bad + 1.0f;
		}
		else
		{
			v0.x = o.z - 24.0f;
			v0.x = v0.x > top;
			if (QI (v0.x))
			{
				top = o.z - 24.0f;
			}
		}
		k = k + 1.0f;
	}
	bi::dprint (bi::sprintf (qstr::arena_t15_g_walkable_places_g, G->ar_nav_n, G->ar_nav_hi_n, bad, top));
	v0.x = G->ar_nav_n >= 300.0f;
	bi::sprintf (qstr::the_arena_s_walkable_places_found, G->ar_nav_n);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Check (float (G->ar_nav_n < qk::AR_NAV_MAX), qstr::the_walk_ended_before_its_cap);
	v0.x = bad == 0.0f;
	bi::sprintf (qstr::every_walkable_place_has_the_player, bad);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	v0.x = G->ar_nav_hi_n >= 20.0f;
	bi::sprintf (qstr::the_high_places_are_walked_to, G->ar_nav_hi_n);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	v0.x = top >= 250.0f;
	bi::sprintf (qstr::the_tower_tops_and_the_wall, top);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	float covers = 0.0f;
	k = 0.0f;
	while (frame.turn ())
	{
		v0.x = k < G->ar_nav_n;
		if (!QI (v0.x))
			break;
		glm::vec3 c = bi::navplace (k);
		float a = 0.0f;
		while (frame.turn ())
		{
			v0.x = a < 8.0f;
			if (!QI (v0.x))
				break;
			glm::vec3 m = glm::vec3 (0.0f, 0.0f, 0.0f);
			// (45 deg)
			v0.x = 512.0f * qbi::cos (a * 0.785398006f);
			m.x = 8.0f * qbi::rint (v0.x / 8.0f);
			v0.x = 512.0f * qbi::sin (a * 0.785398006f);
			m.y = 8.0f * qbi::rint (v0.x / 8.0f);
			v0.x = qbi::fabs (c.x - m.x) < 48.0f;
			if (QI (v0.x))
			{
				t4 = qbi::fabs (c.y - m.y) < 48.0f;
			}
			v0.x = v0.x && t4;
			if (QI (v0.x))
			{
				t4 = (c.z - 24.0f) > 40.0f;
			}
			v0.x = v0.x && t4;
			if (QI (v0.x))
			{
				t4 = (c.z - 24.0f) < 60.0f;
			}
			v0.x = v0.x && t4;
			if (QI (v0.x))
			{
				v0.x = covers < 4.0f;
				if (QI (v0.x))
				{
					bi::dprint (bi::sprintf (qstr::arena_t15_a_place_on_a, bi::vtos (c).bits ()));
				}
				covers = covers + 1.0f;
			}
			a = a + 1.0f;
		}
		k = k + 1.0f;
	}
	v0.x = covers == 0.0f;
	bi::sprintf (qstr::no_place_on_top_of_a, covers);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	G->vr_at15_high = 0.0f;
	qc::VR_AT15_Picks (3.0f, 0.0f);
	qc::VR_AT15_Picks (11.0f, 1.0f);
	qc::VR_AT15_Picks (29.0f, 2.0f);
	float same = 0.0f;
	// for(k = 0; k < AR_T15_PICKS; k++)
	k = 0.0f;
	while (frame.turn ())
	{
		v0.x = k < 6.0f;
		if (!QI (v0.x))
			break;
		// if(vlen(vr_at15_pick[k] - vr_at15_pick[AR_T15_PICKS + k]) < 1) { same = same + 1; }
		v0.x = k * 3.0f;
		QSETV (OFS_RETURN, game::at (G->vr_at15_pick, v0.x / 3.0f));
		v0.x = 6.0f + k;
		v0.x = v0.x * 3.0f;
		F (OFS_PARM0) = v0.x / 3.0f;
		v0.x = F (OFS_RETURN);
		QSETV (OFS_RETURN, game::at (G->vr_at15_pick, F (OFS_PARM0)));
		v0.x = qbi::vlen (v0 - QV (OFS_RETURN)) < 1.0f;
		if (QI (v0.x))
		{
			same = same + 1.0f;
		}
		// if(vlen(vr_at15_pick[k] - vr_at15_pick[2 * AR_T15_PICKS + k]) < 1) { same = same + 1; }
		v0.x = k * 3.0f;
		QSETV (OFS_RETURN, game::at (G->vr_at15_pick, v0.x / 3.0f));
		v0.x = 12.0f + k;
		v0.x = v0.x * 3.0f;
		F (OFS_PARM0) = v0.x / 3.0f;
		v0.x = F (OFS_RETURN);
		QSETV (OFS_RETURN, game::at (G->vr_at15_pick, F (OFS_PARM0)));
		v0.x = qbi::vlen (v0 - QV (OFS_RETURN)) < 1.0f;
		if (QI (v0.x))
		{
			same = same + 1.0f;
		}
		k = k + 1.0f;
	}
	v0.x = same <= 2.0f;
	bi::sprintf (qstr::the_picks_differ_seed_to_seed, same);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	v0.x = G->vr_at15_high > 0.0f;
	bi::sprintf (qstr::some_picks_land_up_high_g, G->vr_at15_high);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	glm::vec3 first = G->vr_at15_pick[0];
	glm::vec3 second = G->vr_at15_pick[1];
	qc::VR_AT15_Picks (3.0f, 1.0f);
	// VR_AT_Check(vlen(vr_at15_pick[AR_T15_PICKS] - first) < 1 && vlen(vr_at15_pick[AR_T15_PICKS + 1] - second) < 1,
	v0.x = qbi::vlen (G->vr_at15_pick[6] - first) < 1.0f;
	if (QI (v0.x))
	{
		t4 = qbi::vlen (G->vr_at15_pick[7] - second) < 1.0f;
	}
	qc::VR_AT_Check (float (v0.x && t4), qstr::the_same_seed_picks_the_same);
	bi::cvar_set (qstr::vr_arena_seed, qstr::n7);
}

// vr_arena_test.qc:3061
void VR_AT15_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Clear);
	float t0;
	int t2 = I (87717); // (read before written on a path: the VM's slot)
	float total = 0.0f;
	float shards = 0.0f;
	float kits = 0.0f;
	float bad = 0.0f;
	glm::vec3 one = glm::vec3 (0.0f, 0.0f, 0.0f);
	int e = bi::findflags (G->world, fld::ar_drop, 3.0f).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->ar_drop_wave == G->vr_at15_from;
		if (QI (t0))
		{
			t2 = QI (QCPP_SNE (E (e)->model, qstr::empty));
		}
		if (t0 && QF (t2))
		{
			total = total + 1.0f;
			if (QCPP_SEQ (E (e)->classname, qstr::item_armor_shard))
			{
				shards = shards + 1.0f;
			}
			if (E (e)->ar_drop == 1.0f)
			{
				kits = kits + 1.0f;
			}
			glm::vec3 c = E (e)->origin + (0.5f * (E (e)->mins + E (e)->maxs));
			c.z = E (e)->origin.z + E (e)->mins.z;
			if (total == 1.0f)
			{
				one = c;
			}
			bi::tracebox (E (e)->origin, E (e)->mins, E (e)->maxs, E (e)->origin, 1.0f, G->world);
			float inside = G->trace_startsolid;
			bi::traceline (c + glm::vec3 (0.0f, 0.0f, 4.0f), c - glm::vec3 (0.0f, 0.0f, 12.0f), 1.0f, G->world);
			float floored = G->trace_fraction < 1.0f;
			float dry = bi::pointcontents (c + glm::vec3 (0.0f, 0.0f, 8.0f)) == qk::CONTENT_EMPTY;
			float placed = qc::VR_AT15_OnPlace (c);
			t0 = (inside || (!floored)) || (!dry);
			t2 = QI (!placed);
			if (t0 || QF (t2))
			{
				bad = bad + 1.0f;
				bi::dprint (bi::sprintf (qstr::arena_t15_bad_supply_s_at,
				                         E (e)->classname.bits (),
				                         bi::vtos (c).bits (),
				                         inside,
				                         floored,
				                         dry,
				                         placed));
			}
		}
		e = bi::findflags (Ent (e), fld::ar_drop, 3.0f).ofs ();
	}
	int line = qc::VR_ARENA_SupplyLine ().id ();
	bi::dprint (
	    bi::sprintf (qstr::arena_t15_wave_g_clear_g, G->vr_at15_from, total, kits, shards, G->ar_sc_n, G->ar_sc_high));
	bi::dprint (bi::sprintf (qstr::g_bad_the_line_s_nl, bad, line));
	t0 = (shards >= 1.0f) && (shards <= 2.0f) && float (shards == G->ar_drop_shards);
	bi::sprintf (qstr::wave_g_1_or_2_shards, G->vr_at15_from, shards);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (kits == G->ar_drop_health) && (kits == qc::VR_ARENA_MedkitCount (G->vr_at15_from));
	bi::sprintf (qstr::wave_g_its_medkits, G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = total == ((G->ar_drop_health + G->ar_drop_armour) + G->ar_drop_shards);
	bi::sprintf (qstr::wave_g_every_supply_lies_there, G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->ar_sc_n == total;
	bi::sprintf (qstr::wave_g_every_supply_on_a, G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = bad == 0.0f;
	bi::sprintf (qstr::wave_g_every_supply_on_a_2, G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = QCPP_SNE (line, qstr::empty);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	t0 = t0 && F (OFS_RETURN);
	bi::sprintf (qstr::wave_g_its_supplies_line_said, G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	if (G->vr_at15_n > 0.0f)
	{
		qc::VR_AT_Check (float (qbi::vlen (one - G->vr_at15_last) > 1.0f), qstr::two_clears_supplies_land_apart);
	}
	G->vr_at15_last = one;
}

// vr_arena_test.qc:3108
void VR_AT15_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = qstr::test_15_needs_the_arena_vrarena.id ();
		QCPP_CALL (759459, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	// arenafix (2026-12-04): its places are vrarena's (the tower tops and the wall walk up at 256, wave 3's supplies
	// among them); on vrtesthall with vr_arena 1 it ran and failed those two checks: one clear failure instead.
	if (QCPP_SNE (G->mapname, qstr::vrarena))
	{
		qc::VR_AT_Check (0.0f,
		                 Str (PR_SetEngineString ("test 15 needs vrarena (its tower tops and wall walk), not this map")));
		qc::VR_AT_End ();
		return;
	}
	G->vr_at15_state = 0.0f;
	G->vr_at15_n = 0.0f;
	G->vr_at_until = G->time + 240.0f;
}

// vr_arena_test.qc:3116
void VR_AT15_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Frame);
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	// (the walk over the map: until it is done)
	if (G->vr_at15_state == 0.0f)
	{
		if (!QI (qc::VR_ARNAV_Ready ()))
		{
			return;
		}
		qc::VR_AT15_Places ();
		G->vr_at15_from = 3.0f;
		qc::VR_ARENA_FastForward (G->vr_at15_from);
		G->vr_at15_state = 1.0f;
		return;
	}
	// (the wave cleared by the test, a foe at a time)
	if (G->vr_at15_state == 1.0f)
	{
		if (G->ar_wave != G->vr_at15_from)
		{
			return;
		}
		if (qc::VR_ARENA_Between () != 0.0f)
		{
			G->vr_at15_state = 2.0f;
			return;
		}
		if (qc::VR_ARENA_CountAlive () > 0.0f)
		{
			qc::VR_AT_KillOne (G->ar_wave);
		}
		return;
	}
	// (its supplies settled on their floors)
	if (G->vr_at15_state == 2.0f)
	{
		int e = bi::findflags (G->world, fld::ar_drop, 3.0f).ofs ();
		while (frame.turn () && e)
		{
			float t0 = E (e)->ar_drop_wave == G->vr_at15_from;
			if (QI (t0))
			{
				t1 = QI (E (e)->think == game::Fn (fnum::PlaceItem));
			}
			if (t0 && QF (t1))
			{
				return;
			}
			e = bi::findflags (Ent (e), fld::ar_drop, 3.0f).ofs ();
		}
		qc::VR_AT15_Clear ();
		G->vr_at15_n = G->vr_at15_n + 1.0f;
		if (G->vr_at15_n >= 2.0f)
		{
			qc::VR_AT_End ();
			return;
		}
		G->vr_at15_from = G->vr_at15_from + 1.0f;
		G->vr_at15_state = 1.0f;
		return;
	}
}

// vr_arena_test.qc:3162
float VR_AT16_Marks (float xMarked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT16_Marks);
	float up = 0.0f;
	float marked = 0.0f;
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->health > 0.0f)
		{
			up = up + 1.0f;
			if (E (e)->vr_xray != 0.0f)
			{
				marked = marked + 1.0f;
			}
		}
		else if (E (e)->vr_xray != 0.0f)
		{
			marked = marked + 100.0f;
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	if (xMarked != 0.0f)
	{
		return (marked == up) && (up > 0.0f);
	}
	return marked == 0.0f;
}

// vr_arena_test.qc:3177
void VR_AT16_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT16_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = qstr::test_16_needs_the_arena_vrarena.id ();
		QCPP_CALL (759564, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	// (the whole wave up at once)
	bi::cvar_set (qstr::vr_arena_alive_max, qstr::n8);
	bi::cvar_set (qstr::vr_arena_burst, qstr::n8);
	G->vr_at16_from = 6.0f;
	qc::VR_ARENA_FastForward (G->vr_at16_from);
	G->vr_at16_state = 0.0f;
	G->vr_at16_at = 0.0f;
	G->vr_at_until = G->time + 120.0f;
}

// vr_arena_test.qc:3189
void VR_AT16_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT16_Frame);
	float t0 = G->ar_wave != G->vr_at16_from;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	if (t0 || F (OFS_RETURN))
	{
		return;
	}
	float alive = qc::VR_ARENA_CountAlive ();
	float left = G->ar_plan_left + alive;
	// (down to three, a foe at a time, the director's beat between blows)
	if (G->vr_at16_state == 0.0f)
	{
		if (G->time < (G->vr_at16_at + 0.600000024f))
		{
			return;
		}
		if (left > 3.0f)
		{
			if (qc::VR_AT_KillOne (G->ar_wave) != 0.0f)
			{
				G->vr_at16_at = G->time;
			}
			return;
		}
		t0 = left == 3.0f;
		bi::sprintf (qstr::three_of_the_wave_left_g, left);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (qc::VR_AT16_Marks (0.0f), qstr::with_three_left_no_foe_is);
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == 0.0f;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
		bi::sprintf (qstr::with_three_left_none_is_outlined, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_KillOne (G->ar_wave);
		G->vr_at16_at = G->time;
		G->vr_at16_state = 1.0f;
		return;
	}
	// (a fall wakes the director at once; a frame drawn since)
	if (G->time < (G->vr_at16_at + 0.600000024f))
	{
		return;
	}
	// (two left: marked, and outlined beyond a short distance)
	if (G->vr_at16_state == 1.0f)
	{
		t0 = left == 2.0f;
		bi::sprintf (qstr::two_of_the_wave_left_g, left);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (qc::VR_AT16_Marks (1.0f), qstr::with_two_left_every_foe_up);
		bi::cvar_set (qstr::vr_arena_xray_distance, qstr::n32);
		G->vr_at16_at = G->time;
		G->vr_at16_state = 2.0f;
		return;
	}
	if (G->vr_at16_state == 2.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == alive;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
		bi::sprintf (qstr::with_two_left_both_are_outlined, F (OFS_RETURN), alive);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (qstr::vr_arena_xray_distance, qstr::n5000);
		G->vr_at16_at = G->time;
		G->vr_at16_state = 3.0f;
		return;
	}
	if (G->vr_at16_state == 3.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == 0.0f;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
		bi::sprintf (qstr::none_is_outlined_nearer_than_5000, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (qstr::vr_arena_xray_distance, qstr::n32);
		bi::cvar_set (qstr::vr_arena_xray, qstr::n0);
		G->vr_at16_at = G->time;
		G->vr_at16_state = 4.0f;
		return;
	}
	qc::VR_AT_Check (qc::VR_AT16_Marks (0.0f), qstr::off_no_foe_is_marked);
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == 0.0f;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
	bi::sprintf (qstr::off_none_is_outlined_g, F (OFS_RETURN));
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:3249
void VR_AT17_Wall (glm::vec3 c, glm::vec3 n, glm::vec3 lo, glm::vec3 hi, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT17_Wall);
	// (the box's reach towards the wall)
	float half = hi.x * (qbi::fabs (n.x) + qbi::fabs (n.y));
	float worst = 1000.0f;
	float worstAt = 0.0f;
	float b = 0.0f;
	while (frame.turn () && (b < 8.0f))
	{
		float bottom = 1.0f;
		// over the skirting
		if (b == 1.0f)
		{
			bottom = 17.0f;
		}
		if (b == 2.0f)
		{
			bottom = 40.0f;
		}
		// over the wainscot
		if (b == 3.0f)
		{
			bottom = 81.0f;
		}
		// over the rail (where the author stood)
		if (b == 4.0f)
		{
			bottom = 97.0f;
		}
		// a sconce behind it (and an ogre still under a deck)
		if (b == 5.0f)
		{
			bottom = 100.0f;
		}
		// on a deck's level, by an upright
		if (b == 6.0f)
		{
			bottom = 257.0f;
		}
		// ... over a lamp's level
		if (b == 7.0f)
		{
			bottom = 288.0f;
		}
		glm::vec3 at = c + (glm::vec3 (0.0f, 0.0f, 1.0f) * (bottom - lo.z));
		bi::tracebox (at + (n * 128.0f), lo, hi, at, 1.0f, G->world);
		// (how far out of the wall its face stopped)
		float gap = qdot (G->trace_endpos - c, n) - half;
		if (gap < worst)
		{
			worst = gap;
			worstAt = bottom;
		}
		b = b + 1.0f;
	}
	float t0 = worst >= 15.8999996f;
	bi::vtos (c);
	bi::sprintf (qstr::s_s_stops_g_out_of, what, F (OFS_RETURN), worst, worstAt);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_arena_test.qc:3274
void VR_AT17_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT17_Run);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_17_needs_the_arena_vrarena);
		return;
	}
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		// (the middle of each wall, on the floor: its inward normal points at the centre)
		glm::vec3 c = glm::vec3 (800.0f, 0.0f, 0.0f);
		if (i == 1.0f)
		{
			c = glm::vec3 (700.0f, 700.0f, 0.0f);
		}
		if (i == 2.0f)
		{
			c = glm::vec3 (0.0f, 800.0f, 0.0f);
		}
		if (i == 3.0f)
		{
			c = glm::vec3 (-700.0f, 700.0f, 0.0f);
		}
		if (i == 4.0f)
		{
			c = glm::vec3 (-800.0f, 0.0f, 0.0f);
		}
		if (i == 5.0f)
		{
			c = glm::vec3 (-700.0f, -700.0f, 0.0f);
		}
		if (i == 6.0f)
		{
			c = glm::vec3 (0.0f, -800.0f, 0.0f);
		}
		if (i == 7.0f)
		{
			c = glm::vec3 (700.0f, -700.0f, 0.0f);
		}
		glm::vec3 n = qbi::normalize (glm::vec3 (0.0f, 0.0f, 0.0f) - c);
		qc::VR_AT17_Wall (c, n, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, qstr::a_player);
		qc::VR_AT17_Wall (c, n, qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX, qstr::an_ogre);
		bi::traceline ((c + (n * 64.0f)) + glm::vec3 (0.0f, 0.0f, 90.0f), c + glm::vec3 (0.0f, 0.0f, 90.0f), 1.0f, G->world);
		float seen = qdot (G->trace_endpos - c, n);
		float t0 = qbi::fabs (seen - 8.0f) < 0.100000001f;
		bi::vtos (c);
		bi::sprintf (qstr::a_shot_meets_the_rail_itself, F (OFS_RETURN), seen);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:3301
void VR_AT18_Check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT18_Check);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_AT_Check (float (p != G->world.ofs ()), qstr::there_is_a_player);
	if (!p)
	{
		return;
	}
	float total = (((((E (p)->ammo_shells + E (p)->ammo_nails) + E (p)->ammo_rockets) + E (p)->ammo_cells) +
	                E (p)->ammo_lava_nails) +
	               E (p)->ammo_multi_rockets) +
	              E (p)->ammo_plasma;
	float t0 = total == 0.0f;
	float t1 = E (p)->ammo_lava_nails + E (p)->ammo_multi_rockets;
	bi::sprintf (qstr::no_ammunition_at_the_start_shells,
	             E (p)->ammo_shells,
	             E (p)->ammo_nails,
	             E (p)->ammo_rockets,
	             E (p)->ammo_cells,
	             t1 + E (p)->ammo_plasma);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Check (float (E (p)->currentammo == 0.0f), qstr::nothing_in_the_hands_counter);
	// VR_AT_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_FIST && VRGetEntWeapon(p, cVR_OffHand) == WID_FIST,
	qc::VR_AT_Check (float (((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == WID_FIST) &&
	                        (((E (p)->weapon * 0.0f) + E (p)->weapon2) == WID_FIST)),
	                 qstr::fists_in_both_hands);
}

// vr_arena_test.qc:3316
void VR_AT18_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT18_Frame);
	// (the run's first frame hasn't come yet)
	if (!QI (G->ar_stripped))
	{
		return;
	}
	qc::VR_AT18_Check ();
	qc::VR_AT_End ();
}

// vr_arena_test.qc:3329
void VR_AT19_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT19_Begin);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = qstr::test_19_needs_the_arena_vrarena.id ();
		QCPP_CALL (759921, 2, game::entry<qc::VR_AT_Check>);
		qc::VR_AT_End ();
		return;
	}
	G->vr_at_until = G->time + 120.0f;
	G->vr_at_step = 0.0f;
}

// vr_arena_test.qc:3336
void VR_AT19_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT19_Frame);
	float t1 = F (87728); // (read before written on a path: the VM's slot)
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (G->vr_at_step == 0.0f)
	{
		if ((!G->ar_stripped) || QCPP_ENOT (p))
		{
			return;
		}
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		qc::VR_AT18_Check ();
		G->vr_at_step = 1.0f;
		return;
	}
	if (G->ar_wave < 1.0f)
	{
		return;
	}
	float t0 = G->vr_at_step == 1.0f;
	if (QI (t0))
	{
		qc::VR_AT_Check (float (G->ar_wave == 1.0f), qstr::wave_1_comes_by_itself);
		G->vr_at_step = 2.0f;
	}
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t0 = E (e)->health + 1.0f;
			qc::T_Damage (Ent (e), Ent (p), Ent (p), t0);
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	int pack = bi::find (G->world, fld::classname, qstr::vr_wornpack).ofs ();
	while (frame.turn ())
	{
		if (pack)
		{
			t0 = E (pack)->vr_wp_state == qk::VR_WP_DEAD;
			if (QI (t0))
			{
				t1 = E (pack)->ammo_shells + E (pack)->ammo_nails;
				t1 = t1 + E (pack)->ammo_rockets;
				t1 = (t1 + E (pack)->ammo_cells) > 0.0f;
			}
			t0 = !(t0 && t1);
		}
		t0 = QF (pack) && t0;
		if (!QI (t0))
			break;
		pack = bi::find (Ent (pack), fld::classname, qstr::vr_wornpack).ofs ();
	}
	if (!pack)
	{
		pack = bi::nextent (G->world).ofs ();
		while (frame.turn ())
		{
			if (pack)
			{
				t0 = E (pack)->handtouch != game::Fn (fnum::BackpackTouch);
			}
			t0 = QF (pack) && t0;
			if (!QI (t0))
				break;
			pack = bi::nextent (Ent (pack)).ofs ();
		}
	}
	if (!pack)
	{
		return;
	}
	qc::VR_AT_Check (float ((((E (p)->ammo_shells + E (p)->ammo_nails) + E (p)->ammo_rockets) + E (p)->ammo_cells) == 0.0f),
	                 qstr::still_none_until_a_hand_takes);
	int oself = G->self.ofs ();
	int oother = G->other.ofs ();
	G->self = Ent (pack);
	G->other = Ent (p);
	qc::BackpackTouch ();
	G->self = Ent (oself);
	G->other = Ent (oother);
	t0 = E (p)->ammo_shells + E (p)->ammo_nails;
	t0 = t0 + E (p)->ammo_rockets;
	t0 = (t0 + E (p)->ammo_cells) > 0.0f;
	bi::sprintf (qstr::wave_g_a_fallen_foe_s,
	             G->ar_wave,
	             E (p)->ammo_shells,
	             E (p)->ammo_nails,
	             E (p)->ammo_rockets,
	             E (p)->ammo_cells);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:3391
void VR_AT30_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT30_Begin);
	bi::cvar_set (qstr::vr_arena_seed, qstr::n4242);
	float sk = 0.0f;
	while (frame.turn () && (sk < 4.0f))
	{
		qc::VR_AT_SetSkill (sk);
		float w = 1.0f;
		while (frame.turn () && (w <= 30.0f))
		{
			qc::VR_ARENA_Plan (w);
			float h = G->ar_plan_n;
			float i = 0.0f;
			while (frame.turn () && (i < G->ar_plan_n))
			{
				h = qc::VR_ARENA_Mod ((h * 31.0f) + game::at (G->ar_plan_kind, i), 1000003.0f);
				float t0 = h * 31.0f;
				t0 = t0 + game::at (G->ar_plan_gun, i);
				h = qc::VR_ARENA_Mod (t0 + 1.0f, 1000003.0f);
				h = qc::VR_ARENA_Mod ((h * 31.0f) + game::at (G->ar_plan_tier, i), 1000003.0f);
				h = qc::VR_ARENA_Mod ((h * 31.0f) + game::at (G->ar_plan_boss, i), 1000003.0f);
				h = qc::VR_ARENA_Mod ((h * 31.0f) + game::at (G->ar_plan_armour, i), 1000003.0f);
				h = qc::VR_ARENA_Mod ((h * 31.0f) + game::at (G->ar_plan_amask, i), 1000003.0f);
				i = i + 1.0f;
			}
			bi::dprint (bi::sprintf (qstr::arenaplan_skill_g_wave_g_foes, sk, w, G->ar_plan_n, h));
			w = w + 1.0f;
		}
		sk = sk + 1.0f;
	}
	qc::VR_AT_SetSkill (1.0f);
	qc::VR_ARENA_FastForward (6.0f);
}

// vr_arena_test.qc:3420
void VR_AT30_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT30_Frame);
	if (G->ar_wave == 6.0f && (G->ar_plan_n - G->ar_plan_left) >= 3.0f)
	{
		qc::VR_AT_Check (1.0f, qstr::wave_6_s_first_foes_in);
		qc::VR_AT_End ();
	}
}

// vr_arena_test.qc:3434
void VR_AT31_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT31_Run);
	float t0 = (G->ar_preset_n == 3.0f) && (G->vr_ar_preset_skipped == 0.0f) && (G->vr_ar_preset_foes == 8.0f);
	bi::sprintf (qstr::the_preset_s_waves_g_skipped, G->ar_preset_n, G->vr_ar_preset_skipped, G->vr_ar_preset_foes);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ARENA_Plan (1.0f);
	t0 = (G->ar_plan_n == 3.0f) && (G->ar_plan_kind[0] == qk::AR_SP_GRUNT) && (G->ar_plan_kind[1] == qk::AR_SP_GRUNT) &&
	     (G->ar_plan_kind[2] == qk::AR_SP_ZOMBIE);
	bi::sprintf (qstr::wave_1_two_grunts_and_a, G->ar_plan_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->ar_plan_gun[0] == WID_NAILGUN) && (G->ar_plan_armour[0] == 1.0f) && (G->ar_plan_amask[0] == 3.0f) &&
	     (G->ar_plan_at[0] == 0.0f) && (G->ar_plan_at[2] == 1.0f);
	// sprintf("wave 1: a grunt's nailgun %g, green %g, chest and helmet %g; the zombie's delay %g", ar_plan_gun[0], ar_plan_armour[0], ar_plan_amask[0], ar_plan_at[2]
	bi::sprintf (qstr::wave_1_a_grunt_s_nailgun, G->ar_plan_gun[0], G->ar_plan_armour[0], G->ar_plan_amask[0], G->ar_plan_at[2]);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ARENA_Plan (2.0f);
	t0 = (G->ar_plan_n == 4.0f) && (G->ar_plan_kind[0] == qk::AR_SP_ENFORCER) && (G->ar_plan_gun[0] == qk::AR_FIST) &&
	     (G->ar_plan_armour[0] == 3.0f);
	bool t1 = G->ar_plan_amask[0] == 1023.0f;
	t0 = t0 && t1;
	if (QI (t0))
	{
		// ar_plan_infect[0] == VR_Infect_ByName("shambler"), sprintf("wave 2: the enforcer: fists %g, red %g, full %g, infected %g", ar_plan_gun[0], ar_plan_armour[0], ar
		F (OFS_RETURN) = qc::VR_Infect_ByName (qstr::shambler);
		t1 = G->ar_plan_infect[0] == F (OFS_RETURN);
	}
	t0 = t0 && t1;
	bi::sprintf (qstr::wave_2_the_enforcer_fists_g,
	             G->ar_plan_gun[0],
	             G->ar_plan_armour[0],
	             G->ar_plan_amask[0],
	             G->ar_plan_infect[0]);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Check (float ((G->ar_plan_kind[1] == qk::AR_SP_PGRUNT) && (G->ar_plan_kind[2] == qk::AR_SP_PGRUNT) &&
	                        (G->ar_plan_armour[1] == 0.0f)),
	                 qstr::wave_2_two_of_id_s);
	// VR_AT_Check(ar_plan_kind[3] == AR_SP_AKNIGHT && ar_plan_gun[3] == WID_AXE && ar_plan_gun2[3] == WID_AXE && ar_plan_boss[3] == 1 && ar_plan_armour[3] == 2,
	t0 = (G->ar_plan_kind[3] == qk::AR_SP_AKNIGHT) && (G->ar_plan_gun[3] == 2.0f) && (G->ar_plan_gun2[3] == 2.0f) &&
	     (G->ar_plan_boss[3] == 1.0f) && (G->ar_plan_armour[3] == 2.0f);
	bi::sprintf (qstr::wave_2_the_armed_knight_axes,
	             G->ar_plan_gun[3],
	             G->ar_plan_gun2[3],
	             G->ar_plan_boss[3],
	             G->ar_plan_armour[3]);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(VR_ARENA_IsBossWave(2) && !VR_ARENA_IsBossWave(1) && !VR_ARENA_IsBossWave(3) && VR_ARENA_BossName(2) == "armed_knight", "the boss waves are the ones
	qc::VR_AT_Check (float (qc::VR_ARENA_IsBossWave (2.0f) && !qc::VR_ARENA_IsBossWave (1.0f) &&
	                        !qc::VR_ARENA_IsBossWave (3.0f) && QCPP_SEQ (qc::VR_ARENA_BossName (2.0f), qstr::armed_knight)),
	                 qstr::the_boss_waves_are_the_ones);
	qc::VR_ARENA_Plan (3.0f);
	qc::VR_AT_Check (float ((G->ar_plan_n == 1.0f) && (G->ar_plan_kind[0] == qk::AR_SP_DOG)), qstr::wave_3_a_dog);
	qc::VR_ARENA_Plan (7.0f);
	qc::VR_AT_Check (float ((G->ar_plan_n == 1.0f) && (G->ar_plan_kind[0] == qk::AR_SP_DOG)),
	                 qstr::past_its_end_its_last_wave);
	qc::VR_AT_Check (float (bi::stof (bi::arenawavesfield (1.0f, -1.0f, 1.0f)) == 3.0f), qstr::wave_2_s_pool);
}

// vr_arena_test.qc:3466
float VR_AT32_ClassRow (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT32_ClassRow);
	// for(i = 0; i < VR_WAVE_KINDS_N; i++) { if(VR_WAVE_KINDS[i].classname == xClass) { return i; } }
	float i = 0.0f;
	while (frame.turn () && (i < 15.0f))
	{
		if (QCPP_SEQ (I (g::VR_WAVE_KINDS_ + game::arrayIndex ((i * 4.0f) + 1.0f, 60)), xClass))
		{
			return i;
		}
		i = i + 1.0f;
	}
	return -1.0f;
}

// vr_arena_test.qc:3473
void VR_AT32_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT32_Begin);
	G->vr_at_until = G->time + 400.0f;
	G->at32_wave = 0.0f;
	G->at32_checked = 0.0f;
	G->at32_waves_done = 0.0f;
	G->at32_rose = 0.0f;
	G->at32_riser = G->world;
	qc::VR_ARENA_FastForward (1.0f);
}

// vr_arena_test.qc:3484
void VR_AT32_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT32_Frame);
	float t1;
	float i, ternary, t0;
	if (G->ar_preset_over != 0.0f)
	{
		t0 = (G->at32_waves_done == 3.0f) && (G->at32_rose == 1.0f);
		bi::sprintf (qstr::all_three_waves_came_one_riser, G->at32_waves_done, G->at32_rose);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_End ();
		return;
	}
	t0 = G->ar_wave <= 0.0f;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	if (t0 || F (OFS_RETURN))
	{
		return;
	}
	if (G->ar_wave != G->at32_wave)
	{
		G->at32_wave = G->ar_wave;
		G->at32_checked = 0.0f;
		i = 0.0f;
		while (frame.turn () && (i < 7.0f))
		{
			game::ref (G->at32_plan, i) = 0.0f;
			game::ref (G->at32_seen, i) = 0.0f;
			i = i + 1.0f;
		}
		i = 0.0f;
		while (frame.turn () && (i < G->ar_plan_n))
		{
			float armed = qc::VR_ARENA_ArmedRow (game::at (G->ar_plan_kind, i)) >= 0.0f;
			t0 = qc::VR_AT32_ClassRow (Str (QI (qc::VR_ARENA_ClassName (game::at (G->ar_plan_kind, i)).bits ()))) + 1.0f;
			G->at32_plan[0] = G->at32_plan[0] + t0;
			if (armed != 0.0f)
			{
				ternary = game::at (G->ar_plan_gun, i) + 2.0f;
			}
			else
			{
				ternary = 0.0f;
			}
			G->at32_plan[1] = G->at32_plan[1] + ternary;
			G->at32_plan[2] = G->at32_plan[2] + float (game::at (G->ar_plan_gun2, i) > 0.0f);
			G->at32_plan[3] = G->at32_plan[3] + game::at (G->ar_plan_armour, i);
			G->at32_plan[4] = G->at32_plan[4] + game::at (G->ar_plan_amask, i);
			G->at32_plan[5] = G->at32_plan[5] + game::at (G->ar_plan_infect, i);
			G->at32_plan[6] = G->at32_plan[6] + float (game::at (G->ar_plan_boss, i) > 0.0f);
			i = i + 1.0f;
		}
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
		t0 = E (e)->ar_slot == G->ar_wave && E (e)->health > 0.0f;
		t1 = E (e)->takedamage;
		if (t0 && t1)
		{
			if (e == G->at32_riser.ofs ())
			{
				G->at32_riser = G->world;
				qc::T_Damage (Ent (e), Ent (p), Ent (p), 100000.0f);
				qc::VR_AT_Check (float (E (e)->ar_slot == (0.0f - G->ar_wave)), qstr::the_riser_s_fall_is_the);
			}
			else
			{
				t0 = qc::VR_AT32_ClassRow (E (e)->classname) + 1.0f;
				G->at32_seen[0] = G->at32_seen[0] + t0;
				G->at32_seen[1] = G->at32_seen[1] + (E (e)->vr_ag != 0.0f ? E (e)->vr_ag_code + 2.0f : 0.0f);
				G->at32_seen[2] = G->at32_seen[2] + (E (e)->vr_ag_prop2 != G->world);
				G->at32_seen[3] = G->at32_seen[3] + E (e)->vr_ar_type;
				G->at32_seen[4] = G->at32_seen[4] + E (e)->vr_ar_mask;
				G->at32_seen[5] = G->at32_seen[5] + E (e)->vr_mg3_infected;
				G->at32_seen[6] = G->at32_seen[6] + (E (e)->ar_tier >= qk::AR_BOSS_MARK);
				if (QCPP_SEQ (E (e)->classname, qstr::monster_zombie))
				{
					t0 = G->time >= (G->ar_wave_at + 1.0f);
					t1 = G->time - G->ar_wave_at;
					bi::sprintf (qstr::a_delayed_entry_waits_in_at, t1);
					qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				float kills = G->ar_wave_kills;
				float was = E (e)->vr_mg3_infected;
				float tries = 0.0f;
				while (frame.turn ())
				{
					t0 = tries < 6.0f;
					if (QI (t0))
					{
						t1 = E (e)->health > 0.0f;
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = E (e)->vr_mg3_infected == was;
					}
					if (!(t0 && t1))
						break;
					qc::T_Damage (Ent (e), Ent (p), Ent (p), 100000.0f);
					tries = tries + 1.0f;
				}
				if (was != 0.0f)
				{
					G->at32_rose = G->at32_rose + 1.0f;
					G->at32_riser = Ent (e);
					t0 = ((E (e)->health > 0.0f) && QCPP_SEQ (E (e)->classname, qstr::monster_shambler)) &&
					     E (e)->ar_slot == G->ar_wave && (G->ar_wave_kills == kills) && !E (e)->vr_ag;
					bi::sprintf (qstr::the_infected_enforcer_rose_a_shambler,
					             E (e)->classname.bits (),
					             E (e)->health,
					             E (e)->ar_slot,
					             G->ar_wave_kills);
					qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
					qc::VR_AT_Check (float (qc::VR_ARENA_CountAlive () >= 1.0f), qstr::the_wave_waits_for_the_riser);
				}
				else
				{
					tries = 0.0f;
					while (frame.turn ())
					{
						t0 = tries < 6.0f;
						if (QI (t0))
						{
							t1 = E (e)->health > 0.0f;
						}
						if (!(t0 && t1))
							break;
						qc::T_Damage (Ent (e), Ent (p), Ent (p), 100000.0f);
						tries = tries + 1.0f;
					}
				}
			}
		}
		e = next;
	}
	t1 = G->ar_plan_left == 0.0f;
	if ((!G->at32_checked) && t1 && (qc::VR_ARENA_CountAlive () == 0.0f) && (G->ar_wave_kills == G->ar_plan_n))
	{
		G->at32_checked = 1.0f;
		G->at32_waves_done = G->at32_waves_done + 1.0f;
		i = 0.0f;
		while (frame.turn () && (i < 7.0f))
		{
			t0 = game::at (G->at32_plan, i);
			t0 = t0 == game::at (G->at32_seen, i);
			t1 = game::at (G->at32_seen, i);
			F (OFS_RETURN) = game::at (G->at32_plan, i);
			bi::sprintf (qstr::wave_g_came_as_written_field, G->ar_wave, i, t1, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			i = i + 1.0f;
		}
		t0 = G->ar_wave_kills == G->ar_plan_n;
		bi::sprintf (qstr::wave_g_g_kills_g_foes, G->ar_wave, G->ar_wave_kills, G->ar_plan_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	}
}

// vr_arena_test.qc:3570
void VR_AT33_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT33_Run);
	float t0 = (G->ar_preset_n == 1.0f) && (G->vr_ar_preset_skipped == 6.0f) && (G->vr_ar_preset_foes == 1.0f);
	bi::sprintf (qstr::the_bad_preset_still_plays_waves, G->ar_preset_n, G->vr_ar_preset_skipped, G->vr_ar_preset_foes);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ARENA_Plan (1.0f);
	t0 = (G->ar_plan_n == 1.0f) && (G->ar_plan_kind[0] == qk::AR_SP_DOG);
	bi::sprintf (qstr::only_what_it_can_make_a, G->ar_plan_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_arena_test.qc:3578
void VR_AT34_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT34_Run);
	float t0 = !bi::isarenamap (G->mapname) && (G->ar_mgr != G->world);
	bi::sprintf (qstr::s_runs_the_arena_its_name, G->mapname);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->ar_preset_n == 1.0f;
	bi::sprintf (qstr::its_preset_loaded_g_waves, G->ar_preset_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ARENA_Plan (1.0f);
	qc::VR_AT_Check (float ((G->ar_plan_n == 3.0f) && (G->ar_plan_kind[2] == qk::AR_SP_ZOMBIE)),
	                 qstr::its_first_wave_as_written);
}

// vr_arena_test.qc:3602
Ent VR_AT35_Block (glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Block);
	int b = bi::spawn ().ofs ();
	Ent (b).set (&qfields::classname, qstr::vr_at35_block);
	Ent (b).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (b).set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setorigin (Ent (b), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setsize (Ent (b), xLo, xHi);
	return Ent (b);
}

// vr_arena_test.qc:3613
void VR_AT35_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Spawn);
	float ternary;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	G->at35_m = G->self;
	bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
	glm::vec3 v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->v_angle.y + 180.0f);
	game::self ().set (&qfields::angles, v0);
	// self.weapon = at35_kind < 2 ? WID_NAILGUN : WID_AXE;
	if (G->at35_kind < 2.0f)
	{
		ternary = 6.0f;
	}
	else
	{
		ternary = 2.0f;
	}
	game::self ().set (&qfields::weapon, ternary);
	game::self ().set (&qfields::vr_mg3_infected, G->at35_row);
	qc::VR_Infect_Precache (G->at35_row);
	if (G->at35_kind == qk::VR_AM_GRUNT)
	{
		qc::monster_vr_grunt ();
	}
	else if (G->at35_kind == qk::VR_AM_ENFORCER)
	{
		qc::monster_vr_enforcer ();
	}
	else if (G->at35_kind == qk::VR_AM_KNIGHT)
	{
		qc::monster_vr_knight ();
	}
	else
	{
		qc::monster_vr_hknight ();
	}
	G->self = Ent (oself);
	G->at35_state = 1.0f;
}

// vr_arena_test.qc:3633
void VR_AT35_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Next);
	if (G->at35_m)
	{
		bi::remove (G->at35_m);
	}
	if (G->at35_b1)
	{
		bi::remove (G->at35_b1);
	}
	if (G->at35_b2)
	{
		bi::remove (G->at35_b2);
	}
	G->at35_m = G->world;
	G->at35_b1 = G->world;
	G->at35_b2 = G->world;
	G->at35_room = G->at35_room + 1.0f;
	if (G->at35_room > 2.0f)
	{
		G->at35_room = 0.0f;
		G->at35_row = G->at35_row + 1.0f;
	}
	// if(at35_row >= VR_INFECT_N) { at35_row = 1; at35_kind = at35_kind + 1; }
	if (G->at35_row >= 10.0f)
	{
		G->at35_row = 1.0f;
		G->at35_kind = G->at35_kind + 1.0f;
	}
	G->at35_state = 0.0f;
}

// vr_arena_test.qc:3647
void VR_AT35_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Begin);
	G->vr_at_until = G->time + 600.0f;
	// (no waves)
	G->ar_mgr.set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	G->at35_kind = 0.0f;
	G->at35_row = 1.0f;
	G->at35_room = 0.0f;
	G->at35_state = 0.0f;
	G->at35_m = G->world;
}

// vr_arena_test.qc:3659
void VR_AT35_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Frame);
	float t0;
	if (G->at35_kind >= qk::VR_AM_COUNT)
	{
		qc::VR_AT_End ();
		return;
	}
	if (G->at35_state == 0.0f)
	{
		qc::VR_AT35_Spawn ();
		return;
	}
	int m = G->at35_m.ofs ();
	// string what = sprintf("armed kind %g row %s room %g", at35_kind, VR_INFECT_ROWS[at35_row].name, at35_room);
	I (OFS_RETURN) = I (g::VR_INFECT_ROWS_ + game::arrayIndex (G->at35_row * 6.0f, 60));
	int what = bi::sprintf (qstr::armed_kind_g_row_s_room, G->at35_kind, F (OFS_RETURN), G->at35_room).id ();
	if (G->at35_state == 1.0f)
	{
		// (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		// (after its own start's roll for the skill)
		qc::VR_AgArmor_Give (Ent (m), 1.0f, 1023.0f);
		glm::vec3 o = E (m)->origin;
		if (G->at35_room == 1.0f)
		{
			G->at35_b1 = qc::VR_AT35_Block (o + glm::vec3 (20.0f, -400.0f, -60.0f), o + glm::vec3 (400.0f, 400.0f, 300.0f));
			G->at35_b2 = qc::VR_AT35_Block (o + glm::vec3 (-400.0f, -400.0f, -60.0f),
			                                o + glm::vec3 (-20.0f, 400.0f, 300.0f));
		}
		else if (G->at35_room == 2.0f)
		{
			G->at35_b1 = qc::VR_AT35_Block (o + glm::vec3 (-140.0f, -140.0f, -60.0f),
			                                o + glm::vec3 (140.0f, 140.0f, 300.0f));
		}
		G->at35_kills = G->killed_monsters;
		G->at35_drops = G->vr_mg3_infected_drops;
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		t0 = (E (m)->vr_ag != 0.0f) && (E (m)->vr_ar_type == 1.0f);
		bi::sprintf (qstr::s_armed_and_armoured_armed_g, what, E (m)->vr_ag, E (m)->vr_ar_type);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 100000.0f);
		float tries = 0.0f;
		while (frame.turn ())
		{
			float t1 = E (m)->vr_mg3_infected;
			if (!((tries < 6.0f) && t1))
				break;
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 100000.0f);
			tries = tries + 1.0f;
		}
		t0 = (G->vr_mg3_infected_drops == (G->at35_drops + 1.0f)) && (E (m)->vr_ag == 0.0f) &&
		     (E (m)->vr_ag_prop == G->world) && (E (m)->vr_hum_look == 0.0f);
		bi::sprintf (qstr::s_his_weapon_fell_the_armed, what, E (m)->vr_hum_look);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (E (m)->vr_ar_type == 0.0f) && (E (m)->vr_ar_mask == 0.0f);
		bi::sprintf (qstr::s_his_plates_shed, what);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->at35_room == 2.0f)
		{
			// VR_AT_Check(m.health <= 0 && killed_monsters == at35_kills + 1, sprintf("%s: no room: he doesn't rise, counted (health %g, kills +%g)", what, m.health, killed_m
			t0 = (E (m)->health <= 0.0f) && (G->killed_monsters == (G->at35_kills + 1.0f));
			bi::sprintf (qstr::s_no_room_he_doesn_t, what, E (m)->health, G->killed_monsters - G->at35_kills);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// (his body's the game's now: gibbed, it goes on its own)
			G->at35_m = Ent (QCPP_SEQ (E (m)->classname, qstr::empty) ? G->world.ofs () : G->world.ofs ());
			qc::VR_AT35_Next ();
			return;
		}
		// string want = VR_INFECT_ROWS[at35_row].classname;
		int want = I (g::VR_INFECT_ROWS_ + game::arrayIndex ((G->at35_row * 6.0f) + 1.0f, 60));
		if ((G->at35_room == 1.0f) && (QCPP_SEQ (want, qstr::monster_ogre) || QCPP_SEQ (want, qstr::monster_shambler) ||
		                               QCPP_SEQ (want, qstr::monster_shalrath)))
		{
			want = qstr::monster_zombie.id ();
		}
		// VR_AT_Check(m.classname == want && m.health > 0 && killed_monsters == at35_kills, sprintf("%s: rose as %s (%s, health %g, kills +%g)", what, want, m.classname,
		t0 = QCPP_SEQ (E (m)->classname, want) && (E (m)->health > 0.0f) && (G->killed_monsters == G->at35_kills);
		bi::sprintf (qstr::s_rose_as_s_s_health,
		             what,
		             want,
		             E (m)->classname.bits (),
		             E (m)->health,
		             G->killed_monsters - G->at35_kills);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->at35_state = 2.0f;
		G->at35_at = G->time + 0.200000003f;
		return;
	}
	if (G->time < G->at35_at)
	{
		return;
	}
	// VR_AT_Check(m.classname != "" && m.health > 0 && (m.solid == SOLID_SLIDEBOX || m.vr_knockdown) && m.takedamage && m.nextthink > time - 0.2, sprintf("%s: up and
	t0 = ((QCPP_SNE (E (m)->classname, qstr::empty) && (E (m)->health > 0.0f)) &&
	      ((E (m)->solid == qk::SOLID_SLIDEBOX) || E (m)->vr_knockdown) && E (m)->takedamage) &&
	     E (m)->nextthink > (G->time - 0.200000003f);
	bi::sprintf (qstr::s_up_and_running_a_moment,
	             what,
	             E (m)->classname.bits (),
	             E (m)->health,
	             E (m)->solid,
	             E (m)->takedamage,
	             E (m)->frame);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT35_Next ();
}

// vr_arena_test.qc:3746
float VR_AT36_Kind (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Kind);
	if (xKind == 0.0f)
	{
		return qk::AR_SP_GRUNT;
	}
	if (xKind == 1.0f)
	{
		return qk::AR_SP_KNIGHT;
	}
	if (xKind == 2.0f)
	{
		return qk::AR_SP_OGRE;
	}
	return qk::AR_SP_DOG;
}

// vr_arena_test.qc:3755
glm::vec3 VR_AT36_Floor (float xSlot)
{
	const FnFrame frame (fnum::VR_AT36_Floor);
	float ternary_77507;
	glm::vec3 ternary, v0;
	if (xSlot < 4.0f)
	{
		ternary = glm::vec3 (600.0f, 200.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3 (230.0f, 230.0f, 0.0f);
	}
	glm::vec3 v = ternary;
	if (xSlot < 4.0f)
	{
		ternary_77507 = xSlot;
	}
	else
	{
		ternary_77507 = xSlot - 4.0f;
	}
	float k = ternary_77507;
	if (k == 1.0f)
	{
		v0.x = 0.0f - v.y;
		v0.y = v.x;
		v0.z = 0.0f;
		v = v0;
		return v;
	}
	if (k == 2.0f)
	{
		v0.x = 0.0f - v.x;
		v0.y = 0.0f - v.y;
		v0.z = 0.0f;
		v = v0;
		return v;
	}
	if (k == 3.0f)
	{
		v0.x = v.y;
		v0.y = 0.0f - v.x;
		v0.z = 0.0f;
		v = v0;
	}
	return v;
}

// vr_arena_test.qc:3765
Str VR_AT36_Where (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Where);
	float ax = qbi::fabs (xAt.x);
	float ay = qbi::fabs (xAt.y);
	float along = qbi::max_ (ax, ay);
	float across = qbi::min_ (ax, ay);
	if (xAt.z > 116.0f)
	{
		return qstr::top;
	}
	if (xAt.z > 32.0f)
	{
		return qstr::stair;
	}
	if ((along < 440.0f) && (along > 200.0f) && (across < 90.0f))
	{
		return qstr::stair_foot;
	}
	if (((ax + ay) < 458.0f) || (along < 280.0f))
	{
		return qstr::dais_side;
	}
	return qstr::floor;
}

// vr_arena_test.qc:3778
void VR_AT36_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_36_needs_the_arena_on);
		qc::VR_AT_End ();
		return;
	}
	// vr_at_until = time + 2 * AT36_KINDS * AT36_SLOTS * (AT36_CAP + 1) + 60;
	G->vr_at_until = (G->time + 1664.0f) + 60.0f;
	// (no waves)
	G->ar_mgr.set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	G->at36_kind = 0.0f;
	G->at36_dir = 0.0f;
	G->at36_slot = 0.0f;
	G->at36_state = 0.0f;
	G->at36_m = G->world;
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		game::ref (G->at36_sum_level, i) = 0.0f;
		game::ref (G->at36_sum_arrive, i) = 0.0f;
		game::ref (G->at36_sum_stall, i) = 0.0f;
		game::ref (G->at36_capped, i) = 0.0f;
		game::ref (G->at36_nolevel, i) = 0.0f;
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:3800
void VR_AT36_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Spawn);
	glm::vec3 at;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	glm::vec3 floorAt = qc::VR_AT36_Floor (G->at36_slot);
	if (G->at36_dir == 0.0f)
	{
		bi::setorigin (Ent (p), glm::vec3 (0.0f, 0.0f, 137.0f));
		at = floorAt + glm::vec3 (0.0f, 0.0f, 25.0f);
	}
	else
	{
		bi::setorigin (Ent (p), floorAt + glm::vec3 (0.0f, 0.0f, 25.0f));
		at = qbi::normalize (floorAt) * -130.0f;
		at.z = 121.0f;
	}
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (as test 41)
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	float kind = qc::VR_AT36_Kind (G->at36_kind);
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	G->at36_m = G->self;
	int t90 = qc::VR_ARENA_ClassName (kind).id ();
	game::self ().set (&qfields::classname, game::Str (t90));
	bi::setorigin (G->self, at);
	glm::vec3 v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (E (p)->origin - at);
	game::self ().set (&qfields::angles, v0);
	if (qc::VR_ARENA_ArmsHumanoid (kind) != 0.0f)
	{
		game::self ().set (&qfields::weapon, qk::AR_FIST);
		game::self ().set (&qfields::weapon2, 0.0f);
	}
	G->vr_ar_hold_roll = 1.0f;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::VR_ARENA_CallSpawn (kind);
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	G->vr_ar_hold_roll = 0.0f;
	G->self = Ent (oself);
	G->at36_state = 1.0f;
}

// vr_arena_test.qc:3835
void VR_AT36_Close (float xArrived)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Close);
	int ternary_77508;
	int m = G->at36_m.ofs ();
	float idx = (G->at36_kind * 2.0f) + G->at36_dir;
	float took = xArrived != 0.0f ? G->time - G->at36_t0 : qk::AT36_CAP;
	float lev = G->at36_level >= 0.0f ? G->at36_level : qk::AT36_CAP;
	float t0 = game::at (G->at36_sum_level, idx) + lev;
	game::ref (G->at36_sum_level, idx) = t0;
	t0 = game::at (G->at36_sum_arrive, idx) + took;
	game::ref (G->at36_sum_arrive, idx) = t0;
	F (OFS_RETURN) = game::at (G->at36_sum_stall, idx);
	game::ref (G->at36_sum_stall, idx) = F (OFS_RETURN) + G->at36_stall;
	if (!QI (xArrived))
	{
		t0 = game::at (G->at36_capped, idx) + 1.0f;
		game::ref (G->at36_capped, idx) = t0;
	}
	if (G->at36_level < 0.0f)
	{
		t0 = game::at (G->at36_nolevel, idx) + 1.0f;
		game::ref (G->at36_nolevel, idx) = t0;
	}
	int ternary_77506 = G->at36_dir != 0.0f ? qstr::down.id () : qstr::up.id ();
	bi::dprint (bi::sprintf (qstr::arenapath_s_s_slot_g_size,
	                         E (m)->classname.bits (),
	                         ternary_77506,
	                         G->at36_slot,
	                         E (m)->maxs.x,
	                         lev,
	                         took,
	                         xArrived != 0.0f ? qstr::empty.id () : qstr::capped.id ()));
	if (G->at36_stall > 0.0f)
	{
		t0 = qc::VR_AT36_Where (G->at36_stallat).bits ();
		ternary_77508 = QI (t0);
	}
	else
	{
		ternary_77508 = qstr::dash.id ();
	}
	bi::dprint (bi::sprintf (qstr::stall_1f_last_at_v_s, G->at36_stall, G->at36_stallat, ternary_77508, E (m)->origin));
	bi::remove (Ent (m));
	G->at36_m = G->world;
	G->at36_state = 0.0f;
	G->at36_slot = G->at36_slot + 1.0f;
	if (G->at36_slot >= qk::AT36_SLOTS)
	{
		G->at36_slot = 0.0f;
		G->at36_dir = G->at36_dir + 1.0f;
		if (G->at36_dir >= 2.0f)
		{
			G->at36_dir = 0.0f;
			G->at36_kind = G->at36_kind + 1.0f;
		}
	}
}

// vr_arena_test.qc:3866
void VR_AT36_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Frame);
	if (G->at36_kind >= qk::AT36_KINDS)
	{
		float n = qk::AT36_SLOTS;
		float i = 0.0f;
		while (frame.turn () && (i < 8.0f))
		{
			int name = qc::VR_ARENA_ClassName (qc::VR_AT36_Kind (qbi::floor (i / 2.0f))).id ();
			int way = (float)((int)i & (int)1.0f) != 0.0f ? qstr::down.id () : qstr::up.id ();
			float t0 = game::at (G->at36_sum_level, i) / n;
			float t1 = game::at (G->at36_sum_arrive, i) / n;
			float t2 = game::at (G->at36_sum_stall, i) / n;
			float t90 = game::at (G->at36_capped, i);
			bi::dprint (bi::sprintf (qstr::arenapath_sum_s_s_level_1f, name, way, t0, t1, t2, t90, n));
			t0 = game::at (G->at36_nolevel, i) == 0.0f;
			F (OFS_RETURN) = game::at (G->at36_nolevel, i);
			bi::sprintf (qstr::s_s_all_reached_his_level, name, way, qk::AT36_CAP, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = game::at (G->at36_capped, i) == 0.0f;
			F (OFS_RETURN) = game::at (G->at36_capped, i);
			bi::sprintf (qstr::s_s_all_got_to_him, name, way, qk::AT36_CAP, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			i = i + 1.0f;
		}
		qc::VR_AT_End ();
		return;
	}
	if (G->at36_state == 0.0f)
	{
		// (the player not in yet: the map's first frames)
		if (bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ())
		{
			return;
		}
		qc::VR_AT36_Spawn ();
		return;
	}
	int m = G->at36_m.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (G->at36_state == 1.0f)
	{
		// (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		Ent (m).set (&qfields::enemy, Ent (p));
		Ent (m).set (&qfields::think, game::Fn (fnum::FoundTarget));
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		G->at36_t0 = G->time;
		G->at36_level = -1.0f;
		G->at36_stall = 0.0f;
		G->at36_stallat = glm::vec3 (0.0f, 0.0f, 0.0f);
		G->at36_sample = G->time + 0.5f;
		G->at36_was = E (m)->origin;
		G->at36_state = 2.0f;
		return;
	}
	float onLevel = qbi::fabs ((E (m)->origin.z + E (m)->mins.z) - (E (p)->origin.z + E (p)->mins.z)) <= qk::AT36_LEVEL;
	if (onLevel && (G->at36_level < 0.0f))
	{
		G->at36_level = G->time - G->at36_t0;
	}
	glm::vec3 d = E (m)->origin - E (p)->origin;
	d.z = 0.0f;
	if (onLevel && (qbi::vlen (d) < qk::AT36_REACH))
	{
		qc::VR_AT36_Close (1.0f);
		return;
	}
	if ((G->time - G->at36_t0) >= qk::AT36_CAP)
	{
		qc::VR_AT36_Close (0.0f);
		return;
	}
	if (G->time >= G->at36_sample)
	{
		glm::vec3 moved = E (m)->origin - G->at36_was;
		moved.z = 0.0f;
		if (qbi::vlen (moved) < 8.0f)
		{
			G->at36_stall = G->at36_stall + 0.5f;
			G->at36_stallat = E (m)->origin;
		}
		G->at36_was = E (m)->origin;
		G->at36_sample = G->time + 0.5f;
	}
}

// vr_arena_test.qc:3959
float VR_AT41_Kind (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Kind);
	if (xKind == 0.0f)
	{
		return qk::AR_SP_GRUNT;
	}
	if (xKind == 1.0f)
	{
		return qk::AR_SP_ENFORCER;
	}
	if (xKind == 2.0f)
	{
		return qk::AR_SP_KNIGHT;
	}
	if (xKind == 3.0f)
	{
		return qk::AR_SP_OGRE;
	}
	return qk::AR_SP_DOG;
}

// vr_arena_test.qc:3969
glm::vec3 VR_AT41_Turn (glm::vec3 xAt, float xTower)
{
	QCPP_ENTERF (21498);
	float t1, t2, t3;
	float k = xTower - (4.0f * qbi::floor (xTower / 4.0f));
	if (k == 1.0f)
	{
		t1 = 0.0f - xAt.y;
		t2 = xAt.x;
		t3 = xAt.z;
		I (OFS_RETURN + 0) = QI (t1);
		I (OFS_RETURN + 1) = QI (t2);
		I (OFS_RETURN + 2) = QI (t3);
		QCPP_LEAVE ();
		return QV (OFS_RETURN);
	}
	if (k == 2.0f)
	{
		t1 = 0.0f - xAt.x;
		t2 = 0.0f - xAt.y;
		t3 = xAt.z;
		I (OFS_RETURN + 0) = QI (t1);
		I (OFS_RETURN + 1) = QI (t2);
		I (OFS_RETURN + 2) = QI (t3);
		QCPP_LEAVE ();
		return QV (OFS_RETURN);
	}
	if (k == 3.0f)
	{
		t1 = xAt.y;
		t2 = 0.0f - xAt.x;
		t3 = xAt.z;
		I (OFS_RETURN + 0) = QI (t1);
		I (OFS_RETURN + 1) = QI (t2);
		I (OFS_RETURN + 2) = QI (t3);
		QCPP_LEAVE ();
		return QV (OFS_RETURN);
	}
	return QRET (xAt);
}

// vr_arena_test.qc:3977
glm::vec3 VR_AT41_Top (float xTower)
{
	const FnFrame frame (fnum::VR_AT41_Top);
	// vector(float xTower) VR_AT41_Top = { return VR_AT41_Turn('402 402 281', xTower); }
	return qc::VR_AT41_Turn (glm::vec3 (402.0f, 402.0f, 281.0f), xTower);
}

// vr_arena_test.qc:3978
glm::vec3 VR_AT41_Floor (float xTower)
{
	const FnFrame frame (fnum::VR_AT41_Floor);
	// vector(float xTower) VR_AT41_Floor = { return VR_AT41_Turn('620 260 25', xTower); } // (the NE tower's: past its east face)
	return qc::VR_AT41_Turn (glm::vec3 (620.0f, 260.0f, 25.0f), xTower);
}

// vr_arena_test.qc:3983
float VR_AT41_SkipKinds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_SkipKinds);
	float mask = qbi::cvar_hget (G->cvarh_vr_nav_test_kinds);
	while (frame.turn ())
	{
		float t1 = G->at41_kind < qk::AT41_KINDS;
		bool t0 = (mask > 0.0f) && t1;
		if (t0)
		{
			t1 = !((float)((int)mask & (int)bi::pow (2.0f, G->at41_kind)));
		}
		if (!(t0 && t1))
			break;
		G->at41_kind = G->at41_kind + 1.0f;
	}
	return G->at41_kind;
}

// vr_arena_test.qc:3990
void VR_AT41_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_41_needs_the_arena_on);
		qc::VR_AT_End ();
		return;
	}
	// vr_at_until = time + AT41_KINDS * AT41_DIRS * AT41_TOWERS * (AT41_CAP + 1) + 60;
	G->vr_at_until = (G->time + 2460.0f) + 60.0f;
	// (no waves)
	G->ar_mgr.set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	G->at41_kind = 0.0f;
	qc::VR_AT41_SkipKinds ();
	G->at41_dir = 0.0f;
	G->at41_tower = 0.0f;
	G->at41_state = 0.0f;
	G->at41_m = G->world;
	float i = 0.0f;
	while (frame.turn () && (i < 15.0f))
	{
		game::ref (G->at41_sum_level, i) = 0.0f;
		game::ref (G->at41_sum_arrive, i) = 0.0f;
		game::ref (G->at41_sum_stall, i) = 0.0f;
		game::ref (G->at41_capped, i) = 0.0f;
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:4012
void VR_AT41_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Spawn);
	glm::vec3 at;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (G->at41_dir == 0.0f)
	{
		bi::setorigin (Ent (p), qc::VR_AT41_Top (G->at41_tower));
		at = qc::VR_AT41_Floor (G->at41_tower);
	}
	else if (G->at41_dir == 1.0f)
	{
		bi::setorigin (Ent (p), qc::VR_AT41_Floor (G->at41_tower));
		at = qc::VR_AT41_Top (G->at41_tower);
	}
	else
	{
		bi::setorigin (Ent (p), qc::VR_AT41_Top (G->at41_tower + 1.0f));
		at = qc::VR_AT41_Top (G->at41_tower);
	}
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (a `god` typed with the map's load can come before the player: shot dead, the test stood)
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	float kind = qc::VR_AT41_Kind (G->at41_kind);
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	G->at41_m = G->self;
	int t90 = qc::VR_ARENA_ClassName (kind).id ();
	game::self ().set (&qfields::classname, game::Str (t90));
	bi::setorigin (G->self, at);
	glm::vec3 v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (E (p)->origin - at);
	game::self ().set (&qfields::angles, v0);
	if (kind == qk::AR_SP_GRUNT)
	{
		game::self ().set (&qfields::weapon, WID_SHOTGUN);
		game::self ().set (&qfields::weapon2, 0.0f);
	}
	else if (kind == qk::AR_SP_ENFORCER)
	{
		game::self ().set (&qfields::weapon, WID_ENFRIFLE);
		game::self ().set (&qfields::weapon2, 0.0f);
	}
	G->vr_ar_hold_roll = 1.0f;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::VR_ARENA_CallSpawn (kind);
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	G->vr_ar_hold_roll = 0.0f;
	G->self = Ent (oself);
	G->at41_state = 1.0f;
}

// vr_arena_test.qc:4039
void VR_AT41_Close (float xArrived)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Close);
	int m = G->at41_m.ofs ();
	float idx = (G->at41_kind * 3.0f) + G->at41_dir;
	float took = xArrived != 0.0f ? G->time - G->at41_t0 : qk::AT41_CAP;
	float lev = G->at41_level >= 0.0f ? G->at41_level : qk::AT41_CAP;
	float t0 = game::at (G->at41_sum_level, idx) + lev;
	game::ref (G->at41_sum_level, idx) = t0;
	t0 = game::at (G->at41_sum_arrive, idx) + took;
	game::ref (G->at41_sum_arrive, idx) = t0;
	F (OFS_RETURN) = game::at (G->at41_sum_stall, idx);
	game::ref (G->at41_sum_stall, idx) = F (OFS_RETURN) + G->at41_stall;
	if (!QI (xArrived))
	{
		t0 = game::at (G->at41_capped, idx) + 1.0f;
		game::ref (G->at41_capped, idx) = t0;
	}
	int way = G->at41_dir == 0.0f ? qstr::up.id () : (G->at41_dir == 1.0f ? qstr::down.id () : qstr::across.id ());
	bi::dprint (bi::sprintf (qstr::towerpath_s_s_tower_g_size,
	                         E (m)->classname.bits (),
	                         way,
	                         G->at41_tower,
	                         E (m)->maxs.x,
	                         lev,
	                         took,
	                         xArrived != 0.0f ? qstr::empty.id () : qstr::capped.id ()));
	bi::dprint (bi::sprintf (qstr::stall_1f_last_at_v_ended, G->at41_stall, G->at41_stallat, E (m)->origin));
	bi::remove (Ent (m));
	G->at41_m = G->world;
	G->at41_state = 0.0f;
	G->at41_tower = G->at41_tower + 1.0f;
	if (G->at41_tower >= qk::AT41_TOWERS)
	{
		G->at41_tower = 0.0f;
		G->at41_dir = G->at41_dir + 1.0f;
		if (G->at41_dir >= qk::AT41_DIRS)
		{
			G->at41_dir = 0.0f;
			G->at41_kind = G->at41_kind + 1.0f;
			qc::VR_AT41_SkipKinds ();
		}
	}
}

// vr_arena_test.qc:4070
void VR_AT41_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Frame);
	float t0;
	if (G->at41_kind >= qk::AT41_KINDS)
	{
		float n = qk::AT41_TOWERS;
		float capped = 0.0f;
		float i = 0.0f;
		while (frame.turn () && (i < 15.0f))
		{
			int name = qc::VR_ARENA_ClassName (qc::VR_AT41_Kind (qbi::floor (i / 3.0f))).id ();
			float dir = i - (3.0f * qbi::floor (i / 3.0f));
			int way = dir == 0.0f ? qstr::up.id () : (dir == 1.0f ? qstr::down.id () : qstr::across.id ());
			capped = capped + game::at (G->at41_capped, i);
			t0 = game::at (G->at41_sum_level, i) / n;
			float t1 = game::at (G->at41_sum_arrive, i) / n;
			float t2 = game::at (G->at41_sum_stall, i) / n;
			float t90 = game::at (G->at41_capped, i);
			bi::dprint (bi::sprintf (qstr::towerpath_sum_s_s_level_1f, name, way, t0, t1, t2, t90, n));
			t0 = game::at (G->at41_capped, i) == 0.0f;
			F (OFS_RETURN) = game::at (G->at41_capped, i);
			bi::sprintf (qstr::s_s_all_got_to_him, name, way, qk::AT41_CAP, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			i = i + 1.0f;
		}
		// dprint(sprintf("towerpath: capped %g of %g\n", capped, AT41_KINDS * AT41_DIRS * AT41_TOWERS));
		bi::dprint (bi::sprintf (qstr::towerpath_capped_g_of_g_nl, capped, 60.0f));
		qc::VR_AT_End ();
		return;
	}
	if (G->at41_state == 0.0f)
	{
		// (the player not in yet: the map's first frames)
		if (bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ())
		{
			return;
		}
		qc::VR_AT41_Spawn ();
		return;
	}
	int m = G->at41_m.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (G->at41_state == 1.0f)
	{
		// (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		Ent (m).set (&qfields::enemy, Ent (p));
		Ent (m).set (&qfields::think, game::Fn (fnum::FoundTarget));
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		G->at41_t0 = G->time;
		G->at41_level = -1.0f;
		G->at41_stall = 0.0f;
		G->at41_stallat = glm::vec3 (0.0f, 0.0f, 0.0f);
		G->at41_sample = G->time + 0.5f;
		G->at41_was = E (m)->origin;
		G->at41_state = 2.0f;
		return;
	}
	float onLevel = qbi::fabs ((E (m)->origin.z + E (m)->mins.z) - (E (p)->origin.z + E (p)->mins.z)) <= qk::AT41_LEVEL;
	if (onLevel && (G->at41_level < 0.0f))
	{
		G->at41_level = G->time - G->at41_t0;
	}
	glm::vec3 d = E (m)->origin - E (p)->origin;
	d.z = 0.0f;
	t0 = E (m)->vr_ag;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_WP_CarriesRanged (Ent (m));
	}
	float reach = t0 && F (OFS_RETURN) ? 400.0f : 120.0f;
	if (onLevel && (qbi::vlen (d) < reach))
	{
		qc::VR_AT41_Close (1.0f);
		return;
	}
	if ((G->time - G->at41_t0) >= qk::AT41_CAP)
	{
		qc::VR_AT41_Close (0.0f);
		return;
	}
	if (G->time >= G->at41_sample)
	{
		glm::vec3 moved = E (m)->origin - G->at41_was;
		moved.z = 0.0f;
		if (qbi::vlen (moved) < 8.0f)
		{
			G->at41_stall = G->at41_stall + 0.5f;
			G->at41_stallat = E (m)->origin;
		}
		G->at41_was = E (m)->origin;
		G->at41_sample = G->time + 0.5f;
	}
}

// vr_arena_test.qc:4165
void VR_AT43_Crate (glm::vec3 xAt, float xLarge, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Crate);
	float ternary;
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	if (xLarge != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	game::self ().set (&qfields::spawnflags, ternary);
	bi::setorigin (G->self, xAt);
	qc::vr_crate ();
	if (QCPP_SEQ (E (G->self)->classname, qstr::vr_crate) && (xUp > 0.0f))
	{
		bi::setorigin (G->self, E (G->self)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (xUp + 0.100000001f)));
	}
	G->self = Ent (oself);
}

// vr_arena_test.qc:4177
void VR_AT43_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Clear);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int n = bi::nextent (Ent (e)).ofs ();
		if (QCPP_SEQ (E (e)->classname, qstr::vr_crate))
		{
			bi::remove (Ent (e));
		}
		e = n;
	}
}

// vr_arena_test.qc:4189
void VR_AT43_Pile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Pile);
	glm::vec3 v0;
	float i = 0.0f;
	while (frame.turn () && (i < 4.0f))
	{
		v0.x = 212.0f;
		v0.y = -60.0f + (40.0f * i);
		v0.z = 100.0f;
		qc::VR_AT43_Crate (v0, 1.0f, 0.0f);
		i = i + 1.0f;
	}
	i = 0.0f;
	while (frame.turn () && (i < 3.0f))
	{
		v0.x = 212.0f;
		v0.y = -40.0f + (40.0f * i);
		v0.z = 100.0f;
		qc::VR_AT43_Crate (v0, 1.0f, 48.0f);
		i = i + 1.0f;
	}
}

// vr_arena_test.qc:4196
void VR_AT43_Props ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Props);
	glm::vec3 v0;
	if (G->at43_phase == 0.0f)
	{
		// (the arena's own crates: vr_crates' layout)
		qc::VR_AT43_Clear ();
	}
	else if (G->at43_phase == 1.0f)
	{
		qc::VR_AT43_Pile ();
	}
	else if ((G->at43_phase >= 2.0f) && (G->at43_phase <= 4.0f))
	{
		qc::VR_AT43_Clear ();
		if (G->at43_phase == 4.0f)
		{
			int oself = G->self.ofs ();
			G->self = Ent (bi::spawn ().ofs ());
			bi::setorigin (G->self, qk::AT43_BARREL);
			qc::vr_barrel (game::self ());
			G->self = Ent (oself);
		}
	}
	else if (G->at43_phase == 5.0f)
	{
		qc::VR_AT43_Clear ();
		G->at43_batches0 = bi::navobstacles (2.0f);
		float i = 0.0f;
		while (frame.turn () && (i < 5.0f))
		{
			float j = 0.0f;
			while (frame.turn () && (j < 12.0f))
			{
				v0.x = -740.0f + (48.0f * i);
				v0.y = -264.0f + (48.0f * j);
				v0.z = 20.0f;
				qc::VR_AT43_Crate (v0, 0.0f, 0.0f);
				j = j + 1.0f;
			}
			i = i + 1.0f;
		}
	}
	G->at43_wait0 = G->time;
	G->at43_state = 1.0f;
}

// vr_arena_test.qc:4234
float VR_AT43_Marks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Marks);
	if (G->at43_phase == 1.0f)
	{
		return 7.0f;
	}
	if (G->at43_phase == 4.0f)
	{
		return 1.0f;
	}
	if (G->at43_phase == 5.0f)
	{
		return 60.0f;
	}
	return 0.0f;
}

// vr_arena_test.qc:4242
void VR_AT43_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Spawn);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	bi::setorigin (Ent (p), glm::vec3 (0.0f, 0.0f, 137.0f));
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (as test 41)
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	G->at43_m = G->self;
	int t90 = qc::VR_ARENA_ClassName (qk::AR_SP_KNIGHT).id ();
	game::self ().set (&qfields::classname, game::Str (t90));
	bi::setorigin (G->self, qk::AT43_KNIGHT);
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 180.0f, 0.0f));
	G->vr_ar_hold_roll = 1.0f;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::VR_ARENA_CallSpawn (qk::AR_SP_KNIGHT);
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	G->vr_ar_hold_roll = 0.0f;
	G->self = Ent (oself);
	G->at43_state = 2.0f;
}

// vr_arena_test.qc:4263
void VR_AT43_Close (float xArrived)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Close);
	int name = G->at43_phase == 0.0f
	               ? qstr::open.id ()
	               : (G->at43_phase == 1.0f
	                      ? qstr::blocked.id ()
	                      : (G->at43_phase == 2.0f ? qstr::cleared.id ()
	                                               : (G->at43_phase == 3.0f ? qstr::late.id () : qstr::barrel.id ())));
	float took = G->time - G->at43_t0;
	bi::dprint (bi::sprintf (qstr::navprops_s_s_1f_s_east,
	                         name,
	                         xArrived != 0.0f ? qstr::there_in.id () : qstr::capped_at.id (),
	                         took,
	                         G->at43_east,
	                         G->at43_near,
	                         G->at43_stall,
	                         E (G->at43_m)->origin));
	bi::sprintf (qstr::s_the_knight_reached_him_inside, name, qk::AT43_CAP);
	qc::VR_AT_Check (xArrived, Str (QI (F (OFS_RETURN))));
	if ((G->at43_phase == 0.0f) || (G->at43_phase == 2.0f))
	{
		bi::sprintf (qstr::s_it_came_up_the_east, name);
		qc::VR_AT_Check (G->at43_east, Str (QI (F (OFS_RETURN))));
	}
	if (G->at43_phase == 1.0f)
	{
		qc::VR_AT_Check (float (!G->at43_east), qstr::blocked_it_kept_off_the_east);
	}
	if (G->at43_phase == 3.0f)
	{
		qc::VR_AT_Check (float (!G->at43_east), qstr::late_on_its_way_when_the);
	}
	if (G->at43_phase == 4.0f)
	{
		float t0 = G->at43_near >= 25.0f;
		bi::sprintf (qstr::barrel_it_went_round_the_barrel, G->at43_near);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->at43_stall <= 1.0f;
		bi::sprintf (qstr::barrel_no_stall_1f_s, G->at43_stall);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	bi::remove (G->at43_m);
	G->at43_m = G->world;
	G->at43_phase = G->at43_phase + 1.0f;
	G->at43_state = 0.0f;
}

// vr_arena_test.qc:4285
void VR_AT43_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_43_needs_the_arena_on);
		qc::VR_AT_End ();
		return;
	}
	// vr_at_until = time + 5 * (AT43_CAP + AT43_SETTLE + 1) + 2 * AT43_SETTLE + AT43_QUIET / 72 + 30;
	G->vr_at_until = (((G->time + 255.0f) + 40.0f) + 5.0f) + 30.0f;
	// (no waves)
	G->ar_mgr.set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	G->at43_phase = 0.0f;
	G->at43_state = 0.0f;
	G->at43_m = G->world;
}

// vr_arena_test.qc:4296
void VR_AT43_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Frame);
	float t0;
	if (G->at43_phase >= 6.0f)
	{
		qc::VR_AT43_Clear ();
		qc::VR_AT_End ();
		return;
	}
	if (G->at43_state == 0.0f)
	{
		qc::VR_AT43_Props ();
		return;
	}
	if (G->at43_state == 1.0f)
	{
		float marks = bi::navobstacles (1.0f);
		float left = bi::navobstacles (0.0f);
		// (exactly its own: the last phase's gone)
		if ((left > 0.0f) || (marks != qc::VR_AT43_Marks ()))
		{
			if ((G->time - G->at43_wait0) > qk::AT43_SETTLE)
			{
				bi::sprintf (qstr::phase_g_the_mesh_never_settled, G->at43_phase, marks, left);
				qc::VR_AT_Check (0.0f, Str (QI (F (OFS_RETURN))));
				G->at43_phase = 6.0f;
			}
			return;
		}
		bi::dprint (bi::sprintf (qstr::navprops_phase_g_g_props_blocking, G->at43_phase, marks, G->time - G->at43_wait0));
		if (G->at43_phase == 5.0f)
		{
			bi::navobstacles (2.0f);
			float batches = F (OFS_RETURN) - G->at43_batches0;
			t0 = bi::navobstacles (4.0f);
			float t1 = bi::navobstacles (5.0f);
			float t2 = bi::navobstacles (6.0f);
			bi::dprint (
			    bi::sprintf (qstr::navprops_room_g_crates_blocking_in, marks, batches, t0, t1, t2, bi::navobstacles (3.0f)));
			t0 = bi::navobstacles (6.0f) < 2.0f;
			bi::navobstacles (6.0f);
			bi::sprintf (qstr::room_the_main_thread_s_part, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			G->at43_batches0 = bi::navobstacles (2.0f);
			G->at43_quiet = qk::AT43_QUIET;
			G->at43_state = 4.0f;
			return;
		}
		// (the player not in yet)
		if (bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ())
		{
			return;
		}
		qc::VR_AT43_Spawn ();
		return;
	}
	if (G->at43_state == 4.0f)
	{
		bi::navobstacles (2.0f);
		float extra = F (OFS_RETURN) - G->at43_batches0;
		G->at43_quiet = G->at43_quiet - 1.0f;
		if ((G->at43_quiet > 0.0f) && (extra == 0.0f))
		{
			return;
		}
		t0 = extra == 0.0f;
		bi::sprintf (qstr::room_no_rebuild_while_the_crates, extra);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::dprint (bi::sprintf (qstr::navprops_room_g_rebuilds_in_the, extra));
		G->at43_phase = 6.0f;
		return;
	}
	int m = G->at43_m.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (G->at43_state == 2.0f)
	{
		// (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		Ent (m).set (&qfields::enemy, Ent (p));
		Ent (m).set (&qfields::think, game::Fn (fnum::FoundTarget));
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		G->at43_t0 = G->time;
		G->at43_east = 0.0f;
		G->at43_near = 99999.0f;
		G->at43_stall = 0.0f;
		G->at43_sample = G->time + 0.5f;
		G->at43_was = E (m)->origin;
		G->at43_state = 3.0f;
		// (late: the pile comes while it is on its way)
		if (G->at43_phase == 3.0f)
		{
			qc::VR_AT43_Pile ();
		}
		return;
	}
	float feet = E (m)->origin.z + E (m)->mins.z;
	if (((E (m)->origin.x > 228.0f) && (E (m)->origin.x < 390.0f)) && qbi::fabs (E (m)->origin.y) < 60.0f && (feet > 6.0f))
	{
		G->at43_east = 1.0f;
	}
	glm::vec3 b = E (m)->origin - qk::AT43_BARREL;
	b.z = 0.0f;
	G->at43_near = qbi::min_ (G->at43_near, qbi::vlen (b));
	float onLevel = qbi::fabs (feet - (E (p)->origin.z + E (p)->mins.z)) <= 20.0f;
	glm::vec3 d = E (m)->origin - E (p)->origin;
	d.z = 0.0f;
	t0 = E (m)->vr_ag;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_WP_CarriesRanged (Ent (m));
	}
	float reach = t0 && F (OFS_RETURN) ? 400.0f : 120.0f;
	if (onLevel && (qbi::vlen (d) < reach))
	{
		qc::VR_AT43_Close (1.0f);
		return;
	}
	if ((G->time - G->at43_t0) >= qk::AT43_CAP)
	{
		qc::VR_AT43_Close (0.0f);
		return;
	}
	if (G->time >= G->at43_sample)
	{
		glm::vec3 moved = E (m)->origin - G->at43_was;
		moved.z = 0.0f;
		if (qbi::vlen (moved) < 8.0f)
		{
			G->at43_stall = G->at43_stall + 0.5f;
		}
		G->at43_was = E (m)->origin;
		G->at43_sample = G->time + 0.5f;
	}
}

// vr_arena_test.qc:4385
float VR_Infect_TestOne (Ent e, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_TestOne);
	if (E (e)->vr_mg3_infected != xRow)
	{
		return 0.0f;
	}
	// string want = VR_INFECT_ROWS[xRow].classname;
	int want = I (g::VR_INFECT_ROWS_ + game::arrayIndex ((xRow * 6.0f) + 1.0f, 60));
	// (its own start's think hasn't come: this is its one frame)
	e.set (&qfields::takedamage, qk::DAMAGE_AIM);
	float tries = 0.0f;
	while (frame.turn ())
	{
		float t1 = E (e)->vr_mg3_infected;
		if (!((tries < 6.0f) && t1))
			break;
		qc::T_Damage (e, G->world, G->world, 100000.0f);
		tries = tries + 1.0f;
	}
	float ok = QCPP_SEQ (E (e)->classname, want) && E (e)->health > 0.0f;
	if (!QI (ok))
	{
		bi::dprint (bi::sprintf (qstr::infect_test_row_g_s_health, xRow, E (e)->classname.bits (), E (e)->health));
	}
	bi::remove (e);
	return ok;
}

// vr_arena_test.qc:4419
void VR_AT37_Hold (Ent p, float ssg, float rev, float ng, float sng)
{
	const FnFrame frame (fnum::VR_AT37_Hold);
	if (ssg != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, WID_SUPER_SHOTGUN);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, WID_SUPER_SHOTGUN);
	}
	if (rev != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, WID_REVOLVER);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, WID_REVOLVER);
	}
	if (ng != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, WID_NAILGUN);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, WID_NAILGUN);
		// if(sng) { VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_NAILGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_SUPER_NAILGUN); }
	}
	if (sng != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, 7.0f);
		return;
	}
	// if(sng) { VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_NAILGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_SUPER_NAILGUN); }
	qc::VR_WeaponUtil_EntDelWeapon (p, 7.0f);
}

// vr_arena_test.qc:4428
void VR_AT37_Row (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Row);
	float mode = qk::QVR_AMMOBOXDROPS_WHENELIGIBLE;
	// string cls = ITEM_NAME_SPIKES;
	int cls_ = G->ITEM_NAME_SPIKES_;
	G->at37_exp_np = 0.0f;
	G->at37_exp_rv = 0.0f;
	if (G->at37_row == 0.0f)
	{
		G->at37_name = qstr::nail_box_no_nail_weapon;
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_np = 0.0540000014f;
	}
	if (G->at37_row == 1.0f)
	{
		G->at37_name = qstr::nail_box_nailgun;
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 1.0f, 0.0f);
		G->at37_exp_np = 0.0324000008f;
	}
	if (G->at37_row == 2.0f)
	{
		G->at37_name = qstr::nail_box_nailgun_and_super_nailgun;
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 1.0f, 1.0f);
		G->at37_exp_np = 0.0162000004f;
	}
	// if(at37_row == 3) { at37_name = "shell box, no super shotgun, no revolver"; cls = ITEM_NAME_SHELLS; VR_AT37_Hold(p, 0, 0, 0, 0); }
	if (G->at37_row == 3.0f)
	{
		G->at37_name = qstr::shell_box_no_super_shotgun_no;
		cls_ = G->ITEM_NAME_SHELLS_;
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	// if(at37_row == 4) { at37_name = "shell box, super shotgun"; cls = ITEM_NAME_SHELLS; VR_AT37_Hold(p, 1, 0, 0, 0); at37_exp_rv = 0.036; }
	if (G->at37_row == 4.0f)
	{
		G->at37_name = qstr::shell_box_super_shotgun;
		cls_ = G->ITEM_NAME_SHELLS_;
		qc::VR_AT37_Hold (p, 1.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_rv = 0.0359999985f;
	}
	// if(at37_row == 5) { at37_name = "shell box, a revolver only"; cls = ITEM_NAME_SHELLS; VR_AT37_Hold(p, 0, 1, 0, 0); at37_exp_rv = 0.036; }
	if (G->at37_row == 5.0f)
	{
		G->at37_name = qstr::shell_box_a_revolver_only;
		cls_ = G->ITEM_NAME_SHELLS_;
		qc::VR_AT37_Hold (p, 0.0f, 1.0f, 0.0f, 0.0f);
		G->at37_exp_rv = 0.0359999985f;
	}
	if (G->at37_row == 6.0f)
	{
		G->at37_name = qstr::nail_box_drops_disabled;
		mode = qk::QVR_AMMOBOXDROPS_DISABLE;
		qc::VR_AT37_Hold (p, 1.0f, 1.0f, 0.0f, 0.0f);
	}
	// if(at37_row == 7) { at37_name = "shell box, always, nothing held"; cls = ITEM_NAME_SHELLS; mode = QVR_AMMOBOXDROPS_ALWAYS; VR_AT37_Hold(p, 0, 0, 0, 0); at37_exp
	if (G->at37_row == 7.0f)
	{
		G->at37_name = qstr::shell_box_always_nothing_held;
		cls_ = G->ITEM_NAME_SHELLS_;
		mode = qk::QVR_AMMOBOXDROPS_ALWAYS;
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_rv = 0.0359999985f;
	}
	bi::cvar_set (qstr::vr_ammobox_drops, Str (QI (bi::ftos (mode).bits ())));
	G->at37_done = 0.0f;
	G->at37_np = 0.0f;
	G->at37_rv = 0.0f;
	G->at37_box.set (&qfields::classname, game::Str (cls_));
}

// vr_arena_test.qc:4470
Str VR_AT38_Board ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Board);
	int e = bi::find (G->world, fld::classname, qstr::info_arena_banner).ofs ();
	if (!e)
	{
		return qstr::no_board;
	}
	int text = bi::worldtext_hgettext (E (e)->ar_banner_h).id ();
	int o = bi::find (Ent (e), fld::classname, qstr::info_arena_banner).ofs ();
	while (frame.turn () && o)
	{
		if (QCPP_SNE (bi::worldtext_hgettext (E (o)->ar_banner_h).id (), text))
		{
			return qstr::boards_differ;
		}
		o = bi::find (Ent (o), fld::classname, qstr::info_arena_banner).ofs ();
	}
	return Str (text);
}

// vr_arena_test.qc:4485
Str VR_AT38_Text (float xWave, float xBoss, float xShow, float xValue, float xSecs, float xScore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Text);
	return bi::sprintf (qstr::arena_0f_0f_0f_0f_0f, xWave, xBoss, xShow, xValue, G->ar_plan_n, xSecs, xScore);
}

// vr_arena_test.qc:4491
Str VR_AT38_Fight (float xBoss, float xWave, float xLeft, float xSecs, float xScore)
{
	const FnFrame frame (fnum::VR_AT38_Fight);
	// return VR_AT38_Text(xWave, xBoss, AR_BANNER_SHOW_FOES, xLeft, xSecs, xScore);
	return qc::VR_AT38_Text (xWave, xBoss, 0.0f, xLeft, xSecs, xScore);
}

// vr_arena_test.qc:4497
float VR_AT38_Read (float xX, float xY, float xW, float xH, float xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Read);
	return bi::panelboard_read (Str (QI (qc::VR_AT38_Board ().bits ())), xX, xY, xW, xH, xWhat);
}

// vr_arena_test.qc:4500
float VR_AT38_Wave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Wave);
	// float() VR_AT38_Wave  = { return VR_AT38_Read(4, 2, 48, 34, 1); }
	return qc::VR_AT38_Read (4.0f, 2.0f, 48.0f, 34.0f, 1.0f);
}

// vr_arena_test.qc:4501
float VR_AT38_Mid ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Mid);
	// float() VR_AT38_Mid   = { return VR_AT38_Read(58, 2, 72, 37, 1); }
	return qc::VR_AT38_Read (58.0f, 2.0f, 72.0f, 37.0f, 1.0f);
}

// vr_arena_test.qc:4502
float VR_AT38_Time ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Time);
	// float() VR_AT38_Time  = { return VR_AT38_Read(137, 3, 109, 16, 1); }
	return qc::VR_AT38_Read (137.0f, 3.0f, 109.0f, 16.0f, 1.0f);
}

// vr_arena_test.qc:4503
float VR_AT38_Score ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Score);
	// float() VR_AT38_Score = { return VR_AT38_Read(137, 22, 109, 16, 1); }
	return qc::VR_AT38_Read (137.0f, 22.0f, 109.0f, 16.0f, 1.0f);
}

// vr_arena_test.qc:4504
float VR_AT38_Bar ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Bar);
	// float() VR_AT38_Bar   = { return VR_AT38_Read(58, 36, 72, 2, 0); }
	return qc::VR_AT38_Read (58.0f, 36.0f, 72.0f, 2.0f, 0.0f);
}

// vr_arena_test.qc:4508
void VR_AT38_Keep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Keep);
	G->vr_at38_hwave = qc::VR_AT38_Wave ();
	G->vr_at38_hmid = qc::VR_AT38_Mid ();
	G->vr_at38_htime = qc::VR_AT38_Time ();
	G->vr_at38_hscore = qc::VR_AT38_Score ();
}

// vr_arena_test.qc:4516
void VR_AT38_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Begin);
	float t0;
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	qc::VR_AT_Check (bi::isarenamap (qstr::vrarena), qstr::isarenamap_takes_vrarena);
	qc::VR_AT_Check (float (!bi::isarenamap (qstr::e1m1)), qstr::isarenamap_refuses_e1m1);
	qc::VR_AT_Check (float (!bi::isarenamap (qstr::empty)), qstr::isarenamap_refuses_no_name);
	if (QCPP_SEQ (G->mapname, qstr::e1m1))
	{
		qc::VR_AT_Check (float (QCPP_ENOT (G->ar_mgr)), qstr::no_arena_runs_in_e1m1);
		qc::VR_AT_Check (float (!qc::VR_ARENA_On ()), qstr::vr_arena_on_refuses_e1m1);
		int oself = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname, qstr::info_arena_banner);
		qc::info_arena_banner (game::self ());
		G->self = Ent (oself);
		t0 = G->ar_banner_n == 0.0f;
		bi::sprintf (qstr::a_banner_placed_off_the_arena, G->ar_banner_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (float (QCPP_ENOT (bi::find (G->world, fld::classname, qstr::info_arena_banner).ofs ())),
		                 qstr::and_it_is_gone);
		float next = bi::worldtext_hmake ();
		t0 = next == 0.0f;
		bi::sprintf (qstr::the_map_s_list_of_texts, next);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_End ();
		return;
	}
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_38_needs_an_arena_map);
		qc::VR_AT_End ();
		return;
	}
	t0 = bi::isarenamap (G->mapname);
	bi::sprintf (qstr::s_is_an_arena_map, G->mapname);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AT_Check (qc::VR_ARENA_On (), qstr::vr_arena_on_takes_it);
	t0 = G->ar_banner_n >= 1.0f;
	bi::sprintf (qstr::the_map_places_banners_g, G->ar_banner_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (qstr::vr_arena_alive_max, qstr::n8);
	bi::cvar_set (qstr::vr_arena_burst, qstr::n8);
	G->vr_at38_state = 0.0f;
	G->vr_at38_at = G->time;
	G->vr_at_until = G->time + 120.0f;
}

// vr_arena_test.qc:4551
void VR_AT38_Frame ()
{
	QCPP_ENTERF (21529);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	int want;
	float t0 = G->vr_at38_state != 5.0f;
	if (QI (t0))
	{
		t1 = G->ar_bn_on == 0.0f || qc::VR_AT38_Read (0.0f, 0.0f, 1.0f, 1.0f, 0.0f) < 0.0f;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE ();
		return;
	}
	// (the board before the run: the wave's still to come, the clock not started)
	if (G->vr_at38_state == 0.0f)
	{
		if (!QI (qc::VR_ARENA_Between ()))
		{
			QCPP_LEAVE ();
			return;
		}
		// float next = VR_ARENA_BannerValue(AR_BANNER_SHOW_NEXT);
		float next = qc::VR_ARENA_BannerValue (1.0f);
		// want = VR_AT38_Text(0, 0, AR_BANNER_SHOW_NEXT, next, 0, ar_score);
		want = qc::VR_AT38_Text (0.0f, 0.0f, 1.0f, next, 0.0f, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::before_the_run_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = next >= 1.0f;
		bi::sprintf (qstr::the_next_wave_s_seconds_g, next);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 0.0f) > 0.949999988f;
		F (OFS_RETURN) = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 0.0f);
		bi::sprintf (qstr::pixels_the_frame_is_lit_g, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 48.0f, 24.0f, 0.0f) > 0.00999999978f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 48.0f, 24.0f, 0.0f);
		bi::sprintf (qstr::pixels_the_wave_s_tile_has, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f) > 0.0500000007f;
		F (OFS_RETURN) = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f);
		bi::sprintf (qstr::pixels_the_middle_has_its_seconds, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (56.0f, 3.0f, 2.0f, 34.0f, 0.0f) == 0.0f;
		F (OFS_RETURN) = qc::VR_AT38_Read (56.0f, 3.0f, 2.0f, 34.0f, 0.0f);
		bi::sprintf (qstr::pixels_nothing_runs_over_between_the, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Bar () == 0.0f;
		F (OFS_RETURN) = qc::VR_AT38_Bar ();
		bi::sprintf (qstr::pixels_no_foes_bar_between_waves, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT38_Keep ();
		G->vr_at38_left = next;
		G->vr_at38_state = 1.0f;
		QCPP_LEAVE ();
		return;
	}
	// (the countdown falls)
	if (G->vr_at38_state == 1.0f)
	{
		// if(VR_ARENA_BannerValue(AR_BANNER_SHOW_NEXT) >= vr_at38_left) { return; }
		float t90 = qc::VR_ARENA_BannerValue (1.0f);
		if (t90 >= G->vr_at38_left)
		{
			QCPP_LEAVE ();
			return;
		}
		// want = VR_AT38_Text(0, 0, AR_BANNER_SHOW_NEXT, vr_at38_left - 1, 0, ar_score);
		want = qc::VR_AT38_Text (0.0f, 0.0f, 1.0f, G->vr_at38_left - 1.0f, 0.0f, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::the_countdown_falls_s, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t91 = qc::VR_AT38_Mid ();
		qc::VR_AT_Check (float (t91 != G->vr_at38_hmid), qstr::pixels_the_middle_changes_with_the);
		float t92 = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (t92 == G->vr_at38_hwave), qstr::pixels_the_wave_s_tile_doesn);
		float t93 = qc::VR_AT38_Score ();
		qc::VR_AT_Check (float (t93 == G->vr_at38_hscore), qstr::pixels_nor_the_score_s);
		G->ark_open = 1.0f;
		G->ark_open_at = G->time;
		qc::VR_ARK_Hold ();
		G->vr_at38_state = 8.0f;
		QCPP_LEAVE ();
		return;
	}
	// (CHOOSE A PERK, and back)
	if (G->vr_at38_state == 8.0f)
	{
		// (its seconds: until the middle has moved on from them)
		float t94 = qc::VR_AT38_Mid ();
		if (t94 == G->vr_at38_hmid)
		{
			QCPP_LEAVE ();
			return;
		}
		// VR_AT_Check(VR_ARENA_BannerShow() == AR_BANNER_SHOW_PERK, "the cards up: the board says so");
		qc::VR_AT_Check (float (qc::VR_ARENA_BannerShow () == 2.0f), qstr::the_cards_up_the_board_says);
		// VR_AT_Check(VR_AT38_Board() == VR_AT38_Text(0, 0, AR_BANNER_SHOW_PERK, 0, 0, ar_score), sprintf("perk: [%s]", VR_AT38_Board()));
		int t95 = qc::VR_AT38_Board ().id ();
		t0 = QF (t95);
		t0 = QCPP_SEQ (QI (t0), qc::VR_AT38_Text (0.0f, 0.0f, 2.0f, 0.0f, 0.0f, G->ar_score));
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::perk_s, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f) > 0.0500000007f;
		F (OFS_RETURN) = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f);
		bi::sprintf (qstr::pixels_the_middle_has_its_word, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_ARK_CloseOffer ();
		// (a plain wave, with a few foes)
		qc::VR_ARENA_FastForward (6.0f);
		G->vr_at38_wave = 6.0f;
		G->vr_at38_state = 2.0f;
		QCPP_LEAVE ();
		return;
	}
	t0 = G->ar_wave != G->vr_at38_wave;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	if (t0 || F (OFS_RETURN))
	{
		QCPP_LEAVE ();
		return;
	}
	// (the wave is on: it is all up there, the clock started with it)
	if (G->vr_at38_state == 2.0f)
	{
		if (qc::VR_ARENA_CountAlive () < 1.0f)
		{
			QCPP_LEAVE ();
			return;
		}
		t0 = G->ar_foes_left == G->ar_plan_n;
		bi::sprintf (qstr::all_its_foes_are_left_g, G->ar_foes_left, G->ar_plan_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t96 = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, G->ar_plan_n, t96, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::wave_on_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		F (OFS_RETURN) = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (F (OFS_RETURN) != G->vr_at38_hwave), qstr::pixels_the_wave_s_tile_has_2);
		G->vr_at38_bar = qc::VR_AT38_Bar ();
		t0 = G->vr_at38_bar > 0.949999988f;
		bi::sprintf (qstr::pixels_the_foes_bar_is_full, G->vr_at38_bar);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT38_Keep ();
		G->vr_at38_left = G->ar_plan_n;
		G->vr_at38_score = G->ar_score;
		G->vr_at38_secs = qc::VR_ARENA_BannerSeconds ();
		qc::VR_AT_KillOne (G->ar_wave);
		G->vr_at38_at = G->time;
		G->vr_at38_state = 3.0f;
		QCPP_LEAVE ();
		return;
	}
	// (a foe down: within the director's beat, the board says so)
	if (G->vr_at38_state == 3.0f)
	{
		// (a fall wakes the director within 0.05 s)
		if (G->time < (G->vr_at38_at + 0.200000003f))
		{
			QCPP_LEAVE ();
			return;
		}
		t0 = G->ar_foes_left == (G->vr_at38_left - 1.0f);
		bi::sprintf (qstr::foes_left_falls_g_from_g, G->ar_foes_left, G->vr_at38_left);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->ar_score > G->vr_at38_score;
		bi::sprintf (qstr::the_score_rises_g_from_g, G->ar_score, G->vr_at38_score);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->vr_at38_left - 1.0f;
		float t97 = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, t0, t97, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::a_foe_down_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t98 = qc::VR_AT38_Mid ();
		qc::VR_AT_Check (float (t98 != G->vr_at38_hmid), qstr::pixels_the_foes_number_changes);
		float t99 = qc::VR_AT38_Score ();
		qc::VR_AT_Check (float (t99 != G->vr_at38_hscore), qstr::pixels_the_score_s_does);
		float t100 = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (t100 == G->vr_at38_hwave), qstr::pixels_the_wave_s_tile_doesn);
		F (OFS_RETURN) = qc::VR_AT38_Bar ();
		t0 = (F (OFS_RETURN) < G->vr_at38_bar) && (qc::VR_AT38_Bar () > 0.0f);
		F (OFS_RETURN) = qc::VR_AT38_Bar ();
		bi::sprintf (qstr::pixels_the_bar_falls_g_from, F (OFS_RETURN), G->vr_at38_bar);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT38_Keep ();
		G->vr_at38_at = G->time;
		G->vr_at38_state = 4.0f;
		QCPP_LEAVE ();
		return;
	}
	// (the time runs on, two whole seconds)
	if (G->vr_at38_state == 4.0f)
	{
		float t101 = qc::VR_ARENA_BannerSeconds ();
		if (t101 < (G->vr_at38_secs + 2.0f))
		{
			QCPP_LEAVE ();
			return;
		}
		float t102 = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, G->ar_foes_left, t102, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::time_runs_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t103 = qc::VR_AT38_Time ();
		qc::VR_AT_Check (float (t103 != G->vr_at38_htime), qstr::pixels_the_time_s_row_changes);
		float t104 = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (t104 == G->vr_at38_hwave), qstr::pixels_the_wave_s_tile_doesn);
		float t105 = qc::VR_AT38_Score ();
		qc::VR_AT_Check (float (t105 == G->vr_at38_hscore), qstr::pixels_nor_the_score_s);
		bi::cvar_set (qstr::vr_arena_banners, qstr::n0);
		G->vr_at38_state = 5.0f;
		QCPP_LEAVE ();
		return;
	}
	// (off: the boards are empty, and the image is let go; on: back at once)
	if (G->vr_at38_state == 5.0f)
	{
		if ((G->ar_bn_on != 1.0f) || (bi::panelboard_read (qstr::empty, 0.0f, 0.0f, 0.0f, 0.0f, 2.0f) != 0.0f))
		{
			QCPP_LEAVE ();
			return;
		}
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), qstr::empty);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::off_the_boards_are_empty_s, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (float (bi::panelboard_read (qstr::empty, 0.0f, 0.0f, 0.0f, 0.0f, 2.0f) == 0.0f),
		                 qstr::off_no_image_kept);
		bi::cvar_set (qstr::vr_arena_banners, qstr::n1);
		G->vr_at38_state = 6.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_at38_state == 6.0f)
	{
		float t106 = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, G->ar_foes_left, t106, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::on_again_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (float (qc::VR_AT38_Read (4.0f, 11.0f, 48.0f, 24.0f, 0.0f) > 0.0500000007f),
		                 qstr::pixels_drawn_again);
		qc::VR_AT38_Keep ();
		G->vr_at38_wave = G->ar_wave + 1.0f;
		// (the wave changes)
		qc::VR_ARENA_FastForward (G->vr_at38_wave);
		G->vr_at38_state = 7.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_at38_state == 7.0f)
	{
		if (G->time < (G->ar_wave_at + 0.100000001f))
		{
			QCPP_LEAVE ();
			return;
		}
		float ternary = qc::VR_ARENA_IsBossWave (G->ar_wave) != 0.0f ? 1.0f : 0.0f;
		float t107 = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (ternary, G->vr_at38_wave, G->ar_plan_n, t107, G->ar_score).id ();
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::the_wave_changes_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t108 = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (t108 != G->vr_at38_hwave), qstr::pixels_the_wave_s_tile_changes);
		qc::VR_AT38_Keep ();
		// (the run's end, the board's part: the flag it reads)
		G->ar_down = 1.0f;
		G->vr_at38_state = 9.0f;
		QCPP_LEAVE ();
		return;
	}
	// (YOU FELL: over the wave's and the foes' tiles, in the warning's red)
	if (G->vr_at38_state == 9.0f)
	{
		// if(VR_ARENA_BannerShow() != AR_BANNER_SHOW_FELL || VR_AT38_Mid() == vr_at38_hmid) { return; }
		t0 = qc::VR_ARENA_BannerShow () != 3.0f;
		if (!QI (t0))
		{
			float t109 = qc::VR_AT38_Mid ();
			t1 = t109 == G->vr_at38_hmid;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE ();
			return;
		}
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f) > 0.150000006f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f);
		bi::sprintf (qstr::pixels_you_fell_is_red_g, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 3.0f) > 0.150000006f;
		F (OFS_RETURN) = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 3.0f);
		bi::sprintf (qstr::pixels_and_the_frame_g, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (float (G->ar_run_end > 0.0f), qstr::the_clock_stopped);
		qc::VR_AT38_Keep ();
		G->ar_down = 0.0f;
		G->ar_preset_over = 1.0f;
		G->vr_at38_state = 10.0f;
		QCPP_LEAVE ();
		return;
	}
	// (CLEARED)
	if (G->vr_at38_state == 10.0f)
	{
		// if(VR_ARENA_BannerShow() != AR_BANNER_SHOW_CLEAR || VR_AT38_Mid() == vr_at38_hmid) { return; }
		t0 = qc::VR_ARENA_BannerShow () != 4.0f;
		if (!QI (t0))
		{
			float t110 = qc::VR_AT38_Mid ();
			t1 = t110 == G->vr_at38_hmid;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE ();
			return;
		}
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 0.0f) > 0.0500000007f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 0.0f);
		bi::sprintf (qstr::pixels_cleared_is_up_g, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f) < 0.150000006f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f);
		bi::sprintf (qstr::pixels_and_not_red_g, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->ar_preset_over = 0.0f;
		qc::VR_AT_End ();
	}
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:4702
void VR_AT37_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Begin);
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, qstr::test_37_needs_a_player);
		qc::VR_AT_End ();
		return;
	}
	if (qc::VR_ARK_Running () != 0.0f)
	{
		qc::VR_AT_Check (0.0f, qstr::test_37_runs_off_the_arena);
		qc::VR_AT_End ();
		return;
	}
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	G->at37_save_mode = qbi::cvar_hget (G->cvarh_vr_ammobox_drops);
	qc::VR_AT_Check (float (qbi::cvar_hget (G->cvarh_vr_ammobox_drops_chance_mult) == 1.0f),
	                 qstr::the_ammo_box_chance_multiplier_is);
	// at37_had = VR_WeaponUtil_EntHasWeapon(p, WID_SUPER_SHOTGUN) + 2 * VR_WeaponUtil_EntHasWeapon(p, WID_REVOLVER) +
	float t0 = qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 5.0f);
	t0 = t0 + (2.0f * qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 31.0f));
	// 4 * VR_WeaponUtil_EntHasWeapon(p, WID_NAILGUN) + 8 * VR_WeaponUtil_EntHasWeapon(p, WID_SUPER_NAILGUN);
	t0 = t0 + (4.0f * qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 6.0f));
	G->at37_had = t0 + (8.0f * qc::VR_WeaponUtil_EntHasWeapon (Ent (p), WID_SUPER_NAILGUN));
	G->at37_box = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->at37_box, E (p)->origin + glm::vec3 (0.0f, 0.0f, 4096.0f));
	G->at37_row = 0.0f;
	G->vr_at_until = G->time + 120.0f;
	qc::VR_AT37_Row (Ent (p));
}

// vr_arena_test.qc:4719
void VR_AT37_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Finish);
	int p = qc::VR_PlayerAlive ().ofs ();
	if (p)
	{
		qc::VR_AT37_Hold (Ent (p),
		                  (float)((int)G->at37_had & (int)1.0f),
		                  float ((float)((int)G->at37_had & (int)2.0f) != 0.0f),
		                  float ((float)((int)G->at37_had & (int)4.0f) != 0.0f),
		                  float ((float)((int)G->at37_had & (int)8.0f) != 0.0f));
	}
	bi::remove (G->at37_box);
	bi::cvar_set (qstr::vr_ammobox_drops, Str (QI (bi::ftos (G->at37_save_mode).bits ())));
	qc::VR_AT_End ();
}

// vr_arena_test.qc:4731
void VR_AT37_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Frame);
	float t0;
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, qstr::test_37_lost_its_player);
		qc::VR_AT37_Finish ();
		return;
	}
	float i = 0.0f;
	while (frame.turn () && (i < qk::AT37_BATCH))
	{
		qc::SpawnAmmoBoxWeaponsImpl (G->at37_box, Ent (p));
		i = i + 1.0f;
	}
	G->at37_done = G->at37_done + qk::AT37_BATCH;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		if (E (e)->origin.z > (E (p)->origin.z + 3000.0f))
		{
			if (E (e)->weapon == WID_NAILPISTOL)
			{
				G->at37_np = G->at37_np + 1.0f;
			}
			if (E (e)->weapon == WID_REVOLVER)
			{
				G->at37_rv = G->at37_rv + 1.0f;
			}
			bi::remove (Ent (e));
		}
		e = nx;
	}
	if (G->at37_done < qk::AT37_BOXES)
	{
		return;
	}
	bi::bprint (
	    bi::sprintf (qstr::arena37_row_g_s_g_boxes, G->at37_row, G->at37_name, G->at37_done, G->at37_np, G->at37_rv));
	float rnp = G->at37_np / G->at37_done;
	float rrv = G->at37_rv / G->at37_done;
	if (G->at37_exp_np == 0.0f)
	{
		t0 = G->at37_np == 0.0f;
		bi::sprintf (qstr::s_no_nail_pistol_g, G->at37_name, G->at37_np);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// else { VR_AT_Check(fabs(rnp - at37_exp_np) <= AT37_TOL, sprintf("%s: nail pistol %g in %g boxes (expected %g)", at37_name, at37_np, at37_done, at37_exp_np * at3
	}
	else
	{
		t0 = qbi::fabs (rnp - G->at37_exp_np) <= qk::AT37_TOL;
		bi::sprintf (qstr::s_nail_pistol_g_in_g, G->at37_name, G->at37_np, G->at37_done, G->at37_exp_np * G->at37_done);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	if (G->at37_exp_rv == 0.0f)
	{
		t0 = G->at37_rv == 0.0f;
		bi::sprintf (qstr::s_no_revolver_g, G->at37_name, G->at37_rv);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// else { VR_AT_Check(fabs(rrv - at37_exp_rv) <= AT37_TOL, sprintf("%s: revolver %g in %g boxes (expected %g)", at37_name, at37_rv, at37_done, at37_exp_rv * at37_d
	}
	else
	{
		t0 = qbi::fabs (rrv - G->at37_exp_rv) <= qk::AT37_TOL;
		bi::sprintf (qstr::s_revolver_g_in_g_boxes, G->at37_name, G->at37_rv, G->at37_done, G->at37_exp_rv * G->at37_done);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	G->at37_row = G->at37_row + 1.0f;
	if (G->at37_row >= qk::AT37_ROWS)
	{
		qc::VR_AT37_Finish ();
		return;
	}
	qc::VR_AT37_Row (Ent (p));
}

// vr_arena_test.qc:4785
float VR_AT39_Read (float xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Read);
	// float(float xWhat) VR_AT39_Read = { return panelboard_read("", 0, 0, 0, 0, xWhat); }
	return bi::panelboard_read (qstr::empty, 0.0f, 0.0f, 0.0f, 0.0f, xWhat);
}

// vr_arena_test.qc:4789
void VR_AT39_Hand (float xLook)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Hand);
	if (xLook != 0.0f)
	{
		bi::localcmd (qstr::vr_mock_hand_off_0_05);
		return;
	}
	bi::localcmd (qstr::vr_mock_hand_off_0_05_2);
}

// vr_arena_test.qc:4796
float VR_AT39_Shown (Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Shown);
	F (OFS_RETURN) = qc::VR_AT39_Read (6.0f);
	if ((F (OFS_RETURN) - G->vr_at39_taken0) < (G->ar_said_n - G->vr_at39_said0))
	{
		return 0.0f;
	}
	if (qc::VR_AT39_Read (5.0f) < 3.0f || qc::VR_AT39_Read (4.0f) < 0.0f)
	{
		return 0.0f;
	}
	float ink = qc::VR_AT39_Read (4.0f);
	float t0 = ink > 0.00300000003f;
	bi::sprintf (qstr::s_its_words_in_the_hologram, xWhat, ink);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	G->vr_at39_ok = G->vr_at39_ok + 1.0f;
	bi::dprint (bi::sprintf (qstr::arena_test_39_s_on_the, xWhat, ink, qc::VR_AT39_Read (5.0f)));
	G->vr_at39_n = G->ar_said_n;
	return 1.0f;
}

// vr_arena_test.qc:4808
void VR_AT39_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Begin);
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_39_needs_an_arena_map);
		qc::VR_AT_End ();
		return;
	}
	bi::cvar_set (qstr::vr_arena_wrist, qstr::n1);
	bi::cvar_set (qstr::vr_arena_perks, qstr::n1);
	qc::VR_AT39_Hand (1.0f);
	G->vr_at39_n = G->ar_said_n;
	G->vr_at39_said0 = G->ar_said_n;
	G->vr_at39_taken0 = qc::VR_AT39_Read (6.0f);
	G->vr_at39_view0 = qc::VR_AT39_Read (7.0f);
	G->vr_at39_buzz0 = qc::VR_AT39_Read (8.0f);
	G->vr_at39_ok = 0.0f;
	G->vr_at39_state = 1.0f;
	G->vr_at_until = G->time + 120.0f;
}

// vr_arena_test.qc:4824
void VR_AT39_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Frame);
	float t1 = F (87728); // (read before written on a path: the VM's slot)
	float t0 = G->vr_at39_state < 10.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
		t1 = F (OFS_RETURN) != G->vr_at39_view0;
	}
	if (t0 && t1)
	{
		F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
		bi::sprintf (qstr::on_an_arena_message_showed_in, F (OFS_RETURN) - G->vr_at39_view0);
		qc::VR_AT_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_End ();
		return;
	}
	// (the countdown to wave 1)
	if (G->vr_at39_state == 1.0f)
	{
		if ((G->ar_said_n == G->vr_at39_n) || !qc::VR_ARENA_Between () || (G->ar_count <= 0.0f))
		{
			return;
		}
		if (qc::VR_AT39_Shown (qstr::the_countdown) != 0.0f)
		{
			G->vr_at39_state = 2.0f;
		}
		return;
	}
	// (wave 1 comes in)
	if (G->vr_at39_state == 2.0f)
	{
		if (((G->ar_said_n == G->vr_at39_n) || qc::VR_ARENA_Between ()) || (G->ar_wave != 1.0f))
		{
			return;
		}
		if (!QI (qc::VR_AT39_Shown (qstr::wave_1)))
		{
			return;
		}
		qc::VR_AT39_Hand (0.0f);
		G->vr_at39_state = 3.0f;
		return;
	}
	// (wave 1's line gone, the gadget away)
	if (G->vr_at39_state == 3.0f)
	{
		if (qc::VR_AT39_Read (5.0f) >= 0.0f)
		{
			return;
		}
		G->vr_at39_state = 4.0f;
		return;
	}
	// (its foes down: the clear comes out of view)
	if (G->vr_at39_state == 4.0f)
	{
		if (!QI (qc::VR_ARENA_Between ()))
		{
			qc::VR_AT_KillOne (1.0f);
			return;
		}
		t0 = G->ar_said_n == G->vr_at39_n;
		if (!QI (t0))
		{
			float t91 = qc::VR_AT39_Read (6.0f);
			t1 = (t91 - G->vr_at39_taken0) < (G->ar_said_n - G->vr_at39_said0);
		}
		if (t0 || t1)
		{
			return;
		}
		float t92 = qc::VR_AT39_Read (8.0f);
		t0 = t92 == (G->vr_at39_buzz0 + 1.0f);
		F (OFS_RETURN) = qc::VR_AT39_Read (8.0f);
		bi::sprintf (qstr::out_of_view_the_clear_buzzed, F (OFS_RETURN) - G->vr_at39_buzz0);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at39_frames = 0.0f;
		G->vr_at39_state = 5.0f;
		return;
	}
	// (half a second out of view: not shown)
	if (G->vr_at39_state == 5.0f)
	{
		G->vr_at39_frames = G->vr_at39_frames + 1.0f;
		if (G->vr_at39_frames < 36.0f)
		{
			return;
		}
		t0 = qc::VR_AT39_Read (5.0f) == 0.0f;
		F (OFS_RETURN) = qc::VR_AT39_Read (5.0f);
		bi::sprintf (qstr::out_of_view_the_clear_not, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT39_Hand (1.0f);
		G->vr_at39_state = 6.0f;
		return;
	}
	// (raised: the clear shows; then a perk's choice)
	if (G->vr_at39_state == 6.0f)
	{
		if (!QI (qc::VR_AT39_Shown (qstr::wave_1_clear_the_wrist_raised)))
		{
			return;
		}
		qc::VR_ARK_Offer (5.0f);
		t0 = G->ark_open && (G->ark_offer_n > 0.0f);
		bi::sprintf (qstr::a_perk_s_cards_are_up, G->ark_offer_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_Check (float (qc::VR_ARK_CardPick (0.0f) == 1.0f), qstr::the_first_card_taken);
		G->vr_at39_state = 7.0f;
		return;
	}
	// (the perk taken: in place of the clear, no buzz)
	if (G->vr_at39_state == 7.0f)
	{
		if (!QI (qc::VR_AT39_Shown (qstr::a_perk_taken)))
		{
			return;
		}
		float t93 = qc::VR_AT39_Read (8.0f);
		t0 = t93 == (G->vr_at39_buzz0 + 1.0f);
		F (OFS_RETURN) = qc::VR_AT39_Read (8.0f);
		bi::sprintf (qstr::in_view_no_more_buzzes_g, F (OFS_RETURN) - G->vr_at39_buzz0);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// (the director's own line)
		t0 = bi::find (G->world, fld::classname, qstr::player).bits ();
		bi::sprintf (qstr::you_fell_at_wave_g_nl, G->ar_wave, G->ar_score);
		qc::VR_ARENA_Show (Ent (QI (t0)), Str (QI (F (OFS_RETURN))), 9.0f);
		G->vr_at39_state = 8.0f;
		return;
	}
	// (the fall; then off)
	if (G->vr_at39_state == 8.0f)
	{
		if (!QI (qc::VR_AT39_Shown (qstr::a_fall)))
		{
			return;
		}
		t0 = G->vr_at39_ok == 5.0f;
		bi::sprintf (qstr::five_messages_seen_on_the_wrist, G->vr_at39_ok);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (qstr::vr_arena_wrist, qstr::n0);
		G->vr_at39_taken0 = qc::VR_AT39_Read (6.0f);
		G->vr_at39_view0 = qc::VR_AT39_Read (7.0f);
		G->vr_at39_state = 10.0f;
		return;
	}
	// (off: the next two show in view, the wrist takes none)
	if (G->vr_at39_state == 10.0f)
	{
		t0 = G->ar_said_n < (G->vr_at39_n + 2.0f);
		if (!QI (t0))
		{
			float t94 = qc::VR_AT39_Read (7.0f);
			t1 = t94 < (G->vr_at39_view0 + 2.0f);
		}
		if (t0 || t1)
		{
			return;
		}
		float t95 = qc::VR_AT39_Read (7.0f);
		t0 = (t95 - G->vr_at39_view0) == (G->ar_said_n - G->vr_at39_n);
		F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
		bi::sprintf (qstr::off_every_message_in_the_view, F (OFS_RETURN) - G->vr_at39_view0, G->ar_said_n - G->vr_at39_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		float t96 = qc::VR_AT39_Read (6.0f);
		t0 = t96 == G->vr_at39_taken0;
		F (OFS_RETURN) = qc::VR_AT39_Read (6.0f);
		bi::sprintf (qstr::off_none_on_the_wrist_g, F (OFS_RETURN) - G->vr_at39_taken0);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_End ();
	}
}

// vr_arena_test.qc:4923
void VR_AT42_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT42_Begin);
	float t0;
	int p = qc::VR_PlayerAlive ().ofs ();
	// (the map's start: its arena and its player a few frames in; the frames retry)
	if (QCPP_ENOT (G->ar_mgr) || QCPP_ENOT (p) || (G->time < 2.0f))
	{
		if (G->vr_at42_wait <= 0.0f)
		{
			G->vr_at42_wait = G->time + 30.0f;
		}
		if (G->time > G->vr_at42_wait)
		{
			qc::VR_AT_Check (0.0f, qstr::test_42_needs_the_arena_running);
			qc::VR_AT_End ();
		}
		G->vr_at_step = 0.0f;
		return;
	}
	int keep = G->self.ofs ();
	QSETF (p, fld::flags, 763883, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	// (turned to face them, level: the screenshot shows them)
	Ent (p).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	Ent (p).set (&qfields::v_angle, E (p)->angles);
	Ent (p).set (&qfields::fixangle, 1.0f);
	bi::makevectors (E (p)->angles);
	float k = 0.0f;
	while (frame.turn () && (k < 3.0f))
	{
		int g_ = bi::spawn ().ofs ();
		G->self = Ent (g_);
		Ent (g_).set (&qfields::classname,
		              game::Str (k < 2.0f ? qstr::monster_knight.id () : qstr::monster_hell_knight.id ()));
		float wid = WID_SHOTGUN;
		if (k == 1.0f)
		{
			wid = WID_SUPER_NAILGUN;
		}
		if (k == 2.0f)
		{
			wid = WID_ROCKET_LAUNCHER;
		}
		game::ref (G->vr_at42_wid, k) = wid;
		glm::vec3 v0 = E (p)->origin;
		v0 = v0 + (G->v_forward * (k == 2.0f ? 300.0f : 420.0f));
		bi::setorigin (Ent (g_),
		               (v0 + (G->v_right * (k == 0.0f ? -140.0f : (k == 1.0f ? 140.0f : 0.0f)))) +
		                   glm::vec3 (0.0f, 0.0f, 24.0f));
		Ent (g_).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + 180.0f));
		Ent (g_).set (&qfields::weapon, wid);
		G->vr_ar_hold_roll = 1.0f;
		if (k < 2.0f)
		{
			qc::monster_vr_knight ();
		}
		else
		{
			qc::monster_vr_hknight ();
		}
		G->vr_ar_hold_roll = 0.0f;
		if (k == 2.0f)
		{
			qc::VR_AgArmor_Give (Ent (g_), 3.0f, 1023.0f);
			F (OFS_RETURN) = qc::VR_ARENA_BossHealth (E (g_)->health, 1.0f);
			Ent (g_).set (&qfields::health, F (OFS_RETURN));
		}
		Ent (g_).set (&qfields::enemy, Ent (p));
		game::ref (G->vr_at42_g, k) = g_;
		G->self = Ent (keep);
		t0 = E (g_)->vr_ag_wid == wid && E (g_)->vr_ag_prop != G->world;
		bi::sprintf (qstr::s_given_weapon_g_holds_it,
		             k < 2.0f ? qstr::a_knight.id () : qstr::the_death_knight_boss.id (),
		             wid,
		             E (g_)->vr_ag_wid,
		             QI (E (g_)->vr_ag_prop.bits ()) ? qstr::a_prop_in_its_hand.id () : qstr::nothing.id ());
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		k = k + 1.0f;
	}
	t0 = E (G->vr_at42_g[2])->vr_ar_type == 3.0f;
	bi::sprintf (qstr::the_death_knight_boss_wears_red, E (G->vr_at42_g[2])->vr_ar_type);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	G->vr_at42_shot = 0.0f;
	G->vr_at_step = 1.0f;
	G->vr_at_until = G->time + 60.0f;
}

// vr_arena_test.qc:4973
void VR_AT42_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT42_Frame);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float k, t0;
	// (still waiting for the arena and the player)
	if (G->vr_at_step == 0.0f)
	{
		qc::VR_AT42_Begin ();
		return;
	}
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, qstr::the_player_died);
		qc::VR_AT_End ();
		return;
	}
	// (each has fired its gun at him)
	if (G->vr_at_step == 1.0f)
	{
		float fired = 0.0f;
		k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			fired = fired + (E (game::at (G->vr_at42_g, k))->vr_ag_total_shots > 0.0f);
			k = k + 1.0f;
		}
		// (the boss's first shot)
		t0 = !G->vr_at42_shot;
		if (QI (t0))
		{
			t1 = E (G->vr_at42_g[2])->vr_ag_total_shots > 0.0f;
		}
		if (t0 && t1)
		{
			G->vr_at42_shot = 1.0f;
			bi::localcmd (qstr::screenshot_nl);
		}
		// (55 s for the three to fire: a knight off to the side may take its time)
		t0 = fired < 3.0f;
		if (QI (t0))
		{
			t1 = G->time < (G->vr_at_until - 5.0f);
		}
		if (t0 && t1)
		{
			return;
		}
		k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			t0 = E (game::at (G->vr_at42_g, k))->vr_ag_total_shots;
			t0 = t0 > 0.0f;
			if (QI (t0))
			{
				t1 = E (game::at (G->vr_at42_g, k))->vr_ag_wid;
				t1 = t1 == game::at (G->vr_at42_wid, k);
			}
			t0 = t0 && t1;
			int ternary = k < 2.0f ? qstr::a_knight.id () : qstr::the_death_knight_boss.id ();
			t1 = game::at (G->vr_at42_wid, k);
			bi::sprintf (qstr::s_fired_its_weapon_g_at, ternary, t1, E (game::at (G->vr_at42_g, k))->vr_ag_total_shots);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			k = k + 1.0f;
		}
		G->vr_at_step = 2.0f;
		G->vr_at_until = G->time + 8.0f;
		return;
	}
	// (each felled drops its gun)
	if (G->vr_at_step == 2.0f)
	{
		// (felled, not gibbed, as test 40: its armour soaked up, a blow it shrugged off again)
		k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			int f = game::at (G->vr_at42_g, k);
			t1 = E (f)->takedamage;
			if ((E (f)->health > 0.0f) && t1)
			{
				game::ref (G->vr_at42_at, (k * 3.0f) / 3.0f) = E (f)->origin;
				t1 = E (f)->armorvalue;
				qc::T_Damage (Ent (f), Ent (p), Ent (p), (E (f)->health + t1) + 20.0f);
			}
			k = k + 1.0f;
		}
		float lying = 0.0f;
		k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
			while (frame.turn () && e)
			{
				t0 = E (e)->weapon;
				t0 = t0 == game::at (G->vr_at42_wid, k);
				if (QI (t0))
				{
					t1 = qbi::vlen (E (e)->origin - game::at (G->vr_at42_at, (k * 3.0f) / 3.0f)) < 320.0f;
				}
				if (t0 && t1)
				{
					lying = lying + 1.0f;
					break;
				}
				e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
			}
			k = k + 1.0f;
		}
		if ((lying < 3.0f) && (G->time < G->vr_at_until))
		{
			return;
		}
		int w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		while (frame.turn () && w)
		{
			t0 = qbi::vlen (E (w)->origin - G->vr_at42_at[0]);
			t1 = qbi::vlen (E (w)->origin - G->vr_at42_at[1]);
			F (OFS_RETURN) = qbi::vlen (E (w)->origin - G->vr_at42_at[2]);
			bi::dprint (
			    bi::sprintf (qstr::arena_t42_lying_s_weapon_g, E (w)->netname.bits (), E (w)->weapon, t0, t1, F (OFS_RETURN)));
			w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
		}
		t0 = lying == 3.0f;
		bi::sprintf (qstr::each_felled_dropped_its_gun_by, lying);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::VR_AT_End ();
	}
}

// vr_arena_test.qc:5054
float VR_AT40_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_Next);
	float r = G->vr_at40_row;
	float c = G->vr_at40_code + 1.0f;
	while (frame.turn () && (r < qk::AR_GUN_N))
	{
		qc::VR_ARENA_GunRowSet (r);
		if (c < G->ar_gr_lo)
		{
			c = G->ar_gr_lo;
		}
		float hi = G->ar_gr_hi;
		while (frame.turn () && (c <= hi))
		{
			if (qc::VR_AG_Decode (c) != 0.0f)
			{
				G->vr_at40_row = r;
				G->vr_at40_code = c;
				return 1.0f;
			}
			c = c + 1.0f;
		}
		r = r + 1.0f;
		c = 0.0f;
	}
	return 0.0f;
}

// vr_arena_test.qc:5074
void VR_AT40_ClearDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_ClearDrops);
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		bi::remove (Ent (e));
		e = nx;
	}
}

// vr_arena_test.qc:5085
void VR_AT40_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (0.0f, qstr::test_40_needs_the_arena_running);
		qc::VR_AT_End ();
		return;
	}
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, qstr::test_40_needs_a_player);
		qc::VR_AT_End ();
		return;
	}
	// (no flare gun drawn as a second weapon: the drop is the given one)
	bi::cvar_set (qstr::vr_agrunt_flaregun, qstr::n0);
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
	G->vr_at40_row = 0.0f;
	G->vr_at40_code = 0.0f;
	G->vr_at40_cases = 0.0f;
	G->vr_at40_taken = 0.0f;
	G->vr_at_step = 0.0f;
	G->vr_at_until = G->time + 240.0f;
}

// vr_arena_test.qc:5100
void VR_AT40_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_Frame);
	float t1 = F (77518); // (read before written on a path: the VM's slot)
	float t0;
	int name;
	int p = qc::VR_PlayerAlive ().ofs ();
	if (!p)
	{
		qc::VR_AT_Check (0.0f, qstr::the_player_died);
		qc::VR_AT_End ();
		return;
	}
	int keep = G->self.ofs ();
	if (G->vr_at_step == 0.0f)
	{
		if (!QI (qc::VR_AT40_Next ()))
		{
			bi::dprint (bi::sprintf (qstr::arena_t40_g_codes_tried_g, G->vr_at40_cases, G->vr_at40_taken));
			t0 = (G->vr_at40_cases > 0.0f) && (G->vr_at40_taken == G->vr_at40_cases);
			bi::sprintf (qstr::every_weapon_of_the_schedule_a, G->vr_at40_taken, G->vr_at40_cases);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			qc::VR_AT_End ();
			return;
		}
		G->vr_at40_cases = G->vr_at40_cases + 1.0f;
		qc::VR_AT40_ClearDrops ();
		qc::VR_AG_Decode (G->vr_at40_code);
		float wid = G->vr_ag_dec_wid;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		int g_ = bi::spawn ().ofs ();
		G->self = Ent (g_);
		Ent (g_).set (&qfields::classname, qstr::monster_army);
		float slot = (G->vr_at40_cases - (5.0f * qbi::floor (G->vr_at40_cases / 5.0f))) - 2.0f;
		bi::setorigin (Ent (g_),
		               ((E (p)->origin + (G->v_forward * 128.0f)) + (G->v_right * (56.0f * slot))) +
		                   glm::vec3 (0.0f, 0.0f, 8.0f));
		Ent (g_).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + 180.0f));
		Ent (g_).set (&qfields::weapon, G->vr_at40_code);
		// (as VR_ARENA_SpawnMonster spawns a wave's humanoid: its plan's weapon held)
		G->vr_ar_hold_roll = 1.0f;
		qc::monster_vr_grunt ();
		G->vr_ar_hold_roll = 0.0f;
		G->self = Ent (keep);
		name = qc::VR_ARENA_GunName (G->vr_at40_row).id ();
		bi::dprint (bi::sprintf (qstr::arena_t40_row_g_s_code,
		                         G->vr_at40_row,
		                         name,
		                         G->vr_at40_code,
		                         E (g_)->vr_ag_wid,
		                         E (g_)->vr_ag_prop ? qstr::a_prop_in_its_hand.id () : qstr::nothing.id ()));
		t0 = (E (g_)->vr_ag_wid == wid) && (E (g_)->vr_ag_prop != G->world);
		bi::sprintf (qstr::s_code_g_a_grunt_given, name, G->vr_at40_code);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at40_g = Ent (g_);
		G->vr_at40_at = G->time;
		G->vr_at_step = 2.0f;
		return;
	}
	// (felled once it has started: a monster takes no damage before its first think)
	if (G->vr_at_step == 2.0f)
	{
		int f = G->vr_at40_g.ofs ();
		if ((E (f)->takedamage == qk::DAMAGE_NO) && (G->time < (G->vr_at40_at + 2.0f)))
		{
			return;
		}
		G->vr_at40_org = E (f)->origin;
		qc::T_Damage (Ent (f), Ent (p), Ent (p), E (f)->health + 20.0f);
		// (a blow it shrugged off: again next frame)
		if ((E (f)->health > 0.0f) && (G->time < (G->vr_at40_at + 2.0f)))
		{
			return;
		}
		t0 = E (f)->health <= 0.0f;
		I (OFS_RETURN) = qc::VR_ARENA_GunName (G->vr_at40_row).id ();
		bi::sprintf (qstr::s_code_g_its_grunt_felled, F (OFS_RETURN), G->vr_at40_code, E (f)->health);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at40_at = G->time;
		G->vr_at_step = 1.0f;
		return;
	}
	name = qc::VR_ARENA_GunName (G->vr_at40_row).id ();
	// (a gun: its trigger held a frame at a time until it fires, as a hand holds it)
	if (G->vr_at_step == 3.0f)
	{
		G->self = Ent (p);
		qc::W_Attack ();
		G->self = Ent (keep);
		float now = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
		if ((now >= G->vr_at40_clip) && (G->time < (G->vr_at40_at + 1.5f)))
		{
			return;
		}
		bi::dprint (bi::sprintf (qstr::arena_t40_s_fired_g_g, name, G->vr_at40_clip, now));
		t0 = now < G->vr_at40_clip;
		bi::sprintf (qstr::s_fires_in_the_player_s, name, G->vr_at40_clip, now);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		if (now < G->vr_at40_clip)
		{
			G->vr_at40_taken = G->vr_at40_taken + 1.0f;
		}
		qc::VRSetEntWeapon (Ent (p), qk::cVR_MainHand, WID_FIST);
		G->vr_at_step = 0.0f;
		return;
	}
	qc::VR_AG_Decode (G->vr_at40_code);
	float want = G->vr_ag_dec_wid;
	float wantFlags = G->vr_ag_dec_flags;
	int w = G->world.ofs ();
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->weapon == want;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - G->vr_at40_org) < 320.0f;
		}
		if (t0 && t1)
		{
			w = e;
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	if (QCPP_ENOT (w) && G->time < (G->vr_at40_at + 2.0f))
	{
		return;
	}
	G->vr_at_step = 0.0f;
	t0 = w != G->world.ofs ();
	bi::sprintf (qstr::s_code_g_dropped_it_lies, name, G->vr_at40_code);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	if (!w)
	{
		return;
	}
	G->self = Ent (p);
	qc::VR_ClassTest_Take (Ent (w));
	G->self = Ent (keep);
	// float held = VRGetEntWeapon(p, cVR_MainHand);
	float held = E (p)->weapon + (E (p)->weapon2 * 0.0f);
	// float flags = VRGetEntWeaponFlags(p, cVR_MainHand);
	float flags = E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f);
	// float kindMask = QVR_WPNFLAG_SWORD_KIND | QVR_WPNFLAG_USE_SECONDARY_AMMO;
	float kindMask = 3841.0f;
	float ok = (held == want) &&
	           (want != WID_SWORD || (float)((int)flags & (int)kindMask) == (float)((int)wantFlags & (int)kindMask));
	bi::sprintf (qstr::s_code_g_taken_the_main, name, G->vr_at40_code, held, flags);
	qc::VR_AT_Check (ok, Str (QI (F (OFS_RETURN))));
	float cls_ = qc::VR_AG_Class (want);
	if ((ok && (cls_ != VR_AG_CLASS_MELEE)) && (cls_ != VR_AG_CLASS_FISTS))
	{
		G->vr_at40_clip = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
		bi::dprint (bi::sprintf (qstr::arena_t40_s_taken_with_g, name, G->vr_at40_clip));
		float t4 = G->vr_at40_clip > 0.0f;
		bi::sprintf (qstr::s_it_comes_loaded_g, name, G->vr_at40_clip);
		qc::VR_AT_Check (t4, Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::attack_finished, 0.0f);
		G->vr_at40_at = G->time;
		G->vr_at_step = 3.0f;
		return;
	}
	if (ok != 0.0f)
	{
		G->vr_at40_taken = G->vr_at40_taken + 1.0f;
	}
	qc::VRSetEntWeapon (Ent (p), qk::cVR_MainHand, WID_FIST);
}

// vr_arena_test.qc:5213
void VR_ARENA_Test_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Test_Frame);
	int ternary;
	float c = qbi::cvar_hget (G->cvarh_vr_arena_test);
	if (c == 0.0f)
	{
		if (G->vr_at_case != 0.0f)
		{
			qc::VR_AT_Restore ();
			qc::VR_AT_DirBack ();
			qc::VR_AT_SetSkill (G->vr_at_skill0);
			G->vr_at_case = 0.0f;
			bi::dprint (qstr::arena_test_stopped_nl);
		}
		return;
	}
	if (G->vr_at_case == 0.0f)
	{
		G->vr_at_case = c;
		qc::VR_Test_BeginFlags (qstr::arena, qk::VR_TEST_QUIET);
		G->vr_at_step = 0.0f;
		G->vr_at_until = G->time + 30.0f;
		qc::VR_AT_Save ();
		G->vr_at_skill0 = qbi::cvar_hget (G->cvarh_skill);
		qc::VR_AT_SetDefaults ();
		G->vr_at_dir0 = G->ar_dir;
		// (the classic waves: the tests' numbers are theirs)
		if (qc::VR_AT_Classic (c) != 0.0f)
		{
			G->ar_dir = 0.0f;
		}
		if (qc::VR_ARENA_DirOn () != 0.0f)
		{
			ternary = qstr::budget.id ();
		}
		else
		{
			ternary = qstr::classic.id ();
		}
		bi::dprint (bi::sprintf (qstr::arena_test_g_begin_s_director, c, ternary));
		if (c == 1.0f)
		{
			qc::VR_AT_Plans ();
			qc::VR_AT_HookCheck ();
			qc::VR_AT_End ();
			return;
		}
		if (c == 2.0f)
		{
			qc::VR_AT2_Begin ();
			return;
		}
		if (c == 3.0f)
		{
			qc::VR_AT3_Begin ();
			return;
		}
		if (c == 4.0f)
		{
			qc::VR_AT4_Begin ();
			return;
		}
		if (c == 5.0f)
		{
			qc::VR_AT5_Begin ();
			return;
		}
		if (c == 6.0f)
		{
			qc::VR_AT6_Begin ();
			return;
		}
		if (c == 7.0f)
		{
			qc::VR_AT7_Begin ();
			return;
		}
		if (c == 8.0f)
		{
			qc::VR_AT8_Begin ();
			return;
		}
		if (c == 9.0f)
		{
			qc::VR_AT9_Begin ();
			return;
		}
		if (c == 10.0f)
		{
			qc::VR_AT10_Begin ();
			return;
		}
		if (c == 11.0f)
		{
			qc::VR_AT11_Begin ();
			return;
		}
		if (c == 12.0f)
		{
			qc::VR_AT12_Run ();
			return;
		}
		if (c == 13.0f)
		{
			qc::VR_AT13_Begin ();
			return;
		}
		if (c == 14.0f)
		{
			qc::VR_AT14_Begin ();
			return;
		}
		if (c == 15.0f)
		{
			qc::VR_AT15_Begin ();
			return;
		}
		if (c == 16.0f)
		{
			qc::VR_AT16_Begin ();
			return;
		}
		if (c == 17.0f)
		{
			qc::VR_AT17_Run ();
			qc::VR_AT_End ();
			return;
		}
		// (its frame: once the strip has been)
		if (c == 18.0f)
		{
			return;
		}
		if (c == 19.0f)
		{
			qc::VR_AT19_Begin ();
			return;
		}
		if (c == 30.0f)
		{
			qc::VR_AT30_Begin ();
			return;
		}
		if (c == 31.0f)
		{
			qc::VR_AT31_Run ();
			qc::VR_AT_End ();
			return;
		}
		if (c == 32.0f)
		{
			qc::VR_AT32_Begin ();
			return;
		}
		if (c == 33.0f)
		{
			qc::VR_AT33_Run ();
			qc::VR_AT_End ();
			return;
		}
		if (c == 34.0f)
		{
			qc::VR_AT34_Run ();
			qc::VR_AT_End ();
			return;
		}
		if (c == 35.0f)
		{
			qc::VR_AT35_Begin ();
			return;
		}
		if (c == 36.0f)
		{
			qc::VR_AT36_Begin ();
			return;
		}
		if (c == 37.0f)
		{
			qc::VR_AT37_Begin ();
			return;
		}
		if (c == 38.0f)
		{
			qc::VR_AT38_Begin ();
			return;
		}
		if (c == 39.0f)
		{
			qc::VR_AT39_Begin ();
			return;
		}
		if (c == 40.0f)
		{
			qc::VR_AT40_Begin ();
			return;
		}
		if (c == 41.0f)
		{
			qc::VR_AT41_Begin ();
			return;
		}
		if (c == 42.0f)
		{
			qc::VR_AT42_Begin ();
			return;
		}
		if (c == 43.0f)
		{
			qc::VR_AT43_Begin ();
			return;
		}
		// if(c == 44) { VR_AT44_Begin(); return; } // (vr_arena_coop_test.cpp)
		if (c == 44.0f)
		{
			qc::VR_AT44_Begin ();
			return;
		}
		// if(c == 45) { VR_AT45_Begin(); return; } // (vr_arena_coop_test.cpp)
		if (c == 45.0f)
		{
			qc::VR_AT45_Begin ();
			return;
		}
		// if(c == 46) { VR_AT46_Begin(); return; } // (vr_arena_ogre_test.cpp)
		if (c == 46.0f)
		{
			qc::VR_AT46_Begin ();
			return;
		}
		qc::VR_AT_Check (0.0f, qstr::no_such_arena_test);
		qc::VR_AT_End ();
		return;
	}
	// (a different case asked for while one runs: the running one finishes)
	if (G->vr_at_case != c)
	{
		return;
	}
	if (G->time > G->vr_at_until)
	{
		qc::VR_AT_Check (0.0f, qstr::the_test_timed_out);
		qc::VR_AT_End ();
		return;
	}
	if (G->vr_at_case == 2.0f)
	{
		qc::VR_AT2_Frame ();
		return;
	}
	if (G->vr_at_case == 3.0f)
	{
		qc::VR_AT3_Frame ();
		return;
	}
	if (G->vr_at_case == 4.0f)
	{
		qc::VR_AT4_Frame ();
		return;
	}
	if (G->vr_at_case == 5.0f)
	{
		qc::VR_AT5_Frame ();
		return;
	}
	if (G->vr_at_case == 6.0f)
	{
		qc::VR_AT6_Frame ();
		return;
	}
	if (G->vr_at_case == 7.0f)
	{
		qc::VR_AT7_Frame ();
		return;
	}
	if (G->vr_at_case == 8.0f)
	{
		qc::VR_AT8_Frame ();
		return;
	}
	if (G->vr_at_case == 9.0f)
	{
		qc::VR_AT9_Frame ();
		return;
	}
	if (G->vr_at_case == 10.0f)
	{
		qc::VR_AT10_Frame ();
		return;
	}
	if (G->vr_at_case == 11.0f)
	{
		qc::VR_AT11_Frame ();
		return;
	}
	if (G->vr_at_case == 12.0f)
	{
		qc::VR_AT12_Frame ();
		return;
	}
	if (G->vr_at_case == 13.0f)
	{
		qc::VR_AT13_Frame ();
		return;
	}
	if (G->vr_at_case == 14.0f)
	{
		qc::VR_AT14_Frame ();
		return;
	}
	if (G->vr_at_case == 15.0f)
	{
		qc::VR_AT15_Frame ();
		return;
	}
	if (G->vr_at_case == 16.0f)
	{
		qc::VR_AT16_Frame ();
		return;
	}
	if (G->vr_at_case == 18.0f)
	{
		qc::VR_AT18_Frame ();
		return;
	}
	if (G->vr_at_case == 19.0f)
	{
		qc::VR_AT19_Frame ();
		return;
	}
	if (G->vr_at_case == 30.0f)
	{
		qc::VR_AT30_Frame ();
		return;
	}
	if (G->vr_at_case == 32.0f)
	{
		qc::VR_AT32_Frame ();
		return;
	}
	if (G->vr_at_case == 35.0f)
	{
		qc::VR_AT35_Frame ();
		return;
	}
	if (G->vr_at_case == 36.0f)
	{
		qc::VR_AT36_Frame ();
		return;
	}
	if (G->vr_at_case == 37.0f)
	{
		qc::VR_AT37_Frame ();
		return;
	}
	if (G->vr_at_case == 38.0f)
	{
		qc::VR_AT38_Frame ();
		return;
	}
	if (G->vr_at_case == 39.0f)
	{
		qc::VR_AT39_Frame ();
		return;
	}
	if (G->vr_at_case == 40.0f)
	{
		qc::VR_AT40_Frame ();
		return;
	}
	if (G->vr_at_case == 41.0f)
	{
		qc::VR_AT41_Frame ();
		return;
	}
	if (G->vr_at_case == 42.0f)
	{
		qc::VR_AT42_Frame ();
		return;
	}
	if (G->vr_at_case == 43.0f)
	{
		qc::VR_AT43_Frame ();
		return;
	}
	if (G->vr_at_case == 44.0f)
	{
		qc::VR_AT44_Frame ();
		return;
	}
	if (G->vr_at_case == 45.0f)
	{
		qc::VR_AT45_Frame ();
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
