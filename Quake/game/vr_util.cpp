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
#include "gview/vr_util.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int weaponflags2 = 128;
constexpr int weaponflags = 124;
constexpr int weapon2 = 125;
constexpr int weapon = 50;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VRGetWeaponFireRot = 402;
constexpr int VRGetWeaponFireRotFwd = 403;
constexpr int VR_WeaponFired = 404;
constexpr int VRForwardOf = 405;
constexpr int asPainFn = 406;
constexpr int fromPainToTouchFn = 407;
constexpr int VRSetMeleeHitSoundPlayed = 409;
constexpr int VR_SoundVaried = 411;
constexpr int VRSetAttackFinished = 415;
constexpr int VRSetWeaponFrame = 417;
constexpr int VRSetAmmoCounter = 418;
constexpr int VRSetWeaponFlags = 420;
constexpr int VRSetWeaponClipSize = 421;
constexpr int VRSetLavaGunFired = 423;
constexpr int VRGetHeadPos = 428;
constexpr int VRGetEntHandVelU = 432;
constexpr int VRGetCurrentAmmo = 433;
constexpr int VRIsAmmolessWeapon = 434;
constexpr int VRPassEntWeapon = 436;
constexpr int VRSetEntWeapon = 437;
constexpr int VRSetEntWeaponFlags = 438;
constexpr int VRGetEntWeapon = 439;
constexpr int VRGetEntWeaponPtr = 441;
constexpr int VRGetEntWeaponFlagsPtr = 442;
constexpr int VRIsHandEmpty = 444;
constexpr int VRSetHandEmpty = 446;
constexpr int VRIsTouchingHandFake = 452;
constexpr int VRGetTouchingHand = 453;
constexpr int VRIsHandtouchHandFake = 454;
constexpr int VRGetHandtouchHand = 455;
constexpr int VRSetBit = 457;
constexpr int VRSetTeleporting = 463;
constexpr int VRSetOffHandGrabbingBit = 464;
constexpr int VRSetOffHandPrevGrabbingBit = 465;
constexpr int VRSetMainHandGrabbingBit = 466;
constexpr int VRSetMainHandPrevGrabbingBit = 467;
constexpr int VRSet2HAiming = 468;
constexpr int VRSetOffHandReloadFlickingBit = 469;
constexpr int VRSetOffHandPrevReloadFlickingBit = 470;
constexpr int VRSetMainHandReloadFlickingBit = 471;
constexpr int VRSetMainHandPrevReloadFlickingBit = 472;
constexpr int VR_FlatPlay = 473;
constexpr int VR_HandMotionTracked = 474;
constexpr int VR_HandButtonSwing = 475;
constexpr int VR_HandLinesKept = 476;
constexpr int VR_HandMotionAction = 477;
constexpr int VR_HandTwoFisted = 478;
constexpr int VR_FlatGuardHand = 479;
constexpr int VR_FlatFistGuard = 480;
constexpr int VRIsWeaponReloadingEnabled = 481;
constexpr int VRIsWeaponReloadingEnabledForInst = 482;
constexpr int VRIsWeaponReloadingEnabledForWeapon = 483;
constexpr int VRIsWeaponReloadingEnabledFor = 484;
constexpr int VRIsWeaponReloadFlickingEnabledFor = 485;
constexpr int VR_OwnerSpared = 486;
constexpr int VR_Player = 487;
constexpr int VR_NextPlayer = 488;
constexpr int VR_PlayerAlive = 489;
constexpr int VR_IsLiquid = 490;
constexpr int clamp = 491;
constexpr int VR_Wrap180 = 492;
constexpr int VR_Cross = 493;
constexpr int VR_Lerp = 494;
constexpr int VR_Smooth = 495;
constexpr int VR_PointSegmentDistance = 496;
constexpr int VR_SegmentDistanceEps = 497;
constexpr int VR_SegmentDistance = 498;
constexpr int VR_Rope_IsChain = 499;
constexpr int VR_Rope_Is = 500;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm vr_chain {53485}; // "vr_chain"
constexpr game::StrImm vr_pole {53487}; // "vr_pole"
constexpr game::StrImm vr_pole_solid {53488}; // "vr_pole_solid"
constexpr game::StrImm vr_rope {53486}; // "vr_rope"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_util.qc:59:VR_IMPL_MAKE_VECTOR_GETTER:1

// vr_util.qc:63:VR_IMPL_MAKE_VECTOR_GETTER:1

// vr_util.qc:67:VR_IMPL_MAKE_VECTOR_GETTER:1

// vr_util.qc:71:VR_IMPL_MAKE_VECTOR_GETTER:1

// vr_util.qc:75:VR_IMPL_MAKE_VECTOR_GETTER:1

// vr_util.qc:79:VR_IMPL_MAKE_VECTOR_GETTER:1

// vr_util.qc:83:VR_IMPL_MAKE_VECTOR_GETTER:1

// vr_util.qc:87:VR_IMPL_MAKE_FLOAT_GETTER:1

// vr_util.qc:91:VR_IMPL_MAKE_VECTOR_GETTER:1

// vr_util.qc:96
glm::vec3 VRGetWeaponFireRot (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetWeaponFireRot);
	glm::vec3 r, v0;
	// vector r = VR_IMPL_SELECT(xHand, self.offshotrot, self.shotrot);
	v0 = self->shotrot * float (xHand != G->cVR_OffHand);
	r = v0 + (self->offshotrot * float (xHand == G->cVR_OffHand));
	// if(r == '0 0 0')
	if (qveq (r, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return VRGetHandRot(xHand);
		return (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand));
	}
	// return r;
	return r;
}

// vr_util.qc:106
glm::vec3 VRGetWeaponFireRotFwd (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetWeaponFireRotFwd);
	// makeforward(VRGetWeaponFireRot(xHand));
	bi::makeforward (qc::VRGetWeaponFireRot (self, xHand));
	// return v_forward;
	return G->v_forward;
}

