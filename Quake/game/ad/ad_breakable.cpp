// ad_breakable.cpp -- the game code of QuakeC's ad/ad_breakable.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_breakable.h"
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
constexpr int avelocity = 22;
constexpr int count = 527;
constexpr int targetname = 91;
constexpr int ad_nospawndamage = 3477;
constexpr int angles_y = 20;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int ad_brksound = 3346;
constexpr int ad_brkimpsound = 3347;
constexpr int ad_brkobjects = 3349;
constexpr int movedir_y = 97;
constexpr int ad_brkvol_x = 3364;
constexpr int ad_brkvol_y = 3365;
constexpr int ad_brkvol_z = 3366;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bbmins_y = 3204;
constexpr int ad_bbmaxs_y = 3207;
constexpr int ad_bbmaxs_z = 3208;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_breakable_remove = 9966;
constexpr int ad_breakable_checkfloor = 9967;
constexpr int ad_breakable_particle = 9968;
constexpr int ad_breakable_touch = 9969;
constexpr int ad_funcbreakable_delayexplode = 9970;
constexpr int ad_funcbreakable_use = 9971;
constexpr int ad_funcbreakable_touch = 9972;
constexpr int ad_funcbreakable_pain = 9973;
constexpr int ad_funcbreakable_death = 9974;
constexpr int ad_breakable_cache = 9975;
constexpr int ad_breakable_defaults = 9976;
constexpr int ad_funcbreakable_damageon = 9977;
constexpr int ad_breakable_trigger_touch = 9978;
constexpr int ad_breakable_trigger_field = 9979;
constexpr int ad_breakable_on = 9980;
constexpr int ad_func_breakable = 9981;
constexpr int ad_func_breakable_spawner = 9982;
constexpr int ad_breakable_wall_state = 9983;
constexpr int ad_breakable_wall_use = 9984;
constexpr int ad_func_breakable_wall = 9985;
constexpr int ad_trig_monbreak_delay = 9986;
constexpr int ad_trig_monbreak_use = 9987;
constexpr int ad_trigger_monsterbreak = 9988;
constexpr int ad_func_breakable_ceramic_model = 9989;
constexpr int ad_misc_breakable_vase1 = 9990;
constexpr int ad_func_breakable_vase = 9991;
constexpr int ad_misc_breakable_pot_setup = 9992;
constexpr int ad_misc_breakable_pot1a = 9993;
constexpr int ad_misc_breakable_pot1b = 9994;
constexpr int ad_misc_breakable_pot1c = 9995;
constexpr int ad_misc_breakable_pot1d = 9996;
constexpr int ad_misc_breakable_pot1aflr = 9997;
constexpr int ad_misc_breakable_pot2a = 9998;
constexpr int ad_misc_breakable_pot2b = 9999;
constexpr int ad_misc_breakable_pot2c = 10000;
constexpr int ad_misc_breakable_pot2d = 10001;
constexpr int ad_misc_breakable_pot2aflr = 10002;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm cannot_be_triggered_or_shoot_removed {67385}; // "........ Cannot be triggered or shoot, removed\n"
constexpr game::StrImm client {67383}; // "Client "
constexpr game::StrImm dot_dot_dot_dot_dot_dot {67324}; // "....... "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm larger_than_breakable_nl {67325}; // " larger than breakable!\n"
constexpr game::StrImm missing_targetname_nl {67387}; // "......... Missing targetname\n"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm origin {67386}; // "........ Origin - "
constexpr game::StrImm progs_brk_pot1a_mdl {67399}; // "progs/brk_pot1a.mdl"
constexpr game::StrImm progs_brk_pot1aflr_mdl {67403}; // "progs/brk_pot1aflr.mdl"
constexpr game::StrImm progs_brk_pot1b_mdl {67400}; // "progs/brk_pot1b.mdl"
constexpr game::StrImm progs_brk_pot1c_mdl {67401}; // "progs/brk_pot1c.mdl"
constexpr game::StrImm progs_brk_pot1d_mdl {67402}; // "progs/brk_pot1d.mdl"
constexpr game::StrImm progs_brk_pot1part1_mdl {67436}; // "progs/brk_pot1part1.mdl"
constexpr game::StrImm progs_brk_pot1part2_mdl {67437}; // "progs/brk_pot1part2.mdl"
constexpr game::StrImm progs_brk_pot1part3_mdl {67438}; // "progs/brk_pot1part3.mdl"
constexpr game::StrImm progs_brk_pot1part4_mdl {67439}; // "progs/brk_pot1part4.mdl"
constexpr game::StrImm progs_brk_pot2a_mdl {67404}; // "progs/brk_pot2a.mdl"
constexpr game::StrImm progs_brk_pot2aflr_mdl {67408}; // "progs/brk_pot2aflr.mdl"
constexpr game::StrImm progs_brk_pot2b_mdl {67405}; // "progs/brk_pot2b.mdl"
constexpr game::StrImm progs_brk_pot2c_mdl {67406}; // "progs/brk_pot2c.mdl"
constexpr game::StrImm progs_brk_pot2d_mdl {67407}; // "progs/brk_pot2d.mdl"
constexpr game::StrImm progs_brk_pot2part1_mdl {67440}; // "progs/brk_pot2part1.mdl"
constexpr game::StrImm progs_brk_pot2part2_mdl {67441}; // "progs/brk_pot2part2.mdl"
constexpr game::StrImm progs_brk_pot2part3_mdl {67442}; // "progs/brk_pot2part3.mdl"
constexpr game::StrImm progs_brk_pot2part4_mdl {67443}; // "progs/brk_pot2part4.mdl"
constexpr game::StrImm progs_brk_vase1_mdl {67388}; // "progs/brk_vase1.mdl"
constexpr game::StrImm progs_brk_vase1part1_mdl {67389}; // "progs/brk_vase1part1.mdl"
constexpr game::StrImm progs_brk_vase1part2_mdl {67390}; // "progs/brk_vase1part2.mdl"
constexpr game::StrImm progs_brk_vase1part3_mdl {67391}; // "progs/brk_vase1part3.mdl"
constexpr game::StrImm progs_brk_vase1part4_mdl {67392}; // "progs/brk_vase1part4.mdl"
constexpr game::StrImm rubble {62283}; // "rubble"
constexpr game::StrImm trigger_jump_missile_exception_nl {67384}; // "........ trigger jump/missile exception!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_breakable.qc:376
void ad_breakable_remove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_remove);
	// self.think = ad_model_fade;
	self.set (&qfields::think, G->ad_model_fade);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ltime = self.nextthink;
	self.set (&qfields::ltime, self->nextthink);
	// };
}

// ad/ad_breakable.qc:384
void ad_breakable_checkfloor (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_checkfloor);
	// if (self.ad_pain_finished > time) {
	if (self->ad_pain_finished > G->time)
	{
		// ad_ent_floorcheck(self, ad_FLOOR_TRACE_BREAK);
		qc::ad_ent_floorcheck (self, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// self.think = ad_breakable_checkfloor;
		self.set (&qfields::think, G->ad_breakable_checkfloor);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// };
		return;
	}
	// else ad_breakable_remove();
	qc::ad_breakable_remove (self);
	// };
}

// ad/ad_breakable.qc:400
void ad_breakable_particle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_particle);
	float t0;
	// if (self.wait) {
	if (self->wait != 0.0f)
	{
		// if (self.ad_pain_finished > time + 0.1) {
		if (self->ad_pain_finished > (G->time + 0.100000001f))
		{
			// self.think = ad_breakable_checkfloor;
			self.set (&qfields::think, G->ad_breakable_checkfloor);
			// else self.think = ad_breakable_remove;
		}
		else
		{
			self.set (&qfields::think, G->ad_breakable_remove);
			// self.nextthink = time + 0.1;
		}
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// };
		return;
	}
	// if (random() < 0.5) self.nextthink = time + 0.01;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::nextthink, G->time + 0.00999999978f);
		// else self.nextthink = time + 0.02;
	}
	else
	{
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		// particle (self.origin, self.oldorigin, rint(self.pos1_x + random()*self.pos1_y), self.pos1_z);
	}
	t0 = self->pos1.x;
	F (OFS_RETURN) = qbi::random ();
	F (OFS_RETURN) = qbi::rint (t0 + (F (OFS_RETURN) * self->pos1.y));
	bi::particle (self->origin, self->oldorigin, F (OFS_RETURN), self->pos1.z);
	// if (self.ad_pain_finished < time) self.think = ad_breakable_remove;
	if (self->ad_pain_finished < G->time)
	{
		self.set (&qfields::think, G->ad_breakable_remove);
	}
	// };
}

// ad/ad_breakable.qc:422
void ad_breakable_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_touch);
	float t0, t1;
	// if (self.ad_touchedvoid) { ad_entity_remove(self,0.1); return; }
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t0 = qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f;
	if (QI (t0))
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// if (other.ad_classtype == ad_CT_FUNCBREAKOBJ) return; // Ignore other breakables
	if (E (G->other)->ad_classtype == G->ad_CT_FUNCBREAKOBJ)
	{
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return;  // Ignore trigger fields
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// self.wait = ad_TRUE; // No more particles
	game::self ().set (&qfields::wait, G->TRUE_);
	// if (self.count < 1) {
	if (E (G->self)->count < 1.0f)
	{
		// self.touch = ad_SUB_Null;    // no more touching
		game::self ().set (&qfields::touch, G->ad_SUB_Null);
		// self.solid = ad_SOLID_NOT;    // Turn off world interaction
		game::self ().set (&qfields::solid, 0.0f);
		// self.avelocity = '0 0 0';   // Stop any velocity rotation
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// };
		return;
	}
	// if (self.owner.spawnflags & ad_BREAK_DAMAGE) {
	if ((float)((int)E (E (G->self)->owner)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (other.takedamage) {
		if (E (G->other)->takedamage != 0.0f)
		{
			// if ( other.flags & ad_FL_MONSTER && self.owner.spawnflags & ad_BREAK_NOMONSTER ) {}
			t0 = (float)((int)E (G->other)->flags & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = (float)((int)E (E (G->self)->owner)->spawnflags & (int)G->FL_MONSTER_);
			}
			if (t0 && t1)
			{
				// else ad_T_Damage(other, self, self, self.owner.dmg, ad_DAMARMOR);
			}
			else
			{
				qc::ad_T_Damage (G->other, G->self, G->self, E (E (G->self)->owner)->dmg, G->TRUE_);
				// self.count = self.count - 1;
			}
		}
	}
	game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
	// if (!(self.owner.spawnflags & ad_BREAK_NOSOUND)) {
	if (!QI ((float)((int)E (E (G->self)->owner)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
	{
		// self.lip = random()*self.owner.ad_brkimpqty;
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN) * E (E (G->self)->owner)->ad_brkimpqty);
		// if (self.lip < 1) sound(self, ad_CHAN_VOICE, self.owner.noise1, 1, ad_ATTN_BREAK);
		if (E (G->self)->lip < 1.0f)
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (E (G->self)->owner)->noise1.bits ())), 1.0f, G->VR_ATT_DAGGER_);
			// };
			return;
		}
		// else if (self.lip < 2) sound(self, ad_CHAN_VOICE, self.owner.noise2, 1, ad_ATTN_BREAK);
		if (E (G->self)->lip < 2.0f)
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (E (G->self)->owner)->noise2.bits ())), 1.0f, G->VR_ATT_DAGGER_);
			// };
			return;
		}
		// else if (self.lip < 3) sound(self, ad_CHAN_VOICE, self.owner.noise3, 1, ad_ATTN_BREAK);
		if (E (G->self)->lip < 3.0f)
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (E (G->self)->owner)->noise3.bits ())), 1.0f, G->VR_ATT_DAGGER_);
			// };
			return;
		}
		// else sound(self, ad_CHAN_VOICE, self.owner.noise4, 1, ad_ATTN_BREAK);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (E (G->self)->owner)->noise4.bits ())), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_breakable.qc:467
void ad_funcbreakable_delayexplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_funcbreakable_delayexplode);
	// ad_T_RadiusDamage (self.ad_attachment, self.ad_attachment, self.dmg, self.ad_attachment, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage (Ent (QI (E (G->self)->ad_attachment.bits ())),
	                       Ent (QI (E (G->self)->ad_attachment.bits ())),
	                       E (G->self)->dmg,
	                       Ent (QI (E (G->self)->ad_attachment.bits ())),
	                       G->FL_CLIENT_);
	// };
}

