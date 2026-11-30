// vr_util.cpp -- the game code of QuakeC's vr_util.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_util.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int offhand_melee_hit_sound_played = 626;
constexpr int melee_hit_sound_played = 623;
constexpr int offhand_attack_finished = 620;
constexpr int attack_finished = 475;
constexpr int weaponframe2 = 127;
constexpr int weaponframe = 52;
constexpr int ammocounter2 = 216;
constexpr int ammocounter = 105;
constexpr int weaponflags2 = 128;
constexpr int weaponflags = 124;
constexpr int weaponclipsize2 = 140;
constexpr int weaponclipsize = 139;
constexpr int offHandLavaGunFired = 634;
constexpr int mainHandLavaGunFired = 633;
constexpr int weapon2 = 125;
constexpr int weapon = 50;
constexpr int vrbits0 = 343;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int makeforward = 200;
constexpr int weaponfired = 76;
constexpr int find = 17;
} // namespace qb
} // namespace

namespace qc
{

// vr_util.qc:45
float isHolsterHotspot (float xHotspot)
{
	QCPP_ENTERF(392, 6);
	float t0;
	// return (xHotspot >= QVR_HS_LEFT_SHOULDER_HOLSTER) * (xHotspot <= QVR_HS_RIGHT_UPPER_HOLSTER) *
	t0 = (xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// (xHotspot != QVR_HS_HAND_SWITCH);
	return QRET(t0 * (xHotspot != G->AID_PLASMA_));
}


// vr_util.qc:59:VR_IMPL_MAKE_VECTOR_GETTER:1
glm::vec3 VRGetHandPos (float xHand)
{
	QCPP_ENTERF(393, 8);
	glm::vec3 v0;
	v0 = E(G->self)->handpos * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand)));
}


// vr_util.qc:63:VR_IMPL_MAKE_VECTOR_GETTER:1
glm::vec3 VRGetHandRot (float xHand)
{
	QCPP_ENTERF(394, 8);
	glm::vec3 v0;
	v0 = E(G->self)->handrot * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(G->self)->offhandrot * float(xHand == G->cVR_OffHand)));
}


// vr_util.qc:67:VR_IMPL_MAKE_VECTOR_GETTER:1
glm::vec3 VRGetHandVel (float xHand)
{
	QCPP_ENTERF(395, 8);
	glm::vec3 v0;
	v0 = E(G->self)->handvel * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(G->self)->offhandvel * float(xHand == G->cVR_OffHand)));
}


// vr_util.qc:71:VR_IMPL_MAKE_VECTOR_GETTER:1
glm::vec3 VRGetHandThrowVel (float xHand)
{
	QCPP_ENTERF(396, 8);
	glm::vec3 v0;
	v0 = E(G->self)->handthrowvel * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(G->self)->offhandthrowvel * float(xHand == G->cVR_OffHand)));
}


// vr_util.qc:75:VR_IMPL_MAKE_VECTOR_GETTER:1
glm::vec3 VRGetHandAVel (float xHand)
{
	QCPP_ENTERF(397, 8);
	glm::vec3 v0;
	v0 = E(G->self)->handavel * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(G->self)->offhandavel * float(xHand == G->cVR_OffHand)));
}


// vr_util.qc:79:VR_IMPL_MAKE_VECTOR_GETTER:1
glm::vec3 VRGetHandThrowPos (float xHand)
{
	QCPP_ENTERF(398, 8);
	glm::vec3 v0;
	v0 = E(G->self)->handthrowpos * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(G->self)->offhandthrowpos * float(xHand == G->cVR_OffHand)));
}


// vr_util.qc:83:VR_IMPL_MAKE_VECTOR_GETTER:1
glm::vec3 VRGetHandThrowFlick (float xHand)
{
	QCPP_ENTERF(399, 8);
	glm::vec3 v0;
	v0 = E(G->self)->handthrowflick * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(G->self)->offhandthrowflick * float(xHand == G->cVR_OffHand)));
}


// vr_util.qc:87:VR_IMPL_MAKE_FLOAT_GETTER:1
float VRGetHandThrowAge (float xHand)
{
	QCPP_ENTERF(400, 8);
	float t0;
	t0 = E(G->self)->handthrowage * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(G->self)->offhandthrowage * (xHand == G->cVR_OffHand)));
}


// vr_util.qc:91:VR_IMPL_MAKE_VECTOR_GETTER:1
glm::vec3 VRGetMuzzlePos (float xHand)
{
	QCPP_ENTERF(401, 8);
	glm::vec3 v0;
	v0 = E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand)));
}


// vr_util.qc:96
glm::vec3 VRGetWeaponFireRot (float xHand)
{
	QCPP_ENTERF(402, 9);
	glm::vec3 r, v0;
	// vector r = VR_IMPL_SELECT(xHand, self.offshotrot, self.shotrot);
	v0 = E(G->self)->shotrot * float(xHand != G->cVR_OffHand);
	r = v0 + (E(G->self)->offshotrot * float(xHand == G->cVR_OffHand));
	// if(r == '0 0 0')
	if (qveq(r, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return VRGetHandRot(xHand);
		return QRET((E(G->self)->handrot * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandrot * float(xHand == G->cVR_OffHand)));
	}
	// return r;
	return QRET(r);
}

// vr_util.qc:106
glm::vec3 VRGetWeaponFireRotFwd (float xHand)
{
	QCPP_ENTERF(403, 2);
	// makeforward(VRGetWeaponFireRot(xHand));
	QBUILTIN(qb::makeforward, qc::VRGetWeaponFireRot(xHand));
	// return v_forward;
	return QRET(G->v_forward);
}

// vr_util.qc:122
void VR_WeaponFired (float xHand)
{
	QCPP_ENTERF(404, 4);
	// if(self.flags & FL_CLIENT)
	if ((float)((int)E(G->self)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// vr_wfired_shots++;
		G->vr_wfired_shots = G->vr_wfired_shots + 1.0f;
	}
	// if(vr_fire_prop != world && (self.flags & FL_CLIENT))
	if (G->vr_fire_prop != G->world && (float)((int)E(G->self)->flags & (int)G->FL_CLIENT_))
	{
		// vr_wfired_propshots++;
		G->vr_wfired_propshots = G->vr_wfired_propshots + 1.0f;
		// weaponfired(vr_fire_prop, -1);
		QBUILTIN(qb::weaponfired, G->vr_fire_prop, -1.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// weaponfired(self, xHand);
	QBUILTIN(qb::weaponfired, G->self, xHand);
	// };
	QCPP_LEAVE(); return;
}

// vr_util.qc:139
glm::vec3 VRForwardOf (glm::vec3 xAngles)
{
	QCPP_ENTERF(405, 3);
	glm::vec3 oldForward, forward;
	// vector oldForward = v_forward;
	oldForward = G->v_forward;
	// makeforward(xAngles);
	QBUILTIN(qb::makeforward, xAngles);
	// vector forward = v_forward;
	forward = G->v_forward;
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// return forward;
	return QRET(forward);
}

// vr_util.qc:151
int asPainFn (int fn)
{
	QCPP_ENTERF(406, 1);
	// return fn;
	return QRET(fn);
}

// vr_util.qc:156
int fromPainToTouchFn (int fn)
{
	QCPP_ENTERF(407, 1);
	// return fn;
	return QRET(fn);
}


// vr_util.qc:166:VR_IMPL_MAKE_FLOAT_GETTER:1
float VRGetMeleeHitSoundPlayed (float xHand)
{
	QCPP_ENTERF(408, 8);
	float t0;
	t0 = E(G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand)));
}


// vr_util.qc:170:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetMeleeHitSoundPlayed (float xHand, float xValue)
{
	QCPP_ENTERF(409, 2);
	if (xHand == G->cVR_OffHand)
	{
		QSETF(G->self, fld::offhand_melee_hit_sound_played, 83673, xValue);
		QCPP_LEAVE(); return;
	}
	QSETF(G->self, fld::melee_hit_sound_played, 83676, xValue);
	QCPP_LEAVE(); return;
}


// vr_util.qc:174:VR_IMPL_MAKE_FLOAT_GETTER:1
float VRGetGunChannel (float xHand)
{
	QCPP_ENTERF(410, 5);
	return QRET((xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)));
}


// vr_util.qc:179
void VR_SoundVaried (int e, float chan, int samp, float vol, float atten)
{
	QCPP_ENTERF(411, 2);
	float j, t0;
	// float j = min(25, cvar_hget(cvarh_vr_snd_pitch_jitter));
	j = qbi::min_(25.0f, qbi::cvar_hget(G->cvarh_vr_snd_pitch_jitter));
	// if(j <= 0)
	if (j <= 0.0f)
	{
		// sound(e, chan, samp, vol, atten);
		qc::sound(e, chan, samp, vol, atten);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound_pitch(e, chan, samp, vol, atten, 100 + crandom() * j);
	t0 = qc::crandom() * j;
	qc::sound_pitch(e, chan, samp, vol, atten, 100.0f + t0);
	// };
	QCPP_LEAVE(); return;
}


// vr_util.qc:192:VR_IMPL_MAKE_FLOAT_GETTER:1
float VRGetHandChannel (float xHand)
{
	QCPP_ENTERF(412, 6);
	return QRET((G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)));
}


// vr_util.qc:196:VR_IMPL_MAKE_FLOAT_GETTER:1
float VRGetFireButtonPressed (float xHand)
{
	QCPP_ENTERF(413, 8);
	float t0;
	t0 = E(G->self)->button0 * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(G->self)->button3 * (xHand == G->cVR_OffHand)));
}