// vr_util.qc:122
void VR_WeaponFired (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponFired);
	// if(self.flags & FL_CLIENT)
	if ((float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// vr_wfired_shots++;
		G->vr_wfired_shots = G->vr_wfired_shots + 1.0f;
	}
	// if(vr_fire_prop != world && (self.flags & FL_CLIENT))
	if (G->vr_fire_prop != G->world && (float)((int)self->flags & (int)G->FL_CLIENT_))
	{
		// vr_wfired_propshots++;
		G->vr_wfired_propshots = G->vr_wfired_propshots + 1.0f;
		// weaponfired(vr_fire_prop, -1);
		bi::weaponfired (G->vr_fire_prop, -1.0f);
		// return;
		return;
	}
	// weaponfired(self, xHand);
	bi::weaponfired (self, xHand);
	// };
}

// vr_util.qc:139
glm::vec3 VRForwardOf (glm::vec3 xAngles)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRForwardOf);
	glm::vec3 oldForward, forward;
	// vector oldForward = v_forward;
	oldForward = G->v_forward;
	// makeforward(xAngles);
	bi::makeforward (xAngles);
	// vector forward = v_forward;
	forward = G->v_forward;
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// return forward;
	return forward;
}

// vr_util.qc:151
int asPainFn (int fn)
{
	const FnFrame frame (fnum::asPainFn);
	// return fn;
	return fn;
}

// vr_util.qc:156
int fromPainToTouchFn (int fn)
{
	const FnFrame frame (fnum::fromPainToTouchFn);
	// return fn;
	return fn;
}


// vr_util.qc:166:VR_IMPL_MAKE_FLOAT_GETTER:1

// vr_util.qc:170:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetMeleeHitSoundPlayed (Ent self, float xHand, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetMeleeHitSoundPlayed);
	if (xHand == G->cVR_OffHand)
	{
		self.set (&qfields::offhand_melee_hit_sound_played, xValue);
		return;
	}
	self.set (&qfields::melee_hit_sound_played, xValue);
}


// vr_util.qc:174:VR_IMPL_MAKE_FLOAT_GETTER:1

// vr_util.qc:179
void VR_SoundVaried (Ent e, float chan, game::Str samp, float vol, float atten)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SoundVaried);
	float j, t0;
	// float j = min(25, cvar_hget(cvarh_vr_snd_pitch_jitter));
	j = qbi::min_ (25.0f, qbi::cvar_hget (G->cvarh_vr_snd_pitch_jitter));
	// if(j <= 0)
	if (j <= 0.0f)
	{
		// sound(e, chan, samp, vol, atten);
		qc::sound (e, chan, samp, vol, atten);
		// return;
		return;
	}
	// sound_pitch(e, chan, samp, vol, atten, 100 + crandom() * j);
	t0 = qc::crandom () * j;
	qc::sound_pitch (e, chan, samp, vol, atten, 100.0f + t0);
	// };
}


// vr_util.qc:192:VR_IMPL_MAKE_FLOAT_GETTER:1

// vr_util.qc:196:VR_IMPL_MAKE_FLOAT_GETTER:1

// vr_util.qc:200:VR_IMPL_MAKE_FLOAT_GETTER:1

// vr_util.qc:204:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetAttackFinished (Ent self, float xHand, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetAttackFinished);
	if (xHand == G->cVR_OffHand)
	{
		self.set (&qfields::offhand_attack_finished, xValue);
		return;
	}
	self.set (&qfields::attack_finished, xValue);
}


// vr_util.qc:208:VR_IMPL_MAKE_FLOAT_GETTER:1

// vr_util.qc:212:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetWeaponFrame (Ent self, float xHand, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetWeaponFrame);
	if (xHand == G->cVR_OffHand)
	{
		self.set (&qfields::weaponframe2, xValue);
		return;
	}
	self.set (&qfields::weaponframe, xValue);
}


// vr_util.qc:216:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetAmmoCounter (Ent self, float xHand, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetAmmoCounter);
	if (xHand == G->cVR_OffHand)
	{
		self.set (&qfields::ammocounter2, xValue);
		return;
	}
	self.set (&qfields::ammocounter, xValue);
}


// vr_util.qc:220:VR_IMPL_MAKE_FLOAT_GETTER:1

// vr_util.qc:224:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetWeaponFlags (Ent self, float xHand, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetWeaponFlags);
	if (xHand == G->cVR_OffHand)
	{
		self.set (&qfields::weaponflags2, xValue);
		return;
	}
	self.set (&qfields::weaponflags, xValue);
}


// vr_util.qc:230:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetWeaponClipSize (Ent self, float xHand, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetWeaponClipSize);
	if (xHand == G->cVR_OffHand)
	{
		self.set (&qfields::weaponclipsize2, xValue);
		return;
	}
	self.set (&qfields::weaponclipsize, xValue);
}


// vr_util.qc:234:VR_IMPL_MAKE_FLOAT_GETTER:1

// vr_util.qc:238:VR_IMPL_MAKE_FLOAT_SETTER:1
void VRSetLavaGunFired (Ent self, float xHand, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetLavaGunFired);
	if (xHand == G->cVR_OffHand)
	{
		self.set (&qfields::offHandLavaGunFired, xValue);
		return;
	}
	self.set (&qfields::mainHandLavaGunFired, xValue);
}


// vr_util.qc:269
glm::vec3 VRGetHeadPos (Ent e)
{
	const FnFrame frame (fnum::VRGetHeadPos);
	glm::vec3 ternary;
	// return e.headpos != '0 0 0' ? e.headpos : e.origin + e.view_ofs;
	if (qvne (E (e)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary = E (e)->headpos;
		return ternary;
	}
	ternary = E (e)->origin + E (e)->view_ofs;
	return ternary;
}

// vr_util.qc:294
glm::vec3 VRGetEntHandVelU (Ent e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetEntHandVelU);
	glm::vec3 v3, v4;
	// return VRGetEntHandVel(e, xHand) * VRMetersToUnits();
	v3 = (E (e)->handvel * float (xHand != G->cVR_OffHand)) + (E (e)->offhandvel * float (xHand == G->cVR_OffHand));
	v4 = v3 * qc::VRMetersToUnits ();
	return v4;
}

