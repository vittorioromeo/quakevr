// ad_client_camera.cpp -- the game code of QuakeC's ad/ad_client_camera.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_camera.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_SetupIntermissionCamera = 10432;
constexpr int ad_FinishIntermissionCamera = 10433;
constexpr int ad_NextIntermissionCamera = 10434;
constexpr int ad_CycleIntermissionCamera = 10435;
constexpr int ad_StartIntermissionCamera = 10436;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm as_the_corpse_of_the_monstrous {56508}; // "As the corpse of the monstrous entity\nChthon sinks back ..."
constexpr game::StrImm as_the_corpse_of_the_monstrous_2 {56509}; // "As the corpse of the monstrous entity\nChthon sinks back ..."
constexpr game::StrImm despite_the_awful_might_of_the {56515}; // "Despite the awful might of the Elder\nWorld, you have ach..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm info_intermission {56502}; // "info_intermission"
constexpr game::StrImm info_player_deathmatch {56544}; // "info_player_deathmatch"
constexpr game::StrImm info_player_start {56503}; // "info_player_start"
constexpr game::StrImm intermissions_found {67915}; // "........ Intermissions found ("
constexpr game::StrImm intermissions_missing_nl {67916}; // "........ Intermissions missing!\n"
constexpr game::StrImm maps_e1m7_bsp {56507}; // "maps/e1m7.bsp"
constexpr game::StrImm maps_e2m6_bsp {56510}; // "maps/e2m6.bsp"
constexpr game::StrImm maps_e3m6_bsp {56512}; // "maps/e3m6.bsp"
constexpr game::StrImm maps_e4m7_bsp {56514}; // "maps/e4m7.bsp"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm now_you_have_all_four_runes {56525}; // "Now, you have all four Runes. You sense\ntremendous invis..."
constexpr game::StrImm registered {51097}; // "registered"
constexpr game::StrImm the_charred_viscera_of_diabolic_horrors {
    56513}; // "The charred viscera of diabolic horrors\nbubble viscously..."
constexpr game::StrImm the_rune_of_black_magic_throbs {56511}; // "The Rune of Black Magic throbs evilly in\nyour hand and w..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_client_camera.qc:23
void ad_SetupIntermissionCamera ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SetupIntermissionCamera);
	int ad_intercam, ad_prevcam;
	// if (ad_camera_ent) return;
	if (G->ad_camera_ent)
	{
		return;
	}
	// ad_intercam = find (world, classname, "info_intermission");
	ad_intercam = bi::find (G->world, fld::classname, qstr::info_intermission).ofs ();
	// ad_prevcam = world;
	ad_prevcam = G->world.ofs ();
	// if (ad_intercam) {
	if (ad_intercam)
	{
		// while(ad_intercam) {
		for (;;)
		{
			frame.loop ();
			if (!ad_intercam)
				break;
			// if (!ad_prevcam) { ad_camera_ent = ad_intercam; ad_camera_ent.count = 0;}
			if (!ad_prevcam)
			{
				G->ad_camera_ent = Ent (ad_intercam);
				G->ad_camera_ent.set (&qfields::count, 0.0f);
				// else ad_prevcam.owner = ad_intercam;
			}
			else
			{
				Ent (ad_prevcam).set (&qfields::owner, Ent (ad_intercam));
				// ad_prevcam = ad_intercam;
			}
			ad_prevcam = ad_intercam;
			// ad_camera_ent.count = ad_camera_ent.count + 1;
			G->ad_camera_ent.set (&qfields::count, E (G->ad_camera_ent)->count + 1.0f);
			// ad_intercam = find(ad_intercam, classname, "info_intermission");
			ad_intercam = bi::find (Ent (ad_intercam), fld::classname, qstr::info_intermission).ofs ();
		}
		// }
		// ad_prevcam.owner = ad_camera_ent;
		Ent (ad_prevcam).set (&qfields::owner, G->ad_camera_ent);
		// dprint("\b[CAMERA]\b Intermissions found (");
		// dprint(ftos(ad_camera_ent.count)); dprint(")\n");
		game::dprint (qstr::intermissions_found, E (G->ad_camera_ent)->count, qstr::nl);
		// };
		return;
	}
	// dprint("\b[CAMERA]\b Intermissions missing!\n");
	bi::dprint (qstr::intermissions_missing_nl);
	// if (deathmatch) ad_intercam = find (world, classname, "info_player_deathmatch");
	if (G->deathmatch != 0.0f)
	{
		ad_intercam = bi::find (G->world, fld::classname, qstr::info_player_deathmatch).ofs ();
		// else ad_intercam = find (world, classname, "info_player_start");
	}
	else
	{
		ad_intercam = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
		// if (!ad_intercam) ad_intercam = ad_client_ent;
	}
	if (!ad_intercam)
	{
		ad_intercam = G->ad_client_ent.ofs ();
	}
	// ad_camera_ent = spawn();
	G->ad_camera_ent = Ent (bi::spawn ().ofs ());
	// ad_camera_ent.ad_classtype = ad_CT_CAMERA;
	G->ad_camera_ent.set (&qfields::ad_classtype, G->ad_SPEED_ROCSTEERDIS);
	// setsize (ad_camera_ent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->ad_camera_ent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_camera_ent.movetype = ad_MOVETYPE_NONE;
	G->ad_camera_ent.set (&qfields::movetype, 0.0f);
	// ad_camera_ent.solid = ad_SOLID_NOT;
	G->ad_camera_ent.set (&qfields::solid, 0.0f);
	// setorigin(ad_camera_ent, ad_intercam.origin);
	bi::setorigin (G->ad_camera_ent, E (ad_intercam)->origin);
	// setmodel(ad_camera_ent, ad_MODEL_EMPTY);
	bi::setmodel (G->ad_camera_ent, Str (G->ad_MODEL_EMPTY));
	// ad_camera_ent.mangle = ad_intercam.angles;
	G->ad_camera_ent.set (&qfields::mangle, E (ad_intercam)->angles);
	// ad_camera_ent.count = 1;
	G->ad_camera_ent.set (&qfields::count, 1.0f);
	// ad_camera_ent.owner = ad_camera_ent;
	G->ad_camera_ent.set (&qfields::owner, G->ad_camera_ent);
	// };
}