// ad/ad_breakable.qc:475
void ad_funcbreakable_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_funcbreakable_use);
	const Ent self = game::self ();
	float ad_content_loop, ad_content_flag, ad_bbox_over, t0;
	int t4 = I (86474); // (read before written on a path: the VM's slot)
	glm::vec3 ad_rorg = QV (77120); // (read before written on a path: the VM's slot)
	glm::vec3 ad_dirvec, ad_gvel, ad_dirorg, v0;
	// if (self.waitmin == ad_TRUE) return; // Trigger once block
	if (self->waitmin == G->TRUE_)
	{
		return;
	}
	// if (self.ad_waitmin2 > time) return; // Spawn damage block
	if (self->ad_waitmin2 > G->time)
	{
		return;
	}
	// if (!(self.spawnflags & ad_BREAK_SILENT))
	if (!QI ((float)((int)self->spawnflags & (int)G->FL_CLIENT_)))
	{
		// sound (self.ad_attachment, ad_CHAN_BODY, self.noise, 1, ad_ATTN_NORM);
		qc::sound (self->ad_attachment, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, self->noise, 1.0f, G->TRUE_);
	}
	// if (self.ad_classtype == ad_CT_FUNCBREAK) {
	if (self->ad_classtype == G->ad_CT_FUNCBREAK)
	{
		// self.waitmin = ad_TRUE;   // Only fire breakable ONCE
		self.set (&qfields::waitmin, G->TRUE_);
		// self.use = ad_SUB_Null;   // No more triggers
		self.set (&qfields::use, G->ad_SUB_Null);
		// self.takedamage = ad_DAMAGE_NO; // No more pain/damage
		self.set (&qfields::takedamage, 0.0f);
		// self.model = "";    // hide model
		self.set (&qfields::model, qstr::empty);
		// self.modelindex = 0;   // Make sure no model
		self.set (&qfields::modelindex, 0.0f);
		// self.solid = ad_SOLID_NOT;   // no world interaction
		self.set (&qfields::solid, 0.0f);
		// self.movetype = ad_MOVETYPE_NONE;
		self.set (&qfields::movetype, 0.0f);
		// self.oldorigin = self.ad_attachment.origin - (self.size*0.5);
		v0 = E (self->ad_attachment)->origin - (self->size * 0.5f);
		self.set (&qfields::oldorigin, v0);
		// else if (self.ad_classtype == ad_CT_FUNCBREAKMDL) {
	}
	else if (self->ad_classtype == G->ad_CT_FUNCBREAKMDL)
	{
		// if (self.ad_brkpuff) {
		if (self->ad_brkpuff != 0.0f)
		{
			// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.origin, "");
			qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_, self->origin, qstr::empty);
			// if (random() > 0.5) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
			t0 = qbi::random () > 0.5f;
			if (QI (t0))
			{
				qc::ad_SpawnProjectileSmoke (self->origin, 200.0f, 50.0f, 250.0f);
			}
			// self.ad_movetarget = find(world, targetname, self.target);
		}
		self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->target));
		// if (self.ad_movetarget.flags & ad_FL_MONSTER) {
		if ((float)((int)E (self->ad_movetarget)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (self.ad_jumpsquash) {
			if (self->ad_jumpsquash != 0.0f)
			{
				// self.ad_movetarget.ad_nospawndamage = ad_FALSE;
				t4 = QCPP_ADDRESS (self->ad_movetarget, fld::ad_nospawndamage, 455347);
				QCPP_STOREP (t4, I (616));
				// else {
				// ad_bbox_over = ad_FALSE;
			}
			else
			{
				ad_bbox_over = G->cVR_OffHand;
				// if (self.ad_movetarget.ad_bbmins_x < self.ad_bbmins_x) ad_bbox_over = ad_TRUE;
				t4 = QI (self->ad_bbmins.x);
				if (E (self->ad_movetarget)->ad_bbmins.x < QF (t4))
				{
					ad_bbox_over = G->TRUE_;
					// else if (self.ad_movetarget.ad_bbmins_y < self.ad_bbmins_y) ad_bbox_over = ad_TRUE;
				}
				else
				{
					t4 = QI (self->ad_bbmins.y);
					if (E (self->ad_movetarget)->ad_bbmins.y < QF (t4))
					{
						ad_bbox_over = G->TRUE_;
						// else if (self.ad_movetarget.ad_bbmaxs_x > self.ad_bbmaxs_x) ad_bbox_over = ad_TRUE;
					}
					else
					{
						t4 = QI (self->ad_bbmaxs.x);
						if (E (self->ad_movetarget)->ad_bbmaxs.x > QF (t4))
						{
							ad_bbox_over = G->TRUE_;
							// else if (self.ad_movetarget.ad_bbmaxs_y > self.ad_bbmaxs_y) ad_bbox_over = ad_TRUE;
						}
						else
						{
							t4 = QI (self->ad_bbmaxs.y);
							if (E (self->ad_movetarget)->ad_bbmaxs.y > QF (t4))
							{
								ad_bbox_over = G->TRUE_;
							}
							// if (ad_bbox_over == ad_FALSE) self.ad_movetarget.ad_nospawndamage = ad_TRUE;
						}
					}
				}
				if (ad_bbox_over == G->cVR_OffHand)
				{
					t4 = QCPP_ADDRESS (self->ad_movetarget, fld::ad_nospawndamage, 455381);
					QCPP_STOREP (t4, QI (G->TRUE_));
					// else {
					// dprint ("\b[SPAWN]\b "); dprint (self.ad_movetarget.classname);
				}
				else
				{
					bi::dprint (qstr::dot_dot_dot_dot_dot_dot);
					bi::dprint (E (self->ad_movetarget)->classname);
					// dprint (" at "); dprint (vtos(self.origin));
					bi::dprint (qstr::at);
					bi::dprint (bi::vtos (self->origin));
					// dprint (" larger than breakable!\n");
					bi::dprint (qstr::larger_than_breakable_nl);
					// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
					qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
					// self.waitmin = ad_TRUE;   // Only fire breakable ONCE
				}
			}
		}
		self.set (&qfields::waitmin, G->TRUE_);
		// self.use = ad_SUB_Null;   // No more triggers
		self.set (&qfields::use, G->ad_SUB_Null);
		// self.takedamage = ad_DAMAGE_NO; // No more pain/damage
		self.set (&qfields::takedamage, 0.0f);
		// self.modelindex = 0;   // Make sure no model
		self.set (&qfields::modelindex, 0.0f);
		// self.model = "";    // hide model
		self.set (&qfields::model, qstr::empty);
		// self.frame = self.skin = 0;  // reset skin/frames
		self.set (&qfields::skin, 0.0f);
		self.set (&qfields::frame, 0.0f);
		// self.solid = ad_SOLID_NOT;   // no world interaction
		self.set (&qfields::solid, 0.0f);
		// self.movetype = ad_MOVETYPE_NONE;
		self.set (&qfields::movetype, 0.0f);
		// else self.oldorigin = self.origin;
	}
	else
	{
		self.set (&qfields::oldorigin, self->origin);
		// if (self.target != "") {
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// if (self.ad_activate.flags & ad_FL_CLIENT) ad_activator = self.ad_activate;
		if ((float)((int)E (self->ad_activate)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			G->ad_activator = self->ad_activate;
		}
		// ad_SUB_UseTargets();
		qc::ad_SUB_UseTargets ();
	}
	// ad_clear_trigstrs(self);
	qc::ad_clear_trigstrs (G->self);
	// if (self.spawnflags & ad_BREAK_MOVEDIR) { ad_dirvec = self.movedir; }
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		ad_dirvec = self->movedir;
		// else if (!self.ad_activate) ad_dirvec = '0 0 1';
	}
	else if (!self->ad_activate)
	{
		ad_dirvec = glm::vec3 (0.0f, 0.0f, 1.0f);
		// else {
		// if (self.ad_activate.ad_bsporigin) ad_dirorg = ad_bmodel_origin(self.ad_activate);
	}
	else
	{
		if (E (self->ad_activate)->ad_bsporigin != 0.0f)
		{
			ad_dirorg = qc::ad_bmodel_origin (self->ad_activate);
			// else ad_dirorg = self.ad_activate.origin;
		}
		else
		{
			ad_dirorg = E (self->ad_activate)->origin;
			// ad_dirvec = vectoangles(self.ad_attachment.origin - ad_dirorg);
		}
		ad_dirvec = bi::vectoangles (E (self->ad_attachment)->origin - ad_dirorg);
		// if (ad_developer > 0) {
	}
	if (G->ad_developer > 0.0f)
	{
		// if (self.ad_bsporigin) ad_spawn_arrow(ad_bmodel_origin(self), ad_dirvec, 0);
		if (self->ad_bsporigin != 0.0f)
		{
			qc::ad_spawn_arrow (qc::ad_bmodel_origin (G->self), ad_dirvec, 0.0f);
			// else ad_spawn_arrow(self.origin, ad_dirvec, 0);
		}
		else
		{
			qc::ad_spawn_arrow (self->origin, ad_dirvec, 0.0f);
			// while(self.count > 0 && self.ad_brkobjqty > 0) {
		}
	}
	for (;;)
	{
		frame.loop ();
		t0 = self->count > 0.0f;
		if (QI (t0))
		{
			t4 = QI (self->ad_brkobjqty > 0.0f);
		}
		if (!(t0 && QF (t4)))
			break;
		// ad_content_loop = 4;
		ad_content_loop = 4.0f;
		// while (ad_content_loop > 0) {
		for (;;)
		{
			frame.loop ();
			if (!(ad_content_loop > 0.0f))
				break;
			// if (self.ad_classtype == ad_CT_FUNCBREAK) {
			if (self->ad_classtype == G->ad_CT_FUNCBREAK)
			{
				// ad_rorg_x = self.oldorigin_x + random()*self.size_x;
				t0 = self->oldorigin.x;
				F (OFS_RETURN) = qbi::random ();
				ad_rorg.x = t0 + (F (OFS_RETURN) * self->size.x);
				// ad_rorg_y = self.oldorigin_y + random()*self.size_y;
				t0 = self->oldorigin.y;
				F (OFS_RETURN) = qbi::random ();
				ad_rorg.y = t0 + (F (OFS_RETURN) * self->size.y);
				// ad_rorg_z = self.oldorigin_z + random()*self.size_z;
				t0 = self->oldorigin.z;
				F (OFS_RETURN) = qbi::random ();
				ad_rorg.z = t0 + (F (OFS_RETURN) * self->size.z);
				// else {
				// ad_rorg_x = self.origin_x + ad_crandom()*self.ad_brkvol_x;
			}
			else
			{
				t0 = self->origin.x;
				F (OFS_RETURN) = qc::ad_crandom ();
				ad_rorg.x = t0 + (F (OFS_RETURN) * self->ad_brkvol.x);
				// ad_rorg_y = self.origin_y + ad_crandom()*self.ad_brkvol_y;
				t0 = self->origin.y;
				F (OFS_RETURN) = qc::ad_crandom ();
				ad_rorg.y = t0 + (F (OFS_RETURN) * self->ad_brkvol.y);
				// ad_rorg_z = self.origin_z + ad_crandom()*self.ad_brkvol_z;
				t0 = self->origin.z;
				F (OFS_RETURN) = qc::ad_crandom ();
				ad_rorg.z = t0 + (F (OFS_RETURN) * self->ad_brkvol.z);
				// ad_content_flag = pointcontents(ad_rorg);
			}
			ad_content_flag = bi::pointcontents (ad_rorg);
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
			G->ad_newmis = Ent (bi::spawn ().ofs ());
			// ad_newmis.classname = "rubble";
			G->ad_newmis.set (&qfields::classname, qstr::rubble);
			// ad_newmis.ad_classtype = ad_CT_FUNCBREAKOBJ;
			G->ad_newmis.set (&qfields::ad_classtype, G->ad_CT_FUNCBREAKOBJ);
			// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
			G->ad_newmis.set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
			// ad_newmis.owner = self;
			G->ad_newmis.set (&qfields::owner, G->self);
			// self.lip = random()*self.ad_brkobjqty;
			F (OFS_RETURN) = qbi::random ();
			self.set (&qfields::lip, F (OFS_RETURN) * self->ad_brkobjqty);
			// if (self.lip < 1) setmodel (ad_newmis, self.ad_brkobj1);
			if (self->lip < 1.0f)
			{
				bi::setmodel (G->ad_newmis, self->ad_brkobj1);
				// else if (self.lip < 2) setmodel (ad_newmis, self.ad_brkobj2);
			}
			else if (self->lip < 2.0f)
			{
				bi::setmodel (G->ad_newmis, self->ad_brkobj2);
				// else if (self.lip < 3) setmodel (ad_newmis, self.ad_brkobj3);
			}
			else if (self->lip < 3.0f)
			{
				bi::setmodel (G->ad_newmis, self->ad_brkobj3);
				// else setmodel (ad_newmis, self.ad_brkobj4);
			}
			else
			{
				bi::setmodel (G->ad_newmis, self->ad_brkobj4);
				// setorigin (ad_newmis, ad_rorg);
			}
			bi::setorigin (G->ad_newmis, ad_rorg);
			// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// if (self.ad_classtype == ad_CT_FUNCBREAKMDL) ad_newmis.skin = self.ad_exactskin;
			if (self->ad_classtype == G->ad_CT_FUNCBREAKMDL)
			{
				G->ad_newmis.set (&qfields::skin, self->ad_exactskin);
			}
			// ad_newmis.movetype = ad_MOVETYPE_BOUNCE;
			G->ad_newmis.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
			// ad_newmis.solid = ad_SOLID_BBOX;
			G->ad_newmis.set (&qfields::solid, G->VR_ATT_DAGGER_);
			// if (!(self.spawnflags & ad_BREAK_NOROTATE)) ad_newmis.angles_y = random() * 360;
			if (!QI ((float)((int)self->spawnflags & (int)G->VR_HANDGUARD_MAIN_)))
			{
				t0 = qbi::random () * 360.0f;
				QSETF (G->ad_newmis, fld::angles_y, 455593, t0);
			}
			// ad_newmis.avelocity = ad_vecrand(0,self.ad_brkavel,ad_TRUE);
			QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, self->ad_brkavel, G->TRUE_));
			QSETV3 (G->ad_newmis, fld::avelocity, 455599, QV (OFS_RETURN));
			// if (self.spawnflags & ad_BREAK_MOVEDIR && self.movedir_y < 0) {
			t0 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			t4 = QI (t0 != 0.0f);
			if (t4)
			{
				t4 = QI (self->movedir.y < 0.0f);
			}
			if (t0 && QF (t4))
			{
				// ad_newmis.velocity_x = ad_crandom() * (self.ad_brkveladd_x/2);
				F (OFS_RETURN) = qc::ad_crandom ();
				QSETF (G->ad_newmis, fld::velocity_x, 455613, F (OFS_RETURN) * (self->ad_brkveladd.x / 2.0f));
				// ad_newmis.velocity_y = ad_crandom() * (self.ad_brkveladd_y/2);
				F (OFS_RETURN) = qc::ad_crandom ();
				QSETF (G->ad_newmis, fld::velocity_y, 455619, F (OFS_RETURN) * (self->ad_brkveladd.y / 2.0f));
				// if (self.movedir_y == -2) ad_newmis.velocity_z = 0 - random()*50;
				if (self->movedir.y == -2.0f)
				{
					t0 = qbi::random () * 50.0f;
					QSETF (G->ad_newmis, fld::velocity_z, 455627, 0.0f - t0);
					// else ad_newmis.velocity_z = self.ad_brkvelbase_z + (random()*self.ad_brkveladd_z);
				}
				else
				{
					t0 = self->ad_brkvelbase.z;
					F (OFS_RETURN) = qbi::random ();
					t0 = t0 + (F (OFS_RETURN) * self->ad_brkveladd.z);
					QSETF (G->ad_newmis, fld::velocity_z, 455635, t0);
					// else {
					// makevectors(ad_dirvec);
				}
			}
			else
			{
				bi::makevectors (ad_dirvec);
				// ad_gvel = v_forward * (self.ad_brkvelbase_x + random() * self.ad_brkveladd_x);
				t0 = self->ad_brkvelbase.x;
				F (OFS_RETURN) = qbi::random ();
				ad_gvel = G->v_forward * (t0 + (F (OFS_RETURN) * self->ad_brkveladd.x));
				// ad_gvel = ad_gvel + v_right * (ad_crandom() * self.ad_brkveladd_y);
				F (OFS_RETURN) = qc::ad_crandom ();
				ad_gvel = ad_gvel + (G->v_right * (F (OFS_RETURN) * self->ad_brkveladd.y));
				// ad_gvel = ad_gvel + v_up * (self.ad_brkvelbase_z + random() * self.ad_brkveladd_z);
				t0 = self->ad_brkvelbase.z;
				F (OFS_RETURN) = qbi::random ();
				ad_gvel = ad_gvel + (G->v_up * (t0 + (F (OFS_RETURN) * self->ad_brkveladd.z)));
				// ad_newmis.velocity = ad_gvel;
				QSETV3 (G->ad_newmis, fld::velocity_x, 455658, ad_gvel);
				// if (random() < 0.2) ad_newmis.count = 2;
			}
			t0 = qbi::random () < 0.200000003f;
			if (QI (t0))
			{
				G->ad_newmis.set (&qfields::count, 2.0f);
				// else ad_newmis.count = 1;
			}
			else
			{
				G->ad_newmis.set (&qfields::count, 1.0f);
				// ad_newmis.touch = ad_breakable_touch;
			}
			G->ad_newmis.set (&qfields::touch, G->ad_breakable_touch);
			// ad_newmis.ad_pain_finished = time + self.ad_brkfade + random()*self.ad_brkfade;
			t0 = G->time + self->ad_brkfade;
			F (OFS_RETURN) = qbi::random ();
			t0 = t0 + (F (OFS_RETURN) * self->ad_brkfade);
			G->ad_newmis.set (&qfields::ad_pain_finished, t0);
			// ad_newmis.nextthink = time + 0.01;
			G->ad_newmis.set (&qfields::nextthink, G->time + 0.00999999978f);
			// ad_newmis.think = ad_breakable_particle;
			G->ad_newmis.set (&qfields::think, G->ad_breakable_particle);
			// ad_newmis.pos1 = self.pos1;
			G->ad_newmis.set (&qfields::pos1, self->pos1);
			// ad_gvel = vectoangles(ad_newmis.velocity);
			ad_gvel = bi::vectoangles (E (G->ad_newmis)->velocity);
			// makevectors(ad_gvel);
			bi::makevectors (ad_gvel);
			// ad_newmis.oldorigin = v_forward;
			G->ad_newmis.set (&qfields::oldorigin, G->v_forward);
			// if (self.ad_brkgravity) ad_newmis.gravity = self.ad_brkgravity;
			if (self->ad_brkgravity != 0.0f)
			{
				G->ad_newmis.set (&qfields::gravity, self->ad_brkgravity);
			}
			// self.count = self.count - 1;
		}
		t4 = QCPP_ADDRESS (G->self, fld::count, 455701);
		QCPP_STOREP (t4, QI (self->count - 1.0f));
	}
	// }
	// if (self.wait != -1) {
	if (self->wait != -1.0f)
	{
		// self.count = self.height;
		self.set (&qfields::count, self->height);
		// };
		return;
	}
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (self.spawnflags & ad_BREAK_EXPLOSION) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_x);
		qc::WriteCoord (to::everyoneLossy (), E (self->ad_attachment)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (self->ad_attachment)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (self->ad_attachment)->origin.z);
		// ad_SpawnExplosion(ad_EXPLODE_SMALL, self.ad_attachment.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion (G->TRUE_, E (self->ad_attachment)->origin, game::Str (G->ad_SOUND_REXP3));
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
	}
	// if (self.dmg) {
	if (self->dmg != 0.0f)
	{
		// self.think = ad_funcbreakable_delayexplode;
		self.set (&qfields::think, G->ad_funcbreakable_delayexplode);
		// self.nextthink = time + 0.05;
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
	}
	// };
}

