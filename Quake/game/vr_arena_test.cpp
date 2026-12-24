// vr_arena_test.cpp -- the game code of QuakeC's vr_arena_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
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

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int VR_AT_CVARS_ = 45444;
constexpr int vr_at_keep = 45325;
constexpr int vr_at12_cnt = 45676;
constexpr int vr_at12_first = 45642;
constexpr int vr_at12_npool = 45744;
constexpr int vr_at12_ntr = 45710;
constexpr int vr_at15_pick = 45812;
constexpr int at32_plan = 45890;
constexpr int at32_seen = 45897;
constexpr int at36_sum_level = 45944;
constexpr int at36_sum_arrive = 45952;
constexpr int at36_sum_stall = 45960;
constexpr int at36_capped = 45968;
constexpr int at36_nolevel = 45976;
constexpr int at41_sum_level = 46006;
constexpr int at41_sum_arrive = 46021;
constexpr int at41_sum_stall = 46036;
constexpr int at41_capped = 46051;
constexpr int vr_at42_g = 46156;
constexpr int vr_at42_wid = 46168;
constexpr int vr_at42_at = 46159;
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
namespace qb
{
} // namespace qb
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
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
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

// vr_arena_test.qc:91
void ArrayGet_VR_AT_CVARS (float __indexg)
{
	QCPP_ENTERF (25159);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 37.0f)
		{
			if (__indexg < 19.0f)
			{
				if (__indexg < 10.0f)
				{
					if (__indexg < 5.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::VR_AT_CVARS_);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::VR_AT_CVARS_ + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::VR_AT_CVARS_ + 2);
							return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG (g::VR_AT_CVARS_ + 3);
							return;
						}
					}
					if (__indexg < 7.0f)
					{
						if (__indexg < 5.0f)
						{
							QCPP_RETURNG (g::VR_AT_CVARS_ + 4);
							return;
						}
						if (__indexg < 6.0f)
						{
							QCPP_RETURNG (g::VR_AT_CVARS_ + 5);
							return;
						}
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 8);
						return;
					}
				}
				if (__indexg < 14.0f)
				{
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 9);
						return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 11);
						return;
					}
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 12);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 17);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 18);
						return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 19);
						return;
					}
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 21);
						return;
					}
				}
				if (__indexg < 25.0f)
				{
					if (__indexg < 23.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 22);
						return;
					}
					if (__indexg < 24.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 23);
						return;
					}
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 24);
					return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 26);
					return;
				}
			}
			if (__indexg < 32.0f)
			{
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 30);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 35);
				return;
			}
		}
		if (__indexg < 55.0f)
		{
			if (__indexg < 46.0f)
			{
				if (__indexg < 41.0f)
				{
					if (__indexg < 37.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 36);
						return;
					}
					if (__indexg < 38.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 37);
						return;
					}
					if (__indexg < 39.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 38);
						return;
					}
					if (__indexg < 40.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 39);
						return;
					}
				}
				if (__indexg < 43.0f)
				{
					if (__indexg < 41.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 40);
						return;
					}
					if (__indexg < 42.0f)
					{
						QCPP_RETURNG (g::VR_AT_CVARS_ + 41);
						return;
					}
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 42);
					return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 43);
					return;
				}
				if (__indexg < 45.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 44);
					return;
				}
			}
			if (__indexg < 50.0f)
			{
				if (__indexg < 46.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 45);
					return;
				}
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 46);
					return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 47);
					return;
				}
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 48);
					return;
				}
			}
			if (__indexg < 52.0f)
			{
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 49);
					return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 50);
					return;
				}
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 51);
				return;
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 52);
				return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 53);
				return;
			}
		}
		if (__indexg < 64.0f)
		{
			if (__indexg < 59.0f)
			{
				if (__indexg < 55.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 54);
					return;
				}
				if (__indexg < 56.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 55);
					return;
				}
				if (__indexg < 57.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 56);
					return;
				}
				if (__indexg < 58.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 57);
					return;
				}
			}
			if (__indexg < 61.0f)
			{
				if (__indexg < 59.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 58);
					return;
				}
				if (__indexg < 60.0f)
				{
					QCPP_RETURNG (g::VR_AT_CVARS_ + 59);
					return;
				}
			}
			if (__indexg < 61.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 60);
				return;
			}
			if (__indexg < 62.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 61);
				return;
			}
			if (__indexg < 63.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 62);
				return;
			}
		}
		if (__indexg < 68.0f)
		{
			if (__indexg < 64.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 63);
				return;
			}
			if (__indexg < 65.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 64);
				return;
			}
			if (__indexg < 66.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 65);
				return;
			}
			if (__indexg < 67.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 66);
				return;
			}
		}
		if (__indexg < 70.0f)
		{
			if (__indexg < 68.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 67);
				return;
			}
			if (__indexg < 69.0f)
			{
				QCPP_RETURNG (g::VR_AT_CVARS_ + 68);
				return;
			}
		}
		if (__indexg < 70.0f)
		{
			QCPP_RETURNG (g::VR_AT_CVARS_ + 69);
			return;
		}
		if (__indexg < 71.0f)
		{
			QCPP_RETURNG (g::VR_AT_CVARS_ + 70);
			return;
		}
		if (__indexg < 72.0f)
		{
			QCPP_RETURNG (g::VR_AT_CVARS_ + 71);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 72.0f));
	QCPP_RETURNG (g::VR_AT_CVARS_ + 71);
	return;
}

// vr_arena_test.qc:74
void ArraySet_vr_at_keep (float indexs___, float value___)
{
	QCPP_ENTERF (25160);
	// float vr_at_keep[35];    // the cvars the tests set, put back at the end
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 35.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_at_keep[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_at_keep[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_at_keep[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_at_keep[3] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_at_keep[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at_keep[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_at_keep[6] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_at_keep[7] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_at_keep[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_at_keep[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_at_keep[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_at_keep[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_at_keep[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_at_keep[13] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at_keep[14] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_at_keep[15] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_at_keep[16] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 27.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->vr_at_keep[17] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_at_keep[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_at_keep[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_at_keep[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 24.0f)
				{
					if (indexs___ < 22.0f)
					{
						G->vr_at_keep[21] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 23.0f)
					{
						G->vr_at_keep[22] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 24.0f)
				{
					G->vr_at_keep[23] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_at_keep[24] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_at_keep[25] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 27.0f)
				{
					G->vr_at_keep[26] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_at_keep[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_at_keep[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->vr_at_keep[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 33.0f)
			{
				if (indexs___ < 31.0f)
				{
					G->vr_at_keep[30] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 32.0f)
				{
					G->vr_at_keep[31] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 33.0f)
			{
				G->vr_at_keep[32] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 34.0f)
			{
				G->vr_at_keep[33] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 35.0f)
			{
				G->vr_at_keep[34] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:74
void ArrayGet_vr_at_keep (float __indexg)
{
	QCPP_ENTERF (25161);
	// float vr_at_keep[35];    // the cvars the tests set, put back at the end
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_at_keep);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_at_keep + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_at_keep + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_at_keep + 3);
						return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 7);
					return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 11);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 13);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 14);
				return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 16);
				return;
			}
		}
		if (__indexg < 27.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 17);
					return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 20);
					return;
				}
			}
			if (__indexg < 24.0f)
			{
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 21);
					return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::vr_at_keep + 22);
					return;
				}
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 24);
				return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 25);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 26);
				return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 29);
				return;
			}
		}
		if (__indexg < 33.0f)
		{
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 30);
				return;
			}
			if (__indexg < 32.0f)
			{
				QCPP_RETURNG (g::vr_at_keep + 31);
				return;
			}
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG (g::vr_at_keep + 32);
			return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG (g::vr_at_keep + 33);
			return;
		}
		if (__indexg < 35.0f)
		{
			QCPP_RETURNG (g::vr_at_keep + 34);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 35.0f));
	QCPP_RETURNG (g::vr_at_keep + 34);
	return;
}

// vr_arena_test.qc:2612
void ArraySet_vr_at12_first (float indexs___, float value___)
{
	QCPP_ENTERF (25162);
	// float vr_at12_first[AR_T12_ROWS]; // the first wave a row's gun was in a (non-boss) humanoid's hands, over the runs
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 34.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_at12_first[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_at12_first[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_at12_first[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_at12_first[3] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_at12_first[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at12_first[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_at12_first[6] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_at12_first[7] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_at12_first[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_at12_first[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_at12_first[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_at12_first[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_at12_first[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_at12_first[13] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at12_first[14] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_at12_first[15] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_at12_first[16] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->vr_at12_first[17] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_at12_first[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_at12_first[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_at12_first[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_at12_first[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_at12_first[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_at12_first[23] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_at12_first[24] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 30.0f)
			{
				if (indexs___ < 26.0f)
				{
					G->vr_at12_first[25] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_at12_first[26] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_at12_first[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_at12_first[28] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 32.0f)
			{
				if (indexs___ < 30.0f)
				{
					G->vr_at12_first[29] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 31.0f)
				{
					G->vr_at12_first[30] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 32.0f)
			{
				G->vr_at12_first[31] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 33.0f)
			{
				G->vr_at12_first[32] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 34.0f)
			{
				G->vr_at12_first[33] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:2614
void ArraySet_vr_at12_ntr (float indexs___, float value___)
{
	QCPP_ENTERF (25163);
	// float vr_at12_ntr[AR_T12_ROWS];   // over the runs: a row's guns on its trickle waves (eligible .. pool - 1) ...
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 34.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_at12_ntr[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_at12_ntr[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_at12_ntr[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_at12_ntr[3] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_at12_ntr[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at12_ntr[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_at12_ntr[6] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_at12_ntr[7] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_at12_ntr[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_at12_ntr[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_at12_ntr[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_at12_ntr[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_at12_ntr[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_at12_ntr[13] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at12_ntr[14] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_at12_ntr[15] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_at12_ntr[16] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->vr_at12_ntr[17] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_at12_ntr[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_at12_ntr[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_at12_ntr[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_at12_ntr[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_at12_ntr[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_at12_ntr[23] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_at12_ntr[24] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 30.0f)
			{
				if (indexs___ < 26.0f)
				{
					G->vr_at12_ntr[25] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_at12_ntr[26] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_at12_ntr[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_at12_ntr[28] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 32.0f)
			{
				if (indexs___ < 30.0f)
				{
					G->vr_at12_ntr[29] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 31.0f)
				{
					G->vr_at12_ntr[30] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 32.0f)
			{
				G->vr_at12_ntr[31] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 33.0f)
			{
				G->vr_at12_ntr[32] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 34.0f)
			{
				G->vr_at12_ntr[33] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:2615
void ArraySet_vr_at12_npool (float indexs___, float value___)
{
	QCPP_ENTERF (25164);
	// float vr_at12_npool[AR_T12_ROWS]; // ... and in the pool after (up to wave AR_T12_LAST)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 34.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_at12_npool[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_at12_npool[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_at12_npool[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_at12_npool[3] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_at12_npool[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at12_npool[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_at12_npool[6] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_at12_npool[7] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_at12_npool[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_at12_npool[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_at12_npool[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_at12_npool[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_at12_npool[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_at12_npool[13] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at12_npool[14] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_at12_npool[15] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_at12_npool[16] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->vr_at12_npool[17] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_at12_npool[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_at12_npool[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_at12_npool[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_at12_npool[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_at12_npool[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_at12_npool[23] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_at12_npool[24] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 30.0f)
			{
				if (indexs___ < 26.0f)
				{
					G->vr_at12_npool[25] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_at12_npool[26] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_at12_npool[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_at12_npool[28] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 32.0f)
			{
				if (indexs___ < 30.0f)
				{
					G->vr_at12_npool[29] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 31.0f)
				{
					G->vr_at12_npool[30] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 32.0f)
			{
				G->vr_at12_npool[31] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 33.0f)
			{
				G->vr_at12_npool[32] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 34.0f)
			{
				G->vr_at12_npool[33] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:2613
void ArraySet_vr_at12_cnt (float indexs___, float value___)
{
	QCPP_ENTERF (25165);
	// float vr_at12_cnt[AR_T12_ROWS];   // this plan's (non-boss) humanoids holding a row's gun (VR_AT12_Count)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 34.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_at12_cnt[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_at12_cnt[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_at12_cnt[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_at12_cnt[3] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_at12_cnt[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at12_cnt[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_at12_cnt[6] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_at12_cnt[7] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_at12_cnt[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_at12_cnt[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_at12_cnt[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_at12_cnt[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_at12_cnt[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_at12_cnt[13] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at12_cnt[14] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_at12_cnt[15] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_at12_cnt[16] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->vr_at12_cnt[17] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_at12_cnt[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_at12_cnt[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_at12_cnt[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_at12_cnt[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_at12_cnt[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_at12_cnt[23] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_at12_cnt[24] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 30.0f)
			{
				if (indexs___ < 26.0f)
				{
					G->vr_at12_cnt[25] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_at12_cnt[26] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_at12_cnt[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_at12_cnt[28] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 32.0f)
			{
				if (indexs___ < 30.0f)
				{
					G->vr_at12_cnt[29] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 31.0f)
				{
					G->vr_at12_cnt[30] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 32.0f)
			{
				G->vr_at12_cnt[31] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 33.0f)
			{
				G->vr_at12_cnt[32] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 34.0f)
			{
				G->vr_at12_cnt[33] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:2613
void ArrayGet_vr_at12_cnt (float __indexg)
{
	QCPP_ENTERF (25166);
	// float vr_at12_cnt[AR_T12_ROWS];   // this plan's (non-boss) humanoids holding a row's gun (VR_AT12_Count)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_at12_cnt);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_at12_cnt + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_at12_cnt + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_at12_cnt + 3);
						return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 7);
					return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 11);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 13);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 14);
				return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 16);
				return;
			}
		}
		if (__indexg < 26.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 17);
					return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_at12_cnt + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 24);
				return;
			}
		}
		if (__indexg < 30.0f)
		{
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 25);
				return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 26);
				return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 28);
				return;
			}
		}
		if (__indexg < 32.0f)
		{
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 29);
				return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::vr_at12_cnt + 30);
				return;
			}
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG (g::vr_at12_cnt + 31);
			return;
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG (g::vr_at12_cnt + 32);
			return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG (g::vr_at12_cnt + 33);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 34.0f));
	QCPP_RETURNG (g::vr_at12_cnt + 33);
	return;
}

// vr_arena_test.qc:2612
void ArrayGet_vr_at12_first (float __indexg)
{
	QCPP_ENTERF (25167);
	// float vr_at12_first[AR_T12_ROWS]; // the first wave a row's gun was in a (non-boss) humanoid's hands, over the runs
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_at12_first);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_at12_first + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_at12_first + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_at12_first + 3);
						return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 7);
					return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 11);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 13);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 14);
				return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 16);
				return;
			}
		}
		if (__indexg < 26.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 17);
					return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_at12_first + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 24);
				return;
			}
		}
		if (__indexg < 30.0f)
		{
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 25);
				return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 26);
				return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 28);
				return;
			}
		}
		if (__indexg < 32.0f)
		{
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 29);
				return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::vr_at12_first + 30);
				return;
			}
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG (g::vr_at12_first + 31);
			return;
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG (g::vr_at12_first + 32);
			return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG (g::vr_at12_first + 33);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 34.0f));
	QCPP_RETURNG (g::vr_at12_first + 33);
	return;
}

// vr_arena_test.qc:2615
void ArrayGet_vr_at12_npool (float __indexg)
{
	QCPP_ENTERF (25168);
	// float vr_at12_npool[AR_T12_ROWS]; // ... and in the pool after (up to wave AR_T12_LAST)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_at12_npool);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_at12_npool + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_at12_npool + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_at12_npool + 3);
						return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 7);
					return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 11);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 13);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 14);
				return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 16);
				return;
			}
		}
		if (__indexg < 26.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 17);
					return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_at12_npool + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 24);
				return;
			}
		}
		if (__indexg < 30.0f)
		{
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 25);
				return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 26);
				return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 28);
				return;
			}
		}
		if (__indexg < 32.0f)
		{
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 29);
				return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::vr_at12_npool + 30);
				return;
			}
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG (g::vr_at12_npool + 31);
			return;
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG (g::vr_at12_npool + 32);
			return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG (g::vr_at12_npool + 33);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 34.0f));
	QCPP_RETURNG (g::vr_at12_npool + 33);
	return;
}

// vr_arena_test.qc:2614
void ArrayGet_vr_at12_ntr (float __indexg)
{
	QCPP_ENTERF (25169);
	// float vr_at12_ntr[AR_T12_ROWS];   // over the runs: a row's guns on its trickle waves (eligible .. pool - 1) ...
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_at12_ntr);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_at12_ntr + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_at12_ntr + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_at12_ntr + 3);
						return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 7);
					return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 11);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 13);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 14);
				return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 16);
				return;
			}
		}
		if (__indexg < 26.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 17);
					return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_at12_ntr + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 24);
				return;
			}
		}
		if (__indexg < 30.0f)
		{
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 25);
				return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 26);
				return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 28);
				return;
			}
		}
		if (__indexg < 32.0f)
		{
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 29);
				return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::vr_at12_ntr + 30);
				return;
			}
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG (g::vr_at12_ntr + 31);
			return;
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG (g::vr_at12_ntr + 32);
			return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG (g::vr_at12_ntr + 33);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 34.0f));
	QCPP_RETURNG (g::vr_at12_ntr + 33);
	return;
}

// vr_arena_test.qc:2952
void ArraySet_vr_at15_pick (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (25170);
	// vector vr_at15_pick[18];         // three seeds' picks (AR_T15_PICKS each)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 18.0f))
		{
			if (indexs___ < 10.0f)
			{
				if (indexs___ < 5.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_at15_pick[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_at15_pick[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_at15_pick[2] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 4.0f)
					{
						G->vr_at15_pick[3] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 7.0f)
				{
					if (indexs___ < 5.0f)
					{
						G->vr_at15_pick[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_at15_pick[5] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 7.0f)
				{
					G->vr_at15_pick[6] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 8.0f)
				{
					G->vr_at15_pick[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_at15_pick[8] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 14.0f)
			{
				if (indexs___ < 10.0f)
				{
					G->vr_at15_pick[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_at15_pick[10] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 12.0f)
				{
					G->vr_at15_pick[11] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 13.0f)
				{
					G->vr_at15_pick[12] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 16.0f)
			{
				if (indexs___ < 14.0f)
				{
					G->vr_at15_pick[13] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 15.0f)
				{
					G->vr_at15_pick[14] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 16.0f)
			{
				G->vr_at15_pick[15] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 17.0f)
			{
				G->vr_at15_pick[16] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 18.0f)
			{
				G->vr_at15_pick[17] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:2952
void ArrayGet_vr_at15_pick (float __indexg)
{
	QCPP_ENTERF (25171);
	// vector vr_at15_pick[18];         // three seeds' picks (AR_T15_PICKS each)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 10.0f)
		{
			if (__indexg < 5.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_at15_pick);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_at15_pick + 3);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_at15_pick + 6);
					return;
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::vr_at15_pick + 9);
					return;
				}
			}
			if (__indexg < 7.0f)
			{
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_at15_pick + 12);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_at15_pick + 15);
					return;
				}
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_at15_pick + 18);
				return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_at15_pick + 21);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_at15_pick + 24);
				return;
			}
		}
		if (__indexg < 14.0f)
		{
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_at15_pick + 27);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_at15_pick + 30);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::vr_at15_pick + 33);
				return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::vr_at15_pick + 36);
				return;
			}
		}
		if (__indexg < 16.0f)
		{
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG (g::vr_at15_pick + 39);
				return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_at15_pick + 42);
				return;
			}
		}
		if (__indexg < 16.0f)
		{
			QCPP_RETURNG (g::vr_at15_pick + 45);
			return;
		}
		if (__indexg < 17.0f)
		{
			QCPP_RETURNG (g::vr_at15_pick + 48);
			return;
		}
		if (__indexg < 18.0f)
		{
			QCPP_RETURNG (g::vr_at15_pick + 51);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 18.0f));
	QCPP_RETURNG (g::vr_at15_pick + 51);
	return;
}

// vr_arena_test.qc:3456
void ArraySet_at32_plan (float indexs___, float value___)
{
	QCPP_ENTERF (25172);
	// float at32_plan[7];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 7.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at32_plan[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->at32_plan[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->at32_plan[2] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->at32_plan[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->at32_plan[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->at32_plan[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->at32_plan[6] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3457
void ArraySet_at32_seen (float indexs___, float value___)
{
	QCPP_ENTERF (25173);
	// float at32_seen[7];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 7.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at32_seen[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->at32_seen[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->at32_seen[2] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->at32_seen[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->at32_seen[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->at32_seen[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->at32_seen[6] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3456
void ArrayGet_at32_plan (float __indexg)
{
	QCPP_ENTERF (25174);
	// float at32_plan[7];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::at32_plan);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::at32_plan + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::at32_plan + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::at32_plan + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::at32_plan + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::at32_plan + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::at32_plan + 6);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 7.0f));
	QCPP_RETURNG (g::at32_plan + 6);
	return;
}

// vr_arena_test.qc:3457
void ArrayGet_at32_seen (float __indexg)
{
	QCPP_ENTERF (25175);
	// float at32_seen[7];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::at32_seen);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::at32_seen + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::at32_seen + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::at32_seen + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::at32_seen + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::at32_seen + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::at32_seen + 6);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 7.0f));
	QCPP_RETURNG (g::at32_seen + 6);
	return;
}

// vr_arena_test.qc:3739
void ArraySet_at36_sum_level (float indexs___, float value___)
{
	QCPP_ENTERF (25176);
	// float at36_sum_level[8];        // per kind and direction: kind * 2 + dir
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at36_sum_level[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->at36_sum_level[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->at36_sum_level[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->at36_sum_level[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->at36_sum_level[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->at36_sum_level[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->at36_sum_level[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->at36_sum_level[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3740
void ArraySet_at36_sum_arrive (float indexs___, float value___)
{
	QCPP_ENTERF (25177);
	// float at36_sum_arrive[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at36_sum_arrive[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->at36_sum_arrive[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->at36_sum_arrive[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->at36_sum_arrive[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->at36_sum_arrive[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->at36_sum_arrive[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->at36_sum_arrive[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->at36_sum_arrive[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3741
void ArraySet_at36_sum_stall (float indexs___, float value___)
{
	QCPP_ENTERF (25178);
	// float at36_sum_stall[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at36_sum_stall[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->at36_sum_stall[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->at36_sum_stall[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->at36_sum_stall[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->at36_sum_stall[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->at36_sum_stall[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->at36_sum_stall[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->at36_sum_stall[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3742
void ArraySet_at36_capped (float indexs___, float value___)
{
	QCPP_ENTERF (25179);
	// float at36_capped[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at36_capped[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->at36_capped[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->at36_capped[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->at36_capped[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->at36_capped[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->at36_capped[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->at36_capped[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->at36_capped[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3743
void ArraySet_at36_nolevel (float indexs___, float value___)
{
	QCPP_ENTERF (25180);
	// float at36_nolevel[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->at36_nolevel[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->at36_nolevel[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->at36_nolevel[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->at36_nolevel[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->at36_nolevel[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->at36_nolevel[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->at36_nolevel[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->at36_nolevel[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3739
void ArrayGet_at36_sum_level (float __indexg)
{
	QCPP_ENTERF (25181);
	// float at36_sum_level[8];        // per kind and direction: kind * 2 + dir
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::at36_sum_level);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::at36_sum_level + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::at36_sum_level + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::at36_sum_level + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::at36_sum_level + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::at36_sum_level + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::at36_sum_level + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::at36_sum_level + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::at36_sum_level + 7);
	return;
}

// vr_arena_test.qc:3740
void ArrayGet_at36_sum_arrive (float __indexg)
{
	QCPP_ENTERF (25182);
	// float at36_sum_arrive[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::at36_sum_arrive);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::at36_sum_arrive + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::at36_sum_arrive + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::at36_sum_arrive + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::at36_sum_arrive + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::at36_sum_arrive + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::at36_sum_arrive + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::at36_sum_arrive + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::at36_sum_arrive + 7);
	return;
}

// vr_arena_test.qc:3741
void ArrayGet_at36_sum_stall (float __indexg)
{
	QCPP_ENTERF (25183);
	// float at36_sum_stall[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::at36_sum_stall);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::at36_sum_stall + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::at36_sum_stall + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::at36_sum_stall + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::at36_sum_stall + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::at36_sum_stall + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::at36_sum_stall + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::at36_sum_stall + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::at36_sum_stall + 7);
	return;
}

// vr_arena_test.qc:3742
void ArrayGet_at36_capped (float __indexg)
{
	QCPP_ENTERF (25184);
	// float at36_capped[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::at36_capped);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::at36_capped + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::at36_capped + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::at36_capped + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::at36_capped + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::at36_capped + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::at36_capped + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::at36_capped + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::at36_capped + 7);
	return;
}

// vr_arena_test.qc:3743
void ArrayGet_at36_nolevel (float __indexg)
{
	QCPP_ENTERF (25185);
	// float at36_nolevel[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::at36_nolevel);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::at36_nolevel + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::at36_nolevel + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::at36_nolevel + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::at36_nolevel + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::at36_nolevel + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::at36_nolevel + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::at36_nolevel + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::at36_nolevel + 7);
	return;
}

// vr_arena_test.qc:3953
void ArraySet_at41_sum_level (float indexs___, float value___)
{
	QCPP_ENTERF (25186);
	// float at41_sum_level[15];       // per kind and direction: kind * 3 + dir
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->at41_sum_level[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->at41_sum_level[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->at41_sum_level[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->at41_sum_level[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->at41_sum_level[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->at41_sum_level[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->at41_sum_level[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->at41_sum_level[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->at41_sum_level[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->at41_sum_level[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->at41_sum_level[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->at41_sum_level[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->at41_sum_level[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->at41_sum_level[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->at41_sum_level[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3954
void ArraySet_at41_sum_arrive (float indexs___, float value___)
{
	QCPP_ENTERF (25187);
	// float at41_sum_arrive[15];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->at41_sum_arrive[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->at41_sum_arrive[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->at41_sum_arrive[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->at41_sum_arrive[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->at41_sum_arrive[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->at41_sum_arrive[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->at41_sum_arrive[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->at41_sum_arrive[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->at41_sum_arrive[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->at41_sum_arrive[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->at41_sum_arrive[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->at41_sum_arrive[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->at41_sum_arrive[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->at41_sum_arrive[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->at41_sum_arrive[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3955
void ArraySet_at41_sum_stall (float indexs___, float value___)
{
	QCPP_ENTERF (25188);
	// float at41_sum_stall[15];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->at41_sum_stall[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->at41_sum_stall[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->at41_sum_stall[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->at41_sum_stall[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->at41_sum_stall[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->at41_sum_stall[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->at41_sum_stall[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->at41_sum_stall[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->at41_sum_stall[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->at41_sum_stall[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->at41_sum_stall[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->at41_sum_stall[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->at41_sum_stall[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->at41_sum_stall[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->at41_sum_stall[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3956
void ArraySet_at41_capped (float indexs___, float value___)
{
	QCPP_ENTERF (25189);
	// float at41_capped[15];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->at41_capped[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->at41_capped[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->at41_capped[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->at41_capped[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->at41_capped[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->at41_capped[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->at41_capped[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->at41_capped[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->at41_capped[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->at41_capped[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->at41_capped[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->at41_capped[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->at41_capped[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->at41_capped[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->at41_capped[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:3953
void ArrayGet_at41_sum_level (float __indexg)
{
	QCPP_ENTERF (25190);
	// float at41_sum_level[15];       // per kind and direction: kind * 3 + dir
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::at41_sum_level);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::at41_sum_level + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::at41_sum_level + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::at41_sum_level + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::at41_sum_level + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::at41_sum_level + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::at41_sum_level + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::at41_sum_level + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::at41_sum_level + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::at41_sum_level + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::at41_sum_level + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::at41_sum_level + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::at41_sum_level + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::at41_sum_level + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::at41_sum_level + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::at41_sum_level + 14);
	return;
}

// vr_arena_test.qc:3954
void ArrayGet_at41_sum_arrive (float __indexg)
{
	QCPP_ENTERF (25191);
	// float at41_sum_arrive[15];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::at41_sum_arrive);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::at41_sum_arrive + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::at41_sum_arrive + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::at41_sum_arrive + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::at41_sum_arrive + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::at41_sum_arrive + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::at41_sum_arrive + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::at41_sum_arrive + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::at41_sum_arrive + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::at41_sum_arrive + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::at41_sum_arrive + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::at41_sum_arrive + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::at41_sum_arrive + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::at41_sum_arrive + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::at41_sum_arrive + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::at41_sum_arrive + 14);
	return;
}

// vr_arena_test.qc:3955
void ArrayGet_at41_sum_stall (float __indexg)
{
	QCPP_ENTERF (25192);
	// float at41_sum_stall[15];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::at41_sum_stall);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::at41_sum_stall + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::at41_sum_stall + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::at41_sum_stall + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::at41_sum_stall + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::at41_sum_stall + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::at41_sum_stall + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::at41_sum_stall + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::at41_sum_stall + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::at41_sum_stall + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::at41_sum_stall + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::at41_sum_stall + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::at41_sum_stall + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::at41_sum_stall + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::at41_sum_stall + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::at41_sum_stall + 14);
	return;
}

// vr_arena_test.qc:3956
void ArrayGet_at41_capped (float __indexg)
{
	QCPP_ENTERF (25193);
	// float at41_capped[15];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::at41_capped);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::at41_capped + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::at41_capped + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::at41_capped + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::at41_capped + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::at41_capped + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::at41_capped + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::at41_capped + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::at41_capped + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::at41_capped + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::at41_capped + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::at41_capped + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::at41_capped + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::at41_capped + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::at41_capped + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::at41_capped + 14);
	return;
}

// vr_arena_test.qc:4917
void ArraySet_vr_at42_wid (float indexs___, float value___)
{
	QCPP_ENTERF (25194);
	// float vr_at42_wid[3];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_at42_wid[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_at42_wid[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_at42_wid[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:4915
void ArraySet_vr_at42_g (float indexs___, int value___)
{
	QCPP_ENTERF (25195);
	// entity vr_at42_g[3];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_at42_g[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_at42_g[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_at42_g[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:4915
void ArrayGet_vr_at42_g (float __indexg)
{
	QCPP_ENTERF (25196);
	// entity vr_at42_g[3];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_at42_g);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_at42_g + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_at42_g + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_at42_g + 2);
	return;
}

// vr_arena_test.qc:4917
void ArrayGet_vr_at42_wid (float __indexg)
{
	QCPP_ENTERF (25197);
	// float vr_at42_wid[3];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_at42_wid);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_at42_wid + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_at42_wid + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_at42_wid + 2);
	return;
}

// vr_arena_test.qc:4916
void ArraySet_vr_at42_at (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (25198);
	// vector vr_at42_at[3]; // where each fell
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_at42_at[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_at42_at[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_at42_at[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:4916
void ArrayGet_vr_at42_at (float __indexg)
{
	QCPP_ENTERF (25199);
	// vector vr_at42_at[3]; // where each fell
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_at42_at);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_at42_at + 3);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_at42_at + 6);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_at42_at + 6);
	return;
}


// vr_arena_test.qc:132
void VR_AT_Save ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Save);
	float i;
	// for(i = 0; i < VR_AT_NCVARS; i++) { vr_at_keep[i] = cvar(VR_AT_CVARS[i].name); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ad_RND_OFFSET))
			break;
		qc::ArraySet_vr_at_keep (i, bi::cvar (Str (QI ((qc::ArrayGet_VR_AT_CVARS (i * 2.0f), F (OFS_RETURN))))));
		i = i + 1.0f;
	}
	// }
}

// vr_arena_test.qc:138
void VR_AT_Restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Restore);
	float i, t0;
	// for(i = 0; i < VR_AT_NCVARS; i++) { cvar_set(VR_AT_CVARS[i].name, ftos(vr_at_keep[i])); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ad_RND_OFFSET))
			break;
		qc::ArrayGet_VR_AT_CVARS (i * 2.0f);
		t0 = F (OFS_RETURN);
		bi::cvar_set (Str (QI (t0)), Str (QI (bi::ftos ((qc::ArrayGet_vr_at_keep (i), F (OFS_RETURN))).bits ())));
		i = i + 1.0f;
	}
	// }
}

// vr_arena_test.qc:146
void VR_AT_SetSkill (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_SetSkill);
	// cvar_set("skill", ftos(xSkill));
	bi::cvar_set (qstr::skill, Str (QI (bi::ftos (xSkill).bits ())));
	// skill = xSkill;
	G->skill = xSkill;
	// }
}

// vr_arena_test.qc:153
void VR_AT_SetDefaults ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_SetDefaults);
	float i, t0;
	// for(i = 0; i < VR_AT_NCVARS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ad_RND_OFFSET))
			break;
		// if(VR_AT_CVARS[i].value != "") { cvar_set(VR_AT_CVARS[i].name, VR_AT_CVARS[i].value); }
		t0 = QCPP_SNE ((qc::ArrayGet_VR_AT_CVARS ((i * 2.0f) + 1.0f), I (OFS_RETURN)), qstr::empty);
		if (QI (t0))
		{
			qc::ArrayGet_VR_AT_CVARS (i * 2.0f);
			F (OFS_PARM0) = (i * 2.0f) + 1.0f;
			t0 = F (OFS_RETURN);
			QCPP_CALL (751752, 1, qct::ArrayGet_VR_AT_CVARS);
			bi::cvar_set (Str (QI (t0)), Str (QI (F (OFS_RETURN))));
		}
		// }
		i = i + 1.0f;
	}
	// VR_AT_SetSkill(1); // (Normal, where the skill's factor is exactly 1: every family's own numbers mean the cvars)
	qc::VR_AT_SetSkill (1.0f);
	// }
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
	// VR_Test_VerdictPart(sprintf("test %g over:", vr_at_case));
	bi::sprintf (qstr::test_g_over, G->vr_at_case);
	qc::VR_Test_VerdictPart (Str (QI (F (OFS_RETURN))));
	// VR_AT_Restore();
	qc::VR_AT_Restore ();
	// VR_AT_DirBack();
	qc::VR_AT_DirBack ();
	// VR_AT_SetSkill(vr_at_skill0);
	qc::VR_AT_SetSkill (G->vr_at_skill0);
	// cvar_set("vr_arena_test", "0");
	bi::cvar_set (qstr::vr_arena_test, qstr::n0);
	// vr_at_case = 0;
	G->vr_at_case = 0.0f;
	// }
}

// vr_arena_test.qc:185
float VR_AT_CountKind (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_CountKind);
	float n, i;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_kind[i] == xKind) { n = n + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		t0 = (qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)) == xKind;
		if (t0)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:192
float VR_AT_IsHumanoid (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_IsHumanoid);
	// float(float xKind) VR_AT_IsHumanoid = { return xKind == AR_SP_GRUNT || xKind == AR_SP_ENFORCER; }
	return (xKind == G->cVR_OffHand) || (xKind == G->TRUE_);
}

// vr_arena_test.qc:196
float VR_AT_HumanoidMaxTier ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HumanoidMaxTier);
	float m, i, t, t0;
	// float m = 0;
	m = 0.0f;
	// for(i = 0; i < ar_plan_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		// if(!VR_AT_IsHumanoid(ar_plan_kind[i])) { continue; }
		t0 = qc::VR_AT_IsHumanoid ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)));
		if (!QI (t0))
		{
			// float t = VR_ARENA_WeaponTier(ar_plan_kind[i], ar_plan_gun[i]);
		}
		else
		{
			qc::ArrayGet_ar_plan_kind (i);
			t0 = F (OFS_RETURN);
			qc::ArrayGet_ar_plan_gun (i);
			t = qc::VR_ARENA_WeaponTier (t0, F (OFS_RETURN));
			// if(t > m) { m = t; }
			if (t > m)
			{
				m = t;
			}
			// }
		}
		i = i + 1.0f;
	}
	// return m;
	return m;
}

// vr_arena_test.qc:209
float VR_AT_HumanoidCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HumanoidCount);
	float n, i;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_kind[i] == AR_SP_GRUNT) { n = n + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		qc::ArrayGet_ar_plan_kind (i);
		if (F (OFS_RETURN) == G->cVR_OffHand)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:217
float VR_AT_BossCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_BossCount);
	float n, i;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_boss[i]) { n = n + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		t0 = (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)) != 0.0f;
		if (t0)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:226
float VR_AT_GunCount (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunCount);
	float n, j, t0;
	bool t1;
	// float n = 0;
	n = 0.0f;
	// for(j = 0; j < ar_plan_n; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(j < G->ar_plan_n))
			break;
		// if(VR_AT_IsHumanoid(ar_plan_kind[j]) && !ar_plan_boss[j] && ar_plan_gun[j] == xWid) { n = n + 1; }
		t0 = qc::VR_AT_IsHumanoid ((qc::ArrayGet_ar_plan_kind (j), F (OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = !(qc::ArrayGet_ar_plan_boss (j), F (OFS_RETURN));
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (qc::ArrayGet_ar_plan_gun (j), F (OFS_RETURN)) == xWid;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
		}
		// }
		j = j + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:251
float VR_AT_OffSchedule (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_OffSchedule);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float bad, j, i, ok;
	bool t0;
	// float bad = 0;
	bad = 0.0f;
	// for(j = 0; j < ar_plan_n; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(j < G->ar_plan_n))
			break;
		// if(!VR_AT_IsHumanoid(ar_plan_kind[j]) || ar_plan_boss[j] || ar_plan_gun[j] == AR_FIST) { continue; }
		t0 = !qc::VR_AT_IsHumanoid ((qc::ArrayGet_ar_plan_kind (j), F (OFS_RETURN)));
		if (!t0)
		{
			qc::ArrayGet_ar_plan_boss (j);
		}
		t0 = t0 || F (OFS_RETURN);
		if (!t0)
		{
			qc::ArrayGet_ar_plan_gun (j);
			t1 = F (OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
		}
		if (t0 || t1)
		{
			// if(xWave == 2 && ar_plan_gun[j] == WID_NAILPISTOL) { continue; }
		}
		else
		{
			t0 = xWave == 2.0f;
			if (t0)
			{
				t1 = (qc::ArrayGet_ar_plan_gun (j), F (OFS_RETURN)) == 29.0f;
			}
			if (t0 && t1)
			{
				// float ok = FALSE;
			}
			else
			{
				ok = 0.0f;
				// i = VR_ARENA_GunRow(ar_plan_gun[j]);
				i = qc::VR_ARENA_GunRow ((qc::ArrayGet_ar_plan_gun (j), F (OFS_RETURN)));
				// if(i >= 0 && xWave >= VR_ARENA_GunEligible(i)) { ok = TRUE; }
				t0 = i >= 0.0f;
				if (t0)
				{
					t1 = xWave >= qc::VR_ARENA_GunEligible (i);
				}
				if (t0 && t1)
				{
					ok = G->TRUE_;
				}
				// if(!ok) { bad = bad + 1; }
				if (!QI (ok))
				{
					bad = bad + 1.0f;
				}
				// }
			}
		}
		j = j + 1.0f;
	}
	// return bad;
	return bad;
}

// vr_arena_test.qc:268
float VR_AT_GunSum ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunSum);
	float s, i;
	// float s = 0;
	s = 0.0f;
	// for(i = 0; i < ar_plan_n; i++) { s = s + ar_plan_gun[i] * (i + 1); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		qc::ArrayGet_ar_plan_gun (i);
		s = s + (F (OFS_RETURN) * (i + 1.0f));
		i = i + 1.0f;
	}
	// return s;
	return s;
}

// vr_arena_test.qc:276
void VR_AT_Plans ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Plans);
	float i, w, fists, nailp, boss, tier3, anyboss, n13, t0;
	int ternary;
	bool t1;
	// VR_ARENA_Plan(1);
	qc::VR_ARENA_Plan (1.0f);
	// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= 2, "wave 1 size");
	t1 = G->ar_plan_n <= 2.0f;
	qc::VR_AT_Check (float (float (G->ar_plan_n >= 1.0f) && t1), qstr::wave_1_size);
	// VR_AT_Check(VR_AT_HumanoidCount() == ar_plan_n, "wave 1 is grunts only");
	F (OFS_RETURN) = qc::VR_AT_HumanoidCount ();
	qc::VR_AT_Check (float (F (OFS_RETURN) == G->ar_plan_n), qstr::wave_1_is_grunts_only);
	// for(i = 0; i < ar_plan_n; i++) { VR_AT_Check(ar_plan_gun[i] == AR_FIST, "wave 1 unarmed"); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		qc::ArrayGet_ar_plan_gun (i);
		qc::VR_AT_Check (float (F (OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_), qstr::wave_1_unarmed);
		i = i + 1.0f;
	}
	// VR_AT_Check(VR_AT_BossCount() == 0, "wave 1 has no boss");
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 0.0f), qstr::wave_1_has_no_boss);
	// VR_ARENA_Plan(2);
	qc::VR_ARENA_Plan (2.0f);
	// VR_AT_Check(ar_plan_n == 2, "wave 2 size");
	qc::VR_AT_Check (float (G->ar_plan_n == 2.0f), qstr::wave_2_size);
	// float fists = 0;
	fists = 0.0f;
	// float nailp = 0;
	nailp = 0.0f;
	// for(i = 0; i < ar_plan_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		// if(ar_plan_gun[i] == AR_FIST) { fists = fists + 1; }
		qc::ArrayGet_ar_plan_gun (i);
		if (F (OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			fists = fists + 1.0f;
		}
		// if(ar_plan_gun[i] == WID_NAILPISTOL) { nailp = nailp + 1; }
		t0 = (qc::ArrayGet_ar_plan_gun (i), F (OFS_RETURN)) == 29.0f;
		if (QI (t0))
		{
			nailp = nailp + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// VR_AT_Check(fists == 1, "wave 2 keeps an unarmed grunt");
	qc::VR_AT_Check (float (fists == 1.0f), qstr::wave_2_keeps_an_unarmed_grunt);
	// VR_AT_Check(nailp == 1, "wave 2 brings a nail pistol");
	qc::VR_AT_Check (float (nailp == 1.0f), qstr::wave_2_brings_a_nail_pistol);
	// VR_AT_Check(VR_AT_HumanoidMaxTier() == 1, "wave 2 stays on the first rung");
	qc::VR_AT_Check (float (qc::VR_AT_HumanoidMaxTier () == 1.0f), qstr::wave_2_stays_on_the_first);
	// VR_ARENA_Plan(3);
	qc::VR_ARENA_Plan (3.0f);
	// VR_AT_Check(VR_AT_HumanoidCount() >= 3 && VR_AT_HumanoidCount() <= 4, "wave 3 grunt count");
	t0 = qc::VR_AT_HumanoidCount () >= 3.0f;
	if (QI (t0))
	{
		t1 = qc::VR_AT_HumanoidCount () <= 4.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::wave_3_grunt_count);
	// VR_AT_Check(VR_AT_CountKind(AR_SP_ZOMBIE) == 1, "wave 3 brings a zombie");
	qc::VR_AT_Check (float (qc::VR_AT_CountKind (G->VR_ATT_DAGGER_) == 1.0f), qstr::wave_3_brings_a_zombie);
	// VR_AT_Check(VR_AT_GunCount(WID_SUPER_SHOTGUN) == 1 && VR_AT_HumanoidMaxTier() <= 2 && VR_AT_OffSchedule(3) == 0,
	t0 = qc::VR_AT_GunCount (5.0f) == 1.0f;
	if (QI (t0))
	{
		t1 = qc::VR_AT_HumanoidMaxTier () <= 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_AT_OffSchedule (3.0f) == 0.0f;
	}
	// "wave 3 brings one super shotgun, the rest the bottom rungs");
	qc::VR_AT_Check (float (t0 && t1), qstr::wave_3_brings_one_super_shotgun);
	// VR_ARENA_Plan(4);
	qc::VR_ARENA_Plan (4.0f);
	// VR_AT_Check(VR_AT_CountKind(AR_SP_KNIGHT) == 1, "wave 4 brings a knight");
	qc::VR_AT_Check (float (qc::VR_AT_CountKind (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) == 1.0f), qstr::wave_4_brings_a_knight);
	// VR_AT_Check(VR_AT_HumanoidCount() == 4, "wave 4 grunt count");
	qc::VR_AT_Check (float (qc::VR_AT_HumanoidCount () == 4.0f), qstr::wave_4_grunt_count);
	// VR_AT_Check(VR_AT_GunCount(WID_SUPER_SHOTGUN) == 1 && VR_AT_GunCount(WID_NAILGUN) == 0 && VR_AT_OffSchedule(4) == 0,
	t0 = qc::VR_AT_GunCount (5.0f) == 1.0f;
	if (QI (t0))
	{
		t1 = qc::VR_AT_GunCount (6.0f) == 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_AT_OffSchedule (4.0f) == 0.0f;
	}
	// "wave 4 brings one super shotgun again, no nailgun yet");
	qc::VR_AT_Check (float (t0 && t1), qstr::wave_4_brings_one_super_shotgun);
	// VR_AT_Check(VR_AT_CountKind(AR_SP_OGRE) == 0 && VR_AT_CountKind(AR_SP_FIEND) == 0 &&
	t0 = qc::VR_AT_CountKind (G->AID_LAVA_NAILS_) == 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_AT_CountKind (G->QVR_HS_RIGHT_HIP_HOLSTER_) == 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_AT_CountKind(AR_SP_HKNIGHT) == 0 && VR_AT_CountKind(AR_SP_DOG) == 0, "wave 4 monster mix");
		t1 = qc::VR_AT_CountKind (G->AID_PLASMA_) == 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_AT_CountKind (G->QVR_HS_LEFT_SHOULDER_HOLSTER_) == 0.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::wave_4_monster_mix);
	// VR_ARENA_Plan(5);
	qc::VR_ARENA_Plan (5.0f);
	// VR_AT_Check(VR_AT_BossCount() == 1, "wave 5 has one boss");
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 1.0f), qstr::wave_5_has_one_boss);
	// VR_AT_Check(ar_plan_boss[0] && ar_plan_kind[0] == AR_SP_ENFORCER, "wave 5's boss is an enforcer");
	qc::VR_AT_Check (float (G->ar_plan_boss[0] && float (G->ar_plan_kind[0] == G->TRUE_)), qstr::wave_5_s_boss_is_an);
	// VR_AT_Check(ar_plan_tier[0] == 1, "wave 5's boss holds a first rung gun");
	qc::VR_AT_Check (float (G->ar_plan_tier[0] == 1.0f), qstr::wave_5_s_boss_holds_a);
	// VR_AT_Check(VR_ARENA_KillScore(ar_plan_tier[0], TRUE) == 400, "a first rung boss is scored four of its rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (G->ar_plan_tier[0], G->TRUE_) == 400.0f),
	                 qstr::a_first_rung_boss_is_scored);
	// VR_AT_Check(VR_AT_GunCount(WID_SUPER_SHOTGUN) == 2 && VR_AT_GunCount(WID_NAILGUN) == 1 && VR_AT_HumanoidMaxTier() <= 2,
	t0 = qc::VR_AT_GunCount (5.0f) == 2.0f;
	if (QI (t0))
	{
		t1 = qc::VR_AT_GunCount (6.0f) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_AT_HumanoidMaxTier () <= 2.0f;
	}
	// "wave 5: two super shotguns and the first nailgun, nothing past the second rung");
	qc::VR_AT_Check (float (t0 && t1), qstr::wave_5_two_super_shotguns_and);
	// VR_ARENA_Plan(10);
	qc::VR_ARENA_Plan (10.0f);
	// VR_AT_Check(VR_AT_BossCount() == 1 && ar_plan_kind[0] == AR_SP_OGRE, "wave 10's boss is an ogre");
	t0 = qc::VR_AT_BossCount () == 1.0f;
	t1 = G->ar_plan_kind[0] == G->AID_LAVA_NAILS_;
	qc::VR_AT_Check (float (t0 && t1), qstr::wave_10_s_boss_is_an);
	// VR_AT_Check(VR_AT_GunCount(WID_GRENADE_LAUNCHER) == 1 && VR_AT_GunCount(WID_ROCKET_LAUNCHER) == 0,
	t0 = qc::VR_AT_GunCount (8.0f) == 1.0f;
	if (QI (t0))
	{
		t1 = qc::VR_AT_GunCount (10.0f) == 0.0f;
	}
	// "wave 10 brings the first grenade launcher, no rockets yet");
	qc::VR_AT_Check (float (t0 && t1), qstr::wave_10_brings_the_first_grenade);
	// VR_ARENA_Plan(15);
	qc::VR_ARENA_Plan (15.0f);
	// VR_AT_Check(VR_AT_BossCount() == 1 && ar_plan_kind[0] == AR_SP_OGRE, "wave 15's boss is an ogre");
	t0 = qc::VR_AT_BossCount () == 1.0f;
	qc::VR_AT_Check (float (t0 && float (G->ar_plan_kind[0] == G->AID_LAVA_NAILS_)), qstr::wave_15_s_boss_is_an);
	// VR_ARENA_Plan(20);
	qc::VR_ARENA_Plan (20.0f);
	// VR_AT_Check(VR_AT_BossCount() == 1 && ar_plan_kind[0] == AR_SP_HKNIGHT, "wave 20's boss is a death knight");
	t0 = qc::VR_AT_BossCount () == 1.0f;
	qc::VR_AT_Check (float (t0 && float (G->ar_plan_kind[0] == G->AID_PLASMA_)), qstr::wave_20_s_boss_is_a);
	// VR_AT_Check(VR_AT_HumanoidMaxTier() <= 3, "wave 20 reaches the third rung");
	qc::VR_AT_Check (float (qc::VR_AT_HumanoidMaxTier () <= 3.0f), qstr::wave_20_reaches_the_third_rung);
	// for(w = 1; w <= 24; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(w <= 24.0f))
			break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, "a wave is planned 1 to the cap");
		qc::VR_AT_Check (float (float (G->ar_plan_n >= 1.0f) && float (G->ar_plan_n <= 40.0f)),
		                 qstr::a_wave_is_planned_1_to);
		// VR_AT_Check(VR_AT_HumanoidCount() <= 7, "a wave's grunts are capped");
		qc::VR_AT_Check (float (qc::VR_AT_HumanoidCount () <= 7.0f), qstr::a_wave_s_grunts_are_capped);
		// VR_AT_Check(VR_AT_CountKind(AR_SP_ENFORCER) <= 4, "a wave's enforcers are capped");
		qc::VR_AT_Check (float (qc::VR_AT_CountKind (G->TRUE_) <= 4.0f), qstr::a_wave_s_enforcers_are_capped);
		// VR_AT_Check(VR_AT_OffSchedule(w) == 0, sprintf("wave %g: no gun before the schedule's wave for it", w));
		t0 = qc::VR_AT_OffSchedule (w) == 0.0f;
		bi::sprintf (qstr::wave_g_no_gun_before_the, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w < AR_GUN_FIRST) { VR_AT_Check(VR_AT_HumanoidMaxTier() <= 1, "nothing past the bottom rungs before wave 3"); }
		if (w < G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			qc::VR_AT_Check (float (qc::VR_AT_HumanoidMaxTier () <= 1.0f), qstr::nothing_past_the_bottom_rungs_before);
		}
		// if(w < AR_W_ZOMBIE)  { VR_AT_Check(VR_AT_CountKind(AR_SP_ZOMBIE) == 0, "no zombie before wave 2"); }
		if (w < G->VR_ATT_DAGGER_)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (G->VR_ATT_DAGGER_) == 0.0f), qstr::no_zombie_before_wave_2);
		}
		// if(w < 4)            { VR_AT_Check(VR_AT_CountKind(AR_SP_KNIGHT) == 0, "no knight before wave 4"); }
		if (w < 4.0f)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) == 0.0f),
			                 qstr::no_knight_before_wave_4);
		}
		// if(w < AR_W_DOG)     { VR_AT_Check(VR_AT_CountKind(AR_SP_DOG) == 0, "no dog before wave 6"); }
		if (w < G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (G->QVR_HS_LEFT_SHOULDER_HOLSTER_) == 0.0f),
			                 qstr::no_dog_before_wave_6);
		}
		// if(w < AR_W_OGRE)    { VR_AT_Check(VR_AT_CountKind(AR_SP_OGRE) == 0, "no ogre before wave 8"); }
		if (w < G->FL_CLIENT_)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (G->AID_LAVA_NAILS_) == 0.0f), qstr::no_ogre_before_wave_8);
		}
		// if(w < AR_W_FIEND)   { VR_AT_Check(VR_AT_CountKind(AR_SP_FIEND) == 0, "no fiend before wave 12"); }
		if (w < G->IID_EMPATHY_SHIELDS_)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (G->QVR_HS_RIGHT_HIP_HOLSTER_) == 0.0f),
			                 qstr::no_fiend_before_wave_12);
		}
		// if(w < AR_W_HKNIGHT) { VR_AT_Check(VR_AT_CountKind(AR_SP_HKNIGHT) == 0, "no death knight before wave 16"); }
		if (w < G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			qc::VR_AT_Check (float (qc::VR_AT_CountKind (G->AID_PLASMA_) == 0.0f), qstr::no_death_knight_before_wave_16);
		}
		// float boss = VR_ARENA_IsBossWave(w);
		boss = qc::VR_ARENA_IsBossWave (w);
		// VR_AT_Check(boss == (VR_ARENA_Mod(w, 5) == 0), "the boss cadence");
		t0 = qc::VR_ARENA_Mod (w, 5.0f) == 0.0f;
		qc::VR_AT_Check (float (boss == t0), qstr::the_boss_cadence);
		// VR_AT_Check(boss ? VR_AT_BossCount() == 1 : VR_AT_BossCount() == 0, "one boss on a boss wave");
		if (boss != 0.0f)
		{
			ternary = QI (qc::VR_AT_BossCount () == 1.0f);
		}
		else
		{
			ternary = QI (qc::VR_AT_BossCount () == 0.0f);
		}
		qc::VR_AT_Check (QF (ternary), qstr::one_boss_on_a_boss_wave);
		// }
		w = w + 1.0f;
	}
	// float tier3 = 0;
	tier3 = 0.0f;
	// for(w = 19; w <= 24; w++)
	w = 19.0f;
	for (;;)
	{
		frame.loop ();
		if (!(w <= 24.0f))
			break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan (w);
		// if(VR_AT_HumanoidMaxTier() == 3) { tier3 = 1; }
		t0 = qc::VR_AT_HumanoidMaxTier () == 3.0f;
		if (QI (t0))
		{
			tier3 = 1.0f;
		}
		// }
		w = w + 1.0f;
	}
	// VR_AT_Check(tier3 == 1, "the third rung comes once the waves reach it");
	qc::VR_AT_Check (float (tier3 == 1.0f), qstr::the_third_rung_comes_once_the);
	// VR_AT_Check(VR_ARENA_KillScore(1, 0) == 100, "a first rung kill is 100");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 100.0f), qstr::a_first_rung_kill_is_100);
	// VR_AT_Check(VR_ARENA_KillScore(2, 0) == 200, "a second rung kill is 200");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (2.0f, 0.0f) == 200.0f), qstr::a_second_rung_kill_is_200);
	// VR_AT_Check(VR_ARENA_KillScore(3, 0) == 300, "a third rung kill is 300");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (3.0f, 0.0f) == 300.0f), qstr::a_third_rung_kill_is_300);
	// VR_AT_Check(VR_ARENA_KillScore(1, 1) == 400, "a boss kill is four of its tier");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 1.0f) == 400.0f), qstr::a_boss_kill_is_four_of);
	// VR_AT_Check(VR_ARENA_KillScore(3, 1) == 1200, "a third rung boss is 1200");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (3.0f, 1.0f) == 1200.0f), qstr::a_third_rung_boss_is_1200);
	// VR_AT_Check(VR_ARENA_KillScore(0, 0) == 100, "an unset tier counts as the first rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (0.0f, 0.0f) == 100.0f), qstr::an_unset_tier_counts_as_the);
	// VR_AT_Check(VR_ARENA_WaveBonus(3) == 750, "a wave clear is 250 times the wave");
	qc::VR_AT_Check (float (qc::VR_ARENA_WaveBonus (3.0f) == 750.0f), qstr::a_wave_clear_is_250_times);
	// VR_AT_Check(VR_ARENA_MedkitCount(1) == 2, "two medkits after a wave");
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (1.0f) == 2.0f), qstr::two_medkits_after_a_wave);
	// VR_AT_Check(VR_ARENA_MedkitCount(9) == 2, "a wave clear's medkits do not thin out");
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (9.0f) == 2.0f), qstr::a_wave_clear_s_medkits_do);
	// VR_AT_Check(VR_ARENA_ArmourKind(4) == 1, "an armour after every 4 waves");
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (4.0f) == 1.0f), qstr::an_armour_after_every_4_waves);
	// VR_AT_Check(VR_ARENA_ArmourKind(5) == 0, "no armour between");
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (5.0f) == 0.0f), qstr::no_armour_between);
	// VR_AT_Check(VR_ARENA_ArmourKind(12) == 2, "the heavier armour from wave 12");
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (12.0f) == 2.0f), qstr::the_heavier_armour_from_wave_12);
	// VR_AT_Check(VR_ARENA_ArmourKind(16) == 1, "the light armour still comes");
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (16.0f) == 1.0f), qstr::the_light_armour_still_comes);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, AR_FIST) == 1, "fists are the first rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->cVR_OffHand, G->MGH_HORDE_SQUAD_CAT_ERROR_) == 1.0f),
	                 qstr::fists_are_the_first_rung);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_SHOTGUN) == 1, "a shotgun is the first rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 4.0f) == 1.0f), qstr::a_shotgun_is_the_first_rung);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_NAILPISTOL) == 1, "a nail pistol is the first rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 29.0f) == 1.0f), qstr::a_nail_pistol_is_the_first);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_AXE) == 1, "an axe is the first rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 2.0f) == 1.0f), qstr::an_axe_is_the_first_rung);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_SUPER_SHOTGUN) == 2, "a super shotgun is the second rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 5.0f) == 2.0f), qstr::a_super_shotgun_is_the_second);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_NAILGUN) == 2, "a nail gun is the second rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 6.0f) == 2.0f), qstr::a_nail_gun_is_the_second);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_LIGHTNING) == 3, "lightning is the third rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 11.0f) == 3.0f), qstr::lightning_is_the_third_rung);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_ROCKET_LAUNCHER) == 3, "a rocket launcher is the third rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 10.0f) == 3.0f), qstr::a_rocket_launcher_is_the_third);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_OGRE, 0) == 2, "an ogre is worth the second rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->AID_LAVA_NAILS_, 0.0f) == 2.0f), qstr::an_ogre_is_worth_the_second);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_FIEND, 0) == 2, "a fiend is worth the second rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->QVR_HS_RIGHT_HIP_HOLSTER_, 0.0f) == 2.0f),
	                 qstr::a_fiend_is_worth_the_second);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_HKNIGHT, 0) == 3, "a death knight is worth the third rung");
	qc::VR_AT_Check (float (qc::VR_ARENA_WeaponTier (G->AID_PLASMA_, 0.0f) == 3.0f), qstr::a_death_knight_is_worth_the);
	// cvar_set("vr_arena_boss_every", "0");
	bi::cvar_set (qstr::vr_arena_boss_every, qstr::n0);
	// float anyboss = 0;
	anyboss = 0.0f;
	// for(w = 1; w <= 20; w++) { VR_ARENA_Plan(w); if(VR_AT_BossCount()) { anyboss = 1; } }
	w = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(w <= 20.0f))
			break;
		qc::VR_ARENA_Plan (w);
		t0 = qc::VR_AT_BossCount () != 0.0f;
		if (QI (t0))
		{
			anyboss = 1.0f;
		}
		w = w + 1.0f;
	}
	// VR_AT_Check(anyboss == 0, "vr_arena_boss_every 0: no boss waves");
	qc::VR_AT_Check (float (anyboss == 0.0f), qstr::vr_arena_boss_every_0_no);
	// cvar_set("vr_arena_boss_every", "3");
	bi::cvar_set (qstr::vr_arena_boss_every, qstr::n3);
	// VR_ARENA_Plan(3);
	qc::VR_ARENA_Plan (3.0f);
	// VR_AT_Check(VR_AT_BossCount() == 1, "vr_arena_boss_every 3: wave 3 has a boss");
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 1.0f), qstr::vr_arena_boss_every_3_wave);
	// VR_ARENA_Plan(4);
	qc::VR_ARENA_Plan (4.0f);
	// VR_AT_Check(VR_AT_BossCount() == 0, "vr_arena_boss_every 3: wave 4 has none");
	qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 0.0f), qstr::vr_arena_boss_every_3_wave_2);
	// cvar_set("vr_arena_boss_every", "5");
	bi::cvar_set (qstr::vr_arena_boss_every, qstr::n5);
	// cvar_set("vr_arena_score_kill", "50");
	bi::cvar_set (qstr::vr_arena_score_kill, qstr::n50);
	// VR_AT_Check(VR_ARENA_KillScore(2, 0) == 100, "vr_arena_score_kill 50: a second rung kill is 100");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (2.0f, 0.0f) == 100.0f), qstr::vr_arena_score_kill_50_a);
	// cvar_set("vr_arena_score_kill", "100");
	bi::cvar_set (qstr::vr_arena_score_kill, qstr::n100);
	// cvar_set("vr_arena_medkits_after", "0");
	bi::cvar_set (qstr::vr_arena_medkits_after, qstr::n0);
	// VR_AT_Check(VR_ARENA_MedkitCount(3) == 0, "vr_arena_medkits_after 0: no medkits");
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 0.0f), qstr::vr_arena_medkits_after_0_no);
	// cvar_set("vr_arena_medkits_after", "2");
	bi::cvar_set (qstr::vr_arena_medkits_after, qstr::n2);
	// cvar_set("vr_arena_armor_every", "0");
	bi::cvar_set (qstr::vr_arena_armor_every, qstr::n0);
	// VR_AT_Check(VR_ARENA_ArmourKind(4) == 0, "vr_arena_armor_every 0: no armour");
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourKind (4.0f) == 0.0f), qstr::vr_arena_armor_every_0_no);
	// cvar_set("vr_arena_armor_every", "4");
	bi::cvar_set (qstr::vr_arena_armor_every, qstr::n4);
	// cvar_set("vr_arena_seed", "7");
	bi::cvar_set (qstr::vr_arena_seed, qstr::n7);
	// VR_ARENA_Plan(7);  vr_at_a[0] = VR_AT_GunSum(); vr_at_a[3] = ar_plan_n;
	qc::VR_ARENA_Plan (7.0f);
	G->vr_at_a[0] = qc::VR_AT_GunSum ();
	G->vr_at_a[3] = G->ar_plan_n;
	// VR_ARENA_Plan(11); vr_at_a[1] = VR_AT_GunSum(); vr_at_a[4] = ar_plan_n;
	qc::VR_ARENA_Plan (11.0f);
	G->vr_at_a[1] = qc::VR_AT_GunSum ();
	G->vr_at_a[4] = G->ar_plan_n;
	// VR_ARENA_Plan(19); vr_at_a[2] = VR_AT_GunSum(); vr_at_a[5] = ar_plan_n;
	qc::VR_ARENA_Plan (19.0f);
	G->vr_at_a[2] = qc::VR_AT_GunSum ();
	G->vr_at_a[5] = G->ar_plan_n;
	// VR_ARENA_Plan(7);  vr_at_b[0] = VR_AT_GunSum(); vr_at_b[3] = ar_plan_n;
	qc::VR_ARENA_Plan (7.0f);
	G->vr_at_b[0] = qc::VR_AT_GunSum ();
	G->vr_at_b[3] = G->ar_plan_n;
	// VR_ARENA_Plan(11); vr_at_b[1] = VR_AT_GunSum(); vr_at_b[4] = ar_plan_n;
	qc::VR_ARENA_Plan (11.0f);
	G->vr_at_b[1] = qc::VR_AT_GunSum ();
	G->vr_at_b[4] = G->ar_plan_n;
	// VR_ARENA_Plan(19); vr_at_b[2] = VR_AT_GunSum(); vr_at_b[5] = ar_plan_n;
	qc::VR_ARENA_Plan (19.0f);
	G->vr_at_b[2] = qc::VR_AT_GunSum ();
	G->vr_at_b[5] = G->ar_plan_n;
	// VR_AT_Check(vr_at_a[0] == vr_at_b[0] && vr_at_a[1] == vr_at_b[1] && vr_at_a[2] == vr_at_b[2] &&
	t0 = (G->vr_at_a[0] == G->vr_at_b[0]) && (G->vr_at_a[1] == G->vr_at_b[1]);
	t0 = t0 && (G->vr_at_a[2] == G->vr_at_b[2]);
	// vr_at_a[3] == vr_at_b[3] && vr_at_a[4] == vr_at_b[4] && vr_at_a[5] == vr_at_b[5],
	t0 = t0 && (G->vr_at_a[3] == G->vr_at_b[3]);
	t0 = t0 && (G->vr_at_a[4] == G->vr_at_b[4]);
	// "the same seed draws the same ladder twice");
	qc::VR_AT_Check (float (t0 && float (G->vr_at_a[5] == G->vr_at_b[5])), qstr::the_same_seed_draws_the_same);
	// cvar_set("vr_arena_seed", "2031");
	bi::cvar_set (qstr::vr_arena_seed, qstr::n2031);
	// VR_ARENA_Plan(7);  vr_at_b[0] = VR_AT_GunSum();
	qc::VR_ARENA_Plan (7.0f);
	G->vr_at_b[0] = qc::VR_AT_GunSum ();
	// VR_ARENA_Plan(11); vr_at_b[1] = VR_AT_GunSum();
	qc::VR_ARENA_Plan (11.0f);
	G->vr_at_b[1] = qc::VR_AT_GunSum ();
	// VR_ARENA_Plan(19); vr_at_b[2] = VR_AT_GunSum();
	qc::VR_ARENA_Plan (19.0f);
	G->vr_at_b[2] = qc::VR_AT_GunSum ();
	// VR_AT_Check(vr_at_b[0] != vr_at_a[0] || vr_at_b[1] != vr_at_a[1] || vr_at_b[2] != vr_at_a[2],
	t0 = (G->vr_at_b[0] != G->vr_at_a[0]) || (G->vr_at_b[1] != G->vr_at_a[1]);
	// "another seed draws another ladder");
	qc::VR_AT_Check (float (t0 || float (G->vr_at_b[2] != G->vr_at_a[2])), qstr::another_seed_draws_another_ladder);
	// cvar_set("vr_arena_seed", "7");
	bi::cvar_set (qstr::vr_arena_seed, qstr::n7);
	// VR_ARENA_Plan(13);
	qc::VR_ARENA_Plan (13.0f);
	// vr_at_a[0] = VR_AT_GunSum(); float n13 = ar_plan_n;
	G->vr_at_a[0] = qc::VR_AT_GunSum ();
	n13 = G->ar_plan_n;
	// VR_ARENA_Plan(13);
	qc::VR_ARENA_Plan (13.0f);
	// VR_AT_Check(vr_at_a[0] == VR_AT_GunSum() && n13 == ar_plan_n, "a wave re-planned is the same wave");
	F (OFS_RETURN) = qc::VR_AT_GunSum ();
	qc::VR_AT_Check (float (float (G->vr_at_a[0] == F (OFS_RETURN)) && float (n13 == G->ar_plan_n)),
	                 qstr::a_wave_re_planned_is_the);
	// }
}

// vr_arena_test.qc:454
float VR_AT_InUse (Ent xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_InUse);
	int e;
	// entity e = findflags(world, ar_slot, xEnt.ar_slot);
	e = bi::findflags (G->world, fld::ar_slot, E (xEnt)->ar_slot).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e == xEnt) { return TRUE; }
		if (e == xEnt.ofs ())
		{
			return G->TRUE_;
		}
		// e = findflags(e, ar_slot, xEnt.ar_slot);
		e = bi::findflags (Ent (e), fld::ar_slot, E (xEnt)->ar_slot).ofs ();
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_arena_test.qc:465
void VR_AT_HookCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HookCheck);
	float wave0, score0, kills0;
	int save, mgr0, dummy, body, foe, holder, held0, t0;
	// entity save = self;
	save = G->self.ofs ();
	// entity mgr0 = ar_mgr;
	mgr0 = G->ar_mgr.ofs ();
	// float wave0 = ar_wave;
	wave0 = G->ar_wave;
	// float score0 = ar_score;
	score0 = G->ar_score;
	// float kills0 = ar_kills;
	kills0 = G->ar_kills;
	// if(!ar_mgr) { ar_mgr = spawn(); } // (the hook's own gate: the arena runs)
	if (!G->ar_mgr)
	{
		G->ar_mgr = Ent (bi::spawn ().ofs ());
	}
	// ar_wave = 3;
	G->ar_wave = 3.0f;
	// ar_score = 0;
	G->ar_score = 0.0f;
	// ar_kills = 0;
	G->ar_kills = 0.0f;
	// dummy = spawn();
	dummy = bi::spawn ().ofs ();
	// self = dummy;
	G->self = Ent (dummy);
	// dummy.classname = "monster_army";
	Ent (dummy).set (&qfields::classname, qstr::monster_army);
	// dummy.ar_slot = 3;
	Ent (dummy).set (&qfields::ar_slot, 3.0f);
	// dummy.ar_tier = 2;
	Ent (dummy).set (&qfields::ar_tier, 2.0f);
	// VR_ARENA_MonsterDie();
	qc::VR_ARENA_MonsterDie (game::self ());
	// VR_AT_Check(ar_score == 200, "a second rung fall is scored 200");
	qc::VR_AT_Check (float (G->ar_score == 200.0f), qstr::a_second_rung_fall_is_scored);
	// VR_AT_Check(ar_kills == 1, "a fall is counted once");
	qc::VR_AT_Check (float (G->ar_kills == 1.0f), qstr::a_fall_is_counted_once);
	// VR_AT_Check(dummy.ar_slot == -3, "the fall's monster stops being counted");
	qc::VR_AT_Check (float (E (dummy)->ar_slot == -3.0f), qstr::the_fall_s_monster_stops_being);
	// VR_AT_Check(VR_ARENA_CountAlive() == 0, "a fallen monster is not alive");
	qc::VR_AT_Check (float (qc::VR_ARENA_CountAlive () == 0.0f), qstr::a_fallen_monster_is_not_alive);
	// VR_ARENA_MonsterDie();
	qc::VR_ARENA_MonsterDie (game::self ());
	// VR_AT_Check(ar_score == 200 && ar_kills == 1, "the same fall is not scored twice");
	qc::VR_AT_Check (float (float (G->ar_score == 200.0f) && float (G->ar_kills == 1.0f)),
	                 qstr::the_same_fall_is_not_scored);
	// dummy.ar_slot = 3;
	Ent (dummy).set (&qfields::ar_slot, 3.0f);
	// dummy.ar_tier = 2 + AR_BOSS_MARK;
	Ent (dummy).set (&qfields::ar_tier, 10.0f);
	// VR_ARENA_MonsterDie();
	qc::VR_ARENA_MonsterDie (game::self ());
	// VR_AT_Check(ar_score == 1000, "a boss fall is scored four of its tier");
	qc::VR_AT_Check (float (G->ar_score == 1000.0f), qstr::a_boss_fall_is_scored_four);
	// entity body = spawn();
	body = bi::spawn ().ofs ();
	// body.classname = "monster_army";
	Ent (body).set (&qfields::classname, qstr::monster_army);
	// body.ar_slot = -1;
	Ent (body).set (&qfields::ar_slot, -1.0f);
	// entity foe = spawn();
	foe = bi::spawn ().ofs ();
	// foe.classname = "monster_army";
	Ent (foe).set (&qfields::classname, qstr::monster_army);
	// foe.ar_slot = 5;
	Ent (foe).set (&qfields::ar_slot, 5.0f);
	// foe.health = 30;
	Ent (foe).set (&qfields::health, 30.0f);
	// entity holder = VR_PlayerAlive();
	holder = qc::VR_PlayerAlive ().ofs ();
	// entity held0 = world;
	held0 = G->world.ofs ();
	// if(holder) { held0 = holder.mainhand_held; VR_Hand_Take(holder, cVR_MainHand, foe); foe.carry_player = holder; }
	if (holder)
	{
		held0 = E (holder)->mainhand_held.ofs ();
		qc::VR_Hand_Take (Ent (holder), G->TRUE_, Ent (foe));
		Ent (foe).set (&qfields::carry_player, Ent (holder));
	}
	// VR_ARENA_ClearField(5);
	qc::VR_ARENA_ClearField (5.0f);
	// VR_AT_Check(VR_AT_InUse(body), "a stalled wave's clear leaves an older wave's body");
	qc::VR_AT_Check (qc::VR_AT_InUse (Ent (body)), qstr::a_stalled_wave_s_clear_leaves);
	// VR_AT_Check(!VR_AT_InUse(foe), "a stalled wave's clear takes its foe still up");
	qc::VR_AT_Check (float (!qc::VR_AT_InUse (Ent (foe))), qstr::a_stalled_wave_s_clear_takes);
	// if(holder)
	if (holder)
	{
		// VR_AT_Check(holder.mainhand_held == world, "a stalled wave's foe in a hand is let go of first");
		qc::VR_AT_Check (float (E (holder)->mainhand_held == G->world), qstr::a_stalled_wave_s_foe_in);
		// VR_Hand_Take(holder, cVR_MainHand, held0);
		qc::VR_Hand_Take (Ent (holder), G->TRUE_, Ent (held0));
	}
	// if(VR_AT_InUse(foe)) { remove(foe); }
	t0 = QI (qc::VR_AT_InUse (Ent (foe)) != 0.0f);
	if (t0)
	{
		bi::remove (Ent (foe));
	}
	// if(VR_AT_InUse(body)) { remove(body); }
	t0 = QI (qc::VR_AT_InUse (Ent (body)) != 0.0f);
	if (t0)
	{
		bi::remove (Ent (body));
	}
	// remove(dummy);
	bi::remove (Ent (dummy));
	// self = save;
	G->self = Ent (save);
	// if(!mgr0) { remove(ar_mgr); }
	if (!mgr0)
	{
		bi::remove (G->ar_mgr);
	}
	// ar_mgr = mgr0;
	G->ar_mgr = Ent (mgr0);
	// ar_wave = wave0;
	G->ar_wave = wave0;
	// ar_score = score0;
	G->ar_score = score0;
	// ar_kills = kills0;
	G->ar_kills = kills0;
	// }
}

// vr_arena_test.qc:534
void VR_AT2_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT2_Begin);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 2 needs the arena on (vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = G->cVR_OffHand;
		I (OFS_PARM1) = qstr::test_2_needs_the_arena_on.id ();
		QCPP_CALL (752708, 2, qct::VR_AT_Check);
		qc::VR_AT_End ();
		return;
	}
	// cvar_set("vr_arena_max_alive", "2"); // (the field's cap, small enough for the waves to have to respect it)
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n2);
	// vr_at_until = time + 60;
	G->vr_at_until = G->time + 60.0f;
	// dprint("arena: test 2 waves\n");
	bi::dprint (qstr::arena_test_2_waves_nl);
	// }
}

// vr_arena_test.qc:545
float VR_AT_KillOne (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_KillOne);
	int p, e, next;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(p == world) { return 0; }
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	// entity e = findflags(world, ar_slot, xWave);
	e = bi::findflags (G->world, fld::ar_slot, xWave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, ar_slot, xWave);
		next = bi::findflags (Ent (e), fld::ar_slot, xWave).ofs ();
		// if(e.health > 0 && e.takedamage)
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			// T_Damage(e, p, p, e.health + 100);
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + 100.0f);
			// return 1;
			return 1.0f;
		}
		// e = next;
		e = next;
	}
	// }
	// return 0;
	return 0.0f;
}

// vr_arena_test.qc:564
void VR_AT2_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT2_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float armed, fists, up, kits, got, t0;
	int e, p, d, it;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(!p) { VR_AT_Check(FALSE, "test 2 needs a player in the map"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_2_needs_a_player_in);
		qc::VR_AT_End ();
		return;
	}
	// if(vr_at_step == 0) // (wave 1: its foes, all of them unarmed grunts)
	if (G->vr_at_step == 0.0f)
	{
		// if(ar_wave < 1 || ar_plan_live < ar_plan_n) { return; }
		if ((G->ar_wave < 1.0f) || (G->ar_plan_live < G->ar_plan_n))
		{
			return;
		}
		// float armed = 0;
		armed = 0.0f;
		// float fists = 0;
		fists = 0.0f;
		// float up = 0;
		up = 0.0f;
		// e = findflags(world, ar_slot, 1);
		e = bi::findflags (G->world, fld::ar_slot, 1.0f).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.health > 0)
			if (E (e)->health > 0.0f)
			{
				// up = up + 1;
				up = up + 1.0f;
				// if(e.vr_ag) { armed = armed + 1; }
				if (E (e)->vr_ag != 0.0f)
				{
					armed = armed + 1.0f;
				}
				// if(e.vr_ag_code == AR_FIST) { fists = fists + 1; }
				if (E (e)->vr_ag_code == G->MGH_HORDE_SQUAD_CAT_ERROR_)
				{
					fists = fists + 1.0f;
				}
				// e = findflags(e, ar_slot, 1);
			}
			e = bi::findflags (Ent (e), fld::ar_slot, 1.0f).ofs ();
		}
		// }
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= 2, "wave 1 puts 1 to 2 foes in the field");
		qc::VR_AT_Check (float (float (G->ar_plan_n >= 1.0f) && float (G->ar_plan_n <= 2.0f)), qstr::wave_1_puts_1_to_2);
		// VR_AT_Check(up == ar_plan_n, "wave 1's plan is in the field");
		qc::VR_AT_Check (float (up == G->ar_plan_n), qstr::wave_1_s_plan_is_in);
		// VR_AT_Check(armed == up, "wave 1's foes are armed humanoids");
		qc::VR_AT_Check (float (armed == up), qstr::wave_1_s_foes_are_armed);
		// VR_AT_Check(fists == up, "wave 1's foes are at their fists");
		qc::VR_AT_Check (float (fists == up), qstr::wave_1_s_foes_are_at);
		// VR_AT_Check(ar_alive_peak <= 2, "the field's cap is held");
		qc::VR_AT_Check (float (G->ar_alive_peak <= 2.0f), qstr::the_field_s_cap_is_held);
		// vr_at_kills0 = ar_kills;
		G->vr_at_kills0 = G->ar_kills;
		// vr_at_score0 = ar_score;
		G->vr_at_score0 = G->ar_score;
		// vr_at_step = 1;
		G->vr_at_step = 1.0f;
		// vr_at_until = time + 60;
		G->vr_at_until = G->time + 60.0f;
		// return;
		return;
	}
	// if(vr_at_step == 1) // (one fall: the score's path through combat.qc)
	if (G->vr_at_step == 1.0f)
	{
		// if(!VR_AT_KillOne(1)) { return; }
		t0 = qc::VR_AT_KillOne (1.0f);
		if (!QI (t0))
		{
			return;
		}
		// vr_at_step = 2;
		G->vr_at_step = 2.0f;
		// vr_at_until = time + 60;
		G->vr_at_until = G->time + 60.0f;
		// return;
		return;
	}
	// if(vr_at_step == 2) // (that fall was scored the way the arena says)
	if (G->vr_at_step == 2.0f)
	{
		// entity d = findflags(world, ar_slot, 1);
		d = bi::findflags (G->world, fld::ar_slot, 1.0f).ofs ();
		// while(d) // (what the blow left behind, so a miss here says where it went)
		for (;;)
		{
			frame.loop ();
			if (!d)
				break;
			// d.health, d.ar_slot, d.ar_tier, d.takedamage, d.classname));
			bi::dprint (bi::sprintf (qstr::arena_t2_foe_health_g_slot,
			                         E (d)->health,
			                         E (d)->ar_slot,
			                         E (d)->ar_tier,
			                         E (d)->takedamage,
			                         E (d)->classname.bits ()));
			// d = findflags(d, ar_slot, 1);
			d = bi::findflags (Ent (d), fld::ar_slot, 1.0f).ofs ();
		}
		// }
		// dprint(sprintf("arena: t2 kills %g score %g wave %g alive %g\n", ar_kills, ar_score, ar_wave, VR_ARENA_CountAlive()));
		F (OFS_RETURN) = qc::VR_ARENA_CountAlive ();
		bi::dprint (bi::sprintf (qstr::arena_t2_kills_g_score_g, G->ar_kills, G->ar_score, G->ar_wave, F (OFS_RETURN)));
		// VR_AT_Check(ar_kills - vr_at_kills0 == 1, "combat.qc's hook counted the fall");
		qc::VR_AT_Check (float ((G->ar_kills - G->vr_at_kills0) == 1.0f), qstr::combat_qc_s_hook_counted_the);
		// VR_AT_Check(ar_score - vr_at_score0 == 100, "an unarmed fall is worth 100");
		qc::VR_AT_Check (float ((G->ar_score - G->vr_at_score0) == 100.0f), qstr::an_unarmed_fall_is_worth_100);
		// vr_at_step = 3;
		G->vr_at_step = 3.0f;
		// return;
		return;
	}
	// if(vr_at_step == 3) // (the rest of the wave goes: its clear drops the medkits)
	if (G->vr_at_step == 3.0f)
	{
		// VR_AT_KillOne(1);
		qc::VR_AT_KillOne (1.0f);
		// if(ar_wave >= 2)
		if (G->ar_wave >= 2.0f)
		{
			// float kits = 0;
			kits = 0.0f;
			// entity it = findflags(world, ar_drop, 1);
			it = bi::findflags (G->world, fld::ar_drop, 1.0f).ofs ();
			// while(it) { kits = kits + 1; it = findflags(it, ar_drop, 1); }
			for (;;)
			{
				frame.loop ();
				if (!it)
					break;
				kits = kits + 1.0f;
				it = bi::findflags (Ent (it), fld::ar_drop, 1.0f).ofs ();
			}
			// VR_AT_Check(ar_drop_health == VR_ARENA_MedkitCount(1), "the wave clear made its medkits");
			F (OFS_RETURN) = qc::VR_ARENA_MedkitCount (1.0f);
			qc::VR_AT_Check (float (G->ar_drop_health == F (OFS_RETURN)), qstr::the_wave_clear_made_its_medkits);
			// VR_AT_Check(kits >= 1, "the medkits are in the map");
			qc::VR_AT_Check (float (kits >= 1.0f), qstr::the_medkits_are_in_the_map);
			// VR_AT_Check(ar_score >= 100 + 250, "the wave clear's bonus was paid");
			qc::VR_AT_Check (float (G->ar_score >= 350.0f), qstr::the_wave_clear_s_bonus_was);
			// vr_at_step = 4;
			G->vr_at_step = 4.0f;
			// vr_at_until = time + 60;
			G->vr_at_until = G->time + 60.0f;
		}
		// return;
		return;
	}
	// if(vr_at_step == 4) // (wave 2: the ladder's next rung, a nail pistol)
	if (G->vr_at_step == 4.0f)
	{
		// if(ar_plan_live < ar_plan_n) { return; }
		if (G->ar_plan_live < G->ar_plan_n)
		{
			return;
		}
		// float got = 0;
		got = 0.0f;
		// e = findflags(world, ar_slot, 2);
		e = bi::findflags (G->world, fld::ar_slot, 2.0f).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.health > 0 && e.vr_ag_code == WID_NAILPISTOL) { got = 1; }
			t0 = E (e)->health > 0.0f;
			if (QI (t0))
			{
				t1 = E (e)->vr_ag_code == 29.0f;
			}
			if (t0 && t1)
			{
				got = 1.0f;
			}
			// e = findflags(e, ar_slot, 2);
			e = bi::findflags (Ent (e), fld::ar_slot, 2.0f).ofs ();
		}
		// }
		// VR_AT_Check(ar_wave == 2, "the arena went on to wave 2");
		qc::VR_AT_Check (float (G->ar_wave == 2.0f), qstr::the_arena_went_on_to_wave);
		// VR_AT_Check(got == 1, "wave 2 brings a nail pistol");
		qc::VR_AT_Check (float (got == 1.0f), qstr::wave_2_brings_a_nail_pistol);
		// VR_AT_Check(ar_alive_peak <= 2, "the field's cap held across the waves");
		qc::VR_AT_Check (float (G->ar_alive_peak <= 2.0f), qstr::the_field_s_cap_held_across);
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// }
}

// vr_arena_test.qc:666
void VR_AT3_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT3_Begin);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 3 needs the arena on (vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = G->cVR_OffHand;
		I (OFS_PARM1) = qstr::test_3_needs_the_arena_on.id ();
		QCPP_CALL (752941, 2, qct::VR_AT_Check);
		qc::VR_AT_End ();
		return;
	}
	// VR_ARENA_FastForward(5);
	qc::VR_ARENA_FastForward (5.0f);
	// vr_at_until = time + 40;
	G->vr_at_until = G->time + 40.0f;
	// dprint("arena: test 3 boss\n");
	bi::dprint (qstr::arena_test_3_boss_nl);
	// }
}

// vr_arena_test.qc:674
void VR_AT3_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT3_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float ib, t0;
	int boss, e;
	// if(vr_at_step == 0)
	if (G->vr_at_step == 0.0f)
	{
		// if(ar_wave < 5) { return; }
		if (G->ar_wave < 5.0f)
		{
			return;
		}
		// entity boss = world;
		boss = G->world.ofs ();
		// entity e = findflags(world, ar_slot, 5);
		e = bi::findflags (G->world, fld::ar_slot, 5.0f).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.health > 0 && e.ar_tier >= AR_BOSS_MARK) { boss = e; }
			t0 = E (e)->health > 0.0f;
			if (QI (t0))
			{
				t1 = E (e)->ar_tier >= G->FL_CLIENT_;
			}
			if (t0 && t1)
			{
				boss = e;
			}
			// e = findflags(e, ar_slot, 5);
			e = bi::findflags (Ent (e), fld::ar_slot, 5.0f).ofs ();
		}
		// }
		// if(!boss) { return; } // (it comes in halfway through its wave, after the opening burst and its warning)
		if (!boss)
		{
			return;
		}
		// VR_AT_Check(ar_wave == 5, "the arena jumped to its boss wave");
		qc::VR_AT_Check (float (G->ar_wave == 5.0f), qstr::the_arena_jumped_to_its_boss);
		// float ib = 0;
		ib = 0.0f;
		// while(ib < ar_plan_n && !ar_plan_boss[ib]) { ib = ib + 1; }
		for (;;)
		{
			frame.loop ();
			t0 = ib < G->ar_plan_n;
			if (QI (t0))
			{
				t1 = !(qc::ArrayGet_ar_plan_boss (ib), F (OFS_RETURN));
			}
			if (!(t0 && t1))
				break;
			ib = ib + 1.0f;
		}
		// VR_AT_Check(ib < ar_plan_n && ar_plan_kind[ib] == AR_SP_ENFORCER, "wave 5's plan has its boss, an enforcer");
		t0 = ib < G->ar_plan_n;
		if (QI (t0))
		{
			qc::ArrayGet_ar_plan_kind (ib);
			t1 = F (OFS_RETURN) == G->TRUE_;
		}
		qc::VR_AT_Check (float (t0 && t1), qstr::wave_5_s_plan_has_its);
		// VR_AT_Check(ib >= min(VR_ARENA_Opt_Burst(), ar_plan_n - 1), "wave 5's boss comes in after the opening burst");
		F (OFS_RETURN) = qc::VR_ARENA_Opt_Burst ();
		qc::VR_AT_Check (float (ib >= qbi::min_ (F (OFS_RETURN), G->ar_plan_n - 1.0f)), qstr::wave_5_s_boss_comes_in);
		// VR_AT_Check(ar_plan_live > ib, "the boss came in after the foes planned ahead of it");
		qc::VR_AT_Check (float (G->ar_plan_live > ib), qstr::the_boss_came_in_after_the);
		// VR_AT_Check(VR_AT_BossCount() == 1, "a boss wave has one boss");
		qc::VR_AT_Check (float (qc::VR_AT_BossCount () == 1.0f), qstr::a_boss_wave_has_one_boss);
		// VR_AT_Check(boss.vr_ag == 1, "the boss is an armed humanoid");
		qc::VR_AT_Check (float (E (boss)->vr_ag == 1.0f), qstr::the_boss_is_an_armed_humanoid);
		// VR_AT_Check(boss.ar_tier == 1 + AR_BOSS_MARK, "the boss is worth a boss's tier");
		qc::VR_AT_Check (float (E (boss)->ar_tier == 9.0f), qstr::the_boss_is_worth_a_boss);
		// VR_AT_Check(boss.vr_ag_code > 0, "the boss holds a gun");
		qc::VR_AT_Check (float (E (boss)->vr_ag_code > 0.0f), qstr::the_boss_holds_a_gun);
		// VR_AT_Check(ar_alive_peak <= VR_ARENA_FieldCap(), "the boss wave respects the field's cap");
		F (OFS_RETURN) = qc::VR_ARENA_FieldCap ();
		qc::VR_AT_Check (float (G->ar_alive_peak <= F (OFS_RETURN)), qstr::the_boss_wave_respects_the_field);
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// }
}

// vr_arena_test.qc:712
float VR_AT_FloorUnder (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_FloorUnder);
	// traceline(p + '0 0 4', p + '0 0 -600', TRUE, world); // (TRUE: its own foes are not what is being looked for)
	bi::traceline (p + glm::vec3 (0.0f, 0.0f, 4.0f), p + glm::vec3 (0.0f, 0.0f, -600.0f), G->TRUE_, G->world);
	// if(trace_allsolid || trace_startsolid || trace_fraction >= 1) { return 9999; }
	if ((G->trace_allsolid || G->trace_startsolid) || (G->trace_fraction >= 1.0f))
	{
		return 9999.0f;
	}
	// return p_z - trace_endpos_z;
	return p.z - G->trace_endpos.z;
}

// vr_arena_test.qc:719
void VR_AT4_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT4_Begin);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 4 needs the arena on (vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = G->cVR_OffHand;
		I (OFS_PARM1) = qstr::test_4_needs_the_arena_on.id ();
		QCPP_CALL (753051, 2, qct::VR_AT_Check);
		qc::VR_AT_End ();
		return;
	}
	// vr_at_step = 0;
	G->vr_at_step = 0.0f;
	// vr_at_until = time + 60;
	G->vr_at_until = G->time + 60.0f;
	// dprint("arena: t4 places\n");
	bi::dprint (qstr::arena_t4_places_nl);
	// }
}

// vr_arena_test.qc:727
void VR_AT4_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT4_Frame);
	float t10 = F (87717); // (read before written on a path: the VM's slot)
	float ground, high, fg, fh, nfoes, ntilted, t0;
	int dummy, f;
	glm::vec3 g_, h, next;
	// if(vr_at_step == 0)
	if (G->vr_at_step == 0.0f)
	{
		// if(ar_wave < 1) { return; }
		if (G->ar_wave < 1.0f)
		{
			return;
		}
		// float ground = VR_ARENA_SpotCount(1);
		ground = qc::VR_ARENA_SpotCount (1.0f);
		// float high = VR_ARENA_SpotCount(2);
		high = qc::VR_ARENA_SpotCount (2.0f);
		// dprint(sprintf("arena: t4 places: ground %g high %g\n", ground, high));
		bi::dprint (bi::sprintf (qstr::arena_t4_places_ground_g_high, ground, high));
		// vector g = VR_ARENA_SpawnPlace(0);
		g_ = qc::VR_ARENA_SpawnPlace (0.0f);
		// vector h = VR_ARENA_SpawnPlace(1);
		h = qc::VR_ARENA_SpawnPlace (1.0f);
		// float fg = VR_AT_FloorUnder(g);
		fg = qc::VR_AT_FloorUnder (g_);
		// float fh = VR_AT_FloorUnder(h);
		fh = qc::VR_AT_FloorUnder (h);
		// dprint(sprintf("arena: t4 ground place %g %g %g, %g down\n", g_x, g_y, g_z, fg));
		bi::dprint (bi::sprintf (qstr::arena_t4_ground_place_g_g, g_.x, g_.y, g_.z, fg));
		// dprint(sprintf("arena: t4 high place %g %g %g, %g down\n", h_x, h_y, h_z, fh));
		bi::dprint (bi::sprintf (qstr::arena_t4_high_place_g_g, h.x, h.y, h.z, fh));
		// VR_AT_Check(fg < 300, "a foe put on a ground place has ground under it");
		qc::VR_AT_Check (float (fg < 300.0f), qstr::a_foe_put_on_a_ground);
		// VR_AT_Check(fh < 300, "a foe put on a high place has ground to drop onto");
		qc::VR_AT_Check (float (fh < 300.0f), qstr::a_foe_put_on_a_high);
		// VR_AT_Check(vlen(g - h) > 1, "the two kinds of place are not the same place");
		qc::VR_AT_Check (float (qbi::vlen (g_ - h) > 1.0f), qstr::the_two_kinds_of_place_are);
		// if(high > 0)
		if (high > 0.0f)
		{
			// VR_AT_Check(ground > 0, "a map with high places has ground places too");
			qc::VR_AT_Check (float (ground > 0.0f), qstr::a_map_with_high_places_has);
			// VR_AT_Check(h_z > g_z, "the high places are above the ground ones");
			qc::VR_AT_Check (float (h.z > g_.z), qstr::the_high_places_are_above_the);
		}
		// entity dummy = spawn();
		dummy = bi::spawn ().ofs ();
		// dummy.classname = "arena_test_place";
		Ent (dummy).set (&qfields::classname, qstr::arena_test_place);
		// dummy.origin = g;
		Ent (dummy).set (&qfields::origin, g_);
		// dummy.health = 1; // (a place only counts as held while something live is standing on it)
		Ent (dummy).set (&qfields::health, 1.0f);
		// dummy.ar_slot = ar_wave;
		Ent (dummy).set (&qfields::ar_slot, G->ar_wave);
		// vector next = VR_ARENA_SpawnPlace(0);
		next = qc::VR_ARENA_SpawnPlace (0.0f);
		// dprint(sprintf("arena: t4 past a taken place: %g %g %g\n", next_x, next_y, next_z));
		bi::dprint (bi::sprintf (qstr::arena_t4_past_a_taken_place, next.x, next.y, next.z));
		// VR_AT_Check(vlen(next - g) > 1, "a place already holding a foe is passed over");
		qc::VR_AT_Check (float (qbi::vlen (next - g_) > 1.0f), qstr::a_place_already_holding_a_foe);
		// VR_AT_Check(VR_AT_FloorUnder(next) < 600, "the place it fell back to has ground under it");
		qc::VR_AT_Check (float (qc::VR_AT_FloorUnder (next) < 600.0f), qstr::the_place_it_fell_back_to);
		// remove(dummy);
		bi::remove (Ent (dummy));
		// vr_at_step = 1;
		G->vr_at_step = 1.0f;
		// return;
		return;
	}
	// float nfoes = 0;
	nfoes = 0.0f;
	// float ntilted = 0;
	ntilted = 0.0f;
	// entity f = nextent(world);
	f = bi::nextent (G->world).ofs ();
	// while(f)
	for (;;)
	{
		frame.loop ();
		if (!f)
			break;
		// if(f.ar_slot > 0 && f.health > 0 && (f.flags & FL_MONSTER))
		t0 = E (f)->ar_slot > 0.0f;
		if (QI (t0))
		{
			t10 = E (f)->health > 0.0f;
		}
		t0 = t0 && t10;
		if (QI (t0))
		{
			t10 = (float)((int)E (f)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t10)
		{
			// nfoes = nfoes + 1;
			nfoes = nfoes + 1.0f;
			// if(fabs(f.angles_x) > 0.01 || fabs(f.angles_z) > 0.01)
			t0 = qbi::fabs (E (f)->angles.x) > 0.00999999978f;
			if (!QI (t0))
			{
				t10 = qbi::fabs (E (f)->angles.z) > 0.00999999978f;
			}
			if (t0 || t10)
			{
				// ntilted = ntilted + 1;
				ntilted = ntilted + 1.0f;
				// dprint(sprintf("arena: t4 %s tilted: pitch %g roll %g\n", f.classname, f.angles_x, f.angles_z));
				bi::dprint (bi::sprintf (qstr::arena_t4_s_tilted_pitch_g,
				                         E (f)->classname.bits (),
				                         E (f)->angles.x,
				                         E (f)->angles.z));
			}
			// f = nextent(f);
		}
		f = bi::nextent (Ent (f)).ofs ();
	}
	// }
	// if(nfoes < min(2, ar_plan_n)) { return; }
	t0 = nfoes < qbi::min_ (2.0f, G->ar_plan_n);
	if (QI (t0))
	{
		return;
	}
	// dprint(sprintf("arena: t4 foes in the field %g, tilted %g\n", nfoes, ntilted));
	bi::dprint (bi::sprintf (qstr::arena_t4_foes_in_the_field, nfoes, ntilted));
	// VR_AT_Check(ntilted == 0, "the wave's foes come in upright (no pitch, no roll)");
	qc::VR_AT_Check (float (ntilted == 0.0f), qstr::the_wave_s_foes_come_in);
	// VR_AT_End();
	qc::VR_AT_End ();
	// }
}

// vr_arena_test.qc:806
float VR_AT5_Factor ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Factor);
	// float() VR_AT5_Factor = { return VR_ARENA_Skill(VR_AT5_EASY, VR_AT5_HARD, VR_AT5_NIGHTMARE); }
	return qc::VR_ARENA_Skill (G->VR_BLADE_FROM_AXE_, G->VR_MELEE_ARM_, G->VR_MELEE_GUN_LAND_);
}

// vr_arena_test.qc:811
void VR_AT5_FactorAt (float xImpact, float xEasy, float xHard, float xNight, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_FactorAt);
	float sk, t0;
	// cvar_set("vr_arena_skill_impact", ftos(xImpact));
	bi::cvar_set (qstr::vr_arena_skill_impact, Str (QI (bi::ftos (xImpact).bits ())));
	// VR_AT_SetSkill(0); VR_AT_Check(VR_AT5_Factor() == xEasy,  sprintf("%s at Easy", xWhat));
	qc::VR_AT_SetSkill (0.0f);
	t0 = qc::VR_AT5_Factor () == xEasy;
	bi::sprintf (qstr::s_at_easy, xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_SetSkill(1); VR_AT_Check(VR_AT5_Factor() == 1,      sprintf("%s at Normal", xWhat));
	qc::VR_AT_SetSkill (1.0f);
	t0 = qc::VR_AT5_Factor () == 1.0f;
	bi::sprintf (qstr::s_at_normal, xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_SetSkill(2); VR_AT_Check(VR_AT5_Factor() == xHard,  sprintf("%s at Hard", xWhat));
	qc::VR_AT_SetSkill (2.0f);
	t0 = qc::VR_AT5_Factor () == xHard;
	bi::sprintf (qstr::s_at_hard, xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_SetSkill(3); VR_AT_Check(VR_AT5_Factor() == xNight, sprintf("%s at Nightmare", xWhat));
	qc::VR_AT_SetSkill (3.0f);
	t0 = qc::VR_AT5_Factor () == xNight;
	bi::sprintf (qstr::s_at_nightmare, xWhat);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// dprint(sprintf("arena: t5 impact %g skill %g factor %g\n", cvar_hget(cvarh_vr_arena_skill_impact), sk, VR_AT5_Factor()));
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_skill_impact);
		bi::dprint (bi::sprintf (qstr::arena_t5_impact_g_skill_g, t0, sk, qc::VR_AT5_Factor ()));
		// }
		sk = sk + 1.0f;
	}
	// }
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
	float sk, want, ternary, ternary_77508, ternary_77509, got, t0;
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// float want = sk == 0 ? xEasy : sk == 1 ? xNormal : sk == 2 ? xHard : xNight;
		if (sk == 0.0f)
		{
			ternary = xEasy;
		}
		else
		{
			if (sk == 1.0f)
			{
				ternary_77508 = xNormal;
			}
			else
			{
				if (sk == 2.0f)
				{
					ternary_77509 = xHard;
				}
				else
				{
					ternary_77509 = xNight;
				}
				ternary_77508 = ternary_77509;
			}
			ternary = ternary_77508;
		}
		want = ternary;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// float got = VR_AT5_PlanSize(xWave);
		got = qc::VR_AT5_PlanSize (xWave);
		// VR_AT_Check(got == want, sprintf("%s at skill %g plans %g foes (want %g)", xWhat, sk, got, want));
		t0 = got == want;
		bi::sprintf (qstr::s_at_skill_g_plans_g, xWhat, sk, got, want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// dprint(sprintf("arena: t5 %s skill %g -> %g foes\n", xWhat, sk, got));
		bi::dprint (bi::sprintf (qstr::arena_t5_s_skill_g_g, xWhat, sk, got));
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// }
}

// vr_arena_test.qc:848
void VR_AT5_Caps (float xKnob, float xEasy, float xNormal, float xHard, float xNight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Caps);
	float sk, want, ternary, ternary_77507, ternary_77508, got, t0;
	// cvar_set("vr_arena_max_alive", ftos(xKnob));
	bi::cvar_set (qstr::vr_arena_max_alive, Str (QI (bi::ftos (xKnob).bits ())));
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// float want = sk == 0 ? xEasy : sk == 1 ? xNormal : sk == 2 ? xHard : xNight;
		if (sk == 0.0f)
		{
			ternary = xEasy;
		}
		else
		{
			if (sk == 1.0f)
			{
				ternary_77507 = xNormal;
			}
			else
			{
				if (sk == 2.0f)
				{
					ternary_77508 = xHard;
				}
				else
				{
					ternary_77508 = xNight;
				}
				ternary_77507 = ternary_77508;
			}
			ternary = ternary_77507;
		}
		want = ternary;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// float got = VR_ARENA_FieldCap();
		got = qc::VR_ARENA_FieldCap ();
		// VR_AT_Check(got == want && got >= 1 && got <= AR_FIELD_MAX,
		t0 = (got == want) && (got >= 1.0f);
		t0 = t0 && (got <= 16.0f);
		// sprintf("vr_arena_max_alive %g at skill %g is the field's cap %g (got %g)", xKnob, sk, want, got));
		bi::sprintf (qstr::vr_arena_max_alive_g_at, xKnob, sk, want, got);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// dprint(sprintf("arena: t5 cap of knob %g at skill %g -> %g up at once\n", xKnob, sk, got));
		bi::dprint (bi::sprintf (qstr::arena_t5_cap_of_knob_g, xKnob, sk, got));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_max_alive", "8");
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n8);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// }
}

// vr_arena_test.qc:868
void VR_AT5_Gate (float xGate, float xEasy, float xNormal, float xHard, float xNight, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Gate);
	float sk, want, ternary, ternary_77508, ternary_77509, got, t0;
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// float want = sk == 0 ? xEasy : sk == 1 ? xNormal : sk == 2 ? xHard : xNight;
		if (sk == 0.0f)
		{
			ternary = xEasy;
		}
		else
		{
			if (sk == 1.0f)
			{
				ternary_77508 = xNormal;
			}
			else
			{
				if (sk == 2.0f)
				{
					ternary_77509 = xHard;
				}
				else
				{
					ternary_77509 = xNight;
				}
				ternary_77508 = ternary_77509;
			}
			ternary = ternary_77508;
		}
		want = ternary;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// float got = VR_ARENA_WaveAdj(xGate);
		got = qc::VR_ARENA_WaveAdj (xGate);
		// VR_AT_Check(got == want && got >= 2, sprintf("%s arrives at wave %g at skill %g (got %g)", xWhat, want, sk, got));
		t0 = (got == want) && (got >= 2.0f);
		bi::sprintf (qstr::s_arrives_at_wave_g_at, xWhat, want, sk, got);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// dprint(sprintf("arena: t5 %s at skill %g -> wave %g\n", xWhat, sk, got));
		bi::dprint (bi::sprintf (qstr::arena_t5_s_at_skill_g, xWhat, sk, got));
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// }
}

// vr_arena_test.qc:883
float VR_AT5_Unarmed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Unarmed);
	float n, i, t0;
	bool t1;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < ar_plan_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		// if(VR_AT_IsHumanoid(ar_plan_kind[i]) && ar_plan_gun[i] == AR_FIST) { n = n + 1; }
		t0 = qc::VR_AT_IsHumanoid ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (t1)
		{
			qc::ArrayGet_ar_plan_gun (i);
			t1 = F (OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:896
void VR_AT5_Early ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Early);
	float e, ew, n, nw, h, m, mw;
	bool t0, t1;
	// VR_AT_SetSkill(0); float e = VR_ARENA_EarlyUnarmed(); float ew = VR_ARENA_WaveAdj(4);
	qc::VR_AT_SetSkill (0.0f);
	e = qc::VR_ARENA_EarlyUnarmed ();
	ew = qc::VR_ARENA_WaveAdj (4.0f);
	// VR_AT_SetSkill(1); float n = VR_ARENA_EarlyUnarmed(); float nw = VR_ARENA_WaveAdj(4);
	qc::VR_AT_SetSkill (1.0f);
	n = qc::VR_ARENA_EarlyUnarmed ();
	nw = qc::VR_ARENA_WaveAdj (4.0f);
	// VR_AT_SetSkill(2); float h = VR_ARENA_EarlyUnarmed();
	qc::VR_AT_SetSkill (2.0f);
	h = qc::VR_ARENA_EarlyUnarmed ();
	// VR_AT_SetSkill(3); float m = VR_ARENA_EarlyUnarmed(); float mw = VR_ARENA_WaveAdj(4);
	qc::VR_AT_SetSkill (3.0f);
	m = qc::VR_ARENA_EarlyUnarmed ();
	mw = qc::VR_ARENA_WaveAdj (4.0f);
	// VR_AT_Check(e > n && n > h && h > m, "more of the first waves' humanoids come unarmed at Easy, fewer at Nightmare");
	t0 = (e > n) && (n > h);
	qc::VR_AT_Check (float (t0 && float (h > m)), qstr::more_of_the_first_waves_humanoids);
	// VR_AT_Check(m > 0 && e <= 0.5, "the unarmed share stays a share");
	qc::VR_AT_Check (float (float (m > 0.0f) && float (e <= 0.5f)), qstr::the_unarmed_share_stays_a_share);
	// VR_AT_Check(ew == 7 && nw == 4 && mw == 2, "and its window reaches wave 7 at Easy, wave 4 at Normal, wave 2 at Nightmare");
	t0 = (ew == 7.0f) && (nw == 4.0f);
	t1 = mw == 2.0f;
	qc::VR_AT_Check (float (t0 && t1), qstr::and_its_window_reaches_wave_7);
	// VR_ARENA_Plan(3); VR_AT_Check(VR_AT5_Unarmed() == 0, "no unarmed grunt at wave 3 at Nightmare");
	qc::VR_ARENA_Plan (3.0f);
	qc::VR_AT_Check (float (qc::VR_AT5_Unarmed () == 0.0f), qstr::no_unarmed_grunt_at_wave_3);
	// VR_ARENA_Plan(4); VR_AT_Check(VR_AT5_Unarmed() == 0, "no unarmed grunt at wave 4 at Nightmare");
	qc::VR_ARENA_Plan (4.0f);
	qc::VR_AT_Check (float (qc::VR_AT5_Unarmed () == 0.0f), qstr::no_unarmed_grunt_at_wave_4);
	// cvar_set("vr_arena_skill_impact", "0");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARENA_EarlyUnarmed() == 0.20 && VR_ARENA_WaveAdj(4) == 4, "vr_arena_skill_impact 0 leaves the early waves as the knobs set them");
	t0 = qc::VR_ARENA_EarlyUnarmed () == 0.200000003f;
	if (t0)
	{
		t1 = qc::VR_ARENA_WaveAdj (4.0f) == 4.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::vr_arena_skill_impact_0_leaves);
	// cvar_set("vr_arena_skill_impact", "1");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// dprint(sprintf("arena: t5 unarmed share %g %g %g %g (Easy Normal Hard Nightmare), window wave %g / %g / %g\n", e, n, h, m, ew, nw, mw));
	bi::dprint (bi::sprintf (qstr::arena_t5_unarmed_share_g_g, e, n, h, m, ew, nw, mw));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// }
}

// vr_arena_test.qc:922
void VR_AT5_Bestiary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Bestiary);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	bool t0;
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// VR_AT_Check(VR_ARENA_ClassicKind(5, 1) == AR_SP_ZOMBIE && VR_ARENA_ClassicKind(6, 1) == AR_SP_DOG, "a dog from wave 6 at Normal");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (5.0f, 1.0f);
	t0 = F (OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (6.0f, 1.0f);
		t1 = F (OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_dog_from_wave_6_at);
	// VR_AT_Check(VR_ARENA_ClassicKind(3, 2) == AR_SP_ZOMBIE && VR_ARENA_ClassicKind(4, 2) == AR_SP_KNIGHT, "a knight from wave 4 at Normal");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (3.0f, 2.0f);
	t0 = F (OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (4.0f, 2.0f);
		t1 = F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_knight_from_wave_4_at);
	// VR_AT_Check(VR_ARENA_ClassicKind(7, 2) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(8, 2) == AR_SP_OGRE, "an ogre from wave 8 at Normal");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (7.0f, 2.0f);
	t0 = F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (8.0f, 2.0f);
		t1 = F (OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::an_ogre_from_wave_8_at);
	// VR_AT_Check(VR_ARENA_ClassicKind(11, 3) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(12, 3) == AR_SP_FIEND, "a fiend from wave 12 at Normal");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (11.0f, 3.0f);
	t0 = F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (12.0f, 3.0f);
		t1 = F (OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_fiend_from_wave_12_at);
	// VR_AT_Check(VR_ARENA_ClassicKind(15, 3) == AR_SP_FIEND && VR_ARENA_ClassicKind(16, 3) == AR_SP_HKNIGHT, "a death knight from wave 16 at Normal");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (15.0f, 3.0f);
	t0 = F (OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (16.0f, 3.0f);
		t1 = F (OFS_RETURN) == G->AID_PLASMA_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_death_knight_from_wave_16);
	// VR_AT_Check(VR_ARENA_BossKind(9) == AR_SP_ENFORCER && VR_ARENA_BossKind(10) == AR_SP_OGRE, "an ogre boss from wave 10 at Normal");
	F (OFS_RETURN) = qc::VR_ARENA_BossKind (9.0f);
	t0 = F (OFS_RETURN) == G->TRUE_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_BossKind (10.0f);
		t1 = F (OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::an_ogre_boss_from_wave_10);
	// VR_AT_Check(VR_ARENA_BossKind(15) == AR_SP_OGRE && VR_ARENA_BossKind(16) == AR_SP_HKNIGHT, "a death knight boss from wave 16 at Normal");
	F (OFS_RETURN) = qc::VR_ARENA_BossKind (15.0f);
	t0 = F (OFS_RETURN) == G->AID_LAVA_NAILS_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_BossKind (16.0f);
		t1 = F (OFS_RETURN) == G->AID_PLASMA_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_death_knight_boss_from_wave);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARENA_ClassicKind(1, 1) == AR_SP_ZOMBIE && VR_ARENA_ClassicKind(2, 1) == AR_SP_DOG, "a dog from wave 2 at Nightmare");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (1.0f, 1.0f);
	t0 = F (OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (2.0f, 1.0f);
		t1 = F (OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_dog_from_wave_2_at);
	// VR_AT_Check(VR_ARENA_ClassicKind(3, 2) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(4, 2) == AR_SP_OGRE, "a knight from wave 2 and an ogre from wave 4 at Nightmare")
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (3.0f, 2.0f);
	t0 = F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (4.0f, 2.0f);
		t1 = F (OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_knight_from_wave_2_and);
	// VR_AT_Check(VR_ARENA_ClassicKind(7, 3) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(8, 3) == AR_SP_FIEND, "a fiend from wave 8 at Nightmare");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (7.0f, 3.0f);
	t0 = F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (8.0f, 3.0f);
		t1 = F (OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_fiend_from_wave_8_at);
	// VR_AT_Check(VR_ARENA_ClassicKind(11, 3) == AR_SP_FIEND && VR_ARENA_ClassicKind(12, 3) == AR_SP_HKNIGHT, "a death knight from wave 12 at Nightmare");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (11.0f, 3.0f);
	t0 = F (OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (12.0f, 3.0f);
		t1 = F (OFS_RETURN) == G->AID_PLASMA_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_death_knight_from_wave_12);
	// VR_AT_Check(VR_ARENA_BossKind(5) == AR_SP_ENFORCER && VR_ARENA_BossKind(6) == AR_SP_OGRE, "an ogre boss from wave 6 at Nightmare");
	F (OFS_RETURN) = qc::VR_ARENA_BossKind (5.0f);
	t0 = F (OFS_RETURN) == G->TRUE_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_BossKind (6.0f);
		t1 = F (OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::an_ogre_boss_from_wave_6);
	// VR_AT_Check(VR_ARENA_BossKind(11) == AR_SP_OGRE && VR_ARENA_BossKind(12) == AR_SP_HKNIGHT, "a death knight boss from wave 12 at Nightmare");
	F (OFS_RETURN) = qc::VR_ARENA_BossKind (11.0f);
	t0 = F (OFS_RETURN) == G->AID_LAVA_NAILS_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_BossKind (12.0f);
		t1 = F (OFS_RETURN) == G->AID_PLASMA_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_death_knight_boss_from_wave_2);
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_ClassicKind(8, 1) == AR_SP_ZOMBIE && VR_ARENA_ClassicKind(9, 1) == AR_SP_DOG, "a dog not before wave 9 at Easy");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (8.0f, 1.0f);
	t0 = F (OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (9.0f, 1.0f);
		t1 = F (OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_dog_not_before_wave_9);
	// VR_AT_Check(VR_ARENA_ClassicKind(3, 2) == AR_SP_ZOMBIE && VR_ARENA_ClassicKind(7, 2) == AR_SP_KNIGHT, "a knight from wave 7 at Easy");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (3.0f, 2.0f);
	t0 = F (OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (7.0f, 2.0f);
		t1 = F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_knight_from_wave_7_at);
	// VR_AT_Check(VR_ARENA_ClassicKind(10, 2) == AR_SP_KNIGHT && VR_ARENA_ClassicKind(11, 2) == AR_SP_OGRE, "an ogre not before wave 11 at Easy");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (10.0f, 2.0f);
	t0 = F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (11.0f, 2.0f);
		t1 = F (OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::an_ogre_not_before_wave_11);
	// VR_AT_Check(VR_ARENA_ClassicKind(18, 3) == AR_SP_FIEND && VR_ARENA_ClassicKind(19, 3) == AR_SP_HKNIGHT, "a death knight not before wave 19 at Easy");
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (18.0f, 3.0f);
	t0 = F (OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (19.0f, 3.0f);
		t1 = F (OFS_RETURN) == G->AID_PLASMA_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_death_knight_not_before_wave);
	// VR_AT_Check(VR_ARENA_BossKind(12) == AR_SP_ENFORCER && VR_ARENA_BossKind(13) == AR_SP_OGRE, "an ogre boss not before wave 13 at Easy");
	F (OFS_RETURN) = qc::VR_ARENA_BossKind (12.0f);
	t0 = F (OFS_RETURN) == G->TRUE_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_ARENA_BossKind (13.0f);
		t1 = F (OFS_RETURN) == G->AID_LAVA_NAILS_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::an_ogre_boss_not_before_wave);
	// dprint("arena: t5 boss kinds: an ogre boss from wave 13 / 10 / 6 and a death knight boss from wave 19 / 16 / 12 (Easy Normal Nightmare)\n");
	bi::dprint (qstr::arena_t5_boss_kinds_an_ogre);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// }
}

// vr_arena_test.qc:954
void VR_AT5_ObeyGates (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_ObeyGates);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float w, seen2, seen3, first2, g2, g3, gd, go, gf, gh, t0;
	// float seen2 = 0;
	seen2 = 0.0f;
	// float seen3 = 0;
	seen3 = 0.0f;
	// float first2 = 0;
	first2 = 0.0f;
	// VR_AT_SetSkill(xSkill);
	qc::VR_AT_SetSkill (xSkill);
	// g2 = VR_ARENA_WaveAdj(AR_W_TIER2);
	g2 = qc::VR_ARENA_WaveAdj (G->MOVETYPE_BOUNCE_);
	// g3 = VR_ARENA_WaveAdj(AR_W_TIER3);
	g3 = qc::VR_ARENA_WaveAdj (G->QVR_PARTICLE_PRESET_BATTERYSMOKE_);
	// gd = VR_ARENA_WaveAdj(AR_W_DOG);
	gd = qc::VR_ARENA_WaveAdj (G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// go = VR_ARENA_WaveAdj(AR_W_OGRE);
	go = qc::VR_ARENA_WaveAdj (G->FL_CLIENT_);
	// gf = VR_ARENA_WaveAdj(AR_W_FIEND);
	gf = qc::VR_ARENA_WaveAdj (G->IID_EMPATHY_SHIELDS_);
	// gh = VR_ARENA_WaveAdj(AR_W_HKNIGHT);
	gh = qc::VR_ARENA_WaveAdj (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// for(w = 1; w <= 34; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(w <= 34.0f))
			break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(VR_AT_OffSchedule(w) == 0, sprintf("wave %g: no gun before the schedule's wave for it at skill %g", w, xSkill));
		t0 = qc::VR_AT_OffSchedule (w) == 0.0f;
		bi::sprintf (qstr::wave_g_no_gun_before_the_2, w, xSkill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// g2 = VR_ARENA_GunEligible(3); // (the second rung's first gun, the super shotgun)
		g2 = qc::VR_ARENA_GunEligible (3.0f);
		// g3 = VR_ARENA_GunEligible(6); // (the third rung's first gun, the grenade launcher)
		g3 = qc::VR_ARENA_GunEligible (6.0f);
		// if(w < gd) { VR_AT_Check(VR_AT_CountKind(AR_SP_DOG) == 0, sprintf("no dog before wave %g at skill %g", gd, xSkill)); }
		if (w < gd)
		{
			t0 = qc::VR_AT_CountKind (G->QVR_HS_LEFT_SHOULDER_HOLSTER_) == 0.0f;
			bi::sprintf (qstr::no_dog_before_wave_g_at, gd, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// if(w < go) { VR_AT_Check(VR_AT_CountKind(AR_SP_OGRE) == 0, sprintf("no ogre before wave %g at skill %g", go, xSkill)); }
		if (w < go)
		{
			t0 = qc::VR_AT_CountKind (G->AID_LAVA_NAILS_) == 0.0f;
			bi::sprintf (qstr::no_ogre_before_wave_g_at, go, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// if(w < gf) { VR_AT_Check(VR_AT_CountKind(AR_SP_FIEND) == 0, sprintf("no fiend before wave %g at skill %g", gf, xSkill)); }
		if (w < gf)
		{
			t0 = qc::VR_AT_CountKind (G->QVR_HS_RIGHT_HIP_HOLSTER_) == 0.0f;
			bi::sprintf (qstr::no_fiend_before_wave_g_at, gf, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// if(w < gh) { VR_AT_Check(VR_AT_CountKind(AR_SP_HKNIGHT) == 0, sprintf("no death knight before wave %g at skill %g", gh, xSkill)); }
		if (w < gh)
		{
			t0 = qc::VR_AT_CountKind (G->AID_PLASMA_) == 0.0f;
			bi::sprintf (qstr::no_death_knight_before_wave_g, gh, xSkill);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// if(w >= g2 && VR_AT_HumanoidMaxTier() >= 2)
		t0 = w >= g2;
		if (QI (t0))
		{
			t1 = qc::VR_AT_HumanoidMaxTier () >= 2.0f;
		}
		if (t0 && t1)
		{
			// seen2 = 1;
			seen2 = 1.0f;
			// if(!first2) { first2 = w; }
			if (!QI (first2))
			{
				first2 = w;
			}
			// if(w >= g3 && VR_AT_HumanoidMaxTier() >= 3) { seen3 = 1; }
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
		// }
		w = w + 1.0f;
	}
	// VR_AT_Check(seen2 && first2 >= g2 && first2 <= g2 + 6, sprintf("the second rung arrives at wave %g (its gate %g) at skill %g", first2, g2, xSkill));
	t0 = (seen2 && (first2 >= g2)) && first2 <= (g2 + 6.0f);
	bi::sprintf (qstr::the_second_rung_arrives_at_wave, first2, g2, xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(seen3, sprintf("the third rung arrives too at skill %g", xSkill));
	bi::sprintf (qstr::the_third_rung_arrives_too_at, xSkill);
	qc::VR_AT_Check (seen3, Str (QI (F (OFS_RETURN))));
	// dprint(sprintf("arena: t5 gates at skill %g: second rung %g, third rung %g, dog %g, ogre %g, fiend %g, death knight %g\n", xSkill, g2, g3, gd, go, gf, gh));
	bi::dprint (bi::sprintf (qstr::arena_t5_gates_at_skill_g, xSkill, g2, g3, gd, go, gf, gh));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// }
}

// vr_arena_test.qc:1000
float VR_AT5_PlanBosses (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_PlanBosses);
	float n, i;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// VR_ARENA_Plan(xWave);
	qc::VR_ARENA_Plan (xWave);
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_boss[i]) { n = n + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		t0 = (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)) != 0.0f;
		if (t0)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1010
void VR_AT5_BossPlan (float xWave, float xSkill, float xWant, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_BossPlan);
	float got, sz, t0;
	// VR_AT_SetSkill(xSkill);
	qc::VR_AT_SetSkill (xSkill);
	// float got = VR_AT5_PlanBosses(xWave);
	got = qc::VR_AT5_PlanBosses (xWave);
	// float sz  = VR_AT5_PlanSize(xWave);
	sz = qc::VR_AT5_PlanSize (xWave);
	// VR_AT_Check(got == xWant, sprintf("%s: wave %g at skill %g plans %g bosses (want %g)", xWhat, xWave, xSkill, got, xWant));
	t0 = got == xWant;
	bi::sprintf (qstr::s_wave_g_at_skill_g, xWhat, xWave, xSkill, got, xWant);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(sz >= 1 && sz <= AR_PLAN_MAX, sprintf("%s: its plan of %g foes stays under the cap", xWhat, sz));
	t0 = (sz >= 1.0f) && (sz <= 40.0f);
	bi::sprintf (qstr::s_its_plan_of_g_foes, xWhat, sz);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// dprint(sprintf("arena: t5 %s: wave %g at skill %g -> %g foes, %g of them bosses\n", xWhat, xWave, xSkill, sz, got));
	bi::dprint (bi::sprintf (qstr::arena_t5_s_wave_g_at, xWhat, xWave, xSkill, sz, got));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// }
}

// vr_arena_test.qc:1022
void VR_AT5_Bosses ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Bosses);
	float sk, wantEvery, wantTwice, ternary, ternary_77503, want1, want2, ternary_77506, ternary_77507, ternary_77508,
	    ternary_77509, ternary_77510, ternary_77511, t0, t1;
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// wantEvery = sk < 1 ? 6 : 5;
		if (sk < 1.0f)
		{
			ternary = 6.0f;
		}
		else
		{
			ternary = 5.0f;
		}
		wantEvery = ternary;
		// wantTwice = sk >= 3 ? 1 : 0;
		if (sk >= 3.0f)
		{
			ternary_77503 = 1.0f;
		}
		else
		{
			ternary_77503 = 0.0f;
		}
		wantTwice = ternary_77503;
		// VR_AT_Check(VR_ARENA_BossEvery() == wantEvery, sprintf("a boss every %g waves at skill %g", wantEvery, sk));
		t0 = qc::VR_ARENA_BossEvery () == wantEvery;
		bi::sprintf (qstr::a_boss_every_g_waves_at, wantEvery, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_ARENA_BossTwice() == wantTwice, sprintf("%g big ones on a boss wave at skill %g", 1 + wantTwice, sk));
		t0 = qc::VR_ARENA_BossTwice () == wantTwice;
		bi::sprintf (qstr::g_big_ones_on_a_boss, 1.0f + wantTwice, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// dprint(sprintf("arena: t5 boss gap at skill %g -> every %g waves, %g big ones\n", sk, VR_ARENA_BossEvery(), 1 + VR_ARENA_BossTwice()));
		t0 = qc::VR_ARENA_BossEvery ();
		t1 = 1.0f + qc::VR_ARENA_BossTwice ();
		bi::dprint (bi::sprintf (qstr::arena_t5_boss_gap_at_skill, sk, t0, t1));
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(!VR_ARENA_IsBossWave(5),  "no boss wave on wave 5 at Easy");
	qc::VR_AT_Check (float (!qc::VR_ARENA_IsBossWave (5.0f)), qstr::no_boss_wave_on_wave_5);
	// VR_AT_Check(VR_ARENA_IsBossWave(6),   "the boss wave comes on wave 6 at Easy");
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (6.0f), qstr::the_boss_wave_comes_on_wave);
	// VR_AT_Check(VR_ARENA_IsBossWave(12),  "and on wave 12 (a boss every 6 there)");
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (12.0f), qstr::and_on_wave_12_a_boss);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// VR_AT_Check(VR_ARENA_IsBossWave(5) && !VR_ARENA_IsBossWave(6), "at Normal wave 5 as the knob says");
	t0 = qc::VR_ARENA_IsBossWave (5.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_ARENA_IsBossWave (6.0f);
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::at_normal_wave_5_as_the);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARENA_IsBossWave(5),   "and at Nightmare");
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (5.0f), qstr::and_at_nightmare);
	// cvar_set("vr_arena_skill_impact", "0");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// VR_AT_Check(VR_ARENA_BossEvery() == 5,  "at impact 0 the gap is vr_arena_boss_every at every skill");
		qc::VR_AT_Check (float (qc::VR_ARENA_BossEvery () == 5.0f), qstr::at_impact_0_the_gap_is);
		// VR_AT_Check(!VR_ARENA_BossTwice(),      "at impact 0 a boss wave brings the one it always had");
		qc::VR_AT_Check (float (!qc::VR_ARENA_BossTwice ()), qstr::at_impact_0_a_boss_wave);
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_skill_impact", "1");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// cvar_set("vr_arena_boss_every", "0");
	bi::cvar_set (qstr::vr_arena_boss_every, qstr::n0);
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// VR_AT_Check(VR_ARENA_BossEvery() == 0 && !VR_ARENA_IsBossWave(5) && !VR_ARENA_IsBossWave(6),
		t0 = qc::VR_ARENA_BossEvery () == 0.0f;
		if (QI (t0))
		{
			t1 = !qc::VR_ARENA_IsBossWave (5.0f);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !qc::VR_ARENA_IsBossWave (6.0f);
		}
		// "vr_arena_boss_every 0 means no boss waves at any skill");
		qc::VR_AT_Check (float (t0 && t1), qstr::vr_arena_boss_every_0_means);
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_boss_every", "5");
	bi::cvar_set (qstr::vr_arena_boss_every, qstr::n5);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// VR_AT5_BossPlan(5,  0, 0, "Easy holds its boss wave back");
	qc::VR_AT5_BossPlan (5.0f, 0.0f, 0.0f, qstr::easy_holds_its_boss_wave_back);
	// VR_AT5_BossPlan(6,  0, 1, "Easy's boss wave, a wave later");
	qc::VR_AT5_BossPlan (6.0f, 0.0f, 1.0f, qstr::easy_s_boss_wave_a_wave);
	// VR_AT5_BossPlan(12, 0, 1, "Easy's next one");
	qc::VR_AT5_BossPlan (12.0f, 0.0f, 1.0f, qstr::easy_s_next_one);
	// VR_AT5_BossPlan(5,  1, 1, "Normal's boss wave");
	qc::VR_AT5_BossPlan (5.0f, 1.0f, 1.0f, qstr::normal_s_boss_wave);
	// VR_AT5_BossPlan(10, 1, 1, "and the next, still the one it had");
	qc::VR_AT5_BossPlan (10.0f, 1.0f, 1.0f, qstr::and_the_next_still_the_one);
	// VR_AT5_BossPlan(5,  2, 1, "Hard's");
	qc::VR_AT5_BossPlan (5.0f, 2.0f, 1.0f, qstr::hard_s);
	// VR_AT5_BossPlan(5,  3, 2, "Nightmare brings two at once");
	qc::VR_AT5_BossPlan (5.0f, 3.0f, 2.0f, qstr::nightmare_brings_two_at_once);
	// VR_AT5_BossPlan(10, 3, 2, "two on every boss wave there");
	qc::VR_AT5_BossPlan (10.0f, 3.0f, 2.0f, qstr::two_on_every_boss_wave_there);
	// VR_AT5_BossPlan(15, 3, 2, "two even where its boss is a death knight");
	qc::VR_AT5_BossPlan (15.0f, 3.0f, 2.0f, qstr::two_even_where_its_boss_is);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_ARENA_Plan(10);
	qc::VR_ARENA_Plan (10.0f);
	// VR_AT_Check(ar_plan_boss[0] == 1 && ar_plan_boss[1] == 2, "its second big one is the flagged half one");
	qc::VR_AT_Check (float (float (G->ar_plan_boss[0] == 1.0f) && float (G->ar_plan_boss[1] == 2.0f)),
	                 qstr::its_second_big_one_is_the);
	// VR_AT_Check(ar_plan_kind[0] == AR_SP_OGRE && ar_plan_kind[1] == AR_SP_OGRE, "the same ogre twice");
	qc::VR_AT_Check (float (float (G->ar_plan_kind[0] == G->AID_LAVA_NAILS_) &&
	                        float (G->ar_plan_kind[1] == G->AID_LAVA_NAILS_)),
	                 qstr::the_same_ogre_twice);
	// VR_ARENA_Plan(15);
	qc::VR_ARENA_Plan (15.0f);
	// VR_AT_Check(ar_plan_kind[0] == AR_SP_HKNIGHT && ar_plan_kind[1] == AR_SP_HKNIGHT, "the same death knight twice where its boss is one");
	t1 = G->ar_plan_kind[1] == G->AID_PLASMA_;
	qc::VR_AT_Check (float (float (G->ar_plan_kind[0] == G->AID_PLASMA_) && t1), qstr::the_same_death_knight_twice_where);
	// ar_plan_kind[0], ar_plan_boss[0], ar_plan_kind[1], ar_plan_boss[1]));
	bi::dprint (bi::sprintf (qstr::arena_t5_a_nightmare_boss_wave,
	                         G->ar_plan_kind[0],
	                         G->ar_plan_boss[0],
	                         G->ar_plan_kind[1],
	                         G->ar_plan_boss[1]));
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// want1 = sk < 1 ? 76 : sk < 2 ? 101 : sk < 3 ? 126 : 151;
		if (sk < 1.0f)
		{
			ternary_77506 = 76.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77507 = 101.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77508 = 126.0f;
				}
				else
				{
					ternary_77508 = 151.0f;
				}
				ternary_77507 = ternary_77508;
			}
			ternary_77506 = ternary_77507;
		}
		want1 = ternary_77506;
		// want2 = sk < 1 ? 38 : sk < 2 ? 51 : sk < 3 ? 63 : 76;
		if (sk < 1.0f)
		{
			ternary_77509 = 38.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77510 = 51.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77511 = 63.0f;
				}
				else
				{
					ternary_77511 = 76.0f;
				}
				ternary_77510 = ternary_77511;
			}
			ternary_77509 = ternary_77510;
		}
		want2 = ternary_77509;
		// VR_AT_Check(VR_ARENA_BossHealth(80, 1) == want1, sprintf("a boss's bulk at skill %g is %g", sk, want1));
		t0 = qc::VR_ARENA_BossHealth (80.0f, 1.0f) == want1;
		bi::sprintf (qstr::a_boss_s_bulk_at_skill, sk, want1);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_ARENA_BossHealth(80, 2) == want2, sprintf("and its second half that (%g) at skill %g", want2, sk));
		t0 = qc::VR_ARENA_BossHealth (80.0f, 2.0f) == want2;
		bi::sprintf (qstr::and_its_second_half_that_g, want2, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// dprint(sprintf("arena: t5 boss bulk at skill %g -> %g and %g\n", sk, VR_ARENA_BossHealth(80, 1), VR_ARENA_BossHealth(80, 2)));
		F (OFS_RETURN) = qc::VR_ARENA_BossHealth (80.0f, 1.0f);
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ARENA_BossHealth (80.0f, 2.0f);
		bi::dprint (bi::sprintf (qstr::arena_t5_boss_bulk_at_skill, sk, t0, F (OFS_RETURN)));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_skill_impact", "0");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// VR_AT_Check(VR_ARENA_BossHealth(80, 1) == 101 && VR_ARENA_BossHealth(80, 2) == 51,
		t0 = qc::VR_ARENA_BossHealth (80.0f, 1.0f) == 101.0f;
		if (QI (t0))
		{
			t1 = qc::VR_ARENA_BossHealth (80.0f, 2.0f) == 51.0f;
		}
		// "at impact 0 a boss is vr_arena_boss_health's own bulk at every skill");
		qc::VR_AT_Check (float (t0 && t1), qstr::at_impact_0_a_boss_is);
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_skill_impact", "1");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// cvar_set("vr_arena_boss_health", "2");
	bi::cvar_set (qstr::vr_arena_boss_health, qstr::n2);
	// VR_AT_Check(VR_ARENA_BossHealth(80, 1) == 241, "vr_arena_boss_health 2 times Nightmare's 1.5");
	qc::VR_AT_Check (float (qc::VR_ARENA_BossHealth (80.0f, 1.0f) == 241.0f), qstr::vr_arena_boss_health_2_times);
	// VR_AT_Check(VR_ARENA_BossHealth(80, 2) == 121, "and its second one half that");
	qc::VR_AT_Check (float (qc::VR_ARENA_BossHealth (80.0f, 2.0f) == 121.0f), qstr::and_its_second_one_half_that);
	// cvar_set("vr_arena_boss_health", "1.25");
	bi::cvar_set (qstr::vr_arena_boss_health, qstr::n1_25);
	// cvar_set("vr_arena_skill_impact", "4");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n4);
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_BossHealth(80, 1) == 1 && VR_ARENA_BossHealth(80, 2) == 1, "a boss is never left with no bulk");
	t0 = qc::VR_ARENA_BossHealth (80.0f, 1.0f) == 1.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_BossHealth (80.0f, 2.0f) == 1.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_boss_is_never_left_with);
	// cvar_set("vr_arena_skill_impact", "1");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// }
}

// vr_arena_test.qc:1129
float VR_AT5_ArmourGap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_ArmourGap);
	float first, w, t0;
	// float first = 0;
	first = 0.0f;
	// for(w = 1; w <= 24; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(w <= 24.0f))
			break;
		// if(!VR_ARENA_ArmourKind(w)) { continue; }
		t0 = qc::VR_ARENA_ArmourKind (w);
		if (!QI (t0))
		{
			// if(!first) { first = w; continue; }
		}
		else if (!QI (first))
		{
			first = w;
			// return w - first;
		}
		else
		{
			return w - first;
			// }
		}
		w = w + 1.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_arena_test.qc:1143
float VR_AT5_OfferDupes (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_OfferDupes);
	float dup, i, j, t0;
	// float dup = 0;
	dup = 0.0f;
	// VR_ARK_Choose(xWave);
	qc::VR_ARK_Choose (xWave);
	// for(i = 0; i < ark_offer_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ark_offer_n))
			break;
		// for(j = i + 1; j < ark_offer_n; j++) { if(ark_offer_bit[i] == ark_offer_bit[j]) { dup = dup + 1; } }
		j = i + 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < G->ark_offer_n))
				break;
			qc::ArrayGet_ark_offer_bit (i);
			t0 = F (OFS_RETURN);
			t0 = t0 == (qc::ArrayGet_ark_offer_bit (j), F (OFS_RETURN));
			if (QI (t0))
			{
				dup = dup + 1.0f;
			}
			j = j + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return dup;
	return dup;
}

// vr_arena_test.qc:1159
void VR_AT5_Supplies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Supplies);
	float t1 = F (77520); // (read before written on a path: the VM's slot)
	float sk, want, ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507,
	    ternary_77508, ternary_77509, ternary_77510, ternary_77511, ternary_77512, ternary_77513, ternary_77514,
	    ternary_77515, ternary_77516, ternary_77517, ternary_77518, t0, t2, t3;
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// want = sk < 1 ? 3 : sk < 2 ? 2 : sk < 3 ? 2 : 1;
		if (sk < 1.0f)
		{
			ternary = 3.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77502 = 2.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77503 = 2.0f;
				}
				else
				{
					ternary_77503 = 1.0f;
				}
				ternary_77502 = ternary_77503;
			}
			ternary = ternary_77502;
		}
		want = ternary;
		// VR_AT_Check(VR_ARENA_MedkitCount(3) == want, sprintf("a wave clear drops %g medkits at skill %g", want, sk));
		t0 = qc::VR_ARENA_MedkitCount (3.0f) == want;
		bi::sprintf (qstr::a_wave_clear_drops_g_medkits, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_ARENA_MedkitCount(9) == want, sprintf("its medkits do not thin out with the wave (skill %g)", sk));
		t0 = qc::VR_ARENA_MedkitCount (9.0f) == want;
		bi::sprintf (qstr::its_medkits_do_not_thin_out, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// want = sk < 1 ? 3 : sk < 2 ? 4 : sk < 3 ? 5 : 6;
		if (sk < 1.0f)
		{
			ternary_77504 = 3.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77505 = 4.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77506 = 5.0f;
				}
				else
				{
					ternary_77506 = 6.0f;
				}
				ternary_77505 = ternary_77506;
			}
			ternary_77504 = ternary_77505;
		}
		want = ternary_77504;
		// VR_AT_Check(VR_AT5_ArmourGap() == want, sprintf("an armour every %g waves at skill %g", want, sk));
		t0 = qc::VR_AT5_ArmourGap () == want;
		bi::sprintf (qstr::an_armour_every_g_waves_at, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// want = sk < 1 ? 75 : sk < 2 ? 100 : sk < 3 ? 125 : 150;
		if (sk < 1.0f)
		{
			ternary_77507 = 75.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77508 = 100.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77509 = 125.0f;
				}
				else
				{
					ternary_77509 = 150.0f;
				}
				ternary_77508 = ternary_77509;
			}
			ternary_77507 = ternary_77508;
		}
		want = ternary_77507;
		// VR_AT_Check(VR_ARENA_KillScore(1, 0) == want, sprintf("a first rung kill is worth %g at skill %g", want, sk));
		t0 = qc::VR_ARENA_KillScore (1.0f, 0.0f) == want;
		bi::sprintf (qstr::a_first_rung_kill_is_worth, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// want = sk < 1 ? 900 : sk < 2 ? 1200 : sk < 3 ? 1500 : 1800;
		if (sk < 1.0f)
		{
			ternary_77510 = 900.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77511 = 1200.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77512 = 1500.0f;
				}
				else
				{
					ternary_77512 = 1800.0f;
				}
				ternary_77511 = ternary_77512;
			}
			ternary_77510 = ternary_77511;
		}
		want = ternary_77510;
		// VR_AT_Check(VR_ARENA_KillScore(3, 1) == want, sprintf("a third rung boss is worth %g at skill %g", want, sk));
		t0 = qc::VR_ARENA_KillScore (3.0f, 1.0f) == want;
		bi::sprintf (qstr::a_third_rung_boss_is_worth, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// want = sk < 1 ? 563 : sk < 2 ? 750 : sk < 3 ? 938 : 1125;
		if (sk < 1.0f)
		{
			ternary_77513 = 563.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77514 = 750.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77515 = 938.0f;
				}
				else
				{
					ternary_77515 = 1125.0f;
				}
				ternary_77514 = ternary_77515;
			}
			ternary_77513 = ternary_77514;
		}
		want = ternary_77513;
		// VR_AT_Check(VR_ARENA_WaveBonus(3) == want, sprintf("a wave clear's bonus is %g at skill %g", want, sk));
		t0 = qc::VR_ARENA_WaveBonus (3.0f) == want;
		bi::sprintf (qstr::a_wave_clear_s_bonus_is, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// want = sk < 1 ? 2 : sk < 2 ? 3 : sk < 3 ? 4 : 5;
		if (sk < 1.0f)
		{
			ternary_77516 = 2.0f;
		}
		else
		{
			if (sk < 2.0f)
			{
				ternary_77517 = 3.0f;
			}
			else
			{
				if (sk < 3.0f)
				{
					ternary_77518 = 4.0f;
				}
				else
				{
					ternary_77518 = 5.0f;
				}
				ternary_77517 = ternary_77518;
			}
			ternary_77516 = ternary_77517;
		}
		want = ternary_77516;
		// VR_AT_Check(VR_ARK_Opt_Count() == want, sprintf("a boss clear offers %g cards at skill %g", want, sk));
		t0 = qc::VR_ARK_Opt_Count () == want;
		bi::sprintf (qstr::a_boss_clear_offers_g_cards, want, sk);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// sk, VR_ARENA_MedkitCount(3), VR_AT5_ArmourGap(), VR_ARENA_KillScore(1, 0),
		t0 = qc::VR_ARENA_MedkitCount (3.0f);
		F (OFS_RETURN) = qc::VR_AT5_ArmourGap ();
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ARENA_KillScore (1.0f, 0.0f);
		// VR_ARENA_WaveBonus(3), VR_ARK_Opt_Count()));
		t2 = F (OFS_RETURN);
		t3 = qc::VR_ARENA_WaveBonus (3.0f);
		F (OFS_RETURN) = qc::VR_ARK_Opt_Count ();
		bi::dprint (bi::sprintf (qstr::arena_t5_at_skill_g_g, sk, t0, t1, t2, t3, F (OFS_RETURN)));
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_ArmourKind(3) == 1 && VR_ARENA_ArmourKind(4) == 0, "at Easy its armour comes on wave 3, not 4");
	t0 = qc::VR_ARENA_ArmourKind (3.0f) == 1.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_ArmourKind (4.0f) == 0.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::at_easy_its_armour_comes_on);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARENA_ArmourKind(4) == 0 && VR_ARENA_ArmourKind(6) == 1, "at Nightmare it waits until wave 6");
	t0 = qc::VR_ARENA_ArmourKind (4.0f) == 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_ArmourKind (6.0f) == 1.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::at_nightmare_it_waits_until_wave);
	// VR_AT_Check(VR_ARENA_ArmourKind(12) != 0 && VR_ARENA_ArmourKind(18) == 2, "and the heavier one still from wave 12 on");
	t0 = qc::VR_ARENA_ArmourKind (12.0f) != 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_ArmourKind (18.0f) == 2.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::and_the_heavier_one_still_from);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// cvar_set("vr_arena_medkits_after", "4");
	bi::cvar_set (qstr::vr_arena_medkits_after, qstr::n4);
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_MedkitCount(3) == AR_KIT_MAX, "an Easy clear never drops more than vr_arena_medkits_after's 4");
	F (OFS_RETURN) = qc::VR_ARENA_MedkitCount (3.0f);
	qc::VR_AT_Check (float (F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_), qstr::an_easy_clear_never_drops_more);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARENA_MedkitCount(3) == 3, "a Nightmare clear thins even vr_arena_medkits_after 4 (to 3)");
	qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 3.0f), qstr::a_nightmare_clear_thins_even_vr);
	// cvar_set("vr_arena_medkits_after", "1");
	bi::cvar_set (qstr::vr_arena_medkits_after, qstr::n1);
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// VR_AT_Check(VR_ARENA_MedkitCount(3) >= 1, "a wave clear still gives at least one medkit");
		qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) >= 1.0f), qstr::a_wave_clear_still_gives_at);
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_medkits_after", "0");
	bi::cvar_set (qstr::vr_arena_medkits_after, qstr::n0);
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// VR_AT_Check(VR_ARENA_MedkitCount(3) == 0, "vr_arena_medkits_after 0: no medkits at any skill");
		qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 0.0f), qstr::vr_arena_medkits_after_0_no_2);
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_armor_every", "12");
	bi::cvar_set (qstr::vr_arena_armor_every, qstr::n12);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_AT5_ArmourGap() == AR_ARMOR_MAX, "a Nightmare gap never stretches past vr_arena_armor_every's 12");
	F (OFS_RETURN) = qc::VR_AT5_ArmourGap ();
	qc::VR_AT_Check (float (F (OFS_RETURN) == G->IID_EMPATHY_SHIELDS_), qstr::a_nightmare_gap_never_stretches_past);
	// cvar_set("vr_arena_armor_every", "0");
	bi::cvar_set (qstr::vr_arena_armor_every, qstr::n0);
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// VR_AT_Check(VR_AT5_ArmourGap() == 0, "vr_arena_armor_every 0: no armour at any skill");
		qc::VR_AT_Check (float (qc::VR_AT5_ArmourGap () == 0.0f), qstr::vr_arena_armor_every_0_no_2);
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_arena_score_kill", "50");
	bi::cvar_set (qstr::vr_arena_score_kill, qstr::n50);
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_KillScore(1, 0) == 38, "vr_arena_score_kill 50 at Easy is 38");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 38.0f), qstr::vr_arena_score_kill_50_at);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARENA_KillScore(1, 0) == 75, "and at Nightmare 75");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 75.0f), qstr::and_at_nightmare_75);
	// cvar_set("vr_arena_score_kill", "1");
	bi::cvar_set (qstr::vr_arena_score_kill, qstr::n1);
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_KillScore(1, 0) >= 1, "a kill is never worth nothing");
	qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) >= 1.0f), qstr::a_kill_is_never_worth_nothing);
	// cvar_set("vr_arena_score_kill", "100");
	bi::cvar_set (qstr::vr_arena_score_kill, qstr::n100);
	// cvar_set("vr_arena_perk_count", "5");
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n5);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARK_Opt_Count() == ARK_POOL_N, "a Nightmare boss clear never offers more than the pool's size");
	F (OFS_RETURN) = qc::VR_ARK_Opt_Count ();
	qc::VR_AT_Check (float (F (OFS_RETURN) == G->FL_CLIENT_), qstr::a_nightmare_boss_clear_never_offers);
	// VR_AT_Check(VR_AT5_OfferDupes(5) == 0, "and its offer is a different perk on each card");
	qc::VR_AT_Check (float (qc::VR_AT5_OfferDupes (5.0f) == 0.0f), qstr::and_its_offer_is_a_different);
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARK_Opt_Count() == 4, "an Easy one offers four of them");
	qc::VR_AT_Check (float (qc::VR_ARK_Opt_Count () == 4.0f), qstr::an_easy_one_offers_four_of);
	// VR_AT_Check(VR_AT5_OfferDupes(10) == 0, "and nothing is offered twice there either");
	qc::VR_AT_Check (float (qc::VR_AT5_OfferDupes (10.0f) == 0.0f), qstr::and_nothing_is_offered_twice_there);
	// cvar_set("vr_arena_perk_count", "3");
	bi::cvar_set (qstr::vr_arena_perk_count, qstr::n3);
	// VR_AT_SetDefaults(); // (the knobs back to their defaults first: this block reads vr_arena_medkits_after 2 ...)
	qc::VR_AT_SetDefaults ();
	// cvar_set("vr_arena_skill_impact", "0");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	// for(sk = 0; sk <= 3; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk <= 3.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// VR_AT_Check(VR_ARENA_MedkitCount(3) == 2,    "at impact 0 a wave clear drops vr_arena_medkits_after's 2");
		qc::VR_AT_Check (float (qc::VR_ARENA_MedkitCount (3.0f) == 2.0f), qstr::at_impact_0_a_wave_clear);
		// VR_AT_Check(VR_AT5_ArmourGap() == 4,         "at impact 0 an armour comes every vr_arena_armor_every's 4");
		qc::VR_AT_Check (float (qc::VR_AT5_ArmourGap () == 4.0f), qstr::at_impact_0_an_armour_comes);
		// VR_AT_Check(VR_ARENA_KillScore(1, 0) == 100, "at impact 0 a kill is vr_arena_score_kill's 100");
		qc::VR_AT_Check (float (qc::VR_ARENA_KillScore (1.0f, 0.0f) == 100.0f), qstr::at_impact_0_a_kill_is);
		// VR_AT_Check(VR_ARENA_WaveBonus(3) == 750,    "at impact 0 a clear is 250 times the wave");
		qc::VR_AT_Check (float (qc::VR_ARENA_WaveBonus (3.0f) == 750.0f), qstr::at_impact_0_a_clear_is);
		// VR_AT_Check(VR_ARK_Opt_Count() == 3,         "at impact 0 a boss clear offers vr_arena_perk_count's 3");
		qc::VR_AT_Check (float (qc::VR_ARK_Opt_Count () == 3.0f), qstr::at_impact_0_a_boss_clear);
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetDefaults(); // (the knobs back to their defaults, the skill back to Normal)
	qc::VR_AT_SetDefaults ();
	// }
}

// vr_arena_test.qc:1259
void VR_AT5_BossWave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_BossWave);
	// if(!ar_mgr)
	if (!G->ar_mgr)
	{
		// VR_AT_Check(FALSE, "test 5's live boss wave needs the arena on (vr_arena 1)");
		F (OFS_PARM0) = G->cVR_OffHand;
		I (OFS_PARM1) = qstr::test_5_s_live_boss_wave.id ();
		QCPP_CALL (754756, 2, qct::VR_AT_Check);
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARENA_IsBossWave(5), "wave 5 is a boss wave at Nightmare");
	qc::VR_AT_Check (qc::VR_ARENA_IsBossWave (5.0f), qstr::wave_5_is_a_boss_wave);
	// VR_ARENA_FastForward(5);
	qc::VR_ARENA_FastForward (5.0f);
	// vr_at_step = 1;
	G->vr_at_step = 1.0f;
	// vr_at_until = time + 90;
	G->vr_at_until = G->time + 90.0f;
	// dprint("arena: t5 boss wave (Nightmare)\n");
	bi::dprint (qstr::arena_t5_boss_wave_nightmare_nl);
	// }
}

// vr_arena_test.qc:1275
// A boss's health with an elite's health factor taken out (VR_Attr_Gain's ceil(health * h) undone: h >= 1).
static float VR_AT5_PlanBulk (int b)
{
	QG_VIEW* const G = (QG_VIEW*)qcvm->globals;
	const float health = E (b)->health;
	if (!(int (E (b)->vr_attrs) & int (G->VR_ATT_DAGGER_))) // (VR_ATTR_ELITE)
		return health;
	const float h = qc::VR_Attr_StatOf (G->VR_ATT_DAGGER_, G->QVR_HS_RIGHT_UPPER_HOLSTER_); // (VR_ATTR_ST_HEALTH)
	return h > 1.0f ? qbi::floor (health / h + 0.001f) : health;
}

void VR_AT5_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float n, hi, lo, t0;
	int boss1, boss2, e;
	// entity boss1 = world;
	boss1 = G->world.ofs ();
	// entity boss2 = world;
	boss2 = G->world.ofs ();
	// float n = 0;
	n = 0.0f;
	// if(vr_at_step != 1) { return; }
	if (G->vr_at_step != 1.0f)
	{
		return;
	}
	// if(ar_wave < 5) { return; } // (its jump has not landed yet)
	if (G->ar_wave < 5.0f)
	{
		return;
	}
	// e = findflags(world, ar_slot, 5);
	e = bi::findflags (G->world, fld::ar_slot, 5.0f).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0 && e.ar_tier >= AR_BOSS_MARK)
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t1 = E (e)->ar_tier >= G->FL_CLIENT_;
		}
		if (t0 && t1)
		{
			// n = n + 1;
			n = n + 1.0f;
			// if(boss1 == world) { boss1 = e; }
			if (boss1 == G->world.ofs ())
			{
				boss1 = e;
				// else if(boss2 == world) { boss2 = e; }
			}
			else if (boss2 == G->world.ofs ())
			{
				boss2 = e;
			}
			// e = findflags(e, ar_slot, 5);
		}
		e = bi::findflags (Ent (e), fld::ar_slot, 5.0f).ofs ();
	}
	// }
	// if(n < 2) { return; } // (its second big one comes a beat after the first)
	if (n < 2.0f)
	{
		return;
	}
	// VR_AT_Check(n == 2, sprintf("a Nightmare boss wave has its two big ones in the field (%g)", n));
	t0 = n == 2.0f;
	bi::sprintf (qstr::a_nightmare_boss_wave_has_its, n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(boss1.vr_ag == 1 && boss2.vr_ag == 1, "both of them armed humanoids");
	t0 = E (boss1)->vr_ag == 1.0f;
	if (QI (t0))
	{
		t1 = E (boss2)->vr_ag == 1.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::both_of_them_armed_humanoids);
	// VR_AT_Check(boss1.ar_tier == 1 + AR_BOSS_MARK && boss2.ar_tier == 1 + AR_BOSS_MARK, "both worth a boss's tier");
	t0 = E (boss1)->ar_tier == 9.0f;
	if (QI (t0))
	{
		t1 = E (boss2)->ar_tier == 9.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::both_worth_a_boss_s_tier);
	// VR_AT_Check(boss1.classname == boss2.classname, "the same kind of big one");
	qc::VR_AT_Check (float (QCPP_SEQ (E (boss1)->classname, E (boss2)->classname)), qstr::the_same_kind_of_big_one);
	// (An elite's bulk is its plan's times the elite's health factor, ceil'd: taken out again here. The arena makes its
	// armed humanoids elites from vr_elite_arena_wave 4 by a hash of wave and index (ROUND26 "Enemy attributes; the
	// elite"): wave 5's second big one is one, 76 * 1.5 = 114; testfix1.)
	// hi = max(VR_AT5_PlanBulk(boss1), VR_AT5_PlanBulk(boss2));
	hi = qbi::max_ (VR_AT5_PlanBulk (boss1), VR_AT5_PlanBulk (boss2));
	// lo = min(VR_AT5_PlanBulk(boss1), VR_AT5_PlanBulk(boss2));
	lo = qbi::min_ (VR_AT5_PlanBulk (boss1), VR_AT5_PlanBulk (boss2));
	// VR_AT_Check(hi == 151 && lo == 76, sprintf("their bulk %g and %g (want 151 and 76)", hi, lo));
	t0 = (hi == 151.0f) && (lo == 76.0f);
	bi::sprintf (qstr::their_bulk_g_and_g_want, hi, lo);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// ar_wave, hi, lo, boss1.ar_tier, boss2.ar_tier, boss1.classname));
	bi::dprint (bi::sprintf (qstr::arena_t5_live_boss_wave_g,
	                         G->ar_wave,
	                         hi,
	                         lo,
	                         E (boss1)->ar_tier,
	                         E (boss2)->ar_tier,
	                         E (boss1)->classname.bits ()));
	// vr_at_step = 0;
	G->vr_at_step = 0.0f;
	// VR_AT_End();
	qc::VR_AT_End ();
	// }
}

// vr_arena_test.qc:1317
void VR_AT5_Scaling ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Scaling);
	float w, w1easy, w1norm, w1night, t0;
	bool t1;
	// VR_AT_SetSkill(0); float w1easy = VR_AT5_PlanSize(1);
	qc::VR_AT_SetSkill (0.0f);
	w1easy = qc::VR_AT5_PlanSize (1.0f);
	// VR_AT_SetSkill(1); float w1norm = VR_AT5_PlanSize(1);
	qc::VR_AT_SetSkill (1.0f);
	w1norm = qc::VR_AT5_PlanSize (1.0f);
	// VR_AT_SetSkill(3); float w1night = VR_AT5_PlanSize(1);
	qc::VR_AT_SetSkill (3.0f);
	w1night = qc::VR_AT5_PlanSize (1.0f);
	// VR_AT_Check(w1easy == 1, "wave 1 at Easy is a single unarmed grunt");
	qc::VR_AT_Check (float (w1easy == 1.0f), qstr::wave_1_at_easy_is_a);
	// VR_AT_Check(w1norm >= 1 && w1norm <= 2, "wave 1 at Normal is one or two grunts");
	t1 = w1norm <= 2.0f;
	qc::VR_AT_Check (float (float (w1norm >= 1.0f) && t1), qstr::wave_1_at_normal_is_one);
	// VR_AT_Check(w1night >= w1norm, "wave 1 at Nightmare is not thinner than at Normal");
	qc::VR_AT_Check (float (w1night >= w1norm), qstr::wave_1_at_nightmare_is_not);
	// dprint(sprintf("arena: t5 wave 1 -> %g %g %g foes (Easy Normal Nightmare)\n", w1easy, w1norm, w1night));
	bi::dprint (bi::sprintf (qstr::arena_t5_wave_1_g_g, w1easy, w1norm, w1night));
	// VR_AT5_PlanSizes(6, 5, 5, 5, 6, "wave 6");
	qc::VR_AT5_PlanSizes (6.0f, 5.0f, 5.0f, 5.0f, 6.0f, qstr::wave_6);
	// VR_AT5_PlanSizes(11, 5, 7, 8, 10, "wave 11");
	qc::VR_AT5_PlanSizes (11.0f, 5.0f, 7.0f, 8.0f, 10.0f, qstr::wave_11);
	// VR_AT5_PlanSizes(14, 5, 6, 7, 8, "wave 14");
	qc::VR_AT5_PlanSizes (14.0f, 5.0f, 6.0f, 7.0f, 8.0f, qstr::wave_14);
	// VR_AT5_PlanSizes(15, 5, 6, 7, 8, "wave 15 (a boss wave)");
	qc::VR_AT5_PlanSizes (15.0f, 5.0f, 6.0f, 7.0f, 8.0f, qstr::wave_15_a_boss_wave);
	// VR_AT5_Caps(8, 6, 8, 10, 12);
	qc::VR_AT5_Caps (8.0f, 6.0f, 8.0f, 10.0f, 12.0f);
	// VR_AT5_Caps(12, 9, 12, 15, 16); // (16 at Nightmare: AR_FIELD_MAX holds)
	qc::VR_AT5_Caps (12.0f, 9.0f, 12.0f, 15.0f, 16.0f);
	// for(w = 1; w <= 40; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(w <= 40.0f))
			break;
		// VR_AT_SetSkill(3);
		qc::VR_AT_SetSkill (3.0f);
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, sprintf("wave %g at Nightmare plans within the cap", w));
		t0 = (G->ar_plan_n >= 1.0f) && (G->ar_plan_n <= 40.0f);
		bi::sprintf (qstr::wave_g_at_nightmare_plans_within, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_SetSkill(1);
		qc::VR_AT_SetSkill (1.0f);
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(ar_plan_n >= 1 && ar_plan_n <= AR_PLAN_MAX, sprintf("wave %g at Normal plans within the cap", w));
		t1 = G->ar_plan_n <= 40.0f;
		t0 = (G->ar_plan_n >= 1.0f) && t1;
		bi::sprintf (qstr::wave_g_at_normal_plans_within, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		w = w + 1.0f;
	}
	// cvar_set("vr_arena_max_alive", "0");
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n0);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARENA_FieldCap() == 1, "vr_arena_max_alive 0 plays by its clamp (one foe up at once)");
	qc::VR_AT_Check (float (qc::VR_ARENA_FieldCap () == 1.0f), qstr::vr_arena_max_alive_0_plays);
	// cvar_set("vr_arena_max_alive", "99");
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n99);
	// VR_AT_Check(VR_ARENA_FieldCap() == AR_FIELD_MAX, "vr_arena_max_alive 99 plays by its clamp (AR_FIELD_MAX)");
	qc::VR_AT_Check (float (qc::VR_ARENA_FieldCap () == 16.0f), qstr::vr_arena_max_alive_99_plays);
	// cvar_set("vr_arena_max_alive", "8");
	bi::cvar_set (qstr::vr_arena_max_alive, qstr::n8);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// cvar_set("vr_arena_skill_impact", "4");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n4);
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_FieldCap() == 1, "a factor of 0 leaves the field's cap at one");
	qc::VR_AT_Check (float (qc::VR_ARENA_FieldCap () == 1.0f), qstr::a_factor_of_0_leaves_the);
	// for(w = 1; w <= 20; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(w <= 20.0f))
			break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan (w);
		// VR_AT_Check(ar_plan_n >= 1, sprintf("wave %g still plans a foe at a factor of 0", w));
		t0 = G->ar_plan_n >= 1.0f;
		bi::sprintf (qstr::wave_g_still_plans_a_foe, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		w = w + 1.0f;
	}
	// cvar_set("vr_arena_skill_impact", "1");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// VR_AT_SetSkill(0); VR_AT_Check(VR_ARENA_SkillTime(6, 1) == 8 && VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK) == 2,
	qc::VR_AT_SetSkill (0.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 8.0f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
		QCPP_CALL (755034, 2, qct::VR_ARENA_SkillTime);
		t1 = F (OFS_RETURN) == 2.0f;
	}
	// "at Easy the arena waits longer between waves and between its foes");
	qc::VR_AT_Check (float (t0 && t1), qstr::at_easy_the_arena_waits_longer);
	// VR_AT_SetSkill(1); VR_AT_Check(VR_ARENA_SkillTime(6, 1) == 6 && VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK) == 1.5,
	qc::VR_AT_SetSkill (1.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 6.0f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
		QCPP_CALL (755049, 2, qct::VR_ARENA_SkillTime);
		t1 = F (OFS_RETURN) == 1.5f;
	}
	// "at Normal the beats are the knobs themselves");
	qc::VR_AT_Check (float (t0 && t1), qstr::at_normal_the_beats_are_the);
	// VR_AT_SetSkill(2); VR_AT_Check(VR_ARENA_SkillTime(6, 1) == 4.8 && VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK) == 1.2,
	qc::VR_AT_SetSkill (2.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 4.80000019f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
		QCPP_CALL (755064, 2, qct::VR_ARENA_SkillTime);
		t1 = F (OFS_RETURN) == 1.20000005f;
	}
	// "at Hard they are shorter");
	qc::VR_AT_Check (float (t0 && t1), qstr::at_hard_they_are_shorter);
	// VR_AT_SetSkill(3); VR_AT_Check(VR_ARENA_SkillTime(6, 1) == 4 && VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK) == 1,
	qc::VR_AT_SetSkill (3.0f);
	t0 = qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 4.0f;
	if (QI (t0))
	{
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
		QCPP_CALL (755079, 2, qct::VR_ARENA_SkillTime);
		t1 = F (OFS_RETURN) == 1.0f;
	}
	// "at Nightmare shortest");
	qc::VR_AT_Check (float (t0 && t1), qstr::at_nightmare_shortest);
	// VR_AT_Check(VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK) >= AR_TICK, "a wave's foes never come in faster than its beat");
	F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
	F (OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL (755087, 2, qct::VR_ARENA_SkillTime);
	qc::VR_AT_Check (float (F (OFS_RETURN) >= G->cVR_Forcegrab_AfterFoe), qstr::a_wave_s_foes_never_come);
	// cvar_set("vr_arena_skill_impact", "4");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n4);
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_SkillTime(6, 1) == 6, "a factor of 0 leaves the beats as the knobs set them");
	qc::VR_AT_Check (float (qc::VR_ARENA_SkillTime (6.0f, 1.0f) == 6.0f), qstr::a_factor_of_0_leaves_the_2);
	// cvar_set("vr_arena_skill_impact", "1");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// dprint("arena: t5 beats: wave delay 8 6 4.8 4 and spawn gap 2 1.5 1.2 1 (Easy Normal Hard Nightmare)\n");
	bi::dprint (qstr::arena_t5_beats_wave_delay_8);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// }
}

// vr_arena_test.qc:1395
void VR_AT5_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT5_Begin);
	float soft, hard, worst;
	bool t0;
	// cvar_set("vr_arena_skill_impact", "1");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// VR_AT5_FactorAt(1, VR_AT5_EASY, VR_AT5_HARD, VR_AT5_NIGHTMARE, "impact 1");   // the table's own steps
	qc::VR_AT5_FactorAt (1.0f, G->VR_BLADE_FROM_AXE_, G->VR_MELEE_ARM_, G->VR_MELEE_GUN_LAND_, qstr::impact_1);
	// VR_AT5_FactorAt(0, 1, 1, 1, "impact 0");                                      // the skill changes nothing
	qc::VR_AT5_FactorAt (0.0f, 1.0f, 1.0f, 1.0f, qstr::impact_0);
	// VR_AT5_FactorAt(2, 0.5, 1.5, 2, "impact 2");                                  // the deviation from 1 doubled
	qc::VR_AT5_FactorAt (2.0f, 0.5f, 1.5f, 2.0f, qstr::impact_2);
	// cvar_set("vr_arena_skill_impact", "10");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n10);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// VR_AT_Check(VR_ARENA_Skill(0, 5, 9) == 1, "Normal is always as the knobs say");
	qc::VR_AT_Check (float (qc::VR_ARENA_Skill (0.0f, 5.0f, 9.0f) == 1.0f), qstr::normal_is_always_as_the_knobs);
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_Skill(0, 2, 3) == 0, "the factor is never below 0");
	qc::VR_AT_Check (float (qc::VR_ARENA_Skill (0.0f, 2.0f, 3.0f) == 0.0f), qstr::the_factor_is_never_below_0);
	// cvar_set("vr_arena_skill_impact", "1");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// VR_AT_SetSkill(0); float soft = VR_AT5_Factor();
	qc::VR_AT_SetSkill (0.0f);
	soft = qc::VR_AT5_Factor ();
	// VR_AT_SetSkill(2); float hard = VR_AT5_Factor();
	qc::VR_AT_SetSkill (2.0f);
	hard = qc::VR_AT5_Factor ();
	// VR_AT_SetSkill(3); float worst = VR_AT5_Factor();
	qc::VR_AT_SetSkill (3.0f);
	worst = qc::VR_AT5_Factor ();
	// VR_AT_Check(soft < 1 && hard > 1 && worst > hard, "Easy softer, Hard and Nightmare harder");
	t0 = (soft < 1.0f) && (hard > 1.0f);
	qc::VR_AT_Check (float (t0 && float (worst > hard)), qstr::easy_softer_hard_and_nightmare_harder);
	// VR_AT5_Scaling();  // (what the factor does to a wave: its counts, the field's cap, the arena's beats)
	qc::VR_AT5_Scaling ();
	// VR_AT5_Gate(AR_W_TIER2, 13, 10, 8, 6, "the ladder's second rung");
	qc::VR_AT5_Gate (G->MOVETYPE_BOUNCE_, 13.0f, 10.0f, 8.0f, 6.0f, qstr::the_ladder_s_second_rung);
	// VR_AT5_Gate(AR_W_TIER3, 21, 18, 16, 14, "the ladder's third rung");
	qc::VR_AT5_Gate (G->QVR_PARTICLE_PRESET_BATTERYSMOKE_, 21.0f, 18.0f, 16.0f, 14.0f, qstr::the_ladder_s_third_rung);
	// VR_AT5_Gate(AR_W_KNIGHT, 7, 4, 2, 2, "the knights");
	qc::VR_AT5_Gate (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 7.0f, 4.0f, 2.0f, 2.0f, qstr::the_knights);
	// VR_AT5_Gate(AR_W_DOG, 9, 6, 4, 2, "the dogs");
	qc::VR_AT5_Gate (G->QVR_HS_RIGHT_HIP_HOLSTER_, 9.0f, 6.0f, 4.0f, 2.0f, qstr::the_dogs);
	// VR_AT5_Gate(AR_W_OGRE, 11, 8, 6, 4, "the ogres");
	qc::VR_AT5_Gate (G->FL_CLIENT_, 11.0f, 8.0f, 6.0f, 4.0f, qstr::the_ogres);
	// VR_AT5_Gate(AR_W_FIEND, 15, 12, 10, 8, "the fiends");
	qc::VR_AT5_Gate (G->IID_EMPATHY_SHIELDS_, 15.0f, 12.0f, 10.0f, 8.0f, qstr::the_fiends);
	// VR_AT5_Gate(AR_W_HKNIGHT, 19, 16, 14, 12, "the death knights");
	qc::VR_AT5_Gate (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 19.0f, 16.0f, 14.0f, 12.0f, qstr::the_death_knights);
	// VR_AT5_Gate(4, 7, 4, 2, 2, "the unarmed window of the early waves");
	qc::VR_AT5_Gate (4.0f, 7.0f, 4.0f, 2.0f, 2.0f, qstr::the_unarmed_window_of_the_early);
	// cvar_set("vr_arena_skill_impact", "0");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n0);
	// VR_AT5_Gate(AR_W_FIEND, 12, 12, 12, 12, "the fiends at impact 0");
	qc::VR_AT5_Gate (G->IID_EMPATHY_SHIELDS_, 12.0f, 12.0f, 12.0f, 12.0f, qstr::the_fiends_at_impact_0);
	// cvar_set("vr_arena_skill_impact", "2");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n2);
	// VR_AT5_Gate(AR_W_HKNIGHT, 22, 16, 12, 8, "the death knights at impact 2");
	qc::VR_AT5_Gate (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 22.0f, 16.0f, 12.0f, 8.0f, qstr::the_death_knights_at_impact_2);
	// cvar_set("vr_arena_skill_impact", "4");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n4);
	// VR_AT5_Gate(AR_W_HKNIGHT, 28, 16, 8, 2, "the death knights at impact 4 (wave 2 is the floor)");
	qc::VR_AT5_Gate (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 28.0f, 16.0f, 8.0f, 2.0f, qstr::the_death_knights_at_impact_4);
	// cvar_set("vr_arena_skill_impact", "1");
	bi::cvar_set (qstr::vr_arena_skill_impact, qstr::n1);
	// VR_AT5_Early();      // (the first waves' unarmed share and its window)
	qc::VR_AT5_Early ();
	// VR_AT5_Bestiary();   // (which species, and which boss, from which wave)
	qc::VR_AT5_Bestiary ();
	// VR_AT5_ObeyGates(1); // (the live plans obey the gates at Normal ...)
	qc::VR_AT5_ObeyGates (1.0f);
	// VR_AT5_ObeyGates(3); // (... and at Nightmare, where everything arrives early)
	qc::VR_AT5_ObeyGates (3.0f);
	// VR_AT5_Bosses();     // (a boss wave's gap, how many big ones it brings, and how big they are)
	qc::VR_AT5_Bosses ();
	// VR_AT5_Supplies();   // (a wave clear's medkits and armour, a kill's and a clear's score, a boss clear's offers)
	qc::VR_AT5_Supplies ();
	// VR_AT5_BossWave();
	qc::VR_AT5_BossWave ();
	// }
}

// vr_arena_test.qc:1456
float VR_AT_LyingBodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_LyingBodies);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = findflags(world, ar_expiring, 1);
	e = bi::findflags (G->world, fld::ar_expiring, 1.0f).ofs ();
	// while(e) { n = n + VR_ARENA_BodyLies(e); e = findflags(e, ar_expiring, 1); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		n = n + qc::VR_ARENA_BodyLies (Ent (e));
		e = bi::findflags (Ent (e), fld::ar_expiring, 1.0f).ofs ();
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1465
float VR_AT_FoeGuns ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_FoeGuns);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e) { n = n + VR_EnemyWeapons_CountedIn(e, TRUE); e = find(e, classname, "thrown_weapon"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		n = n + qc::VR_EnemyWeapons_CountedIn (Ent (e), G->TRUE_);
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1474
float VR_AT_Live (Ent xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Live);
	int e;
	// if(xEnt == world) { return FALSE; }
	if (xEnt == G->world)
	{
		return 0.0f;
	}
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e) { if(e == xEnt) { return TRUE; } e = nextent(e); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		if (e == xEnt.ofs ())
		{
			return G->TRUE_;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return FALSE;
	return 0.0f;
}

// vr_arena_test.qc:1509
float VR_AT6_Edicts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Edicts);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e) { n = n + 1; e = nextent(e); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		n = n + 1.0f;
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1517
float VR_AT6_CountClass (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_CountClass);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, xClass);
	e = bi::find (G->world, fld::classname, xClass).ofs ();
	// while(e) { n = n + 1; e = find(e, classname, xClass); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		n = n + 1.0f;
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1525
float VR_AT6_Drops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Drops);
	float n, t0;
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.ar_drop > 0 && e.model != "") { n = n + 1; } // (a drop still lying there: not picked up)
		t0 = E (e)->ar_drop > 0.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (e)->model, qstr::empty));
		}
		if (t0 && QF (t1))
		{
			n = n + 1.0f;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_arena_test.qc:1537
float VR_AT6_Bodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Bodies);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.ar_slot < 0) { n = n + 1; }
		if (E (e)->ar_slot < 0.0f)
		{
			n = n + 1.0f;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_arena_test.qc:1550
float VR_AT6_Stuck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Stuck);
	float n;
	int e, t0;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e) { if(e.model != "" && VR_AxeStick_IsStuck(e)) { n = n + 1; } e = find(e, classname, "thrown_weapon"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		t0 = QI (QCPP_SNE (E (e)->model, qstr::empty));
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
	// return n;
	return n;
}

// vr_arena_test.qc:1564
float VR_AT6_Passing (float xKept)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Passing);
	float n, t0, t2;
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int e;
	// float n = 0;
	n = 0.0f;
	// for(e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(xKept)
		if (xKept != 0.0f)
		{
			// if(e.classname == "thrown_weapon" && e.model != "" && !e.vr_drop_fade &&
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
				// (VR_AxeStick_IsStuck(e) || e.vr_monster_drop <= 0))
				t1 = QI (qc::VR_AxeStick_IsStuck (Ent (e)));
				t2 = QF (t1) != 0.0f;
				if (!QI (t2))
				{
					t2 = E (e)->vr_monster_drop <= 0.0f;
				}
				t1 = QI (QF (t1) || t2);
			}
			if (t0 && QF (t1))
			{
				// n = n + 1 + (e.weaponinst != world);
				t1 = QI (E (e)->weaponinst != G->world);
				n = (n + 1.0f) + QF (t1);
			}
			// else if(((e.flags & FL_MONSTER) && e.health > 0) || e.classname == "vr_smallgib" || e.classname == "vr_limb" ||
		}
		else
		{
			t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI (E (e)->health > 0.0f);
			}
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
				// e.classname == "vr_limb_fountain" || e.classname == "vr_ar_debris" || e.classname == "vr_blow" ||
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
				// e.classname == "bullethole" || e.classname == "vr_wornpack")
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::bullethole));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_wornpack));
			}
			if (t0 || QF (t1))
			{
				// n = n + 1;
				n = n + 1.0f;
			}
			// }
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return n;
	return n;
}

// vr_arena_test.qc:1597
void VR_AT_GunBad (Ent e, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunBad);
	// if(e.vr_at_gunbad == 1) { return; }
	if (E (e)->vr_at_gunbad == 1.0f)
	{
		return;
	}
	// e.vr_at_gunbad = 1;
	e.set (&qfields::vr_at_gunbad, 1.0f);
	// vr_at6_gunbad = vr_at6_gunbad + 1;
	G->vr_at6_gunbad = G->vr_at6_gunbad + 1.0f;
	// if(vr_at6_gunbad <= 8)
	if (G->vr_at6_gunbad <= 8.0f)
	{
		// xWhy));
		bi::dprint (bi::sprintf (qstr::arena_t6_broken_gun_g_s,
		                         G->vr_at6_gunbad,
		                         E (e)->classname.bits (),
		                         E (e)->netname.bits (),
		                         E (e)->origin,
		                         xWhy));
		// dprint(sprintf(" owner %s (health %g), alpha %g, fade %g, flags %g, solid %g, movetype %g;", e.owner.classname,
		// e.owner.health, e.alpha, e.vr_drop_fade, e.flags, e.solid, e.movetype));
		bi::dprint (bi::sprintf (qstr::owner_s_health_g_alpha_g,
		                         E (E (e)->owner)->classname.bits (),
		                         E (E (e)->owner)->health,
		                         E (e)->alpha,
		                         E (e)->vr_drop_fade,
		                         E (e)->flags,
		                         E (e)->solid,
		                         E (e)->movetype));
		// dprint(sprintf(" nextthink in %g, born %g, now %g\n", e.nextthink - time, e.vr_drop_born, time));
		bi::dprint (bi::sprintf (qstr::nextthink_in_g_born_g_now, E (e)->nextthink - G->time, E (e)->vr_drop_born, G->time));
	}
	// };
}

// vr_arena_test.qc:1612
void VR_AT_GunScan ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_GunScan);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int t2 = I (87718); // (read before written on a path: the VM's slot)
	int t3 = I (87719); // (read before written on a path: the VM's slot)
	int e, g_, t0;
	// for(e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.model == "") { continue; }
		if (QCPP_SEQ (E (e)->model, qstr::empty))
		{
			// vr_at6_gunscans = vr_at6_gunscans + 1;
		}
		else
		{
			G->vr_at6_gunscans = G->vr_at6_gunscans + 1.0f;
			// if(e.vr_drop_fade)
			if (E (e)->vr_drop_fade != 0.0f)
			{
				// if(time > e.vr_drop_fade + VR_DROPCAP_FADE + 0.5) { VR_AT_GunBad(e, "its fade stalled"); }
				if (G->time > ((E (e)->vr_drop_fade + G->VR_RAGDOLL_LETGO_SPARE_) + 0.5f))
				{
					qc::VR_AT_GunBad (Ent (e), qstr::its_fade_stalled);
				}
				// continue;
				// if(e.carry_player == world && e.fg_state == 0 && (e.solid == SOLID_NOT || e.handtouch != wpnthrow_handtouch))
			}
			else
			{
				t0 = QI (E (e)->carry_player == G->world);
				if (t0)
				{
					t1 = E (e)->fg_state == 0.0f;
				}
				t0 = QI (QF (t0) && t1);
				if (t0)
				{
					t1 = E (e)->solid == G->cVR_OffHand;
					if (!QI (t1))
					{
						t2 = QI (E (e)->handtouch != G->wpnthrow_handtouch);
					}
					t1 = t1 || QF (t2);
				}
				if (QF (t0) && t1)
				{
					// VR_AT_GunBad(e, "not to be taken (no hand touch or force grab), not fading");
					qc::VR_AT_GunBad (Ent (e), qstr::not_to_be_taken_no_hand);
				}
				// if(e.vr_rigid && e.carry_player == world && !VR_AxeStick_IsStuck(e) && !physicsdamp(e, '0 0 0', 1, 1, 0, '0 0 0'))
				t0 = QI (E (e)->vr_rigid);
				t1 = QF (t0) != 0.0f;
				if (QI (t1))
				{
					t1 = E (e)->carry_player == G->world;
				}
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
					// if(e.vr_at_gunbad == 0) { e.vr_at_gunbad = 2; }
					if (E (e)->vr_at_gunbad == 0.0f)
					{
						Ent (e).set (&qfields::vr_at_gunbad, 2.0f);
						// else if(e.vr_at_gunbad >= 2) { e.vr_at_gunbad = e.vr_at_gunbad + 1; }
					}
					else if (E (e)->vr_at_gunbad >= 2.0f)
					{
						t1 = QF (QCPP_ADDRESS (e, fld::vr_at_gunbad, 755594));
						QCPP_STOREP (QI (t1), QI (E (e)->vr_at_gunbad + 1.0f));
					}
					// if(e.vr_at_gunbad >= 4) { VR_AT_GunBad(e, "no rigid body"); }
					if (E (e)->vr_at_gunbad >= 4.0f)
					{
						qc::VR_AT_GunBad (Ent (e), qstr::no_rigid_body);
					}
					// else if(e.vr_at_gunbad >= 2)
				}
				else if (E (e)->vr_at_gunbad >= 2.0f)
				{
					// e.vr_at_gunbad = 0;
					Ent (e).set (&qfields::vr_at_gunbad, 0.0f);
				}
				// }
			}
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// for(e = find(world, classname, "vr_ag_weapon"); e; e = find(e, classname, "vr_ag_weapon"))
	e = bi::find (G->world, fld::classname, qstr::vr_ag_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// vr_at6_gunscans = vr_at6_gunscans + 1;
		G->vr_at6_gunscans = G->vr_at6_gunscans + 1.0f;
		// entity g = e.owner;
		g_ = E (e)->owner.ofs ();
		// if(e.model != "" && (g == world || (g.vr_ag_prop != e && g.vr_ag_prop2 != e)))
		t0 = QI (QCPP_SNE (E (e)->model, qstr::empty));
		if (t0)
		{
			t1 = g_ == G->world.ofs ();
			if (!QI (t1))
			{
				t2 = QI (E (g_)->vr_ag_prop.ofs () != e);
				if (t2)
				{
					t3 = QI (E (g_)->vr_ag_prop2.ofs () != e);
				}
				t2 = QI (QF (t2) && QF (t3));
			}
			t1 = t1 || QF (t2);
		}
		if (QF (t0) && t1)
		{
			// VR_AT_GunBad(e, "a foe's held weapon its holder no longer holds");
			qc::VR_AT_GunBad (Ent (e), qstr::a_foe_s_held_weapon_its);
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::vr_ag_weapon).ofs ();
	}
	// };
}

// vr_arena_test.qc:1660
float VR_AT6_KillOne (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_KillOne);
	float mode, ternary, t0, t1;
	int p, e, next;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(p == world) { return 0; }
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	// entity e = findflags(world, ar_slot, xWave);
	e = bi::findflags (G->world, fld::ar_slot, xWave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, ar_slot, xWave);
		next = bi::findflags (Ent (e), fld::ar_slot, xWave).ofs ();
		// if(e.health > 0 && e.takedamage && e.ar_slot == xWave && time >= e.vr_at6_spare)
		t1 = E (e)->takedamage;
		t0 = (E (e)->health > 0.0f) && t1;
		if (QI (t0))
		{
			t1 = E (e)->ar_slot == xWave;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = G->time >= E (e)->vr_at6_spare;
		}
		if (t0 && t1)
		{
			// vr_at6_blows = vr_at6_blows + 1;
			G->vr_at6_blows = G->vr_at6_blows + 1.0f;
			// float mode = VR_ARENA_Mod(vr_at6_blows, 3);
			mode = qc::VR_ARENA_Mod (G->vr_at6_blows, 3.0f);
			// if(mode == 2 && e.vr_ag_prop && !e.vr_at6_spare)
			t1 = E (e)->vr_ag_prop.bits ();
			t0 = (mode == 2.0f) && t1;
			if (QI (t0))
			{
				t1 = !E (e)->vr_at6_spare;
			}
			if (t0 && t1)
			{
				// makevectors(e.angles);
				bi::makevectors (E (e)->angles);
				// VR_AG_Disarm(e, v_right * crandom() - v_forward, 150, "the soak's blow");
				F (OFS_RETURN) = qc::crandom ();
				qc::VR_AG_Disarm (Ent (e), (G->v_right * F (OFS_RETURN)) - G->v_forward, 150.0f, qstr::the_soak_s_blow);
				// e.vr_at6_spare = time + AR_T6_SPARE;
				Ent (e).set (&qfields::vr_at6_spare, G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// return 1;
				return 1.0f;
			}
			// T_Damage(e, p, p, e.health + (mode == 0 ? 100 : 1));
			t0 = E (e)->health;
			if (mode == 0.0f)
			{
				ternary = 100.0f;
			}
			else
			{
				ternary = 1.0f;
			}
			qc::T_Damage (Ent (e), Ent (p), Ent (p), t0 + ternary);
			// return 1;
			return 1.0f;
		}
		// e = next;
		e = next;
	}
	// }
	// return 0;
	return 0.0f;
}

// vr_arena_test.qc:1687
void VR_AT6_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Begin);
	// vr_at6_gunbad = 0;
	G->vr_at6_gunbad = 0.0f;
	// vr_at6_blows = 0;
	G->vr_at6_blows = 0.0f;
	// vr_at6_gunscans = 0;
	G->vr_at6_gunscans = 0.0f;
	// vr_at6_delay = cvar_hget(cvarh_vr_arena_wave_rest);
	F (OFS_PARM0) = G->cvarh_vr_arena_wave_rest;
	QCPP_BUILTIN (755722, 1, 241); // cvar_hget
	G->vr_at6_delay = F (OFS_RETURN);
	// cvar_set("vr_arena_wave_rest", "1");
	bi::cvar_set (qstr::vr_arena_wave_rest, qstr::n1);
	// cvar_set("vr_arena_countdown", "0"); // (the soak: no countdown either; VR_AT_End puts it back)
	bi::cvar_set (qstr::vr_arena_countdown, qstr::n0);
	// cvar_set("vr_arena_wave_size", "1.75"); // (the default's bigger waves: the soak is bounded with them)
	bi::cvar_set (qstr::vr_arena_wave_size, qstr::n1_75);
	// vr_at6_wave = ar_wave;
	G->vr_at6_wave = G->ar_wave;
	// vr_at6_e0 = 0;
	G->vr_at6_e0 = 0.0f;
	// vr_at6_lo0 = 100000;
	G->vr_at6_lo0 = 100000.0f;
	// vr_at6_lo1 = 100000;
	G->vr_at6_lo1 = 100000.0f;
	// vr_at6_peak = 0;
	G->vr_at6_peak = 0.0f;
	// vr_at6_long = 0;
	G->vr_at6_long = 0.0f;
	// vr_at_until = time + 400;
	G->vr_at_until = G->time + 400.0f;
	// dprint(sprintf("arena: test 6 soak to wave %g\n", AR_T6_WAVES));
	bi::sprintf (qstr::arena_test_6_soak_to_wave, G->FL_MONSTER_);
	bi::dprint (Str (QI (F (OFS_RETURN))));
	// }
}

// vr_arena_test.qc:1706
void VR_AT6_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Finish);
	float e1, d1, waves, span, grow, on, t0, t1;
	int pl, w;
	// float e1 = VR_AT6_Edicts();
	e1 = qc::VR_AT6_Edicts ();
	// float d1 = VR_AT6_Drops();
	d1 = qc::VR_AT6_Drops ();
	// float waves = ar_wave - vr_at6_w0;
	waves = G->ar_wave - G->vr_at6_w0;
	// float span = (AR_T6_WAVES - AR_T6_FROM) - (AR_T6_SPAN - 1);
	span = 13.0f;
	// float grow = vr_at6_lo1 - vr_at6_lo0;
	grow = G->vr_at6_lo1 - G->vr_at6_lo0;
	// vr_at6_d0, d1));
	bi::dprint (bi::sprintf (qstr::arena_t6_waves_g_edicts_g, waves, G->vr_at6_e0, e1, G->vr_at6_peak, G->vr_at6_d0, d1));
	// dprint(sprintf("arena: t6 floor %g -> %g over %g waves\n", vr_at6_lo0, vr_at6_lo1, span));
	bi::dprint (bi::sprintf (qstr::arena_t6_floor_g_g_over, G->vr_at6_lo0, G->vr_at6_lo1, span));
	// dprint(sprintf("arena: t6 bodies %g guns %g (stuck %g) longest wave %g s\n", VR_AT6_Bodies(),
	// VR_AT6_CountClass("thrown_weapon"), VR_AT6_Stuck(), vr_at6_long));
	t0 = qc::VR_AT6_Bodies ();
	t1 = qc::VR_AT6_CountClass (qstr::thrown_weapon);
	F (OFS_RETURN) = qc::VR_AT6_Stuck ();
	bi::dprint (bi::sprintf (qstr::arena_t6_bodies_g_guns_g, t0, t1, F (OFS_RETURN), G->vr_at6_long));
	// VR_AT6_Passing(FALSE), VR_AT6_Passing(TRUE)));
	t0 = qc::VR_AT6_Passing (G->cVR_OffHand);
	bi::dprint (bi::sprintf (qstr::arena_t6_left_out_of_the, t0, qc::VR_AT6_Passing (G->TRUE_)));
	// VR_AT_Check(ar_wave >= AR_T6_WAVES, "the soak reached its last wave");
	qc::VR_AT_Check (float (G->ar_wave >= G->FL_MONSTER_), qstr::the_soak_reached_its_last_wave);
	// VR_AT_Check(vr_at6_long < AR_STALL, "no wave stalled");
	qc::VR_AT_Check (float (G->vr_at6_long < G->VR_GRENSHOT_KNOCK_MIN_), qstr::no_wave_stalled);
	// VR_AT_Check(grow <= AR_T6_LEAK * span, "the map grows no faster than a wave clear's drops");
	qc::VR_AT_Check (float (grow <= span), qstr::the_map_grows_no_faster_than);
	// VR_AT_Check(VR_AT_LyingBodies() <= cvar_hget(cvarh_vr_arena_corpse_max), "no more bodies lie than vr_arena_corpse_max");
	t0 = qc::VR_AT_LyingBodies ();
	qc::VR_AT_Check (float (t0 <= qbi::cvar_hget (G->cvarh_vr_arena_corpse_max)), qstr::no_more_bodies_lie_than_vr);
	// VR_AT_Check(VR_AT_FoeGuns() <= cvar_hget(cvarh_vr_arena_gun_max), "no more of the foes' guns lie than vr_arena_gun_max");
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
	// vr_dropcap_mended));
	bi::dprint (bi::sprintf (qstr::arena_t6_gun_scan_g_weapons, G->vr_at6_gunscans, G->vr_at6_gunbad, G->vr_dropcap_mended));
	// entity pl = VR_PlayerAlive();
	pl = qc::VR_PlayerAlive ().ofs ();
	// entity w = CreateThrownWeapon(pl, WID_SHOTGUN, 0, world, pl.origin + '64 0 16', '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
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
	// VR_EnemyWeapons_Fade(w);
	qc::VR_EnemyWeapons_Fade (Ent (w));
	// w.think = SUB_Null;
	Ent (w).set (&qfields::think, G->SUB_Null);
	// VR_EnemyWeapons_MendFades();
	qc::VR_EnemyWeapons_MendFades ();
	// float on = w.think == VR_EnemyWeapons_FadeThink;
	on = E (w)->think == G->VR_EnemyWeapons_FadeThink;
	// w.think = SUB_Null;
	Ent (w).set (&qfields::think, G->SUB_Null);
	// w.vr_drop_fade = time - 5;
	Ent (w).set (&qfields::vr_drop_fade, G->time - 5.0f);
	// VR_EnemyWeapons_MendFades();
	qc::VR_EnemyWeapons_MendFades ();
	// VR_AT_Check(on && !VR_AT_Live(w), "a stopped gun fade is taken up again, a long overdue one removed");
	t0 = on != 0.0f;
	if (QI (t0))
	{
		t0 = !qc::VR_AT_Live (Ent (w));
	}
	qc::VR_AT_Check (float (on && t0), qstr::a_stopped_gun_fade_is_taken);
	// VR_AT_Check(vr_at6_gunscans > 0 && vr_at6_gunbad == 0, "no broken guns (no body, not to be taken, a stalled fade, an orphaned held one)");
	qc::VR_AT_Check (float (float (G->vr_at6_gunscans > 0.0f) && float (G->vr_at6_gunbad == 0.0f)),
	                 qstr::no_broken_guns_no_body_not);
	// cvar_set("vr_arena_wave_rest", ftos(vr_at6_delay));
	bi::cvar_set (qstr::vr_arena_wave_rest, Str (QI (bi::ftos (G->vr_at6_delay).bits ())));
	// VR_AT_End();
	qc::VR_AT_End ();
	// }
}

// vr_arena_test.qc:1747
void VR_AT6_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT6_Frame);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float n, passing, kept, net, t0, t2;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 6 needs the arena (vrarena, or vr_arena 1)"); VR_AT6_Finish(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_6_needs_the_arena_vrarena);
		qc::VR_AT6_Finish ();
		return;
	}
	// if(ar_wave != vr_at6_wave) // (a new wave: count what the last one left)
	if (G->ar_wave != G->vr_at6_wave)
	{
		// vr_at6_wave = ar_wave;
		G->vr_at6_wave = G->ar_wave;
		// vr_at_until = time + 400;
		G->vr_at_until = G->time + 400.0f;
		// float n = VR_AT6_Edicts();
		n = qc::VR_AT6_Edicts ();
		// if(n > vr_at6_peak) { vr_at6_peak = n; }
		if (n > G->vr_at6_peak)
		{
			G->vr_at6_peak = n;
		}
		// if(ar_wave == AR_T6_FROM) { vr_at6_e0 = n; vr_at6_d0 = VR_AT6_Drops(); vr_at6_w0 = ar_wave; }
		if (G->ar_wave == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			G->vr_at6_e0 = n;
			G->vr_at6_d0 = qc::VR_AT6_Drops ();
			G->vr_at6_w0 = G->ar_wave;
		}
		// float passing = VR_AT6_Passing(FALSE);
		passing = qc::VR_AT6_Passing (G->cVR_OffHand);
		// float kept = VR_AT6_Passing(TRUE);
		kept = qc::VR_AT6_Passing (G->TRUE_);
		// float net = n - VR_AT6_Drops() - passing - kept;
		t0 = n - qc::VR_AT6_Drops ();
		net = (t0 - passing) - kept;
		// if((ar_wave >= AR_T6_FROM && ar_wave < AR_T6_FROM + AR_T6_SPAN) || ar_wave > AR_T6_WAVES - AR_T6_SPAN)
		t0 = (G->ar_wave >= G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) && (G->ar_wave < 20.0f);
		if (t0 || (G->ar_wave > 28.0f))
		{
			// net, passing, kept));
			bi::dprint (bi::sprintf (qstr::arena_t6_wave_g_g_staying, G->ar_wave, net, passing, kept));
		}
		// if(ar_wave >= AR_T6_FROM && ar_wave < AR_T6_FROM + AR_T6_SPAN && net < vr_at6_lo0) { vr_at6_lo0 = net; }
		t0 = (G->ar_wave >= G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) && (G->ar_wave < 20.0f);
		if (t0 && (net < G->vr_at6_lo0))
		{
			G->vr_at6_lo0 = net;
		}
		// if(ar_wave > AR_T6_WAVES - AR_T6_SPAN && net < vr_at6_lo1) { vr_at6_lo1 = net; }
		t1 = net < G->vr_at6_lo1;
		if ((G->ar_wave > 28.0f) && t1)
		{
			G->vr_at6_lo1 = net;
		}
		// if(VR_ARENA_Mod(ar_wave, 4) == 0)
		t0 = qc::VR_ARENA_Mod (G->ar_wave, 4.0f) == 0.0f;
		if (QI (t0))
		{
			// VR_AT6_Drops(), VR_AT6_Bodies(), VR_AT6_CountClass("thrown_weapon"), VR_AT6_Stuck(), ar_score));
			t0 = qc::VR_AT6_Drops ();
			t1 = qc::VR_AT6_Bodies ();
			t2 = qc::VR_AT6_CountClass (qstr::thrown_weapon);
			F (OFS_RETURN) = qc::VR_AT6_Stuck ();
			bi::dprint (
			    bi::sprintf (qstr::arena_t6_wave_g_edicts_g, G->ar_wave, n, t0, t1, t2, F (OFS_RETURN), G->ar_score));
			// localcmd("vr_physics_mem\n"); // (Box3D's memory as the soak goes: its contact manifolds' pools, MP_PLAN B21)
			bi::localcmd (qstr::vr_physics_mem_nl);
		}
		// if(ar_wave >= AR_T6_WAVES) { VR_AT6_Finish(); return; }
		if (G->ar_wave >= G->FL_MONSTER_)
		{
			qc::VR_AT6_Finish ();
			return;
		}
		// if(ar_wave >= 1 && time - ar_wave_at > vr_at6_long) { vr_at6_long = time - ar_wave_at; }
	}
	if (G->ar_wave >= 1.0f && (G->time - G->ar_wave_at) > G->vr_at6_long)
	{
		G->vr_at6_long = G->time - G->ar_wave_at;
	}
	// VR_AT_GunScan();
	qc::VR_AT_GunScan ();
	// VR_AT6_KillOne(ar_wave);
	qc::VR_AT6_KillOne (G->ar_wave);
	// }
}

// vr_arena_test.qc:1796
Ent VR_AT7_Body ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Body);
	int b;
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// b.classname = "vr_at7_body";
	Ent (b).set (&qfields::classname, qstr::vr_at7_body);
	// b.health = -10;
	Ent (b).set (&qfields::health, -10.0f);
	// b.ar_slot = -1;
	Ent (b).set (&qfields::ar_slot, -1.0f);
	// VR_ARENA_BodyDown(b);
	qc::VR_ARENA_BodyDown (Ent (b));
	// return b;
	return Ent (b);
}

// vr_arena_test.qc:1806
Ent VR_AT7_Drop (float xWave, Str xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Drop);
	int d;
	// entity d = spawn();
	d = bi::spawn ().ofs ();
	// d.classname = "vr_at7_drop";
	Ent (d).set (&qfields::classname, qstr::vr_at7_drop);
	// d.ar_drop = 1;
	Ent (d).set (&qfields::ar_drop, 1.0f);
	// d.ar_drop_wave = xWave;
	Ent (d).set (&qfields::ar_drop_wave, xWave);
	// d.model = xModel;
	Ent (d).set (&qfields::model, xModel);
	// return d;
	return Ent (d);
}

// vr_arena_test.qc:1816
Ent VR_AT7_Gun (Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Gun);
	int g_;
	// entity g = CreateThrownWeapon(xBy, WID_SHOTGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_SHOTGUN)),
	I (OFS_RETURN) = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (4.0f)).ofs ();
	// xBy.origin + '0 0 24', '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = 0.0f;
	g_ = QCALLI (qc::CreateThrownWeapon,
	             xBy,
	             4.0f,
	             0.0f,
	             F (OFS_RETURN),
	             E (xBy)->origin + glm::vec3 (0.0f, 0.0f, 24.0f),
	             glm::vec3 (0.0f, 0.0f, 0.0f),
	             glm::vec3 (0.0f, 0.0f, 0.0f),
	             glm::vec3 (0.0f, 0.0f, 0.0f));
	// return g;
	return Ent (g_);
}

// vr_arena_test.qc:1824
void VR_AT7_PutAway (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_PutAway);
	// if(g != world && !g.vr_drop_fade) { VR_Carry_Forget(g); remove(g); }
	if (g_ != G->world && !E (g_)->vr_drop_fade)
	{
		qc::VR_Carry_Forget (g_);
		bi::remove (g_);
	}
	// }
}

// vr_arena_test.qc:1830
void VR_AT7_Guns (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Guns);
	float g0, taken0, t1;
	int m, g1, g2, g3, gp, g4, g5, g6, t0;
	// float g0 = VR_AT_FoeGuns();
	g0 = qc::VR_AT_FoeGuns ();
	// float taken0 = ar_mgr.ark_taken;
	taken0 = E (G->ar_mgr)->ark_taken;
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// cvar_set("vr_arena_gun_max", ftos(g0 + 2));
	bi::cvar_set (qstr::vr_arena_gun_max, Str (QI (bi::ftos (g0 + 2.0f).bits ())));
	// entity m = spawn();
	m = bi::spawn ().ofs ();
	// m.classname = "vr_at7_foe";
	Ent (m).set (&qfields::classname, qstr::vr_at7_foe);
	// m.flags = FL_MONSTER;
	Ent (m).set (&qfields::flags, G->FL_MONSTER_);
	// setorigin(m, p.origin);
	bi::setorigin (Ent (m), E (p)->origin);
	// entity g1 = VR_AT7_Gun(m);
	g1 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	// entity g2 = VR_AT7_Gun(m);
	g2 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	// VR_AT_Check(g1 != world && g2 != world, "guns: a foe's drop made");
	qc::VR_AT_Check (float (float (g1 != G->world.ofs ()) && float (g2 != G->world.ofs ())), qstr::guns_a_foe_s_drop_made);
	// if(g1 == world || g2 == world) { remove(m); ar_mgr.ark_taken = taken0; return; }
	if ((g1 == G->world.ofs ()) || (g2 == G->world.ofs ()))
	{
		bi::remove (Ent (m));
		G->ar_mgr.set (&qfields::ark_taken, taken0);
		return;
	}
	// VR_AT_Check(VR_EnemyWeapons_CountedIn(g1, TRUE), "guns: a foe's drop is counted");
	qc::VR_AT_Check (qc::VR_EnemyWeapons_CountedIn (Ent (g1), G->TRUE_), qstr::guns_a_foe_s_drop_is);
	// g1.fg_state = 1; // (pulled by a force grab: spared)
	Ent (g1).set (&qfields::fg_state, 1.0f);
	// entity g3 = VR_AT7_Gun(m);
	g3 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	// VR_AT_Check(VR_AT_FoeGuns() == g0 + 2, "guns: past vr_arena_gun_max the oldest fades");
	qc::VR_AT_Check (float (qc::VR_AT_FoeGuns () == (g0 + 2.0f)), qstr::guns_past_vr_arena_gun_max);
	// VR_AT_Check(!g1.vr_drop_fade && g2.vr_drop_fade, "guns: one pulled is spared, the next oldest fades");
	t1 = E (g2)->vr_drop_fade;
	qc::VR_AT_Check (float (float (!E (g1)->vr_drop_fade) && t1), qstr::guns_one_pulled_is_spared_the);
	// entity gp = VR_AT7_Gun(p);
	gp = qc::VR_AT7_Gun (p).ofs ();
	// VR_AT_Check(!VR_EnemyWeapons_CountedIn(gp, TRUE), "guns: one the player dropped is never counted");
	qc::VR_AT_Check (float (!qc::VR_EnemyWeapons_CountedIn (Ent (gp), G->TRUE_)), qstr::guns_one_the_player_dropped_is);
	// VR_AT_Check(VR_AT_FoeGuns() == g0 + 2 && !g3.vr_drop_fade, "guns: and takes nothing's place");
	t0 = QI (qc::VR_AT_FoeGuns () == (g0 + 2.0f));
	if (t0)
	{
		t1 = !E (g3)->vr_drop_fade;
	}
	qc::VR_AT_Check (float (QF (t0) && t1), qstr::guns_and_takes_nothing_s_place);
	// ar_mgr.ark_taken = ARK_SPOIL;
	G->ar_mgr.set (&qfields::ark_taken, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// entity g4 = VR_AT7_Gun(m);
	g4 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	// entity g5 = VR_AT7_Gun(m);
	g5 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	// VR_AT_Check(VR_AT_FoeGuns() == g0 + 4 && !g3.vr_drop_fade, "guns: Spoils keeps twice vr_arena_gun_max");
	t0 = QI (qc::VR_AT_FoeGuns () == (g0 + 4.0f));
	if (t0)
	{
		t1 = !E (g3)->vr_drop_fade;
	}
	qc::VR_AT_Check (float (QF (t0) && t1), qstr::guns_spoils_keeps_twice_vr_arena);
	// ar_mgr.ark_taken = 0;
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// entity g6 = VR_AT7_Gun(m);
	g6 = qc::VR_AT7_Gun (Ent (m)).ofs ();
	// VR_AT_Check(VR_AT_FoeGuns() == g0 + 2 && !g1.vr_drop_fade, "guns: Spoils gone, the cap is vr_arena_gun_max again");
	t0 = QI (qc::VR_AT_FoeGuns () == (g0 + 2.0f));
	if (t0)
	{
		t1 = !E (g1)->vr_drop_fade;
	}
	qc::VR_AT_Check (float (QF (t0) && t1), qstr::guns_spoils_gone_the_cap_is);
	// g1.fg_state = 0;
	Ent (g1).set (&qfields::fg_state, 0.0f);
	// VR_AT7_PutAway(g1); VR_AT7_PutAway(g2); VR_AT7_PutAway(g3); VR_AT7_PutAway(g4); VR_AT7_PutAway(g5); VR_AT7_PutAway(g6);
	qc::VR_AT7_PutAway (Ent (g1));
	qc::VR_AT7_PutAway (Ent (g2));
	qc::VR_AT7_PutAway (Ent (g3));
	qc::VR_AT7_PutAway (Ent (g4));
	qc::VR_AT7_PutAway (Ent (g5));
	qc::VR_AT7_PutAway (Ent (g6));
	// VR_AT7_PutAway(gp);
	qc::VR_AT7_PutAway (Ent (gp));
	// remove(m);
	bi::remove (Ent (m));
	// ar_mgr.ark_taken = taken0;
	G->ar_mgr.set (&qfields::ark_taken, taken0);
	// }
}

// vr_arena_test.qc:1871
void VR_AT7_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Begin);
	float n0, t0, t1;
	int p, d3;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 7 needs the arena (vrarena, or vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_7_needs_the_arena_vrarena);
		qc::VR_AT_End ();
		return;
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(p == world) { VR_AT_Check(FALSE, "test 7 needs a player"); VR_AT_End(); return; }
	if (p == G->world.ofs ())
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_7_needs_a_player);
		qc::VR_AT_End ();
		return;
	}
	// VR_AT7_Guns(p);
	qc::VR_AT7_Guns (Ent (p));
	// float n0 = VR_AT_LyingBodies();
	n0 = qc::VR_AT_LyingBodies ();
	// cvar_set("vr_arena_corpse_fade", "2");
	bi::cvar_set (qstr::vr_arena_corpse_fade, qstr::n2);
	// cvar_set("vr_arena_corpse_max", ftos(n0 + 3));
	bi::cvar_set (qstr::vr_arena_corpse_max, Str (QI (bi::ftos (n0 + 3.0f).bits ())));
	// vr_at7_held0 = p.mainhand_held;
	G->vr_at7_held0 = E (p)->mainhand_held;
	// vr_at7_b0 = VR_AT7_Body();
	G->vr_at7_b0 = qc::VR_AT7_Body ();
	// VR_Hand_Take(p, cVR_MainHand, vr_at7_b0); // (a hand on it)
	qc::VR_Hand_Take (Ent (p), G->TRUE_, G->vr_at7_b0);
	// vr_at7_b1 = VR_AT7_Body();
	G->vr_at7_b1 = qc::VR_AT7_Body ();
	// vr_at7_b2 = VR_AT7_Body();
	G->vr_at7_b2 = qc::VR_AT7_Body ();
	// vr_at7_b3 = VR_AT7_Body();
	G->vr_at7_b3 = qc::VR_AT7_Body ();
	// VR_AT_Check(VR_AT_LyingBodies() == n0 + 3, "bodies: past vr_arena_corpse_max the oldest fades");
	qc::VR_AT_Check (float (qc::VR_AT_LyingBodies () == (n0 + 3.0f)), qstr::bodies_past_vr_arena_corpse_max);
	// VR_AT_Check(VR_ARENA_BodyLies(vr_at7_b0) && !VR_ARENA_BodyLies(vr_at7_b1),
	t0 = qc::VR_ARENA_BodyLies (G->vr_at7_b0);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_ARENA_BodyLies (G->vr_at7_b1);
	}
	// "bodies: one held is kept, the next oldest fades");
	qc::VR_AT_Check (float (t0 && t1), qstr::bodies_one_held_is_kept_the);
	// VR_AT_Check(vr_at7_b2.ar_expire >= time + 1.5 - 0.01 && vr_at7_b2.ar_expire <= time + 2.5 + 0.01,
	t1 = (G->time + 1.5f) - 0.00999999978f;
	t0 = E (G->vr_at7_b2)->ar_expire >= t1;
	if (QI (t0))
	{
		t1 = E (G->vr_at7_b2)->ar_expire <= ((G->time + 2.5f) + 0.00999999978f);
	}
	// "bodies: one's time is vr_arena_corpse_fade give or take a quarter");
	qc::VR_AT_Check (float (t0 && t1), qstr::bodies_one_s_time_is_vr);
	// cvar_set("vr_arena_corpse_max", "0");
	bi::cvar_set (qstr::vr_arena_corpse_max, qstr::n0);
	// vr_at7_b4 = VR_AT7_Body();
	G->vr_at7_b4 = qc::VR_AT7_Body ();
	// vr_at7_b4.vr_corpse = 1; // (still dying)
	G->vr_at7_b4.set (&qfields::vr_corpse, 1.0f);
	// vr_at7_b5 = VR_AT7_Body();
	G->vr_at7_b5 = qc::VR_AT7_Body ();
	// vr_at7_b5.fg_state = 1;  // (pulled by a force grab)
	G->vr_at7_b5.set (&qfields::fg_state, 1.0f);
	// cvar_set("vr_arena_item_waves", "2");
	bi::cvar_set (qstr::vr_arena_item_waves, qstr::n2);
	// vr_at7_d1 = VR_AT7_Drop(1, "progs/w_medkit.mdl");
	G->vr_at7_d1 = qc::VR_AT7_Drop (1.0f, qstr::progs_w_medkit_mdl);
	// vr_at7_d2 = VR_AT7_Drop(2, "progs/w_medkit.mdl");
	G->vr_at7_d2 = qc::VR_AT7_Drop (2.0f, qstr::progs_w_medkit_mdl);
	// entity d3 = VR_AT7_Drop(2, "");
	d3 = qc::VR_AT7_Drop (2.0f, qstr::empty).ofs ();
	// vr_at7_d4 = VR_AT7_Drop(1, "progs/w_medkit.mdl");
	G->vr_at7_d4 = qc::VR_AT7_Drop (1.0f, qstr::progs_w_medkit_mdl);
	// vr_at7_d4.fg_state = 1;
	G->vr_at7_d4.set (&qfields::fg_state, 1.0f);
	// VR_ARENA_DropsExpire(3);
	qc::VR_ARENA_DropsExpire (3.0f);
	// VR_AT_Check(!VR_AT_Live(d3), "drops: one picked up goes at the next clear");
	qc::VR_AT_Check (float (!qc::VR_AT_Live (Ent (d3))), qstr::drops_one_picked_up_goes_at);
	// VR_AT_Check(vr_at7_d1.ar_expiring && !vr_at7_d2.ar_expiring, "drops: two clears old they fade, one clear old not");
	t0 = E (G->vr_at7_d1)->ar_expiring;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !E (G->vr_at7_d2)->ar_expiring;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::drops_two_clears_old_they_fade);
	// vr_at_step = 1;
	G->vr_at_step = 1.0f;
	// vr_at_until = time + 20;
	G->vr_at_until = G->time + 20.0f;
	// dprint("arena: test 7 cleanup\n");
	bi::dprint (qstr::arena_test_7_cleanup_nl);
	// }
}

// vr_arena_test.qc:1914
void VR_AT7_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT7_Frame);
	float t0, t1;
	int p;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(vr_at_step == 1)
	if (G->vr_at_step == 1.0f)
	{
		// if(p) { VR_Hand_Take(p, cVR_MainHand, vr_at7_b0); } // (held: taken again every beat, as a held ragdoll's limb is)
		if (p)
		{
			qc::VR_Hand_Take (Ent (p), G->TRUE_, G->vr_at7_b0);
		}
		// VR_ARENA_Leftovers();
		qc::VR_ARENA_Leftovers ();
		// if(VR_AT_Live(vr_at7_b1) || VR_AT_Live(vr_at7_b2) || VR_AT_Live(vr_at7_b3) || VR_AT_Live(vr_at7_d1)) { return; }
		t0 = qc::VR_AT_Live (G->vr_at7_b1);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_AT_Live (G->vr_at7_b2);
		}
		if (((t0 || F (OFS_RETURN)) || qc::VR_AT_Live (G->vr_at7_b3)) || qc::VR_AT_Live (G->vr_at7_d1))
		{
			return;
		}
		// VR_AT_Check(VR_AT_Live(vr_at7_b0) && vr_at7_b0.alpha == 0, "bodies: held, it outlives its time, seen whole");
		t0 = qc::VR_AT_Live (G->vr_at7_b0);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (G->vr_at7_b0)->alpha == 0.0f;
		}
		qc::VR_AT_Check (float (t0 && t1), qstr::bodies_held_it_outlives_its_time);
		// VR_AT_Check(VR_AT_Live(vr_at7_b5), "bodies: pulled by a force grab, it outlives its time");
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_b5), qstr::bodies_pulled_by_a_force_grab);
		// VR_AT_Check(VR_AT_Live(vr_at7_b4), "bodies: still dying, it outlives its time");
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_b4), qstr::bodies_still_dying_it_outlives_its);
		// VR_AT_Check(VR_AT_Live(vr_at7_d4), "drops: pulled by a force grab, it outlives its time");
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_d4), qstr::drops_pulled_by_a_force_grab);
		// VR_AT_Check(VR_AT_Live(vr_at7_d2), "drops: one clear old, it lies on");
		qc::VR_AT_Check (qc::VR_AT_Live (G->vr_at7_d2), qstr::drops_one_clear_old_it_lies);
		// if(p) { VR_Hand_Take(p, cVR_MainHand, vr_at7_held0); }
		if (p)
		{
			qc::VR_Hand_Take (Ent (p), G->TRUE_, G->vr_at7_held0);
		}
		// vr_at7_b5.fg_state = 0;
		G->vr_at7_b5.set (&qfields::fg_state, 0.0f);
		// vr_at7_d4.fg_state = 0;
		G->vr_at7_d4.set (&qfields::fg_state, 0.0f);
		// vr_at7_b4.vr_corpse = 2;
		G->vr_at7_b4.set (&qfields::vr_corpse, 2.0f);
		// vr_at7_let = time;
		G->vr_at7_let = G->time;
		// vr_at_step = 2;
		G->vr_at_step = 2.0f;
		// return;
		return;
	}
	// if(VR_AT_Live(vr_at7_b0) || VR_AT_Live(vr_at7_b5) || VR_AT_Live(vr_at7_b4) || VR_AT_Live(vr_at7_d4)) { return; }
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
	// remove(vr_at7_d2);
	bi::remove (G->vr_at7_d2);
	// VR_AT_End();
	qc::VR_AT_End ();
	// }
}

// vr_arena_test.qc:1951
float VR_AT8_Bodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT8_Bodies);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(substring(e.classname, 0, 8) == "monster_" && e.health <= 0) { n = n + 1; }
		if (QCPP_SEQ (bi::substring (E (e)->classname, 0.0f, 8.0f).id (), qstr::monster) && E (e)->health <= 0.0f)
		{
			n = n + 1.0f;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_arena_test.qc:1963
void VR_AT8_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT8_Begin);
	float n;
	int p, e, next;
	// if(ar_mgr) { VR_AT_Check(FALSE, "test 8 needs a map with no arena (e1m1)"); VR_AT_End(); return; }
	if (G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_8_needs_a_map_with);
		qc::VR_AT_End ();
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world) { VR_AT_Check(FALSE, "test 8 needs a player"); VR_AT_End(); return; }
	if (p == G->world.ofs ())
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_8_needs_a_player);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT_Check (VR_ArenaNoSave () == 0 ? 1.0f : 0.0f, Str::engine ("the same map saves with no arena"));
	// float n = 0;
	n = 0.0f;
	// entity e = findflags(world, flags, FL_MONSTER);
	e = bi::findflags (G->world, fld::flags, G->FL_MONSTER_).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, flags, FL_MONSTER);
		next = bi::findflags (Ent (e), fld::flags, G->FL_MONSTER_).ofs ();
		// if(e.health > 0 && e.takedamage) { T_Damage(e, p, p, e.health + 1); n = n + 1; }
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + 1.0f);
			n = n + 1.0f;
		}
		// e = next;
		e = next;
	}
	// }
	// VR_AT_Check(n > 0, "the map's monsters felled");
	qc::VR_AT_Check (float (n > 0.0f), qstr::the_map_s_monsters_felled);
	// vr_at8_n0 = -1;
	G->vr_at8_n0 = -1.0f;
	// vr_at8_t0 = time;
	G->vr_at8_t0 = G->time;
	// vr_at_until = time + AR_T8_WAIT + 10;
	G->vr_at_until = (G->time + G->VR_MELEE_JUMP_) + 10.0f;
	// dprint(sprintf("arena: test 8 felled %g monsters\n", n));
	bi::dprint (bi::sprintf (qstr::arena_test_8_felled_g_monsters, n));
	// }
}

// vr_arena_test.qc:1983
void VR_AT8_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT8_Frame);
	float n1, marked, t0;
	int e;
	// if(vr_at8_n0 < 0) { vr_at8_n0 = VR_AT8_Bodies(); return; } // (a frame on: their deaths through)
	if (G->vr_at8_n0 < 0.0f)
	{
		G->vr_at8_n0 = qc::VR_AT8_Bodies ();
		return;
	}
	// if(time < vr_at8_t0 + AR_T8_WAIT) { return; }
	if (G->time < (G->vr_at8_t0 + G->VR_MELEE_JUMP_))
	{
		return;
	}
	// float n1 = VR_AT8_Bodies();
	n1 = qc::VR_AT8_Bodies ();
	// float marked = 0;
	marked = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.ar_expiring || e.ar_fell || e.ar_expire) { marked = marked + 1; }
		t0 = E (e)->ar_expiring;
		t0 = t0 || E (e)->ar_fell;
		if (t0 || E (e)->ar_expire)
		{
			marked = marked + 1.0f;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// time - vr_at8_t0, marked));
	bi::dprint (bi::sprintf (qstr::arena_t8_bodies_g_g_after, G->vr_at8_n0, n1, G->time - G->vr_at8_t0, marked));
	// VR_AT_Check(vr_at8_n0 > 0, "the felled monsters left bodies");
	qc::VR_AT_Check (float (G->vr_at8_n0 > 0.0f), qstr::the_felled_monsters_left_bodies);
	// VR_AT_Check(marked == 0, "off the arena the cleanup marks nothing");
	qc::VR_AT_Check (float (marked == 0.0f), qstr::off_the_arena_the_cleanup_marks);
	// VR_AT_End();
	qc::VR_AT_End ();
	// }
}

// vr_arena_test.qc:2024
float VR_AT9_Wave (float i)
{
	const FnFrame frame (fnum::VR_AT9_Wave);
	// if(i == 0) { return 1; }
	if (i == 0.0f)
	{
		return 1.0f;
	}
	// if(i == 1) { return 5; }
	if (i == 1.0f)
	{
		return 5.0f;
	}
	// if(i == 2) { return 10; }
	if (i == 2.0f)
	{
		return 10.0f;
	}
	// return 20;
	return 20.0f;
}

// vr_arena_test.qc:2033
void VR_AT9_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT9_Next);
	// vr_at9_target = VR_AT9_Wave(vr_at9_n);
	G->vr_at9_target = qc::VR_AT9_Wave (G->vr_at9_n);
	// VR_ARENA_FastForward(vr_at9_target);
	qc::VR_ARENA_FastForward (G->vr_at9_target);
	// vr_at9_peak = 0;
	G->vr_at9_peak = 0.0f;
	// vr_at9_kill = time + AR_T9_KILL;
	G->vr_at9_kill = G->time + G->FL_CLIENT_;
	// vr_at_until = time + 200;
	G->vr_at_until = G->time + 200.0f;
	// }
}

// vr_arena_test.qc:2042
void VR_AT9_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT9_Begin);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float i, w, n1, t0;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 9 needs the arena (vrarena, or vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_9_needs_the_arena_vrarena);
		qc::VR_AT_End ();
		return;
	}
	// for(i = 0; i < AR_T9_WAVES; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
			break;
		// float w = VR_AT9_Wave(i);
		w = qc::VR_AT9_Wave (i);
		// cvar_set("vr_arena_wave_size", "1");
		bi::cvar_set (qstr::vr_arena_wave_size, qstr::n1);
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan (w);
		// float n1 = ar_plan_n;
		n1 = G->ar_plan_n;
		// cvar_set("vr_arena_wave_size", "1.75");
		bi::cvar_set (qstr::vr_arena_wave_size, qstr::n1_75);
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan (w);
		// dprint(sprintf("arena: t9 table wave %g total %g (size 1: %g) pool %g\n", w, ar_plan_n, n1, VR_ARENA_Pool(w)));
		F (OFS_RETURN) = qc::VR_ARENA_Pool (w);
		bi::dprint (bi::sprintf (qstr::arena_t9_table_wave_g_total, w, G->ar_plan_n, n1, F (OFS_RETURN)));
		// VR_AT_Check(ar_plan_n > n1, sprintf("wave %g is bigger at wave size 1.75 than at 1", w));
		t0 = G->ar_plan_n > n1;
		bi::sprintf (qstr::wave_g_is_bigger_at_wave, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		i = i + 1.0f;
	}
	// VR_AT_Check(VR_ARENA_Pool(1) == 6 && VR_ARENA_Pool(5) == 7 && VR_ARENA_Pool(9) == 8 && VR_ARENA_Pool(20) == 8,
	t0 = qc::VR_ARENA_Pool (1.0f) == 6.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_Pool (5.0f) == 7.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_Pool (9.0f) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_Pool (20.0f) == 8.0f;
	}
	// "the pool grows 6, 7, 8 and stops at the field's cap");
	qc::VR_AT_Check (float (t0 && t1), qstr::the_pool_grows_6_7_8);
	// cvar_set("vr_arena_alive_grow", "0");
	bi::cvar_set (qstr::vr_arena_alive_grow, qstr::n0);
	// VR_AT_Check(VR_ARENA_Pool(20) == 6, "vr_arena_alive_grow 0: the pool never grows");
	qc::VR_AT_Check (float (qc::VR_ARENA_Pool (20.0f) == 6.0f), qstr::vr_arena_alive_grow_0_the);
	// cvar_set("vr_arena_alive_grow", "4");
	bi::cvar_set (qstr::vr_arena_alive_grow, qstr::n4);
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_Pool(1) == 4, "the pool at Easy is the difficulty's share of it (6 is 4)");
	qc::VR_AT_Check (float (qc::VR_ARENA_Pool (1.0f) == 4.0f), qstr::the_pool_at_easy_is_the);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARENA_Pool(1) == 9, "the pool at Nightmare is the difficulty's share of it (6 is 9)");
	qc::VR_AT_Check (float (qc::VR_ARENA_Pool (1.0f) == 9.0f), qstr::the_pool_at_nightmare_is_the);
	// VR_ARENA_Plan(40);
	qc::VR_ARENA_Plan (40.0f);
	// dprint(sprintf("arena: t9 wave 40 at Nightmare plans %g\n", ar_plan_n));
	bi::dprint (bi::sprintf (qstr::arena_t9_wave_40_at_nightmare, G->ar_plan_n));
	// VR_AT_Check(ar_plan_n < AR_PLAN_MAX, "a Nightmare wave 40 is planned whole, under the plan's cap");
	qc::VR_AT_Check (float (G->ar_plan_n < 40.0f), qstr::a_nightmare_wave_40_is_planned);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// vr_at9_n = 0;
	G->vr_at9_n = 0.0f;
	// VR_AT9_Next();
	qc::VR_AT9_Next ();
	// dprint("arena: test 9 the wave flow\n");
	bi::dprint (qstr::arena_test_9_the_wave_flow);
	// }
}

// vr_arena_test.qc:2080
void VR_AT9_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT9_Frame);
	float up, w, lo, t0, t1;
	// if(ar_wave != vr_at9_target) { return; } // (its jump: the wave has not begun yet)
	if (G->ar_wave != G->vr_at9_target)
	{
		return;
	}
	// float up = VR_ARENA_CountAlive();
	up = qc::VR_ARENA_CountAlive ();
	// if(up > vr_at9_peak) { vr_at9_peak = up; }
	if (up > G->vr_at9_peak)
	{
		G->vr_at9_peak = up;
	}
	// if(VR_ARENA_Between()) // (the wave is over: its clear ran, the next one waits for its rest)
	t0 = qc::VR_ARENA_Between () != 0.0f;
	if (QI (t0))
	{
		// float w = ar_wave;
		w = G->ar_wave;
		// float lo = VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK);
		F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
		F (OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
		QCPP_CALL (756644, 2, qct::VR_ARENA_SkillTime);
		lo = F (OFS_RETURN);
		// ar_plan_live, ar_wave_kills, ar_pool, ar_wave_peak, ar_gap_n));
		bi::dprint (bi::sprintf (qstr::arena_t9_wave_g_total_g,
		                         w,
		                         G->ar_plan_n,
		                         G->ar_plan_live,
		                         G->ar_wave_kills,
		                         G->ar_pool,
		                         G->ar_wave_peak,
		                         G->ar_gap_n));
		// lo, 2 * lo, time - ar_wave_at));
		bi::dprint (
		    bi::sprintf (qstr::arena_t9_wave_g_gap_range, w, G->ar_gap_lo, G->ar_gap_hi, lo, 2.0f * lo, G->time - G->ar_wave_at));
		// VR_AT_Check(ar_plan_left == 0 && ar_plan_live == ar_plan_n, sprintf("wave %g put its whole plan in the field", w));
		t0 = (G->ar_plan_left == 0.0f) && (G->ar_plan_live == G->ar_plan_n);
		bi::sprintf (qstr::wave_g_put_its_whole_plan, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(ar_wave_kills == ar_plan_n, sprintf("wave %g ended with every one of its foes felled", w));
		t0 = G->ar_wave_kills == G->ar_plan_n;
		bi::sprintf (qstr::wave_g_ended_with_every_one, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(ar_wave_peak <= ar_pool && vr_at9_peak <= ar_pool, sprintf("wave %g never had more up than its pool", w));
		t1 = G->vr_at9_peak <= G->ar_pool;
		t0 = (G->ar_wave_peak <= G->ar_pool) && t1;
		bi::sprintf (qstr::wave_g_never_had_more_up, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(ar_wave_peak >= min(ar_pool, ar_plan_n) - 1, sprintf("wave %g filled its pool (or nearly)", w));
		t0 = qbi::min_ (G->ar_pool, G->ar_plan_n) - 1.0f;
		t0 = G->ar_wave_peak >= t0;
		bi::sprintf (qstr::wave_g_filled_its_pool_or, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(time - ar_wave_at < AR_STALL, sprintf("wave %g ended, not stalled", w));
		t0 = (G->time - G->ar_wave_at) < G->VR_GRENSHOT_KNOCK_MIN_;
		bi::sprintf (qstr::wave_g_ended_not_stalled, w);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(ar_plan_n > VR_ARENA_Opt_Burst())
		F (OFS_RETURN) = qc::VR_ARENA_Opt_Burst ();
		if (G->ar_plan_n > F (OFS_RETURN))
		{
			// VR_AT_Check(ar_gap_n >= 1, sprintf("wave %g trickled in after its burst", w));
			t0 = G->ar_gap_n >= 1.0f;
			bi::sprintf (qstr::wave_g_trickled_in_after_its, w);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// if(ar_gap_n > 0)
		if (G->ar_gap_n > 0.0f)
		{
			// VR_AT_Check(ar_gap_lo >= lo - AR_T9_EPS && ar_gap_hi <= 2 * lo + AR_T9_EPS,
			t0 = G->ar_gap_lo >= (lo - G->VR_MELEE_FREE_GRIP_) && G->ar_gap_hi <= ((2.0f * lo) + G->VR_MELEE_FREE_GRIP_);
			// sprintf("wave %g's gaps are within vr_arena_spawn_gap's range", w));
			bi::sprintf (qstr::wave_g_s_gaps_are_within, w);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// vr_at9_n = vr_at9_n + 1;
		G->vr_at9_n = G->vr_at9_n + 1.0f;
		// if(vr_at9_n >= AR_T9_WAVES) { VR_AT_End(); return; }
		if (G->vr_at9_n >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			qc::VR_AT_End ();
			return;
		}
		// VR_AT9_Next();
		qc::VR_AT9_Next ();
		// return;
		return;
	}
	// if(time >= vr_at9_kill && up > 0)
	if ((G->time >= G->vr_at9_kill) && (up > 0.0f))
	{
		// VR_AT_KillOne(ar_wave);
		qc::VR_AT_KillOne (G->ar_wave);
		// vr_at9_kill = time + AR_T9_KILL;
		G->vr_at9_kill = G->time + G->FL_CLIENT_;
	}
	// }
}

// vr_arena_test.qc:2132
float VR_AT10_Plates (float xMask)
{
	const FnFrame frame (fnum::VR_AT10_Plates);
	float n, i, t0;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < 10; i++) { if(xMask & VR_AgArmor_Bit(i)) { n = n + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 10.0f))
			break;
		t0 = (float)((int)xMask & (int)qc::VR_AgArmor_Bit (i));
		if (t0 != 0.0f)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_test.qc:2141
void VR_AT10_Cell (float xWave, float xBoss, float xBossWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Cell);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float c, best, pcs, want, wtype, wpcs, ternary, n, okType, okMask, seenBest, k, share, ternary_77518, t0;
	int where, ternary_77516, ternary_77517;
	// float c = VR_ARENA_ArmourChance(xWave);
	c = qc::VR_ARENA_ArmourChance (xWave);
	// float best = VR_ARENA_ArmourBest(xWave);
	best = qc::VR_ARENA_ArmourBest (xWave);
	// float pcs = VR_ARENA_ArmourPieces(xWave);
	pcs = qc::VR_ARENA_ArmourPieces (xWave);
	// float want = c;
	want = c;
	// float wtype = 0;
	wtype = 0.0f;
	// float wpcs = pcs;
	wpcs = pcs;
	// if(xBoss) { want = c > 0 ? 1 : 0; wtype = min(3, best + 1); wpcs = min(10, pcs + AR_ARM_BOSS_PCS); }
	if (xBoss != 0.0f)
	{
		if (c > 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		want = ternary;
		wtype = qbi::min_ (3.0f, best + 1.0f);
		wpcs = qbi::min_ (10.0f, pcs + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if(xBossWave && c > 0) { want = clamp(c + AR_ARM_GUARD, 0, AR_ARM_CAP); }
	}
	else if (xBossWave && (c > 0.0f))
	{
		want = qc::clamp (c + G->VR_PARRY_ROCK_, 0.0f, G->VR_SKEWER_HILT_);
	}
	// float n = 0;
	n = 0.0f;
	// float okType = TRUE;
	okType = G->TRUE_;
	// float okMask = TRUE;
	okMask = G->TRUE_;
	// float seenBest = FALSE;
	seenBest = 0.0f;
	// VR_ARENA_ArmourSeed(xWave);
	qc::VR_ARENA_ArmourSeed (xWave);
	// for(k = 0; k < AR_T10_N; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->GH_HOLD_SPEED_))
			break;
		// VR_ARENA_ArmourRoll(xWave, xBoss, xBossWave);
		qc::VR_ARENA_ArmourRoll (xWave, xBoss, xBossWave);
		// if(ar_arm_type <= 0) { if(ar_arm_mask) { okMask = FALSE; } continue; }
		if (G->ar_arm_type <= 0.0f)
		{
			if (G->ar_arm_mask != 0.0f)
			{
				okMask = G->cVR_OffHand;
			}
			// n = n + 1;
		}
		else
		{
			n = n + 1.0f;
			// if(xBoss && ar_arm_type != wtype) { okType = FALSE; }
			if (xBoss && (G->ar_arm_type != wtype))
			{
				okType = G->cVR_OffHand;
			}
			// if(!xBoss && (ar_arm_type < 1 || ar_arm_type > best)) { okType = FALSE; }
			t0 = !xBoss;
			if (QI (t0))
			{
				t1 = (G->ar_arm_type < 1.0f) || (G->ar_arm_type > best);
			}
			if (t0 && t1)
			{
				okType = G->cVR_OffHand;
			}
			// if(ar_arm_type == best) { seenBest = TRUE; }
			if (G->ar_arm_type == best)
			{
				seenBest = G->TRUE_;
			}
			// if((ar_arm_mask & 3) != 3 || VR_AT10_Plates(ar_arm_mask) != wpcs) { okMask = FALSE; }
			t0 = (float)((int)G->ar_arm_mask & (int)3.0f) != 3.0f;
			if (!QI (t0))
			{
				t1 = qc::VR_AT10_Plates (G->ar_arm_mask) != wpcs;
			}
			if (t0 || t1)
			{
				okMask = G->cVR_OffHand;
			}
			// }
		}
		k = k + 1.0f;
	}
	// float share = n / AR_T10_N;
	share = n / G->GH_HOLD_SPEED_;
	// string where = sprintf("skill %g wave %g%s%s", VR_ARENA_SkillLevel(), xWave, xBoss ? " boss" : "", xBossWave ? " (boss wave)" : "");
	F (OFS_RETURN) = qc::VR_ARENA_SkillLevel ();
	t1 = F (OFS_RETURN);
	if (xBoss != 0.0f)
	{
		ternary_77516 = qstr::boss.id ();
	}
	else
	{
		ternary_77516 = qstr::empty.id ();
	}
	if (xBossWave != 0.0f)
	{
		ternary_77517 = qstr::boss_wave.id ();
	}
	else
	{
		ternary_77517 = qstr::empty.id ();
	}
	where = bi::sprintf (qstr::skill_g_wave_g_s_s, t1, xWave, ternary_77516, ternary_77517).id ();
	// dprint(sprintf("arena: t10 %s: chance %g got %g, best %g, plates %g\n", where, want, share, xBoss ? wtype : best, wpcs));
	if (xBoss != 0.0f)
	{
		ternary_77518 = wtype;
	}
	else
	{
		ternary_77518 = best;
	}
	bi::dprint (bi::sprintf (qstr::arena_t10_s_chance_g_got, where, want, share, ternary_77518, wpcs));
	// VR_AT_Check(fabs(share - want) <= AR_T10_TOL, sprintf("%s: %g armoured, the table says %g", where, share, want));
	t0 = qbi::fabs (share - want) <= G->ad_CINECAM_ANGLEBLEND;
	bi::sprintf (qstr::s_g_armoured_the_table_says, where, share, want);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(okType, sprintf("%s: every type within the table's (best %g)", where, best));
	bi::sprintf (qstr::s_every_type_within_the_table, where, best);
	qc::VR_AT_Check (okType, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(okMask, sprintf("%s: every armour the cuirass, the helmet and %g plates in all", where, wpcs));
	bi::sprintf (qstr::s_every_armour_the_cuirass_the, where, wpcs);
	qc::VR_AT_Check (okMask, Str (QI (F (OFS_RETURN))));
	// if(n > 0 && !xBoss && best > 1) { VR_AT_Check(seenBest, sprintf("%s: the best type turns up", where)); }
	t0 = (n > 0.0f) && (!xBoss);
	if (t0 && (best > 1.0f))
	{
		bi::sprintf (qstr::s_the_best_type_turns_up, where);
		qc::VR_AT_Check (seenBest, Str (QI (F (OFS_RETURN))));
	}
	// }
}

// vr_arena_test.qc:2185
void VR_AT10_Gates ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Gates);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	bool t0;
	// VR_AT_SetSkill(0);
	qc::VR_AT_SetSkill (0.0f);
	// VR_AT_Check(VR_ARENA_ArmourFrom() == 7, "Easy: armour from wave 7");
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourFrom () == 7.0f), qstr::easy_armour_from_wave_7);
	// VR_AT_Check(VR_ARENA_ArmourBest(14) == 1 && VR_ARENA_ArmourBest(15) == 2 && VR_ARENA_ArmourBest(25) == 3, "Easy: yellow from 15, red from 25");
	t0 = qc::VR_ARENA_ArmourBest (14.0f) == 1.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest (15.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest (25.0f) == 3.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::easy_yellow_from_15_red_from);
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// VR_AT_Check(VR_ARENA_ArmourFrom() == 4, "Normal: armour from wave 4");
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourFrom () == 4.0f), qstr::normal_armour_from_wave_4);
	// VR_AT_Check(VR_ARENA_ArmourChance(3) == 0 && fabs(VR_ARENA_ArmourChance(4) - 0.10) < 0.001 &&
	t0 = qc::VR_ARENA_ArmourChance (3.0f) == 0.0f;
	if (t0)
	{
		t1 = qbi::fabs (qc::VR_ARENA_ArmourChance (4.0f) - 0.100000001f) < 0.00100000005f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		// fabs(VR_ARENA_ArmourChance(12) - 0.34) < 0.001 && fabs(VR_ARENA_ArmourChance(20) - 0.58) < 0.001 &&
		t1 = qbi::fabs (qc::VR_ARENA_ArmourChance (12.0f) - 0.340000004f) < 0.00100000005f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qbi::fabs (qc::VR_ARENA_ArmourChance (20.0f) - 0.579999983f) < 0.00100000005f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		// VR_ARENA_ArmourChance(40) == AR_ARM_CAP, "Normal: 0 at 3, 10% at 4, 34% at 12, 58% at 20, the cap by 40");
		F (OFS_RETURN) = qc::VR_ARENA_ArmourChance (40.0f);
		t1 = F (OFS_RETURN) == G->VR_SKEWER_HILT_;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::normal_0_at_3_10_at);
	// VR_AT_Check(VR_ARENA_ArmourBest(11) == 1 && VR_ARENA_ArmourBest(12) == 2 && VR_ARENA_ArmourBest(21) == 2 && VR_ARENA_ArmourBest(22) == 3, "Normal: yellow from 1
	t0 = qc::VR_ARENA_ArmourBest (11.0f) == 1.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest (12.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest (21.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest (22.0f) == 3.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::normal_yellow_from_12_red_from);
	// VR_AT_Check(VR_ARENA_ArmourPieces(4) == 2 && VR_ARENA_ArmourPieces(7) == 3 && VR_ARENA_ArmourPieces(10) == 4 &&
	t0 = qc::VR_ARENA_ArmourPieces (4.0f) == 2.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourPieces (7.0f) == 3.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourPieces (10.0f) == 4.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		// VR_ARENA_ArmourPieces(28) == 10 && VR_ARENA_ArmourPieces(40) == 10, "Normal: plates 2 at 4, 3 at 7, 4 at 10, all ten from 28");
		t1 = qc::VR_ARENA_ArmourPieces (28.0f) == 10.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourPieces (40.0f) == 10.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::normal_plates_2_at_4_3);
	// VR_AT_SetSkill(2);
	qc::VR_AT_SetSkill (2.0f);
	// VR_AT_Check(VR_ARENA_ArmourFrom() == 2 && fabs(VR_ARENA_ArmourChance(2) - 0.125) < 0.001, "Hard: from wave 2 at 12.5%");
	t0 = qc::VR_ARENA_ArmourFrom () == 2.0f;
	if (t0)
	{
		t1 = qbi::fabs (qc::VR_ARENA_ArmourChance (2.0f) - 0.125f) < 0.00100000005f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::hard_from_wave_2_at_12);
	// VR_AT_Check(VR_ARENA_ArmourBest(10) == 2 && VR_ARENA_ArmourBest(20) == 3 && VR_ARENA_ArmourBest(9) == 1, "Hard: yellow from 10, red from 20");
	t0 = qc::VR_ARENA_ArmourBest (10.0f) == 2.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest (20.0f) == 3.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest (9.0f) == 1.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::hard_yellow_from_10_red_from);
	// VR_AT_SetSkill(3);
	qc::VR_AT_SetSkill (3.0f);
	// VR_AT_Check(VR_ARENA_ArmourFrom() == 2 && fabs(VR_ARENA_ArmourChance(2) - 0.15) < 0.001, "Nightmare: from wave 2 at 15%");
	t0 = qc::VR_ARENA_ArmourFrom () == 2.0f;
	if (t0)
	{
		t1 = qbi::fabs (qc::VR_ARENA_ArmourChance (2.0f) - 0.150000006f) < 0.00100000005f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::nightmare_from_wave_2_at_15);
	// VR_AT_Check(VR_ARENA_ArmourBest(8) == 2 && VR_ARENA_ArmourBest(18) == 3 && VR_ARENA_ArmourBest(7) == 1, "Nightmare: yellow from 8, red from 18");
	t0 = qc::VR_ARENA_ArmourBest (8.0f) == 2.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest (18.0f) == 3.0f;
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourBest (7.0f) == 1.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::nightmare_yellow_from_8_red_from);
	// VR_AT_Check(VR_ARENA_ArmourPieces(4) == 3 && VR_ARENA_ArmourPieces(18) == 10, "Nightmare: 3 plates at 4, all ten at 18");
	t0 = qc::VR_ARENA_ArmourPieces (4.0f) == 3.0f;
	if (t0)
	{
		t1 = qc::VR_ARENA_ArmourPieces (18.0f) == 10.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::nightmare_3_plates_at_4_all);
	// }
}

// vr_arena_test.qc:2207
void VR_AT10_Tables (float xPart)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Tables);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float sk, w, i, bare, from, onlyHum, bossOk, bosses, boss5, gunsOff, t0;
	// float sk = xPart - 1;
	sk = xPart - 1.0f;
	// if(xPart == 0) { VR_AT10_Gates(); return; }
	if (xPart == 0.0f)
	{
		qc::VR_AT10_Gates ();
		return;
	}
	// if(xPart <= 4)
	if (xPart <= 4.0f)
	{
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// float from = VR_ARENA_ArmourFrom();
		from = qc::VR_ARENA_ArmourFrom ();
		// VR_AT10_Cell(from - 1, FALSE, FALSE); // (none before the first wave)
		qc::VR_AT10_Cell (from - 1.0f, G->cVR_OffHand, G->cVR_OffHand);
		// VR_AT10_Cell(from, FALSE, FALSE);
		qc::VR_AT10_Cell (from, G->cVR_OffHand, G->cVR_OffHand);
		// VR_AT10_Cell(12, FALSE, FALSE);
		qc::VR_AT10_Cell (12.0f, G->cVR_OffHand, G->cVR_OffHand);
		// VR_AT10_Cell(24, FALSE, FALSE);
		qc::VR_AT10_Cell (24.0f, G->cVR_OffHand, G->cVR_OffHand);
		// VR_AT10_Cell(36, FALSE, FALSE);
		qc::VR_AT10_Cell (36.0f, G->cVR_OffHand, G->cVR_OffHand);
		// VR_AT10_Cell(from - 1, TRUE, TRUE);  // (a boss before the first wave: bare)
		qc::VR_AT10_Cell (from - 1.0f, G->TRUE_, G->TRUE_);
		// VR_AT10_Cell(max(from, 5), TRUE, TRUE);
		F (OFS_PARM0) = qbi::max_ (from, 5.0f);
		F (OFS_PARM1) = G->TRUE_;
		F (OFS_PARM2) = G->TRUE_;
		QCPP_CALL (757136, 3, qct::VR_AT10_Cell);
		// VR_AT10_Cell(24, TRUE, TRUE);
		qc::VR_AT10_Cell (24.0f, G->TRUE_, G->TRUE_);
		// VR_AT10_Cell(15, FALSE, TRUE);
		qc::VR_AT10_Cell (15.0f, G->cVR_OffHand, G->TRUE_);
		// bare = TRUE;
		bare = G->TRUE_;
		// float onlyHum = TRUE;
		onlyHum = G->TRUE_;
		// float bossOk = TRUE;
		bossOk = G->TRUE_;
		// float bosses = 0;
		bosses = 0.0f;
		// for(w = 1; w <= 30; w++)
		w = 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(w <= 30.0f))
				break;
			// VR_ARENA_Plan(w);
			qc::VR_ARENA_Plan (w);
			// for(i = 0; i < ar_plan_n; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < G->ar_plan_n))
					break;
				// if(ar_plan_armour[i] > 0 && w < VR_ARENA_ArmourFrom()) { bare = FALSE; }
				t0 = (qc::ArrayGet_ar_plan_armour (i), F (OFS_RETURN)) > 0.0f;
				if (QI (t0))
				{
					t1 = w < qc::VR_ARENA_ArmourFrom ();
				}
				if (t0 && t1)
				{
					bare = G->cVR_OffHand;
				}
				// if(ar_plan_armour[i] > 0 && !VR_AT_IsHumanoid(ar_plan_kind[i])) { onlyHum = FALSE; }
				t0 = (qc::ArrayGet_ar_plan_armour (i), F (OFS_RETURN)) > 0.0f;
				if (QI (t0))
				{
					t1 = !qc::VR_AT_IsHumanoid ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)));
				}
				if (t0 && t1)
				{
					onlyHum = G->cVR_OffHand;
				}
				// if(ar_plan_boss[i] > 0 && VR_AT_IsHumanoid(ar_plan_kind[i]) && w >= VR_ARENA_ArmourFrom())
				t0 = (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)) > 0.0f &&
				     qc::VR_AT_IsHumanoid ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)));
				if (QI (t0))
				{
					t1 = w >= qc::VR_ARENA_ArmourFrom ();
				}
				if (t0 && t1)
				{
					// bosses = bosses + 1;
					bosses = bosses + 1.0f;
					// if(ar_plan_armour[i] != min(3, VR_ARENA_ArmourBest(w) + 1)) { bossOk = FALSE; }
					qc::ArrayGet_ar_plan_armour (i);
					t0 = F (OFS_RETURN);
					t1 = qc::VR_ARENA_ArmourBest (w) + 1.0f;
					t0 = t0 != qbi::min_ (3.0f, t1);
					if (QI (t0))
					{
						bossOk = G->cVR_OffHand;
					}
					// }
				}
				i = i + 1.0f;
			}
			// }
			w = w + 1.0f;
		}
		// VR_AT_Check(bare, sprintf("skill %g: no plan armours a foe before wave %g", sk, VR_ARENA_ArmourFrom()));
		F (OFS_RETURN) = qc::VR_ARENA_ArmourFrom ();
		bi::sprintf (qstr::skill_g_no_plan_armours_a, sk, F (OFS_RETURN));
		qc::VR_AT_Check (bare, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(onlyHum, sprintf("skill %g: only grunts and enforcers are armoured", sk));
		bi::sprintf (qstr::skill_g_only_grunts_and_enforcers, sk);
		qc::VR_AT_Check (onlyHum, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(bossOk, sprintf("skill %g: each of its %g humanoid bosses a type above its wave's", sk, bosses));
		bi::sprintf (qstr::skill_g_each_of_its_g, sk, bosses);
		qc::VR_AT_Check (bossOk, Str (QI (F (OFS_RETURN))));
		// return;
		return;
	}
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// VR_ARENA_Plan(5);
	qc::VR_ARENA_Plan (5.0f);
	// float boss5 = -1;
	boss5 = -1.0f;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_boss[i] > 0) { boss5 = i; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		t0 = (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)) > 0.0f;
		if (QI (t0))
		{
			boss5 = i;
		}
		i = i + 1.0f;
	}
	// VR_AT_Check(boss5 >= 0 && ar_plan_armour[boss5] == 2 && VR_AT10_Plates(ar_plan_amask[boss5]) == 6,
	t0 = boss5 >= 0.0f;
	if (QI (t0))
	{
		t1 = (qc::ArrayGet_ar_plan_armour (boss5), F (OFS_RETURN)) == 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_AT10_Plates ((qc::ArrayGet_ar_plan_amask (boss5), F (OFS_RETURN))) == 6.0f;
	}
	// "Normal: wave 5's enforcer boss wears yellow, 6 plates");
	qc::VR_AT_Check (float (t0 && t1), qstr::normal_wave_5_s_enforcer_boss);
	// cvar_set("vr_arena_foe_armor", "0");
	bi::cvar_set (qstr::vr_arena_foe_armor, qstr::n0);
	// VR_ARENA_Plan(20);
	qc::VR_ARENA_Plan (20.0f);
	// float gunsOff = VR_AT_GunSum();
	gunsOff = qc::VR_AT_GunSum ();
	// bare = TRUE;
	bare = G->TRUE_;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_armour[i] > 0) { bare = FALSE; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		t0 = (qc::ArrayGet_ar_plan_armour (i), F (OFS_RETURN)) > 0.0f;
		if (QI (t0))
		{
			bare = G->cVR_OffHand;
		}
		i = i + 1.0f;
	}
	// VR_AT_Check(bare && VR_ARENA_ArmourChance(30) == 0, "vr_arena_foe_armor 0: nobody armoured");
	t0 = bare != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VR_ARENA_ArmourChance (30.0f) == 0.0f;
	}
	qc::VR_AT_Check (float (bare && t0), qstr::vr_arena_foe_armor_0_nobody);
	// cvar_set("vr_arena_foe_armor", "1");
	bi::cvar_set (qstr::vr_arena_foe_armor, qstr::n1);
	// VR_ARENA_Plan(20);
	qc::VR_ARENA_Plan (20.0f);
	// VR_AT_Check(VR_AT_GunSum() == gunsOff, "the armour never moves the plan's guns (its own stream)");
	qc::VR_AT_Check (float (qc::VR_AT_GunSum () == gunsOff), qstr::the_armour_never_moves_the_plan);
	// cvar_set("vr_arena_foe_armor_scale", "0");
	bi::cvar_set (qstr::vr_arena_foe_armor_scale, qstr::n0);
	// VR_AT_Check(VR_ARENA_ArmourChance(30) == 0, "an armour chance of 0: nobody armoured");
	qc::VR_AT_Check (float (qc::VR_ARENA_ArmourChance (30.0f) == 0.0f), qstr::an_armour_chance_of_0_nobody);
	// cvar_set("vr_arena_foe_armor_scale", "2");
	bi::cvar_set (qstr::vr_arena_foe_armor_scale, qstr::n2);
	// VR_AT_Check(fabs(VR_ARENA_ArmourChance(4) - 0.2) < 0.001, "an armour chance of 2: 20% at its first wave");
	qc::VR_AT_Check (float (qbi::fabs (qc::VR_ARENA_ArmourChance (4.0f) - 0.200000003f) < 0.00100000005f),
	                 qstr::an_armour_chance_of_2_20);
	// cvar_set("vr_arena_foe_armor_scale", "1");
	bi::cvar_set (qstr::vr_arena_foe_armor_scale, qstr::n1);
	// cvar_set("vr_arena_foe_armor_from", "8");
	bi::cvar_set (qstr::vr_arena_foe_armor_from, qstr::n8);
	// VR_AT_Check(VR_ARENA_ArmourChance(7) == 0 && VR_ARENA_ArmourChance(8) > 0, "armour from wave 8: none at 7");
	t0 = qc::VR_ARENA_ArmourChance (7.0f) == 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_ArmourChance (8.0f) > 0.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::armour_from_wave_8_none_at);
	// cvar_set("vr_arena_foe_armor_from", "4");
	bi::cvar_set (qstr::vr_arena_foe_armor_from, qstr::n4);
	// VR_AT_Check(VR_ARENA_ArmourWorth(100, 1) == 125 && VR_ARENA_ArmourWorth(100, 2) == 150 &&
	t0 = qc::VR_ARENA_ArmourWorth (100.0f, 1.0f) == 125.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_ArmourWorth (100.0f, 2.0f) == 150.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_ARENA_ArmourWorth(400, 3) == 700 && VR_ARENA_ArmourWorth(100, 0) == 100, "an armoured kill: 1.25 / 1.5 / 1.75");
		t1 = qc::VR_ARENA_ArmourWorth (400.0f, 3.0f) == 700.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_ArmourWorth (100.0f, 0.0f) == 100.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::an_armoured_kill_1_25_1);
	// }
}

// vr_arena_test.qc:2288
void VR_AT10_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Begin);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 10 needs the arena (vrarena, or vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = G->cVR_OffHand;
		I (OFS_PARM1) = qstr::test_10_needs_the_arena_vrarena.id ();
		QCPP_CALL (757361, 2, qct::VR_AT_Check);
		qc::VR_AT_End ();
		return;
	}
	// vr_at10_part = 0;
	G->vr_at10_part = 0.0f;
	// vr_at_until = time + 60;
	G->vr_at_until = G->time + 60.0f;
	// }
}

// vr_arena_test.qc:2295
void VR_AT10_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT10_Frame);
	float i, planned, worn, match, want, seq, t0, t1;
	int e, boss, p, keep, g_;
	glm::vec3 v0;
	// entity boss = world;
	boss = G->world.ofs ();
	// if(vr_at10_part < AR_T10_PARTS)
	if (G->vr_at10_part < G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// VR_AT10_Tables(vr_at10_part);
		qc::VR_AT10_Tables (G->vr_at10_part);
		// vr_at10_part = vr_at10_part + 1;
		G->vr_at10_part = G->vr_at10_part + 1.0f;
		// if(vr_at10_part < AR_T10_PARTS) { return; }
		if (G->vr_at10_part < G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			return;
		}
		// VR_AT_SetSkill(1);
		qc::VR_AT_SetSkill (1.0f);
		// cvar_set("vr_agarmor_skill1", "1");
		bi::cvar_set (qstr::vr_agarmor_skill1, qstr::n1);
		// vr_at10_seq = vr_ar_seq;
		G->vr_at10_seq = G->vr_ar_seq;
		// VR_ARENA_FastForward(5);
		qc::VR_ARENA_FastForward (5.0f);
		// vr_at_until = time + 60;
		G->vr_at_until = G->time + 60.0f;
		// dprint("arena: test 10 live wave 5\n");
		bi::dprint (qstr::arena_test_10_live_wave_5);
		// return;
		return;
	}
	// if(vr_at_step == 0)
	if (G->vr_at_step == 0.0f)
	{
		// if(ar_wave < 5 || ar_plan_left > 0) { return; } // (the whole wave in, its boss too)
		t1 = G->ar_plan_left > 0.0f;
		if ((G->ar_wave < 5.0f) || t1)
		{
			return;
		}
		// float planned = 0;
		planned = 0.0f;
		// float worn = 0;
		worn = 0.0f;
		// float match = TRUE;
		match = G->TRUE_;
		// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_armour[i] > 0) { planned = planned + 1; } }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->ar_plan_n))
				break;
			t0 = (qc::ArrayGet_ar_plan_armour (i), F (OFS_RETURN)) > 0.0f;
			if (QI (t0))
			{
				planned = planned + 1.0f;
			}
			i = i + 1.0f;
		}
		// e = findflags(world, ar_slot, ar_wave);
		e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.ar_slot == ar_wave && e.health > 0)
			t0 = E (e)->ar_slot == G->ar_wave;
			if (QI (t0))
			{
				t1 = E (e)->health > 0.0f;
			}
			if (t0 && t1)
			{
				// if(e.vr_ar_type > 0) { worn = worn + 1; }
				if (E (e)->vr_ar_type > 0.0f)
				{
					worn = worn + 1.0f;
				}
				// if(e.vr_ar_type != e.ar_armour) { match = FALSE; }
				t1 = E (e)->ar_armour;
				if (E (e)->vr_ar_type != t1)
				{
					match = G->cVR_OffHand;
				}
				// if(e.ar_tier >= AR_BOSS_MARK) { boss = e; }
				if (E (e)->ar_tier >= G->FL_CLIENT_)
				{
					boss = e;
				}
				// e = findflags(e, ar_slot, ar_wave);
			}
			e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
		}
		// }
		// planned, ar_plan_n, worn, vr_ar_seq - vr_at10_seq));
		bi::dprint (bi::sprintf (qstr::arena_t10_live_wave_5_g, planned, G->ar_plan_n, worn, G->vr_ar_seq - G->vr_at10_seq));
		// VR_AT_Check(worn == planned, sprintf("wave 5's foes wear the plan's armour (%g, %g planned)", worn, planned));
		t0 = worn == planned;
		bi::sprintf (qstr::wave_5_s_foes_wear_the, worn, planned);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(match, "every foe's armour is the one the arena gave it");
		qc::VR_AT_Check (match, qstr::every_foe_s_armour_is_the);
		// VR_AT_Check(vr_ar_seq == vr_at10_seq, "the skill's own roll was held for every wave foe (no double roll)");
		qc::VR_AT_Check (float (G->vr_ar_seq == G->vr_at10_seq), qstr::the_skill_s_own_roll_was);
		// VR_AT_Check(worn < ar_plan_n, "with the skill's roll certain, the wave still has bare foes (the arena's roll rules)");
		qc::VR_AT_Check (float (worn < G->ar_plan_n), qstr::with_the_skill_s_roll_certain);
		// VR_AT_Check(boss != world && boss.vr_ar_type == 2 && VR_AT10_Plates(boss.vr_ar_mask) == 6, "the boss enforcer in yellow, 6 plates");
		t0 = boss != G->world.ofs ();
		if (QI (t0))
		{
			t1 = E (boss)->vr_ar_type == 2.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qc::VR_AT10_Plates (E (boss)->vr_ar_mask) == 6.0f;
		}
		qc::VR_AT_Check (float (t0 && t1), qstr::the_boss_enforcer_in_yellow_6);
		// if(boss != world)
		if (boss != G->world.ofs ())
		{
			// entity p = VR_PlayerAlive();
			p = qc::VR_PlayerAlive ().ofs ();
			// vr_at10_score = ar_score;
			G->vr_at10_score = G->ar_score;
			// arenafix (2026-12-04): under vr_agarmor_rule 1 (the default since 2026-10-30) a plate stops a whole hit
			// until its pool is gone, and the boss wears all 6: when only plated pieces face the player, one blow of
			// health + 1000 is stopped whole (seen in ~2 of 30 runs: health 101 -> 101, the kill paying 0). The check is
			// the kill's pay, so the blow repeats (each one breaks the plates it struck) until the boss falls.
			const float hp0 = E (boss)->health;
			float blows = 0.0f, plated0 = 0.0f;
			while (E (boss)->health > 0.0f && blows < 8.0f)
			{
				// T_Damage(boss, p, p, boss.health + 1000);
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
			// float want = VR_ARENA_ArmourWorth(VR_ARENA_KillScore(VR_ARENA_TierOf(boss.ar_tier), 1), 2);
			want = qc::VR_ARENA_ArmourWorth (qc::VR_ARENA_KillScore (qc::VR_ARENA_TierOf (E (boss)->ar_tier), 1.0f), 2.0f);
			// VR_AT_Check(ar_score - vr_at10_score == want, sprintf("the armoured boss's kill pays %g (got %g)", want, ar_score - vr_at10_score));
			t0 = (G->ar_score - G->vr_at10_score) == want;
			t1 = G->ar_score - G->vr_at10_score;
			bi::sprintf (qstr::the_armoured_boss_s_kill_pays, want, t1);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// entity keep = self;
		keep = G->self.ofs ();
		// float seq = vr_ar_seq;
		seq = G->vr_ar_seq;
		// entity g = spawn();
		g_ = bi::spawn ().ofs ();
		// self = g;
		G->self = Ent (g_);
		// g.classname = "monster_army";
		Ent (g_).set (&qfields::classname, qstr::monster_army);
		// setorigin(g, VR_PlayerAlive().origin + '0 0 4096'); // (out of the way; it is removed at once)
		v0 = E (qc::VR_PlayerAlive ())->origin;
		bi::setorigin (Ent (g_), v0 + glm::vec3 (0.0f, 0.0f, 4096.0f));
		// monster_vr_grunt();
		qc::monster_vr_grunt ();
		// self = keep;
		G->self = Ent (keep);
		// VR_AT_Check(vr_ar_seq == seq + 1 && g.vr_ar_type > 0 && g.ar_armour == 0, "a grunt outside the waves rolls the skill's armour as before");
		t0 = G->vr_ar_seq == (seq + 1.0f);
		if (QI (t0))
		{
			t1 = E (g_)->vr_ar_type > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (g_)->ar_armour == 0.0f;
		}
		qc::VR_AT_Check (float (t0 && t1), qstr::a_grunt_outside_the_waves_rolls);
		// dprint(sprintf("arena: t10 outside grunt: type %g pieces %g\n", g.vr_ar_type, g.vr_ar_mask));
		bi::dprint (bi::sprintf (qstr::arena_t10_outside_grunt_type_g, E (g_)->vr_ar_type, E (g_)->vr_ar_mask));
		// remove(g);
		bi::remove (Ent (g_));
		// VR_AT_End();
		qc::VR_AT_End ();
	}
	// }
}

// vr_arena_test.qc:2383
float VR_AT11_Wid (float i)
{
	const FnFrame frame (fnum::VR_AT11_Wid);
	// if(i == 0) { return WID_SUPER_SHOTGUN; }
	if (i == 0.0f)
	{
		return 5.0f;
	}
	// if(i == 1) { return WID_NAILGUN; }
	if (i == 1.0f)
	{
		return 6.0f;
	}
	// if(i == 2) { return WID_SUPER_NAILGUN; }
	if (i == 2.0f)
	{
		return 7.0f;
	}
	// if(i == 3) { return WID_GRENADE_LAUNCHER; }
	if (i == 3.0f)
	{
		return 8.0f;
	}
	// if(i == 4) { return WID_ROCKET_LAUNCHER; }
	if (i == 4.0f)
	{
		return 10.0f;
	}
	// return WID_LIGHTNING;
	return 11.0f;
}

// vr_arena_test.qc:2393
Str VR_AT11_Name (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Name);
	// if(wid == WID_SUPER_SHOTGUN)    { return "the super shotgun"; }
	if (wid == 5.0f)
	{
		return qstr::the_super_shotgun;
	}
	// if(wid == WID_NAILGUN)          { return "the nail gun"; }
	if (wid == 6.0f)
	{
		return qstr::the_nail_gun;
	}
	// if(wid == WID_SUPER_NAILGUN)    { return "the super nail gun"; }
	if (wid == 7.0f)
	{
		return qstr::the_super_nail_gun;
	}
	// if(wid == WID_GRENADE_LAUNCHER) { return "the grenade launcher"; }
	if (wid == 8.0f)
	{
		return qstr::the_grenade_launcher;
	}
	// if(wid == WID_ROCKET_LAUNCHER)  { return "the rocket launcher"; }
	if (wid == 10.0f)
	{
		return qstr::the_rocket_launcher;
	}
	// return "the lightning gun";
	return qstr::the_lightning_gun;
}

// vr_arena_test.qc:2404
float VR_AT11_Lying (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Lying);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.weapon == wid) { n = n + 1; }
		if (E (e)->weapon == wid)
		{
			n = n + 1.0f;
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// return n;
	return n;
}

// vr_arena_test.qc:2416
void VR_AT11_Clear (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Clear);
	int e, nx;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity nx = find(e, classname, "thrown_weapon");
		nx = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		// if(e.weapon == wid) { remove(e); }
		if (E (e)->weapon == wid)
		{
			bi::remove (Ent (e));
		}
		// e = nx;
		e = nx;
	}
	// }
	// }
}

// vr_arena_test.qc:2429
Ent VR_AT11_Foe (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Foe);
	int f;
	// entity f = spawn();
	f = bi::spawn ().ofs ();
	// f.classname = "vr_at11_foe";
	Ent (f).set (&qfields::classname, qstr::vr_at11_foe);
	// setorigin(f, at);
	bi::setorigin (Ent (f), at);
	// return f;
	return Ent (f);
}

// vr_arena_test.qc:2437
void VR_AT11_Eligible (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Eligible);
	float i, wid, wid_77502, t0;
	// for(i = 0; i < VR_AT11_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		// float wid = VR_AT11_Wid(i);
		wid = qc::VR_AT11_Wid (i);
		// VR_WeaponUtil_EntDelWeapon(p, wid);
		qc::VR_WeaponUtil_EntDelWeapon (p, wid);
		// VR_AT_Check(!VR_WeaponUtil_EntHasWeapon(p, wid),
		t0 = !qc::VR_WeaponUtil_EntHasWeapon (p, wid);
		// sprintf("the run leaves the player with no %s (its map has no pickup that could change that)", VR_AT11_Name(wid)));
		I (OFS_RETURN) = qc::VR_AT11_Name (wid).id ();
		bi::sprintf (qstr::the_run_leaves_the_player_with, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		i = i + 1.0f;
	}
	// for(i = 0; i < VR_AT11_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		// float wid = VR_AT11_Wid(i);
		wid_77502 = qc::VR_AT11_Wid (i);
		// VR_AT_Check(VR_WeaponUtil_EntIsEligibleForWeapon(p, wid),
		// sprintf("in the run %s is eligible with the player holding none of it", VR_AT11_Name(wid)));
		t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, wid_77502);
		I (OFS_RETURN) = qc::VR_AT11_Name (wid_77502).id ();
		bi::sprintf (qstr::in_the_run_s_is_eligible, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		i = i + 1.0f;
	}
	// VR_AT_Check(VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_ADROCKET) == VR_Pack_WeaponAvailable(WID_ADROCKET),
	t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, 20.0f);
	// "in the run a soldier's launcher this pack has not is out of its loot as ever");
	qc::VR_AT_Check (float (t0 == qc::VR_Pack_WeaponAvailable (20.0f)), qstr::in_the_run_a_soldier_s);
	// VR_AT_Check(VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_SUPERAXE) == VR_Pack_WeaponAvailable(WID_SUPERAXE),
	t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, 18.0f);
	// "in the run MG3's super axe follows the pack, not the run");
	qc::VR_AT_Check (float (t0 == qc::VR_Pack_WeaponAvailable (18.0f)), qstr::in_the_run_mg3_s_super);
	// }
}

// vr_arena_test.qc:2460
void VR_AT11_Drops (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Drops);
	float n, t0, t1;
	int foe, keep, g_;
	// entity foe = VR_AT11_Foe(p.origin + '0 0 4096');
	foe = qc::VR_AT11_Foe (E (p)->origin + glm::vec3 (0.0f, 0.0f, 4096.0f)).ofs ();
	// n = VR_AT11_Lying(WID_ROCKET_LAUNCHER);
	n = qc::VR_AT11_Lying (10.0f);
	// VR_AT_Check(TryEnemyDrop(foe, p, WID_ROCKET_LAUNCHER, 1) && VR_AT11_Lying(WID_ROCKET_LAUNCHER) == n + 1,
	t0 = qc::TryEnemyDrop (Ent (foe), p, 10.0f, 1.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VR_AT11_Lying (10.0f) == (n + 1.0f);
	}
	// "in the run a foe's rocket launcher falls: the ogres the waves send from their wave on carry them");
	qc::VR_AT_Check (float (t0 && t1), qstr::in_the_run_a_foe_s);
	// VR_AT11_Clear(WID_ROCKET_LAUNCHER);
	qc::VR_AT11_Clear (10.0f);
	// n = VR_AT11_Lying(WID_LIGHTNING);
	n = qc::VR_AT11_Lying (11.0f);
	// VR_AT_Check(TryAmmoBoxDrop(foe, p, WID_LIGHTNING, 1) && VR_AT11_Lying(WID_LIGHTNING) == n + 1,
	t0 = qc::TryAmmoBoxDrop (Ent (foe), p, 11.0f, 1.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VR_AT11_Lying (11.0f) == (n + 1.0f);
	}
	// "in the run an ammo box's lightning gun falls");
	qc::VR_AT_Check (float (t0 && t1), qstr::in_the_run_an_ammo_box);
	// VR_AT11_Clear(WID_LIGHTNING);
	qc::VR_AT11_Clear (11.0f);
	// cvar_set("vr_enemy_drops", ftos(QVR_ENEMYDROPS_DISABLE));
	bi::cvar_set (qstr::vr_enemy_drops, Str (QI (bi::ftos (G->VR_ATT_DAGGER_).bits ())));
	// n = VR_AT11_Lying(WID_ROCKET_LAUNCHER);
	n = qc::VR_AT11_Lying (10.0f);
	// VR_AT_Check(!TryEnemyDrop(foe, p, WID_ROCKET_LAUNCHER, 1) && VR_AT11_Lying(WID_ROCKET_LAUNCHER) == n,
	t0 = !qc::TryEnemyDrop (Ent (foe), p, 10.0f, 1.0f);
	if (QI (t0))
	{
		t1 = qc::VR_AT11_Lying (10.0f) == n;
	}
	// "vr_enemy_drops never: not in a run either");
	qc::VR_AT_Check (float (t0 && t1), qstr::vr_enemy_drops_never_not_in);
	// cvar_set("vr_enemy_drops", ftos(QVR_ENEMYDROPS_WHENELIGIBLE));
	bi::cvar_set (qstr::vr_enemy_drops, Str (QI (bi::ftos (G->cVR_OffHand).bits ())));
	// cvar_set("vr_arena", "0");
	bi::cvar_set (qstr::vr_arena, qstr::n0);
	// if(VR_ARK_Running())
	t0 = qc::VR_ARK_Running () != 0.0f;
	if (QI (t0))
	{
		// VR_AT_Check(FALSE, "test 11 needs a map that is not an arena map: its name alone keeps the run on");
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_11_needs_a_map_that);
		// else
		// VR_AT_Check(!VR_WeaponUtil_EntIsEligibleForWeapon(p, WID_ROCKET_LAUNCHER),
	}
	else
	{
		// "out of the run the rocket launcher is owned-or-nothing again");
		qc::VR_AT_Check (float (!qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, 10.0f)), qstr::out_of_the_run_the_rocket);
		// n = VR_AT11_Lying(WID_ROCKET_LAUNCHER);
		n = qc::VR_AT11_Lying (10.0f);
		// VR_AT_Check(!TryEnemyDrop(foe, p, WID_ROCKET_LAUNCHER, 1) && VR_AT11_Lying(WID_ROCKET_LAUNCHER) == n,
		t0 = !qc::TryEnemyDrop (Ent (foe), p, 10.0f, 1.0f);
		if (QI (t0))
		{
			t1 = qc::VR_AT11_Lying (10.0f) == n;
		}
		// "out of the run a foe keeps its launcher to itself until a player has one");
		qc::VR_AT_Check (float (t0 && t1), qstr::out_of_the_run_a_foe);
		// cvar_set("vr_arena", "1");
	}
	bi::cvar_set (qstr::vr_arena, qstr::n1);
	// entity keep = self;
	keep = G->self.ofs ();
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// self = g;
	G->self = Ent (g_);
	// g.classname = "monster_army";
	Ent (g_).set (&qfields::classname, qstr::monster_army);
	// setorigin(g, p.origin + '0 0 4096');
	bi::setorigin (Ent (g_), E (p)->origin + glm::vec3 (0.0f, 0.0f, 4096.0f));
	// g.weapon = WID_ROCKET_LAUNCHER;
	Ent (g_).set (&qfields::weapon, 10.0f);
	// vr_ar_hold_roll = 1; // (as VR_ARENA_SpawnMonster holds a wave foe's armour roll, and its gun, to itself)
	G->vr_ar_hold_roll = 1.0f;
	// monster_vr_grunt();
	qc::monster_vr_grunt ();
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// self = keep;
	G->self = Ent (keep);
	// g.vr_ag_kind, g.vr_ag_wid, g.vr_ag_prop != world, g.vr_ag_reserve));
	bi::dprint (bi::sprintf (qstr::arena_t11_grunt_kind_g_wid,
	                         E (g_)->vr_ag_kind,
	                         E (g_)->vr_ag_wid,
	                         float (E (g_)->vr_ag_prop != G->world),
	                         E (g_)->vr_ag_reserve));
	// VR_AT_Check(g.vr_ag_wid == WID_ROCKET_LAUNCHER && g.vr_ag_prop != world,
	t0 = E (g_)->vr_ag_wid == 10.0f;
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_prop != G->world;
	}
	// "an armed grunt holds the rocket launcher it was given, although no player owns one");
	qc::VR_AT_Check (float (t0 && t1), qstr::an_armed_grunt_holds_the_rocket);
	// remove(g);
	bi::remove (Ent (g_));
	// }
}

// vr_arena_test.qc:2519
void VR_AT11_Plans ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Plans);
	float hums, t2, t3, w, i, t, t0;
	// float hums = 0;
	hums = 0.0f;
	// float t2 = 0;
	t2 = 0.0f;
	// float t3 = 0;
	t3 = 0.0f;
	// for(w = 18; w <= 30; w++)
	w = 18.0f;
	for (;;)
	{
		frame.loop ();
		if (!(w <= 30.0f))
			break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan (w);
		// for(float i = 0; i < ar_plan_n; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->ar_plan_n))
				break;
			// if(!VR_AT_IsHumanoid(ar_plan_kind[i])) { continue; }
			t0 = qc::VR_AT_IsHumanoid ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)));
			if (!QI (t0))
			{
				// hums = hums + 1;
			}
			else
			{
				hums = hums + 1.0f;
				// float t = VR_ARENA_WeaponTier(ar_plan_kind[i], ar_plan_gun[i]);
				qc::ArrayGet_ar_plan_kind (i);
				t0 = F (OFS_RETURN);
				qc::ArrayGet_ar_plan_gun (i);
				t = qc::VR_ARENA_WeaponTier (t0, F (OFS_RETURN));
				// if(t == 2) { t2 = t2 + 1; }
				if (t == 2.0f)
				{
					t2 = t2 + 1.0f;
				}
				// if(t == 3) { t3 = t3 + 1; }
				if (t == 3.0f)
				{
					t3 = t3 + 1.0f;
				}
				// }
			}
			i = i + 1.0f;
		}
		// }
		w = w + 1.0f;
	}
	// dprint(sprintf("arena: t11 plans 18..30: %g humanoids, %g at tier 2, %g at tier 3\n", hums, t2, t3));
	bi::dprint (bi::sprintf (qstr::arena_t11_plans_18_30_g, hums, t2, t3));
	// VR_AT_Check(t2 + t3 > 0 && t3 > 0,
	t0 = ((t2 + t3) > 0.0f) && (t3 > 0.0f);
	// sprintf("the waves from 18 on bring %g tier-2 and %g tier-3 humanoids, whatever the player holds", t2, t3));
	bi::sprintf (qstr::the_waves_from_18_on_bring, t2, t3);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// }
}

// vr_arena_test.qc:2542
void VR_AT11_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Begin);
	int p;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 11 needs the arena running (vrtesthall with vr_arena 1)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_11_needs_the_arena_running);
		qc::VR_AT_End ();
		return;
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(!p) { VR_AT_Check(FALSE, "test 11 needs a player"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_11_needs_a_player);
		qc::VR_AT_End ();
		return;
	}
	qc::VR_AT_Check (VR_ArenaNoSave () != 0 ? 1.0f : 0.0f, Str::engine ("no saving while an arena runs on an ordinary map"));
	// cvar_set("vr_enemy_drops", ftos(QVR_ENEMYDROPS_WHENELIGIBLE));
	bi::cvar_set (qstr::vr_enemy_drops, Str (QI (bi::ftos (G->cVR_OffHand).bits ())));
	// cvar_set("vr_ammobox_drops", ftos(QVR_AMMOBOXDROPS_WHENELIGIBLE));
	bi::cvar_set (qstr::vr_ammobox_drops, Str (QI (bi::ftos (G->cVR_OffHand).bits ())));
	// VR_AT11_Eligible(p);
	qc::VR_AT11_Eligible (Ent (p));
	// VR_AT11_Drops(p);
	qc::VR_AT11_Drops (Ent (p));
	// VR_AT11_Plans();
	qc::VR_AT11_Plans ();
	// VR_ARENA_FastForward(20);
	qc::VR_ARENA_FastForward (20.0f);
	// vr_at_until = time + 90;
	G->vr_at_until = G->time + 90.0f;
	// dprint("arena: test 11 live wave 20\n");
	bi::dprint (qstr::arena_test_11_live_wave_20);
	// }
}

// vr_arena_test.qc:2562
void VR_AT11_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT11_Frame);
	float planned, worn, hums, held, owns, tier, i, code, i_77509, t0, t1;
	int p, e;
	// if(ar_wave < 20 || ar_plan_left > 0) { return; } // (the whole wave in, as test 10 waits for it)
	t1 = G->ar_plan_left > 0.0f;
	if ((G->ar_wave < 20.0f) || t1)
	{
		return;
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// float planned = 0;
	planned = 0.0f;
	// float worn = 0;
	worn = 0.0f;
	// float hums = 0;
	hums = 0.0f;
	// float held = 0;
	held = 0.0f;
	// float owns = 0;
	owns = 0.0f;
	// for(float i = 0; i < ar_plan_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		// if(VR_AT_IsHumanoid(ar_plan_kind[i]) && VR_ARENA_WeaponTier(ar_plan_kind[i], ar_plan_gun[i]) >= 2) { planned = planned + 1; }
		t0 = qc::VR_AT_IsHumanoid ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			qc::ArrayGet_ar_plan_kind (i);
			t1 = F (OFS_RETURN);
			qc::ArrayGet_ar_plan_gun (i);
			t1 = qc::VR_ARENA_WeaponTier (t1, F (OFS_RETURN)) >= 2.0f;
		}
		if (t0 && t1)
		{
			planned = planned + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// for(entity e = findflags(world, ar_slot, ar_wave); e; e = findflags(e, ar_slot, ar_wave))
	e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.ar_slot != ar_wave || e.health <= 0) { continue; }
		t0 = E (e)->ar_slot != G->ar_wave;
		if (!QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// if(!e.vr_ag) { continue; } // (a grunt or an enforcer: what the waves send in armed)
		}
		else if (!QI (E (e)->vr_ag))
		{
			// hums = hums + 1;
		}
		else
		{
			hums = hums + 1.0f;
			// if(e.vr_ag_prop != world) { held = held + 1; }
			if (E (e)->vr_ag_prop != G->world)
			{
				held = held + 1.0f;
			}
			// float code = e.vr_ag_wid;
			code = E (e)->vr_ag_wid;
			// if(VR_AG_Decode(e.vr_ag_code) && vr_ag_dec_wid == e.vr_ag_wid) { code = e.vr_ag_code; }
			t0 = qc::VR_AG_Decode (E (e)->vr_ag_code);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = G->vr_ag_dec_wid == E (e)->vr_ag_wid;
			}
			if (t0 && t1)
			{
				code = E (e)->vr_ag_code;
			}
			// tier = VR_ARENA_WeaponTier(AR_SP_GRUNT, code);
			tier = qc::VR_ARENA_WeaponTier (G->cVR_OffHand, code);
			// if(tier >= 2) { worn = worn + 1; }
			if (tier >= 2.0f)
			{
				worn = worn + 1.0f;
			}
			// }
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	// for(float i = 0; i < VR_AT11_N; i++) { if(VR_WeaponUtil_EntHasWeapon(p, VR_AT11_Wid(i))) { owns = owns + 1; } }
	i_77509 = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i_77509 < G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		F (OFS_RETURN) = qc::VR_AT11_Wid (i_77509);
		t0 = qc::VR_WeaponUtil_EntHasWeapon (Ent (p), F (OFS_RETURN)) != 0.0f;
		if (QI (t0))
		{
			owns = owns + 1.0f;
		}
		i_77509 = i_77509 + 1.0f;
	}
	// ar_wave, hums, held, worn, planned, owns, VR_AT11_N));
	bi::dprint (
	    bi::sprintf (qstr::arena_t11_live_wave_g_g, G->ar_wave, hums, held, worn, planned, owns, G->QVR_HS_RIGHT_HIP_HOLSTER_));
	// VR_AT_Check(owns == 0, sprintf("wave %g arrives with the player owning none of its humanoids' guns", ar_wave));
	t0 = owns == 0.0f;
	bi::sprintf (qstr::wave_g_arrives_with_the_player, G->ar_wave);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(planned > 0, sprintf("wave %g's plan has strong guns for its humanoids (%g of them)", ar_wave, planned));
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
			// VR_AT_Check(worn == planned, sprintf("its humanoids hold its %g tier-2 and tier-3 guns (%g hold one)", planned, worn));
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
	// VR_AT_Check(held >= worn, "and those guns are props in their hands, not a number in a field");
	qc::VR_AT_Check (float (held >= worn), qstr::and_those_guns_are_props_in);
	// VR_AT_End();
	qc::VR_AT_End ();
	// }
}

// vr_arena_test.qc:2627
void VR_AT12_SkillBegin (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_SkillBegin);
	float i;
	// VR_AT_SetSkill(xSkill);
	qc::VR_AT_SetSkill (xSkill);
	// for(i = 0; i < AR_T12_ROWS; i++) { vr_at12_first[i] = 0; vr_at12_ntr[i] = 0; vr_at12_npool[i] = 0; }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 34.0f))
			break;
		qc::ArraySet_vr_at12_first (i, 0.0f);
		qc::ArraySet_vr_at12_ntr (i, 0.0f);
		qc::ArraySet_vr_at12_npool (i, 0.0f);
		i = i + 1.0f;
	}
	// vr_at12_early = 0;
	G->vr_at12_early = 0.0f;
	// vr_at12_bad = 0;
	G->vr_at12_bad = 0.0f;
	// vr_at12_short = 0;
	G->vr_at12_short = 0.0f;
	// vr_at12_trickled = 0;
	G->vr_at12_trickled = 0.0f;
	// vr_at12_bossDealt = 0;
	G->vr_at12_bossDealt = 0.0f;
	// vr_at12_offrow = 0;
	G->vr_at12_offrow = 0.0f;
	// }
}

// vr_arena_test.qc:2641
void VR_AT12_Count ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Count);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float i, j, t0;
	// for(i = 0; i < AR_T12_ROWS; i++) { vr_at12_cnt[i] = 0; }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 34.0f))
			break;
		qc::ArraySet_vr_at12_cnt (i, 0.0f);
		i = i + 1.0f;
	}
	// for(float j = 0; j < ar_plan_n; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(j < G->ar_plan_n))
			break;
		// if(!VR_AT_IsHumanoid(ar_plan_kind[j]) || ar_plan_boss[j] || ar_plan_gun[j] == AR_FIST) { continue; }
		t0 = !qc::VR_AT_IsHumanoid ((qc::ArrayGet_ar_plan_kind (j), F (OFS_RETURN)));
		if (!QI (t0))
		{
			qc::ArrayGet_ar_plan_boss (j);
		}
		t0 = t0 || F (OFS_RETURN);
		if (!QI (t0))
		{
			qc::ArrayGet_ar_plan_gun (j);
			t1 = F (OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
		}
		if (t0 || t1)
		{
			// i = VR_ARENA_GunRow(ar_plan_gun[j]);
		}
		else
		{
			i = qc::VR_ARENA_GunRow ((qc::ArrayGet_ar_plan_gun (j), F (OFS_RETURN)));
			// if(i < 0) { vr_at12_offrow = vr_at12_offrow + 1; continue; }
			if (i < 0.0f)
			{
				G->vr_at12_offrow = G->vr_at12_offrow + 1.0f;
				// vr_at12_cnt[i] = vr_at12_cnt[i] + 1;
			}
			else
			{
				t0 = (qc::ArrayGet_vr_at12_cnt (i), F (OFS_RETURN)) + 1.0f;
				qc::ArraySet_vr_at12_cnt (i, t0);
				// }
			}
		}
		j = j + 1.0f;
	}
	// }
}

// vr_arena_test.qc:2655
void VR_AT12_Seed (float xSkill, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Seed);
	float i, w, j, free, need, n, c, t0;
	bool t1;
	// cvar_set("vr_arena_seed", ftos(s));
	bi::cvar_set (qstr::vr_arena_seed, Str (QI (bi::ftos (s).bits ())));
	// for(w = 1; w <= AR_T12_LAST; w++)
	w = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(w <= G->IID_LAVA_NAILGUN_))
			break;
		// VR_ARENA_Plan(w);
		qc::VR_ARENA_Plan (w);
		// VR_AT12_Count();
		qc::VR_AT12_Count ();
		// float free = 0;
		free = 0.0f;
		// for(j = 0; j < ar_plan_n; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < G->ar_plan_n))
				break;
			// if(VR_AT_IsHumanoid(ar_plan_kind[j]) && !ar_plan_boss[j]) { free = free + 1; }
			t0 = qc::VR_AT_IsHumanoid ((qc::ArrayGet_ar_plan_kind (j), F (OFS_RETURN)));
			t1 = t0 != 0.0f;
			if (t1)
			{
				t1 = !(qc::ArrayGet_ar_plan_boss (j), F (OFS_RETURN));
			}
			if (t0 && t1)
			{
				free = free + 1.0f;
			}
			// if(ar_plan_boss[j] && ar_plan_dealt[j]) { vr_at12_bossDealt = vr_at12_bossDealt + 1; }
			t0 = (qc::ArrayGet_ar_plan_boss (j), F (OFS_RETURN));
			if (t0 != 0.0f)
			{
				qc::ArrayGet_ar_plan_dealt (j);
			}
			if (t0 && F (OFS_RETURN))
			{
				G->vr_at12_bossDealt = G->vr_at12_bossDealt + 1.0f;
			}
			// }
			j = j + 1.0f;
		}
		// float need = 0;
		need = 0.0f;
		// for(i = 0; i < AR_T12_ROWS; i++) { need = need + VR_ARENA_GunCarriers(i, w); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 34.0f))
				break;
			need = need + qc::VR_ARENA_GunCarriers (i, w);
			i = i + 1.0f;
		}
		// if(need > free && xSkill == 1)
		t1 = xSkill == 1.0f;
		if ((need > free) && t1)
		{
			// dprint(sprintf("arena: t12 skill %g seed %g wave %g short: %g carriers, %g humanoids\n", xSkill, s, w, need, free));
			bi::dprint (bi::sprintf (qstr::arena_t12_skill_g_seed_g, xSkill, s, w, need, free));
		}
		// for(i = 0; i < AR_T12_ROWS; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 34.0f))
				break;
			// float n = vr_at12_cnt[i];
			n = (qc::ArrayGet_vr_at12_cnt (i), F (OFS_RETURN));
			// if(n > 0 && (vr_at12_first[i] == 0 || w < vr_at12_first[i])) { vr_at12_first[i] = w; }
			t0 = n > 0.0f;
			if (QI (t0))
			{
				t1 = (qc::ArrayGet_vr_at12_first (i), F (OFS_RETURN)) == 0.0f ||
				     w < (qc::ArrayGet_vr_at12_first (i), F (OFS_RETURN));
			}
			if (t0 && t1)
			{
				qc::ArraySet_vr_at12_first (i, w);
			}
			// if(w >= VR_ARENA_GunPoolFrom(i)) { vr_at12_npool[i] = vr_at12_npool[i] + n; }
			t0 = w >= qc::VR_ARENA_GunPoolFrom (i);
			if (QI (t0))
			{
				t0 = (qc::ArrayGet_vr_at12_npool (i), F (OFS_RETURN)) + n;
				qc::ArraySet_vr_at12_npool (i, t0);
				// else if(w >= VR_ARENA_GunEligible(i)) { vr_at12_ntr[i] = vr_at12_ntr[i] + n; }
			}
			else
			{
				t0 = w >= qc::VR_ARENA_GunEligible (i);
				if (QI (t0))
				{
					t0 = (qc::ArrayGet_vr_at12_ntr (i), F (OFS_RETURN)) + n;
					qc::ArraySet_vr_at12_ntr (i, t0);
				}
				// if(VR_ARENA_GunFrom(i) <= 0) { continue; }
			}
			t0 = qc::VR_ARENA_GunFrom (i) <= 0.0f;
			if (QI (t0))
			{
				// if(w < VR_ARENA_GunEligible(i) && n > 0) { vr_at12_early = vr_at12_early + 1; }
			}
			else
			{
				t0 = w < qc::VR_ARENA_GunEligible (i);
				t1 = n > 0.0f;
				if (t0 && t1)
				{
					G->vr_at12_early = G->vr_at12_early + 1.0f;
				}
				// float c = VR_ARENA_GunCarriers(i, w);
				c = qc::VR_ARENA_GunCarriers (i, w);
				// if(c <= 0) { continue; }
				if (c <= 0.0f)
				{
					// if(need > free) { vr_at12_short = vr_at12_short + 1; continue; }
				}
				else if (need > free)
				{
					G->vr_at12_short = G->vr_at12_short + 1.0f;
					// vr_at12_trickled = vr_at12_trickled + 1;
				}
				else
				{
					G->vr_at12_trickled = G->vr_at12_trickled + 1.0f;
					// if(n != c)
					if (n != c)
					{
						// vr_at12_bad = vr_at12_bad + 1;
						G->vr_at12_bad = G->vr_at12_bad + 1.0f;
						// i, VR_ARENA_GunName(i), n, c));
						I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
						bi::dprint (bi::sprintf (qstr::arena_t12_skill_g_seed_g_2, xSkill, s, w, i, F (OFS_RETURN), n, c));
					}
					// }
				}
			}
			i = i + 1.0f;
		}
		// }
		w = w + 1.0f;
	}
	// }
}

// vr_arena_test.qc:2701
void VR_AT12_Finish (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Finish);
	float i, from, t0, t1, t2, t3;
	// for(i = 0; i < AR_T12_ROWS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 34.0f))
			break;
		// float from = VR_ARENA_GunFrom(i);
		from = qc::VR_ARENA_GunFrom (i);
		// dprint(sprintf("arena: t12 skill %g row %g %s tier %g ok %g ", xSkill, i, VR_ARENA_GunName(i),
		I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
		// VR_ARENA_GunTier(i), VR_ARENA_GunOk(i)));
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ARENA_GunTier (i);
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ARENA_GunOk (i);
		bi::dprint (bi::sprintf (qstr::arena_t12_skill_g_row_g, xSkill, i, t0, t1, F (OFS_RETURN)));
		// dprint(sprintf("eligible %g pool from %g first seen %g trickle %g pool %g\n", VR_ARENA_GunEligible(i),
		F (OFS_RETURN) = qc::VR_ARENA_GunEligible (i);
		// VR_ARENA_GunPoolFrom(i), vr_at12_first[i], vr_at12_ntr[i], vr_at12_npool[i]));
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ARENA_GunPoolFrom (i);
		t1 = F (OFS_RETURN);
		qc::ArrayGet_vr_at12_first (i);
		t2 = F (OFS_RETURN);
		qc::ArrayGet_vr_at12_ntr (i);
		t3 = F (OFS_RETURN);
		qc::ArrayGet_vr_at12_npool (i);
		bi::dprint (bi::sprintf (qstr::eligible_g_pool_from_g_first, t0, t1, t2, t3, F (OFS_RETURN)));
		// if(!VR_ARENA_GunOk(i))
		t0 = qc::VR_ARENA_GunOk (i);
		if (!QI (t0))
		{
			// VR_AT_Check(vr_at12_first[i] == 0, sprintf("skill %g: %s (not in this game) never comes", xSkill, VR_ARENA_GunName(i)));
			t0 = (qc::ArrayGet_vr_at12_first (i), F (OFS_RETURN)) == 0.0f;
			I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
			bi::sprintf (qstr::skill_g_s_not_in_this, xSkill, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// else if(from > 0)
		}
		else if (from > 0.0f)
		{
			// VR_AT_Check(vr_at12_first[i] == VR_ARENA_GunEligible(i),
			qc::ArrayGet_vr_at12_first (i);
			t0 = F (OFS_RETURN);
			t0 = t0 == qc::VR_ARENA_GunEligible (i);
			// sprintf("skill %g: %s first at wave %g, the table's %g", xSkill, VR_ARENA_GunName(i),
			I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
			// vr_at12_first[i], VR_ARENA_GunEligible(i)));
			t1 = F (OFS_RETURN);
			qc::ArrayGet_vr_at12_first (i);
			t2 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::VR_ARENA_GunEligible (i);
			bi::sprintf (qstr::skill_g_s_first_at_wave, xSkill, t1, t2, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_AT_Check(vr_at12_first[i] > 0, sprintf("skill %g: %s (a bottom rung) comes", xSkill, VR_ARENA_GunName(i)));
		}
		else
		{
			t0 = (qc::ArrayGet_vr_at12_first (i), F (OFS_RETURN)) > 0.0f;
			I (OFS_RETURN) = qc::VR_ARENA_GunName (i).id ();
			bi::sprintf (qstr::skill_g_s_a_bottom_rung, xSkill, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// }
		}
		i = i + 1.0f;
	}
	// VR_AT_Check(vr_at12_first[1] == 2, sprintf("skill %g: the nail pistol first at wave 2 (its own plan)", xSkill));
	t0 = G->vr_at12_first[1] == 2.0f;
	bi::sprintf (qstr::skill_g_the_nail_pistol_first, xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(vr_at12_first[0] == AR_GUN_FIRST, sprintf("skill %g: the shotgun first at wave 3", xSkill));
	t0 = G->vr_at12_first[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	bi::sprintf (qstr::skill_g_the_shotgun_first_at, xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(vr_at12_early == 0, sprintf("skill %g: no gun before its wave (%g seen)", xSkill, vr_at12_early));
	t0 = G->vr_at12_early == 0.0f;
	bi::sprintf (qstr::skill_g_no_gun_before_its, xSkill, G->vr_at12_early);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(vr_at12_offrow == 0, sprintf("skill %g: every humanoid's gun is one of the table's (%g not)", xSkill, vr_at12_offrow));
	t0 = G->vr_at12_offrow == 0.0f;
	bi::sprintf (qstr::skill_g_every_humanoid_s_gun, xSkill, G->vr_at12_offrow);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(vr_at12_bad == 0 && vr_at12_trickled > 0, sprintf("skill %g: every trickle wave carries the table's count (%g of %g off)",
	t0 = (G->vr_at12_bad == 0.0f) && (G->vr_at12_trickled > 0.0f);
	// xSkill, vr_at12_bad, vr_at12_trickled));
	bi::sprintf (qstr::skill_g_every_trickle_wave_carries, xSkill, G->vr_at12_bad, G->vr_at12_trickled);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(vr_at12_bossDealt == 0, sprintf("skill %g: the bosses keep their own picks", xSkill));
	t0 = G->vr_at12_bossDealt == 0.0f;
	bi::sprintf (qstr::skill_g_the_bosses_keep_their, xSkill);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(xSkill == 1) { VR_AT_Check(vr_at12_short == 0, "Normal: no trickle wave is short of humanoids"); }
	if (xSkill == 1.0f)
	{
		qc::VR_AT_Check (float (G->vr_at12_short == 0.0f), qstr::normal_no_trickle_wave_is_short);
	}
	// dprint(sprintf("arena: t12 skill %g trickle waves %g, short %g\n", xSkill, vr_at12_trickled, vr_at12_short));
	bi::dprint (bi::sprintf (qstr::arena_t12_skill_g_trickle_waves, xSkill, G->vr_at12_trickled, G->vr_at12_short));
	// }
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
	float sng, pf, i, rowsOk, t0;
	// float sng = VR_ARENA_GunRow(WID_SUPER_NAILGUN);
	sng = qc::VR_ARENA_GunRow (7.0f);
	// float pf = VR_ARENA_GunPoolFrom(sng);
	pf = qc::VR_ARENA_GunPoolFrom (sng);
	// float rowsOk = TRUE;
	rowsOk = G->TRUE_;
	// for(i = 0; i < AR_GUN_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->IID_PLASMA_GUN_))
			break;
		// if(VR_ARENA_GunRow(VR_ARENA_GunWid(i)) != i) { rowsOk = FALSE; }
		t0 = qc::VR_ARENA_GunRow (qc::VR_ARENA_GunWid (i)) != i;
		if (QI (t0))
		{
			rowsOk = G->cVR_OffHand;
		}
		// if(i > 0 && VR_ARENA_GunFrom(i) < VR_ARENA_GunFrom(i - 1)) { rowsOk = FALSE; }
		t0 = i > 0.0f;
		if (QI (t0))
		{
			t1 = qc::VR_ARENA_GunFrom (i);
			t1 = t1 < qc::VR_ARENA_GunFrom (i - 1.0f);
		}
		if (t0 && t1)
		{
			rowsOk = G->cVR_OffHand;
		}
		// }
		i = i + 1.0f;
	}
	// VR_AT_Check(rowsOk, "each row of the weapon schedule is its own code, the rows in the order of their waves");
	qc::VR_AT_Check (rowsOk, qstr::each_row_of_the_weapon_schedule);
	// VR_AT_Check(VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_REVOLVER) == 2 && VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_ENFRIFLE) == 2 &&
	t0 = qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 31.0f) == 2.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 16.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_ADPYRO) == 3 && VR_ARENA_WeaponTier(AR_SP_GRUNT, WID_CROWBAR) == 1 &&
		t1 = qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 26.0f) == 3.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 17.0f) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_ARENA_WeaponTier(AR_SP_GRUNT, VR_AG_CODE_ADMELEE + VR_ADMELEE_DKNIGHT) == 2,
		t1 = qc::VR_ARENA_WeaponTier (G->cVR_OffHand, 112.0f) == 2.0f;
	}
	// "the new rows' tiers: the revolver and the rifles the second, the flamethrower the third, the crowbar the first");
	qc::VR_AT_Check (float (t0 && t1), qstr::the_new_rows_tiers_the_revolver);
	// VR_AT_Check(VR_ARENA_GunWeight(sng, pf) > 0 && VR_ARENA_GunWeight(sng, pf) < VR_ARENA_GunWeight(sng, pf + 4),
	t0 = qc::VR_ARENA_GunWeight (sng, pf) > 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_GunWeight (sng, pf);
		F (OFS_PARM0) = sng;
		F (OFS_PARM1) = pf + 4.0f;
		t1 = F (OFS_RETURN);
		QCPP_CALL (758518, 2, qct::VR_ARENA_GunWeight);
		t1 = t1 < F (OFS_RETURN);
	}
	// "a gun joining the pool starts rarer than it gets");
	qc::VR_AT_Check (float (t0 && t1), qstr::a_gun_joining_the_pool_starts);
	// VR_AT_Check(VR_ARENA_GunWeight(0, 25) < VR_ARENA_GunWeight(0, 5) && VR_ARENA_GunWeight(0, 60) > 0,
	t0 = qc::VR_ARENA_GunWeight (0.0f, 25.0f);
	t0 = t0 < qc::VR_ARENA_GunWeight (0.0f, 5.0f);
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_GunWeight (0.0f, 60.0f) > 0.0f;
	}
	// "the shotgun fades from the pool as the waves go, never to nothing");
	qc::VR_AT_Check (float (t0 && t1), qstr::the_shotgun_fades_from_the_pool);
	// VR_AT_Check(VR_ARENA_GunWeight(sng, pf - 1) == 0 && VR_ARENA_GunCarriers(sng, pf - 1) == 2 &&
	t0 = qc::VR_ARENA_GunWeight (sng, pf - 1.0f) == 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_GunCarriers (sng, pf - 1.0f) == 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_ARENA_GunCarriers(sng, pf) == 0, "a gun on its trickle is not in the pool, then is only the pool");
		t1 = qc::VR_ARENA_GunCarriers (sng, pf) == 0.0f;
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_gun_on_its_trickle_is);
	// vr_at12_k = 0;
	G->vr_at12_k = 0.0f;
	// vr_at12_s = 1;
	G->vr_at12_s = 1.0f;
	// VR_AT12_SkillBegin(VR_AT12_SkillAt(0));
	qc::VR_AT12_SkillBegin (qc::VR_AT12_SkillAt (0.0f));
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// }
}

// vr_arena_test.qc:2772
void VR_AT12_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT12_Frame);
	float sk;
	// float sk = VR_AT12_SkillAt(vr_at12_k);
	sk = qc::VR_AT12_SkillAt (G->vr_at12_k);
	// VR_AT12_Seed(sk, vr_at12_s);
	qc::VR_AT12_Seed (sk, G->vr_at12_s);
	// vr_at12_s = vr_at12_s + 1;
	G->vr_at12_s = G->vr_at12_s + 1.0f;
	// if(vr_at12_s <= AR_T12_SEEDS) { return; }
	if (G->vr_at12_s <= G->IID_NAILS_)
	{
		return;
	}
	// VR_AT12_Finish(sk);
	qc::VR_AT12_Finish (sk);
	// vr_at12_k = vr_at12_k + 1;
	G->vr_at12_k = G->vr_at12_k + 1.0f;
	// vr_at12_s = 1;
	G->vr_at12_s = 1.0f;
	// if(vr_at12_k >= 4) { VR_AT_SetSkill(1); VR_AT_End(); return; }
	if (G->vr_at12_k >= 4.0f)
	{
		qc::VR_AT_SetSkill (1.0f);
		qc::VR_AT_End ();
		return;
	}
	// VR_AT12_SkillBegin(VR_AT12_SkillAt(vr_at12_k));
	qc::VR_AT12_SkillBegin (qc::VR_AT12_SkillAt (G->vr_at12_k));
	// }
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
	int b;
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// b.classname = "vr_at13_blocker";
	Ent (b).set (&qfields::classname, qstr::vr_at13_blocker);
	// setmodel(b, "progs/player.mdl");
	bi::setmodel (Ent (b), qstr::progs_player_mdl);
	// b.solid = SOLID_TRIGGER;
	Ent (b).set (&qfields::solid, G->TRUE_);
	// setsize(b, '-16 -16 0', '16 16 56');
	bi::setsize (Ent (b), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	// setorigin(b, xAt);
	bi::setorigin (Ent (b), xAt);
	// return b;
	return Ent (b);
}

// vr_arena_test.qc:2809
void VR_AT13_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Next);
	// vr_at13_target = VR_AT13_Wave(vr_at13_n);
	G->vr_at13_target = qc::VR_AT13_Wave (G->vr_at13_n);
	// VR_ARENA_FastForward(vr_at13_target);
	qc::VR_ARENA_FastForward (G->vr_at13_target);
	// vr_at13_kill = time + AR_T13_KILL;
	G->vr_at13_kill = G->time + G->TRUE_;
	// vr_at_until = time + 240;
	G->vr_at_until = G->time + 240.0f;
	// }
}

// vr_arena_test.qc:2817
void VR_AT13_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Begin);
	float i, total, t0;
	int g_, it, p, b, s;
	glm::vec3 f;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 13 needs the arena (vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_13_needs_the_arena_vrarena);
		qc::VR_AT_End ();
		return;
	}
	// entity g = VR_ARENA_SpawnSpot(1, 0);
	g_ = qc::VR_ARENA_SpawnSpot (1.0f, 0.0f).ofs ();
	// entity it = VR_ARENA_ItemSpot(0);
	it = qc::VR_ARENA_ItemSpot (0.0f).ofs ();
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(!g || !it || !p) { VR_AT_Check(FALSE, "test 13 needs vrarena's places and a player"); VR_AT_End(); return; }
	t0 = QCPP_ENOT (g_) || QCPP_ENOT (it);
	if (t0 || QCPP_ENOT (p))
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_13_needs_vrarena_s_places);
		qc::VR_AT_End ();
		return;
	}
	// entity b = VR_AT13_Blocker(g.origin + '0 0 8');
	b = qc::VR_AT13_Blocker (E (g_)->origin + glm::vec3 (0.0f, 0.0f, 8.0f)).ofs ();
	// VR_AT_Check(VR_ARENA_PlaceTaken(g.origin), "a thing standing on a spawn place takes it");
	qc::VR_AT_Check (qc::VR_ARENA_PlaceTaken (E (g_)->origin), qstr::a_thing_standing_on_a_spawn);
	// remove(b);
	bi::remove (Ent (b));
	// VR_AT_Check(!VR_ARENA_PlaceTaken(g.origin), "the same place empty is free");
	qc::VR_AT_Check (float (!qc::VR_ARENA_PlaceTaken (E (g_)->origin)), qstr::the_same_place_empty_is_free);
	// b = VR_AT13_Blocker(it.origin + '0 0 8');
	b = qc::VR_AT13_Blocker (E (it)->origin + glm::vec3 (0.0f, 0.0f, 8.0f)).ofs ();
	// vector f = VR_ARENA_FreeNear(it.origin);
	f = qc::VR_ARENA_FreeNear (E (it)->origin);
	// VR_AT_Check(ar_place_ok && f != it.origin, "a drop's place with a thing on it is stepped round");
	t0 = G->ar_place_ok != 0.0f;
	if (QI (t0))
	{
		t0 = qvne (f, E (it)->origin);
	}
	qc::VR_AT_Check (float (G->ar_place_ok && t0), qstr::a_drop_s_place_with_a);
	// VR_AT_Check(VR_ARENA_BoxBlocker(f + '-16 -16 8', f + '32 32 64', world) == world, "the step's box is clear");
	I (OFS_RETURN) = qc::VR_ARENA_BoxBlocker (f + glm::vec3 (-16.0f, -16.0f, 8.0f), f + glm::vec3 (32.0f, 32.0f, 64.0f), G->world)
	                     .ofs ();
	qc::VR_AT_Check (float (I (OFS_RETURN) == G->world.ofs ()), qstr::the_step_s_box_is_clear);
	// remove(b);
	bi::remove (Ent (b));
	// setorigin(p, g.origin + '0 0 24');
	bi::setorigin (Ent (p), E (g_)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// float total = 0;
	total = 0.0f;
	// entity s = find(world, classname, "info_arena_item");
	s = bi::find (G->world, fld::classname, qstr::info_arena_item).ofs ();
	// while(s) { total = total + 1; s = find(s, classname, "info_arena_item"); }
	for (;;)
	{
		frame.loop ();
		if (!s)
			break;
		total = total + 1.0f;
		s = bi::find (Ent (s), fld::classname, qstr::info_arena_item).ofs ();
	}
	// for(i = 0; i < total; i++) { VR_ARENA_SpawnDrop(1, VR_ARENA_ItemSpot(i).origin); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < total))
			break;
		qc::VR_ARENA_SpawnDrop (1.0f, E (qc::VR_ARENA_ItemSpot (i))->origin);
		i = i + 1.0f;
	}
	// ar_overlaps = 0;
	G->ar_overlaps = 0.0f;
	// ar_spawn_scans = 0;
	G->ar_spawn_scans = 0.0f;
	// vr_at13_planned = 0;
	G->vr_at13_planned = 0.0f;
	// vr_at13_n = 0;
	G->vr_at13_n = 0.0f;
	// VR_AT13_Next();
	qc::VR_AT13_Next ();
	// dprint(sprintf("arena: t13 player on %s, %g medkits laid on the item points\n", vtos(g.origin), total));
	bi::dprint (bi::sprintf (qstr::arena_t13_player_on_s_g, bi::vtos (E (g_)->origin).bits (), total));
	// }
}

// vr_arena_test.qc:2852
void VR_AT13_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT13_Frame);
	float t0;
	// if(ar_wave != vr_at13_target) { return; }
	if (G->ar_wave != G->vr_at13_target)
	{
		return;
	}
	// if(VR_ARENA_Between()) // (its clear ran: its drops are down)
	t0 = qc::VR_ARENA_Between () != 0.0f;
	if (QI (t0))
	{
		// vr_at13_planned = vr_at13_planned + ar_plan_n;
		G->vr_at13_planned = G->vr_at13_planned + G->ar_plan_n;
		// ar_wave, ar_plan_live, ar_wave_kills, ar_drop_health, ar_drop_armour, ar_spawn_scans, ar_overlaps));
		bi::dprint (bi::sprintf (qstr::arena_t13_wave_g_g_foes,
		                         G->ar_wave,
		                         G->ar_plan_live,
		                         G->ar_wave_kills,
		                         G->ar_drop_health,
		                         G->ar_drop_armour,
		                         G->ar_spawn_scans,
		                         G->ar_overlaps));
		// VR_AT_Check(ar_plan_live == ar_plan_n, sprintf("wave %g put its whole plan in the field", ar_wave));
		t0 = G->ar_plan_live == G->ar_plan_n;
		bi::sprintf (qstr::wave_g_put_its_whole_plan, G->ar_wave);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(ar_drop_health == VR_ARENA_MedkitCount(ar_wave),
		F (OFS_RETURN) = qc::VR_ARENA_MedkitCount (G->ar_wave);
		t0 = G->ar_drop_health == F (OFS_RETURN);
		// sprintf("wave %g's medkits all found room beside the ones lying there", ar_wave));
		bi::sprintf (qstr::wave_g_s_medkits_all_found, G->ar_wave);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_at13_n = vr_at13_n + 1;
		G->vr_at13_n = G->vr_at13_n + 1.0f;
		// if(vr_at13_n >= 3)
		if (G->vr_at13_n >= 3.0f)
		{
			// VR_AT_Check(ar_spawn_scans >= vr_at13_planned, sprintf("every spawn was scanned (%g)", ar_spawn_scans));
			t0 = G->ar_spawn_scans >= G->vr_at13_planned;
			bi::sprintf (qstr::every_spawn_was_scanned_g, G->ar_spawn_scans);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_AT_Check(ar_overlaps == 0, sprintf("no spawn overlapped anything (%g did)", ar_overlaps));
			t0 = G->ar_overlaps == 0.0f;
			bi::sprintf (qstr::no_spawn_overlapped_anything_g_did, G->ar_overlaps);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_AT_End();
			qc::VR_AT_End ();
			// return;
			return;
		}
		// VR_AT13_Next();
		qc::VR_AT13_Next ();
		// return;
		return;
	}
	// if(time >= vr_at13_kill && VR_ARENA_CountAlive() > 0)
	if (G->time >= G->vr_at13_kill && qc::VR_ARENA_CountAlive () > 0.0f)
	{
		// VR_AT_KillOne(ar_wave);
		qc::VR_AT_KillOne (G->ar_wave);
		// vr_at13_kill = time + AR_T13_KILL;
		G->vr_at13_kill = G->time + G->TRUE_;
	}
	// }
}

// vr_arena_test.qc:2892
void VR_AT14_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT14_Begin);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	bool t0;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 14 needs the arena"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_14_needs_the_arena);
		qc::VR_AT_End ();
		return;
	}
	// VR_AT_Check(VR_ARENA_BossName(5) == "an enforcer" && VR_ARENA_BossName(6) == "", "a boss wave's countdown names its boss");
	t0 = QCPP_SEQ (qc::VR_ARENA_BossName (5.0f), qstr::an_enforcer);
	if (t0)
	{
		t1 = QCPP_SEQ (qc::VR_ARENA_BossName (6.0f), qstr::empty);
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::a_boss_wave_s_countdown_names);
	// vr_at14_from = 4;
	G->vr_at14_from = 4.0f;
	// vr_at14_state = 0;
	G->vr_at14_state = 0.0f;
	// VR_ARENA_FastForward(vr_at14_from);
	qc::VR_ARENA_FastForward (G->vr_at14_from);
	// vr_at_until = time + 200;
	G->vr_at_until = G->time + 200.0f;
	// }
}

// vr_arena_test.qc:2902
void VR_AT14_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT14_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float rest, cd, t0;
	// if(vr_at14_state == 0) // (the wave cleared by the test, a foe at a time)
	if (G->vr_at14_state == 0.0f)
	{
		// if(ar_wave != vr_at14_from || VR_ARENA_Between()) { return; }
		if (G->ar_wave != G->vr_at14_from || qc::VR_ARENA_Between ())
		{
			return;
		}
		// if(ar_plan_left == 0 && VR_ARENA_CountAlive() > 0) { VR_AT_KillOne(ar_wave); }
		t0 = G->ar_plan_left == 0.0f;
		if (QI (t0))
		{
			t1 = qc::VR_ARENA_CountAlive () > 0.0f;
		}
		if (t0 && t1)
		{
			qc::VR_AT_KillOne (G->ar_wave);
			// else if(VR_ARENA_CountAlive() > 0) { VR_AT_KillOne(ar_wave); }
		}
		else
		{
			t0 = qc::VR_ARENA_CountAlive () > 0.0f;
			if (QI (t0))
			{
				qc::VR_AT_KillOne (G->ar_wave);
			}
			// if(ar_plan_left == 0 && VR_ARENA_CountAlive() == 0) { vr_at14_state = 1; }
		}
		t0 = G->ar_plan_left == 0.0f;
		if (QI (t0))
		{
			t1 = qc::VR_ARENA_CountAlive () == 0.0f;
		}
		if (t0 && t1)
		{
			G->vr_at14_state = 1.0f;
		}
		// return;
		return;
	}
	// if(vr_at14_state == 1) // (the rest: until the countdown begins)
	if (G->vr_at14_state == 1.0f)
	{
		// if(ar_count_at <= 0) { return; }
		if (G->ar_count_at <= 0.0f)
		{
			return;
		}
		// vr_at14_count_at = ar_count_at;
		G->vr_at14_count_at = G->ar_count_at;
		// vr_at14_sounds = ar_count_sounds - 1; // (the countdown's first tick came with its start)
		G->vr_at14_sounds = G->ar_count_sounds - 1.0f;
		// float rest = ar_count_at - ar_rest_at;
		rest = G->ar_count_at - G->ar_rest_at;
		// dprint(sprintf("arena: t14 skill %g wave %g clear, rest %g s (table %g)\n", skill, vr_at14_from, rest, VR_ARENA_RestTime()));
		F (OFS_RETURN) = qc::VR_ARENA_RestTime ();
		bi::dprint (bi::sprintf (qstr::arena_t14_skill_g_wave_g, G->skill, G->vr_at14_from, rest, F (OFS_RETURN)));
		// VR_AT_Check(fabs(rest - VR_ARENA_RestTime()) < AR_T14_EPS, sprintf("skill %g: the rest is %g s", skill, VR_ARENA_RestTime()));
		F (OFS_RETURN) = qbi::fabs (rest - qc::VR_ARENA_RestTime ());
		t0 = F (OFS_RETURN) < G->VR_MELEE_FREE_GRIP_;
		F (OFS_RETURN) = qc::VR_ARENA_RestTime ();
		bi::sprintf (qstr::skill_g_the_rest_is_g, G->skill, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_at14_state = 2;
		G->vr_at14_state = 2.0f;
		// return;
		return;
	}
	// if(vr_at14_state == 2) // (the countdown: until the next wave begins)
	if (G->vr_at14_state == 2.0f)
	{
		// if(ar_wave != vr_at14_from + 1) { return; }
		if (G->ar_wave != (G->vr_at14_from + 1.0f))
		{
			return;
		}
		// float cd = ar_wave_at - vr_at14_count_at;
		cd = G->ar_wave_at - G->vr_at14_count_at;
		// dprint(sprintf("arena: t14 skill %g wave %g countdown %g s, %g lines\n", skill, ar_wave, cd, ar_count_said));
		bi::dprint (bi::sprintf (qstr::arena_t14_skill_g_wave_g_2, G->skill, G->ar_wave, cd, G->ar_count_said));
		// VR_AT_Check(fabs(cd - 5) < AR_T14_EPS, sprintf("skill %g: the countdown is 5 s", skill));
		t0 = qbi::fabs (cd - 5.0f) < G->VR_MELEE_FREE_GRIP_;
		bi::sprintf (qstr::skill_g_the_countdown_is_5, G->skill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(ar_count_said == 5, sprintf("skill %g: the countdown said 5 lines", skill));
		t0 = G->ar_count_said == 5.0f;
		bi::sprintf (qstr::skill_g_the_countdown_said_5, G->skill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// dprint(sprintf("arena: t14 skill %g countdown sounds %g\n", skill, ar_count_sounds - vr_at14_sounds));
		bi::dprint (
		    bi::sprintf (qstr::arena_t14_skill_g_countdown_sounds, G->skill, G->ar_count_sounds - G->vr_at14_sounds));
		// VR_AT_Check(ar_count_sounds - vr_at14_sounds == 6, sprintf("skill %g: the countdown beeped 6 times", skill));
		t0 = (G->ar_count_sounds - G->vr_at14_sounds) == 6.0f;
		bi::sprintf (qstr::skill_g_the_countdown_beeped_6, G->skill);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(skill >= 2) { VR_AT_End(); return; }
		if (G->skill >= 2.0f)
		{
			qc::VR_AT_End ();
			return;
		}
		// VR_AT_SetSkill(2);
		qc::VR_AT_SetSkill (2.0f);
		// vr_at14_from = ar_wave;
		G->vr_at14_from = G->ar_wave;
		// vr_at14_state = 0;
		G->vr_at14_state = 0.0f;
		// return;
		return;
	}
	// }
}

// vr_arena_test.qc:2956
void VR_AT15_Picks (float xSeed, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Picks);
	float t1 = F (77508); // (read before written on a path: the VM's slot)
	float i, j, t0;
	int p;
	glm::vec3 f;
	// cvar_set("vr_arena_seed", ftos(xSeed));
	bi::cvar_set (qstr::vr_arena_seed, Str (QI (bi::ftos (xSeed).bits ())));
	// VR_ARENA_ScatterBegin(4);
	qc::VR_ARENA_ScatterBegin (4.0f);
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// for(i = 0; i < AR_T15_PICKS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 6.0f))
			break;
		// vector f = VR_ARENA_ScatterPlace();
		f = qc::VR_ARENA_ScatterPlace ();
		// VR_AT_Check(ar_place_ok, sprintf("seed %g: pick %g found a place", xSeed, i));
		bi::sprintf (qstr::seed_g_pick_g_found_a, xSeed, i);
		qc::VR_AT_Check (G->ar_place_ok, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(!p || vlen(f + '0 0 24' - p.origin) >= AR_SCATTER_NEAR, sprintf("seed %g: pick %g off the player", xSeed, i));
		t0 = QCPP_ENOT (p);
		if (!QI (t0))
		{
			t1 = qbi::vlen ((f + glm::vec3 (0.0f, 0.0f, 24.0f)) - E (p)->origin) >= G->QVR_VRBITS0_MAINHAND_RELOADING_;
		}
		t0 = t0 || t1;
		bi::sprintf (qstr::seed_g_pick_g_off_the, xSeed, i);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_at15_pick[xRow * AR_T15_PICKS + i] = f;
		qc::ArraySet_vr_at15_pick ((((xRow * 6.0f) + i) * 3.0f) / 3.0f, f);
		// for(j = 0; j < i; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < i))
				break;
			// VR_AT_Check(vlen(vr_at15_pick[xRow * AR_T15_PICKS + j] - f) >= AR_SCATTER_GAP,
			F (OFS_RETURN) = qbi::vlen (
			    (qc::ArrayGet_vr_at15_pick ((((xRow * 6.0f) + j) * 3.0f) / 3.0f), QV (OFS_RETURN)) - f);
			t0 = F (OFS_RETURN) >= G->ad_SPEED_ROCSTEERDIS;
			// sprintf("seed %g: picks %g and %g apart", xSeed, j, i));
			bi::sprintf (qstr::seed_g_picks_g_and_g, xSeed, j, i);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// }
			j = j + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// vr_at15_high = vr_at15_high + ar_sc_high;
	G->vr_at15_high = G->vr_at15_high + G->ar_sc_high;
	// dprint(sprintf("arena: t15 seed %g picks %s %s %s ... (%g up high)\n", xSeed, vtos(vr_at15_pick[xRow * AR_T15_PICKS]),
	bi::vtos ((qc::ArrayGet_vr_at15_pick (((xRow * 6.0f) * 3.0f) / 3.0f), QV (OFS_RETURN)));
	// vtos(vr_at15_pick[xRow * AR_T15_PICKS + 1]), vtos(vr_at15_pick[xRow * AR_T15_PICKS + 2]), ar_sc_high));
	F (OFS_PARM0) = (((xRow * 6.0f) + 1.0f) * 3.0f) / 3.0f;
	t0 = F (OFS_RETURN);
	QCPP_CALL (759017, 1, qct::ArrayGet_vr_at15_pick);
	bi::vtos (QV (OFS_RETURN));
	F (OFS_PARM0) = (((xRow * 6.0f) + 2.0f) * 3.0f) / 3.0f;
	t1 = F (OFS_RETURN);
	QCPP_CALL (759025, 1, qct::ArrayGet_vr_at15_pick);
	bi::dprint (
	    bi::sprintf (qstr::arena_t15_seed_g_picks_s, xSeed, t0, t1, bi::vtos (QV (OFS_RETURN)).bits (), G->ar_sc_high));
	// }
}

// vr_arena_test.qc:2981
float VR_AT15_OnPlace (glm::vec3 f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_OnPlace);
	float k;
	glm::vec3 d, v0;
	// for(k = 0; k < ar_nav_n; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->ar_nav_n))
			break;
		// vector d = (navplace(k) - '0 0 24') - f;
		v0 = bi::navplace (k) - glm::vec3 (0.0f, 0.0f, 24.0f);
		d = v0 - f;
		// if(fabs(d_z) < 24 && vlen(d - d_z * '0 0 1') < 40) { return TRUE; }
		if (qbi::fabs (d.z) < 24.0f && qbi::vlen (d - (d.z * glm::vec3 (0.0f, 0.0f, 1.0f))) < 40.0f)
		{
			return G->TRUE_;
		}
		// }
		k = k + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_arena_test.qc:2992
void VR_AT15_Places ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Places);
	float t4 = F (87717); // (read before written on a path: the VM's slot)
	float k, bad, top, inside, floored, covers, a, same;
	glm::vec3 v0 = QV (77522); // (read before written on a path: the VM's slot)
	glm::vec3 o, c, m, first, second;
	// float bad = 0;
	bad = 0.0f;
	// float top = 0;
	top = 0.0f;
	// for(k = 0; k < ar_nav_n; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		v0.x = k < G->ar_nav_n;
		if (!QI (v0.x))
			break;
		// vector o = navplace(k);
		o = bi::navplace (k);
		// tracebox(o, VEC_HULL_MIN, VEC_HULL_MAX, o, TRUE, world);
		bi::tracebox (o, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, o, G->TRUE_, G->world);
		// float inside = trace_startsolid;
		inside = G->trace_startsolid;
		// tracebox(o, VEC_HULL_MIN, VEC_HULL_MAX, o - '0 0 4', TRUE, world); // (his box stands on it: on a stair's edge too)
		bi::tracebox (o, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, o - glm::vec3 (0.0f, 0.0f, 4.0f), G->TRUE_, G->world);
		// float floored = trace_fraction < 1 && !trace_startsolid;
		v0.x = G->trace_fraction < 1.0f;
		t4 = !G->trace_startsolid;
		floored = v0.x && t4;
		// if(inside || !floored)
		v0.x = !floored;
		v0.x = inside || v0.x;
		if (QI (v0.x))
		{
			// if(bad < 4) { dprint(sprintf("arena: t15 bad place %s: inside %g floor %g\n", vtos(o), inside, floored)); }
			v0.x = bad < 4.0f;
			if (QI (v0.x))
			{
				bi::dprint (bi::sprintf (qstr::arena_t15_bad_place_s_inside, bi::vtos (o).bits (), inside, floored));
			}
			// bad = bad + 1;
			bad = bad + 1.0f;
			// continue;
			// if(o_z - 24 > top) { top = o_z - 24; }
		}
		else
		{
			v0.x = o.z - 24.0f;
			v0.x = v0.x > top;
			if (QI (v0.x))
			{
				top = o.z - 24.0f;
			}
			// }
		}
		k = k + 1.0f;
	}
	// ar_nav_hi_n, bad, top));
	bi::dprint (bi::sprintf (qstr::arena_t15_g_walkable_places_g, G->ar_nav_n, G->ar_nav_hi_n, bad, top));
	// VR_AT_Check(ar_nav_n >= 300, sprintf("the arena's walkable places found (%g)", ar_nav_n));
	v0.x = G->ar_nav_n >= 300.0f;
	bi::sprintf (qstr::the_arena_s_walkable_places_found, G->ar_nav_n);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(ar_nav_n < AR_NAV_MAX, "the walk ended before its cap");
	qc::VR_AT_Check (float (G->ar_nav_n < G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_), qstr::the_walk_ended_before_its_cap);
	// VR_AT_Check(bad == 0, sprintf("every walkable place has the player's room and floor under it (%g not)", bad));
	v0.x = bad == 0.0f;
	bi::sprintf (qstr::every_walkable_place_has_the_player, bad);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(ar_nav_hi_n >= 20, sprintf("the high places are walked to (%g)", ar_nav_hi_n));
	v0.x = G->ar_nav_hi_n >= 20.0f;
	bi::sprintf (qstr::the_high_places_are_walked_to, G->ar_nav_hi_n);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(top >= 250, sprintf("the tower tops and the wall walk are among them (highest %g)", top));
	v0.x = top >= 250.0f;
	bi::sprintf (qstr::the_tower_tops_and_the_wall, top);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	// float covers = 0;
	covers = 0.0f;
	// for(k = 0; k < ar_nav_n; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		v0.x = k < G->ar_nav_n;
		if (!QI (v0.x))
			break;
		// vector c = navplace(k);
		c = bi::navplace (k);
		// for(a = 0; a < 8; a++)
		a = 0.0f;
		for (;;)
		{
			frame.loop ();
			v0.x = a < 8.0f;
			if (!QI (v0.x))
				break;
			// vector m = '0 0 0';
			m = glm::vec3 (0.0f, 0.0f, 0.0f);
			// m_x = 8 * rint(512 * cos(a * 0.785398) / 8); // (45 deg)
			v0.x = 512.0f * qbi::cos (a * 0.785398006f);
			m.x = 8.0f * qbi::rint (v0.x / 8.0f);
			// m_y = 8 * rint(512 * sin(a * 0.785398) / 8);
			v0.x = 512.0f * qbi::sin (a * 0.785398006f);
			m.y = 8.0f * qbi::rint (v0.x / 8.0f);
			// if(fabs(c_x - m_x) < 48 && fabs(c_y - m_y) < 48 && c_z - 24 > 40 && c_z - 24 < 60)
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
				// if(covers < 4) { dprint(sprintf("arena: t15 a place on a cover's top %s\n", vtos(c))); }
				v0.x = covers < 4.0f;
				if (QI (v0.x))
				{
					bi::dprint (bi::sprintf (qstr::arena_t15_a_place_on_a, bi::vtos (c).bits ()));
				}
				// covers = covers + 1;
				covers = covers + 1.0f;
			}
			// }
			a = a + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// VR_AT_Check(covers == 0, sprintf("no place on top of a 48-high cover (%g)", covers));
	v0.x = covers == 0.0f;
	bi::sprintf (qstr::no_place_on_top_of_a, covers);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	// vr_at15_high = 0;
	G->vr_at15_high = 0.0f;
	// VR_AT15_Picks(3, 0);
	qc::VR_AT15_Picks (3.0f, 0.0f);
	// VR_AT15_Picks(11, 1);
	qc::VR_AT15_Picks (11.0f, 1.0f);
	// VR_AT15_Picks(29, 2);
	qc::VR_AT15_Picks (29.0f, 2.0f);
	// float same = 0;
	same = 0.0f;
	// for(k = 0; k < AR_T15_PICKS; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		v0.x = k < 6.0f;
		if (!QI (v0.x))
			break;
		// if(vlen(vr_at15_pick[k] - vr_at15_pick[AR_T15_PICKS + k]) < 1) { same = same + 1; }
		v0.x = k * 3.0f;
		qc::ArrayGet_vr_at15_pick (v0.x / 3.0f);
		v0.x = 6.0f + k;
		v0.x = v0.x * 3.0f;
		F (OFS_PARM0) = v0.x / 3.0f;
		v0.x = F (OFS_RETURN);
		QCPP_CALL (759230, 1, qct::ArrayGet_vr_at15_pick);
		v0.x = qbi::vlen (v0 - QV (OFS_RETURN)) < 1.0f;
		if (QI (v0.x))
		{
			same = same + 1.0f;
		}
		// if(vlen(vr_at15_pick[k] - vr_at15_pick[2 * AR_T15_PICKS + k]) < 1) { same = same + 1; }
		v0.x = k * 3.0f;
		qc::ArrayGet_vr_at15_pick (v0.x / 3.0f);
		v0.x = 12.0f + k;
		v0.x = v0.x * 3.0f;
		F (OFS_PARM0) = v0.x / 3.0f;
		v0.x = F (OFS_RETURN);
		QCPP_CALL (759243, 1, qct::ArrayGet_vr_at15_pick);
		v0.x = qbi::vlen (v0 - QV (OFS_RETURN)) < 1.0f;
		if (QI (v0.x))
		{
			same = same + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// VR_AT_Check(same <= 2, sprintf("the picks differ seed to seed (%g of 12 the same)", same));
	v0.x = same <= 2.0f;
	bi::sprintf (qstr::the_picks_differ_seed_to_seed, same);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(vr_at15_high > 0, sprintf("some picks land up high (%g of 18)", vr_at15_high));
	v0.x = G->vr_at15_high > 0.0f;
	bi::sprintf (qstr::some_picks_land_up_high_g, G->vr_at15_high);
	qc::VR_AT_Check (v0.x, Str (QI (F (OFS_RETURN))));
	// vector first = vr_at15_pick[0];
	first = G->vr_at15_pick[0];
	// vector second = vr_at15_pick[1];
	second = G->vr_at15_pick[1];
	// VR_AT15_Picks(3, 1);
	qc::VR_AT15_Picks (3.0f, 1.0f);
	// VR_AT_Check(vlen(vr_at15_pick[AR_T15_PICKS] - first) < 1 && vlen(vr_at15_pick[AR_T15_PICKS + 1] - second) < 1,
	v0.x = qbi::vlen (G->vr_at15_pick[6] - first) < 1.0f;
	if (QI (v0.x))
	{
		t4 = qbi::vlen (G->vr_at15_pick[7] - second) < 1.0f;
	}
	// "the same seed picks the same places");
	qc::VR_AT_Check (float (v0.x && t4), qstr::the_same_seed_picks_the_same);
	// cvar_set("vr_arena_seed", "7");
	bi::cvar_set (qstr::vr_arena_seed, qstr::n7);
	// }
}

// vr_arena_test.qc:3061
void VR_AT15_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Clear);
	float total, shards, kits, bad, inside, floored, dry, placed, t0;
	int t2 = I (87717); // (read before written on a path: the VM's slot)
	int e, line;
	glm::vec3 one, c;
	// float total = 0;
	total = 0.0f;
	// float shards = 0;
	shards = 0.0f;
	// float kits = 0;
	kits = 0.0f;
	// float bad = 0;
	bad = 0.0f;
	// vector one = '0 0 0';
	one = glm::vec3 (0.0f, 0.0f, 0.0f);
	// entity e = findflags(world, ar_drop, 3);
	e = bi::findflags (G->world, fld::ar_drop, 3.0f).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.ar_drop_wave == vr_at15_from && e.model != "")
		t0 = E (e)->ar_drop_wave == G->vr_at15_from;
		if (QI (t0))
		{
			t2 = QI (QCPP_SNE (E (e)->model, qstr::empty));
		}
		if (t0 && QF (t2))
		{
			// total = total + 1;
			total = total + 1.0f;
			// if(e.classname == "item_armor_shard") { shards = shards + 1; }
			if (QCPP_SEQ (E (e)->classname, qstr::item_armor_shard))
			{
				shards = shards + 1.0f;
			}
			// if(e.ar_drop == 1) { kits = kits + 1; }
			if (E (e)->ar_drop == 1.0f)
			{
				kits = kits + 1.0f;
			}
			// vector c = e.origin + 0.5 * (e.mins + e.maxs);
			c = E (e)->origin + (0.5f * (E (e)->mins + E (e)->maxs));
			// c_z = e.origin_z + e.mins_z;
			c.z = E (e)->origin.z + E (e)->mins.z;
			// if(total == 1) { one = c; }
			if (total == 1.0f)
			{
				one = c;
			}
			// tracebox(e.origin, e.mins, e.maxs, e.origin, TRUE, world);
			bi::tracebox (E (e)->origin, E (e)->mins, E (e)->maxs, E (e)->origin, G->TRUE_, G->world);
			// float inside = trace_startsolid;
			inside = G->trace_startsolid;
			// traceline(c + '0 0 4', c - '0 0 12', TRUE, world);
			bi::traceline (c + glm::vec3 (0.0f, 0.0f, 4.0f), c - glm::vec3 (0.0f, 0.0f, 12.0f), G->TRUE_, G->world);
			// float floored = trace_fraction < 1;
			floored = G->trace_fraction < 1.0f;
			// float dry = pointcontents(c + '0 0 8') == CONTENT_EMPTY;
			dry = bi::pointcontents (c + glm::vec3 (0.0f, 0.0f, 8.0f)) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
			// float placed = VR_AT15_OnPlace(c);
			placed = qc::VR_AT15_OnPlace (c);
			// if(inside || !floored || !dry || !placed)
			t0 = (inside || (!floored)) || (!dry);
			t2 = QI (!placed);
			if (t0 || QF (t2))
			{
				// bad = bad + 1;
				bad = bad + 1.0f;
				// vtos(c), inside, floored, dry, placed));
				bi::dprint (bi::sprintf (qstr::arena_t15_bad_supply_s_at,
				                         E (e)->classname.bits (),
				                         bi::vtos (c).bits (),
				                         inside,
				                         floored,
				                         dry,
				                         placed));
			}
			// e = findflags(e, ar_drop, 3);
		}
		e = bi::findflags (Ent (e), fld::ar_drop, 3.0f).ofs ();
	}
	// }
	// string line = VR_ARENA_SupplyLine();
	line = qc::VR_ARENA_SupplyLine ().id ();
	// vr_at15_from, total, kits, shards, ar_sc_n, ar_sc_high));
	bi::dprint (
	    bi::sprintf (qstr::arena_t15_wave_g_clear_g, G->vr_at15_from, total, kits, shards, G->ar_sc_n, G->ar_sc_high));
	// dprint(sprintf("%g bad; the line: %s\n", bad, line));
	bi::dprint (bi::sprintf (qstr::g_bad_the_line_s_nl, bad, line));
	// VR_AT_Check(shards >= 1 && shards <= 2 && shards == ar_drop_shards, sprintf("wave %g: 1 or 2 shards (%g)", vr_at15_from, shards));
	t0 = (shards >= 1.0f) && (shards <= 2.0f);
	t2 = QI (shards == G->ar_drop_shards);
	t0 = t0 && QF (t2);
	bi::sprintf (qstr::wave_g_1_or_2_shards, G->vr_at15_from, shards);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(kits == ar_drop_health && kits == VR_ARENA_MedkitCount(vr_at15_from), sprintf("wave %g: its medkits", vr_at15_from));
	t0 = kits == G->ar_drop_health;
	if (QI (t0))
	{
		t2 = QI (kits == qc::VR_ARENA_MedkitCount (G->vr_at15_from));
	}
	t0 = t0 && QF (t2);
	bi::sprintf (qstr::wave_g_its_medkits, G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(total == ar_drop_health + ar_drop_armour + ar_drop_shards, sprintf("wave %g: every supply lies there", vr_at15_from));
	t0 = total == ((G->ar_drop_health + G->ar_drop_armour) + G->ar_drop_shards);
	bi::sprintf (qstr::wave_g_every_supply_lies_there, G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(ar_sc_n == total, sprintf("wave %g: every supply on a random place", vr_at15_from));
	t0 = G->ar_sc_n == total;
	bi::sprintf (qstr::wave_g_every_supply_on_a, G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(bad == 0, sprintf("wave %g: every supply on a walkable place, on its floor, clear and dry", vr_at15_from));
	t0 = bad == 0.0f;
	bi::sprintf (qstr::wave_g_every_supply_on_a_2, G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(line != "" && (VR_ARENA_Between()), sprintf("wave %g: its supplies' line said", vr_at15_from));
	t0 = QCPP_SNE (line, qstr::empty);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	t0 = t0 && F (OFS_RETURN);
	bi::sprintf (qstr::wave_g_its_supplies_line_said, G->vr_at15_from);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(vr_at15_n > 0) { VR_AT_Check(vlen(one - vr_at15_last) > 1, "two clears' supplies land apart"); }
	if (G->vr_at15_n > 0.0f)
	{
		qc::VR_AT_Check (float (qbi::vlen (one - G->vr_at15_last) > 1.0f), qstr::two_clears_supplies_land_apart);
	}
	// vr_at15_last = one;
	G->vr_at15_last = one;
	// }
}

// vr_arena_test.qc:3108
void VR_AT15_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Begin);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 15 needs the arena (vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = G->cVR_OffHand;
		I (OFS_PARM1) = qstr::test_15_needs_the_arena_vrarena.id ();
		QCPP_CALL (759459, 2, qct::VR_AT_Check);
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
	// vr_at15_state = 0;
	G->vr_at15_state = 0.0f;
	// vr_at15_n = 0;
	G->vr_at15_n = 0.0f;
	// vr_at_until = time + 240;
	G->vr_at_until = G->time + 240.0f;
	// }
}

// vr_arena_test.qc:3116
void VR_AT15_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT15_Frame);
	float t0;
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int e;
	// if(vr_at15_state == 0) // (the walk over the map: until it is done)
	if (G->vr_at15_state == 0.0f)
	{
		// if(!VR_ARNAV_Ready()) { return; }
		t0 = qc::VR_ARNAV_Ready ();
		if (!QI (t0))
		{
			return;
		}
		// VR_AT15_Places();
		qc::VR_AT15_Places ();
		// vr_at15_from = 3;
		G->vr_at15_from = 3.0f;
		// VR_ARENA_FastForward(vr_at15_from);
		qc::VR_ARENA_FastForward (G->vr_at15_from);
		// vr_at15_state = 1;
		G->vr_at15_state = 1.0f;
		// return;
		return;
	}
	// if(vr_at15_state == 1) // (the wave cleared by the test, a foe at a time)
	if (G->vr_at15_state == 1.0f)
	{
		// if(ar_wave != vr_at15_from) { return; }
		if (G->ar_wave != G->vr_at15_from)
		{
			return;
		}
		// if(VR_ARENA_Between()) { vr_at15_state = 2; return; }
		t0 = qc::VR_ARENA_Between () != 0.0f;
		if (QI (t0))
		{
			G->vr_at15_state = 2.0f;
			return;
		}
		// if(VR_ARENA_CountAlive() > 0) { VR_AT_KillOne(ar_wave); }
		t0 = qc::VR_ARENA_CountAlive () > 0.0f;
		if (QI (t0))
		{
			qc::VR_AT_KillOne (G->ar_wave);
		}
		// return;
		return;
	}
	// if(vr_at15_state == 2) // (its supplies settled on their floors)
	if (G->vr_at15_state == 2.0f)
	{
		// entity e = findflags(world, ar_drop, 3);
		e = bi::findflags (G->world, fld::ar_drop, 3.0f).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.ar_drop_wave == vr_at15_from && e.think == PlaceItem) { return; }
			t0 = E (e)->ar_drop_wave == G->vr_at15_from;
			if (QI (t0))
			{
				t1 = QI (E (e)->think == G->PlaceItem);
			}
			if (t0 && QF (t1))
			{
				return;
			}
			// e = findflags(e, ar_drop, 3);
			e = bi::findflags (Ent (e), fld::ar_drop, 3.0f).ofs ();
		}
		// }
		// VR_AT15_Clear();
		qc::VR_AT15_Clear ();
		// vr_at15_n = vr_at15_n + 1;
		G->vr_at15_n = G->vr_at15_n + 1.0f;
		// if(vr_at15_n >= 2) { VR_AT_End(); return; }
		if (G->vr_at15_n >= 2.0f)
		{
			qc::VR_AT_End ();
			return;
		}
		// vr_at15_from = vr_at15_from + 1;
		G->vr_at15_from = G->vr_at15_from + 1.0f;
		// vr_at15_state = 1;
		G->vr_at15_state = 1.0f;
		// return;
		return;
	}
	// }
}

// vr_arena_test.qc:3162
float VR_AT16_Marks (float xMarked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT16_Marks);
	float up, marked;
	int e;
	// float up = 0;
	up = 0.0f;
	// float marked = 0;
	marked = 0.0f;
	// entity e = findflags(world, ar_slot, ar_wave);
	e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0) { up = up + 1; if(e.vr_xray) { marked = marked + 1; } }
		if (E (e)->health > 0.0f)
		{
			up = up + 1.0f;
			if (E (e)->vr_xray != 0.0f)
			{
				marked = marked + 1.0f;
			}
			// else if(e.vr_xray) { marked = marked + 100; }
		}
		else if (E (e)->vr_xray != 0.0f)
		{
			marked = marked + 100.0f;
		}
		// e = findflags(e, ar_slot, ar_wave);
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	// }
	// if(xMarked) { return marked == up && up > 0; }
	if (xMarked != 0.0f)
	{
		return (marked == up) && (up > 0.0f);
	}
	// return marked == 0;
	return marked == 0.0f;
}

// vr_arena_test.qc:3177
void VR_AT16_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT16_Begin);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 16 needs the arena (vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = G->cVR_OffHand;
		I (OFS_PARM1) = qstr::test_16_needs_the_arena_vrarena.id ();
		QCPP_CALL (759564, 2, qct::VR_AT_Check);
		qc::VR_AT_End ();
		return;
	}
	// cvar_set("vr_arena_alive_max", "8"); // (the whole wave up at once)
	bi::cvar_set (qstr::vr_arena_alive_max, qstr::n8);
	// cvar_set("vr_arena_burst", "8");
	bi::cvar_set (qstr::vr_arena_burst, qstr::n8);
	// vr_at16_from = 6;
	G->vr_at16_from = 6.0f;
	// VR_ARENA_FastForward(vr_at16_from);
	qc::VR_ARENA_FastForward (G->vr_at16_from);
	// vr_at16_state = 0;
	G->vr_at16_state = 0.0f;
	// vr_at16_at = 0;
	G->vr_at16_at = 0.0f;
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// }
}

// vr_arena_test.qc:3189
void VR_AT16_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT16_Frame);
	float alive, left, t0;
	// if(ar_wave != vr_at16_from || VR_ARENA_Between()) { return; }
	t0 = G->ar_wave != G->vr_at16_from;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	if (t0 || F (OFS_RETURN))
	{
		return;
	}
	// float alive = VR_ARENA_CountAlive();
	alive = qc::VR_ARENA_CountAlive ();
	// float left = ar_plan_left + alive;
	left = G->ar_plan_left + alive;
	// if(vr_at16_state == 0) // (down to three, a foe at a time, the director's beat between blows)
	if (G->vr_at16_state == 0.0f)
	{
		// if(time < vr_at16_at + 0.6) { return; }
		if (G->time < (G->vr_at16_at + 0.600000024f))
		{
			return;
		}
		// if(left > 3) { if(VR_AT_KillOne(ar_wave)) { vr_at16_at = time; } return; }
		if (left > 3.0f)
		{
			t0 = qc::VR_AT_KillOne (G->ar_wave) != 0.0f;
			if (QI (t0))
			{
				G->vr_at16_at = G->time;
			}
			return;
		}
		// VR_AT_Check(left == 3, sprintf("three of the wave left (%g)", left));
		t0 = left == 3.0f;
		bi::sprintf (qstr::three_of_the_wave_left_g, left);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT16_Marks(FALSE), "with three left no foe is marked");
		qc::VR_AT_Check (qc::VR_AT16_Marks (G->cVR_OffHand), qstr::with_three_left_no_foe_is);
		// VR_AT_Check(cvar_hget(cvarh_vr_arena_xray_shown) == 0, sprintf("with three left none is outlined (%g)",
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == 0.0f;
		// cvar_hget(cvarh_vr_arena_xray_shown)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
		bi::sprintf (qstr::with_three_left_none_is_outlined, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_KillOne(ar_wave);
		qc::VR_AT_KillOne (G->ar_wave);
		// vr_at16_at = time;
		G->vr_at16_at = G->time;
		// vr_at16_state = 1;
		G->vr_at16_state = 1.0f;
		// return;
		return;
	}
	// if(time < vr_at16_at + 0.6) { return; } // (a fall wakes the director at once; a frame drawn since)
	if (G->time < (G->vr_at16_at + 0.600000024f))
	{
		return;
	}
	// if(vr_at16_state == 1) // (two left: marked, and outlined beyond a short distance)
	if (G->vr_at16_state == 1.0f)
	{
		// VR_AT_Check(left == 2, sprintf("two of the wave left (%g)", left));
		t0 = left == 2.0f;
		bi::sprintf (qstr::two_of_the_wave_left_g, left);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT16_Marks(TRUE), "with two left every foe up is marked");
		qc::VR_AT_Check (qc::VR_AT16_Marks (G->TRUE_), qstr::with_two_left_every_foe_up);
		// cvar_set("vr_arena_xray_distance", "32");
		bi::cvar_set (qstr::vr_arena_xray_distance, qstr::n32);
		// vr_at16_at = time;
		G->vr_at16_at = G->time;
		// vr_at16_state = 2;
		G->vr_at16_state = 2.0f;
		// return;
		return;
	}
	// if(vr_at16_state == 2)
	if (G->vr_at16_state == 2.0f)
	{
		// VR_AT_Check(cvar_hget(cvarh_vr_arena_xray_shown) == alive, sprintf("with two left both are outlined beyond 32 (%g of %g)",
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == alive;
		// cvar_hget(cvarh_vr_arena_xray_shown), alive));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
		bi::sprintf (qstr::with_two_left_both_are_outlined, F (OFS_RETURN), alive);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// cvar_set("vr_arena_xray_distance", "5000");
		bi::cvar_set (qstr::vr_arena_xray_distance, qstr::n5000);
		// vr_at16_at = time;
		G->vr_at16_at = G->time;
		// vr_at16_state = 3;
		G->vr_at16_state = 3.0f;
		// return;
		return;
	}
	// if(vr_at16_state == 3)
	if (G->vr_at16_state == 3.0f)
	{
		// VR_AT_Check(cvar_hget(cvarh_vr_arena_xray_shown) == 0, sprintf("none is outlined nearer than 5000 (%g)",
		t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == 0.0f;
		// cvar_hget(cvarh_vr_arena_xray_shown)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
		bi::sprintf (qstr::none_is_outlined_nearer_than_5000, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// cvar_set("vr_arena_xray_distance", "32");
		bi::cvar_set (qstr::vr_arena_xray_distance, qstr::n32);
		// cvar_set("vr_arena_xray", "0");
		bi::cvar_set (qstr::vr_arena_xray, qstr::n0);
		// vr_at16_at = time;
		G->vr_at16_at = G->time;
		// vr_at16_state = 4;
		G->vr_at16_state = 4.0f;
		// return;
		return;
	}
	// VR_AT_Check(VR_AT16_Marks(FALSE), "off: no foe is marked");
	qc::VR_AT_Check (qc::VR_AT16_Marks (G->cVR_OffHand), qstr::off_no_foe_is_marked);
	// VR_AT_Check(cvar_hget(cvarh_vr_arena_xray_shown) == 0, sprintf("off: none is outlined (%g)", cvar_hget(cvarh_vr_arena_xray_shown)));
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown) == 0.0f;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_xray_shown);
	bi::sprintf (qstr::off_none_is_outlined_g, F (OFS_RETURN));
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_End();
	qc::VR_AT_End ();
	// }
}

// vr_arena_test.qc:3249
void VR_AT17_Wall (glm::vec3 c, glm::vec3 n, glm::vec3 lo, glm::vec3 hi, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT17_Wall);
	float half, b, worst, worstAt, bottom, gap, t0;
	glm::vec3 at;
	// float half = hi_x * (fabs(n_x) + fabs(n_y)); // (the box's reach towards the wall)
	t0 = qbi::fabs (n.x);
	t0 = t0 + qbi::fabs (n.y);
	half = hi.x * t0;
	// float worst = 1000;
	worst = 1000.0f;
	// float worstAt = 0;
	worstAt = 0.0f;
	// for(b = 0; b < 8; b++)
	b = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(b < 8.0f))
			break;
		// float bottom = 1;
		bottom = 1.0f;
		// if(b == 1) { bottom = 17; }      // over the skirting
		if (b == 1.0f)
		{
			bottom = 17.0f;
		}
		// if(b == 2) { bottom = 40; }
		if (b == 2.0f)
		{
			bottom = 40.0f;
		}
		// if(b == 3) { bottom = 81; }      // over the wainscot
		if (b == 3.0f)
		{
			bottom = 81.0f;
		}
		// if(b == 4) { bottom = 97; }      // over the rail (where the author stood)
		if (b == 4.0f)
		{
			bottom = 97.0f;
		}
		// if(b == 5) { bottom = 100; }     // a sconce behind it (and an ogre still under a deck)
		if (b == 5.0f)
		{
			bottom = 100.0f;
		}
		// if(b == 6) { bottom = 257; }     // on a deck's level, by an upright
		if (b == 6.0f)
		{
			bottom = 257.0f;
		}
		// if(b == 7) { bottom = 288; }     // ... over a lamp's level
		if (b == 7.0f)
		{
			bottom = 288.0f;
		}
		// vector at = c + '0 0 1' * (bottom - lo_z);
		at = c + (glm::vec3 (0.0f, 0.0f, 1.0f) * (bottom - lo.z));
		// tracebox(at + n * 128, lo, hi, at, TRUE, world);
		bi::tracebox (at + (n * 128.0f), lo, hi, at, G->TRUE_, G->world);
		// float gap = (trace_endpos - c) * n - half; // (how far out of the wall its face stopped)
		gap = qdot (G->trace_endpos - c, n) - half;
		// if(gap < worst) { worst = gap; worstAt = bottom; }
		if (gap < worst)
		{
			worst = gap;
			worstAt = bottom;
		}
		// }
		b = b + 1.0f;
	}
	// VR_AT_Check(worst >= 15.9, sprintf("%s: %s stops %g out of the wall (at %g up; want 16)", what, vtos(c), worst,
	t0 = worst >= 15.8999996f;
	bi::vtos (c);
	// worstAt));
	bi::sprintf (qstr::s_s_stops_g_out_of, what, F (OFS_RETURN), worst, worstAt);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// }
}

// vr_arena_test.qc:3274
void VR_AT17_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT17_Run);
	float i, seen, t0;
	glm::vec3 c, n;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 17 needs the arena (vrarena)"); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_17_needs_the_arena_vrarena);
		return;
	}
	// for(i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 8.0f))
			break;
		// vector c = [800, 0, 0]; // (the middle of each wall, on the floor: its inward normal points at the centre)
		c = glm::vec3 (800.0f, 0.0f, 0.0f);
		// if(i == 1) { c = [700, 700, 0]; }
		if (i == 1.0f)
		{
			c = glm::vec3 (700.0f, 700.0f, 0.0f);
		}
		// if(i == 2) { c = [0, 800, 0]; }
		if (i == 2.0f)
		{
			c = glm::vec3 (0.0f, 800.0f, 0.0f);
		}
		// if(i == 3) { c = [-700, 700, 0]; }
		if (i == 3.0f)
		{
			c = glm::vec3 (-700.0f, 700.0f, 0.0f);
		}
		// if(i == 4) { c = [-800, 0, 0]; }
		if (i == 4.0f)
		{
			c = glm::vec3 (-800.0f, 0.0f, 0.0f);
		}
		// if(i == 5) { c = [-700, -700, 0]; }
		if (i == 5.0f)
		{
			c = glm::vec3 (-700.0f, -700.0f, 0.0f);
		}
		// if(i == 6) { c = [0, -800, 0]; }
		if (i == 6.0f)
		{
			c = glm::vec3 (0.0f, -800.0f, 0.0f);
		}
		// if(i == 7) { c = [700, -700, 0]; }
		if (i == 7.0f)
		{
			c = glm::vec3 (700.0f, -700.0f, 0.0f);
		}
		// vector n = normalize('0 0 0' - c);
		n = qbi::normalize (glm::vec3 (0.0f, 0.0f, 0.0f) - c);
		// VR_AT17_Wall(c, n, VEC_HULL_MIN, VEC_HULL_MAX, "a player");
		qc::VR_AT17_Wall (c, n, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, qstr::a_player);
		// VR_AT17_Wall(c, n, VEC_HULL2_MIN, VEC_HULL2_MAX, "an ogre");
		qc::VR_AT17_Wall (c, n, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_, qstr::an_ogre);
		// traceline(c + n * 64 + '0 0 90', c + '0 0 90', TRUE, world);
		bi::traceline ((c + (n * 64.0f)) + glm::vec3 (0.0f, 0.0f, 90.0f), c + glm::vec3 (0.0f, 0.0f, 90.0f), G->TRUE_, G->world);
		// float seen = (trace_endpos - c) * n;
		seen = qdot (G->trace_endpos - c, n);
		// VR_AT_Check(fabs(seen - 8) < 0.1, sprintf("a shot meets the rail itself at %s (%g out; want 8)", vtos(c), seen));
		t0 = qbi::fabs (seen - 8.0f) < 0.100000001f;
		bi::vtos (c);
		bi::sprintf (qstr::a_shot_meets_the_rail_itself, F (OFS_RETURN), seen);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		i = i + 1.0f;
	}
	// }
}

// vr_arena_test.qc:3301
void VR_AT18_Check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT18_Check);
	float total, t0, t1, t4, t5;
	int t6 = I (87728); // (read before written on a path: the VM's slot)
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_AT_Check(p != world, "there is a player");
	qc::VR_AT_Check (float (p != G->world.ofs ()), qstr::there_is_a_player);
	// if(!p) { return; }
	if (!p)
	{
		return;
	}
	// float total = p.ammo_shells + p.ammo_nails + p.ammo_rockets + p.ammo_cells + p.ammo_lava_nails +
	t0 = E (p)->ammo_shells + E (p)->ammo_nails;
	t0 = t0 + E (p)->ammo_rockets;
	t0 = t0 + E (p)->ammo_cells;
	t0 = t0 + E (p)->ammo_lava_nails;
	// p.ammo_multi_rockets + p.ammo_plasma;
	t0 = t0 + E (p)->ammo_multi_rockets;
	total = t0 + E (p)->ammo_plasma;
	// VR_AT_Check(total == 0, sprintf("no ammunition at the start (shells %g, nails %g, rockets %g, cells %g, others %g)",
	t0 = total == 0.0f;
	// p.ammo_shells, p.ammo_nails, p.ammo_rockets, p.ammo_cells, p.ammo_lava_nails +
	// p.ammo_multi_rockets + p.ammo_plasma));
	t1 = E (p)->ammo_lava_nails + E (p)->ammo_multi_rockets;
	bi::sprintf (qstr::no_ammunition_at_the_start_shells,
	             E (p)->ammo_shells,
	             E (p)->ammo_nails,
	             E (p)->ammo_rockets,
	             E (p)->ammo_cells,
	             t1 + E (p)->ammo_plasma);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(p.currentammo == 0, "nothing in the hands' counter");
	qc::VR_AT_Check (float (E (p)->currentammo == 0.0f), qstr::nothing_in_the_hands_counter);
	// VR_AT_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_FIST && VRGetEntWeapon(p, cVR_OffHand) == WID_FIST,
	t0 = E (p)->weapon;
	t5 = (t0 + (E (p)->weapon2 * 0.0f)) == 0.0f;
	if (QI (t5))
	{
		t4 = E (p)->weapon2;
		t6 = QI (((E (p)->weapon * 0.0f) + t4) == 0.0f);
	}
	// "fists in both hands");
	qc::VR_AT_Check (float (t5 && QF (t6)), qstr::fists_in_both_hands);
	// }
}

// vr_arena_test.qc:3316
void VR_AT18_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT18_Frame);
	// if(!ar_stripped) { return; } // (the run's first frame hasn't come yet)
	if (!QI (G->ar_stripped))
	{
		return;
	}
	// VR_AT18_Check();
	qc::VR_AT18_Check ();
	// VR_AT_End();
	qc::VR_AT_End ();
	// }
}

// vr_arena_test.qc:3329
void VR_AT19_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT19_Begin);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 19 needs the arena (vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = G->cVR_OffHand;
		I (OFS_PARM1) = qstr::test_19_needs_the_arena_vrarena.id ();
		QCPP_CALL (759921, 2, qct::VR_AT_Check);
		qc::VR_AT_End ();
		return;
	}
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// vr_at_step = 0;
	G->vr_at_step = 0.0f;
	// }
}

// vr_arena_test.qc:3336
void VR_AT19_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT19_Frame);
	float t1 = F (87728); // (read before written on a path: the VM's slot)
	float t0;
	int p, e, pack, oself, oother;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(vr_at_step == 0)
	if (G->vr_at_step == 0.0f)
	{
		// if(!ar_stripped || !p) { return; }
		if ((!G->ar_stripped) || QCPP_ENOT (p))
		{
			return;
		}
		// p.flags |= FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// VR_AT18_Check();
		qc::VR_AT18_Check ();
		// vr_at_step = 1;
		G->vr_at_step = 1.0f;
		// return;
		return;
	}
	// if(ar_wave < 1) { return; }
	if (G->ar_wave < 1.0f)
	{
		return;
	}
	// if(vr_at_step == 1)
	t0 = G->vr_at_step == 1.0f;
	if (QI (t0))
	{
		// VR_AT_Check(ar_wave == 1, "wave 1 comes by itself");
		qc::VR_AT_Check (float (G->ar_wave == 1.0f), qstr::wave_1_comes_by_itself);
		// vr_at_step = 2;
		G->vr_at_step = 2.0f;
	}
	// e = findflags(world, ar_slot, ar_wave);
	e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0) { T_Damage(e, p, p, e.health + 1); }
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t0 = E (e)->health + 1.0f;
			qc::T_Damage (Ent (e), Ent (p), Ent (p), t0);
		}
		// e = findflags(e, ar_slot, ar_wave);
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	// }
	// entity pack = find(world, classname, "vr_wornpack");
	pack = bi::find (G->world, fld::classname, qstr::vr_wornpack).ofs ();
	// while(pack && !(pack.vr_wp_state == VR_WP_DEAD && pack.ammo_shells + pack.ammo_nails + pack.ammo_rockets + pack.ammo_cells > 0))
	for (;;)
	{
		frame.loop ();
		if (pack)
		{
			t0 = E (pack)->vr_wp_state == G->VR_ATT_DAGGER_;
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
		// pack = find(pack, classname, "vr_wornpack");
		pack = bi::find (Ent (pack), fld::classname, qstr::vr_wornpack).ofs ();
	}
	// }
	// if(!pack)
	if (!pack)
	{
		// pack = nextent(world);
		pack = bi::nextent (G->world).ofs ();
		// while(pack && pack.handtouch != BackpackTouch) { pack = nextent(pack); }
		for (;;)
		{
			frame.loop ();
			if (pack)
			{
				t0 = E (pack)->handtouch != G->BackpackTouch;
			}
			t0 = QF (pack) && t0;
			if (!QI (t0))
				break;
			pack = bi::nextent (Ent (pack)).ofs ();
		}
	}
	// if(!pack) { return; }
	if (!pack)
	{
		return;
	}
	// VR_AT_Check(p.ammo_shells + p.ammo_nails + p.ammo_rockets + p.ammo_cells == 0, "still none until a hand takes some");
	t0 = E (p)->ammo_shells + E (p)->ammo_nails;
	t0 = t0 + E (p)->ammo_rockets;
	qc::VR_AT_Check (float ((t0 + E (p)->ammo_cells) == 0.0f), qstr::still_none_until_a_hand_takes);
	// entity oself = self;
	oself = G->self.ofs ();
	// entity oother = other;
	oother = G->other.ofs ();
	// self = pack;
	G->self = Ent (pack);
	// other = p;
	G->other = Ent (p);
	// BackpackTouch();
	qc::BackpackTouch ();
	// self = oself;
	G->self = Ent (oself);
	// other = oother;
	G->other = Ent (oother);
	// VR_AT_Check(p.ammo_shells + p.ammo_nails + p.ammo_rockets + p.ammo_cells > 0,
	t0 = E (p)->ammo_shells + E (p)->ammo_nails;
	t0 = t0 + E (p)->ammo_rockets;
	t0 = (t0 + E (p)->ammo_cells) > 0.0f;
	// p.ammo_shells, p.ammo_nails, p.ammo_rockets, p.ammo_cells));
	bi::sprintf (qstr::wave_g_a_fallen_foe_s,
	             G->ar_wave,
	             E (p)->ammo_shells,
	             E (p)->ammo_nails,
	             E (p)->ammo_rockets,
	             E (p)->ammo_cells);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_End();
	qc::VR_AT_End ();
	// }
}

// vr_arena_test.qc:3391
void VR_AT30_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT30_Begin);
	float sk, w, i, h, t0;
	// cvar_set("vr_arena_seed", "4242");
	bi::cvar_set (qstr::vr_arena_seed, qstr::n4242);
	// for(sk = 0; sk < 4; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk < 4.0f))
			break;
		// VR_AT_SetSkill(sk);
		qc::VR_AT_SetSkill (sk);
		// for(w = 1; w <= 30; w++)
		w = 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(w <= 30.0f))
				break;
			// VR_ARENA_Plan(w);
			qc::VR_ARENA_Plan (w);
			// float h = ar_plan_n;
			h = G->ar_plan_n;
			// for(i = 0; i < ar_plan_n; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < G->ar_plan_n))
					break;
				// h = VR_ARENA_Mod(h * 31 + ar_plan_kind[i], 1000003);
				t0 = h * 31.0f;
				h = qc::VR_ARENA_Mod (t0 + (qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)), 1000003.0f);
				// h = VR_ARENA_Mod(h * 31 + ar_plan_gun[i] + 1, 1000003);
				t0 = h * 31.0f;
				t0 = t0 + (qc::ArrayGet_ar_plan_gun (i), F (OFS_RETURN));
				h = qc::VR_ARENA_Mod (t0 + 1.0f, 1000003.0f);
				// h = VR_ARENA_Mod(h * 31 + ar_plan_tier[i], 1000003);
				t0 = h * 31.0f;
				h = qc::VR_ARENA_Mod (t0 + (qc::ArrayGet_ar_plan_tier (i), F (OFS_RETURN)), 1000003.0f);
				// h = VR_ARENA_Mod(h * 31 + ar_plan_boss[i], 1000003);
				t0 = h * 31.0f;
				h = qc::VR_ARENA_Mod (t0 + (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)), 1000003.0f);
				// h = VR_ARENA_Mod(h * 31 + ar_plan_armour[i], 1000003);
				t0 = h * 31.0f;
				h = qc::VR_ARENA_Mod (t0 + (qc::ArrayGet_ar_plan_armour (i), F (OFS_RETURN)), 1000003.0f);
				// h = VR_ARENA_Mod(h * 31 + ar_plan_amask[i], 1000003);
				t0 = h * 31.0f;
				h = qc::VR_ARENA_Mod (t0 + (qc::ArrayGet_ar_plan_amask (i), F (OFS_RETURN)), 1000003.0f);
				// }
				i = i + 1.0f;
			}
			// dprint(sprintf("arenaplan skill %g wave %g foes %g hash %g\n", sk, w, ar_plan_n, h));
			bi::dprint (bi::sprintf (qstr::arenaplan_skill_g_wave_g_foes, sk, w, G->ar_plan_n, h));
			// }
			w = w + 1.0f;
		}
		// }
		sk = sk + 1.0f;
	}
	// VR_AT_SetSkill(1);
	qc::VR_AT_SetSkill (1.0f);
	// VR_ARENA_FastForward(6);
	qc::VR_ARENA_FastForward (6.0f);
	// }
}

// vr_arena_test.qc:3420
void VR_AT30_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT30_Frame);
	// if(ar_wave == 6 && ar_plan_n - ar_plan_left >= 3)
	if (G->ar_wave == 6.0f && (G->ar_plan_n - G->ar_plan_left) >= 3.0f)
	{
		// VR_AT_Check(TRUE, "wave 6's first foes in");
		qc::VR_AT_Check (G->TRUE_, qstr::wave_6_s_first_foes_in);
		// VR_AT_End();
		qc::VR_AT_End ();
	}
	// }
}

// vr_arena_test.qc:3434
void VR_AT31_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT31_Run);
	float t0;
	bool t1;
	// VR_AT_Check(ar_preset_n == 3 && vr_ar_preset_skipped == 0 && vr_ar_preset_foes == 8,
	t0 = (G->ar_preset_n == 3.0f) && (G->vr_ar_preset_skipped == 0.0f);
	t0 = t0 && (G->vr_ar_preset_foes == 8.0f);
	// sprintf("the preset's waves %g, skipped %g, foes %g", ar_preset_n, vr_ar_preset_skipped, vr_ar_preset_foes));
	bi::sprintf (qstr::the_preset_s_waves_g_skipped, G->ar_preset_n, G->vr_ar_preset_skipped, G->vr_ar_preset_foes);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_ARENA_Plan(1);
	qc::VR_ARENA_Plan (1.0f);
	// VR_AT_Check(ar_plan_n == 3 && ar_plan_kind[0] == AR_SP_GRUNT && ar_plan_kind[1] == AR_SP_GRUNT && ar_plan_kind[2] == AR_SP_ZOMBIE,
	t0 = (G->ar_plan_n == 3.0f) && (G->ar_plan_kind[0] == G->cVR_OffHand);
	t0 = t0 && (G->ar_plan_kind[1] == G->cVR_OffHand);
	t0 = t0 && (G->ar_plan_kind[2] == G->VR_ATT_DAGGER_);
	// sprintf("wave 1: two grunts and a zombie (%g foes)", ar_plan_n));
	bi::sprintf (qstr::wave_1_two_grunts_and_a, G->ar_plan_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(ar_plan_gun[0] == WID_NAILGUN && ar_plan_armour[0] == 1 && ar_plan_amask[0] == 3 && ar_plan_at[0] == 0 && ar_plan_at[2] == 1,
	t0 = (G->ar_plan_gun[0] == 6.0f) && (G->ar_plan_armour[0] == 1.0f);
	t0 = t0 && (G->ar_plan_amask[0] == 3.0f);
	t0 = t0 && (G->ar_plan_at[0] == 0.0f);
	t0 = t0 && (G->ar_plan_at[2] == 1.0f);
	// sprintf("wave 1: a grunt's nailgun %g, green %g, chest and helmet %g; the zombie's delay %g", ar_plan_gun[0], ar_plan_armour[0], ar_plan_amask[0], ar_plan_at[2]
	bi::sprintf (qstr::wave_1_a_grunt_s_nailgun, G->ar_plan_gun[0], G->ar_plan_armour[0], G->ar_plan_amask[0], G->ar_plan_at[2]);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_ARENA_Plan(2);
	qc::VR_ARENA_Plan (2.0f);
	// VR_AT_Check(ar_plan_n == 4 && ar_plan_kind[0] == AR_SP_ENFORCER && ar_plan_gun[0] == AR_FIST && ar_plan_armour[0] == 3 && ar_plan_amask[0] == 1023 &&
	t0 = (G->ar_plan_n == 4.0f) && (G->ar_plan_kind[0] == G->TRUE_);
	t0 = t0 && (G->ar_plan_gun[0] == G->MGH_HORDE_SQUAD_CAT_ERROR_);
	t0 = t0 && (G->ar_plan_armour[0] == 3.0f);
	t1 = G->ar_plan_amask[0] == 1023.0f;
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
	// VR_AT_Check(ar_plan_kind[1] == AR_SP_PGRUNT && ar_plan_kind[2] == AR_SP_PGRUNT && ar_plan_armour[1] == 0, "wave 2: two of id's grunts");
	t0 = (G->ar_plan_kind[1] == G->IID_HORN_OF_CONJURING_) && (G->ar_plan_kind[2] == G->IID_HORN_OF_CONJURING_);
	qc::VR_AT_Check (float (t0 && float (G->ar_plan_armour[1] == 0.0f)), qstr::wave_2_two_of_id_s);
	// VR_AT_Check(ar_plan_kind[3] == AR_SP_AKNIGHT && ar_plan_gun[3] == WID_AXE && ar_plan_gun2[3] == WID_AXE && ar_plan_boss[3] == 1 && ar_plan_armour[3] == 2,
	t0 = (G->ar_plan_kind[3] == G->IID_WETSUIT_) && (G->ar_plan_gun[3] == 2.0f);
	t0 = t0 && (G->ar_plan_gun2[3] == 2.0f);
	t0 = t0 && (G->ar_plan_boss[3] == 1.0f);
	t0 = t0 && (G->ar_plan_armour[3] == 2.0f);
	// sprintf("wave 2: the armed knight: axes %g %g, boss %g, yellow %g", ar_plan_gun[3], ar_plan_gun2[3], ar_plan_boss[3], ar_plan_armour[3]));
	bi::sprintf (qstr::wave_2_the_armed_knight_axes,
	             G->ar_plan_gun[3],
	             G->ar_plan_gun2[3],
	             G->ar_plan_boss[3],
	             G->ar_plan_armour[3]);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(VR_ARENA_IsBossWave(2) && !VR_ARENA_IsBossWave(1) && !VR_ARENA_IsBossWave(3) && VR_ARENA_BossName(2) == "armed_knight", "the boss waves are the ones
	t0 = qc::VR_ARENA_IsBossWave (2.0f);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_ARENA_IsBossWave (1.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_ARENA_IsBossWave (3.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (qc::VR_ARENA_BossName (2.0f), qstr::armed_knight);
	}
	qc::VR_AT_Check (float (t0 && t1), qstr::the_boss_waves_are_the_ones);
	// VR_ARENA_Plan(3);
	qc::VR_ARENA_Plan (3.0f);
	// VR_AT_Check(ar_plan_n == 1 && ar_plan_kind[0] == AR_SP_DOG, "wave 3: a dog");
	qc::VR_AT_Check (float (float (G->ar_plan_n == 1.0f) && float (G->ar_plan_kind[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)),
	                 qstr::wave_3_a_dog);
	// VR_ARENA_Plan(7);
	qc::VR_ARENA_Plan (7.0f);
	// VR_AT_Check(ar_plan_n == 1 && ar_plan_kind[0] == AR_SP_DOG, "past its end: its last wave");
	qc::VR_AT_Check (float (float (G->ar_plan_n == 1.0f) && float (G->ar_plan_kind[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)),
	                 qstr::past_its_end_its_last_wave);
	// VR_AT_Check(stof(arenawavesfield(1, -1, 1)) == 3, "wave 2's pool");
	qc::VR_AT_Check (float (bi::stof (bi::arenawavesfield (1.0f, -1.0f, 1.0f)) == 3.0f), qstr::wave_2_s_pool);
	// }
}

// vr_arena_test.qc:3466
float VR_AT32_ClassRow (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT32_ClassRow);
	float i, t0;
	// for(i = 0; i < VR_WAVE_KINDS_N; i++) { if(VR_WAVE_KINDS[i].classname == xClass) { return i; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 15.0f))
			break;
		t0 = QCPP_SEQ ((qc::ArrayGet_VR_WAVE_KINDS ((i * 4.0f) + 1.0f), I (OFS_RETURN)), xClass);
		if (QI (t0))
		{
			return i;
		}
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_arena_test.qc:3473
void VR_AT32_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT32_Begin);
	// vr_at_until = time + 400;
	G->vr_at_until = G->time + 400.0f;
	// at32_wave = 0;
	G->at32_wave = 0.0f;
	// at32_checked = 0;
	G->at32_checked = 0.0f;
	// at32_waves_done = 0;
	G->at32_waves_done = 0.0f;
	// at32_rose = 0;
	G->at32_rose = 0.0f;
	// at32_riser = world;
	G->at32_riser = G->world;
	// VR_ARENA_FastForward(1);
	qc::VR_ARENA_FastForward (1.0f);
	// }
}

// vr_arena_test.qc:3484
void VR_AT32_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT32_Frame);
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	float i, armed, ternary, ternary_77505, kills, was, tries, t0;
	int p, e, next;
	// if(ar_preset_over)
	if (G->ar_preset_over != 0.0f)
	{
		// VR_AT_Check(at32_waves_done == 3 && at32_rose == 1, sprintf("all three waves came, one riser (%g, %g); ARENA CLEARED", at32_waves_done, at32_rose));
		t0 = (G->at32_waves_done == 3.0f) && (G->at32_rose == 1.0f);
		bi::sprintf (qstr::all_three_waves_came_one_riser, G->at32_waves_done, G->at32_rose);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// if(ar_wave <= 0 || VR_ARENA_Between()) { return; }
	t0 = G->ar_wave <= 0.0f;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_Between ();
	}
	if (t0 || F (OFS_RETURN))
	{
		return;
	}
	// if(ar_wave != at32_wave)
	if (G->ar_wave != G->at32_wave)
	{
		// at32_wave = ar_wave;
		G->at32_wave = G->ar_wave;
		// at32_checked = 0;
		G->at32_checked = 0.0f;
		// for(i = 0; i < 7; i++) { at32_plan[i] = 0; at32_seen[i] = 0; }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 7.0f))
				break;
			qc::ArraySet_at32_plan (i, 0.0f);
			qc::ArraySet_at32_seen (i, 0.0f);
			i = i + 1.0f;
		}
		// for(i = 0; i < ar_plan_n; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->ar_plan_n))
				break;
			// float armed = VR_ARENA_ArmedRow(ar_plan_kind[i]) >= 0;
			armed = qc::VR_ARENA_ArmedRow ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN))) >= 0.0f;
			// at32_plan[0] += VR_AT32_ClassRow(VR_ARENA_ClassName(ar_plan_kind[i])) + 1;
			t0 = qc::VR_AT32_ClassRow (
			         Str (QI (qc::VR_ARENA_ClassName ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN))).bits ()))) +
			     1.0f;
			G->at32_plan[0] = G->at32_plan[0] + t0;
			// at32_plan[1] += armed ? ar_plan_gun[i] + 2 : 0;
			if (armed != 0.0f)
			{
				ternary = (qc::ArrayGet_ar_plan_gun (i), F (OFS_RETURN)) + 2.0f;
			}
			else
			{
				ternary = 0.0f;
			}
			G->at32_plan[1] = G->at32_plan[1] + ternary;
			// at32_plan[2] += ar_plan_gun2[i] > 0;
			t0 = (qc::ArrayGet_ar_plan_gun2 (i), F (OFS_RETURN)) > 0.0f;
			G->at32_plan[2] = G->at32_plan[2] + t0;
			// at32_plan[3] += ar_plan_armour[i];
			qc::ArrayGet_ar_plan_armour (i);
			G->at32_plan[3] = G->at32_plan[3] + F (OFS_RETURN);
			// at32_plan[4] += ar_plan_amask[i];
			qc::ArrayGet_ar_plan_amask (i);
			G->at32_plan[4] = G->at32_plan[4] + F (OFS_RETURN);
			// at32_plan[5] += ar_plan_infect[i];
			qc::ArrayGet_ar_plan_infect (i);
			G->at32_plan[5] = G->at32_plan[5] + F (OFS_RETURN);
			// at32_plan[6] += ar_plan_boss[i] > 0;
			t0 = (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)) > 0.0f;
			G->at32_plan[6] = G->at32_plan[6] + t0;
			// }
			i = i + 1.0f;
		}
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity e = findflags(world, ar_slot, ar_wave);
	e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, ar_slot, ar_wave);
		next = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
		// if(e.ar_slot == ar_wave && e.health > 0 && e.takedamage)
		t0 = E (e)->ar_slot == G->ar_wave && E (e)->health > 0.0f;
		t1 = E (e)->takedamage;
		if (t0 && t1)
		{
			// if(e == at32_riser)
			if (e == G->at32_riser.ofs ())
			{
				// at32_riser = world;
				G->at32_riser = G->world;
				// T_Damage(e, p, p, 100000);
				qc::T_Damage (Ent (e), Ent (p), Ent (p), 100000.0f);
				// VR_AT_Check(e.ar_slot == -ar_wave, "the riser's fall is the kill");
				t1 = 0.0f - G->ar_wave;
				qc::VR_AT_Check (float (E (e)->ar_slot == t1), qstr::the_riser_s_fall_is_the);
				// else
				// at32_seen[0] += VR_AT32_ClassRow(e.classname) + 1;
			}
			else
			{
				t0 = qc::VR_AT32_ClassRow (E (e)->classname) + 1.0f;
				G->at32_seen[0] = G->at32_seen[0] + t0;
				// at32_seen[1] += e.vr_ag ? e.vr_ag_code + 2 : 0;
				if (E (e)->vr_ag != 0.0f)
				{
					ternary_77505 = E (e)->vr_ag_code + 2.0f;
				}
				else
				{
					ternary_77505 = 0.0f;
				}
				G->at32_seen[1] = G->at32_seen[1] + ternary_77505;
				// at32_seen[2] += e.vr_ag_prop2 != world;
				G->at32_seen[2] = G->at32_seen[2] + (E (e)->vr_ag_prop2 != G->world);
				// at32_seen[3] += e.vr_ar_type;
				G->at32_seen[3] = G->at32_seen[3] + E (e)->vr_ar_type;
				// at32_seen[4] += e.vr_ar_mask;
				G->at32_seen[4] = G->at32_seen[4] + E (e)->vr_ar_mask;
				// at32_seen[5] += e.vr_mg3_infected;
				G->at32_seen[5] = G->at32_seen[5] + E (e)->vr_mg3_infected;
				// at32_seen[6] += e.ar_tier >= AR_BOSS_MARK;
				G->at32_seen[6] = G->at32_seen[6] + (E (e)->ar_tier >= G->FL_CLIENT_);
				// if(e.classname == "monster_zombie")
				if (QCPP_SEQ (E (e)->classname, qstr::monster_zombie))
				{
					// VR_AT_Check(time >= ar_wave_at + 1, sprintf("a delayed entry waits: in at %g s", time - ar_wave_at));
					t0 = G->time >= (G->ar_wave_at + 1.0f);
					t1 = G->time - G->ar_wave_at;
					bi::sprintf (qstr::a_delayed_entry_waits_in_at, t1);
					qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				// float kills = ar_wave_kills;
				kills = G->ar_wave_kills;
				// float was = e.vr_mg3_infected;
				was = E (e)->vr_mg3_infected;
				// for(tries = 0; tries < 6 && e.health > 0 && e.vr_mg3_infected == was; tries++) { T_Damage(e, p, p, 100000); }
				tries = 0.0f;
				for (;;)
				{
					frame.loop ();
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
				// if(was)
				if (was != 0.0f)
				{
					// at32_rose = at32_rose + 1;
					G->at32_rose = G->at32_rose + 1.0f;
					// at32_riser = e;
					G->at32_riser = Ent (e);
					// VR_AT_Check(e.health > 0 && e.classname == "monster_shambler" && e.ar_slot == ar_wave && ar_wave_kills == kills && !e.vr_ag,
					t0 = E (e)->health > 0.0f;
					if (QI (t0))
					{
						t1 = QCPP_SEQ (E (e)->classname, qstr::monster_shambler);
					}
					t0 = (t0 && t1) && E (e)->ar_slot == G->ar_wave;
					t1 = G->ar_wave_kills == kills;
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = !E (e)->vr_ag;
					}
					t0 = t0 && t1;
					// sprintf("the infected enforcer rose a shambler, the same foe, no kill yet (%s health %g slot %g kills %g)", e.classname, e.health, e.ar_slot, ar_wave_kills));
					bi::sprintf (qstr::the_infected_enforcer_rose_a_shambler,
					             E (e)->classname.bits (),
					             E (e)->health,
					             E (e)->ar_slot,
					             G->ar_wave_kills);
					qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
					// VR_AT_Check(VR_ARENA_CountAlive() >= 1, "the wave waits for the riser");
					qc::VR_AT_Check (float (qc::VR_ARENA_CountAlive () >= 1.0f), qstr::the_wave_waits_for_the_riser);
					// else
					// for(tries = 0; tries < 6 && e.health > 0; tries++) { T_Damage(e, p, p, 100000); }
				}
				else
				{
					tries = 0.0f;
					for (;;)
					{
						frame.loop ();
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
					// e = next;
				}
			}
		}
		e = next;
	}
	// }
	// if(!at32_checked && ar_plan_left == 0 && VR_ARENA_CountAlive() == 0 && ar_wave_kills == ar_plan_n)
	t1 = G->ar_plan_left == 0.0f;
	t0 = (!G->at32_checked) && t1;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_CountAlive () == 0.0f;
	}
	t0 = t0 && t1;
	if (t0 && (G->ar_wave_kills == G->ar_plan_n))
	{
		// at32_checked = 1;
		G->at32_checked = 1.0f;
		// at32_waves_done = at32_waves_done + 1;
		G->at32_waves_done = G->at32_waves_done + 1.0f;
		// for(i = 0; i < 7; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 7.0f))
				break;
			// VR_AT_Check(at32_plan[i] == at32_seen[i], sprintf("wave %g came as written: field %g: %g, written %g", ar_wave, i, at32_seen[i], at32_plan[i]));
			qc::ArrayGet_at32_plan (i);
			t0 = F (OFS_RETURN);
			t0 = t0 == (qc::ArrayGet_at32_seen (i), F (OFS_RETURN));
			qc::ArrayGet_at32_seen (i);
			t1 = F (OFS_RETURN);
			qc::ArrayGet_at32_plan (i);
			bi::sprintf (qstr::wave_g_came_as_written_field, G->ar_wave, i, t1, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// }
			i = i + 1.0f;
		}
		// VR_AT_Check(ar_wave_kills == ar_plan_n, sprintf("wave %g: %g kills, %g foes", ar_wave, ar_wave_kills, ar_plan_n));
		t0 = G->ar_wave_kills == G->ar_plan_n;
		bi::sprintf (qstr::wave_g_g_kills_g_foes, G->ar_wave, G->ar_wave_kills, G->ar_plan_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	// }
}

// vr_arena_test.qc:3570
void VR_AT33_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT33_Run);
	float t0;
	// VR_AT_Check(ar_preset_n == 1 && vr_ar_preset_skipped == 6 && vr_ar_preset_foes == 1,
	t0 = (G->ar_preset_n == 1.0f) && (G->vr_ar_preset_skipped == 6.0f);
	t0 = t0 && (G->vr_ar_preset_foes == 1.0f);
	// sprintf("the bad preset still plays: waves %g, skipped %g, foes %g", ar_preset_n, vr_ar_preset_skipped, vr_ar_preset_foes));
	bi::sprintf (qstr::the_bad_preset_still_plays_waves, G->ar_preset_n, G->vr_ar_preset_skipped, G->vr_ar_preset_foes);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_ARENA_Plan(1);
	qc::VR_ARENA_Plan (1.0f);
	// VR_AT_Check(ar_plan_n == 1 && ar_plan_kind[0] == AR_SP_DOG, sprintf("only what it can make: a dog (%g foes)", ar_plan_n));
	t0 = (G->ar_plan_n == 1.0f) && (G->ar_plan_kind[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	bi::sprintf (qstr::only_what_it_can_make_a, G->ar_plan_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// }
}

// vr_arena_test.qc:3578
void VR_AT34_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT34_Run);
	float t0;
	// VR_AT_Check(!isarenamap(mapname) && ar_mgr != world, sprintf("%s runs the arena: its name is assigned", mapname));
	t0 = !bi::isarenamap (G->mapname);
	t0 = t0 && (G->ar_mgr != G->world);
	bi::sprintf (qstr::s_runs_the_arena_its_name, G->mapname);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(ar_preset_n == 1, sprintf("its preset loaded (%g waves)", ar_preset_n));
	t0 = G->ar_preset_n == 1.0f;
	bi::sprintf (qstr::its_preset_loaded_g_waves, G->ar_preset_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_ARENA_Plan(1);
	qc::VR_ARENA_Plan (1.0f);
	// VR_AT_Check(ar_plan_n == 3 && ar_plan_kind[2] == AR_SP_ZOMBIE, "its first wave as written");
	qc::VR_AT_Check (float (float (G->ar_plan_n == 3.0f) && float (G->ar_plan_kind[2] == G->VR_ATT_DAGGER_)),
	                 qstr::its_first_wave_as_written);
	// }
}

// vr_arena_test.qc:3602
Ent VR_AT35_Block (glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Block);
	int b;
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// b.classname = "vr_at35_block";
	Ent (b).set (&qfields::classname, qstr::vr_at35_block);
	// b.solid = SOLID_BBOX;
	Ent (b).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// b.movetype = MOVETYPE_NONE;
	Ent (b).set (&qfields::movetype, 0.0f);
	// setorigin(b, '0 0 0');
	bi::setorigin (Ent (b), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setsize(b, xLo, xHi);
	bi::setsize (Ent (b), xLo, xHi);
	// return b;
	return Ent (b);
}

// vr_arena_test.qc:3613
void VR_AT35_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Spawn);
	float ternary;
	int p, oself;
	glm::vec3 v0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// makevectors([0, p.v_angle_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// at35_m = self;
	G->at35_m = G->self;
	// setorigin(self, p.origin + v_forward * 200 + '0 0 8');
	bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
	// self.angles = [0, p.v_angle_y + 180, 0];
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->v_angle.y + 180.0f);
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
	// self.vr_mg3_infected = at35_row;
	game::self ().set (&qfields::vr_mg3_infected, G->at35_row);
	// VR_Infect_Precache(at35_row);
	qc::VR_Infect_Precache (G->at35_row);
	// if(at35_kind == VR_AM_GRUNT) { monster_vr_grunt(); }
	if (G->at35_kind == G->cVR_OffHand)
	{
		qc::monster_vr_grunt ();
		// else if(at35_kind == VR_AM_ENFORCER) { monster_vr_enforcer(); }
	}
	else if (G->at35_kind == G->TRUE_)
	{
		qc::monster_vr_enforcer ();
		// else if(at35_kind == VR_AM_KNIGHT) { monster_vr_knight(); }
	}
	else if (G->at35_kind == G->VR_ATT_DAGGER_)
	{
		qc::monster_vr_knight ();
		// else { monster_vr_hknight(); }
	}
	else
	{
		qc::monster_vr_hknight ();
		// self = oself;
	}
	G->self = Ent (oself);
	// at35_state = 1;
	G->at35_state = 1.0f;
	// }
}

// vr_arena_test.qc:3633
void VR_AT35_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Next);
	// if(at35_m) { remove(at35_m); }
	if (G->at35_m)
	{
		bi::remove (G->at35_m);
	}
	// if(at35_b1) { remove(at35_b1); }
	if (G->at35_b1)
	{
		bi::remove (G->at35_b1);
	}
	// if(at35_b2) { remove(at35_b2); }
	if (G->at35_b2)
	{
		bi::remove (G->at35_b2);
	}
	// at35_m = world;
	G->at35_m = G->world;
	// at35_b1 = world;
	G->at35_b1 = G->world;
	// at35_b2 = world;
	G->at35_b2 = G->world;
	// at35_room = at35_room + 1;
	G->at35_room = G->at35_room + 1.0f;
	// if(at35_room > 2) { at35_room = 0; at35_row = at35_row + 1; }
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
	// at35_state = 0;
	G->at35_state = 0.0f;
	// }
}

// vr_arena_test.qc:3647
void VR_AT35_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Begin);
	// vr_at_until = time + 600;
	G->vr_at_until = G->time + 600.0f;
	// ar_mgr.think = SUB_Null; // (no waves)
	G->ar_mgr.set (&qfields::think, G->SUB_Null);
	// ar_mgr.nextthink = 0;
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	// at35_kind = 0;
	G->at35_kind = 0.0f;
	// at35_row = 1;
	G->at35_row = 1.0f;
	// at35_room = 0;
	G->at35_room = 0.0f;
	// at35_state = 0;
	G->at35_state = 0.0f;
	// at35_m = world;
	G->at35_m = G->world;
	// }
}

// vr_arena_test.qc:3659
void VR_AT35_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT35_Frame);
	float t1 = F (87728); // (read before written on a path: the VM's slot)
	float tries, t0;
	int m, what, p, ternary, want;
	glm::vec3 o;
	// if(at35_kind >= VR_AM_COUNT)
	if (G->at35_kind >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// if(at35_state == 0) { VR_AT35_Spawn(); return; }
	if (G->at35_state == 0.0f)
	{
		qc::VR_AT35_Spawn ();
		return;
	}
	// entity m = at35_m;
	m = G->at35_m.ofs ();
	// string what = sprintf("armed kind %g row %s room %g", at35_kind, VR_INFECT_ROWS[at35_row].name, at35_room);
	qc::ArrayGet_VR_INFECT_ROWS (G->at35_row * 6.0f);
	what = bi::sprintf (qstr::armed_kind_g_row_s_room, G->at35_kind, F (OFS_RETURN), G->at35_room).id ();
	// if(at35_state == 1)
	if (G->at35_state == 1.0f)
	{
		// if(!m.takedamage) { return; } // (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		// VR_AgArmor_Give(m, 1, 1023); // (after its own start's roll for the skill)
		qc::VR_AgArmor_Give (Ent (m), 1.0f, 1023.0f);
		// vector o = m.origin;
		o = E (m)->origin;
		// if(at35_room == 1)
		if (G->at35_room == 1.0f)
		{
			// at35_b1 = VR_AT35_Block(o + '20 -400 -60', o + '400 400 300');
			G->at35_b1 = qc::VR_AT35_Block (o + glm::vec3 (20.0f, -400.0f, -60.0f), o + glm::vec3 (400.0f, 400.0f, 300.0f));
			// at35_b2 = VR_AT35_Block(o + '-400 -400 -60', o + '-20 400 300');
			G->at35_b2 = qc::VR_AT35_Block (o + glm::vec3 (-400.0f, -400.0f, -60.0f),
			                                o + glm::vec3 (-20.0f, 400.0f, 300.0f));
			// else if(at35_room == 2)
		}
		else if (G->at35_room == 2.0f)
		{
			// at35_b1 = VR_AT35_Block(o + '-140 -140 -60', o + '140 140 300');
			G->at35_b1 = qc::VR_AT35_Block (o + glm::vec3 (-140.0f, -140.0f, -60.0f),
			                                o + glm::vec3 (140.0f, 140.0f, 300.0f));
		}
		// at35_kills = killed_monsters;
		G->at35_kills = G->killed_monsters;
		// at35_drops = vr_mg3_infected_drops;
		G->at35_drops = G->vr_mg3_infected_drops;
		// entity p = VR_Player();
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// VR_AT_Check(m.vr_ag != 0 && m.vr_ar_type == 1, sprintf("%s: armed and armoured (armed %g, type %g)", what, m.vr_ag, m.vr_ar_type));
		t0 = E (m)->vr_ag != 0.0f;
		if (QI (t0))
		{
			t1 = E (m)->vr_ar_type == 1.0f;
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::s_armed_and_armoured_armed_g, what, E (m)->vr_ag, E (m)->vr_ar_type);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// T_Damage(m, p, p, 100000);
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 100000.0f);
		// for(tries = 0; tries < 6 && m.vr_mg3_infected; tries++) { T_Damage(m, p, p, 100000); }
		tries = 0.0f;
		for (;;)
		{
			frame.loop ();
			t1 = E (m)->vr_mg3_infected;
			if (!((tries < 6.0f) && t1))
				break;
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 100000.0f);
			tries = tries + 1.0f;
		}
		// VR_AT_Check(vr_mg3_infected_drops == at35_drops + 1 && m.vr_ag == 0 && m.vr_ag_prop == world && m.vr_hum_look == 0,
		t0 = G->vr_mg3_infected_drops == (G->at35_drops + 1.0f);
		if (QI (t0))
		{
			t1 = E (m)->vr_ag == 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (m)->vr_ag_prop == G->world;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (m)->vr_hum_look == 0.0f;
		}
		t0 = t0 && t1;
		// sprintf("%s: his weapon fell, the armed layer gone (look %g)", what, m.vr_hum_look));
		bi::sprintf (qstr::s_his_weapon_fell_the_armed, what, E (m)->vr_hum_look);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(m.vr_ar_type == 0 && m.vr_ar_mask == 0, sprintf("%s: his plates shed", what));
		t0 = E (m)->vr_ar_type == 0.0f;
		if (QI (t0))
		{
			t1 = E (m)->vr_ar_mask == 0.0f;
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::s_his_plates_shed, what);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(at35_room == 2)
		if (G->at35_room == 2.0f)
		{
			// VR_AT_Check(m.health <= 0 && killed_monsters == at35_kills + 1, sprintf("%s: no room: he doesn't rise, counted (health %g, kills +%g)", what, m.health, killed_m
			t0 = E (m)->health <= 0.0f;
			if (QI (t0))
			{
				t1 = G->killed_monsters == (G->at35_kills + 1.0f);
			}
			t0 = t0 && t1;
			bi::sprintf (qstr::s_no_room_he_doesn_t, what, E (m)->health, G->killed_monsters - G->at35_kills);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// at35_m = m.classname == "" ? world : world; // (his body's the game's now: gibbed, it goes on its own)
			if (QCPP_SEQ (E (m)->classname, qstr::empty))
			{
				ternary = G->world.ofs ();
			}
			else
			{
				ternary = G->world.ofs ();
			}
			G->at35_m = Ent (ternary);
			// VR_AT35_Next();
			qc::VR_AT35_Next ();
			// return;
			return;
		}
		// string want = VR_INFECT_ROWS[at35_row].classname;
		want = (qc::ArrayGet_VR_INFECT_ROWS ((G->at35_row * 6.0f) + 1.0f), I (OFS_RETURN));
		// if(at35_room == 1 && (want == "monster_ogre" || want == "monster_shambler" || want == "monster_shalrath")) { want = "monster_zombie"; }
		t0 = G->at35_room == 1.0f;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (want, qstr::monster_ogre) || QCPP_SEQ (want, qstr::monster_shambler);
			t1 = t1 || QCPP_SEQ (want, qstr::monster_shalrath);
		}
		if (t0 && t1)
		{
			want = qstr::monster_zombie.id ();
		}
		// VR_AT_Check(m.classname == want && m.health > 0 && killed_monsters == at35_kills, sprintf("%s: rose as %s (%s, health %g, kills +%g)", what, want, m.classname,
		t0 = QCPP_SEQ (E (m)->classname, want);
		if (QI (t0))
		{
			t1 = E (m)->health > 0.0f;
		}
		t0 = t0 && t1;
		t0 = t0 && (G->killed_monsters == G->at35_kills);
		bi::sprintf (qstr::s_rose_as_s_s_health,
		             what,
		             want,
		             E (m)->classname.bits (),
		             E (m)->health,
		             G->killed_monsters - G->at35_kills);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// at35_state = 2;
		G->at35_state = 2.0f;
		// at35_at = time + 0.2;
		G->at35_at = G->time + 0.200000003f;
		// return;
		return;
	}
	// if(time < at35_at) { return; }
	if (G->time < G->at35_at)
	{
		return;
	}
	// VR_AT_Check(m.classname != "" && m.health > 0 && (m.solid == SOLID_SLIDEBOX || m.vr_knockdown) && m.takedamage && m.nextthink > time - 0.2, sprintf("%s: up and
	t0 = QCPP_SNE (E (m)->classname, qstr::empty);
	if (QI (t0))
	{
		t1 = E (m)->health > 0.0f;
	}
	t0 = (t0 && t1) && ((E (m)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || E (m)->vr_knockdown);
	t1 = E (m)->takedamage;
	t0 = (t0 && t1) && E (m)->nextthink > (G->time - 0.200000003f);
	bi::sprintf (qstr::s_up_and_running_a_moment,
	             what,
	             E (m)->classname.bits (),
	             E (m)->health,
	             E (m)->solid,
	             E (m)->takedamage,
	             E (m)->frame);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT35_Next();
	qc::VR_AT35_Next ();
	// }
}

// vr_arena_test.qc:3746
float VR_AT36_Kind (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Kind);
	// if(xKind == 0) { return AR_SP_GRUNT; }
	if (xKind == 0.0f)
	{
		return 0.0f;
	}
	// if(xKind == 1) { return AR_SP_KNIGHT; }
	if (xKind == 1.0f)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(xKind == 2) { return AR_SP_OGRE; }
	if (xKind == 2.0f)
	{
		return G->AID_LAVA_NAILS_;
	}
	// return AR_SP_DOG;
	return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_arena_test.qc:3755
glm::vec3 VR_AT36_Floor (float xSlot)
{
	const FnFrame frame (fnum::VR_AT36_Floor);
	float k, ternary_77507;
	glm::vec3 v, ternary, v0;
	// vector v = xSlot < 4 ? '600 200 0' : '230 230 0';
	if (xSlot < 4.0f)
	{
		ternary = glm::vec3 (600.0f, 200.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3 (230.0f, 230.0f, 0.0f);
	}
	v = ternary;
	// float k = xSlot < 4 ? xSlot : xSlot - 4;
	if (xSlot < 4.0f)
	{
		ternary_77507 = xSlot;
	}
	else
	{
		ternary_77507 = xSlot - 4.0f;
	}
	k = ternary_77507;
	// if(k == 1) { v = [0 - v_y, v_x, 0]; }
	if (k == 1.0f)
	{
		v0.x = 0.0f - v.y;
		v0.y = v.x;
		v0.z = 0.0f;
		v = v0;
		// return v;
		return v;
	}
	// else if(k == 2) { v = [0 - v_x, 0 - v_y, 0]; }
	if (k == 2.0f)
	{
		v0.x = 0.0f - v.x;
		v0.y = 0.0f - v.y;
		v0.z = 0.0f;
		v = v0;
		// return v;
		return v;
	}
	// else if(k == 3) { v = [v_y, 0 - v_x, 0]; }
	if (k == 3.0f)
	{
		v0.x = v.y;
		v0.y = 0.0f - v.x;
		v0.z = 0.0f;
		v = v0;
	}
	// return v;
	return v;
}

// vr_arena_test.qc:3765
Str VR_AT36_Where (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Where);
	float ax, ay, along, across, t0;
	// float ax = fabs(xAt_x);
	ax = qbi::fabs (xAt.x);
	// float ay = fabs(xAt_y);
	ay = qbi::fabs (xAt.y);
	// float along = max(ax, ay);
	along = qbi::max_ (ax, ay);
	// float across = min(ax, ay);
	across = qbi::min_ (ax, ay);
	// if(xAt_z > 116) { return "top"; }
	if (xAt.z > 116.0f)
	{
		return qstr::top;
	}
	// if(xAt_z > 32) { return "stair"; }
	if (xAt.z > 32.0f)
	{
		return qstr::stair;
	}
	// if(along < 440 && along > 200 && across < 90) { return "stair foot"; }
	t0 = (along < 440.0f) && (along > 200.0f);
	if (t0 && (across < 90.0f))
	{
		return qstr::stair_foot;
	}
	// if(ax + ay < 458 || along < 280) { return "dais side"; }
	if (((ax + ay) < 458.0f) || (along < 280.0f))
	{
		return qstr::dais_side;
	}
	// return "floor";
	return qstr::floor;
}

// vr_arena_test.qc:3778
void VR_AT36_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Begin);
	float i;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 36 needs the arena on (map vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_36_needs_the_arena_on);
		qc::VR_AT_End ();
		return;
	}
	// vr_at_until = time + 2 * AT36_KINDS * AT36_SLOTS * (AT36_CAP + 1) + 60;
	G->vr_at_until = (G->time + 1664.0f) + 60.0f;
	// ar_mgr.think = SUB_Null; // (no waves)
	G->ar_mgr.set (&qfields::think, G->SUB_Null);
	// ar_mgr.nextthink = 0;
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	// at36_kind = 0;
	G->at36_kind = 0.0f;
	// at36_dir = 0;
	G->at36_dir = 0.0f;
	// at36_slot = 0;
	G->at36_slot = 0.0f;
	// at36_state = 0;
	G->at36_state = 0.0f;
	// at36_m = world;
	G->at36_m = G->world;
	// for(i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 8.0f))
			break;
		// at36_sum_level[i] = 0;
		qc::ArraySet_at36_sum_level (i, 0.0f);
		// at36_sum_arrive[i] = 0;
		qc::ArraySet_at36_sum_arrive (i, 0.0f);
		// at36_sum_stall[i] = 0;
		qc::ArraySet_at36_sum_stall (i, 0.0f);
		// at36_capped[i] = 0;
		qc::ArraySet_at36_capped (i, 0.0f);
		// at36_nolevel[i] = 0;
		qc::ArraySet_at36_nolevel (i, 0.0f);
		// }
		i = i + 1.0f;
	}
	// }
}

// vr_arena_test.qc:3800
void VR_AT36_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Spawn);
	float kind, t1;
	int p, oself;
	glm::vec3 floorAt, at, v0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// vector floorAt = VR_AT36_Floor(at36_slot);
	floorAt = qc::VR_AT36_Floor (G->at36_slot);
	// if(at36_dir == 0)
	if (G->at36_dir == 0.0f)
	{
		// setorigin(p, '0 0 137');
		bi::setorigin (Ent (p), glm::vec3 (0.0f, 0.0f, 137.0f));
		// at = floorAt + '0 0 25';
		at = floorAt + glm::vec3 (0.0f, 0.0f, 25.0f);
		// else
		// setorigin(p, floorAt + '0 0 25');
	}
	else
	{
		bi::setorigin (Ent (p), floorAt + glm::vec3 (0.0f, 0.0f, 25.0f));
		// at = normalize(floorAt) * -130;
		at = qbi::normalize (floorAt) * -130.0f;
		// at_z = 121;
		at.z = 121.0f;
		// p.velocity = '0 0 0';
	}
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// p.flags = p.flags | FL_GODMODE; // (as test 41)
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// float kind = VR_AT36_Kind(at36_kind);
	kind = qc::VR_AT36_Kind (G->at36_kind);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// at36_m = self;
	G->at36_m = G->self;
	// self.classname = VR_ARENA_ClassName(kind);
	I (OFS_RETURN) = qc::VR_ARENA_ClassName (kind).id ();
	game::self ().set (&qfields::classname, game::Str (I (OFS_RETURN)));
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles = [0, vectoyaw(p.origin - at), 0];
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (E (p)->origin - at);
	game::self ().set (&qfields::angles, v0);
	// if(VR_ARENA_ArmsHumanoid(kind)) { self.weapon = AR_FIST; self.weapon2 = 0; }
	t1 = qc::VR_ARENA_ArmsHumanoid (kind) != 0.0f;
	if (QI (t1))
	{
		game::self ().set (&qfields::weapon, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		game::self ().set (&qfields::weapon2, 0.0f);
	}
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// vr_agr_hold = vr_agr_hold + 1;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// VR_ARENA_CallSpawn(kind);
	qc::VR_ARENA_CallSpawn (kind);
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// self = oself;
	G->self = Ent (oself);
	// at36_state = 1;
	G->at36_state = 1.0f;
	// }
}

// vr_arena_test.qc:3835
void VR_AT36_Close (float xArrived)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Close);
	float idx, took, ternary, lev, ternary_77505, t0;
	int m, ternary_77506, ternary_77507, ternary_77508;
	// entity m = at36_m;
	m = G->at36_m.ofs ();
	// float idx = at36_kind * 2 + at36_dir;
	idx = (G->at36_kind * 2.0f) + G->at36_dir;
	// float took = xArrived ? time - at36_t0 : AT36_CAP;
	if (xArrived != 0.0f)
	{
		ternary = G->time - G->at36_t0;
	}
	else
	{
		ternary = G->IID_ROCKETS_;
	}
	took = ternary;
	// float lev = at36_level >= 0 ? at36_level : AT36_CAP;
	if (G->at36_level >= 0.0f)
	{
		ternary_77505 = G->at36_level;
	}
	else
	{
		ternary_77505 = G->IID_ROCKETS_;
	}
	lev = ternary_77505;
	// at36_sum_level[idx] = at36_sum_level[idx] + lev;
	t0 = (qc::ArrayGet_at36_sum_level (idx), F (OFS_RETURN)) + lev;
	qc::ArraySet_at36_sum_level (idx, t0);
	// at36_sum_arrive[idx] = at36_sum_arrive[idx] + took;
	t0 = (qc::ArrayGet_at36_sum_arrive (idx), F (OFS_RETURN)) + took;
	qc::ArraySet_at36_sum_arrive (idx, t0);
	// at36_sum_stall[idx] = at36_sum_stall[idx] + at36_stall;
	qc::ArrayGet_at36_sum_stall (idx);
	qc::ArraySet_at36_sum_stall (idx, F (OFS_RETURN) + G->at36_stall);
	// if(!xArrived) { at36_capped[idx] = at36_capped[idx] + 1; }
	if (!QI (xArrived))
	{
		t0 = (qc::ArrayGet_at36_capped (idx), F (OFS_RETURN)) + 1.0f;
		qc::ArraySet_at36_capped (idx, t0);
	}
	// if(at36_level < 0) { at36_nolevel[idx] = at36_nolevel[idx] + 1; }
	if (G->at36_level < 0.0f)
	{
		t0 = (qc::ArrayGet_at36_nolevel (idx), F (OFS_RETURN)) + 1.0f;
		qc::ArraySet_at36_nolevel (idx, t0);
	}
	// dprint(sprintf("arenapath: %s %s slot %g size %g: level %.1f there %.1f%s", m.classname, at36_dir ? "down" : "up", at36_slot,
	if (G->at36_dir != 0.0f)
	{
		ternary_77506 = qstr::down.id ();
	}
	else
	{
		ternary_77506 = qstr::up.id ();
		// m.maxs_x, lev, took, xArrived ? "" : " CAPPED"));
	}
	if (xArrived != 0.0f)
	{
		ternary_77507 = qstr::empty.id ();
	}
	else
	{
		ternary_77507 = qstr::capped.id ();
	}
	bi::dprint (bi::sprintf (qstr::arenapath_s_s_slot_g_size,
	                         E (m)->classname.bits (),
	                         ternary_77506,
	                         G->at36_slot,
	                         E (m)->maxs.x,
	                         lev,
	                         took,
	                         ternary_77507));
	// at36_stall > 0 ? VR_AT36_Where(at36_stallat) : "-", m.origin));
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
	// remove(m);
	bi::remove (Ent (m));
	// at36_m = world;
	G->at36_m = G->world;
	// at36_state = 0;
	G->at36_state = 0.0f;
	// at36_slot = at36_slot + 1;
	G->at36_slot = G->at36_slot + 1.0f;
	// if(at36_slot >= AT36_SLOTS)
	if (G->at36_slot >= G->FL_CLIENT_)
	{
		// at36_slot = 0;
		G->at36_slot = 0.0f;
		// at36_dir = at36_dir + 1;
		G->at36_dir = G->at36_dir + 1.0f;
		// if(at36_dir >= 2)
		if (G->at36_dir >= 2.0f)
		{
			// at36_dir = 0;
			G->at36_dir = 0.0f;
			// at36_kind = at36_kind + 1;
			G->at36_kind = G->at36_kind + 1.0f;
		}
		// }
	}
}

// vr_arena_test.qc:3866
void VR_AT36_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT36_Frame);
	float i, n, onLevel, t0, t1, t2;
	int name, way, ternary, m, p;
	glm::vec3 d, moved;
	// if(at36_kind >= AT36_KINDS)
	if (G->at36_kind >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// float n = AT36_SLOTS;
		n = G->FL_CLIENT_;
		// for(i = 0; i < 8; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 8.0f))
				break;
			// string name = VR_ARENA_ClassName(VR_AT36_Kind(floor(i / 2)));
			name = qc::VR_ARENA_ClassName (qc::VR_AT36_Kind (qbi::floor (i / 2.0f))).id ();
			// string way = (i & 1) ? "down" : "up";
			if ((float)((int)i & (int)1.0f) != 0.0f)
			{
				ternary = qstr::down.id ();
			}
			else
			{
				ternary = qstr::up.id ();
			}
			way = ternary;
			// at36_sum_level[i] / n, at36_sum_arrive[i] / n, at36_sum_stall[i] / n, at36_capped[i], n));
			t0 = (qc::ArrayGet_at36_sum_level (i), F (OFS_RETURN)) / n;
			t1 = (qc::ArrayGet_at36_sum_arrive (i), F (OFS_RETURN)) / n;
			t2 = (qc::ArrayGet_at36_sum_stall (i), F (OFS_RETURN)) / n;
			qc::ArrayGet_at36_capped (i);
			bi::dprint (bi::sprintf (qstr::arenapath_sum_s_s_level_1f, name, way, t0, t1, t2, F (OFS_RETURN), n));
			// VR_AT_Check(at36_nolevel[i] == 0, sprintf("%s %s: all reached his level inside %g s (%g did not)", name, way, AT36_CAP, at36_nolevel[i]));
			t0 = (qc::ArrayGet_at36_nolevel (i), F (OFS_RETURN)) == 0.0f;
			qc::ArrayGet_at36_nolevel (i);
			bi::sprintf (qstr::s_s_all_reached_his_level, name, way, G->IID_ROCKETS_, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_AT_Check(at36_capped[i] == 0, sprintf("%s %s: all got to him inside %g s (%g did not)", name, way, AT36_CAP, at36_capped[i]));
			t0 = (qc::ArrayGet_at36_capped (i), F (OFS_RETURN)) == 0.0f;
			qc::ArrayGet_at36_capped (i);
			bi::sprintf (qstr::s_s_all_got_to_him, name, way, G->IID_ROCKETS_, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// }
			i = i + 1.0f;
		}
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// if(at36_state == 0)
	if (G->at36_state == 0.0f)
	{
		// if(VR_Player() == world) { return; } // (the player not in yet: the map's first frames)
		if (bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ())
		{
			return;
		}
		// VR_AT36_Spawn();
		qc::VR_AT36_Spawn ();
		// return;
		return;
	}
	// entity m = at36_m;
	m = G->at36_m.ofs ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(at36_state == 1)
	if (G->at36_state == 1.0f)
	{
		// if(!m.takedamage) { return; } // (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		// m.enemy = p;
		Ent (m).set (&qfields::enemy, Ent (p));
		// m.think = FoundTarget;
		Ent (m).set (&qfields::think, G->FoundTarget);
		// m.nextthink = time + 0.05;
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		// at36_t0 = time;
		G->at36_t0 = G->time;
		// at36_level = -1;
		G->at36_level = -1.0f;
		// at36_stall = 0;
		G->at36_stall = 0.0f;
		// at36_stallat = '0 0 0';
		G->at36_stallat = glm::vec3 (0.0f, 0.0f, 0.0f);
		// at36_sample = time + 0.5;
		G->at36_sample = G->time + 0.5f;
		// at36_was = m.origin;
		G->at36_was = E (m)->origin;
		// at36_state = 2;
		G->at36_state = 2.0f;
		// return;
		return;
	}
	// float onLevel = fabs((m.origin_z + m.mins_z) - (p.origin_z + p.mins_z)) <= AT36_LEVEL;
	t0 = E (m)->origin.z + E (m)->mins.z;
	onLevel = qbi::fabs (t0 - (E (p)->origin.z + E (p)->mins.z)) <= G->VR_MELEE_JUMP_;
	// if(onLevel && at36_level < 0) { at36_level = time - at36_t0; }
	if (onLevel && (G->at36_level < 0.0f))
	{
		G->at36_level = G->time - G->at36_t0;
	}
	// vector d = m.origin - p.origin;
	d = E (m)->origin - E (p)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// if(onLevel && vlen(d) < AT36_REACH) { VR_AT36_Close(TRUE); return; }
	t0 = onLevel != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::vlen (d) < G->TOOCLOSE_CHARMER_DISTANCE_;
	}
	if (onLevel && t0)
	{
		qc::VR_AT36_Close (G->TRUE_);
		return;
	}
	// if(time - at36_t0 >= AT36_CAP) { VR_AT36_Close(FALSE); return; }
	if ((G->time - G->at36_t0) >= G->IID_ROCKETS_)
	{
		qc::VR_AT36_Close (G->cVR_OffHand);
		return;
	}
	// if(time >= at36_sample)
	if (G->time >= G->at36_sample)
	{
		// vector moved = m.origin - at36_was;
		moved = E (m)->origin - G->at36_was;
		// moved_z = 0;
		moved.z = 0.0f;
		// if(vlen(moved) < 8)
		t0 = qbi::vlen (moved) < 8.0f;
		if (QI (t0))
		{
			// at36_stall = at36_stall + 0.5;
			G->at36_stall = G->at36_stall + 0.5f;
			// at36_stallat = m.origin;
			G->at36_stallat = E (m)->origin;
		}
		// at36_was = m.origin;
		G->at36_was = E (m)->origin;
		// at36_sample = time + 0.5;
		G->at36_sample = G->time + 0.5f;
	}
	// }
}

// vr_arena_test.qc:3959
float VR_AT41_Kind (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Kind);
	// if(xKind == 0) { return AR_SP_GRUNT; }
	if (xKind == 0.0f)
	{
		return 0.0f;
	}
	// if(xKind == 1) { return AR_SP_ENFORCER; }
	if (xKind == 1.0f)
	{
		return G->TRUE_;
	}
	// if(xKind == 2) { return AR_SP_KNIGHT; }
	if (xKind == 2.0f)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(xKind == 3) { return AR_SP_OGRE; }
	if (xKind == 3.0f)
	{
		return G->AID_LAVA_NAILS_;
	}
	// return AR_SP_DOG;
	return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_arena_test.qc:3969
glm::vec3 VR_AT41_Turn (glm::vec3 xAt, float xTower)
{
	QCPP_ENTERF (21498);
	float k, t0, t1, t2, t3;
	// float k = xTower - 4 * floor(xTower / 4);
	t0 = 4.0f * qbi::floor (xTower / 4.0f);
	k = xTower - t0;
	// if(k == 1) { return [0 - xAt_y, xAt_x, xAt_z]; }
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
	// if(k == 2) { return [0 - xAt_x, 0 - xAt_y, xAt_z]; }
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
	// if(k == 3) { return [xAt_y, 0 - xAt_x, xAt_z]; }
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
	// return xAt;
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
	float mask, t1;
	bool t0;
	// float mask = cvar_hget(cvarh_vr_nav_test_kinds);
	mask = qbi::cvar_hget (G->cvarh_vr_nav_test_kinds);
	// while(mask > 0 && at41_kind < AT41_KINDS && !(mask & pow(2, at41_kind))) { at41_kind = at41_kind + 1; }
	for (;;)
	{
		frame.loop ();
		t1 = G->at41_kind < G->AID_LAVA_NAILS_;
		t0 = (mask > 0.0f) && t1;
		if (t0)
		{
			t1 = (float)((int)mask & (int)bi::pow (2.0f, G->at41_kind));
			t1 = !t1;
		}
		if (!(t0 && t1))
			break;
		G->at41_kind = G->at41_kind + 1.0f;
	}
	// return at41_kind;
	return G->at41_kind;
}

// vr_arena_test.qc:3990
void VR_AT41_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Begin);
	float i;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 41 needs the arena on (map vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_41_needs_the_arena_on);
		qc::VR_AT_End ();
		return;
	}
	// vr_at_until = time + AT41_KINDS * AT41_DIRS * AT41_TOWERS * (AT41_CAP + 1) + 60;
	G->vr_at_until = (G->time + 2460.0f) + 60.0f;
	// ar_mgr.think = SUB_Null; // (no waves)
	G->ar_mgr.set (&qfields::think, G->SUB_Null);
	// ar_mgr.nextthink = 0;
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	// at41_kind = 0;
	G->at41_kind = 0.0f;
	// VR_AT41_SkipKinds();
	qc::VR_AT41_SkipKinds ();
	// at41_dir = 0;
	G->at41_dir = 0.0f;
	// at41_tower = 0;
	G->at41_tower = 0.0f;
	// at41_state = 0;
	G->at41_state = 0.0f;
	// at41_m = world;
	G->at41_m = G->world;
	// for(i = 0; i < 15; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 15.0f))
			break;
		// at41_sum_level[i] = 0;
		qc::ArraySet_at41_sum_level (i, 0.0f);
		// at41_sum_arrive[i] = 0;
		qc::ArraySet_at41_sum_arrive (i, 0.0f);
		// at41_sum_stall[i] = 0;
		qc::ArraySet_at41_sum_stall (i, 0.0f);
		// at41_capped[i] = 0;
		qc::ArraySet_at41_capped (i, 0.0f);
		// }
		i = i + 1.0f;
	}
	// }
}

// vr_arena_test.qc:4012
void VR_AT41_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Spawn);
	float kind;
	int p, oself;
	glm::vec3 at, v0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(at41_dir == 0) { setorigin(p, VR_AT41_Top(at41_tower)); at = VR_AT41_Floor(at41_tower); }
	if (G->at41_dir == 0.0f)
	{
		bi::setorigin (Ent (p), qc::VR_AT41_Top (G->at41_tower));
		at = qc::VR_AT41_Floor (G->at41_tower);
		// else if(at41_dir == 1) { setorigin(p, VR_AT41_Floor(at41_tower)); at = VR_AT41_Top(at41_tower); }
	}
	else if (G->at41_dir == 1.0f)
	{
		bi::setorigin (Ent (p), qc::VR_AT41_Floor (G->at41_tower));
		at = qc::VR_AT41_Top (G->at41_tower);
		// else { setorigin(p, VR_AT41_Top(at41_tower + 1)); at = VR_AT41_Top(at41_tower); }
	}
	else
	{
		bi::setorigin (Ent (p), qc::VR_AT41_Top (G->at41_tower + 1.0f));
		at = qc::VR_AT41_Top (G->at41_tower);
		// p.velocity = '0 0 0';
	}
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// p.flags = p.flags | FL_GODMODE; // (a `god` typed with the map's load can come before the player: shot dead, the test stood)
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// float kind = VR_AT41_Kind(at41_kind);
	kind = qc::VR_AT41_Kind (G->at41_kind);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// at41_m = self;
	G->at41_m = G->self;
	// self.classname = VR_ARENA_ClassName(kind);
	I (OFS_RETURN) = qc::VR_ARENA_ClassName (kind).id ();
	game::self ().set (&qfields::classname, game::Str (I (OFS_RETURN)));
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles = [0, vectoyaw(p.origin - at), 0];
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (E (p)->origin - at);
	game::self ().set (&qfields::angles, v0);
	// if(kind == AR_SP_GRUNT) { self.weapon = WID_SHOTGUN; self.weapon2 = 0; }
	if (kind == G->cVR_OffHand)
	{
		game::self ().set (&qfields::weapon, 4.0f);
		game::self ().set (&qfields::weapon2, 0.0f);
		// else if(kind == AR_SP_ENFORCER) { self.weapon = WID_ENFRIFLE; self.weapon2 = 0; }
	}
	else if (kind == G->TRUE_)
	{
		game::self ().set (&qfields::weapon, 16.0f);
		game::self ().set (&qfields::weapon2, 0.0f);
	}
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// vr_agr_hold = vr_agr_hold + 1;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// VR_ARENA_CallSpawn(kind);
	qc::VR_ARENA_CallSpawn (kind);
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// self = oself;
	G->self = Ent (oself);
	// at41_state = 1;
	G->at41_state = 1.0f;
	// }
}

// vr_arena_test.qc:4039
void VR_AT41_Close (float xArrived)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Close);
	float idx, took, ternary, lev, ternary_77505, t0;
	int m, way, ternary_77507, ternary_77508, ternary_77509;
	// entity m = at41_m;
	m = G->at41_m.ofs ();
	// float idx = at41_kind * 3 + at41_dir;
	idx = (G->at41_kind * 3.0f) + G->at41_dir;
	// float took = xArrived ? time - at41_t0 : AT41_CAP;
	if (xArrived != 0.0f)
	{
		ternary = G->time - G->at41_t0;
	}
	else
	{
		ternary = G->IID_ANTIGRAV_;
	}
	took = ternary;
	// float lev = at41_level >= 0 ? at41_level : AT41_CAP;
	if (G->at41_level >= 0.0f)
	{
		ternary_77505 = G->at41_level;
	}
	else
	{
		ternary_77505 = G->IID_ANTIGRAV_;
	}
	lev = ternary_77505;
	// at41_sum_level[idx] = at41_sum_level[idx] + lev;
	t0 = (qc::ArrayGet_at41_sum_level (idx), F (OFS_RETURN)) + lev;
	qc::ArraySet_at41_sum_level (idx, t0);
	// at41_sum_arrive[idx] = at41_sum_arrive[idx] + took;
	t0 = (qc::ArrayGet_at41_sum_arrive (idx), F (OFS_RETURN)) + took;
	qc::ArraySet_at41_sum_arrive (idx, t0);
	// at41_sum_stall[idx] = at41_sum_stall[idx] + at41_stall;
	qc::ArrayGet_at41_sum_stall (idx);
	qc::ArraySet_at41_sum_stall (idx, F (OFS_RETURN) + G->at41_stall);
	// if(!xArrived) { at41_capped[idx] = at41_capped[idx] + 1; }
	if (!QI (xArrived))
	{
		t0 = (qc::ArrayGet_at41_capped (idx), F (OFS_RETURN)) + 1.0f;
		qc::ArraySet_at41_capped (idx, t0);
	}
	// string way = at41_dir == 0 ? "up" : (at41_dir == 1 ? "down" : "across");
	if (G->at41_dir == 0.0f)
	{
		ternary_77507 = qstr::up.id ();
	}
	else
	{
		if (G->at41_dir == 1.0f)
		{
			ternary_77508 = qstr::down.id ();
		}
		else
		{
			ternary_77508 = qstr::across.id ();
		}
		ternary_77507 = ternary_77508;
	}
	way = ternary_77507;
	// took, xArrived ? "" : " CAPPED"));
	if (xArrived != 0.0f)
	{
		ternary_77509 = qstr::empty.id ();
	}
	else
	{
		ternary_77509 = qstr::capped.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::towerpath_s_s_tower_g_size, E (m)->classname.bits (), way, G->at41_tower, E (m)->maxs.x, lev, took, ternary_77509));
	// dprint(sprintf(" stall %.1f last at %v ended %v\n", at41_stall, at41_stallat, m.origin));
	bi::dprint (bi::sprintf (qstr::stall_1f_last_at_v_ended, G->at41_stall, G->at41_stallat, E (m)->origin));
	// remove(m);
	bi::remove (Ent (m));
	// at41_m = world;
	G->at41_m = G->world;
	// at41_state = 0;
	G->at41_state = 0.0f;
	// at41_tower = at41_tower + 1;
	G->at41_tower = G->at41_tower + 1.0f;
	// if(at41_tower >= AT41_TOWERS)
	if (G->at41_tower >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// at41_tower = 0;
		G->at41_tower = 0.0f;
		// at41_dir = at41_dir + 1;
		G->at41_dir = G->at41_dir + 1.0f;
		// if(at41_dir >= AT41_DIRS)
		if (G->at41_dir >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// at41_dir = 0;
			G->at41_dir = 0.0f;
			// at41_kind = at41_kind + 1;
			G->at41_kind = G->at41_kind + 1.0f;
			// VR_AT41_SkipKinds();
			qc::VR_AT41_SkipKinds ();
		}
		// }
	}
}

// vr_arena_test.qc:4070
void VR_AT41_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT41_Frame);
	float i, n, capped, dir, onLevel, reach, ternary_77514, t0, t1, t2;
	int name, way, ternary, ternary_77506, m, p;
	glm::vec3 d, moved;
	// if(at41_kind >= AT41_KINDS)
	if (G->at41_kind >= G->AID_LAVA_NAILS_)
	{
		// float n = AT41_TOWERS;
		n = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// float capped = 0;
		capped = 0.0f;
		// for(i = 0; i < 15; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 15.0f))
				break;
			// string name = VR_ARENA_ClassName(VR_AT41_Kind(floor(i / 3)));
			name = qc::VR_ARENA_ClassName (qc::VR_AT41_Kind (qbi::floor (i / 3.0f))).id ();
			// float dir = i - 3 * floor(i / 3);
			t0 = 3.0f * qbi::floor (i / 3.0f);
			dir = i - t0;
			// string way = dir == 0 ? "up" : (dir == 1 ? "down" : "across");
			if (dir == 0.0f)
			{
				ternary = qstr::up.id ();
			}
			else
			{
				if (dir == 1.0f)
				{
					ternary_77506 = qstr::down.id ();
				}
				else
				{
					ternary_77506 = qstr::across.id ();
				}
				ternary = ternary_77506;
			}
			way = ternary;
			// capped = capped + at41_capped[i];
			capped = capped + (qc::ArrayGet_at41_capped (i), F (OFS_RETURN));
			// at41_sum_level[i] / n, at41_sum_arrive[i] / n, at41_sum_stall[i] / n, at41_capped[i], n));
			t0 = (qc::ArrayGet_at41_sum_level (i), F (OFS_RETURN)) / n;
			t1 = (qc::ArrayGet_at41_sum_arrive (i), F (OFS_RETURN)) / n;
			t2 = (qc::ArrayGet_at41_sum_stall (i), F (OFS_RETURN)) / n;
			qc::ArrayGet_at41_capped (i);
			bi::dprint (bi::sprintf (qstr::towerpath_sum_s_s_level_1f, name, way, t0, t1, t2, F (OFS_RETURN), n));
			// VR_AT_Check(at41_capped[i] == 0, sprintf("%s %s: all got to him inside %g s (%g did not)", name, way, AT41_CAP, at41_capped[i]));
			t0 = (qc::ArrayGet_at41_capped (i), F (OFS_RETURN)) == 0.0f;
			qc::ArrayGet_at41_capped (i);
			bi::sprintf (qstr::s_s_all_got_to_him, name, way, G->IID_ANTIGRAV_, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// }
			i = i + 1.0f;
		}
		// dprint(sprintf("towerpath: capped %g of %g\n", capped, AT41_KINDS * AT41_DIRS * AT41_TOWERS));
		bi::dprint (bi::sprintf (qstr::towerpath_capped_g_of_g_nl, capped, 60.0f));
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// if(at41_state == 0)
	if (G->at41_state == 0.0f)
	{
		// if(VR_Player() == world) { return; } // (the player not in yet: the map's first frames)
		if (bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ())
		{
			return;
		}
		// VR_AT41_Spawn();
		qc::VR_AT41_Spawn ();
		// return;
		return;
	}
	// entity m = at41_m;
	m = G->at41_m.ofs ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(at41_state == 1)
	if (G->at41_state == 1.0f)
	{
		// if(!m.takedamage) { return; } // (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		// m.enemy = p;
		Ent (m).set (&qfields::enemy, Ent (p));
		// m.think = FoundTarget;
		Ent (m).set (&qfields::think, G->FoundTarget);
		// m.nextthink = time + 0.05;
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		// at41_t0 = time;
		G->at41_t0 = G->time;
		// at41_level = -1;
		G->at41_level = -1.0f;
		// at41_stall = 0;
		G->at41_stall = 0.0f;
		// at41_stallat = '0 0 0';
		G->at41_stallat = glm::vec3 (0.0f, 0.0f, 0.0f);
		// at41_sample = time + 0.5;
		G->at41_sample = G->time + 0.5f;
		// at41_was = m.origin;
		G->at41_was = E (m)->origin;
		// at41_state = 2;
		G->at41_state = 2.0f;
		// return;
		return;
	}
	// float onLevel = fabs((m.origin_z + m.mins_z) - (p.origin_z + p.mins_z)) <= AT41_LEVEL;
	t0 = E (m)->origin.z + E (m)->mins.z;
	onLevel = qbi::fabs (t0 - (E (p)->origin.z + E (p)->mins.z)) <= G->VR_MELEE_JUMP_;
	// if(onLevel && at41_level < 0) { at41_level = time - at41_t0; }
	if (onLevel && (G->at41_level < 0.0f))
	{
		G->at41_level = G->time - G->at41_t0;
	}
	// vector d = m.origin - p.origin;
	d = E (m)->origin - E (p)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// float reach = (m.vr_ag && VR_WP_CarriesRanged(m)) ? 400 : 120;
	t0 = E (m)->vr_ag;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_WP_CarriesRanged (Ent (m));
	}
	if (t0 && F (OFS_RETURN))
	{
		ternary_77514 = 400.0f;
	}
	else
	{
		ternary_77514 = 120.0f;
	}
	reach = ternary_77514;
	// if(onLevel && vlen(d) < reach) { VR_AT41_Close(TRUE); return; }
	t0 = onLevel != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::vlen (d) < reach;
	}
	if (onLevel && t0)
	{
		qc::VR_AT41_Close (G->TRUE_);
		return;
	}
	// if(time - at41_t0 >= AT41_CAP) { VR_AT41_Close(FALSE); return; }
	if ((G->time - G->at41_t0) >= G->IID_ANTIGRAV_)
	{
		qc::VR_AT41_Close (G->cVR_OffHand);
		return;
	}
	// if(time >= at41_sample)
	if (G->time >= G->at41_sample)
	{
		// vector moved = m.origin - at41_was;
		moved = E (m)->origin - G->at41_was;
		// moved_z = 0;
		moved.z = 0.0f;
		// if(vlen(moved) < 8)
		t0 = qbi::vlen (moved) < 8.0f;
		if (QI (t0))
		{
			// at41_stall = at41_stall + 0.5;
			G->at41_stall = G->at41_stall + 0.5f;
			// at41_stallat = m.origin;
			G->at41_stallat = E (m)->origin;
		}
		// at41_was = m.origin;
		G->at41_was = E (m)->origin;
		// at41_sample = time + 0.5;
		G->at41_sample = G->time + 0.5f;
	}
	// }
}

// vr_arena_test.qc:4165
void VR_AT43_Crate (glm::vec3 xAt, float xLarge, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Crate);
	float ternary;
	int oself;
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// self.spawnflags = xLarge ? 1 : 0;
	if (xLarge != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	game::self ().set (&qfields::spawnflags, ternary);
	// setorigin(self, xAt);
	bi::setorigin (G->self, xAt);
	// vr_crate();
	qc::vr_crate ();
	// if(self.classname == "vr_crate" && xUp > 0) { setorigin(self, self.origin + [0, 0, xUp + 0.1]); }
	if (QCPP_SEQ (E (G->self)->classname, qstr::vr_crate) && (xUp > 0.0f))
	{
		bi::setorigin (G->self, E (G->self)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (xUp + 0.100000001f)));
	}
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_arena_test.qc:4177
void VR_AT43_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Clear);
	int e, n;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity n = nextent(e);
		n = bi::nextent (Ent (e)).ofs ();
		// if(e.classname == "vr_crate") { remove(e); }
		if (QCPP_SEQ (E (e)->classname, qstr::vr_crate))
		{
			bi::remove (Ent (e));
		}
		// e = n;
		e = n;
	}
	// }
	// };
}

// vr_arena_test.qc:4189
void VR_AT43_Pile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Pile);
	float i;
	glm::vec3 v0;
	// for(i = 0; i < 4; i++) { VR_AT43_Crate([212, -60 + 40 * i, 100], TRUE, 0); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 4.0f))
			break;
		v0.x = 212.0f;
		v0.y = -60.0f + (40.0f * i);
		v0.z = 100.0f;
		qc::VR_AT43_Crate (v0, G->TRUE_, 0.0f);
		i = i + 1.0f;
	}
	// for(i = 0; i < 3; i++) { VR_AT43_Crate([212, -40 + 40 * i, 100], TRUE, 48); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		v0.x = 212.0f;
		v0.y = -40.0f + (40.0f * i);
		v0.z = 100.0f;
		qc::VR_AT43_Crate (v0, G->TRUE_, 48.0f);
		i = i + 1.0f;
	}
	// };
}

// vr_arena_test.qc:4196
void VR_AT43_Props ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Props);
	float i, j;
	int oself;
	glm::vec3 v0;
	// if(at43_phase == 0)
	if (G->at43_phase == 0.0f)
	{
		// VR_AT43_Clear(); // (the arena's own crates: vr_crates' layout)
		qc::VR_AT43_Clear ();
		// else if(at43_phase == 1)
	}
	else if (G->at43_phase == 1.0f)
	{
		// VR_AT43_Pile();
		qc::VR_AT43_Pile ();
		// else if(at43_phase >= 2 && at43_phase <= 4)
	}
	else if ((G->at43_phase >= 2.0f) && (G->at43_phase <= 4.0f))
	{
		// VR_AT43_Clear();
		qc::VR_AT43_Clear ();
		// if(at43_phase == 4)
		if (G->at43_phase == 4.0f)
		{
			// entity oself = self;
			oself = G->self.ofs ();
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// setorigin(self, AT43_BARREL);
			bi::setorigin (G->self, G->AT43_BARREL_);
			// vr_barrel();
			qc::vr_barrel (game::self ());
			// self = oself;
			G->self = Ent (oself);
		}
		// else if(at43_phase == 5)
	}
	else if (G->at43_phase == 5.0f)
	{
		// VR_AT43_Clear();
		qc::VR_AT43_Clear ();
		// at43_batches0 = navobstacles(2);
		G->at43_batches0 = bi::navobstacles (2.0f);
		// for(i = 0; i < 5; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 5.0f))
				break;
			// for(j = 0; j < 12; j++) { VR_AT43_Crate([-740 + 48 * i, -264 + 48 * j, 20], FALSE, 0); }
			j = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(j < 12.0f))
					break;
				v0.x = -740.0f + (48.0f * i);
				v0.y = -264.0f + (48.0f * j);
				v0.z = 20.0f;
				qc::VR_AT43_Crate (v0, G->cVR_OffHand, 0.0f);
				j = j + 1.0f;
			}
			// }
			i = i + 1.0f;
		}
	}
	// at43_wait0 = time;
	G->at43_wait0 = G->time;
	// at43_state = 1;
	G->at43_state = 1.0f;
	// };
}

// vr_arena_test.qc:4234
float VR_AT43_Marks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Marks);
	// if(at43_phase == 1) { return 7; }
	if (G->at43_phase == 1.0f)
	{
		return 7.0f;
	}
	// if(at43_phase == 4) { return 1; }
	if (G->at43_phase == 4.0f)
	{
		return 1.0f;
	}
	// if(at43_phase == 5) { return 60; }
	if (G->at43_phase == 5.0f)
	{
		return 60.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_arena_test.qc:4242
void VR_AT43_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Spawn);
	int p, oself;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// setorigin(p, '0 0 137');
	bi::setorigin (Ent (p), glm::vec3 (0.0f, 0.0f, 137.0f));
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// p.flags = p.flags | FL_GODMODE; // (as test 41)
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// at43_m = self;
	G->at43_m = G->self;
	// self.classname = VR_ARENA_ClassName(AR_SP_KNIGHT);
	I (OFS_RETURN) = qc::VR_ARENA_ClassName (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_).id ();
	game::self ().set (&qfields::classname, game::Str (I (OFS_RETURN)));
	// setorigin(self, AT43_KNIGHT);
	bi::setorigin (G->self, G->AT43_KNIGHT_);
	// self.angles = [0, 180, 0];
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 180.0f, 0.0f));
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// vr_agr_hold = vr_agr_hold + 1;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// VR_ARENA_CallSpawn(AR_SP_KNIGHT);
	qc::VR_ARENA_CallSpawn (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// self = oself;
	G->self = Ent (oself);
	// at43_state = 2;
	G->at43_state = 2.0f;
	// };
}

// vr_arena_test.qc:4263
void VR_AT43_Close (float xArrived)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Close);
	float took, t0;
	int name, ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77506;
	// string name = at43_phase == 0 ? "open" : (at43_phase == 1 ? "blocked" : (at43_phase == 2 ? "cleared" :
	if (G->at43_phase == 0.0f)
	{
		ternary = qstr::open.id ();
	}
	else
	{
		if (G->at43_phase == 1.0f)
		{
			ternary_77502 = qstr::blocked.id ();
		}
		else
		{
			if (G->at43_phase == 2.0f)
			{
				ternary_77503 = qstr::cleared.id ();
				// (at43_phase == 3 ? "late" : "barrel")));
			}
			else
			{
				if (G->at43_phase == 3.0f)
				{
					ternary_77504 = qstr::late.id ();
				}
				else
				{
					ternary_77504 = qstr::barrel.id ();
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	name = ternary;
	// float took = time - at43_t0;
	took = G->time - G->at43_t0;
	// xArrived ? "there in" : "CAPPED at", took, at43_east, at43_near, at43_stall, at43_m.origin));
	if (xArrived != 0.0f)
	{
		ternary_77506 = qstr::there_in.id ();
	}
	else
	{
		ternary_77506 = qstr::capped_at.id ();
	}
	bi::dprint (bi::sprintf (qstr::navprops_s_s_1f_s_east,
	                         name,
	                         ternary_77506,
	                         took,
	                         G->at43_east,
	                         G->at43_near,
	                         G->at43_stall,
	                         E (G->at43_m)->origin));
	// VR_AT_Check(xArrived, sprintf("%s: the knight reached him inside %g s", name, AT43_CAP));
	bi::sprintf (qstr::s_the_knight_reached_him_inside, name, G->IID_LAVA_NAILGUN_);
	qc::VR_AT_Check (xArrived, Str (QI (F (OFS_RETURN))));
	// if(at43_phase == 0 || at43_phase == 2) { VR_AT_Check(at43_east, sprintf("%s: it came up the east flight", name)); }
	if ((G->at43_phase == 0.0f) || (G->at43_phase == 2.0f))
	{
		bi::sprintf (qstr::s_it_came_up_the_east, name);
		qc::VR_AT_Check (G->at43_east, Str (QI (F (OFS_RETURN))));
	}
	// if(at43_phase == 1) { VR_AT_Check(!at43_east, "blocked: it kept off the east flight the crates block"); }
	if (G->at43_phase == 1.0f)
	{
		qc::VR_AT_Check (float (!G->at43_east), qstr::blocked_it_kept_off_the_east);
	}
	// if(at43_phase == 3) { VR_AT_Check(!at43_east, "late: on its way when the crates came, it found another way"); }
	if (G->at43_phase == 3.0f)
	{
		qc::VR_AT_Check (float (!G->at43_east), qstr::late_on_its_way_when_the);
	}
	// if(at43_phase == 4)
	if (G->at43_phase == 4.0f)
	{
		// VR_AT_Check(at43_near >= 25, sprintf("barrel: it went round the barrel (nearest %.1f, touching 23.5)", at43_near));
		t0 = G->at43_near >= 25.0f;
		bi::sprintf (qstr::barrel_it_went_round_the_barrel, G->at43_near);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(at43_stall <= 1, sprintf("barrel: no stall (%.1f s)", at43_stall));
		t0 = G->at43_stall <= 1.0f;
		bi::sprintf (qstr::barrel_no_stall_1f_s, G->at43_stall);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	// remove(at43_m);
	bi::remove (G->at43_m);
	// at43_m = world;
	G->at43_m = G->world;
	// at43_phase = at43_phase + 1;
	G->at43_phase = G->at43_phase + 1.0f;
	// at43_state = 0;
	G->at43_state = 0.0f;
	// };
}

// vr_arena_test.qc:4285
void VR_AT43_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Begin);
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 43 needs the arena on (map vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_43_needs_the_arena_on);
		qc::VR_AT_End ();
		return;
	}
	// vr_at_until = time + 5 * (AT43_CAP + AT43_SETTLE + 1) + 2 * AT43_SETTLE + AT43_QUIET / 72 + 30;
	G->vr_at_until = (((G->time + 255.0f) + 40.0f) + 5.0f) + 30.0f;
	// ar_mgr.think = SUB_Null; // (no waves)
	G->ar_mgr.set (&qfields::think, G->SUB_Null);
	// ar_mgr.nextthink = 0;
	G->ar_mgr.set (&qfields::nextthink, 0.0f);
	// at43_phase = 0;
	G->at43_phase = 0.0f;
	// at43_state = 0;
	G->at43_state = 0.0f;
	// at43_m = world;
	G->at43_m = G->world;
	// };
}

// vr_arena_test.qc:4296
void VR_AT43_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT43_Frame);
	float t1 = F (77519); // (read before written on a path: the VM's slot)
	float marks, left, batches, extra, feet, onLevel, reach, ternary, t0, t2;
	int m, p;
	glm::vec3 b, d, moved;
	// if(at43_phase >= 6)
	if (G->at43_phase >= 6.0f)
	{
		// VR_AT43_Clear();
		qc::VR_AT43_Clear ();
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// if(at43_state == 0) { VR_AT43_Props(); return; }
	if (G->at43_state == 0.0f)
	{
		qc::VR_AT43_Props ();
		return;
	}
	// if(at43_state == 1)
	if (G->at43_state == 1.0f)
	{
		// float marks = navobstacles(1);
		marks = bi::navobstacles (1.0f);
		// float left = navobstacles(0);
		left = bi::navobstacles (0.0f);
		// if(left > 0 || marks != VR_AT43_Marks()) // (exactly its own: the last phase's gone)
		t0 = left > 0.0f;
		if (!QI (t0))
		{
			t1 = marks != qc::VR_AT43_Marks ();
		}
		if (t0 || t1)
		{
			// if(time - at43_wait0 > AT43_SETTLE)
			if ((G->time - G->at43_wait0) > G->VR_MELEE_JUMP_)
			{
				// VR_AT_Check(FALSE, sprintf("phase %g: the mesh never settled (%g blocking, %g left to do)", at43_phase, marks, left));
				bi::sprintf (qstr::phase_g_the_mesh_never_settled, G->at43_phase, marks, left);
				qc::VR_AT_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
				// at43_phase = 6;
				G->at43_phase = 6.0f;
			}
			// return;
			return;
		}
		// dprint(sprintf("navprops: phase %g: %g props blocking, settled in %.2f s\n", at43_phase, marks, time - at43_wait0));
		bi::dprint (bi::sprintf (qstr::navprops_phase_g_g_props_blocking, G->at43_phase, marks, G->time - G->at43_wait0));
		// if(at43_phase == 5)
		if (G->at43_phase == 5.0f)
		{
			// float batches = navobstacles(2) - at43_batches0;
			bi::navobstacles (2.0f);
			batches = F (OFS_RETURN) - G->at43_batches0;
			// marks, batches, navobstacles(4), navobstacles(5), navobstacles(6), navobstacles(3)));
			t0 = bi::navobstacles (4.0f);
			t1 = bi::navobstacles (5.0f);
			t2 = bi::navobstacles (6.0f);
			bi::dprint (
			    bi::sprintf (qstr::navprops_room_g_crates_blocking_in, marks, batches, t0, t1, t2, bi::navobstacles (3.0f)));
			// VR_AT_Check(navobstacles(6) < 2, sprintf("room: the main thread's part of a rebuild under 2 ms (%.2f)", navobstacles(6)));
			t0 = bi::navobstacles (6.0f) < 2.0f;
			bi::navobstacles (6.0f);
			bi::sprintf (qstr::room_the_main_thread_s_part, F (OFS_RETURN));
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// at43_batches0 = navobstacles(2);
			G->at43_batches0 = bi::navobstacles (2.0f);
			// at43_quiet = AT43_QUIET;
			G->at43_quiet = G->ad_ART_JUMPHEIGHT;
			// at43_state = 4;
			G->at43_state = 4.0f;
			// return;
			return;
		}
		// if(VR_Player() == world) { return; } // (the player not in yet)
		if (bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ())
		{
			return;
		}
		// VR_AT43_Spawn();
		qc::VR_AT43_Spawn ();
		// return;
		return;
	}
	// if(at43_state == 4)
	if (G->at43_state == 4.0f)
	{
		// float extra = navobstacles(2) - at43_batches0;
		bi::navobstacles (2.0f);
		extra = F (OFS_RETURN) - G->at43_batches0;
		// at43_quiet = at43_quiet - 1;
		G->at43_quiet = G->at43_quiet - 1.0f;
		// if(at43_quiet > 0 && extra == 0) { return; }
		if ((G->at43_quiet > 0.0f) && (extra == 0.0f))
		{
			return;
		}
		// VR_AT_Check(extra == 0, sprintf("room: no rebuild while the crates lie (%g)", extra));
		t0 = extra == 0.0f;
		bi::sprintf (qstr::room_no_rebuild_while_the_crates, extra);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// dprint(sprintf("navprops: room: %g rebuilds in the quiet 5 s\n", extra));
		bi::dprint (bi::sprintf (qstr::navprops_room_g_rebuilds_in_the, extra));
		// at43_phase = 6;
		G->at43_phase = 6.0f;
		// return;
		return;
	}
	// entity m = at43_m;
	m = G->at43_m.ofs ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(at43_state == 2)
	if (G->at43_state == 2.0f)
	{
		// if(!m.takedamage) { return; } // (its own start's think)
		if (!QI (E (m)->takedamage))
		{
			return;
		}
		// m.enemy = p;
		Ent (m).set (&qfields::enemy, Ent (p));
		// m.think = FoundTarget;
		Ent (m).set (&qfields::think, G->FoundTarget);
		// m.nextthink = time + 0.05;
		Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
		// at43_t0 = time;
		G->at43_t0 = G->time;
		// at43_east = 0;
		G->at43_east = 0.0f;
		// at43_near = 99999;
		G->at43_near = 99999.0f;
		// at43_stall = 0;
		G->at43_stall = 0.0f;
		// at43_sample = time + 0.5;
		G->at43_sample = G->time + 0.5f;
		// at43_was = m.origin;
		G->at43_was = E (m)->origin;
		// at43_state = 3;
		G->at43_state = 3.0f;
		// if(at43_phase == 3) { VR_AT43_Pile(); } // (late: the pile comes while it is on its way)
		if (G->at43_phase == 3.0f)
		{
			qc::VR_AT43_Pile ();
		}
		// return;
		return;
	}
	// float feet = m.origin_z + m.mins_z;
	t1 = E (m)->mins.z;
	feet = E (m)->origin.z + t1;
	// if(m.origin_x > 228 && m.origin_x < 390 && fabs(m.origin_y) < 60 && feet > 6) { at43_east = 1; }
	t0 = E (m)->origin.x > 228.0f;
	if (QI (t0))
	{
		t1 = E (m)->origin.x < 390.0f;
	}
	t0 = (t0 && t1) && qbi::fabs (E (m)->origin.y) < 60.0f;
	if (t0 && (feet > 6.0f))
	{
		G->at43_east = 1.0f;
	}
	// vector b = m.origin - AT43_BARREL;
	b = E (m)->origin - G->AT43_BARREL_;
	// b_z = 0;
	b.z = 0.0f;
	// at43_near = min(at43_near, vlen(b));
	G->at43_near = qbi::min_ (G->at43_near, qbi::vlen (b));
	// float onLevel = fabs(feet - (p.origin_z + p.mins_z)) <= 20;
	onLevel = qbi::fabs (feet - (E (p)->origin.z + E (p)->mins.z)) <= 20.0f;
	// vector d = m.origin - p.origin;
	d = E (m)->origin - E (p)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// float reach = (m.vr_ag && VR_WP_CarriesRanged(m)) ? 400 : 120;
	t0 = E (m)->vr_ag;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_WP_CarriesRanged (Ent (m));
	}
	if (t0 && F (OFS_RETURN))
	{
		ternary = 400.0f;
	}
	else
	{
		ternary = 120.0f;
	}
	reach = ternary;
	// if(onLevel && vlen(d) < reach) { VR_AT43_Close(TRUE); return; }
	t0 = onLevel != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::vlen (d) < reach;
	}
	if (onLevel && t0)
	{
		qc::VR_AT43_Close (G->TRUE_);
		return;
	}
	// if(time - at43_t0 >= AT43_CAP) { VR_AT43_Close(FALSE); return; }
	if ((G->time - G->at43_t0) >= G->IID_LAVA_NAILGUN_)
	{
		qc::VR_AT43_Close (G->cVR_OffHand);
		return;
	}
	// if(time >= at43_sample)
	if (G->time >= G->at43_sample)
	{
		// vector moved = m.origin - at43_was;
		moved = E (m)->origin - G->at43_was;
		// moved_z = 0;
		moved.z = 0.0f;
		// if(vlen(moved) < 8) { at43_stall = at43_stall + 0.5; }
		t0 = qbi::vlen (moved) < 8.0f;
		if (QI (t0))
		{
			G->at43_stall = G->at43_stall + 0.5f;
		}
		// at43_was = m.origin;
		G->at43_was = E (m)->origin;
		// at43_sample = time + 0.5;
		G->at43_sample = G->time + 0.5f;
	}
	// };
}

// vr_arena_test.qc:4385
float VR_Infect_TestOne (Ent e, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_TestOne);
	float tries, ok, t1;
	int want;
	// if(e.vr_mg3_infected != xRow) { return 0; }
	if (E (e)->vr_mg3_infected != xRow)
	{
		return 0.0f;
	}
	// string want = VR_INFECT_ROWS[xRow].classname;
	want = (qc::ArrayGet_VR_INFECT_ROWS ((xRow * 6.0f) + 1.0f), I (OFS_RETURN));
	// e.takedamage = DAMAGE_AIM; // (its own start's think hasn't come: this is its one frame)
	e.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// for(tries = 0; tries < 6 && e.vr_mg3_infected; tries++) { T_Damage(e, world, world, 100000); }
	tries = 0.0f;
	for (;;)
	{
		frame.loop ();
		t1 = E (e)->vr_mg3_infected;
		if (!((tries < 6.0f) && t1))
			break;
		qc::T_Damage (e, G->world, G->world, 100000.0f);
		tries = tries + 1.0f;
	}
	// float ok = e.classname == want && e.health > 0;
	ok = QCPP_SEQ (E (e)->classname, want) && E (e)->health > 0.0f;
	// if(!ok) { dprint(sprintf("infect test: row %g: %s health %g\n", xRow, e.classname, e.health)); }
	if (!QI (ok))
	{
		bi::dprint (bi::sprintf (qstr::infect_test_row_g_s_health, xRow, E (e)->classname.bits (), E (e)->health));
	}
	// remove(e);
	bi::remove (e);
	// return ok;
	return ok;
}

// vr_arena_test.qc:4419
void VR_AT37_Hold (Ent p, float ssg, float rev, float ng, float sng)
{
	const FnFrame frame (fnum::VR_AT37_Hold);
	// if(ssg) { VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_SHOTGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_SUPER_SHOTGUN); }
	if (ssg != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, 5.0f);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, 5.0f);
		// if(rev) { VR_WeaponUtil_EntAddWeapon(p, WID_REVOLVER); } else { VR_WeaponUtil_EntDelWeapon(p, WID_REVOLVER); }
	}
	if (rev != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, 31.0f);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, 31.0f);
		// if(ng)  { VR_WeaponUtil_EntAddWeapon(p, WID_NAILGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_NAILGUN); }
	}
	if (ng != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, 6.0f);
	}
	else
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, 6.0f);
		// if(sng) { VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_NAILGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_SUPER_NAILGUN); }
	}
	if (sng != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, 7.0f);
		// }
		return;
	}
	// if(sng) { VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_NAILGUN); } else { VR_WeaponUtil_EntDelWeapon(p, WID_SUPER_NAILGUN); }
	qc::VR_WeaponUtil_EntDelWeapon (p, 7.0f);
	// }
}

// vr_arena_test.qc:4428
void VR_AT37_Row (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Row);
	float mode;
	int cls_;
	// float mode = QVR_AMMOBOXDROPS_WHENELIGIBLE;
	mode = 0.0f;
	// string cls = ITEM_NAME_SPIKES;
	cls_ = G->ITEM_NAME_SPIKES_;
	// at37_exp_np = 0;
	G->at37_exp_np = 0.0f;
	// at37_exp_rv = 0;
	G->at37_exp_rv = 0.0f;
	// if(at37_row == 0) { at37_name = "nail box, no nail weapon"; VR_AT37_Hold(p, 0, 0, 0, 0); at37_exp_np = 0.054; }
	if (G->at37_row == 0.0f)
	{
		G->at37_name = qstr::nail_box_no_nail_weapon;
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_np = 0.0540000014f;
	}
	// if(at37_row == 1) { at37_name = "nail box, nailgun"; VR_AT37_Hold(p, 0, 0, 1, 0); at37_exp_np = 0.0324; }
	if (G->at37_row == 1.0f)
	{
		G->at37_name = qstr::nail_box_nailgun;
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 1.0f, 0.0f);
		G->at37_exp_np = 0.0324000008f;
	}
	// if(at37_row == 2) { at37_name = "nail box, nailgun and super nailgun"; VR_AT37_Hold(p, 0, 0, 1, 1); at37_exp_np = 0.0162; }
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
	// if(at37_row == 6) { at37_name = "nail box, drops disabled"; mode = QVR_AMMOBOXDROPS_DISABLE; VR_AT37_Hold(p, 1, 1, 0, 0); }
	if (G->at37_row == 6.0f)
	{
		G->at37_name = qstr::nail_box_drops_disabled;
		mode = G->VR_ATT_DAGGER_;
		qc::VR_AT37_Hold (p, 1.0f, 1.0f, 0.0f, 0.0f);
	}
	// if(at37_row == 7) { at37_name = "shell box, always, nothing held"; cls = ITEM_NAME_SHELLS; mode = QVR_AMMOBOXDROPS_ALWAYS; VR_AT37_Hold(p, 0, 0, 0, 0); at37_exp
	if (G->at37_row == 7.0f)
	{
		G->at37_name = qstr::shell_box_always_nothing_held;
		cls_ = G->ITEM_NAME_SHELLS_;
		mode = G->TRUE_;
		qc::VR_AT37_Hold (p, 0.0f, 0.0f, 0.0f, 0.0f);
		G->at37_exp_rv = 0.0359999985f;
	}
	// cvar_set("vr_ammobox_drops", ftos(mode));
	bi::cvar_set (qstr::vr_ammobox_drops, Str (QI (bi::ftos (mode).bits ())));
	// at37_done = 0;
	G->at37_done = 0.0f;
	// at37_np = 0;
	G->at37_np = 0.0f;
	// at37_rv = 0;
	G->at37_rv = 0.0f;
	// at37_box.classname = cls;
	G->at37_box.set (&qfields::classname, game::Str (cls_));
	// }
}

// vr_arena_test.qc:4470
Str VR_AT38_Board ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Board);
	float t0;
	int e, text, o;
	// entity e = find(world, classname, "info_arena_banner");
	e = bi::find (G->world, fld::classname, qstr::info_arena_banner).ofs ();
	// if(!e) { return "(no board)"; }
	if (!e)
	{
		return qstr::no_board;
	}
	// string text = worldtext_hgettext(e.ar_banner_h);
	text = bi::worldtext_hgettext (E (e)->ar_banner_h).id ();
	// entity o = find(e, classname, "info_arena_banner");
	o = bi::find (Ent (e), fld::classname, qstr::info_arena_banner).ofs ();
	// while(o)
	for (;;)
	{
		frame.loop ();
		if (!o)
			break;
		// if(worldtext_hgettext(o.ar_banner_h) != text) { return "(boards differ)"; }
		t0 = QCPP_SNE (bi::worldtext_hgettext (E (o)->ar_banner_h).id (), text);
		if (QI (t0))
		{
			return qstr::boards_differ;
		}
		// o = find(o, classname, "info_arena_banner");
		o = bi::find (Ent (o), fld::classname, qstr::info_arena_banner).ofs ();
	}
	// }
	// return text;
	return Str (text);
}

// vr_arena_test.qc:4485
Str VR_AT38_Text (float xWave, float xBoss, float xShow, float xValue, float xSecs, float xScore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Text);
	// return sprintf("{arena:%.0f %.0f %.0f %.0f %.0f %.0f %.0f}", xWave, xBoss, xShow, xValue, ar_plan_n, xSecs, xScore);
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
	// return panelboard_read(VR_AT38_Board(), xX, xY, xW, xH, xWhat);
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
	// vr_at38_hwave = VR_AT38_Wave();
	G->vr_at38_hwave = qc::VR_AT38_Wave ();
	// vr_at38_hmid = VR_AT38_Mid();
	G->vr_at38_hmid = qc::VR_AT38_Mid ();
	// vr_at38_htime = VR_AT38_Time();
	G->vr_at38_htime = qc::VR_AT38_Time ();
	// vr_at38_hscore = VR_AT38_Score();
	G->vr_at38_hscore = qc::VR_AT38_Score ();
	// }
}

// vr_arena_test.qc:4516
void VR_AT38_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT38_Begin);
	float next, t0;
	int oself;
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	// VR_AT_Check(isarenamap("vrarena"), "isarenamap takes vrarena");
	qc::VR_AT_Check (bi::isarenamap (qstr::vrarena), qstr::isarenamap_takes_vrarena);
	// VR_AT_Check(!isarenamap("e1m1"), "isarenamap refuses e1m1");
	qc::VR_AT_Check (float (!bi::isarenamap (qstr::e1m1)), qstr::isarenamap_refuses_e1m1);
	// VR_AT_Check(!isarenamap(""), "isarenamap refuses no name");
	qc::VR_AT_Check (float (!bi::isarenamap (qstr::empty)), qstr::isarenamap_refuses_no_name);
	// if(mapname == "e1m1")
	if (QCPP_SEQ (G->mapname, qstr::e1m1))
	{
		// VR_AT_Check(!ar_mgr, "no arena runs in e1m1");
		qc::VR_AT_Check (float (QCPP_ENOT (G->ar_mgr)), qstr::no_arena_runs_in_e1m1);
		// VR_AT_Check(!VR_ARENA_On(), "VR_ARENA_On refuses e1m1");
		qc::VR_AT_Check (float (!qc::VR_ARENA_On ()), qstr::vr_arena_on_refuses_e1m1);
		// entity oself = self;
		oself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// self.classname = "info_arena_banner";
		game::self ().set (&qfields::classname, qstr::info_arena_banner);
		// info_arena_banner();
		qc::info_arena_banner (game::self ());
		// self = oself;
		G->self = Ent (oself);
		// VR_AT_Check(ar_banner_n == 0, sprintf("a banner placed off the arena is no board (%g)", ar_banner_n));
		t0 = G->ar_banner_n == 0.0f;
		bi::sprintf (qstr::a_banner_placed_off_the_arena, G->ar_banner_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(!find(world, classname, "info_arena_banner"), "and it is gone");
		qc::VR_AT_Check (float (QCPP_ENOT (bi::find (G->world, fld::classname, qstr::info_arena_banner).ofs ())),
		                 qstr::and_it_is_gone);
		// float next = worldtext_hmake();
		next = bi::worldtext_hmake ();
		// VR_AT_Check(next == 0, sprintf("the map's list of texts is empty: nothing to draw (next handle %g)", next));
		t0 = next == 0.0f;
		bi::sprintf (qstr::the_map_s_list_of_texts, next);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 38 needs an arena map"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_38_needs_an_arena_map);
		qc::VR_AT_End ();
		return;
	}
	// VR_AT_Check(isarenamap(mapname), sprintf("%s is an arena map", mapname));
	t0 = bi::isarenamap (G->mapname);
	bi::sprintf (qstr::s_is_an_arena_map, G->mapname);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AT_Check(VR_ARENA_On(), "VR_ARENA_On takes it");
	qc::VR_AT_Check (qc::VR_ARENA_On (), qstr::vr_arena_on_takes_it);
	// VR_AT_Check(ar_banner_n >= 1, sprintf("the map places banners (%g)", ar_banner_n));
	t0 = G->ar_banner_n >= 1.0f;
	bi::sprintf (qstr::the_map_places_banners_g, G->ar_banner_n);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_arena_alive_max", "8");
	bi::cvar_set (qstr::vr_arena_alive_max, qstr::n8);
	// cvar_set("vr_arena_burst", "8");
	bi::cvar_set (qstr::vr_arena_burst, qstr::n8);
	// vr_at38_state = 0;
	G->vr_at38_state = 0.0f;
	// vr_at38_at = time;
	G->vr_at38_at = G->time;
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// }
}

// vr_arena_test.qc:4551
void VR_AT38_Frame ()
{
	QCPP_ENTERF (21529);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float next, ternary, t0;
	int want;
	// if(vr_at38_state != 5 && (ar_bn_on == 0 || VR_AT38_Read(0, 0, 1, 1, 0) < 0)) { return; }
	t0 = G->vr_at38_state != 5.0f;
	if (QI (t0))
	{
		t1 = G->ar_bn_on == 0.0f || qc::VR_AT38_Read (0.0f, 0.0f, 1.0f, 1.0f, 0.0f) < 0.0f;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE ();
		return;
	}
	// if(vr_at38_state == 0) // (the board before the run: the wave's still to come, the clock not started)
	if (G->vr_at38_state == 0.0f)
	{
		// if(!VR_ARENA_Between()) { return; }
		t0 = qc::VR_ARENA_Between ();
		if (!QI (t0))
		{
			QCPP_LEAVE ();
			return;
		}
		// float next = VR_ARENA_BannerValue(AR_BANNER_SHOW_NEXT);
		next = qc::VR_ARENA_BannerValue (1.0f);
		// want = VR_AT38_Text(0, 0, AR_BANNER_SHOW_NEXT, next, 0, ar_score);
		want = qc::VR_AT38_Text (0.0f, 0.0f, 1.0f, next, 0.0f, G->ar_score).id ();
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("before the run: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::before_the_run_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(next >= 1, sprintf("the next wave's seconds (%g)", next));
		t0 = next >= 1.0f;
		bi::sprintf (qstr::the_next_wave_s_seconds_g, next);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Read(0, 0, 250, 1, 0) > 0.95, sprintf("pixels: the frame is lit (%g)", VR_AT38_Read(0, 0, 250, 1, 0)));
		t0 = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 0.0f) > 0.949999988f;
		F (OFS_RETURN) = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 0.0f);
		bi::sprintf (qstr::pixels_the_frame_is_lit_g, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Read(4, 11, 48, 24, 0) > 0.01, sprintf("pixels: the wave's tile has its dashes (%g)", VR_AT38_Read(4, 11, 48, 24, 0)));
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 48.0f, 24.0f, 0.0f) > 0.00999999978f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 48.0f, 24.0f, 0.0f);
		bi::sprintf (qstr::pixels_the_wave_s_tile_has, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Read(58, 11, 72, 24, 0) > 0.05, sprintf("pixels: the middle has its seconds (%g)", VR_AT38_Read(58, 11, 72, 24, 0)));
		t0 = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f) > 0.0500000007f;
		F (OFS_RETURN) = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f);
		bi::sprintf (qstr::pixels_the_middle_has_its_seconds, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Read(56, 3, 2, 34, 0) == 0, sprintf("pixels: nothing runs over between the tiles (%g)", VR_AT38_Read(56, 3, 2, 34, 0)));
		t0 = qc::VR_AT38_Read (56.0f, 3.0f, 2.0f, 34.0f, 0.0f) == 0.0f;
		F (OFS_RETURN) = qc::VR_AT38_Read (56.0f, 3.0f, 2.0f, 34.0f, 0.0f);
		bi::sprintf (qstr::pixels_nothing_runs_over_between_the, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Bar() == 0, sprintf("pixels: no foes' bar between waves (%g)", VR_AT38_Bar()));
		t0 = qc::VR_AT38_Bar () == 0.0f;
		F (OFS_RETURN) = qc::VR_AT38_Bar ();
		bi::sprintf (qstr::pixels_no_foes_bar_between_waves, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT38_Keep();
		qc::VR_AT38_Keep ();
		// vr_at38_left = next;
		G->vr_at38_left = next;
		// vr_at38_state = 1;
		G->vr_at38_state = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_at38_state == 1) // (the countdown falls)
	if (G->vr_at38_state == 1.0f)
	{
		// if(VR_ARENA_BannerValue(AR_BANNER_SHOW_NEXT) >= vr_at38_left) { return; }
		F (OFS_RETURN) = qc::VR_ARENA_BannerValue (1.0f);
		if (F (OFS_RETURN) >= G->vr_at38_left)
		{
			QCPP_LEAVE ();
			return;
		}
		// want = VR_AT38_Text(0, 0, AR_BANNER_SHOW_NEXT, vr_at38_left - 1, 0, ar_score);
		want = qc::VR_AT38_Text (0.0f, 0.0f, 1.0f, G->vr_at38_left - 1.0f, 0.0f, G->ar_score).id ();
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("the countdown falls: [%s]", VR_AT38_Board()));
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::the_countdown_falls_s, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Mid() != vr_at38_hmid, "pixels: the middle changes with the seconds");
		F (OFS_RETURN) = qc::VR_AT38_Mid ();
		qc::VR_AT_Check (float (F (OFS_RETURN) != G->vr_at38_hmid), qstr::pixels_the_middle_changes_with_the);
		// VR_AT_Check(VR_AT38_Wave() == vr_at38_hwave, "pixels: the wave's tile doesn't");
		F (OFS_RETURN) = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (F (OFS_RETURN) == G->vr_at38_hwave), qstr::pixels_the_wave_s_tile_doesn);
		// VR_AT_Check(VR_AT38_Score() == vr_at38_hscore, "pixels: nor the score's");
		F (OFS_RETURN) = qc::VR_AT38_Score ();
		qc::VR_AT_Check (float (F (OFS_RETURN) == G->vr_at38_hscore), qstr::pixels_nor_the_score_s);
		// ark_open = 1;
		G->ark_open = 1.0f;
		// ark_open_at = time;
		G->ark_open_at = G->time;
		// VR_ARK_Hold();
		qc::VR_ARK_Hold ();
		// vr_at38_state = 8;
		G->vr_at38_state = 8.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_at38_state == 8) // (CHOOSE A PERK, and back)
	if (G->vr_at38_state == 8.0f)
	{
		// if(VR_AT38_Mid() == vr_at38_hmid) { return; } // (its seconds: until the middle has moved on from them)
		F (OFS_RETURN) = qc::VR_AT38_Mid ();
		if (F (OFS_RETURN) == G->vr_at38_hmid)
		{
			QCPP_LEAVE ();
			return;
		}
		// VR_AT_Check(VR_ARENA_BannerShow() == AR_BANNER_SHOW_PERK, "the cards up: the board says so");
		qc::VR_AT_Check (float (qc::VR_ARENA_BannerShow () == 2.0f), qstr::the_cards_up_the_board_says);
		// VR_AT_Check(VR_AT38_Board() == VR_AT38_Text(0, 0, AR_BANNER_SHOW_PERK, 0, 0, ar_score), sprintf("perk: [%s]", VR_AT38_Board()));
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		t0 = F (OFS_RETURN);
		t0 = QCPP_SEQ (QI (t0), qc::VR_AT38_Text (0.0f, 0.0f, 2.0f, 0.0f, 0.0f, G->ar_score));
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::perk_s, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Read(58, 11, 72, 24, 0) > 0.05, sprintf("pixels: the middle has its word (%g)", VR_AT38_Read(58, 11, 72, 24, 0)));
		t0 = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f) > 0.0500000007f;
		F (OFS_RETURN) = qc::VR_AT38_Read (58.0f, 11.0f, 72.0f, 24.0f, 0.0f);
		bi::sprintf (qstr::pixels_the_middle_has_its_word, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_ARK_CloseOffer();
		qc::VR_ARK_CloseOffer ();
		// VR_ARENA_FastForward(6); // (a plain wave, with a few foes)
		qc::VR_ARENA_FastForward (6.0f);
		// vr_at38_wave = 6;
		G->vr_at38_wave = 6.0f;
		// vr_at38_state = 2;
		G->vr_at38_state = 2.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(ar_wave != vr_at38_wave || VR_ARENA_Between()) { return; }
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
	// if(vr_at38_state == 2) // (the wave is on: it is all up there, the clock started with it)
	if (G->vr_at38_state == 2.0f)
	{
		// if(VR_ARENA_CountAlive() < 1) { return; }
		t0 = qc::VR_ARENA_CountAlive () < 1.0f;
		if (QI (t0))
		{
			QCPP_LEAVE ();
			return;
		}
		// VR_AT_Check(ar_foes_left == ar_plan_n, sprintf("all its foes are left (%g of %g)", ar_foes_left, ar_plan_n));
		t0 = G->ar_foes_left == G->ar_plan_n;
		bi::sprintf (qstr::all_its_foes_are_left_g, G->ar_foes_left, G->ar_plan_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// want = VR_AT38_Fight(0, ar_wave, ar_plan_n, VR_ARENA_BannerSeconds(), ar_score);
		F (OFS_RETURN) = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, G->ar_plan_n, F (OFS_RETURN), G->ar_score).id ();
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("wave on: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::wave_on_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Wave() != vr_at38_hwave, "pixels: the wave's tile has its number");
		F (OFS_RETURN) = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (F (OFS_RETURN) != G->vr_at38_hwave), qstr::pixels_the_wave_s_tile_has_2);
		// vr_at38_bar = VR_AT38_Bar();
		G->vr_at38_bar = qc::VR_AT38_Bar ();
		// VR_AT_Check(vr_at38_bar > 0.95, sprintf("pixels: the foes' bar is full (%g)", vr_at38_bar));
		t0 = G->vr_at38_bar > 0.949999988f;
		bi::sprintf (qstr::pixels_the_foes_bar_is_full, G->vr_at38_bar);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT38_Keep();
		qc::VR_AT38_Keep ();
		// vr_at38_left = ar_plan_n;
		G->vr_at38_left = G->ar_plan_n;
		// vr_at38_score = ar_score;
		G->vr_at38_score = G->ar_score;
		// vr_at38_secs = VR_ARENA_BannerSeconds();
		G->vr_at38_secs = qc::VR_ARENA_BannerSeconds ();
		// VR_AT_KillOne(ar_wave);
		qc::VR_AT_KillOne (G->ar_wave);
		// vr_at38_at = time;
		G->vr_at38_at = G->time;
		// vr_at38_state = 3;
		G->vr_at38_state = 3.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_at38_state == 3) // (a foe down: within the director's beat, the board says so)
	if (G->vr_at38_state == 3.0f)
	{
		// if(time < vr_at38_at + 0.2) { return; } // (a fall wakes the director within 0.05 s)
		if (G->time < (G->vr_at38_at + 0.200000003f))
		{
			QCPP_LEAVE ();
			return;
		}
		// VR_AT_Check(ar_foes_left == vr_at38_left - 1, sprintf("foes left falls (%g from %g)", ar_foes_left, vr_at38_left));
		t0 = G->ar_foes_left == (G->vr_at38_left - 1.0f);
		bi::sprintf (qstr::foes_left_falls_g_from_g, G->ar_foes_left, G->vr_at38_left);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(ar_score > vr_at38_score, sprintf("the score rises (%g from %g)", ar_score, vr_at38_score));
		t0 = G->ar_score > G->vr_at38_score;
		bi::sprintf (qstr::the_score_rises_g_from_g, G->ar_score, G->vr_at38_score);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// want = VR_AT38_Fight(0, ar_wave, vr_at38_left - 1, VR_ARENA_BannerSeconds(), ar_score);
		t0 = G->vr_at38_left - 1.0f;
		F (OFS_RETURN) = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, t0, F (OFS_RETURN), G->ar_score).id ();
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("a foe down: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::a_foe_down_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Mid() != vr_at38_hmid, "pixels: the foes' number changes");
		F (OFS_RETURN) = qc::VR_AT38_Mid ();
		qc::VR_AT_Check (float (F (OFS_RETURN) != G->vr_at38_hmid), qstr::pixels_the_foes_number_changes);
		// VR_AT_Check(VR_AT38_Score() != vr_at38_hscore, "pixels: the score's does");
		F (OFS_RETURN) = qc::VR_AT38_Score ();
		qc::VR_AT_Check (float (F (OFS_RETURN) != G->vr_at38_hscore), qstr::pixels_the_score_s_does);
		// VR_AT_Check(VR_AT38_Wave() == vr_at38_hwave, "pixels: the wave's tile doesn't");
		F (OFS_RETURN) = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (F (OFS_RETURN) == G->vr_at38_hwave), qstr::pixels_the_wave_s_tile_doesn);
		// VR_AT_Check(VR_AT38_Bar() < vr_at38_bar && VR_AT38_Bar() > 0, sprintf("pixels: the bar falls (%g from %g)", VR_AT38_Bar(), vr_at38_bar));
		F (OFS_RETURN) = qc::VR_AT38_Bar ();
		t0 = F (OFS_RETURN) < G->vr_at38_bar;
		if (QI (t0))
		{
			t1 = qc::VR_AT38_Bar () > 0.0f;
		}
		t0 = t0 && t1;
		F (OFS_RETURN) = qc::VR_AT38_Bar ();
		bi::sprintf (qstr::pixels_the_bar_falls_g_from, F (OFS_RETURN), G->vr_at38_bar);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT38_Keep();
		qc::VR_AT38_Keep ();
		// vr_at38_at = time;
		G->vr_at38_at = G->time;
		// vr_at38_state = 4;
		G->vr_at38_state = 4.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_at38_state == 4) // (the time runs on, two whole seconds)
	if (G->vr_at38_state == 4.0f)
	{
		// if(VR_ARENA_BannerSeconds() < vr_at38_secs + 2) { return; }
		F (OFS_RETURN) = qc::VR_ARENA_BannerSeconds ();
		if (F (OFS_RETURN) < (G->vr_at38_secs + 2.0f))
		{
			QCPP_LEAVE ();
			return;
		}
		// want = VR_AT38_Fight(0, ar_wave, ar_foes_left, VR_ARENA_BannerSeconds(), ar_score);
		F (OFS_RETURN) = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, G->ar_foes_left, F (OFS_RETURN), G->ar_score).id ();
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("time runs: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::time_runs_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Time() != vr_at38_htime, "pixels: the time's row changes");
		F (OFS_RETURN) = qc::VR_AT38_Time ();
		qc::VR_AT_Check (float (F (OFS_RETURN) != G->vr_at38_htime), qstr::pixels_the_time_s_row_changes);
		// VR_AT_Check(VR_AT38_Wave() == vr_at38_hwave, "pixels: the wave's tile doesn't");
		F (OFS_RETURN) = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (F (OFS_RETURN) == G->vr_at38_hwave), qstr::pixels_the_wave_s_tile_doesn);
		// VR_AT_Check(VR_AT38_Score() == vr_at38_hscore, "pixels: nor the score's");
		F (OFS_RETURN) = qc::VR_AT38_Score ();
		qc::VR_AT_Check (float (F (OFS_RETURN) == G->vr_at38_hscore), qstr::pixels_nor_the_score_s);
		// cvar_set("vr_arena_banners", "0");
		bi::cvar_set (qstr::vr_arena_banners, qstr::n0);
		// vr_at38_state = 5;
		G->vr_at38_state = 5.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_at38_state == 5) // (off: the boards are empty, and the image is let go; on: back at once)
	if (G->vr_at38_state == 5.0f)
	{
		// if(ar_bn_on != 1 || panelboard_read("", 0, 0, 0, 0, 2) != 0) { return; }
		t0 = G->ar_bn_on != 1.0f;
		if (!QI (t0))
		{
			t1 = bi::panelboard_read (qstr::empty, 0.0f, 0.0f, 0.0f, 0.0f, 2.0f) != 0.0f;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE ();
			return;
		}
		// VR_AT_Check(VR_AT38_Board() == "", sprintf("off: the boards are empty: [%s]", VR_AT38_Board()));
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), qstr::empty);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::off_the_boards_are_empty_s, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(panelboard_read("", 0, 0, 0, 0, 2) == 0, "off: no image kept");
		qc::VR_AT_Check (float (bi::panelboard_read (qstr::empty, 0.0f, 0.0f, 0.0f, 0.0f, 2.0f) == 0.0f),
		                 qstr::off_no_image_kept);
		// cvar_set("vr_arena_banners", "1");
		bi::cvar_set (qstr::vr_arena_banners, qstr::n1);
		// vr_at38_state = 6;
		G->vr_at38_state = 6.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_at38_state == 6)
	if (G->vr_at38_state == 6.0f)
	{
		// want = VR_AT38_Fight(0, ar_wave, ar_foes_left, VR_ARENA_BannerSeconds(), ar_score);
		F (OFS_RETURN) = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (0.0f, G->ar_wave, G->ar_foes_left, F (OFS_RETURN), G->ar_score).id ();
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("on again: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::on_again_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Read(4, 11, 48, 24, 0) > 0.05, "pixels: drawn again");
		qc::VR_AT_Check (float (qc::VR_AT38_Read (4.0f, 11.0f, 48.0f, 24.0f, 0.0f) > 0.0500000007f),
		                 qstr::pixels_drawn_again);
		// VR_AT38_Keep();
		qc::VR_AT38_Keep ();
		// vr_at38_wave = ar_wave + 1;
		G->vr_at38_wave = G->ar_wave + 1.0f;
		// VR_ARENA_FastForward(vr_at38_wave); // (the wave changes)
		qc::VR_ARENA_FastForward (G->vr_at38_wave);
		// vr_at38_state = 7;
		G->vr_at38_state = 7.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_at38_state == 7)
	if (G->vr_at38_state == 7.0f)
	{
		// if(time < ar_wave_at + 0.1) { return; }
		if (G->time < (G->ar_wave_at + 0.100000001f))
		{
			QCPP_LEAVE ();
			return;
		}
		// want = VR_AT38_Fight(VR_ARENA_IsBossWave(ar_wave) ? 1 : 0, vr_at38_wave, ar_plan_n, VR_ARENA_BannerSeconds(), ar_score);
		t0 = qc::VR_ARENA_IsBossWave (G->ar_wave) != 0.0f;
		if (QI (t0))
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		F (OFS_RETURN) = qc::VR_ARENA_BannerSeconds ();
		want = qc::VR_AT38_Fight (ternary, G->vr_at38_wave, G->ar_plan_n, F (OFS_RETURN), G->ar_score).id ();
		// VR_AT_Check(VR_AT38_Board() == want, sprintf("the wave changes: [%s], wanted [%s]", VR_AT38_Board(), want));
		t0 = QCPP_SEQ (qc::VR_AT38_Board (), want);
		I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
		bi::sprintf (qstr::the_wave_changes_s_wanted_s, F (OFS_RETURN), want);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Wave() != vr_at38_hwave, "pixels: the wave's tile changes");
		F (OFS_RETURN) = qc::VR_AT38_Wave ();
		qc::VR_AT_Check (float (F (OFS_RETURN) != G->vr_at38_hwave), qstr::pixels_the_wave_s_tile_changes);
		// VR_AT38_Keep();
		qc::VR_AT38_Keep ();
		// ar_down = 1; // (the run's end, the board's part: the flag it reads)
		G->ar_down = 1.0f;
		// vr_at38_state = 9;
		G->vr_at38_state = 9.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_at38_state == 9) // (YOU FELL: over the wave's and the foes' tiles, in the warning's red)
	if (G->vr_at38_state == 9.0f)
	{
		// if(VR_ARENA_BannerShow() != AR_BANNER_SHOW_FELL || VR_AT38_Mid() == vr_at38_hmid) { return; }
		t0 = qc::VR_ARENA_BannerShow () != 3.0f;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT38_Mid ();
			t1 = F (OFS_RETURN) == G->vr_at38_hmid;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE ();
			return;
		}
		// VR_AT_Check(VR_AT38_Read(4, 11, 126, 24, 3) > 0.15, sprintf("pixels: YOU FELL is red (%g)", VR_AT38_Read(4, 11, 126, 24, 3)));
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f) > 0.150000006f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f);
		bi::sprintf (qstr::pixels_you_fell_is_red_g, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Read(0, 0, 250, 1, 3) > 0.15, sprintf("pixels: and the frame (%g)", VR_AT38_Read(0, 0, 250, 1, 3)));
		t0 = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 3.0f) > 0.150000006f;
		F (OFS_RETURN) = qc::VR_AT38_Read (0.0f, 0.0f, 250.0f, 1.0f, 3.0f);
		bi::sprintf (qstr::pixels_and_the_frame_g, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(ar_run_end > 0, "the clock stopped");
		qc::VR_AT_Check (float (G->ar_run_end > 0.0f), qstr::the_clock_stopped);
		// VR_AT38_Keep();
		qc::VR_AT38_Keep ();
		// ar_down = 0;
		G->ar_down = 0.0f;
		// ar_preset_over = 1;
		G->ar_preset_over = 1.0f;
		// vr_at38_state = 10;
		G->vr_at38_state = 10.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_at38_state == 10) // (CLEARED)
	if (G->vr_at38_state == 10.0f)
	{
		// if(VR_ARENA_BannerShow() != AR_BANNER_SHOW_CLEAR || VR_AT38_Mid() == vr_at38_hmid) { return; }
		t0 = qc::VR_ARENA_BannerShow () != 4.0f;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT38_Mid ();
			t1 = F (OFS_RETURN) == G->vr_at38_hmid;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE ();
			return;
		}
		// VR_AT_Check(VR_AT38_Read(4, 11, 126, 24, 0) > 0.05, sprintf("pixels: CLEARED is up (%g)", VR_AT38_Read(4, 11, 126, 24, 0)));
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 0.0f) > 0.0500000007f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 0.0f);
		bi::sprintf (qstr::pixels_cleared_is_up_g, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT38_Read(4, 11, 126, 24, 3) < 0.15, sprintf("pixels: and not red (%g)", VR_AT38_Read(4, 11, 126, 24, 3)));
		t0 = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f) < 0.150000006f;
		F (OFS_RETURN) = qc::VR_AT38_Read (4.0f, 11.0f, 126.0f, 24.0f, 3.0f);
		bi::sprintf (qstr::pixels_and_not_red_g, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// ar_preset_over = 0;
		G->ar_preset_over = 0.0f;
		// VR_AT_End();
		qc::VR_AT_End ();
	}
	// }
	QCPP_LEAVE ();
	return;
}

// vr_arena_test.qc:4702
void VR_AT37_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Begin);
	float t0, t1;
	int p;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(!p) { VR_AT_Check(FALSE, "test 37 needs a player"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_37_needs_a_player);
		qc::VR_AT_End ();
		return;
	}
	// if(VR_ARK_Running()) { VR_AT_Check(FALSE, "test 37 runs off the arena (map e1m1)"); VR_AT_End(); return; }
	t0 = qc::VR_ARK_Running () != 0.0f;
	if (QI (t0))
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_37_runs_off_the_arena);
		qc::VR_AT_End ();
		return;
	}
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	// at37_save_mode = cvar_hget(cvarh_vr_ammobox_drops);
	G->at37_save_mode = qbi::cvar_hget (G->cvarh_vr_ammobox_drops);
	// VR_AT_Check(cvar_hget(cvarh_vr_ammobox_drops_chance_mult) == 1, "the ammo box chance multiplier is at its default 1 (a tunable)");
	qc::VR_AT_Check (float (qbi::cvar_hget (G->cvarh_vr_ammobox_drops_chance_mult) == 1.0f),
	                 qstr::the_ammo_box_chance_multiplier_is);
	// at37_had = VR_WeaponUtil_EntHasWeapon(p, WID_SUPER_SHOTGUN) + 2 * VR_WeaponUtil_EntHasWeapon(p, WID_REVOLVER) +
	t0 = qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 5.0f);
	t1 = 2.0f * qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 31.0f);
	t0 = t0 + t1;
	// 4 * VR_WeaponUtil_EntHasWeapon(p, WID_NAILGUN) + 8 * VR_WeaponUtil_EntHasWeapon(p, WID_SUPER_NAILGUN);
	t1 = 4.0f * qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 6.0f);
	t0 = t0 + t1;
	t1 = 8.0f * qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 7.0f);
	G->at37_had = t0 + t1;
	// at37_box = spawn();
	G->at37_box = Ent (bi::spawn ().ofs ());
	// setorigin(at37_box, p.origin + '0 0 4096');
	bi::setorigin (G->at37_box, E (p)->origin + glm::vec3 (0.0f, 0.0f, 4096.0f));
	// at37_row = 0;
	G->at37_row = 0.0f;
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// VR_AT37_Row(p);
	qc::VR_AT37_Row (Ent (p));
	// }
}

// vr_arena_test.qc:4719
void VR_AT37_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Finish);
	int p;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(p)
	if (p)
	{
		// VR_AT37_Hold(p, at37_had & 1, (at37_had & 2) != 0, (at37_had & 4) != 0, (at37_had & 8) != 0);
		qc::VR_AT37_Hold (Ent (p),
		                  (float)((int)G->at37_had & (int)1.0f),
		                  float ((float)((int)G->at37_had & (int)2.0f) != 0.0f),
		                  float ((float)((int)G->at37_had & (int)4.0f) != 0.0f),
		                  float ((float)((int)G->at37_had & (int)8.0f) != 0.0f));
	}
	// remove(at37_box);
	bi::remove (G->at37_box);
	// cvar_set("vr_ammobox_drops", ftos(at37_save_mode));
	bi::cvar_set (qstr::vr_ammobox_drops, Str (QI (bi::ftos (G->at37_save_mode).bits ())));
	// VR_AT_End();
	qc::VR_AT_End ();
	// }
}

// vr_arena_test.qc:4731
void VR_AT37_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT37_Frame);
	float i, rnp, rrv, t0;
	int p, e, nx;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(!p) { VR_AT_Check(FALSE, "test 37 lost its player"); VR_AT37_Finish(); return; }
	if (!p)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_37_lost_its_player);
		qc::VR_AT37_Finish ();
		return;
	}
	// for(i = 0; i < AT37_BATCH; i++) { SpawnAmmoBoxWeaponsImpl(at37_box, p); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_SHOVE_FRICTION_))
			break;
		qc::SpawnAmmoBoxWeaponsImpl (G->at37_box, Ent (p));
		i = i + 1.0f;
	}
	// at37_done = at37_done + AT37_BATCH;
	G->at37_done = G->at37_done + G->VR_SHOVE_FRICTION_;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity nx = find(e, classname, "thrown_weapon");
		nx = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		// if(e.origin_z > p.origin_z + 3000)
		if (E (e)->origin.z > (E (p)->origin.z + 3000.0f))
		{
			// if(e.weapon == WID_NAILPISTOL) { at37_np = at37_np + 1; }
			if (E (e)->weapon == 29.0f)
			{
				G->at37_np = G->at37_np + 1.0f;
			}
			// if(e.weapon == WID_REVOLVER)   { at37_rv = at37_rv + 1; }
			if (E (e)->weapon == 31.0f)
			{
				G->at37_rv = G->at37_rv + 1.0f;
			}
			// remove(e);
			bi::remove (Ent (e));
		}
		// e = nx;
		e = nx;
	}
	// }
	// if(at37_done < AT37_BOXES) { return; }
	if (G->at37_done < G->ad_CT_AXE)
	{
		return;
	}
	// bprint(sprintf("arena37: row %g (%s): %g boxes, %g nail pistols, %g revolvers\n", at37_row, at37_name, at37_done, at37_np, at37_rv));
	bi::bprint (
	    bi::sprintf (qstr::arena37_row_g_s_g_boxes, G->at37_row, G->at37_name, G->at37_done, G->at37_np, G->at37_rv));
	// float rnp = at37_np / at37_done;
	rnp = G->at37_np / G->at37_done;
	// float rrv = at37_rv / at37_done;
	rrv = G->at37_rv / G->at37_done;
	// if(at37_exp_np == 0) { VR_AT_Check(at37_np == 0, sprintf("%s: no nail pistol (%g)", at37_name, at37_np)); }
	if (G->at37_exp_np == 0.0f)
	{
		t0 = G->at37_np == 0.0f;
		bi::sprintf (qstr::s_no_nail_pistol_g, G->at37_name, G->at37_np);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// else { VR_AT_Check(fabs(rnp - at37_exp_np) <= AT37_TOL, sprintf("%s: nail pistol %g in %g boxes (expected %g)", at37_name, at37_np, at37_done, at37_exp_np * at3
	}
	else
	{
		t0 = qbi::fabs (rnp - G->at37_exp_np) <= G->AT37_TOL_;
		bi::sprintf (qstr::s_nail_pistol_g_in_g, G->at37_name, G->at37_np, G->at37_done, G->at37_exp_np * G->at37_done);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(at37_exp_rv == 0) { VR_AT_Check(at37_rv == 0, sprintf("%s: no revolver (%g)", at37_name, at37_rv)); }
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
		t0 = qbi::fabs (rrv - G->at37_exp_rv) <= G->AT37_TOL_;
		bi::sprintf (qstr::s_revolver_g_in_g_boxes, G->at37_name, G->at37_rv, G->at37_done, G->at37_exp_rv * G->at37_done);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// at37_row = at37_row + 1;
	}
	G->at37_row = G->at37_row + 1.0f;
	// if(at37_row >= AT37_ROWS) { VR_AT37_Finish(); return; }
	if (G->at37_row >= G->FL_CLIENT_)
	{
		qc::VR_AT37_Finish ();
		return;
	}
	// VR_AT37_Row(p);
	qc::VR_AT37_Row (Ent (p));
	// }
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
	// if(xLook) { localcmd("vr_mock_hand off -0.05 1.40 -0.35 0 -80 0\n"); }
	if (xLook != 0.0f)
	{
		bi::localcmd (qstr::vr_mock_hand_off_0_05);
		// }
		return;
	}
	// else { localcmd("vr_mock_hand off -0.05 1.40 -0.35 0 90 0\n"); }
	bi::localcmd (qstr::vr_mock_hand_off_0_05_2);
	// }
}

// vr_arena_test.qc:4796
float VR_AT39_Shown (Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Shown);
	float ink, t0, t1;
	// if(VR_AT39_Read(6) - vr_at39_taken0 < ar_said_n - vr_at39_said0) { return 0; }
	F (OFS_RETURN) = qc::VR_AT39_Read (6.0f);
	t1 = G->ar_said_n - G->vr_at39_said0;
	if ((F (OFS_RETURN) - G->vr_at39_taken0) < t1)
	{
		return 0.0f;
	}
	// if(VR_AT39_Read(5) < 3 || VR_AT39_Read(4) < 0) { return 0; }
	if (qc::VR_AT39_Read (5.0f) < 3.0f || qc::VR_AT39_Read (4.0f) < 0.0f)
	{
		return 0.0f;
	}
	// float ink = VR_AT39_Read(4);
	ink = qc::VR_AT39_Read (4.0f);
	// VR_AT_Check(ink > 0.003, sprintf("%s: its words in the hologram's image (ink %g)", xWhat, ink));
	t0 = ink > 0.00300000003f;
	bi::sprintf (qstr::s_its_words_in_the_hologram, xWhat, ink);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// vr_at39_ok = vr_at39_ok + 1;
	G->vr_at39_ok = G->vr_at39_ok + 1.0f;
	// dprint(sprintf("arena: test 39: %s on the wrist (ink %g, %g frames)\n", xWhat, ink, VR_AT39_Read(5)));
	F (OFS_RETURN) = qc::VR_AT39_Read (5.0f);
	bi::dprint (bi::sprintf (qstr::arena_test_39_s_on_the, xWhat, ink, F (OFS_RETURN)));
	// vr_at39_n = ar_said_n;
	G->vr_at39_n = G->ar_said_n;
	// return 1;
	return 1.0f;
}

// vr_arena_test.qc:4808
void VR_AT39_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Begin);
	// vr_test_flags = VR_TEST_LOUD | VR_TEST_QUIET; // (broadcast: the verdict is seen with developer 0, for -QuitOn)
	G->vr_test_flags = 3.0f;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 39 needs an arena map"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_39_needs_an_arena_map);
		qc::VR_AT_End ();
		return;
	}
	// cvar_set("vr_arena_wrist", "1");
	bi::cvar_set (qstr::vr_arena_wrist, qstr::n1);
	// cvar_set("vr_arena_perks", "1");
	bi::cvar_set (qstr::vr_arena_perks, qstr::n1);
	// VR_AT39_Hand(1);
	qc::VR_AT39_Hand (1.0f);
	// vr_at39_said0 = vr_at39_n = ar_said_n;
	G->vr_at39_n = G->ar_said_n;
	G->vr_at39_said0 = G->ar_said_n;
	// vr_at39_taken0 = VR_AT39_Read(6);
	G->vr_at39_taken0 = qc::VR_AT39_Read (6.0f);
	// vr_at39_view0 = VR_AT39_Read(7);
	G->vr_at39_view0 = qc::VR_AT39_Read (7.0f);
	// vr_at39_buzz0 = VR_AT39_Read(8);
	G->vr_at39_buzz0 = qc::VR_AT39_Read (8.0f);
	// vr_at39_ok = 0;
	G->vr_at39_ok = 0.0f;
	// vr_at39_state = 1;
	G->vr_at39_state = 1.0f;
	// vr_at_until = time + 120;
	G->vr_at_until = G->time + 120.0f;
	// }
}

// vr_arena_test.qc:4824
void VR_AT39_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT39_Frame);
	float t1 = F (87728); // (read before written on a path: the VM's slot)
	float t0;
	// if(vr_at39_state < 10 && VR_AT39_Read(7) != vr_at39_view0)
	t0 = G->vr_at39_state < 10.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
		t1 = F (OFS_RETURN) != G->vr_at39_view0;
	}
	if (t0 && t1)
	{
		// VR_AT_Check(FALSE, sprintf("on: an arena message showed in the middle of the view (%g)", VR_AT39_Read(7) - vr_at39_view0));
		F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
		bi::sprintf (qstr::on_an_arena_message_showed_in, F (OFS_RETURN) - G->vr_at39_view0);
		qc::VR_AT_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// if(vr_at39_state == 1) // (the countdown to wave 1)
	if (G->vr_at39_state == 1.0f)
	{
		// if(ar_said_n == vr_at39_n || !VR_ARENA_Between() || ar_count <= 0) { return; }
		t0 = G->ar_said_n == G->vr_at39_n;
		if (!QI (t0))
		{
			t1 = !qc::VR_ARENA_Between ();
		}
		t0 = t0 || t1;
		if (t0 || (G->ar_count <= 0.0f))
		{
			return;
		}
		// if(VR_AT39_Shown("the countdown")) { vr_at39_state = 2; }
		t0 = qc::VR_AT39_Shown (qstr::the_countdown) != 0.0f;
		if (QI (t0))
		{
			G->vr_at39_state = 2.0f;
		}
		// return;
		return;
	}
	// if(vr_at39_state == 2) // (wave 1 comes in)
	if (G->vr_at39_state == 2.0f)
	{
		// if(ar_said_n == vr_at39_n || VR_ARENA_Between() || ar_wave != 1) { return; }
		t0 = G->ar_said_n == G->vr_at39_n;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::VR_ARENA_Between ();
		}
		if ((t0 || F (OFS_RETURN)) || (G->ar_wave != 1.0f))
		{
			return;
		}
		// if(!VR_AT39_Shown("wave 1")) { return; }
		t0 = qc::VR_AT39_Shown (qstr::wave_1);
		if (!QI (t0))
		{
			return;
		}
		// VR_AT39_Hand(0);
		qc::VR_AT39_Hand (0.0f);
		// vr_at39_state = 3;
		G->vr_at39_state = 3.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 3) // (wave 1's line gone, the gadget away)
	if (G->vr_at39_state == 3.0f)
	{
		// if(VR_AT39_Read(5) >= 0) { return; }
		t0 = qc::VR_AT39_Read (5.0f) >= 0.0f;
		if (QI (t0))
		{
			return;
		}
		// vr_at39_state = 4;
		G->vr_at39_state = 4.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 4) // (its foes down: the clear comes out of view)
	if (G->vr_at39_state == 4.0f)
	{
		// if(!VR_ARENA_Between()) { VR_AT_KillOne(1); return; }
		t0 = qc::VR_ARENA_Between ();
		if (!QI (t0))
		{
			qc::VR_AT_KillOne (1.0f);
			return;
		}
		// if(ar_said_n == vr_at39_n || VR_AT39_Read(6) - vr_at39_taken0 < ar_said_n - vr_at39_said0) { return; }
		t0 = G->ar_said_n == G->vr_at39_n;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT39_Read (6.0f);
			t1 = (F (OFS_RETURN) - G->vr_at39_taken0) < (G->ar_said_n - G->vr_at39_said0);
		}
		if (t0 || t1)
		{
			return;
		}
		// VR_AT_Check(VR_AT39_Read(8) == vr_at39_buzz0 + 1, sprintf("out of view: the clear buzzed once (%g)", VR_AT39_Read(8) - vr_at39_buzz0));
		F (OFS_RETURN) = qc::VR_AT39_Read (8.0f);
		t0 = F (OFS_RETURN) == (G->vr_at39_buzz0 + 1.0f);
		F (OFS_RETURN) = qc::VR_AT39_Read (8.0f);
		bi::sprintf (qstr::out_of_view_the_clear_buzzed, F (OFS_RETURN) - G->vr_at39_buzz0);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_at39_frames = 0;
		G->vr_at39_frames = 0.0f;
		// vr_at39_state = 5;
		G->vr_at39_state = 5.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 5) // (half a second out of view: not shown)
	if (G->vr_at39_state == 5.0f)
	{
		// vr_at39_frames = vr_at39_frames + 1;
		G->vr_at39_frames = G->vr_at39_frames + 1.0f;
		// if(vr_at39_frames < 36) { return; }
		if (G->vr_at39_frames < 36.0f)
		{
			return;
		}
		// VR_AT_Check(VR_AT39_Read(5) == 0, sprintf("out of view: the clear not shown (%g frames)", VR_AT39_Read(5)));
		t0 = qc::VR_AT39_Read (5.0f) == 0.0f;
		F (OFS_RETURN) = qc::VR_AT39_Read (5.0f);
		bi::sprintf (qstr::out_of_view_the_clear_not, F (OFS_RETURN));
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT39_Hand(1);
		qc::VR_AT39_Hand (1.0f);
		// vr_at39_state = 6;
		G->vr_at39_state = 6.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 6) // (raised: the clear shows; then a perk's choice)
	if (G->vr_at39_state == 6.0f)
	{
		// if(!VR_AT39_Shown("wave 1 clear, the wrist raised")) { return; }
		t0 = qc::VR_AT39_Shown (qstr::wave_1_clear_the_wrist_raised);
		if (!QI (t0))
		{
			return;
		}
		// VR_ARK_Offer(5);
		qc::VR_ARK_Offer (5.0f);
		// VR_AT_Check(ark_open && ark_offer_n > 0, sprintf("a perk's cards are up (%g)", ark_offer_n));
		t0 = G->ark_open && (G->ark_offer_n > 0.0f);
		bi::sprintf (qstr::a_perk_s_cards_are_up, G->ark_offer_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_ARK_CardPick(0) == 1, "the first card taken");
		qc::VR_AT_Check (float (qc::VR_ARK_CardPick (0.0f) == 1.0f), qstr::the_first_card_taken);
		// vr_at39_state = 7;
		G->vr_at39_state = 7.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 7) // (the perk taken: in place of the clear, no buzz)
	if (G->vr_at39_state == 7.0f)
	{
		// if(!VR_AT39_Shown("a perk taken")) { return; }
		t0 = qc::VR_AT39_Shown (qstr::a_perk_taken);
		if (!QI (t0))
		{
			return;
		}
		// VR_AT_Check(VR_AT39_Read(8) == vr_at39_buzz0 + 1, sprintf("in view: no more buzzes (%g)", VR_AT39_Read(8) - vr_at39_buzz0));
		F (OFS_RETURN) = qc::VR_AT39_Read (8.0f);
		t0 = F (OFS_RETURN) == (G->vr_at39_buzz0 + 1.0f);
		F (OFS_RETURN) = qc::VR_AT39_Read (8.0f);
		bi::sprintf (qstr::in_view_no_more_buzzes_g, F (OFS_RETURN) - G->vr_at39_buzz0);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_ARENA_Show(VR_Player(), sprintf("YOU FELL AT WAVE %g\n\nscore %g\n", ar_wave, ar_score), 9); // (the director's own line)
		t0 = bi::find (G->world, fld::classname, qstr::player).bits ();
		bi::sprintf (qstr::you_fell_at_wave_g_nl, G->ar_wave, G->ar_score);
		qc::VR_ARENA_Show (Ent (QI (t0)), Str (QI (F (OFS_RETURN))), 9.0f);
		// vr_at39_state = 8;
		G->vr_at39_state = 8.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 8) // (the fall; then off)
	if (G->vr_at39_state == 8.0f)
	{
		// if(!VR_AT39_Shown("a fall")) { return; }
		t0 = qc::VR_AT39_Shown (qstr::a_fall);
		if (!QI (t0))
		{
			return;
		}
		// VR_AT_Check(vr_at39_ok == 5, sprintf("five messages seen on the wrist (%g)", vr_at39_ok));
		t0 = G->vr_at39_ok == 5.0f;
		bi::sprintf (qstr::five_messages_seen_on_the_wrist, G->vr_at39_ok);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// cvar_set("vr_arena_wrist", "0");
		bi::cvar_set (qstr::vr_arena_wrist, qstr::n0);
		// vr_at39_taken0 = VR_AT39_Read(6);
		G->vr_at39_taken0 = qc::VR_AT39_Read (6.0f);
		// vr_at39_view0 = VR_AT39_Read(7);
		G->vr_at39_view0 = qc::VR_AT39_Read (7.0f);
		// vr_at39_state = 10;
		G->vr_at39_state = 10.0f;
		// return;
		return;
	}
	// if(vr_at39_state == 10) // (off: the next two show in view, the wrist takes none)
	if (G->vr_at39_state == 10.0f)
	{
		// if(ar_said_n < vr_at39_n + 2 || VR_AT39_Read(7) < vr_at39_view0 + 2) { return; }
		t0 = G->ar_said_n < (G->vr_at39_n + 2.0f);
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
			t1 = F (OFS_RETURN) < (G->vr_at39_view0 + 2.0f);
		}
		if (t0 || t1)
		{
			return;
		}
		// VR_AT_Check(VR_AT39_Read(7) - vr_at39_view0 == ar_said_n - vr_at39_n,
		F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
		t0 = (F (OFS_RETURN) - G->vr_at39_view0) == (G->ar_said_n - G->vr_at39_n);
		// sprintf("off: every message in the view (%g of %g)", VR_AT39_Read(7) - vr_at39_view0, ar_said_n - vr_at39_n));
		F (OFS_RETURN) = qc::VR_AT39_Read (7.0f);
		bi::sprintf (qstr::off_every_message_in_the_view, F (OFS_RETURN) - G->vr_at39_view0, G->ar_said_n - G->vr_at39_n);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_Check(VR_AT39_Read(6) == vr_at39_taken0, sprintf("off: none on the wrist (%g)", VR_AT39_Read(6) - vr_at39_taken0));
		F (OFS_RETURN) = qc::VR_AT39_Read (6.0f);
		t0 = F (OFS_RETURN) == G->vr_at39_taken0;
		F (OFS_RETURN) = qc::VR_AT39_Read (6.0f);
		bi::sprintf (qstr::off_none_on_the_wrist_g, F (OFS_RETURN) - G->vr_at39_taken0);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_End();
		qc::VR_AT_End ();
	}
	// }
}

// vr_arena_test.qc:4923
void VR_AT42_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT42_Begin);
	float k, wid, ternary_77505, ternary_77506, ternary_77507, t0, t1;
	int p, keep, g_, ternary, ternary_77508, ternary_77509;
	glm::vec3 v0;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(!ar_mgr || !p || time < 2) // (the map's start: its arena and its player a few frames in; the frames retry)
	t0 = QCPP_ENOT (G->ar_mgr) || QCPP_ENOT (p);
	if (t0 || (G->time < 2.0f))
	{
		// if(vr_at42_wait <= 0) { vr_at42_wait = time + 30; }
		if (G->vr_at42_wait <= 0.0f)
		{
			G->vr_at42_wait = G->time + 30.0f;
		}
		// if(time > vr_at42_wait) { VR_AT_Check(FALSE, "test 42 needs the arena running (vrarena) and a player"); VR_AT_End(); }
		if (G->time > G->vr_at42_wait)
		{
			qc::VR_AT_Check (G->cVR_OffHand, qstr::test_42_needs_the_arena_running);
			qc::VR_AT_End ();
		}
		// vr_at_step = 0;
		G->vr_at_step = 0.0f;
		// return;
		return;
	}
	// entity keep = self;
	keep = G->self.ofs ();
	// p.flags = p.flags | FL_GODMODE;
	t1 = QF (QCPP_ADDRESS (p, fld::flags, 763883));
	QCPP_STOREP (QI (t1), QI ((float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
	// p.angles = [0, p.angles_y, 0]; // (turned to face them, level: the screenshot shows them)
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y;
	Ent (p).set (&qfields::angles, v0);
	// p.v_angle = p.angles;
	Ent (p).set (&qfields::v_angle, E (p)->angles);
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, G->TRUE_);
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// for(k = 0; k < 3; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 3.0f))
			break;
		// entity g = spawn();
		g_ = bi::spawn ().ofs ();
		// self = g;
		G->self = Ent (g_);
		// g.classname = k < 2 ? "monster_knight" : "monster_hell_knight";
		if (k < 2.0f)
		{
			ternary = qstr::monster_knight.id ();
		}
		else
		{
			ternary = qstr::monster_hell_knight.id ();
		}
		Ent (g_).set (&qfields::classname, game::Str (ternary));
		// float wid = WID_SHOTGUN;
		wid = 4.0f;
		// if(k == 1) { wid = WID_SUPER_NAILGUN; }
		if (k == 1.0f)
		{
			wid = 7.0f;
		}
		// if(k == 2) { wid = WID_ROCKET_LAUNCHER; }
		if (k == 2.0f)
		{
			wid = 10.0f;
		}
		// vr_at42_wid[k] = wid;
		qc::ArraySet_vr_at42_wid (k, wid);
		// setorigin(g, p.origin + v_forward * (k == 2 ? 300 : 420) + v_right * (k == 0 ? -140 : k == 1 ? 140 : 0) + '0 0 24');
		v0 = E (p)->origin;
		if (k == 2.0f)
		{
			ternary_77505 = 300.0f;
		}
		else
		{
			ternary_77505 = 420.0f;
		}
		v0 = v0 + (G->v_forward * ternary_77505);
		if (k == 0.0f)
		{
			ternary_77506 = -140.0f;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77507 = 140.0f;
			}
			else
			{
				ternary_77507 = 0.0f;
			}
			ternary_77506 = ternary_77507;
		}
		bi::setorigin (Ent (g_), (v0 + (G->v_right * ternary_77506)) + glm::vec3 (0.0f, 0.0f, 24.0f));
		// g.angles = [0, p.angles_y + 180, 0];
		v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + 180.0f);
		Ent (g_).set (&qfields::angles, v0);
		// g.weapon = wid;
		Ent (g_).set (&qfields::weapon, wid);
		// vr_ar_hold_roll = 1;
		G->vr_ar_hold_roll = 1.0f;
		// if(k < 2) { monster_vr_knight(); } else { monster_vr_hknight(); }
		if (k < 2.0f)
		{
			qc::monster_vr_knight ();
		}
		else
		{
			qc::monster_vr_hknight ();
			// vr_ar_hold_roll = 0;
		}
		G->vr_ar_hold_roll = 0.0f;
		// if(k == 2)
		if (k == 2.0f)
		{
			// VR_AgArmor_Give(g, 3, 1023);
			qc::VR_AgArmor_Give (Ent (g_), 3.0f, 1023.0f);
			// g.health = VR_ARENA_BossHealth(g.health, 1);
			F (OFS_RETURN) = qc::VR_ARENA_BossHealth (E (g_)->health, 1.0f);
			Ent (g_).set (&qfields::health, F (OFS_RETURN));
		}
		// g.enemy = p;
		Ent (g_).set (&qfields::enemy, Ent (p));
		// vr_at42_g[k] = g;
		qc::ArraySet_vr_at42_g (k, g_);
		// self = keep;
		G->self = Ent (keep);
		// VR_AT_Check(g.vr_ag_wid == wid && g.vr_ag_prop != world,
		t0 = E (g_)->vr_ag_wid == wid && E (g_)->vr_ag_prop != G->world;
		// sprintf("%s given weapon %g holds it (%g, %s)", k < 2 ? "a knight" : "the death knight boss", wid,
		if (k < 2.0f)
		{
			ternary_77508 = qstr::a_knight.id ();
		}
		else
		{
			ternary_77508 = qstr::the_death_knight_boss.id ();
			// g.vr_ag_wid, g.vr_ag_prop ? "a prop in its hand" : "nothing"));
		}
		t1 = E (g_)->vr_ag_prop.bits ();
		if (QI (t1))
		{
			ternary_77509 = qstr::a_prop_in_its_hand.id ();
		}
		else
		{
			ternary_77509 = qstr::nothing.id ();
		}
		bi::sprintf (qstr::s_given_weapon_g_holds_it, ternary_77508, wid, E (g_)->vr_ag_wid, ternary_77509);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		k = k + 1.0f;
	}
	// VR_AT_Check(vr_at42_g[2].vr_ar_type == 3, sprintf("the death knight boss wears red armour (type %g)", vr_at42_g[2].vr_ar_type));
	t0 = E (G->vr_at42_g[2])->vr_ar_type == 3.0f;
	bi::sprintf (qstr::the_death_knight_boss_wears_red, E (G->vr_at42_g[2])->vr_ar_type);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// vr_at42_shot = 0;
	G->vr_at42_shot = 0.0f;
	// vr_at_step = 1;
	G->vr_at_step = 1.0f;
	// vr_at_until = time + 60;
	G->vr_at_until = G->time + 60.0f;
	// }
}

// vr_arena_test.qc:4973
void VR_AT42_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT42_Frame);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float k, fired, lying, t0;
	int p, ternary, f, e, w;
	glm::vec3 v0;
	// if(vr_at_step == 0) { VR_AT42_Begin(); return; } // (still waiting for the arena and the player)
	if (G->vr_at_step == 0.0f)
	{
		qc::VR_AT42_Begin ();
		return;
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(!p) { VR_AT_Check(FALSE, "the player died"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::the_player_died);
		qc::VR_AT_End ();
		return;
	}
	// if(vr_at_step == 1) // (each has fired its gun at him)
	if (G->vr_at_step == 1.0f)
	{
		// float fired = 0;
		fired = 0.0f;
		// for(k = 0; k < 3; k++) { fired = fired + (vr_at42_g[k].vr_ag_total_shots > 0); }
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 3.0f))
				break;
			t0 = E ((qc::ArrayGet_vr_at42_g (k), I (OFS_RETURN)))->vr_ag_total_shots;
			fired = fired + (t0 > 0.0f);
			k = k + 1.0f;
		}
		// if(!vr_at42_shot && vr_at42_g[2].vr_ag_total_shots > 0) // (the boss's first shot)
		t0 = !G->vr_at42_shot;
		if (QI (t0))
		{
			t1 = E (G->vr_at42_g[2])->vr_ag_total_shots > 0.0f;
		}
		if (t0 && t1)
		{
			// vr_at42_shot = 1;
			G->vr_at42_shot = 1.0f;
			// localcmd("screenshot\n");
			bi::localcmd (qstr::screenshot_nl);
		}
		// if(fired < 3 && time < vr_at_until - 5) { return; } // (55 s for the three to fire: a knight off to the side may take its time)
		t0 = fired < 3.0f;
		if (QI (t0))
		{
			t1 = G->time < (G->vr_at_until - 5.0f);
		}
		if (t0 && t1)
		{
			return;
		}
		// for(k = 0; k < 3; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 3.0f))
				break;
			// VR_AT_Check(vr_at42_g[k].vr_ag_total_shots > 0 && vr_at42_g[k].vr_ag_wid == vr_at42_wid[k],
			t0 = E ((qc::ArrayGet_vr_at42_g (k), I (OFS_RETURN)))->vr_ag_total_shots;
			t0 = t0 > 0.0f;
			if (QI (t0))
			{
				t1 = E ((qc::ArrayGet_vr_at42_g (k), I (OFS_RETURN)))->vr_ag_wid;
				t1 = t1 == (qc::ArrayGet_vr_at42_wid (k), F (OFS_RETURN));
			}
			t0 = t0 && t1;
			// sprintf("%s fired its weapon %g at the player (%g shots)", k < 2 ? "a knight" : "the death knight boss",
			if (k < 2.0f)
			{
				ternary = qstr::a_knight.id ();
			}
			else
			{
				ternary = qstr::the_death_knight_boss.id ();
				// vr_at42_wid[k], vr_at42_g[k].vr_ag_total_shots));
			}
			qc::ArrayGet_vr_at42_wid (k);
			t1 = F (OFS_RETURN);
			bi::sprintf (qstr::s_fired_its_weapon_g_at,
			             ternary,
			             t1,
			             E ((qc::ArrayGet_vr_at42_g (k), I (OFS_RETURN)))->vr_ag_total_shots);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// }
			k = k + 1.0f;
		}
		// vr_at_step = 2;
		G->vr_at_step = 2.0f;
		// vr_at_until = time + 8;
		G->vr_at_until = G->time + 8.0f;
		// return;
		return;
	}
	// if(vr_at_step == 2) // (each felled drops its gun)
	if (G->vr_at_step == 2.0f)
	{
		// for(k = 0; k < 3; k++) // (felled, not gibbed, as test 40: its armour soaked up, a blow it shrugged off again)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 3.0f))
				break;
			// entity f = vr_at42_g[k];
			f = (qc::ArrayGet_vr_at42_g (k), I (OFS_RETURN));
			// if(f.health > 0 && f.takedamage)
			t1 = E (f)->takedamage;
			if ((E (f)->health > 0.0f) && t1)
			{
				// vr_at42_at[k] = f.origin;
				qc::ArraySet_vr_at42_at ((k * 3.0f) / 3.0f, E (f)->origin);
				// T_Damage(f, p, p, f.health + f.armorvalue + 20);
				t1 = E (f)->armorvalue;
				qc::T_Damage (Ent (f), Ent (p), Ent (p), (E (f)->health + t1) + 20.0f);
			}
			// }
			k = k + 1.0f;
		}
		// float lying = 0;
		lying = 0.0f;
		// for(k = 0; k < 3; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 3.0f))
				break;
			// entity e = find(world, classname, "thrown_weapon");
			e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
			// while(e)
			for (;;)
			{
				frame.loop ();
				if (!e)
					break;
				// if(e.weapon == vr_at42_wid[k] && vlen(e.origin - vr_at42_at[k]) < 320) { lying = lying + 1; break; }
				t0 = E (e)->weapon;
				t0 = t0 == (qc::ArrayGet_vr_at42_wid (k), F (OFS_RETURN));
				if (QI (t0))
				{
					v0 = E (e)->origin;
					t1 = qbi::vlen (v0 - (qc::ArrayGet_vr_at42_at ((k * 3.0f) / 3.0f), QV (OFS_RETURN))) < 320.0f;
				}
				if (t0 && t1)
				{
					lying = lying + 1.0f;
					break;
				}
				// e = find(e, classname, "thrown_weapon");
				e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
			}
			// }
			// }
			k = k + 1.0f;
		}
		// if(lying < 3 && time < vr_at_until) { return; }
		if ((lying < 3.0f) && (G->time < G->vr_at_until))
		{
			return;
		}
		// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
		w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!w)
				break;
			// vlen(w.origin - vr_at42_at[0]), vlen(w.origin - vr_at42_at[1]), vlen(w.origin - vr_at42_at[2])));
			t0 = qbi::vlen (E (w)->origin - G->vr_at42_at[0]);
			t1 = qbi::vlen (E (w)->origin - G->vr_at42_at[1]);
			F (OFS_RETURN) = qbi::vlen (E (w)->origin - G->vr_at42_at[2]);
			bi::dprint (
			    bi::sprintf (qstr::arena_t42_lying_s_weapon_g, E (w)->netname.bits (), E (w)->weapon, t0, t1, F (OFS_RETURN)));
			// }
			w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// VR_AT_Check(lying == 3, sprintf("each felled dropped its gun by it (%g of 3)", lying));
		t0 = lying == 3.0f;
		bi::sprintf (qstr::each_felled_dropped_its_gun_by, lying);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// VR_AT_End();
		qc::VR_AT_End ();
	}
	// }
}

// vr_arena_test.qc:5054
float VR_AT40_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_Next);
	float r, c, hi;
	bool t0;
	// float r = vr_at40_row;
	r = G->vr_at40_row;
	// float c = vr_at40_code + 1;
	c = G->vr_at40_code + 1.0f;
	// while(r < AR_GUN_N)
	for (;;)
	{
		frame.loop ();
		if (!(r < G->IID_PLASMA_GUN_))
			break;
		// VR_ARENA_GunRowSet(r);
		qc::VR_ARENA_GunRowSet (r);
		// if(c < ar_gr_lo) { c = ar_gr_lo; }
		if (c < G->ar_gr_lo)
		{
			c = G->ar_gr_lo;
		}
		// float hi = ar_gr_hi;
		hi = G->ar_gr_hi;
		// for(; c <= hi; c++)
		for (;;)
		{
			frame.loop ();
			if (!(c <= hi))
				break;
			// if(VR_AG_Decode(c)) { vr_at40_row = r; vr_at40_code = c; return TRUE; }
			t0 = qc::VR_AG_Decode (c) != 0.0f;
			if (t0)
			{
				G->vr_at40_row = r;
				G->vr_at40_code = c;
				return G->TRUE_;
			}
			// }
			c = c + 1.0f;
		}
		// r = r + 1;
		r = r + 1.0f;
		// c = 0;
		c = 0.0f;
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_arena_test.qc:5074
void VR_AT40_ClearDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_ClearDrops);
	int e, nx;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity nx = find(e, classname, "thrown_weapon");
		nx = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		// remove(e);
		bi::remove (Ent (e));
		// e = nx;
		e = nx;
	}
	// }
	// }
}

// vr_arena_test.qc:5085
void VR_AT40_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_Begin);
	int p;
	// if(!ar_mgr) { VR_AT_Check(FALSE, "test 40 needs the arena running (vrarena)"); VR_AT_End(); return; }
	if (!G->ar_mgr)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_40_needs_the_arena_running);
		qc::VR_AT_End ();
		return;
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(!p) { VR_AT_Check(FALSE, "test 40 needs a player"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::test_40_needs_a_player);
		qc::VR_AT_End ();
		return;
	}
	// cvar_set("vr_agrunt_flaregun", "0"); // (no flare gun drawn as a second weapon: the drop is the given one)
	bi::cvar_set (qstr::vr_agrunt_flaregun, qstr::n0);
	// p.flags = p.flags | FL_NOTARGET;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// vr_at40_row = 0;
	G->vr_at40_row = 0.0f;
	// vr_at40_code = 0;
	G->vr_at40_code = 0.0f;
	// vr_at40_cases = 0;
	G->vr_at40_cases = 0.0f;
	// vr_at40_taken = 0;
	G->vr_at40_taken = 0.0f;
	// vr_at_step = 0;
	G->vr_at_step = 0.0f;
	// vr_at_until = time + 240;
	G->vr_at_until = G->time + 240.0f;
	// }
}

// vr_arena_test.qc:5100
void VR_AT40_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT40_Frame);
	float t1 = F (77518); // (read before written on a path: the VM's slot)
	float t5 = F (87732); // (read before written on a path: the VM's slot)
	float wid, slot, now, want, wantFlags, held, flags, kindMask, ok, cls_, t0, t2, t4;
	int p, keep, name, g_, ternary, f, w, e;
	glm::vec3 v0;
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// if(!p) { VR_AT_Check(FALSE, "the player died"); VR_AT_End(); return; }
	if (!p)
	{
		qc::VR_AT_Check (G->cVR_OffHand, qstr::the_player_died);
		qc::VR_AT_End ();
		return;
	}
	// entity keep = self;
	keep = G->self.ofs ();
	// if(vr_at_step == 0)
	if (G->vr_at_step == 0.0f)
	{
		// if(!VR_AT40_Next())
		t0 = qc::VR_AT40_Next ();
		if (!QI (t0))
		{
			// dprint(sprintf("arena: t40 %g codes tried, %g taken and held\n", vr_at40_cases, vr_at40_taken));
			bi::dprint (bi::sprintf (qstr::arena_t40_g_codes_tried_g, G->vr_at40_cases, G->vr_at40_taken));
			// VR_AT_Check(vr_at40_cases > 0 && vr_at40_taken == vr_at40_cases,
			t0 = (G->vr_at40_cases > 0.0f) && (G->vr_at40_taken == G->vr_at40_cases);
			// vr_at40_taken, vr_at40_cases));
			bi::sprintf (qstr::every_weapon_of_the_schedule_a, G->vr_at40_taken, G->vr_at40_cases);
			qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// VR_AT_End();
			qc::VR_AT_End ();
			// return;
			return;
		}
		// vr_at40_cases = vr_at40_cases + 1;
		G->vr_at40_cases = G->vr_at40_cases + 1.0f;
		// VR_AT40_ClearDrops();
		qc::VR_AT40_ClearDrops ();
		// VR_AG_Decode(vr_at40_code);
		qc::VR_AG_Decode (G->vr_at40_code);
		// float wid = vr_ag_dec_wid;
		wid = G->vr_ag_dec_wid;
		// makevectors([0, p.angles_y, 0]);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		// entity g = spawn();
		g_ = bi::spawn ().ofs ();
		// self = g;
		G->self = Ent (g_);
		// g.classname = "monster_army";
		Ent (g_).set (&qfields::classname, qstr::monster_army);
		// float slot = vr_at40_cases - 5 * floor(vr_at40_cases / 5) - 2;
		t0 = 5.0f * qbi::floor (G->vr_at40_cases / 5.0f);
		slot = (G->vr_at40_cases - t0) - 2.0f;
		// setorigin(g, p.origin + v_forward * 128 + v_right * (56 * slot) + '0 0 8');
		v0 = E (p)->origin + (G->v_forward * 128.0f);
		bi::setorigin (Ent (g_), (v0 + (G->v_right * (56.0f * slot))) + glm::vec3 (0.0f, 0.0f, 8.0f));
		// g.angles = [0, p.angles_y + 180, 0];
		v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + 180.0f);
		Ent (g_).set (&qfields::angles, v0);
		// g.weapon = vr_at40_code;
		Ent (g_).set (&qfields::weapon, G->vr_at40_code);
		// vr_ar_hold_roll = 1; // (as VR_ARENA_SpawnMonster spawns a wave's humanoid: its plan's weapon held)
		G->vr_ar_hold_roll = 1.0f;
		// monster_vr_grunt();
		qc::monster_vr_grunt ();
		// vr_ar_hold_roll = 0;
		G->vr_ar_hold_roll = 0.0f;
		// self = keep;
		G->self = Ent (keep);
		// name = VR_ARENA_GunName(vr_at40_row);
		name = qc::VR_ARENA_GunName (G->vr_at40_row).id ();
		// g.vr_ag_wid, g.vr_ag_prop ? "a prop in its hand" : "nothing"));
		if (E (g_)->vr_ag_prop)
		{
			ternary = qstr::a_prop_in_its_hand.id ();
		}
		else
		{
			ternary = qstr::nothing.id ();
		}
		bi::dprint (
		    bi::sprintf (qstr::arena_t40_row_g_s_code, G->vr_at40_row, name, G->vr_at40_code, E (g_)->vr_ag_wid, ternary));
		// VR_AT_Check(g.vr_ag_wid == wid && g.vr_ag_prop != world,
		t0 = E (g_)->vr_ag_wid == wid;
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_prop != G->world;
		}
		t0 = t0 && t1;
		// sprintf("%s (code %g): a grunt given it holds it", name, vr_at40_code));
		bi::sprintf (qstr::s_code_g_a_grunt_given, name, G->vr_at40_code);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_at40_g = g;
		G->vr_at40_g = Ent (g_);
		// vr_at40_at = time;
		G->vr_at40_at = G->time;
		// vr_at_step = 2;
		G->vr_at_step = 2.0f;
		// return;
		return;
	}
	// if(vr_at_step == 2) // (felled once it has started: a monster takes no damage before its first think)
	if (G->vr_at_step == 2.0f)
	{
		// entity f = vr_at40_g;
		f = G->vr_at40_g.ofs ();
		// if(f.takedamage == DAMAGE_NO && time < vr_at40_at + 2) { return; }
		t0 = E (f)->takedamage == G->cVR_OffHand;
		if (QI (t0))
		{
			t1 = G->time < (G->vr_at40_at + 2.0f);
		}
		if (t0 && t1)
		{
			return;
		}
		// vr_at40_org = f.origin;
		G->vr_at40_org = E (f)->origin;
		// T_Damage(f, p, p, f.health + 20);
		qc::T_Damage (Ent (f), Ent (p), Ent (p), E (f)->health + 20.0f);
		// if(f.health > 0 && time < vr_at40_at + 2) { return; } // (a blow it shrugged off: again next frame)
		t0 = E (f)->health > 0.0f;
		if (QI (t0))
		{
			t1 = G->time < (G->vr_at40_at + 2.0f);
		}
		if (t0 && t1)
		{
			return;
		}
		// VR_AT_Check(f.health <= 0, sprintf("%s (code %g): its grunt felled (health %g)", VR_ARENA_GunName(vr_at40_row),
		t0 = E (f)->health <= 0.0f;
		I (OFS_RETURN) = qc::VR_ARENA_GunName (G->vr_at40_row).id ();
		// vr_at40_code, f.health));
		bi::sprintf (qstr::s_code_g_its_grunt_felled, F (OFS_RETURN), G->vr_at40_code, E (f)->health);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_at40_at = time;
		G->vr_at40_at = G->time;
		// vr_at_step = 1;
		G->vr_at_step = 1.0f;
		// return;
		return;
	}
	// name = VR_ARENA_GunName(vr_at40_row);
	name = qc::VR_ARENA_GunName (G->vr_at40_row).id ();
	// if(vr_at_step == 3) // (a gun: its trigger held a frame at a time until it fires, as a hand holds it)
	if (G->vr_at_step == 3.0f)
	{
		// self = p;
		G->self = Ent (p);
		// W_Attack();
		qc::W_Attack ();
		// self = keep;
		G->self = Ent (keep);
		// float now = VRGetEntWeaponClip(p, cVR_MainHand);
		now = qc::VRGetEntWeaponClip (Ent (p), G->TRUE_);
		// if(now >= vr_at40_clip && time < vr_at40_at + 1.5) { return; }
		t0 = now >= G->vr_at40_clip;
		if (QI (t0))
		{
			t1 = G->time < (G->vr_at40_at + 1.5f);
		}
		if (t0 && t1)
		{
			return;
		}
		// dprint(sprintf("arena: t40 %s: fired, %g -> %g rounds\n", name, vr_at40_clip, now));
		bi::dprint (bi::sprintf (qstr::arena_t40_s_fired_g_g, name, G->vr_at40_clip, now));
		// VR_AT_Check(now < vr_at40_clip, sprintf("%s fires in the player's hand (%g -> %g rounds)", name, vr_at40_clip, now));
		t0 = now < G->vr_at40_clip;
		bi::sprintf (qstr::s_fires_in_the_player_s, name, G->vr_at40_clip, now);
		qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(now < vr_at40_clip) { vr_at40_taken = vr_at40_taken + 1; }
		if (now < G->vr_at40_clip)
		{
			G->vr_at40_taken = G->vr_at40_taken + 1.0f;
		}
		// VRSetEntWeapon(p, cVR_MainHand, WID_FIST);
		qc::VRSetEntWeapon (Ent (p), G->TRUE_, 0.0f);
		// vr_at_step = 0;
		G->vr_at_step = 0.0f;
		// return;
		return;
	}
	// VR_AG_Decode(vr_at40_code);
	qc::VR_AG_Decode (G->vr_at40_code);
	// float want = vr_ag_dec_wid;
	want = G->vr_ag_dec_wid;
	// float wantFlags = vr_ag_dec_flags;
	wantFlags = G->vr_ag_dec_flags;
	// entity w = world;
	w = G->world.ofs ();
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.weapon == want) && (vlen(e.origin - vr_at40_org) < 320)) { w = e; }
		t0 = E (e)->weapon == want;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - G->vr_at40_org) < 320.0f;
		}
		if (t0 && t1)
		{
			w = e;
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// if(!w && time < vr_at40_at + 2) { return; }
	if (QCPP_ENOT (w) && G->time < (G->vr_at40_at + 2.0f))
	{
		return;
	}
	// vr_at_step = 0;
	G->vr_at_step = 0.0f;
	// VR_AT_Check(w != world, sprintf("%s (code %g): dropped, it lies on the floor", name, vr_at40_code));
	t0 = w != G->world.ofs ();
	bi::sprintf (qstr::s_code_g_dropped_it_lies, name, G->vr_at40_code);
	qc::VR_AT_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(!w) { return; }
	if (!w)
	{
		return;
	}
	// self = p;
	G->self = Ent (p);
	// VR_ClassTest_Take(w);
	qc::VR_ClassTest_Take (Ent (w));
	// self = keep;
	G->self = Ent (keep);
	// float held = VRGetEntWeapon(p, cVR_MainHand);
	t0 = E (p)->weapon;
	held = t0 + (E (p)->weapon2 * 0.0f);
	// float flags = VRGetEntWeaponFlags(p, cVR_MainHand);
	t2 = E (p)->weaponflags;
	flags = t2 + (E (p)->weaponflags2 * 0.0f);
	// float kindMask = QVR_WPNFLAG_SWORD_KIND | QVR_WPNFLAG_USE_SECONDARY_AMMO;
	kindMask = 3841.0f;
	// float ok = ((held == want) && ((want != WID_SWORD) || ((flags & kindMask) == (wantFlags & kindMask))));
	t4 = held == want;
	if (QI (t4))
	{
		t5 = want != 13.0f || (float)((int)flags & (int)kindMask) == (float)((int)wantFlags & (int)kindMask);
	}
	ok = t4 && t5;
	// VR_AT_Check(ok, sprintf("%s (code %g): taken, the main hand holds it (weapon %g flags %g)", name, vr_at40_code, held, flags));
	bi::sprintf (qstr::s_code_g_taken_the_main, name, G->vr_at40_code, held, flags);
	qc::VR_AT_Check (ok, Str (QI (F (OFS_RETURN))));
	// float cls = VR_AG_Class(want);
	cls_ = qc::VR_AG_Class (want);
	// if(ok && (cls != VR_AG_CLASS_MELEE) && (cls != VR_AG_CLASS_FISTS))
	if ((ok && (cls_ != 1.0f)) && (cls_ != 0.0f))
	{
		// vr_at40_clip = VRGetEntWeaponClip(p, cVR_MainHand);
		G->vr_at40_clip = qc::VRGetEntWeaponClip (Ent (p), G->TRUE_);
		// dprint(sprintf("arena: t40 %s: taken with %g rounds in it\n", name, vr_at40_clip));
		bi::dprint (bi::sprintf (qstr::arena_t40_s_taken_with_g, name, G->vr_at40_clip));
		// VR_AT_Check(vr_at40_clip > 0, sprintf("%s: it comes loaded (%g)", name, vr_at40_clip));
		t4 = G->vr_at40_clip > 0.0f;
		bi::sprintf (qstr::s_it_comes_loaded_g, name, G->vr_at40_clip);
		qc::VR_AT_Check (t4, Str (QI (F (OFS_RETURN))));
		// p.attack_finished = 0;
		Ent (p).set (&qfields::attack_finished, 0.0f);
		// vr_at40_at = time;
		G->vr_at40_at = G->time;
		// vr_at_step = 3;
		G->vr_at_step = 3.0f;
		// return;
		return;
	}
	// if(ok) { vr_at40_taken = vr_at40_taken + 1; }
	if (ok != 0.0f)
	{
		G->vr_at40_taken = G->vr_at40_taken + 1.0f;
	}
	// VRSetEntWeapon(p, cVR_MainHand, WID_FIST);
	qc::VRSetEntWeapon (Ent (p), G->TRUE_, 0.0f);
	// }
}

// vr_arena_test.qc:5213
void VR_ARENA_Test_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Test_Frame);
	float c;
	int ternary;
	bool t0;
	// float c = cvar_hget(cvarh_vr_arena_test);
	c = qbi::cvar_hget (G->cvarh_vr_arena_test);
	// if(c == 0)
	if (c == 0.0f)
	{
		// if(vr_at_case) { VR_AT_Restore(); VR_AT_DirBack(); VR_AT_SetSkill(vr_at_skill0); vr_at_case = 0; dprint("arena: test stopped\n"); }
		if (G->vr_at_case != 0.0f)
		{
			qc::VR_AT_Restore ();
			qc::VR_AT_DirBack ();
			qc::VR_AT_SetSkill (G->vr_at_skill0);
			G->vr_at_case = 0.0f;
			bi::dprint (qstr::arena_test_stopped_nl);
		}
		// return;
		return;
	}
	// if(vr_at_case == 0)
	if (G->vr_at_case == 0.0f)
	{
		// vr_at_case = c;
		G->vr_at_case = c;
		// VR_Test_BeginFlags("arena", VR_TEST_QUIET);
		qc::VR_Test_BeginFlags (qstr::arena, G->VR_ATT_DAGGER_);
		// vr_at_step = 0;
		G->vr_at_step = 0.0f;
		// vr_at_until = time + 30;
		G->vr_at_until = G->time + 30.0f;
		// VR_AT_Save();
		qc::VR_AT_Save ();
		// vr_at_skill0 = cvar_hget(cvarh_skill);
		G->vr_at_skill0 = qbi::cvar_hget (G->cvarh_skill);
		// VR_AT_SetDefaults();
		qc::VR_AT_SetDefaults ();
		// vr_at_dir0 = ar_dir;
		G->vr_at_dir0 = G->ar_dir;
		// if(VR_AT_Classic(c)) { ar_dir = 0; } // (the classic waves: the tests' numbers are theirs)
		t0 = qc::VR_AT_Classic (c) != 0.0f;
		if (t0)
		{
			G->ar_dir = 0.0f;
		}
		// dprint(sprintf("arena: test %g begin (%s director)\n", c, VR_ARENA_DirOn() ? "budget" : "classic"));
		t0 = qc::VR_ARENA_DirOn () != 0.0f;
		if (t0)
		{
			ternary = qstr::budget.id ();
		}
		else
		{
			ternary = qstr::classic.id ();
		}
		bi::dprint (bi::sprintf (qstr::arena_test_g_begin_s_director, c, ternary));
		// if(c == 1)
		if (c == 1.0f)
		{
			// VR_AT_Plans();
			qc::VR_AT_Plans ();
			// VR_AT_HookCheck();
			qc::VR_AT_HookCheck ();
			// VR_AT_End();
			qc::VR_AT_End ();
			// return;
			return;
		}
		// if(c == 2) { VR_AT2_Begin(); return; }
		if (c == 2.0f)
		{
			qc::VR_AT2_Begin ();
			return;
		}
		// if(c == 3) { VR_AT3_Begin(); return; }
		if (c == 3.0f)
		{
			qc::VR_AT3_Begin ();
			return;
		}
		// if(c == 4) { VR_AT4_Begin(); return; }
		if (c == 4.0f)
		{
			qc::VR_AT4_Begin ();
			return;
		}
		// if(c == 5) { VR_AT5_Begin(); return; }
		if (c == 5.0f)
		{
			qc::VR_AT5_Begin ();
			return;
		}
		// if(c == 6) { VR_AT6_Begin(); return; }
		if (c == 6.0f)
		{
			qc::VR_AT6_Begin ();
			return;
		}
		// if(c == 7) { VR_AT7_Begin(); return; }
		if (c == 7.0f)
		{
			qc::VR_AT7_Begin ();
			return;
		}
		// if(c == 8) { VR_AT8_Begin(); return; }
		if (c == 8.0f)
		{
			qc::VR_AT8_Begin ();
			return;
		}
		// if(c == 9) { VR_AT9_Begin(); return; }
		if (c == 9.0f)
		{
			qc::VR_AT9_Begin ();
			return;
		}
		// if(c == 10) { VR_AT10_Begin(); return; }
		if (c == 10.0f)
		{
			qc::VR_AT10_Begin ();
			return;
		}
		// if(c == 11) { VR_AT11_Begin(); return; }
		if (c == 11.0f)
		{
			qc::VR_AT11_Begin ();
			return;
		}
		// if(c == 12) { VR_AT12_Run(); return; }
		if (c == 12.0f)
		{
			qc::VR_AT12_Run ();
			return;
		}
		// if(c == 13) { VR_AT13_Begin(); return; }
		if (c == 13.0f)
		{
			qc::VR_AT13_Begin ();
			return;
		}
		// if(c == 14) { VR_AT14_Begin(); return; }
		if (c == 14.0f)
		{
			qc::VR_AT14_Begin ();
			return;
		}
		// if(c == 15) { VR_AT15_Begin(); return; }
		if (c == 15.0f)
		{
			qc::VR_AT15_Begin ();
			return;
		}
		// if(c == 16) { VR_AT16_Begin(); return; }
		if (c == 16.0f)
		{
			qc::VR_AT16_Begin ();
			return;
		}
		// if(c == 17) { VR_AT17_Run(); VR_AT_End(); return; }
		if (c == 17.0f)
		{
			qc::VR_AT17_Run ();
			qc::VR_AT_End ();
			return;
		}
		// if(c == 18) { return; } // (its frame: once the strip has been)
		if (c == 18.0f)
		{
			return;
		}
		// if(c == 19) { VR_AT19_Begin(); return; }
		if (c == 19.0f)
		{
			qc::VR_AT19_Begin ();
			return;
		}
		// if(c == 30) { VR_AT30_Begin(); return; }
		if (c == 30.0f)
		{
			qc::VR_AT30_Begin ();
			return;
		}
		// if(c == 31) { VR_AT31_Run(); VR_AT_End(); return; }
		if (c == 31.0f)
		{
			qc::VR_AT31_Run ();
			qc::VR_AT_End ();
			return;
		}
		// if(c == 32) { VR_AT32_Begin(); return; }
		if (c == 32.0f)
		{
			qc::VR_AT32_Begin ();
			return;
		}
		// if(c == 33) { VR_AT33_Run(); VR_AT_End(); return; }
		if (c == 33.0f)
		{
			qc::VR_AT33_Run ();
			qc::VR_AT_End ();
			return;
		}
		// if(c == 34) { VR_AT34_Run(); VR_AT_End(); return; }
		if (c == 34.0f)
		{
			qc::VR_AT34_Run ();
			qc::VR_AT_End ();
			return;
		}
		// if(c == 35) { VR_AT35_Begin(); return; }
		if (c == 35.0f)
		{
			qc::VR_AT35_Begin ();
			return;
		}
		// if(c == 36) { VR_AT36_Begin(); return; }
		if (c == 36.0f)
		{
			qc::VR_AT36_Begin ();
			return;
		}
		// if(c == 37) { VR_AT37_Begin(); return; }
		if (c == 37.0f)
		{
			qc::VR_AT37_Begin ();
			return;
		}
		// if(c == 38) { VR_AT38_Begin(); return; }
		if (c == 38.0f)
		{
			qc::VR_AT38_Begin ();
			return;
		}
		// if(c == 39) { VR_AT39_Begin(); return; }
		if (c == 39.0f)
		{
			qc::VR_AT39_Begin ();
			return;
		}
		// if(c == 40) { VR_AT40_Begin(); return; }
		if (c == 40.0f)
		{
			qc::VR_AT40_Begin ();
			return;
		}
		// if(c == 41) { VR_AT41_Begin(); return; }
		if (c == 41.0f)
		{
			qc::VR_AT41_Begin ();
			return;
		}
		// if(c == 42) { VR_AT42_Begin(); return; }
		if (c == 42.0f)
		{
			qc::VR_AT42_Begin ();
			return;
		}
		// if(c == 43) { VR_AT43_Begin(); return; }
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
		// VR_AT_Check(FALSE, "no such arena test");
		qc::VR_AT_Check (G->cVR_OffHand, qstr::no_such_arena_test);
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// if(vr_at_case != c) { return; } // (a different case asked for while one runs: the running one finishes)
	if (G->vr_at_case != c)
	{
		return;
	}
	// if(time > vr_at_until)
	if (G->time > G->vr_at_until)
	{
		// VR_AT_Check(FALSE, "the test timed out");
		qc::VR_AT_Check (G->cVR_OffHand, qstr::the_test_timed_out);
		// VR_AT_End();
		qc::VR_AT_End ();
		// return;
		return;
	}
	// if(vr_at_case == 2) { VR_AT2_Frame(); return; }
	if (G->vr_at_case == 2.0f)
	{
		qc::VR_AT2_Frame ();
		return;
	}
	// if(vr_at_case == 3) { VR_AT3_Frame(); return; }
	if (G->vr_at_case == 3.0f)
	{
		qc::VR_AT3_Frame ();
		return;
	}
	// if(vr_at_case == 4) { VR_AT4_Frame(); return; }
	if (G->vr_at_case == 4.0f)
	{
		qc::VR_AT4_Frame ();
		return;
	}
	// if(vr_at_case == 5) { VR_AT5_Frame(); return; }
	if (G->vr_at_case == 5.0f)
	{
		qc::VR_AT5_Frame ();
		return;
	}
	// if(vr_at_case == 6) { VR_AT6_Frame(); return; }
	if (G->vr_at_case == 6.0f)
	{
		qc::VR_AT6_Frame ();
		return;
	}
	// if(vr_at_case == 7) { VR_AT7_Frame(); return; }
	if (G->vr_at_case == 7.0f)
	{
		qc::VR_AT7_Frame ();
		return;
	}
	// if(vr_at_case == 8) { VR_AT8_Frame(); return; }
	if (G->vr_at_case == 8.0f)
	{
		qc::VR_AT8_Frame ();
		return;
	}
	// if(vr_at_case == 9) { VR_AT9_Frame(); return; }
	if (G->vr_at_case == 9.0f)
	{
		qc::VR_AT9_Frame ();
		return;
	}
	// if(vr_at_case == 10) { VR_AT10_Frame(); return; }
	if (G->vr_at_case == 10.0f)
	{
		qc::VR_AT10_Frame ();
		return;
	}
	// if(vr_at_case == 11) { VR_AT11_Frame(); return; }
	if (G->vr_at_case == 11.0f)
	{
		qc::VR_AT11_Frame ();
		return;
	}
	// if(vr_at_case == 12) { VR_AT12_Frame(); return; }
	if (G->vr_at_case == 12.0f)
	{
		qc::VR_AT12_Frame ();
		return;
	}
	// if(vr_at_case == 13) { VR_AT13_Frame(); return; }
	if (G->vr_at_case == 13.0f)
	{
		qc::VR_AT13_Frame ();
		return;
	}
	// if(vr_at_case == 14) { VR_AT14_Frame(); return; }
	if (G->vr_at_case == 14.0f)
	{
		qc::VR_AT14_Frame ();
		return;
	}
	// if(vr_at_case == 15) { VR_AT15_Frame(); return; }
	if (G->vr_at_case == 15.0f)
	{
		qc::VR_AT15_Frame ();
		return;
	}
	// if(vr_at_case == 16) { VR_AT16_Frame(); return; }
	if (G->vr_at_case == 16.0f)
	{
		qc::VR_AT16_Frame ();
		return;
	}
	// if(vr_at_case == 18) { VR_AT18_Frame(); return; }
	if (G->vr_at_case == 18.0f)
	{
		qc::VR_AT18_Frame ();
		return;
	}
	// if(vr_at_case == 19) { VR_AT19_Frame(); return; }
	if (G->vr_at_case == 19.0f)
	{
		qc::VR_AT19_Frame ();
		return;
	}
	// if(vr_at_case == 30) { VR_AT30_Frame(); return; }
	if (G->vr_at_case == 30.0f)
	{
		qc::VR_AT30_Frame ();
		return;
	}
	// if(vr_at_case == 32) { VR_AT32_Frame(); return; }
	if (G->vr_at_case == 32.0f)
	{
		qc::VR_AT32_Frame ();
		return;
	}
	// if(vr_at_case == 35) { VR_AT35_Frame(); return; }
	if (G->vr_at_case == 35.0f)
	{
		qc::VR_AT35_Frame ();
		return;
	}
	// if(vr_at_case == 36) { VR_AT36_Frame(); return; }
	if (G->vr_at_case == 36.0f)
	{
		qc::VR_AT36_Frame ();
		return;
	}
	// if(vr_at_case == 37) { VR_AT37_Frame(); return; }
	if (G->vr_at_case == 37.0f)
	{
		qc::VR_AT37_Frame ();
		return;
	}
	// if(vr_at_case == 38) { VR_AT38_Frame(); return; }
	if (G->vr_at_case == 38.0f)
	{
		qc::VR_AT38_Frame ();
		return;
	}
	// if(vr_at_case == 39) { VR_AT39_Frame(); return; }
	if (G->vr_at_case == 39.0f)
	{
		qc::VR_AT39_Frame ();
		return;
	}
	// if(vr_at_case == 40) { VR_AT40_Frame(); return; }
	if (G->vr_at_case == 40.0f)
	{
		qc::VR_AT40_Frame ();
		return;
	}
	// if(vr_at_case == 41) { VR_AT41_Frame(); return; }
	if (G->vr_at_case == 41.0f)
	{
		qc::VR_AT41_Frame ();
		return;
	}
	// if(vr_at_case == 42) { VR_AT42_Frame(); return; }
	if (G->vr_at_case == 42.0f)
	{
		qc::VR_AT42_Frame ();
		return;
	}
	// if(vr_at_case == 43) { VR_AT43_Frame(); return; }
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
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_VR_AT_CVARS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_AT_CVARS (F (OFS_PARM0));
}
void ArraySet_vr_at_keep ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_at_keep (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_at_keep ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_at_keep (F (OFS_PARM0));
}
void ArraySet_vr_at12_first ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_at12_first (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_at12_ntr ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_at12_ntr (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_at12_npool ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_at12_npool (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_at12_cnt ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_at12_cnt (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_at12_cnt ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_at12_cnt (F (OFS_PARM0));
}
void ArrayGet_vr_at12_first ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_at12_first (F (OFS_PARM0));
}
void ArrayGet_vr_at12_npool ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_at12_npool (F (OFS_PARM0));
}
void ArrayGet_vr_at12_ntr ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_at12_ntr (F (OFS_PARM0));
}
void ArraySet_vr_at15_pick ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_at15_pick (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_at15_pick ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_at15_pick (F (OFS_PARM0));
}
void ArraySet_at32_plan ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at32_plan (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_at32_seen ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at32_seen (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_at32_plan ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at32_plan (F (OFS_PARM0));
}
void ArrayGet_at32_seen ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at32_seen (F (OFS_PARM0));
}
void ArraySet_at36_sum_level ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at36_sum_level (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_at36_sum_arrive ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at36_sum_arrive (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_at36_sum_stall ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at36_sum_stall (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_at36_capped ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at36_capped (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_at36_nolevel ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at36_nolevel (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_at36_sum_level ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at36_sum_level (F (OFS_PARM0));
}
void ArrayGet_at36_sum_arrive ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at36_sum_arrive (F (OFS_PARM0));
}
void ArrayGet_at36_sum_stall ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at36_sum_stall (F (OFS_PARM0));
}
void ArrayGet_at36_capped ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at36_capped (F (OFS_PARM0));
}
void ArrayGet_at36_nolevel ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at36_nolevel (F (OFS_PARM0));
}
void ArraySet_at41_sum_level ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at41_sum_level (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_at41_sum_arrive ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at41_sum_arrive (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_at41_sum_stall ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at41_sum_stall (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_at41_capped ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_at41_capped (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_at41_sum_level ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at41_sum_level (F (OFS_PARM0));
}
void ArrayGet_at41_sum_arrive ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at41_sum_arrive (F (OFS_PARM0));
}
void ArrayGet_at41_sum_stall ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at41_sum_stall (F (OFS_PARM0));
}
void ArrayGet_at41_capped ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_at41_capped (F (OFS_PARM0));
}
void ArraySet_vr_at42_wid ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_at42_wid (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_at42_g ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_at42_g (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_at42_g ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_at42_g (F (OFS_PARM0));
}
void ArrayGet_vr_at42_wid ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_at42_wid (F (OFS_PARM0));
}
void ArraySet_vr_at42_at ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_at42_at (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_at42_at ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_at42_at (F (OFS_PARM0));
}
void VR_AT_Save ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_Save ();
	QCPP_DONEG ();
}
void VR_AT_Restore ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_Restore ();
	QCPP_DONEG ();
}
void VR_AT_SetSkill ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_SetSkill (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT_SetDefaults ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_SetDefaults ();
	QCPP_DONEG ();
}
void VR_AT_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_Check (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AT_Classic ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_Classic (F (OFS_PARM0));
}
void VR_AT_DirBack ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_DirBack ();
	QCPP_DONEG ();
}
void VR_AT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_End ();
	QCPP_DONEG ();
}
void VR_AT_CountKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_CountKind (F (OFS_PARM0));
}
void VR_AT_IsHumanoid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_IsHumanoid (F (OFS_PARM0));
}
void VR_AT_HumanoidMaxTier ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_HumanoidMaxTier ();
}
void VR_AT_HumanoidCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_HumanoidCount ();
}
void VR_AT_BossCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_BossCount ();
}
void VR_AT_GunCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_GunCount (F (OFS_PARM0));
}
void VR_AT_OffSchedule ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_OffSchedule (F (OFS_PARM0));
}
void VR_AT_GunSum ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_GunSum ();
}
void VR_AT_Plans ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_Plans ();
	QCPP_DONEG ();
}
void VR_AT_InUse ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_InUse (Ent (I (OFS_PARM0)));
}
void VR_AT_HookCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_HookCheck ();
	QCPP_DONEG ();
}
void VR_AT2_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT2_Begin ();
	QCPP_DONEG ();
}
void VR_AT_KillOne ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_KillOne (F (OFS_PARM0));
}
void VR_AT2_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT2_Frame ();
	QCPP_DONEG ();
}
void VR_AT3_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT3_Begin ();
	QCPP_DONEG ();
}
void VR_AT3_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT3_Frame ();
	QCPP_DONEG ();
}
void VR_AT_FloorUnder ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_FloorUnder (QV (OFS_PARM0));
}
void VR_AT4_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT4_Begin ();
	QCPP_DONEG ();
}
void VR_AT4_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT4_Frame ();
	QCPP_DONEG ();
}
void VR_AT5_Factor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT5_Factor ();
}
void VR_AT5_FactorAt ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_FactorAt (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), Str (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void VR_AT5_PlanSize ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT5_PlanSize (F (OFS_PARM0));
}
void VR_AT5_PlanSizes ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_PlanSizes (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), Str (I (OFS_PARM5)));
	QCPP_DONEG ();
}
void VR_AT5_Caps ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_Caps (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_AT5_Gate ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_Gate (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), Str (I (OFS_PARM5)));
	QCPP_DONEG ();
}
void VR_AT5_Unarmed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT5_Unarmed ();
}
void VR_AT5_Early ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_Early ();
	QCPP_DONEG ();
}
void VR_AT5_Bestiary ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_Bestiary ();
	QCPP_DONEG ();
}
void VR_AT5_ObeyGates ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_ObeyGates (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT5_PlanBosses ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT5_PlanBosses (F (OFS_PARM0));
}
void VR_AT5_BossPlan ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_BossPlan (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_AT5_Bosses ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_Bosses ();
	QCPP_DONEG ();
}
void VR_AT5_ArmourGap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT5_ArmourGap ();
}
void VR_AT5_OfferDupes ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT5_OfferDupes (F (OFS_PARM0));
}
void VR_AT5_Supplies ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_Supplies ();
	QCPP_DONEG ();
}
void VR_AT5_BossWave ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_BossWave ();
	QCPP_DONEG ();
}
void VR_AT5_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_Frame ();
	QCPP_DONEG ();
}
void VR_AT5_Scaling ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_Scaling ();
	QCPP_DONEG ();
}
void VR_AT5_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT5_Begin ();
	QCPP_DONEG ();
}
void VR_AT_LyingBodies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_LyingBodies ();
}
void VR_AT_FoeGuns ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_FoeGuns ();
}
void VR_AT_Live ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_Live (Ent (I (OFS_PARM0)));
}
void VR_AT6_Edicts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT6_Edicts ();
}
void VR_AT6_CountClass ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT6_CountClass (Str (I (OFS_PARM0)));
}
void VR_AT6_Drops ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT6_Drops ();
}
void VR_AT6_Bodies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT6_Bodies ();
}
void VR_AT6_Stuck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT6_Stuck ();
}
void VR_AT6_Passing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT6_Passing (F (OFS_PARM0));
}
void VR_AT_GunBad ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_GunBad (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AT_GunScan ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_GunScan ();
	QCPP_DONEG ();
}
void VR_AT6_KillOne ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT6_KillOne (F (OFS_PARM0));
}
void VR_AT6_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT6_Begin ();
	QCPP_DONEG ();
}
void VR_AT6_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT6_Finish ();
	QCPP_DONEG ();
}
void VR_AT6_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT6_Frame ();
	QCPP_DONEG ();
}
void VR_AT7_Body ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT7_Body ().ofs ();
}
void VR_AT7_Drop ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT7_Drop (F (OFS_PARM0), Str (I (OFS_PARM1))).ofs ();
}
void VR_AT7_Gun ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT7_Gun (Ent (I (OFS_PARM0))).ofs ();
}
void VR_AT7_PutAway ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT7_PutAway (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AT7_Guns ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT7_Guns (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AT7_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT7_Begin ();
	QCPP_DONEG ();
}
void VR_AT7_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT7_Frame ();
	QCPP_DONEG ();
}
void VR_AT8_Bodies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT8_Bodies ();
}
void VR_AT8_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT8_Begin ();
	QCPP_DONEG ();
}
void VR_AT8_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT8_Frame ();
	QCPP_DONEG ();
}
void VR_AT9_Wave ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT9_Wave (F (OFS_PARM0));
}
void VR_AT9_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT9_Next ();
	QCPP_DONEG ();
}
void VR_AT9_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT9_Begin ();
	QCPP_DONEG ();
}
void VR_AT9_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT9_Frame ();
	QCPP_DONEG ();
}
void VR_AT10_Plates ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT10_Plates (F (OFS_PARM0));
}
void VR_AT10_Cell ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT10_Cell (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AT10_Gates ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT10_Gates ();
	QCPP_DONEG ();
}
void VR_AT10_Tables ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT10_Tables (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT10_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT10_Begin ();
	QCPP_DONEG ();
}
void VR_AT10_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT10_Frame ();
	QCPP_DONEG ();
}
void VR_AT11_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT11_Wid (F (OFS_PARM0));
}
void VR_AT11_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT11_Name (F (OFS_PARM0)).id ();
}
void VR_AT11_Lying ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT11_Lying (F (OFS_PARM0));
}
void VR_AT11_Clear ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT11_Clear (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT11_Foe ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT11_Foe (QV (OFS_PARM0)).ofs ();
}
void VR_AT11_Eligible ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT11_Eligible (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AT11_Drops ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT11_Drops (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AT11_Plans ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT11_Plans ();
	QCPP_DONEG ();
}
void VR_AT11_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT11_Begin ();
	QCPP_DONEG ();
}
void VR_AT11_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT11_Frame ();
	QCPP_DONEG ();
}
void VR_AT12_SkillBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT12_SkillBegin (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT12_Count ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT12_Count ();
	QCPP_DONEG ();
}
void VR_AT12_Seed ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT12_Seed (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AT12_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT12_Finish (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT12_SkillAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT12_SkillAt (F (OFS_PARM0));
}
void VR_AT12_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT12_Run ();
	QCPP_DONEG ();
}
void VR_AT12_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT12_Frame ();
	QCPP_DONEG ();
}
void VR_AT13_Wave ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT13_Wave (F (OFS_PARM0));
}
void VR_AT13_Blocker ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT13_Blocker (QV (OFS_PARM0)).ofs ();
}
void VR_AT13_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT13_Next ();
	QCPP_DONEG ();
}
void VR_AT13_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT13_Begin ();
	QCPP_DONEG ();
}
void VR_AT13_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT13_Frame ();
	QCPP_DONEG ();
}
void VR_AT14_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT14_Begin ();
	QCPP_DONEG ();
}
void VR_AT14_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT14_Frame ();
	QCPP_DONEG ();
}
void VR_AT15_Picks ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT15_Picks (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AT15_OnPlace ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT15_OnPlace (QV (OFS_PARM0));
}
void VR_AT15_Places ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT15_Places ();
	QCPP_DONEG ();
}
void VR_AT15_Clear ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT15_Clear ();
	QCPP_DONEG ();
}
void VR_AT15_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT15_Begin ();
	QCPP_DONEG ();
}
void VR_AT15_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT15_Frame ();
	QCPP_DONEG ();
}
void VR_AT16_Marks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT16_Marks (F (OFS_PARM0));
}
void VR_AT16_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT16_Begin ();
	QCPP_DONEG ();
}
void VR_AT16_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT16_Frame ();
	QCPP_DONEG ();
}
void VR_AT17_Wall ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT17_Wall (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), Str (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void VR_AT17_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT17_Run ();
	QCPP_DONEG ();
}
void VR_AT18_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT18_Check ();
	QCPP_DONEG ();
}
void VR_AT18_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT18_Frame ();
	QCPP_DONEG ();
}
void VR_AT19_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT19_Begin ();
	QCPP_DONEG ();
}
void VR_AT19_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT19_Frame ();
	QCPP_DONEG ();
}
void VR_AT30_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT30_Begin ();
	QCPP_DONEG ();
}
void VR_AT30_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT30_Frame ();
	QCPP_DONEG ();
}
void VR_AT31_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT31_Run ();
	QCPP_DONEG ();
}
void VR_AT32_ClassRow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT32_ClassRow (Str (I (OFS_PARM0)));
}
void VR_AT32_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT32_Begin ();
	QCPP_DONEG ();
}
void VR_AT32_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT32_Frame ();
	QCPP_DONEG ();
}
void VR_AT33_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT33_Run ();
	QCPP_DONEG ();
}
void VR_AT34_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT34_Run ();
	QCPP_DONEG ();
}
void VR_AT35_Block ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT35_Block (QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void VR_AT35_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT35_Spawn ();
	QCPP_DONEG ();
}
void VR_AT35_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT35_Next ();
	QCPP_DONEG ();
}
void VR_AT35_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT35_Begin ();
	QCPP_DONEG ();
}
void VR_AT35_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT35_Frame ();
	QCPP_DONEG ();
}
void VR_AT36_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT36_Kind (F (OFS_PARM0));
}
void VR_AT36_Floor ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AT36_Floor (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AT36_Where ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT36_Where (QV (OFS_PARM0)).id ();
}
void VR_AT36_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT36_Begin ();
	QCPP_DONEG ();
}
void VR_AT36_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT36_Spawn ();
	QCPP_DONEG ();
}
void VR_AT36_Close ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT36_Close (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT36_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT36_Frame ();
	QCPP_DONEG ();
}
void VR_AT41_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT41_Kind (F (OFS_PARM0));
}
void VR_AT41_Turn ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AT41_Turn (QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_AT41_Top ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AT41_Top (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AT41_Floor ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AT41_Floor (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AT41_SkipKinds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT41_SkipKinds ();
}
void VR_AT41_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT41_Begin ();
	QCPP_DONEG ();
}
void VR_AT41_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT41_Spawn ();
	QCPP_DONEG ();
}
void VR_AT41_Close ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT41_Close (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT41_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT41_Frame ();
	QCPP_DONEG ();
}
void VR_AT43_Crate ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT43_Crate (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AT43_Clear ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT43_Clear ();
	QCPP_DONEG ();
}
void VR_AT43_Pile ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT43_Pile ();
	QCPP_DONEG ();
}
void VR_AT43_Props ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT43_Props ();
	QCPP_DONEG ();
}
void VR_AT43_Marks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT43_Marks ();
}
void VR_AT43_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT43_Spawn ();
	QCPP_DONEG ();
}
void VR_AT43_Close ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT43_Close (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT43_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT43_Begin ();
	QCPP_DONEG ();
}
void VR_AT43_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT43_Frame ();
	QCPP_DONEG ();
}
void VR_Infect_TestOne ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Infect_TestOne (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AT37_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT37_Hold (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_AT37_Row ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT37_Row (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AT38_Board ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT38_Board ().id ();
}
void VR_AT38_Text ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT38_Text (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5))
	                     .id ();
}
void VR_AT38_Fight ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT38_Fight (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4)).id ();
}
void VR_AT38_Read ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT38_Read (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_AT38_Wave ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT38_Wave ();
}
void VR_AT38_Mid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT38_Mid ();
}
void VR_AT38_Time ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT38_Time ();
}
void VR_AT38_Score ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT38_Score ();
}
void VR_AT38_Bar ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT38_Bar ();
}
void VR_AT38_Keep ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT38_Keep ();
	QCPP_DONEG ();
}
void VR_AT38_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT38_Begin ();
	QCPP_DONEG ();
}
void VR_AT38_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT38_Frame ();
	QCPP_DONEG ();
}
void VR_AT37_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT37_Begin ();
	QCPP_DONEG ();
}
void VR_AT37_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT37_Finish ();
	QCPP_DONEG ();
}
void VR_AT37_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT37_Frame ();
	QCPP_DONEG ();
}
void VR_AT39_Read ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT39_Read (F (OFS_PARM0));
}
void VR_AT39_Hand ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT39_Hand (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT39_Shown ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT39_Shown (Str (I (OFS_PARM0)));
}
void VR_AT39_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT39_Begin ();
	QCPP_DONEG ();
}
void VR_AT39_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT39_Frame ();
	QCPP_DONEG ();
}
void VR_AT42_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT42_Begin ();
	QCPP_DONEG ();
}
void VR_AT42_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT42_Frame ();
	QCPP_DONEG ();
}
void VR_AT40_Next ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT40_Next ();
}
void VR_AT40_ClearDrops ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT40_ClearDrops ();
	QCPP_DONEG ();
}
void VR_AT40_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT40_Begin ();
	QCPP_DONEG ();
}
void VR_AT40_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT40_Frame ();
	QCPP_DONEG ();
}
void VR_ARENA_Test_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_Test_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
