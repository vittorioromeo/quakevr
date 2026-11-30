// vr_magholster.cpp -- the game code of QuakeC's vr_magholster.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_grapple.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_magholster.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_z = 21;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int holsterpos = 112;
constexpr int find = 17;
constexpr int traceline = 15;
constexpr int remove = 14;
constexpr int magholsterpoll = 111;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MagHolster_Bound = 3827;
constexpr int VR_MagHolster_SetBound = 3828;
constexpr int VR_MagHolster_Hotspot = 3829;
constexpr int VR_MagHolster_SlotOf = 3830;
constexpr int VR_MagHolster_DrawSound = 3831;
constexpr int VR_MagHolster_Bit = 3832;
constexpr int VR_MagHolster_Home = 3833;
constexpr int VR_MagHolster_Carried = 3834;
constexpr int VR_MagHolster_Prop = 3835;
constexpr int VR_MagHolster_FlyThink = 3836;
constexpr int VR_MagHolster_Resting = 3837;
constexpr int VR_MagHolster_Drop = 3838;
constexpr int VR_MagHolster_Arrive = 3839;
constexpr int VR_MagHolster_Launch = 3840;
constexpr int VR_MagHolster_FlyPoint = 3841;
constexpr int VR_MagHolster_Fly = 3842;
constexpr int VR_MagHolster_Press = 3843;
constexpr int VR_MagHolster_Watch = 3844;
constexpr int VR_MagHolster_Frame = 3845;
constexpr int VR_MagHolster_EncodeParms = 3846;
constexpr int VR_MagHolster_DecodeParms = 3847;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_magholster.qc:39
float VR_MagHolster_Bound (int p, float s)
{
	const FnFrame frame (fnum::VR_MagHolster_Bound, 2);
	// if(s == 0) { return p.vr_magbind0; }
	if (s == 0.0f)
	{
		return E(p)->vr_magbind0;
	}
	// if(s == 1) { return p.vr_magbind1; }
	if (s == 1.0f)
	{
		return E(p)->vr_magbind1;
	}
	// if(s == 2) { return p.vr_magbind2; }
	if (s == 2.0f)
	{
		return E(p)->vr_magbind2;
	}
	// if(s == 3) { return p.vr_magbind3; }
	if (s == 3.0f)
	{
		return E(p)->vr_magbind3;
	}
	// if(s == 4) { return p.vr_magbind4; }
	if (s == 4.0f)
	{
		return E(p)->vr_magbind4;
	}
	// if(s == 5) { return p.vr_magbind5; }
	if (s == 5.0f)
	{
		return E(p)->vr_magbind5;
	}
	// return 0;
	return 0.0f;
}

// vr_magholster.qc:50
void VR_MagHolster_SetBound (int p, float s, float v)
{
	const FnFrame frame (fnum::VR_MagHolster_SetBound, 2);
	// if(s == 0) { p.vr_magbind0 = v; }
	if (s == 0.0f)
	{
		Ent (p).set (&qfields::vr_magbind0, v);
	}
	// if(s == 1) { p.vr_magbind1 = v; }
	if (s == 1.0f)
	{
		Ent (p).set (&qfields::vr_magbind1, v);
	}
	// if(s == 2) { p.vr_magbind2 = v; }
	if (s == 2.0f)
	{
		Ent (p).set (&qfields::vr_magbind2, v);
	}
	// if(s == 3) { p.vr_magbind3 = v; }
	if (s == 3.0f)
	{
		Ent (p).set (&qfields::vr_magbind3, v);
	}
	// if(s == 4) { p.vr_magbind4 = v; }
	if (s == 4.0f)
	{
		Ent (p).set (&qfields::vr_magbind4, v);
	}
	// if(s == 5) { p.vr_magbind5 = v; }
	if (s == 5.0f)
	{
		Ent (p).set (&qfields::vr_magbind5, v);
	}
	// };
}

// vr_magholster.qc:61
float VR_MagHolster_Hotspot (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Hotspot, 2);
	float ternary;
	// return s < 4 ? s + QVR_HS_LEFT_SHOULDER_HOLSTER : s + QVR_HS_LEFT_SHOULDER_HOLSTER + 1;
	if (s < 4.0f)
	{
		ternary = s + G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		return ternary;
	}
	ternary = (s + G->QVR_HS_LEFT_SHOULDER_HOLSTER_) + 1.0f;
	return ternary;
}