// vr_util.qc:305
float VRGetCurrentAmmo (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetCurrentAmmo);
	float t0, t1;
	// return WeaponIdToAmmoId(VR_IMPL_SELECT(xHand, self.weapon2, self.weapon), VR_IMPL_SELECT(xHand, self.weaponflags2, self.weaponflags));
	t0 = self->weapon * (xHand != G->cVR_OffHand);
	t0 = t0 + (self->weapon2 * (xHand == G->cVR_OffHand));
	t1 = self->weaponflags * (xHand != G->cVR_OffHand);
	return qc::WeaponIdToAmmoId (t0, t1 + (self->weaponflags2 * (xHand == G->cVR_OffHand)));
}

// vr_util.qc:310
float VRIsAmmolessWeapon (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsAmmolessWeapon);
	// return VRGetCurrentAmmo(xHand) == AID_NONE;
	F (OFS_RETURN) = qc::VRGetCurrentAmmo (self, xHand);
	return F (OFS_RETURN) == G->cVR_OffHand;
}

// vr_util.qc:324
void VRPassEntWeapon (Ent e, float xHand, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRPassEntWeapon);
	// if(xHand == cVR_OffHand) e.weapon2 = v;
	if (xHand == G->cVR_OffHand)
	{
		e.set (&qfields::weapon2, v);
		// }
		return;
	}
	// else                     e.weapon = v;
	e.set (&qfields::weapon, v);
	// }
}

// vr_util.qc:331
void VRSetEntWeapon (Ent e, float xHand, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetEntWeapon);
	float t0;
	// if(!VR_Pack_WeaponAvailable(v)) { v = WID_FIST; }
	t0 = qc::VR_Pack_WeaponAvailable (v);
	if (!QI (t0))
	{
		v = 0.0f;
	}
	// VRPassEntWeapon(e, xHand, v);
	qc::VRPassEntWeapon (e, xHand, v);
	// }
}

// vr_util.qc:337
void VRSetEntWeaponFlags (Ent e, float xHand, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetEntWeaponFlags);
	float ternary;
	// v = VR_Pack_WeaponFlags(xHand == cVR_OffHand ? e.weapon2 : e.weapon, v);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E (e)->weapon2;
	}
	else
	{
		ternary = E (e)->weapon;
	}
	v = qc::VR_Pack_WeaponFlags (ternary, v);
	// if(xHand == cVR_OffHand) e.weaponflags2 = v;
	if (xHand == G->cVR_OffHand)
	{
		e.set (&qfields::weaponflags2, v);
		// }
		return;
	}
	// else                     e.weaponflags = v;
	e.set (&qfields::weaponflags, v);
	// }
}

// vr_util.qc:344
float VRGetEntWeapon (Ent e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetEntWeapon);
	float t0;
	// return VR_IMPL_SELECT(xHand, e.weapon2, e.weapon);
	t0 = E (e)->weapon * (xHand != G->cVR_OffHand);
	return t0 + (E (e)->weapon2 * (xHand == G->cVR_OffHand));
}

// vr_util.qc:354
int VRGetEntWeaponPtr (int e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetEntWeaponPtr);
	float t0;
	// if(xHand == cVR_OffHand) return &e.weapon2;
	if (xHand == G->cVR_OffHand)
	{
		t0 = QF (QCPP_ADDRESS (e, fld::weapon2, 83960));
		return QI (t0);
	}
	// else                     return &e.weapon;
	t0 = QF (QCPP_ADDRESS (e, fld::weapon, 83962));
	return QI (t0);
}

// vr_util.qc:360
int VRGetEntWeaponFlagsPtr (int e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetEntWeaponFlagsPtr);
	float t0;
	// if(xHand == cVR_OffHand) return &e.weaponflags2;
	if (xHand == G->cVR_OffHand)
	{
		t0 = QF (QCPP_ADDRESS (e, fld::weaponflags2, 83966));
		return QI (t0);
	}
	// else                     return &e.weaponflags;
	t0 = QF (QCPP_ADDRESS (e, fld::weaponflags, 83968));
	return QI (t0);
}

// vr_util.qc:391
float VRIsHandEmpty (Ent e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsHandEmpty);
	float t4, t7;
	int ternary;
	// return VRIsHandWeaponless(e, xHand) && VR_Hand_Thing(e, xHand) == world;
	t7 = ((E (e)->weapon * (xHand != G->cVR_OffHand)) + (E (e)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	t4 = t7 != 0.0f;
	if (QI (t4))
	{
		if (xHand == G->cVR_OffHand)
		{
			ternary = E (e)->offhand_held.ofs ();
		}
		else
		{
			ternary = E (e)->mainhand_held.ofs ();
		}
		t4 = ternary == G->world.ofs ();
	}
	return t7 && t4;
}

// vr_util.qc:403
void VRSetHandEmpty (Ent e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetHandEmpty);
	// VRSetEntWeapon(e, xHand, WID_FIST);
	qc::VRSetEntWeapon (e, xHand, 0.0f);
	// VRSetEntWeaponFlags(e, xHand, 0);
	qc::VRSetEntWeaponFlags (e, xHand, 0.0f);
	// VRSetEntWeaponInst(e, xHand, world); // (its record: moved on first, else gone with it)
	qc::VRSetEntWeaponInst (e, xHand, G->world);
	// }
}

// vr_util.qc:435
float VRIsTouchingHandFake (Ent entPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsTouchingHandFake);
	// return entPlayer.touchinghand == cVR_FakeHand;
	return E (entPlayer)->touchinghand == G->VR_ATT_DAGGER_;
}

