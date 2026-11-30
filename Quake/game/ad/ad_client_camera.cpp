// ad_client_camera.cpp -- the game code of QuakeC's ad/ad_client_camera.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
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
constexpr int classname = 28;
constexpr int count = 527;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int mangle = 497;
constexpr int goalentity = 88;
constexpr int view_ofs = 62;
constexpr int v_angle = 70;
constexpr int angles = 19;
constexpr int fixangle = 69;
constexpr int target = 90;
constexpr int button2 = 67;
constexpr int button1 = 66;
constexpr int button0 = 65;
constexpr int waitmin = 537;
constexpr int flags = 76;
constexpr int avelocity = 22;
constexpr int velocity = 16;
constexpr int takedamage = 59;
constexpr int weaponmodel = 51;
constexpr int weaponframe = 52;
constexpr int frame = 30;
constexpr int think = 44;
constexpr int lip = 528;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int cvar = 38;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_client_camera.qc:23
void ad_SetupIntermissionCamera ()
{
	QCPP_ENTERF(10432, 1);
	int ad_intercam, ad_prevcam;
	// if (ad_camera_ent) return;
	if (G->ad_camera_ent)
	{
		QCPP_LEAVE(); return;
	}
	// ad_intercam = find (world, classname, "info_intermission");
	ad_intercam = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56502, "info_intermission"));
	// ad_prevcam = world;
	ad_prevcam = G->world;
	// if (ad_intercam) {
	if (ad_intercam)
	{
		// while(ad_intercam) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_intercam) break;
			// if (!ad_prevcam) { ad_camera_ent = ad_intercam; ad_camera_ent.count = 0;}
			if (!ad_prevcam)
			{
				G->ad_camera_ent = ad_intercam;
				QSETF(G->ad_camera_ent, fld::count, 491433, 0.0f);
				// else ad_prevcam.owner = ad_intercam;
			}
			else
			{
				QSETI(ad_prevcam, fld::owner, 491436, ad_intercam);
				// ad_prevcam = ad_intercam;
			}
			ad_prevcam = ad_intercam;
			// ad_camera_ent.count = ad_camera_ent.count + 1;
			QSETF(G->ad_camera_ent, fld::count, 491441, E(G->ad_camera_ent)->count + 1.0f);
			// ad_intercam = find(ad_intercam, classname, "info_intermission");
			ad_intercam = QBUILTINI(qb::find, ad_intercam, fld::classname, QSTR(56502, "info_intermission"));
		}
		// }
		// ad_prevcam.owner = ad_camera_ent;
		QSETI(ad_prevcam, fld::owner, 491449, G->ad_camera_ent);
		// dprint("\b[CAMERA]\b Intermissions found (");
		QBUILTIN(qb::dprint, QSTR(67915, "........ Intermissions found ("));
		// dprint(ftos(ad_camera_ent.count)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->ad_camera_ent)->count));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// };
		QCPP_LEAVE(); return;
	}
	// dprint("\b[CAMERA]\b Intermissions missing!\n");
	QBUILTIN(qb::dprint, QSTR(67916, "........ Intermissions missing!\n"));
	// if (deathmatch) ad_intercam = find (world, classname, "info_player_deathmatch");
	if (G->deathmatch != 0.0f)
	{
		ad_intercam = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56544, "info_player_deathmatch"));
		// else ad_intercam = find (world, classname, "info_player_start");
	}
	else
	{
		ad_intercam = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
		// if (!ad_intercam) ad_intercam = ad_client_ent;
	}
	if (!ad_intercam)
	{
		ad_intercam = G->ad_client_ent;
	}
	// ad_camera_ent = spawn();
	G->ad_camera_ent = QBUILTINI(qb::spawn);
	// ad_camera_ent.ad_classtype = ad_CT_CAMERA;
	QSETF(G->ad_camera_ent, fld::ad_classtype, 491479, G->ad_SPEED_ROCSTEERDIS);
	// setsize (ad_camera_ent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_camera_ent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_camera_ent.movetype = ad_MOVETYPE_NONE;
	QSETF(G->ad_camera_ent, fld::movetype, 491485, 0.0f);
	// ad_camera_ent.solid = ad_SOLID_NOT;
	QSETF(G->ad_camera_ent, fld::solid, 491487, 0.0f);
	// setorigin(ad_camera_ent, ad_intercam.origin);
	QBUILTIN(qb::setorigin, G->ad_camera_ent, E(ad_intercam)->origin);
	// setmodel(ad_camera_ent, ad_MODEL_EMPTY);
	QBUILTIN(qb::setmodel, G->ad_camera_ent, G->ad_MODEL_EMPTY);
	// ad_camera_ent.mangle = ad_intercam.angles;
	QSETV3(G->ad_camera_ent, fld::mangle, 491496, E(ad_intercam)->angles);
	// ad_camera_ent.count = 1;
	QSETF(G->ad_camera_ent, fld::count, 491498, 1.0f);
	// ad_camera_ent.owner = ad_camera_ent;
	QSETI(G->ad_camera_ent, fld::owner, 491500, G->ad_camera_ent);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_camera.qc:77
