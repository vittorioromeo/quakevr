// orig_mon_ogre.cpp -- the game code of QuakeC's orig_mon_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_ogre.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/orig_mon_ogre.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
constexpr int effects = 32;
constexpr int angles_y = 20;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int OgreGrenadeExplode = 5605;
constexpr int OgreGrenadeTouch = 5606;
constexpr int OgreGrenadeAim = 5607;
constexpr int OgreFireGrenade = 5608;
constexpr int chainsaw = 5609;
constexpr int ogre_stand1 = 5610;
constexpr int ogre_stand2 = 5611;
constexpr int ogre_stand3 = 5612;
constexpr int ogre_stand4 = 5613;
constexpr int ogre_stand5 = 5614;
constexpr int ogre_stand6 = 5615;
constexpr int ogre_stand7 = 5616;
constexpr int ogre_stand8 = 5617;
constexpr int ogre_stand9 = 5618;
constexpr int ogre_walk1 = 5619;
constexpr int ogre_walk2 = 5620;
constexpr int ogre_walk3 = 5621;
constexpr int ogre_walk4 = 5622;
constexpr int ogre_walk5 = 5623;
constexpr int ogre_walk6 = 5624;
constexpr int ogre_walk7 = 5625;
constexpr int ogre_walk8 = 5626;
constexpr int ogre_walk9 = 5627;
constexpr int ogre_walk10 = 5628;
constexpr int ogre_walk11 = 5629;
constexpr int ogre_walk12 = 5630;
constexpr int ogre_walk13 = 5631;
constexpr int ogre_walk14 = 5632;
constexpr int ogre_walk15 = 5633;
constexpr int ogre_walk16 = 5634;
constexpr int ogre_run1 = 5635;
constexpr int ogre_run2 = 5636;
constexpr int ogre_run3 = 5637;
constexpr int ogre_run4 = 5638;
constexpr int ogre_run5 = 5639;
constexpr int ogre_run6 = 5640;
constexpr int ogre_run7 = 5641;
constexpr int ogre_run8 = 5642;
constexpr int ogre_swing1 = 5643;
constexpr int ogre_swing2 = 5644;
constexpr int ogre_swing3 = 5645;
constexpr int ogre_swing4 = 5646;
constexpr int ogre_swing5 = 5647;
constexpr int ogre_swing6 = 5648;
constexpr int ogre_swing7 = 5649;
constexpr int ogre_swing8 = 5650;
constexpr int ogre_swing9 = 5651;
constexpr int ogre_swing10 = 5652;
constexpr int ogre_swing11 = 5653;
constexpr int ogre_swing12 = 5654;
constexpr int ogre_swing13 = 5655;
constexpr int ogre_swing14 = 5656;
constexpr int ogre_smash1 = 5657;
constexpr int ogre_smash2 = 5658;
constexpr int ogre_smash3 = 5659;
constexpr int ogre_smash4 = 5660;
constexpr int ogre_smash5 = 5661;
constexpr int ogre_smash6 = 5662;
constexpr int ogre_smash7 = 5663;
constexpr int ogre_smash8 = 5664;
constexpr int ogre_smash9 = 5665;
constexpr int ogre_smash10 = 5666;
constexpr int ogre_smash11 = 5667;
constexpr int ogre_smash12 = 5668;
constexpr int ogre_smash13 = 5669;
constexpr int ogre_smash14 = 5670;
constexpr int ogre_nail1 = 5671;
constexpr int ogre_nail2 = 5672;
constexpr int ogre_nail3 = 5673;
constexpr int ogre_nail4 = 5674;
constexpr int ogre_nail5 = 5675;
constexpr int ogre_nail6 = 5676;
constexpr int ogre_nail7 = 5677;
constexpr int ogre_pain1 = 5678;
constexpr int ogre_pain2 = 5679;
constexpr int ogre_pain3 = 5680;
constexpr int ogre_pain4 = 5681;
constexpr int ogre_pain5 = 5682;
constexpr int ogre_painb1 = 5683;
constexpr int ogre_painb2 = 5684;
constexpr int ogre_painb3 = 5685;
constexpr int ogre_painc1 = 5686;
constexpr int ogre_painc2 = 5687;
constexpr int ogre_painc3 = 5688;
constexpr int ogre_painc4 = 5689;
constexpr int ogre_painc5 = 5690;
constexpr int ogre_painc6 = 5691;
constexpr int ogre_paind1 = 5692;
constexpr int ogre_paind2 = 5693;
constexpr int ogre_paind3 = 5694;
constexpr int ogre_paind4 = 5695;
constexpr int ogre_paind5 = 5696;
constexpr int ogre_paind6 = 5697;
constexpr int ogre_paind7 = 5698;
constexpr int ogre_paind8 = 5699;
constexpr int ogre_paind9 = 5700;
constexpr int ogre_paind10 = 5701;
constexpr int ogre_paind11 = 5702;
constexpr int ogre_paind12 = 5703;
constexpr int ogre_paind13 = 5704;
constexpr int ogre_paind14 = 5705;
constexpr int ogre_paind15 = 5706;
constexpr int ogre_paind16 = 5707;
constexpr int ogre_paine1 = 5708;
constexpr int ogre_paine2 = 5709;
constexpr int ogre_paine3 = 5710;
constexpr int ogre_paine4 = 5711;
constexpr int ogre_paine5 = 5712;
constexpr int ogre_paine6 = 5713;
constexpr int ogre_paine7 = 5714;
constexpr int ogre_paine8 = 5715;
constexpr int ogre_paine9 = 5716;
constexpr int ogre_paine10 = 5717;
constexpr int ogre_paine11 = 5718;
constexpr int ogre_paine12 = 5719;
constexpr int ogre_paine13 = 5720;
constexpr int ogre_paine14 = 5721;
constexpr int ogre_paine15 = 5722;
constexpr int ogre_pain = 5723;
constexpr int OgreDrop = 5724;
constexpr int ogre_die1 = 5725;
constexpr int ogre_die2 = 5726;
constexpr int ogre_die3 = 5727;
constexpr int ogre_die4 = 5728;
constexpr int ogre_die5 = 5729;
constexpr int ogre_die6 = 5730;
constexpr int ogre_die7 = 5731;
constexpr int ogre_die8 = 5732;
constexpr int ogre_die9 = 5733;
constexpr int ogre_die10 = 5734;
constexpr int ogre_die11 = 5735;
constexpr int ogre_die12 = 5736;
constexpr int ogre_die13 = 5737;
constexpr int ogre_die14 = 5738;
constexpr int ogre_bdie1 = 5739;
constexpr int ogre_bdie2 = 5740;
constexpr int ogre_bdie3 = 5741;
constexpr int ogre_bdie4 = 5742;
constexpr int ogre_bdie5 = 5743;
constexpr int ogre_bdie6 = 5744;
constexpr int ogre_bdie7 = 5745;
constexpr int ogre_bdie8 = 5746;
constexpr int ogre_bdie9 = 5747;
constexpr int ogre_bdie10 = 5748;
constexpr int ogre_die = 5749;
constexpr int ogre_melee = 5750;
constexpr int monster_ogre_precache = 5751;
constexpr int monster_ogre_real = 5752;
constexpr int monster_ogre = 5753;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm assertion_failure_nl_ogregrenadeaim_at {
    61994}; // "Assertion failure!\n'OgreGrenadeAim' at 119\nExpression i..."
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm multigrenade {54666}; // "MultiGrenade"
constexpr game::StrImm ogre_grenade {56879}; // "ogre_grenade"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_mervup_mdl {54215}; // "progs/mervup.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm weapons_bounce_wav {54643}; // "weapons/bounce.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_ogre.qc:56
void OgreGrenadeExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OgreGrenadeExplode);
	// T_RadiusDamage(self, self.owner, 40, world);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 40.0f, G->world);
	// sound(self, CHAN_VOICE, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::weapons_r_exp3_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// setmodel(self, "progs/s_explod.spr");
	bi::setmodel (G->self, qstr::progs_s_explod_spr);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// s_explode1();
	qc::s_explode1 ();
	// };
}