// ad/ad_breakable.qc:715
void ad_funcbreakable_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_funcbreakable_touch);
	// if (!(other.flags & ad_FL_MONSTER)) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_MONSTER_)))
	{
		return;
	}
	// if (other.flags & ad_FL_ONGROUND) return;
	if ((float)((int)E (G->other)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		return;
	}
	// if (!self.ad_brktrigjump) return;
	if (!QI (E (G->self)->ad_brktrigjump))
	{
		return;
	}
	// self.touch = ad_SUB_Null;
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.use();
	QCALLD (E (G->self)->use);
	// };
}

// ad/ad_breakable.qc:726
void ad_funcbreakable_pain (Ent self, Ent ad_inflictor, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_funcbreakable_pain);
	float ad_loop_count = F (77136); // (read before written on a path: the VM's slot)
	float t0, t1;
	glm::vec3 ad_vel, v0;
	// if (ad_inflictor.ad_classtype == ad_CT_PROJ_GL) return;
	if (E (ad_inflictor)->ad_classtype == G->VR_EF_HEALTH_)
	{
		return;
	}
	// if (ad_inflictor == ad_attacker) return;
	if (ad_inflictor == ad_attacker)
	{
		return;
	}
	// if (ad_inflictor.flags & ad_FL_CLIENT && self.ad_brktrignoplayer != 0) return;
	t0 = (float)((int)E (ad_inflictor)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->ad_brktrignoplayer != 0.0f;
	}
	if (t0 && t1)
	{
		return;
	}
	// if (ad_attacker.flags & ad_FL_CLIENT && self.ad_brktrignoplayer != 0) return;
	t0 = (float)((int)E (ad_attacker)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->ad_brktrignoplayer != 0.0f;
	}
	if (t0 && t1)
	{
		return;
	}
	// makevectors(ad_inflictor.angles);
	bi::makevectors (E (ad_inflictor)->angles);
	// ad_vel = -v_up*2;
	ad_vel = (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 2.0f;
	// while(ad_loop_count < 4) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loop_count < 4.0f))
			break;
		// particle (ad_inflictor.origin, ad_vel*0.1, self.ad_bleedcolour + rint(random()*7), ad_damage);
		v0 = ad_vel * 0.100000001f;
		t0 = self->ad_bleedcolour;
		t0 = t0 + qbi::rint (qbi::random () * 7.0f);
		bi::particle (E (ad_inflictor)->origin, v0, t0, ad_damage);
		// ad_loop_count = ad_loop_count + 1;
		ad_loop_count = ad_loop_count + 1.0f;
	}
	// }
	// };
}

// ad/ad_breakable.qc:750
void ad_funcbreakable_death ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_funcbreakable_death);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.spawnflags & ad_BREAK_NOSHOOT) return;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return;
	}
	// else if (self.ad_activate.flags & ad_FL_CLIENT && self.ad_brktrignoplayer != 0) return;
	t0 = (float)((int)E (self->ad_activate)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->ad_brktrignoplayer != 0.0f;
	}
	if (t0 && t1)
	{
		return;
	}
	// else ad_funcbreakable_use();
	qc::ad_funcbreakable_use ();
	// };
}