// vr_util.qc:440
float VRGetTouchingHand (Ent entPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetTouchingHand);
	float t0;
	// if(VRIsTouchingHandFake(entPlayer))
	t0 = qc::VRIsTouchingHandFake (entPlayer) != 0.0f;
	if (QI (t0))
	{
		// return cVR_MainHand;
		return G->TRUE_;
	}
	// return entPlayer.touchinghand;
	return E (entPlayer)->touchinghand;
}

// vr_util.qc:450
float VRIsHandtouchHandFake (Ent entTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsHandtouchHandFake);
	// return entTarget.handtouch_hand == cVR_FakeHand;
	return E (entTarget)->handtouch_hand == G->VR_ATT_DAGGER_;
}

// vr_util.qc:455
float VRGetHandtouchHand (Ent entTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetHandtouchHand);
	float t0;
	// if(VRIsHandtouchHandFake(entTarget))
	t0 = qc::VRIsHandtouchHandFake (entTarget) != 0.0f;
	if (QI (t0))
	{
		// return cVR_MainHand;
		return G->TRUE_;
	}
	// return entTarget.handtouch_hand;
	return E (entTarget)->handtouch_hand;
}

// vr_util.qc:470
float VRSetBit (float flags, float bit, float value)
{
	const FnFrame frame (fnum::VRSetBit);
	// if(value)
	if (value != 0.0f)
	{
		// return flags | bit;
		return (float)((int)flags | (int)bit);
	}
	// return flags & ~bit;
	return (float)((int)flags & (int)(-1.0f - bit));
}

// vr_util.qc:508
void VRSetTeleporting (Ent ent, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetTeleporting);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_TELEPORTING, value);
	ent.set (&qfields::vrbits0, qc::VRSetBit (E (ent)->vrbits0, G->TRUE_, value));
	// }
}

// vr_util.qc:513
void VRSetOffHandGrabbingBit (Ent ent, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetOffHandGrabbingBit);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_OFFHAND_GRABBING, value);
	ent.set (&qfields::vrbits0, qc::VRSetBit (E (ent)->vrbits0, G->VR_ATT_DAGGER_, value));
	// }
}

// vr_util.qc:518
void VRSetOffHandPrevGrabbingBit (Ent ent, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetOffHandPrevGrabbingBit);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_OFFHAND_PREVGRABBING, value);
	ent.set (&qfields::vrbits0, qc::VRSetBit (E (ent)->vrbits0, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, value));
	// }
}

// vr_util.qc:523
void VRSetMainHandGrabbingBit (Ent ent, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetMainHandGrabbingBit);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_MAINHAND_GRABBING, value);
	ent.set (&qfields::vrbits0, qc::VRSetBit (E (ent)->vrbits0, G->FL_CLIENT_, value));
	// }
}

// vr_util.qc:528
void VRSetMainHandPrevGrabbingBit (Ent ent, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetMainHandPrevGrabbingBit);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_MAINHAND_PREVGRABBING, value);
	ent.set (&qfields::vrbits0, qc::VRSetBit (E (ent)->vrbits0, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, value));
	// }
}

// vr_util.qc:533
void VRSet2HAiming (Ent ent, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSet2HAiming);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_2H_AIMING, value);
	ent.set (&qfields::vrbits0, qc::VRSetBit (E (ent)->vrbits0, G->FL_MONSTER_, value));
	// }
}

// vr_util.qc:538
void VRSetOffHandReloadFlickingBit (Ent ent, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetOffHandReloadFlickingBit);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_OFFHAND_RELOADFLICKING, value);
	ent.set (&qfields::vrbits0, qc::VRSetBit (E (ent)->vrbits0, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_, value));
	// }
}

// vr_util.qc:543
void VRSetOffHandPrevReloadFlickingBit (Ent ent, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetOffHandPrevReloadFlickingBit);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING, value);
	ent.set (&qfields::vrbits0, qc::VRSetBit (E (ent)->vrbits0, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, value));
	// }
}

// vr_util.qc:548
void VRSetMainHandReloadFlickingBit (Ent ent, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetMainHandReloadFlickingBit);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_MAINHAND_RELOADFLICKING, value);
	ent.set (&qfields::vrbits0, qc::VRSetBit (E (ent)->vrbits0, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, value));
	// }
}

// vr_util.qc:553
void VRSetMainHandPrevReloadFlickingBit (Ent ent, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetMainHandPrevReloadFlickingBit);
	// ent.vrbits0 = VRSetBit(ent.vrbits0, QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING, value);
	ent.set (&qfields::vrbits0, qc::VRSetBit (E (ent)->vrbits0, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, value));
	// }
}

// vr_util.qc:561
float VR_FlatPlay (Ent xPlayer)
{
	const FnFrame frame (fnum::VR_FlatPlay);
	// return xPlayer.vr_flatscreen != 0;
	return E (xPlayer)->vr_flatscreen != 0.0f;
}

// vr_util.qc:572
float VR_HandMotionTracked (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandMotionTracked);
	float ternary, t0;
	// return !(p.handsynth & (xHand == cVR_MainHand ? VR_HANDSYNTH_MAIN : VR_HANDSYNTH_OFF));
	t0 = E (p)->handsynth;
	if (xHand == G->TRUE_)
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	return !(float)((int)t0 & (int)ternary);
}

// vr_util.qc:586
float VR_HandButtonSwing (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandButtonSwing);
	float t1 = F (77898); // (read before written on a path: the VM's slot)
	float t0;
	// return (xHand == cVR_MainHand) && !p.ishuman && (p.vr_botswing_ph == 1);
	t0 = xHand == G->TRUE_;
	if (QI (t0))
	{
		t1 = !E (p)->ishuman;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->vr_botswing_ph == 1.0f;
	}
	return t0 && t1;
}