// vr_magholster.qc:67
float VR_MagHolster_SlotOf (float hs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_SlotOf, 4);
	// if(hs >= QVR_HS_LEFT_SHOULDER_HOLSTER && hs < QVR_HS_LEFT_SHOULDER_HOLSTER + 4) { return hs - QVR_HS_LEFT_SHOULDER_HOLSTER; }
	if ((hs >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && (hs < 7.0f))
	{
		return hs - G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(hs == QVR_HS_LEFT_SHOULDER_HOLSTER + 5 || hs == QVR_HS_LEFT_SHOULDER_HOLSTER + 6) { return hs - QVR_HS_LEFT_SHOULDER_HOLSTER - 1; }
	if ((hs == 8.0f) || (hs == 9.0f))
	{
		return (hs - G->QVR_HS_LEFT_SHOULDER_HOLSTER_) - 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_magholster.qc:76
void VR_MagHolster_DrawSound (int ent, float, float hs, int inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_DrawSound, 2);
	float s, dv, t1;
	bool t0;
	// float s = VR_MagHolster_SlotOf(hs);
	s = qc::VR_MagHolster_SlotOf(hs);
	// float dv = min(1, cvar_hget(cvarh_vr_magholster_draw_volume));
	dv = qbi::min_(1.0f, qbi::cvar_hget(G->cvarh_vr_magholster_draw_volume));
	// if(s < 0 || !inst || !inst.wi_uid || VR_MagHolster_Bound(ent, s) != inst.wi_uid || dv <= 0)
	t1 = QCPP_ENOT(inst);
	t0 = (s < 0.0f) || t1;
	if (!t0)
	{
		t1 = !E(inst)->wi_uid;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		F(OFS_RETURN) = qc::VR_MagHolster_Bound(ent, s);
		t1 = F(OFS_RETURN) != E(inst)->wi_uid;
	}
	t0 = t0 || t1;
	if (t0 || (dv <= 0.0f))
	{
		// return;
		return;
	}
	// VR_SoundVaried(ent, CHAN_AUTO, "vr/magholster_draw.wav", dv, ATTN_NORM);
	qc::VR_SoundVaried(ent, G->cVR_OffHand, QSTR(56983, "vr/magholster_draw.wav"), dv, G->TRUE_);
	// dprint(sprintf("magholster: weapon %g drawn from holster %g: the chain's sound\n", inst.wi_uid, s));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58462, "magholster: weapon %g drawn from holster %g: the chain's sou..."), E(inst)->wi_uid, s));
	// };
}

// vr_magholster.qc:88
float VR_MagHolster_Bit (float s)
{
	const FnFrame frame (fnum::VR_MagHolster_Bit, 2);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// return s == 0 ? 1 : (s == 1 ? 2 : (s == 2 ? 4 : (s == 3 ? 8 : (s == 4 ? 16 : 32))));
	if (s == 0.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	if (s == 1.0f)
	{
		ternary_77501 = 2.0f;
	}
	else
	{
		if (s == 2.0f)
		{
			ternary_77502 = 4.0f;
		}
		else
		{
			if (s == 3.0f)
			{
				ternary_77503 = 8.0f;
			}
			else
			{
				if (s == 4.0f)
				{
					ternary_77504 = 16.0f;
				}
				else
				{
					ternary_77504 = 32.0f;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_magholster.qc:94
glm::vec3 VR_MagHolster_Home (int p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Home, 3);
	glm::vec3 at;
	// vector at = holsterpos(p, s);
	at = QBUILTINV(qb::holsterpos, p, s);
	// if(at == '0 0 0')
	if (qveq(at, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// at = VR_Grapple_HolsterPos(p, VR_MagHolster_Hotspot(s));
		F(OFS_RETURN) = qc::VR_MagHolster_Hotspot(s);
		at = qc::VR_Grapple_HolsterPos(p, F(OFS_RETURN));
	}
	// return at;
	return at;
}

// vr_magholster.qc:105
float VR_MagHolster_Carried (int p, float uid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Carried, 1);
	// if(!uid) { return 0; }
	if (!QI(uid))
	{
		return 0.0f;
	}
	// if(p.holsterweaponinst0.wi_uid == uid) { return 1; }
	if (E(E(p)->holsterweaponinst0)->wi_uid == uid)
	{
		return 1.0f;
	}
	// if(p.holsterweaponinst1.wi_uid == uid) { return 2; }
	if (E(E(p)->holsterweaponinst1)->wi_uid == uid)
	{
		return 2.0f;
	}
	// if(p.holsterweaponinst2.wi_uid == uid) { return 3; }
	if (E(E(p)->holsterweaponinst2)->wi_uid == uid)
	{
		return 3.0f;
	}
	// if(p.holsterweaponinst3.wi_uid == uid) { return 4; }
	if (E(E(p)->holsterweaponinst3)->wi_uid == uid)
	{
		return 4.0f;
	}
	// if(p.holsterweaponinst4.wi_uid == uid) { return 5; }
	if (E(E(p)->holsterweaponinst4)->wi_uid == uid)
	{
		return 5.0f;
	}
	// if(p.holsterweaponinst5.wi_uid == uid) { return 6; }
	if (E(E(p)->holsterweaponinst5)->wi_uid == uid)
	{
		return 6.0f;
	}
	// if(p.weaponinst.wi_uid == uid) { return 7; }
	if (E(E(p)->weaponinst)->wi_uid == uid)
	{
		return 7.0f;
	}
	// if(p.weaponinst2.wi_uid == uid) { return 8; }
	if (E(E(p)->weaponinst2)->wi_uid == uid)
	{
		return 8.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_magholster.qc:120
int VR_MagHolster_Prop (float uid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Prop, 4);
	int e, t0, t1;
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.model != string_null && e.weaponinst && e.weaponinst.wi_uid == uid)
		t1 = E(e)->weaponinst.ofs ();
		t0 = QI(QCPP_SNE(E(e)->model, G->string_null) && QF(t1));
		if (t0)
		{
			t1 = QI(E(E(e)->weaponinst)->wi_uid == uid);
		}
		if (QF(t0) && QF(t1))
		{
			// return e;
			return e;
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// return world;
	return G->world.ofs ();
}

// vr_magholster.qc:132
void VR_MagHolster_FlyThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_FlyThink, 4);
	const Ent self = game::self ();
	// self.nextthink = time + 0.02; // (the player's frame flies it: VR_MagHolster_Fly)
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// vr_magholster.qc:139
float VR_MagHolster_Resting (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Resting, 2);
	float t0, t1;
	glm::vec3 v0;
	// if(VR_AxeStick_IsStuck(e))
	t0 = qc::VR_AxeStick_IsStuck(e) != 0.0f;
	if (QI(t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(vlen(e.velocity) > 0.3 * VRMetersToUnits())
	t0 = qbi::vlen(E(e)->velocity);
	t1 = 0.300000012f * qc::VRMetersToUnits();
	if (t0 > t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e.flags & FL_ONGROUND)
	if ((float)((int)E(e)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// traceline(e.origin, e.origin - '0 0 1' * (0.25 * VRMetersToUnits()), TRUE, e); // (nomonsters)
	v0 = E(e)->origin;
	t0 = 0.25f * qc::VRMetersToUnits();
	QBUILTIN(qb::traceline, E(e)->origin, v0 - (glm::vec3(0.0f, 0.0f, 1.0f) * t0), G->TRUE_, e);
	// return trace_fraction < 1;
	return G->trace_fraction < 1.0f;
}

// vr_magholster.qc:158
void VR_MagHolster_Drop (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Drop, 18);
	// e.vr_mag_fly = 0;
	Ent (e).set (&qfields::vr_mag_fly, 0.0f);
	// e.vr_mag_rest = 0;
	Ent (e).set (&qfields::vr_mag_rest, 0.0f);
	// e.movetype = MOVETYPE_TOSS;
	Ent (e).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// e.vr_rigid = 1;
	Ent (e).set (&qfields::vr_rigid, 1.0f);
	// e.velocity = '0 0 0';
	Ent (e).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.think = wpnthrow_think;
	Ent (e).set (&qfields::think, G->wpnthrow_think);
	// e.nextthink = time + 0.02;
	Ent (e).set (&qfields::nextthink, G->time + 0.0199999996f);
	// e.touch = wpnthrow_touch;
	Ent (e).set (&qfields::touch, G->wpnthrow_touch);
	// };
}

// vr_magholster.qc:171
void VR_MagHolster_Arrive (int e, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Arrive, 2);
	const Ent self = game::self ();
	float hs, flags, ternary_77504, t0, t1;
	int ternary;
	// float hs = VR_MagHolster_Hotspot(s);
	hs = qc::VR_MagHolster_Hotspot(s);
	// VR_Saw_PropStop(e); // (a chainsaw lying about running: stopped)
	qc::VR_Saw_PropStop(e);
	// float flags = e.weaponflags - (e.weaponflags & QVR_WPNFLAG_FOREGRIP_CARRIED);
	flags = E(e)->weaponflags - (float)((int)E(e)->weaponflags & (int)G->VR_ATT_DAGGER_);
	// flags = flags - (flags & QVR_WPNFLAG_SAW_STATE);
	flags = flags - (float)((int)flags & (int)G->IID_EMPATHY_SHIELDS_);
	// setHolsterWeapon(hs, e.weapon);
	qc::setHolsterWeapon(hs, E(e)->weapon);
	// setHolsterWeaponModel(hs, WeaponIdToModel(e.weapon, flags));
	I(OFS_RETURN) = qc::WeaponIdToModel(E(e)->weapon, flags);
	qc::setHolsterWeaponModel(hs, QI(F(OFS_RETURN)));
	// setHolsterWeaponFlags(hs, flags);
	qc::setHolsterWeaponFlags(hs, flags);
	// VRSetEntHolsterWeaponInst(self, hs, WeaponInst_Owned(self, e.weapon, e.weaponinst ? e.weaponinst : WeaponInst_New(0)));
	if (E(e)->weaponinst)
	{
		ternary = E(e)->weaponinst.ofs ();
	}
	else
	{
		ternary = qc::WeaponInst_New(0.0f);
	}
	I(OFS_RETURN) = qc::WeaponInst_Owned(G->self.ofs (), E(e)->weapon, ternary);
	qc::VRSetEntHolsterWeaponInst(G->self.ofs (), hs, QI(F(OFS_RETURN)));
	// VR_SoundVaried(self, CHAN_AUTO, "weapons/holster1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(G->self.ofs (), G->cVR_OffHand, QSTR(56979, "weapons/holster1.wav"), 1.0f, G->TRUE_);
	// dprint(sprintf("magholster: weapon %g (%s) home in holster %g after %.2f s of flight\n", e.weaponinst.wi_uid, e.netname, s,
	t0 = E(e)->weaponinst.bits ();
	// e.vr_mag_fly ? time - e.vr_mag_fly : 0));
	if (E(e)->vr_mag_fly != 0.0f)
	{
		ternary_77504 = G->time - E(e)->vr_mag_fly;
	}
	else
	{
		ternary_77504 = 0.0f;
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58463, "magholster: weapon %g (%s) home in holster %g after %.2f s o..."), E(QI(t0))->wi_uid, E(e)->netname.bits (), s, ternary_77504));
	// self.vr_mag_flying = self.vr_mag_flying - (self.vr_mag_flying & VR_MagHolster_Bit(s));
	t0 = self->vr_mag_flying;
	t1 = self->vr_mag_flying;
	t1 = (float)((int)t1 & (int)qc::VR_MagHolster_Bit(s));
	t0 = t0 - t1;
	self.set (&qfields::vr_mag_flying, t0);
	// remove(e);
	QBUILTIN(qb::remove, e);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// };
}

// vr_magholster.qc:191
void VR_MagHolster_Launch (int e, float s, int why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Launch, 2);
	const Ent self = game::self ();
	float zv, t0, t1;
	glm::vec3 v0;
	// if(VR_AxeStick_IsStuck(e))
	t0 = qc::VR_AxeStick_IsStuck(e) != 0.0f;
	if (QI(t0))
	{
		// VR_AxeStick_PulledOut(e); // (out of what it was stuck in)
		qc::VR_AxeStick_PulledOut(e);
	}
	// e.vr_mag_fly = time;
	Ent (e).set (&qfields::vr_mag_fly, G->time);
	// e.vr_mag_from = e.origin;
	Ent (e).set (&qfields::vr_mag_from, E(e)->origin);
	// e.vr_rigid = 0;
	Ent (e).set (&qfields::vr_rigid, 0.0f);
	// e.movetype = MOVETYPE_NOCLIP;
	Ent (e).set (&qfields::movetype, G->FL_CLIENT_);
	// e.flags = e.flags - (e.flags & FL_ONGROUND);
	t0 = E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_ONGROUND_);
	Ent (e).set (&qfields::flags, t0);
	// e.velocity = '0 0 0';
	Ent (e).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.avelocity = '0 0 0';
	Ent (e).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.vr_spin = '0 0 0';
	Ent (e).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.think = VR_MagHolster_FlyThink;
	Ent (e).set (&qfields::think, G->VR_MagHolster_FlyThink);
	// e.nextthink = time + 0.02;
	Ent (e).set (&qfields::nextthink, G->time + 0.0199999996f);
	// e.touch = SUB_Null; // (it hurts nothing on the way, you least of all; a hand still catches it: its handtouch)
	Ent (e).set (&qfields::touch, G->SUB_Null);
	// e.throwhit = QVR_THROWHIT_HIT;
	Ent (e).set (&qfields::throwhit, G->TRUE_);
	// self.vr_mag_flying = self.vr_mag_flying | VR_MagHolster_Bit(s);
	t0 = self->vr_mag_flying;
	t0 = (float)((int)t0 | (int)qc::VR_MagHolster_Bit(s));
	self.set (&qfields::vr_mag_flying, t0);
	// float zv = min(1, cvar_hget(cvarh_vr_magholster_zip_volume));
	zv = qbi::min_(1.0f, qbi::cvar_hget(G->cvarh_vr_magholster_zip_volume));
	// if(zv > 0)
	if (zv > 0.0f)
	{
		// VR_SoundVaried(self, CHAN_AUTO, "vr/magholster_zip.wav", zv, ATTN_NORM);
		qc::VR_SoundVaried(G->self.ofs (), G->cVR_OffHand, QSTR(56982, "vr/magholster_zip.wav"), zv, G->TRUE_);
	}
	// e.weaponinst.wi_uid, e.netname, s, why, vlen(e.origin - VR_MagHolster_Home(self, s)) / VRMetersToUnits(),
	t0 = E(e)->weaponinst.bits ();
	v0 = E(e)->origin;
	t1 = qbi::vlen(v0 - qc::VR_MagHolster_Home(G->self.ofs (), s));
	t1 = t1 / qc::VRMetersToUnits();
	// time - e.vr_mag_since));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58464, "magholster: weapon %g (%s) flies home to holster %g (%s), %...."), E(QI(t0))->wi_uid, E(e)->netname.bits (), s, why, t1, G->time - E(e)->vr_mag_since));
	// };
}

// vr_magholster.qc:222
glm::vec3 VR_MagHolster_FlyPoint (int e, glm::vec3 xHome, float t)
{
	const FnFrame frame (fnum::VR_MagHolster_FlyPoint, 5);
	float k, lift, t0, t1;
	glm::vec3 v0;
	// float k = t * t * (3 - 2 * t);
	k = (t * t) * (3.0f - (2.0f * t));
	// float lift = min(0.5 * VRMetersToUnits(), 0.25 * vlen(xHome - e.vr_mag_from));
	t0 = 0.5f * qc::VRMetersToUnits();
	t1 = 0.25f * qbi::vlen(xHome - E(e)->vr_mag_from);
	lift = qbi::min_(t0, t1);
	// return e.vr_mag_from + (xHome - e.vr_mag_from) * k + '0 0 1' * (4 * t * (1 - t) * lift);
	v0 = E(e)->vr_mag_from + ((xHome - E(e)->vr_mag_from) * k);
	return v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * (((4.0f * t) * (1.0f - t)) * lift));
}

// vr_magholster.qc:230
void VR_MagHolster_Fly (int e, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Fly, 2);
	const Ent self = game::self ();
	float flight, t, dt, t0, t1;
	glm::vec3 next, v0;
	// float flight = max(0.05, cvar_hget(cvarh_vr_magholster_flight_time));
	flight = qbi::max_(0.0500000007f, qbi::cvar_hget(G->cvarh_vr_magholster_flight_time));
	// float t = (time - e.vr_mag_fly) / flight;
	t = (G->time - E(e)->vr_mag_fly) / flight;
	// if(t >= 1)
	if (t >= 1.0f)
	{
		// if(getHolsterWeapon(VR_MagHolster_Hotspot(s)) == WID_FIST)
		t0 = qc::getHolsterWeapon(qc::VR_MagHolster_Hotspot(s)) == 0.0f;
		if (QI(t0))
		{
			// VR_MagHolster_Arrive(e, s);
			qc::VR_MagHolster_Arrive(e, s);
			// return;
			return;
		}
		// dprint(sprintf("magholster: holster %g taken meanwhile: weapon %g drops where it got to\n", s, e.weaponinst.wi_uid));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58465, "magholster: holster %g taken meanwhile: weapon %g drops wher..."), s, E(E(e)->weaponinst)->wi_uid));
		// self.vr_mag_flying = self.vr_mag_flying - (self.vr_mag_flying & VR_MagHolster_Bit(s));
		t0 = self->vr_mag_flying;
		t1 = self->vr_mag_flying;
		t1 = (float)((int)t1 & (int)qc::VR_MagHolster_Bit(s));
		t0 = t0 - t1;
		self.set (&qfields::vr_mag_flying, t0);
		// VR_MagHolster_Drop(e);
		qc::VR_MagHolster_Drop(e);
		// return;
		return;
	}
	// float dt = max(frametime, 0.001);
	dt = qbi::max_(G->frametime, 0.00100000005f);
	// vector next = VR_MagHolster_FlyPoint(e, VR_MagHolster_Home(self, s), min(1, t + dt / flight));
	QSETV(OFS_RETURN, qc::VR_MagHolster_Home(G->self.ofs (), s));
	v0 = QV(OFS_RETURN);
	F(OFS_RETURN) = qbi::min_(1.0f, t + (dt / flight));
	next = qc::VR_MagHolster_FlyPoint(e, v0, F(OFS_RETURN));
	// e.velocity = (next - e.origin) * (1 / dt);
	v0 = (next - E(e)->origin) * (1.0f / dt);
	Ent (e).set (&qfields::velocity, v0);
	// e.angles_z = e.angles_z * 0.85; // (levels out on the way)
	QSETF(e, fld::angles_z, 260164, E(e)->angles.z * 0.850000024f);
	// };
}

// vr_magholster.qc:255
void VR_MagHolster_Press (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Press, 2);
	const Ent self = game::self ();
	float hs, ternary, s, uid, held, k, t7, t11;
	int inst, ternary_77507;
	// float hs = VR_HAND_FIELD(self, xHand, mainhand_hotspot, offhand_hotspot);
	if (xHand == G->TRUE_)
	{
		ternary = self->mainhand_hotspot;
	}
	else
	{
		ternary = self->offhand_hotspot;
	}
	hs = ternary;
	// if(!isHolsterHotspot(hs))
	if (!QI(((hs >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (hs <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) * (hs != G->AID_PLASMA_)))
	{
		// return;
		return;
	}
	// if(getWeaponMode() != QVR_WEAPONMODE_IMMERSIVE)
	F(OFS_RETURN) = qc::getWeaponMode();
	if (F(OFS_RETURN) != G->cVR_OffHand)
	{
		// sprint(self, "Magnetic holsters need Weapon Mode Immersive.\n");
		qc::sprint(G->self.ofs (), QSTR(58466, "Magnetic holsters need Weapon Mode Immersive.\n"));
		// return;
		return;
	}
	// float s = VRHolsterToIndex(hs);
	s = (hs - G->QVR_HS_LEFT_SHOULDER_HOLSTER_) - (hs > G->AID_PLASMA_);
	// float uid = VR_MagHolster_Bound(self, s);
	uid = qc::VR_MagHolster_Bound(G->self.ofs (), s);
	// if(uid)
	if (uid != 0.0f)
	{
		// VR_MagHolster_SetBound(self, s, 0);
		qc::VR_MagHolster_SetBound(G->self.ofs (), s, 0.0f);
		// VR_SoundVaried(self, VRGetHandChannel(xHand), "vr/flashlight_detach.wav", 0.8, ATTN_NORM);
		qc::VR_SoundVaried(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(56981, "vr/flashlight_detach.wav"), 0.800000012f, G->TRUE_);
		// VR_Haptic_LampDetach(xHand);
		qc::VR_Haptic_LampDetach(xHand);
		// dprint(sprintf("magholster: holster %g unbound (weapon %g)\n", s, uid));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58467, "magholster: holster %g unbound (weapon %g)\n"), s, uid));
		// return;
		return;
	}
	// if(getHolsterWeapon(hs) == WID_FIST)
	t7 = qc::getHolsterWeapon(hs) == 0.0f;
	if (QI(t7))
	{
		// float held = VRGetEntWeapon(self, xHand);
		held = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		// if(held == WID_FIST)
		if (held == 0.0f)
		{
			// VRHolsterHapticBuzz(self, xHand, hs);
			qc::VRHolsterHapticBuzz(G->self.ofs (), xHand, hs);
			// return;
			return;
		}
		// inst = WeaponInst_Ensure(self, VRGetEntWeaponInst(self, xHand), held, 0);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		inst = qc::WeaponInst_Ensure(G->self.ofs (), QI(F(OFS_RETURN)), held, 0.0f);
		// VRSetEntWeaponInst(self, xHand, inst);
		qc::VRSetEntWeaponInst(G->self.ofs (), xHand, inst);
		// else
		// inst = WeaponInst_Ensure(self, VRGetEntHolsterWeaponInst(self, hs), getHolsterWeapon(hs), 0);
	}
	else
	{
		I(OFS_RETURN) = qc::VRGetEntHolsterWeaponInst(G->self.ofs (), hs);
		t11 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::getHolsterWeapon(hs);
		inst = qc::WeaponInst_Ensure(G->self.ofs (), QI(t11), F(OFS_RETURN), 0.0f);
		// VRSetEntHolsterWeaponInst(self, hs, inst);
		qc::VRSetEntHolsterWeaponInst(G->self.ofs (), hs, inst);
		// for(float k = 0; k < 6; k++)
	}
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 6.0f)) break;
		// if(VR_MagHolster_Bound(self, k) == inst.wi_uid)
		F(OFS_RETURN) = qc::VR_MagHolster_Bound(G->self.ofs (), k);
		if (F(OFS_RETURN) == E(inst)->wi_uid)
		{
			// VR_MagHolster_SetBound(self, k, 0); // (one holster a weapon: bound here now)
			qc::VR_MagHolster_SetBound(G->self.ofs (), k, 0.0f);
		}
		// }
		k = k + 1.0f;
	}
	// VR_MagHolster_SetBound(self, s, inst.wi_uid);
	qc::VR_MagHolster_SetBound(G->self.ofs (), s, E(inst)->wi_uid);
	// VR_SoundVaried(self, VRGetHandChannel(xHand), "vr/flashlight_attach.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(56980, "vr/flashlight_attach.wav"), 1.0f, G->TRUE_);
	// VR_Haptic_LampAttach(xHand);
	qc::VR_Haptic_LampAttach(xHand);
	// xHand == cVR_MainHand ? "main" : "off"));
	if (xHand == G->TRUE_)
	{
		ternary_77507 = QSTR(53500, "main");
	}
	else
	{
		ternary_77507 = QSTR(53501, "off");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58468, "magholster: weapon %g bound to holster %g by the %s hand\n"), E(inst)->wi_uid, s, ternary_77507));
	// };
}