// ad/ad_client_camera.qc:77
void ad_FinishIntermissionCamera ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FinishIntermissionCamera);
	float t0;
	// if (deathmatch) { ad_GotoNextMap (); return; }
	if (G->deathmatch != 0.0f)
	{
		qc::ad_GotoNextMap ();
		return;
	}
	// ad_intermission_exittime = time + 1;
	G->ad_intermission_exittime = G->time + 1.0f;
	// ad_intermission_running = ad_intermission_running + 1;
	G->ad_intermission_running = G->ad_intermission_running + 1.0f;
	// if (ad_intermission_running == ad_INTERMISSION_RUNE) {
	if (G->ad_intermission_running == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (world.model == "maps/e1m7.bsp") {
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e1m7_bsp))
		{
			// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
			qc::WriteByte (G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte (ad_MSG_ALL, 2);
			qc::WriteByte (G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte (ad_MSG_ALL, 3);
			qc::WriteByte (G->VR_ATT_DAGGER_, 3.0f);
			// if (!cvar("registered")) {
			t0 = bi::cvar (qstr::registered);
			if (!QI (t0))
			{
				// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
				qc::WriteByte (G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
				// WriteString (ad_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
				qc::WriteString (G->VR_ATT_DAGGER_, qstr::as_the_corpse_of_the_monstrous);
				// return;
				return;
			}
			// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
			qc::WriteByte (G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (ad_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
			qc::WriteString (G->VR_ATT_DAGGER_, qstr::as_the_corpse_of_the_monstrous_2);
			// return;
			return;
		}
		// else if (world.model == "maps/e2m6.bsp") {
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e2m6_bsp))
		{
			// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
			qc::WriteByte (G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte (ad_MSG_ALL, 2);
			qc::WriteByte (G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte (ad_MSG_ALL, 3);
			qc::WriteByte (G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
			qc::WriteByte (G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (ad_MSG_ALL, "The Rune of Black Magic throbs evilly in\nyour hand and whispers dark thoughts\ninto your brain. You learn the inmost\nlore of the Hel
			qc::WriteString (G->VR_ATT_DAGGER_, qstr::the_rune_of_black_magic_throbs);
			// return;
			return;
		}
		// else if (world.model == "maps/e3m6.bsp") {
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e3m6_bsp))
		{
			// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
			qc::WriteByte (G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte (ad_MSG_ALL, 2);
			qc::WriteByte (G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte (ad_MSG_ALL, 3);
			qc::WriteByte (G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
			qc::WriteByte (G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (ad_MSG_ALL, "The charred viscera of diabolic horrors\nbubble viscously as you seize the Rune\nof Hell Magic. Its heat scorches your\nhand, and its
			qc::WriteString (G->VR_ATT_DAGGER_, qstr::the_charred_viscera_of_diabolic_horrors);
			// return;
			return;
		}
		// else if (world.model == "maps/e4m7.bsp") {
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e4m7_bsp))
		{
			// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
			qc::WriteByte (G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte (ad_MSG_ALL, 2);
			qc::WriteByte (G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte (ad_MSG_ALL, 3);
			qc::WriteByte (G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
			qc::WriteByte (G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (ad_MSG_ALL, "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types of\narcane wisdom. Beyo
			qc::WriteString (G->VR_ATT_DAGGER_, qstr::despite_the_awful_might_of_the);
			// return;
			return;
		}
		// ad_GotoNextMap();
		qc::ad_GotoNextMap ();
		// };
		return;
	}
	// else if (ad_intermission_running == ad_INTERMISSION_ENDGAME) {
	if (G->ad_intermission_running == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (!cvar("registered")) {
		t0 = bi::cvar (qstr::registered);
		if (!QI (t0))
		{
			// WriteByte (ad_MSG_ALL, ad_SVC_SELLSCREEN);
			qc::WriteByte (G->VR_ATT_DAGGER_, G->IID_MULTI_ROCKET_);
			// return;
			return;
		}
		// if ( (serverflags & ad_SVR_RUNE_ALL) == ad_SVR_RUNE_ALL) {
		if (!((float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_) == G->VR_GRAB_AMMO_POUCH_))
		{
			return;
		}
		// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
		qc::WriteByte (G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
		// WriteString (ad_MSG_ALL, "Now, you have all four Runes. You sense\ntremendous invisible forces moving to\nunseal ancient barriers. Shub-Niggurath\nhad hoped to
		qc::WriteString (G->VR_ATT_DAGGER_, qstr::now_you_have_all_four_runes);
		// return;
		return;
	}
	// else ad_GotoNextMap();
	qc::ad_GotoNextMap ();
	// };
}

// ad/ad_client_camera.qc:154
void ad_NextIntermissionCamera ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_NextIntermissionCamera);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// if (ad_camera_ent.count > 1 && ad_intermission_running > 0
	t0 = (E (G->ad_camera_ent)->count > 1.0f) && (G->ad_intermission_running > 0.0f);
	// && ad_intermission_running < ad_INTERMISSION_CAMERA) {
	if (t0 && (G->ad_intermission_running < G->MOVETYPE_BOUNCE_))
	{
		// while(self.goalentity.spawnflags & ad_CAMERA_NOINTERMIS) {
		for (;;)
		{
			frame.loop ();
			if (!((float)((int)E (self->goalentity)->spawnflags & (int)G->TRUE_) != 0.0f))
				break;
			// self.goalentity = self.goalentity.owner;
			self.set (&qfields::goalentity, E (self->goalentity)->owner);
		}
		// }
	}
	// self.view_ofs = '0 0 0';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(self, self.goalentity.origin);
	bi::setorigin (G->self, E (self->goalentity)->origin);
	// self.angles = self.v_angle = self.goalentity.mangle;
	v0 = E (self->goalentity)->mangle;
	self.set (&qfields::v_angle, v0);
	self.set (&qfields::angles, v0);
	// self.fixangle = ad_TRUE;
	self.set (&qfields::fixangle, G->TRUE_);
	// if (self.goalentity.spawnflags & ad_CAMERA_SOLID) {
	if ((float)((int)E (self->goalentity)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.solid = ad_SOLID_TRIGGER;
		self.set (&qfields::solid, G->TRUE_);
		// setsize(self, ad_VEC_HULLE_MIN, ad_VEC_HULLE_MAX);
		bi::setsize (G->self, G->ad_VEC_HULLE_MIN, G->ad_VEC_HULLE_MAX);
		// else {
		// self.solid = ad_SOLID_NOT;
	}
	else
	{
		self.set (&qfields::solid, 0.0f);
		// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// if (self.goalentity.target != "") {
	}
	if (QI (QCPP_SNE (E (self->goalentity)->target, qstr::empty)))
	{
		// ad_trigger_strs(self.goalentity.target, self);
		qc::ad_trigger_strs (Str (QI (E (self->goalentity)->target.bits ())), G->self);
		// self.goalentity.target = "";
		self->goalentity.set (&qfields::target, qstr::empty);
	}
	// if (ad_fog_active && self.goalentity.fog_density > 0) {
	t0 = G->ad_fog_active != 0.0f;
	if (QI (t0))
	{
		t0 = E (self->goalentity)->fog_density > 0.0f;
	}
	if (G->ad_fog_active && t0)
	{
		// ad_fade_fog(self.goalentity.fog_density, self.goalentity.ad_fog_colour, self.goalentity.speed);
		qc::ad_fade_fog (E (self->goalentity)->fog_density, E (self->goalentity)->ad_fog_colour, E (self->goalentity)->speed);
	}
	// if (ad_fog_active && self.goalentity.ad_skyfog_density > 0) {
	t0 = G->ad_fog_active != 0.0f;
	if (QI (t0))
	{
		t0 = E (self->goalentity)->ad_skyfog_density > 0.0f;
	}
	if (G->ad_fog_active && t0)
	{
		// ad_fade_skyfog(self.goalentity.ad_skyfog_density, self.goalentity.speed);
		qc::ad_fade_skyfog (E (self->goalentity)->ad_skyfog_density, E (self->goalentity)->speed);
	}
	// if (self.goalentity.ad_skybox != "") {
	if (QI (QCPP_SNE (E (self->goalentity)->ad_skybox, qstr::empty)))
	{
		// ad_trig_skybox = self.goalentity.ad_skybox;
		G->ad_trig_skybox = E (self->goalentity)->ad_skybox;
		// ad_trigger_skybox_change(self);
		qc::ad_trigger_skybox_change (G->self);
	}
	// };
}

// ad/ad_client_camera.qc:218
void ad_CycleIntermissionCamera ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CycleIntermissionCamera);
	const Ent self = game::self ();
	float t0, t1, t2;
	// if (ad_intermission_running < ad_INTERMISSION_ACTIVE) return;
	if (G->ad_intermission_running < G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.waitmin > time) return;  // delay input from keyboard
	if (self->waitmin > G->time)
	{
		return;
	}
	// if (self.button1 || self.button2 || (self.button0 && ad_camera_ent.count == 1) ) {
	t0 = self->button1;
	t1 = self->button2;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->button0;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = E (G->ad_camera_ent)->count == 1.0f;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// self.button0 = self.button1 = self.button2 = 0;
		self.set (&qfields::button2, 0.0f);
		self.set (&qfields::button1, 0.0f);
		self.set (&qfields::button0, 0.0f);
		// if (ad_intermission_running != ad_INTERMISSION_CAMERA) {
		if (!(G->ad_intermission_running != G->MOVETYPE_BOUNCE_))
		{
			return;
		}
		// self.waitmin = time + 1;
		self.set (&qfields::waitmin, G->time + 1.0f);
		// if (time > ad_intermission_exittime) ad_FinishIntermissionCamera ();
		if (!(G->time > G->ad_intermission_exittime))
		{
			return;
		}
		qc::ad_FinishIntermissionCamera ();
		// };
		return;
	}
	// else if (self.button0) {
	if (self->button0 != 0.0f)
	{
		// self.button0 = self.button1 = self.button2 = 0;
		self.set (&qfields::button2, 0.0f);
		self.set (&qfields::button1, 0.0f);
		self.set (&qfields::button0, 0.0f);
		// self.waitmin = time + 0.5;
		self.set (&qfields::waitmin, G->time + 0.5f);
		// self.goalentity = self.goalentity.owner;
		self.set (&qfields::goalentity, E (self->goalentity)->owner);
		// ad_NextIntermissionCamera();
		qc::ad_NextIntermissionCamera ();
	}
	// };
}

// ad/ad_client_camera.qc:244
void ad_StartIntermissionCamera ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_StartIntermissionCamera);
	float t0;
	// if (ad_camera_ent) {
	if (G->ad_camera_ent)
	{
		// self = ad_client_ent;
		G->self = G->ad_client_ent;
		// self.flags = self.flags + (ad_FL_NOTARGET || ad_FL_GODMODE);
		game::self ().set (&qfields::flags, E (G->self)->flags + 1.0f);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E (G->self)->flags - (float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_);
		game::self ().set (&qfields::flags, t0);
		// self.view_ofs = self.velocity = self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.solid = ad_SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// self.movetype = ad_MOVETYPE_NONE;  // no more movement
		game::self ().set (&qfields::movetype, 0.0f);
		// self.takedamage = ad_DAMAGE_NO;  // no more damage
		game::self ().set (&qfields::takedamage, 0.0f);
		// setmodel(self, ad_MODEL_EMPTY);  // Hide player model
		bi::setmodel (G->self, Str (G->ad_MODEL_EMPTY));
		// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.weaponmodel = ad_string_null;  // No vmodel updates
		game::self ().set (&qfields::weaponmodel, G->ad_string_null);
		// self.frame = self.weaponframe = 0; // reset all frames
		game::self ().set (&qfields::weaponframe, 0.0f);
		game::self ().set (&qfields::frame, 0.0f);
		// self.waitmin = time + 0.5;   // Delay before start
		game::self ().set (&qfields::waitmin, G->time + 0.5f);
		// self.think = ad_SUB_Null;    // Stop player.qc
		game::self ().set (&qfields::think, G->ad_SUB_Null);
		// ad_ResetPowerSystem(self,0,ad_FALSE);
		qc::ad_ResetPowerSystem (G->self, 0.0f, G->cVR_OffHand);
		// self.goalentity = ad_camera_ent;
		game::self ().set (&qfields::goalentity, G->ad_camera_ent);
		// if (ad_camera_ent.count > 1 && ad_intermission_running > 0) {
		if ((E (G->ad_camera_ent)->count > 1.0f) && (G->ad_intermission_running > 0.0f))
		{
			// self.lip = rint(random() * ad_camera_ent.count);
			F (OFS_RETURN) = qbi::random ();
			F (OFS_RETURN) = qbi::rint (F (OFS_RETURN) * E (G->ad_camera_ent)->count);
			game::self ().set (&qfields::lip, F (OFS_RETURN));
			// while (self.lip > 0) {
			for (;;)
			{
				frame.loop ();
				if (!(E (G->self)->lip > 0.0f))
					break;
				// self.goalentity = self.goalentity.owner;// Cycle through list
				game::self ().set (&qfields::goalentity, E (E (G->self)->goalentity)->owner);
				// self.lip = self.lip - 1;    // Keep looping
				game::self ().set (&qfields::lip, E (G->self)->lip - 1.0f);
			}
			// }
		}
		// ad_NextIntermissionCamera();
		qc::ad_NextIntermissionCamera ();
		// if (ad_intermission_running == 0) ad_intermission_running = ad_INTERMISSION_CAMERA;
		if (G->ad_intermission_running == 0.0f)
		{
			G->ad_intermission_running = G->MOVETYPE_BOUNCE_;
			// else ad_intermission_running = ad_INTERMISSION_ACTIVE;
			return;
		}
		G->ad_intermission_running = G->VR_ATT_DAGGER_;
		// };
		return;
	}
	// else ad_FinishIntermissionCamera ();
	qc::ad_FinishIntermissionCamera ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_SetupIntermissionCamera ()
{
	float* const qg = qcvm->globals;
	qc::ad_SetupIntermissionCamera ();
	QCPP_DONEG ();
}
void ad_FinishIntermissionCamera ()
{
	float* const qg = qcvm->globals;
	qc::ad_FinishIntermissionCamera ();
	QCPP_DONEG ();
}
void ad_NextIntermissionCamera ()
{
	float* const qg = qcvm->globals;
	qc::ad_NextIntermissionCamera ();
	QCPP_DONEG ();
}
void ad_CycleIntermissionCamera ()
{
	float* const qg = qcvm->globals;
	qc::ad_CycleIntermissionCamera ();
	QCPP_DONEG ();
}
void ad_StartIntermissionCamera ()
{
	float* const qg = qcvm->globals;
	qc::ad_StartIntermissionCamera ();
	QCPP_DONEG ();
}
} // namespace qct
