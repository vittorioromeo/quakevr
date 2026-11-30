// ad_breakable.cpp -- the game code of QuakeC's ad/ad_breakable.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ltime = 7;
constexpr int wait = 511;
constexpr int touch = 42;
constexpr int solid = 9;
constexpr int avelocity = 22;
constexpr int count = 527;
constexpr int lip = 528;
constexpr int waitmin = 537;
constexpr int use = 43;
constexpr int takedamage = 59;
constexpr int model = 29;
constexpr int modelindex = 0;
constexpr int movetype = 8;
constexpr int oldorigin = 13;
constexpr int targetname = 91;
constexpr int ad_movetarget = 3064;
constexpr int ad_nospawndamage = 3477;
constexpr int skin = 31;
constexpr int frame = 30;
constexpr int classname = 28;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int owner = 95;
constexpr int angles_y = 20;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int ad_pain_finished = 3035;
constexpr int pos1 = 530;
constexpr int gravity = 2784;
constexpr int ad_brksound = 3346;
constexpr int ad_brkimpsound = 3347;
constexpr int ad_brkobjects = 3349;
constexpr int noise = 101;
constexpr int ad_brkvelbase = 3356;
constexpr int ad_brkveladd = 3359;
constexpr int ad_brkimpqty = 3348;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int noise3 = 104;
constexpr int noise4 = 514;
constexpr int ad_brkobjqty = 3355;
constexpr int ad_brkobj1 = 3350;
constexpr int ad_brkobj2 = 3351;
constexpr int ad_brkobj3 = 3352;
constexpr int ad_brkobj4 = 3353;
constexpr int ad_waitmin2 = 3087;
constexpr int cnt = 519;
constexpr int height = 536;
constexpr int spawnflags = 89;
constexpr int health = 48;
constexpr int dmg = 518;
constexpr int ad_brkavel = 3362;
constexpr int ad_brkfade = 3363;
constexpr int movedir_y = 97;
constexpr int angles = 19;
constexpr int mangle = 497;
constexpr int delay = 512;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_trigger_field = 3060;
constexpr int ad_attachment = 3257;
constexpr int origin = 10;
constexpr int ad_bleedcolour = 3243;
constexpr int style = 461;
constexpr int ad_bsporigin = 3191;
constexpr int ad_brkvol_x = 3364;
constexpr int ad_brkvol_y = 3365;
constexpr int ad_brkvol_z = 3366;
constexpr int ad_brkmdltype = 3354;
constexpr int ad_exactskin = 3383;
constexpr int ad_attack_finished = 3034;
constexpr int state = 529;
constexpr int mdl = 496;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate = 3338;
constexpr int ad_activate = 3200;
constexpr int enemy = 75;
constexpr int ad_wakeuptrigger = 3478;
constexpr int pos2 = 533;
constexpr int ad_brkpuff = 3368;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bbmins_y = 3204;
constexpr int ad_bbmaxs_y = 3207;
constexpr int ad_bbmaxs_z = 3208;
} // namespace fld
namespace qb
{
constexpr int particle = 42;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int vectoangles = 44;
constexpr int pointcontents = 36;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int makevectors = 2;
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_breakable.qc:376
void ad_breakable_remove ()
{
	QCPP_ENTERF(9966, 9);
	// self.think = ad_model_fade;
	QSETI(G->self, fld::think, 455084, G->ad_model_fade);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 455087, G->time + 0.100000001f);
	// self.ltime = self.nextthink;
	QSETF(G->self, fld::ltime, 455090, E(G->self)->nextthink);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:384
void ad_breakable_checkfloor ()
{
	QCPP_ENTERF(9967, 3);
	// if (self.ad_pain_finished > time) {
	if (E(G->self)->ad_pain_finished > G->time)
	{
		// ad_ent_floorcheck(self, ad_FLOOR_TRACE_BREAK);
		qc::ad_ent_floorcheck(G->self, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// self.think = ad_breakable_checkfloor;
		QSETI(G->self, fld::think, 455099, G->ad_breakable_checkfloor);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 455102, G->time + 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_breakable_remove();
	qc::ad_breakable_remove();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:400
void ad_breakable_particle ()
{
	QCPP_ENTERF(9968, 3);
	float t0;
	// if (self.wait) {
	if (E(G->self)->wait != 0.0f)
	{
		// if (self.ad_pain_finished > time + 0.1) {
		if (E(G->self)->ad_pain_finished > (G->time + 0.100000001f))
		{
			// self.think = ad_breakable_checkfloor;
			QSETI(G->self, fld::think, 455114, G->ad_breakable_checkfloor);
			// else self.think = ad_breakable_remove;
		}
		else
		{
			QSETI(G->self, fld::think, 455117, G->ad_breakable_remove);
			// self.nextthink = time + 0.1;
		}
		QSETF(G->self, fld::nextthink, 455120, G->time + 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.5) self.nextthink = time + 0.01;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETF(G->self, fld::nextthink, 455127, G->time + 0.00999999978f);
		// else self.nextthink = time + 0.02;
	}
	else
	{
		QSETF(G->self, fld::nextthink, 455131, G->time + 0.0199999996f);
		// particle (self.origin, self.oldorigin, rint(self.pos1_x + random()*self.pos1_y), self.pos1_z);
	}
	t0 = E(G->self)->pos1.x;
	F(OFS_RETURN) = qbi::random();
	F(OFS_RETURN) = qbi::rint(t0 + (F(OFS_RETURN) * E(G->self)->pos1.y));
	QBUILTIN(qb::particle, E(G->self)->origin, E(G->self)->oldorigin, F(OFS_RETURN), E(G->self)->pos1.z);
	// if (self.ad_pain_finished < time) self.think = ad_breakable_remove;
	if (E(G->self)->ad_pain_finished < G->time)
	{
		QSETI(G->self, fld::think, 455147, G->ad_breakable_remove);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:422
void ad_breakable_touch ()
{
	QCPP_ENTERF(9969, 3);
	float t0, t1;
	// if (self.ad_touchedvoid) { ad_entity_remove(self,0.1); return; }
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_remove(G->self, 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t0 = qc::ad_check_skycontent(E(G->self)->origin) != 0.0f;
	if (QI(t0))
	{
		qc::ad_entity_remove(G->self, 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classtype == ad_CT_FUNCBREAKOBJ) return; // Ignore other breakables
	if (E(G->other)->ad_classtype == G->ad_CT_FUNCBREAKOBJ)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return;  // Ignore trigger fields
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.wait = ad_TRUE; // No more particles
	QSETF(G->self, fld::wait, 455173, G->TRUE_);
	// if (self.count < 1) {
	if (E(G->self)->count < 1.0f)
	{
		// self.touch = ad_SUB_Null;    // no more touching
		QSETI(G->self, fld::touch, 455178, G->ad_SUB_Null);
		// self.solid = ad_SOLID_NOT;    // Turn off world interaction
		QSETF(G->self, fld::solid, 455180, 0.0f);
		// self.avelocity = '0 0 0';   // Stop any velocity rotation
		QSETV3(G->self, fld::avelocity, 455182, glm::vec3(0.0f, 0.0f, 0.0f));
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.owner.spawnflags & ad_BREAK_DAMAGE) {
	if ((float)((int)E(E(G->self)->owner)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (other.takedamage) {
		if (E(G->other)->takedamage != 0.0f)
		{
			// if ( other.flags & ad_FL_MONSTER && self.owner.spawnflags & ad_BREAK_NOMONSTER ) {}
			t0 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = (float)((int)E(E(G->self)->owner)->spawnflags & (int)G->FL_MONSTER_);
			}
			if (t0 && t1)
			{
				// else ad_T_Damage(other, self, self, self.owner.dmg, ad_DAMARMOR);
			}
			else
			{
				qc::ad_T_Damage(G->other, G->self, G->self, E(E(G->self)->owner)->dmg, G->TRUE_);
				// self.count = self.count - 1;
			}
		}
	}
	QSETF(G->self, fld::count, 455212, E(G->self)->count - 1.0f);
	// if (!(self.owner.spawnflags & ad_BREAK_NOSOUND)) {
	if (!QI((float)((int)E(E(G->self)->owner)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
	{
		// self.lip = random()*self.owner.ad_brkimpqty;
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 455222, F(OFS_RETURN) * E(E(G->self)->owner)->ad_brkimpqty);
		// if (self.lip < 1) sound(self, ad_CHAN_VOICE, self.owner.noise1, 1, ad_ATTN_BREAK);
		if (E(G->self)->lip < 1.0f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->owner)->noise1)), 1.0f, G->VR_ATT_DAGGER_);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.lip < 2) sound(self, ad_CHAN_VOICE, self.owner.noise2, 1, ad_ATTN_BREAK);
		if (E(G->self)->lip < 2.0f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->owner)->noise2)), 1.0f, G->VR_ATT_DAGGER_);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.lip < 3) sound(self, ad_CHAN_VOICE, self.owner.noise3, 1, ad_ATTN_BREAK);
		if (E(G->self)->lip < 3.0f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->owner)->noise3)), 1.0f, G->VR_ATT_DAGGER_);
			// };
			QCPP_LEAVE(); return;
		}
		// else sound(self, ad_CHAN_VOICE, self.owner.noise4, 1, ad_ATTN_BREAK);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->owner)->noise4)), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:467
void ad_funcbreakable_delayexplode ()
{
	QCPP_ENTERF(9970, 6);
	// ad_T_RadiusDamage (self.ad_attachment, self.ad_attachment, self.dmg, self.ad_attachment, ad_DAMAGEALL);
	F(OFS_PARM0) = QF(E(G->self)->ad_attachment);
	F(OFS_PARM1) = QF(E(G->self)->ad_attachment);
	F(OFS_PARM2) = E(G->self)->dmg;
	F(OFS_PARM3) = QF(E(G->self)->ad_attachment);
	F(OFS_PARM4) = G->FL_CLIENT_;
	QCPP_CALL(455270, 5, qct::ad_T_RadiusDamage);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:475
void ad_funcbreakable_use ()
{
	QCPP_ENTERF(9971, 3);
	float ad_content_loop, ad_content_flag, ad_bbox_over, t0;
	int t4 = I(86474); // (read before written on a path: the VM's slot)
	glm::vec3 ad_rorg = QV(77120); // (read before written on a path: the VM's slot)
	glm::vec3 ad_dirvec, ad_gvel, ad_dirorg, v0;
	// if (self.waitmin == ad_TRUE) return; // Trigger once block
	if (E(G->self)->waitmin == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_waitmin2 > time) return; // Spawn damage block
	if (E(G->self)->ad_waitmin2 > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.spawnflags & ad_BREAK_SILENT))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_)))
	{
		// sound (self.ad_attachment, ad_CHAN_BODY, self.noise, 1, ad_ATTN_NORM);
		qc::sound(QI(QF(E(G->self)->ad_attachment)), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// if (self.ad_classtype == ad_CT_FUNCBREAK) {
	if (E(G->self)->ad_classtype == G->ad_CT_FUNCBREAK)
	{
		// self.waitmin = ad_TRUE;   // Only fire breakable ONCE
		QSETF(G->self, fld::waitmin, 455292, G->TRUE_);
		// self.use = ad_SUB_Null;   // No more triggers
		QSETI(G->self, fld::use, 455294, G->ad_SUB_Null);
		// self.takedamage = ad_DAMAGE_NO; // No more pain/damage
		QSETF(G->self, fld::takedamage, 455296, 0.0f);
		// self.model = "";    // hide model
		QSETI(G->self, fld::model, 455298, QSTR(53425, ""));
		// self.modelindex = 0;   // Make sure no model
		QSETF(G->self, fld::modelindex, 455300, 0.0f);
		// self.solid = ad_SOLID_NOT;   // no world interaction
		QSETF(G->self, fld::solid, 455302, 0.0f);
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 455304, 0.0f);
		// self.oldorigin = self.ad_attachment.origin - (self.size*0.5);
		v0 = E(E(G->self)->ad_attachment)->origin - (E(G->self)->size * 0.5f);
		QSETV3(G->self, fld::oldorigin, 455311, v0);
		// else if (self.ad_classtype == ad_CT_FUNCBREAKMDL) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_FUNCBREAKMDL)
	{
		// if (self.ad_brkpuff) {
		if (E(G->self)->ad_brkpuff != 0.0f)
		{
			// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.origin, "");
			qc::ad_SpawnExplosion(G->IID_EARTHQUAKE_, E(G->self)->origin, QSTR(53425, ""));
			// if (random() > 0.5) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
			t0 = qbi::random() > 0.5f;
			if (QI(t0))
			{
				qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 250.0f);
			}
			// self.ad_movetarget = find(world, targetname, self.target);
		}
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::ad_movetarget, 455336, I(OFS_RETURN));
		// if (self.ad_movetarget.flags & ad_FL_MONSTER) {
		if ((float)((int)E(E(G->self)->ad_movetarget)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (self.ad_jumpsquash) {
			if (E(G->self)->ad_jumpsquash != 0.0f)
			{
				// self.ad_movetarget.ad_nospawndamage = ad_FALSE;
				t4 = QCPP_ADDRESS(E(G->self)->ad_movetarget, fld::ad_nospawndamage, 455347);
				QCPP_STOREP(t4, I(616));
				// else {
				// ad_bbox_over = ad_FALSE;
			}
			else
			{
				ad_bbox_over = G->cVR_OffHand;
				// if (self.ad_movetarget.ad_bbmins_x < self.ad_bbmins_x) ad_bbox_over = ad_TRUE;
				t4 = QI(E(G->self)->ad_bbmins.x);
				if (E(E(G->self)->ad_movetarget)->ad_bbmins.x < QF(t4))
				{
					ad_bbox_over = G->TRUE_;
					// else if (self.ad_movetarget.ad_bbmins_y < self.ad_bbmins_y) ad_bbox_over = ad_TRUE;
				}
				else
				{
					t4 = QI(E(G->self)->ad_bbmins.y);
					if (E(E(G->self)->ad_movetarget)->ad_bbmins.y < QF(t4))
					{
						ad_bbox_over = G->TRUE_;
						// else if (self.ad_movetarget.ad_bbmaxs_x > self.ad_bbmaxs_x) ad_bbox_over = ad_TRUE;
					}
					else
					{
						t4 = QI(E(G->self)->ad_bbmaxs.x);
						if (E(E(G->self)->ad_movetarget)->ad_bbmaxs.x > QF(t4))
						{
							ad_bbox_over = G->TRUE_;
							// else if (self.ad_movetarget.ad_bbmaxs_y > self.ad_bbmaxs_y) ad_bbox_over = ad_TRUE;
						}
						else
						{
							t4 = QI(E(G->self)->ad_bbmaxs.y);
							if (E(E(G->self)->ad_movetarget)->ad_bbmaxs.y > QF(t4))
							{
								ad_bbox_over = G->TRUE_;
							}
							// if (ad_bbox_over == ad_FALSE) self.ad_movetarget.ad_nospawndamage = ad_TRUE;
						}
					}
				}
				if (ad_bbox_over == G->cVR_OffHand)
				{
					t4 = QCPP_ADDRESS(E(G->self)->ad_movetarget, fld::ad_nospawndamage, 455381);
					QCPP_STOREP(t4, QI(G->TRUE_));
					// else {
					// dprint ("\b[SPAWN]\b "); dprint (self.ad_movetarget.classname);
				}
				else
				{
					QBUILTIN(qb::dprint, QSTR(67324, "....... "));
					QBUILTIN(qb::dprint, QF(E(E(G->self)->ad_movetarget)->classname));
					// dprint (" at "); dprint (vtos(self.origin));
					QBUILTIN(qb::dprint, QSTR(53810, " at "));
					QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
					// dprint (" larger than breakable!\n");
					QBUILTIN(qb::dprint, QSTR(67325, " larger than breakable!\n"));
					// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
					qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
					// self.waitmin = ad_TRUE;   // Only fire breakable ONCE
				}
			}
		}
		QSETF(G->self, fld::waitmin, 455400, G->TRUE_);
		// self.use = ad_SUB_Null;   // No more triggers
		QSETI(G->self, fld::use, 455402, G->ad_SUB_Null);
		// self.takedamage = ad_DAMAGE_NO; // No more pain/damage
		QSETF(G->self, fld::takedamage, 455404, 0.0f);
		// self.modelindex = 0;   // Make sure no model
		QSETF(G->self, fld::modelindex, 455406, 0.0f);
		// self.model = "";    // hide model
		QSETI(G->self, fld::model, 455408, QSTR(53425, ""));
		// self.frame = self.skin = 0;  // reset skin/frames
		QSETF(G->self, fld::skin, 455410, 0.0f);
		QSETF(G->self, fld::frame, 455412, 0.0f);
		// self.solid = ad_SOLID_NOT;   // no world interaction
		QSETF(G->self, fld::solid, 455414, 0.0f);
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 455416, 0.0f);
		// else self.oldorigin = self.origin;
	}
	else
	{
		QSETV3(G->self, fld::oldorigin, 455420, E(G->self)->origin);
		// if (self.target != "") {
	}
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// if (self.ad_activate.flags & ad_FL_CLIENT) ad_activator = self.ad_activate;
		if ((float)((int)E(E(G->self)->ad_activate)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			G->ad_activator = E(G->self)->ad_activate;
		}
		// ad_SUB_UseTargets();
		qc::ad_SUB_UseTargets();
	}
	// ad_clear_trigstrs(self);
	qc::ad_clear_trigstrs(G->self);
	// if (self.spawnflags & ad_BREAK_MOVEDIR) { ad_dirvec = self.movedir; }
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		ad_dirvec = E(G->self)->movedir;
		// else if (!self.ad_activate) ad_dirvec = '0 0 1';
	}
	else if (!E(G->self)->ad_activate)
	{
		ad_dirvec = glm::vec3(0.0f, 0.0f, 1.0f);
		// else {
		// if (self.ad_activate.ad_bsporigin) ad_dirorg = ad_bmodel_origin(self.ad_activate);
	}
	else
	{
		if (E(E(G->self)->ad_activate)->ad_bsporigin != 0.0f)
		{
			ad_dirorg = qc::ad_bmodel_origin(QI(QF(E(G->self)->ad_activate)));
			// else ad_dirorg = self.ad_activate.origin;
		}
		else
		{
			ad_dirorg = E(E(G->self)->ad_activate)->origin;
			// ad_dirvec = vectoangles(self.ad_attachment.origin - ad_dirorg);
		}
		ad_dirvec = QBUILTINV(qb::vectoangles, E(E(G->self)->ad_attachment)->origin - ad_dirorg);
		// if (ad_developer > 0) {
	}
	if (G->ad_developer > 0.0f)
	{
		// if (self.ad_bsporigin) ad_spawn_arrow(ad_bmodel_origin(self), ad_dirvec, 0);
		if (E(G->self)->ad_bsporigin != 0.0f)
		{
			qc::ad_spawn_arrow(qc::ad_bmodel_origin(G->self), ad_dirvec, 0.0f);
			// else ad_spawn_arrow(self.origin, ad_dirvec, 0);
		}
		else
		{
			qc::ad_spawn_arrow(E(G->self)->origin, ad_dirvec, 0.0f);
			// while(self.count > 0 && self.ad_brkobjqty > 0) {
		}
	}
	for (;;)
	{
		QCPP_LOOP(3);
		t0 = E(G->self)->count > 0.0f;
		if (QI(t0))
		{
			t4 = QI(E(G->self)->ad_brkobjqty > 0.0f);
		}
		if (!(t0 && QF(t4))) break;
		// ad_content_loop = 4;
		ad_content_loop = 4.0f;
		// while (ad_content_loop > 0) {
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(ad_content_loop > 0.0f)) break;
			// if (self.ad_classtype == ad_CT_FUNCBREAK) {
			if (E(G->self)->ad_classtype == G->ad_CT_FUNCBREAK)
			{
				// ad_rorg_x = self.oldorigin_x + random()*self.size_x;
				t0 = E(G->self)->oldorigin.x;
				F(OFS_RETURN) = qbi::random();
				ad_rorg.x = t0 + (F(OFS_RETURN) * E(G->self)->size.x);
				// ad_rorg_y = self.oldorigin_y + random()*self.size_y;
				t0 = E(G->self)->oldorigin.y;
				F(OFS_RETURN) = qbi::random();
				ad_rorg.y = t0 + (F(OFS_RETURN) * E(G->self)->size.y);
				// ad_rorg_z = self.oldorigin_z + random()*self.size_z;
				t0 = E(G->self)->oldorigin.z;
				F(OFS_RETURN) = qbi::random();
				ad_rorg.z = t0 + (F(OFS_RETURN) * E(G->self)->size.z);
				// else {
				// ad_rorg_x = self.origin_x + ad_crandom()*self.ad_brkvol_x;
			}
			else
			{
				t0 = E(G->self)->origin.x;
				F(OFS_RETURN) = qc::ad_crandom();
				ad_rorg.x = t0 + (F(OFS_RETURN) * E(G->self)->ad_brkvol.x);
				// ad_rorg_y = self.origin_y + ad_crandom()*self.ad_brkvol_y;
				t0 = E(G->self)->origin.y;
				F(OFS_RETURN) = qc::ad_crandom();
				ad_rorg.y = t0 + (F(OFS_RETURN) * E(G->self)->ad_brkvol.y);
				// ad_rorg_z = self.origin_z + ad_crandom()*self.ad_brkvol_z;
				t0 = E(G->self)->origin.z;
				F(OFS_RETURN) = qc::ad_crandom();
				ad_rorg.z = t0 + (F(OFS_RETURN) * E(G->self)->ad_brkvol.z);
				// ad_content_flag = pointcontents(ad_rorg);
			}
			ad_content_flag = QBUILTINF(qb::pointcontents, ad_rorg);
			// if (ad_content_flag != ad_CONTENT_SOLID && ad_content_flag != ad_CONTENT_SKY) ad_content_loop = -1;
			if ((ad_content_flag != G->CONTENT_SOLID_) && (ad_content_flag != G->CONTENT_SKY_))
			{
				ad_content_loop = -1.0f;
				// else ad_content_loop = ad_content_loop - 1;
				continue;
			}
			ad_content_loop = ad_content_loop - 1.0f;
		}
		// }
		// if (ad_content_loop < 0) {
		if (ad_content_loop < 0.0f)
		{
			// ad_newmis = spawn();
			G->ad_newmis = QBUILTINI(qb::spawn);
			// ad_newmis.classname = "rubble";
			QSETI(G->ad_newmis, fld::classname, 455534, QSTR(62283, "rubble"));
			// ad_newmis.ad_classtype = ad_CT_FUNCBREAKOBJ;
			QSETF(G->ad_newmis, fld::ad_classtype, 455536, G->ad_CT_FUNCBREAKOBJ);
			// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
			QSETF(G->ad_newmis, fld::ad_classgroup, 455538, G->ad_CG_TEMPENT);
			// ad_newmis.owner = self;
			QSETI(G->ad_newmis, fld::owner, 455540, G->self);
			// self.lip = random()*self.ad_brkobjqty;
			F(OFS_RETURN) = qbi::random();
			QSETF(G->self, fld::lip, 455545, F(OFS_RETURN) * E(G->self)->ad_brkobjqty);
			// if (self.lip < 1) setmodel (ad_newmis, self.ad_brkobj1);
			if (E(G->self)->lip < 1.0f)
			{
				QBUILTIN(qb::setmodel, G->ad_newmis, QF(E(G->self)->ad_brkobj1));
				// else if (self.lip < 2) setmodel (ad_newmis, self.ad_brkobj2);
			}
			else if (E(G->self)->lip < 2.0f)
			{
				QBUILTIN(qb::setmodel, G->ad_newmis, QF(E(G->self)->ad_brkobj2));
				// else if (self.lip < 3) setmodel (ad_newmis, self.ad_brkobj3);
			}
			else if (E(G->self)->lip < 3.0f)
			{
				QBUILTIN(qb::setmodel, G->ad_newmis, QF(E(G->self)->ad_brkobj3));
				// else setmodel (ad_newmis, self.ad_brkobj4);
			}
			else
			{
				QBUILTIN(qb::setmodel, G->ad_newmis, QF(E(G->self)->ad_brkobj4));
				// setorigin (ad_newmis, ad_rorg);
			}
			QBUILTIN(qb::setorigin, G->ad_newmis, ad_rorg);
			// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// if (self.ad_classtype == ad_CT_FUNCBREAKMDL) ad_newmis.skin = self.ad_exactskin;
			if (E(G->self)->ad_classtype == G->ad_CT_FUNCBREAKMDL)
			{
				QSETF(G->ad_newmis, fld::skin, 455582, E(G->self)->ad_exactskin);
			}
			// ad_newmis.movetype = ad_MOVETYPE_BOUNCE;
			QSETF(G->ad_newmis, fld::movetype, 455584, G->MOVETYPE_BOUNCE_);
			// ad_newmis.solid = ad_SOLID_BBOX;
			QSETF(G->ad_newmis, fld::solid, 455586, G->VR_ATT_DAGGER_);
			// if (!(self.spawnflags & ad_BREAK_NOROTATE)) ad_newmis.angles_y = random() * 360;
			if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_)))
			{
				t0 = qbi::random() * 360.0f;
				QSETF(G->ad_newmis, fld::angles_y, 455593, t0);
			}
			// ad_newmis.avelocity = ad_vecrand(0,self.ad_brkavel,ad_TRUE);
			QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, E(G->self)->ad_brkavel, G->TRUE_));
			QSETV3(G->ad_newmis, fld::avelocity, 455599, QV(OFS_RETURN));
			// if (self.spawnflags & ad_BREAK_MOVEDIR && self.movedir_y < 0) {
			t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			t4 = QI(t0 != 0.0f);
			if (t4)
			{
				t4 = QI(E(G->self)->movedir.y < 0.0f);
			}
			if (t0 && QF(t4))
			{
				// ad_newmis.velocity_x = ad_crandom() * (self.ad_brkveladd_x/2);
				F(OFS_RETURN) = qc::ad_crandom();
				QSETF(G->ad_newmis, fld::velocity_x, 455613, F(OFS_RETURN) * (E(G->self)->ad_brkveladd.x / 2.0f));
				// ad_newmis.velocity_y = ad_crandom() * (self.ad_brkveladd_y/2);
				F(OFS_RETURN) = qc::ad_crandom();
				QSETF(G->ad_newmis, fld::velocity_y, 455619, F(OFS_RETURN) * (E(G->self)->ad_brkveladd.y / 2.0f));
				// if (self.movedir_y == -2) ad_newmis.velocity_z = 0 - random()*50;
				if (E(G->self)->movedir.y == -2.0f)
				{
					t0 = qbi::random() * 50.0f;
					QSETF(G->ad_newmis, fld::velocity_z, 455627, 0.0f - t0);
					// else ad_newmis.velocity_z = self.ad_brkvelbase_z + (random()*self.ad_brkveladd_z);
				}
				else
				{
					t0 = E(G->self)->ad_brkvelbase.z;
					F(OFS_RETURN) = qbi::random();
					t0 = t0 + (F(OFS_RETURN) * E(G->self)->ad_brkveladd.z);
					QSETF(G->ad_newmis, fld::velocity_z, 455635, t0);
					// else {
					// makevectors(ad_dirvec);
				}
			}
			else
			{
				QBUILTIN(qb::makevectors, ad_dirvec);
				// ad_gvel = v_forward * (self.ad_brkvelbase_x + random() * self.ad_brkveladd_x);
				t0 = E(G->self)->ad_brkvelbase.x;
				F(OFS_RETURN) = qbi::random();
				ad_gvel = G->v_forward * (t0 + (F(OFS_RETURN) * E(G->self)->ad_brkveladd.x));
				// ad_gvel = ad_gvel + v_right * (ad_crandom() * self.ad_brkveladd_y);
				F(OFS_RETURN) = qc::ad_crandom();
				ad_gvel = ad_gvel + (G->v_right * (F(OFS_RETURN) * E(G->self)->ad_brkveladd.y));
				// ad_gvel = ad_gvel + v_up * (self.ad_brkvelbase_z + random() * self.ad_brkveladd_z);
				t0 = E(G->self)->ad_brkvelbase.z;
				F(OFS_RETURN) = qbi::random();
				ad_gvel = ad_gvel + (G->v_up * (t0 + (F(OFS_RETURN) * E(G->self)->ad_brkveladd.z)));
				// ad_newmis.velocity = ad_gvel;
				QSETV3(G->ad_newmis, fld::velocity_x, 455658, ad_gvel);
				// if (random() < 0.2) ad_newmis.count = 2;
			}
			t0 = qbi::random() < 0.200000003f;
			if (QI(t0))
			{
				QSETF(G->ad_newmis, fld::count, 455663, 2.0f);
				// else ad_newmis.count = 1;
			}
			else
			{
				QSETF(G->ad_newmis, fld::count, 455666, 1.0f);
				// ad_newmis.touch = ad_breakable_touch;
			}
			QSETI(G->ad_newmis, fld::touch, 455668, G->ad_breakable_touch);
			// ad_newmis.ad_pain_finished = time + self.ad_brkfade + random()*self.ad_brkfade;
			t0 = G->time + E(G->self)->ad_brkfade;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * E(G->self)->ad_brkfade);
			QSETF(G->ad_newmis, fld::ad_pain_finished, 455676, t0);
			// ad_newmis.nextthink = time + 0.01;
			QSETF(G->ad_newmis, fld::nextthink, 455679, G->time + 0.00999999978f);
			// ad_newmis.think = ad_breakable_particle;
			QSETI(G->ad_newmis, fld::think, 455681, G->ad_breakable_particle);
			// ad_newmis.pos1 = self.pos1;
			QSETV3(G->ad_newmis, fld::pos1, 455684, E(G->self)->pos1);
			// ad_gvel = vectoangles(ad_newmis.velocity);
			ad_gvel = QBUILTINV(qb::vectoangles, E(G->ad_newmis)->velocity);
			// makevectors(ad_gvel);
			QBUILTIN(qb::makevectors, ad_gvel);
			// ad_newmis.oldorigin = v_forward;
			QSETV3(G->ad_newmis, fld::oldorigin, 455691, G->v_forward);
			// if (self.ad_brkgravity) ad_newmis.gravity = self.ad_brkgravity;
			if (E(G->self)->ad_brkgravity != 0.0f)
			{
				QSETF(G->ad_newmis, fld::gravity, 455697, E(G->self)->ad_brkgravity);
			}
			// self.count = self.count - 1;
		}
		t4 = QCPP_ADDRESS(G->self, fld::count, 455701);
		QCPP_STOREP(t4, QI(E(G->self)->count - 1.0f));
	}
	// }
	// if (self.wait != -1) {
	if (E(G->self)->wait != -1.0f)
	{
		// self.count = self.height;
		QSETF(G->self, fld::count, 455708, E(G->self)->height);
		// };
		QCPP_LEAVE(); return;
	}
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (self.spawnflags & ad_BREAK_EXPLOSION) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_x);
		qc::WriteCoord(G->cVR_OffHand, E(E(G->self)->ad_attachment)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(E(G->self)->ad_attachment)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(E(G->self)->ad_attachment)->origin.z);
		// ad_SpawnExplosion(ad_EXPLODE_SMALL, self.ad_attachment.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion(G->TRUE_, E(E(G->self)->ad_attachment)->origin, G->ad_SOUND_REXP3);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
	}
	// if (self.dmg) {
	if (E(G->self)->dmg != 0.0f)
	{
		// self.think = ad_funcbreakable_delayexplode;
		QSETI(G->self, fld::think, 455747, G->ad_funcbreakable_delayexplode);
		// self.nextthink = time + 0.05;
		QSETF(G->self, fld::nextthink, 455750, G->time + 0.0500000007f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:715
void ad_funcbreakable_touch ()
{
	QCPP_ENTERF(9972, 3);
	// if (!(other.flags & ad_FL_MONSTER)) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (other.flags & ad_FL_ONGROUND) return;
	if ((float)((int)E(G->other)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_brktrigjump) return;
	if (!QI(E(G->self)->ad_brktrigjump))
	{
		QCPP_LEAVE(); return;
	}
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 455765, G->ad_SUB_Null);
	// self.use();
	QCALLD(E(G->self)->use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:726
void ad_funcbreakable_pain (int ad_inflictor, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(9973, 3);
	float ad_loop_count = F(77136); // (read before written on a path: the VM's slot)
	float t0, t1;
	glm::vec3 ad_vel, v0;
	// if (ad_inflictor.ad_classtype == ad_CT_PROJ_GL) return;
	if (E(ad_inflictor)->ad_classtype == G->VR_EF_HEALTH_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_inflictor == ad_attacker) return;
	if (ad_inflictor == ad_attacker)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_inflictor.flags & ad_FL_CLIENT && self.ad_brktrignoplayer != 0) return;
	t0 = (float)((int)E(ad_inflictor)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->ad_brktrignoplayer != 0.0f;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_attacker.flags & ad_FL_CLIENT && self.ad_brktrignoplayer != 0) return;
	t0 = (float)((int)E(ad_attacker)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->ad_brktrignoplayer != 0.0f;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// makevectors(ad_inflictor.angles);
	QBUILTIN(qb::makevectors, E(ad_inflictor)->angles);
	// ad_vel = -v_up*2;
	ad_vel = (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up) * 2.0f;
	// while(ad_loop_count < 4) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loop_count < 4.0f)) break;
		// particle (ad_inflictor.origin, ad_vel*0.1, self.ad_bleedcolour + rint(random()*7), ad_damage);
		v0 = ad_vel * 0.100000001f;
		t0 = E(G->self)->ad_bleedcolour;
		t0 = t0 + qbi::rint(qbi::random() * 7.0f);
		QBUILTIN(qb::particle, E(ad_inflictor)->origin, v0, t0, ad_damage);
		// ad_loop_count = ad_loop_count + 1;
		ad_loop_count = ad_loop_count + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:750
void ad_funcbreakable_death ()
{
	QCPP_ENTERF(9974, 4);
	float t0, t1;
	// if (self.spawnflags & ad_BREAK_NOSHOOT) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_activate.flags & ad_FL_CLIENT && self.ad_brktrignoplayer != 0) return;
	t0 = (float)((int)E(E(G->self)->ad_activate)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->ad_brktrignoplayer != 0.0f;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// else ad_funcbreakable_use();
	qc::ad_funcbreakable_use();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:761
void ad_breakable_cache ()
{
	QCPP_ENTERF(9975, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.style > 0 && self.style < ad_BTYPE_CUSTOM) {
	t0 = E(G->self)->style > 0.0f;
	if (QI(t0))
	{
		t1 = E(G->self)->style < G->MOVETYPE_BOUNCE_;
	}
	if (t0 && t1)
	{
		// if (!self.ad_brksound) self.ad_brksound = self.style;
		if (!QI(E(G->self)->ad_brksound))
		{
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_brksound, 455842));
			QCPP_STOREP(QI(t1), QI(E(G->self)->style));
		}
		// if (!self.ad_brkimpsound) self.ad_brkimpsound = self.style;
		if (!QI(E(G->self)->ad_brkimpsound))
		{
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_brkimpsound, 455847));
			QCPP_STOREP(QI(t1), QI(E(G->self)->style));
		}
		// if (!self.ad_brkobjects) self.ad_brkobjects = self.style*10;
		if (!QI(E(G->self)->ad_brkobjects))
		{
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_brkobjects, 455853));
			QCPP_STOREP(QI(t1), QI(E(G->self)->style * 10.0f));
		}
		// else return;
	}
	else
	{
		QCPP_LEAVE(); return;
		// if (self.ad_brksound < ad_BTYPE_ROCK || self.ad_brksound > ad_BTYPE_CUSTOM)
	}
	if (E(G->self)->ad_brksound < G->TRUE_ || E(G->self)->ad_brksound > G->MOVETYPE_BOUNCE_)
	{
		// self.ad_brksound = ad_BTYPE_ROCK;
		QSETF(G->self, fld::ad_brksound, 455864, G->TRUE_);
	}
	// if (self.ad_brksound == ad_BTYPE_ROCK || self.ad_brksound == ad_BTYPE_BRICK) {
	if (E(G->self)->ad_brksound == G->TRUE_ || E(G->self)->ad_brksound == G->AID_LAVA_NAILS_)
	{
		// self.noise = ad_SOUND_BRK_ROCK;
		QSETI(G->self, fld::noise, 455873, G->ad_SOUND_BRK_ROCK);
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '0 0 50';
		if (qvnot(E(G->self)->ad_brkvelbase))
		{
			QSETV3(G->self, fld::ad_brkvelbase, 455878, glm::vec3(0.0f, 0.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 100';
		if (qvnot(E(G->self)->ad_brkveladd))
		{
			QSETV3(G->self, fld::ad_brkveladd, 455883, glm::vec3(100.0f, 100.0f, 100.0f));
		}
		// else if (self.ad_brksound == ad_BTYPE_WOOD) {
	}
	else if (E(G->self)->ad_brksound == G->VR_ATT_DAGGER_)
	{
		// self.noise = ad_SOUND_BRK_WOOD;
		QSETI(G->self, fld::noise, 455889, G->ad_SOUND_BRK_WOOD);
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 50';
		if (qvnot(E(G->self)->ad_brkvelbase))
		{
			QSETV3(G->self, fld::ad_brkvelbase, 455894, glm::vec3(50.0f, 50.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 50';
		if (qvnot(E(G->self)->ad_brkveladd))
		{
			QSETV3(G->self, fld::ad_brkveladd, 455899, glm::vec3(100.0f, 100.0f, 50.0f));
		}
		// else if (self.ad_brksound == ad_BTYPE_GLASS) {
	}
	else if (E(G->self)->ad_brksound == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.noise = ad_SOUND_BRK_GLASS;
		QSETI(G->self, fld::noise, 455905, G->ad_SOUND_BRK_GLASS);
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 50';
		if (qvnot(E(G->self)->ad_brkvelbase))
		{
			QSETV3(G->self, fld::ad_brkvelbase, 455910, glm::vec3(50.0f, 50.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 150';
		if (qvnot(E(G->self)->ad_brkveladd))
		{
			QSETV3(G->self, fld::ad_brkveladd, 455915, glm::vec3(100.0f, 100.0f, 150.0f));
		}
		// else if (self.ad_brksound == ad_BTYPE_METAL) {
	}
	else if (E(G->self)->ad_brksound == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.noise = ad_SOUND_BRK_METAL;
		QSETI(G->self, fld::noise, 455921, G->ad_SOUND_BRK_METAL);
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 100';
		if (qvnot(E(G->self)->ad_brkvelbase))
		{
			QSETV3(G->self, fld::ad_brkvelbase, 455926, glm::vec3(50.0f, 50.0f, 100.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 150';
		if (qvnot(E(G->self)->ad_brkveladd))
		{
			QSETV3(G->self, fld::ad_brkveladd, 455931, glm::vec3(100.0f, 100.0f, 150.0f));
		}
		// else if (self.ad_brksound == ad_BTYPE_FLESH) {
	}
	else if (E(G->self)->ad_brksound == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.noise = ad_SOUND_BRK_FLESH;
		QSETI(G->self, fld::noise, 455937, G->ad_SOUND_BRK_FLESH);
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '0 0 50';
		if (qvnot(E(G->self)->ad_brkvelbase))
		{
			QSETV3(G->self, fld::ad_brkvelbase, 455942, glm::vec3(0.0f, 0.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 100';
		if (qvnot(E(G->self)->ad_brkveladd))
		{
			QSETV3(G->self, fld::ad_brkveladd, 455947, glm::vec3(100.0f, 100.0f, 100.0f));
		}
		// else if (self.ad_brksound == ad_BTYPE_CERAMIC) {
	}
	else if (E(G->self)->ad_brksound == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		// self.noise = ad_SOUND_BRK_CERAMIC;
		QSETI(G->self, fld::noise, 455953, G->ad_SOUND_BRK_CERAMIC);
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 50';
		if (qvnot(E(G->self)->ad_brkvelbase))
		{
			QSETV3(G->self, fld::ad_brkvelbase, 455958, glm::vec3(50.0f, 50.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 150';
		if (qvnot(E(G->self)->ad_brkveladd))
		{
			QSETV3(G->self, fld::ad_brkveladd, 455963, glm::vec3(100.0f, 100.0f, 150.0f));
		}
		// else if (self.noise == "") {
	}
	else if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		// self.noise = ad_SOUND_EMPTY;
		QSETI(G->self, fld::noise, 455969, G->ad_SOUND_EMPTY);
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 50';
		if (qvnot(E(G->self)->ad_brkvelbase))
		{
			QSETV3(G->self, fld::ad_brkvelbase, 455974, glm::vec3(50.0f, 50.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 150';
		if (qvnot(E(G->self)->ad_brkveladd))
		{
			QSETV3(G->self, fld::ad_brkveladd, 455979, glm::vec3(100.0f, 100.0f, 150.0f));
		}
		// precache_sound(self.noise);
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (self.ad_brkimpsound < ad_BTYPE_ROCK || self.ad_brkimpsound > ad_BTYPE_CUSTOM)
	if (E(G->self)->ad_brkimpsound < G->TRUE_ || E(G->self)->ad_brkimpsound > G->MOVETYPE_BOUNCE_)
	{
		// self.ad_brkimpsound = ad_BTYPE_ROCK;
		QSETF(G->self, fld::ad_brkimpsound, 455990, G->TRUE_);
	}
	// self.ad_brkimpqty = 4;
	QSETF(G->self, fld::ad_brkimpqty, 455992, 4.0f);
	// if (self.ad_brkimpsound == ad_BTYPE_ROCK || self.ad_brkimpsound == ad_BTYPE_BRICK) {
	if (E(G->self)->ad_brkimpsound == G->TRUE_ || E(G->self)->ad_brkimpsound == G->AID_LAVA_NAILS_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_ROCK1;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 456004, G->ad_SOUND_IMP_ROCK1);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_ROCK2;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise2, 456009, G->ad_SOUND_IMP_ROCK2);
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_ROCK3;
		if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise3, 456014, G->ad_SOUND_IMP_ROCK3);
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_ROCK4;
		if (QCPP_SEQ(E(G->self)->noise4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise4, 456019, G->ad_SOUND_IMP_ROCK4);
		}
		// else if (self.ad_brkimpsound == ad_BTYPE_WOOD) {
	}
	else if (E(G->self)->ad_brkimpsound == G->VR_ATT_DAGGER_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_WOOD1;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 456028, G->ad_SOUND_IMP_WOOD1);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_WOOD2;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise2, 456033, G->ad_SOUND_IMP_WOOD2);
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_WOOD3;
		if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise3, 456038, G->ad_SOUND_IMP_WOOD3);
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_WOOD4;
		if (QCPP_SEQ(E(G->self)->noise4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise4, 456043, G->ad_SOUND_IMP_WOOD4);
		}
		// else if (self.ad_brkimpsound == ad_BTYPE_GLASS) {
	}
	else if (E(G->self)->ad_brkimpsound == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_GLASS1;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 456052, G->ad_SOUND_IMP_GLASS1);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_GLASS2;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise2, 456057, G->ad_SOUND_IMP_GLASS2);
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_GLASS3;
		if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise3, 456062, G->ad_SOUND_IMP_GLASS3);
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_GLASS4;
		if (QCPP_SEQ(E(G->self)->noise4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise4, 456067, G->ad_SOUND_IMP_GLASS4);
		}
		// else if (self.ad_brkimpsound == ad_BTYPE_METAL) {
	}
	else if (E(G->self)->ad_brkimpsound == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_METAL1;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 456076, G->ad_SOUND_IMP_METAL1);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_METAL2;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise2, 456081, G->ad_SOUND_IMP_METAL2);
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_METAL3;
		if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise3, 456086, G->ad_SOUND_IMP_METAL3);
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_METAL4;
		if (QCPP_SEQ(E(G->self)->noise4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise4, 456091, G->ad_SOUND_IMP_METAL4);
		}
		// else if (self.ad_brkimpsound == ad_BTYPE_FLESH) {
	}
	else if (E(G->self)->ad_brkimpsound == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_FLESH1;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 456100, G->ad_SOUND_IMP_FLESH1);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_FLESH2;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise2, 456105, G->ad_SOUND_IMP_FLESH2);
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_FLESH3;
		if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise3, 456110, G->ad_SOUND_IMP_FLESH3);
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_FLESH4;
		if (QCPP_SEQ(E(G->self)->noise4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise4, 456115, G->ad_SOUND_IMP_FLESH4);
		}
		// else if (self.ad_brkimpsound == ad_BTYPE_CERAMIC) {
	}
	else if (E(G->self)->ad_brkimpsound == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_CERAMIC1;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 456124, G->ad_SOUND_IMP_CERAMIC1);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_CERAMIC2;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise2, 456129, G->ad_SOUND_IMP_CERAMIC2);
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_CERAMIC3;
		if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise3, 456134, G->ad_SOUND_IMP_CERAMIC3);
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_CERAMIC4;
		if (QCPP_SEQ(E(G->self)->noise4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise4, 456139, G->ad_SOUND_IMP_CERAMIC4);
		}
		// else {
		// if (self.noise2 != "") {
	}
	else
	{
		if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""))))
		{
			// if (self.noise3 != "") {
			if (QI(QCPP_SNE(E(G->self)->noise3, QSTR(53425, ""))))
			{
				// if (self.noise4 != "") self.ad_brkimpqty = 4;
				if (QI(QCPP_SNE(E(G->self)->noise4, QSTR(53425, ""))))
				{
					QSETF(G->self, fld::ad_brkimpqty, 456151, 4.0f);
					// else self.ad_brkimpqty = 3;
				}
				else
				{
					QSETF(G->self, fld::ad_brkimpqty, 456154, 3.0f);
					// else self.ad_brkimpqty = 2;
				}
			}
			else
			{
				QSETF(G->self, fld::ad_brkimpqty, 456157, 2.0f);
				// else self.ad_brkimpqty = 1;
			}
		}
		else
		{
			QSETF(G->self, fld::ad_brkimpqty, 456160, 1.0f);
			// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '80 8 1'; // Green/Brown
		}
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456167, glm::vec3(80.0f, 8.0f, 1.0f));
		}
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_ROCK1;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 456172, G->ad_SOUND_IMP_ROCK1);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise2, 456177, G->ad_SOUND_EMPTY);
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise3, 456182, G->ad_SOUND_EMPTY);
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise4, 456187, G->ad_SOUND_EMPTY);
		}
		// precache_sound (self.noise1);
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// precache_sound (self.noise4);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise4));
	// if (self.ad_brkobjects < ad_BMODTYPE_SELF) self.ad_brkobjects = ad_BMODTYPE_ROCK1;
	if (E(G->self)->ad_brkobjects < G->TRUE_)
	{
		QSETF(G->self, fld::ad_brkobjects, 456200, G->MOVETYPE_BOUNCE_);
	}
	// if (self.ad_brkobj1 == "") self.ad_brkobjqty = 4; // Default
	if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
	{
		QSETF(G->self, fld::ad_brkobjqty, 456205, 4.0f);
		// else {
		// if (self.ad_brkobj2 != "") {
	}
	else if (QI(QCPP_SNE(E(G->self)->ad_brkobj2, QSTR(53425, ""))))
	{
		// if (self.ad_brkobj3 != "") {
		if (QI(QCPP_SNE(E(G->self)->ad_brkobj3, QSTR(53425, ""))))
		{
			// if (self.ad_brkobj4 != "") self.ad_brkobjqty = 4;
			if (QI(QCPP_SNE(E(G->self)->ad_brkobj4, QSTR(53425, ""))))
			{
				QSETF(G->self, fld::ad_brkobjqty, 456217, 4.0f);
				// else self.ad_brkobjqty = 3;
			}
			else
			{
				QSETF(G->self, fld::ad_brkobjqty, 456220, 3.0f);
				// else self.ad_brkobjqty = 2;
			}
		}
		else
		{
			QSETF(G->self, fld::ad_brkobjqty, 456223, 2.0f);
			// else self.ad_brkobjqty = 1;
		}
	}
	else
	{
		QSETF(G->self, fld::ad_brkobjqty, 456226, 1.0f);
		// if (self.ad_brkobjects == ad_BMODTYPE_ROCK1) {
	}
	if (E(G->self)->ad_brkobjects == G->MOVETYPE_BOUNCE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '80 8 1'; // Green/Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456236, glm::vec3(80.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK1A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456241, G->ad_MODEL_BRK_ROCK1A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK1B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456246, G->ad_MODEL_BRK_ROCK1B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK1C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456251, G->ad_MODEL_BRK_ROCK1C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK1D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456256, G->ad_MODEL_BRK_ROCK1D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK2) {
	}
	else if (E(G->self)->ad_brkobjects == G->IID_WETSUIT_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '48 8 1'; // Green
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456267, glm::vec3(48.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK2A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456272, G->ad_MODEL_BRK_ROCK2A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK2B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456277, G->ad_MODEL_BRK_ROCK2B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK2C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456282, G->ad_MODEL_BRK_ROCK2C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK2D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456287, G->ad_MODEL_BRK_ROCK2D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK3) {
	}
	else if (E(G->self)->ad_brkobjects == G->IID_EMPATHY_SHIELDS_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '20 8 1'; // Light Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456298, glm::vec3(20.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK3A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456303, G->ad_MODEL_BRK_ROCK3A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK3B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456308, G->ad_MODEL_BRK_ROCK3B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK3C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456313, G->ad_MODEL_BRK_ROCK3C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK3D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456318, G->ad_MODEL_BRK_ROCK3D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK4) {
	}
	else if (E(G->self)->ad_brkobjects == G->IID_HORN_OF_CONJURING_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '168 8 1'; // Whiteish
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456329, glm::vec3(168.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK4A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456334, G->ad_MODEL_BRK_ROCK4A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK4B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456339, G->ad_MODEL_BRK_ROCK4B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK4C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456344, G->ad_MODEL_BRK_ROCK4C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK4D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456349, G->ad_MODEL_BRK_ROCK4D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK5) {
	}
	else if (E(G->self)->ad_brkobjects == G->VR_GRAB_GRENADE_POUCH_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '32 8 1'; // Blue
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456360, glm::vec3(32.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK5A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456365, G->ad_MODEL_BRK_ROCK5A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK5B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456370, G->ad_MODEL_BRK_ROCK5B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK5C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456375, G->ad_MODEL_BRK_ROCK5C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK5D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456380, G->ad_MODEL_BRK_ROCK5D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK6) {
	}
	else if (E(G->self)->ad_brkobjects == G->VR_GRAB_AMMO_POUCH_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '1 4 1'; // Black
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456391, glm::vec3(1.0f, 4.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK6A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456396, G->ad_MODEL_BRK_ROCK6A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK6B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456401, G->ad_MODEL_BRK_ROCK6B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK6C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456406, G->ad_MODEL_BRK_ROCK6C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK6D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456411, G->ad_MODEL_BRK_ROCK6D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK7) {
	}
	else if (E(G->self)->ad_brkobjects == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '1 4 1'; // Light Grey
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456422, glm::vec3(1.0f, 4.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK7A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456427, G->ad_MODEL_BRK_ROCK7A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK7B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456432, G->ad_MODEL_BRK_ROCK7B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK7C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456437, G->ad_MODEL_BRK_ROCK7C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK7D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456442, G->ad_MODEL_BRK_ROCK7D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK8) {
	}
	else if (E(G->self)->ad_brkobjects == G->QVR_PARTICLE_PRESET_CONTACTSPARKS_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '0 2 1'; // Dark Grey
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456453, glm::vec3(0.0f, 2.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK8A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456458, G->ad_MODEL_BRK_ROCK8A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK8B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456463, G->ad_MODEL_BRK_ROCK8B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK8C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456468, G->ad_MODEL_BRK_ROCK8C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK8D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456473, G->ad_MODEL_BRK_ROCK8D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK9) {
	}
	else if (E(G->self)->ad_brkobjects == G->QVR_PARTICLE_PRESET_BATTERYSMOKE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '96 8 1'; // Red/Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456484, glm::vec3(96.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK9A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456489, G->ad_MODEL_BRK_ROCK9A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK9B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456494, G->ad_MODEL_BRK_ROCK9B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK9C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456499, G->ad_MODEL_BRK_ROCK9C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK9D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456504, G->ad_MODEL_BRK_ROCK9D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_WOOD1) {
	}
	else if (E(G->self)->ad_brkobjects == G->VR_MELEE_JUMP_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Dark Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456515, glm::vec3(16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_WOOD1A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456520, G->ad_MODEL_BRK_WOOD1A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_WOOD1B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456525, G->ad_MODEL_BRK_WOOD1B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_WOOD1C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456530, G->ad_MODEL_BRK_WOOD1C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_WOOD1D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456535, G->ad_MODEL_BRK_WOOD1D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_WOOD2) {
	}
	else if (E(G->self)->ad_brkobjects == G->MGP_POISE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '112 8 1'; // Light Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456546, glm::vec3(112.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_WOOD2A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456551, G->ad_MODEL_BRK_WOOD2A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_WOOD2B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456556, G->ad_MODEL_BRK_WOOD2B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_WOOD2C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456561, G->ad_MODEL_BRK_WOOD2C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_WOOD2D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456566, G->ad_MODEL_BRK_WOOD2D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_WOOD3) {
	}
	else if (E(G->self)->ad_brkobjects == G->VR_GUARD_NEAR_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '80 8 1'; // Green/Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456577, glm::vec3(80.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_WOOD3A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456582, G->ad_MODEL_BRK_WOOD3A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_WOOD3B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456587, G->ad_MODEL_BRK_WOOD3B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_WOOD3C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456592, G->ad_MODEL_BRK_WOOD3C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_WOOD3D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456597, G->ad_MODEL_BRK_WOOD3D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_WOOD4) {
	}
	else if (E(G->self)->ad_brkobjects == G->SVC_TEMPENTITY_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '24 8 1'; // Green/Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456608, glm::vec3(24.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_WOOD4A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456613, G->ad_MODEL_BRK_WOOD4A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_WOOD4B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456618, G->ad_MODEL_BRK_WOOD4B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_WOOD4C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456623, G->ad_MODEL_BRK_WOOD4C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_WOOD4D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456628, G->ad_MODEL_BRK_WOOD4D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_GLASS1) {
	}
	else if (E(G->self)->ad_brkobjects == G->IID_LAVA_NAILGUN_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '32 8 1'; // Blue
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456639, glm::vec3(32.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_GLASS1A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456644, G->ad_MODEL_BRK_GLASS1A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_GLASS1B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456649, G->ad_MODEL_BRK_GLASS1B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_GLASS1C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456654, G->ad_MODEL_BRK_GLASS1C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_GLASS1D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456659, G->ad_MODEL_BRK_GLASS1D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_GLASS2) {
	}
	else if (E(G->self)->ad_brkobjects == G->IID_LAVA_SUPER_NAILGUN_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '64 8 1'; // Red
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456670, glm::vec3(64.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_GLASS2A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456675, G->ad_MODEL_BRK_GLASS2A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_GLASS2B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456680, G->ad_MODEL_BRK_GLASS2B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_GLASS2C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456685, G->ad_MODEL_BRK_GLASS2C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_GLASS2D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456690, G->ad_MODEL_BRK_GLASS2D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_GLASS3) {
	}
	else if (E(G->self)->ad_brkobjects == G->FL_MONSTER_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '96 8 1'; // Pink/Yellow
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456701, glm::vec3(96.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_GLASS3A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456706, G->ad_MODEL_BRK_GLASS3A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_GLASS3B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456711, G->ad_MODEL_BRK_GLASS3B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_GLASS3C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456716, G->ad_MODEL_BRK_GLASS3C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_GLASS3D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456721, G->ad_MODEL_BRK_GLASS3D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_GLASS4) {
	}
	else if (E(G->self)->ad_brkobjects == G->IID_MULTI_ROCKET_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '128 4 1'; // Purple
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456732, glm::vec3(128.0f, 4.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_GLASS4A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456737, G->ad_MODEL_BRK_GLASS4A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_GLASS4B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456742, G->ad_MODEL_BRK_GLASS4B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_GLASS4C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456747, G->ad_MODEL_BRK_GLASS4C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_GLASS4D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456752, G->ad_MODEL_BRK_GLASS4D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_METAL1) {
	}
	else if (E(G->self)->ad_brkobjects == G->IID_ANTIGRAV_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456763, glm::vec3(16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_METAL1A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456768, G->ad_MODEL_BRK_METAL1A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_METAL1B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456773, G->ad_MODEL_BRK_METAL1B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_METAL1C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456778, G->ad_MODEL_BRK_METAL1C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_METAL1D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456783, G->ad_MODEL_BRK_METAL1D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_METAL2) {
	}
	else if (E(G->self)->ad_brkobjects == G->IID_EARTHQUAKE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '80 8 1'; // Green/Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456794, glm::vec3(80.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_METAL2A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456799, G->ad_MODEL_BRK_METAL2A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_METAL2B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456804, G->ad_MODEL_BRK_METAL2B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_METAL2C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456809, G->ad_MODEL_BRK_METAL2C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_METAL2D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456814, G->ad_MODEL_BRK_METAL2D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_METAL3) {
	}
	else if (E(G->self)->ad_brkobjects == G->IID_V_SPHERE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '48 8 1'; // Green
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456825, glm::vec3(48.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_METAL3A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456830, G->ad_MODEL_BRK_METAL3A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_METAL3B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456835, G->ad_MODEL_BRK_METAL3B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_METAL3C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456840, G->ad_MODEL_BRK_METAL3C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_METAL3D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456845, G->ad_MODEL_BRK_METAL3D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_METAL4) {
	}
	else if (E(G->self)->ad_brkobjects == G->QVR_DECAL_MELEEMARK_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '48 8 1'; // Green
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456856, glm::vec3(48.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_METAL4A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456861, G->ad_MODEL_BRK_METAL4A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_METAL4B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456866, G->ad_MODEL_BRK_METAL4B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_METAL4C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456871, G->ad_MODEL_BRK_METAL4C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_METAL4D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456876, G->ad_MODEL_BRK_METAL4D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_METAL5) {
	}
	else if (E(G->self)->ad_brkobjects == G->QVR_GORE_SMASH_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '32 8 1'; // Blue
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456887, glm::vec3(32.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_METAL5A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456892, G->ad_MODEL_BRK_METAL5A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_METAL5B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456897, G->ad_MODEL_BRK_METAL5B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_METAL5C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456902, G->ad_MODEL_BRK_METAL5C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_METAL5D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456907, G->ad_MODEL_BRK_METAL5D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK1) {
	}
	else if (E(G->self)->ad_brkobjects == G->MG3_BASE_HEALTH_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456918, glm::vec3(16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK1A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456923, G->ad_MODEL_BRK_BRICK1A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK1B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456928, G->ad_MODEL_BRK_BRICK1B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK1C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456933, G->ad_MODEL_BRK_BRICK1C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK1D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456938, G->ad_MODEL_BRK_BRICK1D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK2) {
	}
	else if (E(G->self)->ad_brkobjects == G->ad_BMODTYPE_BRICK2)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '80 8 1'; // Green/Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456949, glm::vec3(80.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK2A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456954, G->ad_MODEL_BRK_BRICK2A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK2B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456959, G->ad_MODEL_BRK_BRICK2B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK2C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456964, G->ad_MODEL_BRK_BRICK2C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK2D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 456969, G->ad_MODEL_BRK_BRICK2D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK3) {
	}
	else if (E(G->self)->ad_brkobjects == G->VR_DUMMY_TYPES_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '48 8 1'; // Green
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 456980, glm::vec3(48.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK3A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 456985, G->ad_MODEL_BRK_BRICK3A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK3B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 456990, G->ad_MODEL_BRK_BRICK3B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK3C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 456995, G->ad_MODEL_BRK_BRICK3C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK3D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457000, G->ad_MODEL_BRK_BRICK3D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK4) {
	}
	else if (E(G->self)->ad_brkobjects == G->MG3_DEMON_DEATH9_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '0 8 1'; // Grey/White
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 457011, glm::vec3(0.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK4A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 457016, G->ad_MODEL_BRK_BRICK4A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK4B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 457021, G->ad_MODEL_BRK_BRICK4B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK4C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 457026, G->ad_MODEL_BRK_BRICK4C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK4D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457031, G->ad_MODEL_BRK_BRICK4D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK5) {
	}
	else if (E(G->self)->ad_brkobjects == G->MG3_HKNIGHT_DEATHB1_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 457042, glm::vec3(16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK5A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 457047, G->ad_MODEL_BRK_BRICK5A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK5B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 457052, G->ad_MODEL_BRK_BRICK5B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK5C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 457057, G->ad_MODEL_BRK_BRICK5C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK5D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457062, G->ad_MODEL_BRK_BRICK5D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK6) {
	}
	else if (E(G->self)->ad_brkobjects == G->ad_BMODTYPE_BRICK6)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 457073, glm::vec3(16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK6A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 457078, G->ad_MODEL_BRK_BRICK6A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK6B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 457083, G->ad_MODEL_BRK_BRICK6B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK6C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 457088, G->ad_MODEL_BRK_BRICK6C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK6D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457093, G->ad_MODEL_BRK_BRICK6D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK7) {
	}
	else if (E(G->self)->ad_brkobjects == G->AR_NAV_NEAR_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '32 8 1'; // Blue
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 457104, glm::vec3(32.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK7A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 457109, G->ad_MODEL_BRK_BRICK7A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK7B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 457114, G->ad_MODEL_BRK_BRICK7B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK7C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 457119, G->ad_MODEL_BRK_BRICK7C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK7D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457124, G->ad_MODEL_BRK_BRICK7D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK8) {
	}
	else if (E(G->self)->ad_brkobjects == G->ad_BMODTYPE_BRICK8)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Brown
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 457135, glm::vec3(16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK8A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 457140, G->ad_MODEL_BRK_BRICK8A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK8B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 457145, G->ad_MODEL_BRK_BRICK8B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK8C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 457150, G->ad_MODEL_BRK_BRICK8C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK8D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457155, G->ad_MODEL_BRK_BRICK8D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_FLESH1) {
	}
	else if (E(G->self)->ad_brkobjects == G->VR_MELEE_TIPJUMP_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '64 8 1'; // Red
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 457166, glm::vec3(64.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_FLESH1A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 457171, G->ad_MODEL_BRK_FLESH1A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_FLESH1B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 457176, G->ad_MODEL_BRK_FLESH1B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_FLESH1C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 457181, G->ad_MODEL_BRK_FLESH1C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_FLESH1D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457186, G->ad_MODEL_BRK_FLESH1D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_FLESH2) {
	}
	else if (E(G->self)->ad_brkobjects == G->IID_LAST_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '48 8 1'; // Green
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 457197, glm::vec3(48.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_FLESH2A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 457202, G->ad_MODEL_BRK_FLESH2A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_FLESH2B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 457207, G->ad_MODEL_BRK_FLESH2B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_FLESH2C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 457212, G->ad_MODEL_BRK_FLESH2C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_FLESH2D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457217, G->ad_MODEL_BRK_FLESH2D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_FLESH3) {
	}
	else if (E(G->self)->ad_brkobjects == G->VR_BURN_ON_YOU_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '168 8 1'; // Whiteish
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 457228, glm::vec3(168.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_FLESH3A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 457233, G->ad_MODEL_BRK_FLESH3A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_FLESH3B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 457238, G->ad_MODEL_BRK_FLESH3B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_FLESH3C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 457243, G->ad_MODEL_BRK_FLESH3C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_FLESH3D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457248, G->ad_MODEL_BRK_FLESH3D);
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_CERAMIC1) {
	}
	else if (E(G->self)->ad_brkobjects == G->VR_GREN_BOUNCE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '96 8 1'; // Pink/Yellow
		if ((E(G->self)->pos1.x + E(G->self)->pos1.y) == 0.0f)
		{
			QSETV3(G->self, fld::pos1, 457259, glm::vec3(96.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_GLASS3A;
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 457264, G->ad_MODEL_BRK_GLASS3A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_GLASS3B;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 457269, G->ad_MODEL_BRK_GLASS3B);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_GLASS3C;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 457274, G->ad_MODEL_BRK_GLASS3C);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_GLASS3D;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457279, G->ad_MODEL_BRK_GLASS3D);
		}
		// else {
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK1A;
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj1, 457285, G->ad_MODEL_BRK_ROCK1A);
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_EMPTY;
		if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj2, 457290, G->ad_MODEL_EMPTY);
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_EMPTY;
		if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj3, 457295, G->ad_MODEL_EMPTY);
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_EMPTY;
		if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_brkobj4, 457300, G->ad_MODEL_EMPTY);
		}
		// precache_model(self.ad_brkobj1);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_brkobj1));
	// precache_model(self.ad_brkobj2);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_brkobj2));
	// precache_model(self.ad_brkobj3);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_brkobj3));
	// precache_model(self.ad_brkobj4);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_brkobj4));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1166
void ad_breakable_defaults ()
{
	QCPP_ENTERF(9976, 7);
	int t0, t1;
	// self.waitmin = self.ad_waitmin2 = ad_FALSE;
	QSETF(G->self, fld::ad_waitmin2, 457311, 0.0f);
	QSETF(G->self, fld::waitmin, 457313, 0.0f);
	// if (self.count <= 0) self.count = ad_BREAK_DEFCOUNT;
	if (E(G->self)->count <= 0.0f)
	{
		QSETF(G->self, fld::count, 457318, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.cnt == 0) self.cnt = ad_BREAK_DEFCNT;
	if (E(G->self)->cnt == 0.0f)
	{
		QSETF(G->self, fld::cnt, 457323, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.cnt < 0) self.height = self.count;
	if (E(G->self)->cnt < 0.0f)
	{
		QSETF(G->self, fld::height, 457329, E(G->self)->count);
		// else self.height = self.count + rint(random()*self.cnt);
	}
	else
	{
		t0 = QI(E(G->self)->count);
		F(OFS_RETURN) = qbi::random();
		t0 = QI(QF(t0) + qbi::rint(F(OFS_RETURN) * E(G->self)->cnt));
		QSETF(G->self, fld::height, 457338, QF(t0));
		// self.count = self.height;
	}
	t1 = QCPP_ADDRESS(G->self, fld::count, 457341);
	QCPP_STOREP(t1, QI(E(G->self)->height));
	// if (self.ad_brktrigjump != 0 || self.ad_brktrigmissile != 0 || self.health < 0)
	t0 = QI(E(G->self)->ad_brktrigjump != 0.0f);
	if (!t0)
	{
		t1 = QI(E(G->self)->ad_brktrigmissile != 0.0f);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(E(G->self)->health < 0.0f);
	}
	if (QF(t0) || QF(t1))
	{
		// self.spawnflags = self.spawnflags | ad_BREAK_NOSHOOT;
		QSETF(G->self, fld::spawnflags, 457356, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
	}
	// if (self.health == 0) self.health = 1;
	if (E(G->self)->health == 0.0f)
	{
		QSETF(G->self, fld::health, 457361, 1.0f);
	}
	// if (self.spawnflags & ad_BREAK_DAMAGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (self.dmg <= 0) self.dmg = 2;
		if (E(G->self)->dmg <= 0.0f)
		{
			QSETF(G->self, fld::dmg, 457370, 2.0f);
		}
		// else if (self.spawnflags & ad_BREAK_EXPLOSION) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.dmg <= 0) self.dmg = ad_DAMAGE_MONROCKET;
		if (E(G->self)->dmg <= 0.0f)
		{
			QSETF(G->self, fld::dmg, 457380, G->IID_ANTIGRAV_);
		}
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 100';
	}
	if (qvnot(E(G->self)->ad_brkvelbase))
	{
		QSETV3(G->self, fld::ad_brkvelbase, 457385, glm::vec3(50.0f, 50.0f, 100.0f));
	}
	// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 150';
	if (qvnot(E(G->self)->ad_brkveladd))
	{
		QSETV3(G->self, fld::ad_brkveladd, 457390, glm::vec3(100.0f, 100.0f, 150.0f));
	}
	// if (self.ad_brkavel <= 0) self.ad_brkavel = 200;
	if (E(G->self)->ad_brkavel <= 0.0f)
	{
		QSETF(G->self, fld::ad_brkavel, 457395, 200.0f);
	}
	// if (self.ad_brkfade <= 0) self.ad_brkfade = 4;
	if (E(G->self)->ad_brkfade <= 0.0f)
	{
		QSETF(G->self, fld::ad_brkfade, 457400, 4.0f);
	}
	// if (self.angles_y && self.ad_classtype != ad_CT_FUNCBREAKMDL) {
	t0 = QI(E(G->self)->angles.y);
	t1 = QI(QF(t0) != 0.0f);
	if (t1)
	{
		t1 = QI(E(G->self)->ad_classtype != G->ad_CT_FUNCBREAKMDL);
	}
	if (QF(t0) && QF(t1))
	{
		// self.movedir_y = self.angles_y;
		QSETF(G->self, fld::movedir_y, 457410, E(G->self)->angles.y);
		// self.spawnflags = self.spawnflags | ad_BREAK_MOVEDIR;
		QSETF(G->self, fld::spawnflags, 457414, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	}
	// self.mangle = self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 457416, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::mangle, 457418, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.velocity = self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 457420, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity_x, 457422, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.delay = 0;
	QSETF(G->self, fld::delay, 457424, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1220
void ad_funcbreakable_damageon ()
{
	QCPP_ENTERF(9977, 7);
	// self.takedamage = ad_DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 457427, G->TRUE_);
	// self.ad_th_pain = ad_funcbreakable_pain;
	QSETI(G->self, fld::ad_th_pain, 457429, G->ad_funcbreakable_pain);
	// self.ad_th_die = ad_funcbreakable_death;
	QSETI(G->self, fld::ad_th_die, 457431, G->ad_funcbreakable_death);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1228
void ad_breakable_trigger_touch ()
{
	QCPP_ENTERF(9978, 4);
	// { if (other.flags & ad_FL_CLIENT) dprint("Client "); };
	if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67383, "Client "));
	}
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1232
void ad_breakable_trigger_field (int ad_targ)
{
	QCPP_ENTERF(9979, 1);
	// ad_targ.ad_trigger_field = spawn();
	QBUILTIN(qb::spawn);
	QSETI(ad_targ, fld::ad_trigger_field, 457442, I(OFS_RETURN));
	// ad_targ.ad_trigger_field.ad_classtype = ad_CT_TEMPTRIG;
	QSETF(E(ad_targ)->ad_trigger_field, fld::ad_classtype, 457445, G->ad_CT_TEMPTRIG);
	// ad_targ.ad_trigger_field.movetype = ad_MOVETYPE_NONE;
	QSETF(E(ad_targ)->ad_trigger_field, fld::movetype, 457448, 0.0f);
	// ad_targ.ad_trigger_field.solid = ad_SOLID_TRIGGER;
	QSETF(E(ad_targ)->ad_trigger_field, fld::solid, 457451, G->TRUE_);
	// ad_targ.ad_trigger_field.owner = ad_targ;
	QSETI(E(ad_targ)->ad_trigger_field, fld::owner, 457454, ad_targ);
	// ad_targ.ad_trigger_field.touch = ad_breakable_trigger_touch;
	QSETI(E(ad_targ)->ad_trigger_field, fld::touch, 457457, G->ad_breakable_trigger_touch);
	// setsize(ad_targ.ad_trigger_field, ad_targ.ad_bbmins, ad_targ.ad_bbmaxs);
	QBUILTIN(qb::setsize, QF(E(ad_targ)->ad_trigger_field), E(ad_targ)->ad_bbmins, E(ad_targ)->ad_bbmaxs);
	// setorigin(ad_targ.ad_trigger_field, ad_targ.origin);
	QBUILTIN(qb::setorigin, QF(E(ad_targ)->ad_trigger_field), E(ad_targ)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1245
void ad_breakable_on ()
{
	QCPP_ENTERF(9980, 5);
	int t0;
	// self.use = ad_SUB_Null;
	QSETI(G->self, fld::use, 457467, G->ad_SUB_Null);
	// if (self.ad_bsporigin) {
	if (E(G->self)->ad_bsporigin != 0.0f)
	{
		// self.solid = ad_SOLID_BSP;
		QSETF(G->self, fld::solid, 457472, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 457474, G->AID_PLASMA_);
		// setmodel (self, self.model);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
		// setorigin (self, self.origin);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
		// setsize (self, self.mins , self.maxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 457487, I(OFS_RETURN));
		// self.ad_attachment.origin = ad_bmodel_origin(self);
		t0 = E(G->self)->ad_attachment;
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(t0, fld::origin, 457492, QV(OFS_RETURN));
		// setorigin(self.ad_attachment, self.ad_attachment.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(E(G->self)->ad_attachment)->origin);
		// else {
		// self.solid = ad_SOLID_BBOX;
	}
	else
	{
		QSETF(G->self, fld::solid, 457499, G->VR_ATT_DAGGER_);
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 457501, 0.0f);
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// setorigin (self, self.origin);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
		// setsize (self, self.ad_bbmins , self.ad_bbmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		// self.angles = self.pos2;
		QSETV3(G->self, fld::angles, 457514, E(G->self)->pos2);
		// self.skin = self.ad_exactskin;
		QSETF(G->self, fld::skin, 457517, E(G->self)->ad_exactskin);
		// if (self.ad_brkmdltype < 10) self.frame = self.ad_brkmdltype;
		if (E(G->self)->ad_brkmdltype < 10.0f)
		{
			QSETF(G->self, fld::frame, 457523, E(G->self)->ad_brkmdltype);
			// else self.frame = 0;
		}
		else
		{
			QSETF(G->self, fld::frame, 457526, 0.0f);
			// self.ad_attachment = self;
		}
		QSETI(G->self, fld::ad_attachment, 457528, G->self);
		// if (self.spawnflags & ad_BREAK_NOSHOOT) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.takedamage = ad_DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 457534, 0.0f);
		// self.ad_th_pain = ad_SUB_Null_pain;
		QSETI(G->self, fld::ad_th_pain, 457536, G->ad_SUB_Null_pain);
		// self.ad_th_die = ad_SUB_Null;
		QSETI(G->self, fld::ad_th_die, 457538, G->ad_SUB_Null);
		// else {
		// if (self.ad_brkdelaydamage > 0) {
	}
	else
	{
		if (E(G->self)->ad_brkdelaydamage > 0.0f)
		{
			// self.takedamage = ad_DAMAGE_NO;
			QSETF(G->self, fld::takedamage, 457544, 0.0f);
			// self.ad_th_pain = ad_SUB_Null_pain;
			QSETI(G->self, fld::ad_th_pain, 457546, G->ad_SUB_Null_pain);
			// self.ad_th_die = ad_SUB_Null;
			QSETI(G->self, fld::ad_th_die, 457548, G->ad_SUB_Null);
			// self.think = ad_funcbreakable_damageon;
			QSETI(G->self, fld::think, 457550, G->ad_funcbreakable_damageon);
			// self.nextthink = self.ad_waitmin2 = time + self.ad_brkdelaydamage;
			t0 = QI(G->time + E(G->self)->ad_brkdelaydamage);
			QSETF(G->self, fld::ad_waitmin2, 457554, QF(t0));
			QSETF(G->self, fld::nextthink, 457556, QF(t0));
			// else {
			// self.takedamage = ad_DAMAGE_YES;
		}
		else
		{
			QSETF(G->self, fld::takedamage, 457559, G->TRUE_);
			// self.ad_th_pain = ad_funcbreakable_pain;
			QSETI(G->self, fld::ad_th_pain, 457561, G->ad_funcbreakable_pain);
			// self.ad_th_die = ad_funcbreakable_death;
			QSETI(G->self, fld::ad_th_die, 457563, G->ad_funcbreakable_death);
			// self.ad_bleedcolour = self.pos1_x;
		}
		QSETF(G->self, fld::ad_bleedcolour, 457566, E(G->self)->pos1.x);
		// if (self.ad_bsporigin) self.oldorigin = ad_bmodel_origin(self);
		if (E(G->self)->ad_bsporigin != 0.0f)
		{
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
			QSETV3(G->self, fld::oldorigin, 457573, QV(OFS_RETURN));
			// else self.oldorigin = self.origin;
		}
		else
		{
			QSETV3(G->self, fld::oldorigin, 457577, E(G->self)->origin);
			// self.use = ad_funcbreakable_use;
		}
	}
	QSETI(G->self, fld::use, 457579, G->ad_funcbreakable_use);
	// if (self.ad_brktrigjump) self.touch = ad_funcbreakable_touch;
	if (E(G->self)->ad_brktrigjump != 0.0f)
	{
		QSETI(G->self, fld::touch, 457584, G->ad_funcbreakable_touch);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1321
void ad_func_breakable ()
{
	QCPP_ENTERF(9981, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.style < ad_BTYPE_ROCK || self.style > ad_BTYPE_MAX) self.style = ad_BTYPE_ROCK;
	if (E(G->self)->style < G->TRUE_ || E(G->self)->style > G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QSETF(G->self, fld::style, 457598, G->TRUE_);
	}
	// ad_breakable_cache();
	qc::ad_breakable_cache();
	// ad_breakable_defaults();
	qc::ad_breakable_defaults();
	// if (self.targetname == "" && self.spawnflags & ad_BREAK_NOSHOOT) {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")) && (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_))
	{
		// if (self.ad_brktrigjump != 0 || self.ad_brktrigmissile != 0) {
		if (E(G->self)->ad_brktrigjump != 0.0f || E(G->self)->ad_brktrigmissile != 0.0f)
		{
			// dprint("\b[BRKMDL]\b trigger jump/missile exception!\n");
			QBUILTIN(qb::dprint, QSTR(67384, "........ trigger jump/missile exception!\n"));
			// else {
			// dprint("\b[BRKMDL]\b Cannot be triggered or shoot, removed\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67385, "........ Cannot be triggered or shoot, removed\n"));
			// setmodel (self, self.model); // set size and link into world
			QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
			// setorigin (self, self.origin);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
			// setsize (self, self.mins , self.maxs);
			QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
			// self.oldorigin = ad_bmodel_origin(self);
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
			QSETV3(G->self, fld::oldorigin, 457633, QV(OFS_RETURN));
			// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
			// dprint("\b[BRKMDL]\b Origin - ");
			QBUILTIN(qb::dprint, QSTR(67386, "........ Origin - "));
			// dprint(vtos(self.oldorigin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->oldorigin));
			// dprint("\n");
			QBUILTIN(qb::dprint, QSTR(53510, "\n"));
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
			// self.ad_classtype = ad_CT_FUNCBREAK;
		}
	}
	QSETF(G->self, fld::ad_classtype, 457649, G->ad_CT_FUNCBREAK);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	QSETF(G->self, fld::ad_classgroup, 457651, G->ad_CG_BREAKABLE);
	// self.ad_bsporigin = ad_TRUE;  // bmodel origin 0,0,0
	QSETF(G->self, fld::ad_bsporigin, 457653, G->TRUE_);
	// self.wait = -1;    // Always work once, cannot unbreak
	QSETF(G->self, fld::wait, 457655, -1.0f);
	// if (self.spawnflags & ad_BREAK_STARTOFF) self.use = ad_breakable_on;
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETI(G->self, fld::use, 457661, G->ad_breakable_on);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_breakable_on();
	qc::ad_breakable_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1366
void ad_func_breakable_spawner ()
{
	QCPP_ENTERF(9982, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[BRKTRIG]\b Missing targetname\n");
		QBUILTIN(qb::dprint, QSTR(67387, "......... Missing targetname\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.style < ad_BTYPE_ROCK || self.style > ad_BTYPE_MAX) self.style = ad_BTYPE_ROCK;
	t0 = QI(E(G->self)->style < G->TRUE_);
	if (!t0)
	{
		t1 = E(G->self)->style > G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::style, 457684, G->TRUE_);
	}
	// ad_breakable_cache();
	qc::ad_breakable_cache();
	// ad_breakable_defaults();
	qc::ad_breakable_defaults();
	// self.ad_classtype = ad_CT_FUNCBREAKSPN;
	QSETF(G->self, fld::ad_classtype, 457688, G->ad_CT_FUNCBREAKSPN);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	QSETF(G->self, fld::ad_classgroup, 457690, G->ad_CG_BREAKABLE);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 457692, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 457694, 0.0f);
	// if (self.ad_brkvol_x < 8) self.ad_brkvol_x = 8;
	if (E(G->self)->ad_brkvol.x < 8.0f)
	{
		QSETF(G->self, fld::ad_brkvol_x, 457699, 8.0f);
	}
	// if (self.ad_brkvol_y < 8) self.ad_brkvol_y = 8;
	if (E(G->self)->ad_brkvol.y < 8.0f)
	{
		QSETF(G->self, fld::ad_brkvol_y, 457704, 8.0f);
	}
	// if (self.ad_brkvol_z < 8) self.ad_brkvol_z = 8;
	if (E(G->self)->ad_brkvol.z < 8.0f)
	{
		QSETF(G->self, fld::ad_brkvol_z, 457709, 8.0f);
	}
	// self.ad_exactskin = self.ad_brkmdltype = 0;
	QSETF(G->self, fld::ad_brkmdltype, 457711, 0.0f);
	QSETF(G->self, fld::ad_exactskin, 457713, 0.0f);
	// self.ad_attachment = self;
	QSETI(G->self, fld::ad_attachment, 457715, G->self);
	// self.use = ad_funcbreakable_use;
	QSETI(G->self, fld::use, 457717, G->ad_funcbreakable_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1415
void ad_breakable_wall_state ()
{
	QCPP_ENTERF(9983, 3);
	// if (self.state == ad_STATE_ENABLED) {
	if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		// if (self.spawnflags & ad_BREAKWALL_SOLID) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.solid = ad_SOLID_BSP;
			QSETF(G->self, fld::solid, 457727, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.movetype = ad_MOVETYPE_PUSH;
			QSETF(G->self, fld::movetype, 457729, G->AID_PLASMA_);
			// else {
			// self.solid = ad_SOLID_NOT;
		}
		else
		{
			QSETF(G->self, fld::solid, 457732, 0.0f);
			// self.movetype = ad_MOVETYPE_NONE;
			QSETF(G->self, fld::movetype, 457734, 0.0f);
			// setmodel (self, self.mdl);
		}
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// };
		QCPP_LEAVE(); return;
	}
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 457740, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 457742, 0.0f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 457744, 0.0f);
	// self.model = "";
	QSETI(G->self, fld::model, 457746, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1442
void ad_breakable_wall_use ()
{
	QCPP_ENTERF(9984, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
	if (E(G->self)->wait < 0.0f)
	{
		QSETF(G->self, fld::ad_attack_finished, 457761, G->ad_LARGE_TIMER);
	}
	// if (self.state == ad_STATE_ENABLED) self.state = ad_STATE_DISABLED;
	if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		QSETF(G->self, fld::state, 457766, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else self.state = ad_STATE_ENABLED;
	}
	else
	{
		QSETF(G->self, fld::state, 457769, G->AID_LAVA_NAILS_);
		// ad_breakable_wall_state();
	}
	qc::ad_breakable_wall_state();
	// if (self.spawnflags & ad_BREAKWALL_FADEOUT && self.state == ad_STATE_ENABLED) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->state == G->AID_LAVA_NAILS_;
	}
	if (t0 && t1)
	{
		// self.nextthink = time + self.waitmin + random()*self.waitmin;
		t0 = G->time + E(G->self)->waitmin;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->waitmin);
		QSETF(G->self, fld::nextthink, 457786, t0);
		// self.think = ad_breakable_remove;
		QSETI(G->self, fld::think, 457788, G->ad_breakable_remove);
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 457790, 0.0f);
		// self.solid = ad_SOLID_BBOX;
		QSETF(G->self, fld::solid, 457792, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1469
void ad_func_breakable_wall ()
{
	QCPP_ENTERF(9985, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_FUNCBREAKWALL;
	QSETF(G->self, fld::ad_classtype, 457799, G->ad_CT_FUNCBREAKWALL);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	QSETF(G->self, fld::ad_classgroup, 457801, G->ad_CG_BREAKABLE);
	// self.ad_bsporigin = ad_TRUE;  // bmodel origin 0,0,0
	QSETF(G->self, fld::ad_bsporigin, 457803, G->TRUE_);
	// self.angles = '0 0 0';  // Stop model twisting
	QSETV3(G->self, fld::angles, 457805, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;  // Save for later
	QSETI(G->self, fld::mdl, 457808, E(G->self)->model);
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 457814, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 457816, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// if (self.spawnflags & ad_BREAKWALL_FADEOUT) self.wait = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::wait, 457825, -1.0f);
	}
	// if (!self.waitmin) self.waitmin = 4;
	if (!QI(E(G->self)->waitmin))
	{
		QSETF(G->self, fld::waitmin, 457829, 4.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 457834, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_breakable_wall_use;
	QSETI(G->self, fld::ad_estate_use, 457836, G->ad_breakable_wall_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 457838, G->TRUE_);
	// if (self.spawnflags & ad_BREAKWALL_START_ON) self.state = ad_STATE_ENABLED;
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETF(G->self, fld::state, 457844, G->AID_LAVA_NAILS_);
		// else self.state = ad_STATE_DISABLED;
	}
	else
	{
		QSETF(G->self, fld::state, 457847, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_breakable_wall_state();
	}
	qc::ad_breakable_wall_state();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1518
void ad_trig_monbreak_delay ()
{
	QCPP_ENTERF(9986, 3);
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// self.owner = find(world,targetname,self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::owner, 457858, I(OFS_RETURN));
		// if (self.owner.ad_classtype == ad_CT_FUNCBREAK) {
		if (E(E(G->self)->owner)->ad_classtype == G->ad_CT_FUNCBREAK)
		{
			// self.owner.ad_activate = self;
			QSETI(E(G->self)->owner, fld::ad_activate, 457865, G->self);
			// self = self.owner;
			G->self = E(G->self)->owner;
			// self.use();
			QCALLD(E(G->self)->use);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1533
void ad_trig_monbreak_use ()
{
	QCPP_ENTERF(9987, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 457880, G->ad_LARGE_TIMER);
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		// self.enemy = find(world,targetname,self.ad_target2);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
		QSETI(G->self, fld::enemy, 457889, I(OFS_RETURN));
		// if (self.enemy.flags & ad_FL_MONSTER) {
		if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (self.spawnflags & ad_MONTRIG_WAKEUPANIM) self.enemy.ad_wakeuptrigger = ad_TRUE;
			if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				QSETF(E(G->self)->enemy, fld::ad_wakeuptrigger, 457901, G->TRUE_);
			}
			// ad_trigger_ent(self.enemy, other);
			qc::ad_trigger_ent(QI(QF(E(G->self)->enemy)), G->other);
		}
		// if (self.spawnflags & ad_MONTRIG_NODELAY) ad_trig_monbreak_delay();
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		qc::ad_trig_monbreak_delay();
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.wait;
	QSETF(G->self, fld::nextthink, 457914, G->time + E(G->self)->wait);
	// self.think = ad_trig_monbreak_delay;
	QSETI(G->self, fld::think, 457916, G->ad_trig_monbreak_delay);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1561
void ad_trigger_monsterbreak ()
{
	QCPP_ENTERF(9988, 7);
	// self.ad_classtype = ad_CT_TRIGMONBREAK;
	QSETF(G->self, fld::ad_classtype, 457919, G->ad_CT_TRIGMONBREAK);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	QSETF(G->self, fld::ad_classgroup, 457921, G->ad_CG_BREAKABLE);
	// if (self.wait <= 0) self.wait = 0.2;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 457926, 0.200000003f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 457931, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trig_monbreak_use;
	QSETI(G->self, fld::ad_estate_use, 457933, G->ad_trig_monbreak_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 457935, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1614
void ad_func_breakable_ceramic_model ()
{
	QCPP_ENTERF(9989, 10);
	int t0;
	// self.ad_classtype = ad_CT_FUNCBREAKMDL;
	QSETF(G->self, fld::ad_classtype, 457938, G->ad_CT_FUNCBREAKMDL);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	QSETF(G->self, fld::ad_classgroup, 457940, G->ad_CG_BREAKABLE);
	// self.style = ad_BTYPE_CERAMIC;
	QSETF(G->self, fld::style, 457942, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_brkobjects = ad_BMODTYPE_CUSTOM;
	QSETF(G->self, fld::ad_brkobjects, 457944, G->AID_LAVA_NAILS_);
	// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '168 8 1'; // Whiteish
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::pos1, 457950, glm::vec3(168.0f, 8.0f, 1.0f));
	}
	// if (self.ad_exactskin <= 0) self.ad_exactskin = 0;
	if (E(G->self)->ad_exactskin <= 0.0f)
	{
		QSETF(G->self, fld::ad_exactskin, 457955, 0.0f);
	}
	// self.skin = self.ad_exactskin;
	QSETF(G->self, fld::skin, 457958, E(G->self)->ad_exactskin);
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 457966, F(OFS_RETURN));
	}
	// self.pos2 = self.angles; // Save for later
	QSETV3(G->self, fld::pos2, 457969, E(G->self)->angles);
	// self.wait = -1;    // Only break once
	QSETF(G->self, fld::wait, 457971, -1.0f);
	// if (self.ad_brkpuff < 1) self.ad_brkpuff = 0;
	if (E(G->self)->ad_brkpuff < 1.0f)
	{
		QSETF(G->self, fld::ad_brkpuff, 457976, 0.0f);
		// else self.ad_brkpuff = 1;
	}
	else
	{
		QSETF(G->self, fld::ad_brkpuff, 457979, 1.0f);
		// ad_breakable_cache();
	}
	qc::ad_breakable_cache();
	// ad_breakable_defaults();
	qc::ad_breakable_defaults();
	// if (self.spawnflags & ad_BREAK_STARTOFF) self.use = ad_breakable_on;
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETI(G->self, fld::use, 457987, G->ad_breakable_on);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_breakable_on();
	qc::ad_breakable_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1646
void ad_misc_breakable_vase1 ()
{
	QCPP_ENTERF(9990, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.mdl == "") self.mdl = "progs/brk_vase1.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 457995, QSTR(67388, "progs/brk_vase1.mdl"));
	}
	// precache_model(self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.ad_brkobj1 == "") self.ad_brkobj1 = "progs/brk_vase1part1.mdl";
	if (QCPP_SEQ(E(G->self)->ad_brkobj1, QSTR(53425, "")))
	{
		QSETI(G->self, fld::ad_brkobj1, 458002, QSTR(67389, "progs/brk_vase1part1.mdl"));
	}
	// if (self.ad_brkobj2 == "") self.ad_brkobj2 = "progs/brk_vase1part2.mdl";
	if (QCPP_SEQ(E(G->self)->ad_brkobj2, QSTR(53425, "")))
	{
		QSETI(G->self, fld::ad_brkobj2, 458007, QSTR(67390, "progs/brk_vase1part2.mdl"));
	}
	// if (self.ad_brkobj3 == "") self.ad_brkobj3 = "progs/brk_vase1part3.mdl";
	if (QCPP_SEQ(E(G->self)->ad_brkobj3, QSTR(53425, "")))
	{
		QSETI(G->self, fld::ad_brkobj3, 458012, QSTR(67391, "progs/brk_vase1part3.mdl"));
	}
	// if (self.ad_brkobj4 == "") self.ad_brkobj4 = "progs/brk_vase1part4.mdl";
	if (QCPP_SEQ(E(G->self)->ad_brkobj4, QSTR(53425, "")))
	{
		QSETI(G->self, fld::ad_brkobj4, 458017, QSTR(67392, "progs/brk_vase1part4.mdl"));
	}
	// if (self.ad_brkmdltype <= 0) self.ad_brkmdltype = 0;
	if (E(G->self)->ad_brkmdltype <= 0.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458022, 0.0f);
	}
	// if (self.ad_brkmdltype == 2 || self.ad_brkmdltype == 3) {
	t0 = QI(E(G->self)->ad_brkmdltype == 2.0f);
	if (!t0)
	{
		t1 = E(G->self)->ad_brkmdltype == 3.0f;
	}
	if (QF(t0) || t1)
	{
		// self.ad_bbmins = '-16 -16 -16';
		QSETV3(G->self, fld::ad_bbmins, 458031, glm::vec3(-16.0f, -16.0f, -16.0f));
		// self.ad_bbmaxs = '16 16 24';
		QSETV3(G->self, fld::ad_bbmaxs, 458033, glm::vec3(16.0f, 16.0f, 24.0f));
		// self.ad_brkvol = '32 32 40';
		QSETV3(G->self, fld::ad_brkvol_x, 458035, glm::vec3(32.0f, 32.0f, 40.0f));
		// else {
		// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-8 -8 -16';
	}
	else
	{
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
		if (t0)
		{
			QSETV3(G->self, fld::ad_bbmins, 458042, glm::vec3(-8.0f, -8.0f, -16.0f));
		}
		// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '8 8 16';
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmaxs) != 0.0f);
		if (t0)
		{
			QSETV3(G->self, fld::ad_bbmaxs, 458048, glm::vec3(8.0f, 8.0f, 16.0f));
		}
		// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '16 16 32';
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_brkvol) != 0.0f);
		if (t0)
		{
			QSETV3(G->self, fld::ad_brkvol_x, 458054, glm::vec3(16.0f, 16.0f, 32.0f));
		}
		// ad_func_breakable_ceramic_model();
	}
	qc::ad_func_breakable_ceramic_model();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1676
void ad_func_breakable_vase ()
{
	QCPP_ENTERF(9991, 1);
	// void() ad_func_breakable_vase = { ad_misc_breakable_vase1(); };
	QCPP_CALL(458058, 0, qct::ad_misc_breakable_vase1);
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1680
void ad_misc_breakable_pot_setup ()
{
	QCPP_ENTERF(9992, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_brkmdltype == -1) self.ad_brkmdltype = rint(11+(random()*3.5));
	if (E(G->self)->ad_brkmdltype == -1.0f)
	{
		t0 = qbi::random() * 3.5f;
		F(OFS_RETURN) = qbi::rint(11.0f + t0);
		QSETF(G->self, fld::ad_brkmdltype, 458067, F(OFS_RETURN));
	}
	// if (self.ad_brkmdltype < -1) self.ad_brkmdltype = rint(21+(random()*3.5));
	if (E(G->self)->ad_brkmdltype < -1.0f)
	{
		t0 = qbi::random() * 3.5f;
		F(OFS_RETURN) = qbi::rint(21.0f + t0);
		QSETF(G->self, fld::ad_brkmdltype, 458076, F(OFS_RETURN));
	}
	// if (self.ad_brkmdltype < 11) self.ad_brkmdltype = 11;
	if (E(G->self)->ad_brkmdltype < 11.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458081, 11.0f);
		// else if (self.ad_brkmdltype > 25) self.ad_brkmdltype = 25;
	}
	else if (E(G->self)->ad_brkmdltype > 25.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458087, 25.0f);
		// else if (self.ad_brkmdltype > 15 && self.ad_brkmdltype < 21) self.ad_brkmdltype = 15;
	}
	else
	{
		t0 = E(G->self)->ad_brkmdltype > 15.0f;
		if (QI(t0))
		{
			t1 = E(G->self)->ad_brkmdltype < 21.0f;
		}
		if (t0 && t1)
		{
			QSETF(G->self, fld::ad_brkmdltype, 458097, 15.0f);
		}
		// if (self.ad_brkmdltype == 11) self.mdl = "progs/brk_pot1a.mdl";
	}
	switch (qcpp_case(E(G->self)->ad_brkmdltype))
	{
	case 11:
		QSETI(G->self, fld::mdl, 458102, QSTR(67399, "progs/brk_pot1a.mdl"));
		// else if (self.ad_brkmdltype == 12) self.mdl = "progs/brk_pot1b.mdl";
		break;
	case 12:
		QSETI(G->self, fld::mdl, 458108, QSTR(67400, "progs/brk_pot1b.mdl"));
		// else if (self.ad_brkmdltype == 13) self.mdl = "progs/brk_pot1c.mdl";
		break;
	case 13:
		QSETI(G->self, fld::mdl, 458114, QSTR(67401, "progs/brk_pot1c.mdl"));
		// else if (self.ad_brkmdltype == 14) self.mdl = "progs/brk_pot1d.mdl";
		break;
	case 14:
		QSETI(G->self, fld::mdl, 458120, QSTR(67402, "progs/brk_pot1d.mdl"));
		// else if (self.ad_brkmdltype == 15) self.mdl = "progs/brk_pot1aflr.mdl";
		break;
	case 15:
		QSETI(G->self, fld::mdl, 458126, QSTR(67403, "progs/brk_pot1aflr.mdl"));
		// else if (self.ad_brkmdltype == 21) self.mdl = "progs/brk_pot2a.mdl";
		break;
	case 21:
		QSETI(G->self, fld::mdl, 458132, QSTR(67404, "progs/brk_pot2a.mdl"));
		// else if (self.ad_brkmdltype == 22) self.mdl = "progs/brk_pot2b.mdl";
		break;
	case 22:
		QSETI(G->self, fld::mdl, 458138, QSTR(67405, "progs/brk_pot2b.mdl"));
		// else if (self.ad_brkmdltype == 23) self.mdl = "progs/brk_pot2c.mdl";
		break;
	case 23:
		QSETI(G->self, fld::mdl, 458144, QSTR(67406, "progs/brk_pot2c.mdl"));
		// else if (self.ad_brkmdltype == 24) self.mdl = "progs/brk_pot2d.mdl";
		break;
	case 24:
		QSETI(G->self, fld::mdl, 458150, QSTR(67407, "progs/brk_pot2d.mdl"));
		// else if (self.ad_brkmdltype == 25) self.mdl = "progs/brk_pot2aflr.mdl";
		break;
	case 25:
		QSETI(G->self, fld::mdl, 458156, QSTR(67408, "progs/brk_pot2aflr.mdl"));
		break;
	}
	// precache_model(self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.ad_brkmdltype == 11 || self.ad_brkmdltype == 21) {
	t0 = E(G->self)->ad_brkmdltype == 11.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->ad_brkmdltype == 21.0f;
	}
	if (t0 || t1)
	{
		// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-16 -16 -16';
		t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::ad_bbmins, 458171, glm::vec3(-16.0f, -16.0f, -16.0f));
		}
		// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '16 16 32';
		t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmaxs) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::ad_bbmaxs, 458177, glm::vec3(16.0f, 16.0f, 32.0f));
		}
		// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '32 32 48';
		t0 = qc::ad_CheckZeroVector(E(G->self)->ad_brkvol) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::ad_brkvol_x, 458183, glm::vec3(32.0f, 32.0f, 48.0f));
		}
		// else if (self.ad_brkmdltype == 12 || self.ad_brkmdltype == 22) {
	}
	else
	{
		t0 = E(G->self)->ad_brkmdltype == 12.0f;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_brkmdltype == 22.0f;
		}
		if (t0 || t1)
		{
			// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-10 -10 -16';
			t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f;
			if (QI(t0))
			{
				QSETV3(G->self, fld::ad_bbmins, 458197, glm::vec3(-10.0f, -10.0f, -16.0f));
			}
			// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '10 10 16';
			t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmaxs) != 0.0f;
			if (QI(t0))
			{
				QSETV3(G->self, fld::ad_bbmaxs, 458203, glm::vec3(10.0f, 10.0f, 16.0f));
			}
			// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '20 20 32';
			t0 = qc::ad_CheckZeroVector(E(G->self)->ad_brkvol) != 0.0f;
			if (QI(t0))
			{
				QSETV3(G->self, fld::ad_brkvol_x, 458209, glm::vec3(20.0f, 20.0f, 32.0f));
			}
			// else if (self.ad_brkmdltype == 13 || self.ad_brkmdltype == 23) {
		}
		else
		{
			t0 = E(G->self)->ad_brkmdltype == 13.0f;
			if (!QI(t0))
			{
				t1 = E(G->self)->ad_brkmdltype == 23.0f;
			}
			if (t0 || t1)
			{
				// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-16 -16 -16';
				t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f;
				if (QI(t0))
				{
					QSETV3(G->self, fld::ad_bbmins, 458223, glm::vec3(-16.0f, -16.0f, -16.0f));
				}
				// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '16 16 32';
				t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmaxs) != 0.0f;
				if (QI(t0))
				{
					QSETV3(G->self, fld::ad_bbmaxs, 458229, glm::vec3(16.0f, 16.0f, 32.0f));
				}
				// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '32 32 48';
				t0 = qc::ad_CheckZeroVector(E(G->self)->ad_brkvol) != 0.0f;
				if (QI(t0))
				{
					QSETV3(G->self, fld::ad_brkvol_x, 458235, glm::vec3(32.0f, 32.0f, 48.0f));
				}
				// else if (self.ad_brkmdltype == 14 || self.ad_brkmdltype == 24) {
			}
			else
			{
				t0 = E(G->self)->ad_brkmdltype == 14.0f;
				if (!QI(t0))
				{
					t1 = E(G->self)->ad_brkmdltype == 24.0f;
				}
				if (t0 || t1)
				{
					// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-12 -12 -16';
					t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f;
					if (QI(t0))
					{
						QSETV3(G->self, fld::ad_bbmins, 458249, glm::vec3(-12.0f, -12.0f, -16.0f));
					}
					// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '12 12 32';
					t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmaxs) != 0.0f;
					if (QI(t0))
					{
						QSETV3(G->self, fld::ad_bbmaxs, 458255, glm::vec3(12.0f, 12.0f, 32.0f));
					}
					// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '24 24 48';
					t0 = qc::ad_CheckZeroVector(E(G->self)->ad_brkvol) != 0.0f;
					if (QI(t0))
					{
						QSETV3(G->self, fld::ad_brkvol_x, 458261, glm::vec3(24.0f, 24.0f, 48.0f));
					}
					// else if (self.ad_brkmdltype == 15 || self.ad_brkmdltype == 25) {
				}
				else
				{
					if (E(G->self)->ad_brkmdltype == 15.0f || E(G->self)->ad_brkmdltype == 25.0f)
					{
						// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
						if (E(G->self)->angles.y <= 0.0f)
						{
							F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
							QSETF(G->self, fld::angles_y, 458277, F(OFS_RETURN));
						}
						// self.ad_bbmins = ad_mathlib_vectorotateZ('-20 -12 -16', self.angles_y);
						QSETV(OFS_RETURN, qc::ad_mathlib_vectorotateZ(glm::vec3(-20.0f, -12.0f, -16.0f), E(G->self)->angles.y));
						QSETV3(G->self, fld::ad_bbmins, 458282, QV(OFS_RETURN));
						// if (self.ad_bbmins_x > -16) self.ad_bbmins_x = -16;
						if (E(G->self)->ad_bbmins.x > -16.0f)
						{
							QSETF(G->self, fld::ad_bbmins, 458287, -16.0f);
						}
						// if (self.ad_bbmins_y > -16) self.ad_bbmins_y = -16;
						if (E(G->self)->ad_bbmins.y > -16.0f)
						{
							QSETF(G->self, fld::ad_bbmins_y, 458292, -16.0f);
						}
						// self.ad_bbmaxs = ad_mathlib_vectorotateZ('20 12 12', self.angles_y);
						QSETV(OFS_RETURN, qc::ad_mathlib_vectorotateZ(glm::vec3(20.0f, 12.0f, 12.0f), E(G->self)->angles.y));
						QSETV3(G->self, fld::ad_bbmaxs, 458297, QV(OFS_RETURN));
						// if (self.ad_bbmaxs_x < 16) self.ad_bbmaxs_x = 16;
						if (E(G->self)->ad_bbmaxs.x < 16.0f)
						{
							QSETF(G->self, fld::ad_bbmaxs, 458302, 16.0f);
						}
						// if (self.ad_bbmaxs_y < 16) self.ad_bbmaxs_y = 16;
						if (E(G->self)->ad_bbmaxs.y < 16.0f)
						{
							QSETF(G->self, fld::ad_bbmaxs_y, 458307, 16.0f);
						}
						// if (self.ad_brkmdltype == 25) self.ad_bbmaxs_z = 8;
						if (E(G->self)->ad_brkmdltype == 25.0f)
						{
							QSETF(G->self, fld::ad_bbmaxs_z, 458312, 8.0f);
						}
						// self.ad_brkvol = '32 32 32';
						QSETV3(G->self, fld::ad_brkvol_x, 458314, glm::vec3(32.0f, 32.0f, 32.0f));
					}
					// if (self.ad_brkmdltype >= 11 && self.ad_brkmdltype <= 15) {
				}
			}
		}
	}
	if (E(G->self)->ad_brkmdltype >= 11.0f && E(G->self)->ad_brkmdltype <= 15.0f)
	{
		// self.ad_brkobj1 = "progs/brk_pot1part1.mdl";
		QSETI(G->self, fld::ad_brkobj1, 458323, QSTR(67436, "progs/brk_pot1part1.mdl"));
		// self.ad_brkobj2 = "progs/brk_pot1part2.mdl";
		QSETI(G->self, fld::ad_brkobj2, 458325, QSTR(67437, "progs/brk_pot1part2.mdl"));
		// self.ad_brkobj3 = "progs/brk_pot1part3.mdl";
		QSETI(G->self, fld::ad_brkobj3, 458327, QSTR(67438, "progs/brk_pot1part3.mdl"));
		// self.ad_brkobj4 = "progs/brk_pot1part4.mdl";
		QSETI(G->self, fld::ad_brkobj4, 458329, QSTR(67439, "progs/brk_pot1part4.mdl"));
		// else if (self.ad_brkmdltype >= 21 && self.ad_brkmdltype <= 25) {
	}
	else
	{
		if (E(G->self)->ad_brkmdltype >= 21.0f && E(G->self)->ad_brkmdltype <= 25.0f)
		{
			// self.ad_brkobj1 = "progs/brk_pot2part1.mdl";
			QSETI(G->self, fld::ad_brkobj1, 458339, QSTR(67440, "progs/brk_pot2part1.mdl"));
			// self.ad_brkobj2 = "progs/brk_pot2part2.mdl";
			QSETI(G->self, fld::ad_brkobj2, 458341, QSTR(67441, "progs/brk_pot2part2.mdl"));
			// self.ad_brkobj3 = "progs/brk_pot2part3.mdl";
			QSETI(G->self, fld::ad_brkobj3, 458343, QSTR(67442, "progs/brk_pot2part3.mdl"));
			// self.ad_brkobj4 = "progs/brk_pot2part4.mdl";
			QSETI(G->self, fld::ad_brkobj4, 458345, QSTR(67443, "progs/brk_pot2part4.mdl"));
		}
		// ad_func_breakable_ceramic_model();
	}
	qc::ad_func_breakable_ceramic_model();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1763
void ad_misc_breakable_pot1a ()
{
	QCPP_ENTERF(9993, 3);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -1;
	if (E(G->self)->ad_brkmdltype < 0.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458352, -1.0f);
		// else self.ad_brkmdltype = 11;
	}
	else
	{
		QSETF(G->self, fld::ad_brkmdltype, 458355, 11.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1768
void ad_misc_breakable_pot1b ()
{
	QCPP_ENTERF(9994, 3);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -1;
	if (E(G->self)->ad_brkmdltype < 0.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458362, -1.0f);
		// else self.ad_brkmdltype = 12;
	}
	else
	{
		QSETF(G->self, fld::ad_brkmdltype, 458365, 12.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1773
void ad_misc_breakable_pot1c ()
{
	QCPP_ENTERF(9995, 3);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -1;
	if (E(G->self)->ad_brkmdltype < 0.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458372, -1.0f);
		// else self.ad_brkmdltype = 13;
	}
	else
	{
		QSETF(G->self, fld::ad_brkmdltype, 458375, 13.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1778
void ad_misc_breakable_pot1d ()
{
	QCPP_ENTERF(9996, 3);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -1;
	if (E(G->self)->ad_brkmdltype < 0.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458382, -1.0f);
		// else self.ad_brkmdltype = 14;
	}
	else
	{
		QSETF(G->self, fld::ad_brkmdltype, 458385, 14.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1783
void ad_misc_breakable_pot1aflr ()
{
	QCPP_ENTERF(9997, 3);
	// self.ad_brkmdltype = 15;
	QSETF(G->self, fld::ad_brkmdltype, 458389, 15.0f);
	// ad_misc_breakable_pot_setup();
	qc::ad_misc_breakable_pot_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1788
void ad_misc_breakable_pot2a ()
{
	QCPP_ENTERF(9998, 3);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -2;
	if (E(G->self)->ad_brkmdltype < 0.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458396, -2.0f);
		// else self.ad_brkmdltype = 21;
	}
	else
	{
		QSETF(G->self, fld::ad_brkmdltype, 458399, 21.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1793
void ad_misc_breakable_pot2b ()
{
	QCPP_ENTERF(9999, 3);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -2;
	if (E(G->self)->ad_brkmdltype < 0.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458406, -2.0f);
		// else self.ad_brkmdltype = 22;
	}
	else
	{
		QSETF(G->self, fld::ad_brkmdltype, 458409, 22.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1798
void ad_misc_breakable_pot2c ()
{
	QCPP_ENTERF(10000, 3);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -2;
	if (E(G->self)->ad_brkmdltype < 0.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458416, -2.0f);
		// else self.ad_brkmdltype = 23;
	}
	else
	{
		QSETF(G->self, fld::ad_brkmdltype, 458419, 23.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1803
void ad_misc_breakable_pot2d ()
{
	QCPP_ENTERF(10001, 3);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -2;
	if (E(G->self)->ad_brkmdltype < 0.0f)
	{
		QSETF(G->self, fld::ad_brkmdltype, 458426, -2.0f);
		// else self.ad_brkmdltype = 24;
	}
	else
	{
		QSETF(G->self, fld::ad_brkmdltype, 458429, 24.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_breakable.qc:1808
void ad_misc_breakable_pot2aflr ()
{
	QCPP_ENTERF(10002, 3);
	// self.ad_brkmdltype = 25;
	QSETF(G->self, fld::ad_brkmdltype, 458433, 25.0f);
	// ad_misc_breakable_pot_setup();
	qc::ad_misc_breakable_pot_setup();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_breakable_remove ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_remove ();
	QCPP_DONEG();
}
void ad_breakable_checkfloor ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_checkfloor ();
	QCPP_DONEG();
}
void ad_breakable_particle ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_particle ();
	QCPP_DONEG();
}
void ad_breakable_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_touch ();
	QCPP_DONEG();
}
void ad_funcbreakable_delayexplode ()
{
	float *const qg = qcvm->globals;
	qc::ad_funcbreakable_delayexplode ();
	QCPP_DONEG();
}
void ad_funcbreakable_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_funcbreakable_use ();
	QCPP_DONEG();
}
void ad_funcbreakable_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_funcbreakable_touch ();
	QCPP_DONEG();
}
void ad_funcbreakable_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_funcbreakable_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_funcbreakable_death ()
{
	float *const qg = qcvm->globals;
	qc::ad_funcbreakable_death ();
	QCPP_DONEG();
}
void ad_breakable_cache ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_cache ();
	QCPP_DONEG();
}
void ad_breakable_defaults ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_defaults ();
	QCPP_DONEG();
}
void ad_funcbreakable_damageon ()
{
	float *const qg = qcvm->globals;
	qc::ad_funcbreakable_damageon ();
	QCPP_DONEG();
}
void ad_breakable_trigger_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_trigger_touch ();
	QCPP_DONEG();
}
void ad_breakable_trigger_field ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_trigger_field (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_breakable_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_on ();
	QCPP_DONEG();
}
void ad_func_breakable ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_breakable ();
	QCPP_DONEG();
}
void ad_func_breakable_spawner ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_breakable_spawner ();
	QCPP_DONEG();
}
void ad_breakable_wall_state ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_wall_state ();
	QCPP_DONEG();
}
void ad_breakable_wall_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_breakable_wall_use ();
	QCPP_DONEG();
}
void ad_func_breakable_wall ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_breakable_wall ();
	QCPP_DONEG();
}
void ad_trig_monbreak_delay ()
{
	float *const qg = qcvm->globals;
	qc::ad_trig_monbreak_delay ();
	QCPP_DONEG();
}
void ad_trig_monbreak_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trig_monbreak_use ();
	QCPP_DONEG();
}
void ad_trigger_monsterbreak ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterbreak ();
	QCPP_DONEG();
}
void ad_func_breakable_ceramic_model ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_breakable_ceramic_model ();
	QCPP_DONEG();
}
void ad_misc_breakable_vase1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_vase1 ();
	QCPP_DONEG();
}
void ad_func_breakable_vase ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_breakable_vase ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot_setup ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot1a ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot1a ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot1b ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot1b ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot1c ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot1c ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot1d ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot1d ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot1aflr ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot1aflr ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot2a ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot2a ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot2b ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot2b ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot2c ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot2c ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot2d ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot2d ();
	QCPP_DONEG();
}
void ad_misc_breakable_pot2aflr ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_breakable_pot2aflr ();
	QCPP_DONEG();
}
} // namespace qct