void ad_FinishIntermissionCamera ()
{
	QCPP_ENTERF(10433, 2);
	float t0;
	// if (deathmatch) { ad_GotoNextMap (); return; }
	if (G->deathmatch != 0.0f)
	{
		qc::ad_GotoNextMap();
		QCPP_LEAVE(); return;
	}
	// ad_intermission_exittime = time + 1;
	G->ad_intermission_exittime = G->time + 1.0f;
	// ad_intermission_running = ad_intermission_running + 1;
	G->ad_intermission_running = G->ad_intermission_running + 1.0f;
	// if (ad_intermission_running == ad_INTERMISSION_RUNE) {
	if (G->ad_intermission_running == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (world.model == "maps/e1m7.bsp") {
		if (QCPP_SEQ(E(G->world)->model, QSTR(56507, "maps/e1m7.bsp")))
		{
			// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte (ad_MSG_ALL, 2);
			qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte (ad_MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// if (!cvar("registered")) {
			t0 = QBUILTINF(qb::cvar, QSTR(51097, "registered"));
			if (!QI(t0))
			{
				// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
				qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
				// WriteString (ad_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
				qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56508, "As the corpse of the monstrous entity\nChthon sinks back into..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (ad_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56509, "As the corpse of the monstrous entity\nChthon sinks back into..."));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if (world.model == "maps/e2m6.bsp") {
		if (QCPP_SEQ(E(G->world)->model, QSTR(56510, "maps/e2m6.bsp")))
		{
			// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte (ad_MSG_ALL, 2);
			qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte (ad_MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (ad_MSG_ALL, "The Rune of Black Magic throbs evilly in\nyour hand and whispers dark thoughts\ninto your brain. You learn the inmost\nlore of the Hel
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56511, "The Rune of Black Magic throbs evilly in\nyour hand and whisp..."));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if (world.model == "maps/e3m6.bsp") {
		if (QCPP_SEQ(E(G->world)->model, QSTR(56512, "maps/e3m6.bsp")))
		{
			// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte (ad_MSG_ALL, 2);
			qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte (ad_MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (ad_MSG_ALL, "The charred viscera of diabolic horrors\nbubble viscously as you seize the Rune\nof Hell Magic. Its heat scorches your\nhand, and its 
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56513, "The charred viscera of diabolic horrors\nbubble viscously as ..."));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if (world.model == "maps/e4m7.bsp") {
		if (QCPP_SEQ(E(G->world)->model, QSTR(56514, "maps/e4m7.bsp")))
		{
			// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
			// WriteByte (ad_MSG_ALL, 2);
			qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
			// WriteByte (ad_MSG_ALL, 3);
			qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
			// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (ad_MSG_ALL, "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types of\narcane wisdom. Beyo
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56515, "Despite the awful might of the Elder\nWorld, you have achieve..."));
			// return;
			QCPP_LEAVE(); return;
		}
		// ad_GotoNextMap();
		qc::ad_GotoNextMap();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_intermission_running == ad_INTERMISSION_ENDGAME) {
	if (G->ad_intermission_running == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (!cvar("registered")) {
		t0 = QBUILTINF(qb::cvar, QSTR(51097, "registered"));
		if (!QI(t0))
		{
			// WriteByte (ad_MSG_ALL, ad_SVC_SELLSCREEN);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_MULTI_ROCKET_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if ( (serverflags & ad_SVR_RUNE_ALL) == ad_SVR_RUNE_ALL) {
		if (!((float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_) == G->VR_GRAB_AMMO_POUCH_)) goto s491622;
		// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
		// WriteString (ad_MSG_ALL, "Now, you have all four Runes. You sense\ntremendous invisible forces moving to\nunseal ancient barriers. Shub-Niggurath\nhad hoped to 
		qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56525, "Now, you have all four Runes. You sense\ntremendous invisible..."));
		// return;
		QCPP_LEAVE(); return;
	}
	// else ad_GotoNextMap();
	qc::ad_GotoNextMap();
	// };
s491622:
	QCPP_LEAVE(); return;
}

// ad/ad_client_camera.qc:154
void ad_NextIntermissionCamera ()
{
	QCPP_ENTERF(10434, 7);
	float t0;
	glm::vec3 v0;
	// if (ad_camera_ent.count > 1 && ad_intermission_running > 0
	t0 = (E(G->ad_camera_ent)->count > 1.0f) && (G->ad_intermission_running > 0.0f);
	// && ad_intermission_running < ad_INTERMISSION_CAMERA) {
	if (t0 && (G->ad_intermission_running < G->MOVETYPE_BOUNCE_))
	{
		// while(self.goalentity.spawnflags & ad_CAMERA_NOINTERMIS) {
		for (;;)
		{
			QCPP_LOOP(5);
			if (!((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->TRUE_) != 0.0f)) break;
			// self.goalentity = self.goalentity.owner;
			QSETI(G->self, fld::goalentity, 491637, E(E(G->self)->goalentity)->owner);
		}
		// }
	}
	// self.view_ofs = '0 0 0';
	QSETV3(G->self, fld::view_ofs, 491640, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(self, self.goalentity.origin);
	QBUILTIN(qb::setorigin, G->self, E(E(G->self)->goalentity)->origin);
	// self.angles = self.v_angle = self.goalentity.mangle;
	v0 = E(E(G->self)->goalentity)->mangle;
	QSETV3(G->self, fld::v_angle, 491648, v0);
	QSETV3(G->self, fld::angles, 491650, v0);
	// self.fixangle = ad_TRUE;
	QSETF(G->self, fld::fixangle, 491652, G->TRUE_);
	// if (self.goalentity.spawnflags & ad_CAMERA_SOLID) {
	if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.solid = ad_SOLID_TRIGGER;
		QSETF(G->self, fld::solid, 491659, G->TRUE_);
		// setsize(self, ad_VEC_HULLE_MIN, ad_VEC_HULLE_MAX);
		QBUILTIN(qb::setsize, G->self, G->ad_VEC_HULLE_MIN, G->ad_VEC_HULLE_MAX);
		// else {
		// self.solid = ad_SOLID_NOT;
	}
	else
	{
		QSETF(G->self, fld::solid, 491666, 0.0f);
		// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// if (self.goalentity.target != "") {
	}
	if (QI(QCPP_SNE(E(E(G->self)->goalentity)->target, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.goalentity.target, self);
		qc::ad_trigger_strs(QI(QF(E(E(G->self)->goalentity)->target)), G->self);
		// self.goalentity.target = "";
		QSETI(E(G->self)->goalentity, fld::target, 491681, QSTR(53425, ""));
	}
	// if (ad_fog_active && self.goalentity.fog_density > 0) {
	t0 = G->ad_fog_active != 0.0f;
	if (QI(t0))
	{
		t0 = E(E(G->self)->goalentity)->fog_density > 0.0f;
	}
	if (G->ad_fog_active && t0)
	{
		// ad_fade_fog(self.goalentity.fog_density, self.goalentity.ad_fog_colour, self.goalentity.speed);
		qc::ad_fade_fog(E(E(G->self)->goalentity)->fog_density, E(E(G->self)->goalentity)->ad_fog_colour, E(E(G->self)->goalentity)->speed);
	}
	// if (ad_fog_active && self.goalentity.ad_skyfog_density > 0) {
	t0 = G->ad_fog_active != 0.0f;
	if (QI(t0))
	{
		t0 = E(E(G->self)->goalentity)->ad_skyfog_density > 0.0f;
	}
	if (G->ad_fog_active && t0)
	{
		// ad_fade_skyfog(self.goalentity.ad_skyfog_density, self.goalentity.speed);
		qc::ad_fade_skyfog(E(E(G->self)->goalentity)->ad_skyfog_density, E(E(G->self)->goalentity)->speed);
	}
	// if (self.goalentity.ad_skybox != "") {
	if (QI(QCPP_SNE(E(E(G->self)->goalentity)->ad_skybox, QSTR(53425, ""))))
	{
		// ad_trig_skybox = self.goalentity.ad_skybox;
		G->ad_trig_skybox = E(E(G->self)->goalentity)->ad_skybox;
		// ad_trigger_skybox_change(self);
		qc::ad_trigger_skybox_change(G->self);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_camera.qc:218
void ad_CycleIntermissionCamera ()
{
	QCPP_ENTERF(10435, 2);
	float t0, t1, t2;
	// if (ad_intermission_running < ad_INTERMISSION_ACTIVE) return;
	if (G->ad_intermission_running < G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.waitmin > time) return;  // delay input from keyboard
	if (E(G->self)->waitmin > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.button1 || self.button2 || (self.button0 && ad_camera_ent.count == 1) ) {
	t0 = E(G->self)->button1;
	t1 = E(G->self)->button2;
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->button0;
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = E(G->ad_camera_ent)->count == 1.0f;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// self.button0 = self.button1 = self.button2 = 0;
		QSETF(G->self, fld::button2, 491738, 0.0f);
		QSETF(G->self, fld::button1, 491740, 0.0f);
		QSETF(G->self, fld::button0, 491742, 0.0f);
		// if (ad_intermission_running != ad_INTERMISSION_CAMERA) {
		if (!(G->ad_intermission_running != G->MOVETYPE_BOUNCE_)) goto s491770;
		// self.waitmin = time + 1;
		QSETF(G->self, fld::waitmin, 491747, G->time + 1.0f);
		// if (time > ad_intermission_exittime) ad_FinishIntermissionCamera ();
		if (!(G->time > G->ad_intermission_exittime)) goto s491770;
		qc::ad_FinishIntermissionCamera();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.button0) {
	if (E(G->self)->button0 != 0.0f)
	{
		// self.button0 = self.button1 = self.button2 = 0;
		QSETF(G->self, fld::button2, 491756, 0.0f);
		QSETF(G->self, fld::button1, 491758, 0.0f);
		QSETF(G->self, fld::button0, 491760, 0.0f);
		// self.waitmin = time + 0.5;
		QSETF(G->self, fld::waitmin, 491763, G->time + 0.5f);
		// self.goalentity = self.goalentity.owner;
		QSETI(G->self, fld::goalentity, 491767, E(E(G->self)->goalentity)->owner);
		// ad_NextIntermissionCamera();
		qc::ad_NextIntermissionCamera();
	}
	// };
s491770:
	QCPP_LEAVE(); return;
}

// ad/ad_client_camera.qc:244
void ad_StartIntermissionCamera ()
{
	QCPP_ENTERF(10436, 1);
	float t0;
	// if (ad_camera_ent) {
	if (G->ad_camera_ent)
	{
		// self = ad_client_ent;
		G->self = G->ad_client_ent;
		// self.flags = self.flags + (ad_FL_NOTARGET || ad_FL_GODMODE);
		QSETF(G->self, fld::flags, 491775, E(G->self)->flags + 1.0f);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 491781, t0);
		// self.view_ofs = self.velocity = self.avelocity = '0 0 0';
		QSETV3(G->self, fld::avelocity, 491783, glm::vec3(0.0f, 0.0f, 0.0f));
		QSETV3(G->self, fld::velocity, 491785, glm::vec3(0.0f, 0.0f, 0.0f));
		QSETV3(G->self, fld::view_ofs, 491787, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.solid = ad_SOLID_NOT;
		QSETF(G->self, fld::solid, 491789, 0.0f);
		// self.movetype = ad_MOVETYPE_NONE;  // no more movement
		QSETF(G->self, fld::movetype, 491791, 0.0f);
		// self.takedamage = ad_DAMAGE_NO;  // no more damage
		QSETF(G->self, fld::takedamage, 491793, 0.0f);
		// setmodel(self, ad_MODEL_EMPTY);  // Hide player model
		QBUILTIN(qb::setmodel, G->self, G->ad_MODEL_EMPTY);
		// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.weaponmodel = ad_string_null;  // No vmodel updates
		QSETI(G->self, fld::weaponmodel, 491802, G->ad_string_null);
		// self.frame = self.weaponframe = 0; // reset all frames
		QSETF(G->self, fld::weaponframe, 491804, 0.0f);
		QSETF(G->self, fld::frame, 491806, 0.0f);
		// self.waitmin = time + 0.5;   // Delay before start
		QSETF(G->self, fld::waitmin, 491809, G->time + 0.5f);
		// self.think = ad_SUB_Null;    // Stop player.qc
		QSETI(G->self, fld::think, 491811, G->ad_SUB_Null);
		// ad_ResetPowerSystem(self,0,ad_FALSE);
		qc::ad_ResetPowerSystem(G->self, 0.0f, G->cVR_OffHand);
		// self.goalentity = ad_camera_ent;
		QSETI(G->self, fld::goalentity, 491817, G->ad_camera_ent);
		// if (ad_camera_ent.count > 1 && ad_intermission_running > 0) {
		if ((E(G->ad_camera_ent)->count > 1.0f) && (G->ad_intermission_running > 0.0f))
		{
			// self.lip = rint(random() * ad_camera_ent.count);
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * E(G->ad_camera_ent)->count);
			QSETF(G->self, fld::lip, 491828, F(OFS_RETURN));
			// while (self.lip > 0) {
			for (;;)
			{
				QCPP_LOOP(3);
				if (!(E(G->self)->lip > 0.0f)) break;
				// self.goalentity = self.goalentity.owner;// Cycle through list
				QSETI(G->self, fld::goalentity, 491835, E(E(G->self)->goalentity)->owner);
				// self.lip = self.lip - 1;    // Keep looping
				QSETF(G->self, fld::lip, 491839, E(G->self)->lip - 1.0f);
			}
			// }
		}
		// ad_NextIntermissionCamera();
		qc::ad_NextIntermissionCamera();
		// if (ad_intermission_running == 0) ad_intermission_running = ad_INTERMISSION_CAMERA;
		if (G->ad_intermission_running == 0.0f)
		{
			G->ad_intermission_running = G->MOVETYPE_BOUNCE_;
			// else ad_intermission_running = ad_INTERMISSION_ACTIVE;
			goto s491850;
		}
		G->ad_intermission_running = G->VR_ATT_DAGGER_;
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_FinishIntermissionCamera ();
	qc::ad_FinishIntermissionCamera();
	// };
s491850:
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_SetupIntermissionCamera ()
{
	float *const qg = qcvm->globals;
	qc::ad_SetupIntermissionCamera ();
	QCPP_DONEG();
}
void ad_FinishIntermissionCamera ()
{
	float *const qg = qcvm->globals;
	qc::ad_FinishIntermissionCamera ();
	QCPP_DONEG();
}
void ad_NextIntermissionCamera ()
{
	float *const qg = qcvm->globals;
	qc::ad_NextIntermissionCamera ();
	QCPP_DONEG();
}
void ad_CycleIntermissionCamera ()
{
	float *const qg = qcvm->globals;
	qc::ad_CycleIntermissionCamera ();
	QCPP_DONEG();
}
void ad_StartIntermissionCamera ()
{
	float *const qg = qcvm->globals;
	qc::ad_StartIntermissionCamera ();
	QCPP_DONEG();
}
} // namespace qct