// vr_util.qc:591
float VR_HandLinesKept (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandLinesKept);
	float t3, t4, t5;
	// return VRHandsTracked(p) || ((p.flags & FL_CLIENT) && !p.ishuman);
	t3 = !(!(float)((int)E (p)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	t4 = t3 != 0.0f;
	if (!QI (t4))
	{
		t4 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
		t5 = t4 != 0.0f;
		if (QI (t5))
		{
			t5 = !E (p)->ishuman;
		}
		t4 = t4 && t5;
	}
	return t3 || t4;
}

// vr_util.qc:601
float VR_HandMotionAction (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandMotionAction);
	float ternary, t0;
	// return (p.handsynth & (xHand == cVR_MainHand ? VR_HANDACTION_MAIN : VR_HANDACTION_OFF)) != 0;
	t0 = E (p)->handsynth;
	if (xHand == G->TRUE_)
	{
		ternary = G->FL_CLIENT_;
	}
	else
	{
		ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	return (float)((int)t0 & (int)ternary) != 0.0f;
}

// vr_util.qc:611
float VR_HandTwoFisted (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandTwoFisted);
	float t1 = F (77902); // (read before written on a path: the VM's slot)
	float t0;
	// return xHand == cVR_MainHand && (p.handsynth & VR_HANDTWOFIST) && (p.handsynth & VR_HANDACTION_MAIN);
	t0 = xHand == G->TRUE_;
	if (QI (t0))
	{
		t1 = (float)((int)E (p)->handsynth & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (p)->handsynth & (int)G->FL_CLIENT_);
	}
	return t0 && t1;
}

// vr_util.qc:621
float VR_FlatGuardHand (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGuardHand);
	float t1 = F (77902); // (read before written on a path: the VM's slot)
	float ternary, t0, t2;
	// if(!VR_FlatPlay(p) && !((p.flags & FL_CLIENT) && !p.ishuman)) // (a bot's guard too: MP bots phase 1, bot_parry_frame)
	t0 = !qc::VR_FlatPlay (p);
	if (QI (t0))
	{
		t1 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = !E (p)->ishuman;
		}
		t1 = !(t1 && t2);
	}
	if (t0 && t1)
	{
		// return -1;
		return -1.0f;
	}
	// if(p.handsynth & VR_HANDGUARD_MAIN)
	if ((float)((int)E (p)->handsynth & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// return cVR_MainHand;
		return G->TRUE_;
	}
	// return (p.handsynth & VR_HANDGUARD_OFF) ? cVR_OffHand : -1;
	if ((float)((int)E (p)->handsynth & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		ternary = G->cVR_OffHand;
		return ternary;
	}
	ternary = -1.0f;
	return ternary;
}

// vr_util.qc:638
float VR_FlatFistGuard (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatFistGuard);
	float t5 = F (77906); // (read before written on a path: the VM's slot)
	float t8 = F (77909); // (read before written on a path: the VM's slot)
	float t0, t1, t6;
	// return VR_FlatPlay(p) && (p.handsynth & VR_HANDGUARD_MAIN) && (p.handsynth & VR_HANDGUARD_OFF) &&
	t0 = qc::VR_FlatPlay (p);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (p)->handsynth & (int)G->VR_HANDGUARD_MAIN_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (p)->handsynth & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VRIsHandWeaponless(p, cVR_MainHand) && VRIsHandWeaponless(p, cVR_OffHand);
		t1 = E (p)->weapon;
		t5 = (t1 + (E (p)->weapon2 * 0.0f)) == 0.0f;
	}
	t0 = t0 && t5;
	if (QI (t0))
	{
		t6 = E (p)->weapon2;
		t8 = ((E (p)->weapon * 0.0f) + t6) == 0.0f;
	}
	return t0 && t8;
}

// vr_util.qc:644
float VRIsWeaponReloadingEnabled (Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsWeaponReloadingEnabled);
	float t1 = F (77909); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_FlatPlay(ent))
	t0 = qc::VR_FlatPlay (ent) != 0.0f;
	if (QI (t0))
	{
		// return cvar_hget(cvarh_vr_flat_reload) && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE;
		t0 = qbi::cvar_hget (G->cvarh_vr_flat_reload);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::getWeaponMode ();
			t1 = F (OFS_RETURN) == G->cVR_OffHand;
		}
		return t0 && t1;
	}
	// return (VR_Reload_BestMode() != QVR_RELOADMODE_NONE) &&
	F (OFS_RETURN) = qc::VR_Reload_BestMode ();
	t0 = F (OFS_RETURN) != G->cVR_OffHand;
	if (QI (t0))
	{
		// (getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE);
		F (OFS_RETURN) = qc::getWeaponMode ();
		t1 = F (OFS_RETURN) == G->cVR_OffHand;
	}
	return t0 && t1;
}

// vr_util.qc:662
float VRIsWeaponReloadingEnabledForInst (Ent ent, float wid, Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsWeaponReloadingEnabledForInst);
	float t0, t1;
	bool t2;
	// return VRIsWeaponReloadingEnabled(ent) &&
	t0 = qc::VRIsWeaponReloadingEnabled (ent);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		// WeaponIdToSupportsReload(wid) && !(inst != world && DW_LanceFedFromPouch(inst)) &&
		F (OFS_RETURN) = qc::WeaponIdToSupportsReload (wid);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = inst != G->world;
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::DW_LanceFedFromPouch (inst);
		}
		t1 = !(t1 && F (OFS_RETURN));
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (VR_FlatPlay(ent) || VR_Reload_ModeOfInst(wid, inst) != QVR_RELOADMODE_NONE); // (flat: every gun, at the hips)
		t1 = qc::VR_FlatPlay (ent);
		t2 = t1 != 0.0f;
		if (!t2)
		{
			F (OFS_RETURN) = qc::VR_Reload_ModeOfInst (game::self (), wid, inst);
			t2 = F (OFS_RETURN) != G->cVR_OffHand;
		}
		t1 = t1 || t2;
	}
	return t0 && t1;
}