// orig_mon_ogre.qc:72
void OgreGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OgreGrenadeTouch);
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;        // don't explode on owner
		return;
	}
	// if(other.takedamage == DAMAGE_AIM)
	if (E (G->other)->takedamage == G->VR_ATT_DAGGER_)
	{
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// OgreGrenadeExplode();
		qc::OgreGrenadeExplode ();
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "weapons/bounce.wav", 1, ATTN_NORM);    // bounce sound
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::weapons_bounce_wav, 1.0f, G->TRUE_);
	// if(self.velocity == '0 0 0')
	if (qveq (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// orig_mon_ogre.qc:93
void OgreGrenadeAim (Ent self, Ent missile, glm::vec3 from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::OgreGrenadeAim);
	float speeeed, zmul, t2;
	int t0;
	glm::vec3 trajectory, nozdistancedelta, v0;
	// trajectory = VR_AI_Origin(self.enemy) - self.origin;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	trajectory = QV (OFS_RETURN) - from;
	// missile.velocity = normalize(trajectory);
	missile.set (&qfields::velocity, qbi::normalize (trajectory));
	// if(VR_IsHoneyMarksman(self))
	t0 = QI (qc::VR_IsHoneyMarksman (self) != 0.0f);
	if (t0)
	{
		// if(enemy_range == RANGE_NEAR)
		if (G->enemy_range == G->TRUE_)
		{
			// speeeed = 600;
			speeeed = 600.0f;
			// zmul = 0.7;
			zmul = 0.699999988f;
			// else if(enemy_range == RANGE_MID)
		}
		else if (G->enemy_range == G->VR_ATT_DAGGER_)
		{
			// speeeed = 700;
			speeeed = 700.0f;
			// zmul = 0.545;
			zmul = 0.545000017f;
			// else
			// ASSERT(enemy_range == RANGE_FAR);
		}
		else
		{
			if (!(G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
			{
				bi::bprint (qstr::assertion_failure_nl_ogregrenadeaim_at);
			}
			// speeeed = 1050;
			speeeed = 1050.0f;
			// zmul = 0.38;
			zmul = 0.379999995f;
			// nozdistancedelta = trajectory;  //copy to no height distance vector
		}
		nozdistancedelta = trajectory;
		// nozdistancedelta_z = 0;  //remove height
		nozdistancedelta.z = 0.0f;
		// missile.velocity = normalize(trajectory); //set the velocity to the distance
		missile.set (&qfields::velocity, qbi::normalize (trajectory));
		// missile.velocity = missile.velocity * speeeed;   //give it more power
		missile.set (&qfields::velocity, E (missile)->velocity * speeeed);
		// missile.velocity_z = missile.velocity_z + vlen(nozdistancedelta)*zmul; //add extra height for extra distance
		t0 = QI (E (missile)->velocity.z);
		t2 = qbi::vlen (nozdistancedelta) * zmul;
		t0 = QI (QF (t0) + t2);
		QSETF (missile, fld::velocity_z, 359182, QF (t0));
		// else
		// missile.velocity = missile.velocity * AD_MonsterSpeed(600, AD_PROJ_OGRE); // AD support: AD's speed for the skill by the Projectile Rules (vr_ad_bridge.qc)
	}
	else
	{
		v0 = E (missile)->velocity;
		v0 = v0 * qc::AD_MonsterSpeed (600.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		missile.set (&qfields::velocity, v0);
		// missile.velocity_z = 200;
		QSETF (missile, fld::velocity_z, 359192, 200.0f);
		// VR_Lob_Aim(missile, self.origin); // QVR: at the enemy's height (vr_ogre_aim_height)
		qc::VR_Lob_Aim (self, missile, from);
		// missile.velocity = MG3_OgreBurstVelocity(missile.velocity); // QVR: Dawn of the Machine's Bloody Nightmare burst
		missile.set (&qfields::velocity, qc::MG3_OgreBurstVelocity (self, E (missile)->velocity));
		// missile.velocity = VR_AimCone_Bend(missile.velocity, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	}
	missile.set (&qfields::velocity, qc::VR_AimCone_Bend (self, E (missile)->velocity, G->VR_ATT_DAGGER_));
	// };
}

// orig_mon_ogre.qc:147
void OgreFireGrenade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::OgreFireGrenade);
	float vol, t0;
	int missile, t1;
	// (VR: an armed one's leave its launcher's muzzle, VR_AGR_NativeShot; any other's its middle, as id's)
	const glm::vec3 from = G->vr_agr_native_fire != 0.0f && qvne (G->vr_agr_native_from, glm::vec3 (0.0f))
	                           ? G->vr_agr_native_from
	                           : self->origin;
	// if(!VR_AI_ShotReady(self.origin)) { return; }
	t0 = qc::VR_AI_ShotReady (self, from);
	if (!QI (t0))
	{
		return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	t1 = QCPP_ADDRESS (self, fld::effects, 359214);
	QCPP_STOREP (t1, QI ((float)((int)self->effects | (int)G->VR_ATT_DAGGER_)));
	// sound(self, CHAN_WEAPON, "weapons/grenade.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_grenade_wav, 1.0f, G->TRUE_);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag (self, Ent (missile));
	// missile.movetype = MOVETYPE_BOUNCE;
	Ent (missile).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.classname = "ogre_grenade";
	Ent (missile).set (&qfields::classname, qstr::ogre_grenade);
	// OgreGrenadeAim(missile);
	qc::OgreGrenadeAim (self, Ent (missile), from);
	// if(VR_IsHoneyMarksman(self))
	t0 = qc::VR_IsHoneyMarksman (self) != 0.0f;
	if (QI (t0))
	{
		// float vol = 1 - (vlen(VR_AI_Origin(self.enemy) - self.origin) / 2048);
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		t0 = qbi::vlen (QV (OFS_RETURN) - self->origin) / 2048.0f;
		vol = 1.0f - t0;
		// if(vol > 0 && vol <= 1)
		t1 = QI (vol <= 1.0f);
		if ((vol > 0.0f) && QF (t1))
		{
			// sound(self, CHAN_ITEM, "weapons/grenade.wav", vol, ATTN_NONE);
			qc::sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::weapons_grenade_wav, vol, G->cVR_OffHand);
		}
		// else
		// sound(self, CHAN_WEAPON, "weapons/grenade.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->TRUE_, qstr::weapons_grenade_wav, 1.0f, G->TRUE_);
		// missile.avelocity = '300 300 300';
	}
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// if(!VR_OtherFlags() && (self.spawnflags & OGRE_BOSS))
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = QI ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_));
	}
	if (t0 && QF (t1))
	{
		// missile.touch = MultiGrenadeTouch;
		Ent (missile).set (&qfields::touch, G->MultiGrenadeTouch);
		// missile.nextthink = time + VR_Grenade_Fuse(); // QVR: every grenade's fuse (id's 2.5 s: vr_grenade_fuse)
		F (OFS_RETURN) = qc::VR_Grenade_Fuse ();
		Ent (missile).set (&qfields::nextthink, G->time + F (OFS_RETURN));
		// missile.think = MultiGrenadeExplode;
		Ent (missile).set (&qfields::think, G->MultiGrenadeExplode);
		// setmodel(missile, "progs/mervup.mdl");
		bi::setmodel (Ent (missile), qstr::progs_mervup_mdl);
		// setsize(missile, '0 0 0', '0 0 0');
		bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(missile, self.origin);
		bi::setorigin (Ent (missile), from);
		// missile.classname = "MultiGrenade";
		Ent (missile).set (&qfields::classname, qstr::multigrenade);
		// VR_Grenade_Make(missile, MultiGrenadeExplode, missile.nextthink - time, FALSE); // QVR: a physics object you can catch (vr_grenade_catch)
		qc::VR_Grenade_Make (Ent (missile), G->MultiGrenadeExplode, E (missile)->nextthink - G->time, G->cVR_OffHand);
		// };
		return;
	}
	// missile.touch = OgreGrenadeTouch;
	Ent (missile).set (&qfields::touch, G->OgreGrenadeTouch);
	// missile.nextthink = time + VR_Grenade_Fuse(); // QVR: every grenade's fuse (id's 2.5 s: vr_grenade_fuse)
	F (OFS_RETURN) = qc::VR_Grenade_Fuse ();
	Ent (missile).set (&qfields::nextthink, G->time + F (OFS_RETURN));
	// missile.think = OgreGrenadeExplode;
	Ent (missile).set (&qfields::think, G->OgreGrenadeExplode);
	// setmodel(missile, "progs/grenade.mdl");
	bi::setmodel (Ent (missile), qstr::progs_grenade_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin);
	bi::setorigin (Ent (missile), from);
	// VR_Grenade_Make(missile, OgreGrenadeExplode, missile.nextthink - time, FALSE); // QVR: a physics object you can catch (vr_grenade_catch)
	qc::VR_Grenade_Make (Ent (missile), G->OgreGrenadeExplode, E (missile)->nextthink - G->time, G->cVR_OffHand);
	// };
}

// orig_mon_ogre.qc:215
void chainsaw (float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::chainsaw);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float ldmg, smash;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI (qc::CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		// return;
		return;
	}
	// float smash = self.frame >= $smash1 && self.frame <= $smash14; // QVR: (melee arc: the smash, not the swing)
	t0 = QI (E (G->self)->frame >= 47.0f);
	if (t0)
	{
		t1 = E (G->self)->frame <= 60.0f;
	}
	smash = QF (t0) && t1;
	// if(smash)
	if (smash != 0.0f)
	{
		// VR_MeleeArc_ChargeAhead(10); // QVR: (melee arc: the smash comes down where it faces)
		qc::VR_MeleeArc_ChargeAhead (game::self (), 10.0f);
		// else
		// ai_charge(10);
	}
	else
	{
		qc::ai_charge (game::self (), 10.0f);
		// delta = self.enemy.origin - self.origin;
	}
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, !smash, FALSE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, float (!smash), G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// ldmg = (random() + random() + random()) * 4;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 4.0f;
	// if(VR_IsHoneyMarksman(self)){
	t0 = QI (qc::VR_IsHoneyMarksman (G->self) != 0.0f);
	if (t0)
	{
		// if(self.enemy.classname == "monster_ogre"){
		if (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::monster_ogre))
		{
			// ldmg = ldmg * 1.8;
			ldmg = ldmg * 1.79999995f;
		}
		// T_Damage(self.enemy, self, self, ldmg);
	}
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// if(side)
	if (side != 0.0f)
	{
		// makevectors(self.angles);
		bi::makevectors (E (G->self)->angles);
		// if(side == 1)
		if (side == 1.0f)
		{
			// SpawnMeatSpray (self.origin + v_forward*16, crandom() * 100 * v_right);
			v0 = E (G->self)->origin + (G->v_forward * 16.0f);
			t0 = QI (qc::crandom () * 100.0f);
			qc::SpawnMeatSpray (game::self (), v0, QF (t0) * G->v_right);
			// };
			return;
		}
		// SpawnMeatSpray (self.origin + v_forward*16, side * v_right);
		v0 = E (G->self)->origin + (G->v_forward * 16.0f);
		qc::SpawnMeatSpray (game::self (), v0, side * G->v_right);
	}
	// };
}

// orig_mon_ogre.qc:257
void ogre_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_stand1);
	// void() ogre_stand1    =[    $stand1,    ogre_stand2    ] {ai_stand();};
	game::self ().state (0.0f, G->ogre_stand2);
	qc::ai_stand ();
}

// orig_mon_ogre.qc:258
void ogre_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_stand2);
	// void() ogre_stand2    =[    $stand2,    ogre_stand3    ] {ai_stand();};
	game::self ().state (1.0f, G->ogre_stand3);
	qc::ai_stand ();
}

// orig_mon_ogre.qc:259
void ogre_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_stand3);
	// void() ogre_stand3    =[    $stand3,    ogre_stand4    ] {ai_stand();};
	game::self ().state (2.0f, G->ogre_stand4);
	qc::ai_stand ();
}

// orig_mon_ogre.qc:260
void ogre_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_stand4);
	// void() ogre_stand4    =[    $stand4,    ogre_stand5    ] {ai_stand();};
	game::self ().state (3.0f, G->ogre_stand5);
	qc::ai_stand ();
}