// vr_util.qc:200:VR_IMPL_MAKE_FLOAT_GETTER:1
float VRGetAttackFinished (float xHand)
{
	QCPP_ENTERF(414, 8);
	float t0;
	t0 = E(G->self)->attack_finished * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(G->self)->offhand_attack_finished * (xHand == G->cVR_OffHand)));
}


// vr_util.qc:204:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetAttackFinished (float xHand, float xValue)
{
	QCPP_ENTERF(415, 2);
	if (xHand == G->cVR_OffHand)
	{
		QSETF(G->self, fld::offhand_attack_finished, 83734, xValue);
		QCPP_LEAVE(); return;
	}
	QSETF(G->self, fld::attack_finished, 83737, xValue);
	QCPP_LEAVE(); return;
}


// vr_util.qc:208:VR_IMPL_MAKE_FLOAT_GETTER:1
float VRGetWeaponFrame (float xHand)
{
	QCPP_ENTERF(416, 8);
	float t0;
	t0 = E(G->self)->weaponframe * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(G->self)->weaponframe2 * (xHand == G->cVR_OffHand)));
}


// vr_util.qc:212:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetWeaponFrame (float xHand, float xValue)
{
	QCPP_ENTERF(417, 2);
	if (xHand == G->cVR_OffHand)
	{
		QSETF(G->self, fld::weaponframe2, 83750, xValue);
		QCPP_LEAVE(); return;
	}
	QSETF(G->self, fld::weaponframe, 83753, xValue);
	QCPP_LEAVE(); return;
}


// vr_util.qc:216:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetAmmoCounter (float xHand, float xValue)
{
	QCPP_ENTERF(418, 2);
	if (xHand == G->cVR_OffHand)
	{
		QSETF(G->self, fld::ammocounter2, 83758, xValue);
		QCPP_LEAVE(); return;
	}
	QSETF(G->self, fld::ammocounter, 83761, xValue);
	QCPP_LEAVE(); return;
}


// vr_util.qc:220:VR_IMPL_MAKE_FLOAT_GETTER:1
float VRGetWeaponFlags (float xHand)
{
	QCPP_ENTERF(419, 8);
	float t0;
	t0 = E(G->self)->weaponflags * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand)));
}


// vr_util.qc:224:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetWeaponFlags (float xHand, float xValue)
{
	QCPP_ENTERF(420, 2);
	if (xHand == G->cVR_OffHand)
	{
		QSETF(G->self, fld::weaponflags2, 83774, xValue);
		QCPP_LEAVE(); return;
	}
	QSETF(G->self, fld::weaponflags, 83777, xValue);
	QCPP_LEAVE(); return;
}


// vr_util.qc:230:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetWeaponClipSize (float xHand, float xValue)
{
	QCPP_ENTERF(421, 2);
	if (xHand == G->cVR_OffHand)
	{
		QSETF(G->self, fld::weaponclipsize2, 83782, xValue);
		QCPP_LEAVE(); return;
	}
	QSETF(G->self, fld::weaponclipsize, 83785, xValue);
	QCPP_LEAVE(); return;
}


// vr_util.qc:234:VR_IMPL_MAKE_FLOAT_GETTER:1
float VRGetLavaGunFired (float xHand)
{
	QCPP_ENTERF(422, 8);
	float t0;
	t0 = E(G->self)->mainHandLavaGunFired * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(G->self)->offHandLavaGunFired * (xHand == G->cVR_OffHand)));
}


// vr_util.qc:238:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetLavaGunFired (float xHand, float xValue)
{
	QCPP_ENTERF(423, 2);
	if (xHand == G->cVR_OffHand)
	{
		QSETF(G->self, fld::offHandLavaGunFired, 83798, xValue);
		QCPP_LEAVE(); return;
	}
	QSETF(G->self, fld::mainHandLavaGunFired, 83801, xValue);
	QCPP_LEAVE(); return;
}


// vr_util.qc:243
float VRHandsTracked (int e)
{
	QCPP_ENTERF(424, 5);
	// return !!(e.vrbits0 & QVR_VRBITS0_HANDSTRACKED);
	return QRET(!(!(float)((int)E(e)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)));
}

// vr_util.qc:248
float VRGetEntFireButtonPressed (int e, float xHand)
{
	QCPP_ENTERF(425, 8);
	float t0;
	// return VR_IMPL_SELECT(xHand, e.button3, e.button0);
	t0 = E(e)->button0 * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(e)->button3 * (xHand == G->cVR_OffHand)));
}

// vr_util.qc:255
float VRGetEntSecondaryPressed (int e, float xHand)
{
	QCPP_ENTERF(426, 10);
	// return !!(e.vrbits0 & VR_IMPL_SELECT(xHand, QVR_VRBITS0_OFFHAND_SECONDARY, QVR_VRBITS0_MAINHAND_SECONDARY));
	return QRET(!(!(float)((int)E(e)->vrbits0 & (int)((G->QVR_VRBITS0_MAINHAND_SECONDARY_ * (xHand != G->cVR_OffHand)) + (G->QVR_VRBITS0_OFFHAND_SECONDARY_ * (xHand == G->cVR_OffHand))))));
}

// vr_util.qc:262
float VRGetEntPrimaryPressed (int e, float xHand)
{
	QCPP_ENTERF(427, 10);
	// return !!(e.vrbits0 & VR_IMPL_SELECT(xHand, QVR_VRBITS0_OFFHAND_PRIMARY, QVR_VRBITS0_MAINHAND_PRIMARY));
	return QRET(!(!(float)((int)E(e)->vrbits0 & (int)((G->QVR_VRBITS0_MAINHAND_PRIMARY_ * (xHand != G->cVR_OffHand)) + (G->QVR_VRBITS0_OFFHAND_PRIMARY_ * (xHand == G->cVR_OffHand))))));
}

// vr_util.qc:269
glm::vec3 VRGetHeadPos (int e)
{
	QCPP_ENTERF(428, 3);
	glm::vec3 ternary;
	// return e.headpos != '0 0 0' ? e.headpos : e.origin + e.view_ofs;
	if (qvne(E(e)->headpos, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		ternary = E(e)->headpos;
		return QRET(ternary);
	}
	ternary = E(e)->origin + E(e)->view_ofs;
	return QRET(ternary);
}

// vr_util.qc:274
glm::vec3 VRGetEntHandPos (int e, float xHand)
{
	QCPP_ENTERF(429, 8);
	glm::vec3 v0;
	// return VR_IMPL_SELECT(xHand, e.offhandpos, e.handpos);
	v0 = E(e)->handpos * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(e)->offhandpos * float(xHand == G->cVR_OffHand)));
}