// vr_util.qc:669
float VRIsWeaponReloadingEnabledForWeapon (Ent ent, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsWeaponReloadingEnabledForWeapon);
	// return VRIsWeaponReloadingEnabledForInst(ent, wid, world);
	return qc::VRIsWeaponReloadingEnabledForInst (ent, wid, G->world);
}

// vr_util.qc:674
float VRIsWeaponReloadingEnabledFor (Ent self, Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsWeaponReloadingEnabledFor);
	float t0, t5;
	// return ent.ishuman &&
	t0 = E (ent)->ishuman;
	if (t0 != 0.0f)
	{
		// VRIsWeaponReloadingEnabledForInst(ent, VRGetWeapon(xHand), VRGetEntWeaponInst(ent, xHand));
		t5 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (ent, xHand).ofs ();
		F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabledForInst (ent, t5, Ent (QI (F (OFS_RETURN))));
	}
	return t0 && F (OFS_RETURN);
}

// vr_util.qc:681
float VRIsWeaponReloadFlickingEnabledFor (Ent self, Ent ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsWeaponReloadFlickingEnabledFor);
	float t5 = F (77917); // (read before written on a path: the VM's slot)
	float t0, t1;
	// return VRIsWeaponReloadingEnabledFor(ent, xHand) && !VR_FlatPlay(ent) && // (flat: R and the empty clip only)
	t0 = qc::VRIsWeaponReloadingEnabledFor (self, ent, xHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_FlatPlay (ent);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// WeaponIdToSupportsReloadFlicking(VRGetWeapon(xHand)) && !AD_WidowmakerIn(ent, xHand);
		t5 = xHand == G->cVR_OffHand;
		F (OFS_RETURN) = qc::WeaponIdToSupportsReloadFlicking (
		    (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * t5));
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t5 = !qc::AD_WidowmakerIn (self, ent, xHand);
	}
	return t0 && t5;
}

// vr_util.qc:693
float VR_OwnerSpared (Ent self, Ent xOther)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_OwnerSpared);
	float t1 = F (77917); // (read before written on a path: the VM's slot)
	int t0;
	// if(xOther == self.owner)
	if (xOther == self->owner)
	{
		// vr_owner_touches++;
		G->vr_owner_touches = G->vr_owner_touches + 1.0f;
		// if(self.vr_ss_struck > 0 && self.vr_ss_struck == time)
		t0 = QI (self->vr_ss_struck > 0.0f);
		if (t0)
		{
			t1 = self->vr_ss_struck == G->time;
		}
		if (QF (t0) && t1)
		{
			// VR_SelfShot_MissileStruck(self);
			qc::VR_SelfShot_MissileStruck (self);
			// return FALSE;
			return 0.0f;
		}
		// return xOther == self.owner && !self.vr_gate_crossed;
	}
	t0 = QI (xOther == self->owner);
	if (t0)
	{
		t1 = !self->vr_gate_crossed;
	}
	return QF (t0) && t1;
}

// vr_util.qc:712
Ent VR_Player ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Player);
	// inline entity() VR_Player = { return find(world, classname, "player"); };
	return bi::find (G->world, fld::classname, qstr::player);
}

// vr_util.qc:714
Ent VR_NextPlayer (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NextPlayer);
	// inline entity(entity p) VR_NextPlayer = { return find(p, classname, "player"); };
	return bi::find (p, fld::classname, qstr::player);
}

// vr_util.qc:718
Ent VR_PlayerAlive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PlayerAlive);
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p.health > 0 && !p.deadflag) { return p; }
		if (E (p)->health > 0.0f && !E (p)->deadflag)
		{
			return Ent (p);
		}
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_util.qc:731
float VR_IsLiquid (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_IsLiquid);
	// return c <= CONTENT_WATER && c >= CONTENT_LAVA;
	return (c <= G->CONTENT_WATER_) && (c >= G->CONTENT_LAVA_);
}

// vr_util.qc:737
float clamp (float v, float xLow, float xHigh)
{
	const FnFrame frame (fnum::clamp);
	// if(v < xLow) return xLow;
	if (v < xLow)
	{
		return xLow;
	}
	// if(v > xHigh) return xHigh;
	if (v > xHigh)
	{
		return xHigh;
	}
	// return v;
	return v;
}

// vr_util.qc:744
float VR_Wrap180 (float a)
{
	const FnFrame frame (fnum::VR_Wrap180);
	float t0;
	// inline float(float a) VR_Wrap180 = { return a - 360 * floor((a + 180) / 360); };
	t0 = 360.0f * qbi::floor ((a + 180.0f) / 360.0f);
	return a - t0;
}

// vr_util.qc:748
glm::vec3 VR_Cross (glm::vec3 a, glm::vec3 b)
{
	const FnFrame frame (fnum::VR_Cross);
	glm::vec3 c;
	// c_x = a_y * b_z - a_z * b_y;
	c.x = (a.y * b.z) - (a.z * b.y);
	// c_y = a_z * b_x - a_x * b_z;
	c.y = (a.z * b.x) - (a.x * b.z);
	// c_z = a_x * b_y - a_y * b_x;
	c.z = (a.x * b.y) - (a.y * b.x);
	// return c;
	return c;
}

// vr_util.qc:757
glm::vec3 VR_Lerp (glm::vec3 a, glm::vec3 b, float t)
{
	const FnFrame frame (fnum::VR_Lerp);
	// inline vector(vector a, vector b, float t) VR_Lerp = { return a + (b - a) * t; };
	return a + ((b - a) * t);
}