// orig_mon_ogre.qc:261
void ogre_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_stand5);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t2;
	bool t0;
	// void() ogre_stand5    =[    $stand5,    ogre_stand6    ]
	game::self ().state (4.0f, G->ogre_stand6);
	// if(random() < 0.2 && /* HONEY ./ (VR_OtherFlags() || !(self.spawnflags & SPAWNFLAG_SF_SILENT_WAKEUP)))
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		t1 = qc::VR_OtherFlags ();
		t2 = t1 != 0.0f;
		if (!QI (t2))
		{
			t2 = !(float)((int)E (G->self)->spawnflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_);
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// sound(self, CHAN_VOICE, MG3_RocketOgre_Sound(MG3_RO_IDLE_STAND, "ogre/ogidle.wav"), 1, ATTN_IDLE); // (QVR: MG3's rocket ogre's own)
		I (OFS_RETURN) = qc::MG3_RocketOgre_Sound (game::self (), G->TRUE_, qstr::ogre_ogidle_wav).id ();
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (F (OFS_RETURN))), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_stand();
	qc::ai_stand ();
	// };
}

// orig_mon_ogre.qc:268
void ogre_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_stand6);
	// void() ogre_stand6    =[    $stand6,    ogre_stand7    ] {ai_stand();};
	game::self ().state (5.0f, G->ogre_stand7);
	qc::ai_stand ();
}

// orig_mon_ogre.qc:269
void ogre_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_stand7);
	// void() ogre_stand7    =[    $stand7,    ogre_stand8    ] {ai_stand();};
	game::self ().state (6.0f, G->ogre_stand8);
	qc::ai_stand ();
}

// orig_mon_ogre.qc:270
void ogre_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_stand8);
	// void() ogre_stand8    =[    $stand8,    ogre_stand9    ] {ai_stand();};
	game::self ().state (7.0f, G->ogre_stand9);
	qc::ai_stand ();
}

// orig_mon_ogre.qc:271
void ogre_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_stand9);
	// void() ogre_stand9    =[    $stand9,    ogre_stand1    ] {ai_stand();};
	game::self ().state (8.0f, G->ogre_stand1);
	qc::ai_stand ();
}

// orig_mon_ogre.qc:273
void ogre_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk1);
	// void() ogre_walk1    =[    $walk1,        ogre_walk2    ] {ai_walk(3);};
	game::self ().state (9.0f, G->ogre_walk2);
	qc::ai_walk (3.0f);
}

// orig_mon_ogre.qc:274
void ogre_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk2);
	// void() ogre_walk2    =[    $walk2,        ogre_walk3    ] {ai_walk(2);};
	game::self ().state (10.0f, G->ogre_walk3);
	qc::ai_walk (2.0f);
}

// orig_mon_ogre.qc:275
void ogre_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk3);
	bool t0;
	// void() ogre_walk3    =[    $walk3,        ogre_walk4    ] {
	game::self ().state (11.0f, G->ogre_walk4);
	// ai_walk(2);
	qc::ai_walk (2.0f);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, MG3_RocketOgre_Sound(MG3_RO_IDLE_WALK, "ogre/ogidle.wav"), 1, ATTN_IDLE);
		I (OFS_RETURN) = qc::MG3_RocketOgre_Sound (game::self (), G->VR_ATT_DAGGER_, qstr::ogre_ogidle_wav).id ();
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (F (OFS_RETURN))), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// orig_mon_ogre.qc:280
void ogre_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk4);
	// void() ogre_walk4    =[    $walk4,        ogre_walk5    ] {ai_walk(2);};
	game::self ().state (12.0f, G->ogre_walk5);
	qc::ai_walk (2.0f);
}

// orig_mon_ogre.qc:281
void ogre_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk5);
	// void() ogre_walk5    =[    $walk5,        ogre_walk6    ] {ai_walk(2);};
	game::self ().state (13.0f, G->ogre_walk6);
	qc::ai_walk (2.0f);
}

// orig_mon_ogre.qc:282
void ogre_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk6);
	bool t0;
	// void() ogre_walk6    =[    $walk6,        ogre_walk7    ] {
	game::self ().state (14.0f, G->ogre_walk7);
	// ai_walk(5);
	qc::ai_walk (5.0f);
	// if(random() < 0.1)
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "ogre/ogdrag.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::ogre_ogdrag_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// orig_mon_ogre.qc:287
void ogre_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk7);
	// void() ogre_walk7    =[    $walk7,        ogre_walk8    ] {ai_walk(3);};
	game::self ().state (15.0f, G->ogre_walk8);
	qc::ai_walk (3.0f);
}

// orig_mon_ogre.qc:288
void ogre_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk8);
	// void() ogre_walk8    =[    $walk8,        ogre_walk9    ] {ai_walk(2);};
	game::self ().state (16.0f, G->ogre_walk9);
	qc::ai_walk (2.0f);
}

// orig_mon_ogre.qc:289
void ogre_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk9);
	// void() ogre_walk9    =[    $walk9,        ogre_walk10    ] {ai_walk(3);};
	game::self ().state (17.0f, G->ogre_walk10);
	qc::ai_walk (3.0f);
}

// orig_mon_ogre.qc:290
void ogre_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk10);
	// void() ogre_walk10    =[    $walk10,    ogre_walk11    ] {ai_walk(1);};
	game::self ().state (18.0f, G->ogre_walk11);
	qc::ai_walk (1.0f);
}

// orig_mon_ogre.qc:291
void ogre_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk11);
	// void() ogre_walk11    =[    $walk11,    ogre_walk12    ] {ai_walk(2);};
	game::self ().state (19.0f, G->ogre_walk12);
	qc::ai_walk (2.0f);
}

// orig_mon_ogre.qc:292
void ogre_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk12);
	// void() ogre_walk12    =[    $walk12,    ogre_walk13    ] {ai_walk(3);};
	game::self ().state (20.0f, G->ogre_walk13);
	qc::ai_walk (3.0f);
}

// orig_mon_ogre.qc:293
void ogre_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk13);
	// void() ogre_walk13    =[    $walk13,    ogre_walk14    ] {ai_walk(3);};
	game::self ().state (21.0f, G->ogre_walk14);
	qc::ai_walk (3.0f);
}

// orig_mon_ogre.qc:294
void ogre_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk14);
	// void() ogre_walk14    =[    $walk14,    ogre_walk15    ] {ai_walk(3);};
	game::self ().state (22.0f, G->ogre_walk15);
	qc::ai_walk (3.0f);
}

// orig_mon_ogre.qc:295
void ogre_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk15);
	// void() ogre_walk15    =[    $walk15,    ogre_walk16    ] {ai_walk(3);};
	game::self ().state (23.0f, G->ogre_walk16);
	qc::ai_walk (3.0f);
}

// orig_mon_ogre.qc:296
void ogre_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_walk16);
	// void() ogre_walk16    =[    $walk16,    ogre_walk1    ] {ai_walk(4);};
	game::self ().state (24.0f, G->ogre_walk1);
	qc::ai_walk (4.0f);
}

// orig_mon_ogre.qc:298
void ogre_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_run1);
	bool t0;
	// void() ogre_run1    =[    $run1,        ogre_run2    ] {ai_run(9);
	game::self ().state (25.0f, G->ogre_run2);
	if (game::self ()->vr_ag != 0.0f)
	{
		QCALLD (game::self ()->th_run); // VR: an armed one's run is its layer's (after its pains)
		return;
	}
	qc::ai_run (9.0f);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, MG3_RocketOgre_Sound(MG3_RO_IDLE_RUN, "ogre/ogidle2.wav"), 1, ATTN_IDLE);
		I (OFS_RETURN) = qc::MG3_RocketOgre_Sound (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::ogre_ogidle2_wav)
		                     .id ();
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (F (OFS_RETURN))), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// orig_mon_ogre.qc:302
void ogre_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_run2);
	// void() ogre_run2    =[    $run2,        ogre_run3    ] {ai_run(12);};
	game::self ().state (26.0f, G->ogre_run3);
	qc::ai_run (12.0f);
}

// orig_mon_ogre.qc:303
void ogre_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_run3);
	// void() ogre_run3    =[    $run3,        ogre_run4    ] {ai_run(8);};
	game::self ().state (27.0f, G->ogre_run4);
	qc::ai_run (8.0f);
}

// orig_mon_ogre.qc:304
void ogre_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_run4);
	// void() ogre_run4    =[    $run4,        ogre_run5    ] {ai_run(22);};
	game::self ().state (28.0f, G->ogre_run5);
	qc::ai_run (22.0f);
}

// orig_mon_ogre.qc:305
void ogre_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_run5);
	// void() ogre_run5    =[    $run5,        ogre_run6    ] {ai_run(16);};
	game::self ().state (29.0f, G->ogre_run6);
	qc::ai_run (16.0f);
}

// orig_mon_ogre.qc:306
void ogre_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_run6);
	// void() ogre_run6    =[    $run6,        ogre_run7    ] {ai_run(4);};
	game::self ().state (30.0f, G->ogre_run7);
	qc::ai_run (4.0f);
}

// orig_mon_ogre.qc:307
void ogre_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_run7);
	// void() ogre_run7    =[    $run7,        ogre_run8    ] {ai_run(13);};
	game::self ().state (31.0f, G->ogre_run8);
	qc::ai_run (13.0f);
}

// orig_mon_ogre.qc:308
void ogre_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_run8);
	// void() ogre_run8    =[    $run8,        ogre_run1    ] {ai_run(24);};
	game::self ().state (32.0f, G->ogre_run1);
	qc::ai_run (24.0f);
}

// orig_mon_ogre.qc:310
void ogre_swing1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing1);
	// void() ogre_swing1    =[    $swing1,        ogre_swing2    ] {ai_charge(11);
	self.state (33.0f, G->ogre_swing2);
	qc::ai_charge (self, 11.0f);
	// sound(self, CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_);
	// };
}

// orig_mon_ogre.qc:313
void ogre_swing2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing2);
	// void() ogre_swing2    =[    $swing2,        ogre_swing3    ] {ai_charge(1);};
	self.state (34.0f, G->ogre_swing3);
	qc::ai_charge (self, 1.0f);
}