// ad/ad_breakable.qc:761
void ad_breakable_cache (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_cache);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.style > 0 && self.style < ad_BTYPE_CUSTOM) {
	t0 = self->style > 0.0f;
	if (QI (t0))
	{
		t1 = self->style < G->MOVETYPE_BOUNCE_;
	}
	if (t0 && t1)
	{
		// if (!self.ad_brksound) self.ad_brksound = self.style;
		if (!QI (self->ad_brksound))
		{
			t1 = QF (QCPP_ADDRESS (self, fld::ad_brksound, 455842));
			QCPP_STOREP (QI (t1), QI (self->style));
		}
		// if (!self.ad_brkimpsound) self.ad_brkimpsound = self.style;
		if (!QI (self->ad_brkimpsound))
		{
			t1 = QF (QCPP_ADDRESS (self, fld::ad_brkimpsound, 455847));
			QCPP_STOREP (QI (t1), QI (self->style));
		}
		// if (!self.ad_brkobjects) self.ad_brkobjects = self.style*10;
		if (!QI (self->ad_brkobjects))
		{
			t1 = QF (QCPP_ADDRESS (self, fld::ad_brkobjects, 455853));
			QCPP_STOREP (QI (t1), QI (self->style * 10.0f));
		}
		// else return;
	}
	else
	{
		return;
		// if (self.ad_brksound < ad_BTYPE_ROCK || self.ad_brksound > ad_BTYPE_CUSTOM)
	}
	if (self->ad_brksound < G->TRUE_ || self->ad_brksound > G->MOVETYPE_BOUNCE_)
	{
		// self.ad_brksound = ad_BTYPE_ROCK;
		self.set (&qfields::ad_brksound, G->TRUE_);
	}
	// if (self.ad_brksound == ad_BTYPE_ROCK || self.ad_brksound == ad_BTYPE_BRICK) {
	if (self->ad_brksound == G->TRUE_ || self->ad_brksound == G->AID_LAVA_NAILS_)
	{
		// self.noise = ad_SOUND_BRK_ROCK;
		self.set (&qfields::noise, game::Str (G->ad_SOUND_BRK_ROCK));
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '0 0 50';
		if (qvnot (self->ad_brkvelbase))
		{
			self.set (&qfields::ad_brkvelbase, glm::vec3 (0.0f, 0.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 100';
		if (qvnot (self->ad_brkveladd))
		{
			self.set (&qfields::ad_brkveladd, glm::vec3 (100.0f, 100.0f, 100.0f));
		}
		// else if (self.ad_brksound == ad_BTYPE_WOOD) {
	}
	else if (self->ad_brksound == G->VR_ATT_DAGGER_)
	{
		// self.noise = ad_SOUND_BRK_WOOD;
		self.set (&qfields::noise, game::Str (G->ad_SOUND_BRK_WOOD));
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 50';
		if (qvnot (self->ad_brkvelbase))
		{
			self.set (&qfields::ad_brkvelbase, glm::vec3 (50.0f, 50.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 50';
		if (qvnot (self->ad_brkveladd))
		{
			self.set (&qfields::ad_brkveladd, glm::vec3 (100.0f, 100.0f, 50.0f));
		}
		// else if (self.ad_brksound == ad_BTYPE_GLASS) {
	}
	else if (self->ad_brksound == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.noise = ad_SOUND_BRK_GLASS;
		self.set (&qfields::noise, game::Str (G->ad_SOUND_BRK_GLASS));
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 50';
		if (qvnot (self->ad_brkvelbase))
		{
			self.set (&qfields::ad_brkvelbase, glm::vec3 (50.0f, 50.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 150';
		if (qvnot (self->ad_brkveladd))
		{
			self.set (&qfields::ad_brkveladd, glm::vec3 (100.0f, 100.0f, 150.0f));
		}
		// else if (self.ad_brksound == ad_BTYPE_METAL) {
	}
	else if (self->ad_brksound == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.noise = ad_SOUND_BRK_METAL;
		self.set (&qfields::noise, game::Str (G->ad_SOUND_BRK_METAL));
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 100';
		if (qvnot (self->ad_brkvelbase))
		{
			self.set (&qfields::ad_brkvelbase, glm::vec3 (50.0f, 50.0f, 100.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 150';
		if (qvnot (self->ad_brkveladd))
		{
			self.set (&qfields::ad_brkveladd, glm::vec3 (100.0f, 100.0f, 150.0f));
		}
		// else if (self.ad_brksound == ad_BTYPE_FLESH) {
	}
	else if (self->ad_brksound == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.noise = ad_SOUND_BRK_FLESH;
		self.set (&qfields::noise, game::Str (G->ad_SOUND_BRK_FLESH));
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '0 0 50';
		if (qvnot (self->ad_brkvelbase))
		{
			self.set (&qfields::ad_brkvelbase, glm::vec3 (0.0f, 0.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 100';
		if (qvnot (self->ad_brkveladd))
		{
			self.set (&qfields::ad_brkveladd, glm::vec3 (100.0f, 100.0f, 100.0f));
		}
		// else if (self.ad_brksound == ad_BTYPE_CERAMIC) {
	}
	else if (self->ad_brksound == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		// self.noise = ad_SOUND_BRK_CERAMIC;
		self.set (&qfields::noise, game::Str (G->ad_SOUND_BRK_CERAMIC));
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 50';
		if (qvnot (self->ad_brkvelbase))
		{
			self.set (&qfields::ad_brkvelbase, glm::vec3 (50.0f, 50.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 150';
		if (qvnot (self->ad_brkveladd))
		{
			self.set (&qfields::ad_brkveladd, glm::vec3 (100.0f, 100.0f, 150.0f));
		}
		// else if (self.noise == "") {
	}
	else if (QCPP_SEQ (self->noise, qstr::empty))
	{
		// self.noise = ad_SOUND_EMPTY;
		self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 50';
		if (qvnot (self->ad_brkvelbase))
		{
			self.set (&qfields::ad_brkvelbase, glm::vec3 (50.0f, 50.0f, 50.0f));
		}
		// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 150';
		if (qvnot (self->ad_brkveladd))
		{
			self.set (&qfields::ad_brkveladd, glm::vec3 (100.0f, 100.0f, 150.0f));
		}
		// precache_sound(self.noise);
	}
	bi::precache_sound (self->noise);
	// if (self.ad_brkimpsound < ad_BTYPE_ROCK || self.ad_brkimpsound > ad_BTYPE_CUSTOM)
	if (self->ad_brkimpsound < G->TRUE_ || self->ad_brkimpsound > G->MOVETYPE_BOUNCE_)
	{
		// self.ad_brkimpsound = ad_BTYPE_ROCK;
		self.set (&qfields::ad_brkimpsound, G->TRUE_);
	}
	// self.ad_brkimpqty = 4;
	self.set (&qfields::ad_brkimpqty, 4.0f);
	// if (self.ad_brkimpsound == ad_BTYPE_ROCK || self.ad_brkimpsound == ad_BTYPE_BRICK) {
	if (self->ad_brkimpsound == G->TRUE_ || self->ad_brkimpsound == G->AID_LAVA_NAILS_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_ROCK1;
		if (QCPP_SEQ (self->noise1, qstr::empty))
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_IMP_ROCK1));
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_ROCK2;
		if (QCPP_SEQ (self->noise2, qstr::empty))
		{
			self.set (&qfields::noise2, game::Str (G->ad_SOUND_IMP_ROCK2));
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_ROCK3;
		if (QCPP_SEQ (self->noise3, qstr::empty))
		{
			self.set (&qfields::noise3, game::Str (G->ad_SOUND_IMP_ROCK3));
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_ROCK4;
		if (QCPP_SEQ (self->noise4, qstr::empty))
		{
			self.set (&qfields::noise4, game::Str (G->ad_SOUND_IMP_ROCK4));
		}
		// else if (self.ad_brkimpsound == ad_BTYPE_WOOD) {
	}
	else if (self->ad_brkimpsound == G->VR_ATT_DAGGER_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_WOOD1;
		if (QCPP_SEQ (self->noise1, qstr::empty))
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_IMP_WOOD1));
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_WOOD2;
		if (QCPP_SEQ (self->noise2, qstr::empty))
		{
			self.set (&qfields::noise2, game::Str (G->ad_SOUND_IMP_WOOD2));
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_WOOD3;
		if (QCPP_SEQ (self->noise3, qstr::empty))
		{
			self.set (&qfields::noise3, game::Str (G->ad_SOUND_IMP_WOOD3));
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_WOOD4;
		if (QCPP_SEQ (self->noise4, qstr::empty))
		{
			self.set (&qfields::noise4, game::Str (G->ad_SOUND_IMP_WOOD4));
		}
		// else if (self.ad_brkimpsound == ad_BTYPE_GLASS) {
	}
	else if (self->ad_brkimpsound == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_GLASS1;
		if (QCPP_SEQ (self->noise1, qstr::empty))
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_IMP_GLASS1));
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_GLASS2;
		if (QCPP_SEQ (self->noise2, qstr::empty))
		{
			self.set (&qfields::noise2, game::Str (G->ad_SOUND_IMP_GLASS2));
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_GLASS3;
		if (QCPP_SEQ (self->noise3, qstr::empty))
		{
			self.set (&qfields::noise3, game::Str (G->ad_SOUND_IMP_GLASS3));
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_GLASS4;
		if (QCPP_SEQ (self->noise4, qstr::empty))
		{
			self.set (&qfields::noise4, game::Str (G->ad_SOUND_IMP_GLASS4));
		}
		// else if (self.ad_brkimpsound == ad_BTYPE_METAL) {
	}
	else if (self->ad_brkimpsound == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_METAL1;
		if (QCPP_SEQ (self->noise1, qstr::empty))
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_IMP_METAL1));
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_METAL2;
		if (QCPP_SEQ (self->noise2, qstr::empty))
		{
			self.set (&qfields::noise2, game::Str (G->ad_SOUND_IMP_METAL2));
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_METAL3;
		if (QCPP_SEQ (self->noise3, qstr::empty))
		{
			self.set (&qfields::noise3, game::Str (G->ad_SOUND_IMP_METAL3));
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_METAL4;
		if (QCPP_SEQ (self->noise4, qstr::empty))
		{
			self.set (&qfields::noise4, game::Str (G->ad_SOUND_IMP_METAL4));
		}
		// else if (self.ad_brkimpsound == ad_BTYPE_FLESH) {
	}
	else if (self->ad_brkimpsound == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_FLESH1;
		if (QCPP_SEQ (self->noise1, qstr::empty))
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_IMP_FLESH1));
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_FLESH2;
		if (QCPP_SEQ (self->noise2, qstr::empty))
		{
			self.set (&qfields::noise2, game::Str (G->ad_SOUND_IMP_FLESH2));
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_FLESH3;
		if (QCPP_SEQ (self->noise3, qstr::empty))
		{
			self.set (&qfields::noise3, game::Str (G->ad_SOUND_IMP_FLESH3));
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_FLESH4;
		if (QCPP_SEQ (self->noise4, qstr::empty))
		{
			self.set (&qfields::noise4, game::Str (G->ad_SOUND_IMP_FLESH4));
		}
		// else if (self.ad_brkimpsound == ad_BTYPE_CERAMIC) {
	}
	else if (self->ad_brkimpsound == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_CERAMIC1;
		if (QCPP_SEQ (self->noise1, qstr::empty))
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_IMP_CERAMIC1));
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_IMP_CERAMIC2;
		if (QCPP_SEQ (self->noise2, qstr::empty))
		{
			self.set (&qfields::noise2, game::Str (G->ad_SOUND_IMP_CERAMIC2));
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_IMP_CERAMIC3;
		if (QCPP_SEQ (self->noise3, qstr::empty))
		{
			self.set (&qfields::noise3, game::Str (G->ad_SOUND_IMP_CERAMIC3));
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_IMP_CERAMIC4;
		if (QCPP_SEQ (self->noise4, qstr::empty))
		{
			self.set (&qfields::noise4, game::Str (G->ad_SOUND_IMP_CERAMIC4));
		}
		// else {
		// if (self.noise2 != "") {
	}
	else
	{
		if (QI (QCPP_SNE (self->noise2, qstr::empty)))
		{
			// if (self.noise3 != "") {
			if (QI (QCPP_SNE (self->noise3, qstr::empty)))
			{
				// if (self.noise4 != "") self.ad_brkimpqty = 4;
				if (QI (QCPP_SNE (self->noise4, qstr::empty)))
				{
					self.set (&qfields::ad_brkimpqty, 4.0f);
					// else self.ad_brkimpqty = 3;
				}
				else
				{
					self.set (&qfields::ad_brkimpqty, 3.0f);
					// else self.ad_brkimpqty = 2;
				}
			}
			else
			{
				self.set (&qfields::ad_brkimpqty, 2.0f);
				// else self.ad_brkimpqty = 1;
			}
		}
		else
		{
			self.set (&qfields::ad_brkimpqty, 1.0f);
			// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '80 8 1'; // Green/Brown
		}
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (80.0f, 8.0f, 1.0f));
		}
		// if (self.noise1 == "") self.noise1 = ad_SOUND_IMP_ROCK1;
		if (QCPP_SEQ (self->noise1, qstr::empty))
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_IMP_ROCK1));
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
		if (QCPP_SEQ (self->noise2, qstr::empty))
		{
			self.set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_EMPTY;
		if (QCPP_SEQ (self->noise3, qstr::empty))
		{
			self.set (&qfields::noise3, game::Str (G->ad_SOUND_EMPTY));
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_EMPTY;
		if (QCPP_SEQ (self->noise4, qstr::empty))
		{
			self.set (&qfields::noise4, game::Str (G->ad_SOUND_EMPTY));
		}
		// precache_sound (self.noise1);
	}
	bi::precache_sound (self->noise1);
	// precache_sound (self.noise2);
	bi::precache_sound (self->noise2);
	// precache_sound (self.noise3);
	bi::precache_sound (self->noise3);
	// precache_sound (self.noise4);
	bi::precache_sound (self->noise4);
	// if (self.ad_brkobjects < ad_BMODTYPE_SELF) self.ad_brkobjects = ad_BMODTYPE_ROCK1;
	if (self->ad_brkobjects < G->TRUE_)
	{
		self.set (&qfields::ad_brkobjects, G->MOVETYPE_BOUNCE_);
	}
	// if (self.ad_brkobj1 == "") self.ad_brkobjqty = 4; // Default
	if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
	{
		self.set (&qfields::ad_brkobjqty, 4.0f);
		// else {
		// if (self.ad_brkobj2 != "") {
	}
	else if (QI (QCPP_SNE (self->ad_brkobj2, qstr::empty)))
	{
		// if (self.ad_brkobj3 != "") {
		if (QI (QCPP_SNE (self->ad_brkobj3, qstr::empty)))
		{
			// if (self.ad_brkobj4 != "") self.ad_brkobjqty = 4;
			if (QI (QCPP_SNE (self->ad_brkobj4, qstr::empty)))
			{
				self.set (&qfields::ad_brkobjqty, 4.0f);
				// else self.ad_brkobjqty = 3;
			}
			else
			{
				self.set (&qfields::ad_brkobjqty, 3.0f);
				// else self.ad_brkobjqty = 2;
			}
		}
		else
		{
			self.set (&qfields::ad_brkobjqty, 2.0f);
			// else self.ad_brkobjqty = 1;
		}
	}
	else
	{
		self.set (&qfields::ad_brkobjqty, 1.0f);
		// if (self.ad_brkobjects == ad_BMODTYPE_ROCK1) {
	}
	if (self->ad_brkobjects == G->MOVETYPE_BOUNCE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '80 8 1'; // Green/Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (80.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK1A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK1A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK1B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK1B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK1C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_ROCK1C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK1D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_ROCK1D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK2) {
	}
	else if (self->ad_brkobjects == G->IID_WETSUIT_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '48 8 1'; // Green
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (48.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK2A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK2A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK2B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK2B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK2C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_ROCK2C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK2D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_ROCK2D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK3) {
	}
	else if (self->ad_brkobjects == G->IID_EMPATHY_SHIELDS_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '20 8 1'; // Light Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (20.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK3A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK3A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK3B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK3B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK3C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_ROCK3C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK3D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_ROCK3D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK4) {
	}
	else if (self->ad_brkobjects == G->IID_HORN_OF_CONJURING_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '168 8 1'; // Whiteish
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (168.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK4A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK4A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK4B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK4B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK4C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_ROCK4C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK4D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_ROCK4D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK5) {
	}
	else if (self->ad_brkobjects == G->VR_GRAB_GRENADE_POUCH_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '32 8 1'; // Blue
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (32.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK5A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK5A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK5B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK5B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK5C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_ROCK5C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK5D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_ROCK5D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK6) {
	}
	else if (self->ad_brkobjects == G->VR_GRAB_AMMO_POUCH_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '1 4 1'; // Black
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (1.0f, 4.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK6A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK6A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK6B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK6B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK6C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_ROCK6C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK6D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_ROCK6D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK7) {
	}
	else if (self->ad_brkobjects == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '1 4 1'; // Light Grey
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (1.0f, 4.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK7A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK7A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK7B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK7B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK7C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_ROCK7C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK7D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_ROCK7D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK8) {
	}
	else if (self->ad_brkobjects == G->QVR_PARTICLE_PRESET_CONTACTSPARKS_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '0 2 1'; // Dark Grey
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (0.0f, 2.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK8A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK8A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK8B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK8B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK8C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_ROCK8C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK8D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_ROCK8D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_ROCK9) {
	}
	else if (self->ad_brkobjects == G->QVR_PARTICLE_PRESET_BATTERYSMOKE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '96 8 1'; // Red/Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (96.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK9A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK9A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK9B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK9B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_ROCK9C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_ROCK9C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_ROCK9D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_ROCK9D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_WOOD1) {
	}
	else if (self->ad_brkobjects == G->VR_MELEE_JUMP_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Dark Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_WOOD1A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_WOOD1A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_WOOD1B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_WOOD1B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_WOOD1C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_WOOD1C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_WOOD1D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_WOOD1D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_WOOD2) {
	}
	else if (self->ad_brkobjects == G->MGP_POISE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '112 8 1'; // Light Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (112.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_WOOD2A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_WOOD2A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_WOOD2B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_WOOD2B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_WOOD2C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_WOOD2C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_WOOD2D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_WOOD2D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_WOOD3) {
	}
	else if (self->ad_brkobjects == G->VR_GUARD_NEAR_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '80 8 1'; // Green/Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (80.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_WOOD3A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_WOOD3A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_WOOD3B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_WOOD3B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_WOOD3C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_WOOD3C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_WOOD3D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_WOOD3D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_WOOD4) {
	}
	else if (self->ad_brkobjects == G->SVC_TEMPENTITY_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '24 8 1'; // Green/Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (24.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_WOOD4A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_WOOD4A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_WOOD4B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_WOOD4B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_WOOD4C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_WOOD4C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_WOOD4D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_WOOD4D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_GLASS1) {
	}
	else if (self->ad_brkobjects == G->IID_LAVA_NAILGUN_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '32 8 1'; // Blue
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (32.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_GLASS1A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_GLASS1A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_GLASS1B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_GLASS1B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_GLASS1C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_GLASS1C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_GLASS1D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_GLASS1D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_GLASS2) {
	}
	else if (self->ad_brkobjects == G->IID_LAVA_SUPER_NAILGUN_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '64 8 1'; // Red
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (64.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_GLASS2A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_GLASS2A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_GLASS2B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_GLASS2B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_GLASS2C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_GLASS2C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_GLASS2D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_GLASS2D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_GLASS3) {
	}
	else if (self->ad_brkobjects == G->FL_MONSTER_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '96 8 1'; // Pink/Yellow
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (96.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_GLASS3A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_GLASS3A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_GLASS3B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_GLASS3B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_GLASS3C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_GLASS3C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_GLASS3D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_GLASS3D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_GLASS4) {
	}
	else if (self->ad_brkobjects == G->IID_MULTI_ROCKET_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '128 4 1'; // Purple
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (128.0f, 4.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_GLASS4A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_GLASS4A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_GLASS4B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_GLASS4B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_GLASS4C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_GLASS4C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_GLASS4D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_GLASS4D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_METAL1) {
	}
	else if (self->ad_brkobjects == G->IID_ANTIGRAV_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_METAL1A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_METAL1A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_METAL1B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_METAL1B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_METAL1C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_METAL1C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_METAL1D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_METAL1D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_METAL2) {
	}
	else if (self->ad_brkobjects == G->IID_EARTHQUAKE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '80 8 1'; // Green/Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (80.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_METAL2A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_METAL2A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_METAL2B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_METAL2B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_METAL2C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_METAL2C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_METAL2D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_METAL2D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_METAL3) {
	}
	else if (self->ad_brkobjects == G->IID_V_SPHERE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '48 8 1'; // Green
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (48.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_METAL3A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_METAL3A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_METAL3B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_METAL3B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_METAL3C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_METAL3C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_METAL3D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_METAL3D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_METAL4) {
	}
	else if (self->ad_brkobjects == G->QVR_DECAL_MELEEMARK_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '48 8 1'; // Green
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (48.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_METAL4A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_METAL4A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_METAL4B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_METAL4B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_METAL4C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_METAL4C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_METAL4D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_METAL4D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_METAL5) {
	}
	else if (self->ad_brkobjects == G->QVR_GORE_SMASH_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '32 8 1'; // Blue
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (32.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_METAL5A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_METAL5A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_METAL5B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_METAL5B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_METAL5C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_METAL5C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_METAL5D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_METAL5D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK1) {
	}
	else if (self->ad_brkobjects == G->MG3_BASE_HEALTH_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK1A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_BRICK1A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK1B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_BRICK1B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK1C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_BRICK1C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK1D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_BRICK1D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK2) {
	}
	else if (self->ad_brkobjects == G->ad_BMODTYPE_BRICK2)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '80 8 1'; // Green/Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (80.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK2A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_BRICK2A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK2B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_BRICK2B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK2C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_BRICK2C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK2D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_BRICK2D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK3) {
	}
	else if (self->ad_brkobjects == G->VR_DUMMY_TYPES_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '48 8 1'; // Green
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (48.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK3A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_BRICK3A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK3B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_BRICK3B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK3C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_BRICK3C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK3D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_BRICK3D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK4) {
	}
	else if (self->ad_brkobjects == G->MG3_DEMON_DEATH9_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '0 8 1'; // Grey/White
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (0.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK4A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_BRICK4A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK4B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_BRICK4B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK4C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_BRICK4C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK4D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_BRICK4D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK5) {
	}
	else if (self->ad_brkobjects == G->MG3_HKNIGHT_DEATHB1_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK5A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_BRICK5A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK5B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_BRICK5B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK5C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_BRICK5C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK5D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_BRICK5D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK6) {
	}
	else if (self->ad_brkobjects == G->ad_BMODTYPE_BRICK6)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK6A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_BRICK6A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK6B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_BRICK6B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK6C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_BRICK6C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK6D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_BRICK6D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK7) {
	}
	else if (self->ad_brkobjects == G->AR_NAV_NEAR_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '32 8 1'; // Blue
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (32.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK7A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_BRICK7A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK7B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_BRICK7B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK7C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_BRICK7C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK7D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_BRICK7D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_BRICK8) {
	}
	else if (self->ad_brkobjects == G->ad_BMODTYPE_BRICK8)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '16 8 1'; // Brown
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (16.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_BRICK8A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_BRICK8A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_BRICK8B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_BRICK8B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_BRICK8C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_BRICK8C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_BRICK8D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_BRICK8D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_FLESH1) {
	}
	else if (self->ad_brkobjects == G->VR_MELEE_TIPJUMP_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '64 8 1'; // Red
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (64.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_FLESH1A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_FLESH1A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_FLESH1B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_FLESH1B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_FLESH1C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_FLESH1C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_FLESH1D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_FLESH1D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_FLESH2) {
	}
	else if (self->ad_brkobjects == G->IID_LAST_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '48 8 1'; // Green
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (48.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_FLESH2A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_FLESH2A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_FLESH2B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_FLESH2B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_FLESH2C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_FLESH2C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_FLESH2D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_FLESH2D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_FLESH3) {
	}
	else if (self->ad_brkobjects == G->VR_BURN_ON_YOU_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '168 8 1'; // Whiteish
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (168.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_FLESH3A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_FLESH3A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_FLESH3B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_FLESH3B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_FLESH3C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_FLESH3C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_FLESH3D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_FLESH3D));
		}
		// else if (self.ad_brkobjects == ad_BMODTYPE_CERAMIC1) {
	}
	else if (self->ad_brkobjects == G->VR_GREN_BOUNCE_)
	{
		// if (self.pos1_x + self.pos1_y == 0) self.pos1 = '96 8 1'; // Pink/Yellow
		if ((self->pos1.x + self->pos1.y) == 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (96.0f, 8.0f, 1.0f));
		}
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_GLASS3A;
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_GLASS3A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_GLASS3B;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_GLASS3B));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_BRK_GLASS3C;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_BRK_GLASS3C));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_BRK_GLASS3D;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_BRK_GLASS3D));
		}
		// else {
		// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK1A;
	}
	else
	{
		if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
		{
			self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK1A));
		}
		// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_EMPTY;
		if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
		{
			self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_EMPTY));
		}
		// if (self.ad_brkobj3 == "") self.ad_brkobj3 = ad_MODEL_EMPTY;
		if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
		{
			self.set (&qfields::ad_brkobj3, game::Str (G->ad_MODEL_EMPTY));
		}
		// if (self.ad_brkobj4 == "") self.ad_brkobj4 = ad_MODEL_EMPTY;
		if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
		{
			self.set (&qfields::ad_brkobj4, game::Str (G->ad_MODEL_EMPTY));
		}
		// precache_model(self.ad_brkobj1);
	}
	bi::precache_model (self->ad_brkobj1);
	// precache_model(self.ad_brkobj2);
	bi::precache_model (self->ad_brkobj2);
	// precache_model(self.ad_brkobj3);
	bi::precache_model (self->ad_brkobj3);
	// precache_model(self.ad_brkobj4);
	bi::precache_model (self->ad_brkobj4);
	// };
}

// ad/ad_breakable.qc:1166
void ad_breakable_defaults (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_defaults);
	int t0, t1;
	// self.waitmin = self.ad_waitmin2 = ad_FALSE;
	self.set (&qfields::ad_waitmin2, 0.0f);
	self.set (&qfields::waitmin, 0.0f);
	// if (self.count <= 0) self.count = ad_BREAK_DEFCOUNT;
	if (self->count <= 0.0f)
	{
		self.set (&qfields::count, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.cnt == 0) self.cnt = ad_BREAK_DEFCNT;
	if (self->cnt == 0.0f)
	{
		self.set (&qfields::cnt, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.cnt < 0) self.height = self.count;
	if (self->cnt < 0.0f)
	{
		self.set (&qfields::height, self->count);
		// else self.height = self.count + rint(random()*self.cnt);
	}
	else
	{
		t0 = QI (self->count);
		F (OFS_RETURN) = qbi::random ();
		t0 = QI (QF (t0) + qbi::rint (F (OFS_RETURN) * self->cnt));
		self.set (&qfields::height, QF (t0));
		// self.count = self.height;
	}
	t1 = QCPP_ADDRESS (self, fld::count, 457341);
	QCPP_STOREP (t1, QI (self->height));
	// if (self.ad_brktrigjump != 0 || self.ad_brktrigmissile != 0 || self.health < 0)
	t0 = QI (self->ad_brktrigjump != 0.0f);
	if (!t0)
	{
		t1 = QI (self->ad_brktrigmissile != 0.0f);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (self->health < 0.0f);
	}
	if (QF (t0) || QF (t1))
	{
		// self.spawnflags = self.spawnflags | ad_BREAK_NOSHOOT;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
	}
	// if (self.health == 0) self.health = 1;
	if (self->health == 0.0f)
	{
		self.set (&qfields::health, 1.0f);
	}
	// if (self.spawnflags & ad_BREAK_DAMAGE) {
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (self.dmg <= 0) self.dmg = 2;
		if (self->dmg <= 0.0f)
		{
			self.set (&qfields::dmg, 2.0f);
		}
		// else if (self.spawnflags & ad_BREAK_EXPLOSION) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.dmg <= 0) self.dmg = ad_DAMAGE_MONROCKET;
		if (self->dmg <= 0.0f)
		{
			self.set (&qfields::dmg, G->IID_ANTIGRAV_);
		}
		// if (!self.ad_brkvelbase) self.ad_brkvelbase = '50 50 100';
	}
	if (qvnot (self->ad_brkvelbase))
	{
		self.set (&qfields::ad_brkvelbase, glm::vec3 (50.0f, 50.0f, 100.0f));
	}
	// if (!self.ad_brkveladd) self.ad_brkveladd = '100 100 150';
	if (qvnot (self->ad_brkveladd))
	{
		self.set (&qfields::ad_brkveladd, glm::vec3 (100.0f, 100.0f, 150.0f));
	}
	// if (self.ad_brkavel <= 0) self.ad_brkavel = 200;
	if (self->ad_brkavel <= 0.0f)
	{
		self.set (&qfields::ad_brkavel, 200.0f);
	}
	// if (self.ad_brkfade <= 0) self.ad_brkfade = 4;
	if (self->ad_brkfade <= 0.0f)
	{
		self.set (&qfields::ad_brkfade, 4.0f);
	}
	// if (self.angles_y && self.ad_classtype != ad_CT_FUNCBREAKMDL) {
	t0 = QI (self->angles.y);
	t1 = QI (QF (t0) != 0.0f);
	if (t1)
	{
		t1 = QI (self->ad_classtype != G->ad_CT_FUNCBREAKMDL);
	}
	if (QF (t0) && QF (t1))
	{
		// self.movedir_y = self.angles_y;
		QSETF (self, fld::movedir_y, 457410, self->angles.y);
		// self.spawnflags = self.spawnflags | ad_BREAK_MOVEDIR;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	}
	// self.mangle = self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::mangle, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.velocity = self.avelocity = '0 0 0';
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETV3 (self, fld::velocity_x, 457422, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// };
}

// ad/ad_breakable.qc:1220
void ad_funcbreakable_damageon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_funcbreakable_damageon);
	// self.takedamage = ad_DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.ad_th_pain = ad_funcbreakable_pain;
	self.set (&qfields::ad_th_pain, G->ad_funcbreakable_pain);
	// self.ad_th_die = ad_funcbreakable_death;
	self.set (&qfields::ad_th_die, G->ad_funcbreakable_death);
	// };
}

// ad/ad_breakable.qc:1228
void ad_breakable_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_trigger_touch);
	// { if (other.flags & ad_FL_CLIENT) dprint("Client "); };
	if ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		bi::dprint (qstr::client);
	}
}

// ad/ad_breakable.qc:1232
void ad_breakable_trigger_field (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_trigger_field);
	// ad_targ.ad_trigger_field = spawn();
	ad_targ.set (&qfields::ad_trigger_field, bi::spawn ());
	// ad_targ.ad_trigger_field.ad_classtype = ad_CT_TEMPTRIG;
	E (ad_targ)->ad_trigger_field.set (&qfields::ad_classtype, G->ad_CT_TEMPTRIG);
	// ad_targ.ad_trigger_field.movetype = ad_MOVETYPE_NONE;
	E (ad_targ)->ad_trigger_field.set (&qfields::movetype, 0.0f);
	// ad_targ.ad_trigger_field.solid = ad_SOLID_TRIGGER;
	E (ad_targ)->ad_trigger_field.set (&qfields::solid, G->TRUE_);
	// ad_targ.ad_trigger_field.owner = ad_targ;
	E (ad_targ)->ad_trigger_field.set (&qfields::owner, ad_targ);
	// ad_targ.ad_trigger_field.touch = ad_breakable_trigger_touch;
	E (ad_targ)->ad_trigger_field.set (&qfields::touch, G->ad_breakable_trigger_touch);
	// setsize(ad_targ.ad_trigger_field, ad_targ.ad_bbmins, ad_targ.ad_bbmaxs);
	bi::setsize (E (ad_targ)->ad_trigger_field, E (ad_targ)->ad_bbmins, E (ad_targ)->ad_bbmaxs);
	// setorigin(ad_targ.ad_trigger_field, ad_targ.origin);
	bi::setorigin (E (ad_targ)->ad_trigger_field, E (ad_targ)->origin);
	// };
}

// ad/ad_breakable.qc:1245
void ad_breakable_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_on);
	int t0;
	// self.use = ad_SUB_Null;
	self.set (&qfields::use, G->ad_SUB_Null);
	// if (self.ad_bsporigin) {
	if (self->ad_bsporigin != 0.0f)
	{
		// self.solid = ad_SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_PUSH;
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// setmodel (self, self.model);
		bi::setmodel (self, self->model);
		// setorigin (self, self.origin);
		bi::setorigin (self, self->origin);
		// setsize (self, self.mins , self.maxs);
		bi::setsize (self, self->mins, self->maxs);
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.origin = ad_bmodel_origin(self);
		t0 = self->ad_attachment.ofs ();
		Ent (t0).set (&qfields::origin, qc::ad_bmodel_origin (self));
		// setorigin(self.ad_attachment, self.ad_attachment.origin);
		bi::setorigin (self->ad_attachment, E (self->ad_attachment)->origin);
		// else {
		// self.solid = ad_SOLID_BBOX;
	}
	else
	{
		self.set (&qfields::solid, G->VR_ATT_DAGGER_);
		// self.movetype = ad_MOVETYPE_NONE;
		self.set (&qfields::movetype, 0.0f);
		// setmodel (self, self.mdl);
		bi::setmodel (self, self->mdl);
		// setorigin (self, self.origin);
		bi::setorigin (self, self->origin);
		// setsize (self, self.ad_bbmins , self.ad_bbmaxs);
		bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
		// self.angles = self.pos2;
		self.set (&qfields::angles, self->pos2);
		// self.skin = self.ad_exactskin;
		self.set (&qfields::skin, self->ad_exactskin);
		// if (self.ad_brkmdltype < 10) self.frame = self.ad_brkmdltype;
		if (self->ad_brkmdltype < 10.0f)
		{
			self.set (&qfields::frame, self->ad_brkmdltype);
			// else self.frame = 0;
		}
		else
		{
			self.set (&qfields::frame, 0.0f);
			// self.ad_attachment = self;
		}
		self.set (&qfields::ad_attachment, self);
		// if (self.spawnflags & ad_BREAK_NOSHOOT) {
	}
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.takedamage = ad_DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
		// self.ad_th_pain = ad_SUB_Null_pain;
		self.set (&qfields::ad_th_pain, G->ad_SUB_Null_pain);
		// self.ad_th_die = ad_SUB_Null;
		self.set (&qfields::ad_th_die, G->ad_SUB_Null);
		// else {
		// if (self.ad_brkdelaydamage > 0) {
	}
	else
	{
		if (self->ad_brkdelaydamage > 0.0f)
		{
			// self.takedamage = ad_DAMAGE_NO;
			self.set (&qfields::takedamage, 0.0f);
			// self.ad_th_pain = ad_SUB_Null_pain;
			self.set (&qfields::ad_th_pain, G->ad_SUB_Null_pain);
			// self.ad_th_die = ad_SUB_Null;
			self.set (&qfields::ad_th_die, G->ad_SUB_Null);
			// self.think = ad_funcbreakable_damageon;
			self.set (&qfields::think, G->ad_funcbreakable_damageon);
			// self.nextthink = self.ad_waitmin2 = time + self.ad_brkdelaydamage;
			t0 = QI (G->time + self->ad_brkdelaydamage);
			self.set (&qfields::ad_waitmin2, QF (t0));
			self.set (&qfields::nextthink, QF (t0));
			// else {
			// self.takedamage = ad_DAMAGE_YES;
		}
		else
		{
			self.set (&qfields::takedamage, G->TRUE_);
			// self.ad_th_pain = ad_funcbreakable_pain;
			self.set (&qfields::ad_th_pain, G->ad_funcbreakable_pain);
			// self.ad_th_die = ad_funcbreakable_death;
			self.set (&qfields::ad_th_die, G->ad_funcbreakable_death);
			// self.ad_bleedcolour = self.pos1_x;
		}
		self.set (&qfields::ad_bleedcolour, self->pos1.x);
		// if (self.ad_bsporigin) self.oldorigin = ad_bmodel_origin(self);
		if (self->ad_bsporigin != 0.0f)
		{
			self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self));
			// else self.oldorigin = self.origin;
		}
		else
		{
			self.set (&qfields::oldorigin, self->origin);
			// self.use = ad_funcbreakable_use;
		}
	}
	self.set (&qfields::use, G->ad_funcbreakable_use);
	// if (self.ad_brktrigjump) self.touch = ad_funcbreakable_touch;
	if (self->ad_brktrigjump != 0.0f)
	{
		self.set (&qfields::touch, G->ad_funcbreakable_touch);
	}
	// };
}

// ad/ad_breakable.qc:1321
void ad_func_breakable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_breakable);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.style < ad_BTYPE_ROCK || self.style > ad_BTYPE_MAX) self.style = ad_BTYPE_ROCK;
	if (self->style < G->TRUE_ || self->style > G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		self.set (&qfields::style, G->TRUE_);
	}
	// ad_breakable_cache();
	qc::ad_breakable_cache (self);
	// ad_breakable_defaults();
	qc::ad_breakable_defaults (self);
	// if (self.targetname == "" && self.spawnflags & ad_BREAK_NOSHOOT) {
	if (QCPP_SEQ (self->targetname, qstr::empty) && (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_))
	{
		// if (self.ad_brktrigjump != 0 || self.ad_brktrigmissile != 0) {
		if (self->ad_brktrigjump != 0.0f || self->ad_brktrigmissile != 0.0f)
		{
			// dprint("\b[BRKMDL]\b trigger jump/missile exception!\n");
			bi::dprint (qstr::trigger_jump_missile_exception_nl);
			// else {
			// dprint("\b[BRKMDL]\b Cannot be triggered or shoot, removed\n");
		}
		else
		{
			bi::dprint (qstr::cannot_be_triggered_or_shoot_removed);
			// setmodel (self, self.model); // set size and link into world
			bi::setmodel (self, self->model);
			// setorigin (self, self.origin);
			bi::setorigin (self, self->origin);
			// setsize (self, self.mins , self.maxs);
			bi::setsize (self, self->mins, self->maxs);
			// self.oldorigin = ad_bmodel_origin(self);
			self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self));
			// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker (self->oldorigin, G->cVR_OffHand);
			// dprint("\b[BRKMDL]\b Origin - ");
			// dprint(vtos(self.oldorigin));
			// dprint("\n");
			game::dprint (qstr::origin, self->oldorigin, qstr::nl);
			// remove(self);
			bi::remove (self);
			// return;
			return;
			// self.ad_classtype = ad_CT_FUNCBREAK;
		}
	}
	self.set (&qfields::ad_classtype, G->ad_CT_FUNCBREAK);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	self.set (&qfields::ad_classgroup, G->ad_CG_BREAKABLE);
	// self.ad_bsporigin = ad_TRUE;  // bmodel origin 0,0,0
	self.set (&qfields::ad_bsporigin, G->TRUE_);
	// self.wait = -1;    // Always work once, cannot unbreak
	self.set (&qfields::wait, -1.0f);
	// if (self.spawnflags & ad_BREAK_STARTOFF) self.use = ad_breakable_on;
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		self.set (&qfields::use, G->ad_breakable_on);
		// };
		return;
	}
	// else ad_breakable_on();
	qc::ad_breakable_on (self);
	// };
}

// ad/ad_breakable.qc:1366
void ad_func_breakable_spawner (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_breakable_spawner);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.targetname == "") {
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		// dprint("\b[BRKTRIG]\b Missing targetname\n");
		bi::dprint (qstr::missing_targetname_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if (self.style < ad_BTYPE_ROCK || self.style > ad_BTYPE_MAX) self.style = ad_BTYPE_ROCK;
	t0 = QI (self->style < G->TRUE_);
	if (!t0)
	{
		t1 = self->style > G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	if (QF (t0) || t1)
	{
		self.set (&qfields::style, G->TRUE_);
	}
	// ad_breakable_cache();
	qc::ad_breakable_cache (self);
	// ad_breakable_defaults();
	qc::ad_breakable_defaults (self);
	// self.ad_classtype = ad_CT_FUNCBREAKSPN;
	self.set (&qfields::ad_classtype, G->ad_CT_FUNCBREAKSPN);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	self.set (&qfields::ad_classgroup, G->ad_CG_BREAKABLE);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_brkvol_x < 8) self.ad_brkvol_x = 8;
	if (self->ad_brkvol.x < 8.0f)
	{
		QSETF (self, fld::ad_brkvol_x, 457699, 8.0f);
	}
	// if (self.ad_brkvol_y < 8) self.ad_brkvol_y = 8;
	if (self->ad_brkvol.y < 8.0f)
	{
		QSETF (self, fld::ad_brkvol_y, 457704, 8.0f);
	}
	// if (self.ad_brkvol_z < 8) self.ad_brkvol_z = 8;
	if (self->ad_brkvol.z < 8.0f)
	{
		QSETF (self, fld::ad_brkvol_z, 457709, 8.0f);
	}
	// self.ad_exactskin = self.ad_brkmdltype = 0;
	self.set (&qfields::ad_brkmdltype, 0.0f);
	self.set (&qfields::ad_exactskin, 0.0f);
	// self.ad_attachment = self;
	self.set (&qfields::ad_attachment, self);
	// self.use = ad_funcbreakable_use;
	self.set (&qfields::use, G->ad_funcbreakable_use);
	// };
}

// ad/ad_breakable.qc:1415
void ad_breakable_wall_state (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_wall_state);
	// if (self.state == ad_STATE_ENABLED) {
	if (self->state == G->AID_LAVA_NAILS_)
	{
		// if (self.spawnflags & ad_BREAKWALL_SOLID) {
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.solid = ad_SOLID_BSP;
			self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.movetype = ad_MOVETYPE_PUSH;
			self.set (&qfields::movetype, G->AID_PLASMA_);
			// else {
			// self.solid = ad_SOLID_NOT;
		}
		else
		{
			self.set (&qfields::solid, 0.0f);
			// self.movetype = ad_MOVETYPE_NONE;
			self.set (&qfields::movetype, 0.0f);
			// setmodel (self, self.mdl);
		}
		bi::setmodel (self, self->mdl);
		// };
		return;
	}
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// };
}

// ad/ad_breakable.qc:1442
void ad_breakable_wall_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_breakable_wall_use);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
	}
	// if (self.state == ad_STATE_ENABLED) self.state = ad_STATE_DISABLED;
	if (self->state == G->AID_LAVA_NAILS_)
	{
		self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else self.state = ad_STATE_ENABLED;
	}
	else
	{
		self.set (&qfields::state, G->AID_LAVA_NAILS_);
		// ad_breakable_wall_state();
	}
	qc::ad_breakable_wall_state (self);
	// if (self.spawnflags & ad_BREAKWALL_FADEOUT && self.state == ad_STATE_ENABLED) {
	t0 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->state == G->AID_LAVA_NAILS_;
	}
	if (t0 && t1)
	{
		// self.nextthink = time + self.waitmin + random()*self.waitmin;
		t0 = G->time + self->waitmin;
		F (OFS_RETURN) = qbi::random ();
		t0 = t0 + (F (OFS_RETURN) * self->waitmin);
		self.set (&qfields::nextthink, t0);
		// self.think = ad_breakable_remove;
		self.set (&qfields::think, G->ad_breakable_remove);
		// self.movetype = ad_MOVETYPE_NONE;
		self.set (&qfields::movetype, 0.0f);
		// self.solid = ad_SOLID_BBOX;
		self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_breakable.qc:1469
void ad_func_breakable_wall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_breakable_wall);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_FUNCBREAKWALL;
	self.set (&qfields::ad_classtype, G->ad_CT_FUNCBREAKWALL);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	self.set (&qfields::ad_classgroup, G->ad_CG_BREAKABLE);
	// self.ad_bsporigin = ad_TRUE;  // bmodel origin 0,0,0
	self.set (&qfields::ad_bsporigin, G->TRUE_);
	// self.angles = '0 0 0';  // Stop model twisting
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;  // Save for later
	self.set (&qfields::mdl, self->model);
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.solid = ad_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	bi::setmodel (self, self->mdl);
	// if (self.spawnflags & ad_BREAKWALL_FADEOUT) self.wait = -1;
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::wait, -1.0f);
	}
	// if (!self.waitmin) self.waitmin = 4;
	if (!QI (self->waitmin))
	{
		self.set (&qfields::waitmin, 4.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_breakable_wall_use;
	self.set (&qfields::ad_estate_use, G->ad_breakable_wall_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.spawnflags & ad_BREAKWALL_START_ON) self.state = ad_STATE_ENABLED;
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		self.set (&qfields::state, G->AID_LAVA_NAILS_);
		// else self.state = ad_STATE_DISABLED;
	}
	else
	{
		self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_breakable_wall_state();
	}
	qc::ad_breakable_wall_state (self);
	// };
}

