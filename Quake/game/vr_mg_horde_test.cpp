// vr_mg_horde_test.cpp -- the game code of QuakeC's vr_mg_horde_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "gview/vr_mg_horde_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int ammo_shells = 54;
constexpr int MGH_category = 1989;
constexpr int attack_finished = 475;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int remove = 14;
constexpr int nextent = 41;
constexpr int cvar_set = 49;
constexpr int localcmd = 39;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MGH_Report = 4743;
constexpr int MGH_Unit = 4744;
constexpr int MGH_KillWave = 4745;
constexpr int MGH_TestMonitor = 4746;
constexpr int MGH_TestFrame = 4747;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_horde_test.qc:3
void MGH_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Report, 4);
	float t0;
	int p;
	// entity p=VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// dprint(sprintf("mghordetest: map %s active %g wave %g waiting %g live %g\n",mapname,MGH_Active(),MGH_horde_ent.wave,MGH_horde_ent.wait,MGH_HordeGetMonstersAlive
	t0 = qc::MGH_Active();
	F(OFS_RETURN) = qc::MGH_HordeGetMonstersAlive();
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61559, "mghordetest: map %s active %g wave %g waiting %g live %g\n"), G->mapname, t0, E(G->MGH_horde_ent)->wave, E(G->MGH_horde_ent)->wait, F(OFS_RETURN)));
	// dprint(sprintf("mghordetest: squads %g/%g/%g keys %g/%g spawned %g\n",MGH_horde_ent.fodder,MGH_horde_ent.elites,MGH_horde_ent.bosses,MGH_keys_silver,MGH_keys_go
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61560, "mghordetest: squads %g/%g/%g keys %g/%g spawned %g\n"), E(G->MGH_horde_ent)->fodder, E(G->MGH_horde_ent)->elites, E(G->MGH_horde_ent)->bosses, G->MGH_keys_silver, G->MGH_keys_gold, G->MGH_key_spawned));
	// dprint(sprintf("mghordetest: player health %g max %g hunger %g time %g shells %g armor %g\n",p.health,p.max_health,p.MGH_hunger_time,time,p.ammo_shells,p.armorv
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61561, "mghordetest: player health %g max %g hunger %g time %g shell..."), E(p)->health, E(p)->max_health, E(p)->MGH_hunger_time, G->time, E(p)->ammo_shells, E(p)->armorvalue));
	// dprint(sprintf("mghordetest: hands weapons %g/%g clips %g/%g ids %g/%g\n",p.weapon,p.weapon2,p.weaponinst.wi_clip,p.weaponinst2.wi_clip,p.weaponinst.wi_uid,p.we
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61562, "mghordetest: hands weapons %g/%g clips %g/%g ids %g/%g\n"), E(p)->weapon, E(p)->weapon2, E(E(p)->weaponinst)->wi_clip, E(E(p)->weaponinst2)->wi_clip, E(E(p)->weaponinst)->wi_uid, E(E(p)->weaponinst2)->wi_uid));
	// dprint(sprintf("mghordetest: flashlight %g holster clips %g/%g/%g/%g/%g/%g\n",p.vr_flashlight_state,p.holsterweaponinst0.wi_clip,p.holsterweaponinst1.wi_clip,p.
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61563, "mghordetest: flashlight %g holster clips %g/%g/%g/%g/%g/%g\n"), E(p)->vr_flashlight_state, E(E(p)->holsterweaponinst0)->wi_clip, E(E(p)->holsterweaponinst1)->wi_clip, E(E(p)->holsterweaponinst2)->wi_clip, E(E(p)->holsterweaponinst3)->wi_clip, E(E(p)->holsterweaponinst4)->wi_clip, E(E(p)->holsterweaponinst5)->wi_clip));
	// dprint(sprintf("mghordetest: holster ids %g/%g/%g/%g/%g/%g\n",p.holsterweaponinst0.wi_uid,p.holsterweaponinst1.wi_uid,p.holsterweaponinst2.wi_uid,p.holsterweapo
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61564, "mghordetest: holster ids %g/%g/%g/%g/%g/%g\n"), E(E(p)->holsterweaponinst0)->wi_uid, E(E(p)->holsterweaponinst1)->wi_uid, E(E(p)->holsterweaponinst2)->wi_uid, E(E(p)->holsterweaponinst3)->wi_uid, E(E(p)->holsterweaponinst4)->wi_uid, E(E(p)->holsterweaponinst5)->wi_uid));
	// };
}