// orig_mon_ogre.qc:314
void ogre_swing3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing3);
	// void() ogre_swing3    =[    $swing3,        ogre_swing4    ] {ai_charge(4);};
	self.state (35.0f, G->ogre_swing4);
	qc::ai_charge (self, 4.0f);
}

// orig_mon_ogre.qc:315
void ogre_swing4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing4);
	// void() ogre_swing4    =[    $swing4,        ogre_swing5    ] {ai_charge(13);};
	self.state (36.0f, G->ogre_swing5);
	qc::ai_charge (self, 13.0f);
}

// orig_mon_ogre.qc:316
void ogre_swing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing5);
	float t0, t1;
	// void() ogre_swing5    =[    $swing5,        ogre_swing6    ] {ai_charge(9); chainsaw(0);self.angles_y = self.angles_y + random()*25;};
	game::self ().state (37.0f, G->ogre_swing6);
	qc::ai_charge (game::self (), 9.0f);
	qc::chainsaw (0.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359619, t0);
}

// orig_mon_ogre.qc:317
void ogre_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing6);
	float t0, t1;
	// void() ogre_swing6    =[    $swing6,        ogre_swing7    ] {chainsaw(200);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (38.0f, G->ogre_swing7);
	qc::chainsaw (200.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359629, t0);
}

// orig_mon_ogre.qc:318
void ogre_swing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing7);
	float t0, t1;
	// void() ogre_swing7    =[    $swing7,        ogre_swing8    ] {chainsaw(0);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (39.0f, G->ogre_swing8);
	qc::chainsaw (0.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359639, t0);
}

// orig_mon_ogre.qc:319
void ogre_swing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing8);
	float t0, t1;
	// void() ogre_swing8    =[    $swing8,        ogre_swing9    ] {chainsaw(0);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (40.0f, G->ogre_swing9);
	qc::chainsaw (0.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359649, t0);
}

// orig_mon_ogre.qc:320
void ogre_swing9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing9);
	float t0, t1;
	// void() ogre_swing9    =[    $swing9,        ogre_swing10 ] {chainsaw(0);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (41.0f, G->ogre_swing10);
	qc::chainsaw (0.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359659, t0);
}

// orig_mon_ogre.qc:321
void ogre_swing10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing10);
	float t0, t1;
	// void() ogre_swing10    =[    $swing10,        ogre_swing11 ] {chainsaw(-200);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (42.0f, G->ogre_swing11);
	qc::chainsaw (-200.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359669, t0);
}

// orig_mon_ogre.qc:322
void ogre_swing11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing11);
	float t0, t1;
	// void() ogre_swing11    =[    $swing11,        ogre_swing12 ] {chainsaw(0);self.angles_y = self.angles_y + random()* 25;};
	game::self ().state (43.0f, G->ogre_swing12);
	qc::chainsaw (0.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359679, t0);
}

// orig_mon_ogre.qc:323
void ogre_swing12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing12);
	// void() ogre_swing12    =[    $swing12,        ogre_swing13 ] {ai_charge(3);};
	self.state (44.0f, G->ogre_swing13);
	qc::ai_charge (self, 3.0f);
}

// orig_mon_ogre.qc:324
void ogre_swing13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing13);
	// void() ogre_swing13    =[    $swing13,        ogre_swing14 ] {ai_charge(8);};
	self.state (45.0f, G->ogre_swing14);
	qc::ai_charge (self, 8.0f);
}

// orig_mon_ogre.qc:325
void ogre_swing14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_swing14);
	// void() ogre_swing14    =[    $swing14,        ogre_run1    ] {ai_charge(9);};
	self.state (46.0f, G->ogre_run1);
	qc::ai_charge (self, 9.0f);
}

// orig_mon_ogre.qc:327
void ogre_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash1);
	// void() ogre_smash1    =[    $smash1,        ogre_smash2    ] {ai_charge(6);
	self.state (47.0f, G->ogre_smash2);
	qc::ai_charge (self, 6.0f);
	// sound(self, CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_);
	// };
}

// orig_mon_ogre.qc:330
void ogre_smash2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash2);
	// void() ogre_smash2    =[    $smash2,        ogre_smash3    ] {ai_charge(0);};
	self.state (48.0f, G->ogre_smash3);
	qc::ai_charge (self, 0.0f);
}

// orig_mon_ogre.qc:331
void ogre_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash3);
	// void() ogre_smash3    =[    $smash3,        ogre_smash4    ] {ai_charge(0);};
	self.state (49.0f, G->ogre_smash4);
	qc::ai_charge (self, 0.0f);
}

// orig_mon_ogre.qc:332
void ogre_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash4);
	// void() ogre_smash4    =[    $smash4,        ogre_smash5    ] {ai_charge(1);};
	self.state (50.0f, G->ogre_smash5);
	qc::ai_charge (self, 1.0f);
}

// orig_mon_ogre.qc:333
void ogre_smash5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash5);
	// void() ogre_smash5    =[    $smash5,        ogre_smash6    ] {ai_charge(4);};
	self.state (51.0f, G->ogre_smash6);
	qc::ai_charge (self, 4.0f);
}

// orig_mon_ogre.qc:334
void ogre_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash6);
	// void() ogre_smash6    =[    $smash6,        ogre_smash7    ] {VR_MeleeArc_ChargeAhead(4); chainsaw(0);};
	game::self ().state (52.0f, G->ogre_smash7);
	qc::VR_MeleeArc_ChargeAhead (game::self (), 4.0f);
	qc::chainsaw (0.0f);
}

// orig_mon_ogre.qc:335
void ogre_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash7);
	// void() ogre_smash7    =[    $smash7,        ogre_smash8    ] {VR_MeleeArc_ChargeAhead(4); chainsaw(0);};
	game::self ().state (53.0f, G->ogre_smash8);
	qc::VR_MeleeArc_ChargeAhead (game::self (), 4.0f);
	qc::chainsaw (0.0f);
}

// orig_mon_ogre.qc:336
void ogre_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash8);
	// void() ogre_smash8    =[    $smash8,        ogre_smash9    ] {VR_MeleeArc_ChargeAhead(10); chainsaw(0);};
	game::self ().state (54.0f, G->ogre_smash9);
	qc::VR_MeleeArc_ChargeAhead (game::self (), 10.0f);
	qc::chainsaw (0.0f);
}

// orig_mon_ogre.qc:337
void ogre_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash9);
	// void() ogre_smash9    =[    $smash9,        ogre_smash10 ] {VR_MeleeArc_ChargeAhead(13); chainsaw(0);};
	game::self ().state (55.0f, G->ogre_smash10);
	qc::VR_MeleeArc_ChargeAhead (game::self (), 13.0f);
	qc::chainsaw (0.0f);
}

// orig_mon_ogre.qc:338
void ogre_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash10);
	// void() ogre_smash10    =[    $smash10,        ogre_smash11 ] {chainsaw(1);};
	game::self ().state (56.0f, G->ogre_smash11);
	qc::chainsaw (1.0f);
}

// orig_mon_ogre.qc:339
void ogre_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash11);
	float t0, t1;
	// void() ogre_smash11    =[    $smash11,        ogre_smash12 ] {VR_MeleeArc_ChargeAhead(2); chainsaw(0);
	game::self ().state (57.0f, G->ogre_smash12);
	qc::VR_MeleeArc_ChargeAhead (game::self (), 2.0f);
	qc::chainsaw (0.0f);
	// self.nextthink = self.nextthink + random()*0.2;};    // slight variation
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// orig_mon_ogre.qc:341
void ogre_smash12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash12);
	// void() ogre_smash12    =[    $smash12,        ogre_smash13 ] {ai_charge(0);};
	self.state (58.0f, G->ogre_smash13);
	qc::ai_charge (self, 0.0f);
}

// orig_mon_ogre.qc:342
void ogre_smash13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash13);
	// void() ogre_smash13    =[    $smash13,        ogre_smash14 ] {ai_charge(4);};
	self.state (59.0f, G->ogre_smash14);
	qc::ai_charge (self, 4.0f);
}

// orig_mon_ogre.qc:343
void ogre_smash14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_smash14);
	// void() ogre_smash14    =[    $smash14,        ogre_run1    ] {ai_charge(12);};
	self.state (60.0f, G->ogre_run1);
	qc::ai_charge (self, 12.0f);
}

// orig_mon_ogre.qc:345
void ogre_nail1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_nail1);
	// void() ogre_nail1    =[    $shoot1,        ogre_nail2    ] {ai_face();};
	self.state (61.0f, G->ogre_nail2);
	qc::ai_face (self);
}

// orig_mon_ogre.qc:346
void ogre_nail2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_nail2);
	// void() ogre_nail2    =[    $shoot2,        ogre_nail3    ] {ai_face();};
	self.state (62.0f, G->ogre_nail3);
	qc::ai_face (self);
}

// orig_mon_ogre.qc:347
void ogre_nail3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_nail3);
	// void() ogre_nail3    =[    $shoot2,        ogre_nail4    ] {ai_face();};
	self.state (62.0f, G->ogre_nail4);
	qc::ai_face (self);
}

// orig_mon_ogre.qc:348
void ogre_nail4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_nail4);
	float t0;
	// void() ogre_nail4    =[    $shoot3,        ogre_nail5    ]
	self.state (63.0f, G->ogre_nail5);
	// if(VR_AimCone_Wait(ogre_nail4, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ogre_nail4, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ai_face();
	qc::ai_face (self);
	// if(VR_Ogre_FriendHold()) return; // QVR: a friend on its shot's way: holds, sidesteps (vr_ogre_friends.qc)
	t0 = qc::VR_Ogre_FriendHold (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(self.vr_mg3_mon) // QVR: MG3's rocket ogre: a volley of rockets (vr_mg3_ogre.qc), aiming again for the next
	if (self->vr_mg3_mon != 0.0f)
	{
		// if(MG3_RocketOgre_Shoot()) { self.think = ogre_nail2; }
		t0 = qc::MG3_RocketOgre_Shoot (self) != 0.0f;
		if (QI (t0))
		{
			self.set (&qfields::think, G->ogre_nail2);
		}
		// return;
		return;
	}
	// OgreFireGrenade();
	qc::OgreFireGrenade (self);
	// MG3_OgreBurst(); // QVR: Dawn of the Machine's Bloody Nightmare: two more 70% of the time (vr_mg3_bn.qc)
	qc::MG3_OgreBurst (self);
	// };
}

