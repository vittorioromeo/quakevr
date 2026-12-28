// vr_trailer.cpp -- the game code of QuakeC's vr_trailer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_agarmor.h"
#include "gview/vr_trailer.h"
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
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Trailer_Take = 6105;
constexpr int VR_Trailer_StripParms = 6106;
constexpr int info_vr_trailer = 6107;
constexpr int VR_Trailer_Setup = 6108;
constexpr int VR_Trailer_TakeWeapon = 6109;
constexpr int VR_Trailer_Reset = 6110;
constexpr int VR_Trailer_Log = 6111;
constexpr int VR_Trailer_Frame = 6112;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm axe_in_hand_g_g {62041}; // "axe in hand %g/%g"
constexpr game::StrImm axe_s {62040}; // "axe %s"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_weapon_grabbable {58193}; // "func_weapon_grabbable"
constexpr game::StrImm gib {54301}; // "gib"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm other {55226}; // "other"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm stand {62042}; // "stand"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm trailer_an_oblivious_s_s_beheading {62033}; // "trailer: an oblivious %s's beheading cut: %g damage made ..."
constexpr game::StrImm trailer_reset_g_the_grunt_at {62039}; // "trailer: reset %g: the grunt at %v, the axe on its pedest..."
constexpr game::StrImm trailer_reset_removed_s_at_v {62038}; // "trailer: reset: removed %s at %v\n"
constexpr game::StrImm trailer_t_2f_grunt_health_g {62043}; // "trailer: t %.2f grunt health %g enemy %s frame %g think %..."
constexpr game::StrImm trailer_t_2f_yaw_0f_at {62044}; // "trailer: t %.2f yaw %.0f at %s | %s | player %s dist %.0f\n"
constexpr game::StrImm trailer_the_scene_grunt_s_at {62036}; // "trailer: the scene: grunt %s at %v, axe spawner %s at %v\n"
constexpr game::StrImm vr_recording_clean_map {61164}; // "vr_recording_clean_map"
constexpr game::StrImm vr_trailer_reset {53369}; // "vr_trailer_reset"
constexpr game::StrImm vr_trailer_reset_not_in_the {62037}; // "vr_trailer_reset: not in the trailer scene (map vrtrailer)\n"
constexpr game::StrImm vrtrailer {62034}; // "vrtrailer"
constexpr game::StrImm vrtrailer2 {62035}; // "vrtrailer2"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_trailer.qc:35
float VR_Trailer_Take (Ent targ, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Trailer_Take);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(!targ.vr_oblivious || !(attacker.flags & FL_CLIENT) || vr_decap_ent != targ || vr_decap_time != time ||
	t0 = !E (targ)->vr_oblivious || !(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	t0 = t0 || (G->vr_decap_ent != targ);
	t0 = t0 || (G->vr_decap_time != G->time);
	// vr_decap_limb >= 0 || (vr_decap_how != QVR_DECAP_SWING && vr_decap_how != QVR_DECAP_SAW) || take >= targ.health)
	t1 = G->vr_decap_limb >= 0.0f;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (G->vr_decap_how != qk::QVR_DECAP_SWING) && (G->vr_decap_how != G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	if ((t0 || t1) || take >= E (targ)->health)
	{
		// return take;
		return take;
	}
	// dprint(sprintf("trailer: an oblivious %s's beheading cut: %g damage made %g\n", targ.classname, take, ceil(targ.health)));
	bi::dprint (
	    bi::sprintf (qstr::trailer_an_oblivious_s_s_beheading, E (targ)->classname.bits (), take, qbi::ceil (E (targ)->health)));
	// return ceil(targ.health);
	return qbi::ceil (E (targ)->health);
}

// vr_trailer.qc:48
void VR_Trailer_StripParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Trailer_StripParms);
	// if(mapname != "vrtrailer" && mapname != "vrtrailer2") // (vrtrailer2: the shorter variant, vrtrailer_gen.py)
	if (QCPP_SNE (G->mapname, qstr::vrtrailer) && QCPP_SNE (G->mapname, qstr::vrtrailer2))
	{
		// return;
		return;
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
}

/*QUAKED info_vr_trailer (0 .8 .8) (-16 -16 -24) (16 16 32) NO_RECORDING
The trailer scene (Quake VR; maps/vrtrailer, QC vr_trailer.qc): its origin and angle are where vr_trailer_reset puts
the player. It finds the map's oblivious monster ("vr_oblivious" "1") and its AS_PLACED func_weapon_grabbable, and
puts them back as they were for each retake. Recording mode on (no map tips, no wrist messages) unless NO_RECORDING.
*/
// vr_trailer.qc:72
void info_vr_trailer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_vr_trailer);
	int ternary;
	// vr_trailer = self;
	G->vr_trailer = self;
	// vr_trailer_ready = FALSE;
	G->vr_trailer_ready = 0.0f;
	// cvar_set("vr_recording_clean_map", (self.spawnflags & VR_TRAILER_NO_RECORDING) ? "0" : "1");
	if ((float)((int)self->spawnflags & (int)qk::VR_TRAILER_NO_RECORDING) != 0.0f)
	{
		ternary = qstr::n0.id ();
	}
	else
	{
		ternary = qstr::n1.id ();
	}
	bi::cvar_set (qstr::vr_recording_clean_map, Str (ternary));
	// };
}