// vr_mg_horde_test.qc:13
void MGH_Unit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Unit, 5);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t2 = F(86275); // (read before written on a path: the VM's slot)
	float savedflags, before, w, w2, id, id2;
	int caller, p, manager, point, m, sp, item, rewardspawn, reward, power, runetest, t0;
	glm::vec3 pos;
	// entity caller=self, p=VR_Player(), manager=MGH_horde_ent;
	caller = G->self.ofs ();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	manager = G->MGH_horde_ent.ofs ();
	// VR_Test_Begin("mghordetest");
	qc::VR_Test_Begin(QSTR(61565, "mghordetest"));
	// manager.nextthink=0; manager.think=SUB_Null;
	Ent (manager).set (&qfields::nextthink, 0.0f);
	Ent (manager).set (&qfields::think, G->SUB_Null);
	// vector pos=p.origin; float savedflags=serverflags;
	pos = E(p)->origin;
	savedflags = G->serverflags;
	// entity point=spawn(); self=point; point.classname="info_monster_start"; setorigin(point,p.origin); info_monster_start();
	point = QBUILTINI(qb::spawn);
	G->self = Ent (point);
	Ent (point).set (&qfields::classname, game::Str (QSTR(55692, "info_monster_start")));
	QBUILTIN(qb::setorigin, point, E(p)->origin);
	qc::info_monster_start();
	// VR_Test_Check(MGH_CheckBlockedSpawn(point),"living player blocks overlapping normal spawn");
	qc::VR_Test_Check(qc::MGH_CheckBlockedSpawn(point), QSTR(61566, "living player blocks overlapping normal spawn"));
	// setorigin(point,p.origin+'0 0 1024'); VR_Test_Check(!MGH_CheckBlockedSpawn(point),"vertical separation permits spawn");
	QBUILTIN(qb::setorigin, point, E(p)->origin + glm::vec3(0.0f, 0.0f, 1024.0f));
	qc::VR_Test_Check(float(!qc::MGH_CheckBlockedSpawn(point)), QSTR(61570, "vertical separation permits spawn"));
	// point.spawnflags=2; setorigin(point,p.origin); VR_Test_Check(!MGH_CheckBlockedSpawn(point),"authored bypass permits occupied spawn");
	Ent (point).set (&qfields::spawnflags, 2.0f);
	QBUILTIN(qb::setorigin, point, E(p)->origin);
	qc::VR_Test_Check(float(!qc::MGH_CheckBlockedSpawn(point)), QSTR(61571, "authored bypass permits occupied spawn"));
	// point.spawnflags=0; MGH_monster_start_use(); VR_Test_Check(point.spawnflags & 1,"target toggles spawn disabled"); MGH_monster_start_use(); VR_Test_Check(!(point
	Ent (point).set (&qfields::spawnflags, 0.0f);
	qc::MGH_monster_start_use();
	qc::VR_Test_Check((float)((int)E(point)->spawnflags & (int)1.0f), QSTR(61572, "target toggles spawn disabled"));
	qc::MGH_monster_start_use();
	qc::VR_Test_Check(float(!(float)((int)E(point)->spawnflags & (int)1.0f)), QSTR(61573, "target toggles spawn enabled"));
	QBUILTIN(qb::remove, point);
	// float before=total_monsters;
	before = G->total_monsters;
	// self=manager; entity m=MGH_SpawnMonster("wizard",p.origin+'256 0 160','0 0 0'); self=m; MGH_MonsterStart();
	G->self = Ent (manager);
	m = qc::MGH_SpawnMonster(QSTR(55676, "wizard"), E(p)->origin + glm::vec3(256.0f, 0.0f, 160.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	G->self = Ent (m);
	qc::MGH_MonsterStart();
	// VR_Test_Check(m.classname=="monster_wizard" && (m.flags & FL_FLY) && m.max_health==80,"flying squad uses native VR scrag constructor");
	t0 = QI(QCPP_SEQ(E(m)->classname, QSTR(53633, "monster_wizard")));
	if (t0)
	{
		t1 = (float)((int)E(m)->flags & (int)G->TRUE_);
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(m)->max_health == 80.0f;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61577, "flying squad uses native VR scrag constructor"));
	// VR_Test_Check(m.enemy==p && m.think==FoundTarget,"spawned scrag targets living player"); remove(m);
	t0 = QI(E(m)->enemy.ofs () == p);
	if (t0)
	{
		t1 = E(m)->think == G->FoundTarget;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61578, "spawned scrag targets living player"));
	QBUILTIN(qb::remove, m);
	// self=manager; m=MGH_SpawnMonster("shambler",p.origin+'256 0 0','0 0 0'); self=m; MGH_MonsterStart();
	G->self = Ent (manager);
	m = qc::MGH_SpawnMonster(QSTR(55683, "shambler"), E(p)->origin + glm::vec3(256.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	G->self = Ent (m);
	qc::MGH_MonsterStart();
	// VR_Test_Check(m.classname=="monster_shambler" && m.max_health==600 && m.th_die==sham_die,"boss uses native VR shambler constructor"); remove(m);
	t0 = QI(QCPP_SEQ(E(m)->classname, QSTR(53630, "monster_shambler")));
	if (t0)
	{
		t1 = E(m)->max_health == 600.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(m)->th_die == G->sham_die;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61579, "boss uses native VR shambler constructor"));
	QBUILTIN(qb::remove, m);
	// self=manager; m=MGH_SpawnMonster("enforcer",p.origin+'256 0 0','0 0 0'); self=m; MGH_MonsterStart();
	G->self = Ent (manager);
	m = qc::MGH_SpawnMonster(QSTR(55673, "enforcer"), E(p)->origin + glm::vec3(256.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	G->self = Ent (m);
	qc::MGH_MonsterStart();
	// VR_Test_Check(m.classname=="monster_enforcer" && m.max_health==80 && m.th_missile==enf_atk1,"ranged squad uses native VR enforcer constructor"); remove(m);
	t0 = QI(QCPP_SEQ(E(m)->classname, QSTR(53646, "monster_enforcer")));
	if (t0)
	{
		t1 = E(m)->max_health == 80.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(m)->th_missile == G->enf_atk1;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61580, "ranged squad uses native VR enforcer constructor"));
	QBUILTIN(qb::remove, m);
	// VR_Test_Check(total_monsters==before+3,"native spawns count once each");
	qc::VR_Test_Check(float(G->total_monsters == (before + 3.0f)), QSTR(61581, "native spawns count once each"));
	// MGH_keys_silver=0; MGH_keys_gold=0;
	G->MGH_keys_silver = 0.0f;
	G->MGH_keys_gold = 0.0f;
	// MGH_horde_key_give(IT_KEY1); MGH_horde_key_give(IT_KEY1);
	qc::MGH_horde_key_give(G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	qc::MGH_horde_key_give(G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// VR_Test_Check(MGH_keys_silver==2 && VR_ItemUtil_EntHasItem(p,IID_KEY1),"two shared silver currency pickups");
	t0 = QI(G->MGH_keys_silver == 2.0f);
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ItemUtil_EntHasItem(p, G->AID_LAVA_NAILS_);
	}
	qc::VR_Test_Check(float(QF(t0) && F(OFS_RETURN)), QSTR(61582, "two shared silver currency pickups"));
	// MGH_horde_key_spend(IT_KEY1); VR_Test_Check(MGH_keys_silver==1 && VR_ItemUtil_EntHasItem(p,IID_KEY1),"spending retains last available key bit");
	qc::MGH_horde_key_spend(G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	t0 = QI(G->MGH_keys_silver == 1.0f);
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ItemUtil_EntHasItem(p, G->AID_LAVA_NAILS_);
	}
	qc::VR_Test_Check(float(QF(t0) && F(OFS_RETURN)), QSTR(61583, "spending retains last available key bit"));
	// MGH_horde_key_spend(IT_KEY1); MGH_horde_key_spend(IT_KEY1);
	qc::MGH_horde_key_spend(G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	qc::MGH_horde_key_spend(G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// VR_Test_Check(MGH_keys_silver==0 && !VR_ItemUtil_EntHasItem(p,IID_KEY1),"last key clears shared bit without underflow");
	t0 = QI(G->MGH_keys_silver == 0.0f);
	if (t0)
	{
		t1 = !qc::VR_ItemUtil_EntHasItem(p, G->AID_LAVA_NAILS_);
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61584, "last key clears shared bit without underflow"));
	// entity sp=spawn(); self=sp; setorigin(sp,p.origin+'64 0 0'); MGH_SpawnAmmo();
	sp = QBUILTINI(qb::spawn);
	G->self = Ent (sp);
	QBUILTIN(qb::setorigin, sp, E(p)->origin + glm::vec3(64.0f, 0.0f, 0.0f));
	qc::MGH_SpawnAmmo();
	// entity item=nextent(world); while(item && item.MGH_pickup_spawn!=sp) item=nextent(item);
	item = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (item)
		{
			t0 = QI(E(item)->MGH_pickup_spawn.ofs () != sp);
		}
		t0 = QI(QF(item) && QF(t0));
		if (!t0) break;
		item = QBUILTINI(qb::nextent, item);
	}
	// float w=p.weapon,w2=p.weapon2,id=p.weaponinst.wi_uid,id2=p.weaponinst2.wi_uid;
	w = E(p)->weapon;
	w2 = E(p)->weapon2;
	id = E(E(p)->weaponinst)->wi_uid;
	id2 = E(E(p)->weaponinst2)->wi_uid;
	// p.ammo_shells=p.ammo_nails=p.ammo_rockets=p.ammo_cells=0;
	Ent (p).set (&qfields::ammo_cells, 0.0f);
	Ent (p).set (&qfields::ammo_rockets, 0.0f);
	Ent (p).set (&qfields::ammo_nails, 0.0f);
	t0 = QCPP_ADDRESS(p, fld::ammo_shells, 347057);
	QCPP_STOREP(t0, I(616));
	// VR_Test_Check(item && item.carry_use==MGH_horde_ammo_touch && (item.flags & FL_FORCEGRABBABLE),"spawned ammunition has physical VR box interface");
	if (item)
	{
		t0 = QI(E(item)->carry_use == G->MGH_horde_ammo_touch);
	}
	t0 = QI(QF(item) && QF(t0));
	if (t0)
	{
		t1 = (float)((int)E(item)->flags & (int)G->FL_FORCEGRABBABLE_);
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61588, "spawned ammunition has physical VR box interface"));
	// self=item; other=p; item.carry_use();
	G->self = Ent (item);
	G->other = Ent (p);
	QCALLD(E(item)->carry_use);
	// VR_Test_Check(p.ammo_shells+p.ammo_nails+p.ammo_rockets+p.ammo_cells>0 && sp.think==MGH_SpawnAmmo && sp.nextthink==time+20,"shared ammo awards reserve and sched
	t0 = QI(E(p)->ammo_shells + E(p)->ammo_nails);
	t0 = QI(QF(t0) + E(p)->ammo_rockets);
	t1 = E(p)->ammo_cells;
	t0 = QI((QF(t0) + t1) > 0.0f);
	if (t0)
	{
		t1 = E(sp)->think == G->MGH_SpawnAmmo;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t2 = G->time + 20.0f;
		t1 = E(sp)->nextthink == t2;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61589, "shared ammo awards reserve and schedules source 20-second re..."));
	// VR_Test_Check(p.weapon==w && p.weapon2==w2 && p.weaponinst.wi_uid==id && p.weaponinst2.wi_uid==id2,"shared ammo preserves both hand weapons and IDs"); remove(sp
	t0 = QI(E(p)->weapon == w);
	if (t0)
	{
		t1 = E(p)->weapon2 == w2;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(E(p)->weaponinst)->wi_uid == id;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(E(p)->weaponinst2)->wi_uid == id2;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61590, "shared ammo preserves both hand weapons and IDs"));
	QBUILTIN(qb::remove, sp);
	// entity rewardspawn=spawn(); setorigin(rewardspawn,p.origin+'64 64 0');
	rewardspawn = QBUILTINI(qb::spawn);
	QBUILTIN(qb::setorigin, rewardspawn, E(p)->origin + glm::vec3(64.0f, 64.0f, 0.0f));
	// self=rewardspawn; MGH_SpawnItem(); entity reward=nextent(world);
	G->self = Ent (rewardspawn);
	qc::MGH_SpawnItem();
	reward = QBUILTINI(qb::nextent, G->world);
	// while(reward && reward.MGH_pickup_spawn!=rewardspawn) reward=nextent(reward);
	for (;;)
	{
		frame.loop (1);
		if (reward)
		{
			t0 = QI(E(reward)->MGH_pickup_spawn.ofs () != rewardspawn);
		}
		t0 = QI(QF(reward) && QF(t0));
		if (!t0) break;
		reward = QBUILTINI(qb::nextent, reward);
	}
	// VR_Test_Check(reward && (reward.carry_use==MGH_horde_health_touch || reward.carry_use==MGH_horde_armor_touch || reward.handtouch==MGH_horde_armor_touch),"wave r
	if (reward)
	{
		t0 = QI(E(reward)->carry_use == G->MGH_horde_health_touch);
		if (!t0)
		{
			t1 = E(reward)->carry_use == G->MGH_horde_armor_touch;
		}
		t0 = QI(QF(t0) || t1);
		if (!t0)
		{
			t1 = E(reward)->handtouch == G->MGH_horde_armor_touch;
		}
		t0 = QI(QF(t0) || t1);
	}
	qc::VR_Test_Check(float(QF(reward) && QF(t0)), QSTR(61594, "wave reward exposes physical health or wearable armor pickup"));
	// p.health=10; p.armorvalue=0; self=reward; other=p;
	Ent (p).set (&qfields::health, 10.0f);
	Ent (p).set (&qfields::armorvalue, 0.0f);
	G->self = Ent (reward);
	G->other = Ent (p);
	// if(reward.carry_use) reward.carry_use(); else reward.handtouch();
	if (E(reward)->carry_use)
	{
		QCALLD(E(reward)->carry_use);
	}
	else
	{
		QCALLD(E(reward)->handtouch);
		// VR_Test_Check(!rewardspawn.wait && (p.health>10 || p.armorvalue==100),"wave reward heals or grants source armor and frees spawn"); remove(rewardspawn);
	}
	t0 = QI(!E(rewardspawn)->wait);
	if (t0)
	{
		t1 = E(p)->health > 10.0f;
		if (!QI(t1))
		{
			t2 = E(p)->armorvalue == 100.0f;
		}
		t1 = t1 || t2;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61595, "wave reward heals or grants source armor and frees spawn"));
	QBUILTIN(qb::remove, rewardspawn);
	// self=manager; MGH_powerup_chance=1; MGH_horde_spawn_powerup();
	G->self = Ent (manager);
	G->MGH_powerup_chance = 1.0f;
	qc::MGH_horde_spawn_powerup();
	// entity power=nextent(world); while(power && !power.MGH_powerup_expire) power=nextent(power);
	power = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (power)
		{
			t0 = QI(!E(power)->MGH_powerup_expire);
		}
		t0 = QI(QF(power) && QF(t0));
		if (!t0) break;
		power = QBUILTINI(qb::nextent, power);
	}
	// VR_Test_Check(power && power.vr_pickup_obj==QVR_PICKUPOBJ_HOLSTER && power.carry_use==MGH_powerup_touch,"chance drop exposes native physical powerup and authore
	if (power)
	{
		t0 = QI(E(power)->vr_pickup_obj == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	t0 = QI(QF(power) && QF(t0));
	if (t0)
	{
		t1 = E(power)->carry_use == G->MGH_powerup_touch;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61596, "chance drop exposes native physical powerup and authored lif..."));
	// self=power; other=p; MGH_powerup_touch();
	G->self = Ent (power);
	G->other = Ent (p);
	qc::MGH_powerup_touch();
	// VR_Test_Check(p.super_damage_finished==time+30 || p.invincible_finished==time+30,"actual powerup grants source thirty-second effect");
	t1 = G->time + 30.0f;
	t0 = QI(E(p)->super_damage_finished == t1);
	if (!t0)
	{
		t1 = E(p)->invincible_finished == (G->time + 30.0f);
	}
	qc::VR_Test_Check(float(QF(t0) || t1), QSTR(61597, "actual powerup grants source thirty-second effect"));
	// entity runetest=spawn(); self=runetest; runetest.spawnflags=2;
	runetest = QBUILTINI(qb::spawn);
	G->self = Ent (runetest);
	Ent (runetest).set (&qfields::spawnflags, 2.0f);
	// serverflags=savedflags-(savedflags & 2); p.MGH_hunger_time=0;
	G->serverflags = savedflags - (float)((int)savedflags & (int)2.0f);
	Ent (p).set (&qfields::MGH_hunger_time, 0.0f);
	// MGH_RuneHunger(); VR_Test_Check(p.MGH_hunger_time==time+10,"first Hunger rune sets timer before server rune bit is recorded"); remove(runetest);
	qc::MGH_RuneHunger();
	qc::VR_Test_Check(float(E(p)->MGH_hunger_time == (G->time + 10.0f)), QSTR(61598, "first Hunger rune sets timer before server rune bit is recor..."));
	QBUILTIN(qb::remove, runetest);
	// serverflags=serverflags|2; p.health=40; other=p;
	G->serverflags = (float)((int)G->serverflags | (int)2.0f);
	Ent (p).set (&qfields::health, 40.0f);
	G->other = Ent (p);
	// MGH_ResetHunger(p); VR_Test_Check(p.MGH_hunger_time==time+10,"Hunger rune schedules source ten-second timer");
	qc::MGH_ResetHunger(p);
	qc::VR_Test_Check(float(E(p)->MGH_hunger_time == (G->time + 10.0f)), QSTR(61599, "Hunger rune schedules source ten-second timer"));
	// p.MGH_hunger_time=0; T_Heal(p,5,0);
	Ent (p).set (&qfields::MGH_hunger_time, 0.0f);
	qc::T_Heal(p, 5.0f, 0.0f);
	// VR_Test_Check(p.MGH_hunger_time==time+10 && p.health==45,"successful healing resets Hunger timer");
	t1 = G->time + 10.0f;
	t0 = QI(E(p)->MGH_hunger_time == t1);
	if (t0)
	{
		t1 = E(p)->health == 45.0f;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61600, "successful healing resets Hunger timer"));
	// p.health=p.max_health; p.MGH_hunger_time=123; T_Heal(p,5,0);
	Ent (p).set (&qfields::health, E(p)->max_health);
	Ent (p).set (&qfields::MGH_hunger_time, 123.0f);
	qc::T_Heal(p, 5.0f, 0.0f);
	// VR_Test_Check(p.MGH_hunger_time==123,"rejected healing does not reset Hunger timer");
	qc::VR_Test_Check(float(E(p)->MGH_hunger_time == 123.0f), QSTR(61601, "rejected healing does not reset Hunger timer"));
	// serverflags=savedflags; setorigin(p,pos); self=caller;
	G->serverflags = savedflags;
	QBUILTIN(qb::setorigin, p, pos);
	G->self = Ent (caller);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_mg_horde_test.qc:76