// orig_mon_ogre.qc:362
void ogre_nail5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_nail5);
	// void() ogre_nail5    =[    $shoot4,        ogre_nail6    ] {ai_face();};
	self.state (64.0f, G->ogre_nail6);
	qc::ai_face (self);
}

// orig_mon_ogre.qc:363
void ogre_nail6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_nail6);
	// void() ogre_nail6    =[    $shoot5,        ogre_nail7    ] {ai_face();};
	self.state (65.0f, G->ogre_nail7);
	qc::ai_face (self);
}

// orig_mon_ogre.qc:364
void ogre_nail7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_nail7);
	// void() ogre_nail7    =[    $shoot6,        ogre_run1    ] {ai_face();};
	self.state (66.0f, G->ogre_run1);
	qc::ai_face (self);
}

// orig_mon_ogre.qc:366
void ogre_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_pain1);
	// void()    ogre_pain1    =[    $pain1,        ogre_pain2    ] {};
	game::self ().state (67.0f, G->ogre_pain2);
}

// orig_mon_ogre.qc:367
void ogre_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_pain2);
	// void()    ogre_pain2    =[    $pain2,        ogre_pain3    ] {};
	game::self ().state (68.0f, G->ogre_pain3);
}

// orig_mon_ogre.qc:368
void ogre_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_pain3);
	// void()    ogre_pain3    =[    $pain3,        ogre_pain4    ] {};
	game::self ().state (69.0f, G->ogre_pain4);
}

// orig_mon_ogre.qc:369
void ogre_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_pain4);
	// void()    ogre_pain4    =[    $pain4,        ogre_pain5    ] {};
	game::self ().state (70.0f, G->ogre_pain5);
}

// orig_mon_ogre.qc:370
void ogre_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_pain5);
	// void()    ogre_pain5    =[    $pain5,        ogre_run1    ] {};
	game::self ().state (71.0f, G->ogre_run1);
}

// orig_mon_ogre.qc:373
void ogre_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_painb1);
	// void()    ogre_painb1    =[    $painb1,    ogre_painb2    ] {};
	game::self ().state (72.0f, G->ogre_painb2);
}

// orig_mon_ogre.qc:374
void ogre_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_painb2);
	// void()    ogre_painb2    =[    $painb2,    ogre_painb3    ] {};
	game::self ().state (73.0f, G->ogre_painb3);
}

// orig_mon_ogre.qc:375
void ogre_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_painb3);
	// void()    ogre_painb3    =[    $painb3,    ogre_run1    ] {};
	game::self ().state (74.0f, G->ogre_run1);
}

// orig_mon_ogre.qc:378
void ogre_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_painc1);
	// void()    ogre_painc1    =[    $painc1,    ogre_painc2    ] {};
	game::self ().state (75.0f, G->ogre_painc2);
}

// orig_mon_ogre.qc:379
void ogre_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_painc2);
	// void()    ogre_painc2    =[    $painc2,    ogre_painc3    ] {};
	game::self ().state (76.0f, G->ogre_painc3);
}

// orig_mon_ogre.qc:380
void ogre_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_painc3);
	// void()    ogre_painc3    =[    $painc3,    ogre_painc4    ] {};
	game::self ().state (77.0f, G->ogre_painc4);
}

// orig_mon_ogre.qc:381
void ogre_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_painc4);
	// void()    ogre_painc4    =[    $painc4,    ogre_painc5    ] {};
	game::self ().state (78.0f, G->ogre_painc5);
}

// orig_mon_ogre.qc:382
void ogre_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_painc5);
	// void()    ogre_painc5    =[    $painc5,    ogre_painc6    ] {};
	game::self ().state (79.0f, G->ogre_painc6);
}

// orig_mon_ogre.qc:383
void ogre_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_painc6);
	// void()    ogre_painc6    =[    $painc6,    ogre_run1    ] {};
	game::self ().state (80.0f, G->ogre_run1);
}

// orig_mon_ogre.qc:386
void ogre_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind1);
	// void()    ogre_paind1    =[    $paind1,    ogre_paind2    ] {};
	game::self ().state (81.0f, G->ogre_paind2);
}

// orig_mon_ogre.qc:387
void ogre_paind2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind2);
	// void()    ogre_paind2    =[    $paind2,    ogre_paind3    ] {ai_pain(10);};
	self.state (82.0f, G->ogre_paind3);
	qc::ai_pain (self, 10.0f);
}

// orig_mon_ogre.qc:388
void ogre_paind3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind3);
	// void()    ogre_paind3    =[    $paind3,    ogre_paind4    ] {ai_pain(9);};
	self.state (83.0f, G->ogre_paind4);
	qc::ai_pain (self, 9.0f);
}

// orig_mon_ogre.qc:389
void ogre_paind4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind4);
	// void()    ogre_paind4    =[    $paind4,    ogre_paind5    ] {ai_pain(4);};
	self.state (84.0f, G->ogre_paind5);
	qc::ai_pain (self, 4.0f);
}

// orig_mon_ogre.qc:390
void ogre_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind5);
	// void()    ogre_paind5    =[    $paind5,    ogre_paind6    ] {};
	game::self ().state (85.0f, G->ogre_paind6);
}

// orig_mon_ogre.qc:391
void ogre_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind6);
	// void()    ogre_paind6    =[    $paind6,    ogre_paind7    ] {};
	game::self ().state (86.0f, G->ogre_paind7);
}

// orig_mon_ogre.qc:392
void ogre_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind7);
	// void()    ogre_paind7    =[    $paind7,    ogre_paind8    ] {};
	game::self ().state (87.0f, G->ogre_paind8);
}

// orig_mon_ogre.qc:393
void ogre_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind8);
	// void()    ogre_paind8    =[    $paind8,    ogre_paind9    ] {};
	game::self ().state (88.0f, G->ogre_paind9);
}

// orig_mon_ogre.qc:394
void ogre_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind9);
	// void()    ogre_paind9    =[    $paind9,    ogre_paind10    ] {};
	game::self ().state (89.0f, G->ogre_paind10);
}

// orig_mon_ogre.qc:395
void ogre_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind10);
	// void()    ogre_paind10=[    $paind10,    ogre_paind11    ] {};
	game::self ().state (90.0f, G->ogre_paind11);
}

// orig_mon_ogre.qc:396
void ogre_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind11);
	// void()    ogre_paind11=[    $paind11,    ogre_paind12    ] {};
	game::self ().state (91.0f, G->ogre_paind12);
}

// orig_mon_ogre.qc:397
void ogre_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind12);
	// void()    ogre_paind12=[    $paind12,    ogre_paind13    ] {};
	game::self ().state (92.0f, G->ogre_paind13);
}

// orig_mon_ogre.qc:398
void ogre_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind13);
	// void()    ogre_paind13=[    $paind13,    ogre_paind14    ] {};
	game::self ().state (93.0f, G->ogre_paind14);
}

// orig_mon_ogre.qc:399
void ogre_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind14);
	// void()    ogre_paind14=[    $paind14,    ogre_paind15    ] {};
	game::self ().state (94.0f, G->ogre_paind15);
}

// orig_mon_ogre.qc:400
void ogre_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind15);
	// void()    ogre_paind15=[    $paind15,    ogre_paind16    ] {};
	game::self ().state (95.0f, G->ogre_paind16);
}

// orig_mon_ogre.qc:401
void ogre_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paind16);
	// void()    ogre_paind16=[    $paind16,    ogre_run1    ] {};
	game::self ().state (96.0f, G->ogre_run1);
}

// orig_mon_ogre.qc:403
void ogre_paine1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine1);
	// void()    ogre_paine1    =[    $paine1,    ogre_paine2    ] {};
	game::self ().state (97.0f, G->ogre_paine2);
}

// orig_mon_ogre.qc:404
void ogre_paine2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine2);
	// void()    ogre_paine2    =[    $paine2,    ogre_paine3    ] {ai_pain(10);};
	self.state (98.0f, G->ogre_paine3);
	qc::ai_pain (self, 10.0f);
}

// orig_mon_ogre.qc:405
void ogre_paine3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine3);
	// void()    ogre_paine3    =[    $paine3,    ogre_paine4    ] {ai_pain(9);};
	self.state (99.0f, G->ogre_paine4);
	qc::ai_pain (self, 9.0f);
}

// orig_mon_ogre.qc:406
void ogre_paine4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine4);
	// void()    ogre_paine4    =[    $paine4,    ogre_paine5    ] {ai_pain(4);};
	self.state (100.0f, G->ogre_paine5);
	qc::ai_pain (self, 4.0f);
}

// orig_mon_ogre.qc:407
void ogre_paine5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine5);
	// void()    ogre_paine5    =[    $paine5,    ogre_paine6    ] {};
	game::self ().state (101.0f, G->ogre_paine6);
}

// orig_mon_ogre.qc:408
void ogre_paine6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine6);
	// void()    ogre_paine6    =[    $paine6,    ogre_paine7    ] {};
	game::self ().state (102.0f, G->ogre_paine7);
}

// orig_mon_ogre.qc:409
void ogre_paine7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine7);
	// void()    ogre_paine7    =[    $paine7,    ogre_paine8    ] {};
	game::self ().state (103.0f, G->ogre_paine8);
}

// orig_mon_ogre.qc:410
void ogre_paine8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine8);
	// void()    ogre_paine8    =[    $paine8,    ogre_paine9    ] {};
	game::self ().state (104.0f, G->ogre_paine9);
}

// orig_mon_ogre.qc:411
void ogre_paine9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine9);
	// void()    ogre_paine9    =[    $paine9,    ogre_paine10    ] {};
	game::self ().state (105.0f, G->ogre_paine10);
}

// orig_mon_ogre.qc:412
void ogre_paine10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine10);
	// void()    ogre_paine10=[    $paine10,    ogre_paine11    ] {};
	game::self ().state (106.0f, G->ogre_paine11);
}