// ad/ad_breakable.qc:1518
void ad_trig_monbreak_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trig_monbreak_delay);
	// if (self.target != "") {
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		// self.owner = find(world,targetname,self.target);
		game::self ().set (&qfields::owner, bi::find (G->world, fld::targetname, E (G->self)->target));
		// if (self.owner.ad_classtype == ad_CT_FUNCBREAK) {
		if (E (E (G->self)->owner)->ad_classtype == G->ad_CT_FUNCBREAK)
		{
			// self.owner.ad_activate = self;
			Ent (E (G->self)->owner).set (&qfields::ad_activate, G->self);
			// self = self.owner;
			G->self = E (G->self)->owner;
			// self.use();
			QCALLD (E (G->self)->use);
		}
		// };
	}
}

// ad/ad_breakable.qc:1533
void ad_trig_monbreak_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trig_monbreak_use);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// self.ad_attack_finished = ad_LARGE_TIMER;
	game::self ().set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
	// if (self.ad_target2 != "") {
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		// self.enemy = find(world,targetname,self.ad_target2);
		game::self ().set (&qfields::enemy, bi::find (G->world, fld::targetname, E (G->self)->ad_target2));
		// if (self.enemy.flags & ad_FL_MONSTER) {
		if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (self.spawnflags & ad_MONTRIG_WAKEUPANIM) self.enemy.ad_wakeuptrigger = ad_TRUE;
			if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				Ent (E (G->self)->enemy).set (&qfields::ad_wakeuptrigger, G->TRUE_);
			}
			// ad_trigger_ent(self.enemy, other);
			qc::ad_trigger_ent (Ent (QI (E (G->self)->enemy.bits ())), G->other);
		}
		// if (self.spawnflags & ad_MONTRIG_NODELAY) ad_trig_monbreak_delay();
	}
	if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		qc::ad_trig_monbreak_delay ();
		// };
		return;
	}
	// self.nextthink = time + self.wait;
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->wait);
	// self.think = ad_trig_monbreak_delay;
	game::self ().set (&qfields::think, G->ad_trig_monbreak_delay);
	// };
}

