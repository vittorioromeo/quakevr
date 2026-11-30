// vr_trailer.cpp -- the game code of QuakeC's vr_trailer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_agarmor.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int holsterweapon0 = 141;
constexpr int holsterweaponflags0 = 153;
constexpr int holsterweaponmodel0 = 147;
constexpr int holsterweaponinst0 = 131;
constexpr int holsterweapon1 = 142;
constexpr int holsterweaponflags1 = 154;
constexpr int holsterweaponmodel1 = 148;
constexpr int holsterweaponinst1 = 132;
constexpr int holsterweapon2 = 143;
constexpr int holsterweaponflags2 = 155;
constexpr int holsterweaponmodel2 = 149;
constexpr int holsterweaponinst2 = 133;
constexpr int holsterweapon3 = 144;
constexpr int holsterweaponflags3 = 156;
constexpr int holsterweaponmodel3 = 150;
constexpr int holsterweaponinst3 = 134;
constexpr int holsterweapon4 = 145;
constexpr int holsterweaponflags4 = 157;
constexpr int holsterweaponmodel4 = 151;
constexpr int holsterweaponinst4 = 135;
constexpr int holsterweapon5 = 146;
constexpr int holsterweaponflags5 = 158;
constexpr int holsterweaponmodel5 = 152;
constexpr int holsterweaponinst5 = 136;
constexpr int classname = 28;
constexpr int vr_oblivious = 652;
constexpr int angles = 19;
constexpr int velocity = 16;
constexpr int v_angle = 70;
constexpr int fixangle = 69;
constexpr int flags = 76;
constexpr int health = 48;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int cvar_set = 49;
constexpr int nextent = 41;
constexpr int bprint = 21;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int vtos = 24;
} // namespace qb
} // namespace

namespace qc
{

// vr_trailer.qc:35
float VR_Trailer_Take (int targ, int attacker, float take)
{
	QCPP_ENTERF(6105, 3);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(!targ.vr_oblivious || !(attacker.flags & FL_CLIENT) || vr_decap_ent != targ || vr_decap_time != time ||
	t0 = !E(targ)->vr_oblivious || !(float)((int)E(attacker)->flags & (int)G->FL_CLIENT_);
	t0 = t0 || (G->vr_decap_ent != targ);
	t0 = t0 || (G->vr_decap_time != G->time);
	// vr_decap_limb >= 0 || (vr_decap_how != QVR_DECAP_SWING && vr_decap_how != QVR_DECAP_SAW) || take >= targ.health)
	t1 = G->vr_decap_limb >= 0.0f;
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = (G->vr_decap_how != G->TRUE_) && (G->vr_decap_how != G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	if ((t0 || t1) || take >= E(targ)->health)
	{
		// return take;
		return QRET(take);
	}
	// dprint(sprintf("trailer: an oblivious %s's beheading cut: %g damage made %g\n", targ.classname, take, ceil(targ.health)));
	F(OFS_RETURN) = qbi::ceil(E(targ)->health);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62033, "trailer: an oblivious %s's beheading cut: %g damage made %g\n"), QF(E(targ)->classname), take, F(OFS_RETURN)));
	// return ceil(targ.health);
	return QRET(qbi::ceil(E(targ)->health));
}