// vr_util.qc:759
float VR_Smooth (float x)
{
	const FnFrame frame (fnum::VR_Smooth);
	// float(float x) VR_Smooth = { x = min(1, max(0, x)); return x * x * (3 - 2 * x); };
	x = qbi::min_ (1.0f, qbi::max_ (0.0f, x));
	return (x * x) * (3.0f - (2.0f * x));
}

// vr_util.qc:763
float VR_PointSegmentDistance (glm::vec3 p, glm::vec3 a, glm::vec3 b)
{
	const FnFrame frame (fnum::VR_PointSegmentDistance);
	float l2, k, ternary, t0;
	glm::vec3 ab;
	// vector ab = b - a;
	ab = b - a;
	// float l2 = ab * ab;
	l2 = qdot (ab, ab);
	// float k = l2 > 0 ? min(1, max(0, ((p - a) * ab) / l2)) : 0;
	if (l2 > 0.0f)
	{
		t0 = qbi::min_ (1.0f, qbi::max_ (0.0f, qdot (p - a, ab) / l2));
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	k = ternary;
	// return vlen(p - (a + ab * k));
	return qbi::vlen (p - (a + (ab * k)));
}

// vr_util.qc:778
float VR_SegmentDistanceEps (glm::vec3 xA0, glm::vec3 xA1, glm::vec3 xB0, glm::vec3 xB1, float xEps, float xDenomMin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SegmentDistanceEps);
	float a, e, f, s, t, c, bb, denom;
	glm::vec3 d1, d2, r;
	// vector d1 = xA1 - xA0;
	d1 = xA1 - xA0;
	// vector d2 = xB1 - xB0;
	d2 = xB1 - xB0;
	// vector r = xA0 - xB0;
	r = xA0 - xB0;
	// float a = d1 * d1;
	a = qdot (d1, d1);
	// float e = d2 * d2;
	e = qdot (d2, d2);
	// float f = d2 * r;
	f = qdot (d2, r);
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
		return qbi::vlen (r);
	}
	// if(a <= xEps)
	if (a <= xEps)
	{
		// t = min(1, max(0, f / e));
		t = qbi::min_ (1.0f, qbi::max_ (0.0f, f / e));
		// else
		// float c = d1 * r;
	}
	else
	{
		c = qdot (d1, r);
		// if(e <= xEps)
		if (e <= xEps)
		{
			// s = min(1, max(0, -c / a));
			s = qbi::min_ (1.0f, qbi::max_ (0.0f, (0.0f - c) / a));
			// else
			// float bb = d1 * d2;
		}
		else
		{
			bb = qdot (d1, d2);
			// float denom = a * e - bb * bb;
			denom = (a * e) - (bb * bb);
			// if(denom > xDenomMin)
			if (denom > xDenomMin)
			{
				// s = min(1, max(0, (bb * f - c * e) / denom));
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, ((bb * f) - (c * e)) / denom));
			}
			// t = (bb * s + f) / e;
			t = ((bb * s) + f) / e;
			// if(t < 0)
			if (t < 0.0f)
			{
				// t = 0;
				t = 0.0f;
				// s = min(1, max(0, -c / a));
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, (0.0f - c) / a));
				// else if(t > 1)
			}
			else if (t > 1.0f)
			{
				// t = 1;
				t = 1.0f;
				// s = min(1, max(0, (bb - c) / a));
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, (bb - c) / a));
			}
			// vr_seg_s = s;
		}
	}
	G->vr_seg_s = s;
	// vr_seg_t = t;
	G->vr_seg_t = t;
	// return vlen((xA0 + d1 * s) - (xB0 + d2 * t));
	return qbi::vlen ((xA0 + (d1 * s)) - (xB0 + (d2 * t)));
}

// vr_util.qc:832
float VR_SegmentDistance (glm::vec3 xA0, glm::vec3 xA1, glm::vec3 xB0, glm::vec3 xB1)
{
	const FnFrame frame (fnum::VR_SegmentDistance);
	// return VR_SegmentDistanceEps(xA0, xA1, xB0, xB1, 0.0001, 0.0001);
	return qc::VR_SegmentDistanceEps (xA0, xA1, xB0, xB1, 9.99999975e-05f, 9.99999975e-05f);
}

// vr_util.qc:839
float VR_Rope_IsChain (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rope_IsChain);
	float t2 = F (77918); // (read before written on a path: the VM's slot)
	int t1 = I (77917); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == "vr_chain" || (e.classname == "vr_rope" && e.rope_style >= 1);
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_chain));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_rope));
		if (t1)
		{
			t2 = E (e)->rope_style >= 1.0f;
		}
		t1 = QI (QF (t1) && t2);
	}
	return QF (t0) || QF (t1);
}