// vr_trailer.qc:79
void VR_Trailer_Setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Trailer_Setup);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	int e;
	bool t0;
	// vr_trailer_ready = TRUE;
	G->vr_trailer_ready = 1.0f;
	// vr_trailer_grunt = world;
	G->vr_trailer_grunt = G->world;
	// vr_trailer_axe = world;
	G->vr_trailer_axe = G->world;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e != world)
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// if(vr_trailer_grunt == world && (e.flags & FL_MONSTER) && e.vr_oblivious)
		t0 = G->vr_trailer_grunt == G->world && (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		t1 = E (e)->vr_oblivious;
		if (t0 && t1)
		{
			// vr_trailer_grunt = e;
			G->vr_trailer_grunt = Ent (e);
		}
		// if(vr_trailer_axe == world && e.classname == "func_weapon_grabbable" && (e.spawnflags & WEAPON_GRABBABLE_AS_PLACED))
		t0 = G->vr_trailer_axe == G->world;
		if (t0)
		{
			t1 = QCPP_SEQ (E (e)->classname, qstr::func_weapon_grabbable);
		}
		t0 = t0 && t1;
		if (t0)
		{
			t1 = (float)((int)E (e)->spawnflags & (int)qk::WEAPON_GRABBABLE_AS_PLACED);
		}
		if (t0 && t1)
		{
			// vr_trailer_axe = e;
			G->vr_trailer_axe = Ent (e);
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(vr_trailer_grunt != world)
	if (G->vr_trailer_grunt != G->world)
	{
		// VR_AgArmor_Give(vr_trailer_grunt, 0, 0); // (bare-headed: the skill's armour roll gave him a helmet, which stops the beheading)
		qc::VR_AgArmor_Give (G->vr_trailer_grunt, 0.0f, 0.0f);
		// vr_trailer_grunt_org = vr_trailer_grunt.origin;
		G->vr_trailer_grunt_org = E (G->vr_trailer_grunt)->origin;
		// vr_trailer_grunt_ang = vr_trailer_grunt.angles;
		G->vr_trailer_grunt_ang = E (G->vr_trailer_grunt)->angles;
		// vr_trailer_grunt_class = vr_trailer_grunt.classname;
		G->vr_trailer_grunt_class = E (G->vr_trailer_grunt)->classname;
	}
	// vr_trailer_grunt_org, vr_trailer_axe.classname, vr_trailer_axe.origin));
	bi::dprint (bi::sprintf (qstr::trailer_the_scene_grunt_s_at,
	                         E (G->vr_trailer_grunt)->classname.bits (),
	                         G->vr_trailer_grunt_org,
	                         E (G->vr_trailer_axe)->classname.bits (),
	                         E (G->vr_trailer_axe)->origin));
	// };
}

// vr_trailer.qc:109
void VR_Trailer_TakeWeapon (Ent p, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Trailer_TakeWeapon);
	float t0, t4;
	int m;
	// if(VRGetEntWeapon(p, cVR_MainHand) == xWid) { VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0); }
	t0 = E (p)->weapon;
	if ((t0 + (E (p)->weapon2 * 0.0f)) == xWid)
	{
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	}
	// if(VRGetEntWeapon(p, cVR_OffHand) == xWid) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
	t4 = E (p)->weapon2;
	if (((E (p)->weapon * 0.0f) + t4) == xWid)
	{
		qc::VRGiveEntWeapon (p, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	// string m = WeaponIdToModel(WID_FIST, 0);
	m = qc::WeaponIdToModel (0.0f, 0.0f).id ();
	// if(p.holsterweapon0 == xWid) { p.holsterweapon0 = WID_FIST; p.holsterweaponflags0 = 0; p.holsterweaponmodel0 = m; p.holsterweaponinst0 = WeaponInst_Carried(WID_
	if (E (p)->holsterweapon0 == xWid)
	{
		p.set (&qfields::holsterweapon0, 0.0f);
		p.set (&qfields::holsterweaponflags0, 0.0f);
		p.set (&qfields::holsterweaponmodel0, game::Str (m));
		p.set (&qfields::holsterweaponinst0, qc::WeaponInst_Carried (0.0f, 0.0f, 0.0f));
	}
	// if(p.holsterweapon1 == xWid) { p.holsterweapon1 = WID_FIST; p.holsterweaponflags1 = 0; p.holsterweaponmodel1 = m; p.holsterweaponinst1 = WeaponInst_Carried(WID_
	if (E (p)->holsterweapon1 == xWid)
	{
		p.set (&qfields::holsterweapon1, 0.0f);
		p.set (&qfields::holsterweaponflags1, 0.0f);
		p.set (&qfields::holsterweaponmodel1, game::Str (m));
		p.set (&qfields::holsterweaponinst1, qc::WeaponInst_Carried (0.0f, 0.0f, 0.0f));
	}
	// if(p.holsterweapon2 == xWid) { p.holsterweapon2 = WID_FIST; p.holsterweaponflags2 = 0; p.holsterweaponmodel2 = m; p.holsterweaponinst2 = WeaponInst_Carried(WID_
	if (E (p)->holsterweapon2 == xWid)
	{
		p.set (&qfields::holsterweapon2, 0.0f);
		p.set (&qfields::holsterweaponflags2, 0.0f);
		p.set (&qfields::holsterweaponmodel2, game::Str (m));
		p.set (&qfields::holsterweaponinst2, qc::WeaponInst_Carried (0.0f, 0.0f, 0.0f));
	}
	// if(p.holsterweapon3 == xWid) { p.holsterweapon3 = WID_FIST; p.holsterweaponflags3 = 0; p.holsterweaponmodel3 = m; p.holsterweaponinst3 = WeaponInst_Carried(WID_
	if (E (p)->holsterweapon3 == xWid)
	{
		p.set (&qfields::holsterweapon3, 0.0f);
		p.set (&qfields::holsterweaponflags3, 0.0f);
		p.set (&qfields::holsterweaponmodel3, game::Str (m));
		p.set (&qfields::holsterweaponinst3, qc::WeaponInst_Carried (0.0f, 0.0f, 0.0f));
	}
	// if(p.holsterweapon4 == xWid) { p.holsterweapon4 = WID_FIST; p.holsterweaponflags4 = 0; p.holsterweaponmodel4 = m; p.holsterweaponinst4 = WeaponInst_Carried(WID_
	if (E (p)->holsterweapon4 == xWid)
	{
		p.set (&qfields::holsterweapon4, 0.0f);
		p.set (&qfields::holsterweaponflags4, 0.0f);
		p.set (&qfields::holsterweaponmodel4, game::Str (m));
		p.set (&qfields::holsterweaponinst4, qc::WeaponInst_Carried (0.0f, 0.0f, 0.0f));
	}
	// if(p.holsterweapon5 == xWid) { p.holsterweapon5 = WID_FIST; p.holsterweaponflags5 = 0; p.holsterweaponmodel5 = m; p.holsterweaponinst5 = WeaponInst_Carried(WID_
	if (E (p)->holsterweapon5 == xWid)
	{
		p.set (&qfields::holsterweapon5, 0.0f);
		p.set (&qfields::holsterweaponflags5, 0.0f);
		p.set (&qfields::holsterweaponmodel5, game::Str (m));
		p.set (&qfields::holsterweaponinst5, qc::WeaponInst_Carried (0.0f, 0.0f, 0.0f));
	}
	// VR_WeaponUtil_EntDelWeapon(p, xWid);
	qc::VR_WeaponUtil_EntDelWeapon (p, xWid);
	// };
}

// vr_trailer.qc:124
void VR_Trailer_Reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Trailer_Reset);
	float t2 = F (77508); // (read before written on a path: the VM's slot)
	float t4 = F (86282); // (read before written on a path: the VM's slot)
	float removed, t0, t1;
	int t3 = I (86281); // (read before written on a path: the VM's slot)
	int e, nx, oself, g_, p, nt;
	// if(vr_trailer == world)
	if (G->vr_trailer == G->world)
	{
		// bprint("vr_trailer_reset: not in the trailer scene (map vrtrailer)\n");
		bi::bprint (qstr::vr_trailer_reset_not_in_the);
		// return;
		return;
	}
	// if(!vr_trailer_ready)
	if (!QI (G->vr_trailer_ready))
	{
		// VR_Trailer_Setup();
		qc::VR_Trailer_Setup ();
	}
	// float removed = 0;
	removed = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e != world)
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// entity nx = nextent(e);
		nx = bi::nextent (Ent (e)).ofs ();
		// if(!(e.flags & FL_CLIENT) && e != vr_trailer && e != vr_trailer_axe &&
		t0 = (!(float)((int)E (e)->flags & (int)qk::FL_CLIENT)) && (e != G->vr_trailer.ofs ());
		t1 = e != G->vr_trailer_axe.ofs ();
		t0 = t0 && t1;
		if (QI (t0))
		{
			// (e == vr_trailer_grunt || (vr_trailer_grunt_class != "" && e.classname == vr_trailer_grunt_class) ||
			t1 = e == G->vr_trailer_grunt.ofs ();
			if (!QI (t1))
			{
				t2 = QCPP_SNE (G->vr_trailer_grunt_class, qstr::empty);
				if (QI (t2))
				{
					t3 = QI (QCPP_SEQ (E (e)->classname, G->vr_trailer_grunt_class));
				}
				t2 = t2 && QF (t3);
			}
			t1 = t1 || t2;
			if (!QI (t1))
			{
				// ((e.classname == "gib" || (e.flags & FL_ITEM) ||
				t2 = QCPP_SEQ (E (e)->classname, qstr::gib);
				if (!QI (t2))
				{
					t3 = QI ((float)((int)E (e)->flags & (int)qk::FL_ITEM));
				}
				t2 = t2 || QF (t3);
				if (!QI (t2))
				{
					// (e.classname == "thrown_weapon" && e.weapon != vr_trailer_axe.weapon)) &&
					t3 = QI (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon));
					if (t3)
					{
						t4 = E (e)->weapon != E (G->vr_trailer_axe)->weapon;
					}
					t3 = QI (QF (t3) && t4);
				}
				t2 = t2 || QF (t3);
				if (QI (t2))
				{
					// vlen(e.origin - vr_trailer_grunt_org) < VR_TRAILER_CLEAN_RADIUS)))
					t3 = QI (qbi::vlen (E (e)->origin - G->vr_trailer_grunt_org) < qk::VR_TRAILER_CLEAN_RADIUS);
				}
				t2 = t2 && QF (t3);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// dprint(sprintf("trailer: reset: removed %s at %v\n", e.classname, e.origin));
			bi::dprint (bi::sprintf (qstr::trailer_reset_removed_s_at_v, E (e)->classname.bits (), E (e)->origin));
			// remove(e);
			bi::remove (Ent (e));
			// removed = removed + 1;
			removed = removed + 1.0f;
		}
		// e = nx;
		e = nx;
	}
	// }
	// if(vr_trailer_grunt_class == "monster_army")
	if (QCPP_SEQ (G->vr_trailer_grunt_class, qstr::monster_army))
	{
		// entity oself = self;
		oself = G->self.ofs ();
		// entity g = spawn();
		g_ = bi::spawn ().ofs ();
		// g.classname = vr_trailer_grunt_class;
		Ent (g_).set (&qfields::classname, G->vr_trailer_grunt_class);
		// g.vr_oblivious = 1;
		Ent (g_).set (&qfields::vr_oblivious, 1.0f);
		// g.angles = vr_trailer_grunt_ang;
		Ent (g_).set (&qfields::angles, G->vr_trailer_grunt_ang);
		// setorigin(g, vr_trailer_grunt_org);
		bi::setorigin (Ent (g_), G->vr_trailer_grunt_org);
		// self = g;
		G->self = Ent (g_);
		// monster_army(); // (the scene's one kind: a grunt)
		qc::monster_army ();
		// self = oself;
		G->self = Ent (oself);
		// vr_trailer_grunt = g;
		G->vr_trailer_grunt = Ent (g_);
		// VR_AgArmor_Give(g, 0, 0); // (bare-headed, as VR_Trailer_Setup leaves him)
		qc::VR_AgArmor_Give (Ent (g_), 0.0f, 0.0f);
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(vr_trailer_axe != world)
	if (G->vr_trailer_axe != G->world)
	{
		// while(p != world)
		for (;;)
		{
			frame.loop ();
			if (!(p != G->world.ofs ()))
				break;
			// VR_Trailer_TakeWeapon(p, vr_trailer_axe.weapon);
			qc::VR_Trailer_TakeWeapon (Ent (p), E (G->vr_trailer_axe)->weapon);
			// p = VR_NextPlayer(p);
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		// }
		// e = find(world, classname, "thrown_weapon");
		e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		// while(e != world)
		for (;;)
		{
			frame.loop ();
			if (!(e != G->world.ofs ()))
				break;
			// entity nt = find(e, classname, "thrown_weapon");
			nt = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
			// if(e.weapon == vr_trailer_axe.weapon)
			if (E (e)->weapon == E (G->vr_trailer_axe)->weapon)
			{
				// remove(e);
				bi::remove (Ent (e));
				// removed = removed + 1;
				removed = removed + 1.0f;
			}
			// e = nt;
			e = nt;
		}
		// }
		// VR_WeaponGrabbable_Make(vr_trailer_axe);
		qc::VR_WeaponGrabbable_Make (G->vr_trailer_axe);
	}
	// p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p != world)
	for (;;)
	{
		frame.loop ();
		if (!(p != G->world.ofs ()))
			break;
		// setorigin(p, vr_trailer.origin);
		bi::setorigin (Ent (p), E (G->vr_trailer)->origin);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// p.angles = vr_trailer.angles;
		Ent (p).set (&qfields::angles, E (G->vr_trailer)->angles);
		// p.v_angle = vr_trailer.angles;
		Ent (p).set (&qfields::v_angle, E (G->vr_trailer)->angles);
		// p.fixangle = TRUE;
		Ent (p).set (&qfields::fixangle, 1.0f);
		// p.flags = p.flags - (p.flags & FL_ONGROUND);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND);
		t1 = QF (QCPP_ADDRESS (p, fld::flags, 363160));
		QCPP_STOREP (QI (t1), QI (t0));
		// if(p.health > 0 && p.health < 100) { p.health = 100; }
		t0 = E (p)->health > 0.0f;
		if (QI (t0))
		{
			t1 = E (p)->health < 100.0f;
		}
		if (t0 && t1)
		{
			Ent (p).set (&qfields::health, 100.0f);
		}
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// vr_trailer_resets = vr_trailer_resets + 1;
	G->vr_trailer_resets = G->vr_trailer_resets + 1.0f;
	// vr_trailer_resets, vr_trailer_grunt_org, removed));
	bi::bprint (bi::sprintf (qstr::trailer_reset_g_the_grunt_at, G->vr_trailer_resets, G->vr_trailer_grunt_org, removed));
	// };
}

// vr_trailer.qc:209
void VR_Trailer_Log ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Trailer_Log);
	float t1 = F (77506); // (read before written on a path: the VM's slot)
	float t0;
	int g_, a, p, axe, ternary, doing;
	// entity g = vr_trailer_grunt;
	g_ = G->vr_trailer_grunt.ofs ();
	// entity a = find(world, classname, "thrown_weapon");
	a = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(a != world && a.weapon != vr_trailer_axe.weapon)
	for (;;)
	{
		frame.loop ();
		t0 = a != G->world.ofs ();
		if (QI (t0))
		{
			t1 = E (a)->weapon != E (G->vr_trailer_axe)->weapon;
		}
		if (!(t0 && t1))
			break;
		// a = find(a, classname, "thrown_weapon");
		a = bi::find (Ent (a), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// string axe = (a != world) ? sprintf("axe %s", vtos(a.origin)) : sprintf("axe in hand %g/%g", p.weapon, p.weapon2);
	if (a != G->world.ofs ())
	{
		bi::vtos (E (a)->origin);
		t0 = bi::sprintf (qstr::axe_s, F (OFS_RETURN)).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = bi::sprintf (qstr::axe_in_hand_g_g, E (p)->weapon, E (p)->weapon2).id ();
	}
	axe = ternary;
	// string doing = "other";
	doing = qstr::other.id ();
	// if(g.think == army_stand1 || g.think == army_stand2 || g.think == army_stand3 || g.think == army_stand4 ||
	t0 = E (g_)->think == G->army_stand1;
	if (!QI (t0))
	{
		t1 = E (g_)->think == G->army_stand2;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (g_)->think == G->army_stand3;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (g_)->think == G->army_stand4;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// g.think == army_stand5 || g.think == army_stand6 || g.think == army_stand7 || g.think == army_stand8)
		t1 = E (g_)->think == G->army_stand5;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (g_)->think == G->army_stand6;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (g_)->think == G->army_stand7;
	}
	if ((t0 || t1) || E (g_)->think == G->army_stand8)
	{
		// doing = "stand";
		doing = qstr::stand.id ();
	}
	// time, g.health, g.enemy.classname, g.frame, doing, g.stl_state, g.vr_oblivious));
	bi::bprint (bi::sprintf (qstr::trailer_t_2f_grunt_health_g,
	                         G->time,
	                         E (g_)->health,
	                         E (E (g_)->enemy)->classname.bits (),
	                         E (g_)->frame,
	                         doing,
	                         E (g_)->stl_state,
	                         E (g_)->vr_oblivious));
	// bprint(sprintf("trailer: t %.2f yaw %.0f at %s | %s | player %s dist %.0f\n", time, g.angles_y, vtos(g.origin), axe,
	// vtos(p.origin), vlen(p.origin - g.origin)));
	t0 = bi::vtos (E (g_)->origin).bits ();
	t1 = bi::vtos (E (p)->origin).bits ();
	bi::bprint (bi::sprintf (qstr::trailer_t_2f_yaw_0f_at,
	                         G->time,
	                         E (g_)->angles.y,
	                         t0,
	                         axe,
	                         t1,
	                         qbi::vlen (E (p)->origin - E (g_)->origin)));
	// };
}

// vr_trailer.qc:233
void VR_Trailer_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Trailer_Frame);
	float t0;
	// if(vr_trailer == world)
	if (G->vr_trailer == G->world)
	{
		// if(cvar_hget(cvarh_vr_trailer_reset))
		t0 = qbi::cvar_hget (G->cvarh_vr_trailer_reset) != 0.0f;
		if (QI (t0))
		{
			// cvar_set("vr_trailer_reset", "0");
			bi::cvar_set (qstr::vr_trailer_reset, qstr::n0);
			// bprint("vr_trailer_reset: not in the trailer scene (map vrtrailer)\n");
			bi::bprint (qstr::vr_trailer_reset_not_in_the);
		}
		// return;
		return;
	}
	// if(!vr_trailer_ready && time > 1)
	if ((!G->vr_trailer_ready) && (G->time > 1.0f))
	{
		// VR_Trailer_Setup(); // (the grunt on the floor by now: walkmonster_start's drop)
		qc::VR_Trailer_Setup ();
	}
	// if(cvar_hget(cvarh_vr_trailer_reset))
	t0 = qbi::cvar_hget (G->cvarh_vr_trailer_reset) != 0.0f;
	if (QI (t0))
	{
		// cvar_set("vr_trailer_reset", "0");
		bi::cvar_set (qstr::vr_trailer_reset, qstr::n0);
		// VR_Trailer_Reset();
		qc::VR_Trailer_Reset ();
	}
	// if(cvar_hget(cvarh_vr_trailer_log) && time >= vr_trailer_next_log && vr_trailer_ready)
	t0 = qbi::cvar_hget (G->cvarh_vr_trailer_log);
	if ((t0 && (G->time >= G->vr_trailer_next_log)) && G->vr_trailer_ready)
	{
		// vr_trailer_next_log = time + 0.25;
		G->vr_trailer_next_log = G->time + 0.25f;
		// VR_Trailer_Log();
		qc::VR_Trailer_Log ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Trailer_Take ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Trailer_Take (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Trailer_StripParms ()
{
	float* const qg = qcvm->globals;
	qc::VR_Trailer_StripParms ();
	QCPP_DONEG ();
}
void info_vr_trailer ()
{
	float* const qg = qcvm->globals;
	qc::info_vr_trailer (game::self ());
	QCPP_DONEG ();
}
void VR_Trailer_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_Trailer_Setup ();
	QCPP_DONEG ();
}
void VR_Trailer_TakeWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VR_Trailer_TakeWeapon (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Trailer_Reset ()
{
	float* const qg = qcvm->globals;
	qc::VR_Trailer_Reset ();
	QCPP_DONEG ();
}
void VR_Trailer_Log ()
{
	float* const qg = qcvm->globals;
	qc::VR_Trailer_Log ();
	QCPP_DONEG ();
}
void VR_Trailer_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Trailer_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