void MGH_KillWave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_KillWave, 4);
	float count, t0;
	int t1 = I(86274); // (read before written on a path: the VM's slot)
	int p, e, next;
	// entity p=VR_Player(),e=find(world,MGH_category,MGH_CATEGORY_MONSTER);
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	e = QBUILTINI(qb::find, G->world, fld::MGH_category, G->MGH_CATEGORY_MONSTER_);
	// float count=0; while(e) { entity next=find(e,MGH_category,MGH_CATEGORY_MONSTER); if(e.health>0 && e.classname!="monster_zombie") { e.health=0; Killed(e,p); coun
	count = 0.0f;
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		next = QBUILTINI(qb::find, e, fld::MGH_category, G->MGH_CATEGORY_MONSTER_);
		t0 = E(e)->health > 0.0f;
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(e)->classname, QSTR(53635, "monster_zombie")));
		}
		if (t0 && QF(t1))
		{
			Ent (e).set (&qfields::health, 0.0f);
			qc::Killed(e, p);
			count = count + 1.0f;
		}
		e = next;
	}
	// dprint(sprintf("mghordetest: actual killed %g wave %g live %g\n",count,MGH_horde_ent.wave,MGH_HordeGetMonstersAlive()));
	F(OFS_RETURN) = qc::MGH_HordeGetMonstersAlive();
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61602, "mghordetest: actual killed %g wave %g live %g\n"), count, E(G->MGH_horde_ent)->wave, F(OFS_RETURN)));
	// };
}