// vr_trailer.qc:48
void VR_Trailer_StripParms ()
{
	QCPP_ENTERF(6106, 4);
	// if(mapname != "vrtrailer" && mapname != "vrtrailer2") // (vrtrailer2: the shorter variant, vrtrailer_gen.py)
	if (QCPP_SNE(G->mapname, QSTR(62034, "vrtrailer")) && QCPP_SNE(G->mapname, QSTR(62035, "vrtrailer2")))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// IT_GRENADE_LAUNCHER | IT_ROCKET_LAUNCHER | IT_LIGHTNING));
	G->parm1 = G->parm1 - (float)((int)G->parm1 & (int)4223.0f);
	// parm8 = WID_FIST; parm23 = 0; parm31 = 0; parm41 = 0;
	G->parm8 = 0.0f;
	G->parm23 = 0.0f;
	G->parm31 = 0.0f;
	G->parm41 = 0.0f;
	// parm10 = WID_FIST; parm24 = 0; parm32 = 0; parm42 = 0;
	G->parm10 = 0.0f;
	G->parm24 = 0.0f;
	G->parm32 = 0.0f;
	G->parm42 = 0.0f;
	// parm11 = WID_FIST; parm25 = 0; parm33 = 0; parm43 = 0;
	G->parm11 = 0.0f;
	G->parm25 = 0.0f;
	G->parm33 = 0.0f;
	G->parm43 = 0.0f;
	// parm12 = WID_FIST; parm26 = 0; parm34 = 0; parm44 = 0;
	G->parm12 = 0.0f;
	G->parm26 = 0.0f;
	G->parm34 = 0.0f;
	G->parm44 = 0.0f;
	// parm13 = WID_FIST; parm27 = 0; parm35 = 0; parm45 = 0;
	G->parm13 = 0.0f;
	G->parm27 = 0.0f;
	G->parm35 = 0.0f;
	G->parm45 = 0.0f;
	// parm14 = WID_FIST; parm28 = 0; parm36 = 0; parm46 = 0;
	G->parm14 = 0.0f;
	G->parm28 = 0.0f;
	G->parm36 = 0.0f;
	G->parm46 = 0.0f;
	// parm15 = WID_FIST; parm29 = 0; parm37 = 0; parm47 = 0;
	G->parm15 = 0.0f;
	G->parm29 = 0.0f;
	G->parm37 = 0.0f;
	G->parm47 = 0.0f;
	// parm16 = WID_FIST; parm30 = 0; parm38 = 0; parm48 = 0;
	G->parm16 = 0.0f;
	G->parm30 = 0.0f;
	G->parm38 = 0.0f;
	G->parm48 = 0.0f;
	// parm17 = 0; parm18 = 0;
	G->parm17 = 0.0f;
	G->parm18 = 0.0f;
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_vr_trailer (0 .8 .8) (-16 -16 -24) (16 16 32) NO_RECORDING
The trailer scene (Quake VR; maps/vrtrailer, QC vr_trailer.qc): its origin and angle are where vr_trailer_reset puts
the player. It finds the map's oblivious monster ("vr_oblivious" "1") and its AS_PLACED func_weapon_grabbable, and
puts them back as they were for each retake. Recording mode on (no map tips, no wrist messages) unless NO_RECORDING.
*/
// vr_trailer.qc:72
void info_vr_trailer ()
{
	QCPP_ENTERF(6107, 6);
	int ternary;
	// vr_trailer = self;
	G->vr_trailer = G->self;
	// vr_trailer_ready = FALSE;
	G->vr_trailer_ready = G->cVR_OffHand;
	// cvar_set("vr_recording_clean_map", (self.spawnflags & VR_TRAILER_NO_RECORDING) ? "0" : "1");
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		ternary = QSTR(53525, "0");
	}
	else
	{
		ternary = QSTR(54853, "1");
	}
	QBUILTIN(qb::cvar_set, QSTR(61164, "vr_recording_clean_map"), ternary);
	// };
	QCPP_LEAVE(); return;
}