// vr_magholster.qc:311
void VR_MagHolster_Watch (float s, float xNow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Watch, 3);
	const Ent self = game::self ();
	float uid, bit, at, land, landed, after, beyond, t0;
	int ternary, ternary_77505, e, t1;
	glm::vec3 v0;
	// float uid = VR_MagHolster_Bound(self, s);
	uid = qc::VR_MagHolster_Bound(G->self.ofs (), s);
	// if(!uid)
	if (!QI(uid))
	{
		// return;
		return;
	}
	// float bit = VR_MagHolster_Bit(s);
	bit = qc::VR_MagHolster_Bit(s);
	// float at = VR_MagHolster_Carried(self, uid);
	at = qc::VR_MagHolster_Carried(G->self.ofs (), uid);
	// if(at)
	if (at != 0.0f)
	{
		// if(self.vr_mag_flying & bit)
		if ((float)((int)self->vr_mag_flying & (int)bit) != 0.0f)
		{
			// self.vr_mag_flying = self.vr_mag_flying - bit;
			self.set (&qfields::vr_mag_flying, self->vr_mag_flying - bit);
			// at == 7 ? "the main hand" : (at == 8 ? "the off hand" : "a holster")));
			if (at == 7.0f)
			{
				ternary = QSTR(58470, "the main hand");
			}
			else
			{
				if (at == 8.0f)
				{
					ternary_77505 = QSTR(58471, "the off hand");
				}
				else
				{
					ternary_77505 = QSTR(53481, "a holster");
				}
				ternary = ternary_77505;
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58469, "magholster: weapon %g caught on its way home (%s)\n"), uid, ternary));
		}
		// return; // (held, or in a holster: on the body)
		return;
	}
	// entity e = VR_MagHolster_Prop(uid);
	e = qc::VR_MagHolster_Prop(uid);
	// if(!e)
	if (!e)
	{
		// if(!WeaponInst_Find(uid))
		t0 = QF(qc::WeaponInst_Find(uid));
		if (!QI(t0))
		{
			// VR_MagHolster_SetBound(self, s, 0); // (the weapon is gone: used up, discarded, destroyed)
			qc::VR_MagHolster_SetBound(G->self.ofs (), s, 0.0f);
			// self.vr_mag_flying = self.vr_mag_flying - (self.vr_mag_flying & bit);
			t0 = self->vr_mag_flying - (float)((int)self->vr_mag_flying & (int)bit);
			self.set (&qfields::vr_mag_flying, t0);
			// dprint(sprintf("magholster: weapon %g is gone: holster %g unbound\n", uid, s));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58472, "magholster: weapon %g is gone: holster %g unbound\n"), uid, s));
		}
		// return; // (somewhere else: in another's hands)
		return;
	}
	// if(e.vr_mag_fly)
	if (E(e)->vr_mag_fly != 0.0f)
	{
		// VR_MagHolster_Fly(e, s);
		qc::VR_MagHolster_Fly(e, s);
		// return;
		return;
	}
	// if(!e.vr_mag_since)
	if (!QI(E(e)->vr_mag_since))
	{
		// e.vr_mag_since = time;
		Ent (e).set (&qfields::vr_mag_since, G->time);
	}
	// float land = cvar_hget(cvarh_vr_magholster_land_time);
	land = qbi::cvar_hget(G->cvarh_vr_magholster_land_time);
	// float landed = TRUE;
	landed = G->TRUE_;
	// if(land > 0)
	if (land > 0.0f)
	{
		// if(!VR_MagHolster_Resting(e))
		t0 = qc::VR_MagHolster_Resting(e);
		if (!QI(t0))
		{
			// e.vr_mag_rest = 0;
			Ent (e).set (&qfields::vr_mag_rest, 0.0f);
			// else if(!e.vr_mag_rest)
		}
		else if (!QI(E(e)->vr_mag_rest))
		{
			// e.vr_mag_rest = time;
			Ent (e).set (&qfields::vr_mag_rest, G->time);
			// time - e.vr_mag_since, vlen(e.origin - VR_MagHolster_Home(self, s)) / VRMetersToUnits()));
			t0 = G->time - E(e)->vr_mag_since;
			v0 = E(e)->origin;
			t1 = QI(qbi::vlen(v0 - qc::VR_MagHolster_Home(G->self.ofs (), s)));
			t1 = QI(QF(t1) / qc::VRMetersToUnits());
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58473, "magholster: weapon %g at rest %.2f s out of the hands, %.2f ..."), uid, t0, t1));
		}
		// landed = (e.vr_mag_rest && time - e.vr_mag_rest >= land);
		t0 = E(e)->vr_mag_rest;
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI((G->time - E(e)->vr_mag_rest) >= land);
		}
		landed = t0 && QF(t1);
	}
	// if(e.fg_state || getHolsterWeapon(VR_MagHolster_Hotspot(s)) != WID_FIST)
	t0 = E(e)->fg_state;
	t1 = QI(t0 != 0.0f);
	if (!t1)
	{
		t1 = QI(qc::getHolsterWeapon(qc::VR_MagHolster_Hotspot(s)) != 0.0f);
	}
	if (t0 || QF(t1))
	{
		// return; // (a force grab pulls it; the holster is taken: it waits)
		return;
	}
	// float after = cvar_hget(cvarh_vr_magholster_return_time);
	after = qbi::cvar_hget(G->cvarh_vr_magholster_return_time);
	// float beyond = cvar_hget(cvarh_vr_magholster_return_distance) * VRMetersToUnits();
	t0 = qbi::cvar_hget(G->cvarh_vr_magholster_return_distance);
	beyond = t0 * qc::VRMetersToUnits();
	// if(xNow)
	if (xNow != 0.0f)
	{
		// VR_MagHolster_Launch(e, s, "called");
		qc::VR_MagHolster_Launch(e, s, QSTR(58474, "called"));
		// };
		return;
	}
	// else if(!landed)
	if (!QI(landed))
	{
		// return; // (still in the air, rolling, or only just come to rest)
		return;
	}
	// else if(after > 0 && time - e.vr_mag_since >= after)
	t0 = after > 0.0f;
	if (QI(t0))
	{
		t1 = QI((G->time - E(e)->vr_mag_since) >= after);
	}
	if (t0 && QF(t1))
	{
		// VR_MagHolster_Launch(e, s, "time");
		qc::VR_MagHolster_Launch(e, s, QSTR(58475, "time"));
		// };
		return;
	}
	// else if(beyond > 0 && vlen(e.origin - VR_MagHolster_Home(self, s)) >= beyond)
	t0 = beyond > 0.0f;
	if (QI(t0))
	{
		v0 = E(e)->origin;
		t1 = QI(qbi::vlen(v0 - qc::VR_MagHolster_Home(G->self.ofs (), s)) >= beyond);
	}
	if (t0 && QF(t1))
	{
		// VR_MagHolster_Launch(e, s, "distance");
		qc::VR_MagHolster_Launch(e, s, QSTR(58476, "distance"));
	}
	// };
}