// vr_util.qc:279
glm::vec3 VRGetEntHandRot (int e, float xHand)
{
	QCPP_ENTERF(430, 8);
	glm::vec3 v0;
	// return VR_IMPL_SELECT(xHand, e.offhandrot, e.handrot);
	v0 = E(e)->handrot * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(e)->offhandrot * float(xHand == G->cVR_OffHand)));
}

// vr_util.qc:285
glm::vec3 VRGetEntHandVel (int e, float xHand)
{
	QCPP_ENTERF(431, 8);
	glm::vec3 v0;
	// return VR_IMPL_SELECT(xHand, e.offhandvel, e.handvel);
	v0 = E(e)->handvel * float(xHand != G->cVR_OffHand);
	return QRET(v0 + (E(e)->offhandvel * float(xHand == G->cVR_OffHand)));
}

// vr_util.qc:294
glm::vec3 VRGetEntHandVelU (int e, float xHand)
{
	QCPP_ENTERF(432, 8);
	glm::vec3 v3, v4;
	// return VRGetEntHandVel(e, xHand) * VRMetersToUnits();
	v3 = (E(e)->handvel * float(xHand != G->cVR_OffHand)) + (E(e)->offhandvel * float(xHand == G->cVR_OffHand));
	v4 = v3 * qc::VRMetersToUnits();
	return QRET(v4);
}

// vr_util.qc:305
float VRGetCurrentAmmo (float xHand)
{
	QCPP_ENTERF(433, 17);
	float t0, t1;
	// return WeaponIdToAmmoId(VR_IMPL_SELECT(xHand, self.weapon2, self.weapon), VR_IMPL_SELECT(xHand, self.weaponflags2, self.weaponflags));
	t0 = E(G->self)->weapon * (xHand != G->cVR_OffHand);
	t0 = t0 + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand));
	t1 = E(G->self)->weaponflags * (xHand != G->cVR_OffHand);
	return QRET(qc::WeaponIdToAmmoId(t0, t1 + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand))));
}

// vr_util.qc:310
float VRIsAmmolessWeapon (float xHand)
{
	QCPP_ENTERF(434, 2);
	// return VRGetCurrentAmmo(xHand) == AID_NONE;
	F(OFS_RETURN) = qc::VRGetCurrentAmmo(xHand);
	return QRET(F(OFS_RETURN) == G->cVR_OffHand);
}

// vr_util.qc:315
float VRGetOtherHand (float xHand)
{
	QCPP_ENTERF(435, 5);
	// return VR_IMPL_SELECT(xHand, cVR_MainHand, cVR_OffHand);
	return QRET((G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
}

// vr_util.qc:324
void VRPassEntWeapon (int e, float xHand, float v)
{
	QCPP_ENTERF(436, 2);
	// if(xHand == cVR_OffHand) e.weapon2 = v;
	if (xHand == G->cVR_OffHand)
	{
		QSETF(e, fld::weapon2, 83909, v);
		// }
		QCPP_LEAVE(); return;
	}
	// else                     e.weapon = v;
	QSETF(e, fld::weapon, 83912, v);
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:331
void VRSetEntWeapon (int e, float xHand, float v)
{
	QCPP_ENTERF(437, 2);
	float t0;
	// if(!VR_Pack_WeaponAvailable(v)) { v = WID_FIST; }
	t0 = qc::VR_Pack_WeaponAvailable(v);
	if (!QI(t0))
	{
		v = 0.0f;
	}
	// VRPassEntWeapon(e, xHand, v);
	qc::VRPassEntWeapon(e, xHand, v);
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:337
void VRSetEntWeaponFlags (int e, float xHand, float v)
{
	QCPP_ENTERF(438, 2);
	float ternary;
	// v = VR_Pack_WeaponFlags(xHand == cVR_OffHand ? e.weapon2 : e.weapon, v);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(e)->weapon2;
	}
	else
	{
		ternary = E(e)->weapon;
	}
	v = qc::VR_Pack_WeaponFlags(ternary, v);
	// if(xHand == cVR_OffHand) e.weaponflags2 = v;
	if (xHand == G->cVR_OffHand)
	{
		QSETF(e, fld::weaponflags2, 83936, v);
		// }
		QCPP_LEAVE(); return;
	}
	// else                     e.weaponflags = v;
	QSETF(e, fld::weaponflags, 83939, v);
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:344
float VRGetEntWeapon (int e, float xHand)
{
	QCPP_ENTERF(439, 8);
	float t0;
	// return VR_IMPL_SELECT(xHand, e.weapon2, e.weapon);
	t0 = E(e)->weapon * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(e)->weapon2 * (xHand == G->cVR_OffHand)));
}

// vr_util.qc:349
float VRGetEntWeaponFlags (int e, float xHand)
{
	QCPP_ENTERF(440, 8);
	float t0;
	// return VR_IMPL_SELECT(xHand, e.weaponflags2, e.weaponflags);
	t0 = E(e)->weaponflags * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(e)->weaponflags2 * (xHand == G->cVR_OffHand)));
}

// vr_util.qc:354
int VRGetEntWeaponPtr (int e, float xHand)
{
	QCPP_ENTERF(441, 2);
	float t0;
	// if(xHand == cVR_OffHand) return &e.weapon2;
	if (xHand == G->cVR_OffHand)
	{
		t0 = QF(QCPP_ADDRESS(e, fld::weapon2, 83960));
		return QRET(QI(t0));
	}
	// else                     return &e.weapon;
	t0 = QF(QCPP_ADDRESS(e, fld::weapon, 83962));
	return QRET(QI(t0));
}

// vr_util.qc:360
int VRGetEntWeaponFlagsPtr (int e, float xHand)
{
	QCPP_ENTERF(442, 2);
	float t0;
	// if(xHand == cVR_OffHand) return &e.weaponflags2;
	if (xHand == G->cVR_OffHand)
	{
		t0 = QF(QCPP_ADDRESS(e, fld::weaponflags2, 83966));
		return QRET(QI(t0));
	}
	// else                     return &e.weaponflags;
	t0 = QF(QCPP_ADDRESS(e, fld::weaponflags, 83968));
	return QRET(QI(t0));
}