// vr_trailer.qc:79
void VR_Trailer_Setup ()
{
	QCPP_ENTERF(6108, 5);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	int e;
	bool t0;
	// vr_trailer_ready = TRUE;
	G->vr_trailer_ready = G->TRUE_;
	// vr_trailer_grunt = world;
	G->vr_trailer_grunt = G->world;
	// vr_trailer_axe = world;
	G->vr_trailer_axe = G->world;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(e != G->world)) break;
		// if(vr_trailer_grunt == world && (e.flags & FL_MONSTER) && e.vr_oblivious)
		t0 = G->vr_trailer_grunt == G->world && (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		t1 = E(e)->vr_oblivious;
		if (t0 && t1)
		{
			// vr_trailer_grunt = e;
			G->vr_trailer_grunt = e;
		}
		// if(vr_trailer_axe == world && e.classname == "func_weapon_grabbable" && (e.spawnflags & WEAPON_GRABBABLE_AS_PLACED))
		t0 = G->vr_trailer_axe == G->world;
		if (t0)
		{
			t1 = QCPP_SEQ(E(e)->classname, QSTR(58193, "func_weapon_grabbable"));
		}
		t0 = t0 && t1;
		if (t0)
		{
			t1 = (float)((int)E(e)->spawnflags & (int)G->TRUE_);
		}
		if (t0 && t1)
		{
			// vr_trailer_axe = e;
			G->vr_trailer_axe = e;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// if(vr_trailer_grunt != world)
	if (G->vr_trailer_grunt != G->world)
	{
		// VR_AgArmor_Give(vr_trailer_grunt, 0, 0); // (bare-headed: the skill's armour roll gave him a helmet, which stops the beheading)
		qc::VR_AgArmor_Give(G->vr_trailer_grunt, 0.0f, 0.0f);
		// vr_trailer_grunt_org = vr_trailer_grunt.origin;
		G->vr_trailer_grunt_org = E(G->vr_trailer_grunt)->origin;
		// vr_trailer_grunt_ang = vr_trailer_grunt.angles;
		G->vr_trailer_grunt_ang = E(G->vr_trailer_grunt)->angles;
		// vr_trailer_grunt_class = vr_trailer_grunt.classname;
		G->vr_trailer_grunt_class = E(G->vr_trailer_grunt)->classname;
	}
	// vr_trailer_grunt_org, vr_trailer_axe.classname, vr_trailer_axe.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62036, "trailer: the scene: grunt %s at %v, axe spawner %s at %v\n"), QF(E(G->vr_trailer_grunt)->classname), G->vr_trailer_grunt_org, QF(E(G->vr_trailer_axe)->classname), E(G->vr_trailer_axe)->origin));
	// };
	QCPP_LEAVE(); return;
}

// vr_trailer.qc:109
void VR_Trailer_TakeWeapon (int p, float xWid)
{
	QCPP_ENTERF(6109, 7);
	float t0, t4;
	int m;
	// if(VRGetEntWeapon(p, cVR_MainHand) == xWid) { VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0); }
	t0 = E(p)->weapon;
	if ((t0 + (E(p)->weapon2 * 0.0f)) == xWid)
	{
		qc::VRGiveEntWeapon(p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	}
	// if(VRGetEntWeapon(p, cVR_OffHand) == xWid) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
	t4 = E(p)->weapon2;
	if (((E(p)->weapon * 0.0f) + t4) == xWid)
	{
		qc::VRGiveEntWeapon(p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	}
	// string m = WeaponIdToModel(WID_FIST, 0);
	m = qc::WeaponIdToModel(0.0f, 0.0f);
	// if(p.holsterweapon0 == xWid) { p.holsterweapon0 = WID_FIST; p.holsterweaponflags0 = 0; p.holsterweaponmodel0 = m; p.holsterweaponinst0 = WeaponInst_Carried(WID_
	if (E(p)->holsterweapon0 == xWid)
	{
		QSETF(p, fld::holsterweapon0, 362914, 0.0f);
		QSETF(p, fld::holsterweaponflags0, 362916, 0.0f);
		QSETI(p, fld::holsterweaponmodel0, 362918, m);
		I(OFS_RETURN) = qc::WeaponInst_Carried(0.0f, 0.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst0, 362924, I(OFS_RETURN));
	}
	// if(p.holsterweapon1 == xWid) { p.holsterweapon1 = WID_FIST; p.holsterweaponflags1 = 0; p.holsterweaponmodel1 = m; p.holsterweaponinst1 = WeaponInst_Carried(WID_
	if (E(p)->holsterweapon1 == xWid)
	{
		QSETF(p, fld::holsterweapon1, 362929, 0.0f);
		QSETF(p, fld::holsterweaponflags1, 362931, 0.0f);
		QSETI(p, fld::holsterweaponmodel1, 362933, m);
		I(OFS_RETURN) = qc::WeaponInst_Carried(0.0f, 0.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst1, 362939, I(OFS_RETURN));
	}
	// if(p.holsterweapon2 == xWid) { p.holsterweapon2 = WID_FIST; p.holsterweaponflags2 = 0; p.holsterweaponmodel2 = m; p.holsterweaponinst2 = WeaponInst_Carried(WID_
	if (E(p)->holsterweapon2 == xWid)
	{
		QSETF(p, fld::holsterweapon2, 362944, 0.0f);
		QSETF(p, fld::holsterweaponflags2, 362946, 0.0f);
		QSETI(p, fld::holsterweaponmodel2, 362948, m);
		I(OFS_RETURN) = qc::WeaponInst_Carried(0.0f, 0.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst2, 362954, I(OFS_RETURN));
	}
	// if(p.holsterweapon3 == xWid) { p.holsterweapon3 = WID_FIST; p.holsterweaponflags3 = 0; p.holsterweaponmodel3 = m; p.holsterweaponinst3 = WeaponInst_Carried(WID_
	if (E(p)->holsterweapon3 == xWid)
	{
		QSETF(p, fld::holsterweapon3, 362959, 0.0f);
		QSETF(p, fld::holsterweaponflags3, 362961, 0.0f);
		QSETI(p, fld::holsterweaponmodel3, 362963, m);
		I(OFS_RETURN) = qc::WeaponInst_Carried(0.0f, 0.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst3, 362969, I(OFS_RETURN));
	}
	// if(p.holsterweapon4 == xWid) { p.holsterweapon4 = WID_FIST; p.holsterweaponflags4 = 0; p.holsterweaponmodel4 = m; p.holsterweaponinst4 = WeaponInst_Carried(WID_
	if (E(p)->holsterweapon4 == xWid)
	{
		QSETF(p, fld::holsterweapon4, 362974, 0.0f);
		QSETF(p, fld::holsterweaponflags4, 362976, 0.0f);
		QSETI(p, fld::holsterweaponmodel4, 362978, m);
		I(OFS_RETURN) = qc::WeaponInst_Carried(0.0f, 0.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst4, 362984, I(OFS_RETURN));
	}
	// if(p.holsterweapon5 == xWid) { p.holsterweapon5 = WID_FIST; p.holsterweaponflags5 = 0; p.holsterweaponmodel5 = m; p.holsterweaponinst5 = WeaponInst_Carried(WID_
	if (E(p)->holsterweapon5 == xWid)
	{
		QSETF(p, fld::holsterweapon5, 362989, 0.0f);
		QSETF(p, fld::holsterweaponflags5, 362991, 0.0f);
		QSETI(p, fld::holsterweaponmodel5, 362993, m);
		I(OFS_RETURN) = qc::WeaponInst_Carried(0.0f, 0.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst5, 362999, I(OFS_RETURN));
	}
	// VR_WeaponUtil_EntDelWeapon(p, xWid);
	qc::VR_WeaponUtil_EntDelWeapon(p, xWid);
	// };
	QCPP_LEAVE(); return;
}

// vr_trailer.qc:124
void VR_Trailer_Reset ()
{
	QCPP_ENTERF(6110, 2);
	float t2 = F(77508); // (read before written on a path: the VM's slot)
	float t4 = F(86282); // (read before written on a path: the VM's slot)
	float removed, t0, t1;
	int t3 = I(86281); // (read before written on a path: the VM's slot)
	int e, nx, oself, g_, p, nt;
	// if(vr_trailer == world)
	if (G->vr_trailer == G->world)
	{
		// bprint("vr_trailer_reset: not in the trailer scene (map vrtrailer)\n");
		QBUILTIN(qb::bprint, QSTR(62037, "vr_trailer_reset: not in the trailer scene (map vrtrailer)\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!vr_trailer_ready)
	if (!QI(G->vr_trailer_ready))
	{
		// VR_Trailer_Setup();
		qc::VR_Trailer_Setup();
	}
	// float removed = 0;
	removed = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(e != G->world)) break;
		// entity nx = nextent(e);
		nx = QBUILTINI(qb::nextent, e);
		// if(!(e.flags & FL_CLIENT) && e != vr_trailer && e != vr_trailer_axe &&
		t0 = (!(float)((int)E(e)->flags & (int)G->FL_CLIENT_)) && (e != G->vr_trailer);
		t1 = e != G->vr_trailer_axe;
		t0 = t0 && t1;
		if (QI(t0))
		{
			// (e == vr_trailer_grunt || (vr_trailer_grunt_class != "" && e.classname == vr_trailer_grunt_class) ||
			t1 = e == G->vr_trailer_grunt;
			if (!QI(t1))
			{
				t2 = QCPP_SNE(G->vr_trailer_grunt_class, QSTR(53425, ""));
				if (QI(t2))
				{
					t3 = QI(QCPP_SEQ(E(e)->classname, G->vr_trailer_grunt_class));
				}
				t2 = t2 && QF(t3);
			}
			t1 = t1 || t2;
			if (!QI(t1))
			{
				// ((e.classname == "gib" || (e.flags & FL_ITEM) ||
				t2 = QCPP_SEQ(E(e)->classname, QSTR(54301, "gib"));
				if (!QI(t2))
				{
					t3 = QI((float)((int)E(e)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
				}
				t2 = t2 || QF(t3);
				if (!QI(t2))
				{
					// (e.classname == "thrown_weapon" && e.weapon != vr_trailer_axe.weapon)) &&
					t3 = QI(QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon")));
					if (t3)
					{
						t4 = E(e)->weapon != E(G->vr_trailer_axe)->weapon;
					}
					t3 = QI(QF(t3) && t4);
				}
				t2 = t2 || QF(t3);
				if (QI(t2))
				{
					// vlen(e.origin - vr_trailer_grunt_org) < VR_TRAILER_CLEAN_RADIUS)))
					t3 = QI(qbi::vlen(E(e)->origin - G->vr_trailer_grunt_org) < G->VR_TRAILER_CLEAN_RADIUS_);
				}
				t2 = t2 && QF(t3);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// dprint(sprintf("trailer: reset: removed %s at %v\n", e.classname, e.origin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62038, "trailer: reset: removed %s at %v\n"), QF(E(e)->classname), E(e)->origin));
			// remove(e);
			QBUILTIN(qb::remove, e);
			// removed = removed + 1;
			removed = removed + 1.0f;
		}
		// e = nx;
		e = nx;
	}
	// }
	// if(vr_trailer_grunt_class == "monster_army")
	if (QCPP_SEQ(G->vr_trailer_grunt_class, QSTR(53651, "monster_army")))
	{
		// entity oself = self;
		oself = G->self;
		// entity g = spawn();
		g_ = QBUILTINI(qb::spawn);
		// g.classname = vr_trailer_grunt_class;
		QSETI(g_, fld::classname, 363078, G->vr_trailer_grunt_class);
		// g.vr_oblivious = 1;
		QSETF(g_, fld::vr_oblivious, 363080, 1.0f);
		// g.angles = vr_trailer_grunt_ang;
		QSETV3(g_, fld::angles, 363082, G->vr_trailer_grunt_ang);
		// setorigin(g, vr_trailer_grunt_org);
		QBUILTIN(qb::setorigin, g_, G->vr_trailer_grunt_org);
		// self = g;
		G->self = g_;
		// monster_army(); // (the scene's one kind: a grunt)
		qc::monster_army();
		// self = oself;
		G->self = oself;
		// vr_trailer_grunt = g;
		G->vr_trailer_grunt = g_;
		// VR_AgArmor_Give(g, 0, 0); // (bare-headed, as VR_Trailer_Setup leaves him)
		qc::VR_AgArmor_Give(g_, 0.0f, 0.0f);
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(vr_trailer_axe != world)
	if (G->vr_trailer_axe != G->world)
	{
		// while(p != world)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(p != G->world)) break;
			// VR_Trailer_TakeWeapon(p, vr_trailer_axe.weapon);
			qc::VR_Trailer_TakeWeapon(p, E(G->vr_trailer_axe)->weapon);
			// p = VR_NextPlayer(p);
			p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
		}
		// }
		// e = find(world, classname, "thrown_weapon");
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		// while(e != world)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(e != G->world)) break;
			// entity nt = find(e, classname, "thrown_weapon");
			nt = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
			// if(e.weapon == vr_trailer_axe.weapon)
			if (E(e)->weapon == E(G->vr_trailer_axe)->weapon)
			{
				// remove(e);
				QBUILTIN(qb::remove, e);
				// removed = removed + 1;
				removed = removed + 1.0f;
			}
			// e = nt;
			e = nt;
		}
		// }
		// VR_WeaponGrabbable_Make(vr_trailer_axe);
		qc::VR_WeaponGrabbable_Make(G->vr_trailer_axe);
	}
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(p != G->world)) break;
		// setorigin(p, vr_trailer.origin);
		QBUILTIN(qb::setorigin, p, E(G->vr_trailer)->origin);
		// p.velocity = '0 0 0';
		QSETV3(p, fld::velocity, 363146, glm::vec3(0.0f, 0.0f, 0.0f));
		// p.angles = vr_trailer.angles;
		QSETV3(p, fld::angles, 363149, E(G->vr_trailer)->angles);
		// p.v_angle = vr_trailer.angles;
		QSETV3(p, fld::v_angle, 363152, E(G->vr_trailer)->angles);
		// p.fixangle = TRUE;
		QSETF(p, fld::fixangle, 363154, G->TRUE_);
		// p.flags = p.flags - (p.flags & FL_ONGROUND);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->FL_ONGROUND_);
		t1 = QF(QCPP_ADDRESS(p, fld::flags, 363160));
		QCPP_STOREP(QI(t1), QI(t0));
		// if(p.health > 0 && p.health < 100) { p.health = 100; }
		t0 = E(p)->health > 0.0f;
		if (QI(t0))
		{
			t1 = E(p)->health < 100.0f;
		}
		if (t0 && t1)
		{
			QSETF(p, fld::health, 363169, 100.0f);
		}
		// p = VR_NextPlayer(p);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// vr_trailer_resets = vr_trailer_resets + 1;
	G->vr_trailer_resets = G->vr_trailer_resets + 1.0f;
	// vr_trailer_resets, vr_trailer_grunt_org, removed));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(62039, "trailer: reset %g: the grunt at %v, the axe on its pedestal,..."), G->vr_trailer_resets, G->vr_trailer_grunt_org, removed));
	// };
	QCPP_LEAVE(); return;
}

// vr_trailer.qc:209
void VR_Trailer_Log ()
{
	QCPP_ENTERF(6111, 5);
	float t1 = F(77506); // (read before written on a path: the VM's slot)
	float t0;
	int g_, a, p, axe, ternary, doing;
	// entity g = vr_trailer_grunt;
	g_ = G->vr_trailer_grunt;
	// entity a = find(world, classname, "thrown_weapon");
	a = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(a != world && a.weapon != vr_trailer_axe.weapon)
	for (;;)
	{
		QCPP_LOOP(2);
		t0 = a != G->world;
		if (QI(t0))
		{
			t1 = E(a)->weapon != E(G->vr_trailer_axe)->weapon;
		}
		if (!(t0 && t1)) break;
		// a = find(a, classname, "thrown_weapon");
		a = QBUILTINI(qb::find, a, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// }
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// string axe = (a != world) ? sprintf("axe %s", vtos(a.origin)) : sprintf("axe in hand %g/%g", p.weapon, p.weapon2);
	if (a != G->world)
	{
		QBUILTIN(qb::vtos, E(a)->origin);
		t0 = QBUILTINF(qb::sprintf, QSTR(62040, "axe %s"), F(OFS_RETURN));
		ternary = QI(t0);
	}
	else
	{
		ternary = QBUILTINI(qb::sprintf, QSTR(62041, "axe in hand %g/%g"), E(p)->weapon, E(p)->weapon2);
	}
	axe = ternary;
	// string doing = "other";
	doing = QSTR(55226, "other");
	// if(g.think == army_stand1 || g.think == army_stand2 || g.think == army_stand3 || g.think == army_stand4 ||
	t0 = E(g_)->think == G->army_stand1;
	if (!QI(t0))
	{
		t1 = E(g_)->think == G->army_stand2;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(g_)->think == G->army_stand3;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(g_)->think == G->army_stand4;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// g.think == army_stand5 || g.think == army_stand6 || g.think == army_stand7 || g.think == army_stand8)
		t1 = E(g_)->think == G->army_stand5;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(g_)->think == G->army_stand6;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(g_)->think == G->army_stand7;
	}
	if ((t0 || t1) || E(g_)->think == G->army_stand8)
	{
		// doing = "stand";
		doing = QSTR(62042, "stand");
	}
	// time, g.health, g.enemy.classname, g.frame, doing, g.stl_state, g.vr_oblivious));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(62043, "trailer: t %.2f grunt health %g enemy %s frame %g think %s s..."), G->time, E(g_)->health, QF(E(E(g_)->enemy)->classname), E(g_)->frame, doing, E(g_)->stl_state, E(g_)->vr_oblivious));
	// bprint(sprintf("trailer: t %.2f yaw %.0f at %s | %s | player %s dist %.0f\n", time, g.angles_y, vtos(g.origin), axe,
	QBUILTIN(qb::vtos, E(g_)->origin);
	// vtos(p.origin), vlen(p.origin - g.origin)));
	t0 = F(OFS_RETURN);
	QBUILTIN(qb::vtos, E(p)->origin);
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qbi::vlen(E(p)->origin - E(g_)->origin);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(62044, "trailer: t %.2f yaw %.0f at %s | %s | player %s dist %.0f\n"), G->time, E(g_)->angles.y, t0, axe, t1, F(OFS_RETURN)));
	// };
	QCPP_LEAVE(); return;
}

// vr_trailer.qc:233
void VR_Trailer_Frame ()
{
	QCPP_ENTERF(6112, 2);
	float t0;
	// if(vr_trailer == world)
	if (G->vr_trailer == G->world)
	{
		// if(cvar_hget(cvarh_vr_trailer_reset))
		t0 = qbi::cvar_hget(G->cvarh_vr_trailer_reset) != 0.0f;
		if (QI(t0))
		{
			// cvar_set("vr_trailer_reset", "0");
			QBUILTIN(qb::cvar_set, QSTR(53369, "vr_trailer_reset"), QSTR(53525, "0"));
			// bprint("vr_trailer_reset: not in the trailer scene (map vrtrailer)\n");
			QBUILTIN(qb::bprint, QSTR(62037, "vr_trailer_reset: not in the trailer scene (map vrtrailer)\n"));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!vr_trailer_ready && time > 1)
	if ((!G->vr_trailer_ready) && (G->time > 1.0f))
	{
		// VR_Trailer_Setup(); // (the grunt on the floor by now: walkmonster_start's drop)
		qc::VR_Trailer_Setup();
	}
	// if(cvar_hget(cvarh_vr_trailer_reset))
	t0 = qbi::cvar_hget(G->cvarh_vr_trailer_reset) != 0.0f;
	if (QI(t0))
	{
		// cvar_set("vr_trailer_reset", "0");
		QBUILTIN(qb::cvar_set, QSTR(53369, "vr_trailer_reset"), QSTR(53525, "0"));
		// VR_Trailer_Reset();
		qc::VR_Trailer_Reset();
	}
	// if(cvar_hget(cvarh_vr_trailer_log) && time >= vr_trailer_next_log && vr_trailer_ready)
	t0 = qbi::cvar_hget(G->cvarh_vr_trailer_log);
	if ((t0 && (G->time >= G->vr_trailer_next_log)) && G->vr_trailer_ready)
	{
		// vr_trailer_next_log = time + 0.25;
		G->vr_trailer_next_log = G->time + 0.25f;
		// VR_Trailer_Log();
		qc::VR_Trailer_Log();
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Trailer_Take ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Trailer_Take (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Trailer_StripParms ()
{
	float *const qg = qcvm->globals;
	qc::VR_Trailer_StripParms ();
	QCPP_DONEG();
}
void info_vr_trailer ()
{
	float *const qg = qcvm->globals;
	qc::info_vr_trailer ();
	QCPP_DONEG();
}
void VR_Trailer_Setup ()
{
	float *const qg = qcvm->globals;
	qc::VR_Trailer_Setup ();
	QCPP_DONEG();
}
void VR_Trailer_TakeWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VR_Trailer_TakeWeapon (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Trailer_Reset ()
{
	float *const qg = qcvm->globals;
	qc::VR_Trailer_Reset ();
	QCPP_DONEG();
}
void VR_Trailer_Log ()
{
	float *const qg = qcvm->globals;
	qc::VR_Trailer_Log ();
	QCPP_DONEG();
}
void VR_Trailer_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Trailer_Frame ();
	QCPP_DONEG();
}
} // namespace qct