// vr_mg_horde_test.qc:85
void MGH_TestMonitor ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_TestMonitor, 2);
	float fresh;
	int manager, cat, e;
	// entity manager=MGH_horde_ent; if(!manager) return;
	manager = G->MGH_horde_ent.ofs ();
	if (!manager)
	{
		return;
	}
	// if(manager.wave!=MGH_test_wave) {
	if (E(manager)->wave != G->MGH_test_wave)
	{
		// MGH_test_wave=manager.wave;
		G->MGH_test_wave = E(manager)->wave;
		// dprint(sprintf("mghordewave: wave %g skill %g players %g army %g squads %g/%g/%g\n",manager.wave,skill,MGH_HordeGetPlayersAlive(),manager.army,manager.fodder,ma
		F(OFS_RETURN) = qc::MGH_HordeGetPlayersAlive();
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61603, "mghordewave: wave %g skill %g players %g army %g squads %g/%..."), E(manager)->wave, G->skill, F(OFS_RETURN), E(manager)->army, E(manager)->fodder, E(manager)->elites, E(manager)->bosses));
	}
	// string cat="other";
	cat = QSTR(55226, "other");
	// if(manager.fodder<MGH_test_fodder) cat="fodder"; else if(manager.elites<MGH_test_elites) cat="elite"; else if(manager.bosses<MGH_test_bosses) cat="boss";
	if (E(manager)->fodder < G->MGH_test_fodder)
	{
		cat = QSTR(61604, "fodder");
	}
	else if (E(manager)->elites < G->MGH_test_elites)
	{
		cat = QSTR(61605, "elite");
	}
	else if (E(manager)->bosses < G->MGH_test_bosses)
	{
		cat = QSTR(61606, "boss");
	}
	// float fresh=FALSE; entity e=find(world,MGH_category,MGH_CATEGORY_MONSTER);
	fresh = 0.0f;
	e = QBUILTINI(qb::find, G->world, fld::MGH_category, G->MGH_CATEGORY_MONSTER_);
	// while(e) {
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(!e.MGH_test_seen) {
		if (!QI(E(e)->MGH_test_seen))
		{
			// if(!fresh) { fresh=TRUE; MGH_test_squad++; }
			if (!QI(fresh))
			{
				fresh = G->TRUE_;
				G->MGH_test_squad = G->MGH_test_squad + 1.0f;
			}
			// e.MGH_test_seen=TRUE;
			Ent (e).set (&qfields::MGH_test_seen, G->TRUE_);
			// dprint(sprintf("mghordesquad: wave %g squad %g cat %s army %g class %s\n",manager.wave,MGH_test_squad,cat,manager.army,e.classname));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61607, "mghordesquad: wave %g squad %g cat %s army %g class %s\n"), E(manager)->wave, G->MGH_test_squad, cat, E(manager)->army, E(e)->classname.bits ()));
		}
		// e=find(e,MGH_category,MGH_CATEGORY_MONSTER);
		e = QBUILTINI(qb::find, e, fld::MGH_category, G->MGH_CATEGORY_MONSTER_);
	}
	// }
	// MGH_test_fodder=manager.fodder; MGH_test_elites=manager.elites; MGH_test_bosses=manager.bosses;
	G->MGH_test_fodder = E(manager)->fodder;
	G->MGH_test_elites = E(manager)->elites;
	G->MGH_test_bosses = E(manager)->bosses;
	// };
}