// vr_magholster.qc:392
void VR_MagHolster_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_Frame, 2);
	const Ent self = game::self ();
	float t1 = F(83820); // (read before written on a path: the VM's slot)
	float press, s, t0;
	// float press = magholsterpoll(self);
	press = QBUILTINF(qb::magholsterpoll, G->self);
	// if(!cvar_hget(cvarh_vr_magholster) || getWeaponMode() != QVR_WEAPONMODE_IMMERSIVE || self.health <= 0)
	t0 = !qbi::cvar_hget(G->cvarh_vr_magholster);
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::getWeaponMode();
		t1 = F(OFS_RETURN) != G->cVR_OffHand;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = self->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// return; // (the bindings kept; nothing comes back)
		return;
	}
	// if(press & 1) { VR_MagHolster_Press(cVR_OffHand); }
	if ((float)((int)press & (int)1.0f) != 0.0f)
	{
		qc::VR_MagHolster_Press(G->cVR_OffHand);
	}
	// if(press & 2) { VR_MagHolster_Press(cVR_MainHand); }
	if ((float)((int)press & (int)2.0f) != 0.0f)
	{
		qc::VR_MagHolster_Press(G->TRUE_);
	}
	// if(!(self.vr_magbind0 || self.vr_magbind1 || self.vr_magbind2 || self.vr_magbind3 || self.vr_magbind4 || self.vr_magbind5))
	t0 = self->vr_magbind0;
	t0 = t0 || self->vr_magbind1;
	t0 = t0 || self->vr_magbind2;
	t0 = t0 || self->vr_magbind3;
	t0 = t0 || self->vr_magbind4;
	if (!(t0 || self->vr_magbind5))
	{
		// return;
		return;
	}
	// for(float s = 0; s < 6; s++)
	s = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(s < 6.0f)) break;
		// VR_MagHolster_Watch(s, press & 4);
		qc::VR_MagHolster_Watch(s, (float)((int)press & (int)4.0f));
		// }
		s = s + 1.0f;
	}
	// };
}