// orig_mon_ogre.qc:413
void ogre_paine11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine11);
	// void()    ogre_paine11=[    $paine11,    ogre_paine12    ] {};
	game::self ().state (107.0f, G->ogre_paine12);
}

// orig_mon_ogre.qc:414
void ogre_paine12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine12);
	// void()    ogre_paine12=[    $paine12,    ogre_paine13    ] {};
	game::self ().state (108.0f, G->ogre_paine13);
}

// orig_mon_ogre.qc:415
void ogre_paine13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine13);
	// void()    ogre_paine13=[    $paine13,    ogre_paine14    ] {};
	game::self ().state (109.0f, G->ogre_paine14);
}

// orig_mon_ogre.qc:416
void ogre_paine14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine14);
	// void()    ogre_paine14=[    $paine14,    ogre_paine15    ] {};
	game::self ().state (110.0f, G->ogre_paine15);
}

// orig_mon_ogre.qc:417
void ogre_paine15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_paine15);
	// void()    ogre_paine15=[    $paine15,    ogre_run1    ] {};
	game::self ().state (111.0f, G->ogre_run1);
}

// orig_mon_ogre.qc:421
void ogre_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_pain);
	float r, t0;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(!MG3_RocketOgre_Flinches(damage))
	t0 = qc::MG3_RocketOgre_Flinches (self, damage);
	if (!QI (t0))
	{
		// return; // QVR: MG3's rocket ogre shrugs a blow off more often (vr_mg3_ogre.qc)
		return;
	}
	// sound(self, CHAN_VOICE, MG3_RocketOgre_Sound(MG3_RO_PAIN, "ogre/ogpain1.wav"), 1, ATTN_NORM);
	I (OFS_RETURN) = qc::MG3_RocketOgre_Sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::ogre_ogpain1_wav).id ();
	qc::sound (self, G->VR_ATT_DAGGER_, game::Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
	// r = random();
	r = qbi::random ();
	// if(r < 0.25)
	if (r < 0.25f)
	{
		// ogre_pain1();
		qc::ogre_pain1 ();
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// else if(r < 0.5)
	}
	else if (r < 0.5f)
	{
		// ogre_painb1();
		qc::ogre_painb1 ();
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// else if(r < 0.75)
	}
	else if (r < 0.75f)
	{
		// ogre_painc1();
		qc::ogre_painc1 ();
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// else if(r < 0.88)
	}
	else if (r < 0.879999995f)
	{
		// ogre_paind1();
		qc::ogre_paind1 ();
		// self.pain_finished = time + 2;
		self.set (&qfields::pain_finished, G->time + 2.0f);
		// else
		// ogre_paine1();
	}
	else
	{
		qc::ogre_paine1 ();
		// self.pain_finished = time + 2;
		self.set (&qfields::pain_finished, G->time + 2.0f);
		// if(self.vr_mg3_mon)
	}
	if (self->vr_mg3_mon != 0.0f)
	{
		// self.pain_finished = self.pain_finished + 2; // QVR: MG3's rocket ogre's pain lasts longer
		self.set (&qfields::pain_finished, self->pain_finished + 2.0f);
	}
	// };
}

// orig_mon_ogre.qc:466
void OgreDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OgreDrop);
	const Ent self = game::self ();
	int entPlayer, t0;
	if (qc::VR_AG_SoldierDrop (self) != 0.0f)
	{
		return; // (VR: an armed one's rounds, in the pack it wears)
	}
	// entPlayer = FindEntPlayerForDrop();
	entPlayer = qc::FindEntPlayerForDrop ().ofs ();
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.ammo_rockets = 2;
	self.set (&qfields::ammo_rockets, 2.0f);
	// DropBackpack();
	qc::DropBackpack (self);
	// if(entPlayer != world && ShouldDropEnemyWpn(0.45))
	t0 = QI (entPlayer != G->world.ofs ());
	if (t0)
	{
		F (OFS_RETURN) = qc::ShouldDropEnemyWpn (0.449999988f);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// if(!TryEnemyDrop(self, entPlayer, WID_GRENADE_LAUNCHER, 0.5))
		t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 8.0f, 0.5f));
		if (!t0)
		{
			// if(!TryEnemyDrop(self, entPlayer, WID_PROXIMITY_GUN, 0.5))
			t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 9.0f, 0.5f));
			if (!t0)
			{
				// if(!TryEnemyDrop(self, entPlayer, WID_ROCKET_LAUNCHER, 0.5))
				t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 10.0f, 0.5f));
				if (!t0)
				{
					// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_NAILGUN, 0.5))
					t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 7.0f, 0.5f));
					if (!t0)
					{
						// if(!TryEnemyDrop(self, entPlayer, WID_NAILGUN, 0.5))
						t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 6.0f, 0.5f));
						if (!t0)
						{
							// if(!TryEnemyDrop(self, entPlayer, WID_AXE, 0.5))
							t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 2.0f, 0.5f));
							if (!t0)
							{
								// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_SHOTGUN, 0.1))
								t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 5.0f, 0.100000001f));
								if (!t0)
								{
									// if(!TryEnemyDrop(self, entPlayer, WID_SHOTGUN, 0.1))
									t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 4.0f, 0.100000001f));
									if (!t0)
									{
									}
									// }
								}
							}
						}
					}
				}
			}
		}
	}
}

// orig_mon_ogre.qc:489
void ogre_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die1);
	// void()    ogre_die1    =[    $death1,    ogre_die2    ] {};
	game::self ().state (112.0f, G->ogre_die2);
}

// orig_mon_ogre.qc:490
void ogre_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die2);
	// void()    ogre_die2    =[    $death2,    ogre_die3    ] {};
	game::self ().state (113.0f, G->ogre_die3);
}

// orig_mon_ogre.qc:491
void ogre_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die3);
	const Ent self = game::self ();
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	int t0;
	// void()    ogre_die3    =[    $death3,    ogre_die4    ]
	game::self ().state (114.0f, G->ogre_die4);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(!VR_OtherFlags() && (self.spawnflags & OGRE_BOSS))
	t0 = QI (!qc::VR_OtherFlags ());
	if (t0)
	{
		t1 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	}
	if (QF (t0) && t1)
	{
		// self.ammo_multi_rockets = 2;
		self.set (&qfields::ammo_multi_rockets, 2.0f);
		// else
		// self.ammo_rockets = 2;
	}
	else
	{
		self.set (&qfields::ammo_rockets, 2.0f);
		// OgreDrop();
	}
	qc::OgreDrop ();
	// };
}

// orig_mon_ogre.qc:504
void ogre_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die4);
	// void()    ogre_die4    =[    $death4,    ogre_die5    ] {};
	game::self ().state (115.0f, G->ogre_die5);
}

// orig_mon_ogre.qc:505
void ogre_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die5);
	// void()    ogre_die5    =[    $death5,    ogre_die6    ] {};
	game::self ().state (116.0f, G->ogre_die6);
}

// orig_mon_ogre.qc:506
void ogre_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die6);
	// void()    ogre_die6    =[    $death6,    ogre_die7    ] {};
	game::self ().state (117.0f, G->ogre_die7);
}

// orig_mon_ogre.qc:507
void ogre_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die7);
	// void()    ogre_die7    =[    $death7,    ogre_die8    ] {};
	game::self ().state (118.0f, G->ogre_die8);
}

// orig_mon_ogre.qc:508
void ogre_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die8);
	// void()    ogre_die8    =[    $death8,    ogre_die9    ] {};
	game::self ().state (119.0f, G->ogre_die9);
}

// orig_mon_ogre.qc:509
void ogre_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die9);
	// void()    ogre_die9    =[    $death9,    ogre_die10    ] {};
	game::self ().state (120.0f, G->ogre_die10);
}

// orig_mon_ogre.qc:510
void ogre_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die10);
	// void()    ogre_die10    =[    $death10,    ogre_die11    ] {};
	game::self ().state (121.0f, G->ogre_die11);
}

// orig_mon_ogre.qc:511
void ogre_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die11);
	// void()    ogre_die11    =[    $death11,    ogre_die12    ] {};
	game::self ().state (122.0f, G->ogre_die12);
}

// orig_mon_ogre.qc:512
void ogre_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die12);
	// void()    ogre_die12    =[    $death12,    ogre_die13    ] {};
	game::self ().state (123.0f, G->ogre_die13);
}

// orig_mon_ogre.qc:513
void ogre_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die13);
	// void()    ogre_die13    =[    $death13,    ogre_die14    ] {};
	game::self ().state (124.0f, G->ogre_die14);
}

// orig_mon_ogre.qc:514
void ogre_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die14);
	// void()    ogre_die14    =[    $death14,    ogre_die14    ] {monster_check_remove_corpse();};
	game::self ().state (125.0f, G->ogre_die14);
	qc::monster_check_remove_corpse ();
}

// orig_mon_ogre.qc:516
void ogre_bdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_bdie1);
	// void()    ogre_bdie1    =[    $bdeath1,    ogre_bdie2    ] {};
	game::self ().state (126.0f, G->ogre_bdie2);
}

// orig_mon_ogre.qc:517
void ogre_bdie2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_bdie2);
	// void()    ogre_bdie2    =[    $bdeath2,    ogre_bdie3    ] {ai_forward(5);};
	self.state (127.0f, G->ogre_bdie3);
	qc::ai_forward (self, 5.0f);
}

// orig_mon_ogre.qc:518
void ogre_bdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_bdie3);
	const Ent self = game::self ();
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	int t0;
	// void()    ogre_bdie3    =[    $bdeath3,    ogre_bdie4    ]
	game::self ().state (128.0f, G->ogre_bdie4);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(!VR_OtherFlags() && (self.spawnflags & OGRE_BOSS))
	t0 = QI (!qc::VR_OtherFlags ());
	if (t0)
	{
		t1 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	}
	if (QF (t0) && t1)
	{
		// self.ammo_multi_rockets = 2;
		self.set (&qfields::ammo_multi_rockets, 2.0f);
		// else
		// self.ammo_rockets = 2;
	}
	else
	{
		self.set (&qfields::ammo_rockets, 2.0f);
		// OgreDrop();
	}
	qc::OgreDrop ();
	// };
}

