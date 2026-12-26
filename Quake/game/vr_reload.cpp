// vr_reload.cpp -- the game code of QuakeC's vr_reload.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "vr/vr_game_values.hpp"
#include "vr/vr_reload_geometry.hpp"
#include "game_rt.h"
#include "vr/vr_shared_world.hpp"
#include "vr/vr_connection.hpp"
#include "decls/vr_reload.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_reload.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr_mpwpnhands.h"
#include "../vr/cvars/vr_cvars_mp.hpp"

namespace
{
constexpr int twoHandAiming = 1 << 5;
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int vr_pouch_kind = 1862;
constexpr int vr_reload_sec = 1853;
constexpr int vr_reload_tried = 1873;
constexpr int vr_ammo_passing = 1851;
constexpr int vr_ammo_pass = 1849;
constexpr int vr_pouch_touch = 1906;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Reload_Precache = 1361;
constexpr int VR_Reload_Immersive = 1362;
constexpr int VR_Reload_ImmersiveFor = 1363;
constexpr int VR_Reload_ImmersiveForInst = 1364;
constexpr int VR_Reload_UsesMag = 1365;
constexpr int VR_Reload_IsFront = 1366;
constexpr int VR_Reload_ManualForInst = 1367;
constexpr int VR_Reload_ManualFor = 1368;
constexpr int VR_Reload_ManualInHand = 1369;
constexpr int VR_Reload_SsgIsOpen = 1370;
constexpr int VR_Reload_SsgBreaks = 1371;
constexpr int VR_Reload_SsgSpentOf = 1372;
constexpr int VR_Reload_SsgFired = 1373;
constexpr int VR_Reload_MagModel = 1374;
constexpr int VR_Reload_MagIn = 1375;
constexpr int VR_Reload_AmmoFor = 1376;
constexpr int VR_Reload_AmmoByMag = 1377;
constexpr int VR_Reload_KindAid = 1378;
constexpr int VR_Reload_GunTakesAid = 1379;
constexpr int VR_Reload_TakeKind = 1380;
constexpr int VR_Reload_PouchLeftHalf = 1381;
constexpr int VR_Reload_HasMagBox = 1382;
constexpr int VR_Reload_MagBoxPos = 1383;
constexpr int VR_Reload_MagBoxUp = 1384;
constexpr int VR_Reload_MagDist = 1385;
constexpr int VR_Reload_MagLineDist = 1386;
constexpr int VR_Reload_Haptic = 1387;
constexpr int VR_Reload_Sound = 1388;
constexpr int VR_Reload_ShellInSound = 1389;
constexpr int VR_Reload_SecondShellThink = 1390;
constexpr int VR_Reload_ShellsIn = 1391;
constexpr int VR_Reload_Log = 1392;
constexpr int VR_Reload_AmmoChanged = 1393;
constexpr int VR_Reload_IsRound = 1394;
constexpr int VR_Reload_MagEmpty = 1395;
constexpr int VR_Reload_NextRound = 1396;
constexpr int VR_Reload_Desc = 1397;
constexpr int VR_Reload_AtPouch = 1398;
constexpr int VR_Reload_MagNailFrame = 1399;
constexpr int VR_Reload_SetModel = 1400;
constexpr int VR_Reload_IsSpentMag = 1401;
constexpr int VR_Reload_RefundFits = 1402;
constexpr int VR_Reload_Refund = 1403;
constexpr int VR_Reload_RoundUse = 1404;
constexpr int VR_Reload_Impact = 1405;
constexpr int VR_Reload_Lose = 1406;
constexpr int VR_Reload_CellSparks = 1407;
constexpr int VR_Reload_SmokerName = 1408;
constexpr int VR_Reload_CellSpent = 1409;
constexpr int VR_Reload_CellSmoke = 1410;
constexpr int VR_Reload_RoundThink = 1411;
constexpr int VR_Reload_MakeRoom = 1412;
constexpr int VR_Reload_RoundBoom = 1413;
constexpr int VR_Reload_MakeRound = 1414;
constexpr int VR_Reload_MarkFresh = 1415;
constexpr int VR_Reload_SeatedMagAngles = 1416;
constexpr int VR_Reload_MagOutWay = 1417;
constexpr int VR_Reload_MagFly = 1418;
constexpr int VR_Reload_Eject = 1419;
constexpr int VR_Reload_MagOutVel = 1420;
constexpr int VR_Reload_MagOutRelease = 1421;
constexpr int VR_Reload_MagOutStart = 1422;
constexpr int VR_Reload_EjectOut = 1423;
constexpr int VR_Reload_MagOutFrame = 1424;
constexpr int VR_Reload_SeatMagInto = 1425;
constexpr int VR_Reload_SeatMag = 1426;
constexpr int VR_Reload_PortRadius = 1427;
constexpr int VR_Reload_PortRadiusOf = 1428;
constexpr int VR_Reload_PortRadiusIn = 1429;
constexpr int VR_Reload_MagRadius = 1430;
constexpr int VR_Reload_MagRef = 1431;
constexpr int VR_Reload_MagFits = 1432;
constexpr int VR_Reload_MagAtWell = 1433;
constexpr int VR_Reload_KindOf = 1434;
constexpr int VR_Reload_Corded = 1435;
constexpr int VR_Reload_PlayerFrame = 1436;
constexpr int VR_Reload_PouchKind = 1437;
constexpr int VR_Reload_Take = 1438;
constexpr int VR_Reload_LetGo = 1439;
constexpr int VR_Reload_IsAmmoBox = 1440;
constexpr int VR_Reload_PouchTakesBox = 1441;
constexpr int VR_Reload_HitFrame = 1442;
constexpr int VR_Reload_SnapRate = 1443;
constexpr int VR_Reload_MagFrame = 1444;
constexpr int VR_Reload_SsgSetToggled = 1445;
constexpr int VR_Reload_SsgBreak = 1446;
constexpr int VR_Reload_SsgClose = 1447;
constexpr int VR_Reload_SsgHit = 1448;
constexpr int VR_Reload_SsgFrame = 1449;
constexpr int VR_Reload_GrabCandidate = 1450;
constexpr int VR_Reload_SsgFrameWhere = 1451;
constexpr int VR_Reload_HandFrame = 1452;
constexpr int VR_Reload_RoundRef = 1453;
constexpr int VR_Reload_FrontFits = 1454;
constexpr int VR_Reload_FrontLiesWithin = 1455;
constexpr int VR_Reload_FrontLies = 1456;
constexpr int VR_Reload_LoadInto = 1457;
constexpr int VR_Reload_Load = 1458;
constexpr int VR_Reload_HeldFrame = 1459;
constexpr int VR_Reload_RoundAxis = 1460;
constexpr int VR_Reload_LooseFits = 1461;
constexpr int VR_Reload_LooseDist = 1462;
constexpr int VR_Reload_FreshLeft = 1463;
constexpr int VR_Reload_LooseFrame = 1464;
constexpr int VR_Reload_PouchDist = 1465;
constexpr int VR_Reload_PouchCatchFrame = 1466;
constexpr int VR_Reload_PouchOn = 1467;
constexpr int VR_Reload_PouchContact = 1468;
constexpr int VR_Reload_PouchMagCount = 1469;
constexpr int VR_Reload_PouchMagTop = 1470;
constexpr int VR_Reload_PouchMagDist = 1471;
constexpr int VR_Reload_PouchReach = 1472;
constexpr int VR_Reload_PouchNearHand = 1473;
constexpr int VR_Reload_PouchCos = 1474;
constexpr int VR_Reload_PouchFrame = 1475;
constexpr int VR_Reload_PropAmmoFor = 1476;
constexpr int VR_Reload_PropTakes = 1477;
constexpr int VR_Reload_PropRoom = 1478;
constexpr int VR_Reload_PropLies = 1479;
constexpr int VR_Reload_PropSlide = 1480;
constexpr int VR_Reload_IntoProp = 1481;
constexpr int VR_Reload_PropRound = 1482;
constexpr int VR_Reload_PropsFrame = 1483;
constexpr int VR_Reload_LevelEnd = 1484;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_flick {54797}; // "a flick"
constexpr game::StrImm a_grenade {54726}; // "a grenade"
constexpr game::StrImm a_handful_of_g_shells {54771}; // "a handful of %g shells"
constexpr game::StrImm a_hit_from_s_at_2f {54792}; // "a hit from %s at %.2f m/s (%.0f deg off)"
constexpr game::StrImm a_loose_one_by_contact {54763}; // ", a loose one by contact"
constexpr game::StrImm a_loose_round_by_contact {54805}; // ", a loose round by contact"
constexpr game::StrImm a_loose_round_by_contact_2 {54830}; // "a loose round by contact"
constexpr game::StrImm a_magazine_of_g {54722}; // "a magazine of %g"
constexpr game::StrImm a_multi_grenade {54725}; // "a multi-grenade"
constexpr game::StrImm a_multi_rocket {54723}; // "a multi-rocket"
constexpr game::StrImm a_new_one_seated {54756}; // "a new one seated"
constexpr game::StrImm a_proximity_grenade {54727}; // "a proximity grenade"
constexpr game::StrImm a_rocket {54724}; // "a rocket"
constexpr game::StrImm a_shell {54729}; // "a shell"
constexpr game::StrImm a_spent_s_smoking_for_g {54739}; // "a spent %s smoking for %g s"
constexpr game::StrImm a_taped_pair {54772}; // "a taped pair"
constexpr game::StrImm above {54793}; // "above"
constexpr game::StrImm an_ammo_box_into_the_pouch {54773}; // "an ammo box into the pouch (hand %g)"
constexpr game::StrImm below {54794}; // "below"
constexpr game::StrImm break_open {54784}; // "break_open"
constexpr game::StrImm cell {54737}; // "cell"
constexpr game::StrImm close {54787}; // "close"
constexpr game::StrImm contact {54760}; // "contact"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm down {54440}; // "down"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm faded_away {54742}; // "faded away"
constexpr game::StrImm from_a_hand {54829}; // "from a hand"
constexpr game::StrImm from_the_pouch {54762}; // ", from the pouch"
constexpr game::StrImm from_the_pouch_2 {54827}; // "from the pouch"
constexpr game::StrImm g_into_the_gun_hand_g {54804}; // "%g into the gun (hand %g%s): its magazine %g of %g, %g in..."
constexpr game::StrImm g_into_the_gun_hand_g_2 {54828}; // "%g into the gun (hand %g) from the pouch: its magazine %g..."
constexpr game::StrImm g_into_the_s_lying_about {54832}; // "%g into the %s lying about (%s): its magazine %g of %g"
constexpr game::StrImm gunclick_wav {54712}; // "gunclick.wav"
constexpr game::StrImm hand_g_holds_the_magazine_of {54778}; // "hand %g holds the magazine of the gun in hand %g%s"
constexpr game::StrImm hand_g_s_gun_at_the {54822}; // "hand %g's gun at the pouch with a magazine in: nothing"
constexpr game::StrImm hand_g_s_gun_at_the_2 {54825}; // "hand %g's gun at the pouch: the pouch is empty"
constexpr game::StrImm hand_g_s_gun_takes_the {54716}; // "hand %g's gun takes the round's kind: it fires %s now"
constexpr game::StrImm hand_g_s_well_met_the {54826}; // "hand %g's well met the pouch's magazine %g (%.1f cm acros..."
constexpr game::StrImm held {54741}; // " (held)"
constexpr game::StrImm held_2 {54759}; // "held"
constexpr game::StrImm item_cells {51087}; // "item_cells"
constexpr game::StrImm item_lava_spikes {51084}; // "item_lava_spikes"
constexpr game::StrImm item_multi_rockets {51085}; // "item_multi_rockets"
constexpr game::StrImm item_plasma {51086}; // "item_plasma"
constexpr game::StrImm item_rockets {51083}; // "item_rockets"
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm item_spikes {51082}; // "item_spikes"
constexpr game::StrImm its_feed_end_along_the_seated {54748}; // ": its feed end along the seated one's %.2f (the hand's wa..."
constexpr game::StrImm its_gun_gone_from_the_hand {54754}; // "its gun gone from the hand"
constexpr game::StrImm its_other_ammo {54717}; // "its other ammo"
constexpr game::StrImm its_own_ammo {54718}; // "its own ammo"
constexpr game::StrImm its_player_dead {54753}; // "its player dead"
constexpr game::StrImm itself_both_loaded {54800}; // "itself (both loaded)"
constexpr game::StrImm knocked_out_by_a_hit_at {54775}; // "knocked out by a hit at %.2f m/s, %.1f units from it, %.1..."
constexpr game::StrImm lava_nail_magazine {54738}; // "lava nail magazine"
constexpr game::StrImm mag_in {54758}; // "mag_in"
constexpr game::StrImm mag_out {54749}; // "mag_out"
constexpr game::StrImm n2_shells {54728}; // "2 shells"
constexpr game::StrImm n2f_s_after_its_last_shot {54786}; // ", %.2f s after its last shot"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pouch_take {54769}; // "pouch_take"
constexpr game::StrImm progs_vr_mag_light_mdl {54698}; // "progs/vr_mag_light.mdl"
constexpr game::StrImm progs_vr_mag_nail_mdl {54696}; // "progs/vr_mag_nail.mdl"
constexpr game::StrImm progs_vr_mag_npistol_mdl {54699}; // "progs/vr_mag_npistol.mdl"
constexpr game::StrImm progs_vr_mag_snail_mdl {54697}; // "progs/vr_mag_snail.mdl"
constexpr game::StrImm pull_frame {54777}; // "pull frame"
constexpr game::StrImm pulled_off_at_2f_m_s {54781}; // "pulled off at %.2f m/s"
constexpr game::StrImm reload {54733}; // "reload"
constexpr game::StrImm reload_a_held_round_1f_units {54808}; // "reload: a held round %.1f units from the port (leniency %..."
constexpr game::StrImm reload_a_hit_on_the_magazine {54774}; // "reload: a hit on the magazine at %.2f m/s, %.1f units fro..."
constexpr game::StrImm reload_a_hit_on_the_super {54790}; // "reload: a hit on the super shotgun's barrels at %.2f m/s,..."
constexpr game::StrImm reload_hand_g_s_gun_at {54821}; // "reload: hand %g's gun at the pouch from a holster (%g): t..."
constexpr game::StrImm reload_hand_g_s_gun_at_2 {54824}; // "reload: hand %g's gun at the pouch lying off its rounds (..."
constexpr game::StrImm reload_hand_g_s_well_at {54823}; // "reload: hand %g's well at the pouch's magazine %g: %.1f c..."
constexpr game::StrImm reload_holding_the_magazine_pulled_at {54780}; // "reload: holding the magazine: pulled at %.2f m/s, the wri..."
constexpr game::StrImm reload_s_lying_loose_1f_units {54811}; // "reload: %s lying loose %.1f units from the port of hand %..."
constexpr game::StrImm reload_s_nl {54721}; // "reload: %s\n"
constexpr game::StrImm reload_seated_v_the_hand_v {54747}; // "reload: seated %v, the hand %v: its front along the hand'..."
constexpr game::StrImm reload_the_second_shell_s_sound {54719}; // "reload: the second shell's sound (%.2f volume)\n"
constexpr game::StrImm rounds_in {54803}; // "rounds_in"
constexpr game::StrImm s_back_in_the_pouch_hand {54734}; // "%s back in the pouch (hand %g): %g left"
constexpr game::StrImm s_held_at_the_s_lying {54833}; // "%s held at the %s lying about: it can't take it (full, sh..."
constexpr game::StrImm s_is_spent_not_back_in {54731}; // "%s is spent: not back in the pouch, it falls (hand %g)"
constexpr game::StrImm s_lost_s {54735}; // "%s lost (%s)"
constexpr game::StrImm s_out_of_the_gun_hand {54750}; // "%s out of the gun (hand %g, %s)%s"
constexpr game::StrImm s_out_of_the_gun_hand_2 {54752}; // "%s out of the gun (hand %g, %s): out along its way at %.0..."
constexpr game::StrImm s_refused_no_mixed_loads_the {54809}; // "%s refused: no mixed loads, the gun holds %g of its other..."
constexpr game::StrImm s_seated_hand_g_s_the {54761}; // "%s seated (hand %g%s): the gun holds %g"
constexpr game::StrImm s_seated_in_the_s_lying {54831}; // "%s seated in the %s lying about (%s): it holds %g"
constexpr game::StrImm s_set_off_at_v_s {54744}; // "%s set off at %v (%s's)"
constexpr game::StrImm s_taken_from_the_pouch_by {54770}; // "%s taken from the pouch by hand %g: %g left"
constexpr game::StrImm s_the_wrong_way_round_butt {54810}; // "%s the wrong way round: butt first into the muzzle (lying..."
constexpr game::StrImm seated {54757}; // "seated"
constexpr game::StrImm size {54730}; // "size"
constexpr game::StrImm snapped_off_at_0f_deg_s {54782}; // "snapped off at %.0f deg/s"
constexpr game::StrImm ssg {54795}; // "ssg"
constexpr game::StrImm still_gripping_it_as_it_seated {54779}; // " (still gripping it as it seated)"
constexpr game::StrImm taken_out {54751}; // "taken out"
constexpr game::StrImm the_barrels_lifted {54799}; // "the barrels lifted"
constexpr game::StrImm the_button {54755}; // "the button"
constexpr game::StrImm the_cell_s_contact_sparks_s {54736}; // "the cell's contact sparks (%s): %g"
constexpr game::StrImm the_gun_is_full_now {54807}; // "the gun is full now"
constexpr game::StrImm the_gun_is_full_the_gate {54802}; // "the gun is full: the gate won't open"
constexpr game::StrImm the_hands_1f_units_further_apart {54783}; // "the hands %.1f units further apart"
constexpr game::StrImm the_pouch_is_empty {54768}; // "the pouch is empty"
constexpr game::StrImm the_pouch_is_full_the_round {54732}; // "the pouch is full: the round stays out"
constexpr game::StrImm the_pry {54798}; // "the pry"
constexpr game::StrImm the_spent_s_stopped_smoking_after {54740}; // "the spent %s stopped smoking after %.1f s: %g wisps%s"
constexpr game::StrImm the_super_shotgun_hand_g_broken {54785}; // "the super shotgun (hand %g) broken open by %s: %g spent a..."
constexpr game::StrImm the_super_shotgun_hand_g_closed {54788}; // "the super shotgun (hand %g) closed by %s: %g loaded"
constexpr game::StrImm the_super_shotgun_hand_g_is {54796}; // "the super shotgun (hand %g) is still firing (frame %g): n..."
constexpr game::StrImm the_super_shotgun_is_shut_break {54801}; // "the super shotgun is shut: break it open first"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm too_many_lying_about {54743}; // "too many lying about"
constexpr game::StrImm up {54791}; // "up"
constexpr game::StrImm vr_ammo_spent {54745}; // "vr_ammo_spent"
constexpr game::StrImm vr_pack_full_wav {54265}; // "vr/pack_full.wav"
constexpr game::StrImm vr_reload_blocked_wav {54707}; // "vr/reload_blocked.wav"
constexpr game::StrImm vr_reload_empty_wav {54706}; // "vr/reload_empty.wav"
constexpr game::StrImm vr_reload_full_wav {54708}; // "vr/reload_full.wav"
constexpr game::StrImm vr_reload_mag_in_wav {54700}; // "vr/reload_mag_in.wav"
constexpr game::StrImm vr_reload_mag_out_wav {54701}; // "vr/reload_mag_out.wav"
constexpr game::StrImm vr_reload_pouch_wav {54702}; // "vr/reload_pouch.wav"
constexpr game::StrImm vr_reload_shell2 {54720}; // "vr_reload_shell2"
constexpr game::StrImm vr_reload_shell_in_2_wav {54704}; // "vr/reload_shell_in_2.wav"
constexpr game::StrImm vr_reload_shell_in_3_wav {54705}; // "vr/reload_shell_in_3.wav"
constexpr game::StrImm vr_reload_shell_in_wav {54703}; // "vr/reload_shell_in.wav"
constexpr game::StrImm vr_reload_ssg_close_wav {54711}; // "vr/reload_ssg_close.wav"
constexpr game::StrImm vr_reload_ssg_eject_wav {54710}; // "vr/reload_ssg_eject.wav"
constexpr game::StrImm vr_reload_ssg_open_wav {54709}; // "vr/reload_ssg_open.wav"
constexpr game::StrImm vr_shell_tink1_wav {54713}; // "vr/shell_tink1.wav"
constexpr game::StrImm vr_shell_tink2_wav {54714}; // "vr/shell_tink2.wav"
constexpr game::StrImm vr_shell_tink3_wav {54715}; // "vr/shell_tink3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
constexpr float pouchLyingReach = 64.0f; // units from him a lying gun's kind is the pouch's (reloadFreeSeat's reach)
constexpr float revolverOpenAngle = 95.0f; // degrees the heavy revolver's crane swings out when open (vr_revolver.cpp)
constexpr float freeGunReach = 64.0f; // units from a gun not in his hands (its origin, its muzzle) a hand may work it from
constexpr float freeAttachGate = 32.0f; // units from a lying gun's muzzle a bayonet or dagger looks at it (vr_attach's gate)
} // namespace

namespace qc
{

// vr_reload.qc:114
void VR_Reload_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Precache);
	// precache_model(VR_RELOAD_SHELL);
	bi::precache_model (Str (G->VR_RELOAD_SHELL_));
	// precache_model(VR_RELOAD_PAIR);
	bi::precache_model (Str (G->VR_RELOAD_PAIR_));
	// precache_model("progs/vr_mag_nail.mdl"); // the magazines (make_mags.py)
	bi::precache_model (qstr::progs_vr_mag_nail_mdl);
	// precache_model("progs/vr_mag_snail.mdl");
	bi::precache_model (qstr::progs_vr_mag_snail_mdl);
	// precache_model("progs/vr_mag_light.mdl");
	bi::precache_model (qstr::progs_vr_mag_light_mdl);
	// precache_model("progs/vr_mag_npistol.mdl"); // the nail pistol's (make_nailpistol_mags.py)
	bi::precache_model (qstr::progs_vr_mag_npistol_mdl);
	// precache_model(VR_RELOAD_ROCKET); // the launchers' rounds (make_rounds.py)
	bi::precache_model (Str (G->VR_RELOAD_ROCKET_));
	// precache_model(VR_RELOAD_GRENADE);
	bi::precache_model (Str (G->VR_RELOAD_GRENADE_));
	// precache_model(VR_RELOAD_MULTI);
	bi::precache_model (Str (G->VR_RELOAD_MULTI_));
	// precache_model(VR_RELOAD_PROX);
	bi::precache_model (Str (G->VR_RELOAD_PROX_));
	// precache_sound("vr/reload_mag_in.wav");  // a magazine seated
	bi::precache_sound (qstr::vr_reload_mag_in_wav);
	// precache_sound("vr/reload_mag_out.wav"); // and released
	bi::precache_sound (qstr::vr_reload_mag_out_wav);
	// precache_sound("vr/reload_pouch.wav");    // a round taken from the pouch, or put back
	bi::precache_sound (qstr::vr_reload_pouch_wav);
	// precache_sound("vr/reload_shell_in.wav");   // a shell pushed into the port: three takes (recorded,
	bi::precache_sound (qstr::vr_reload_shell_in_wav);
	// precache_sound("vr/reload_shell_in_2.wav"); // make_reload_shell_sounds.py), one picked at random per insert
	bi::precache_sound (qstr::vr_reload_shell_in_2_wav);
	// precache_sound("vr/reload_shell_in_3.wav");
	bi::precache_sound (qstr::vr_reload_shell_in_3_wav);
	// precache_sound("vr/reload_empty.wav");    // the pouch found empty
	bi::precache_sound (qstr::vr_reload_empty_wav);
	// precache_sound("vr/reload_blocked.wav");  // a shell held to a full shotgun: the gate won't open
	bi::precache_sound (qstr::vr_reload_blocked_wav);
	// precache_sound("vr/reload_full.wav");     // the last shell in: the tube full
	bi::precache_sound (qstr::vr_reload_full_wav);
	// precache_sound("vr/pack_full.wav");       // a box put away while full up of it (vr_carry.qc VR_Carry_FullCue)
	bi::precache_sound (qstr::vr_pack_full_wav);
	// precache_sound("vr/reload_ssg_open.wav");  // the super shotgun broken open (make_reload_ssg_sounds.py),
	bi::precache_sound (qstr::vr_reload_ssg_open_wav);
	// precache_sound("vr/reload_ssg_eject.wav"); // its shells thrown out (make_sounds.py),
	bi::precache_sound (qstr::vr_reload_ssg_eject_wav);
	// precache_sound("vr/reload_ssg_close.wav"); // and snapped shut
	bi::precache_sound (qstr::vr_reload_ssg_close_wav);
	// precache_sound("gunclick.wav");            // fired open: the dry click
	bi::precache_sound (qstr::gunclick_wav);
	// precache_sound("vr/shell_tink1.wav");     // a round knocking about (the spent shells' tinks)
	bi::precache_sound (qstr::vr_shell_tink1_wav);
	// precache_sound("vr/shell_tink2.wav");
	bi::precache_sound (qstr::vr_shell_tink2_wav);
	// precache_sound("vr/shell_tink3.wav");
	bi::precache_sound (qstr::vr_shell_tink3_wav);
	// };
}

// vr_reload.qc:150
float VR_Reload_Immersive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Immersive);
	// return VR_Reload_BestMode() == QVR_RELOADMODE_IMMERSIVE;
	return qc::VR_Reload_BestMode () == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_reload.qc:156
float VR_Reload_ImmersiveFor (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ImmersiveFor);
	// return VR_Reload_ModeOf(xWeapon) == QVR_RELOADMODE_IMMERSIVE;
	return qc::VR_Reload_ModeOf (xWeapon) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_reload.qc:162
float VR_Reload_ImmersiveForInst (float xWeapon, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ImmersiveForInst);
	// return VR_Reload_ModeOfInst(xWeapon, xInst) == QVR_RELOADMODE_IMMERSIVE;
	return qc::VR_Reload_ModeOfInst (game::self (), xWeapon, xInst) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_reload.qc:168
float VR_Reload_UsesMag (float xWeapon)
{
	const FnFrame frame (fnum::VR_Reload_UsesMag);
	float t0;
	// return xWeapon == WID_NAILGUN || xWeapon == WID_SUPER_NAILGUN || xWeapon == WID_LIGHTNING || xWeapon == WID_NAILPISTOL;
	t0 = (xWeapon == 6.0f) || (xWeapon == 7.0f);
	t0 = t0 || (xWeapon == 11.0f);
	return t0 || (xWeapon == 29.0f);
}

// vr_reload.qc:174
float VR_Reload_IsFront (Ent self, float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_IsFront);
	float t0;
	// return (xWeapon == WID_GRENADE_LAUNCHER || xWeapon == WID_PROXIMITY_GUN || xWeapon == WID_ROCKET_LAUNCHER) &&
	t0 = (xWeapon == 8.0f) || (xWeapon == 9.0f);
	t0 = t0 || (xWeapon == 10.0f);
	if (QI (t0))
	{
		// cvar_hget(cvarh_vr_reload_front);
		F (OFS_RETURN) = bi::clientpref (self, G->cvarh_vr_reload_front);
	}
	return t0 && F (OFS_RETURN);
}

// vr_reload.qc:182
float VR_Reload_ManualForInst (Ent self, float xWeapon, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ManualForInst);
	float t3 = F (77504); // (read before written on a path: the VM's slot)
	float t0;
	bool t1, t2;
	// return VR_Reload_ImmersiveForInst(xWeapon, xInst) && (xWeapon == WID_SHOTGUN || VR_Reload_UsesMag(xWeapon) ||
	t0 = qc::VR_Reload_ImmersiveForInst (xWeapon, xInst);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = xWeapon == 4.0f;
		if (!t1)
		{
			F (OFS_RETURN) = qc::VR_Reload_UsesMag (xWeapon);
		}
		// xWeapon == WID_REVOLVER || // (its cylinder swung out, a shell at a time: vr_revolver.qc)
		t2 = xWeapon == 31.0f;
		t1 = (t1 || F (OFS_RETURN)) || t2;
		if (!t1)
		{
			// VR_Reload_IsFront(xWeapon) || (xWeapon == WID_SUPER_SHOTGUN && (AD_Widowmaker(xInst) || cvar_hget(cvarh_vr_reload_ssg_break))));
			F (OFS_RETURN) = qc::VR_Reload_IsFront (self, xWeapon);
		}
		t1 = t1 || F (OFS_RETURN);
		if (!t1)
		{
			t2 = xWeapon == 5.0f;
			if (t2)
			{
				t3 = qc::AD_Widowmaker (self, xInst);
				if (!(t3 != 0.0f))
				{
					F (OFS_RETURN) = bi::clientpref (self, G->cvarh_vr_reload_ssg_break);
				}
				t3 = t3 || F (OFS_RETURN);
			}
			t2 = t2 && t3;
		}
		t1 = t1 || t2;
	}
	return t0 && t1;
}

// vr_reload.qc:191
float VR_Reload_ManualFor (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ManualFor);
	// return VR_Reload_ManualForInst(xWeapon, world);
	return qc::VR_Reload_ManualForInst (game::self (), xWeapon, G->world);
}

// vr_reload.qc:206
float VR_Reload_ManualInHand (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ManualInHand);
	float t0, t4;
	// if(VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay (p) != 0.0f;
	if (QI (t0))
	{
		// return VR_FlatReload_ProcIn(p, xHand);
		return qc::VR_FlatReload_ProcIn (p, xHand);
	}
	// return VR_Reload_ManualForInst(VRGetEntWeapon(p, xHand), VRGetEntWeaponInst(p, xHand));
	t4 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	return qc::VR_Reload_ManualForInst (game::self (), t4, Ent (Ent (QI (qc::VRGetEntWeaponInst (p, xHand).bits ()))));
}

// vr_reload.qc:220
float VR_Reload_SsgIsOpen (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgIsOpen);
	float t9 = F (79483); // (read before written on a path: the VM's slot)
	float t4, t5;
	// return VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN && (VR_Reload_ManualInHand(p, xHand) || VR_FlatReload_SsgBreaks(p, xHand)) &&
	t5 = E (p)->weapon2 * (xHand == G->cVR_OffHand);
	t4 = ((E (p)->weapon * (xHand != G->cVR_OffHand)) + t5) == 5.0f;
	if (QI (t4))
	{
		t5 = qc::VR_Reload_ManualInHand (p, xHand);
		if (!(t5 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_FlatReload_SsgBreaks (game::self (), p, xHand);
		}
		t5 = t5 || F (OFS_RETURN);
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		// (VRGetEntWeaponFlags(p, xHand) & QVR_WPNFLAG_SSG_OPEN) && !AD_WidowmakerIn(p, xHand);
		t9 = (float)((int)((E (p)->weaponflags * (xHand != G->cVR_OffHand)) +
		                   (E (p)->weaponflags2 * (xHand == G->cVR_OffHand))) &
		             qvr::weaponflags::ssgOpen);
	}
	t4 = t4 && t9;
	if (QI (t4))
	{
		t9 = !qc::AD_WidowmakerIn (game::self (), p, xHand);
	}
	return t4 && t9;
}

// vr_reload.qc:227
float VR_Reload_SsgBreaks (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgBreaks);
	float t4, t5;
	// return VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN && VR_Reload_ManualInHand(p, xHand) && !AD_WidowmakerIn(p, xHand);
	t5 = E (p)->weapon2 * (xHand == G->cVR_OffHand);
	t4 = ((E (p)->weapon * (xHand != G->cVR_OffHand)) + t5) == 5.0f && qc::VR_Reload_ManualInHand (p, xHand);
	if (QI (t4))
	{
		t5 = !qc::AD_WidowmakerIn (game::self (), p, xHand);
	}
	return t4 && t5;
}

// vr_reload.qc:233
float VR_Reload_SsgSpentOf (float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgSpentOf);
	// return floor((xFlags & QVR_WPNFLAG_SSG_SPENT) / QVR_WPNFLAG_SSG_SPENT_ONE);
	return qbi::floor ((float)((int)xFlags & (int)G->QVR_WPNFLAG_SSG_SPENT_) / G->QVR_VRBITS0_OFFHAND_RELOADING_);
}

// vr_reload.qc:240
void VR_Reload_SsgFired (Ent self, float xHand, float xCount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgFired);
	float f, spent, t4;
	// if(!VR_Reload_SsgBreaks(self, xHand) && !VR_FlatReload_SsgBreaks(self, xHand))
	if (!qc::VR_Reload_SsgBreaks (self, xHand) && !qc::VR_FlatReload_SsgBreaks (self, self, xHand))
	{
		// return;
		return;
	}
	// float f = VRGetEntWeaponFlags(self, xHand);
	f = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// float spent = min(2, VR_Reload_SsgSpentOf(f) + xCount);
	t4 = qc::VR_Reload_SsgSpentOf (f) + xCount;
	spent = qbi::min_ (2.0f, t4);
	// VRSetEntWeaponFlags(self, xHand, (f - (f & QVR_WPNFLAG_SSG_SPENT)) | (spent * QVR_WPNFLAG_SSG_SPENT_ONE));
	qc::VRSetEntWeaponFlags (self,
	                         xHand,
	                         (float)((int)(f - (float)((int)f & (int)G->QVR_WPNFLAG_SSG_SPENT_)) |
	                                 (int)(spent * G->QVR_VRBITS0_OFFHAND_RELOADING_)));
	// self.vr_ssg_fired = time;
	self.set (&qfields::vr_ssg_fired, G->time);
	// };
}

// vr_reload.qc:253
Str VR_Reload_MagModel (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagModel);
	// if(xWeapon == WID_SUPER_NAILGUN)
	if (xWeapon == 7.0f)
	{
		// return "progs/vr_mag_snail.mdl";
		return qstr::progs_vr_mag_snail_mdl;
	}
	// if(xWeapon == WID_LIGHTNING)
	if (xWeapon == 11.0f)
	{
		// return "progs/vr_mag_light.mdl";
		return qstr::progs_vr_mag_light_mdl;
	}
	// if(xWeapon == WID_NAILPISTOL)
	if (xWeapon == 29.0f)
	{
		// return "progs/vr_mag_npistol.mdl"; // (make_nailpistol_mags.py)
		return qstr::progs_vr_mag_npistol_mdl;
	}
	// return "progs/vr_mag_nail.mdl";
	return qstr::progs_vr_mag_nail_mdl;
}

// vr_reload.qc:272
float VR_Reload_MagIn (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagIn);
	float w, f, t8, t9;
	// float w = VRGetEntWeapon(p, xHand);
	w = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E (p)->weaponflags * (xHand != G->cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// return p.ishuman && !VR_FlatPlay(p) && VR_Reload_ImmersiveForInst(w, VRGetEntWeaponInst(p, xHand)) && VR_Reload_UsesMag(w) &&
	t8 = E (p)->ishuman;
	t9 = t8 != 0.0f;
	if (QI (t9))
	{
		t9 = !qc::VR_FlatPlay (p);
	}
	t8 = t8 && t9;
	if (QI (t8))
	{
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (p, xHand).ofs ();
		F (OFS_RETURN) = qc::VR_Reload_ImmersiveForInst (w, Ent (Ent (QI (F (OFS_RETURN)))));
	}
	t8 = (t8 && F (OFS_RETURN)) && qc::VR_Reload_UsesMag (w);
	if (QI (t8))
	{
		// !(f & QVR_WPNFLAG_NOMAG);
		t9 = !(float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	return t8 && t9;
}

// vr_reload.qc:282
float VR_Reload_AmmoFor (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_AmmoFor);
	float w, t5;
	// float w = VRGetEntWeapon(p, xHand);
	t5 = E (p)->weapon2 * (xHand == G->cVR_OffHand);
	w = (E (p)->weapon * (xHand != G->cVR_OffHand)) + t5;
	// if(!p.ishuman || !VR_Reload_ManualInHand(p, xHand))
	if (!E (p)->ishuman || !qc::VR_Reload_ManualInHand (p, xHand))
	{
		// return -1;
		return -1.0f;
	}
	// return WeaponIdToAmmoId(w, VRGetEntWeaponFlags(p, xHand));
	return qc::WeaponIdToAmmoId (w,
	                             (E (p)->weaponflags * (xHand != G->cVR_OffHand)) +
	                                 (E (p)->weaponflags2 * (xHand == G->cVR_OffHand)));
}

// vr_reload.qc:306
float VR_Reload_AmmoByMag (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_AmmoByMag);
	float other;
	// if(!p.ishuman || VR_FlatPlay(p) || !VR_Reload_ManualInHand(p, xHand))
	if ((!E (p)->ishuman || qc::VR_FlatPlay (p)) || !qc::VR_Reload_ManualInHand (p, xHand))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity was = self;
	// self = p;
	const SelfScope selfScope (p);
	// float other = VR_HasOtherAmmo(xHand);
	other = qc::VR_HasOtherAmmo (game::self (), xHand);
	// self = was;
	// return other;
	return other;
}

// vr_reload.qc:320
float VR_Reload_KindAid (Ent p, float xHand, float xAdvanced)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_KindAid);
	float f, ternary, t10;
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E (p)->weaponflags * (xHand != G->cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO);
	f = f - (float)((int)f & (int)G->TRUE_);
	// return WeaponIdToAmmoId(VRGetEntWeapon(p, xHand), xAdvanced ? f | QVR_WPNFLAG_USE_SECONDARY_AMMO : f);
	t10 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	if (xAdvanced != 0.0f)
	{
		ternary = (float)((int)f | (int)G->TRUE_);
	}
	else
	{
		ternary = f;
	}
	return qc::WeaponIdToAmmoId (t10, ternary);
}

// vr_reload.qc:331
float VR_Reload_GunTakesAid (Ent p, float xHand, float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_GunTakesAid);
	float own, t5;
	// vr_reload_mixed = FALSE;
	G->vr_reload_mixed = G->cVR_OffHand;
	// float own = VR_Reload_AmmoFor(p, xHand);
	own = qc::VR_Reload_AmmoFor (p, xHand);
	// if(own < 0)
	if (own < 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(own == xAid)
	if (own == xAid)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(!VR_Reload_AmmoByMag(p, xHand) || (VR_Reload_KindAid(p, xHand, FALSE) != xAid && VR_Reload_KindAid(p, xHand, TRUE) != xAid))
	if (!qc::VR_Reload_AmmoByMag (p, xHand) ||
	    (qc::VR_Reload_KindAid (p, xHand, G->cVR_OffHand) != xAid && qc::VR_Reload_KindAid (p, xHand, G->TRUE_) != xAid))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Reload_UsesMag(VRGetEntWeapon(p, xHand)) && VRGetEntWeaponClip(p, xHand) > 0)
	t5 = E (p)->weapon2 * (xHand == G->cVR_OffHand);
	if (!qc::VR_Reload_UsesMag ((E (p)->weapon * (xHand != G->cVR_OffHand)) + t5) && qc::VRGetEntWeaponClip (p, xHand) > 0.0f)
	{
		// vr_reload_mixed = TRUE; // (rounds of the other kind in its tube: fire or eject them first)
		G->vr_reload_mixed = G->TRUE_;
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:359
void VR_Reload_TakeKind (float xHand, float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TakeKind);
	const Ent self = game::self ();
	float adv, f, ternary;
	int ternary_77504;
	// if(VR_Reload_AmmoFor(self, xHand) == xAid || !VR_Reload_AmmoByMag(self, xHand))
	if (qc::VR_Reload_AmmoFor (G->self, xHand) == xAid || !qc::VR_Reload_AmmoByMag (G->self, xHand))
	{
		// return;
		return;
	}
	// float adv = VR_Reload_KindAid(self, xHand, TRUE) == xAid;
	adv = qc::VR_Reload_KindAid (G->self, xHand, G->TRUE_) == xAid;
	// if(!adv && VR_Reload_KindAid(self, xHand, FALSE) != xAid)
	if (!adv && qc::VR_Reload_KindAid (G->self, xHand, G->cVR_OffHand) != xAid)
	{
		// return;
		return;
	}
	// float f = VRGetEntWeaponFlags(self, xHand);
	f = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO);
	f = f - (float)((int)f & (int)G->TRUE_);
	// VRSetEntWeaponFlags(self, xHand, adv ? f | QVR_WPNFLAG_USE_SECONDARY_AMMO : f);
	if (adv != 0.0f)
	{
		ternary = (float)((int)f | (int)G->TRUE_);
	}
	else
	{
		ternary = f;
	}
	qc::VRSetEntWeaponFlags (G->self, xHand, ternary);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
	// VR_Reload_Log(sprintf("hand %g's gun takes the round's kind: it fires %s now", xHand, adv ? "its other ammo" :
	if (adv != 0.0f)
	{
		ternary_77504 = qstr::its_other_ammo.id ();
		// "its own ammo")); // (vr_ammomags_test.qc)
	}
	else
	{
		ternary_77504 = qstr::its_own_ammo.id ();
	}
	qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::hand_g_s_gun_takes_the, xHand, ternary_77504).bits ()))));
	// };
}

// vr_reload.qc:380
float VR_Reload_PouchLeftHalf (Ent p, glm::vec3 xPoint)
{
	const FnFrame frame (fnum::VR_Reload_PouchLeftHalf);
	// return (xPoint - p.ammopouchpos) * p.ammopouchy > 0;
	return qdot (xPoint - E (p)->ammopouchpos, E (p)->ammopouchy) > 0.0f;
}

namespace
{
// pouch (his note e1m1_2026-11-30_17-17-46): a gun whose ammo follows the rounds loaded (VR_Reload_AmmoByMag, two kinds
// by magazine: the nail pistol's, the nailguns' plain and lava) splits the pouch in halves only while p carries both
// kinds; with one, the usual layout of that one. 0: the plain kind (or none at all), 1: the other kind alone, 2: both,
// the halves (plain right, the other left).
float reloadPouchKinds (int p, float xHand)
{
	const float plain = VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (p), VR_Reload_KindAid (Ent (p), xHand, 0.0f));
	const float other = VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (p), VR_Reload_KindAid (Ent (p), xHand, 1.0f));
	if (other < 1.0f)
	{
		return 0.0f;
	}
	return plain < 1.0f ? 1.0f : 2.0f;
}

// The kind (TRUE: the other) a by-magazine gun in xHand takes from the pouch at xPoint: its half when split, else the
// one kind carried.
float reloadPouchOtherKindAt (int p, float xHand, glm::vec3 xPoint)
{
	const float kinds = reloadPouchKinds (p, xHand);
	if (kinds == 2.0f)
	{
		return VR_Reload_PouchLeftHalf (Ent (p), xPoint);
	}
	return kinds == 1.0f ? 1.0f : 0.0f;
}
} // namespace

// vr_reload.qc:387
float VR_Reload_HasMagBox (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_HasMagBox);
	glm::vec3 ternary;
	// return VR_HAND_FIELD(p, xHand, magboxx, offmagboxx) != '0 0 0';
	if (xHand == G->TRUE_)
	{
		ternary = E (p)->magboxx;
	}
	else
	{
		ternary = E (p)->offmagboxx;
	}
	return qvne (ternary, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_reload.qc:392
glm::vec3 VR_Reload_MagBoxPos (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagBoxPos);
	glm::vec3 ternary;
	// return VR_HAND_FIELD(p, xHand, magboxpos, offmagboxpos);
	if (xHand == G->TRUE_)
	{
		ternary = E (p)->magboxpos;
		return ternary;
	}
	ternary = E (p)->offmagboxpos;
	return ternary;
}

// vr_reload.qc:398
glm::vec3 VR_Reload_MagBoxUp (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagBoxUp);
	glm::vec3 ternary;
	// return VR_HAND_FIELD(p, xHand, magboxx, offmagboxx);
	if (xHand == G->TRUE_)
	{
		ternary = E (p)->magboxx;
		return ternary;
	}
	ternary = E (p)->offmagboxx;
	return ternary;
}

// vr_reload.qc:404
float VR_Reload_MagDist (Ent p, float xHand, glm::vec3 xPoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagDist);
	float i, len2, t0;
	glm::vec3 ternary, c, d, nearest, a, ternary_77520, ternary_77523, ternary_77526, ternary_77529, ternary_77532, v0;
	// if(!VR_Reload_HasMagBox(p, xHand))
	t0 = qc::VR_Reload_HasMagBox (p, xHand);
	if (!QI (t0))
	{
		// return vlen(xPoint - VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos));
		if (xHand == G->TRUE_)
		{
			ternary = E (p)->loadportpos;
		}
		else
		{
			ternary = E (p)->offloadportpos;
		}
		return qbi::vlen (xPoint - ternary);
	}
	// vector c = VR_Reload_MagBoxPos(p, xHand);
	c = qc::VR_Reload_MagBoxPos (p, xHand);
	// vector d = xPoint - c;
	d = xPoint - c;
	// vector nearest = c;
	nearest = c;
	// for(float i = 0; i < 3; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		// vector a = i == 0 ? VR_HAND_FIELD(p, xHand, magboxx, offmagboxx)
		if (i == 0.0f)
		{
			if (xHand == G->TRUE_)
			{
				ternary_77520 = E (p)->magboxx;
			}
			else
			{
				ternary_77520 = E (p)->offmagboxx;
			}
			ternary_77523 = ternary_77520;
			// : i == 1 ? VR_HAND_FIELD(p, xHand, magboxy, offmagboxy)
		}
		else
		{
			if (i == 1.0f)
			{
				if (xHand == G->TRUE_)
				{
					ternary_77526 = E (p)->magboxy;
				}
				else
				{
					ternary_77526 = E (p)->offmagboxy;
				}
				ternary_77529 = ternary_77526;
				// : VR_HAND_FIELD(p, xHand, magboxz, offmagboxz);
			}
			else
			{
				if (xHand == G->TRUE_)
				{
					ternary_77532 = E (p)->magboxz;
				}
				else
				{
					ternary_77532 = E (p)->offmagboxz;
				}
				ternary_77529 = ternary_77532;
			}
			ternary_77523 = ternary_77529;
		}
		a = ternary_77523;
		// float len2 = a * a;
		len2 = qdot (a, a);
		// if(len2 > 0)
		if (len2 > 0.0f)
		{
			// nearest = nearest + a * max(-1, min(1, (d * a) / len2));
			v0 = a * qbi::max_ (-1.0f, qbi::min_ (1.0f, qdot (d, a) / len2));
			nearest = nearest + v0;
		}
		// }
		i = i + 1.0f;
	}
	// return vlen(xPoint - nearest);
	return qbi::vlen (xPoint - nearest);
}

// vr_reload.qc:428
float VR_Reload_MagLineDist (Ent p, float xHand, glm::vec3 xFrom, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagLineDist);
	float n, best, i;
	// float n = max(1, min(24, ceil(vlen(xTo - xFrom))));
	n = qbi::max_ (1.0f, qbi::min_ (24.0f, qbi::ceil (qbi::vlen (xTo - xFrom))));
	// float best = 999999;
	best = 999999.0f;
	// for(float i = 0; i <= n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= n))
			break;
		// best = min(best, VR_Reload_MagDist(p, xHand, xFrom + (xTo - xFrom) * (i / n)));
		best = qbi::min_ (best, qc::VR_Reload_MagDist (p, xHand, xFrom + ((xTo - xFrom) * (i / n))));
		// }
		i = i + 1.0f;
	}
	// return best;
	return best;
}

// vr_reload.qc:442
void VR_Reload_Haptic (Ent p, float xHand, float xDuration, float xFrequency, float xAmplitude)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Haptic);
	qc::mpwpnHapticTarget (p, xHand); // (mpwpnhands: another player's gun worked: its holder's hand feels it)
	float k;
	// float k = cvar_hget(cvarh_vr_reload_haptics);
	k = qbi::cvar_hget (G->cvarh_vr_reload_haptics);
	// if(!p.ishuman || k <= 0)
	if ((!E (p)->ishuman) || (k <= 0.0f))
	{
		// return;
		return;
	}
	// entity oldSelf = self;
	// self = p;
	const SelfScope selfScope (p);
	// haptic(xHand, 0.0, xDuration, xFrequency, min(1, xAmplitude * k));
	bi::haptic (xHand, 0.0f, xDuration, xFrequency, qbi::min_ (1.0f, xAmplitude * k));
	// self = oldSelf;
	// };
}

// vr_reload.qc:455
void VR_Reload_Sound (Ent e, float xChannel, Str xSample, float xVolume)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Sound);
	float v;
	// float v = xVolume * cvar_hget(cvarh_vr_reload_volume);
	v = xVolume * qbi::cvar_hget (G->cvarh_vr_reload_volume);
	// if(v > 0)
	if (v > 0.0f)
	{
		// VR_SoundVaried(e, xChannel, xSample, min(1, v), ATTN_NORM);
		qc::VR_SoundVaried (e, xChannel, xSample, qbi::min_ (1.0f, v), G->TRUE_);
	}
	// };
}

// vr_reload.qc:466
Str VR_Reload_ShellInSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ShellInSound);
	float k;
	int ternary, ternary_77501;
	// float k = floor(random() * 3);
	k = qbi::floor (qbi::random () * 3.0f);
	// return k < 1 ? "vr/reload_shell_in.wav" : (k < 2 ? "vr/reload_shell_in_2.wav" : "vr/reload_shell_in_3.wav");
	if (k < 1.0f)
	{
		ternary = qstr::vr_reload_shell_in_wav.id ();
		return Str (ternary);
	}
	if (k < 2.0f)
	{
		ternary_77501 = qstr::vr_reload_shell_in_2_wav.id ();
	}
	else
	{
		ternary_77501 = qstr::vr_reload_shell_in_3_wav.id ();
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_reload.qc:474
void VR_Reload_SecondShellThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SecondShellThink);
	float v, t0, t1, t2;
	// float v = self.cnt * cvar_hget(cvarh_vr_reload_volume);
	t0 = self->cnt;
	v = t0 * qbi::cvar_hget (G->cvarh_vr_reload_volume);
	// if(self.owner && v > 0)
	if (self->owner.bits () && (v > 0.0f))
	{
		// sound_pitch(self.owner, CHAN_AUTO, VR_Reload_ShellInSound(), min(1, v), ATTN_NORM, 103 + crandom() * 3);
		t0 = qc::VR_Reload_ShellInSound ().bits ();
		t1 = qbi::min_ (1.0f, v);
		t2 = qc::crandom () * 3.0f;
		qc::sound_pitch (self->owner, G->cVR_OffHand, Str (QI (t0)), t1, G->TRUE_, 103.0f + t2);
		// if(cvar_hget(cvarh_vr_reload_debug))
		t0 = qbi::cvar_hget (G->cvarh_vr_reload_debug) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("reload: the second shell's sound (%.2f volume)\n", v));
			bi::dprint (bi::sprintf (qstr::reload_the_second_shell_s_sound, v));
		}
		// remove(self);
	}
	bi::remove (self);
	// };
}

// vr_reload.qc:491
void VR_Reload_ShellsIn (Ent e, float xChannel, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ShellsIn);
	float t0;
	int s, t1;
	// VR_Reload_Sound(e, xChannel, VR_Reload_ShellInSound(), 1);
	qc::VR_Reload_Sound (e, xChannel, Str (Str (QI (qc::VR_Reload_ShellInSound ().bits ()))), 1.0f);
	// if(n < 2)
	if (n < 2.0f)
	{
		// return;
		return;
	}
	// entity s = spawn();
	s = bi::spawn ().ofs ();
	// s.classname = "vr_reload_shell2";
	Ent (s).set (&qfields::classname, qstr::vr_reload_shell2);
	// s.owner = e;
	Ent (s).set (&qfields::owner, e);
	// s.cnt = 0.8 + random() * 0.15;
	t0 = qbi::random () * 0.150000006f;
	Ent (s).set (&qfields::cnt, 0.800000012f + t0);
	// s.think = VR_Reload_SecondShellThink;
	Ent (s).set (&qfields::think, G->VR_Reload_SecondShellThink);
	// s.nextthink = time + 0.07 + random() * 0.02;
	t0 = G->time + 0.0700000003f;
	t1 = QI (qbi::random () * 0.0199999996f);
	t0 = t0 + QF (t1);
	Ent (s).set (&qfields::nextthink, t0);
	// };
}

// vr_reload.qc:506
void VR_Reload_Log (Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Log);
	bool t0;
	// if(cvar_hget(cvarh_vr_reload_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_reload_debug) != 0.0f;
	if (t0)
	{
		// dprint(sprintf("reload: %s\n", xWhat));
		bi::dprint (bi::sprintf (qstr::reload_s_nl, xWhat));
	}
	// };
}

// vr_reload.qc:515
void VR_Reload_AmmoChanged (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_AmmoChanged);
	// entity oldSelf = self;
	// self = p;
	const SelfScope selfScope (p);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo (game::self ());
	// self = oldSelf;
	// };
}

// vr_reload.qc:526
float VR_Reload_IsRound (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_IsRound);
	int t1 = I (79523); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == VR_RELOAD_CLASS || e.classname == VR_RELOAD_MAGCLASS || e.classname == VR_RELOAD_FRONTCLASS;
	t0 = QI (QCPP_SEQ (E (e)->classname, G->VR_RELOAD_CLASS_));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, G->VR_RELOAD_MAGCLASS_));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, G->VR_RELOAD_FRONTCLASS_));
	}
	return QF (t0) || QF (t1);
}

// vr_reload.qc:532
float VR_Reload_MagEmpty (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagEmpty);
	float t1 = F (79523); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == VR_RELOAD_MAGCLASS && e.vr_ammo_count <= 0;
	t0 = QI (QCPP_SEQ (E (e)->classname, G->VR_RELOAD_MAGCLASS_));
	if (t0)
	{
		t1 = E (e)->vr_ammo_count <= 0.0f;
	}
	return QF (t0) && t1;
}

// vr_reload.qc:539
Ent VR_Reload_NextRound (Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_NextRound);
	int t1 = I (79523); // (read before written on a path: the VM's slot)
	int e;
	bool t0;
	// entity e = world;
	e = G->world.ofs ();
	// if(xFrom == world || xFrom.classname == VR_RELOAD_CLASS)
	t0 = xFrom == G->world;
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (xFrom)->classname, G->VR_RELOAD_CLASS_));
	}
	if (t0 || QF (t1))
	{
		// e = find(xFrom, classname, VR_RELOAD_CLASS);
		e = bi::find (xFrom, fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
		// if(e)
		if (e)
		{
			// return e;
			return Ent (e);
		}
		// xFrom = world;
		xFrom = G->world;
	}
	// if(xFrom == world || xFrom.classname == VR_RELOAD_MAGCLASS)
	t0 = xFrom == G->world;
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (xFrom)->classname, G->VR_RELOAD_MAGCLASS_));
	}
	if (t0 || QF (t1))
	{
		// e = find(xFrom, classname, VR_RELOAD_MAGCLASS);
		e = bi::find (xFrom, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
		// if(e)
		if (e)
		{
			// return e;
			return Ent (e);
		}
		// xFrom = world;
		xFrom = G->world;
	}
	// return find(xFrom, classname, VR_RELOAD_FRONTCLASS);
	return bi::find (xFrom, fld::classname, Str (G->VR_RELOAD_FRONTCLASS_));
}

// vr_reload.qc:564
Str VR_Reload_Desc (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Desc);
	int ternary, ternary_77501, ternary_77502;
	// if(r.vr_ammo_wid)
	if (E (r)->vr_ammo_wid != 0.0f)
	{
		// return sprintf("a magazine of %g", r.vr_ammo_count);
		return bi::sprintf (qstr::a_magazine_of_g, E (r)->vr_ammo_count);
	}
	// if(r.vr_ammo_front == WID_ROCKET_LAUNCHER)
	if (E (r)->vr_ammo_front == 10.0f)
	{
		// return r.vr_ammo_aid == AID_MULTI_ROCKETS ? "a multi-rocket" : "a rocket";
		if (E (r)->vr_ammo_aid == qvr::ammoValue (qvr::AmmoId::multiRockets))
		{
			ternary = qstr::a_multi_rocket.id ();
			return Str (ternary);
		}
		ternary = qstr::a_rocket.id ();
		return Str (ternary);
	}
	// if(r.vr_ammo_front == WID_GRENADE_LAUNCHER)
	if (E (r)->vr_ammo_front == 8.0f)
	{
		// return r.vr_ammo_aid == AID_MULTI_ROCKETS ? "a multi-grenade" : "a grenade";
		if (E (r)->vr_ammo_aid == qvr::ammoValue (qvr::AmmoId::multiRockets))
		{
			ternary_77501 = qstr::a_multi_grenade.id ();
			return Str (ternary_77501);
		}
		ternary_77501 = qstr::a_grenade.id ();
		return Str (ternary_77501);
	}
	// if(r.vr_ammo_front == WID_PROXIMITY_GUN)
	if (E (r)->vr_ammo_front == 9.0f)
	{
		// return "a proximity grenade";
		return qstr::a_proximity_grenade;
	}
	// return r.vr_ammo_count >= 2 ? "2 shells" : "a shell";
	if (E (r)->vr_ammo_count >= 2.0f)
	{
		ternary_77502 = qstr::n2_shells.id ();
		return Str (ternary_77502);
	}
	ternary_77502 = qstr::a_shell.id ();
	return Str (ternary_77502);
}

// vr_reload.qc:586
float VR_Reload_AtPouch (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_AtPouch);
	float ternary, t0;
	bool t1;
	// return VR_Reload_Immersive() &&
	// VR_HAND_FIELD(p, xHand, mainhand_hotspot, offhand_hotspot) == QVR_HS_AMMO_POUCH;
	t0 = qc::VR_Reload_Immersive ();
	t1 = t0 != 0.0f;
	if (t1)
	{
		if (xHand == G->TRUE_)
		{
			ternary = E (p)->mainhand_hotspot;
		}
		else
		{
			ternary = E (p)->offhand_hotspot;
		}
		t1 = ternary == G->IID_EMPATHY_SHIELDS_;
	}
	return t0 && t1;
}

// vr_reload.qc:595
float VR_Reload_MagNailFrame (float xWeapon, float xCount)
{
	const FnFrame frame (fnum::VR_Reload_MagNailFrame);
	bool t0;
	// if(xWeapon != WID_NAILGUN && xWeapon != WID_SUPER_NAILGUN && xWeapon != WID_NAILPISTOL)
	t0 = (xWeapon != 6.0f) && (xWeapon != 7.0f);
	if (t0 && (xWeapon != 29.0f))
	{
		// return 0;
		return 0.0f;
	}
	// if(xCount >= 2)
	if (xCount >= 2.0f)
	{
		// return 0;
		return 0.0f;
	}
	// if(xCount >= 1)
	if (xCount >= 1.0f)
	{
		// return 1;
		return 1.0f;
	}
	// return 2;
	return 2.0f;
}

// vr_reload.qc:614
void VR_Reload_SetModel (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SetModel);
	float k;
	int ternary, ternary_77502;
	glm::vec3 lo, hi, v0, v1;
	// if(r.vr_ammo_front)
	if (E (r)->vr_ammo_front != 0.0f)
	{
		// setmodel(r, r.vr_ammo_front == WID_ROCKET_LAUNCHER ? VR_RELOAD_ROCKET :
		if (E (r)->vr_ammo_front == 10.0f)
		{
			ternary = G->VR_RELOAD_ROCKET_;
			// VR_HandGrenade_Model(r.vr_ammo_front == WID_PROXIMITY_GUN, r.vr_ammo_aid == AID_MULTI_ROCKETS));
		}
		else
		{
			ternary = qc::VR_HandGrenade_Model (float (E (r)->vr_ammo_front == 9.0f),
			                                    float (E (r)->vr_ammo_aid == qvr::ammoValue (qvr::AmmoId::multiRockets)))
			              .id ();
		}
		bi::setmodel (r, Str (ternary));
		// setsize(r, drawnbounds(r, 0), drawnbounds(r, 1));
		v0 = bi::drawnbounds (r, 0.0f);
		bi::setsize (r, v0, bi::drawnbounds (r, 1.0f));
		// return;
		return;
	}
	// if(r.vr_ammo_wid)
	if (E (r)->vr_ammo_wid != 0.0f)
	{
		// setmodel(r, VR_Reload_MagModel(r.vr_ammo_wid));
		bi::setmodel (r, Str (QI (qc::VR_Reload_MagModel (E (r)->vr_ammo_wid).bits ())));
		// r.frame = VR_Reload_MagNailFrame(r.vr_ammo_wid, r.vr_ammo_count);
		r.set (&qfields::frame, qc::VR_Reload_MagNailFrame (E (r)->vr_ammo_wid, E (r)->vr_ammo_count));
		// r.vr_ammo_cap = WeaponIdToBaseClipSize(r.vr_ammo_wid); // (how full it is, for its loot beam: vr_lootbeams.cpp)
		r.set (&qfields::vr_ammo_cap, qc::WeaponIdToBaseClipSize (E (r)->vr_ammo_wid));
		// float k = propvalue(r, "size"); // (its prop slot's Size, as drawn: the model's own bounds were twice the drawn magazine)
		k = bi::propvalue (r, qstr::size);
		// if(k <= 0)
		if (k <= 0.0f)
		{
			// k = 1;
			k = 1.0f;
		}
		// setsize(r, modelbounds(r, 0) * k, modelbounds(r, 1) * k);
		v0 = bi::modelbounds (r, 0.0f) * k;
		v1 = bi::modelbounds (r, 1.0f) * k;
		bi::setsize (r, v0, v1);
		// return;
		return;
	}
	// setmodel(r, r.vr_ammo_count >= 2 ? VR_RELOAD_PAIR : VR_RELOAD_SHELL);
	if (E (r)->vr_ammo_count >= 2.0f)
	{
		ternary_77502 = G->VR_RELOAD_PAIR_;
	}
	else
	{
		ternary_77502 = G->VR_RELOAD_SHELL_;
	}
	bi::setmodel (r, Str (ternary_77502));
	// vector lo = modelbounds(r, 0);
	lo = bi::modelbounds (r, 0.0f);
	// vector hi = modelbounds(r, 1);
	hi = bi::modelbounds (r, 1.0f);
	// setsize(r, lo * 1.25, hi * 1.25); // (its prop slot's Size: as the spent shells are drawn)
	bi::setsize (r, lo * 1.25f, hi * 1.25f);
	// };
}

// vr_reload.qc:644
float VR_Reload_IsSpentMag (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_IsSpentMag);
	float t0, t1;
	// return r.vr_ammo_wid && r.vr_ammo_count <= 0;
	t0 = E (r)->vr_ammo_wid;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (r)->vr_ammo_count <= 0.0f;
	}
	return t0 && t1;
}

// vr_reload.qc:650
float VR_Reload_RefundFits (Ent p, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RefundFits);
	float t0;
	// return VR_AmmoUtil_GetAmmoCountByAmmoId(p, r.vr_ammo_aid) + r.vr_ammo_count <= VR_MaxAmmo(p, r.vr_ammo_aid);
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, E (r)->vr_ammo_aid);
	t0 = F (OFS_RETURN) + E (r)->vr_ammo_count;
	t0 = t0 <= qc::VR_MaxAmmo (p, E (r)->vr_ammo_aid);
	return t0;
}

// vr_reload.qc:657
float VR_Reload_Refund (Ent p, Ent r, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Refund);
	float t0, t3;
	// if(VR_Reload_IsSpentMag(r))
	t0 = qc::VR_Reload_IsSpentMag (r) != 0.0f;
	if (QI (t0))
	{
		// VR_Reload_Log(sprintf("%s is spent: not back in the pouch, it falls (hand %g)", VR_Reload_Desc(r), xHand));
		I (OFS_RETURN) = qc::VR_Reload_Desc (r).id ();
		qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::s_is_spent_not_back_in, F (OFS_RETURN), xHand).bits ()))));
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Reload_RefundFits(p, r))
	t0 = qc::VR_Reload_RefundFits (p, r);
	// pouchspeed (his note vrtesthall_2026-12-04_00-57-11: "if I detach a magazine ... from the gun and try to put it
	// back into the ammo pouch, it gets rejected"): a gun's magazine his hand puts back goes in while the reserve is at
	// most full, over its most by that magazine at most (a gun given or picked up loaded with the reserve full --
	// impulse 9, his holster_ammo scene -- held rounds the pouch had no room for: "the pouch is full", the full-up
	// cue). A second one over full, loose rounds (shells, a revolver's), one falling in (VR_Reload_PouchCatchFrame) or
	// one picked up by touch keep the most.
	if (!QI (t0) && E (r)->vr_ammo_wid != 0.0f && E (r)->carry_player == p &&
	    qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, E (r)->vr_ammo_aid) <= qc::VR_MaxAmmo (p, E (r)->vr_ammo_aid))
	{
		t0 = G->TRUE_;
	}
	if (!QI (t0))
	{
		// VR_Reload_Haptic(p, xHand, 0.12, 30, 0.8);
		qc::VR_Reload_Haptic (p, xHand, 0.119999997f, 30.0f, 0.800000012f);
		// VR_Reload_Log("the pouch is full: the round stays out");
		qc::VR_Reload_Log (qstr::the_pouch_is_full_the_round);
		// return FALSE;
		return 0.0f;
	}
	// VR_AmmoUtil_AddAmmoCountByAmmoId(p, r.vr_ammo_aid, r.vr_ammo_count);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (p, E (r)->vr_ammo_aid, E (r)->vr_ammo_count);
	// VR_Reload_AmmoChanged(p);
	qc::VR_Reload_AmmoChanged (p);
	// if(r.carry_player != world)
	if (E (r)->carry_player != G->world)
	{
		// VR_Hand_Release(r.carry_player, xHand, "reload");
		qc::VR_Hand_Release (E (r)->carry_player, xHand, qstr::reload);
		// r.carry_player = world;
		r.set (&qfields::carry_player, G->world);
	}
	// VR_Reload_Sound(p, VRGetHandChannel(xHand), "vr/reload_pouch.wav", 0.6);
	qc::VR_Reload_Sound (p,
	                     (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                         (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                     qstr::vr_reload_pouch_wav,
	                     0.600000024f);
	// VR_Reload_Haptic(p, xHand, 0.08, 90, 0.6);
	qc::VR_Reload_Haptic (p, xHand, 0.0799999982f, 90.0f, 0.600000024f);
	// VR_Reload_Log(sprintf("%s back in the pouch (hand %g): %g left", VR_Reload_Desc(r), xHand,
	// VR_AmmoUtil_GetAmmoCountByAmmoId(p, r.vr_ammo_aid)));
	t3 = qc::VR_Reload_Desc (r).bits ();
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, E (r)->vr_ammo_aid);
	qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::s_back_in_the_pouch_hand, t3, xHand, F (OFS_RETURN)).bits ()))));
	// remove(r);
	bi::remove (r);
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:687
void VR_Reload_RoundUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RoundUse);
	const Ent self = game::self ();
	float t1 = F (79526); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || !other.ishuman)
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = !E (G->other)->ishuman;
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// VR_Reload_Refund(other, self, self.handtouch_hand);
	qc::VR_Reload_Refund (G->other, G->self, self->handtouch_hand);
	// };
}

// vr_reload.qc:698
void VR_Reload_Impact (Ent self, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Impact);
	float k, t0, t1;
	int ternary, ternary_77502;
	// systhrow (sysauditB Reloading 10): a magazine dropped or thrown (not a loose round) sounds as it lands, its kind's
	// impact (a metal magazine's, a cell's); was silent. Its small damage is a light prop's (ROUND23 "Thrown magazines hit
	// as light props": VR_Prop_Flung, now the one strike VR_Thrown_Strike), not added here.
	if (self->vr_ammo_wid != 0.0f && self->vr_ammo_front == 0.0f)
	{
		constexpr float soundSpeed = 1.0f; // m/s: a magazine landing slower is silent
		if (xSpeed < soundSpeed || G->time < self->vr_ammo_tink + 0.12f)
		{
			return;
		}
		self.set (&qfields::vr_ammo_tink, G->time);
		// its kind: a cell (plasma, lava: a light tink, a round's) or a metal magazine (bullets, nails: the impact table's
		// bash on metal, a round's tink if it has none)
		const bool cell = self->vr_ammo_aid == G->AID_PLASMA_ || self->vr_ammo_aid == G->AID_LAVA_NAILS_;
		const Str metal = cell ? qstr::empty : bi::impactsound (3.0f, 9.0f, 0.0f); // VR_MAT_METAL, VR_HIT_BASH
		const Str snd = QCPP_SNE (metal, qstr::empty) ? metal : (cell ? qstr::vr_shell_tink2_wav : qstr::vr_shell_tink1_wav);
		const float volume = qbi::min_ (1.0f, (0.3f + xSpeed * 0.12f) * qbi::cvar_hget (G->cvarh_vr_reload_volume));
		qc::sound (self, 0.0f, snd, volume, 1.0f); // CHAN_AUTO, ATTN_NORM
		return;
	}
	// if(self.vr_ammo_wid || self.vr_ammo_front || xSpeed < 0.6 || time < self.vr_ammo_tink + 0.12)
	t0 = self->vr_ammo_wid;
	t0 = t0 || self->vr_ammo_front;
	t1 = xSpeed < 0.600000024f;
	if ((t0 || t1) || G->time < (self->vr_ammo_tink + 0.119999997f))
	{
		// return;
		return;
	}
	// self.vr_ammo_tink = time;
	self.set (&qfields::vr_ammo_tink, G->time);
	// float k = floor(random() * 3);
	k = qbi::floor (qbi::random () * 3.0f);
	// sound(self, CHAN_AUTO, k < 1 ? "vr/shell_tink1.wav" : (k < 2 ? "vr/shell_tink2.wav" : "vr/shell_tink3.wav"),
	if (k < 1.0f)
	{
		ternary = qstr::vr_shell_tink1_wav.id ();
	}
	else
	{
		if (k < 2.0f)
		{
			ternary_77502 = qstr::vr_shell_tink2_wav.id ();
		}
		else
		{
			ternary_77502 = qstr::vr_shell_tink3_wav.id ();
		}
		ternary = ternary_77502;
		// min(1, (0.25 + xSpeed * 0.15) * cvar_hget(cvarh_vr_reload_volume)), ATTN_STATIC);
	}
	t0 = 0.25f + (xSpeed * 0.150000006f);
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_reload_volume);
	qc::sound (self, G->cVR_OffHand, Str (ternary), qbi::min_ (1.0f, t0), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// vr_reload.qc:711
void VR_Reload_Lose (Ent r, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Lose);
	// VR_Reload_Log(sprintf("%s lost (%s)", VR_Reload_Desc(r), xWhy));
	I (OFS_RETURN) = qc::VR_Reload_Desc (r).id ();
	qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::s_lost_s, F (OFS_RETURN), xWhy).bits ()))));
	// remove(r);
	bi::remove (r);
	// };
}

// vr_reload.qc:722
void VR_Reload_CellSparks (Ent p, float xHand, Ent r, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_CellSparks);
	float t1 = F (79526); // (read before written on a path: the VM's slot)
	float n;
	glm::vec3 at, ternary;
	// float n = cvar_hget(cvarh_vr_reload_battery_sparks);
	n = qbi::cvar_hget (G->cvarh_vr_reload_battery_sparks);
	// if(n <= 0 || r.vr_ammo_wid != WID_LIGHTNING)
	if (n <= 0.0f || E (r)->vr_ammo_wid != 11.0f)
	{
		// return;
		return;
	}
	// vector at = VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary = E (p)->loadportpos;
	}
	else
	{
		ternary = E (p)->offloadportpos;
	}
	at = ternary;
	// if(vlen(at - VRGetEntHandPos(p, xHand)) > 64)
	t1 = qbi::vlen (at - ((E (p)->handpos * float (xHand != G->cVR_OffHand)) +
	                      (E (p)->offhandpos * float (xHand == G->cVR_OffHand)))) > 64.0f;
	if (QI (t1))
	{
		// at = VR_Reload_MagRef(r);
		at = qc::VR_Reload_MagRef (r);
	}
	// particle2(at, '0 0 0', QVR_PARTICLE_PRESET_CONTACTSPARKS, n);
	bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_PARTICLE_PRESET_CONTACTSPARKS_, n);
	// VR_Reload_Log(sprintf("the cell's contact sparks (%s): %g", xHow, n));
	qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::the_cell_s_contact_sparks_s, xHow, n).bits ()))));
	// };
}

// vr_reload.qc:740
Str VR_Reload_SmokerName (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SmokerName);
	int ternary;
	// return r.vr_ammo_wid == WID_LIGHTNING ? "cell" : "lava nail magazine";
	if (E (r)->vr_ammo_wid == 11.0f)
	{
		ternary = qstr::cell.id ();
		return Str (ternary);
	}
	ternary = qstr::lava_nail_magazine.id ();
	return Str (ternary);
}

// vr_reload.qc:748
void VR_Reload_CellSpent (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_CellSpent);
	float t1 = F (79527); // (read before written on a path: the VM's slot)
	float t, t0, t2;
	// float t = cvar_hget(cvarh_vr_reload_battery_smoke_time);
	t = qbi::cvar_hget (G->cvarh_vr_reload_battery_smoke_time);
	// if(!(r.vr_ammo_wid == WID_LIGHTNING || (r.vr_ammo_wid && r.vr_ammo_aid == AID_LAVA_NAILS)) || r.vr_ammo_count > 0 ||
	t0 = E (r)->vr_ammo_wid == 11.0f;
	if (!QI (t0))
	{
		t1 = E (r)->vr_ammo_wid;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = E (r)->vr_ammo_aid == G->AID_LAVA_NAILS_;
		}
		t1 = t1 && t2;
	}
	t0 = !(t0 || t1) || E (r)->vr_ammo_count > 0.0f;
	// t <= 0)
	if (t0 || (t <= 0.0f))
	{
		// return;
		return;
	}
	// r.vr_ammo_smoke = time + t;
	r.set (&qfields::vr_ammo_smoke, G->time + t);
	// r.vr_ammo_puffs = 0;
	r.set (&qfields::vr_ammo_puffs, 0.0f);
	// r.vr_ammo_smoke_from = time;
	r.set (&qfields::vr_ammo_smoke_from, G->time);
	// r.nextthink = time + 0.05;
	r.set (&qfields::nextthink, G->time + 0.0500000007f);
	// VR_Reload_Log(sprintf("a spent %s smoking for %g s", VR_Reload_SmokerName(r), t));
	I (OFS_RETURN) = qc::VR_Reload_SmokerName (r).id ();
	qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::a_spent_s_smoking_for_g, F (OFS_RETURN), t).bits ()))));
	// };
}

// vr_reload.qc:763
void VR_Reload_CellSmoke (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_CellSmoke);
	float t, t0, t2;
	int ternary;
	// if(!r.vr_ammo_smoke)
	if (!QI (E (r)->vr_ammo_smoke))
	{
		// return;
		return;
	}
	// float t = max(0.1, cvar_hget(cvarh_vr_reload_battery_smoke_time));
	t = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_reload_battery_smoke_time));
	// if(time >= r.vr_ammo_smoke)
	if (G->time >= E (r)->vr_ammo_smoke)
	{
		// VR_Reload_Log(sprintf("the spent %s stopped smoking after %.1f s: %g wisps%s", VR_Reload_SmokerName(r),
		I (OFS_RETURN) = qc::VR_Reload_SmokerName (r).id ();
		// time - r.vr_ammo_smoke_from, r.vr_ammo_puffs, r.carry_player != world ? " (held)" : ""));
		t0 = G->time - E (r)->vr_ammo_smoke_from;
		t2 = F (OFS_RETURN);
		if (E (r)->carry_player != G->world)
		{
			ternary = qstr::held.id ();
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		qc::VR_Reload_Log (Str (Str (
		    QI (bi::sprintf (qstr::the_spent_s_stopped_smoking_after, t2, t0, E (r)->vr_ammo_puffs, ternary).bits ()))));
		// r.vr_ammo_smoke = 0;
		r.set (&qfields::vr_ammo_smoke, 0.0f);
		// return;
		return;
	}
	// if(random() < 0.35 + 0.65 * (r.vr_ammo_smoke - time) / t)
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < (0.349999994f + ((0.649999976f * (E (r)->vr_ammo_smoke - G->time)) / t)))
	{
		// particle2(VR_Reload_MagRef(r), '0 0 0', QVR_PARTICLE_PRESET_BATTERYSMOKE, 1);
		QSETV (OFS_PARM0, qc::VR_Reload_MagRef (r));
		QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
		F (OFS_PARM2) = G->QVR_PARTICLE_PRESET_BATTERYSMOKE_;
		F (OFS_PARM3) = 1.0f;
		QCPP_BUILTIN (128022, 4, 67); // particle2
		// r.vr_ammo_puffs = r.vr_ammo_puffs + 1;
		r.set (&qfields::vr_ammo_puffs, E (r)->vr_ammo_puffs + 1.0f);
	}
	// };
}

// vr_reload.qc:786
void VR_Reload_RoundThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RoundThink);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	float t2 = F (79537); // (read before written on a path: the VM's slot)
	float life, ternary, t0;
	// VR_Reload_CellSmoke(self);
	qc::VR_Reload_CellSmoke (self);
	// if(self.vr_shootnade)
	if (self->vr_shootnade != 0.0f)
	{
		// VR_GrenShot_Update(self); // (a launcher's round: shots meet it lying about, not in a hand)
		qc::VR_GrenShot_Update (self);
	}
	// float life = cvar_hget(cvarh_vr_reload_loose_time);
	life = qbi::cvar_hget (G->cvarh_vr_reload_loose_time);
	// if(self.carry_player != world || (!(self.flags & FL_ONGROUND) && vlen(self.velocity) > 1))
	t0 = self->carry_player != G->world;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_ONGROUND_);
		if (QI (t1))
		{
			t2 = qbi::vlen (self->velocity) > 1.0f;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// self.vr_ammo_born = time;
		self.set (&qfields::vr_ammo_born, G->time);
	}
	// if(self.carry_player != world || life <= 0 || time < self.vr_ammo_born + life)
	t1 = life <= 0.0f;
	t0 = (self->carry_player != G->world) || t1;
	if (!QI (t0))
	{
		t1 = G->time < (self->vr_ammo_born + life);
	}
	if (t0 || t1)
	{
		// self.alpha = 0;
		self.set (&qfields::alpha, 0.0f);
		// self.nextthink = time + ((self.vr_ammo_smoke || self.vr_shootnade) ? 0.1 : 0.25);
		t0 = self->vr_ammo_smoke;
		if (t0 || self->vr_shootnade)
		{
			ternary = 0.100000001f;
		}
		else
		{
			ternary = 0.25f;
		}
		self.set (&qfields::nextthink, G->time + ternary);
		// return;
		return;
	}
	// if(!self.alpha)
	if (!QI (self->alpha))
	{
		// self.alpha = 1;
		self.set (&qfields::alpha, 1.0f);
	}
	// self.alpha = self.alpha - 0.05;
	self.set (&qfields::alpha, self->alpha - 0.0500000007f);
	// if(self.alpha <= 0.05)
	if (self->alpha <= 0.0500000007f)
	{
		// VR_Reload_Lose(self, "faded away");
		qc::VR_Reload_Lose (self, qstr::faded_away);
		// return;
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_reload.qc:819
void VR_Reload_MakeRoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MakeRoom);
	float t1 = F (79527); // (read before written on a path: the VM's slot)
	float most, n;
	int e, oldest, t0;
	// float most = max(1, cvar_hget(cvarh_vr_reload_loose_max));
	most = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_reload_loose_max));
	// float n = 0;
	n = 0.0f;
	// entity e = VR_Reload_NextRound(world);
	e = qc::VR_Reload_NextRound (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.carry_player == world)
		if (E (e)->carry_player == G->world)
		{
			// n++;
			n = n + 1.0f;
		}
		// e = VR_Reload_NextRound(e);
		e = qc::VR_Reload_NextRound (Ent (e)).ofs ();
	}
	// }
	// while(n >= most)
	for (;;)
	{
		frame.loop ();
		if (!(n >= most))
			break;
		// entity oldest = world;
		oldest = G->world.ofs ();
		// e = VR_Reload_NextRound(world);
		e = qc::VR_Reload_NextRound (G->world).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.carry_player == world && (oldest == world || e.vr_ammo_born < oldest.vr_ammo_born))
			t0 = QI (E (e)->carry_player == G->world);
			if (t0)
			{
				t1 = oldest == G->world.ofs () || E (e)->vr_ammo_born < E (oldest)->vr_ammo_born;
			}
			if (QF (t0) && t1)
			{
				// oldest = e;
				oldest = e;
			}
			// e = VR_Reload_NextRound(e);
			e = qc::VR_Reload_NextRound (Ent (e)).ofs ();
		}
		// }
		// if(oldest == world)
		if (oldest == G->world.ofs ())
		{
			// return;
			return;
		}
		// VR_Reload_Lose(oldest, "too many lying about");
		qc::VR_Reload_Lose (Ent (oldest), qstr::too_many_lying_about);
		// n--;
		n = n + -1.0f;
	}
	// }
	// };
}

// vr_reload.qc:855
void VR_Reload_RoundBoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RoundBoom);
	float ternary, t0;
	int p;
	// entity p = self.carry_player;
	p = E (G->self)->carry_player.ofs ();
	// if(p != world)
	if (p != G->world.ofs ())
	{
		// VR_Hand_Release(p, p.mainhand_held == self ? cVR_MainHand : cVR_OffHand, "reload");
		if (E (p)->mainhand_held == G->self)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		qc::VR_Hand_Release (Ent (p), ternary, qstr::reload);
		// self.carry_player = world;
		game::self ().set (&qfields::carry_player, G->world);
	}
	// VR_Reload_Log(sprintf("%s set off at %v (%s's)", VR_Reload_Desc(self), self.origin, self.owner.classname));
	I (OFS_RETURN) = qc::VR_Reload_Desc (G->self).id ();
	qc::VR_Reload_Log (Str (Str (QI (
	    bi::sprintf (qstr::s_set_off_at_v_s, F (OFS_RETURN), E (G->self)->origin, E (E (G->self)->owner)->classname.bits ())
	        .bits ()))));
	// self.classname = "vr_ammo_spent"; // (no longer a round: VR_Reload_NextRound; nor taken while it goes off)
	game::self ().set (&qfields::classname, qstr::vr_ammo_spent);
	// self.flags = self.flags - (self.flags & (FL_FORCEGRABBABLE | FL_EASYHANDTOUCH));
	t0 = E (G->self)->flags - (float)((int)E (G->self)->flags & (int)40960.0f);
	game::self ().set (&qfields::flags, t0);
	// self.handtouch = SUB_Null;
	game::self ().set (&qfields::handtouch, G->SUB_Null);
	// self.carry_use = SUB_Null;
	game::self ().set (&qfields::carry_use, G->SUB_Null);
	// self.movetype = MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// GrenadeExplode();
	qc::GrenadeExplode ();
	// };
}

// vr_reload.qc:877
Ent VR_Reload_MakeRound (float xWid, float xAid, float xCount, glm::vec3 xOrg, glm::vec3 xAngles)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MakeRound);
	float front, ternary_77512, t0;
	int r, ternary, ternary_77511;
	// float front = vr_reload_make_front;
	front = G->vr_reload_make_front;
	// vr_reload_make_front = 0;
	G->vr_reload_make_front = 0.0f;
	// VR_Reload_MakeRoom();
	qc::VR_Reload_MakeRoom ();
	// if(front == WID_GRENADE_LAUNCHER || front == WID_PROXIMITY_GUN)
	if ((front == 8.0f) || (front == 9.0f))
	{
		// return VR_HandGrenade_Make(world, front, xAid, xOrg, xAngles);
		return qc::VR_HandGrenade_Make (G->world, front, xAid, xOrg, xAngles);
	}
	// entity r = spawn();
	r = bi::spawn ().ofs ();
	// r.classname = xWid ? VR_RELOAD_MAGCLASS : (front ? VR_RELOAD_FRONTCLASS : VR_RELOAD_CLASS);
	if (xWid != 0.0f)
	{
		ternary = G->VR_RELOAD_MAGCLASS_;
	}
	else
	{
		if (front != 0.0f)
		{
			ternary_77511 = G->VR_RELOAD_FRONTCLASS_;
		}
		else
		{
			ternary_77511 = G->VR_RELOAD_CLASS_;
		}
		ternary = ternary_77511;
	}
	Ent (r).set (&qfields::classname, game::Str (ternary));
	// r.vr_ammo_wid = xWid;
	Ent (r).set (&qfields::vr_ammo_wid, xWid);
	// r.vr_ammo_front = front;
	Ent (r).set (&qfields::vr_ammo_front, front);
	// r.vr_ammo_aid = xAid;
	Ent (r).set (&qfields::vr_ammo_aid, xAid);
	// r.vr_ammo_count = xCount;
	Ent (r).set (&qfields::vr_ammo_count, xCount);
	// VR_Reload_SetModel(r);
	qc::VR_Reload_SetModel (Ent (r));
	// r.skin = (xWid && (xAid == AID_LAVA_NAILS || xAid == AID_PLASMA)) ? 1 : 0; // (the lava nails' and plasma's look)
	t0 = xWid != 0.0f;
	if (QI (t0))
	{
		t0 = (xAid == G->AID_LAVA_NAILS_) || (xAid == G->AID_PLASMA_);
	}
	if (xWid && t0)
	{
		ternary_77512 = 1.0f;
	}
	else
	{
		ternary_77512 = 0.0f;
	}
	Ent (r).set (&qfields::skin, ternary_77512);
	// if(front && xAid == AID_MULTI_ROCKETS)
	if (front && (xAid == qvr::ammoValue (qvr::AmmoId::multiRockets)))
	{
		// r.skin = 1; // (the multi-rocket's: the grenades are VR_HandGrenade_Make's)
		Ent (r).set (&qfields::skin, 1.0f);
	}
	// setorigin(r, xOrg);
	bi::setorigin (Ent (r), xOrg);
	// r.angles = xAngles;
	Ent (r).set (&qfields::angles, xAngles);
	// r.movetype = MOVETYPE_TOSS;
	Ent (r).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// r.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (r).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// r.flags = r.flags | FL_FORCEGRABBABLE | FL_EASYHANDTOUCH;
	Ent (r).set (&qfields::flags,
	             (float)((int)(float)((int)E (r)->flags | (int)G->FL_FORCEGRABBABLE_) |
	                     (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// r.handtouch = VR_Reload_RoundUse; // (VR_Carry_Setup keeps it as carry_use: its pickup)
	Ent (r).set (&qfields::handtouch, G->VR_Reload_RoundUse);
	// if(xWid)
	if (xWid != 0.0f)
	{
		// r.touch = forcegrabbable_touch;
		Ent (r).set (&qfields::touch, G->forcegrabbable_touch);
		// r.throwhit = QVR_THROWHIT_HIT;
		Ent (r).set (&qfields::throwhit, G->TRUE_);
		// else
		// r.touch = SUB_Null;
	}
	else
	{
		Ent (r).set (&qfields::touch, G->SUB_Null);
		// r.throwhit = QVR_THROWHIT_NEVER_HIT; // (a shell or a launcher's round thrown hurts nothing)
		Ent (r).set (&qfields::throwhit, 0.0f);
		// r.owner = world;
	}
	Ent (r).set (&qfields::owner, G->world);
	// SetThrownWeaponDealDamage(r, FALSE);
	qc::SetThrownWeaponDealDamage (Ent (r), G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(r, FALSE);
	qc::SetThrownWeaponDisappearOnHit (Ent (r), G->cVR_OffHand);
	// VR_Carry_Setup(r);
	qc::VR_Carry_Setup (Ent (r));
	// r.vr_impact = VR_Reload_Impact;
	Ent (r).set (&qfields::vr_impact, G->VR_Reload_Impact);
	// r.vr_ammo_born = time;
	Ent (r).set (&qfields::vr_ammo_born, G->time);
	// r.think = VR_Reload_RoundThink;
	Ent (r).set (&qfields::think, G->VR_Reload_RoundThink);
	// r.nextthink = time + 0.25;
	Ent (r).set (&qfields::nextthink, G->time + 0.25f);
	// if(front)
	if (front != 0.0f)
	{
		// r.vr_ammo_boom = VR_Reload_RoundBoom;
		Ent (r).set (&qfields::vr_ammo_boom, G->VR_Reload_RoundBoom);
		// VR_GrenShot_Make(r);
		qc::VR_GrenShot_Make (Ent (r));
		// VR_GrenShot_Update(r);
		qc::VR_GrenShot_Update (Ent (r));
		// r.nextthink = time + 0.1;
		Ent (r).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// return r;
	return Ent (r);
}

// vr_reload.qc:943
void VR_Reload_MarkFresh (Ent r, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MarkFresh);
	// r.vr_ammo_fresh = TRUE;
	r.set (&qfields::vr_ammo_fresh, G->TRUE_);
	// r.vr_ammo_fresh_at = time;
	r.set (&qfields::vr_ammo_fresh_at, G->time);
	// r.vr_ammo_fresh_from = p;
	r.set (&qfields::vr_ammo_fresh_from, p);
	// };
}

// vr_reload.qc:954
glm::vec3 VR_Reload_SeatedMagAngles (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SeatedMagAngles);
	float t0;
	glm::vec3 up, fwd, ternary, a;
	// if(!VR_Reload_HasMagBox(p, xHand))
	t0 = qc::VR_Reload_HasMagBox (p, xHand);
	if (!QI (t0))
	{
		// return VRGetEntHandRot(p, xHand);
		return (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand));
	}
	// vector up = normalize(VR_Reload_MagBoxUp(p, xHand));
	up = qbi::normalize (qc::VR_Reload_MagBoxUp (p, xHand));
	// vector fwd = VR_HAND_FIELD(p, xHand, magboxy, offmagboxy);
	if (xHand == G->TRUE_)
	{
		ternary = E (p)->magboxy;
	}
	else
	{
		ternary = E (p)->offmagboxy;
	}
	fwd = ternary;
	// if(VRGetEntWeapon(p, xHand) != WID_SUPER_NAILGUN)
	if (((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand))) != 7.0f)
	{
		// fwd = -fwd;
		fwd = glm::vec3 (0.0f, 0.0f, 0.0f) - fwd;
	}
	// fwd = normalize(fwd - up * (fwd * up));
	fwd = qbi::normalize (fwd - (up * qdot (fwd, up)));
	// if(fwd == '0 0 0' || up == '0 0 0')
	if (qveq (fwd, glm::vec3 (0.0f, 0.0f, 0.0f)) || qveq (up, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return VRGetEntHandRot(p, xHand);
		return (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand));
	}
	// vector a = vectoangles(fwd); // (a model's pitch: up positive)
	a = bi::vectoangles (fwd);
	// makevectors('-1 0 0' * a_x + '0 1 0' * a_y);
	bi::makevectors ((glm::vec3 (-1.0f, 0.0f, 0.0f) * a.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * a.y));
	// a_z = atan2(up * v_right, up * v_up) * 57.29578;
	a.z = bi::atan2 (qdot (up, G->v_right), qdot (up, G->v_up)) * 57.2957802f;
	// return a;
	return a;
}

// vr_reload.qc:979
glm::vec3 VR_Reload_MagOutWay (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagOutWay);
	float t0;
	glm::vec3 v0;
	// if(VR_Reload_HasMagBox(p, xHand))
	t0 = qc::VR_Reload_HasMagBox (p, xHand) != 0.0f;
	if (QI (t0))
	{
		// return -normalize(VR_Reload_MagBoxUp(p, xHand));
		v0 = glm::vec3 (0.0f, 0.0f, 0.0f) - qbi::normalize (qc::VR_Reload_MagBoxUp (p, xHand));
		return v0;
	}
	// makevectors(VRGetEntHandRot(p, xHand));
	bi::makevectors (
	    (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand)));
	// return -v_up;
	return glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up;
}

// The motion `p` carries what leaves his guns with (the shared helper: a magazine out, a live round thrown out, flat and
// VR alike): his own velocity, plus a mover's he stands on (a lift, a train: MOVETYPE_PUSH moves him by his origin, not
// his velocity). The hands' velocity (.handvel) is relative to him; this makes it the world's (his words 2026-12-01:
// "Magazines ejected during flatscreen reload animations do not seem to carry the player's movement as momentum").
glm::vec3 VR_Reload_CarrierVel (int p)
{
	QCPP_VM ();
	glm::vec3 v = E (p)->velocity;
	const Ent ground = E (p)->groundentity;
	if (((int)E (p)->flags & (int)G->FL_ONGROUND_) && ground != G->world && ground->movetype == 7.0f) // MOVETYPE_PUSH
	{
		v = v + ground->velocity;
	}
	return v;
}

// vr_reload.qc:990
void VR_Reload_MagFly (Ent p, float xHand, Ent r, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagFly);
	int t0;
	glm::vec3 v0;
	// r.velocity = xVel; (plus the motion he carries: VR_Reload_CarrierVel)
	r.set (&qfields::velocity, xVel + qc::VR_Reload_CarrierVel (p.ofs ()));
	// r.vr_ammo_ejected_by = p; // (falling into his pouch, it's collected: VR_Reload_PouchCatchFrame)
	r.set (&qfields::vr_ammo_ejected_by, p);
	// r.vr_ammo_ejected_hand = xHand;
	r.set (&qfields::vr_ammo_ejected_hand, xHand);
	// VR_Reload_MarkFresh(r, p); // (not back in by contact until it has left the wells: VR_Reload_LooseFrame)
	qc::VR_Reload_MarkFresh (r, p);
	// r.avelocity = '0 0 1' * (crandom() * 200) + '1 0 0' * (crandom() * 300);
	t0 = QI (qc::crandom () * 200.0f);
	v0 = glm::vec3 (0.0f, 0.0f, 1.0f) * QF (t0);
	t0 = QI (qc::crandom () * 300.0f);
	v0 = v0 + (glm::vec3 (1.0f, 0.0f, 0.0f) * QF (t0));
	r.set (&qfields::avelocity, v0);
	// r.flags = r.flags - (r.flags & FL_ONGROUND);
	t0 = QI (E (r)->flags - (float)((int)E (r)->flags & (int)G->FL_ONGROUND_));
	r.set (&qfields::flags, QF (t0));
	// };
}

// vr_reload.qc:1003
Ent VR_Reload_Eject (Ent p, float xHand, glm::vec3 xVel, float xInto, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Eject);
	float w, f, n, asSeated, asHand, t8, t9, t12, t13, t15, t19;
	int r, how;
	glm::vec3 well, ternary, seatedAs, seatedUp, aim, v10, v12, v15, v16;
	// float w = VRGetEntWeapon(p, xHand);
	w = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E (p)->weaponflags * (xHand != G->cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// float n = VRGetEntWeaponClip(p, xHand);
	n = qc::VRGetEntWeaponClip (p, xHand);
	// vector well = VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary = E (p)->loadportpos;
	}
	else
	{
		ternary = E (p)->offloadportpos;
	}
	well = ternary;
	// if(VR_Reload_HasMagBox(p, xHand))
	t8 = qc::VR_Reload_HasMagBox (p, xHand) != 0.0f;
	if (QI (t8))
	{
		// well = VR_Reload_MagBoxPos(p, xHand); // (where it was: its middle, the round's origin)
		well = qc::VR_Reload_MagBoxPos (p, xHand);
	}
	// if(vlen(well - VRGetEntHandPos(p, xHand)) > 64)
	t9 = qbi::vlen (well - ((E (p)->handpos * float (xHand != G->cVR_OffHand)) +
	                        (E (p)->offhandpos * float (xHand == G->cVR_OffHand)))) > 64.0f;
	if (QI (t9))
	{
		// well = VRGetEntHandPos(p, xHand); // (no port reported: a bot's, a test's)
		well = (E (p)->handpos * float (xHand != G->cVR_OffHand)) + (E (p)->offhandpos * float (xHand == G->cVR_OffHand));
	}
	// vector seatedAs = VR_Reload_SeatedMagAngles(p, xHand);
	seatedAs = qc::VR_Reload_SeatedMagAngles (p, xHand);
	// entity r = VR_Reload_MakeRound(w, WeaponIdToAmmoId(w, f), n, well, seatedAs);
	r = qc::VR_Reload_MakeRound (w, qc::WeaponIdToAmmoId (w, f), n, well, seatedAs).ofs ();
	// VRSetEntWeaponClip(p, xHand, 0);
	qc::VRSetEntWeaponClip (p, xHand, 0.0f);
	// VRSetEntWeaponFlags(p, xHand, f | QVR_WPNFLAG_NOMAG);
	qc::VRSetEntWeaponFlags (p, xHand, (float)((int)f | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// VR_Reload_AmmoChanged(p);
	qc::VR_Reload_AmmoChanged (p);
	// VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_mag_out.wav", 1);
	qc::VR_Reload_Sound (p,
	                     (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	                     qstr::vr_reload_mag_out_wav,
	                     1.0f);
	// VR_Reload_Haptic(p, xHand, 0.06, 120, 0.7);
	qc::VR_Reload_Haptic (p, xHand, 0.0599999987f, 120.0f, 0.699999988f);
	// if(xInto >= 0)
	if (xInto >= 0.0f)
	{
		// vr_carry_quiet = TRUE;
		G->vr_carry_quiet = G->TRUE_;
		// VR_Carry_Start(p, xInto, r);
		qc::VR_Carry_Start (p, xInto, Ent (r));
		// vr_carry_quiet = FALSE;
		G->vr_carry_quiet = G->cVR_OffHand;
		// VR_Reload_MarkFresh(r, p);
		qc::VR_Reload_MarkFresh (Ent (r), p);
		// VR_Reload_Haptic(p, xInto, 0.1, 90, 0.8);
		qc::VR_Reload_Haptic (p, xInto, 0.100000001f, 90.0f, 0.800000012f);
		// else
		// VR_Reload_MagFly(p, xHand, r, xVel);
	}
	else
	{
		qc::VR_Reload_MagFly (p, xHand, Ent (r), xVel);
		// string how = "";
	}
	how = qstr::empty.id ();
	// if(VR_Reload_HasMagBox(p, xHand) && cvar_hget(cvarh_vr_reload_debug) >= 1)
	t12 = qc::VR_Reload_HasMagBox (p, xHand);
	t13 = t12 != 0.0f;
	if (QI (t13))
	{
		t13 = qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 1.0f;
	}
	if (t12 && t13)
	{
		// vector seatedUp = normalize(VR_Reload_MagBoxUp(p, xHand));
		seatedUp = qbi::normalize (qc::VR_Reload_MagBoxUp (p, xHand));
		// float asSeated = VR_Reload_RoundAxis(r) * seatedUp;
		asSeated = qdot (qc::VR_Reload_RoundAxis (Ent (r)), seatedUp);
		// r.angles = VRGetEntHandRot(p, xHand);
		v10 = (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand));
		Ent (r).set (&qfields::angles, v10);
		// float asHand = VR_Reload_RoundAxis(r) * seatedUp;
		asHand = qdot (qc::VR_Reload_RoundAxis (Ent (r)), seatedUp);
		// r.angles = seatedAs;
		Ent (r).set (&qfields::angles, seatedAs);
		// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
		t13 = qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 2.0f;
		if (QI (t13))
		{
			// makevectors(VRGetEntHandRot(p, xHand));
			bi::makevectors ((E (p)->handrot * float (xHand != G->cVR_OffHand)) +
			                 (E (p)->offhandrot * float (xHand == G->cVR_OffHand)));
			// vector aim = v_forward;
			aim = G->v_forward;
			// makevectors('-1 0 0' * seatedAs_x + '0 1 0' * seatedAs_y + '0 0 1' * seatedAs_z);
			v12 = (glm::vec3 (-1.0f, 0.0f, 0.0f) * seatedAs.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * seatedAs.y);
			bi::makevectors (v12 + (glm::vec3 (0.0f, 0.0f, 1.0f) * seatedAs.z));
			// VRGetEntHandRot(p, xHand), v_forward * aim));
			v16 = (E (p)->handrot * float (xHand != G->cVR_OffHand)) +
			      (E (p)->offhandrot * float (xHand == G->cVR_OffHand));
			bi::dprint (bi::sprintf (qstr::reload_seated_v_the_hand_v, seatedAs, v16, qdot (G->v_forward, aim)));
		}
		// "along the way out of the well", asSeated, asHand, vlen(xVel), xVel_z, normalize(xVel) *
		t15 = qbi::vlen (xVel);
		// VR_Reload_MagOutWay(p, xHand));
		v15 = qbi::normalize (xVel);
		t19 = qdot (v15, qc::VR_Reload_MagOutWay (p, xHand));
		how = bi::sprintf (qstr::its_feed_end_along_the_seated, asSeated, asHand, t15, xVel.z, t19).id ();
	}
	// VR_Anim_Event(p, "mag_out", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event (p, qstr::mag_out, xHand, xHow);
	// VR_Reload_Log(sprintf("%s out of the gun (hand %g, %s)%s", VR_Reload_Desc(r), xHand, xHow, how));
	I (OFS_RETURN) = qc::VR_Reload_Desc (Ent (r)).id ();
	qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::s_out_of_the_gun_hand, F (OFS_RETURN), xHand, xHow, how).bits ()))));
	// VR_Reload_CellSparks(p, xHand, r, "taken out");
	qc::VR_Reload_CellSparks (p, xHand, Ent (r), qstr::taken_out);
	// VR_Reload_CellSpent(r);
	qc::VR_Reload_CellSpent (Ent (r));
	// return r;
	return Ent (r);
}

// vr_reload.qc:1090
glm::vec3 VR_Reload_MagOutVel (Ent p, float xHand, glm::vec3 xOut)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagOutVel);
	float pop, most, t1;
	glm::vec3 hand, v3, v4;
	// float pop = max(0, cvar_hget(cvarh_vr_nailpistol_mag_eject_speed));
	pop = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_speed));
	// vector hand = VRGetEntHandVel(p, xHand) * VRMetersToUnits() * max(0, cvar_hget(cvarh_vr_nailpistol_mag_eject_hand));
	v4 = (E (p)->handvel * float (xHand != G->cVR_OffHand)) + (E (p)->offhandvel * float (xHand == G->cVR_OffHand));
	v3 = v4 * qc::VRMetersToUnits ();
	hand = v3 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_hand));
	// float most = pop * vr_reload_out_hand_most;
	most = pop * G->vr_reload_out_hand_most;
	// if(vlen(hand) > most)
	t1 = qbi::vlen (hand) > most;
	if (QI (t1))
	{
		// hand = normalize(hand) * most;
		hand = qbi::normalize (hand) * most;
	}
	// return xOut * pop + hand;
	return (xOut * pop) + hand;
}

// vr_reload.qc:1103
void VR_Reload_MagOutRelease (Ent p, float xHand, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagOutRelease);
	float bit, ternary, ternary_77515, ternary_77516, t2, t3, t4;
	int ternary_77513, r;
	glm::vec3 at, as, way, vel, v9;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// if(!(p.vr_mag_out & bit))
	if (!QI ((float)((int)E (p)->vr_mag_out & (int)bit)))
	{
		// return;
		return;
	}
	// p.vr_mag_out = p.vr_mag_out - bit;
	p.set (&qfields::vr_mag_out, E (p)->vr_mag_out - bit);
	// vector at = VRGetEntHandPos(p, xHand);
	at = (E (p)->handpos * float (xHand != G->cVR_OffHand)) + (E (p)->offhandpos * float (xHand == G->cVR_OffHand));
	// vector as = VRGetEntHandRot(p, xHand);
	as = (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand));
	// makevectors(as);
	bi::makevectors (as);
	// vector way = -v_up;
	way = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up;
	// if(VRGetEntWeaponInst(p, xHand) == VR_HAND_FIELD(p, xHand, vr_mag_out_inst1, vr_mag_out_inst0) &&
	I (OFS_RETURN) = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	t3 = F (OFS_RETURN);
	if (xHand == G->TRUE_)
	{
		ternary_77513 = E (p)->vr_mag_out_inst1.ofs ();
	}
	else
	{
		ternary_77513 = E (p)->vr_mag_out_inst0.ofs ();
	}
	t2 = QI (t3) == ternary_77513;
	if (QI (t2))
	{
		// VR_Reload_HasMagBox(p, xHand) && vlen(VR_Reload_MagBoxPos(p, xHand) - at) <= 64)
		F (OFS_RETURN) = qc::VR_Reload_HasMagBox (p, xHand);
	}
	if ((t2 && F (OFS_RETURN)) && qbi::vlen (qc::VR_Reload_MagBoxPos (p, xHand) - at) <= 64.0f)
	{
		// at = VR_Reload_MagBoxPos(p, xHand);
		at = qc::VR_Reload_MagBoxPos (p, xHand);
		// as = VR_Reload_SeatedMagAngles(p, xHand);
		as = qc::VR_Reload_SeatedMagAngles (p, xHand);
		// way = -normalize(VR_Reload_MagBoxUp(p, xHand));
		way = glm::vec3 (0.0f, 0.0f, 0.0f) - qbi::normalize (qc::VR_Reload_MagBoxUp (p, xHand));
	}
	// entity r = VR_Reload_MakeRound(WID_NAILPISTOL, VR_HAND_FIELD(p, xHand, vr_mag_out_aid1, vr_mag_out_aid0),
	if (xHand == G->TRUE_)
	{
		ternary_77515 = E (p)->vr_mag_out_aid1;
	}
	else
	{
		ternary_77515 = E (p)->vr_mag_out_aid0;
		// VR_HAND_FIELD(p, xHand, vr_mag_out_n1, vr_mag_out_n0), at, as);
	}
	if (xHand == G->TRUE_)
	{
		ternary_77516 = E (p)->vr_mag_out_n1;
	}
	else
	{
		ternary_77516 = E (p)->vr_mag_out_n0;
	}
	r = qc::VR_Reload_MakeRound (29.0f, ternary_77515, ternary_77516, at, as).ofs ();
	// vector vel = VR_Reload_MagOutVel(p, xHand, way);
	vel = qc::VR_Reload_MagOutVel (p, xHand, way);
	// VR_Reload_MagFly(p, xHand, r, vel);
	qc::VR_Reload_MagFly (p, xHand, Ent (r), vel);
	// vr_reload_out_r = r;
	G->vr_reload_out_r = Ent (r);
	// vr_reload_out_at = at;
	G->vr_reload_out_at = at;
	// vr_reload_out_way = way;
	G->vr_reload_out_way = way;
	// vr_reload_out_vel = vel;
	G->vr_reload_out_vel = vel;
	// vr_reload_out_hand = VRGetEntHandVel(p, xHand) * VRMetersToUnits();
	v9 = (E (p)->handvel * float (xHand != G->cVR_OffHand)) + (E (p)->offhandvel * float (xHand == G->cVR_OffHand));
	G->vr_reload_out_hand = v9 * qc::VRMetersToUnits ();
	// VR_Anim_Event(p, "mag_out", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event (p, qstr::mag_out, xHand, xHow);
	// VR_Reload_Log(sprintf("%s out of the gun (hand %g, %s): out along its way at %.0f u/s, %.0f u/s in all", VR_Reload_Desc(r), xHand,
	I (OFS_RETURN) = qc::VR_Reload_Desc (Ent (r)).id ();
	// xHow, vel * way, vlen(vel)));
	t3 = qdot (vel, way);
	t4 = F (OFS_RETURN);
	F (OFS_RETURN) = qbi::vlen (vel);
	qc::VR_Reload_Log (
	    Str (Str (QI (bi::sprintf (qstr::s_out_of_the_gun_hand_2, t4, xHand, xHow, t3, F (OFS_RETURN)).bits ()))));
	// VR_Reload_CellSpent(r);
	qc::VR_Reload_CellSpent (Ent (r));
	// };
}

// vr_reload.qc:1139
void VR_Reload_MagOutStart (Ent p, float xHand, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagOutStart);
	float bit, ternary, f, n, aid, at;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E (p)->weaponflags * (xHand != G->cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// float n = VRGetEntWeaponClip(p, xHand);
	n = qc::VRGetEntWeaponClip (p, xHand);
	// float aid = WeaponIdToAmmoId(VRGetEntWeapon(p, xHand), f);
	aid = qc::WeaponIdToAmmoId ((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand)),
	                            f);
	// float at = time + max(0, cvar_hget(cvarh_vr_nailpistol_mag_eject_time));
	at = G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_time));
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// p.vr_mag_out_at1 = at;
		p.set (&qfields::vr_mag_out_at1, at);
		// p.vr_mag_out_n1 = n;
		p.set (&qfields::vr_mag_out_n1, n);
		// p.vr_mag_out_aid1 = aid;
		p.set (&qfields::vr_mag_out_aid1, aid);
		// p.vr_mag_out_inst1 = VRGetEntWeaponInst(p, xHand);
		p.set (&qfields::vr_mag_out_inst1, qc::VRGetEntWeaponInst (p, xHand));
		// else
		// p.vr_mag_out_at0 = at;
	}
	else
	{
		p.set (&qfields::vr_mag_out_at0, at);
		// p.vr_mag_out_n0 = n;
		p.set (&qfields::vr_mag_out_n0, n);
		// p.vr_mag_out_aid0 = aid;
		p.set (&qfields::vr_mag_out_aid0, aid);
		// p.vr_mag_out_inst0 = VRGetEntWeaponInst(p, xHand);
		p.set (&qfields::vr_mag_out_inst0, qc::VRGetEntWeaponInst (p, xHand));
		// p.vr_mag_out = p.vr_mag_out | bit;
	}
	p.set (&qfields::vr_mag_out, (float)((int)E (p)->vr_mag_out | (int)bit));
	// VRSetEntWeaponClip(p, xHand, 0);
	qc::VRSetEntWeaponClip (p, xHand, 0.0f);
	// VRSetEntWeaponFlags(p, xHand, f | QVR_WPNFLAG_NOMAG);
	qc::VRSetEntWeaponFlags (p, xHand, (float)((int)f | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// VR_Reload_AmmoChanged(p);
	qc::VR_Reload_AmmoChanged (p);
	// VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_mag_out.wav", 1);
	qc::VR_Reload_Sound (p,
	                     (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	                     qstr::vr_reload_mag_out_wav,
	                     1.0f);
	// VR_Reload_Haptic(p, xHand, 0.06, 120, 0.7);
	qc::VR_Reload_Haptic (p, xHand, 0.0599999987f, 120.0f, 0.699999988f);
	// if(at <= time)
	if (at <= G->time)
	{
		// VR_Reload_MagOutRelease(p, xHand, xHow);
		qc::VR_Reload_MagOutRelease (p, xHand, xHow);
	}
	// };
}

// vr_reload.qc:1176
void VR_Reload_EjectOut (Ent p, float xHand, float xPush, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_EjectOut);
	glm::vec3 out, v3, v4;
	// if(VRGetEntWeapon(p, xHand) == WID_NAILPISTOL)
	if (((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand))) == 29.0f)
	{
		// VR_Reload_MagOutStart(p, xHand, xHow);
		qc::VR_Reload_MagOutStart (p, xHand, xHow);
		// return;
		return;
	}
	// vector out = VR_Reload_MagOutWay(p, xHand);
	out = qc::VR_Reload_MagOutWay (p, xHand);
	// out_z = min(-0.35, out_z);
	out.z = qbi::min_ (-0.349999994f, out.z);
	// VR_Reload_Eject(p, xHand, VRGetEntHandVel(p, xHand) * VRMetersToUnits() + normalize(out) * xPush, -1, xHow);
	v4 = (E (p)->handvel * float (xHand != G->cVR_OffHand)) + (E (p)->offhandvel * float (xHand == G->cVR_OffHand));
	v3 = v4 * qc::VRMetersToUnits ();
	v4 = qbi::normalize (out) * xPush;
	qc::VR_Reload_Eject (p, xHand, v3 + v4, -1.0f, xHow);
	// };
}

// vr_reload.qc:1189
void VR_Reload_MagOutFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagOutFrame);
	float h, hand, ternary, ternary_77502, ternary_77504, t0, t1;
	int ternary_77503;
	// if(!self.vr_mag_out)
	if (!QI (self->vr_mag_out))
	{
		// return;
		return;
	}
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// float hand = h ? cVR_OffHand : cVR_MainHand;
		if (h != 0.0f)
		{
			ternary = G->cVR_OffHand;
		}
		else
		{
			ternary = G->TRUE_;
		}
		hand = ternary;
		// if(self.vr_mag_out & (hand == cVR_MainHand ? 2 : 1))
		t0 = self->vr_mag_out;
		t1 = hand == G->TRUE_;
		if (QI (t1))
		{
			ternary_77502 = 2.0f;
		}
		else
		{
			ternary_77502 = 1.0f;
		}
		if ((float)((int)t0 & (int)ternary_77502) != 0.0f)
		{
			// if(self.health <= 0 || !self.ishuman)
			t0 = self->health <= 0.0f;
			if (!QI (t0))
			{
				t1 = !self->ishuman;
			}
			if (t0 || t1)
			{
				// VR_Reload_MagOutRelease(self, hand, "its player dead");
				qc::VR_Reload_MagOutRelease (self, hand, qstr::its_player_dead);
				// else if(VRGetEntWeaponInst(self, hand) != VR_HAND_FIELD(self, hand, vr_mag_out_inst1, vr_mag_out_inst0))
			}
			else
			{
				t1 = qc::VRGetEntWeaponInst (self, hand).bits ();
				if (hand == G->TRUE_)
				{
					ternary_77503 = self->vr_mag_out_inst1.ofs ();
				}
				else
				{
					ternary_77503 = self->vr_mag_out_inst0.ofs ();
				}
				if (QI (t1) != ternary_77503)
				{
					// VR_Reload_MagOutRelease(self, hand, "its gun gone from the hand");
					qc::VR_Reload_MagOutRelease (self, hand, qstr::its_gun_gone_from_the_hand);
					// else if(time >= VR_HAND_FIELD(self, hand, vr_mag_out_at1, vr_mag_out_at0))
				}
				else
				{
					if (hand == G->TRUE_)
					{
						ternary_77504 = self->vr_mag_out_at1;
					}
					else
					{
						ternary_77504 = self->vr_mag_out_at0;
					}
					if (G->time >= ternary_77504)
					{
						// VR_Reload_MagOutRelease(self, hand, "the button");
						qc::VR_Reload_MagOutRelease (self, hand, qstr::the_button);
					}
					// }
				}
			}
		}
		h = h + 1.0f;
	}
	// };
}

// vr_reload.qc:1218
void VR_Reload_SeatMagInto (float xGunHand, Ent r, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SeatMagInto);
	const Ent self = game::self ();
	float gunHand, xHand, over, t2, t8, t12, t13;
	int ternary, ternary_77506, ternary_77507;
	// float gunHand = xGunHand;
	gunHand = xGunHand;
	// float xHand = VRGetOtherHand(gunHand);
	xHand = (G->cVR_OffHand * (gunHand != G->cVR_OffHand)) + (gunHand == G->cVR_OffHand);
	// VR_Reload_MagOutRelease(self, gunHand, "a new one seated"); // (the last one still sliding out: gone first)
	qc::VR_Reload_MagOutRelease (G->self, gunHand, qstr::a_new_one_seated);
	// VR_Reload_TakeKind(gunHand, r.vr_ammo_aid); // (ammomags: a lava nails' magazine makes it fire lava nails)
	qc::VR_Reload_TakeKind (gunHand, E (r)->vr_ammo_aid);
	// float over = r.vr_ammo_count - VR_ClipSizeIn(self, gunHand);
	t2 = E (r)->vr_ammo_count;
	over = t2 - qc::VR_ClipSizeIn (G->self, gunHand);
	// if(over > 0)
	if (over > 0.0f)
	{
		// r.vr_ammo_count = r.vr_ammo_count - over;
		r.set (&qfields::vr_ammo_count, E (r)->vr_ammo_count - over);
		// VR_AmmoUtil_AddAmmoCountByAmmoId(self, r.vr_ammo_aid, over);
		qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, E (r)->vr_ammo_aid, over);
	}
	// VRSetEntWeaponClip(self, gunHand, r.vr_ammo_count);
	qc::VRSetEntWeaponClip (G->self, gunHand, E (r)->vr_ammo_count);
	// VRSetEntWeaponFlags(self, gunHand, VRGetEntWeaponFlags(self, gunHand) - (VRGetEntWeaponFlags(self, gunHand) &
	t8 = (self->weaponflags * (gunHand != G->cVR_OffHand)) + (self->weaponflags2 * (gunHand == G->cVR_OffHand));
	// QVR_WPNFLAG_NOMAG));
	qc::VRSetEntWeaponFlags (G->self,
	                         gunHand,
	                         t8 - (float)((int)((self->weaponflags * (gunHand != G->cVR_OffHand)) +
	                                            (self->weaponflags2 * (gunHand == G->cVR_OffHand))) &
	                                      (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// if(xHeld)
	if (xHeld != 0.0f)
	{
		// VR_Hand_Release(self, xHand, "reload");
		qc::VR_Hand_Release (G->self, xHand, qstr::reload);
		// r.carry_player = world;
		r.set (&qfields::carry_player, G->world);
	}
	// if(gunHand == cVR_MainHand)
	if (gunHand == G->TRUE_)
	{
		// self.vr_mag_seated1 = time;
		self.set (&qfields::vr_mag_seated1, G->time);
		// else
		// self.vr_mag_seated0 = time;
	}
	else
	{
		self.set (&qfields::vr_mag_seated0, G->time);
		// VR_Reload_AmmoChanged(self);
	}
	qc::VR_Reload_AmmoChanged (G->self);
	// VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_mag_in.wav", 1);
	qc::VR_Reload_Sound (G->self,
	                     (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)),
	                     qstr::vr_reload_mag_in_wav,
	                     1.0f);
	// if(xHeld)
	if (xHeld != 0.0f)
	{
		// VR_Reload_Haptic(self, xHand, 0.06, 150, 0.9);
		qc::VR_Reload_Haptic (G->self, xHand, 0.0599999987f, 150.0f, 0.899999976f);
		// if(!cvar_hget(cvarh_vr_reload_mag_release))
		t12 = qbi::cvar_hget (G->cvarh_vr_reload_mag_release);
		if (!QI (t12))
		{
			// VR_Hand_Busy(self, xHand, VR_HOLD_MAGREHOLD, world, "seated");
			qc::VR_Hand_Busy (G->self, xHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_, G->world, qstr::seated);
		}
		// VR_Reload_Haptic(self, gunHand, 0.1, 60, 0.9);
	}
	qc::VR_Reload_Haptic (G->self, gunHand, 0.100000001f, 60.0f, 0.899999976f);
	// VR_Anim_Event(self, "mag_in", gunHand, xHeld ? "held" : "contact"); // (the animation recorder's: vr_animrec.cpp)
	if (xHeld != 0.0f)
	{
		ternary = qstr::held_2.id ();
	}
	else
	{
		ternary = qstr::contact.id ();
	}
	qc::VR_Anim_Event (G->self, qstr::mag_in, gunHand, Str (ternary));
	// VR_Reload_Log(sprintf("%s seated (hand %g%s): the gun holds %g", VR_Reload_Desc(r), gunHand,
	// xHeld ? "" : (vr_reload_by_pouch ? ", from the pouch" : ", a loose one by contact"), r.vr_ammo_count));
	t13 = qc::VR_Reload_Desc (r).bits ();
	if (xHeld != 0.0f)
	{
		ternary_77506 = qstr::empty.id ();
	}
	else
	{
		if (G->vr_reload_by_pouch != 0.0f)
		{
			ternary_77507 = qstr::from_the_pouch.id ();
		}
		else
		{
			ternary_77507 = qstr::a_loose_one_by_contact.id ();
		}
		ternary_77506 = ternary_77507;
	}
	qc::VR_Reload_Log (Str (
	    Str (QI (bi::sprintf (qstr::s_seated_hand_g_s_the, t13, gunHand, ternary_77506, E (r)->vr_ammo_count).bits ()))));
	// VR_Reload_CellSparks(self, gunHand, r, "seated");
	qc::VR_Reload_CellSparks (G->self, gunHand, r, qstr::seated);
	// remove(r);
	bi::remove (r);
	// };
}

// vr_reload.qc:1267
void VR_Reload_SeatMag (float xHand, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SeatMag);
	// VR_Reload_SeatMagInto(VRGetOtherHand(xHand), r, TRUE);
	qc::VR_Reload_SeatMagInto ((G->cVR_OffHand * (xHand != G->cVR_OffHand)) + float (xHand == G->cVR_OffHand), r, G->TRUE_);
	// };
}

// vr_reload.qc:1273
float VR_Reload_PortRadius (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PortRadius);
	// if(xWeapon == WID_SUPER_SHOTGUN)
	if (xWeapon == 5.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_sshot_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_port_sshot_radius);
	}
	// if(xWeapon == WID_NAILGUN)
	if (xWeapon == 6.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_nail_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_port_nail_radius);
	}
	// if(xWeapon == WID_SUPER_NAILGUN)
	if (xWeapon == 7.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_snail_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_port_snail_radius);
	}
	// if(xWeapon == WID_LIGHTNING)
	if (xWeapon == 11.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_light_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_port_light_radius);
	}
	// if(xWeapon == WID_NAILPISTOL)
	if (xWeapon == 29.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_npistol_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_port_npistol_radius);
	}
	// if(xWeapon == WID_REVOLVER)
	if (xWeapon == 31.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_revolver_radius); // (its cylinder's back face)
		return qbi::cvar_hget (G->cvarh_vr_reload_port_revolver_radius);
	}
	// if(xWeapon == WID_GRENADE_LAUNCHER)
	if (xWeapon == 8.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_gl_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_port_gl_radius);
	}
	// if(xWeapon == WID_PROXIMITY_GUN)
	if (xWeapon == 9.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_prox_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_port_prox_radius);
	}
	// if(xWeapon == WID_ROCKET_LAUNCHER)
	if (xWeapon == 10.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_rl_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_port_rl_radius);
	}
	// return cvar_hget(cvarh_vr_reload_port_shot_radius);
	return qbi::cvar_hget (G->cvarh_vr_reload_port_shot_radius);
}

// vr_reload.qc:1315
float VR_Reload_PortRadiusOf (Ent self, float xWeapon, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PortRadiusOf);
	// if(xWeapon == WID_SUPER_SHOTGUN && AD_Widowmaker(xInst))
	if (xWeapon == 5.0f && qc::AD_Widowmaker (self, xInst))
	{
		// return cvar_hget(cvarh_vr_reload_port_widow_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_port_widow_radius);
	}
	// if(xWeapon == WID_LIGHTNING && AD_PlasmaGunInst(xInst))
	if (xWeapon == 11.0f && qc::AD_PlasmaGunInst (self, xInst))
	{
		// return cvar_hget(cvarh_vr_reload_port_adplasma_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_port_adplasma_radius);
	}
	// return VR_Reload_PortRadius(xWeapon);
	return qc::VR_Reload_PortRadius (xWeapon);
}

// vr_reload.qc:1329
float VR_Reload_PortRadiusIn (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PortRadiusIn);
	float t4;
	// return VR_Reload_PortRadiusOf(VRGetEntWeapon(p, xHand), VRGetEntWeaponInst(p, xHand));
	t4 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	return qc::VR_Reload_PortRadiusOf (game::self (), t4, Ent (Ent (QI (qc::VRGetEntWeaponInst (p, xHand).bits ()))));
}

// vr_reload.qc:1335
float VR_Reload_MagRadius (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagRadius);
	// if(xWid == WID_NAILGUN)
	if (xWid == 6.0f)
	{
		// return cvar_hget(cvarh_vr_reload_mag_nail_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_mag_nail_radius);
	}
	// if(xWid == WID_SUPER_NAILGUN)
	if (xWid == 7.0f)
	{
		// return cvar_hget(cvarh_vr_reload_mag_snail_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_mag_snail_radius);
	}
	// if(xWid == WID_LIGHTNING)
	if (xWid == 11.0f)
	{
		// return cvar_hget(cvarh_vr_reload_mag_light_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_mag_light_radius);
	}
	// if(xWid == WID_NAILPISTOL)
	if (xWid == 29.0f)
	{
		// return cvar_hget(cvarh_vr_reload_mag_npistol_radius);
		return qbi::cvar_hget (G->cvarh_vr_reload_mag_npistol_radius);
	}
	// return 0;
	return 0.0f;
}

// vr_reload.qc:1359
glm::vec3 VR_Reload_MagRef (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagRef);
	float top, k;
	glm::vec3 off, v0, v1;
	// float top = 3.3;
	top = 3.29999995f;
	// vector off = '0 0 0';
	off = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(r.vr_ammo_wid == WID_SUPER_NAILGUN)
	switch (qcpp_case (E (r)->vr_ammo_wid))
	{
		case 7:
			// top = 4.7;
			top = 4.69999981f;
			// off = cvar_hget(cvarh_vr_reload_mag_snail_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_snail_y) * '0 1 0' +
			v0 = qbi::cvar_hget (G->cvarh_vr_reload_mag_snail_x) * glm::vec3 (1.0f, 0.0f, 0.0f);
			v1 = qbi::cvar_hget (G->cvarh_vr_reload_mag_snail_y) * glm::vec3 (0.0f, 1.0f, 0.0f);
			v0 = v0 + v1;
			// cvar_hget(cvarh_vr_reload_mag_snail_z) * '0 0 1';
			v1 = qbi::cvar_hget (G->cvarh_vr_reload_mag_snail_z) * glm::vec3 (0.0f, 0.0f, 1.0f);
			off = v0 + v1;
			// else if(r.vr_ammo_wid == WID_LIGHTNING)
			break;
		case 11:
			// top = 3.6;
			top = 3.5999999f;
			// off = cvar_hget(cvarh_vr_reload_mag_light_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_light_y) * '0 1 0' +
			v0 = qbi::cvar_hget (G->cvarh_vr_reload_mag_light_x) * glm::vec3 (1.0f, 0.0f, 0.0f);
			v1 = qbi::cvar_hget (G->cvarh_vr_reload_mag_light_y) * glm::vec3 (0.0f, 1.0f, 0.0f);
			v0 = v0 + v1;
			// cvar_hget(cvarh_vr_reload_mag_light_z) * '0 0 1';
			v1 = qbi::cvar_hget (G->cvarh_vr_reload_mag_light_z) * glm::vec3 (0.0f, 0.0f, 1.0f);
			off = v0 + v1;
			// else if(r.vr_ammo_wid == WID_NAILPISTOL)
			break;
		case 29:
			// top = 2.76; // (make_nailpistol_mags.py: its body's top; the nails peek 0.3 over it)
			top = 2.75999999f;
			// off = cvar_hget(cvarh_vr_reload_mag_npistol_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_npistol_y) * '0 1 0' +
			v0 = qbi::cvar_hget (G->cvarh_vr_reload_mag_npistol_x) * glm::vec3 (1.0f, 0.0f, 0.0f);
			v1 = qbi::cvar_hget (G->cvarh_vr_reload_mag_npistol_y) * glm::vec3 (0.0f, 1.0f, 0.0f);
			v0 = v0 + v1;
			// cvar_hget(cvarh_vr_reload_mag_npistol_z) * '0 0 1';
			v1 = qbi::cvar_hget (G->cvarh_vr_reload_mag_npistol_z) * glm::vec3 (0.0f, 0.0f, 1.0f);
			off = v0 + v1;
			// else
			// off = cvar_hget(cvarh_vr_reload_mag_nail_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_nail_y) * '0 1 0' +
			break;
		default:
			v0 = qbi::cvar_hget (G->cvarh_vr_reload_mag_nail_x) * glm::vec3 (1.0f, 0.0f, 0.0f);
			v1 = qbi::cvar_hget (G->cvarh_vr_reload_mag_nail_y) * glm::vec3 (0.0f, 1.0f, 0.0f);
			v0 = v0 + v1;
			// cvar_hget(cvarh_vr_reload_mag_nail_z) * '0 0 1';
			v1 = qbi::cvar_hget (G->cvarh_vr_reload_mag_nail_z) * glm::vec3 (0.0f, 0.0f, 1.0f);
			off = v0 + v1;
			// float k = propvalue(r, "size");
			break;
	}
	k = bi::propvalue (r, qstr::size);
	// if(k <= 0)
	if (k <= 0.0f)
	{
		// k = 1;
		k = 1.0f;
	}
	// makevectors('-1 0 0' * r.angles_x + '0 1 0' * r.angles_y + '0 0 1' * r.angles_z); // (a model's pitch is the other way)
	v0 = glm::vec3 (-1.0f, 0.0f, 0.0f) * E (r)->angles.x;
	v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * E (r)->angles.y);
	bi::makevectors (v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (r)->angles.z));
	// return r.origin + (v_forward * off_x - v_right * off_y + v_up * (top + off_z)) * k;
	v1 = (G->v_forward * off.x) - (G->v_right * off.y);
	return E (r)->origin + ((v1 + (G->v_up * (top + off.z))) * k);
}

// vr_reload.qc:1396
float VR_Reload_MagFits (Ent p, float xHand, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagFits);
	float t5 = F (79716); // (read before written on a path: the VM's slot)
	float t0, t7;
	// return r.vr_ammo_wid && VRGetEntWeapon(p, xHand) == r.vr_ammo_wid &&
	t0 = E (r)->vr_ammo_wid;
	if (t0 != 0.0f)
	{
		t7 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
		t5 = t7 == E (r)->vr_ammo_wid;
	}
	t0 = t0 && t5;
	if (QI (t0))
	{
		// VR_Reload_GunTakesAid(p, xHand, r.vr_ammo_aid);
		F (OFS_RETURN) = qc::VR_Reload_GunTakesAid (p, xHand, E (r)->vr_ammo_aid);
	}
	return t0 && F (OFS_RETURN);
}

// vr_reload.qc:1405
float VR_Reload_MagAtWell (float xHand, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagAtWell);
	float gunHand, t2;
	// float gunHand = VRGetOtherHand(xHand);
	gunHand = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// if(!VR_Reload_MagIn(self, gunHand))
	t2 = qc::VR_Reload_MagIn (G->self, gunHand);
	if (!QI (t2))
	{
		// VR_Reload_SeatMag(xHand, r);
		qc::VR_Reload_SeatMag (xHand, r);
		// return TRUE;
		return G->TRUE_;
	}
	// if(!r.vr_ammo_full)
	if (!QI (E (r)->vr_ammo_full))
	{
		// r.vr_ammo_full = TRUE;
		r.set (&qfields::vr_ammo_full, G->TRUE_);
		// VR_Reload_Haptic(self, xHand, 0.05, 40, 0.5); // (a magazine in already: knock it out)
		qc::VR_Reload_Haptic (G->self, xHand, 0.0500000007f, 40.0f, 0.5f);
	}
	// return FALSE;
	return 0.0f;
}

// vr_reload.qc:1430
float VR_Reload_KindOf (Ent self, float xWeapon, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_KindOf);
	float aid;
	bool t0;
	// vr_reload_kind_wid = 0;
	G->vr_reload_kind_wid = 0.0f;
	// vr_reload_kind_front = 0;
	G->vr_reload_kind_front = 0.0f;
	// vr_reload_kind_slug = FALSE;
	G->vr_reload_kind_slug = G->cVR_OffHand;
	// if(xWeapon == WID_FIST || xWeapon == WID_GRAPPLE)
	if ((xWeapon == 0.0f) || (xWeapon == 1.0f))
	{
		// return -1;
		return -1.0f;
	}
	// float aid = WeaponIdToAmmoId(xWeapon, xFlags);
	aid = qc::WeaponIdToAmmoId (xWeapon, xFlags);
	// if(aid == AID_SHELLS)
	if (aid == G->TRUE_)
	{
		// vr_reload_kind_slug = xWeapon == WID_REVOLVER;
		G->vr_reload_kind_slug = xWeapon == 31.0f;
		// return aid; // (the shotgun, the super shotgun, the grunts' shotgun: shells, by hand into the shotgun)
		return aid;
	}
	// if(VR_Reload_UsesMag(xWeapon))
	t0 = qc::VR_Reload_UsesMag (xWeapon) != 0.0f;
	if (t0)
	{
		// vr_reload_kind_wid = xWeapon;
		G->vr_reload_kind_wid = xWeapon;
		// return aid;
		return aid;
	}
	// if(VR_Reload_IsFront(xWeapon))
	t0 = qc::VR_Reload_IsFront (self, xWeapon) != 0.0f;
	if (t0)
	{
		// vr_reload_kind_front = xWeapon; // (its ammo mode's: the rockets, or the multi-rockets)
		G->vr_reload_kind_front = xWeapon;
		// return aid;
		return aid;
	}
	// return -1;
	return -1.0f;
}

// vr_reload.qc:1460
float VR_Reload_Corded (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Corded);
	// if(xWeapon == WID_LASER_CANNON)
	if (xWeapon == 12.0f)
	{
		// return cvar_hget(cvarh_vr_cellcord_laser);
		return bi::clientpref (game::self (), G->cvarh_vr_cellcord_laser);
	}
	// if(xWeapon == WID_MJOLNIR)
	if (xWeapon == 3.0f)
	{
		// return cvar_hget(cvarh_vr_cellcord_hammer);
		return bi::clientpref (game::self (), G->cvarh_vr_cellcord_hammer);
	}
	// if(xWeapon == WID_SUPERAXE)
	if (xWeapon == 18.0f)
	{
		// return cvar_hget(cvarh_vr_cellcord_superaxe);
		return bi::clientpref (game::self (), G->cvarh_vr_cellcord_superaxe);
	}
	// return FALSE;
	return 0.0f;
}

// vr_reload.qc:1483
void VR_Reload_PlayerFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PlayerFrame);
	const Ent self = game::self ();
	float t16 = F (77535); // (read before written on a path: the VM's slot)
	float corded, near_, ternary, split, h, hand, ternary_77505, ternary_77506, f, byMag, byMagKinds, aid,
	    ternary_77510, w, ternary_77512, ternary_77513, ternary_77514, ternary_77515, ternary_77516, ternary_77517,
	    ternary_77518, t0, t2, t5, t15;
	int t6;
	// VR_Reload_MagOutFrame();
	qc::VR_Reload_MagOutFrame (self);
	// float corded = FALSE;
	corded = 0.0f;
	// if(self.ishuman && VR_Reload_Immersive())
	t0 = self->ishuman;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Reload_Immersive ();
	}
	if (t0 && F (OFS_RETURN))
	{
		// corded = (VR_Reload_Corded(VRGetEntWeapon(self, cVR_MainHand)) || VR_Reload_Corded(VRGetEntWeapon(self, cVR_OffHand)));
		t0 = self->weapon;
		t2 = qc::VR_Reload_Corded (t0 + (self->weapon2 * 0.0f));
		if (!(t2 != 0.0f))
		{
			t5 = self->weapon2;
			F (OFS_RETURN) = qc::VR_Reload_Corded ((self->weapon * 0.0f) + t5);
		}
		corded = t2 || F (OFS_RETURN);
		// corded = (corded || (cvar_hget(cvarh_vr_cellcord_lance) && (DW_LanceHeld(cVR_MainHand) || DW_LanceHeld(cVR_OffHand))));
		t2 = corded != 0.0f;
		if (!QI (t2))
		{
			t2 = bi::clientpref (game::self (), G->cvarh_vr_cellcord_lance);
			t6 = QI (t2 != 0.0f);
			if (t6)
			{
				t6 = QI (qc::DW_LanceHeld (self, G->TRUE_));
				if (!(QF (t6) != 0.0f))
				{
					F (OFS_RETURN) = qc::DW_LanceHeld (self, G->cVR_OffHand);
				}
				t6 = QI (QF (t6) || F (OFS_RETURN));
			}
			t2 = t2 && QF (t6);
		}
		corded = corded || t2;
	}
	// if(corded)
	if (corded != 0.0f)
	{
		// self.vr_pouch_aid = AID_CELLS;
		self.set (&qfields::vr_pouch_aid, qvr::ammoValue (qvr::AmmoId::cells));
		// self.vr_pouch_wid = WID_LIGHTNING;
		self.set (&qfields::vr_pouch_wid, 11.0f);
		// self.vr_pouch_front = 0;
		self.set (&qfields::vr_pouch_front, 0.0f);
		// self.vr_pouch_slug = FALSE;
		self.set (&qfields::vr_pouch_slug, 0.0f);
	}
	// float near = corded ? -1 : VR_Reload_PouchNearHand();
	if (corded != 0.0f)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = qc::VR_Reload_PouchNearHand ();
	}
	near_ = ternary;
	// float split = -1; // (ammomags: the hand whose gun's two kinds split the pouch in halves; -1 none)
	split = -1.0f;
	// for(float h = 0; h < 2 && !corded; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!((h < 2.0f) && (!corded)))
			break;
		// float hand = h ? cVR_OffHand : cVR_MainHand;
		if (h != 0.0f)
		{
			ternary_77505 = G->cVR_OffHand;
		}
		else
		{
			ternary_77505 = G->TRUE_;
		}
		hand = ternary_77505;
		// if(near >= 0)
		if (near_ >= 0.0f)
		{
			// hand = h ? VRGetOtherHand(near) : near;
			if (h != 0.0f)
			{
				ternary_77506 = (G->cVR_OffHand * (near_ != G->cVR_OffHand)) + (near_ == G->cVR_OffHand);
			}
			else
			{
				ternary_77506 = near_;
			}
			hand = ternary_77506;
		}
		// float f = VRGetEntWeaponFlags(self, hand);
		f = (self->weaponflags * (hand != G->cVR_OffHand)) + (self->weaponflags2 * (hand == G->cVR_OffHand));
		// float byMag = VR_Reload_AmmoByMag(self, hand);
		byMag = qc::VR_Reload_AmmoByMag (G->self, hand);
		byMagKinds = 0.0f;
		// if(byMag)
		if (byMag != 0.0f)
		{
			// f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO); // (the right half's: its basic kind)
			f = f - (float)((int)f & (int)G->TRUE_);
			// (pouch: halves only with both kinds carried; the other kind alone fills the pouch as usual)
			byMagKinds = reloadPouchKinds (G->self.ofs (), hand);
			if (byMagKinds == 1.0f)
			{
				f = (float)((int)f | (int)G->TRUE_);
			}
		}
		// float aid = VR_Reload_KindOf(VRGetEntWeapon(self, hand), f);
		aid = qc::VR_Reload_KindOf (self,
		                            (self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand)),
		                            f);
		// if(aid >= 0 && self.ishuman && (VR_Reload_Immersive() || VR_FlatReload_ProcIn(self, hand)))
		t16 = self->ishuman;
		t15 = (aid >= 0.0f) && t16;
		if (QI (t15))
		{
			t16 = qc::VR_Reload_Immersive ();
			if (!(t16 != 0.0f))
			{
				F (OFS_RETURN) = qc::VR_FlatReload_ProcIn (G->self, hand);
			}
			t16 = t16 || F (OFS_RETURN);
		}
		if (t15 && t16)
		{
			// self.vr_pouch_aid = aid;
			self.set (&qfields::vr_pouch_aid, aid);
			// self.vr_pouch_wid = vr_reload_kind_wid;
			self.set (&qfields::vr_pouch_wid, G->vr_reload_kind_wid);
			// self.vr_pouch_front = vr_reload_kind_front;
			self.set (&qfields::vr_pouch_front, G->vr_reload_kind_front);
			// self.vr_pouch_slug = vr_reload_kind_slug;
			self.set (&qfields::vr_pouch_slug, G->vr_reload_kind_slug);
			// split = byMag ? hand : -1; (pouch: and both kinds carried)
			if (byMag != 0.0f && byMagKinds == 2.0f)
			{
				ternary_77510 = hand;
			}
			else
			{
				ternary_77510 = -1.0f;
			}
			split = ternary_77510;
			// break;
			break;
		}
		// }
		h = h + 1.0f;
	}
	// if(!self.vr_pouch_aid)
	if (!QI (self->vr_pouch_aid))
	{
		// self.vr_pouch_aid = AID_SHELLS;
		self.set (&qfields::vr_pouch_aid, G->TRUE_);
		// self.vr_pouch_wid = 0;
		self.set (&qfields::vr_pouch_wid, 0.0f);
		// self.vr_pouch_front = 0;
		self.set (&qfields::vr_pouch_front, 0.0f);
		// self.vr_pouch_slug = FALSE;
		self.set (&qfields::vr_pouch_slug, 0.0f);
	}
	// float w = self.vr_pouch_wid;
	w = self->vr_pouch_wid;
	// self.vr_pouch_kind = w == WID_NAILGUN ? 2 : (w == WID_SUPER_NAILGUN ? 3 : (w == WID_LIGHTNING ? 4 : 1));
	if (w == 6.0f)
	{
		ternary_77512 = 2.0f;
	}
	else
	{
		if (w == 7.0f)
		{
			ternary_77513 = 3.0f;
		}
		else
		{
			if (w == 11.0f)
			{
				ternary_77514 = 4.0f;
			}
			else
			{
				ternary_77514 = 1.0f;
			}
			ternary_77513 = ternary_77514;
		}
		ternary_77512 = ternary_77513;
	}
	self.set (&qfields::vr_pouch_kind, ternary_77512);
	// if(w == WID_NAILPISTOL)
	if (w == 29.0f)
	{
		// self.vr_pouch_kind = 2 + 16; // (a nailgun's kind, its 16 the nail pistol's magazines: vr_pouchitems.cpp)
		self.set (&qfields::vr_pouch_kind, 18.0f);
	}
	// w = self.vr_pouch_front;
	w = self->vr_pouch_front;
	// if(w)
	if (w != 0.0f)
	{
		// self.vr_pouch_kind = w == WID_ROCKET_LAUNCHER ? 5 : (w == WID_GRENADE_LAUNCHER ? 6 : 7);
		if (w == 10.0f)
		{
			ternary_77515 = 5.0f;
		}
		else
		{
			if (w == 8.0f)
			{
				ternary_77516 = 6.0f;
			}
			else
			{
				ternary_77516 = 7.0f;
			}
			ternary_77515 = ternary_77516;
		}
		self.set (&qfields::vr_pouch_kind, ternary_77515);
	}
	// if(self.vr_pouch_aid == AID_LAVA_NAILS || self.vr_pouch_aid == AID_PLASMA || self.vr_pouch_aid == AID_MULTI_ROCKETS ||
	t15 = self->vr_pouch_aid == G->AID_LAVA_NAILS_;
	if (!QI (t15))
	{
		t16 = self->vr_pouch_aid == G->AID_PLASMA_;
	}
	t15 = t15 || t16;
	if (!QI (t15))
	{
		t16 = self->vr_pouch_aid == qvr::ammoValue (qvr::AmmoId::multiRockets);
	}
	t15 = t15 || t16;
	if (!QI (t15))
	{
		// (self.vr_pouch_kind == 1 && self.vr_pouch_slug))
		t16 = (self->vr_pouch_kind == 1.0f) && self->vr_pouch_slug;
	}
	if (t15 || t16)
	{
		// self.vr_pouch_kind = self.vr_pouch_kind + 8; // (the clients draw them glowing, or the multi-rounds: skin 1)
		t16 = QF (QCPP_ADDRESS (G->self, fld::vr_pouch_kind, 129643));
		QCPP_STOREP (QI (t16), QI (self->vr_pouch_kind + 8.0f));
	}
	// self.vr_pouch_count = VR_AmmoUtil_GetAmmoCountByAmmoId(self, self.vr_pouch_aid);
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, self->vr_pouch_aid);
	self.set (&qfields::vr_pouch_count, F (OFS_RETURN));
	// self.vr_pouch_kind2 = 0;
	self.set (&qfields::vr_pouch_kind2, 0.0f);
	// self.vr_pouch_count2 = 0;
	self.set (&qfields::vr_pouch_count2, 0.0f);
	// if(split >= 0 && !(self.vr_pouch_kind & 8))
	if (split >= 0.0f && !(float)((int)self->vr_pouch_kind & (int)8.0f))
	{
		// self.vr_pouch_kind2 = self.vr_pouch_kind + 8;
		self.set (&qfields::vr_pouch_kind2, self->vr_pouch_kind + 8.0f);
		// self.vr_pouch_count2 = VR_AmmoUtil_GetAmmoCountByAmmoId(self, VR_Reload_KindAid(self, split, TRUE));
		F (OFS_RETURN) = qc::VR_Reload_KindAid (G->self, split, G->TRUE_);
		F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, F (OFS_RETURN));
		self.set (&qfields::vr_pouch_count2, F (OFS_RETURN));
	}
	// self.vr_ammomag = (VR_Reload_AmmoByMag(self, cVR_OffHand) ? 1 : 0) + (VR_Reload_AmmoByMag(self, cVR_MainHand) ? 2 : 0);
	t15 = qc::VR_Reload_AmmoByMag (G->self, G->cVR_OffHand) != 0.0f;
	if (QI (t15))
	{
		ternary_77517 = 1.0f;
	}
	else
	{
		ternary_77517 = 0.0f;
	}
	t15 = qc::VR_Reload_AmmoByMag (G->self, G->TRUE_) != 0.0f;
	if (QI (t15))
	{
		ternary_77518 = 2.0f;
	}
	else
	{
		ternary_77518 = 0.0f;
	}
	self.set (&qfields::vr_ammomag, ternary_77517 + ternary_77518);
	// };
}

// vr_reload.qc:1571
float VR_Reload_PouchKind (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchKind);
	const Ent self = game::self ();
	float other, f, aid, ternary, t6, t7;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// wpnstate: the pouch serves the gun the other hand holds stuck in a body by its handle as the gun in that hand
	// (VR_Reload_HeldFrame's bracket; docs/vr-port/WEAPON_STATE.md)
	if (G->vr_fire_prop == G->world && ((int)E (self)->flags & (int)G->FL_CLIENT_))
	{
		const Ent stuck = qc::VR_PropFire_Held (self, other);
		if (stuck != G->world)
		{
			qc::VR_PropFire_Begin (self, stuck, other);
			const float kind = qc::VR_Reload_PouchKind (xHand);
			qc::VR_PropFire_End (self, stuck, other);
			return kind;
		}
	}
	// float f = VRGetEntWeaponFlags(self, other);
	f = (self->weaponflags * (other != G->cVR_OffHand)) + (self->weaponflags2 * (other == G->cVR_OffHand));
	// if(VR_Reload_AmmoByMag(self, other))
	t6 = qc::VR_Reload_AmmoByMag (G->self, other) != 0.0f;
	if (QI (t6))
	{
		// f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO);
		f = f - (float)((int)f & (int)G->TRUE_);
		// if(VR_Reload_PouchLeftHalf(self, VRGetEntHandPos(self, xHand))) (pouch: its half when split, else the kind carried)
		t7 = reloadPouchOtherKindAt (G->self.ofs (),
		                             other,
		                             (self->handpos * float (xHand != G->cVR_OffHand)) +
		                                 (self->offhandpos * float (xHand == G->cVR_OffHand))) != 0.0f;
		if (QI (t7))
		{
			// f = f | QVR_WPNFLAG_USE_SECONDARY_AMMO;
			f = (float)((int)f | (int)G->TRUE_);
		}
		// float aid = VR_Reload_KindOf(VRGetEntWeapon(self, other), f);
	}
	aid = qc::VR_Reload_KindOf (self,
	                            (self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand)),
	                            f);
	// if(aid >= 0) // (held by its handle or carried anywhere on it)
	if (aid >= 0.0f)
	{
		// return aid;
		return aid;
	}
	// sysauditB2: no gun in the other hand: the pouch serves the nearest gun lying (or stuck) within reach, as if that hand
	// held it (the wpnstate bracket above), rather than the last one carried: by a nailgun on the table it gives magazines
	if (G->vr_fire_prop == G->world && ((int)E (self)->flags & (int)G->FL_CLIENT_) &&
	    ((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) == 0.0f)
	{
		const Str cls = Str::engine ("thrown_weapon");
		Ent best = G->world;
		float bestD = pouchLyingReach;
		for (Ent w = bi::find (G->world, fld::classname, cls); w != G->world; w = bi::find (w, fld::classname, cls))
		{
			const float d = qbi::vlen (E (w)->origin - self->origin);
			if (d < bestD && E (w)->weaponinst != G->world && E (w)->fg_state == 0.0f &&
			    (qc::VR_Embed_Held (w) == 0.0f || E (w)->vr_hold_player == self))
			{
				best = w;
				bestD = d;
			}
		}
		if (best != G->world)
		{
			qc::VR_PropFire_Begin (self, best, other);
			const float kind = qc::VR_Reload_PouchKind (xHand);
			qc::VR_PropFire_End (self, best, other);
			return kind;
		}
	}
	// vr_reload_kind_wid = self.vr_pouch_wid;
	G->vr_reload_kind_wid = self->vr_pouch_wid;
	// vr_reload_kind_front = self.vr_pouch_front;
	G->vr_reload_kind_front = self->vr_pouch_front;
	// vr_reload_kind_slug = self.vr_pouch_slug;
	G->vr_reload_kind_slug = self->vr_pouch_slug;
	// return self.vr_pouch_aid ? self.vr_pouch_aid : AID_SHELLS;
	if (self->vr_pouch_aid != 0.0f)
	{
		ternary = self->vr_pouch_aid;
		return ternary;
	}
	ternary = G->TRUE_;
	return ternary;
}

// vr_reload.qc:1599
void VR_Reload_Take (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Take);
	const Ent self = game::self ();
	float t1 = F (77532); // (read before written on a path: the VM's slot)
	float t32 = F (77563); // (read before written on a path: the VM's slot)
	float aid, w, front, slug, have, ssg, revolver, pairs, ternary, n, ternary_77510, widowRoom, gunHand, gf, free,
	    ternary_77515, other, ternary_77517, t0, t8, t15, t19, t27, t39, t41, t45;
	int r, ternary_77519, ternary_77520, ternary_77521;
	glm::vec3 v4;
	// float aid = VR_Reload_PouchKind(xHand);
	aid = qc::VR_Reload_PouchKind (xHand);
	// float w = vr_reload_kind_wid;
	w = G->vr_reload_kind_wid;
	// float front = vr_reload_kind_front;
	front = G->vr_reload_kind_front;
	// float slug = vr_reload_kind_slug;
	slug = G->vr_reload_kind_slug;
	// if(aid < 0 || !(VR_Reload_Immersive() || vr_flatreload_proc_go))
	t0 = aid < 0.0f;
	if (!QI (t0))
	{
		t1 = qc::VR_Reload_Immersive ();
		t1 = !(t1 || G->vr_flatreload_proc_go);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float have = VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid);
	have = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid);
	// if(have < 1)
	if (have < 1.0f)
	{
		// VR_Reload_Haptic(self, xHand, 0.12, 30, 0.8);
		qc::VR_Reload_Haptic (G->self, xHand, 0.119999997f, 30.0f, 0.800000012f);
		// VR_Reload_Sound(self, VRGetHandChannel(xHand), "vr/reload_empty.wav", 0.8);
		qc::VR_Reload_Sound (G->self,
		                     (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		                         (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		                     qstr::vr_reload_empty_wav,
		                     0.800000012f);
		// VR_Reload_Log("the pouch is empty");
		qc::VR_Reload_Log (qstr::the_pouch_is_empty);
		// return;
		return;
	}
	// float ssg = VR_Reload_SsgBreaks(self, VRGetOtherHand(xHand));
	ssg = qc::VR_Reload_SsgBreaks (G->self, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	// float revolver = VRGetEntWeapon(self, VRGetOtherHand(xHand)) == WID_REVOLVER &&
	t8 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	t8 = ((self->weapon * (t8 != G->cVR_OffHand)) + (self->weapon2 * (t8 == G->cVR_OffHand))) == 31.0f;
	if (QI (t8))
	{
		// VR_Reload_ManualInHand(self, VRGetOtherHand(xHand));
		F (OFS_RETURN) = qc::VR_Reload_ManualInHand (G->self,
		                                             (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	}
	revolver = t8 && F (OFS_RETURN);
	// float pairs = revolver ? cvar_hget(cvarh_vr_revolver_shell_pairs) : (cvar_hget(cvarh_vr_reload_shell_pairs) || ssg);
	if (revolver != 0.0f)
	{
		t8 = bi::clientpref (self, G->cvarh_vr_revolver_shell_pairs);
		ternary = t8;
	}
	else
	{
		t8 = qbi::cvar_hget (G->cvarh_vr_reload_shell_pairs);
		ternary = t8 || ssg;
	}
	pairs = ternary;
	// float n = (pairs && have >= 2) ? 2 : 1;
	if (pairs && (have >= 2.0f))
	{
		ternary_77510 = 2.0f;
	}
	else
	{
		ternary_77510 = 1.0f;
	}
	n = ternary_77510;
	// if(AD_WidowmakerIn(self, VRGetOtherHand(xHand)) && VR_Reload_ManualInHand(self, VRGetOtherHand(xHand)))
	t15 = qc::AD_WidowmakerIn (self, G->self, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	if (t15 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Reload_ManualInHand (G->self,
		                                             (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	}
	if (t15 && F (OFS_RETURN))
	{
		// float widowRoom = VR_ClipSizeIn(self, VRGetOtherHand(xHand)) - VRGetEntWeaponClip(self, VRGetOtherHand(xHand));
		t19 = qc::VR_ClipSizeIn (G->self, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
		widowRoom = t19 - qc::VRGetEntWeaponClip (G->self,
		                                          (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
		// n = max(1, min(have, min(max(1, widowRoom), max(1, rint(cvar_hget(cvarh_vr_ad_widowmaker_handful))))));
		t19 = qbi::max_ (1.0f, widowRoom);
		F (OFS_RETURN) = qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_handful));
		F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::min_ (t19, F (OFS_RETURN));
		n = qbi::max_ (1.0f, qbi::min_ (have, F (OFS_RETURN)));
	}
	// if(ssg)
	if (ssg != 0.0f)
	{
		// float gunHand = VRGetOtherHand(xHand);
		gunHand = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		// float gf = VRGetEntWeaponFlags(self, gunHand);
		gf = (self->weaponflags * (gunHand != G->cVR_OffHand)) + (self->weaponflags2 * (gunHand == G->cVR_OffHand));
		// float free = 2 - VRGetEntWeaponClip(self, gunHand) - ((gf & QVR_WPNFLAG_SSG_OPEN) ? 0 : VR_Reload_SsgSpentOf(gf));
		t27 = 2.0f - qc::VRGetEntWeaponClip (G->self, gunHand);
		if ((float)((int)gf & qvr::weaponflags::ssgOpen) != 0.0f)
		{
			ternary_77515 = 0.0f;
		}
		else
		{
			ternary_77515 = qc::VR_Reload_SsgSpentOf (gf);
		}
		free = t27 - ternary_77515;
		// if(free == 1)
		if (free == 1.0f)
		{
			// n = 1;
			n = 1.0f;
		}
		// else if(n == 2 && aid == AID_SHELLS && VR_Reload_ManualInHand(self, VRGetOtherHand(xHand)) &&
	}
	else
	{
		t27 = ((n == 2.0f) && (aid == G->TRUE_)) &&
		      qc::VR_Reload_ManualInHand (G->self, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
		if (QI (t27))
		{
			// VR_ClipSizeIn(self, VRGetOtherHand(xHand)) - VRGetEntWeaponClip(self, VRGetOtherHand(xHand)) < 2)
			t32 = qc::VR_ClipSizeIn (G->self, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
			t32 = t32 - qc::VRGetEntWeaponClip (G->self,
			                                    (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
			t32 = t32 < 2.0f;
		}
		if (t27 && t32)
		{
			// n = 1; // (one place left in the gun's tube, or none: a single shell, not a pair)
			n = 1.0f;
		}
		// if(w)
	}
	if (w != 0.0f)
	{
		// float other = VRGetOtherHand(xHand);
		other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		// n = min(VRGetEntWeapon(self, other) == w ? VR_ClipSizeIn(self, other) : WeaponIdToBaseClipSize(w), have);
		if (((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) == w)
		{
			t39 = qc::VR_ClipSizeIn (G->self, other);
			ternary_77517 = t39;
		}
		else
		{
			ternary_77517 = qc::WeaponIdToBaseClipSize (w);
		}
		n = qbi::min_ (ternary_77517, have);
	}
	// if(front)
	if (front != 0.0f)
	{
		// n = 1; // (a launcher's round: one at a time)
		n = 1.0f;
		// vr_reload_make_front = front;
		G->vr_reload_make_front = front;
	}
	// entity r = VR_Reload_MakeRound(w, aid, n, VRGetEntHandPos(self, xHand), VRGetEntHandRot(self, xHand));
	v4 = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
	r = qc::VR_Reload_MakeRound (w,
	                             aid,
	                             n,
	                             v4,
	                             (self->handrot * float (xHand != G->cVR_OffHand)) +
	                                 (self->offhandrot * float (xHand == G->cVR_OffHand)))
	        .ofs ();
	// if(slug && !w && !front && aid == AID_SHELLS)
	t41 = (slug && (!w)) && (!front);
	if (t41 && (aid == G->TRUE_))
	{
		// r.skin = 1; // (for the heavy revolver: its blue slug, as in its chambers)
		Ent (r).set (&qfields::skin, 1.0f);
	}
	// VR_AmmoUtil_DelAmmoCountByAmmoId(self, aid, n);
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId (G->self, aid, n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// vr_carry_quiet = TRUE; // (the pouch's own sound)
	G->vr_carry_quiet = G->TRUE_;
	// VR_Carry_Start(self, xHand, r);
	qc::VR_Carry_Start (G->self, xHand, Ent (r));
	// vr_carry_quiet = FALSE;
	G->vr_carry_quiet = G->cVR_OffHand;
	// if(r.vr_shootnade)
	if (E (r)->vr_shootnade != 0.0f)
	{
		// VR_GrenShot_Update(r); // (in a hand: no shot meets it)
		qc::VR_GrenShot_Update (Ent (r));
	}
	// if(front)
	if (front != 0.0f)
	{
		// r.carry_offset = carryfrontpouch(r, VRGetEntHandRot(self, xHand), r.carry_offset);
		Ent (r).set (&qfields::carry_offset,
		             bi::carryfrontpouch (Ent (r),
		                                  (self->handrot * float (xHand != G->cVR_OffHand)) +
		                                      (self->offhandrot * float (xHand == G->cVR_OffHand)),
		                                  E (r)->carry_offset));
	}
	// VR_Reload_Sound(self, VRGetHandChannel(xHand), "vr/reload_pouch.wav", 0.9);
	qc::VR_Reload_Sound (G->self,
	                     (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                         (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                     qstr::vr_reload_pouch_wav,
	                     0.899999976f);
	// VR_Reload_Haptic(self, xHand, 0.07, 120, 0.7);
	qc::VR_Reload_Haptic (G->self, xHand, 0.0700000003f, 120.0f, 0.699999988f);
	// VR_Anim_Event(self, "pouch_take", xHand, ftos(n)); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event (G->self, qstr::pouch_take, xHand, Str (Str (QI (bi::ftos (n).bits ()))));
	// VR_Reload_Log(sprintf("%s taken from the pouch by hand %g: %g left", (w || front) ? VR_Reload_Desc(r) : (n > 2 ?
	if (w || front)
	{
		t45 = qc::VR_Reload_Desc (Ent (r)).bits ();
		ternary_77519 = QI (t45);
	}
	else
	{
		if (n > 2.0f)
		{
			// sprintf("a handful of %g shells", n) : (n == 2 ? "a taped pair" : "a shell")), xHand,
			t45 = bi::sprintf (qstr::a_handful_of_g_shells, n).bits ();
			ternary_77520 = QI (t45);
		}
		else
		{
			if (n == 2.0f)
			{
				ternary_77521 = qstr::a_taped_pair.id ();
			}
			else
			{
				ternary_77521 = qstr::a_shell.id ();
			}
			ternary_77520 = ternary_77521;
		}
		ternary_77519 = ternary_77520;
		// VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
	}
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid);
	qc::VR_Reload_Log (
	    Str (Str (QI (bi::sprintf (qstr::s_taken_from_the_pouch_by, ternary_77519, xHand, F (OFS_RETURN)).bits ()))));
	// };
}

// vr_reload.qc:1689
float VR_Reload_LetGo (float xHand, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LetGo);
	float t0;
	// if(!VR_Reload_IsRound(r) || !VR_Reload_AtPouch(self, xHand))
	if (!qc::VR_Reload_IsRound (r) || !qc::VR_Reload_AtPouch (G->self, xHand))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_CollectFx_Note(r);
	qc::VR_CollectFx_Note (r);
	// if(!VR_Reload_Refund(self, r, xHand))
	t0 = qc::VR_Reload_Refund (G->self, r, xHand);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_CollectFx_Send(xHand, r, QVR_HS_AMMO_POUCH); // (drawn going in: vr_collect_fx)
	qc::VR_CollectFx_Send (game::self (), xHand, r, G->IID_EMPATHY_SHIELDS_);
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:1705
float VR_Reload_IsAmmoBox (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_IsAmmoBox);
	float t0, t1;
	int c;
	// string c = e.classname;
	c = E (e)->classname.id ();
	// return c == "item_shells" || c == "item_spikes" || c == "item_rockets" || c == "item_cells" ||
	t0 = QCPP_SEQ (c, qstr::item_shells) || QCPP_SEQ (c, qstr::item_spikes);
	t0 = t0 || QCPP_SEQ (c, qstr::item_rockets);
	t0 = t0 || QCPP_SEQ (c, qstr::item_cells);
	// c == "item_lava_spikes" || c == "item_multi_rockets" || c == "item_plasma" ||
	t0 = t0 || QCPP_SEQ (c, qstr::item_lava_spikes);
	t0 = t0 || QCPP_SEQ (c, qstr::item_multi_rockets);
	t1 = QCPP_SEQ (c, qstr::item_plasma);
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// e.carry_use == ammo_touch || e.carry_use == MGH_horde_ammo_touch;
		t1 = E (e)->carry_use == G->ammo_touch;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->carry_use == G->MGH_horde_ammo_touch;
	}
	return t0 || t1;
}

// vr_reload.qc:1716
float VR_Reload_PouchTakesBox (float xHand, Ent box)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchTakesBox);
	// if(!VR_Reload_AtPouch(self, xHand) || !VR_Reload_IsAmmoBox(box))
	if (!qc::VR_Reload_AtPouch (G->self, xHand) || !qc::VR_Reload_IsAmmoBox (box))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Carry_Take(xHand, box);
	qc::VR_Carry_Take (xHand, box);
	// if(box.model == string_null)
	if (QCPP_SEQ (E (box)->model, G->string_null))
	{
		// VR_Reload_Sound(self, VRGetHandChannel(xHand), "vr/reload_pouch.wav", 0.8);
		qc::VR_Reload_Sound (G->self,
		                     (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		                         (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		                     qstr::vr_reload_pouch_wav,
		                     0.800000012f);
		// VR_Reload_Haptic(self, xHand, 0.08, 90, 0.7);
		qc::VR_Reload_Haptic (G->self, xHand, 0.0799999982f, 90.0f, 0.699999988f);
		// VR_Reload_Log(sprintf("an ammo box into the pouch (hand %g)", xHand));
		qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::an_ammo_box_into_the_pouch, xHand).bits ()))));
		// return TRUE;
		return G->TRUE_;
	}
	// VR_Carry_FullCue(xHand, box); // (full up: it drops there, not a miss of the pouch)
	qc::VR_Carry_FullCue (game::self (), xHand, box);
	// VR_Hand_Release(self, xHand, "reload");
	qc::VR_Hand_Release (G->self, xHand, qstr::reload);
	// VR_Carry_Loose(box);
	qc::VR_Carry_Loose (box);
	// box.velocity = '0 0 0';
	box.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:1744
void VR_Reload_HitFrame (float xGunHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_HitFrame);
	const Ent self = game::self ();
	float t3 = F (77540); // (read before written on a path: the VM's slot)
	float t7 = F (77544); // (read before written on a path: the VM's slot)
	float other, seated, ternary, ternary_77503, ternary_77504, d, t2, t8, t11, t13, t14, t15;
	int held;
	glm::vec3 at, m0, ternary_77513, m1, ternary_77519, rel, ternary_77525, v3, v7, v12, v13;
	// float other = VRGetOtherHand(xGunHand);
	other = (G->cVR_OffHand * (xGunHand != G->cVR_OffHand)) + (xGunHand == G->cVR_OffHand);
	// float seated = VR_HAND_FIELD(self, xGunHand, vr_mag_seated1, vr_mag_seated0);
	if (xGunHand == G->TRUE_)
	{
		ternary = self->vr_mag_seated1;
	}
	else
	{
		ternary = self->vr_mag_seated0;
	}
	seated = ternary;
	// if(!VR_Reload_MagIn(self, xGunHand) || (self.vr_mag_pull & (other == cVR_MainHand ? 2 : 1)) ||
	t2 = !qc::VR_Reload_MagIn (G->self, xGunHand);
	if (!QI (t2))
	{
		t3 = self->vr_mag_pull;
		if (other == G->TRUE_)
		{
			ternary_77503 = 2.0f;
		}
		else
		{
			ternary_77503 = 1.0f;
		}
		t3 = (float)((int)t3 & (int)ternary_77503);
	}
	t2 = t2 || t3;
	if (!QI (t2))
	{
		// time < seated + 0.5 || (VRGetEntWeapon(self, xGunHand) == WID_NAILPISTOL && !cvar_hget(cvarh_vr_nailpistol_mag_pull)))
		t3 = G->time < (seated + 0.5f);
	}
	t2 = t2 || t3;
	if (!QI (t2))
	{
		t8 = self->weapon2 * (xGunHand == G->cVR_OffHand);
		t7 = ((self->weapon * (xGunHand != G->cVR_OffHand)) + t8) == 29.0f &&
		     !bi::clientpref (self, G->cvarh_vr_nailpistol_mag_pull);
	}
	if (t2 || t7)
	{
		// return;
		return;
	}
	// if(VRIsHandEmpty(self, other) && VR_HandGrabUtil_StartedHandGrabbing(self, other) &&
	t2 = qc::VRIsHandEmpty (G->self, other);
	t7 = t2 != 0.0f;
	if (QI (t7))
	{
		F (OFS_RETURN) = qc::VR_HandGrabUtil_StartedHandGrabbing (G->self, other);
	}
	t2 = t2 && F (OFS_RETURN);
	// VR_HAND_FIELD(self, other, mainhand_hotspot, offhand_hotspot) == QVR_HS_MAGAZINE)
	if (QI (t2))
	{
		if (other == G->TRUE_)
		{
			ternary_77504 = self->mainhand_hotspot;
		}
		else
		{
			ternary_77504 = self->offhand_hotspot;
		}
		t7 = ternary_77504 == G->IID_HORN_OF_CONJURING_;
	}
	if (t2 && t7)
	{
		// return; // (taking hold of it, not hitting it: VR_Reload_MagFrame)
		return;
	}
	// vector at = VRGetEntHandPos(self, other);
	at = (self->handpos * float (other != G->cVR_OffHand)) + (self->offhandpos * float (other == G->cVR_OffHand));
	// float d = VR_Reload_MagDist(self, xGunHand, at);
	d = qc::VR_Reload_MagDist (G->self, xGunHand, at);
	// entity held = VR_Carry_Held(self, other);
	held = qc::VR_Carry_Held (G->self, other).ofs ();
	// if(held != world && held.vr_ammo_wid)
	if ((held != G->world.ofs ()) && E (held)->vr_ammo_wid)
	{
		// d = min(d, VR_Reload_MagDist(self, xGunHand, held.origin));
		d = qbi::min_ (d, qc::VR_Reload_MagDist (G->self, xGunHand, E (held)->origin));
		// d = min(d, VR_Reload_MagDist(self, xGunHand, VR_Reload_MagRef(held)));
		QSETV (OFS_RETURN, qc::VR_Reload_MagRef (Ent (held)));
		F (OFS_RETURN) = qc::VR_Reload_MagDist (G->self, xGunHand, QV (OFS_RETURN));
		d = qbi::min_ (d, F (OFS_RETURN));
		// else if(held != world)
	}
	else if (held != G->world.ofs ())
	{
		// vector m0 = VR_HAND_FIELD(self, xGunHand, loadportpos, offloadportpos);
		if (xGunHand == G->TRUE_)
		{
			ternary_77513 = self->loadportpos;
		}
		else
		{
			ternary_77513 = self->offloadportpos;
		}
		m0 = ternary_77513;
		// vector m1 = m0;
		m1 = m0;
		// if(VR_Reload_HasMagBox(self, xGunHand))
		t7 = qc::VR_Reload_HasMagBox (G->self, xGunHand) != 0.0f;
		if (QI (t7))
		{
			// m0 = VR_Reload_MagBoxPos(self, xGunHand) - VR_Reload_MagBoxUp(self, xGunHand);
			v3 = qc::VR_Reload_MagBoxPos (G->self, xGunHand);
			m0 = v3 - qc::VR_Reload_MagBoxUp (G->self, xGunHand);
			// m1 = VR_Reload_MagBoxPos(self, xGunHand) + VR_Reload_MagBoxUp(self, xGunHand);
			v3 = qc::VR_Reload_MagBoxPos (G->self, xGunHand);
			m1 = v3 + qc::VR_Reload_MagBoxUp (G->self, xGunHand);
		}
		// d = min(d, VR_Reload_MagDist(self, xGunHand, shapenearest(held, m0, m1)));
		bi::shapenearest (Ent (held), m0, m1);
		F (OFS_RETURN) = qc::VR_Reload_MagDist (G->self, xGunHand, QV (OFS_RETURN));
		d = qbi::min_ (d, F (OFS_RETURN));
	}
	// if(VRGetEntWeapon(self, other) != WID_FIST)
	if (((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) != 0.0f)
	{
		// d = min(d, VR_Reload_MagLineDist(self, xGunHand, at, VR_HAND_FIELD(self, other, muzzlepos, offmuzzlepos)));
		if (other == G->TRUE_)
		{
			ternary_77519 = self->muzzlepos;
		}
		else
		{
			ternary_77519 = self->offmuzzlepos;
		}
		d = qbi::min_ (d, qc::VR_Reload_MagLineDist (G->self, xGunHand, at, ternary_77519));
	}
	// if(d > cvar_hget(cvarh_vr_reload_hit_reach))
	t11 = d > qbi::cvar_hget (G->cvarh_vr_reload_hit_reach);
	if (QI (t11))
	{
		// return;
		return;
	}
	// vector rel = VRGetEntHandVel(self, other) - VRGetEntHandVel(self, xGunHand);
	v7 = (self->handvel * float (other != G->cVR_OffHand)) + (self->offhandvel * float (other == G->cVR_OffHand));
	rel = v7 - ((self->handvel * float (xGunHand != G->cVR_OffHand)) +
	            (self->offhandvel * float (xGunHand == G->cVR_OffHand)));
	// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
	t13 = qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 2.0f;
	if (QI (t13))
	{
		// vlen(rel), d, cvar_hget(cvarh_vr_reload_bump_speed)));
		t13 = qbi::vlen (rel);
		bi::dprint (
		    bi::sprintf (qstr::reload_a_hit_on_the_magazine, t13, d, qbi::cvar_hget (G->cvarh_vr_reload_bump_speed)));
	}
	// if(vlen(rel) < cvar_hget(cvarh_vr_reload_bump_speed))
	t13 = qbi::vlen (rel);
	t13 = t13 < qbi::cvar_hget (G->cvarh_vr_reload_bump_speed);
	if (QI (t13))
	{
		// return;
		return;
	}
	// VR_Reload_Eject(self, xGunHand, VRGetEntHandVel(self, xGunHand) * VRMetersToUnits() + normalize(rel) *
	v13 = (self->handvel * float (xGunHand != G->cVR_OffHand)) + (self->offhandvel * float (xGunHand == G->cVR_OffHand));
	v12 = v13 * qc::VRMetersToUnits ();
	// (vlen(rel) * 0.7 * VRMetersToUnits()) + '0 0 40', -1, sprintf("knocked out by a hit at %.2f m/s, %.1f units from it, %.1f from its top",
	v13 = qbi::normalize (rel);
	t14 = qbi::vlen (rel) * 0.699999988f;
	t14 = t14 * qc::VRMetersToUnits ();
	v12 = (v12 + (v13 * t14)) + glm::vec3 (0.0f, 0.0f, 40.0f);
	// vlen(rel), d, vlen(at - VR_HAND_FIELD(self, xGunHand, loadportpos, offloadportpos))));
	t15 = qbi::vlen (rel);
	if (xGunHand == G->TRUE_)
	{
		ternary_77525 = self->loadportpos;
	}
	else
	{
		ternary_77525 = self->offloadportpos;
	}
	F (OFS_RETURN) = qbi::vlen (at - ternary_77525);
	bi::sprintf (qstr::knocked_out_by_a_hit_at, t15, d, F (OFS_RETURN));
	qc::VR_Reload_Eject (G->self, xGunHand, v12, -1.0f, Str (Str (QI (F (OFS_RETURN)))));
	// if(held != world && held.vr_ammo_wid)
	if ((held != G->world.ofs ()) && E (held)->vr_ammo_wid)
	{
		// VR_Reload_MarkFresh(held, self); // (the bump: it seats once brought back to the well)
		qc::VR_Reload_MarkFresh (Ent (held), G->self);
	}
	// VR_Reload_Haptic(self, other, 0.06, 90, 0.8);
	qc::VR_Reload_Haptic (G->self, other, 0.0599999987f, 90.0f, 0.800000012f);
	// };
}

// vr_reload.qc:1828
float VR_Reload_SnapRate (Ent self, float xHand, float xGunHand, float xStart)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SnapRate);
	float t4 = F (79892); // (read before written on a path: the VM's slot)
	float main_, t0, ternary, c, angle, rate, ternary_77538, t3;
	glm::vec3 gf, gr, gu, f, u, f0, ternary_77523, u0, ternary_77529, turn, v6, v7;
	// makevectors(VRGetEntHandRot(self, xGunHand));
	bi::makevectors (
	    (self->handrot * float (xGunHand != G->cVR_OffHand)) + (self->offhandrot * float (xGunHand == G->cVR_OffHand)));
	// vector gf = v_forward;
	gf = G->v_forward;
	// vector gr = v_right;
	gr = G->v_right;
	// vector gu = v_up;
	gu = G->v_up;
	// makevectors(VRGetEntHandRot(self, xHand));
	bi::makevectors (
	    (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand)));
	// vector f = (v_forward * gf) * '1 0 0' + (v_forward * gr) * '0 1 0' + (v_forward * gu) * '0 0 1';
	v6 = qdot (G->v_forward, gf) * glm::vec3 (1.0f, 0.0f, 0.0f);
	v6 = v6 + (qdot (G->v_forward, gr) * glm::vec3 (0.0f, 1.0f, 0.0f));
	f = v6 + (qdot (G->v_forward, gu) * glm::vec3 (0.0f, 0.0f, 1.0f));
	// vector u = (v_up * gf) * '1 0 0' + (v_up * gr) * '0 1 0' + (v_up * gu) * '0 0 1';
	v6 = qdot (G->v_up, gf) * glm::vec3 (1.0f, 0.0f, 0.0f);
	v6 = v6 + (qdot (G->v_up, gr) * glm::vec3 (0.0f, 1.0f, 0.0f));
	u = v6 + (qdot (G->v_up, gu) * glm::vec3 (0.0f, 0.0f, 1.0f));
	// float main = xHand == cVR_MainHand;
	main_ = xHand == G->TRUE_;
	// float t0 = main ? self.vr_mag_snap_t1 : self.vr_mag_snap_t0;
	if (main_ != 0.0f)
	{
		ternary = self->vr_mag_snap_t1;
	}
	else
	{
		ternary = self->vr_mag_snap_t0;
	}
	t0 = ternary;
	// if(xStart || t0 > time || time - t0 > 1)
	t3 = xStart || (t0 > G->time);
	if (!QI (t3))
	{
		t4 = (G->time - t0) > 1.0f;
	}
	if (t3 || t4)
	{
		// t0 = time;
		t0 = G->time;
		// else if(time - t0 >= vr_reload_snap_window)
	}
	else if ((G->time - t0) >= G->VR_SWISH_LEAST_)
	{
		// vector f0 = main ? self.vr_mag_snap_f1 : self.vr_mag_snap_f0;
		if (main_ != 0.0f)
		{
			ternary_77523 = self->vr_mag_snap_f1;
		}
		else
		{
			ternary_77523 = self->vr_mag_snap_f0;
		}
		f0 = ternary_77523;
		// vector u0 = main ? self.vr_mag_snap_u1 : self.vr_mag_snap_u0;
		if (main_ != 0.0f)
		{
			ternary_77529 = self->vr_mag_snap_u1;
		}
		else
		{
			ternary_77529 = self->vr_mag_snap_u0;
		}
		u0 = ternary_77529;
		// float c = ((f * f0) + (u * u0) + (f * f0) * (u * u0) - (f * u0) * (u * f0) - 1) * 0.5;
		t3 = qdot (f, f0) + qdot (u, u0);
		t3 = t3 + (qdot (f, f0) * qdot (u, u0));
		c = ((t3 - (qdot (f, u0) * qdot (u, f0))) - 1.0f) * 0.5f;
		// c = max(-1, min(1, c));
		c = qbi::max_ (-1.0f, qbi::min_ (1.0f, c));
		// vector turn = vectoangles(c * '1 0 0' + sqrt(max(0, 1 - c * c)) * '0 1 0');
		v6 = c * glm::vec3 (1.0f, 0.0f, 0.0f);
		v7 = qbi::sqrt (qbi::max_ (0.0f, 1.0f - (c * c))) * glm::vec3 (0.0f, 1.0f, 0.0f);
		turn = bi::vectoangles (v6 + v7);
		// float angle = turn_y;
		angle = turn.y;
		// float rate = angle / (time - t0);
		rate = angle / (G->time - t0);
		// if(main)
		if (main_ != 0.0f)
		{
			// self.vr_mag_snap_rate1 = rate;
			self.set (&qfields::vr_mag_snap_rate1, rate);
			// else
			// self.vr_mag_snap_rate0 = rate;
		}
		else
		{
			self.set (&qfields::vr_mag_snap_rate0, rate);
			// t0 = time;
		}
		t0 = G->time;
		// else
		// return main ? self.vr_mag_snap_rate1 : self.vr_mag_snap_rate0; // (inside the window: its last)
	}
	else
	{
		if (main_ != 0.0f)
		{
			ternary_77538 = self->vr_mag_snap_rate1;
			return ternary_77538;
		}
		ternary_77538 = self->vr_mag_snap_rate0;
		return ternary_77538;
		// if(main)
	}
	if (main_ != 0.0f)
	{
		// self.vr_mag_snap_f1 = f;
		self.set (&qfields::vr_mag_snap_f1, f);
		// self.vr_mag_snap_u1 = u;
		self.set (&qfields::vr_mag_snap_u1, u);
		// self.vr_mag_snap_t1 = t0;
		self.set (&qfields::vr_mag_snap_t1, t0);
		// if(xStart)
		if (xStart != 0.0f)
		{
			// self.vr_mag_snap_rate1 = 0;
			self.set (&qfields::vr_mag_snap_rate1, 0.0f);
		}
		// return self.vr_mag_snap_rate1;
		return self->vr_mag_snap_rate1;
	}
	// self.vr_mag_snap_f0 = f;
	self.set (&qfields::vr_mag_snap_f0, f);
	// self.vr_mag_snap_u0 = u;
	self.set (&qfields::vr_mag_snap_u0, u);
	// self.vr_mag_snap_t0 = t0;
	self.set (&qfields::vr_mag_snap_t0, t0);
	// if(xStart)
	if (xStart != 0.0f)
	{
		// self.vr_mag_snap_rate0 = 0;
		self.set (&qfields::vr_mag_snap_rate0, 0.0f);
	}
	// return self.vr_mag_snap_rate0;
	return self->vr_mag_snap_rate0;
}

// wpnany: a gun not in his hands (a thrown_weapon) put on hand `xHand` for one call of the in-hand code (one path for
// every state, docs/vr-port/WEAPON_STATE.md): its weapon, flags, record and frame (VR_PropFire_Begin/End), and its
// magazine's box and well (`xBox`, its model's as it lies: weapondrawnpose 65) as the hand's (the view's for a held
// gun). The hand's own box, port and last release (VR_PropFire_End notes the gun as let go by it) put back after.
// sysweap2: the gun of the FreeGunOnHand bracket on now (0 none): a round loaded into it slides into that gun where it
// lies (QVR_CFX_INTO_PROP), not into the view's gun in the hand.
qvr::seat::SharedWorld<int, qvr::seat::Replication::Authoritative> reloadFreeGunOn {"held context"};

struct FreeGunOnHand
{
	Ent p {}, w {};
	int gunOn0 = 0;
	float hand = 0.0f;
	bool main_ = false;
	glm::vec3 b0 {}, bx {}, by {}, bz {}, port {};
	Ent rel0 {}, relInst0 {};
	decltype (qfields::vr_pfire_relfn) relFn0 {};
	FreeGunOnHand (Ent xP, Ent xW, float xHand, const glm::vec3 (&xBox)[4]) : p (xP), w (xW), hand (xHand)
	{
		QCPP_VM ();
		main_ = xHand != G->cVR_OffHand;
		b0 = main_ ? E (p)->magboxpos : E (p)->offmagboxpos;
		bx = main_ ? E (p)->magboxx : E (p)->offmagboxx;
		by = main_ ? E (p)->magboxy : E (p)->offmagboxy;
		bz = main_ ? E (p)->magboxz : E (p)->offmagboxz;
		port = main_ ? E (p)->loadportpos : E (p)->offloadportpos;
		rel0 = main_ ? E (p)->vr_pfire_rel : E (p)->vr_pfire_rel2;
		relInst0 = main_ ? E (p)->vr_pfire_relinst : E (p)->vr_pfire_relinst2;
		relFn0 = main_ ? E (p)->vr_pfire_relfn : E (p)->vr_pfire_relfn2;
		qc::VR_PropFire_Begin (p, w, hand);
		setBox (xBox[0], xBox[1], xBox[2], xBox[3], xBox[0] + xBox[1]); // (its well: the seated magazine's feed end)
		gunOn0 = reloadFreeGunOn.get ();
		reloadFreeGunOn.get () = w.ofs ();
	}
	~FreeGunOnHand ()
	{
		reloadFreeGunOn.get () = gunOn0;
		setBox (b0, bx, by, bz, port);
		qc::VR_PropFire_End (p, w, hand);
		p.set (main_ ? &qfields::vr_pfire_rel : &qfields::vr_pfire_rel2, rel0);
		p.set (main_ ? &qfields::vr_pfire_relinst : &qfields::vr_pfire_relinst2, relInst0);
		p.set (main_ ? &qfields::vr_pfire_relfn : &qfields::vr_pfire_relfn2, relFn0);
	}
	void setBox (glm::vec3 c, glm::vec3 x, glm::vec3 y, glm::vec3 z, glm::vec3 well)
	{
		p.set (main_ ? &qfields::magboxpos : &qfields::offmagboxpos, c);
		p.set (main_ ? &qfields::magboxx : &qfields::offmagboxx, x);
		p.set (main_ ? &qfields::magboxy : &qfields::offmagboxy, y);
		p.set (main_ ? &qfields::magboxz : &qfields::offmagboxz, z);
		p.set (main_ ? &qfields::loadportpos : &qfields::offloadportpos, well);
	}
};

// The box of the magazine seated in gun `w` as it lies (weapondrawnpose 65): false if its model takes none.
bool reloadFreeBox (Ent w, glm::vec3 (&xBox)[4])
{
	for (int i = 0; i < 4; i++)
		xBox[i] = bi::weapondrawnpose (w, (float)i, 65.0f);
	return xBox[1] != glm::vec3 (0.0f) || xBox[2] != glm::vec3 (0.0f) || xBox[3] != glm::vec3 (0.0f);
}

// wpnany (his note 01:20: "I should be able to reload it while it's on the table"): magazine `r` held by `xHand` brought
// to the well of a gun not in his hands (lying, stuck in a body, held as a prop) with its magazine out: seated by the
// in-hand code (VR_Reload_HeldFrame) with that gun on his other hand for the call (FreeGunOnHand). -1: none near.
float reloadFreeSeat (float xHand, Ent r)
{
	QCPP_VM ();
	const Ent p = game::self ();
	if (!E (r)->vr_ammo_wid || G->vr_fire_prop != G->world || !((int)E (p)->flags & (int)G->FL_CLIENT_))
		return -1.0f;
	const float gunHand = xHand != G->cVR_OffHand ? G->cVR_OffHand : G->TRUE_;
	const glm::vec3 ref = qc::VR_Reload_MagRef (r);
	const Str cls = Str::engine ("thrown_weapon");
	for (Ent w = bi::find (G->world, fld::classname, cls); w != G->world; w = bi::find (w, fld::classname, cls))
	{
		if (!((int)E (w)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) || // (QVR_WPNFLAG_NOMAG: one out)
		    E (w)->weapon != E (r)->vr_ammo_wid || E (w)->weaponinst == G->world || qbi::vlen (E (w)->origin - ref) > 64.0f)
			continue;
		glm::vec3 box[4];
		if (!reloadFreeBox (w, box))
		{
			// sysweap2 (one loader): a model with no magazine box takes it at its load port, as PropRound's held branch did
			box[0] = bi::weapondrawnpose (w, 0.0f, 66.0f);
			box[1] = box[2] = box[3] = glm::vec3 (0.0f);
			if (box[0] == glm::vec3 (0.0f))
				continue;
		}
		const float d = qbi::vlen (ref - (box[0] + box[1]));
		// (sysauditB: its own record's well, as the in-hand seat and PropRound read it: an AD variant's not its base gun's)
		if (d > qc::VR_Reload_PortRadiusOf (p, E (w)->weapon, E (w)->weaponinst) +
		            qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid) +
		            qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_reinsert_clearance)))
			continue;
		float gone;
		{
			const FreeGunOnHand on (p, w, gunHand, box);
			gone = qc::VR_Reload_HeldFrame (xHand, r);
		}
		if (gone != 0.0f) // (the hand let go of it: not held on to as the magazine of a gun in his other hand)
			qc::VR_Hand_Unbusy (p, xHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_, Str::engine ("seated in a gun not in the hand"));
		return gone;
	}
	return -1.0f;
}

// wpnany's leftover (rounds into a gun not in his hands): a round or shell `r` held by `xHand` at the load port of a
// lying (or stuck, or prop-held) shotgun, super shotgun or heavy revolver: loaded by the in-hand code
// (VR_Reload_HeldFrame -> LoadInto) with that gun on his other hand for the call (FreeGunOnHand), its port, axis and
// face its model's as it lies (weapondrawnpose 66: view::lyingLoadPort; the break or crane swing by its own state).
// -1: none near.
float reloadFreeRound (float xHand, Ent r)
{
	QCPP_VM ();
	const Ent p = game::self ();
	if (E (r)->vr_ammo_wid || G->vr_fire_prop != G->world || !((int)E (p)->flags & (int)G->FL_CLIENT_))
		return -1.0f;
	const float gunHand = xHand != G->cVR_OffHand ? G->cVR_OffHand : G->TRUE_;
	const bool gm = gunHand != G->cVR_OffHand;
	const glm::vec3 ref = qc::VR_Reload_RoundRef (r);
	const Str cls = Str::engine ("thrown_weapon");
	// rvweap M8 (review_gemini_1204): the gun whose port is nearest the round, not the first found within reach: a full
	// or shut one beside it answered for both (a tap, nothing loaded), whichever the server listed first
	Ent w = G->world;
	float k = 0.0f;
	glm::vec3 port (0.0f);
	float nearest = 24.0f; // (units from its port it tries it: as a held gun's, mpwpnSeatGate)
	for (Ent g = bi::find (G->world, fld::classname, cls); g != G->world; g = bi::find (g, fld::classname, cls))
	{
		// sysweap2 (one loader): every gun taking loose rounds (PropTakes: its ammo, no magazine; a front loader's own), not
		// only the shotguns and the revolver: the held round PropRound's held branch loaded now comes here
		if (E (g)->weaponinst == G->world || qbi::vlen (E (g)->origin - ref) > freeGunReach ||
		    qc::VR_Reload_PropTakes (p, g, r) == 0.0f)
			continue;
		float open = 0.0f;
		if (E (g)->weapon == 5.0f && ((int)E (g)->weaponflags & 32)) // (QVR_WPNFLAG: broken open)
			open = qvr::reloadgeometry::openAngle (qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle));
		else if (E (g)->weapon == 31.0f && E (E (g)->weaponinst)->wi_rv_open)
			open = revolverOpenAngle;
		const float kg = (float)(int)open * 4.0f;
		const glm::vec3 at = bi::weapondrawnpose (g, kg, 66.0f);
		const float d = qbi::vlen (ref - at);
		if (at == glm::vec3 (0.0f) || d > nearest || (w != G->world && d == nearest)) // (a tie: the first, as before)
			continue;
		w = g;
		k = kg;
		port = at;
		nearest = d;
	}
	if (w != G->world)
	{
		const float wid = E (w)->weapon;
		const glm::vec3 ownPort = gm ? E (p)->loadportpos : E (p)->offloadportpos;
		if ((gm ? E (p)->weapon : E (p)->weapon2) != 0.0f && ownPort != glm::vec3 (0.0f) &&
		    qbi::vlen (ref - ownPort) < qbi::vlen (ref - port))
			return -1.0f; // (his own gun's port nearer: his)
		if (qc::VR_Reload_PropRoom (p, w, r) == 0.0f)
		{
			// sysweap2: no room (full, a super shotgun shut, the revolver's cylinder in): a tap at its port once, as
			// PropRound's held branch gave (the round stays in the hand)
			const float within = qc::VR_Reload_PortRadiusOf (p, wid, E (w)->weaponinst) +
			                     qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid);
			if (qbi::vlen (ref - port) > within)
			{
				if (E (r)->vr_ammo_tapped == w)
					r.set (&qfields::vr_ammo_tapped, G->world);
			}
			else if (E (r)->vr_ammo_tapped != w)
			{
				r.set (&qfields::vr_ammo_tapped, w);
				qc::VR_Reload_Haptic (p, xHand, 0.06f, 40.0f, 0.6f);
				qc::VR_Reload_Sound (w, G->cVR_OffHand, qstr::vr_reload_blocked_wav, 1.0f);
				const Str desc = qc::VR_Reload_Desc (r);
				qc::VR_Reload_Log (Str (
				    Str (QI (bi::sprintf (qstr::s_held_at_the_s_lying, desc.bits (), E (w)->netname.bits ()).bits ()))));
			}
			return 0.0f;
		}
		const glm::vec3 axis = bi::weapondrawnpose (w, k + 1.0f, 66.0f);
		const glm::vec3 face = bi::weapondrawnpose (w, k + 2.0f, 66.0f);
		const glm::vec3 box[4] {port, glm::vec3 (0.0f), glm::vec3 (0.0f), glm::vec3 (0.0f)}; // (no magazine: its port the well)
		const glm::vec3 axis0 = gm ? E (p)->loadportaxis : E (p)->offloadportaxis;
		const glm::vec3 face0 = gm ? E (p)->loadportface : E (p)->offloadportface;
		float gone;
		{
			const FreeGunOnHand on (p, w, gunHand, box);
			p.set (gm ? &qfields::loadportaxis : &qfields::offloadportaxis, axis);
			p.set (gm ? &qfields::loadportface : &qfields::offloadportface, face);
			gone = qc::VR_Reload_HeldFrame (xHand, r);
			p.set (gm ? &qfields::loadportaxis : &qfields::offloadportaxis, axis0);
			p.set (gm ? &qfields::loadportface : &qfields::offloadportface, face0);
		}
		return gone;
	}
	return -1.0f;
}

// The distance from `xPoint` to the box `xBox` (its middle, then its half axes), as VR_Reload_MagDist measures a hand's.
float reloadBoxDist (const glm::vec3 (&xBox)[4], glm::vec3 xPoint)
{
	const glm::vec3 d = xPoint - xBox[0];
	glm::vec3 nearest = xBox[0];
	for (int i = 1; i < 4; i++)
	{
		const float len2 = qdot (xBox[i], xBox[i]);
		if (len2 > 0.0f)
			nearest = nearest + xBox[i] * qbi::max_ (-1.0f, qbi::min_ (1.0f, qdot (d, xBox[i]) / len2));
	}
	return qbi::vlen (xPoint - nearest);
}

// The distance from `xPoint` to the segment `xA`..`xB` (rvweap M8: which lying gun's barrels a hand is at).
float reloadSegDist (glm::vec3 xA, glm::vec3 xB, glm::vec3 xPoint)
{
	const float t = qdot (xPoint - xA, xB - xA) / qbi::max_ (0.001f, qdot (xB - xA, xB - xA));
	return qbi::vlen (xA + (xB - xA) * qbi::max_ (0.0f, qbi::min_ (1.0f, t)) - xPoint);
}

// wpnany (his VR note vrtesthall_2026-12-03_01-20-29: "if I grab another magazine or a prop and I try to knock out the
// magazine from the nailgun by hitting it with the other magazine, it just doesn't react ... even if the gun is on the
// table ... I should be able to ... hit the magazine to make it fly out"; docs/vr-port/WEAPON_STATE.md): a gun not in
// his hands (lying, in flight, stuck in a body, held as a prop by his other hand) has its magazine knocked out by a hit
// as a gun in the hand has (VR_Reload_HitFrame): `xHand` (empty, or holding a magazine or any prop) strikes its
// magazine's box (its model's, as it lies: weapondrawnpose 65) faster than vr_reload_bump_speed, within
// vr_reload_hit_reach. The one eject (VR_Reload_Eject) on the gun's own weapon, flags and record put on the hitting hand
// for it (VR_PropFire_Begin/End), its box the hand's for that call. One a frame.
void reloadFreeHitFrame (float xHand)
{
	QCPP_VM ();
	const Ent p = game::self ();
	if (!((int)E (p)->flags & (int)G->FL_CLIENT_) || G->vr_fire_prop != G->world)
		return;
	const bool main_ = xHand != G->cVR_OffHand;
	const glm::vec3 at = main_ ? E (p)->handpos : E (p)->offhandpos;
	const Ent held = qc::VR_Carry_Held (p, xHand);
	if (held == G->world && qc::VRIsHandEmpty (p, xHand) != 0.0f &&
	    qc::VR_HandGrabUtil_StartedHandGrabbing (p, xHand) != 0.0f)
		return; // (an empty hand closing on it takes hold of it, not hits it)
	const float reach = qbi::cvar_hget (G->cvarh_vr_reload_hit_reach);
	const float bump = qbi::cvar_hget (G->cvarh_vr_reload_bump_speed);
	const float m2u = qc::VRMetersToUnits ();
	const glm::vec3 handVel = main_ ? E (p)->handvel : E (p)->offhandvel;
	const Str cls = Str::engine ("thrown_weapon");
	const Ent holding = qc::VR_PropFire_Held (p, xHand); // (a gun this hand holds stuck in a body: moved with it, not hit)
	// (one the other hand holds stuck: its magazine gripped and pulled by this hand, holdpoint's bracket in
	// VR_Reload_MagFrame, not knocked out by it)
	const Ent otherHolds = qc::VR_PropFire_Held (p, main_ ? G->cVR_OffHand : G->TRUE_);
	for (Ent w = bi::find (G->world, fld::classname, cls); w != G->world; w = bi::find (w, fld::classname, cls))
	{
		if (w == held || w == holding || w == otherHolds ||
		    ((int)E (w)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) || // (QVR_WPNFLAG_NOMAG)
		    !qc::VR_Reload_UsesMag (E (w)->weapon) || E (w)->weaponinst == G->world)
			continue;
		if (qbi::vlen (E (w)->origin - at) > 64.0f)
			continue;
		glm::vec3 box[4];
		if (!reloadFreeBox (w, box))
			continue; // (its model takes no magazine)
		float d = reloadBoxDist (box, at);
		if (held != G->world)
		{
			d = qbi::min_ (d, reloadBoxDist (box, E (held)->origin));
			if (E (held)->vr_ammo_wid)
				d = qbi::min_ (d, reloadBoxDist (box, qc::VR_Reload_MagRef (held)));
			else
			{
				bi::shapenearest (held, box[0] - box[1], box[0] + box[1]);
				d = qbi::min_ (d, reloadBoxDist (box, QV (OFS_RETURN)));
			}
		}
		if (d > reach)
			continue;
		const glm::vec3 rel = handVel + (qc::VR_Reload_CarrierVel (p.ofs ()) - E (w)->velocity) / m2u; // m/s
		if (qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 2.0f)
			Con_Printf ("reload: a hit on a lying gun's magazine (entity %d): %.2f m/s, %.1f units from it (bump %.2f)\n",
			            w.ofs (),
			            qbi::vlen (rel),
			            d,
			            bump);
		if (qbi::vlen (rel) < bump)
			continue;
		// (MagFly adds his carried motion: the gun's own instead, plus the hit's push)
		const glm::vec3 vel = (E (w)->velocity - qc::VR_Reload_CarrierVel (p.ofs ())) +
		                      qbi::normalize (rel) * (qbi::vlen (rel) * 0.7f * m2u) + glm::vec3 (0.0f, 0.0f, 40.0f);
		{
			const FreeGunOnHand on (p, w, xHand, box);
			qc::VR_Reload_Eject (p, xHand, vel, -1.0f, Str::engine ("knocked out of a gun not in the hand by a hit"));
		}
		if (held != G->world && E (held)->vr_ammo_wid)
			qc::VR_Reload_MarkFresh (held, p); // (the bump: it seats once brought to a well)
		return;
	}
}

// holdpoint (c): VR_Reload_MagFrame's pull, run again for a gun stuck in a body the other hand holds by its handle
// (VR_PropFire's bracket on that hand): the top of the frame (its button, the hits) already ran.
qvr::seat::SharedWorld<bool, qvr::seat::Replication::Authoritative> reloadMagPullBracketed {"magazine context"};
extern bool& attachMpwpnBracketed (); // (vr_attach.cpp: VR_Attach_Frame run inside a bracket, no second look)

// mpwpnhands (his words: "any sort of interaction that requires using your hands on a weapon should also be possible by
// another player"; vr_mpwpnhands.h, docs/vr-port/WEAPON_STATE.md "Other players' hands"): the gun in another player's
// hand worked by this player's hand through the in-hand code, that gun on his other hand for the call.
namespace
{
// The bracket on now (PlayerGunOnHand): the actor and his hand the gun is on, the holder and his hand.
struct MpwpnState
{
	int p = 0, q = 0;
	float pHand = 0.0f, qHand = 0.0f;
	bool on = false;
};
qvr::seat::SharedWorld<MpwpnState, qvr::seat::Replication::Authoritative> mpwpnState {"handover"};
// A hand gripping another player's magazine (VR_Reload_MagFrame's .vr_mag_pull bit for it): whose gun, which hand; by
// the actor's entity number and hand (0 off, 1 main). Checked each frame against the holder (forgotten when stale).
struct MpwpnPull
{
	int q = 0;
	float hand = 0.0f;
};
struct PullState
{
	MpwpnPull held[2] {};
	int loose[2] {};
};
qvr::seat::PerMapConnection<PullState, qvr::seat::Replication::Authoritative> pulls {"reload pulls"};
constexpr float mpwpnSeatGate = 24.0f; // units from a held gun's well within which a magazine or round tries it
constexpr float mpwpnBoxGate = 64.0f; // units from a held gun's magazine box's middle a hand may hit or grip it from

bool mpwpnClient (Ent e)
{
	QCPP_VM ();
	return e != G->world && !e.ed ()->free && ((int)E (e)->flags & (int)G->FL_CLIENT_) && E (e)->health > 0.0f;
}

float mpwpnOther (float xHand)
{
	QCPP_VM ();
	return xHand != G->cVR_OffHand ? G->cVR_OffHand : G->TRUE_;
}

// Player `q`'s hand `qHand`'s magazine box as his client sent it (VR_Reload_MagBoxPos and its axes): false none.
bool mpwpnBox (Ent q, float qHand, glm::vec3 (&xBox)[4])
{
	QCPP_VM ();
	const bool m = qHand != G->cVR_OffHand;
	xBox[0] = m ? E (q)->magboxpos : E (q)->offmagboxpos;
	xBox[1] = m ? E (q)->magboxx : E (q)->offmagboxx;
	xBox[2] = m ? E (q)->magboxy : E (q)->offmagboxy;
	xBox[3] = m ? E (q)->magboxz : E (q)->offmagboxz;
	return xBox[1] != glm::vec3 (0.0f);
}
} // namespace

bool mpwpnHandsOn ()
{
	return qvr::vr_mp_weapon_hands.value != 0.0f;
}

bool mpwpnHolsterStealOn ()
{
	return qvr::vr_mp_holster_steal.value != 0.0f && svs.maxclients > 1;
}

bool mpwpnActive ()
{
	return mpwpnState.get ().on;
}

PlayerGun mpwpnNearest (Ent p, const glm::vec3& at, float reach, int what)
{
	QCPP_VM ();
	PlayerGun best;
	best.q = G->world;
	best.dist = reach;
	if (!mpwpnHandsOn ())
		return best;
	for (int i = 1; i <= svs.maxclients; i++)
	{
		const Ent q (EDICT_TO_PROG (EDICT_NUM (i)));
		if (q == p || !mpwpnClient (q))
			continue;
		for (int h = 0; h < 2; h++)
		{
			const bool m = h == 1;
			const float hand = m ? G->TRUE_ : G->cVR_OffHand;
			if ((m ? E (q)->weapon : E (q)->weapon2) == 0.0f || qc::VRGetEntWeaponInst (q, hand) == G->world)
				continue;
			glm::vec3 pt = what == 0   ? (m ? E (q)->magboxpos : E (q)->offmagboxpos)
			               : what == 1 ? (m ? E (q)->loadportpos : E (q)->offloadportpos)
			                           : (m ? E (q)->muzzlepos : E (q)->offmuzzlepos);
			if (pt == glm::vec3 (0.0f))
				continue; // (his client sent none: a bot's, no gun drawn)
			const float d = qbi::vlen (pt - at);
			if (d <= best.dist)
			{
				best.q = q;
				best.hand = hand;
				best.dist = d;
			}
		}
	}
	return best;
}

PlayerGunOnHand::HandState PlayerGunOnHand::read (Ent e, float hand)
{
	QCPP_VM ();
	const bool m = hand != G->cVR_OffHand;
	HandState s;
	s.weapon = m ? E (e)->weapon : E (e)->weapon2;
	s.flags = m ? E (e)->weaponflags : E (e)->weaponflags2;
	s.frame = m ? E (e)->weaponframe : E (e)->weaponframe2;
	s.inst = (m ? E (e)->weaponinst : E (e)->weaponinst2).ofs ();
	s.model = (m ? E (e)->weaponmodel : E (e)->weaponmodel2).id ();
	s.pos = m ? E (e)->handpos : E (e)->offhandpos;
	s.rot = m ? E (e)->handrot : E (e)->offhandrot;
	s.vel = m ? E (e)->handvel : E (e)->offhandvel;
	s.avel = m ? E (e)->handavel : E (e)->offhandavel;
	s.muzzle = m ? E (e)->muzzlepos : E (e)->offmuzzlepos;
	s.shotrot = m ? E (e)->shotrot : E (e)->offshotrot;
	s.box0 = m ? E (e)->magboxpos : E (e)->offmagboxpos;
	s.boxx = m ? E (e)->magboxx : E (e)->offmagboxx;
	s.boxy = m ? E (e)->magboxy : E (e)->offmagboxy;
	s.boxz = m ? E (e)->magboxz : E (e)->offmagboxz;
	s.port = m ? E (e)->loadportpos : E (e)->offloadportpos;
	s.portAxis = m ? E (e)->loadportaxis : E (e)->offloadportaxis;
	s.portFace = m ? E (e)->loadportface : E (e)->offloadportface;
	return s;
}

void PlayerGunOnHand::write (Ent e, float hand, const HandState& s, bool gunOnly)
{
	QCPP_VM ();
	const bool m = hand != G->cVR_OffHand;
	e.set (m ? &qfields::weapon : &qfields::weapon2, s.weapon);
	e.set (m ? &qfields::weaponflags : &qfields::weaponflags2, s.flags);
	e.set (m ? &qfields::weaponframe : &qfields::weaponframe2, s.frame);
	e.set (m ? &qfields::weaponinst : &qfields::weaponinst2, Ent (s.inst));
	e.set (m ? &qfields::weaponmodel : &qfields::weaponmodel2, Str (s.model));
	if (gunOnly)
		return;
	e.set (m ? &qfields::handpos : &qfields::offhandpos, s.pos);
	e.set (m ? &qfields::handrot : &qfields::offhandrot, s.rot);
	e.set (m ? &qfields::handvel : &qfields::offhandvel, s.vel);
	e.set (m ? &qfields::handavel : &qfields::offhandavel, s.avel);
	e.set (m ? &qfields::muzzlepos : &qfields::offmuzzlepos, s.muzzle);
	e.set (m ? &qfields::shotrot : &qfields::offshotrot, s.shotrot);
	e.set (m ? &qfields::magboxpos : &qfields::offmagboxpos, s.box0);
	e.set (m ? &qfields::magboxx : &qfields::offmagboxx, s.boxx);
	e.set (m ? &qfields::magboxy : &qfields::offmagboxy, s.boxy);
	e.set (m ? &qfields::magboxz : &qfields::offmagboxz, s.boxz);
	e.set (m ? &qfields::loadportpos : &qfields::offloadportpos, s.port);
	e.set (m ? &qfields::loadportaxis : &qfields::offloadportaxis, s.portAxis);
	e.set (m ? &qfields::loadportface : &qfields::offloadportface, s.portFace);
}

PlayerGunOnHand::PlayerGunOnHand (Ent p, float pHand, Ent q, float qHand) :
    p_ (p),
    q_ (q),
    pHand_ (pHand),
    qHand_ (qHand)
{
	own_ = read (p, pHand);
	write (p, pHand, read (q, qHand), false);
	mpwpnState.get () = MpwpnState {p.ofs (), q.ofs (), pHand, qHand, true};
}

PlayerGunOnHand::~PlayerGunOnHand ()
{
	mpwpnState.get () = MpwpnState {};
	write (q_, qHand_, read (p_, pHand_), true); // (what the call did to the gun: its flags, record, frame)
	write (p_, pHand_, own_, false);
	qc::VR_Reload_AmmoChanged (q_); // (his counters: the holder sees it at once)
	qc::VR_Reload_AmmoChanged (p_);
}

void mpwpnHapticTarget (Ent& p, float& hand)
{
	const auto& swap = mpwpnState.get ();
	if (swap.on && p.ofs () == swap.p && hand == swap.pHand)
	{
		p = Ent (swap.q);
		hand = swap.qHand;
	}
}

// A magazine, round or shell `r` in `self`'s hand `xHand` at the well or port of a gun another player holds: seated or
// loaded by the in-hand code (VR_Reload_HeldFrame) with that gun on his other hand. His own gun's well nearer: his.
float mpwpnSeat (float xHand, Ent r)
{
	QCPP_VM ();
	const Ent p = game::self ();
	if (mpwpnState.get ().on || G->vr_fire_prop != G->world || !mpwpnClient (p))
		return -1.0f;
	const glm::vec3 ref = E (r)->vr_ammo_wid ? qc::VR_Reload_MagRef (r) : E (r)->origin;
	const PlayerGun g = mpwpnNearest (p, ref, mpwpnSeatGate, 1);
	if (g.q == G->world)
		return -1.0f;
	const float gunHand = mpwpnOther (xHand);
	const bool gm = gunHand != G->cVR_OffHand;
	const glm::vec3 ownPort = gm ? E (p)->loadportpos : E (p)->offloadportpos;
	if ((gm ? E (p)->weapon : E (p)->weapon2) != 0.0f && ownPort != glm::vec3 (0.0f) && qbi::vlen (ref - ownPort) < g.dist)
		return -1.0f;
	float gone;
	{
		const PlayerGunOnHand on (p, gunHand, g.q, g.hand);
		gone = qc::VR_Reload_HeldFrame (xHand, r);
	}
	if (gone != 0.0f) // (let go into his gun: not held on to as the magazine of a gun in this player's other hand)
		qc::VR_Hand_Unbusy (p, xHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_, Str::engine ("seated in another player's gun"));
	return gone;
}

// `self`'s hand `xHand` (empty, or holding a magazine or any prop) striking the magazine of a gun another player holds
// faster than vr_reload_bump_speed (their hands' motions apart), within vr_reload_hit_reach of its box as his client
// sent it: knocked out (VR_Reload_Eject with that gun on this player's other hand), as wpnany's reloadFreeHitFrame.
void mpwpnHitFrame (float xHand)
{
	QCPP_VM ();
	const Ent p = game::self ();
	if (mpwpnState.get ().on || G->vr_fire_prop != G->world || !mpwpnClient (p) || !mpwpnHandsOn ())
		return;
	const bool main_ = xHand != G->cVR_OffHand;
	const glm::vec3 at = main_ ? E (p)->handpos : E (p)->offhandpos;
	const Ent held = qc::VR_Carry_Held (p, xHand);
	if (held == G->world && qc::VRIsHandEmpty (p, xHand) != 0.0f &&
	    qc::VR_HandGrabUtil_StartedHandGrabbing (p, xHand) != 0.0f)
		return; // (an empty hand closing on it grips it: mpwpnPullFrame)
	const float reach = qbi::cvar_hget (G->cvarh_vr_reload_hit_reach);
	const float bump = qbi::cvar_hget (G->cvarh_vr_reload_bump_speed);
	const float m2u = qc::VRMetersToUnits ();
	const glm::vec3 handVel = (main_ ? E (p)->handvel : E (p)->offhandvel) + qc::VR_Reload_CarrierVel (p.ofs ()) / m2u;
	for (int i = 1; i <= svs.maxclients; i++)
	{
		const Ent q (EDICT_TO_PROG (EDICT_NUM (i)));
		if (q == p || !mpwpnClient (q))
			continue;
		for (int h = 0; h < 2; h++)
		{
			const float hand = h ? G->TRUE_ : G->cVR_OffHand;
			glm::vec3 box[4];
			if (!qc::VR_Reload_UsesMag (h ? E (q)->weapon : E (q)->weapon2) || qc::VR_Reload_MagIn (q, hand) == 0.0f ||
			    !mpwpnBox (q, hand, box) || qbi::vlen (box[0] - at) > mpwpnBoxGate)
				continue;
			float d = reloadBoxDist (box, at);
			if (held != G->world)
			{
				d = qbi::min_ (d, reloadBoxDist (box, E (held)->origin));
				if (E (held)->vr_ammo_wid)
					d = qbi::min_ (d, reloadBoxDist (box, qc::VR_Reload_MagRef (held)));
				else
				{
					bi::shapenearest (held, box[0] - box[1], box[0] + box[1]);
					d = qbi::min_ (d, reloadBoxDist (box, QV (OFS_RETURN)));
				}
			}
			if (d > reach)
				continue;
			const glm::vec3 qVel = (h ? E (q)->handvel : E (q)->offhandvel) + qc::VR_Reload_CarrierVel (q.ofs ()) / m2u;
			const glm::vec3 rel = handVel - qVel; // m/s
			if (qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 2.0f)
				Con_Printf ("reload: a hit on player %d's magazine (hand %g): %.2f m/s, %.1f units from it (bump %.2f)\n",
				            NUM_FOR_EDICT (q.ed ()),
				            hand,
				            qbi::vlen (rel),
				            d,
				            bump);
			if (qbi::vlen (rel) < bump)
				continue;
			// (MagFly adds this player's carried motion: the holder's instead, plus the hit's push)
			const glm::vec3 vel = (qc::VR_Reload_CarrierVel (q.ofs ()) - qc::VR_Reload_CarrierVel (p.ofs ())) +
			                      qbi::normalize (rel) * (qbi::vlen (rel) * 0.7f * m2u) + glm::vec3 (0.0f, 0.0f, 40.0f);
			{
				const PlayerGunOnHand on (p, mpwpnOther (xHand), q, hand);
				qc::VR_Reload_Eject (p, mpwpnOther (xHand), vel, -1.0f, Str::engine ("knocked out of another player's gun by a hit"));
			}
			if (held != G->world && E (held)->vr_ammo_wid)
				qc::VR_Reload_MarkFresh (held, p); // (the swap's bump: it seats once brought to the well)
			return;
		}
	}
}

// `self`'s empty hand gripping the magazine of a gun another player holds (within vr_reload_pull_reach of its box) and
// pulling it out: VR_Reload_MagFrame's pull with that gun on his other hand, the magazine into his hand. Kept on that
// gun while the grip holds (PullState::held). True: this hand's pull frame ran on it (not his own gun's).
bool mpwpnPullFrame (float xHand)
{
	QCPP_VM ();
	const Ent p = game::self ();
	const int n = NUM_FOR_EDICT (p.ed ());
	if (n <= 0 || n > MAX_SCOREBOARD)
		return false;
	MpwpnPull& t = pulls.get (n - 1).held[xHand != G->cVR_OffHand ? 1 : 0];
	const float bit = xHand == G->TRUE_ ? 2.0f : 1.0f;
	const float gunHand = mpwpnOther (xHand);
	if (mpwpnState.get ().on || G->vr_fire_prop != G->world || !mpwpnClient (p) || !mpwpnHandsOn () || !E (p)->ishuman)
	{
		t = MpwpnPull {};
		return false;
	}
	const bool pulling = (int)E (p)->vr_mag_pull & (int)bit;
	if (pulling && t.q)
	{
		const Ent q (t.q);
		if (!mpwpnClient (q) || qc::VR_Reload_MagIn (q, t.hand) == 0.0f)
		{
			p.set (&qfields::vr_mag_pull, (float)((int)E (p)->vr_mag_pull & ~(int)bit)); // (gone from his gun: let go)
			t = MpwpnPull {};
			return true;
		}
		{
			const PlayerGunOnHand on (p, gunHand, q, t.hand);
			reloadMagPullBracketed.get () = true;
			qc::VR_Reload_MagFrame (xHand);
			reloadMagPullBracketed.get () = false;
		}
		if (!((int)E (p)->vr_mag_pull & (int)bit))
			t = MpwpnPull {};
		return true;
	}
	t = MpwpnPull {};
	if (pulling || qc::VR_Carry_Held (p, xHand) != G->world || qc::VRIsHandEmpty (p, xHand) == 0.0f ||
	    qc::VR_HandGrabUtil_StartedHandGrabbing (p, xHand) == 0.0f)
		return false;
	const bool main_ = xHand != G->cVR_OffHand;
	const float hs0 = main_ ? E (p)->mainhand_hotspot : E (p)->offhand_hotspot;
	if (hs0 == G->IID_HORN_OF_CONJURING_ && qc::VR_Reload_MagIn (p, gunHand) != 0.0f)
		return false; // (his own gun's magazine under the hand: his)
	const glm::vec3 at = main_ ? E (p)->handpos : E (p)->offhandpos;
	const PlayerGun g = mpwpnNearest (p, at, mpwpnBoxGate, 0);
	glm::vec3 box[4];
	if (g.q == G->world || qc::VR_Reload_MagIn (g.q, g.hand) == 0.0f || !mpwpnBox (g.q, g.hand, box) ||
	    reloadBoxDist (box, at) > qvr::reloadgeometry::pullReach (qbi::cvar_hget (G->cvarh_vr_reload_pull_reach)))
		return false;
	{
		const PlayerGunOnHand on (p, gunHand, g.q, g.hand);
		// (his client's hotspot is his own gun's: the hand on this one's magazine, for the call)
		p.set (main_ ? &qfields::mainhand_hotspot : &qfields::offhand_hotspot, G->IID_HORN_OF_CONJURING_);
		reloadMagPullBracketed.get () = true;
		qc::VR_Reload_MagFrame (xHand);
		reloadMagPullBracketed.get () = false;
		p.set (main_ ? &qfields::mainhand_hotspot : &qfields::offhand_hotspot, hs0);
	}
	if ((int)E (p)->vr_mag_pull & (int)bit)
		t = MpwpnPull {g.q.ofs (), g.hand};
	return true;
}

// `self`'s hand `xHand` (or what it holds) striking the barrels of a super shotgun another player holds: broken open by
// a hit from above, shut by one from below (VR_Reload_SsgHit with that gun on his other hand: its rules, its
// vr_reload_ssg_open_hit / _close_hit). The holder's own wrist and button actions stay his (VR_Reload_SsgFrame).
void mpwpnSsgFrame (float xHand)
{
	QCPP_VM ();
	const Ent p = game::self ();
	if (mpwpnState.get ().on || G->vr_fire_prop != G->world || !mpwpnClient (p) || !mpwpnHandsOn ())
		return;
	const glm::vec3 at = xHand != G->cVR_OffHand ? E (p)->handpos : E (p)->offhandpos;
	const PlayerGun g = mpwpnNearest (p, at, mpwpnBoxGate, 2);
	if (g.q == G->world || qc::VR_Reload_SsgBreaks (g.q, g.hand) == 0.0f)
		return;
	// (sysauditB: each hand's speed with what carries it, as mpwpnHitFrame's: two players on a lift and the floor)
	const float m2u = qc::VRMetersToUnits ();
	const glm::vec3 rel = ((xHand != G->cVR_OffHand ? E (p)->handvel : E (p)->offhandvel) +
	                       qc::VR_Reload_CarrierVel (p.ofs ()) / m2u) -
	                      ((g.hand != G->cVR_OffHand ? E (g.q)->handvel : E (g.q)->offhandvel) +
	                       qc::VR_Reload_CarrierVel (g.q.ofs ()) / m2u);
	if (qbi::vlen (rel) < qbi::min_ (qbi::cvar_hget (G->cvarh_vr_reload_ssg_hit_open_speed),
	                                 qbi::cvar_hget (G->cvarh_vr_reload_ssg_hit_close_speed)))
		return; // (no hit this fast: the gun left alone, no bracket)
	const float gunHand = mpwpnOther (xHand);
	const PlayerGunOnHand on (p, gunHand, g.q, g.hand);
	if (qc::VR_Reload_SsgIsOpen (p, gunHand) != 0.0f)
	{
		if (bi::clientpref (p, G->cvarh_vr_reload_ssg_close_hit) && qc::VR_Reload_SsgHit (p, gunHand, 1.0f) != 0.0f)
			qc::VR_Reload_SsgClose (p, gunHand, Str (G->vr_ssg_hitdesc));
	}
	else if (bi::clientpref (p, G->cvarh_vr_reload_ssg_open_hit) && qc::VR_Reload_SsgHit (p, gunHand, -1.0f) != 0.0f)
		qc::VR_Reload_SsgBreak (p, gunHand, Str (G->vr_ssg_hitdesc));
}

// sysweap2 (one loader for guns nobody holds, systems audit B top 6 / Thrown 11): the gun hand of a FreeGunOnHand bracket
// put where gun `w` lies for the call: its place (the gun's origin), its angles as a hand's (an entity's pitch the other
// way: VR_Attach puts a hand's on a prop that way), its motion (m/s, his carrier's taken off as a hand's is) and its muzzle
// (its model's lying there: weapondrawnpose 6). The in-hand code that measures a hit, a pull or a reach from the gun hand
// (VR_Reload_SsgHit, VR_Reload_MagFrame's pull, VR_Attach_Frame) reads the lying gun's. Put back after.
struct FreeGunPose
{
	Ent p {};
	bool main_ = false;
	glm::vec3 pos {}, rot {}, vel {}, muzzle {};
	FreeGunPose (Ent xP, Ent w, float xHand) : p (xP)
	{
		QCPP_VM ();
		main_ = xHand != G->cVR_OffHand;
		pos = main_ ? E (p)->handpos : E (p)->offhandpos;
		rot = main_ ? E (p)->handrot : E (p)->offhandrot;
		vel = main_ ? E (p)->handvel : E (p)->offhandvel;
		muzzle = main_ ? E (p)->muzzlepos : E (p)->offmuzzlepos;
		const glm::vec3 a = E (w)->angles;
		set (E (w)->origin,
		     glm::vec3 (-a.x, a.y, a.z),
		     (E (w)->velocity - qc::VR_Reload_CarrierVel (p.ofs ())) / qc::VRMetersToUnits (),
		     bi::weapondrawnpose (w, 0.0f, 6.0f));
	}
	~FreeGunPose ()
	{
		set (pos, rot, vel, muzzle);
	}
	FreeGunPose (const FreeGunPose&) = delete;
	FreeGunPose& operator= (const FreeGunPose&) = delete;
	void set (glm::vec3 xPos, glm::vec3 xRot, glm::vec3 xVel, glm::vec3 xMuzzle)
	{
		p.set (main_ ? &qfields::handpos : &qfields::offhandpos, xPos);
		p.set (main_ ? &qfields::handrot : &qfields::offhandrot, xRot);
		p.set (main_ ? &qfields::handvel : &qfields::offhandvel, xVel);
		p.set (main_ ? &qfields::muzzlepos : &qfields::offmuzzlepos, xMuzzle);
	}
};

// A gun not in `p`'s hands a hand of his may work: a thrown_weapon with its record, not carried by him as a prop nor held
// stuck in a body by either hand (those are the hand's: VR_PropFire's bracket).
bool reloadFreeGun (Ent p, Ent w)
{
	QCPP_VM ();
	return E (w)->weaponinst != G->world && w != qc::VR_Carry_Held (p, G->TRUE_) &&
	       w != qc::VR_Carry_Held (p, G->cVR_OffHand) && w != qc::VR_PropFire_Held (p, G->TRUE_) &&
	       w != qc::VR_PropFire_Held (p, G->cVR_OffHand);
}

bool reloadFreeOk (Ent p)
{
	QCPP_VM ();
	return ((int)E (p)->flags & (int)G->FL_CLIENT_) && E (p)->health > 0.0f && G->vr_fire_prop == G->world &&
	       !mpwpnState.get ().on;
}

float reloadFreeLoad (float xHand, Ent r)
{
	const float seated = reloadFreeSeat (xHand, r);
	return seated >= 0.0f ? seated : reloadFreeRound (xHand, r);
}

// `self`'s hand `xHand` (or what it holds) striking the barrels of a super shotgun lying about (or in flight, or stuck):
// broken open by a hit from above, shut by one from below, as another player's (mpwpnSsgFrame) and his own: the one
// VR_Reload_SsgHit / SsgBreak / SsgClose with that gun on his other hand (FreeGunOnHand: its weapon, flags, record; its
// load port, its place, angles, motion and muzzle as it lies: FreeGunPose). Broken open, its spent shells come out as in
// the hand (SsgBreak). One a frame.
void reloadFreeSsgFrame (float xHand)
{
	QCPP_VM ();
	const Ent p = game::self ();
	if (!reloadFreeOk (p))
		return;
	const bool main_ = xHand != G->cVR_OffHand;
	const glm::vec3 at = main_ ? E (p)->handpos : E (p)->offhandpos;
	const float m2u = qc::VRMetersToUnits ();
	const glm::vec3 handVel = (main_ ? E (p)->handvel : E (p)->offhandvel) + qc::VR_Reload_CarrierVel (p.ofs ()) / m2u;
	const float slowest = qbi::min_ (qbi::cvar_hget (G->cvarh_vr_reload_ssg_hit_open_speed),
	                                 qbi::cvar_hget (G->cvarh_vr_reload_ssg_hit_close_speed));
	const float gunHand = mpwpnOther (xHand);
	const Str cls = Str::engine ("thrown_weapon");
	// rvweap M8 (review_gemini_1204): the one whose barrels (its port to its muzzle) are nearest the hand, not the first
	// found within reach: that one took the hit, missed it, and the gun the hand struck beside it was never looked at
	Ent w = G->world;
	glm::vec3 port (0.0f);
	float nearest = 0.0f;
	for (Ent g = bi::find (G->world, fld::classname, cls); g != G->world; g = bi::find (g, fld::classname, cls))
	{
		if (E (g)->weapon != 5.0f || !reloadFreeGun (p, g) || qc::AD_Widowmaker (p, E (g)->weaponinst) != 0.0f)
			continue;
		const glm::vec3 muzzle = bi::weapondrawnpose (g, 0.0f, 6.0f);
		if (qbi::vlen (E (g)->origin - at) > freeGunReach && qbi::vlen (muzzle - at) > freeGunReach)
			continue;
		if (qbi::vlen (handVel - E (g)->velocity / m2u) < slowest)
			continue; // (no hit this fast: left alone, no bracket)
		const bool open = ((int)E (g)->weaponflags & qvr::weaponflags::ssgOpen) != 0; // (QVR_WPNFLAG_SSG_OPEN)
		const float k = (float)(int)(open ? qvr::reloadgeometry::openAngle (qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle))
		                                  : 0.0f) *
		                4.0f;
		const glm::vec3 at0 = bi::weapondrawnpose (g, k, 66.0f);
		if (at0 == glm::vec3 (0.0f))
			continue; // (its model has no load port: no barrels to hit)
		const float d = reloadSegDist (at0, muzzle, at);
		if (w != G->world && d >= nearest)
			continue;
		w = g;
		port = at0;
		nearest = d;
	}
	if (w != G->world)
	{
		const glm::vec3 box[4] {port, glm::vec3 (0.0f), glm::vec3 (0.0f), glm::vec3 (0.0f)};
		const FreeGunOnHand on (p, w, gunHand, box);
		const FreeGunPose pose (p, w, gunHand);
		if (qc::VR_Reload_SsgBreaks (p, gunHand) == 0.0f)
			return; // (his reloading doesn't break it: Off)
		if (qc::VR_Reload_SsgIsOpen (p, gunHand) != 0.0f)
		{
			if (bi::clientpref (p, G->cvarh_vr_reload_ssg_close_hit) && qc::VR_Reload_SsgHit (p, gunHand, 1.0f) != 0.0f)
				qc::VR_Reload_SsgClose (p, gunHand, Str (G->vr_ssg_hitdesc));
		}
		else if (bi::clientpref (p, G->cvarh_vr_reload_ssg_open_hit) && qc::VR_Reload_SsgHit (p, gunHand, -1.0f) != 0.0f)
			qc::VR_Reload_SsgBreak (p, gunHand, Str (G->vr_ssg_hitdesc));
		return;
	}
}

int reloadFreeGunOnNow ()
{
	return reloadFreeGunOn.get ();
}

// propguns: the server time the free revolvers' cylinders last turned (reloadFreeRevolverSpin: once a server frame).
struct SpinTick
{
	float time = -1.0f;
};
qvr::seat::SharedWorld<SpinTick, qvr::seat::Replication::Authoritative> spinTick {"loose spin"};

// propguns: the cylinder of every heavy revolver not in a hand (lying about, in flight, stuck and let go, carried as a
// prop) turned on by its spin and wound home as the hand's is (VR_Revolver_SpinStep, its record's), once a server frame:
// a spin given to a prop by a hand (reloadFreeRevolverFrame) runs down where it lies. A stuck one held by its handle is
// its hand's (VR_Revolver_HandFrame in VR_PropFire's bracket): whoever holds it (rvweap L5, review_gemini_1204: not only
// the player whose frame ran this first, or a second player's stuck revolver turned twice a frame in multiplayer).
void reloadFreeRevolverSpin ()
{
	QCPP_VM ();
	if (G->time == spinTick.get ().time)
		return;
	spinTick.get ().time = G->time;
	const Str cls = Str::engine ("thrown_weapon");
	for (Ent w = bi::find (G->world, fld::classname, cls); w != G->world; w = bi::find (w, fld::classname, cls))
	{
		const Ent r = E (w)->weaponinst;
		const Ent holder = E (w)->vr_hold_player; // (VR_PropFire_Held's own test: VR_Embed_HeldBy)
		if (E (w)->weapon != 31.0f || r == G->world ||
		    (holder != G->world &&
		     (w == qc::VR_PropFire_Held (holder, G->TRUE_) || w == qc::VR_PropFire_Held (holder, G->cVR_OffHand))) ||
		    (E (r)->wi_rv_spin == 0.0f && E (r)->wi_rv_ofs == 0.0f))
			continue;
		qc::VR_Revolver_SpinStep (w, r);
	}
}

// propguns (his VR note 2026-12-04: "I don't seem to be able to close the cylinder or spin it while it's in prop form by
// using my hand, or to eject the shells by pressing the back of the cylinder while it's in prop form ... figure out why
// those interactions only work when the revolver is held in the player's hand, and make them work generically"): the
// hand's work on the swung-out cylinder (VR_Revolver_OtherHand: the push home from below, the swipe that spins it, the
// ejector rod pressed) read the gun hand's revolver only, its load port and axis as the view sent them for the gun in
// that hand. A heavy revolver not in his hands (lying about, in flight, stuck and let go, carried as a prop by his other
// hand) is worked the same: that one code with the gun on his other hand for the call (FreeGunOnHand: its weapon, flags,
// record; FreeGunPose: its place, angles and motion as it lies; its load port, axis and face its model's as it lies with
// the crane swung out: weapondrawnpose 66), as the rounds into it (reloadFreeRound). One a frame.
void reloadFreeRevolverFrame (float xHand)
{
	QCPP_VM ();
	const Ent p = game::self ();
	if (!reloadFreeOk (p))
		return;
	reloadFreeRevolverSpin ();
	const bool main_ = xHand != G->cVR_OffHand;
	const glm::vec3 at = main_ ? E (p)->handpos : E (p)->offhandpos;
	const float gunHand = mpwpnOther (xHand);
	const bool gm = gunHand != G->cVR_OffHand;
	const Ent own = qc::VR_Carry_Held (p, xHand); // (the gun this hand carries: not worked by itself)
	const Str cls = Str::engine ("thrown_weapon");
	const float k = revolverOpenAngle * 4.0f;
	// rvweap M8 (review_gemini_1204): the one whose swung-out cylinder (its load port) is nearest the hand, not the first
	// found within reach: that one took the hand's work, out of its reach, and the revolver beside it was never looked at
	Ent w = G->world;
	glm::vec3 port (0.0f);
	float nearest = 0.0f;
	for (Ent g = bi::find (G->world, fld::classname, cls); g != G->world; g = bi::find (g, fld::classname, cls))
	{
		const Ent rg = E (g)->weaponinst;
		if (E (g)->weapon != 31.0f || rg == G->world || !E (rg)->wi_rv_open || g == own ||
		    g == qc::VR_PropFire_Held (p, G->TRUE_) || g == qc::VR_PropFire_Held (p, G->cVR_OffHand) ||
		    qbi::vlen (E (g)->origin - at) > freeGunReach)
			continue;
		const glm::vec3 at0 = bi::weapondrawnpose (g, k, 66.0f);
		if (at0 == glm::vec3 (0.0f) || (w != G->world && qbi::vlen (at0 - at) >= nearest))
			continue;
		w = g;
		port = at0;
		nearest = qbi::vlen (at0 - at);
	}
	if (w != G->world)
	{
		const Ent r = E (w)->weaponinst;
		const glm::vec3 axis = bi::weapondrawnpose (w, k + 1.0f, 66.0f);
		const glm::vec3 face = bi::weapondrawnpose (w, k + 2.0f, 66.0f);
		const glm::vec3 box[4] {port, glm::vec3 (0.0f), glm::vec3 (0.0f), glm::vec3 (0.0f)};
		const FreeGunOnHand on (p, w, gunHand, box);
		const FreeGunPose pose (p, w, gunHand);
		const glm::vec3 axis0 = gm ? E (p)->loadportaxis : E (p)->offloadportaxis;
		const glm::vec3 face0 = gm ? E (p)->loadportface : E (p)->offloadportface;
		p.set (gm ? &qfields::loadportaxis : &qfields::offloadportaxis, axis);
		p.set (gm ? &qfields::loadportface : &qfields::offloadportface, face);
		qc::VR_Revolver_OtherHand (gunHand, qc::VR_Revolver_Hand (p, gunHand), r);
		p.set (gm ? &qfields::loadportaxis : &qfields::offloadportaxis, axis0);
		p.set (gm ? &qfields::loadportface : &qfields::offloadportface, face0);
		return;
	}
}

// A hand gripping the magazine of a gun lying about (VR_Reload_MagFrame's .vr_mag_pull bit for it): which gun, by entity
// number, per player and hand (0 off, 1 main). Checked each frame against the gun (forgotten when stale).

// `self`'s empty hand gripping the magazine of a gun lying about (within vr_reload_pull_reach of the magazine's box as
// the model lies, nearer its outer half than the well: the gun itself is taken by its body) and pulling it out:
// VR_Reload_MagFrame's pull with that gun on his other hand (FreeGunOnHand, FreeGunPose: the pull's "apart" from the
// gun's place), the magazine into his hand. Kept on that gun while the grip holds. True: this hand's pull frame ran on it.
bool reloadFreePullFrame (float xHand)
{
	QCPP_VM ();
	const Ent p = game::self ();
	const int n = NUM_FOR_EDICT (p.ed ());
	if (n <= 0 || n > MAX_SCOREBOARD)
		return false;
	int& t = pulls.get (n - 1).loose[xHand != G->cVR_OffHand ? 1 : 0];
	const float bit = xHand == G->TRUE_ ? 2.0f : 1.0f;
	const float gunHand = mpwpnOther (xHand);
	if (!reloadFreeOk (p) || !E (p)->ishuman)
	{
		t = 0;
		return false;
	}
	const bool main_ = xHand != G->cVR_OffHand;
	const bool pulling = (int)E (p)->vr_mag_pull & (int)bit;
	glm::vec3 box[4];
	if (pulling && t)
	{
		const Ent w (t);
		if (w.ed ()->free || E (w)->classname != Str::engine ("thrown_weapon") || !reloadFreeGun (p, w) ||
		    ((int)E (w)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) || !reloadFreeBox (w, box))
		{
			p.set (&qfields::vr_mag_pull, (float)((int)E (p)->vr_mag_pull & ~(int)bit)); // (gone, or out: let go)
			t = 0;
			return true;
		}
		{
			const FreeGunOnHand on (p, w, gunHand, box);
			const FreeGunPose pose (p, w, gunHand);
			reloadMagPullBracketed.get () = true;
			qc::VR_Reload_MagFrame (xHand);
			reloadMagPullBracketed.get () = false;
		}
		if (!((int)E (p)->vr_mag_pull & (int)bit))
			t = 0;
		return true;
	}
	t = 0;
	if (pulling || qc::VR_Carry_Held (p, xHand) != G->world || qc::VRIsHandEmpty (p, xHand) == 0.0f ||
	    qc::VR_HandGrabUtil_StartedHandGrabbing (p, xHand) == 0.0f)
		return false;
	const float hs0 = main_ ? E (p)->mainhand_hotspot : E (p)->offhand_hotspot;
	if (hs0 == G->IID_HORN_OF_CONJURING_ && qc::VR_Reload_MagIn (p, gunHand) != 0.0f)
		return false; // (his own gun's magazine under the hand: his)
	const glm::vec3 at = main_ ? E (p)->handpos : E (p)->offhandpos;
	const float reach = qvr::reloadgeometry::pullReach (qbi::cvar_hget (G->cvarh_vr_reload_pull_reach));
	const Str cls = Str::engine ("thrown_weapon");
	for (Ent w = bi::find (G->world, fld::classname, cls); w != G->world; w = bi::find (w, fld::classname, cls))
	{
		if (!reloadFreeGun (p, w) || ((int)E (w)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) ||
		    !qc::VR_Reload_UsesMag (E (w)->weapon) || qbi::vlen (E (w)->origin - at) > freeGunReach ||
		    !reloadFreeBox (w, box))
			continue;
		if (E (w)->weapon == 29.0f && !bi::clientpref (p, G->cvarh_vr_nailpistol_mag_pull))
			continue; // (the nail pistol's magazine pulled only with vr_nailpistol_mag_pull, as in the hand)
		// (on its outer half: nearer its base than its well, where a hand closing on the gun's body takes the gun)
		if (reloadBoxDist (box, at) > reach || qbi::vlen (at - (box[0] - box[1])) > qbi::vlen (at - (box[0] + box[1])))
			continue;
		{
			const FreeGunOnHand on (p, w, gunHand, box);
			const FreeGunPose pose (p, w, gunHand);
			p.set (main_ ? &qfields::mainhand_hotspot : &qfields::offhand_hotspot, G->IID_HORN_OF_CONJURING_);
			reloadMagPullBracketed.get () = true;
			qc::VR_Reload_MagFrame (xHand);
			reloadMagPullBracketed.get () = false;
			p.set (main_ ? &qfields::mainhand_hotspot : &qfields::offhand_hotspot, hs0);
		}
		if ((int)E (p)->vr_mag_pull & (int)bit)
			t = w.ofs ();
		return true;
	}
	return false;
}

// `p`'s hand with a bayonet (a prop) or a dagger at the muzzle of a gun lying about that takes it: VR_Attach_Frame with
// that gun on his other hand (FreeGunOnHand, FreeGunPose: its muzzle and barrel line as it lies), as another player's
// (mpwpnAttachFrame): put on (its record's wi_attach). His own gun's muzzle nearer: his own. Taking one off a lying gun
// stays a grab of the gun (an empty hand closing at its muzzle picks it up). True if it ran.
bool reloadFreeAttachFrame (Ent p)
{
	QCPP_VM ();
	if (attachMpwpnBracketed () || !reloadFreeOk (p))
		return false;
	const Str cls = Str::engine ("thrown_weapon");
	for (int i = 0; i < 2; i++)
	{
		const float h = i ? G->TRUE_ : G->cVR_OffHand;
		const float g = i ? G->cVR_OffHand : G->TRUE_;
		const Ent c = qc::VR_Carry_Held (p, h);
		const float kind = qc::VR_Attach_PropKind (c);
		const bool dagger = qc::VR_Attach_HeldDagger (p, h) != 0.0f;
		if (!kind && !dagger)
			continue;
		const glm::vec3 at = kind ? E (c)->origin : qc::VR_Attach_MuzzleOf (p, h);
		Ent best = G->world;
		float bestDist = freeAttachGate;
		for (Ent w = bi::find (G->world, fld::classname, cls); w != G->world; w = bi::find (w, fld::classname, cls))
		{
			if (!reloadFreeGun (p, w) || E (E (w)->weaponinst)->wi_attach)
				continue;
			const float d = qbi::vlen (bi::weapondrawnpose (w, 0.0f, 6.0f) - at);
			if (d <= bestDist)
			{
				best = w;
				bestDist = d;
			}
		}
		if (best == G->world)
			continue;
		if ((i ? E (p)->weapon2 : E (p)->weapon) != 0.0f && qbi::vlen (qc::VR_Attach_MuzzleOf (p, g) - at) < bestDist)
			continue; // (his own gun's muzzle nearer: his)
		glm::vec3 box[4];
		if (!reloadFreeBox (best, box))
			box[0] = box[1] = box[2] = box[3] = glm::vec3 (0.0f);
		const FreeGunOnHand on (p, best, g, box);
		const FreeGunPose pose (p, best, g);
		if (qc::VR_Attach_CanTake (p, g, kind ? kind : G->VR_ATT_DAGGER_) == 0.0f)
			continue;
		attachMpwpnBracketed () = true;
		qc::VR_Attach_Frame (p);
		attachMpwpnBracketed () = false;
		return true;
	}
	return false;
}

// vr_reload.qc:1896
void VR_Reload_MagFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagFrame);
	const Ent self = game::self ();
	float bit, ternary, secBit, ternary_77503, sec, secWas, gunHand, grabbing, rehold, ternary_77509, apart, on,
	    ternary_77512, speed, snap, further, ternary_77530, t0, t3, t4, t5, t9, t10, t11, t13, t14;
	int ternary_77513, ternary_77514, why;
	glm::vec3 rel, out, ternary_77521, ternary_77524, v4, v13, v19;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	if (reloadMagPullBracketed.get ())
	{
		goto pull;
	}
	// float secBit = xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_SECONDARY : QVR_VRBITS0_OFFHAND_SECONDARY;
	if (xHand == G->TRUE_)
	{
		ternary_77503 = G->QVR_VRBITS0_MAINHAND_SECONDARY_;
	}
	else
	{
		ternary_77503 = G->QVR_VRBITS0_OFFHAND_SECONDARY_;
	}
	secBit = ternary_77503;
	// float sec = VRHasBit(self.vrbits0, secBit);
	sec = !(!(float)((int)self->vrbits0 & (int)secBit));
	// float secWas = (self.vr_reload_sec & bit) != 0;
	secWas = (float)((int)self->vr_reload_sec & (int)bit) != 0.0f;
	// self.vr_reload_sec = self.vr_reload_sec - (self.vr_reload_sec & bit);
	t0 = self->vr_reload_sec - (float)((int)self->vr_reload_sec & (int)bit);
	t3 = QF (QCPP_ADDRESS (G->self, fld::vr_reload_sec, 130642));
	QCPP_STOREP (QI (t3), QI (t0));
	// if(sec)
	if (sec != 0.0f)
	{
		// self.vr_reload_sec = self.vr_reload_sec | bit;
		t3 = QF (QCPP_ADDRESS (G->self, fld::vr_reload_sec, 130648));
		QCPP_STOREP (QI (t3), QI ((float)((int)self->vr_reload_sec | (int)bit)));
	}
	// if(self.health <= 0 || !self.ishuman)
	if (self->health <= 0.0f || !self->ishuman)
	{
		// self.vr_mag_pull = 0;
		self.set (&qfields::vr_mag_pull, 0.0f);
		// VR_Hand_Unbusy(self, cVR_OffHand, VR_HOLD_MAGREHOLD, "dead");
		qc::VR_Hand_Unbusy (G->self, G->cVR_OffHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_, qstr::dead);
		// VR_Hand_Unbusy(self, cVR_MainHand, VR_HOLD_MAGREHOLD, "dead");
		qc::VR_Hand_Unbusy (G->self, G->TRUE_, G->QVR_HS_RIGHT_UPPER_HOLSTER_, qstr::dead);
		// return;
		return;
	}
	// if(sec && !secWas && cvar_hget(cvarh_vr_reload_eject_button) && VR_Reload_MagIn(self, xHand))
	if (((sec && (!secWas)) && qbi::cvar_hget (G->cvarh_vr_reload_eject_button)) && qc::VR_Reload_MagIn (G->self, xHand))
	{
		// VR_Reload_EjectOut(self, xHand, 40, "the button");
		qc::VR_Reload_EjectOut (G->self, xHand, 40.0f, qstr::the_button);
	}
	else if (sec && !secWas && qbi::cvar_hget (G->cvarh_vr_reload_eject_button))
	{
		// wpnstate2: a magazine gun stuck in a body (or a prop) held by this empty hand: its magazine out as in the hand
		// (the gun's weapon, flags and record on the hand for it: VR_PropFire_Begin/End, docs/vr-port/WEAPON_STATE.md)
		const Ent stuck = qc::VR_PropFire_Held (G->self, xHand);
		if (stuck != G->world)
		{
			qc::VR_PropFire_Begin (G->self, stuck, xHand);
			if (qc::VR_Reload_MagIn (G->self, xHand) != 0.0f)
				qc::VR_Reload_EjectOut (G->self, xHand, 40.0f, qstr::the_button);
			qc::VR_PropFire_End (G->self, stuck, xHand);
		}
	}
	// VR_Reload_HitFrame(xHand);
	qc::VR_Reload_HitFrame (xHand);
	reloadFreeHitFrame (xHand); // (wpnany: and a gun not in his hands, wherever it is)
	qc::mpwpnHitFrame (xHand); // (mpwpnhands: and a gun in another player's hands)
	qc::mpwpnSsgFrame (xHand); // (and another player's super shotgun's barrels: hit open or shut)
	reloadFreeSsgFrame (xHand); // (sysweap2: and a lying super shotgun's)
	reloadFreeRevolverFrame (xHand); // (propguns: and the swung-out cylinder of a revolver not in his hands)
	// holdpoint (c) (his VR note: an embedded nailgun's magazine "should be pullable"): the other hand holding a gun stuck
	// in a body by its handle: its magazine gripped and pulled out as from the gun in that hand (VR_PropFire's bracket:
	// the gun's weapon, flags and record on that hand, written back; the view's magazine box is the stuck gun's,
	// vr_view_weapon.cpp embeddedMagazines). (Knocked out by a hit: VR_Reload_HitFrame, not here.)
	if (G->vr_fire_prop == G->world && ((int)E (self)->flags & (int)G->FL_CLIENT_))
	{
		const float otherHand = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		const Ent stuck = qc::VR_PropFire_Held (self, otherHand);
		if (stuck != G->world)
		{
			qc::VR_PropFire_Begin (self, stuck, otherHand);
			reloadMagPullBracketed.get () = true;
			qc::VR_Reload_MagFrame (xHand);
			reloadMagPullBracketed.get () = false;
			qc::VR_PropFire_End (self, stuck, otherHand);
			return;
		}
	}
	if (qc::mpwpnPullFrame (xHand)) // (mpwpnhands: this hand on the magazine of a gun another player holds)
		return;
	if (reloadFreePullFrame (xHand)) // (sysweap2: this hand on the magazine of a gun lying about)
		return;
pull:
	// float gunHand = VRGetOtherHand(xHand);
	gunHand = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float grabbing = VR_HandGrabUtil_IsHandGrabbing(self, xHand);
	t5 = (float)((int)self->vrbits0 & (int)G->FL_CLIENT_);
	t9 = (!(!t5)) * (xHand != G->cVR_OffHand);
	grabbing = t9 + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
	// float rehold = VR_Hand_Kind(self, xHand) == VR_HOLD_MAGREHOLD;
	if (xHand == G->cVR_OffHand)
	{
		ternary_77509 = self->vr_hold_kind_off;
	}
	else
	{
		ternary_77509 = self->vr_hold_kind_main;
	}
	rehold = ternary_77509 == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	// VR_Hand_Unbusy(self, xHand, VR_HOLD_MAGREHOLD, "pull frame");
	qc::VR_Hand_Unbusy (G->self, xHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_, qstr::pull_frame);
	// if(!grabbing || !VR_Reload_MagIn(self, gunHand) ||
	t4 = !grabbing || !qc::VR_Reload_MagIn (G->self, gunHand);
	if (!QI (t4))
	{
		// (VRGetEntWeapon(self, gunHand) == WID_NAILPISTOL && !cvar_hget(cvarh_vr_nailpistol_mag_pull)))
		t10 = self->weapon2 * (gunHand == G->cVR_OffHand);
		t9 = ((self->weapon * (gunHand != G->cVR_OffHand)) + t10) == 29.0f;
		if (QI (t9))
		{
			t10 = !bi::clientpref (self, G->cvarh_vr_nailpistol_mag_pull);
		}
		t9 = t9 && t10;
	}
	if (t4 || t9)
	{
		// self.vr_mag_pull = self.vr_mag_pull - (self.vr_mag_pull & bit);
		t4 = self->vr_mag_pull - (float)((int)self->vr_mag_pull & (int)bit);
		self.set (&qfields::vr_mag_pull, t4);
		// return;
		return;
	}
	// float apart = vlen(VRGetEntHandPos(self, xHand) - VRGetEntHandPos(self, gunHand));
	v4 = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
	apart = qbi::vlen (v4 - ((self->handpos * float (gunHand != G->cVR_OffHand)) +
	                         (self->offhandpos * float (gunHand == G->cVR_OffHand))));
	// if(!(self.vr_mag_pull & bit))
	if (!QI ((float)((int)self->vr_mag_pull & (int)bit)))
	{
		// float on = VR_Reload_HasMagBox(self, gunHand)
		// ? VR_HAND_FIELD(self, xHand, mainhand_hotspot, offhand_hotspot) == QVR_HS_MAGAZINE
		t10 = qc::VR_Reload_HasMagBox (G->self, gunHand) != 0.0f;
		if (QI (t10))
		{
			if (xHand == G->TRUE_)
			{
				ternary_77512 = self->mainhand_hotspot;
			}
			else
			{
				ternary_77512 = self->offhand_hotspot;
			}
			ternary_77513 = QI (ternary_77512 == G->IID_HORN_OF_CONJURING_);
			// : VR_Reload_MagDist(self, gunHand, VRGetEntHandPos(self, xHand)) <= cvar_hget(cvarh_vr_reload_pull_reach);
		}
		else
		{
			t11 = qc::VR_Reload_MagDist (G->self,
			                             gunHand,
			                             (self->handpos * float (xHand != G->cVR_OffHand)) +
			                                 (self->offhandpos * float (xHand == G->cVR_OffHand)));
			ternary_77513 = QI (t11 <= qvr::reloadgeometry::pullReach (qbi::cvar_hget (G->cvarh_vr_reload_pull_reach)));
		}
		on = QF (ternary_77513);
		// if(((VR_HandGrabUtil_StartedHandGrabbing(self, xHand) && on) || rehold) && VR_Hand_Free(self, xHand, 0))
		t11 = qc::VR_HandGrabUtil_StartedHandGrabbing (G->self, xHand);
		// reloadhz: a grip closed on the magazine takes it even when the client already reports that hand steadying
		// this gun there (its magazine is a two-handed grip: weaponanygrip). sysweap's busy check (VR_Hand_Free, B Dual
		// 3) made it a race: at 72 Hz the grip's start reached the server before the steadying, at 250 Hz (the test
		// batch, a flat screen's fps, fast headsets) after it, and the hand got the gun's front hold. VR_HANDFREE_GUNGRIP
		// (8) only for that grip on the magazine; a rehold keeps the plain check.
		if (((t11 && on) || rehold) && qc::VR_Hand_Free (G->self, xHand, (t11 && on) ? G->FL_CLIENT_ : 0.0f))
		{
			// self.vr_mag_pull = self.vr_mag_pull | bit;
			self.set (&qfields::vr_mag_pull, (float)((int)self->vr_mag_pull | (int)bit));
			// if(xHand == cVR_MainHand)
			if (xHand == G->TRUE_)
			{
				// self.vr_mag_pull_apart1 = apart;
				self.set (&qfields::vr_mag_pull_apart1, apart);
				// else
				// self.vr_mag_pull_apart0 = apart;
			}
			else
			{
				self.set (&qfields::vr_mag_pull_apart0, apart);
				// VR_Reload_SnapRate(xHand, gunHand, TRUE);
			}
			qc::VR_Reload_SnapRate (self, xHand, gunHand, G->TRUE_);
			// VR_Reload_Haptic(self, xHand, 0.04, 140, 0.4);
			qc::VR_Reload_Haptic (G->self, xHand, 0.0399999991f, 140.0f, 0.400000006f);
			// rehold ? " (still gripping it as it seated)" : ""));
			if (rehold != 0.0f)
			{
				ternary_77514 = qstr::still_gripping_it_as_it_seated.id ();
			}
			else
			{
				ternary_77514 = qstr::empty.id ();
			}
			qc::VR_Reload_Log (
			    Str (Str (QI (bi::sprintf (qstr::hand_g_holds_the_magazine_of, xHand, gunHand, ternary_77514).bits ()))));
		}
		// return;
		return;
	}
	// if(!VRIsHandEmpty(self, xHand))
	t11 = qc::VRIsHandEmpty (G->self, xHand);
	if (!QI (t11))
	{
		// self.vr_mag_pull = self.vr_mag_pull - (self.vr_mag_pull & bit);
		t11 = self->vr_mag_pull - (float)((int)self->vr_mag_pull & (int)bit);
		self.set (&qfields::vr_mag_pull, t11);
		// return;
		return;
	}
	// vector rel = VRGetEntHandVel(self, xHand) - VRGetEntHandVel(self, gunHand);
	v13 = (self->handvel * float (xHand != G->cVR_OffHand)) + (self->offhandvel * float (xHand == G->cVR_OffHand));
	rel = v13 -
	      ((self->handvel * float (gunHand != G->cVR_OffHand)) + (self->offhandvel * float (gunHand == G->cVR_OffHand)));
	// vector out = VR_Reload_HasMagBox(self, gunHand)
	// ? normalize(-VR_Reload_MagBoxUp(self, gunHand))
	t13 = qc::VR_Reload_HasMagBox (G->self, gunHand) != 0.0f;
	if (QI (t13))
	{
		v13 = qbi::normalize (glm::vec3 (0.0f, 0.0f, 0.0f) - qc::VR_Reload_MagBoxUp (G->self, gunHand));
		ternary_77521 = v13;
		// : normalize(VRGetEntHandPos(self, xHand) - VR_HAND_FIELD(self, gunHand, loadportpos, offloadportpos));
	}
	else
	{
		v19 = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
		if (gunHand == G->TRUE_)
		{
			ternary_77524 = self->loadportpos;
		}
		else
		{
			ternary_77524 = self->offloadportpos;
		}
		ternary_77521 = qbi::normalize (v19 - ternary_77524);
	}
	out = ternary_77521;
	// float speed = rel * out;
	speed = qdot (rel, out);
	// float snap = VR_Reload_SnapRate(xHand, gunHand, FALSE);
	snap = qc::VR_Reload_SnapRate (self, xHand, gunHand, G->cVR_OffHand);
	// float further = apart - VR_HAND_FIELD(self, xHand, vr_mag_pull_apart1, vr_mag_pull_apart0);
	if (xHand == G->TRUE_)
	{
		ternary_77530 = self->vr_mag_pull_apart1;
	}
	else
	{
		ternary_77530 = self->vr_mag_pull_apart0;
	}
	further = apart - ternary_77530;
	// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
	t14 = qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 2.0f;
	if (QI (t14))
	{
		// speed, snap, further));
		bi::dprint (bi::sprintf (qstr::reload_holding_the_magazine_pulled_at, speed, snap, further));
	}
	// string why = "";
	why = qstr::empty.id ();
	// if(speed >= cvar_hget(cvarh_vr_reload_pull_speed))
	t14 = speed >= qbi::cvar_hget (G->cvarh_vr_reload_pull_speed);
	if (QI (t14))
	{
		// why = sprintf("pulled off at %.2f m/s", speed);
		why = bi::sprintf (qstr::pulled_off_at_2f_m_s, speed).id ();
		// else if(snap >= cvar_hget(cvarh_vr_reload_pull_snap))
	}
	else
	{
		t14 = snap >= qbi::cvar_hget (G->cvarh_vr_reload_pull_snap);
		if (QI (t14))
		{
			// why = sprintf("snapped off at %.0f deg/s", snap);
			why = bi::sprintf (qstr::snapped_off_at_0f_deg_s, snap).id ();
			// else if(further >= cvar_hget(cvarh_vr_reload_pull_apart))
		}
		else
		{
			t14 = further >= qbi::cvar_hget (G->cvarh_vr_reload_pull_apart);
			if (QI (t14))
			{
				// why = sprintf("the hands %.1f units further apart", further);
				why = bi::sprintf (qstr::the_hands_1f_units_further_apart, further).id ();
			}
			// if(why != "")
		}
	}
	if (QI (QCPP_SNE (why, qstr::empty)))
	{
		// self.vr_mag_pull = self.vr_mag_pull - (self.vr_mag_pull & bit);
		t14 = self->vr_mag_pull - (float)((int)self->vr_mag_pull & (int)bit);
		self.set (&qfields::vr_mag_pull, t14);
		// VR_Reload_Eject(self, gunHand, '0 0 0', xHand, why);
		qc::VR_Reload_Eject (G->self, gunHand, glm::vec3 (0.0f, 0.0f, 0.0f), xHand, Str (why));
	}
	// };
}

// vr_reload.qc:2001
void VR_Reload_SsgSetToggled (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgSetToggled);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// p.vr_ssg_toggled_main = time;
		p.set (&qfields::vr_ssg_toggled_main, G->time);
		// };
		return;
	}
	// p.vr_ssg_toggled = time;
	p.set (&qfields::vr_ssg_toggled, G->time);
	// };
}

// vr_reload.qc:2022
void VR_Reload_SsgBreak (Ent p, float xHand, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgBreak);
	float f, spent, live, kept, ternary, i, side, ternary_77516, t7, t11, t12;
	int r, ternary_77518;
	glm::vec3 at, ternary_77511, v15, v16;
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E (p)->weaponflags * (xHand != G->cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// float spent = VR_Reload_SsgSpentOf(f);
	spent = qc::VR_Reload_SsgSpentOf (f);
	// float live = VRGetEntWeaponClip(p, xHand);
	live = qc::VRGetEntWeaponClip (p, xHand);
	// float kept = vr_ssg_keep_live ? live : 0; // (VR_FlatReload_ProcOpen: kept in)
	if (G->vr_ssg_keep_live != 0.0f)
	{
		ternary = live;
	}
	else
	{
		ternary = 0.0f;
	}
	kept = ternary;
	// live = live - kept;
	live = live - kept;
	// VRSetEntWeaponFlags(p, xHand, (f - (f & QVR_WPNFLAG_SSG_SPENT)) | QVR_WPNFLAG_SSG_OPEN);
	qc::VRSetEntWeaponFlags (p,
	                         xHand,
	                         (float)((int)(f - (float)((int)f & (int)G->QVR_WPNFLAG_SSG_SPENT_)) | qvr::weaponflags::ssgOpen));
	// VRSetEntWeaponClip(p, xHand, kept);
	qc::VRSetEntWeaponClip (p, xHand, kept);
	// VR_Reload_AmmoChanged(p);
	qc::VR_Reload_AmmoChanged (p);
	// VR_Reload_SsgSetToggled(p, xHand);
	qc::VR_Reload_SsgSetToggled (p, xHand);
	// VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_ssg_open.wav", 1);
	qc::VR_Reload_Sound (p,
	                     (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	                     qstr::vr_reload_ssg_open_wav,
	                     1.0f);
	// VR_Reload_Haptic(p, xHand, 0.08, 60, 0.9);
	qc::VR_Reload_Haptic (p, xHand, 0.0799999982f, 60.0f, 0.899999976f);
	// if(spent + live > 0)
	if ((spent + live) > 0.0f)
	{
		// VR_Reload_Sound(p, CHAN_AUTO, "vr/reload_ssg_eject.wav", 0.9);
		qc::VR_Reload_Sound (p, G->cVR_OffHand, qstr::vr_reload_ssg_eject_wav, 0.899999976f);
		// VR_Reload_Haptic(p, xHand, 0.05, 140, 0.6);
		qc::VR_Reload_Haptic (p, xHand, 0.0500000007f, 140.0f, 0.600000024f);
	}
	// if(spent > 0)
	if (spent > 0.0f)
	{
		// entity oself = self;
		// self = p;
		const SelfScope selfScope (p);
		// if(vr_ssg_eject_after_open)
		if (G->vr_ssg_eject_after_open != 0.0f)
		{
			// ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, spent, max(0, cvar_hget(cvarh_vr_flat_ssg_eject_delay)),
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flat_ssg_eject_delay);
			F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
			// QVR_EJECT_AFTER_OPEN);
			bi::ejectcasings (xHand, G->cVR_OffHand, spent, F (OFS_RETURN), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else
			// ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, spent, 0.08, 0);
		}
		else
		{
			bi::ejectcasings (xHand, G->cVR_OffHand, spent, 0.0799999982f, 0.0f);
			// self = oself;
		}
	}
	// vector at = VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary_77511 = E (p)->loadportpos;
	}
	else
	{
		ternary_77511 = E (p)->offloadportpos;
	}
	at = ternary_77511;
	// if(vlen(at - VRGetEntHandPos(p, xHand)) > 64)
	t7 = qbi::vlen (at - ((E (p)->handpos * float (xHand != G->cVR_OffHand)) +
	                      (E (p)->offhandpos * float (xHand == G->cVR_OffHand)))) > 64.0f;
	if (QI (t7))
	{
		// at = VRGetEntHandPos(p, xHand); // (no port reported: a bot's, a test's)
		at = (E (p)->handpos * float (xHand != G->cVR_OffHand)) + (E (p)->offhandpos * float (xHand == G->cVR_OffHand));
	}
	// makevectors(VRGetEntHandRot(p, xHand));
	bi::makevectors (
	    (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand)));
	// for(float i = 0; i < live; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < live))
			break;
		// float side = i ? -1 : 1;
		if (i != 0.0f)
		{
			ternary_77516 = -1.0f;
		}
		else
		{
			ternary_77516 = 1.0f;
		}
		side = ternary_77516;
		// entity r = VR_Reload_MakeRound(0, AID_SHELLS, 1, at + v_right * side * 1.2, VRGetEntHandRot(p, xHand));
		r = qc::VR_Reload_MakeRound (0.0f,
		                             G->TRUE_,
		                             1.0f,
		                             at + ((G->v_right * side) * 1.20000005f),
		                             (E (p)->handrot * float (xHand != G->cVR_OffHand)) +
		                                 (E (p)->offhandrot * float (xHand == G->cVR_OffHand)))
		        .ofs ();
		// VR_Reload_MarkFresh(r, p); // (not back in by contact until it has left the breech)
		qc::VR_Reload_MarkFresh (Ent (r), p);
		// r.velocity = VRGetEntHandVel(p, xHand) * VRMetersToUnits() - v_forward * 70 + v_up * 90 + v_right * side * 25;
		v16 = (E (p)->handvel * float (xHand != G->cVR_OffHand)) + (E (p)->offhandvel * float (xHand == G->cVR_OffHand));
		v15 = (v16 * qc::VRMetersToUnits ()) + qc::VR_Reload_CarrierVel (p.ofs ()); // (+ the motion he carries)
		v15 = v15 - (G->v_forward * 70.0f);
		v15 = v15 + (G->v_up * 90.0f);
		Ent (r).set (&qfields::velocity, v15 + ((G->v_right * side) * 25.0f));
		// r.avelocity = '0 1 0' * (crandom() * 400) + '1 0 0' * (crandom() * 300);
		t11 = qc::crandom () * 400.0f;
		v15 = glm::vec3 (0.0f, 1.0f, 0.0f) * t11;
		t11 = qc::crandom () * 300.0f;
		v15 = v15 + (glm::vec3 (1.0f, 0.0f, 0.0f) * t11);
		Ent (r).set (&qfields::avelocity, v15);
		// r.flags = r.flags - (r.flags & FL_ONGROUND);
		t11 = E (r)->flags - (float)((int)E (r)->flags & (int)G->FL_ONGROUND_);
		Ent (r).set (&qfields::flags, t11);
		// }
		i = i + 1.0f;
	}
	// VR_Anim_Event(p, "break_open", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event (p, qstr::break_open, xHand, xHow);
	// spent, live, (p.vr_ssg_fired && time - p.vr_ssg_fired < 5) ? sprintf(", %.2f s after its last shot",
	t11 = E (p)->vr_ssg_fired;
	t12 = t11 != 0.0f;
	if (QI (t12))
	{
		t12 = (G->time - E (p)->vr_ssg_fired) < 5.0f;
	}
	if (t11 && t12)
	{
		// time - p.vr_ssg_fired) : ""));
		t11 = bi::sprintf (qstr::n2f_s_after_its_last_shot, G->time - E (p)->vr_ssg_fired).bits ();
		ternary_77518 = QI (t11);
	}
	else
	{
		ternary_77518 = qstr::empty.id ();
	}
	qc::VR_Reload_Log (Str (
	    Str (QI (bi::sprintf (qstr::the_super_shotgun_hand_g_broken, xHand, xHow, spent, live, ternary_77518).bits ()))));
	// };
}

// vr_reload.qc:2078
void VR_Reload_SsgClose (Ent p, float xHand, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgClose);
	float f, t10, t11;
	int heldRound;
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E (p)->weaponflags * (xHand != G->cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// VRSetEntWeaponFlags(p, xHand, f - (f & QVR_WPNFLAG_SSG_OPEN));
	qc::VRSetEntWeaponFlags (p, xHand, f - (float)((int)f & qvr::weaponflags::ssgOpen));
	// VR_Reload_SsgSetToggled(p, xHand);
	qc::VR_Reload_SsgSetToggled (p, xHand);
	// VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_ssg_close.wav", 1);
	qc::VR_Reload_Sound (p,
	                     (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	                     qstr::vr_reload_ssg_close_wav,
	                     1.0f);
	// VR_Reload_Haptic(p, xHand, 0.1, 55, 1);
	qc::VR_Reload_Haptic (p, xHand, 0.100000001f, 55.0f, 1.0f);
	// entity heldRound = VR_Carry_Held(p, VRGetOtherHand(xHand));
	heldRound = qc::VR_Carry_Held (p, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand)).ofs ();
	// if(VRIsHandEmpty(p, VRGetOtherHand(xHand)) || (heldRound != world && VR_Reload_IsRound(heldRound)))
	t10 = qc::VRIsHandEmpty (p, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	t11 = t10 != 0.0f;
	if (!QI (t11))
	{
		t11 = heldRound != G->world.ofs () && qc::VR_Reload_IsRound (Ent (heldRound));
	}
	if (t10 || t11)
	{
		// VR_Reload_Haptic(p, VRGetOtherHand(xHand), 0.06, 80, 0.6);
		qc::VR_Reload_Haptic (p,
		                      (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand),
		                      0.0599999987f,
		                      80.0f,
		                      0.600000024f);
	}
	// VR_Anim_Event(p, "close", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event (p, qstr::close, xHand, xHow);
	// xHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (p, xHand);
	qc::VR_Reload_Log (
	    Str (Str (QI (bi::sprintf (qstr::the_super_shotgun_hand_g_closed, xHand, xHow, F (OFS_RETURN)).bits ()))));
	// };
}

// vr_reload.qc:2109
float VR_Reload_SsgHit (Ent self, float xGunHand, float xSide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgHit);
	float t4 = F (77579); // (read before written on a path: the VM's slot)
	float t5 = F (77592); // (read before written on a path: the VM's slot)
	float other, ternary, a, len, d, side, round, t, k, reach, speed, along, off, need, ternary_77561, most,
	    ternary_77563, t2, t6, t11, t13, t15, t16;
	int held, ternary_77564, ternary_77565;
	glm::vec3 b, ternary_77506, m, ternary_77512, up, dir, p0, p1, q, ternary_77538, om, ternary_77544, rel, want,
	    ternary_77554, v6, v13, v16, v19, v27;
	// float other = VRGetOtherHand(xGunHand);
	other = (G->cVR_OffHand * (xGunHand != G->cVR_OffHand)) + (xGunHand == G->cVR_OffHand);
	// if(VR_Hand_Kind(self, other) == VR_HOLD_SSGGRIP)
	if (other == G->cVR_OffHand)
	{
		ternary = self->vr_hold_kind_off;
	}
	else
	{
		ternary = self->vr_hold_kind_main;
	}
	if (ternary == G->FL_CLIENT_)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(time < self.vr_ssg_loaded + cvar_hget(cvarh_vr_reload_ssg_hit_after_load))
	t2 = self->vr_ssg_loaded;
	t2 = t2 + qbi::cvar_hget (G->cvarh_vr_reload_ssg_hit_after_load);
	if (G->time < t2)
	{
		// return FALSE; // (the hand that just loaded it, drawing back: as long as the slide-in, vr_reload_insert_time)
		return 0.0f;
	}
	// vector b = VR_HAND_FIELD(self, xGunHand, loadportpos, offloadportpos);
	if (xGunHand == G->TRUE_)
	{
		ternary_77506 = self->loadportpos;
	}
	else
	{
		ternary_77506 = self->offloadportpos;
	}
	b = ternary_77506;
	// vector m = VR_HAND_FIELD(self, xGunHand, muzzlepos, offmuzzlepos);
	if (xGunHand == G->TRUE_)
	{
		ternary_77512 = self->muzzlepos;
	}
	else
	{
		ternary_77512 = self->offmuzzlepos;
	}
	m = ternary_77512;
	// if(vlen(b - VRGetEntHandPos(self, xGunHand)) > 64 || vlen(m - b) < 1)
	if (qbi::vlen (b - ((self->handpos * float (xGunHand != G->cVR_OffHand)) +
	                    (self->offhandpos * float (xGunHand == G->cVR_OffHand)))) > 64.0f ||
	    qbi::vlen (m - b) < 1.0f)
	{
		// return FALSE; // (no port or muzzle reported: a bot's, a test's)
		return 0.0f;
	}
	// makevectors(VRGetEntHandRot(self, xGunHand));
	bi::makevectors (
	    (self->handrot * float (xGunHand != G->cVR_OffHand)) + (self->offhandrot * float (xGunHand == G->cVR_OffHand)));
	// vector up = v_up;
	up = G->v_up;
	// vector dir = normalize(m - b);
	dir = qbi::normalize (m - b);
	// if(xSide > 0)
	if (xSide > 0.0f)
	{
		// float a = cvar_hget(cvarh_vr_reload_ssg_open_angle) / 57.2958;
		a = qvr::reloadgeometry::openAngle (qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle)) / 57.2957993f;
		// dir = normalize(v_forward * cos(a) - v_up * sin(a));
		v6 = G->v_forward * qbi::cos (a);
		dir = qbi::normalize (v6 - (G->v_up * qbi::sin (a)));
	}
	// float len = vlen(m - b);
	len = qbi::vlen (m - b);
	// vector p0 = b + dir * (len * 0.6);
	p0 = b + (dir * (len * 0.600000024f));
	// vector p1 = b + dir * len;
	p1 = b + (dir * len);
	// float d = 100000;
	d = 100000.0f;
	// float side = 0; // (where the nearest was: above the barrels (> 0) or under them, by the gun's up)
	side = 0.0f;
	// entity held = VR_Carry_Held(self, other);
	held = qc::VR_Carry_Held (self, other).ofs ();
	// float round = held != world && VR_Reload_IsRound(held);
	round = held != G->world.ofs () && qc::VR_Reload_IsRound (Ent (held));
	// if(round && xSide > 0 &&
	t4 = round && (xSide > 0.0f);
	if (QI (t4))
	{
		// vlen(VR_Reload_RoundRef(held) - b) <= VR_Reload_PortRadius(WID_SUPER_SHOTGUN) + VR_Reload_MagRadius(held.vr_ammo_wid))
		t5 = qbi::vlen (qc::VR_Reload_RoundRef (Ent (held)) - b);
		t6 = qc::VR_Reload_PortRadius (5.0f);
		t6 = t6 + qc::VR_Reload_MagRadius (E (held)->vr_ammo_wid);
		t5 = t5 <= t6;
	}
	if (t4 && t5)
	{
		// return FALSE; // (open, a shell or a pair in its chambers' reach: it loads, not a hit)
		return 0.0f;
	}
	// vector q = '0 0 0';
	q = glm::vec3 (0.0f, 0.0f, 0.0f);
	// for(k = 0; k < 5; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 5.0f))
			break;
		// if(k == 0)
		if (k == 0.0f)
		{
			// q = (held != world && !round) ? shapenearest(held, p0, p1) : VRGetEntHandPos(self, other); // (a round: the fist's)
			if ((held != G->world.ofs ()) && (!round))
			{
				v6 = bi::shapenearest (Ent (held), p0, p1);
				ternary_77538 = v6;
			}
			else
			{
				ternary_77538 = (self->handpos * float (other != G->cVR_OffHand)) +
				                (self->offhandpos * float (other == G->cVR_OffHand));
			}
			q = ternary_77538;
			// else if(VRGetEntWeapon(self, other) != WID_FIST)
		}
		else
		{
			if (!(((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) != 0.0f))
				break;
			// vector om = VR_HAND_FIELD(self, other, muzzlepos, offmuzzlepos);
			if (other == G->TRUE_)
			{
				ternary_77544 = self->muzzlepos;
			}
			else
			{
				ternary_77544 = self->offmuzzlepos;
			}
			om = ternary_77544;
			// q = VRGetEntHandPos(self, other) + (om - VRGetEntHandPos(self, other)) * (k / 4);
			v13 = (self->handpos * float (other != G->cVR_OffHand)) + (self->offhandpos * float (other == G->cVR_OffHand));
			v16 = om - ((self->handpos * float (other != G->cVR_OffHand)) +
			            (self->offhandpos * float (other == G->cVR_OffHand)));
			q = v13 + (v16 * (k / 4.0f));
			// else
			// t = max(0, min(1, ((q - p0) * (p1 - p0)) / max(0.001, (p1 - p0) * (p1 - p0))));
		}
		t11 = qdot (q - p0, p1 - p0);
		t11 = t11 / qbi::max_ (0.00100000005f, qdot (p1 - p0, p1 - p0));
		t = qbi::max_ (0.0f, qbi::min_ (1.0f, t11));
		// if(vlen(p0 + (p1 - p0) * t - q) < d)
		t11 = qbi::vlen ((p0 + ((p1 - p0) * t)) - q) < d;
		if (QI (t11))
		{
			// d = vlen(p0 + (p1 - p0) * t - q);
			d = qbi::vlen ((p0 + ((p1 - p0) * t)) - q);
			// side = (q - (VRGetEntHandVel(self, other) - VRGetEntHandVel(self, xGunHand)) * (VRMetersToUnits() * 0.05) -
			v19 = (self->handvel * float (other != G->cVR_OffHand)) + (self->offhandvel * float (other == G->cVR_OffHand));
			v19 = v19 - ((self->handvel * float (xGunHand != G->cVR_OffHand)) +
			             (self->offhandvel * float (xGunHand == G->cVR_OffHand)));
			t13 = qc::VRMetersToUnits () * 0.0500000007f;
			// (p0 + (p1 - p0) * t)) * up;
			side = qdot ((q - (v19 * t13)) - (p0 + ((p1 - p0) * t)), up);
		}
		// }
		k = k + 1.0f;
	}
	// float reach = cvar_hget(cvarh_vr_reload_ssg_hit_reach);
	reach = qbi::cvar_hget (G->cvarh_vr_reload_ssg_hit_reach);
	// if(d > reach)
	if (d > reach)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector rel = VRGetEntHandVel(self, other) - VRGetEntHandVel(self, xGunHand);
	v27 = (self->handvel * float (other != G->cVR_OffHand)) + (self->offhandvel * float (other == G->cVR_OffHand));
	rel = v27 - ((self->handvel * float (xGunHand != G->cVR_OffHand)) +
	             (self->offhandvel * float (xGunHand == G->cVR_OffHand)));
	// vector want = xSide < 0 ? -up : up;
	if (xSide < 0.0f)
	{
		ternary_77554 = glm::vec3 (0.0f, 0.0f, 0.0f) - up;
	}
	else
	{
		ternary_77554 = up;
	}
	want = ternary_77554;
	// float speed = vlen(rel);
	speed = qbi::vlen (rel);
	// float along = rel * want;
	along = qdot (rel, want);
	// float off = atan2(vlen(rel - want * along), along) * 57.2958;
	off = bi::atan2 (qbi::vlen (rel - (want * along)), along) * 57.2957993f;
	// float need = cvar_hget(xSide < 0 ? cvarh_vr_reload_ssg_hit_open_speed : cvarh_vr_reload_ssg_hit_close_speed);
	if (xSide < 0.0f)
	{
		ternary_77561 = G->cvarh_vr_reload_ssg_hit_open_speed;
	}
	else
	{
		ternary_77561 = G->cvarh_vr_reload_ssg_hit_close_speed;
	}
	need = qbi::cvar_hget (ternary_77561);
	// float most = cvar_hget(xSide < 0 ? cvarh_vr_reload_ssg_hit_open_angle : cvarh_vr_reload_ssg_hit_close_angle);
	if (xSide < 0.0f)
	{
		ternary_77563 = G->cvarh_vr_reload_ssg_hit_open_angle;
	}
	else
	{
		ternary_77563 = G->cvarh_vr_reload_ssg_hit_close_angle;
	}
	most = qbi::cvar_hget (ternary_77563);
	// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
	t15 = qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 2.0f;
	if (QI (t15))
	{
		// speed, off, xSide < 0 ? "down" : "up", d));
		if (xSide < 0.0f)
		{
			ternary_77564 = qstr::down.id ();
		}
		else
		{
			ternary_77564 = qstr::up.id ();
		}
		bi::dprint (bi::sprintf (qstr::reload_a_hit_on_the_super, speed, off, ternary_77564, d));
	}
	// if(speed < need || off > most || side * xSide > 0)
	t16 = off > most;
	if (((speed < need) || t16) || (side * xSide) > 0.0f)
	{
		// return FALSE; // (too slow, from the side, or from the other side: going away)
		return 0.0f;
	}
	// vr_ssg_hitdesc = sprintf("a hit from %s at %.2f m/s (%.0f deg off)", xSide < 0 ? "above" : "below", speed, off);
	if (xSide < 0.0f)
	{
		ternary_77565 = qstr::above.id ();
	}
	else
	{
		ternary_77565 = qstr::below.id ();
	}
	G->vr_ssg_hitdesc = game::Str (bi::sprintf (qstr::a_hit_from_s_at_2f, ternary_77565, speed, off).id ());
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:2206
void VR_Reload_SsgFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgFrame);
	const Ent self = game::self ();
	float t14 = F (77532); // (read before written on a path: the VM's slot)
	float t15 = F (77533); // (read before written on a path: the VM's slot)
	float bit, ternary, other, holding, flick, pry, sec, ternary_77507, flickEdge, pryEdge, secEdge, ternary_77511,
	    ternary_77512, ternary_77513, f, toggled, ternary_77516, flicks, t2, t8, t9, t11, t19, t20;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float holding = VRIsHandEmpty(self, other) && VR_HandGrabUtil_IsHandGrabbing(self, other);
	t2 = qc::VRIsHandEmpty (G->self, other);
	if (t2 != 0.0f)
	{
		t14 = (!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (other == G->cVR_OffHand);
		t15 = ((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (other != G->cVR_OffHand)) + t14;
	}
	holding = t2 && t15;
	// float flick = VR_HandGrabUtil_IsHandReloadFlicking(self, xHand);
	t11 = !(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	flick = ((!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))) * (xHand != G->cVR_OffHand)) +
	        (t11 * (xHand == G->cVR_OffHand));
	// float pry = holding && VR_HandGrabUtil_IsHandReloadFlicking(self, other);
	if (holding != 0.0f)
	{
		t11 = !(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		t14 = ((!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))) * (other != G->cVR_OffHand)) +
		      (t11 * (other == G->cVR_OffHand));
	}
	pry = holding && t14;
	// float sec = VRHasBit(self.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_SECONDARY : QVR_VRBITS0_OFFHAND_SECONDARY);
	if (xHand == G->TRUE_)
	{
		ternary_77507 = G->QVR_VRBITS0_MAINHAND_SECONDARY_;
	}
	else
	{
		ternary_77507 = G->QVR_VRBITS0_OFFHAND_SECONDARY_;
	}
	sec = !(!(float)((int)self->vrbits0 & (int)ternary_77507));
	// float flickEdge = flick && !(self.vr_ssg_flick & bit);
	t2 = flick != 0.0f;
	if (QI (t2))
	{
		t2 = !(float)((int)self->vr_ssg_flick & (int)bit);
	}
	flickEdge = flick && t2;
	// float pryEdge = pry && !(self.vr_ssg_pry & bit);
	t2 = pry != 0.0f;
	if (QI (t2))
	{
		t2 = !(float)((int)self->vr_ssg_pry & (int)bit);
	}
	pryEdge = pry && t2;
	// float secEdge = sec && !(self.vr_ssg_sec & bit);
	t2 = sec != 0.0f;
	if (QI (t2))
	{
		t2 = !(float)((int)self->vr_ssg_sec & (int)bit);
	}
	secEdge = sec && t2;
	// self.vr_ssg_flick = (self.vr_ssg_flick - (self.vr_ssg_flick & bit)) | (flick ? bit : 0);
	t2 = self->vr_ssg_flick - (float)((int)self->vr_ssg_flick & (int)bit);
	if (flick != 0.0f)
	{
		ternary_77511 = bit;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	self.set (&qfields::vr_ssg_flick, (float)((int)t2 | (int)ternary_77511));
	// self.vr_ssg_pry = (self.vr_ssg_pry - (self.vr_ssg_pry & bit)) | (pry ? bit : 0);
	t2 = self->vr_ssg_pry - (float)((int)self->vr_ssg_pry & (int)bit);
	if (pry != 0.0f)
	{
		ternary_77512 = bit;
	}
	else
	{
		ternary_77512 = 0.0f;
	}
	self.set (&qfields::vr_ssg_pry, (float)((int)t2 | (int)ternary_77512));
	// self.vr_ssg_sec = (self.vr_ssg_sec - (self.vr_ssg_sec & bit)) | (sec ? bit : 0);
	t2 = self->vr_ssg_sec - (float)((int)self->vr_ssg_sec & (int)bit);
	if (sec != 0.0f)
	{
		ternary_77513 = bit;
	}
	else
	{
		ternary_77513 = 0.0f;
	}
	self.set (&qfields::vr_ssg_sec, (float)((int)t2 | (int)ternary_77513));
	// float f = VRGetEntWeaponFlags(self, xHand);
	t9 = self->weaponflags2 * (xHand == G->cVR_OffHand);
	f = (self->weaponflags * (xHand != G->cVR_OffHand)) + t9;
	// if(!VR_Reload_SsgBreaks(self, xHand) || self.health <= 0 || !self.ishuman || (f & QVR_WPNFLAG_FOREGRIP_CARRIED))
	t8 = !qc::VR_Reload_SsgBreaks (G->self, xHand);
	if (!QI (t8))
	{
		t9 = self->health <= 0.0f;
	}
	t8 = (t8 || t9) || !self->ishuman;
	if (t8 || (float)((int)f & (int)G->VR_ATT_DAGGER_))
	{
		// VR_Hand_Unbusy(self, other, VR_HOLD_SSGGRIP, "ssg");
		qc::VR_Hand_Unbusy (G->self, other, G->FL_CLIENT_, qstr::ssg);
		// return;
		return;
	}
	// if(holding && VRGet2HAiming(self))
	if (holding != 0.0f)
	{
		t11 = !(!(float)((int)self->vrbits0 & twoHandAiming));
	}
	if (holding && t11)
	{
		// VR_Hand_Busy(self, other, VR_HOLD_SSGGRIP, world, "ssg");
		qc::VR_Hand_Busy (G->self, other, G->FL_CLIENT_, G->world, qstr::ssg);
		// else if(!holding)
	}
	else if (!QI (holding))
	{
		// VR_Hand_Unbusy(self, other, VR_HOLD_SSGGRIP, "ssg");
		qc::VR_Hand_Unbusy (G->self, other, G->FL_CLIENT_, qstr::ssg);
	}
	// float toggled = VR_HAND_FIELD(self, xHand, vr_ssg_toggled_main, vr_ssg_toggled);
	if (xHand == G->TRUE_)
	{
		ternary_77516 = self->vr_ssg_toggled_main;
	}
	else
	{
		ternary_77516 = self->vr_ssg_toggled;
	}
	toggled = ternary_77516;
	// if(time < toggled + 0.35)
	if (G->time < (toggled + 0.349999994f))
	{
		// return;
		return;
	}
	// float flicks = VRIsWeaponReloadFlickingEnabledFor(self, xHand);
	flicks = qc::VRIsWeaponReloadFlickingEnabledFor (self, G->self, xHand);
	// if(!(f & QVR_WPNFLAG_SSG_OPEN))
	if (!QI ((float)((int)f & qvr::weaponflags::ssgOpen)))
	{
		// if(VRGetWeaponFrame(xHand) != 0)
		if (((self->weaponframe * (xHand != G->cVR_OffHand)) + (self->weaponframe2 * (xHand == G->cVR_OffHand))) != 0.0f)
		{
			// if(flickEdge || pryEdge || secEdge)
			if ((flickEdge || pryEdge) || secEdge)
			{
				// VRGetWeaponFrame(xHand)));
				qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::the_super_shotgun_hand_g_is,
				                                              xHand,
				                                              (self->weaponframe * (xHand != G->cVR_OffHand)) +
				                                                  (self->weaponframe2 * (xHand == G->cVR_OffHand)))
				                                     .bits ()))));
			}
			// return;
			return;
		}
		// if(flickEdge && flicks && cvar_hget(cvarh_vr_reload_ssg_open_flick))
		if ((flickEdge && flicks) && bi::clientpref (self, G->cvarh_vr_reload_ssg_open_flick))
		{
			// VR_Reload_SsgBreak(self, xHand, "a flick");
			qc::VR_Reload_SsgBreak (G->self, xHand, qstr::a_flick);
			// return;
			return;
		}
		// else if(pryEdge && cvar_hget(cvarh_vr_reload_ssg_pry))
		if (pryEdge != 0.0f)
		{
			F (OFS_RETURN) = bi::clientpref (self, G->cvarh_vr_reload_ssg_pry);
		}
		if (pryEdge && F (OFS_RETURN))
		{
			// VR_Reload_SsgBreak(self, xHand, "the pry");
			qc::VR_Reload_SsgBreak (G->self, xHand, qstr::the_pry);
			// return;
			return;
		}
		// else if(secEdge && cvar_hget(cvarh_vr_reload_ssg_open_button))
		if (secEdge != 0.0f)
		{
			F (OFS_RETURN) = bi::clientpref (self, G->cvarh_vr_reload_ssg_open_button);
		}
		if (secEdge && F (OFS_RETURN))
		{
			// VR_Reload_SsgBreak(self, xHand, "the button");
			qc::VR_Reload_SsgBreak (G->self, xHand, qstr::the_button);
			// return;
			return;
		}
		// else if(cvar_hget(cvarh_vr_reload_ssg_open_hit) && VR_Reload_SsgHit(xHand, -1))
		t19 = bi::clientpref (self, G->cvarh_vr_reload_ssg_open_hit);
		if (t19 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Reload_SsgHit (self, xHand, -1.0f);
		}
		if (t19 && F (OFS_RETURN))
		{
			// VR_Reload_SsgBreak(self, xHand, vr_ssg_hitdesc);
			qc::VR_Reload_SsgBreak (G->self, xHand, G->vr_ssg_hitdesc);
		}
		// return;
		return;
	}
	// if(flickEdge && flicks && cvar_hget(cvarh_vr_reload_ssg_close_flick))
	if ((flickEdge && flicks) && bi::clientpref (self, G->cvarh_vr_reload_ssg_close_flick))
	{
		// VR_Reload_SsgClose(self, xHand, "a flick");
		qc::VR_Reload_SsgClose (G->self, xHand, qstr::a_flick);
		// };
		return;
	}
	// else if(pryEdge && cvar_hget(cvarh_vr_reload_ssg_close_pry))
	if (pryEdge != 0.0f)
	{
		F (OFS_RETURN) = bi::clientpref (self, G->cvarh_vr_reload_ssg_close_pry);
	}
	if (pryEdge && F (OFS_RETURN))
	{
		// VR_Reload_SsgClose(self, xHand, "the barrels lifted");
		qc::VR_Reload_SsgClose (G->self, xHand, qstr::the_barrels_lifted);
		// };
		return;
	}
	// else if(secEdge && cvar_hget(cvarh_vr_reload_ssg_close_button))
	if (secEdge != 0.0f)
	{
		F (OFS_RETURN) = bi::clientpref (self, G->cvarh_vr_reload_ssg_close_button);
	}
	if (secEdge && F (OFS_RETURN))
	{
		// VR_Reload_SsgClose(self, xHand, "the button");
		qc::VR_Reload_SsgClose (G->self, xHand, qstr::the_button);
		// };
		return;
	}
	// else if(cvar_hget(cvarh_vr_reload_ssg_close_hit) && VR_Reload_SsgHit(xHand, 1))
	t19 = bi::clientpref (self, G->cvarh_vr_reload_ssg_close_hit);
	if (t19 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Reload_SsgHit (self, xHand, 1.0f);
	}
	if (t19 && F (OFS_RETURN))
	{
		// VR_Reload_SsgClose(self, xHand, vr_ssg_hitdesc);
		qc::VR_Reload_SsgClose (G->self, xHand, G->vr_ssg_hitdesc);
		// };
		return;
	}
	// else if(cvar_hget(cvarh_vr_reload_ssg_close_auto) && VRGetEntWeaponClip(self, xHand) >= 2 &&
	t19 = bi::clientpref (self, G->cvarh_vr_reload_ssg_close_auto);
	t20 = t19 != 0.0f;
	if (QI (t20))
	{
		t20 = qc::VRGetEntWeaponClip (G->self, xHand) >= 2.0f;
	}
	t19 = t19 && t20;
	if (QI (t19))
	{
		// time >= toggled + 0.3)
		t20 = G->time >= (toggled + 0.300000012f);
	}
	if (t19 && t20)
	{
		// VR_Reload_SsgClose(self, xHand, "itself (both loaded)");
		qc::VR_Reload_SsgClose (G->self, xHand, qstr::itself_both_loaded);
	}
	// };
}

// vr_reload.qc:2306
float VR_Reload_GrabCandidate (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_GrabCandidate);
	const Ent self = game::self ();
	float t1 = F (80152); // (read before written on a path: the VM's slot)
	float bit, ternary, aid, ternary_77503, t0;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// if(!VR_Reload_AtPouch(self, xHand) || self.health <= 0 || !self.ishuman || (!deathmatch && time < self.vr_readytime))
	t0 = !qc::VR_Reload_AtPouch (G->self, xHand);
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	if ((t0 || t1) || (!G->deathmatch && G->time < self->vr_readytime))
	{
		// return FALSE;
		return 0.0f;
	}
	// float aid = VR_Reload_Immersive() ? VR_Reload_PouchKind(xHand) : -1;
	t0 = qc::VR_Reload_Immersive () != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VR_Reload_PouchKind (xHand);
		ternary_77503 = t0;
	}
	else
	{
		ternary_77503 = -1.0f;
	}
	aid = ternary_77503;
	// return VR_HandGrenade_PouchHandEmpty(self, xHand) && aid >= 0 && VR_HandGrabUtil_StartedHandGrabbing(self, xHand) &&
	// (pouchtrigger: the grip's press or the trigger's, vr_pouch_grab_button: VR_PouchTrig_Started)
	t0 = qc::VR_HandGrenade_PouchHandEmpty (G->self, xHand);
	t1 = aid >= 0.0f;
	t0 = (t0 && t1) && qc::VR_PouchTrig_Started (G->self, xHand);
	if (QI (t0))
	{
		// !(self.vr_reload_tried & bit);
		t1 = !(float)((int)self->vr_reload_tried & (int)bit);
	}
	return t0 && t1;
}

// vr_reload.qc:2327
void VR_Reload_SsgFrameWhere (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgFrameWhere);
	const Ent self = game::self ();
	float t1 = F (80152); // (read before written on a path: the VM's slot)
	float off, open, ternary_77521, t0;
	int prop;
	glm::vec3 pos, ternary, axis, ternary_77511, face, ternary_77517;
	// entity prop = VR_PropFire_Held(self, xHand);
	prop = qc::VR_PropFire_Held (G->self, xHand).ofs ();
	// if(prop == world)
	if (prop == G->world.ofs ())
	{
		// VR_Reload_SsgFrame(xHand);
		qc::VR_Reload_SsgFrame (xHand);
		// return;
		return;
	}
	// float off = xHand == cVR_OffHand;
	off = xHand == G->cVR_OffHand;
	// vector pos = off ? self.offloadportpos : self.loadportpos;
	if (off != 0.0f)
	{
		ternary = self->offloadportpos;
	}
	else
	{
		ternary = self->loadportpos;
	}
	pos = ternary;
	// vector axis = off ? self.offloadportaxis : self.loadportaxis;
	if (off != 0.0f)
	{
		ternary_77511 = self->offloadportaxis;
	}
	else
	{
		ternary_77511 = self->loadportaxis;
	}
	axis = ternary_77511;
	// vector face = off ? self.offloadportface : self.loadportface;
	if (off != 0.0f)
	{
		ternary_77517 = self->offloadportface;
	}
	else
	{
		ternary_77517 = self->loadportface;
	}
	face = ternary_77517;
	// float open = prop.weapon == WID_SUPER_SHOTGUN && (prop.weaponflags & QVR_WPNFLAG_SSG_OPEN);
	t0 = E (prop)->weapon == 5.0f;
	if (QI (t0))
	{
		t1 = (float)((int)E (prop)->weaponflags & qvr::weaponflags::ssgOpen);
	}
	open = t0 && t1;
	// VR_PropFire_Begin(prop, xHand);
	qc::VR_PropFire_Begin (self, Ent (prop), xHand);
	// if(loadportof(prop, open ? cvar_hget(cvarh_vr_reload_ssg_open_angle) : 0))
	if (open != 0.0f)
	{
		t0 = qvr::reloadgeometry::openAngle (qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle));
		ternary_77521 = t0;
	}
	else
	{
		ternary_77521 = 0.0f;
	}
	t0 = bi::loadportof (Ent (prop), ternary_77521) != 0.0f;
	if (QI (t0))
	{
		// if(off)
		if (off != 0.0f)
		{
			// self.offloadportpos = prop.loadportpos;
			self.set (&qfields::offloadportpos, E (prop)->loadportpos);
			// self.offloadportaxis = prop.loadportaxis;
			self.set (&qfields::offloadportaxis, E (prop)->loadportaxis);
			// self.offloadportface = prop.loadportface;
			self.set (&qfields::offloadportface, E (prop)->loadportface);
			// else
			// self.loadportpos = prop.loadportpos;
		}
		else
		{
			self.set (&qfields::loadportpos, E (prop)->loadportpos);
			// self.loadportaxis = prop.loadportaxis;
			self.set (&qfields::loadportaxis, E (prop)->loadportaxis);
			// self.loadportface = prop.loadportface;
			self.set (&qfields::loadportface, E (prop)->loadportface);
			// VR_Reload_SsgFrame(xHand);
		}
	}
	qc::VR_Reload_SsgFrame (xHand);
	// if(off)
	if (off != 0.0f)
	{
		// self.offloadportpos = pos;
		self.set (&qfields::offloadportpos, pos);
		// self.offloadportaxis = axis;
		self.set (&qfields::offloadportaxis, axis);
		// self.offloadportface = face;
		self.set (&qfields::offloadportface, face);
		// else
		// self.loadportpos = pos;
	}
	else
	{
		self.set (&qfields::loadportpos, pos);
		// self.loadportaxis = axis;
		self.set (&qfields::loadportaxis, axis);
		// self.loadportface = face;
		self.set (&qfields::loadportface, face);
		// VR_PropFire_End(prop, xHand);
	}
	qc::VR_PropFire_End (self, Ent (prop), xHand);
	// };
}

// vr_reload.qc:2372
void VR_Reload_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_HandFrame);
	const Ent self = game::self ();
	float bit, ternary, at, was, emptyHand, aid, ternary_77506, t0, t1;
	int held;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// float at = VR_Reload_AtPouch(self, xHand) && self.health > 0;
	t0 = qc::VR_Reload_AtPouch (G->self, xHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->health > 0.0f;
	}
	at = t0 && t1;
	// float was = (self.vr_reload_at & bit) != 0;
	was = (float)((int)self->vr_reload_at & (int)bit) != 0.0f;
	// self.vr_reload_at = self.vr_reload_at - (self.vr_reload_at & bit);
	t0 = self->vr_reload_at - (float)((int)self->vr_reload_at & (int)bit);
	self.set (&qfields::vr_reload_at, t0);
	// if(at)
	if (at != 0.0f)
	{
		// self.vr_reload_at = self.vr_reload_at | bit;
		self.set (&qfields::vr_reload_at, (float)((int)self->vr_reload_at | (int)bit));
	}
	// if(!VR_HandGrabUtil_IsHandGrabbing(self, xHand)) (pouchtrigger: nor the trigger that takes: VR_PouchTrig_Pressing)
	if (!qc::VR_PouchTrig_Pressing (G->self, xHand))
	{
		// self.vr_reload_tried = self.vr_reload_tried - (self.vr_reload_tried & bit);
		t0 = self->vr_reload_tried - (float)((int)self->vr_reload_tried & (int)bit);
		t1 = QF (QCPP_ADDRESS (G->self, fld::vr_reload_tried, 132122));
		QCPP_STOREP (QI (t1), QI (t0));
	}
	// VR_Reload_MagFrame(xHand);
	qc::VR_Reload_MagFrame (xHand);
	// VR_Reload_SsgFrameWhere(xHand); // (a stuck gun the hand is on: where it is)
	qc::VR_Reload_SsgFrameWhere (xHand);
	// VR_Reload_LooseFrame(xHand);
	qc::VR_Reload_LooseFrame (xHand);
	// VR_Reload_PouchFrame(xHand);
	qc::VR_Reload_PouchFrame (xHand);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// VR_Reload_PouchCatchFrame(); // (one pass a frame)
		qc::VR_Reload_PouchCatchFrame ();
	}
	// if(!at || !self.ishuman || (!deathmatch && time < self.vr_readytime))
	t0 = !at;
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	if ((t0 || t1) || (!G->deathmatch && G->time < self->vr_readytime))
	{
		// return;
		return;
	}
	// float emptyHand = VR_HandGrenade_PouchHandEmpty(self, xHand);
	emptyHand = qc::VR_HandGrenade_PouchHandEmpty (G->self, xHand);
	// float aid = VR_Reload_Immersive() ? VR_Reload_PouchKind(xHand) : -1;
	t0 = qc::VR_Reload_Immersive () != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VR_Reload_PouchKind (xHand);
		ternary_77506 = t0;
	}
	else
	{
		ternary_77506 = -1.0f;
	}
	aid = ternary_77506;
	// if(!was)
	if (!QI (was))
	{
		// entity held = VR_Carry_Held(self, xHand);
		held = qc::VR_Carry_Held (G->self, xHand).ofs ();
		// if(emptyHand && aid >= 0 && VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid) >= 1)
		if ((emptyHand && (aid >= 0.0f)) && qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid) >= 1.0f)
		{
			// VR_Reload_Haptic(self, xHand, 0.04, 160, 0.35); // (as a holster with a gun in it)
			qc::VR_Reload_Haptic (G->self, xHand, 0.0399999991f, 160.0f, 0.349999994f);
			// else if(held != world && VR_Reload_IsRound(held))
		}
		else
		{
			if (held != G->world.ofs () && qc::VR_Reload_IsRound (Ent (held)))
			{
				// VR_Reload_Haptic(self, xHand, 0.04, 160, 0.35); // (to put it back)
				qc::VR_Reload_Haptic (G->self, xHand, 0.0399999991f, 160.0f, 0.349999994f);
			}
			// if(VR_Grab_Answers(xHand, VR_GRAB_AMMO_POUCH))
		}
	}
	t0 = qc::VR_Grab_Answers (xHand, G->VR_GRAB_AMMO_POUCH_) != 0.0f;
	if (QI (t0))
	{
		// self.vr_reload_tried = self.vr_reload_tried | bit;
		self.set (&qfields::vr_reload_tried, (float)((int)self->vr_reload_tried | (int)bit));
		// VR_Reload_Take(xHand);
		qc::VR_Reload_Take (xHand);
		qc::VR_PouchTrig_Took (G->self, xHand); // (pouchtrigger: taken by the trigger, held while it is)
	}
	// };
}

// vr_reload.qc:2426
glm::vec3 VR_Reload_RoundRef (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RoundRef);
	float ternary, t2, t3;
	glm::vec3 lo, v0, v1;
	// if(r.vr_ammo_wid)
	if (E (r)->vr_ammo_wid != 0.0f)
	{
		// return VR_Reload_MagRef(r);
		return qc::VR_Reload_MagRef (r);
	}
	// if(r.vr_ammo_front && r.vr_ammo_front != WID_PROXIMITY_GUN)
	t2 = E (r)->vr_ammo_front;
	t3 = t2 != 0.0f;
	if (QI (t3))
	{
		t3 = E (r)->vr_ammo_front != 9.0f;
	}
	if (t2 && t3)
	{
		// vector lo = drawnbounds(r, 0); // (as drawn: a grenade at vr_grenade_scale)
		lo = bi::drawnbounds (r, 0.0f);
		// return r.origin + VR_Reload_RoundAxis(r) * (r.model == VR_RELOAD_MULTI ? lo_z : lo_x);
		v0 = E (r)->origin;
		v1 = qc::VR_Reload_RoundAxis (r);
		if (QCPP_SEQ (E (r)->model, G->VR_RELOAD_MULTI_))
		{
			ternary = lo.z;
		}
		else
		{
			ternary = lo.x;
		}
		return v0 + (v1 * ternary);
	}
	// return r.origin;
	return E (r)->origin;
}

// vr_reload.qc:2442
float VR_Reload_FrontFits (Ent self, float xGunHand, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_FrontFits);
	float w, ternary, t4, t5;
	// float w = VRGetEntWeapon(self, xGunHand);
	w = (self->weapon * (xGunHand != G->cVR_OffHand)) + (self->weapon2 * (xGunHand == G->cVR_OffHand));
	// return r.vr_ammo_front == (VR_Reload_IsFront(w) ? w : 0);
	t4 = E (r)->vr_ammo_front;
	t5 = qc::VR_Reload_IsFront (self, w) != 0.0f;
	if (QI (t5))
	{
		ternary = w;
	}
	else
	{
		ternary = 0.0f;
	}
	return t4 == ternary;
}

// vr_reload.qc:2451
float VR_Reload_FrontLiesWithin (Ent self, float xGunHand, Ent r, float xLoose)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_FrontLiesWithin);
	float most, t0;
	glm::vec3 way, ternary, v0;
	// if(!r.vr_ammo_front || r.vr_ammo_front == WID_PROXIMITY_GUN)
	if (!E (r)->vr_ammo_front || E (r)->vr_ammo_front == 9.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// vector way = VR_HAND_FIELD(self, xGunHand, loadportaxis, offloadportaxis);
	if (xGunHand == G->TRUE_)
	{
		ternary = self->loadportaxis;
	}
	else
	{
		ternary = self->offloadportaxis;
	}
	way = ternary;
	// if(way == '0 0 0')
	if (qveq (way, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return FALSE; // (no axis from the engine: a bot's)
		return 0.0f;
	}
	// float most = cvar_hget(cvarh_vr_reload_front_angle);
	most = qbi::cvar_hget (G->cvarh_vr_reload_front_angle);
	// if(xLoose)
	if (xLoose != 0.0f)
	{
		// most = max(most, cvar_hget(cvarh_vr_reload_contact_angle));
		most = qbi::max_ (most, qbi::cvar_hget (G->cvarh_vr_reload_contact_angle));
	}
	// most = max(0, min(89, most));
	most = qbi::max_ (0.0f, qbi::min_ (89.0f, most));
	// return VR_Reload_RoundAxis(r) * normalize(way) >= cos(most * 0.0174533);
	v0 = qc::VR_Reload_RoundAxis (r);
	t0 = qdot (v0, qbi::normalize (way));
	t0 = t0 >= qbi::cos (most * 0.0174532998f);
	return t0;
}

// vr_reload.qc:2471
float VR_Reload_FrontLies (Ent self, float xGunHand, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_FrontLies);
	// return VR_Reload_FrontLiesWithin(xGunHand, r, FALSE);
	return qc::VR_Reload_FrontLiesWithin (self, xGunHand, r, G->cVR_OffHand);
}

// vr_reload.qc:2482
float VR_Reload_LoadInto (float xGunHand, Ent r, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LoadInto);
	const Ent self = game::self ();
	float gunHand, xHand, w, clip, size, room, ternary, ternary_77509, n, t10, t11, t16;
	int ternary_77511;
	// if(VRGetEntWeapon(self, xGunHand) == WID_REVOLVER)
	if (((self->weapon * (xGunHand != G->cVR_OffHand)) + (self->weapon2 * (xGunHand == G->cVR_OffHand))) == 31.0f)
	{
		// return VR_Revolver_LoadInto(xGunHand, r, xHeld);
		return qc::VR_Revolver_LoadInto (xGunHand, r, xHeld);
	}
	// float gunHand = xGunHand;
	gunHand = xGunHand;
	// float xHand = VRGetOtherHand(gunHand);
	xHand = (G->cVR_OffHand * (gunHand != G->cVR_OffHand)) + (gunHand == G->cVR_OffHand);
	// float w = VRGetEntWeapon(self, gunHand);
	w = (self->weapon * (gunHand != G->cVR_OffHand)) + (self->weapon2 * (gunHand == G->cVR_OffHand));
	// float clip = VRGetEntWeaponClip(self, gunHand);
	clip = qc::VRGetEntWeaponClip (G->self, gunHand);
	// float size = VR_ClipSizeIn(self, gunHand); // (AD support: the Widowmaker's tube)
	size = qc::VR_ClipSizeIn (G->self, gunHand);
	// float room = size - clip;
	room = size - clip;
	// if(VR_Reload_SsgBreaks(self, gunHand) && !VR_Reload_SsgIsOpen(self, gunHand))
	t10 = qc::VR_Reload_SsgBreaks (G->self, gunHand);
	t11 = t10 != 0.0f;
	if (QI (t11))
	{
		t11 = !qc::VR_Reload_SsgIsOpen (G->self, gunHand);
	}
	if (t10 && t11)
	{
		// if(!r.vr_ammo_full)
		if (!QI (E (r)->vr_ammo_full))
		{
			// r.vr_ammo_full = TRUE;
			r.set (&qfields::vr_ammo_full, G->TRUE_);
			// VR_Reload_Haptic(self, xHeld ? xHand : gunHand, 0.06, 40, 0.6);
			if (xHeld != 0.0f)
			{
				ternary = xHand;
			}
			else
			{
				ternary = gunHand;
			}
			qc::VR_Reload_Haptic (G->self, ternary, 0.0599999987f, 40.0f, 0.600000024f);
			// VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
			qc::VR_Reload_Sound (G->self,
			                     (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)),
			                     qstr::vr_reload_blocked_wav,
			                     1.0f);
			// VR_Reload_Log("the super shotgun is shut: break it open first");
			qc::VR_Reload_Log (qstr::the_super_shotgun_is_shut_break);
		}
		// return FALSE;
		return 0.0f;
	}
	// if(room <= 0)
	if (room <= 0.0f)
	{
		// if(!r.vr_ammo_full)
		if (!QI (E (r)->vr_ammo_full))
		{
			// r.vr_ammo_full = TRUE;
			r.set (&qfields::vr_ammo_full, G->TRUE_);
			// VR_Reload_Haptic(self, xHeld ? xHand : gunHand, 0.06, 40, 0.6);
			if (xHeld != 0.0f)
			{
				ternary_77509 = xHand;
			}
			else
			{
				ternary_77509 = gunHand;
			}
			qc::VR_Reload_Haptic (G->self, ternary_77509, 0.0599999987f, 40.0f, 0.600000024f);
			// VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
			qc::VR_Reload_Sound (G->self,
			                     (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)),
			                     qstr::vr_reload_blocked_wav,
			                     1.0f);
			// VR_Reload_Log("the gun is full: the gate won't open");
			qc::VR_Reload_Log (qstr::the_gun_is_full_the_gate);
		}
		// return FALSE;
		return 0.0f;
	}
	// VR_Reload_TakeKind(gunHand, r.vr_ammo_aid); // (ammomags: a multi-rocket into an empty launcher: it fires them now)
	qc::VR_Reload_TakeKind (gunHand, E (r)->vr_ammo_aid);
	// float n = min(r.vr_ammo_count, room);
	n = qbi::min_ (E (r)->vr_ammo_count, room);
	// VRSetEntWeaponClip(self, gunHand, clip + n);
	qc::VRSetEntWeaponClip (G->self, gunHand, clip + n);
	// r.vr_ammo_count = r.vr_ammo_count - n;
	r.set (&qfields::vr_ammo_count, E (r)->vr_ammo_count - n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// VR_Reload_ShellsIn(self, VRGetGunChannel(gunHand), n);
	qc::VR_Reload_ShellsIn (G->self, (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)), n);
	// if(w == WID_SUPER_SHOTGUN)
	if (w == 5.0f)
	{
		// self.vr_ssg_loaded = time;
		self.set (&qfields::vr_ssg_loaded, G->time);
	}
	// if(xHeld)
	if (xHeld != 0.0f)
	{
		// VR_Reload_Haptic(self, xHand, 0.05, 160, 0.8); // the shell pushed home
		qc::VR_Reload_Haptic (G->self, xHand, 0.0500000007f, 160.0f, 0.800000012f);
	}
	// VR_Reload_Haptic(self, gunHand, 0.08, 70, 0.7);  // the gun taking it
	qc::VR_Reload_Haptic (G->self, gunHand, 0.0799999982f, 70.0f, 0.699999988f);
	// VR_Anim_Event(self, "rounds_in", gunHand, ftos(n)); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event (G->self, qstr::rounds_in, gunHand, Str (Str (QI (bi::ftos (n).bits ()))));
	// xHeld ? "" : ", a loose round by contact", clip + n, size,
	if (xHeld != 0.0f)
	{
		ternary_77511 = qstr::empty.id ();
	}
	else
	{
		ternary_77511 = qstr::a_loose_round_by_contact.id ();
	}
	t16 = clip + n;
	// VR_AmmoUtil_GetAmmoCountByAmmoId(self, r.vr_ammo_aid)));
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, E (r)->vr_ammo_aid);
	qc::VR_Reload_Log (Str (Str (
	    QI (bi::sprintf (qstr::g_into_the_gun_hand_g, n, gunHand, ternary_77511, t16, size, F (OFS_RETURN)).bits ()))));
	// if(clip + n >= size)
	if ((clip + n) >= size)
	{
		// VR_Reload_Sound(self, CHAN_AUTO, "vr/reload_full.wav", 1);
		qc::VR_Reload_Sound (G->self, G->cVR_OffHand, qstr::vr_reload_full_wav, 1.0f);
		// VR_Reload_Haptic(self, gunHand, 0.14, 50, 0.9);
		qc::VR_Reload_Haptic (G->self, gunHand, 0.140000001f, 50.0f, 0.899999976f);
		// VR_Reload_Log("the gun is full now");
		qc::VR_Reload_Log (qstr::the_gun_is_full_now);
	}
	// if(r.vr_ammo_count <= 0)
	if (E (r)->vr_ammo_count <= 0.0f)
	{
		// collectfx(xHand, r, QVR_CFX_INTO_GUN, r.modelindex, r.origin, r.angles);
		if (reloadFreeGunOn.get ()) // (sysweap2: a gun lying about: the round slides into it where it lies, as PropSlide's)
			bi::collectfx (xHand,
			               Ent (reloadFreeGunOn.get ()),
			               G->QVR_CFX_INTO_PROP_,
			               E (r)->modelindex,
			               E (r)->origin,
			               E (r)->angles);
		else
			bi::collectfx (xHand, r, G->QVR_CFX_INTO_GUN_, E (r)->modelindex, E (r)->origin, E (r)->angles);
		// if(xHeld)
		if (xHeld != 0.0f)
		{
			// VR_Hand_Release(self, xHand, "reload");
			qc::VR_Hand_Release (G->self, xHand, qstr::reload);
			// r.carry_player = world;
			r.set (&qfields::carry_player, G->world);
		}
		// remove(r);
		bi::remove (r);
		// return TRUE;
		return G->TRUE_;
	}
	// VR_Reload_SetModel(r); // (a pair's other shell, still in the fingers, or lying)
	qc::VR_Reload_SetModel (r);
	// collectfx(xHand, world, QVR_CFX_INTO_GUN, r.modelindex, r.origin, r.angles);
	if (reloadFreeGunOn.get ())
		bi::collectfx (xHand,
		               Ent (reloadFreeGunOn.get ()),
		               G->QVR_CFX_INTO_PROP_,
		               E (r)->modelindex,
		               E (r)->origin,
		               E (r)->angles);
	else
		bi::collectfx (xHand, G->world, G->QVR_CFX_INTO_GUN_, E (r)->modelindex, E (r)->origin, E (r)->angles);
	// return FALSE;
	return 0.0f;
}

// vr_reload.qc:2563
float VR_Reload_Load (float xHand, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Load);
	// return VR_Reload_LoadInto(VRGetOtherHand(xHand), r, TRUE);
	return qc::VR_Reload_LoadInto ((G->cVR_OffHand * (xHand != G->cVR_OffHand)) + float (xHand == G->cVR_OffHand), r, G->TRUE_);
}

// vr_reload.qc:2571
float VR_Reload_HeldFrame (float xHand, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_HeldFrame);
	const Ent self = game::self ();
	float t4 = F (77531); // (read before written on a path: the VM's slot)
	float gunHand, mixed, d, leniency, waitFor, t0, t2, t3, t5, t7, t8;
	glm::vec3 port, ternary, ternary_77512, v0;
	// if(!VR_Reload_IsRound(r))
	t0 = qc::VR_Reload_IsRound (r);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float gunHand = VRGetOtherHand(xHand);
	gunHand = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// wpnstate (his VR note vrtesthall_2026-12-02_17-38-07: an embedded revolver's open cylinder: "If I try to put shells
	// into the embedded revolver's open cylinder, even if there are empty spots, it just doesn't work"): the other hand
	// holding a gun stuck in a body by its handle loads it as the gun in that hand (VR_PropFire's bracket: the gun's
	// weapon, flags, record and frame on that hand for the call, its load port the view's for the stuck gun,
	// vr_view.cpp embeddedLoadPort). One state, whatever holds the gun (docs/vr-port/WEAPON_STATE.md).
	if (G->vr_fire_prop == G->world && !qc::mpwpnActive () && ((int)E (self)->flags & (int)G->FL_CLIENT_))
	{
		const Ent stuck = qc::VR_PropFire_Held (self, gunHand);
		if (stuck != G->world)
		{
			qc::VR_PropFire_Begin (self, stuck, gunHand);
			const float gone = qc::VR_Reload_HeldFrame (xHand, r);
			qc::VR_PropFire_End (self, stuck, gunHand);
			return gone;
		}
		const float free = reloadFreeSeat (xHand, r); // (wpnany: a gun not in his hands, at its well)
		if (free >= 0.0f)
			return free;
		const float freeRound = reloadFreeRound (xHand, r); // (and a round at a lying gun's load port)
		if (freeRound >= 0.0f)
			return freeRound;
		const float other = qc::mpwpnSeat (xHand, r); // (mpwpnhands: a gun in another player's hand, at its well)
		if (other >= 0.0f)
			return other;
	}
	// float mixed = FALSE; // (ammomags: the other kind at a launcher with rounds in: a dull tap at its muzzle, below)
	mixed = 0.0f;
	// if(!VR_Reload_GunTakesAid(self, gunHand, r.vr_ammo_aid))
	t2 = qc::VR_Reload_GunTakesAid (G->self, gunHand, E (r)->vr_ammo_aid);
	if (!QI (t2))
	{
		// if(!vr_reload_mixed)
		if (!QI (G->vr_reload_mixed))
		{
			// r.vr_ammo_full = FALSE;
			r.set (&qfields::vr_ammo_full, 0.0f);
			// return FALSE;
			return 0.0f;
		}
		// mixed = TRUE;
		mixed = G->TRUE_;
	}
	// if(r.vr_ammo_wid && !mixed && !VR_Reload_MagFits(self, gunHand, r))
	t2 = E (r)->vr_ammo_wid;
	t3 = !mixed;
	if ((t2 && t3) && !qc::VR_Reload_MagFits (G->self, gunHand, r))
	{
		// r.vr_ammo_full = FALSE;
		r.set (&qfields::vr_ammo_full, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Reload_FrontFits(gunHand, r))
	t2 = qc::VR_Reload_FrontFits (self, gunHand, r);
	if (!QI (t2))
	{
		// r.vr_ammo_full = FALSE;
		r.set (&qfields::vr_ammo_full, 0.0f);
		// return FALSE; // (a launcher's round for another launcher)
		return 0.0f;
	}
	// vector port = VR_HAND_FIELD(self, gunHand, loadportpos, offloadportpos);
	if (gunHand == G->TRUE_)
	{
		ternary = self->loadportpos;
	}
	else
	{
		ternary = self->offloadportpos;
	}
	port = ternary;
	// float d = vlen(VR_Reload_RoundRef(r) - port);
	d = qbi::vlen (qc::VR_Reload_RoundRef (r) - port);
	// float leniency = VR_Reload_PortRadiusIn(self, gunHand) + VR_Reload_MagRadius(r.vr_ammo_wid);
	t2 = qc::VR_Reload_PortRadiusIn (G->self, gunHand);
	leniency = t2 + qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid);
	// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
	t2 = qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 2.0f;
	if (QI (t2))
	{
		// leniency, VR_Reload_RoundRef(r), port, r.origin, VRGetEntHandPos(self, xHand)));
		v0 = qc::VR_Reload_RoundRef (r);
		bi::dprint (bi::sprintf (qstr::reload_a_held_round_1f_units,
		                         d,
		                         leniency,
		                         v0,
		                         port,
		                         E (r)->origin,
		                         (self->handpos * float (xHand != G->cVR_OffHand)) +
		                             (self->offhandpos * float (xHand == G->cVR_OffHand))));
	}
	// float waitFor = cvar_hget(cvarh_vr_reload_reinsert_time);
	waitFor = qbi::cvar_hget (G->cvarh_vr_reload_reinsert_time);
	// if(d > leniency + max(0, cvar_hget(cvarh_vr_reload_reinsert_clearance)) ||
	t3 = leniency + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_reinsert_clearance));
	t3 = d > t3;
	if (!QI (t3))
	{
		// (r.vr_ammo_fresh && r.vr_ammo_wid && waitFor > 0 && time >= r.vr_ammo_fresh_at + waitFor))
		t4 = E (r)->vr_ammo_fresh;
		t4 = t4 && E (r)->vr_ammo_wid;
		t5 = waitFor > 0.0f;
		t4 = t4 && t5;
		if (QI (t4))
		{
			t5 = G->time >= (E (r)->vr_ammo_fresh_at + waitFor);
		}
		t4 = t4 && t5;
	}
	if (t3 || t4)
	{
		// r.vr_ammo_fresh = FALSE;
		r.set (&qfields::vr_ammo_fresh, 0.0f);
	}
	// if(d > leniency)
	if (d > leniency)
	{
		// r.vr_ammo_full = FALSE;
		r.set (&qfields::vr_ammo_full, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(mixed)
	if (mixed != 0.0f)
	{
		// if(!r.vr_ammo_full)
		if (!QI (E (r)->vr_ammo_full))
		{
			// r.vr_ammo_full = TRUE;
			r.set (&qfields::vr_ammo_full, G->TRUE_);
			// VR_Reload_Haptic(self, xHand, 0.06, 40, 0.6);
			qc::VR_Reload_Haptic (G->self, xHand, 0.0599999987f, 40.0f, 0.600000024f);
			// VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
			qc::VR_Reload_Sound (G->self,
			                     (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)),
			                     qstr::vr_reload_blocked_wav,
			                     1.0f);
			// VR_Reload_Desc(r), VRGetEntWeaponClip(self, gunHand))); // (vr_ammomags_test.qc)
			t5 = qc::VR_Reload_Desc (r).bits ();
			F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, gunHand);
			qc::VR_Reload_Log (
			    Str (Str (QI (bi::sprintf (qstr::s_refused_no_mixed_loads_the, t5, F (OFS_RETURN)).bits ()))));
		}
		// return FALSE;
		return 0.0f;
	}
	// if(r.vr_ammo_fresh)
	if (E (r)->vr_ammo_fresh != 0.0f)
	{
		// return FALSE; // (just pulled out: not back in until it has left the well)
		return 0.0f;
	}
	// if(r.vr_ammo_wid)
	if (E (r)->vr_ammo_wid != 0.0f)
	{
		// return VR_Reload_MagAtWell(xHand, r);
		return qc::VR_Reload_MagAtWell (xHand, r);
	}
	// if(!VR_Reload_FrontLies(gunHand, r))
	t5 = qc::VR_Reload_FrontLies (self, gunHand, r);
	if (!QI (t5))
	{
		// if(!r.vr_ammo_full)
		if (!QI (E (r)->vr_ammo_full))
		{
			// r.vr_ammo_full = TRUE;
			r.set (&qfields::vr_ammo_full, G->TRUE_);
			// VR_Reload_Haptic(self, xHand, 0.06, 40, 0.6);
			qc::VR_Reload_Haptic (G->self, xHand, 0.0599999987f, 40.0f, 0.600000024f);
			// VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
			qc::VR_Reload_Sound (G->self,
			                     (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)),
			                     qstr::vr_reload_blocked_wav,
			                     1.0f);
			// VR_Reload_Desc(r), VR_Reload_RoundAxis(r) * normalize(gunHand == cVR_MainHand ? self.loadportaxis :
			t7 = qc::VR_Reload_Desc (r).bits ();
			v0 = qc::VR_Reload_RoundAxis (r);
			if (gunHand == G->TRUE_)
			{
				ternary_77512 = self->loadportaxis;
				// self.offloadportaxis)));
			}
			else
			{
				ternary_77512 = self->offloadportaxis;
			}
			t8 = qdot (v0, qbi::normalize (ternary_77512));
			qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::s_the_wrong_way_round_butt, t7, t8).bits ()))));
		}
		// return FALSE;
		return 0.0f;
	}
	// return VR_Reload_Load(xHand, r);
	return qc::VR_Reload_Load (xHand, r);
}

// vr_reload.qc:2668
glm::vec3 VR_Reload_RoundAxis (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RoundAxis);
	float t0, t1;
	glm::vec3 ternary, v0;
	// makevectors('-1 0 0' * r.angles_x + '0 1 0' * r.angles_y + '0 0 1' * r.angles_z); // (a model's pitch is the other way)
	v0 = glm::vec3 (-1.0f, 0.0f, 0.0f) * E (r)->angles.x;
	v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * E (r)->angles.y);
	bi::makevectors (v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (r)->angles.z));
	// return (r.vr_ammo_wid || r.model == VR_RELOAD_MULTI) ? v_up : v_forward;
	t0 = E (r)->vr_ammo_wid;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = QCPP_SEQ (E (r)->model, G->VR_RELOAD_MULTI_);
	}
	if (t0 || t1)
	{
		ternary = G->v_up;
		return ternary;
	}
	ternary = G->v_forward;
	return ternary;
}

// vr_reload.qc:2678
float VR_Reload_LooseFits (float xGunHand, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LooseFits);
	const Ent self = game::self ();
	float w, most, t0, t4, t5;
	glm::vec3 way, ternary, v0;
	bool t6;
	// if(!VR_Reload_GunTakesAid(self, xGunHand, r.vr_ammo_aid)) // (ammomags: either kind; a launcher's tube not mixed)
	t0 = qc::VR_Reload_GunTakesAid (G->self, xGunHand, E (r)->vr_ammo_aid);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float w = VRGetEntWeapon(self, xGunHand);
	w = (self->weapon * (xGunHand != G->cVR_OffHand)) + (self->weapon2 * (xGunHand == G->cVR_OffHand));
	// if(r.vr_ammo_wid)
	if (E (r)->vr_ammo_wid != 0.0f)
	{
		// if(!VR_Reload_MagFits(self, xGunHand, r) || VR_Reload_MagIn(self, xGunHand))
		t4 = !qc::VR_Reload_MagFits (G->self, xGunHand, r);
		if (!QI (t4))
		{
			F (OFS_RETURN) = qc::VR_Reload_MagIn (G->self, xGunHand);
		}
		if (!(t4 || F (OFS_RETURN)))
			goto s132826;
		// return FALSE;
		return 0.0f;
	}
	// else if(VR_Reload_UsesMag(w) || VRGetEntWeaponClip(self, xGunHand) >= VR_ClipSizeIn(self, xGunHand) ||
	t4 = qc::VR_Reload_UsesMag (w);
	t5 = t4 != 0.0f;
	if (!QI (t5))
	{
		t5 = qc::VRGetEntWeaponClip (G->self, xGunHand);
		t5 = t5 >= qc::VR_ClipSizeIn (G->self, xGunHand);
	}
	t4 = t4 || t5;
	if (!QI (t4))
	{
		// (VR_Reload_SsgBreaks(self, xGunHand) && !VR_Reload_SsgIsOpen(self, xGunHand)))
		t5 = qc::VR_Reload_SsgBreaks (G->self, xGunHand);
		t6 = t5 != 0.0f;
		if (t6)
		{
			t6 = !qc::VR_Reload_SsgIsOpen (G->self, xGunHand);
		}
		t5 = t5 && t6;
	}
	if (t4 || t5)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Reload_FrontFits(xGunHand, r))
s132826:
	t4 = qc::VR_Reload_FrontFits (self, xGunHand, r);
	if (!QI (t4))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(r.vr_ammo_front)
	if (E (r)->vr_ammo_front != 0.0f)
	{
		// return VR_Reload_FrontLiesWithin(xGunHand, r, TRUE); // (butt first; a proximity grenade any way round)
		return qc::VR_Reload_FrontLiesWithin (self, xGunHand, r, G->TRUE_);
	}
	// vector way = VR_HAND_FIELD(self, xGunHand, loadportaxis, offloadportaxis);
	if (xGunHand == G->TRUE_)
	{
		ternary = self->loadportaxis;
	}
	else
	{
		ternary = self->offloadportaxis;
	}
	way = ternary;
	// if(way == '0 0 0')
	if (qveq (way, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return FALSE; // (no axis from the engine: a bot's)
		return 0.0f;
	}
	// float most = max(0, min(89, cvar_hget(cvarh_vr_reload_contact_angle)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_reload_contact_angle);
	F (OFS_RETURN) = qbi::min_ (89.0f, F (OFS_RETURN));
	most = qbi::max_ (0.0f, F (OFS_RETURN));
	// return VR_Reload_RoundAxis(r) * normalize(way) >= cos(most * 0.0174533);
	v0 = qc::VR_Reload_RoundAxis (r);
	t4 = qdot (v0, qbi::normalize (way));
	t4 = t4 >= qbi::cos (most * 0.0174532998f);
	return t4;
}

// vr_reload.qc:2716
float VR_Reload_LooseDist (Ent r, glm::vec3 xPort)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LooseDist);
	float t;
	glm::vec3 b, ab, a;
	// vector b = VR_Reload_RoundRef(r);
	b = qc::VR_Reload_RoundRef (r);
	// vector ab = r.velocity * frametime;
	ab = E (r)->velocity * G->frametime;
	// vector a = b - ab;
	a = b - ab;
	// float t = 0;
	t = 0.0f;
	// if(ab * ab > 0.0001)
	if (qdot (ab, ab) > 9.99999975e-05f)
	{
		// t = max(0, min(1, ((xPort - a) * ab) / (ab * ab)));
		t = qbi::max_ (0.0f, qbi::min_ (1.0f, qdot (xPort - a, ab) / qdot (ab, ab)));
	}
	// return vlen(a + ab * t - xPort);
	return qbi::vlen ((a + (ab * t)) - xPort);
}

// vr_reload.qc:2733
float VR_Reload_FreshLeft (Ent self, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_FreshLeft);
	float lenient, h, margin, t0;
	glm::vec3 port, ternary;
	// if(time < r.vr_ammo_fresh_at + max(0, cvar_hget(cvarh_vr_reload_eject_cooldown)))
	t0 = E (r)->vr_ammo_fresh_at;
	t0 = t0 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_eject_cooldown));
	if (G->time < t0)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(r.vr_ammo_fresh_from != self)
	if (E (r)->vr_ammo_fresh_from != self)
	{
		// return TRUE; // (another player's: the cooldown alone)
		return G->TRUE_;
	}
	// float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_contact_leniency));
	t0 = t0 * qc::VRMetersToUnits ();
	lenient = t0 / 100.0f;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// if(VR_Reload_AmmoFor(self, h) >= 0)
		t0 = qc::VR_Reload_AmmoFor (self, h) >= 0.0f;
		if (QI (t0))
		{
			// vector port = VR_HAND_FIELD(self, h, loadportpos, offloadportpos);
			if (h == G->TRUE_)
			{
				ternary = self->loadportpos;
			}
			else
			{
				ternary = self->offloadportpos;
			}
			port = ternary;
			// float margin = VR_Reload_PortRadiusIn(self, h) + VR_Reload_MagRadius(r.vr_ammo_wid) + 2 * lenient +
			t0 = qc::VR_Reload_PortRadiusIn (self, h);
			t0 = t0 + qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid);
			t0 = t0 + (2.0f * lenient);
			// max(0, cvar_hget(cvarh_vr_reload_reinsert_clearance));
			margin = t0 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_reinsert_clearance));
			// if(vlen(VR_Reload_RoundRef(r) - port) <= margin)
			t0 = qbi::vlen (qc::VR_Reload_RoundRef (r) - port) <= margin;
			if (QI (t0))
			{
				// return FALSE;
				return 0.0f;
			}
			// }
		}
		h = h + 1.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:2766
void VR_Reload_LooseFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LooseFrame);
	const Ent self = game::self ();
	float bit, ternary, on, radius, lenient, pass, gone, within, d, side, t0, t1;
	int r, next;
	glm::vec3 port, ternary_77506, face, ternary_77512, v0;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// float on = cvar_hget(cvarh_vr_reload_contact) && self.ishuman && self.health > 0 &&
	t0 = qbi::cvar_hget (G->cvarh_vr_reload_contact);
	t1 = self->ishuman;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = self->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_Reload_AmmoFor(self, xHand) >= 0;
		t1 = qc::VR_Reload_AmmoFor (G->self, xHand) >= 0.0f;
	}
	on = t0 && t1;
	// if(!on && !(self.vr_ammo_passing & bit))
	if (!on && !(float)((int)self->vr_ammo_passing & (int)bit))
	{
		// return;
		return;
	}
	// self.vr_ammo_passing = self.vr_ammo_passing - (self.vr_ammo_passing & bit);
	t0 = self->vr_ammo_passing - (float)((int)self->vr_ammo_passing & (int)bit);
	t1 = QF (QCPP_ADDRESS (G->self, fld::vr_ammo_passing, 132990));
	QCPP_STOREP (QI (t1), QI (t0));
	// vector port = VR_HAND_FIELD(self, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary_77506 = self->loadportpos;
	}
	else
	{
		ternary_77506 = self->offloadportpos;
	}
	port = ternary_77506;
	// vector face = VR_HAND_FIELD(self, xHand, loadportface, offloadportface);
	if (xHand == G->TRUE_)
	{
		ternary_77512 = self->loadportface;
	}
	else
	{
		ternary_77512 = self->offloadportface;
	}
	face = ternary_77512;
	// float radius = VR_Reload_PortRadiusIn(self, xHand);
	radius = qc::VR_Reload_PortRadiusIn (G->self, xHand);
	// float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_contact_leniency));
	t0 = t0 * qc::VRMetersToUnits ();
	lenient = t0 / 100.0f;
	// entity r = VR_Reload_NextRound(world);
	r = qc::VR_Reload_NextRound (G->world).ofs ();
	// while(r)
	for (;;)
	{
		frame.loop ();
		if (!r)
			break;
		// entity next = VR_Reload_NextRound(r);
		next = qc::VR_Reload_NextRound (Ent (r)).ofs ();
		// float pass = FALSE;
		pass = 0.0f;
		// float gone = FALSE;
		gone = 0.0f;
		// if(on && r.carry_player == world && r.fg_state != 1)
		t0 = on != 0.0f;
		if (QI (t0))
		{
			t0 = E (r)->carry_player == G->world;
		}
		t0 = on && t0;
		if (QI (t0))
		{
			t1 = E (r)->fg_state != 1.0f;
		}
		if (t0 && t1)
		{
			// float within = radius + VR_Reload_MagRadius(r.vr_ammo_wid) + lenient;
			t0 = radius + qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid);
			within = t0 + lenient;
			// float d = VR_Reload_LooseDist(r, port);
			d = qc::VR_Reload_LooseDist (Ent (r), port);
			// float side = (VR_Reload_RoundRef(r) - port) * face;
			v0 = qc::VR_Reload_RoundRef (Ent (r)) - port;
			side = qdot (v0, face);
			// if(r.vr_ammo_fresh && VR_Reload_FreshLeft(r))
			t0 = E (r)->vr_ammo_fresh;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				F (OFS_RETURN) = qc::VR_Reload_FreshLeft (self, Ent (r));
			}
			if (t0 && F (OFS_RETURN))
			{
				// r.vr_ammo_fresh = FALSE;
				Ent (r).set (&qfields::vr_ammo_fresh, 0.0f);
			}
			// if(d <= within + lenient && side >= -0.5 * radius && !r.vr_ammo_fresh && VR_Reload_LooseFits(xHand, r))
			t0 = d <= (within + lenient);
			if (QI (t0))
			{
				t1 = side >= (-0.5f * radius);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = !E (r)->vr_ammo_fresh;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_Reload_LooseFits (xHand, Ent (r));
			}
			if (t0 && F (OFS_RETURN))
			{
				// pass = TRUE;
				pass = G->TRUE_;
				// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
				t0 = qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 2.0f;
				if (QI (t0))
				{
					// "within %.1f)\n", VR_Reload_Desc(r), d, xHand, within, within + lenient));
					I (OFS_RETURN) = qc::VR_Reload_Desc (Ent (r)).id ();
					bi::dprint (
					    bi::sprintf (qstr::reload_s_lying_loose_1f_units, F (OFS_RETURN), d, xHand, within, within + lenient));
				}
				// if(d <= within)
				if (d <= within)
				{
					// if(r.vr_ammo_wid)
					if (E (r)->vr_ammo_wid != 0.0f)
					{
						// VR_Reload_SeatMagInto(xHand, r, FALSE);
						qc::VR_Reload_SeatMagInto (xHand, Ent (r), G->cVR_OffHand);
						// gone = TRUE;
						gone = G->TRUE_;
						// else
						// gone = VR_Reload_LoadInto(xHand, r, FALSE);
					}
					else
					{
						gone = qc::VR_Reload_LoadInto (xHand, Ent (r), G->cVR_OffHand);
						// if(!gone)
					}
				}
			}
		}
		if (!QI (gone))
		{
			// if(pass)
			if (pass != 0.0f)
			{
				// if(r.vr_ammo_passer != self)
				if (E (r)->vr_ammo_passer != G->self)
				{
					// r.vr_ammo_pass = 0;
					Ent (r).set (&qfields::vr_ammo_pass, 0.0f);
				}
				// r.vr_ammo_passer = self;
				Ent (r).set (&qfields::vr_ammo_passer, G->self);
				// r.vr_ammo_pass = r.vr_ammo_pass | bit;
				Ent (r).set (&qfields::vr_ammo_pass, (float)((int)E (r)->vr_ammo_pass | (int)bit));
				// self.vr_ammo_passing = self.vr_ammo_passing | bit;
				t1 = QF (QCPP_ADDRESS (G->self, fld::vr_ammo_passing, 133122));
				QCPP_STOREP (QI (t1), QI ((float)((int)self->vr_ammo_passing | (int)bit)));
				// else if(r.vr_ammo_passer == self)
			}
			else if (E (r)->vr_ammo_passer == G->self)
			{
				// r.vr_ammo_pass = r.vr_ammo_pass - (r.vr_ammo_pass & bit);
				t0 = E (r)->vr_ammo_pass - (float)((int)E (r)->vr_ammo_pass & (int)bit);
				t1 = QF (QCPP_ADDRESS (r, fld::vr_ammo_pass, 133132));
				QCPP_STOREP (QI (t1), QI (t0));
			}
			// r = next;
		}
		r = next;
	}
	// }
	// };
}

// vr_reload.qc:2864
float VR_Reload_PouchDist (Ent p, glm::vec3 xPoint)
{
	const FnFrame frame (fnum::VR_Reload_PouchDist);
	float i, len2;
	glm::vec3 c, d, nearest, a, ternary, ternary_77519, v0;
	// if(p.ammopouchz == '0 0 0')
	if (qveq (E (p)->ammopouchz, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return 999999;
		return 999999.0f;
	}
	// vector c = p.ammopouchpos;
	c = E (p)->ammopouchpos;
	// vector d = xPoint - c;
	d = xPoint - c;
	// vector nearest = c;
	nearest = c;
	// for(float i = 0; i < 3; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		// vector a = i == 0 ? p.ammopouchx : (i == 1 ? p.ammopouchy : p.ammopouchz);
		if (i == 0.0f)
		{
			ternary = E (p)->ammopouchx;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77519 = E (p)->ammopouchy;
			}
			else
			{
				ternary_77519 = E (p)->ammopouchz;
			}
			ternary = ternary_77519;
		}
		a = ternary;
		// float len2 = a * a;
		len2 = qdot (a, a);
		// if(len2 > 0)
		if (len2 > 0.0f)
		{
			// nearest = nearest + a * max(-1, min(1, (d * a) / len2));
			v0 = a * qbi::max_ (-1.0f, qbi::min_ (1.0f, qdot (d, a) / len2));
			nearest = nearest + v0;
		}
		// }
		i = i + 1.0f;
	}
	// return vlen(xPoint - nearest);
	return qbi::vlen (xPoint - nearest);
}

// vr_reload.qc:2889
void VR_Reload_PouchCatchFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchCatchFrame);
	const Ent self = game::self ();
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float reach, hand, t0;
	int r, next;
	// if(!cvar_hget(cvarh_vr_reload_pouch_catch) || self.ammopouchz == '0 0 0' || self.health <= 0)
	t0 = !qbi::cvar_hget (G->cvarh_vr_reload_pouch_catch);
	if (!QI (t0))
	{
		t1 = qveq (self->ammopouchz, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float reach = max(0, cvar_hget(cvarh_vr_reload_pouch_catch_reach)) * VRMetersToUnits() / 100;
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_pouch_catch_reach));
	t0 = t0 * qc::VRMetersToUnits ();
	reach = t0 / 100.0f;
	// entity r = find(world, classname, VR_RELOAD_MAGCLASS);
	// wpnany: and the loose rounds (a revolver's unspent shells thrown out of its cylinder, vr_revolver.cpp): a round
	// meeting the pouch goes in whichever way it flies (thrown at it, not only falling in); a magazine falling in.
	for (int pass = 0; pass < 2; pass++)
	{
		const int cls = pass == 0 ? G->VR_RELOAD_MAGCLASS_ : G->VR_RELOAD_CLASS_;
		r = bi::find (G->world, fld::classname, Str (cls)).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!r)
				break;
			next = bi::find (Ent (r), fld::classname, Str (cls)).ofs ();
			if (E (r)->vr_ammo_ejected_by == G->self)
			{
				if (E (r)->fg_state != 0.0f || ((int)E (r)->flags & (int)G->FL_ONGROUND_))
				{
					Ent (r).set (&qfields::vr_ammo_ejected_by, G->world);
				}
				else if (!qc::VR_Reload_IsSpentMag (Ent (r)) && (pass == 1 || E (r)->velocity.z < 0.0f) &&
				         qc::VR_Reload_RefundFits (G->self, Ent (r)) &&
				         qc::VR_Reload_PouchDist (G->self, E (r)->origin) <=
				             qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid) + reach)
				{
					hand = E (r)->vr_ammo_ejected_hand;
					qc::VR_CollectFx_Note (Ent (r));
					qc::VR_Reload_Refund (G->self, Ent (r), hand);
					qc::VR_CollectFx_Send (self, hand, Ent (r), G->IID_EMPATHY_SHIELDS_); // (drawn going in: vr_collect_fx)
				}
			}
			r = next;
		}
	}
}

// vr_reload.qc:2920
float VR_Reload_PouchOn (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchOn);
	// if(xWeapon == WID_SHOTGUN)
	if (xWeapon == 4.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_shot);
		return qbi::cvar_hget (G->cvarh_vr_reload_pouch_shot);
	}
	// if(xWeapon == WID_SUPER_SHOTGUN)
	if (xWeapon == 5.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_sshot);
		return qbi::cvar_hget (G->cvarh_vr_reload_pouch_sshot);
	}
	// if(xWeapon == WID_NAILGUN)
	if (xWeapon == 6.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_nail);
		return qbi::cvar_hget (G->cvarh_vr_reload_pouch_nail);
	}
	// if(xWeapon == WID_SUPER_NAILGUN)
	if (xWeapon == 7.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_snail);
		return qbi::cvar_hget (G->cvarh_vr_reload_pouch_snail);
	}
	// if(xWeapon == WID_LIGHTNING)
	if (xWeapon == 11.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_light);
		return qbi::cvar_hget (G->cvarh_vr_reload_pouch_light);
	}
	// if(xWeapon == WID_NAILPISTOL)
	if (xWeapon == 29.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_npistol);
		return qbi::cvar_hget (G->cvarh_vr_reload_pouch_npistol);
	}
	// return FALSE;
	return 0.0f;
}

// vr_reload.qc:2950
float VR_Reload_PouchContact (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchContact);
	float ternary, t0;
	// return max(0, cvar_hget(xWeapon == WID_SUPER_SHOTGUN ? cvarh_vr_reload_pouch_sshot_contact :
	if (xWeapon == 5.0f)
	{
		ternary = G->cvarh_vr_reload_pouch_sshot_contact;
		// cvarh_vr_reload_pouch_contact)) * VRMetersToUnits() / 100;
	}
	else
	{
		ternary = G->cvarh_vr_reload_pouch_contact;
	}
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (ternary));
	t0 = t0 * qc::VRMetersToUnits ();
	return t0 / 100.0f;
}

// vr_reload.qc:2961
float VR_Reload_PouchMagCount (Ent self, float xWeapon, float xHave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchMagCount);
	float most, each;
	// if(xHave <= 0 || !VR_Reload_UsesMag(xWeapon))
	if (xHave <= 0.0f || !qc::VR_Reload_UsesMag (xWeapon))
	{
		// return 0;
		return 0.0f;
	}
	// float most = max(1, min(6, floor(cvar_hget(cvarh_vr_ammo_pouch_mags_max))));
	most = qbi::max_ (1.0f, qbi::min_ (6.0f, qbi::floor (bi::clientpref (self, G->cvarh_vr_ammo_pouch_mags_max))));
	// sysweap (B Reloading 5): a magazine holds the weapon's clip (the nail pistol's vr_nailpistol_mag: sysauditB2) (was:
	// 24 the nailgun, 36 the others, as literals); vr_pouchitems.cpp roundsPerMag draws the same.
	each = qbi::max_ (1.0f, qc::WeaponIdToBaseClipSize (xWeapon));
	// return min(most, floor((xHave + each - 1) / each));
	return qbi::min_ (most, qbi::floor (((xHave + each) - 1.0f) / each));
}

// vr_reload.qc:2978
glm::vec3 VR_Reload_PouchMagTop (Ent p, float xWeapon, float xSlot, float xCount)
{
	const FnFrame frame (fnum::VR_Reload_PouchMagTop);
	float cx, pitch, row, inRow, col, x, y;
	glm::vec3 v0;
	// float cx = 1.5895;
	cx = 1.58949995f;
	// float pitch = 2.228;
	pitch = 2.22799993f;
	// float row = 0.6155;
	row = 0.615499973f;
	// if(xWeapon == WID_SUPER_NAILGUN)
	switch (qcpp_case (xWeapon))
	{
		case 7:
			// pitch = 2.392;
			pitch = 2.39199996f;
			// row = 0.6045;
			row = 0.604499996f;
			// else if(xWeapon == WID_LIGHTNING)
			break;
		case 11:
			// cx = 1.83775;
			cx = 1.83774996f;
			// pitch = 1.825;
			pitch = 1.82500005f;
			// row = 0.78;
			row = 0.779999971f;
			// else if(xWeapon == WID_NAILPISTOL)
			break;
		case 29:
			// pitch = 1.886; // (its held width 1.726 and thickness 1.227 at Size 0.52: vr_pouchitems.cpp magFeet)
			pitch = 1.88600004f;
			// row = 0.6737;
			row = 0.673699975f;
			break;
	}
	// float inRow = xCount;
	inRow = xCount;
	// float col = xSlot;
	col = xSlot;
	// float x = cx;
	x = cx;
	// if(xCount > 3)
	if (xCount > 3.0f)
	{
		// if(xSlot < 3)
		if (xSlot < 3.0f)
		{
			// inRow = 3;
			inRow = 3.0f;
			// x = cx - row;
			x = cx - row;
			// else
			// inRow = xCount - 3;
		}
		else
		{
			inRow = xCount - 3.0f;
			// col = xSlot - 3;
			col = xSlot - 3.0f;
			// x = cx + row;
			x = cx + row;
			// float y = (col - (inRow - 1) * 0.5) * pitch;
		}
	}
	y = (col - ((inRow - 1.0f) * 0.5f)) * pitch;
	// return p.ammopouchpos + p.ammopouchz + p.ammopouchx * ((x - 1.8) / 1.6) + p.ammopouchy * (y / 3.6);
	v0 = E (p)->ammopouchpos + E (p)->ammopouchz;
	v0 = v0 + (E (p)->ammopouchx * ((x - 1.79999995f) / 1.60000002f));
	return v0 + (E (p)->ammopouchy * (y / 3.5999999f));
}

// vr_reload.qc:3028
float VR_Reload_PouchMagDist (Ent p, float xHand, glm::vec3 xPoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchMagDist);
	float w, aid, n, best, j, h, across, m, t4, t5;
	glm::vec3 up, d;
	// vr_pouch_mag_slot = -1;
	G->vr_pouch_mag_slot = -1.0f;
	// float w = VRGetEntWeapon(p, xHand);
	t5 = E (p)->weapon2 * (xHand == G->cVR_OffHand);
	w = (E (p)->weapon * (xHand != G->cVR_OffHand)) + t5;
	// float aid = VR_Reload_AmmoFor(p, xHand);
	aid = qc::VR_Reload_AmmoFor (p, xHand);
	// if(!cvar_hget(cvarh_vr_reload_pouch_mag_slots) || !VR_Reload_UsesMag(w) || aid < 0 || p.ammopouchz == '0 0 0' ||
	t4 = !qbi::cvar_hget (G->cvarh_vr_reload_pouch_mag_slots) || !qc::VR_Reload_UsesMag (w);
	t5 = aid < 0.0f;
	t4 = t4 || t5;
	if (!QI (t4))
	{
		t5 = qveq (E (p)->ammopouchz, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	t4 = t4 || t5;
	if (!QI (t4))
	{
		// VR_Reload_AmmoByMag(p, xHand)) // (ammomags: a pouch in halves: its rounds' row, the half by the well's side)
		F (OFS_RETURN) = qc::VR_Reload_AmmoByMag (p, xHand);
		// (pouch: in halves only with both kinds carried; with one, its magazines drawn as usual, that kind's)
		if (F (OFS_RETURN) != 0.0f)
		{
			const float kinds = reloadPouchKinds (p.ofs (), xHand);
			aid = qc::VR_Reload_KindAid (p, xHand, kinds == 1.0f ? 1.0f : 0.0f);
			F (OFS_RETURN) = kinds == 2.0f ? 1.0f : 0.0f;
		}
	}
	if (t4 || F (OFS_RETURN))
	{
		// return -1;
		return -1.0f;
	}
	// float n = VR_Reload_PouchMagCount(w, VR_AmmoUtil_GetAmmoCountByAmmoId(p, aid));
	n = qc::VR_Reload_PouchMagCount (p, w, qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, aid));
	// vr_pouch_mag_count = n;
	G->vr_pouch_mag_count = n;
	// vector up = normalize(p.ammopouchz);
	up = qbi::normalize (E (p)->ammopouchz);
	// float best = -1;
	best = -1.0f;
	// for(float j = 0; j < n; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(j < n))
			break;
		// vector d = xPoint - VR_Reload_PouchMagTop(p, w, j, n);
		d = xPoint - qc::VR_Reload_PouchMagTop (p, w, j, n);
		// float h = d * up;
		h = qdot (d, up);
		// float across = vlen(d - up * h);
		across = qbi::vlen (d - (up * h));
		// float m = max(across, fabs(h));
		m = qbi::max_ (across, qbi::fabs (h));
		// if(best < 0 || m < best)
		if ((best < 0.0f) || (m < best))
		{
			// best = m;
			best = m;
			// vr_pouch_mag_slot = j;
			G->vr_pouch_mag_slot = j;
			// vr_pouch_mag_across = across;
			G->vr_pouch_mag_across = across;
			// vr_pouch_mag_up = h;
			G->vr_pouch_mag_up = h;
		}
		// }
		j = j + 1.0f;
	}
	// return best;
	return best;
}

// vr_reload.qc:3064
float VR_Reload_PouchReach (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchReach);
	const Ent self = game::self ();
	float d, t0;
	glm::vec3 at, ternary;
	// vector at = VR_HAND_FIELD(self, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary = self->loadportpos;
	}
	else
	{
		ternary = self->offloadportpos;
	}
	at = ternary;
	// float d = VR_Reload_PouchMagDist(self, xHand, at);
	d = qc::VR_Reload_PouchMagDist (G->self, xHand, at);
	// if(d >= 0)
	if (d >= 0.0f)
	{
		// vr_pouch_contact = max(0, cvar_hget(cvarh_vr_reload_pouch_mag_contact)) * VRMetersToUnits() / 100;
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_pouch_mag_contact));
		t0 = t0 * qc::VRMetersToUnits ();
		G->vr_pouch_contact = t0 / 100.0f;
		// return d;
		return d;
	}
	// vr_pouch_contact = VR_Reload_PouchContact(VRGetEntWeapon(self, xHand));
	G->vr_pouch_contact = qc::VR_Reload_PouchContact (
	    (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand)));
	// return VR_Reload_PouchDist(self, at);
	return qc::VR_Reload_PouchDist (G->self, at);
}

// vr_reload.qc:3079
float VR_Reload_PouchNearHand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchNearHand);
	const Ent self = game::self ();
	float t1 = F (77506); // (read before written on a path: the VM's slot)
	float clear, best, bestD, h, w, d, t0;
	// if(!self.ishuman || !VR_Reload_Immersive() || self.ammopouchz == '0 0 0')
	t0 = !self->ishuman;
	if (!QI (t0))
	{
		t1 = !qc::VR_Reload_Immersive ();
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qveq (self->ammopouchz, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (t0 || t1)
	{
		// return -1;
		return -1.0f;
	}
	// float clear = max(0, cvar_hget(cvarh_vr_reload_pouch_clearance)) * VRMetersToUnits() / 100;
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_pouch_clearance));
	t0 = t0 * qc::VRMetersToUnits ();
	clear = t0 / 100.0f;
	// float best = -1;
	best = -1.0f;
	// float bestD = 999999;
	bestD = 999999.0f;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// float w = VRGetEntWeapon(self, h);
		w = (self->weapon * (h != G->cVR_OffHand)) + (self->weapon2 * (h == G->cVR_OffHand));
		// if(VR_Reload_AmmoFor(self, h) >= 0 && VR_Reload_PouchOn(w))
		if (qc::VR_Reload_AmmoFor (G->self, h) >= 0.0f && qc::VR_Reload_PouchOn (w))
		{
			// float d = VR_Reload_PouchReach(h);
			d = qc::VR_Reload_PouchReach (h);
			// if(d <= vr_pouch_contact + clear && d < bestD)
			if ((d <= (G->vr_pouch_contact + clear)) && (d < bestD))
			{
				// best = h;
				best = h;
				// bestD = d;
				bestD = d;
			}
			// }
		}
		h = h + 1.0f;
	}
	// return best;
	return best;
}

// vr_reload.qc:3107
float VR_Reload_PouchCos (Ent self, float xHand, float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchCos);
	float t0;
	glm::vec3 up, way, ternary, ternary_77510, ternary_77513, ternary_77516, v0;
	// vector up = normalize(self.ammopouchz);
	up = qbi::normalize (self->ammopouchz);
	// vector way = VR_Reload_UsesMag(xWeapon) ? VR_HAND_FIELD(self, xHand, loadportaxis, offloadportaxis)
	t0 = qc::VR_Reload_UsesMag (xWeapon) != 0.0f;
	if (QI (t0))
	{
		if (xHand == G->TRUE_)
		{
			ternary = self->loadportaxis;
		}
		else
		{
			ternary = self->offloadportaxis;
		}
		ternary_77510 = ternary;
		// : VR_HAND_FIELD(self, xHand, loadportface, offloadportface);
	}
	else
	{
		if (xHand == G->TRUE_)
		{
			ternary_77513 = self->loadportface;
		}
		else
		{
			ternary_77513 = self->offloadportface;
		}
		ternary_77510 = ternary_77513;
	}
	way = ternary_77510;
	// if(way == '0 0 0')
	if (qveq (way, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return -2;
		return -2.0f;
	}
	// return normalize(way) * (VR_Reload_UsesMag(xWeapon) ? up : up * -1);
	v0 = qbi::normalize (way);
	t0 = qc::VR_Reload_UsesMag (xWeapon) != 0.0f;
	if (QI (t0))
	{
		ternary_77516 = up;
	}
	else
	{
		ternary_77516 = up * -1.0f;
	}
	return qdot (v0, ternary_77516);
}

// vr_reload.qc:3120
void VR_Reload_PouchFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchFrame);
	const Ent self = game::self ();
	float t6 = F (77540); // (read before written on a path: the VM's slot)
	float bit, ternary, w, aid, d, contact, slot, ssg, widow, mag, debug, hs, ternary_77512, clip, size, room, most,
	    ternary_77520, ternary_77521, c, cm, have, n, ternary_77530, ternary_77531, t4, t5, t10, t11;
	int r, t, ternary_77533;
	glm::vec3 ternary_77516, top;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// float w = VRGetEntWeapon(self, xHand);
	t5 = self->weapon2 * (xHand == G->cVR_OffHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + t5;
	// float aid = VR_Reload_AmmoFor(self, xHand); // (-1: not immersive, a bot, a gun that isn't loaded by hand)
	aid = qc::VR_Reload_AmmoFor (G->self, xHand);
	// if(aid < 0 || self.health <= 0 || !VR_Reload_PouchOn(w) || self.ammopouchz == '0 0 0')
	t4 = aid < 0.0f;
	if (!QI (t4))
	{
		t5 = self->health <= 0.0f;
	}
	t4 = t4 || t5;
	if (!QI (t4))
	{
		t5 = !qc::VR_Reload_PouchOn (w);
	}
	t4 = t4 || t5;
	if (!QI (t4))
	{
		t5 = qveq (self->ammopouchz, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (t4 || t5)
	{
		// self.vr_pouch_touch = self.vr_pouch_touch - (self.vr_pouch_touch & bit);
		t4 = self->vr_pouch_touch - (float)((int)self->vr_pouch_touch & (int)bit);
		self.set (&qfields::vr_pouch_touch, t4);
		// return;
		return;
	}
	// float d = VR_Reload_PouchReach(xHand);
	d = qc::VR_Reload_PouchReach (xHand);
	// float contact = vr_pouch_contact;
	contact = G->vr_pouch_contact;
	// float slot = vr_pouch_mag_slot; // (a magazine drawn in the pouch it is measured against; -1 the rounds' row)
	slot = G->vr_pouch_mag_slot;
	// if(d > contact +max(0, cvar_hget(cvarh_vr_reload_pouch_clearance)) * VRMetersToUnits() / 100)
	t4 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_pouch_clearance));
	t4 = t4 * qc::VRMetersToUnits ();
	if (d > (contact + (t4 / 100.0f)))
	{
		// self.vr_pouch_touch = self.vr_pouch_touch - (self.vr_pouch_touch & bit); // (well away: the next touch counts)
		t4 = self->vr_pouch_touch - (float)((int)self->vr_pouch_touch & (int)bit);
		t5 = QF (QCPP_ADDRESS (G->self, fld::vr_pouch_touch, 133654));
		QCPP_STOREP (QI (t5), QI (t4));
	}
	// if(d > contact || (self.vr_pouch_touch & bit) || (!deathmatch && time < self.vr_readytime))
	t4 = d > contact;
	if (!QI (t4))
	{
		t5 = (float)((int)self->vr_pouch_touch & (int)bit);
	}
	t4 = t4 || t5;
	if (!QI (t4))
	{
		t5 = !G->deathmatch;
		if (QI (t5))
		{
			t6 = G->time < self->vr_readytime;
		}
		t5 = t5 && t6;
	}
	if (t4 || t5)
	{
		// return;
		return;
	}
	// float ssg = VR_Reload_SsgBreaks(self, xHand);
	ssg = qc::VR_Reload_SsgBreaks (G->self, xHand);
	// float widow = AD_WidowmakerIn(self, xHand); // (AD support: its tube, a handful a touch)
	widow = qc::AD_WidowmakerIn (self, G->self, xHand);
	// float mag = VR_Reload_UsesMag(w);
	mag = qc::VR_Reload_UsesMag (w);
	// float debug = cvar_hget(cvarh_vr_reload_debug);
	debug = qbi::cvar_hget (G->cvarh_vr_reload_debug);
	// float hs = VR_HAND_FIELD(self, xHand, mainhand_hotspot, offhand_hotspot);
	if (xHand == G->TRUE_)
	{
		ternary_77512 = self->mainhand_hotspot;
	}
	else
	{
		ternary_77512 = self->offhand_hotspot;
	}
	hs = ternary_77512;
	// if(hs == QVR_HS_LEFT_HIP_HOLSTER || hs == QVR_HS_RIGHT_HIP_HOLSTER || hs == QVR_HS_LEFT_SHOULDER_HOLSTER ||
	t4 = (hs == G->AID_LAVA_NAILS_) || (hs == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	t4 = t4 || (hs == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// hs == QVR_HS_RIGHT_SHOULDER_HOLSTER || hs == QVR_HS_LEFT_UPPER_HOLSTER || hs == QVR_HS_RIGHT_UPPER_HOLSTER)
	t4 = t4 || (hs == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t4 = t4 || (hs == G->FL_CLIENT_);
	t5 = hs == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	if (t4 || t5)
	{
		// if(debug >= 2)
		if (debug >= 2.0f)
		{
			// dprint(sprintf("reload: hand %g's gun at the pouch from a holster (%g): the holster wins\n", xHand, hs));
			bi::dprint (bi::sprintf (qstr::reload_hand_g_s_gun_at, xHand, hs));
		}
		// return; // (holstering it beside the pouch: no reload)
		return;
	}
	// if(mag && VR_Reload_MagIn(self, xHand))
	if (mag != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Reload_MagIn (G->self, xHand);
	}
	if (mag && F (OFS_RETURN))
	{
		// self.vr_pouch_touch = self.vr_pouch_touch | bit; // (a magazine in: nothing, until the gun has left the pouch)
		self.set (&qfields::vr_pouch_touch, (float)((int)self->vr_pouch_touch | (int)bit));
		// if(debug)
		if (debug != 0.0f)
		{
			// VR_Reload_Log(sprintf("hand %g's gun at the pouch with a magazine in: nothing", xHand));
			qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::hand_g_s_gun_at_the, xHand).bits ()))));
		}
		// return;
		return;
	}
	// float clip = VRGetEntWeaponClip(self, xHand);
	clip = qc::VRGetEntWeaponClip (G->self, xHand);
	// float size = VR_ClipSizeIn(self, xHand);
	size = qc::VR_ClipSizeIn (G->self, xHand);
	// float room = size - clip;
	room = size - clip;
	// if((ssg && !VR_Reload_SsgIsOpen(self, xHand)) || (!mag && room <= 0))
	t4 = ssg != 0.0f;
	if (QI (t4))
	{
		t4 = !qc::VR_Reload_SsgIsOpen (G->self, xHand);
	}
	if ((ssg && t4) || ((!mag) && (room <= 0.0f)))
	{
		// return; // (shut, or full: nothing)
		return;
	}
	// if(mag && VR_Reload_AmmoByMag(self, xHand))
	if (mag != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Reload_AmmoByMag (G->self, xHand);
	}
	if (mag && F (OFS_RETURN))
	{
		// offloadportpos)));
		if (xHand == G->TRUE_)
		{
			ternary_77516 = self->loadportpos;
		}
		else
		{
			ternary_77516 = self->offloadportpos;
		}
		F (OFS_RETURN) = reloadPouchOtherKindAt (G->self.ofs (), xHand, ternary_77516); // (pouch: its half when split)
		aid = qc::VR_Reload_KindAid (G->self, xHand, F (OFS_RETURN));
	}
	// float most = cvar_hget(ssg ? cvarh_vr_reload_pouch_sshot_angle :
	if (ssg != 0.0f)
	{
		ternary_77520 = G->cvarh_vr_reload_pouch_sshot_angle;
		// (slot >= 0 ? cvarh_vr_reload_pouch_mag_angle : cvarh_vr_reload_pouch_angle));
	}
	else
	{
		if (slot >= 0.0f)
		{
			ternary_77521 = G->cvarh_vr_reload_pouch_mag_angle;
		}
		else
		{
			ternary_77521 = G->cvarh_vr_reload_pouch_angle;
		}
		ternary_77520 = ternary_77521;
	}
	most = qbi::cvar_hget (ternary_77520);
	// float c = VR_Reload_PouchCos(xHand, w);
	c = qc::VR_Reload_PouchCos (self, xHand, w);
	// float cm = 100 / VRMetersToUnits();
	cm = 100.0f / qc::VRMetersToUnits ();
	// if(debug >= 2 && slot >= 0)
	t5 = slot >= 0.0f;
	if ((debug >= 2.0f) && t5)
	{
		// "(within %.1f), cosine %.2f along it\n", xHand, slot, vr_pouch_mag_across * cm, vr_pouch_mag_up * cm,
		t5 = G->vr_pouch_mag_up * cm;
		// contact * cm, c));
		bi::dprint (
		    bi::sprintf (qstr::reload_hand_g_s_well_at, xHand, slot, G->vr_pouch_mag_across * cm, t5, contact * cm, c));
	}
	// if(most < 180 && c < cos(max(0, most) * 0.0174533))
	if (most < 180.0f && c < qbi::cos (qbi::max_ (0.0f, most) * 0.0174532998f))
	{
		// if(debug >= 2)
		if (debug >= 2.0f)
		{
			// "nothing\n", xHand, c, most));
			bi::dprint (bi::sprintf (qstr::reload_hand_g_s_gun_at_2, xHand, c, most));
		}
		// return;
		return;
	}
	// self.vr_pouch_touch = self.vr_pouch_touch | bit;
	self.set (&qfields::vr_pouch_touch, (float)((int)self->vr_pouch_touch | (int)bit));
	// float have = VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid);
	have = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid);
	// if(have < 1)
	if (have < 1.0f)
	{
		// VR_Reload_Haptic(self, xHand, 0.12, 30, 0.8);
		qc::VR_Reload_Haptic (G->self, xHand, 0.119999997f, 30.0f, 0.800000012f);
		// VR_Reload_Sound(self, VRGetGunChannel(xHand), "vr/reload_empty.wav", 0.8);
		qc::VR_Reload_Sound (G->self,
		                     (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		                     qstr::vr_reload_empty_wav,
		                     0.800000012f);
		// VR_Reload_Log(sprintf("hand %g's gun at the pouch: the pouch is empty", xHand));
		qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::hand_g_s_gun_at_the_2, xHand).bits ()))));
		// return;
		return;
	}
	// vector top = self.ammopouchpos + self.ammopouchz; // (where its rounds' tops are; the magazine's own, one met)
	top = self->ammopouchpos + self->ammopouchz;
	// if(slot >= 0)
	if (slot >= 0.0f)
	{
		// top = VR_Reload_PouchMagTop(self, w, slot, vr_pouch_mag_count);
		top = qc::VR_Reload_PouchMagTop (G->self, w, slot, G->vr_pouch_mag_count);
		// if(debug)
		if (debug != 0.0f)
		{
			// xHand, slot, vr_pouch_mag_across * cm, vr_pouch_mag_up * cm));
			qc::VR_Reload_Log (Str (Str (QI (
			    bi::sprintf (qstr::hand_g_s_well_met_the, xHand, slot, G->vr_pouch_mag_across * cm, G->vr_pouch_mag_up * cm)
			        .bits ()))));
		}
		// if(mag)
	}
	if (mag != 0.0f)
	{
		// entity r = spawn();
		r = bi::spawn ().ofs ();
		// r.classname = VR_RELOAD_MAGCLASS;
		Ent (r).set (&qfields::classname, game::Str (G->VR_RELOAD_MAGCLASS_));
		// r.vr_ammo_wid = w;
		Ent (r).set (&qfields::vr_ammo_wid, w);
		// r.vr_ammo_aid = aid;
		Ent (r).set (&qfields::vr_ammo_aid, aid);
		// r.vr_ammo_count = min(size, have); // (its own size: AD support, the Plasma Gun's cell holds fewer)
		Ent (r).set (&qfields::vr_ammo_count, qbi::min_ (size, have));
		// setorigin(r, top);
		bi::setorigin (Ent (r), top);
		// VR_AmmoUtil_DelAmmoCountByAmmoId(self, aid, r.vr_ammo_count);
		qc::VR_AmmoUtil_DelAmmoCountByAmmoId (G->self, aid, E (r)->vr_ammo_count);
		// vr_reload_by_pouch = TRUE;
		G->vr_reload_by_pouch = G->TRUE_;
		// VR_Reload_SeatMagInto(xHand, r, FALSE);
		qc::VR_Reload_SeatMagInto (xHand, Ent (r), G->cVR_OffHand);
		// vr_reload_by_pouch = FALSE;
		G->vr_reload_by_pouch = G->cVR_OffHand;
		// return;
		return;
	}
	// float n = ssg ? min(room, have) : (widow ? min(min(room, have), max(1, rint(cvar_hget(cvarh_vr_ad_widowmaker_handful)))) : 1);
	if (ssg != 0.0f)
	{
		t6 = qbi::min_ (room, have);
		ternary_77530 = t6;
	}
	else
	{
		if (widow != 0.0f)
		{
			t6 = qbi::min_ (room, have);
			t6 = qbi::min_ (t6, qbi::max_ (1.0f, qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_handful))));
			ternary_77531 = t6;
		}
		else
		{
			ternary_77531 = 1.0f;
		}
		ternary_77530 = ternary_77531;
	}
	n = ternary_77530;
	// VR_AmmoUtil_DelAmmoCountByAmmoId(self, aid, n);
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId (G->self, aid, n);
	// VRSetEntWeaponClip(self, xHand, clip + n);
	qc::VRSetEntWeaponClip (G->self, xHand, clip + n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// VR_Reload_ShellsIn(self, VRGetGunChannel(xHand), n);
	qc::VR_Reload_ShellsIn (G->self, (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), n);
	// VR_Reload_Haptic(self, xHand, 0.08, 70, 0.7);
	qc::VR_Reload_Haptic (G->self, xHand, 0.0799999982f, 70.0f, 0.699999988f);
	// if(ssg)
	if (ssg != 0.0f)
	{
		// self.vr_ssg_loaded = time;
		self.set (&qfields::vr_ssg_loaded, G->time);
	}
	// entity t = spawn(); // (only for the model's index: never sent)
	t = bi::spawn ().ofs ();
	// setmodel(t, n >= 2 ? VR_RELOAD_PAIR : VR_RELOAD_SHELL);
	if (n >= 2.0f)
	{
		ternary_77533 = G->VR_RELOAD_PAIR_;
	}
	else
	{
		ternary_77533 = G->VR_RELOAD_SHELL_;
	}
	bi::setmodel (Ent (t), Str (ternary_77533));
	// collectfx(VRGetOtherHand(xHand), world, QVR_CFX_INTO_GUN, t.modelindex, top, vectoangles(self.ammopouchz * -1));
	t11 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	bi::collectfx (t11, G->world, G->QVR_CFX_INTO_GUN_, E (t)->modelindex, top, bi::vectoangles (self->ammopouchz * -1.0f));
	// remove(t);
	bi::remove (Ent (t));
	// VR_Anim_Event(self, "rounds_in", xHand, "from the pouch"); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event (G->self, qstr::rounds_in, xHand, qstr::from_the_pouch_2);
	// clip + n, size, VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
	t10 = clip + n;
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid);
	qc::VR_Reload_Log (
	    Str (Str (QI (bi::sprintf (qstr::g_into_the_gun_hand_g_2, n, xHand, t10, size, F (OFS_RETURN)).bits ()))));
	// if(clip + n >= size)
	if ((clip + n) >= size)
	{
		// VR_Reload_Sound(self, CHAN_AUTO, "vr/reload_full.wav", 1);
		qc::VR_Reload_Sound (G->self, G->cVR_OffHand, qstr::vr_reload_full_wav, 1.0f);
		// VR_Reload_Haptic(self, xHand, 0.14, 50, 0.9);
		qc::VR_Reload_Haptic (G->self, xHand, 0.140000001f, 50.0f, 0.899999976f);
		// VR_Reload_Log("the gun is full now");
		qc::VR_Reload_Log (qstr::the_gun_is_full_now);
	}
	// };
}

// vr_reload.qc:3278
float VR_Reload_PropAmmoFor (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropAmmoFor);
	int t1 = I (80216); // (read before written on a path: the VM's slot)
	int t0;
	// if(g.classname != "thrown_weapon" || !g.weaponinst || !VR_Reload_ManualForInst(g.weapon, g.weaponinst))
	t0 = QI (QCPP_SNE (E (g_)->classname, qstr::thrown_weapon));
	if (!t0)
	{
		t1 = QI (QCPP_ENOT (E (g_)->weaponinst));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (!qc::VR_Reload_ManualForInst (game::self (), E (g_)->weapon, E (g_)->weaponinst));
	}
	if (QF (t0) || QF (t1))
	{
		// return -1;
		return -1.0f;
	}
	// return WeaponIdToAmmoId(g.weapon, g.weaponflags);
	return qc::WeaponIdToAmmoId (E (g_)->weapon, E (g_)->weaponflags);
}

// vr_reload.qc:3288
float VR_Reload_PropTakes (Ent self, Ent g_, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropTakes);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float w, ternary, t0;
	bool t2;
	// float w = g.weapon;
	w = E (g_)->weapon;
	// if(VR_Reload_PropAmmoFor(g) != r.vr_ammo_aid || r.vr_ammo_front != (VR_Reload_IsFront(w) ? w : 0))
	F (OFS_RETURN) = qc::VR_Reload_PropAmmoFor (g_);
	t0 = F (OFS_RETURN) != E (r)->vr_ammo_aid;
	if (!QI (t0))
	{
		t1 = E (r)->vr_ammo_front;
		t2 = qc::VR_Reload_IsFront (self, w) != 0.0f;
		if (t2)
		{
			ternary = w;
		}
		else
		{
			ternary = 0.0f;
		}
		t1 = t1 != ternary;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(r.vr_ammo_wid)
	if (E (r)->vr_ammo_wid != 0.0f)
	{
		// return r.vr_ammo_wid == w;
		return E (r)->vr_ammo_wid == w;
	}
	// return !VR_Reload_UsesMag(w);
	t0 = !qc::VR_Reload_UsesMag (w);
	return t0;
}

// vr_reload.qc:3304
float VR_Reload_PropRoom (Ent self, Ent g_, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropRoom);
	float t1 = F (80216); // (read before written on a path: the VM's slot)
	float w, t0;
	// float w = g.weapon;
	w = E (g_)->weapon;
	// if(r.vr_ammo_wid)
	if (E (r)->vr_ammo_wid != 0.0f)
	{
		// return (g.weaponflags & QVR_WPNFLAG_NOMAG) != 0;
		return (float)((int)E (g_)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f;
	}
	// sysweap2: the heavy revolver lying shut takes none; lying open (its crane swung out, its record's wi_rv_open) a round
	// dropped into an empty chamber loads as in the hand
	if (w == 31.0f && (E (g_)->weaponinst == G->world || !E (E (g_)->weaponinst)->wi_rv_open))
	{
		return 0.0f;
	}
	// propguns2: a round goes only into an empty chamber (a spent shell in the rest: as in the hand, VR_Revolver_LoadInto)
	if (w == 31.0f)
		return qc::VR_Revolver_Count (E (g_)->weaponinst, 0.0f) > 0.0f;
	// if(w == WID_SUPER_SHOTGUN && !(g.weaponflags & QVR_WPNFLAG_SSG_OPEN) && !AD_Widowmaker(g.weaponinst))
	t0 = w == 5.0f;
	if (QI (t0))
	{
		t1 = !(float)((int)E (g_)->weaponflags & qvr::weaponflags::ssgOpen);
	}
	if ((t0 && t1) && !qc::AD_Widowmaker (self, E (g_)->weaponinst))
	{
		// return FALSE;
		return 0.0f;
	}
	// return g.weaponinst.wi_clip < VR_ClipSizeOf(w, g.weaponinst);
	t0 = E (E (g_)->weaponinst)->wi_clip;
	t0 = t0 < qc::VR_ClipSizeOf (self, w, E (g_)->weaponinst);
	return t0;
}

// vr_reload.qc:3325
float VR_Reload_PropLies (Ent g_, Ent r, float xLoose)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropLies);
	float t1 = F (80216); // (read before written on a path: the VM's slot)
	float most, ternary, t0;
	glm::vec3 v0;
	// if(r.vr_ammo_front == WID_PROXIMITY_GUN || (!r.vr_ammo_front && !xLoose))
	t0 = E (r)->vr_ammo_front == 9.0f;
	if (!QI (t0))
	{
		t1 = (!E (r)->vr_ammo_front) && (!xLoose);
	}
	if (t0 || t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float most = cvar_hget(cvarh_vr_reload_contact_angle);
	most = qbi::cvar_hget (G->cvarh_vr_reload_contact_angle);
	// if(r.vr_ammo_front)
	if (E (r)->vr_ammo_front != 0.0f)
	{
		// most = xLoose ? max(most, cvar_hget(cvarh_vr_reload_front_angle)) : cvar_hget(cvarh_vr_reload_front_angle);
		if (xLoose != 0.0f)
		{
			t0 = qbi::max_ (most, qbi::cvar_hget (G->cvarh_vr_reload_front_angle));
			ternary = t0;
		}
		else
		{
			ternary = qbi::cvar_hget (G->cvarh_vr_reload_front_angle);
		}
		most = ternary;
	}
	// most = max(0, min(89, most));
	most = qbi::max_ (0.0f, qbi::min_ (89.0f, most));
	// return VR_Reload_RoundAxis(r) * normalize(g.loadportaxis) >= cos(most * 0.0174533);
	v0 = qc::VR_Reload_RoundAxis (r);
	t0 = qdot (v0, qbi::normalize (E (g_)->loadportaxis));
	t0 = t0 >= qbi::cos (most * 0.0174532998f);
	return t0;
}

// vr_reload.qc:3345
void VR_Reload_PropSlide (Ent g_, Ent r, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropSlide);
	// if(r.vr_ammo_wid)
	if (E (r)->vr_ammo_wid != 0.0f)
	{
		// return;
		return;
	}
	// collectfx(xHand, g, QVR_CFX_INTO_PROP, r.modelindex, r.origin, r.angles);
	bi::collectfx (xHand, g_, G->QVR_CFX_INTO_PROP_, E (r)->modelindex, E (r)->origin, E (r)->angles);
	// };
}

// vr_reload.qc:3356
float VR_Reload_IntoProp (Ent g_, Ent r, Ent xBy, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_IntoProp);
	float w, n, clip, t0;
	int how, ternary;
	// float w = g.weapon;
	w = E (g_)->weapon;
	// float n = r.vr_ammo_count;
	n = E (r)->vr_ammo_count;
	// string how = xBy ? "from a hand" : "a loose round by contact";
	if (xBy)
	{
		ternary = qstr::from_a_hand.id ();
	}
	else
	{
		ternary = qstr::a_loose_round_by_contact_2.id ();
	}
	how = ternary;
	// if(r.vr_ammo_wid)
	t0 = E (r)->vr_ammo_wid != 0.0f;
	if (QI (t0))
	{
		// n = min(n, VR_ClipSizeOf(w, g.weaponinst));
		n = qbi::min_ (n, qc::VR_ClipSizeOf (game::self (), w, E (g_)->weaponinst));
		// if(xBy && r.vr_ammo_count > n)
		if (xBy)
		{
			t0 = E (r)->vr_ammo_count > n;
		}
		if (xBy.bits () && t0)
		{
			// VR_AmmoUtil_AddAmmoCountByAmmoId(xBy, r.vr_ammo_aid, r.vr_ammo_count - n);
			qc::VR_AmmoUtil_AddAmmoCountByAmmoId (xBy, E (r)->vr_ammo_aid, E (r)->vr_ammo_count - n);
		}
		// g.weaponinst.wi_clip = n;
		E (g_)->weaponinst.set (&qfields::wi_clip, n);
		// g.weaponflags = g.weaponflags - (g.weaponflags & QVR_WPNFLAG_NOMAG);
		t0 = E (g_)->weaponflags - (float)((int)E (g_)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		g_.set (&qfields::weaponflags, t0);
		// VR_Reload_Sound(g, CHAN_AUTO, "vr/reload_mag_in.wav", 1);
		qc::VR_Reload_Sound (g_, G->cVR_OffHand, qstr::vr_reload_mag_in_wav, 1.0f);
		// VR_Reload_Log(sprintf("%s seated in the %s lying about (%s): it holds %g", VR_Reload_Desc(r), g.netname, how, n));
		I (OFS_RETURN) = qc::VR_Reload_Desc (r).id ();
		qc::VR_Reload_Log (Str (Str (
		    QI (bi::sprintf (qstr::s_seated_in_the_s_lying, F (OFS_RETURN), E (g_)->netname.bits (), how, n).bits ()))));
		// r.vr_ammo_count = 0;
		r.set (&qfields::vr_ammo_count, 0.0f);
		// else
		// float clip = g.weaponinst.wi_clip;
	}
	else
	{
		clip = E (E (g_)->weaponinst)->wi_clip;
		// n = min(n, VR_ClipSizeOf(w, g.weaponinst) - clip);
		t0 = qc::VR_ClipSizeOf (game::self (), w, E (g_)->weaponinst) - clip;
		n = qbi::min_ (n, t0);
		// propguns2 (his VR note 2026-12-04 17:17: rounds loaded into a revolver prop "are not going into the cylinder, and
		// the cylinder still appears empty"): the heavy revolver's rounds go into its empty chambers (its record's
		// .wi_rv, what every view of it draws: revolverRecordByte), not only its count
		if (w == 31.0f)
			n = qbi::min_ (n, qc::VR_Revolver_Count (E (g_)->weaponinst, 0.0f));
		// g.weaponinst.wi_clip = clip + n;
		E (g_)->weaponinst.set (&qfields::wi_clip, clip + n);
		if (w == 31.0f)
			qc::VR_Revolver_Sync (E (g_)->weaponinst, clip + n);
		// r.vr_ammo_count = r.vr_ammo_count - n;
		r.set (&qfields::vr_ammo_count, E (r)->vr_ammo_count - n);
		// VR_Reload_ShellsIn(g, CHAN_AUTO, n);
		qc::VR_Reload_ShellsIn (g_, G->cVR_OffHand, n);
		// VR_Reload_Log(sprintf("%g into the %s lying about (%s): its magazine %g of %g", n, g.netname, how, clip + n,
		t0 = clip + n;
		// VR_ClipSizeOf(w, g.weaponinst)));
		F (OFS_RETURN) = qc::VR_ClipSizeOf (game::self (), w, E (g_)->weaponinst);
		qc::VR_Reload_Log (Str (Str (QI (
		    bi::sprintf (qstr::g_into_the_s_lying_about, n, E (g_)->netname.bits (), how, t0, F (OFS_RETURN)).bits ()))));
		// if(clip + n >= VR_ClipSizeOf(w, g.weaponinst))
		t0 = clip + n;
		t0 = t0 >= qc::VR_ClipSizeOf (game::self (), w, E (g_)->weaponinst);
		if (QI (t0))
		{
			// VR_Reload_Sound(g, CHAN_AUTO, "vr/reload_full.wav", 1);
			qc::VR_Reload_Sound (g_, G->cVR_OffHand, qstr::vr_reload_full_wav, 1.0f);
		}
		// if(xBy)
	}
	if (xBy)
	{
		// VR_Reload_Haptic(xBy, xHand, 0.06, 150, 0.9); // (the round pushed home)
		qc::VR_Reload_Haptic (xBy, xHand, 0.0599999987f, 150.0f, 0.899999976f);
	}
	// if(r.vr_ammo_count > 0)
	if (E (r)->vr_ammo_count > 0.0f)
	{
		// VR_Reload_SetModel(r); // (a pair's other shell, still in the fingers, or lying)
		qc::VR_Reload_SetModel (r);
		// VR_Reload_PropSlide(g, r, xHand);
		qc::VR_Reload_PropSlide (g_, r, xHand);
		// return FALSE;
		return 0.0f;
	}
	// VR_Reload_PropSlide(g, r, xHand);
	qc::VR_Reload_PropSlide (g_, r, xHand);
	// if(xBy)
	if (xBy)
	{
		// VR_Hand_Release(xBy, xHand, "reload");
		qc::VR_Hand_Release (xBy, xHand, qstr::reload);
		// r.carry_player = world;
		r.set (&qfields::carry_player, G->world);
	}
	// remove(r);
	bi::remove (r);
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:3413
void VR_Reload_PropRound (Ent g_, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropRound);
	float t1 = F (77512); // (read before written on a path: the VM's slot)
	float radius, within, d, lenient, side;
	int t0;
	glm::vec3 port, v0;
	// vector port = g.loadportpos;
	port = E (g_)->loadportpos;
	// float radius = VR_Reload_PortRadiusOf(g.weapon, g.weaponinst);
	radius = qc::VR_Reload_PortRadiusOf (game::self (), E (g_)->weapon, E (g_)->weaponinst);
	// float within = radius + VR_Reload_MagRadius(r.vr_ammo_wid);
	within = radius + qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid);
	// sysweap2 (one loader for guns nobody holds, systems audit B top 6): a round or magazine in a hand is that hand's:
	// its frame loads it into a gun not in his hands by the in-hand code with that gun on his other hand (VR_Reload_HeldFrame:
	// reloadFreeSeat, reloadFreeRound; FreeGunOnHand), not here; only a loose one (dropped, thrown) loads by contact below
	if (E (r)->carry_player)
	{
		return;
	}
	// if(!cvar_hget(cvarh_vr_reload_contact) || r.fg_state == 1 ||
	t0 = QI (!qbi::cvar_hget (G->cvarh_vr_reload_contact));
	if (!t0)
	{
		t1 = E (r)->fg_state == 1.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		// time < r.vr_ammo_fresh_at + max(0, cvar_hget(cvarh_vr_reload_eject_cooldown)))
		t1 = E (r)->vr_ammo_fresh_at;
		t1 = t1 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_eject_cooldown));
		t1 = G->time < t1;
	}
	if (QF (t0) || t1)
	{
		// return; // (just out of a held gun: not into one lying under it at once)
		return;
	}
	// if(VR_Reload_PropAmmoFor(g) != r.vr_ammo_aid)
	F (OFS_RETURN) = qc::VR_Reload_PropAmmoFor (g_);
	if (F (OFS_RETURN) != E (r)->vr_ammo_aid)
	{
		// return; // (the wrong ammo: VR_Reload_PropTakes below would say no; skips the distance work)
		return;
	}
	// float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
	t0 = QI (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_contact_leniency)));
	t0 = QI (QF (t0) * qc::VRMetersToUnits ());
	lenient = QF (t0) / 100.0f;
	// d = VR_Reload_LooseDist(r, port);
	d = qc::VR_Reload_LooseDist (r, port);
	// float side = (VR_Reload_RoundRef(r) - port) * g.loadportface;
	v0 = qc::VR_Reload_RoundRef (r) - port;
	side = qdot (v0, E (g_)->loadportface);
	// if(d <= within + 2 * lenient && side >= -0.5 * radius && VR_Reload_PropTakes(g, r) && VR_Reload_PropRoom(g, r) &&
	t0 = QI (d <= (within + (2.0f * lenient)));
	if (t0)
	{
		t1 = side >= (-0.5f * radius);
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_Reload_PropTakes (game::self (), g_, r);
	}
	t0 = QI (QF (t0) && F (OFS_RETURN));
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_Reload_PropRoom (game::self (), g_, r);
	}
	t0 = QI (QF (t0) && F (OFS_RETURN));
	if (t0)
	{
		// VR_Reload_PropLies(g, r, TRUE))
		F (OFS_RETURN) = qc::VR_Reload_PropLies (g_, r, G->TRUE_);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// r.vr_ammo_passgun = g; // (through its collision, which may cover the port: the engine's preSolve)
		r.set (&qfields::vr_ammo_passgun, g_);
		// if(d <= within + lenient)
		if (d <= (within + lenient))
		{
			// VR_Reload_IntoProp(g, r, world, 0);
			qc::VR_Reload_IntoProp (g_, r, G->world, 0.0f);
		}
		// };
	}
}

// vr_reload.qc:3484
void VR_Reload_PropsFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropsFrame);
	float t1 = F (80216); // (read before written on a path: the VM's slot)
	float open, ssgOpen, ternary, t0;
	int r, g_, nextGun, next;
	// if(vr_reload_props_time == time)
	if (G->vr_reload_props_time == G->time)
	{
		// return;
		return;
	}
	// vr_reload_props_time = time;
	G->vr_reload_props_time = G->time;
	// entity r = VR_Reload_NextRound(world);
	r = qc::VR_Reload_NextRound (G->world).ofs ();
	// if(!r || !VR_Reload_Immersive())
	t0 = QCPP_ENOT (r);
	if (!QI (t0))
	{
		t1 = !qc::VR_Reload_Immersive ();
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// while(r)
	for (;;)
	{
		frame.loop ();
		if (!r)
			break;
		// r.vr_ammo_passgun = world; // (set again below while it is at one)
		Ent (r).set (&qfields::vr_ammo_passgun, G->world);
		// r = VR_Reload_NextRound(r);
		r = qc::VR_Reload_NextRound (Ent (r)).ofs ();
	}
	// }
	// float open = cvar_hget(cvarh_vr_reload_ssg_open_angle);
	open = qvr::reloadgeometry::openAngle (qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle));
	// entity g = find(world, classname, "thrown_weapon");
	g_ = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(g)
	for (;;)
	{
		frame.loop ();
		if (!g_)
			break;
		// entity nextGun = find(g, classname, "thrown_weapon");
		nextGun = bi::find (Ent (g_), fld::classname, qstr::thrown_weapon).ofs ();
		// float ssgOpen = g.weapon == WID_SUPER_SHOTGUN && (g.weaponflags & QVR_WPNFLAG_SSG_OPEN);
		t0 = E (g_)->weapon == 5.0f;
		if (QI (t0))
		{
			t1 = (float)((int)E (g_)->weaponflags & qvr::weaponflags::ssgOpen);
		}
		ssgOpen = t0 && t1;
		// if(VR_Reload_PropAmmoFor(g) >= 0 && loadportof(g, ssgOpen ? open : 0))
		t0 = qc::VR_Reload_PropAmmoFor (Ent (g_)) >= 0.0f;
		if (QI (t0))
		{
			t1 = ssgOpen != 0.0f;
			if (QI (t1))
			{
				ternary = open;
			}
			else if (E (g_)->weapon == 31.0f && E (g_)->weaponinst != G->world && E (E (g_)->weaponinst)->wi_rv_open)
			{
				ternary = revolverOpenAngle; // (sysweap2: an open revolver's port its swung-out cylinder's)
			}
			else
			{
				ternary = 0.0f;
			}
			bi::loadportof (Ent (g_), ternary);
		}
		if (t0 && F (OFS_RETURN))
		{
			// r = VR_Reload_NextRound(world);
			r = qc::VR_Reload_NextRound (G->world).ofs ();
			// while(r)
			for (;;)
			{
				frame.loop ();
				if (!r)
					break;
				// entity next = VR_Reload_NextRound(r);
				next = qc::VR_Reload_NextRound (Ent (r)).ofs ();
				// VR_Reload_PropRound(g, r);
				qc::VR_Reload_PropRound (Ent (g_), Ent (r));
				// r = next;
				r = next;
			}
			// }
		}
		// g = nextGun;
		g_ = nextGun;
	}
	// }
	// };
}

// vr_reload.qc:3523
void VR_Reload_LevelEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LevelEnd);
	float h, hand, ternary;
	int r;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// float hand = h ? cVR_MainHand : cVR_OffHand;
		if (h != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// entity r = VR_Carry_Held(self, hand);
		r = qc::VR_Carry_Held (G->self, hand).ofs ();
		// if(r != world && VR_Reload_IsRound(r))
		if (r != G->world.ofs () && qc::VR_Reload_IsRound (Ent (r)))
		{
			// VR_Reload_Refund(self, r, hand);
			qc::VR_Reload_Refund (G->self, Ent (r), hand);
		}
		// }
		h = h + 1.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Reload_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_Precache ();
	QCPP_DONEG ();
}
void VR_Reload_Immersive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_Immersive ();
}
void VR_Reload_ImmersiveFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_ImmersiveFor (F (OFS_PARM0));
}
void VR_Reload_ImmersiveForInst ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_ImmersiveForInst (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_UsesMag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_UsesMag (F (OFS_PARM0));
}
void VR_Reload_IsFront ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_IsFront (game::self (), F (OFS_PARM0));
}
void VR_Reload_ManualForInst ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_ManualForInst (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_ManualFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_ManualFor (F (OFS_PARM0));
}
void VR_Reload_ManualInHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_ManualInHand (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Reload_SsgIsOpen ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_SsgIsOpen (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Reload_SsgBreaks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_SsgBreaks (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Reload_SsgSpentOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_SsgSpentOf (F (OFS_PARM0));
}
void VR_Reload_SsgFired ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SsgFired (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Reload_MagModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_MagModel (F (OFS_PARM0)).id ();
}
void VR_Reload_MagIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_MagIn (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Reload_AmmoFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_AmmoFor (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Reload_AmmoByMag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_AmmoByMag (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Reload_KindAid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_KindAid (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Reload_GunTakesAid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_GunTakesAid (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Reload_TakeKind ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TakeKind (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Reload_PouchLeftHalf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchLeftHalf (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Reload_HasMagBox ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_HasMagBox (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Reload_MagBoxPos ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_MagBoxPos (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Reload_MagBoxUp ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_MagBoxUp (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Reload_MagDist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_MagDist (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Reload_MagLineDist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_MagLineDist (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_Reload_Haptic ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_Haptic (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Reload_Sound ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_Sound (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Reload_ShellInSound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_ShellInSound ().id ();
}
void VR_Reload_SecondShellThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SecondShellThink (game::self ());
	QCPP_DONEG ();
}
void VR_Reload_ShellsIn ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_ShellsIn (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Reload_Log ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_Log (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Reload_AmmoChanged ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_AmmoChanged (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Reload_IsRound ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_IsRound (Ent (I (OFS_PARM0)));
}
void VR_Reload_MagEmpty ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_MagEmpty (Ent (I (OFS_PARM0)));
}
void VR_Reload_NextRound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_NextRound (Ent (I (OFS_PARM0))).ofs ();
}
void VR_Reload_Desc ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_Desc (Ent (I (OFS_PARM0))).id ();
}
void VR_Reload_AtPouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_AtPouch (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Reload_MagNailFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_MagNailFrame (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Reload_SetModel ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SetModel (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Reload_IsSpentMag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_IsSpentMag (Ent (I (OFS_PARM0)));
}
void VR_Reload_RefundFits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_RefundFits (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Reload_Refund ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_Refund (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Reload_RoundUse ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_RoundUse ();
	QCPP_DONEG ();
}
void VR_Reload_Impact ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_Impact (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_Lose ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_Lose (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Reload_CellSparks ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_CellSparks (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_Reload_SmokerName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_SmokerName (Ent (I (OFS_PARM0))).id ();
}
void VR_Reload_CellSpent ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_CellSpent (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Reload_CellSmoke ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_CellSmoke (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Reload_RoundThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_RoundThink (game::self ());
	QCPP_DONEG ();
}
void VR_Reload_MakeRoom ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_MakeRoom ();
	QCPP_DONEG ();
}
void VR_Reload_RoundBoom ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_RoundBoom ();
	QCPP_DONEG ();
}
void VR_Reload_MakeRound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_MakeRound (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4))
	                     .ofs ();
}
void VR_Reload_MarkFresh ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_MarkFresh (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Reload_SeatedMagAngles ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_SeatedMagAngles (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Reload_MagOutWay ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_MagOutWay (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Reload_MagFly ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_MagFly (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Reload_Eject ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_Eject (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), Str (I (OFS_PARM4)))
	                     .ofs ();
}
void VR_Reload_MagOutVel ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_MagOutVel (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Reload_MagOutRelease ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_MagOutRelease (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Reload_MagOutStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_MagOutStart (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Reload_EjectOut ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_EjectOut (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_Reload_MagOutFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_MagOutFrame (game::self ());
	QCPP_DONEG ();
}
void VR_Reload_SeatMagInto ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SeatMagInto (F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Reload_SeatMag ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SeatMag (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Reload_PortRadius ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PortRadius (F (OFS_PARM0));
}
void VR_Reload_PortRadiusOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PortRadiusOf (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_PortRadiusIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PortRadiusIn (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Reload_MagRadius ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_MagRadius (F (OFS_PARM0));
}
void VR_Reload_MagRef ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_MagRef (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Reload_MagFits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_MagFits (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
}
void VR_Reload_MagAtWell ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_MagAtWell (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_KindOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_KindOf (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Reload_Corded ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_Corded (F (OFS_PARM0));
}
void VR_Reload_PlayerFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_PlayerFrame ();
	QCPP_DONEG ();
}
void VR_Reload_PouchKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchKind (F (OFS_PARM0));
}
void VR_Reload_Take ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_Take (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_LetGo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_LetGo (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_IsAmmoBox ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_IsAmmoBox (Ent (I (OFS_PARM0)));
}
void VR_Reload_PouchTakesBox ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchTakesBox (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_HitFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_HitFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_SnapRate ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_SnapRate (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Reload_MagFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_MagFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_SsgSetToggled ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SsgSetToggled (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Reload_SsgBreak ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SsgBreak (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Reload_SsgClose ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SsgClose (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Reload_SsgHit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_SsgHit (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Reload_SsgFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SsgFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_GrabCandidate ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_GrabCandidate (F (OFS_PARM0));
}
void VR_Reload_SsgFrameWhere ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SsgFrameWhere (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_HandFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_HandFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_RoundRef ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_RoundRef (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Reload_FrontFits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_FrontFits (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_FrontLiesWithin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_FrontLiesWithin (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Reload_FrontLies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_FrontLies (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_LoadInto ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_LoadInto (F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Reload_Load ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_Load (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_HeldFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_HeldFrame (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_RoundAxis ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_RoundAxis (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Reload_LooseFits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_LooseFits (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Reload_LooseDist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_LooseDist (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Reload_FreshLeft ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_FreshLeft (game::self (), Ent (I (OFS_PARM0)));
}
void VR_Reload_LooseFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_LooseFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_PouchDist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchDist (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Reload_PouchCatchFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_PouchCatchFrame ();
	QCPP_DONEG ();
}
void VR_Reload_PouchOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchOn (F (OFS_PARM0));
}
void VR_Reload_PouchContact ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchContact (F (OFS_PARM0));
}
void VR_Reload_PouchMagCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchMagCount (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Reload_PouchMagTop ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_PouchMagTop (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VR_Reload_PouchMagDist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchMagDist (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Reload_PouchReach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchReach (F (OFS_PARM0));
}
void VR_Reload_PouchNearHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchNearHand ();
}
void VR_Reload_PouchCos ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PouchCos (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Reload_PouchFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_PouchFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_PropAmmoFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PropAmmoFor (Ent (I (OFS_PARM0)));
}
void VR_Reload_PropTakes ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PropTakes (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Reload_PropRoom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PropRoom (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Reload_PropLies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_PropLies (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Reload_PropSlide ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_PropSlide (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Reload_IntoProp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_IntoProp (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_Reload_PropRound ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_PropRound (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Reload_PropsFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_PropsFrame ();
	QCPP_DONEG ();
}
void VR_Reload_LevelEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_LevelEnd ();
	QCPP_DONEG ();
}
} // namespace qct