// vr_mg_horde_test.qc:104
void MGH_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_TestFrame, 2);
	float request, mainid, offid, clip, offclip, h0, h5, keybit, expected, ternary, ternary_77517, ternary_77518, silver, keybit_77530, ternary_77531, ternary_77532, t0;
	int t1 = I(86274); // (read before written on a path: the VM's slot)
	int t2 = I(86275); // (read before written on a path: the VM's slot)
	int caller, prevother, prevact, key, p, p_77505, p_77512, button, p_77519, exit, p_77521, m, p_77523, seen, pl, victim, p_77527, door, p_77533;
	// if(MGH_test_monitor) MGH_TestMonitor();
	if (G->MGH_test_monitor != 0.0f)
	{
		qc::MGH_TestMonitor();
	}
	// float request=cvar_hget(cvarh_vr_mg_horde_test); if(!request) return; cvar_set("vr_mg_horde_test","0");
	request = qbi::cvar_hget(G->cvarh_vr_mg_horde_test);
	if (!QI(request))
	{
		return;
	}
	QBUILTIN(qb::cvar_set, QSTR(52679, "vr_mg_horde_test"), QSTR(53525, "0"));
	// entity caller=self,prevother=other,prevact=activator;
	caller = G->self.ofs ();
	prevother = G->other.ofs ();
	prevact = G->activator.ofs ();
	// if(request==2) MGH_Report();
	if (request == 2.0f)
	{
		qc::MGH_Report();
		// else if(!MGH_Active()) dprint("mghordetest: owned Machine Horde arena required\n");
	}
	else
	{
		t0 = qc::MGH_Active();
		if (!QI(t0))
		{
			QBUILTIN(qb::dprint, QSTR(61608, "mghordetest: owned Machine Horde arena required\n"));
			// else if(request==1) MGH_Unit();
		}
		else if (request == 1.0f)
		{
			qc::MGH_Unit();
			// else if(request==3) MGH_KillWave();
		}
		else if (request == 3.0f)
		{
			qc::MGH_KillWave();
			// else if(request==4) { self=MGH_horde_ent; self.wave=2; self.wait=1; self.fodder=self.elites=self.bosses=0; MGH_Countdown(); }
		}
		else if (request == 4.0f)
		{
			G->self = G->MGH_horde_ent;
			game::self ().set (&qfields::wave, 2.0f);
			game::self ().set (&qfields::wait, 1.0f);
			game::self ().set (&qfields::bosses, 0.0f);
			game::self ().set (&qfields::elites, 0.0f);
			game::self ().set (&qfields::fodder, 0.0f);
			qc::MGH_Countdown();
			// else if(request==5) {
		}
		else if (request == 5.0f)
		{
			// entity key=nextent(world),p=VR_Player(); while(key) { if(key.touch==MGH_horde_key_touch || key.carry_use==MGH_horde_key_touch) { self=key; other=p; MGH_horde_ke
			key = QBUILTINI(qb::nextent, G->world);
			p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
			for (;;)
			{
				frame.loop (1);
				if (!key) break;
				t0 = E(key)->touch == G->MGH_horde_key_touch;
				if (!QI(t0))
				{
					t1 = QI(E(key)->carry_use == G->MGH_horde_key_touch);
				}
				if (t0 || QF(t1))
				{
					G->self = Ent (key);
					G->other = Ent (p);
					qc::MGH_horde_key_touch();
					break;
				}
				key = QBUILTINI(qb::nextent, key);
			}
			// dprint(sprintf("mghordetest: key collected %g silver %g gold %g\n",!!key,MGH_keys_silver,MGH_keys_gold));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61609, "mghordetest: key collected %g silver %g gold %g\n"), float(!QCPP_ENOT(key)), G->MGH_keys_silver, G->MGH_keys_gold));
			// } else if(request==6) {
		}
		else if (request == 6.0f)
		{
			// entity p=VR_Player(); self=p; float mainid=p.weaponinst.wi_uid,offid=p.weaponinst2.wi_uid,clip=p.weaponinst.wi_clip,offclip=p.weaponinst2.wi_clip;
			p_77505 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
			G->self = Ent (p_77505);
			mainid = E(E(p_77505)->weaponinst)->wi_uid;
			offid = E(E(p_77505)->weaponinst2)->wi_uid;
			clip = E(E(p_77505)->weaponinst)->wi_clip;
			offclip = E(E(p_77505)->weaponinst2)->wi_clip;
			// float h0=p.holsterweaponinst0.wi_uid,h5=p.holsterweaponinst5.wi_uid;
			h0 = E(E(p_77505)->holsterweaponinst0)->wi_uid;
			h5 = E(E(p_77505)->holsterweaponinst5)->wi_uid;
			// p.health=0; PlayerDie();
			Ent (p_77505).set (&qfields::health, 0.0f);
			qc::PlayerDie();
			// self=MGH_horde_ent;
			G->self = G->MGH_horde_ent;
			// if(MGH_HordeGetMonstersAlive()==0) { self.wave=1; self.wait=0; MGH_Wavecheck(); }
			t0 = qc::MGH_HordeGetMonstersAlive() == 0.0f;
			if (QI(t0))
			{
				game::self ().set (&qfields::wave, 1.0f);
				game::self ().set (&qfields::wait, 0.0f);
				qc::MGH_Wavecheck();
				// else MGH_RespawnAllPlayers();
			}
			else
			{
				qc::MGH_RespawnAllPlayers();
				// self=p;
			}
			G->self = Ent (p_77505);
			// VR_Test_Check(p.health==p.max_health && p.deadflag==DEAD_NO,"native Horde revival restores live player");
			t1 = QI(E(p_77505)->max_health);
			t0 = E(p_77505)->health == QF(t1);
			if (QI(t0))
			{
				t1 = QI(E(p_77505)->deadflag == G->cVR_OffHand);
			}
			qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(61610, "native Horde revival restores live player"));
			// VR_Test_Check(p.weaponinst.wi_uid==mainid && p.weaponinst2.wi_uid==offid && p.weaponinst.wi_clip==clip && p.weaponinst2.wi_clip==offclip,"revival preserves hand
			t0 = E(E(p_77505)->weaponinst)->wi_uid == mainid;
			if (QI(t0))
			{
				t1 = QI(E(E(p_77505)->weaponinst2)->wi_uid == offid);
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				t1 = QI(E(E(p_77505)->weaponinst)->wi_clip == clip);
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				t1 = QI(E(E(p_77505)->weaponinst2)->wi_clip == offclip);
			}
			qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(61611, "revival preserves hand instance IDs and magazines"));
			// VR_Test_Check(p.holsterweaponinst0.wi_uid==h0 && p.holsterweaponinst5.wi_uid==h5,"revival preserves independent holster instance IDs"); MGH_Report();
			t0 = E(E(p_77505)->holsterweaponinst0)->wi_uid == h0;
			if (QI(t0))
			{
				t1 = QI(E(E(p_77505)->holsterweaponinst5)->wi_uid == h5);
			}
			qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(61612, "revival preserves independent holster instance IDs"));
			qc::MGH_Report();
			// } else if(request==8) {
		}
		else
		{
			t0 = request == 8.0f;
			if (QI(t0))
			{
				// entity p=VR_Player(), button=find(world,classname,"func_button");
				p_77512 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
				button = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54047, "func_button"));
				// while(button && !button.items) button=find(button,classname,"func_button");
				for (;;)
				{
					frame.loop (1);
					if (button)
					{
						t0 = !E(button)->items;
					}
					t0 = QF(button) && t0;
					if (!QI(t0)) break;
					button = QBUILTINI(qb::find, button, fld::classname, QSTR(54047, "func_button"));
				}
				// if(button) {
				if (button)
				{
					// float keybit=button.items, expected=keybit==IT_KEY1 ? MGH_keys_silver : MGH_keys_gold;
					keybit = E(button)->items;
					if (keybit == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
					{
						ternary = G->MGH_keys_silver;
					}
					else
					{
						ternary = G->MGH_keys_gold;
					}
					expected = ternary;
					// MGH_horde_key_give(keybit); self=button; activator=other=p;
					qc::MGH_horde_key_give(keybit);
					G->self = Ent (button);
					G->other = Ent (p_77512);
					G->activator = Ent (p_77512);
					// button_touch();
					qc::button_touch();
					// VR_Test_Check((keybit==IT_KEY1 ? MGH_keys_silver : MGH_keys_gold)==expected,"actual keyed physical button spends shared currency once");
					if (keybit == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
					{
						ternary_77517 = G->MGH_keys_silver;
					}
					else
					{
						ternary_77517 = G->MGH_keys_gold;
					}
					qc::VR_Test_Check(float(ternary_77517 == expected), QSTR(61613, "actual keyed physical button spends shared currency once"));
					// button_touch();
					qc::button_touch();
					// VR_Test_Check((keybit==IT_KEY1 ? MGH_keys_silver : MGH_keys_gold)==expected,"held button contact does not spend again");
					if (keybit == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
					{
						ternary_77518 = G->MGH_keys_silver;
					}
					else
					{
						ternary_77518 = G->MGH_keys_gold;
					}
					qc::VR_Test_Check(float(ternary_77518 == expected), QSTR(61614, "held button contact does not spend again"));
					// } else dprint("mghordetest: no authored keyed button in this arena\n");
				}
				else
				{
					QBUILTIN(qb::dprint, QSTR(61615, "mghordetest: no authored keyed button in this arena\n"));
					// } else if(request==11) {
				}
			}
			else if (request == 11.0f)
			{
				// entity p=VR_Player(),exit=find(world,classname,"trigger_changelevel");
				p_77519 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
				exit = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55380, "trigger_changelevel"));
				// if(exit) { self=exit; other=activator=p; changelevel_touch(); dprint(sprintf("mghordetest: actual authored arena exit next %s\n",nextmap)); }
				if (exit)
				{
					G->self = Ent (exit);
					G->activator = Ent (p_77519);
					G->other = Ent (p_77519);
					qc::changelevel_touch();
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61616, "mghordetest: actual authored arena exit next %s\n"), G->nextmap));
				}
				// } else if(request==12) {
			}
			else if (request == 12.0f)
			{
				// if(intermission_running) { ExitIntermission(); localcmd("exec mghorde_after.cfg\n"); }
				if (G->intermission_running != 0.0f)
				{
					qc::ExitIntermission();
					QBUILTIN(qb::localcmd, QSTR(61617, "exec mghorde_after.cfg\n"));
				}
				// } else if(request==10) {
			}
			else
			{
				t0 = request == 10.0f;
				if (QI(t0))
				{
					// entity p=VR_Player(),m=nextent(world); while(m && !m.MG_deferred) m=nextent(m);
					p_77521 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
					m = QBUILTINI(qb::nextent, G->world);
					for (;;)
					{
						frame.loop (1);
						if (m)
						{
							t0 = !E(m)->MG_deferred;
						}
						t0 = QF(m) && t0;
						if (!QI(t0)) break;
						m = QBUILTINI(qb::nextent, m);
					}
					// if(m) {
					if (m)
					{
						// self=m; activator=p; MG_MonsterActivate(); MG_MonsterRunStart();
						G->self = Ent (m);
						G->activator = Ent (p_77521);
						qc::MG_MonsterActivate();
						qc::MG_MonsterRunStart();
						// VR_Test_Check(m.MGH_category==MGH_CATEGORY_MONSTER && m.health>0,"authored deferred arena monster joins live wave accounting");
						t0 = QCPP_SEQ(E(m)->MGH_category, G->MGH_CATEGORY_MONSTER_);
						if (QI(t0))
						{
							t1 = QI(E(m)->health > 0.0f);
						}
						qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(61618, "authored deferred arena monster joins live wave accounting"));
						// } else dprint("mghordetest: no authored deferred monster in this arena\n");
					}
					else
					{
						QBUILTIN(qb::dprint, QSTR(61619, "mghordetest: no authored deferred monster in this arena\n"));
						// } else if(request==9) {
					}
				}
				else if (request == 9.0f)
				{
					// entity p=VR_Player(); p.MGH_hunger_time=time+10; serverflags=serverflags|2; dprint("mghordetest: save Hunger timer set\n");
					p_77523 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
					Ent (p_77523).set (&qfields::MGH_hunger_time, G->time + 10.0f);
					G->serverflags = (float)((int)G->serverflags | (int)2.0f);
					QBUILTIN(qb::dprint, QSTR(61620, "mghordetest: save Hunger timer set\n"));
					// } else if(request==13) {
				}
				else if (request == 13.0f)
				{
					// MGH_test_monitor=TRUE; MGH_test_wave=-1; MGH_test_fodder=MGH_test_elites=MGH_test_bosses=0;
					G->MGH_test_monitor = G->TRUE_;
					G->MGH_test_wave = -1.0f;
					G->MGH_test_bosses = 0.0f;
					G->MGH_test_elites = 0.0f;
					G->MGH_test_fodder = 0.0f;
					// entity seen=find(world,MGH_category,MGH_CATEGORY_MONSTER); while(seen) { seen.MGH_test_seen=TRUE; seen=find(seen,MGH_category,MGH_CATEGORY_MONSTER); }
					seen = QBUILTINI(qb::find, G->world, fld::MGH_category, G->MGH_CATEGORY_MONSTER_);
					for (;;)
					{
						frame.loop (1);
						if (!seen) break;
						Ent (seen).set (&qfields::MGH_test_seen, G->TRUE_);
						seen = QBUILTINI(qb::find, seen, fld::MGH_category, G->MGH_CATEGORY_MONSTER_);
					}
					// dprint("mghordetest: wave monitor on\n");
					QBUILTIN(qb::dprint, QSTR(61621, "mghordetest: wave monitor on\n"));
					// } else if(request==15) {
				}
				else
				{
					if (request == 15.0f)
					{
						// dprint(sprintf("mghordeplayers: wave %g waiting %g live %g alive %g coop %g keys %g/%g\n",MGH_horde_ent.wave,MGH_horde_ent.wait,MGH_HordeGetMonstersAlive(),MGH_
						t0 = qc::MGH_HordeGetMonstersAlive();
						F(OFS_RETURN) = qc::MGH_HordeGetPlayersAlive();
						QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61622, "mghordeplayers: wave %g waiting %g live %g alive %g coop %g ..."), E(G->MGH_horde_ent)->wave, E(G->MGH_horde_ent)->wait, t0, F(OFS_RETURN), G->coop, G->MGH_keys_silver, G->MGH_keys_gold));
						// entity pl=VR_Player();
						pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
						// while(pl) {
						for (;;)
						{
							frame.loop (1);
							if (!pl) goto s347920;
							// dprint(sprintf("mghordeplayer: %s client %g health %g dead %g ",pl.netname,!!(pl.flags & FL_CLIENT),pl.health,pl.deadflag));
							QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61623, "mghordeplayer: %s client %g health %g dead %g "), E(pl)->netname.bits (), float(!(!(float)((int)E(pl)->flags & (int)G->FL_CLIENT_))), E(pl)->health, E(pl)->deadflag));
							// dprint(sprintf("silver %g gold %g frags %g ids %g/%g\n",VR_ItemUtil_EntHasItem(pl,IID_KEY1),VR_ItemUtil_EntHasItem(pl,IID_KEY2),pl.frags,pl.weaponinst.wi_uid,pl
							F(OFS_RETURN) = qc::VR_ItemUtil_EntHasItem(pl, G->AID_LAVA_NAILS_);
							t0 = F(OFS_RETURN);
							F(OFS_RETURN) = qc::VR_ItemUtil_EntHasItem(pl, G->QVR_HS_RIGHT_HIP_HOLSTER_);
							QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61624, "silver %g gold %g frags %g ids %g/%g\n"), t0, F(OFS_RETURN), E(pl)->frags, E(E(pl)->weaponinst)->wi_uid, E(E(pl)->weaponinst2)->wi_uid));
							// pl=VR_NextPlayer(pl);
							pl = QBUILTINI(qb::find, pl, fld::classname, QSTR(53483, "player"));
						}
						// }
					}
					// } else if(request==17) {
					if (request == 17.0f)
					{
						// entity victim=VR_Player();
						victim = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
						// while(victim) { if(victim.health>0 && (victim.flags & FL_CLIENT)) { self=victim; self.health=0; PlayerDie(); } victim=VR_NextPlayer(victim); }
						for (;;)
						{
							frame.loop (1);
							if (!victim) break;
							t0 = E(victim)->health > 0.0f;
							if (QI(t0))
							{
								t1 = QI((float)((int)E(victim)->flags & (int)G->FL_CLIENT_));
							}
							if (t0 && QF(t1))
							{
								G->self = Ent (victim);
								game::self ().set (&qfields::health, 0.0f);
								qc::PlayerDie();
							}
							victim = QBUILTINI(qb::find, victim, fld::classname, QSTR(53483, "player"));
						}
						// dprint(sprintf("mghordetest: team wiped, alive %g\n",MGH_HordeGetPlayersAlive()));
						F(OFS_RETURN) = qc::MGH_HordeGetPlayersAlive();
						QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61625, "mghordetest: team wiped, alive %g\n"), F(OFS_RETURN)));
						// } else if(request==18) {
					}
					else
					{
						t0 = request == 18.0f;
						if (QI(t0))
						{
							// entity p=VR_Player(), door=find(world,classname,"door");
							p_77527 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
							door = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55536, "door"));
							// while(door && !(door.touch==door_touch && (door.vr_itemId==IID_KEY1 || door.vr_itemId==IID_KEY2))) door=find(door,classname,"door");
							for (;;)
							{
								frame.loop (1);
								if (door)
								{
									t0 = E(door)->touch == G->door_touch;
									if (QI(t0))
									{
										t1 = QI(E(door)->vr_itemId == G->AID_LAVA_NAILS_);
										if (!t1)
										{
											t2 = QI(E(door)->vr_itemId == G->QVR_HS_RIGHT_HIP_HOLSTER_);
										}
										t1 = QI(QF(t1) || QF(t2));
									}
									t0 = !(t0 && QF(t1));
								}
								t0 = QF(door) && t0;
								if (!QI(t0)) break;
								door = QBUILTINI(qb::find, door, fld::classname, QSTR(55536, "door"));
							}
							// if(door) {
							if (door)
							{
								// VR_Test_Begin("mghordetest"); float silver=door.vr_itemId==IID_KEY1, keybit=silver ? IT_KEY1 : IT_KEY2;
								qc::VR_Test_Begin(QSTR(61565, "mghordetest"));
								silver = E(door)->vr_itemId == G->AID_LAVA_NAILS_;
								if (silver != 0.0f)
								{
									ternary_77531 = G->SPAWNFLAG_SF_AI_BBOX_CHECK_;
								}
								else
								{
									ternary_77531 = G->QVR_VRBITS0_MAINHAND_BUSY_;
								}
								keybit_77530 = ternary_77531;
								// MGH_keys_silver=MGH_keys_gold=0; MGH_horde_key_remove_all(IT_KEY1); MGH_horde_key_remove_all(IT_KEY2);
								G->MGH_keys_gold = 0.0f;
								G->MGH_keys_silver = 0.0f;
								qc::MGH_horde_key_remove_all(G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
								qc::MGH_horde_key_remove_all(G->QVR_VRBITS0_MAINHAND_BUSY_);
								// self=door; other=activator=p; door.owner.attack_finished=0; door_touch();
								G->self = Ent (door);
								G->activator = Ent (p_77527);
								G->other = Ent (p_77527);
								t1 = QCPP_ADDRESS(E(door)->owner, fld::attack_finished, 347849);
								QCPP_STOREP(t1, I(616));
								qc::door_touch();
								// VR_Test_Check(door.touch==door_touch && door.owner.state==STATE_BOTTOM,"keyed door stays shut without shared currency");
								t0 = E(door)->touch == G->door_touch;
								if (QI(t0))
								{
									t1 = QI(E(E(door)->owner)->state == G->TRUE_);
								}
								qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(61626, "keyed door stays shut without shared currency"));
								// MGH_horde_key_give(keybit); MGH_horde_key_give(keybit); door.owner.attack_finished=0; door_touch();
								qc::MGH_horde_key_give(keybit_77530);
								qc::MGH_horde_key_give(keybit_77530);
								t1 = QCPP_ADDRESS(E(door)->owner, fld::attack_finished, 347866);
								QCPP_STOREP(t1, I(616));
								qc::door_touch();
								// VR_Test_Check((silver ? MGH_keys_silver : MGH_keys_gold)==1 && door.touch==SUB_Null && door.owner.state==STATE_UP,"keyed door spends one shared key and opens");
								if (silver != 0.0f)
								{
									ternary_77532 = G->MGH_keys_silver;
								}
								else
								{
									ternary_77532 = G->MGH_keys_gold;
								}
								t0 = ternary_77532 == 1.0f;
								if (QI(t0))
								{
									t1 = QI(E(door)->touch == G->SUB_Null);
								}
								t0 = t0 && QF(t1);
								if (QI(t0))
								{
									t1 = QI(E(E(door)->owner)->state == G->VR_ATT_DAGGER_);
								}
								qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(61627, "keyed door spends one shared key and opens"));
								// VR_Test_Check(VR_ItemUtil_EntHasItem(p,door.vr_itemId),"a second shared key stays available after the spend");
								qc::VR_Test_Check(qc::VR_ItemUtil_EntHasItem(p_77527, E(door)->vr_itemId), QSTR(61628, "a second shared key stays available after the spend"));
								// VR_Test_Verdict();
								qc::VR_Test_Verdict();
								// } else dprint("mghordetest: no authored keyed door in this arena\n");
							}
							else
							{
								QBUILTIN(qb::dprint, QSTR(61629, "mghordetest: no authored keyed door in this arena\n"));
								// } else if(request==16) {
							}
						}
						else if (request == 16.0f)
						{
							// localcmd("exec mghorde_after.cfg\n");
							QBUILTIN(qb::localcmd, QSTR(61617, "exec mghorde_after.cfg\n"));
							// } else if(request==14) {
						}
						else if (request == 14.0f)
						{
							// MGH_test_monitor=FALSE; dprint("mghordetest: wave monitor off\n");
							G->MGH_test_monitor = G->cVR_OffHand;
							QBUILTIN(qb::dprint, QSTR(61630, "mghordetest: wave monitor off\n"));
							// } else if(request==7) {
						}
						else if (request == 7.0f)
						{
							// entity p=VR_Player(); self=p; MGH_powerup_chance=1; MGH_horde_spawn_powerup(); dprint("mghordetest: forced production powerup drop\n");
							p_77533 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
							G->self = Ent (p_77533);
							G->MGH_powerup_chance = 1.0f;
							qc::MGH_horde_spawn_powerup();
							QBUILTIN(qb::dprint, QSTR(61631, "mghordetest: forced production powerup drop\n"));
						}
						// self=caller; other=prevother; activator=prevact;
					}
				}
			}
		}
	}
s347920:
	G->self = Ent (caller);
	G->other = Ent (prevother);
	G->activator = Ent (prevact);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MGH_Report ()
{
	float *const qg = qcvm->globals;
	qc::MGH_Report ();
	QCPP_DONEG();
}
void MGH_Unit ()
{
	float *const qg = qcvm->globals;
	qc::MGH_Unit ();
	QCPP_DONEG();
}
void MGH_KillWave ()
{
	float *const qg = qcvm->globals;
	qc::MGH_KillWave ();
	QCPP_DONEG();
}
void MGH_TestMonitor ()
{
	float *const qg = qcvm->globals;
	qc::MGH_TestMonitor ();
	QCPP_DONEG();
}
void MGH_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::MGH_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