// ad/ad_breakable.qc:1561
void ad_trigger_monsterbreak (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterbreak);
	// self.ad_classtype = ad_CT_TRIGMONBREAK;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGMONBREAK);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	self.set (&qfields::ad_classgroup, G->ad_CG_BREAKABLE);
	// if (self.wait <= 0) self.wait = 0.2;
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 0.200000003f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trig_monbreak_use;
	self.set (&qfields::ad_estate_use, G->ad_trig_monbreak_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_breakable.qc:1614
void ad_func_breakable_ceramic_model (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_breakable_ceramic_model);
	int t0;
	// self.ad_classtype = ad_CT_FUNCBREAKMDL;
	self.set (&qfields::ad_classtype, G->ad_CT_FUNCBREAKMDL);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	self.set (&qfields::ad_classgroup, G->ad_CG_BREAKABLE);
	// self.style = ad_BTYPE_CERAMIC;
	self.set (&qfields::style, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_brkobjects = ad_BMODTYPE_CUSTOM;
	self.set (&qfields::ad_brkobjects, G->AID_LAVA_NAILS_);
	// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '168 8 1'; // Whiteish
	t0 = QI (qc::ad_CheckZeroVector (self->pos1) != 0.0f);
	if (t0)
	{
		self.set (&qfields::pos1, glm::vec3 (168.0f, 8.0f, 1.0f));
	}
	// if (self.ad_exactskin <= 0) self.ad_exactskin = 0;
	if (self->ad_exactskin <= 0.0f)
	{
		self.set (&qfields::ad_exactskin, 0.0f);
	}
	// self.skin = self.ad_exactskin;
	self.set (&qfields::skin, self->ad_exactskin);
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (self->angles.y <= 0.0f)
	{
		F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
		QSETF (self, fld::angles_y, 457966, F (OFS_RETURN));
	}
	// self.pos2 = self.angles; // Save for later
	self.set (&qfields::pos2, self->angles);
	// self.wait = -1;    // Only break once
	self.set (&qfields::wait, -1.0f);
	// if (self.ad_brkpuff < 1) self.ad_brkpuff = 0;
	if (self->ad_brkpuff < 1.0f)
	{
		self.set (&qfields::ad_brkpuff, 0.0f);
		// else self.ad_brkpuff = 1;
	}
	else
	{
		self.set (&qfields::ad_brkpuff, 1.0f);
		// ad_breakable_cache();
	}
	qc::ad_breakable_cache (self);
	// ad_breakable_defaults();
	qc::ad_breakable_defaults (self);
	// if (self.spawnflags & ad_BREAK_STARTOFF) self.use = ad_breakable_on;
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		self.set (&qfields::use, G->ad_breakable_on);
		// };
		return;
	}
	// else ad_breakable_on();
	qc::ad_breakable_on (self);
	// };
}