// vr_util.qc:368
float VRIsHandWeaponless (int e, float xHand)
{
	QCPP_ENTERF(443, 9);
	float t0;
	// return VR_IMPL_SELECT(xHand, e.weapon2, e.weapon) == WID_FIST;
	t0 = E(e)->weapon * (xHand != G->cVR_OffHand);
	return QRET((t0 + (E(e)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f);
}

// vr_util.qc:391
float VRIsHandEmpty (int e, float xHand)
{
	QCPP_ENTERF(444, 10);
	float t4, t7;
	int ternary;
	// return VRIsHandWeaponless(e, xHand) && VR_Hand_Thing(e, xHand) == world;
	t7 = ((E(e)->weapon * (xHand != G->cVR_OffHand)) + (E(e)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	t4 = t7 != 0.0f;
	if (QI(t4))
	{
		if (xHand == G->cVR_OffHand)
		{
			ternary = E(e)->offhand_held;
		}
		else
		{
			ternary = E(e)->mainhand_held;
		}
		t4 = ternary == G->world;
	}
	return QRET(t7 && t4);
}

// vr_util.qc:397
float VRIsHandCarryingByForegrip (int e, float xHand)
{
	QCPP_ENTERF(445, 20);
	float t0, t1;
	// return (VR_IMPL_SELECT(xHand, e.weapon2, e.weapon) != WID_FIST) *
	t0 = E(e)->weapon * (xHand != G->cVR_OffHand);
	t0 = (t0 + (E(e)->weapon2 * (xHand == G->cVR_OffHand))) != 0.0f;
	// !!(VR_IMPL_SELECT(xHand, e.weaponflags2, e.weaponflags) & QVR_WPNFLAG_FOREGRIP_CARRIED);
	t1 = E(e)->weaponflags * (xHand != G->cVR_OffHand);
	return QRET(t0 * (!(!(float)((int)(t1 + (E(e)->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->VR_ATT_DAGGER_))));
}

// vr_util.qc:403
void VRSetHandEmpty (int e, float xHand)
{
	QCPP_ENTERF(446, 4);
	// VRSetEntWeapon(e, xHand, WID_FIST);
	qc::VRSetEntWeapon(e, xHand, 0.0f);
	// VRSetEntWeaponFlags(e, xHand, 0);
	qc::VRSetEntWeaponFlags(e, xHand, 0.0f);
	// VRSetEntWeaponInst(e, xHand, world); // (its record: moved on first, else gone with it)
	qc::VRSetEntWeaponInst(e, xHand, G->world);
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:410
float VRGetWeapon (float xHand)
{
	QCPP_ENTERF(447, 8);
	float t0;
	// return VR_IMPL_SELECT(xHand, self.weapon2, self.weapon);
	t0 = E(G->self)->weapon * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand)));
}

// vr_util.qc:415
float VRIsEntHandGrabbingBit (int e, float xHand)
{
	QCPP_ENTERF(448, 14);
	float t0;
	// return VR_IMPL_SELECT(xHand, !!(e.vrbits0 & QVR_VRBITS0_OFFHAND_GRABBING), !!(e.vrbits0 & QVR_VRBITS0_MAINHAND_GRABBING));
	t0 = (!(!(float)((int)E(e)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand);
	return QRET(t0 + ((!(!(float)((int)E(e)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand)));
}

// vr_util.qc:420
float VRIsEntHandPrevGrabbingBit (int e, float xHand)
{
	QCPP_ENTERF(449, 14);
	float t0;
	// return VR_IMPL_SELECT(xHand, !!(e.vrbits0 & QVR_VRBITS0_OFFHAND_PREVGRABBING), !!(e.vrbits0 & QVR_VRBITS0_MAINHAND_PREVGRABBING));
	t0 = (!(!(float)((int)E(e)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))) * (xHand != G->cVR_OffHand);
	return QRET(t0 + ((!(!(float)((int)E(e)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))) * (xHand == G->cVR_OffHand)));
}

// vr_util.qc:425
float VRIsEntHandReloadingBit (int e, float xHand)
{
	QCPP_ENTERF(450, 14);
	float t0;
	// return VR_IMPL_SELECT(xHand, !!(e.vrbits0 & QVR_VRBITS0_OFFHAND_RELOADING), !!(e.vrbits0 & QVR_VRBITS0_MAINHAND_RELOADING));
	t0 = (!(!(float)((int)E(e)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_))) * (xHand != G->cVR_OffHand);
	return QRET(t0 + ((!(!(float)((int)E(e)->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))) * (xHand == G->cVR_OffHand)));
}

// vr_util.qc:430
float VRIsEntHandReloadFlickingBit (int e, float xHand)
{
	QCPP_ENTERF(451, 14);
	float t0;
	// return VR_IMPL_SELECT(xHand, !!(e.vrbits0 & QVR_VRBITS0_OFFHAND_RELOADFLICKING), !!(e.vrbits0 & QVR_VRBITS0_MAINHAND_RELOADFLICKING));
	t0 = (!(!(float)((int)E(e)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))) * (xHand != G->cVR_OffHand);
	return QRET(t0 + ((!(!(float)((int)E(e)->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_))) * (xHand == G->cVR_OffHand)));
}

// vr_util.qc:435
float VRIsTouchingHandFake (int entPlayer)
{
	QCPP_ENTERF(452, 3);
	// return entPlayer.touchinghand == cVR_FakeHand;
	return QRET(E(entPlayer)->touchinghand == G->VR_ATT_DAGGER_);
}

// vr_util.qc:440
float VRGetTouchingHand (int entPlayer)
{
	QCPP_ENTERF(453, 2);
	float t0;
	// if(VRIsTouchingHandFake(entPlayer))
	t0 = qc::VRIsTouchingHandFake(entPlayer) != 0.0f;
	if (QI(t0))
	{
		// return cVR_MainHand;
		return QRET(G->TRUE_);
	}
	// return entPlayer.touchinghand;
	return QRET(E(entPlayer)->touchinghand);
}

// vr_util.qc:450
float VRIsHandtouchHandFake (int entTarget)
{
	QCPP_ENTERF(454, 3);
	// return entTarget.handtouch_hand == cVR_FakeHand;
	return QRET(E(entTarget)->handtouch_hand == G->VR_ATT_DAGGER_);
}

// vr_util.qc:455
float VRGetHandtouchHand (int entTarget)
{
	QCPP_ENTERF(455, 2);
	float t0;
	// if(VRIsHandtouchHandFake(entTarget))
	t0 = qc::VRIsHandtouchHandFake(entTarget) != 0.0f;
	if (QI(t0))
	{
		// return cVR_MainHand;
		return QRET(G->TRUE_);
	}
	// return entTarget.handtouch_hand;
	return QRET(E(entTarget)->handtouch_hand);
}

// vr_util.qc:465
float VRHasBit (float flags, float bit)
{
	QCPP_ENTERF(456, 4);
	// return !!(flags & bit);
	return QRET(!(!(float)((int)flags & (int)bit)));
}

// vr_util.qc:470
float VRSetBit (float flags, float bit, float value)
{
	QCPP_ENTERF(457, 2);
	// if(value)
	if (value != 0.0f)
	{
		// return flags | bit;
		return QRET((float)((int)flags | (int)bit));
	}
	// return flags & ~bit;
	return QRET((float)((int)flags & (int)(-1.0f - bit)));
}

// vr_util.qc:482
float VRGetOffHandGrabbingBit (int ent)
{
	QCPP_ENTERF(458, 5);
	// return !!(ent.vrbits0 & QVR_VRBITS0_OFFHAND_GRABBING);
	return QRET(!(!(float)((int)E(ent)->vrbits0 & (int)G->VR_ATT_DAGGER_)));
}

// vr_util.qc:487
float VRGetOffHandPrevGrabbingBit (int ent)
{
	QCPP_ENTERF(459, 5);
	// return !!(ent.vrbits0 & QVR_VRBITS0_OFFHAND_PREVGRABBING);
	return QRET(!(!(float)((int)E(ent)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)));
}

// vr_util.qc:492
float VRGetMainHandGrabbingBit (int ent)
{
	QCPP_ENTERF(460, 5);
	// return !!(ent.vrbits0 & QVR_VRBITS0_MAINHAND_GRABBING);
	return QRET(!(!(float)((int)E(ent)->vrbits0 & (int)G->FL_CLIENT_)));
}

// vr_util.qc:497
float VRGetMainHandPrevGrabbingBit (int ent)
{
	QCPP_ENTERF(461, 5);
	// return !!(ent.vrbits0 & QVR_VRBITS0_MAINHAND_PREVGRABBING);
	return QRET(!(!(float)((int)E(ent)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)));
}

// vr_util.qc:502
float VRGet2HAiming (int ent)
{
	QCPP_ENTERF(462, 5);
	// return !!(ent.vrbits0 & QVR_VRBITS0_2H_AIMING);
	return QRET(!(!(float)((int)E(ent)->vrbits0 & (int)G->FL_MONSTER_)));
}

// vr_util.qc:508
void VRSetTeleporting (int ent, float value)
{
	QCPP_ENTERF(463, 4);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_TELEPORTING, value);
	F(OFS_RETURN) = qc::VRSetBit(E(ent)->vrbits0, G->TRUE_, value);
	QSETF(ent, fld::vrbits0, 84154, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:513
void VRSetOffHandGrabbingBit (int ent, float value)
{
	QCPP_ENTERF(464, 4);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_OFFHAND_GRABBING, value);
	F(OFS_RETURN) = qc::VRSetBit(E(ent)->vrbits0, G->VR_ATT_DAGGER_, value);
	QSETF(ent, fld::vrbits0, 84161, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:518
void VRSetOffHandPrevGrabbingBit (int ent, float value)
{
	QCPP_ENTERF(465, 4);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_OFFHAND_PREVGRABBING, value);
	F(OFS_RETURN) = qc::VRSetBit(E(ent)->vrbits0, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, value);
	QSETF(ent, fld::vrbits0, 84168, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:523
void VRSetMainHandGrabbingBit (int ent, float value)
{
	QCPP_ENTERF(466, 4);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_MAINHAND_GRABBING, value);
	F(OFS_RETURN) = qc::VRSetBit(E(ent)->vrbits0, G->FL_CLIENT_, value);
	QSETF(ent, fld::vrbits0, 84175, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:528
void VRSetMainHandPrevGrabbingBit (int ent, float value)
{
	QCPP_ENTERF(467, 4);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_MAINHAND_PREVGRABBING, value);
	F(OFS_RETURN) = qc::VRSetBit(E(ent)->vrbits0, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, value);
	QSETF(ent, fld::vrbits0, 84182, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:533
void VRSet2HAiming (int ent, float value)
{
	QCPP_ENTERF(468, 4);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_2H_AIMING, value);
	F(OFS_RETURN) = qc::VRSetBit(E(ent)->vrbits0, G->FL_MONSTER_, value);
	QSETF(ent, fld::vrbits0, 84189, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:538
void VRSetOffHandReloadFlickingBit (int ent, float value)
{
	QCPP_ENTERF(469, 4);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_OFFHAND_RELOADFLICKING, value);
	F(OFS_RETURN) = qc::VRSetBit(E(ent)->vrbits0, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_, value);
	QSETF(ent, fld::vrbits0, 84196, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:543
void VRSetOffHandPrevReloadFlickingBit (int ent, float value)
{
	QCPP_ENTERF(470, 4);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING, value);
	F(OFS_RETURN) = qc::VRSetBit(E(ent)->vrbits0, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, value);
	QSETF(ent, fld::vrbits0, 84203, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:548
void VRSetMainHandReloadFlickingBit (int ent, float value)
{
	QCPP_ENTERF(471, 4);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_MAINHAND_RELOADFLICKING, value);
	F(OFS_RETURN) = qc::VRSetBit(E(ent)->vrbits0, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, value);
	QSETF(ent, fld::vrbits0, 84210, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:553
void VRSetMainHandPrevReloadFlickingBit (int ent, float value)
{
	QCPP_ENTERF(472, 4);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING, value);
	F(OFS_RETURN) = qc::VRSetBit(E(ent)->vrbits0, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, value);
	QSETF(ent, fld::vrbits0, 84217, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_util.qc:561
float VR_FlatPlay (int xPlayer)
{
	QCPP_ENTERF(473, 3);
	// return xPlayer.vr_flatscreen != 0;
	return QRET(E(xPlayer)->vr_flatscreen != 0.0f);
}

// vr_util.qc:572
float VR_HandMotionTracked (int p, float xHand)
{
	QCPP_ENTERF(474, 3);
	float ternary, t0;
	// return !(p.handsynth & (xHand == cVR_MainHand ? VR_HANDSYNTH_MAIN : VR_HANDSYNTH_OFF));
	t0 = E(p)->handsynth;
	if (xHand == G->TRUE_)
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	return QRET(!(float)((int)t0 & (int)ternary));
}

// vr_util.qc:586
float VR_HandButtonSwing (int p, float xHand)
{
	QCPP_ENTERF(475, 2);
	float t1 = F(77898); // (read before written on a path: the VM's slot)
	float t0;
	// return (xHand == cVR_MainHand) && !p.ishuman && (p.vr_botswing_ph == 1);
	t0 = xHand == G->TRUE_;
	if (QI(t0))
	{
		t1 = !E(p)->ishuman;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(p)->vr_botswing_ph == 1.0f;
	}
	return QRET(t0 && t1);
}

// vr_util.qc:591
float VR_HandLinesKept (int p)
{
	QCPP_ENTERF(476, 6);
	float t3, t4, t5;
	// return VRHandsTracked(p) || ((p.flags & FL_CLIENT) && !p.ishuman);
	t3 = !(!(float)((int)E(p)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	t4 = t3 != 0.0f;
	if (!QI(t4))
	{
		t4 = (float)((int)E(p)->flags & (int)G->FL_CLIENT_);
		t5 = t4 != 0.0f;
		if (QI(t5))
		{
			t5 = !E(p)->ishuman;
		}
		t4 = t4 && t5;
	}
	return QRET(t3 || t4);
}

// vr_util.qc:601
float VR_HandMotionAction (int p, float xHand)
{
	QCPP_ENTERF(477, 3);
	float ternary, t0;
	// return (p.handsynth & (xHand == cVR_MainHand ? VR_HANDACTION_MAIN : VR_HANDACTION_OFF)) != 0;
	t0 = E(p)->handsynth;
	if (xHand == G->TRUE_)
	{
		ternary = G->FL_CLIENT_;
	}
	else
	{
		ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	return QRET((float)((int)t0 & (int)ternary) != 0.0f);
}

// vr_util.qc:611
float VR_HandTwoFisted (int p, float xHand)
{
	QCPP_ENTERF(478, 2);
	float t1 = F(77902); // (read before written on a path: the VM's slot)
	float t0;
	// return xHand == cVR_MainHand && (p.handsynth & VR_HANDTWOFIST) && (p.handsynth & VR_HANDACTION_MAIN);
	t0 = xHand == G->TRUE_;
	if (QI(t0))
	{
		t1 = (float)((int)E(p)->handsynth & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = (float)((int)E(p)->handsynth & (int)G->FL_CLIENT_);
	}
	return QRET(t0 && t1);
}

// vr_util.qc:621
float VR_FlatGuardHand (int p)
{
	QCPP_ENTERF(479, 2);
	float t1 = F(77902); // (read before written on a path: the VM's slot)
	float ternary, t0, t2;
	// if(!VR_FlatPlay(p) && !((p.flags & FL_CLIENT) && !p.ishuman)) // (a bot's guard too: MP bots phase 1, bot_parry_frame)
	t0 = !qc::VR_FlatPlay(p);
	if (QI(t0))
	{
		t1 = (float)((int)E(p)->flags & (int)G->FL_CLIENT_);
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = !E(p)->ishuman;
		}
		t1 = !(t1 && t2);
	}
	if (t0 && t1)
	{
		// return -1;
		return QRET(-1.0f);
	}
	// if(p.handsynth & VR_HANDGUARD_MAIN)
	if ((float)((int)E(p)->handsynth & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// return cVR_MainHand;
		return QRET(G->TRUE_);
	}
	// return (p.handsynth & VR_HANDGUARD_OFF) ? cVR_OffHand : -1;
	if ((float)((int)E(p)->handsynth & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		ternary = G->cVR_OffHand;
		return QRET(ternary);
	}
	ternary = -1.0f;
	return QRET(ternary);
}

// vr_util.qc:638
float VR_FlatFistGuard (int p)
{
	QCPP_ENTERF(480, 2);
	float t5 = F(77906); // (read before written on a path: the VM's slot)
	float t8 = F(77909); // (read before written on a path: the VM's slot)
	float t0, t1, t6;
	// return VR_FlatPlay(p) && (p.handsynth & VR_HANDGUARD_MAIN) && (p.handsynth & VR_HANDGUARD_OFF) &&
	t0 = qc::VR_FlatPlay(p);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(p)->handsynth & (int)G->VR_HANDGUARD_MAIN_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = (float)((int)E(p)->handsynth & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VRIsHandWeaponless(p, cVR_MainHand) && VRIsHandWeaponless(p, cVR_OffHand);
		t1 = E(p)->weapon;
		t5 = (t1 + (E(p)->weapon2 * 0.0f)) == 0.0f;
	}
	t0 = t0 && t5;
	if (QI(t0))
	{
		t6 = E(p)->weapon2;
		t8 = ((E(p)->weapon * 0.0f) + t6) == 0.0f;
	}
	return QRET(t0 && t8);
}

// vr_util.qc:644
float VRIsWeaponReloadingEnabled (int ent)
{
	QCPP_ENTERF(481, 2);
	float t1 = F(77909); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_FlatPlay(ent))
	t0 = qc::VR_FlatPlay(ent) != 0.0f;
	if (QI(t0))
	{
		// return cvar_hget(cvarh_vr_flat_reload) && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE;
		t0 = qbi::cvar_hget(G->cvarh_vr_flat_reload);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			F(OFS_RETURN) = qc::getWeaponMode();
			t1 = F(OFS_RETURN) == G->cVR_OffHand;
		}
		return QRET(t0 && t1);
	}
	// return (VR_Reload_BestMode() != QVR_RELOADMODE_NONE) &&
	F(OFS_RETURN) = qc::VR_Reload_BestMode();
	t0 = F(OFS_RETURN) != G->cVR_OffHand;
	if (QI(t0))
	{
		// (getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE);
		F(OFS_RETURN) = qc::getWeaponMode();
		t1 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	return QRET(t0 && t1);
}

// vr_util.qc:662
float VRIsWeaponReloadingEnabledForInst (int ent, float wid, int inst)
{
	QCPP_ENTERF(482, 2);
	float t0, t1;
	bool t2;
	// return VRIsWeaponReloadingEnabled(ent) &&
	t0 = qc::VRIsWeaponReloadingEnabled(ent);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		// WeaponIdToSupportsReload(wid) && !(inst != world && DW_LanceFedFromPouch(inst)) &&
		F(OFS_RETURN) = qc::WeaponIdToSupportsReload(wid);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		t1 = inst != G->world;
		if (QI(t1))
		{
			F(OFS_RETURN) = qc::DW_LanceFedFromPouch(inst);
		}
		t1 = !(t1 && F(OFS_RETURN));
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// (VR_FlatPlay(ent) || VR_Reload_ModeOfInst(wid, inst) != QVR_RELOADMODE_NONE); // (flat: every gun, at the hips)
		t1 = qc::VR_FlatPlay(ent);
		t2 = t1 != 0.0f;
		if (!t2)
		{
			F(OFS_RETURN) = qc::VR_Reload_ModeOfInst(wid, inst);
			t2 = F(OFS_RETURN) != G->cVR_OffHand;
		}
		t1 = t1 || t2;
	}
	return QRET(t0 && t1);
}

// vr_util.qc:669
float VRIsWeaponReloadingEnabledForWeapon (int ent, float wid)
{
	QCPP_ENTERF(483, 4);
	// return VRIsWeaponReloadingEnabledForInst(ent, wid, world);
	return QRET(qc::VRIsWeaponReloadingEnabledForInst(ent, wid, G->world));
}

// vr_util.qc:674
float VRIsWeaponReloadingEnabledFor (int ent, float xHand)
{
	QCPP_ENTERF(484, 3);
	float t0, t5;
	// return ent.ishuman &&
	t0 = E(ent)->ishuman;
	if (t0 != 0.0f)
	{
		// VRIsWeaponReloadingEnabledForInst(ent, VRGetWeapon(xHand), VRGetEntWeaponInst(ent, xHand));
		t5 = (E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand));
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(ent, xHand);
		F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabledForInst(ent, t5, QI(F(OFS_RETURN)));
	}
	return QRET(t0 && F(OFS_RETURN));
}

// vr_util.qc:681
float VRIsWeaponReloadFlickingEnabledFor (int ent, float xHand)
{
	QCPP_ENTERF(485, 3);
	float t5 = F(77917); // (read before written on a path: the VM's slot)
	float t0, t1;
	// return VRIsWeaponReloadingEnabledFor(ent, xHand) && !VR_FlatPlay(ent) && // (flat: R and the empty clip only)
	t0 = qc::VRIsWeaponReloadingEnabledFor(ent, xHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !qc::VR_FlatPlay(ent);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// WeaponIdToSupportsReloadFlicking(VRGetWeapon(xHand)) && !AD_WidowmakerIn(ent, xHand);
		t5 = xHand == G->cVR_OffHand;
		F(OFS_RETURN) = qc::WeaponIdToSupportsReloadFlicking((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * t5));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		t5 = !qc::AD_WidowmakerIn(ent, xHand);
	}
	return QRET(t0 && t5);
}

// vr_util.qc:693
float VR_OwnerSpared (int xOther)
{
	QCPP_ENTERF(486, 3);
	float t1 = F(77917); // (read before written on a path: the VM's slot)
	int t0;
	// if(xOther == self.owner)
	if (xOther == E(G->self)->owner)
	{
		// vr_owner_touches++;
		G->vr_owner_touches = G->vr_owner_touches + 1.0f;
		// if(self.vr_ss_struck > 0 && self.vr_ss_struck == time)
		t0 = QI(E(G->self)->vr_ss_struck > 0.0f);
		if (t0)
		{
			t1 = E(G->self)->vr_ss_struck == G->time;
		}
		if (QF(t0) && t1)
		{
			// VR_SelfShot_MissileStruck(self);
			qc::VR_SelfShot_MissileStruck(G->self);
			// return FALSE;
			return QRET(0.0f);
		}
		// return xOther == self.owner && !self.vr_gate_crossed;
	}
	t0 = QI(xOther == E(G->self)->owner);
	if (t0)
	{
		t1 = !E(G->self)->vr_gate_crossed;
	}
	return QRET(QF(t0) && t1);
}

// vr_util.qc:712
int VR_Player ()
{
	QCPP_ENTERF(487, 4);
	// inline entity() VR_Player = { return find(world, classname, "player"); };
	I(OFS_PARM0) = G->world;
	I(OFS_PARM1) = fld::classname;
	I(OFS_PARM2) = QSTR(53483, "player");
	QCPP_BUILTIN(84457, 3, 17); // find
	return QRET(I(OFS_RETURN));
}

// vr_util.qc:714
int VR_NextPlayer (int p)
{
	QCPP_ENTERF(488, 4);
	// inline entity(entity p) VR_NextPlayer = { return find(p, classname, "player"); };
	return QRET(QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player")));
}

// vr_util.qc:718
int VR_PlayerAlive ()
{
	QCPP_ENTERF(489, 4);
	int p;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!p) break;
		// if(p.health > 0 && !p.deadflag) { return p; }
		if (E(p)->health > 0.0f && !E(p)->deadflag)
		{
			return QRET(p);
		}
		// p = VR_NextPlayer(p);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// return world;
	return QRET(G->world);
}

// vr_util.qc:731
float VR_IsLiquid (float c)
{
	QCPP_ENTERF(490, 4);
	// return c <= CONTENT_WATER && c >= CONTENT_LAVA;
	return QRET((c <= G->CONTENT_WATER_) && (c >= G->CONTENT_LAVA_));
}

// vr_util.qc:737
float clamp (float v, float xLow, float xHigh)
{
	QCPP_ENTERF(491, 2);
	// if(v < xLow) return xLow;
	if (v < xLow)
	{
		return QRET(xLow);
	}
	// if(v > xHigh) return xHigh;
	if (v > xHigh)
	{
		return QRET(xHigh);
	}
	// return v;
	return QRET(v);
}

// vr_util.qc:744
float VR_Wrap180 (float a)
{
	QCPP_ENTERF(492, 3);
	float t0;
	// inline float(float a) VR_Wrap180 = { return a - 360 * floor((a + 180) / 360); };
	t0 = 360.0f * qbi::floor((a + 180.0f) / 360.0f);
	return QRET(a - t0);
}

// vr_util.qc:748
glm::vec3 VR_Cross (glm::vec3 a, glm::vec3 b)
{
	QCPP_ENTERF(493, 10);
	glm::vec3 c;
	// c_x = a_y * b_z - a_z * b_y;
	c.x = (a.y * b.z) - (a.z * b.y);
	// c_y = a_z * b_x - a_x * b_z;
	c.y = (a.z * b.x) - (a.x * b.z);
	// c_z = a_x * b_y - a_y * b_x;
	c.z = (a.x * b.y) - (a.y * b.x);
	// return c;
	return QRET(c);
}

// vr_util.qc:757
glm::vec3 VR_Lerp (glm::vec3 a, glm::vec3 b, float t)
{
	QCPP_ENTERF(494, 4);
	// inline vector(vector a, vector b, float t) VR_Lerp = { return a + (b - a) * t; };
	return QRET(a + ((b - a) * t));
}

// vr_util.qc:759
float VR_Smooth (float x)
{
	QCPP_ENTERF(495, 3);
	// float(float x) VR_Smooth = { x = min(1, max(0, x)); return x * x * (3 - 2 * x); };
	x = qbi::min_(1.0f, qbi::max_(0.0f, x));
	return QRET((x * x) * (3.0f - (2.0f * x)));
}

// vr_util.qc:763
float VR_PointSegmentDistance (glm::vec3 p, glm::vec3 a, glm::vec3 b)
{
	QCPP_ENTERF(496, 4);
	float l2, k, ternary, t0;
	glm::vec3 ab;
	// vector ab = b - a;
	ab = b - a;
	// float l2 = ab * ab;
	l2 = qdot(ab, ab);
	// float k = l2 > 0 ? min(1, max(0, ((p - a) * ab) / l2)) : 0;
	if (l2 > 0.0f)
	{
		t0 = qbi::min_(1.0f, qbi::max_(0.0f, qdot(p - a, ab) / l2));
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	k = ternary;
	// return vlen(p - (a + ab * k));
	return QRET(qbi::vlen(p - (a + (ab * k))));
}

// vr_util.qc:778
float VR_SegmentDistanceEps (glm::vec3 xA0, glm::vec3 xA1, glm::vec3 xB0, glm::vec3 xB1, float xEps, float xDenomMin)
{
	QCPP_ENTERF(497, 14);
	float a, e, f, s, t, c, bb, denom;
	glm::vec3 d1, d2, r;
	// vector d1 = xA1 - xA0;
	d1 = xA1 - xA0;
	// vector d2 = xB1 - xB0;
	d2 = xB1 - xB0;
	// vector r = xA0 - xB0;
	r = xA0 - xB0;
	// float a = d1 * d1;
	a = qdot(d1, d1);
	// float e = d2 * d2;
	e = qdot(d2, d2);
	// float f = d2 * r;
	f = qdot(d2, r);
	// float s = 0;
	s = 0.0f;
	// float t = 0;
	t = 0.0f;
	// vr_seg_s = 0;
	G->vr_seg_s = 0.0f;
	// vr_seg_t = 0;
	G->vr_seg_t = 0.0f;
	// if(a <= xEps && e <= xEps)
	if ((a <= xEps) && (e <= xEps))
	{
		// return vlen(r);
		return QRET(qbi::vlen(r));
	}
	// if(a <= xEps)
	if (a <= xEps)
	{
		// t = min(1, max(0, f / e));
		t = qbi::min_(1.0f, qbi::max_(0.0f, f / e));
		// else
		// float c = d1 * r;
	}
	else
	{
		c = qdot(d1, r);
		// if(e <= xEps)
		if (e <= xEps)
		{
			// s = min(1, max(0, -c / a));
			s = qbi::min_(1.0f, qbi::max_(0.0f, (0.0f - c) / a));
			// else
			// float bb = d1 * d2;
		}
		else
		{
			bb = qdot(d1, d2);
			// float denom = a * e - bb * bb;
			denom = (a * e) - (bb * bb);
			// if(denom > xDenomMin)
			if (denom > xDenomMin)
			{
				// s = min(1, max(0, (bb * f - c * e) / denom));
				s = qbi::min_(1.0f, qbi::max_(0.0f, ((bb * f) - (c * e)) / denom));
			}
			// t = (bb * s + f) / e;
			t = ((bb * s) + f) / e;
			// if(t < 0)
			if (t < 0.0f)
			{
				// t = 0;
				t = 0.0f;
				// s = min(1, max(0, -c / a));
				s = qbi::min_(1.0f, qbi::max_(0.0f, (0.0f - c) / a));
				// else if(t > 1)
			}
			else if (t > 1.0f)
			{
				// t = 1;
				t = 1.0f;
				// s = min(1, max(0, (bb - c) / a));
				s = qbi::min_(1.0f, qbi::max_(0.0f, (bb - c) / a));
			}
			// vr_seg_s = s;
		}
	}
	G->vr_seg_s = s;
	// vr_seg_t = t;
	G->vr_seg_t = t;
	// return vlen((xA0 + d1 * s) - (xB0 + d2 * t));
	return QRET(qbi::vlen((xA0 + (d1 * s)) - (xB0 + (d2 * t))));
}

// vr_util.qc:832
float VR_SegmentDistance (glm::vec3 xA0, glm::vec3 xA1, glm::vec3 xB0, glm::vec3 xB1)
{
	QCPP_ENTERF(498, 7);
	// return VR_SegmentDistanceEps(xA0, xA1, xB0, xB1, 0.0001, 0.0001);
	return QRET(qc::VR_SegmentDistanceEps(xA0, xA1, xB0, xB1, 9.99999975e-05f, 9.99999975e-05f));
}

// vr_util.qc:839
float VR_Rope_IsChain (int e)
{
	QCPP_ENTERF(499, 3);
	float t2 = F(77918); // (read before written on a path: the VM's slot)
	int t1 = I(77917); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == "vr_chain" || (e.classname == "vr_rope" && e.rope_style >= 1);
	t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(53485, "vr_chain")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(53486, "vr_rope")));
		if (t1)
		{
			t2 = E(e)->rope_style >= 1.0f;
		}
		t1 = QI(QF(t1) && t2);
	}
	return QRET(QF(t0) || QF(t1));
}

// vr_util.qc:845
float VR_Rope_Is (int e)
{
	QCPP_ENTERF(500, 3);
	int t1 = I(77917); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == "vr_rope" || e.classname == "vr_chain" || e.classname == "vr_pole" || e.classname == "vr_pole_solid";
	t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(53486, "vr_rope")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(53485, "vr_chain")));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(53487, "vr_pole")));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(53488, "vr_pole_solid")));
	}
	return QRET(QF(t0) || QF(t1));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void isHolsterHotspot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::isHolsterHotspot (F(OFS_PARM0));
}
void VRGetHandPos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetHandPos (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VRGetHandRot ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetHandRot (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VRGetHandVel ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetHandVel (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VRGetHandThrowVel ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetHandThrowVel (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VRGetHandAVel ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetHandAVel (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VRGetHandThrowPos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetHandThrowPos (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VRGetHandThrowFlick ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetHandThrowFlick (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VRGetHandThrowAge ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetHandThrowAge (F(OFS_PARM0));
}
void VRGetMuzzlePos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetMuzzlePos (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VRGetWeaponFireRot ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetWeaponFireRot (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VRGetWeaponFireRotFwd ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetWeaponFireRotFwd (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_WeaponFired ()
{
	float *const qg = qcvm->globals;
	qc::VR_WeaponFired (F(OFS_PARM0));
	QCPP_DONEG();
}
void VRForwardOf ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRForwardOf (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void asPainFn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::asPainFn (I(OFS_PARM0));
}
void fromPainToTouchFn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::fromPainToTouchFn (I(OFS_PARM0));
}
void VRGetMeleeHitSoundPlayed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetMeleeHitSoundPlayed (F(OFS_PARM0));
}
void VRSetMeleeHitSoundPlayed ()
{
	float *const qg = qcvm->globals;
	qc::VRSetMeleeHitSoundPlayed (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRGetGunChannel ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetGunChannel (F(OFS_PARM0));
}
void VR_SoundVaried ()
{
	float *const qg = qcvm->globals;
	qc::VR_SoundVaried (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VRGetHandChannel ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetHandChannel (F(OFS_PARM0));
}
void VRGetFireButtonPressed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetFireButtonPressed (F(OFS_PARM0));
}
void VRGetAttackFinished ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetAttackFinished (F(OFS_PARM0));
}
void VRSetAttackFinished ()
{
	float *const qg = qcvm->globals;
	qc::VRSetAttackFinished (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRGetWeaponFrame ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetWeaponFrame (F(OFS_PARM0));
}
void VRSetWeaponFrame ()
{
	float *const qg = qcvm->globals;
	qc::VRSetWeaponFrame (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSetAmmoCounter ()
{
	float *const qg = qcvm->globals;
	qc::VRSetAmmoCounter (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRGetWeaponFlags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetWeaponFlags (F(OFS_PARM0));
}
void VRSetWeaponFlags ()
{
	float *const qg = qcvm->globals;
	qc::VRSetWeaponFlags (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSetWeaponClipSize ()
{
	float *const qg = qcvm->globals;
	qc::VRSetWeaponClipSize (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRGetLavaGunFired ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetLavaGunFired (F(OFS_PARM0));
}
void VRSetLavaGunFired ()
{
	float *const qg = qcvm->globals;
	qc::VRSetLavaGunFired (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRHandsTracked ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRHandsTracked (I(OFS_PARM0));
}
void VRGetEntFireButtonPressed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetEntFireButtonPressed (I(OFS_PARM0), F(OFS_PARM1));
}
void VRGetEntSecondaryPressed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetEntSecondaryPressed (I(OFS_PARM0), F(OFS_PARM1));
}
void VRGetEntPrimaryPressed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetEntPrimaryPressed (I(OFS_PARM0), F(OFS_PARM1));
}
void VRGetHeadPos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetHeadPos (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VRGetEntHandPos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetEntHandPos (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VRGetEntHandRot ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetEntHandRot (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VRGetEntHandVel ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetEntHandVel (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VRGetEntHandVelU ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetEntHandVelU (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VRGetCurrentAmmo ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetCurrentAmmo (F(OFS_PARM0));
}
void VRIsAmmolessWeapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsAmmolessWeapon (F(OFS_PARM0));
}
void VRGetOtherHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetOtherHand (F(OFS_PARM0));
}
void VRPassEntWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRPassEntWeapon (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VRSetEntWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRSetEntWeapon (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VRSetEntWeaponFlags ()
{
	float *const qg = qcvm->globals;
	qc::VRSetEntWeaponFlags (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VRGetEntWeapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetEntWeapon (I(OFS_PARM0), F(OFS_PARM1));
}
void VRGetEntWeaponFlags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetEntWeaponFlags (I(OFS_PARM0), F(OFS_PARM1));
}
void VRGetEntWeaponPtr ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VRGetEntWeaponPtr (I(OFS_PARM0), F(OFS_PARM1));
}
void VRGetEntWeaponFlagsPtr ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr (I(OFS_PARM0), F(OFS_PARM1));
}
void VRIsHandWeaponless ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsHandWeaponless (I(OFS_PARM0), F(OFS_PARM1));
}
void VRIsHandEmpty ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsHandEmpty (I(OFS_PARM0), F(OFS_PARM1));
}
void VRIsHandCarryingByForegrip ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsHandCarryingByForegrip (I(OFS_PARM0), F(OFS_PARM1));
}
void VRSetHandEmpty ()
{
	float *const qg = qcvm->globals;
	qc::VRSetHandEmpty (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRGetWeapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetWeapon (F(OFS_PARM0));
}
void VRIsEntHandGrabbingBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsEntHandGrabbingBit (I(OFS_PARM0), F(OFS_PARM1));
}
void VRIsEntHandPrevGrabbingBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsEntHandPrevGrabbingBit (I(OFS_PARM0), F(OFS_PARM1));
}
void VRIsEntHandReloadingBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsEntHandReloadingBit (I(OFS_PARM0), F(OFS_PARM1));
}
void VRIsEntHandReloadFlickingBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsEntHandReloadFlickingBit (I(OFS_PARM0), F(OFS_PARM1));
}
void VRIsTouchingHandFake ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsTouchingHandFake (I(OFS_PARM0));
}
void VRGetTouchingHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetTouchingHand (I(OFS_PARM0));
}
void VRIsHandtouchHandFake ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsHandtouchHandFake (I(OFS_PARM0));
}
void VRGetHandtouchHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetHandtouchHand (I(OFS_PARM0));
}
void VRHasBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRHasBit (F(OFS_PARM0), F(OFS_PARM1));
}
void VRSetBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRSetBit (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VRGetOffHandGrabbingBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetOffHandGrabbingBit (I(OFS_PARM0));
}
void VRGetOffHandPrevGrabbingBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetOffHandPrevGrabbingBit (I(OFS_PARM0));
}
void VRGetMainHandGrabbingBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetMainHandGrabbingBit (I(OFS_PARM0));
}
void VRGetMainHandPrevGrabbingBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetMainHandPrevGrabbingBit (I(OFS_PARM0));
}
void VRGet2HAiming ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGet2HAiming (I(OFS_PARM0));
}
void VRSetTeleporting ()
{
	float *const qg = qcvm->globals;
	qc::VRSetTeleporting (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSetOffHandGrabbingBit ()
{
	float *const qg = qcvm->globals;
	qc::VRSetOffHandGrabbingBit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSetOffHandPrevGrabbingBit ()
{
	float *const qg = qcvm->globals;
	qc::VRSetOffHandPrevGrabbingBit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSetMainHandGrabbingBit ()
{
	float *const qg = qcvm->globals;
	qc::VRSetMainHandGrabbingBit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSetMainHandPrevGrabbingBit ()
{
	float *const qg = qcvm->globals;
	qc::VRSetMainHandPrevGrabbingBit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSet2HAiming ()
{
	float *const qg = qcvm->globals;
	qc::VRSet2HAiming (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSetOffHandReloadFlickingBit ()
{
	float *const qg = qcvm->globals;
	qc::VRSetOffHandReloadFlickingBit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSetOffHandPrevReloadFlickingBit ()
{
	float *const qg = qcvm->globals;
	qc::VRSetOffHandPrevReloadFlickingBit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSetMainHandReloadFlickingBit ()
{
	float *const qg = qcvm->globals;
	qc::VRSetMainHandReloadFlickingBit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRSetMainHandPrevReloadFlickingBit ()
{
	float *const qg = qcvm->globals;
	qc::VRSetMainHandPrevReloadFlickingBit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatPlay ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatPlay (I(OFS_PARM0));
}
void VR_HandMotionTracked ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandMotionTracked (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandButtonSwing ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandButtonSwing (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandLinesKept ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandLinesKept (I(OFS_PARM0));
}
void VR_HandMotionAction ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandMotionAction (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandTwoFisted ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandTwoFisted (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_FlatGuardHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGuardHand (I(OFS_PARM0));
}
void VR_FlatFistGuard ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatFistGuard (I(OFS_PARM0));
}
void VRIsWeaponReloadingEnabled ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabled (I(OFS_PARM0));
}
void VRIsWeaponReloadingEnabledForInst ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabledForInst (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void VRIsWeaponReloadingEnabledForWeapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabledForWeapon (I(OFS_PARM0), F(OFS_PARM1));
}
void VRIsWeaponReloadingEnabledFor ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabledFor (I(OFS_PARM0), F(OFS_PARM1));
}
void VRIsWeaponReloadFlickingEnabledFor ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsWeaponReloadFlickingEnabledFor (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_OwnerSpared ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_OwnerSpared (I(OFS_PARM0));
}
void VR_Player ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Player ();
}
void VR_NextPlayer ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_NextPlayer (I(OFS_PARM0));
}
void VR_PlayerAlive ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PlayerAlive ();
}
void VR_IsLiquid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_IsLiquid (F(OFS_PARM0));
}
void clamp ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::clamp (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Wrap180 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Wrap180 (F(OFS_PARM0));
}
void VR_Cross ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Cross (QV(OFS_PARM0), QV(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_Lerp ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Lerp (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_Smooth ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Smooth (F(OFS_PARM0));
}
void VR_PointSegmentDistance ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PointSegmentDistance (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void VR_SegmentDistanceEps ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SegmentDistanceEps (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
}
void VR_SegmentDistance ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SegmentDistance (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3));
}
void VR_Rope_IsChain ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Rope_IsChain (I(OFS_PARM0));
}
void VR_Rope_Is ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Rope_Is (I(OFS_PARM0));
}
} // namespace qct
