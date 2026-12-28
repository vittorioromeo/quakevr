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
	game::playFrame (G->s_explode1);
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

// orig_mon_ogre.qc:261
static void ogre_stand5_act (Ent)
{
	QCPP_VM ();
	// void() ogre_stand5    =[    $stand5,    ogre_stand6    ]
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t2;
	bool t0;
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

// orig_mon_ogre.qc:275
static void ogre_walk3_act (Ent)
{
	QCPP_VM ();
	// void() ogre_walk3    =[    $walk3,        ogre_walk4    ] {
	bool t0;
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

// orig_mon_ogre.qc:282
static void ogre_walk6_act (Ent)
{
	QCPP_VM ();
	// void() ogre_walk6    =[    $walk6,        ogre_walk7    ] {
	bool t0;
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

// orig_mon_ogre.qc:298
static void ogre_run1_act (Ent)
{
	QCPP_VM ();
	// void() ogre_run1    =[    $run1,        ogre_run2    ] {ai_run(9);
	bool t0;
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

// orig_mon_ogre.qc:316
static void ogre_swing5_act (Ent)
{
	QCPP_VM ();
	// void() ogre_swing5    =[    $swing5,        ogre_swing6    ] {ai_charge(9); chainsaw(0);self.angles_y = self.angles_y + random()*25;};
	float t0, t1;
	qc::ai_charge (game::self (), 9.0f);
	qc::chainsaw (0.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359619, t0);
}

// orig_mon_ogre.qc:317
static void ogre_swing6_act (Ent)
{
	QCPP_VM ();
	// void() ogre_swing6    =[    $swing6,        ogre_swing7    ] {chainsaw(200);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::chainsaw (200.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359629, t0);
}

// orig_mon_ogre.qc:318
static void ogre_swing7_act (Ent)
{
	QCPP_VM ();
	// void() ogre_swing7    =[    $swing7,        ogre_swing8    ] {chainsaw(0);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::chainsaw (0.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359639, t0);
}

// orig_mon_ogre.qc:319
static void ogre_swing8_act (Ent)
{
	QCPP_VM ();
	// void() ogre_swing8    =[    $swing8,        ogre_swing9    ] {chainsaw(0);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::chainsaw (0.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359649, t0);
}

// orig_mon_ogre.qc:320
static void ogre_swing9_act (Ent)
{
	QCPP_VM ();
	// void() ogre_swing9    =[    $swing9,        ogre_swing10 ] {chainsaw(0);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::chainsaw (0.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359659, t0);
}

// orig_mon_ogre.qc:321
static void ogre_swing10_act (Ent)
{
	QCPP_VM ();
	// void() ogre_swing10    =[    $swing10,        ogre_swing11 ] {chainsaw(-200);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::chainsaw (-200.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359669, t0);
}

// orig_mon_ogre.qc:322
static void ogre_swing11_act (Ent)
{
	QCPP_VM ();
	// void() ogre_swing11    =[    $swing11,        ogre_swing12 ] {chainsaw(0);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::chainsaw (0.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 359679, t0);
}

// orig_mon_ogre.qc:339
static void ogre_smash11_act (Ent)
{
	QCPP_VM ();
	// void() ogre_smash11    =[    $smash11,        ogre_smash12 ] {VR_MeleeArc_ChargeAhead(2); chainsaw(0);
	float t0, t1;
	qc::VR_MeleeArc_ChargeAhead (game::self (), 2.0f);
	qc::chainsaw (0.0f);
	// self.nextthink = self.nextthink + random()*0.2;};    // slight variation
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// orig_mon_ogre.qc:348
static void ogre_nail4_act (Ent self)
{
	QCPP_VM ();
	// void() ogre_nail4    =[    $shoot3,        ogre_nail5    ]
	float t0;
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
		game::playFrame (G->ogre_pain1);
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// else if(r < 0.5)
	}
	else if (r < 0.5f)
	{
		// ogre_painb1();
		game::playFrame (G->ogre_painb1);
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// else if(r < 0.75)
	}
	else if (r < 0.75f)
	{
		// ogre_painc1();
		game::playFrame (G->ogre_painc1);
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// else if(r < 0.88)
	}
	else if (r < 0.879999995f)
	{
		// ogre_paind1();
		game::playFrame (G->ogre_paind1);
		// self.pain_finished = time + 2;
		self.set (&qfields::pain_finished, G->time + 2.0f);
		// else
		// ogre_paine1();
	}
	else
	{
		game::playFrame (G->ogre_paine1);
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

// orig_mon_ogre.qc:491
static void ogre_die3_act (Ent self)
{
	QCPP_VM ();
	// void()    ogre_die3    =[    $death3,    ogre_die4    ]
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	int t0;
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

// orig_mon_ogre.qc:518
static void ogre_bdie3_act (Ent self)
{
	QCPP_VM ();
	// void()    ogre_bdie3    =[    $bdeath3,    ogre_bdie4    ]
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	int t0;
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
		game::playFrame (G->ogre_die1);
		// };
		return;
	}
	// ogre_bdie1();
	game::playFrame (G->ogre_bdie1);
	// };
}

// orig_mon_ogre.qc:568
void ogre_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_melee);
	bool t0;
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		// ogre_smash1();
		game::playFrame (G->ogre_smash1, self);
		// };
		return;
	}
	// ogre_swing1();
	game::playFrame (G->ogre_swing1, self);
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

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_ogre[] = {
	// orig_mon_ogre.qc:257
	{fnum::ogre_stand1, 0, fnum::ogre_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::ogre_stand2, 1, fnum::ogre_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::ogre_stand3, 2, fnum::ogre_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::ogre_stand4, 3, fnum::ogre_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::ogre_stand5, 4, fnum::ogre_stand6, ogre_stand5_act}, // $stand5
	{fnum::ogre_stand6, 5, fnum::ogre_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::ogre_stand7, 6, fnum::ogre_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::ogre_stand8, 7, fnum::ogre_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::ogre_stand9, 8, fnum::ogre_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand9

	// orig_mon_ogre.qc:273
	{fnum::ogre_walk1, 9, fnum::ogre_walk2, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk1
	{fnum::ogre_walk2, 10, fnum::ogre_walk3, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk2
	{fnum::ogre_walk3, 11, fnum::ogre_walk4, ogre_walk3_act}, // $walk3
	{fnum::ogre_walk4, 12, fnum::ogre_walk5, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk4
	{fnum::ogre_walk5, 13, fnum::ogre_walk6, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk5
	{fnum::ogre_walk6, 14, fnum::ogre_walk7, ogre_walk6_act}, // $walk6
	{fnum::ogre_walk7, 15, fnum::ogre_walk8, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk7
	{fnum::ogre_walk8, 16, fnum::ogre_walk9, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk8
	{fnum::ogre_walk9, 17, fnum::ogre_walk10, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk9
	{fnum::ogre_walk10, 18, fnum::ogre_walk11, [] (Ent) { qc::ai_walk (1.0f); }}, // $walk10
	{fnum::ogre_walk11, 19, fnum::ogre_walk12, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk11
	{fnum::ogre_walk12, 20, fnum::ogre_walk13, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk12
	{fnum::ogre_walk13, 21, fnum::ogre_walk14, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk13
	{fnum::ogre_walk14, 22, fnum::ogre_walk15, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk14
	{fnum::ogre_walk15, 23, fnum::ogre_walk16, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk15
	{fnum::ogre_walk16, 24, fnum::ogre_walk1, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk16

	// orig_mon_ogre.qc:298
	{fnum::ogre_run1, 25, fnum::ogre_run2, ogre_run1_act}, // $run1
	{fnum::ogre_run2, 26, fnum::ogre_run3, [] (Ent) { qc::ai_run (12.0f); }}, // $run2
	{fnum::ogre_run3, 27, fnum::ogre_run4, [] (Ent) { qc::ai_run (8.0f); }}, // $run3
	{fnum::ogre_run4, 28, fnum::ogre_run5, [] (Ent) { qc::ai_run (22.0f); }}, // $run4
	{fnum::ogre_run5, 29, fnum::ogre_run6, [] (Ent) { qc::ai_run (16.0f); }}, // $run5
	{fnum::ogre_run6, 30, fnum::ogre_run7, [] (Ent) { qc::ai_run (4.0f); }}, // $run6
	{fnum::ogre_run7, 31, fnum::ogre_run8, [] (Ent) { qc::ai_run (13.0f); }}, // $run7
	{fnum::ogre_run8, 32, fnum::ogre_run1, [] (Ent) { qc::ai_run (24.0f); }}, // $run8

	// orig_mon_ogre.qc:310
	{fnum::ogre_swing1, 33, fnum::ogre_swing2, [] (Ent self) { QCPP_VM (); qc::ai_charge (self, 11.0f); qc::sound (self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_); }}, // $swing1
	{fnum::ogre_swing2, 34, fnum::ogre_swing3, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $swing2
	{fnum::ogre_swing3, 35, fnum::ogre_swing4, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $swing3
	{fnum::ogre_swing4, 36, fnum::ogre_swing5, [] (Ent self) { qc::ai_charge (self, 13.0f); }}, // $swing4
	{fnum::ogre_swing5, 37, fnum::ogre_swing6, ogre_swing5_act}, // $swing5
	{fnum::ogre_swing6, 38, fnum::ogre_swing7, ogre_swing6_act}, // $swing6
	{fnum::ogre_swing7, 39, fnum::ogre_swing8, ogre_swing7_act}, // $swing7
	{fnum::ogre_swing8, 40, fnum::ogre_swing9, ogre_swing8_act}, // $swing8
	{fnum::ogre_swing9, 41, fnum::ogre_swing10, ogre_swing9_act}, // $swing9
	{fnum::ogre_swing10, 42, fnum::ogre_swing11, ogre_swing10_act}, // $swing10
	{fnum::ogre_swing11, 43, fnum::ogre_swing12, ogre_swing11_act}, // $swing11
	{fnum::ogre_swing12, 44, fnum::ogre_swing13, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $swing12
	{fnum::ogre_swing13, 45, fnum::ogre_swing14, [] (Ent self) { qc::ai_charge (self, 8.0f); }}, // $swing13
	{fnum::ogre_swing14, 46, fnum::ogre_run1, [] (Ent self) { qc::ai_charge (self, 9.0f); }}, // $swing14

	// orig_mon_ogre.qc:327
	{fnum::ogre_smash1, 47, fnum::ogre_smash2, [] (Ent self) { QCPP_VM (); qc::ai_charge (self, 6.0f); qc::sound (self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_); }}, // $smash1
	{fnum::ogre_smash2, 48, fnum::ogre_smash3, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash2
	{fnum::ogre_smash3, 49, fnum::ogre_smash4, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash3
	{fnum::ogre_smash4, 50, fnum::ogre_smash5, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $smash4
	{fnum::ogre_smash5, 51, fnum::ogre_smash6, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $smash5
	{fnum::ogre_smash6, 52, fnum::ogre_smash7, [] (Ent self) { qc::VR_MeleeArc_ChargeAhead (self, 4.0f); qc::chainsaw (0.0f); }}, // $smash6
	{fnum::ogre_smash7, 53, fnum::ogre_smash8, [] (Ent self) { qc::VR_MeleeArc_ChargeAhead (self, 4.0f); qc::chainsaw (0.0f); }}, // $smash7
	{fnum::ogre_smash8, 54, fnum::ogre_smash9, [] (Ent self) { qc::VR_MeleeArc_ChargeAhead (self, 10.0f); qc::chainsaw (0.0f); }}, // $smash8
	{fnum::ogre_smash9, 55, fnum::ogre_smash10, [] (Ent self) { qc::VR_MeleeArc_ChargeAhead (self, 13.0f); qc::chainsaw (0.0f); }}, // $smash9
	{fnum::ogre_smash10, 56, fnum::ogre_smash11, [] (Ent) { qc::chainsaw (1.0f); }}, // $smash10
	{fnum::ogre_smash11, 57, fnum::ogre_smash12, ogre_smash11_act}, // $smash11
	{fnum::ogre_smash12, 58, fnum::ogre_smash13, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash12
	{fnum::ogre_smash13, 59, fnum::ogre_smash14, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $smash13
	{fnum::ogre_smash14, 60, fnum::ogre_run1, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $smash14

	// orig_mon_ogre.qc:345
	{fnum::ogre_nail1, 61, fnum::ogre_nail2, [] (Ent self) { qc::ai_face (self); }}, // $shoot1
	{fnum::ogre_nail2, 62, fnum::ogre_nail3, [] (Ent self) { qc::ai_face (self); }}, // $shoot2
	{fnum::ogre_nail3, 62, fnum::ogre_nail4, [] (Ent self) { qc::ai_face (self); }}, // $shoot2
	{fnum::ogre_nail4, 63, fnum::ogre_nail5, ogre_nail4_act}, // $shoot3
	{fnum::ogre_nail5, 64, fnum::ogre_nail6, [] (Ent self) { qc::ai_face (self); }}, // $shoot4
	{fnum::ogre_nail6, 65, fnum::ogre_nail7, [] (Ent self) { qc::ai_face (self); }}, // $shoot5
	{fnum::ogre_nail7, 66, fnum::ogre_run1, [] (Ent self) { qc::ai_face (self); }}, // $shoot6

	// orig_mon_ogre.qc:366
	{fnum::ogre_pain1, 67, fnum::ogre_pain2}, // $pain1
	{fnum::ogre_pain2, 68, fnum::ogre_pain3}, // $pain2
	{fnum::ogre_pain3, 69, fnum::ogre_pain4}, // $pain3
	{fnum::ogre_pain4, 70, fnum::ogre_pain5}, // $pain4
	{fnum::ogre_pain5, 71, fnum::ogre_run1}, // $pain5

	// orig_mon_ogre.qc:373
	{fnum::ogre_painb1, 72, fnum::ogre_painb2}, // $painb1
	{fnum::ogre_painb2, 73, fnum::ogre_painb3}, // $painb2
	{fnum::ogre_painb3, 74, fnum::ogre_run1}, // $painb3

	// orig_mon_ogre.qc:378
	{fnum::ogre_painc1, 75, fnum::ogre_painc2}, // $painc1
	{fnum::ogre_painc2, 76, fnum::ogre_painc3}, // $painc2
	{fnum::ogre_painc3, 77, fnum::ogre_painc4}, // $painc3
	{fnum::ogre_painc4, 78, fnum::ogre_painc5}, // $painc4
	{fnum::ogre_painc5, 79, fnum::ogre_painc6}, // $painc5
	{fnum::ogre_painc6, 80, fnum::ogre_run1}, // $painc6

	// orig_mon_ogre.qc:386
	{fnum::ogre_paind1, 81, fnum::ogre_paind2}, // $paind1
	{fnum::ogre_paind2, 82, fnum::ogre_paind3, [] (Ent self) { qc::ai_pain (self, 10.0f); }}, // $paind2
	{fnum::ogre_paind3, 83, fnum::ogre_paind4, [] (Ent self) { qc::ai_pain (self, 9.0f); }}, // $paind3
	{fnum::ogre_paind4, 84, fnum::ogre_paind5, [] (Ent self) { qc::ai_pain (self, 4.0f); }}, // $paind4
	{fnum::ogre_paind5, 85, fnum::ogre_paind6}, // $paind5
	{fnum::ogre_paind6, 86, fnum::ogre_paind7}, // $paind6
	{fnum::ogre_paind7, 87, fnum::ogre_paind8}, // $paind7
	{fnum::ogre_paind8, 88, fnum::ogre_paind9}, // $paind8
	{fnum::ogre_paind9, 89, fnum::ogre_paind10}, // $paind9
	{fnum::ogre_paind10, 90, fnum::ogre_paind11}, // $paind10
	{fnum::ogre_paind11, 91, fnum::ogre_paind12}, // $paind11
	{fnum::ogre_paind12, 92, fnum::ogre_paind13}, // $paind12
	{fnum::ogre_paind13, 93, fnum::ogre_paind14}, // $paind13
	{fnum::ogre_paind14, 94, fnum::ogre_paind15}, // $paind14
	{fnum::ogre_paind15, 95, fnum::ogre_paind16}, // $paind15
	{fnum::ogre_paind16, 96, fnum::ogre_run1}, // $paind16

	// orig_mon_ogre.qc:403
	{fnum::ogre_paine1, 97, fnum::ogre_paine2}, // $paine1
	{fnum::ogre_paine2, 98, fnum::ogre_paine3, [] (Ent self) { qc::ai_pain (self, 10.0f); }}, // $paine2
	{fnum::ogre_paine3, 99, fnum::ogre_paine4, [] (Ent self) { qc::ai_pain (self, 9.0f); }}, // $paine3
	{fnum::ogre_paine4, 100, fnum::ogre_paine5, [] (Ent self) { qc::ai_pain (self, 4.0f); }}, // $paine4
	{fnum::ogre_paine5, 101, fnum::ogre_paine6}, // $paine5
	{fnum::ogre_paine6, 102, fnum::ogre_paine7}, // $paine6
	{fnum::ogre_paine7, 103, fnum::ogre_paine8}, // $paine7
	{fnum::ogre_paine8, 104, fnum::ogre_paine9}, // $paine8
	{fnum::ogre_paine9, 105, fnum::ogre_paine10}, // $paine9
	{fnum::ogre_paine10, 106, fnum::ogre_paine11}, // $paine10
	{fnum::ogre_paine11, 107, fnum::ogre_paine12}, // $paine11
	{fnum::ogre_paine12, 108, fnum::ogre_paine13}, // $paine12
	{fnum::ogre_paine13, 109, fnum::ogre_paine14}, // $paine13
	{fnum::ogre_paine14, 110, fnum::ogre_paine15}, // $paine14
	{fnum::ogre_paine15, 111, fnum::ogre_run1}, // $paine15

	// orig_mon_ogre.qc:489
	{fnum::ogre_die1, 112, fnum::ogre_die2}, // $death1
	{fnum::ogre_die2, 113, fnum::ogre_die3}, // $death2
	{fnum::ogre_die3, 114, fnum::ogre_die4, ogre_die3_act}, // $death3
	{fnum::ogre_die4, 115, fnum::ogre_die5}, // $death4
	{fnum::ogre_die5, 116, fnum::ogre_die6}, // $death5
	{fnum::ogre_die6, 117, fnum::ogre_die7}, // $death6
	{fnum::ogre_die7, 118, fnum::ogre_die8}, // $death7
	{fnum::ogre_die8, 119, fnum::ogre_die9}, // $death8
	{fnum::ogre_die9, 120, fnum::ogre_die10}, // $death9
	{fnum::ogre_die10, 121, fnum::ogre_die11}, // $death10
	{fnum::ogre_die11, 122, fnum::ogre_die12}, // $death11
	{fnum::ogre_die12, 123, fnum::ogre_die13}, // $death12
	{fnum::ogre_die13, 124, fnum::ogre_die14}, // $death13
	{fnum::ogre_die14, 125, fnum::ogre_die14, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death14

	// orig_mon_ogre.qc:516
	{fnum::ogre_bdie1, 126, fnum::ogre_bdie2}, // $bdeath1
	{fnum::ogre_bdie2, 127, fnum::ogre_bdie3, [] (Ent self) { qc::ai_forward (self, 5.0f); }}, // $bdeath2
	{fnum::ogre_bdie3, 128, fnum::ogre_bdie4, ogre_bdie3_act}, // $bdeath3
	{fnum::ogre_bdie4, 129, fnum::ogre_bdie5, [] (Ent self) { qc::ai_forward (self, 1.0f); }}, // $bdeath4
	{fnum::ogre_bdie5, 130, fnum::ogre_bdie6, [] (Ent self) { qc::ai_forward (self, 3.0f); }}, // $bdeath5
	{fnum::ogre_bdie6, 131, fnum::ogre_bdie7, [] (Ent self) { qc::ai_forward (self, 7.0f); }}, // $bdeath6
	{fnum::ogre_bdie7, 132, fnum::ogre_bdie8, [] (Ent self) { qc::ai_forward (self, 25.0f); }}, // $bdeath7
	{fnum::ogre_bdie8, 133, fnum::ogre_bdie9}, // $bdeath8
	{fnum::ogre_bdie9, 134, fnum::ogre_bdie10}, // $bdeath9
	{fnum::ogre_bdie10, 135, fnum::ogre_bdie10, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $bdeath10
};
// clang-format on
extern const game::FrameTable orig_mon_ogre_frames {frames_orig_mon_ogre, (int)Q_COUNTOF (frames_orig_mon_ogre)};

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