// ad/ad_breakable.qc:1646
void ad_misc_breakable_vase1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_breakable_vase1);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.mdl == "") self.mdl = "progs/brk_vase1.mdl";
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_brk_vase1_mdl);
	}
	// precache_model(self.mdl);
	bi::precache_model (self->mdl);
	// if (self.ad_brkobj1 == "") self.ad_brkobj1 = "progs/brk_vase1part1.mdl";
	if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
	{
		self.set (&qfields::ad_brkobj1, qstr::progs_brk_vase1part1_mdl);
	}
	// if (self.ad_brkobj2 == "") self.ad_brkobj2 = "progs/brk_vase1part2.mdl";
	if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
	{
		self.set (&qfields::ad_brkobj2, qstr::progs_brk_vase1part2_mdl);
	}
	// if (self.ad_brkobj3 == "") self.ad_brkobj3 = "progs/brk_vase1part3.mdl";
	if (QCPP_SEQ (self->ad_brkobj3, qstr::empty))
	{
		self.set (&qfields::ad_brkobj3, qstr::progs_brk_vase1part3_mdl);
	}
	// if (self.ad_brkobj4 == "") self.ad_brkobj4 = "progs/brk_vase1part4.mdl";
	if (QCPP_SEQ (self->ad_brkobj4, qstr::empty))
	{
		self.set (&qfields::ad_brkobj4, qstr::progs_brk_vase1part4_mdl);
	}
	// if (self.ad_brkmdltype <= 0) self.ad_brkmdltype = 0;
	if (self->ad_brkmdltype <= 0.0f)
	{
		self.set (&qfields::ad_brkmdltype, 0.0f);
	}
	// if (self.ad_brkmdltype == 2 || self.ad_brkmdltype == 3) {
	t0 = QI (self->ad_brkmdltype == 2.0f);
	if (!t0)
	{
		t1 = self->ad_brkmdltype == 3.0f;
	}
	if (QF (t0) || t1)
	{
		// self.ad_bbmins = '-16 -16 -16';
		self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -16.0f));
		// self.ad_bbmaxs = '16 16 24';
		self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 24.0f));
		// self.ad_brkvol = '32 32 40';
		QSETV3 (self, fld::ad_brkvol_x, 458035, glm::vec3 (32.0f, 32.0f, 40.0f));
		// else {
		// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-8 -8 -16';
	}
	else
	{
		t0 = QI (qc::ad_CheckZeroVector (self->ad_bbmins) != 0.0f);
		if (t0)
		{
			self.set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -16.0f));
		}
		// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '8 8 16';
		t0 = QI (qc::ad_CheckZeroVector (self->ad_bbmaxs) != 0.0f);
		if (t0)
		{
			self.set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 16.0f));
		}
		// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '16 16 32';
		t0 = QI (qc::ad_CheckZeroVector (self->ad_brkvol) != 0.0f);
		if (t0)
		{
			QSETV3 (self, fld::ad_brkvol_x, 458054, glm::vec3 (16.0f, 16.0f, 32.0f));
		}
		// ad_func_breakable_ceramic_model();
	}
	qc::ad_func_breakable_ceramic_model (self);
	// };
}

// ad/ad_breakable.qc:1676
void ad_func_breakable_vase (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_breakable_vase);
	// void() ad_func_breakable_vase = { ad_misc_breakable_vase1(); };
	qc::ad_misc_breakable_vase1 (self);
}

// ad/ad_breakable.qc:1680
void ad_misc_breakable_pot_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_breakable_pot_setup);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_brkmdltype == -1) self.ad_brkmdltype = rint(11+(random()*3.5));
	if (self->ad_brkmdltype == -1.0f)
	{
		t0 = qbi::random () * 3.5f;
		self.set (&qfields::ad_brkmdltype, qbi::rint (11.0f + t0));
	}
	// if (self.ad_brkmdltype < -1) self.ad_brkmdltype = rint(21+(random()*3.5));
	if (self->ad_brkmdltype < -1.0f)
	{
		t0 = qbi::random () * 3.5f;
		self.set (&qfields::ad_brkmdltype, qbi::rint (21.0f + t0));
	}
	// if (self.ad_brkmdltype < 11) self.ad_brkmdltype = 11;
	if (self->ad_brkmdltype < 11.0f)
	{
		self.set (&qfields::ad_brkmdltype, 11.0f);
		// else if (self.ad_brkmdltype > 25) self.ad_brkmdltype = 25;
	}
	else if (self->ad_brkmdltype > 25.0f)
	{
		self.set (&qfields::ad_brkmdltype, 25.0f);
		// else if (self.ad_brkmdltype > 15 && self.ad_brkmdltype < 21) self.ad_brkmdltype = 15;
	}
	else
	{
		t0 = self->ad_brkmdltype > 15.0f;
		if (QI (t0))
		{
			t1 = self->ad_brkmdltype < 21.0f;
		}
		if (t0 && t1)
		{
			self.set (&qfields::ad_brkmdltype, 15.0f);
		}
		// if (self.ad_brkmdltype == 11) self.mdl = "progs/brk_pot1a.mdl";
	}
	switch (qcpp_case (self->ad_brkmdltype))
	{
		case 11:
			self.set (&qfields::mdl, qstr::progs_brk_pot1a_mdl);
			// else if (self.ad_brkmdltype == 12) self.mdl = "progs/brk_pot1b.mdl";
			break;
		case 12:
			self.set (&qfields::mdl, qstr::progs_brk_pot1b_mdl);
			// else if (self.ad_brkmdltype == 13) self.mdl = "progs/brk_pot1c.mdl";
			break;
		case 13:
			self.set (&qfields::mdl, qstr::progs_brk_pot1c_mdl);
			// else if (self.ad_brkmdltype == 14) self.mdl = "progs/brk_pot1d.mdl";
			break;
		case 14:
			self.set (&qfields::mdl, qstr::progs_brk_pot1d_mdl);
			// else if (self.ad_brkmdltype == 15) self.mdl = "progs/brk_pot1aflr.mdl";
			break;
		case 15:
			self.set (&qfields::mdl, qstr::progs_brk_pot1aflr_mdl);
			// else if (self.ad_brkmdltype == 21) self.mdl = "progs/brk_pot2a.mdl";
			break;
		case 21:
			self.set (&qfields::mdl, qstr::progs_brk_pot2a_mdl);
			// else if (self.ad_brkmdltype == 22) self.mdl = "progs/brk_pot2b.mdl";
			break;
		case 22:
			self.set (&qfields::mdl, qstr::progs_brk_pot2b_mdl);
			// else if (self.ad_brkmdltype == 23) self.mdl = "progs/brk_pot2c.mdl";
			break;
		case 23:
			self.set (&qfields::mdl, qstr::progs_brk_pot2c_mdl);
			// else if (self.ad_brkmdltype == 24) self.mdl = "progs/brk_pot2d.mdl";
			break;
		case 24:
			self.set (&qfields::mdl, qstr::progs_brk_pot2d_mdl);
			// else if (self.ad_brkmdltype == 25) self.mdl = "progs/brk_pot2aflr.mdl";
			break;
		case 25:
			self.set (&qfields::mdl, qstr::progs_brk_pot2aflr_mdl);
			break;
	}
	// precache_model(self.mdl);
	bi::precache_model (self->mdl);
	// if (self.ad_brkmdltype == 11 || self.ad_brkmdltype == 21) {
	t0 = self->ad_brkmdltype == 11.0f;
	if (!QI (t0))
	{
		t1 = self->ad_brkmdltype == 21.0f;
	}
	if (t0 || t1)
	{
		// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-16 -16 -16';
		t0 = qc::ad_CheckZeroVector (self->ad_bbmins) != 0.0f;
		if (QI (t0))
		{
			self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -16.0f));
		}
		// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '16 16 32';
		t0 = qc::ad_CheckZeroVector (self->ad_bbmaxs) != 0.0f;
		if (QI (t0))
		{
			self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 32.0f));
		}
		// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '32 32 48';
		t0 = qc::ad_CheckZeroVector (self->ad_brkvol) != 0.0f;
		if (QI (t0))
		{
			QSETV3 (self, fld::ad_brkvol_x, 458183, glm::vec3 (32.0f, 32.0f, 48.0f));
		}
		// else if (self.ad_brkmdltype == 12 || self.ad_brkmdltype == 22) {
	}
	else
	{
		t0 = self->ad_brkmdltype == 12.0f;
		if (!QI (t0))
		{
			t1 = self->ad_brkmdltype == 22.0f;
		}
		if (t0 || t1)
		{
			// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-10 -10 -16';
			t0 = qc::ad_CheckZeroVector (self->ad_bbmins) != 0.0f;
			if (QI (t0))
			{
				self.set (&qfields::ad_bbmins, glm::vec3 (-10.0f, -10.0f, -16.0f));
			}
			// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '10 10 16';
			t0 = qc::ad_CheckZeroVector (self->ad_bbmaxs) != 0.0f;
			if (QI (t0))
			{
				self.set (&qfields::ad_bbmaxs, glm::vec3 (10.0f, 10.0f, 16.0f));
			}
			// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '20 20 32';
			t0 = qc::ad_CheckZeroVector (self->ad_brkvol) != 0.0f;
			if (QI (t0))
			{
				QSETV3 (self, fld::ad_brkvol_x, 458209, glm::vec3 (20.0f, 20.0f, 32.0f));
			}
			// else if (self.ad_brkmdltype == 13 || self.ad_brkmdltype == 23) {
		}
		else
		{
			t0 = self->ad_brkmdltype == 13.0f;
			if (!QI (t0))
			{
				t1 = self->ad_brkmdltype == 23.0f;
			}
			if (t0 || t1)
			{
				// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-16 -16 -16';
				t0 = qc::ad_CheckZeroVector (self->ad_bbmins) != 0.0f;
				if (QI (t0))
				{
					self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -16.0f));
				}
				// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '16 16 32';
				t0 = qc::ad_CheckZeroVector (self->ad_bbmaxs) != 0.0f;
				if (QI (t0))
				{
					self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 32.0f));
				}
				// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '32 32 48';
				t0 = qc::ad_CheckZeroVector (self->ad_brkvol) != 0.0f;
				if (QI (t0))
				{
					QSETV3 (self, fld::ad_brkvol_x, 458235, glm::vec3 (32.0f, 32.0f, 48.0f));
				}
				// else if (self.ad_brkmdltype == 14 || self.ad_brkmdltype == 24) {
			}
			else
			{
				t0 = self->ad_brkmdltype == 14.0f;
				if (!QI (t0))
				{
					t1 = self->ad_brkmdltype == 24.0f;
				}
				if (t0 || t1)
				{
					// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-12 -12 -16';
					t0 = qc::ad_CheckZeroVector (self->ad_bbmins) != 0.0f;
					if (QI (t0))
					{
						self.set (&qfields::ad_bbmins, glm::vec3 (-12.0f, -12.0f, -16.0f));
					}
					// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '12 12 32';
					t0 = qc::ad_CheckZeroVector (self->ad_bbmaxs) != 0.0f;
					if (QI (t0))
					{
						self.set (&qfields::ad_bbmaxs, glm::vec3 (12.0f, 12.0f, 32.0f));
					}
					// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '24 24 48';
					t0 = qc::ad_CheckZeroVector (self->ad_brkvol) != 0.0f;
					if (QI (t0))
					{
						QSETV3 (self, fld::ad_brkvol_x, 458261, glm::vec3 (24.0f, 24.0f, 48.0f));
					}
					// else if (self.ad_brkmdltype == 15 || self.ad_brkmdltype == 25) {
				}
				else
				{
					if (self->ad_brkmdltype == 15.0f || self->ad_brkmdltype == 25.0f)
					{
						// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
						if (self->angles.y <= 0.0f)
						{
							F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
							QSETF (self, fld::angles_y, 458277, F (OFS_RETURN));
						}
						// self.ad_bbmins = ad_mathlib_vectorotateZ('-20 -12 -16', self.angles_y);
						self.set (&qfields::ad_bbmins,
						          qc::ad_mathlib_vectorotateZ (glm::vec3 (-20.0f, -12.0f, -16.0f), self->angles.y));
						// if (self.ad_bbmins_x > -16) self.ad_bbmins_x = -16;
						if (self->ad_bbmins.x > -16.0f)
						{
							QSETF (self, fld::ad_bbmins, 458287, -16.0f);
						}
						// if (self.ad_bbmins_y > -16) self.ad_bbmins_y = -16;
						if (self->ad_bbmins.y > -16.0f)
						{
							QSETF (self, fld::ad_bbmins_y, 458292, -16.0f);
						}
						// self.ad_bbmaxs = ad_mathlib_vectorotateZ('20 12 12', self.angles_y);
						self.set (&qfields::ad_bbmaxs,
						          qc::ad_mathlib_vectorotateZ (glm::vec3 (20.0f, 12.0f, 12.0f), self->angles.y));
						// if (self.ad_bbmaxs_x < 16) self.ad_bbmaxs_x = 16;
						if (self->ad_bbmaxs.x < 16.0f)
						{
							QSETF (self, fld::ad_bbmaxs, 458302, 16.0f);
						}
						// if (self.ad_bbmaxs_y < 16) self.ad_bbmaxs_y = 16;
						if (self->ad_bbmaxs.y < 16.0f)
						{
							QSETF (self, fld::ad_bbmaxs_y, 458307, 16.0f);
						}
						// if (self.ad_brkmdltype == 25) self.ad_bbmaxs_z = 8;
						if (self->ad_brkmdltype == 25.0f)
						{
							QSETF (self, fld::ad_bbmaxs_z, 458312, 8.0f);
						}
						// self.ad_brkvol = '32 32 32';
						QSETV3 (self, fld::ad_brkvol_x, 458314, glm::vec3 (32.0f, 32.0f, 32.0f));
					}
					// if (self.ad_brkmdltype >= 11 && self.ad_brkmdltype <= 15) {
				}
			}
		}
	}
	if (self->ad_brkmdltype >= 11.0f && self->ad_brkmdltype <= 15.0f)
	{
		// self.ad_brkobj1 = "progs/brk_pot1part1.mdl";
		self.set (&qfields::ad_brkobj1, qstr::progs_brk_pot1part1_mdl);
		// self.ad_brkobj2 = "progs/brk_pot1part2.mdl";
		self.set (&qfields::ad_brkobj2, qstr::progs_brk_pot1part2_mdl);
		// self.ad_brkobj3 = "progs/brk_pot1part3.mdl";
		self.set (&qfields::ad_brkobj3, qstr::progs_brk_pot1part3_mdl);
		// self.ad_brkobj4 = "progs/brk_pot1part4.mdl";
		self.set (&qfields::ad_brkobj4, qstr::progs_brk_pot1part4_mdl);
		// else if (self.ad_brkmdltype >= 21 && self.ad_brkmdltype <= 25) {
	}
	else
	{
		if (self->ad_brkmdltype >= 21.0f && self->ad_brkmdltype <= 25.0f)
		{
			// self.ad_brkobj1 = "progs/brk_pot2part1.mdl";
			self.set (&qfields::ad_brkobj1, qstr::progs_brk_pot2part1_mdl);
			// self.ad_brkobj2 = "progs/brk_pot2part2.mdl";
			self.set (&qfields::ad_brkobj2, qstr::progs_brk_pot2part2_mdl);
			// self.ad_brkobj3 = "progs/brk_pot2part3.mdl";
			self.set (&qfields::ad_brkobj3, qstr::progs_brk_pot2part3_mdl);
			// self.ad_brkobj4 = "progs/brk_pot2part4.mdl";
			self.set (&qfields::ad_brkobj4, qstr::progs_brk_pot2part4_mdl);
		}
		// ad_func_breakable_ceramic_model();
	}
	qc::ad_func_breakable_ceramic_model (self);
	// };
}