// vr_magholster.qc:412
void VR_MagHolster_EncodeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_EncodeParms, 4);
	const Ent self = game::self ();
	float t1 = F(83820); // (read before written on a path: the VM's slot)
	float k, s, uid, t0;
	int e;
	// parm73 = 0;
	G->parm73 = 0.0f;
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;
		return;
	}
	// float k = 1;
	k = 1.0f;
	// for(float s = 0; s < 6; s++)
	s = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(s < 6.0f)) break;
		// float uid = VR_MagHolster_Bound(self, s);
		uid = qc::VR_MagHolster_Bound(G->self.ofs (), s);
		// if(uid && !VR_MagHolster_Carried(self, uid) && cvar_hget(cvarh_vr_magholster) &&
		t0 = uid != 0.0f;
		if (QI(t0))
		{
			t0 = !qc::VR_MagHolster_Carried(G->self.ofs (), uid);
		}
		t0 = (uid && t0) && qbi::cvar_hget(G->cvarh_vr_magholster);
		if (QI(t0))
		{
			// getHolsterWeapon(VR_MagHolster_Hotspot(s)) == WID_FIST)
			t1 = qc::getHolsterWeapon(qc::VR_MagHolster_Hotspot(s)) == 0.0f;
		}
		if (t0 && t1)
		{
			// entity e = VR_MagHolster_Prop(uid);
			e = qc::VR_MagHolster_Prop(uid);
			// if(e)
			if (e)
			{
				// VR_MagHolster_Arrive(e, s);
				qc::VR_MagHolster_Arrive(e, s);
			}
			// parm73 = parm73 + VR_MagHolster_Carried(self, uid) * k;
		}
		t0 = qc::VR_MagHolster_Carried(G->self.ofs (), uid) * k;
		G->parm73 = G->parm73 + t0;
		// k = k * 16;
		k = k * 16.0f;
		// }
		s = s + 1.0f;
	}
	// };
}