// orig_mon_ogre.qc:531
void ogre_bdie4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_bdie4);
	// void()    ogre_bdie4    =[    $bdeath4,    ogre_bdie5    ] {ai_forward(1);};
	self.state (129.0f, G->ogre_bdie5);
	qc::ai_forward (self, 1.0f);
}

// orig_mon_ogre.qc:532
void ogre_bdie5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_bdie5);
	// void()    ogre_bdie5    =[    $bdeath5,    ogre_bdie6    ] {ai_forward(3);};
	self.state (130.0f, G->ogre_bdie6);
	qc::ai_forward (self, 3.0f);
}

// orig_mon_ogre.qc:533
void ogre_bdie6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_bdie6);
	// void()    ogre_bdie6    =[    $bdeath6,    ogre_bdie7    ] {ai_forward(7);};
	self.state (131.0f, G->ogre_bdie7);
	qc::ai_forward (self, 7.0f);
}

// orig_mon_ogre.qc:534
void ogre_bdie7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_bdie7);
	// void()    ogre_bdie7    =[    $bdeath7,    ogre_bdie8    ] {ai_forward(25);};
	self.state (132.0f, G->ogre_bdie8);
	qc::ai_forward (self, 25.0f);
}

// orig_mon_ogre.qc:535
void ogre_bdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_bdie8);
	// void()    ogre_bdie8    =[    $bdeath8,    ogre_bdie9    ] {};
	game::self ().state (133.0f, G->ogre_bdie9);
}

// orig_mon_ogre.qc:536
void ogre_bdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_bdie9);
	// void()    ogre_bdie9    =[    $bdeath9,    ogre_bdie10    ] {};
	game::self ().state (134.0f, G->ogre_bdie10);
}

// orig_mon_ogre.qc:537
void ogre_bdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_bdie10);
	// void()    ogre_bdie10    =[    $bdeath10,    ogre_bdie10    ] {monster_check_remove_corpse();};
	game::self ().state (135.0f, G->ogre_bdie10);
	qc::monster_check_remove_corpse ();
}

// orig_mon_ogre.qc:540
void ogre_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_die);
	const Ent self = game::self ();
	float t0;
	// VR_DropOgreChainsaw();
	if (qc::VR_AG_Dying () == 0.0f) // (VR: an armed one drops what it holds)
	{
		qc::VR_DropOgreChainsaw (self);
	}
	// ogre_crown_die();
	qc::ogre_crown_die (self);
	// if(self.health < -80)
	if (self->health < -80.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_ogre.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_ogre_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// OgreDrop();
		qc::OgreDrop ();
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, MG3_RocketOgre_Sound(MG3_RO_DEATH, "ogre/ogdth.wav"), 1, ATTN_NORM);
	I (OFS_RETURN) = qc::MG3_RocketOgre_Sound (self, G->AID_LAVA_NAILS_, qstr::ogre_ogdth_wav).id ();
	qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
	// if(random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// ogre_die1();
		qc::ogre_die1 ();
		// };
		return;
	}
	// ogre_bdie1();
	qc::ogre_bdie1 ();
	// };
}

// orig_mon_ogre.qc:568
void ogre_melee (Ent self)
{
	const FnFrame frame (fnum::ogre_melee);
	bool t0;
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		// ogre_smash1();
		qc::ogre_smash1 (self);
		// };
		return;
	}
	// ogre_swing1();
	qc::ogre_swing1 (self);
	// };
}

// orig_mon_ogre.qc:576
void monster_ogre_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_ogre_precache);
	// precache_model("progs/ogre.mdl");
	bi::precache_model (qstr::progs_ogre_mdl);
	// precache_model("progs/ogre.mdl");
	bi::precache_model (qstr::progs_ogre_mdl);
	// precache_model("progs/h_ogre.mdl");
	bi::precache_model (qstr::progs_h_ogre_mdl);
	// precache_model("progs/grenade.mdl");
	bi::precache_model (qstr::progs_grenade_mdl);
	// precache_sound("ogre/ogdrag.wav");
	bi::precache_sound (qstr::ogre_ogdrag_wav);
	// precache_sound("ogre/ogdth.wav");
	bi::precache_sound (qstr::ogre_ogdth_wav);
	// precache_sound("ogre/ogidle.wav");
	bi::precache_sound (qstr::ogre_ogidle_wav);
	// precache_sound("ogre/ogidle2.wav");
	bi::precache_sound (qstr::ogre_ogidle2_wav);
	// precache_sound("ogre/ogpain1.wav");
	bi::precache_sound (qstr::ogre_ogpain1_wav);
	// precache_sound("ogre/ogsawatk.wav");
	bi::precache_sound (qstr::ogre_ogsawatk_wav);
	// precache_sound("ogre/ogwake.wav");
	bi::precache_sound (qstr::ogre_ogwake_wav);
	// }
}

// orig_mon_ogre.qc:599
void monster_ogre_real (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_ogre_real);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_ogre, $paind5, ogre_paind5); // VR: knocked down (vr_knockdown.qc): down at paind5, from it it rises
	qc::VR_Knockdown_SetupOwn (self, G->cvarh_vr_knockdown_chance_ogre, 85.0f, G->ogre_paind5);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model(self.wad);
	bi::precache_model (self->wad);
	// monster_ogre_precache();
	qc::monster_ogre_precache ();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !self->cnt;
	}
	if (t0 && t1)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 200;
	self.set (&qfields::health, 200.0f);
	// self.th_stand = ogre_stand1;
	self.set (&qfields::th_stand, G->ogre_stand1);
	// self.th_walk = ogre_walk1;
	self.set (&qfields::th_walk, G->ogre_walk1);
	// self.th_run = ogre_run1;
	self.set (&qfields::th_run, G->ogre_run1);
	// self.th_die = ogre_die;
	self.set (&qfields::th_die, G->ogre_die);
	// self.th_melee = ogre_melee;
	self.set (&qfields::th_melee, G->ogre_melee);
	// self.th_missile = ogre_nail1;
	self.set (&qfields::th_missile, G->ogre_nail1);
	// self.th_pain = ogre_pain;
	self.set (&qfields::th_pain, G->ogre_pain);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
	}
	if (t0 && t1)
	{
		// self.use = ogre_start;
		self.set (&qfields::use, G->ogre_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.wad);
	bi::setmodel (self, self->wad);
	// if(!MG_WorldCampaign() && self.spawnflags <= 1) // (Quake VR ships the boss's multi-grenade: no pack needed)
	t0 = !qc::MG_WorldCampaign ();
	if (QI (t0))
	{
		t1 = self->spawnflags <= 1.0f;
	}
	if (t0 && t1)
	{
		// if(cvar_hget(cvarh_skill) > 0)
		t0 = qbi::cvar_hget (G->cvarh_skill) > 0.0f;
		if (QI (t0))
		{
			// if(random() <= 0.25)
			t0 = qbi::random () <= 0.25f;
			if (QI (t0))
			{
				// self.spawnflags = self.spawnflags | OGRE_BOSS;
				t1 = QF (QCPP_ADDRESS (self, fld::spawnflags, 360286));
				QCPP_STOREP (QI (t1), QI ((float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_)));
			}
			// if(!VR_OtherFlags() && (self.spawnflags & OGRE_BOSS))
		}
	}
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_))
	{
	}
	// setsize(self, '-20 -20 -22', '20 20 40');
	bi::setsize (self, glm::vec3 (-20.0f, -20.0f, -22.0f), glm::vec3 (20.0f, 20.0f, 40.0f));
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}