// ad/ad_breakable.qc:1763
void ad_misc_breakable_pot1a (Ent self)
{
	const FnFrame frame (fnum::ad_misc_breakable_pot1a);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -1;
	if (self->ad_brkmdltype < 0.0f)
	{
		self.set (&qfields::ad_brkmdltype, -1.0f);
		// else self.ad_brkmdltype = 11;
	}
	else
	{
		self.set (&qfields::ad_brkmdltype, 11.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup (self);
	// };
}

// ad/ad_breakable.qc:1768
void ad_misc_breakable_pot1b (Ent self)
{
	const FnFrame frame (fnum::ad_misc_breakable_pot1b);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -1;
	if (self->ad_brkmdltype < 0.0f)
	{
		self.set (&qfields::ad_brkmdltype, -1.0f);
		// else self.ad_brkmdltype = 12;
	}
	else
	{
		self.set (&qfields::ad_brkmdltype, 12.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup (self);
	// };
}

// ad/ad_breakable.qc:1773
void ad_misc_breakable_pot1c (Ent self)
{
	const FnFrame frame (fnum::ad_misc_breakable_pot1c);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -1;
	if (self->ad_brkmdltype < 0.0f)
	{
		self.set (&qfields::ad_brkmdltype, -1.0f);
		// else self.ad_brkmdltype = 13;
	}
	else
	{
		self.set (&qfields::ad_brkmdltype, 13.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup (self);
	// };
}

// ad/ad_breakable.qc:1778
void ad_misc_breakable_pot1d (Ent self)
{
	const FnFrame frame (fnum::ad_misc_breakable_pot1d);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -1;
	if (self->ad_brkmdltype < 0.0f)
	{
		self.set (&qfields::ad_brkmdltype, -1.0f);
		// else self.ad_brkmdltype = 14;
	}
	else
	{
		self.set (&qfields::ad_brkmdltype, 14.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup (self);
	// };
}

// ad/ad_breakable.qc:1783
void ad_misc_breakable_pot1aflr (Ent self)
{
	const FnFrame frame (fnum::ad_misc_breakable_pot1aflr);
	// self.ad_brkmdltype = 15;
	self.set (&qfields::ad_brkmdltype, 15.0f);
	// ad_misc_breakable_pot_setup();
	qc::ad_misc_breakable_pot_setup (self);
	// };
}

// ad/ad_breakable.qc:1788
void ad_misc_breakable_pot2a (Ent self)
{
	const FnFrame frame (fnum::ad_misc_breakable_pot2a);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -2;
	if (self->ad_brkmdltype < 0.0f)
	{
		self.set (&qfields::ad_brkmdltype, -2.0f);
		// else self.ad_brkmdltype = 21;
	}
	else
	{
		self.set (&qfields::ad_brkmdltype, 21.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup (self);
	// };
}

// ad/ad_breakable.qc:1793
void ad_misc_breakable_pot2b (Ent self)
{
	const FnFrame frame (fnum::ad_misc_breakable_pot2b);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -2;
	if (self->ad_brkmdltype < 0.0f)
	{
		self.set (&qfields::ad_brkmdltype, -2.0f);
		// else self.ad_brkmdltype = 22;
	}
	else
	{
		self.set (&qfields::ad_brkmdltype, 22.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup (self);
	// };
}

// ad/ad_breakable.qc:1798
void ad_misc_breakable_pot2c (Ent self)
{
	const FnFrame frame (fnum::ad_misc_breakable_pot2c);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -2;
	if (self->ad_brkmdltype < 0.0f)
	{
		self.set (&qfields::ad_brkmdltype, -2.0f);
		// else self.ad_brkmdltype = 23;
	}
	else
	{
		self.set (&qfields::ad_brkmdltype, 23.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup (self);
	// };
}

// ad/ad_breakable.qc:1803
void ad_misc_breakable_pot2d (Ent self)
{
	const FnFrame frame (fnum::ad_misc_breakable_pot2d);
	// if (self.ad_brkmdltype < 0) self.ad_brkmdltype = -2;
	if (self->ad_brkmdltype < 0.0f)
	{
		self.set (&qfields::ad_brkmdltype, -2.0f);
		// else self.ad_brkmdltype = 24;
	}
	else
	{
		self.set (&qfields::ad_brkmdltype, 24.0f);
		// ad_misc_breakable_pot_setup();
	}
	qc::ad_misc_breakable_pot_setup (self);
	// };
}

// ad/ad_breakable.qc:1808
void ad_misc_breakable_pot2aflr (Ent self)
{
	const FnFrame frame (fnum::ad_misc_breakable_pot2aflr);
	// self.ad_brkmdltype = 25;
	self.set (&qfields::ad_brkmdltype, 25.0f);
	// ad_misc_breakable_pot_setup();
	qc::ad_misc_breakable_pot_setup (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_breakable_remove ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_remove (game::self ());
	QCPP_DONEG ();
}
void ad_breakable_checkfloor ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_checkfloor (game::self ());
	QCPP_DONEG ();
}
void ad_breakable_particle ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_particle (game::self ());
	QCPP_DONEG ();
}
void ad_breakable_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_touch ();
	QCPP_DONEG ();
}
void ad_funcbreakable_delayexplode ()
{
	float* const qg = qcvm->globals;
	qc::ad_funcbreakable_delayexplode ();
	QCPP_DONEG ();
}
void ad_funcbreakable_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_funcbreakable_use ();
	QCPP_DONEG ();
}
void ad_funcbreakable_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_funcbreakable_touch ();
	QCPP_DONEG ();
}
void ad_funcbreakable_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_funcbreakable_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_funcbreakable_death ()
{
	float* const qg = qcvm->globals;
	qc::ad_funcbreakable_death ();
	QCPP_DONEG ();
}
void ad_breakable_cache ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_cache (game::self ());
	QCPP_DONEG ();
}
void ad_breakable_defaults ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_defaults (game::self ());
	QCPP_DONEG ();
}
void ad_funcbreakable_damageon ()
{
	float* const qg = qcvm->globals;
	qc::ad_funcbreakable_damageon (game::self ());
	QCPP_DONEG ();
}
void ad_breakable_trigger_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_trigger_touch ();
	QCPP_DONEG ();
}
void ad_breakable_trigger_field ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_trigger_field (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_breakable_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_on (game::self ());
	QCPP_DONEG ();
}
void ad_func_breakable ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_breakable (game::self ());
	QCPP_DONEG ();
}
void ad_func_breakable_spawner ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_breakable_spawner (game::self ());
	QCPP_DONEG ();
}
void ad_breakable_wall_state ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_wall_state (game::self ());
	QCPP_DONEG ();
}
void ad_breakable_wall_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_breakable_wall_use (game::self ());
	QCPP_DONEG ();
}
void ad_func_breakable_wall ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_breakable_wall (game::self ());
	QCPP_DONEG ();
}
void ad_trig_monbreak_delay ()
{
	float* const qg = qcvm->globals;
	qc::ad_trig_monbreak_delay ();
	QCPP_DONEG ();
}
void ad_trig_monbreak_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_trig_monbreak_use ();
	QCPP_DONEG ();
}
void ad_trigger_monsterbreak ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_monsterbreak (game::self ());
	QCPP_DONEG ();
}
void ad_func_breakable_ceramic_model ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_breakable_ceramic_model (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_vase1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_vase1 (game::self ());
	QCPP_DONEG ();
}
void ad_func_breakable_vase ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_breakable_vase (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot_setup (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot1a ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot1a (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot1b ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot1b (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot1c ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot1c (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot1d ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot1d (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot1aflr ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot1aflr (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot2a ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot2a (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot2b ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot2b (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot2c ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot2c (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot2d ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot2d (game::self ());
	QCPP_DONEG ();
}
void ad_misc_breakable_pot2aflr ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_breakable_pot2aflr (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