// vr_util.qc:845
float VR_Rope_Is (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rope_Is);
	int t1 = I (77917); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == "vr_rope" || e.classname == "vr_chain" || e.classname == "vr_pole" || e.classname == "vr_pole_solid";
	// (sysprefs2, A Loco 9) or anything with the climbing capability
	if (E (e)->vr_climbable > 0.0f)
	{
		return 1.0f;
	}
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_rope));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_chain));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_pole));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_pole_solid));
	}
	return QF (t0) || QF (t1);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VRGetWeaponFireRot ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetWeaponFireRot (game::self (), F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VRGetWeaponFireRotFwd ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetWeaponFireRotFwd (game::self (), F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_WeaponFired ()
{
	float* const qg = qcvm->globals;
	qc::VR_WeaponFired (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VRForwardOf ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VRForwardOf (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void asPainFn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::asPainFn (I (OFS_PARM0));
}
void fromPainToTouchFn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::fromPainToTouchFn (I (OFS_PARM0));
}
void VRSetMeleeHitSoundPlayed ()
{
	float* const qg = qcvm->globals;
	qc::VRSetMeleeHitSoundPlayed (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_SoundVaried ()
{
	float* const qg = qcvm->globals;
	qc::VR_SoundVaried (Ent (I (OFS_PARM0)), F (OFS_PARM1), game::Str (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VRSetAttackFinished ()
{
	float* const qg = qcvm->globals;
	qc::VRSetAttackFinished (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetWeaponFrame ()
{
	float* const qg = qcvm->globals;
	qc::VRSetWeaponFrame (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetAmmoCounter ()
{
	float* const qg = qcvm->globals;
	qc::VRSetAmmoCounter (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetWeaponFlags ()
{
	float* const qg = qcvm->globals;
	qc::VRSetWeaponFlags (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetWeaponClipSize ()
{
	float* const qg = qcvm->globals;
	qc::VRSetWeaponClipSize (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetLavaGunFired ()
{
	float* const qg = qcvm->globals;
	qc::VRSetLavaGunFired (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRGetHeadPos ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetHeadPos (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VRGetEntHandVelU ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VRGetEntHandVelU (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VRGetCurrentAmmo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRGetCurrentAmmo (game::self (), F (OFS_PARM0));
}
void VRIsAmmolessWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsAmmolessWeapon (game::self (), F (OFS_PARM0));
}
void VRPassEntWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VRPassEntWeapon (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VRSetEntWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VRSetEntWeapon (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VRSetEntWeaponFlags ()
{
	float* const qg = qcvm->globals;
	qc::VRSetEntWeaponFlags (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VRGetEntWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRGetEntWeapon (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VRGetEntWeaponPtr ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VRGetEntWeaponPtr (I (OFS_PARM0), F (OFS_PARM1));
}
void VRGetEntWeaponFlagsPtr ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr (I (OFS_PARM0), F (OFS_PARM1));
}
void VRIsHandEmpty ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsHandEmpty (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VRSetHandEmpty ()
{
	float* const qg = qcvm->globals;
	qc::VRSetHandEmpty (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRIsTouchingHandFake ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsTouchingHandFake (Ent (I (OFS_PARM0)));
}
void VRGetTouchingHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRGetTouchingHand (Ent (I (OFS_PARM0)));
}
void VRIsHandtouchHandFake ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsHandtouchHandFake (Ent (I (OFS_PARM0)));
}
void VRGetHandtouchHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRGetHandtouchHand (Ent (I (OFS_PARM0)));
}
void VRSetBit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRSetBit (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VRSetTeleporting ()
{
	float* const qg = qcvm->globals;
	qc::VRSetTeleporting (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetOffHandGrabbingBit ()
{
	float* const qg = qcvm->globals;
	qc::VRSetOffHandGrabbingBit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetOffHandPrevGrabbingBit ()
{
	float* const qg = qcvm->globals;
	qc::VRSetOffHandPrevGrabbingBit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetMainHandGrabbingBit ()
{
	float* const qg = qcvm->globals;
	qc::VRSetMainHandGrabbingBit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetMainHandPrevGrabbingBit ()
{
	float* const qg = qcvm->globals;
	qc::VRSetMainHandPrevGrabbingBit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSet2HAiming ()
{
	float* const qg = qcvm->globals;
	qc::VRSet2HAiming (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetOffHandReloadFlickingBit ()
{
	float* const qg = qcvm->globals;
	qc::VRSetOffHandReloadFlickingBit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetOffHandPrevReloadFlickingBit ()
{
	float* const qg = qcvm->globals;
	qc::VRSetOffHandPrevReloadFlickingBit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetMainHandReloadFlickingBit ()
{
	float* const qg = qcvm->globals;
	qc::VRSetMainHandReloadFlickingBit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRSetMainHandPrevReloadFlickingBit ()
{
	float* const qg = qcvm->globals;
	qc::VRSetMainHandPrevReloadFlickingBit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatPlay ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatPlay (Ent (I (OFS_PARM0)));
}
void VR_HandMotionTracked ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HandMotionTracked (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_HandButtonSwing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HandButtonSwing (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_HandLinesKept ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HandLinesKept (Ent (I (OFS_PARM0)));
}
void VR_HandMotionAction ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HandMotionAction (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_HandTwoFisted ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HandTwoFisted (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_FlatGuardHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGuardHand (Ent (I (OFS_PARM0)));
}
void VR_FlatFistGuard ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatFistGuard (Ent (I (OFS_PARM0)));
}
void VRIsWeaponReloadingEnabled ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabled (Ent (I (OFS_PARM0)));
}
void VRIsWeaponReloadingEnabledForInst ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabledForInst (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
}
void VRIsWeaponReloadingEnabledForWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabledForWeapon (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VRIsWeaponReloadingEnabledFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabledFor (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VRIsWeaponReloadFlickingEnabledFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRIsWeaponReloadFlickingEnabledFor (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_OwnerSpared ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_OwnerSpared (game::self (), Ent (I (OFS_PARM0)));
}
void VR_Player ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Player ().ofs ();
}
void VR_NextPlayer ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_NextPlayer (Ent (I (OFS_PARM0))).ofs ();
}
void VR_PlayerAlive ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_PlayerAlive ().ofs ();
}
void VR_IsLiquid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_IsLiquid (F (OFS_PARM0));
}
void clamp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::clamp (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Wrap180 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Wrap180 (F (OFS_PARM0));
}
void VR_Cross ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Cross (QV (OFS_PARM0), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Lerp ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Lerp (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Smooth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Smooth (F (OFS_PARM0));
}
void VR_PointSegmentDistance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PointSegmentDistance (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_SegmentDistanceEps ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SegmentDistanceEps (QV (OFS_PARM0),
	                                            QV (OFS_PARM1),
	                                            QV (OFS_PARM2),
	                                            QV (OFS_PARM3),
	                                            F (OFS_PARM4),
	                                            F (OFS_PARM5));
}
void VR_SegmentDistance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SegmentDistance (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_Rope_IsChain ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Rope_IsChain (Ent (I (OFS_PARM0)));
}
void VR_Rope_Is ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Rope_Is (Ent (I (OFS_PARM0)));
}
} // namespace qct