/*QUAKED monster_ogre (1 0 0) (-32 -32 -24) (32 32 64) Ambush Boss Normal
The Ogre

Boss: use the modified skin and fire multigrenades.
Normal: use the original skin and fire normal grenades.
*/
// orig_mon_ogre.qc:662
void monster_ogre (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_ogre);
	float t0;
	if (qc::VR_AKN_Replace () != 0.0f)
	{
		return; // VR: its armed version, its chainsaw and its launcher in its hands (vr_agogre: vr_armedrepl.cpp)
	}
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.wad = "progs/ogre.mdl";
	self.set (&qfields::wad, qstr::progs_ogre_mdl);
	// monster_ogre_real();
	qc::monster_ogre_real (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void OgreGrenadeExplode ()
{
	float* const qg = qcvm->globals;
	qc::OgreGrenadeExplode ();
	QCPP_DONEG ();
}
void OgreGrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::OgreGrenadeTouch ();
	QCPP_DONEG ();
}
void OgreGrenadeAim ()
{
	float* const qg = qcvm->globals;
	qc::OgreGrenadeAim (game::self (), Ent (I (OFS_PARM0)), game::self ()->origin);
	QCPP_DONEG ();
}
void OgreFireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::OgreFireGrenade (game::self ());
	QCPP_DONEG ();
}
void chainsaw ()
{
	float* const qg = qcvm->globals;
	qc::chainsaw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ogre_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_stand1 ();
	QCPP_DONEG ();
}
void ogre_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_stand2 ();
	QCPP_DONEG ();
}
void ogre_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_stand3 ();
	QCPP_DONEG ();
}
void ogre_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_stand4 ();
	QCPP_DONEG ();
}
void ogre_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_stand5 ();
	QCPP_DONEG ();
}
void ogre_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_stand6 ();
	QCPP_DONEG ();
}
void ogre_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_stand7 ();
	QCPP_DONEG ();
}
void ogre_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_stand8 ();
	QCPP_DONEG ();
}
void ogre_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_stand9 ();
	QCPP_DONEG ();
}
void ogre_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk1 ();
	QCPP_DONEG ();
}
void ogre_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk2 ();
	QCPP_DONEG ();
}
void ogre_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk3 ();
	QCPP_DONEG ();
}
void ogre_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk4 ();
	QCPP_DONEG ();
}
void ogre_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk5 ();
	QCPP_DONEG ();
}
void ogre_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk6 ();
	QCPP_DONEG ();
}
void ogre_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk7 ();
	QCPP_DONEG ();
}
void ogre_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk8 ();
	QCPP_DONEG ();
}
void ogre_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk9 ();
	QCPP_DONEG ();
}
void ogre_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk10 ();
	QCPP_DONEG ();
}
void ogre_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk11 ();
	QCPP_DONEG ();
}
void ogre_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk12 ();
	QCPP_DONEG ();
}
void ogre_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk13 ();
	QCPP_DONEG ();
}
void ogre_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk14 ();
	QCPP_DONEG ();
}
void ogre_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk15 ();
	QCPP_DONEG ();
}
void ogre_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_walk16 ();
	QCPP_DONEG ();
}
void ogre_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_run1 ();
	QCPP_DONEG ();
}
void ogre_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_run2 ();
	QCPP_DONEG ();
}
void ogre_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_run3 ();
	QCPP_DONEG ();
}
void ogre_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_run4 ();
	QCPP_DONEG ();
}
void ogre_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_run5 ();
	QCPP_DONEG ();
}
void ogre_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_run6 ();
	QCPP_DONEG ();
}
void ogre_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_run7 ();
	QCPP_DONEG ();
}
void ogre_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_run8 ();
	QCPP_DONEG ();
}
void ogre_swing1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing1 (game::self ());
	QCPP_DONEG ();
}
void ogre_swing2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing2 (game::self ());
	QCPP_DONEG ();
}
void ogre_swing3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing3 (game::self ());
	QCPP_DONEG ();
}
void ogre_swing4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing4 (game::self ());
	QCPP_DONEG ();
}
void ogre_swing5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing5 ();
	QCPP_DONEG ();
}
void ogre_swing6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing6 ();
	QCPP_DONEG ();
}
void ogre_swing7 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing7 ();
	QCPP_DONEG ();
}
void ogre_swing8 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing8 ();
	QCPP_DONEG ();
}
void ogre_swing9 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing9 ();
	QCPP_DONEG ();
}
void ogre_swing10 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing10 ();
	QCPP_DONEG ();
}
void ogre_swing11 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing11 ();
	QCPP_DONEG ();
}
void ogre_swing12 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing12 (game::self ());
	QCPP_DONEG ();
}
void ogre_swing13 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing13 (game::self ());
	QCPP_DONEG ();
}
void ogre_swing14 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_swing14 (game::self ());
	QCPP_DONEG ();
}
void ogre_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash1 (game::self ());
	QCPP_DONEG ();
}
void ogre_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash2 (game::self ());
	QCPP_DONEG ();
}
void ogre_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash3 (game::self ());
	QCPP_DONEG ();
}
void ogre_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash4 (game::self ());
	QCPP_DONEG ();
}
void ogre_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash5 (game::self ());
	QCPP_DONEG ();
}
void ogre_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash6 ();
	QCPP_DONEG ();
}
void ogre_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash7 ();
	QCPP_DONEG ();
}
void ogre_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash8 ();
	QCPP_DONEG ();
}
void ogre_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash9 ();
	QCPP_DONEG ();
}
void ogre_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash10 ();
	QCPP_DONEG ();
}
void ogre_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash11 ();
	QCPP_DONEG ();
}
void ogre_smash12 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash12 (game::self ());
	QCPP_DONEG ();
}
void ogre_smash13 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash13 (game::self ());
	QCPP_DONEG ();
}
void ogre_smash14 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_smash14 (game::self ());
	QCPP_DONEG ();
}
void ogre_nail1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_nail1 (game::self ());
	QCPP_DONEG ();
}
void ogre_nail2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_nail2 (game::self ());
	QCPP_DONEG ();
}
void ogre_nail3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_nail3 (game::self ());
	QCPP_DONEG ();
}
void ogre_nail4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_nail4 (game::self ());
	QCPP_DONEG ();
}
void ogre_nail5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_nail5 (game::self ());
	QCPP_DONEG ();
}
void ogre_nail6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_nail6 (game::self ());
	QCPP_DONEG ();
}
void ogre_nail7 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_nail7 (game::self ());
	QCPP_DONEG ();
}
void ogre_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_pain1 ();
	QCPP_DONEG ();
}
void ogre_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_pain2 ();
	QCPP_DONEG ();
}
void ogre_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_pain3 ();
	QCPP_DONEG ();
}
void ogre_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_pain4 ();
	QCPP_DONEG ();
}
void ogre_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_pain5 ();
	QCPP_DONEG ();
}
void ogre_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_painb1 ();
	QCPP_DONEG ();
}
void ogre_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_painb2 ();
	QCPP_DONEG ();
}
void ogre_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_painb3 ();
	QCPP_DONEG ();
}
void ogre_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_painc1 ();
	QCPP_DONEG ();
}
void ogre_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_painc2 ();
	QCPP_DONEG ();
}
void ogre_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_painc3 ();
	QCPP_DONEG ();
}
void ogre_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_painc4 ();
	QCPP_DONEG ();
}
void ogre_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_painc5 ();
	QCPP_DONEG ();
}
void ogre_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_painc6 ();
	QCPP_DONEG ();
}
void ogre_paind1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind1 ();
	QCPP_DONEG ();
}
void ogre_paind2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind2 (game::self ());
	QCPP_DONEG ();
}
void ogre_paind3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind3 (game::self ());
	QCPP_DONEG ();
}
void ogre_paind4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind4 (game::self ());
	QCPP_DONEG ();
}
void ogre_paind5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind5 ();
	QCPP_DONEG ();
}
void ogre_paind6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind6 ();
	QCPP_DONEG ();
}
void ogre_paind7 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind7 ();
	QCPP_DONEG ();
}
void ogre_paind8 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind8 ();
	QCPP_DONEG ();
}
void ogre_paind9 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind9 ();
	QCPP_DONEG ();
}
void ogre_paind10 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind10 ();
	QCPP_DONEG ();
}
void ogre_paind11 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind11 ();
	QCPP_DONEG ();
}
void ogre_paind12 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind12 ();
	QCPP_DONEG ();
}
void ogre_paind13 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind13 ();
	QCPP_DONEG ();
}
void ogre_paind14 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind14 ();
	QCPP_DONEG ();
}
void ogre_paind15 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind15 ();
	QCPP_DONEG ();
}
void ogre_paind16 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paind16 ();
	QCPP_DONEG ();
}
void ogre_paine1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine1 ();
	QCPP_DONEG ();
}
void ogre_paine2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine2 (game::self ());
	QCPP_DONEG ();
}
void ogre_paine3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine3 (game::self ());
	QCPP_DONEG ();
}
void ogre_paine4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine4 (game::self ());
	QCPP_DONEG ();
}
void ogre_paine5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine5 ();
	QCPP_DONEG ();
}
void ogre_paine6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine6 ();
	QCPP_DONEG ();
}
void ogre_paine7 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine7 ();
	QCPP_DONEG ();
}
void ogre_paine8 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine8 ();
	QCPP_DONEG ();
}
void ogre_paine9 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine9 ();
	QCPP_DONEG ();
}
void ogre_paine10 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine10 ();
	QCPP_DONEG ();
}
void ogre_paine11 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine11 ();
	QCPP_DONEG ();
}
void ogre_paine12 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine12 ();
	QCPP_DONEG ();
}
void ogre_paine13 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine13 ();
	QCPP_DONEG ();
}
void ogre_paine14 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine14 ();
	QCPP_DONEG ();
}
void ogre_paine15 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_paine15 ();
	QCPP_DONEG ();
}
void ogre_pain ()
{
	float* const qg = qcvm->globals;
	qc::ogre_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void OgreDrop ()
{
	float* const qg = qcvm->globals;
	qc::OgreDrop ();
	QCPP_DONEG ();
}
void ogre_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die1 ();
	QCPP_DONEG ();
}
void ogre_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die2 ();
	QCPP_DONEG ();
}
void ogre_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die3 ();
	QCPP_DONEG ();
}
void ogre_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die4 ();
	QCPP_DONEG ();
}
void ogre_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die5 ();
	QCPP_DONEG ();
}
void ogre_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die6 ();
	QCPP_DONEG ();
}
void ogre_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die7 ();
	QCPP_DONEG ();
}
void ogre_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die8 ();
	QCPP_DONEG ();
}
void ogre_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die9 ();
	QCPP_DONEG ();
}
void ogre_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die10 ();
	QCPP_DONEG ();
}
void ogre_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die11 ();
	QCPP_DONEG ();
}
void ogre_die12 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die12 ();
	QCPP_DONEG ();
}
void ogre_die13 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die13 ();
	QCPP_DONEG ();
}
void ogre_die14 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die14 ();
	QCPP_DONEG ();
}
void ogre_bdie1 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_bdie1 ();
	QCPP_DONEG ();
}
void ogre_bdie2 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_bdie2 (game::self ());
	QCPP_DONEG ();
}
void ogre_bdie3 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_bdie3 ();
	QCPP_DONEG ();
}
void ogre_bdie4 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_bdie4 (game::self ());
	QCPP_DONEG ();
}
void ogre_bdie5 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_bdie5 (game::self ());
	QCPP_DONEG ();
}
void ogre_bdie6 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_bdie6 (game::self ());
	QCPP_DONEG ();
}
void ogre_bdie7 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_bdie7 (game::self ());
	QCPP_DONEG ();
}
void ogre_bdie8 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_bdie8 ();
	QCPP_DONEG ();
}
void ogre_bdie9 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_bdie9 ();
	QCPP_DONEG ();
}
void ogre_bdie10 ()
{
	float* const qg = qcvm->globals;
	qc::ogre_bdie10 ();
	QCPP_DONEG ();
}
void ogre_die ()
{
	float* const qg = qcvm->globals;
	qc::ogre_die ();
	QCPP_DONEG ();
}
void ogre_melee ()
{
	float* const qg = qcvm->globals;
	qc::ogre_melee (game::self ());
	QCPP_DONEG ();
}
void monster_ogre_precache ()
{
	float* const qg = qcvm->globals;
	qc::monster_ogre_precache ();
	QCPP_DONEG ();
}
void monster_ogre_real ()
{
	float* const qg = qcvm->globals;
	qc::monster_ogre_real (game::self ());
	QCPP_DONEG ();
}
void monster_ogre ()
{
	float* const qg = qcvm->globals;
	qc::monster_ogre (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