// vr_magholster.qc:438
void VR_MagHolster_DecodeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagHolster_DecodeParms, 4);
	const Ent self = game::self ();
	float v, s, at;
	int inst, t0;
	// float v = parm73;
	v = G->parm73;
	// self.vr_mag_flying = 0;
	self.set (&qfields::vr_mag_flying, 0.0f);
	// for(float s = 0; s < 6; s++)
	s = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(s < 6.0f)) break;
		// float at = v - floor(v / 16) * 16;
		t0 = QI(qbi::floor(v / 16.0f) * 16.0f);
		at = v - QF(t0);
		// v = floor(v / 16);
		v = qbi::floor(v / 16.0f);
		// entity inst = world;
		inst = G->world.ofs ();
		// if(at == 1) { inst = self.holsterweaponinst0; }
		if (at == 1.0f)
		{
			inst = self->holsterweaponinst0.ofs ();
		}
		// if(at == 2) { inst = self.holsterweaponinst1; }
		if (at == 2.0f)
		{
			inst = self->holsterweaponinst1.ofs ();
		}
		// if(at == 3) { inst = self.holsterweaponinst2; }
		if (at == 3.0f)
		{
			inst = self->holsterweaponinst2.ofs ();
		}
		// if(at == 4) { inst = self.holsterweaponinst3; }
		if (at == 4.0f)
		{
			inst = self->holsterweaponinst3.ofs ();
		}
		// if(at == 5) { inst = self.holsterweaponinst4; }
		if (at == 5.0f)
		{
			inst = self->holsterweaponinst4.ofs ();
		}
		// if(at == 6) { inst = self.holsterweaponinst5; }
		if (at == 6.0f)
		{
			inst = self->holsterweaponinst5.ofs ();
		}
		// if(at == 7) { inst = self.weaponinst; }
		if (at == 7.0f)
		{
			inst = self->weaponinst.ofs ();
		}
		// if(at == 8) { inst = self.weaponinst2; }
		if (at == 8.0f)
		{
			inst = self->weaponinst2.ofs ();
		}
		// VR_MagHolster_SetBound(self, s, inst.wi_uid);
		qc::VR_MagHolster_SetBound(G->self.ofs (), s, E(inst)->wi_uid);
		// }
		s = s + 1.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MagHolster_Bound ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MagHolster_Bound (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_MagHolster_SetBound ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_SetBound (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_MagHolster_Hotspot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MagHolster_Hotspot (F(OFS_PARM0));
}
void VR_MagHolster_SlotOf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MagHolster_SlotOf (F(OFS_PARM0));
}
void VR_MagHolster_DrawSound ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_DrawSound (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_MagHolster_Bit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MagHolster_Bit (F(OFS_PARM0));
}
void VR_MagHolster_Home ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_MagHolster_Home (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_MagHolster_Carried ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MagHolster_Carried (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_MagHolster_Prop ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_MagHolster_Prop (F(OFS_PARM0));
}
void VR_MagHolster_FlyThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_FlyThink ();
	QCPP_DONEG();
}
void VR_MagHolster_Resting ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MagHolster_Resting (I(OFS_PARM0));
}
void VR_MagHolster_Drop ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_Drop (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_MagHolster_Arrive ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_Arrive (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_MagHolster_Launch ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_Launch (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_MagHolster_FlyPoint ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_MagHolster_FlyPoint (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_MagHolster_Fly ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_Fly (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_MagHolster_Press ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_Press (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_MagHolster_Watch ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_Watch (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_MagHolster_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_Frame ();
	QCPP_DONEG();
}
void VR_MagHolster_EncodeParms ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_EncodeParms ();
	QCPP_DONEG();
}
void VR_MagHolster_DecodeParms ()
{
	float *const qg = qcvm->globals;
	qc::VR_MagHolster_DecodeParms ();
	QCPP_DONEG();
}
} // namespace qct
