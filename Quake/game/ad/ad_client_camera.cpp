// ad_client_camera.cpp -- the game code of QuakeC's ad/ad_client_camera.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_camera.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_SetupIntermissionCamera = 10432;
constexpr int ad_FinishIntermissionCamera = 10433;
constexpr int ad_NextIntermissionCamera = 10434;
constexpr int ad_CycleIntermissionCamera = 10435;
constexpr int ad_StartIntermissionCamera = 10436;
constexpr int ad_SUB_Null = 9730;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_client_camera.qc:23
void ad_SetupIntermissionCamera ()
{
	QCPP_FN (ad_SetupIntermissionCamera);
	if (G->ad_camera_ent)
	{
		return;
	}
	int ad_intercam = bi::find (G->world, fld::classname, QS ("info_intermission")).ofs ();
	int ad_prevcam = G->world.ofs ();
	if (ad_intercam)
	{
		while (frame.turn () && ad_intercam)
		{
			if (!ad_prevcam)
			{
				G->ad_camera_ent = Ent (ad_intercam);
				G->ad_camera_ent.set (&qfields::count, 0.0f);
			}
			else
			{
				Ent (ad_prevcam).set (&qfields::owner, Ent (ad_intercam));
			}
			ad_prevcam = ad_intercam;
			G->ad_camera_ent.set (&qfields::count, E (G->ad_camera_ent)->count + 1.0f);
			ad_intercam = bi::find (Ent (ad_intercam), fld::classname, QS ("info_intermission")).ofs ();
		}
		Ent (ad_prevcam).set (&qfields::owner, G->ad_camera_ent);
		game::dprint (QS ("\333\303\301\315\305\322\301\335 Intermissions found ("), E (G->ad_camera_ent)->count, QS (")\n"));
		return;
	}
	bi::dprint (QS ("\333\303\301\315\305\322\301\335 Intermissions missing!\n"));
	if (G->deathmatch != 0.0f)
	{
		ad_intercam = bi::find (G->world, fld::classname, QS ("info_player_deathmatch")).ofs ();
	}
	else
	{
		ad_intercam = bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ();
	}
	if (!ad_intercam)
	{
		ad_intercam = G->ad_client_ent.ofs ();
	}
	G->ad_camera_ent = Ent (bi::spawn ().ofs ());
	G->ad_camera_ent.set (&qfields::ad_classtype, qk::ad_CT_CAMERA);
	bi::setsize (G->ad_camera_ent, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	G->ad_camera_ent.set (&qfields::movetype, qk::MOVETYPE_NONE);
	G->ad_camera_ent.set (&qfields::solid, qk::SOLID_NOT);
	bi::setorigin (G->ad_camera_ent, E (ad_intercam)->origin);
	bi::setmodel (G->ad_camera_ent, Str (G->ad_MODEL_EMPTY));
	G->ad_camera_ent.set (&qfields::mangle, E (ad_intercam)->angles);
	G->ad_camera_ent.set (&qfields::count, 1.0f);
	G->ad_camera_ent.set (&qfields::owner, G->ad_camera_ent);
}

// ad/ad_client_camera.qc:77
void ad_FinishIntermissionCamera ()
{
	QCPP_FN (ad_FinishIntermissionCamera);
	if (G->deathmatch != 0.0f)
	{
		qc::ad_GotoNextMap ();
		return;
	}
	G->ad_intermission_exittime = G->time + 1.0f;
	G->ad_intermission_running = G->ad_intermission_running + 1.0f;
	if (G->ad_intermission_running == qk::ad_INTERMISSION_RUNE)
	{
		if (QCPP_SEQ (E (G->world)->model, QS ("maps/e1m7.bsp")))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 2.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			if (!QI (bi::cvar (QS ("registered"))))
			{
				qc::WriteByte (to::everyone (), qk::SVC_FINALE);
				// WriteString (ad_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
				qc::WriteString (to::everyone (),
				                 QS ("As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now that you have\nconquered the Dimension of the Doomed,\nrealm of Earth Magic, you are ready to\ncomplete your task in the other three\nhaunted lands of Quake. Or are you? If\nyou don't register Quake, you'll never\nknow what awaits you in the Realm of\nBlack Magic, the Netherworld, and the\nElder World!"));
				return;
			}
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString (ad_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
			qc::WriteString (to::everyone (),
			                 QS ("As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now that you have\nconquered the Dimension of the Doomed,\nrealm of Earth Magic, you are ready to\ncomplete your task. A Rune of magic\npower lies at the end of each haunted\nland of Quake. Go forth, seek the\ntotality of the four Runes!"));
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, QS ("maps/e2m6.bsp")))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 2.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString (ad_MSG_ALL, "The Rune of Black Magic throbs evilly in\nyour hand and whispers dark thoughts\ninto your brain. You learn the inmost\nlore of the Hel
			qc::WriteString (to::everyone (),
			                 QS ("The Rune of Black Magic throbs evilly in\nyour hand and whispers dark thoughts\ninto your brain. You learn the inmost\nlore of the Hell-Mother; Shub-Niggurath!\nYou now know that she is behind all the\nterrible plotting which has led to so\nmuch death and horror. But she is not\ninviolate! Armed with this Rune, you\nrealize that once all four Runes are\ncombined, the gate to Shub-Niggurath's\nPit will open, and you can face the\nWitch-Goddess herself in her frightful\notherworld cathedral."));
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, QS ("maps/e3m6.bsp")))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 2.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString (ad_MSG_ALL, "The charred viscera of diabolic horrors\nbubble viscously as you seize the Rune\nof Hell Magic. Its heat scorches your\nhand, and its
			qc::WriteString (to::everyone (),
			                 QS ("The charred viscera of diabolic horrors\nbubble viscously as you seize the Rune\nof Hell Magic. Its heat scorches your\nhand, and its terrible secrets blight\nyour mind. Gathering the shreds of your\ncourage, you shake the devil's shackles\nfrom your soul, and become ever more\nhard and determined to destroy the\nhideous creatures whose mere existence\nthreatens the souls and psyches of all\nthe population of Earth."));
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, QS ("maps/e4m7.bsp")))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 2.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString (ad_MSG_ALL, "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types of\narcane wisdom. Beyo
			qc::WriteString (to::everyone (),
			                 QS ("Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types of\narcane wisdom. Beyond good and evil,\nbeyond life and death, the Rune\npulsates, heavy with import. Patient and\npotent, the Elder Being Shub-Niggurath\nweaves her dire plans to clear off all\nlife from the Earth, and bring her own\nfoul offspring to our world! For all the\ndwellers in these nightmare dimensions\nare her descendants! Once all Runes of\nmagic power are united, the energy\nbehind them will blast open the Gateway\nto Shub-Niggurath, and you can travel\nthere to foil the Hell-Mother's plots\nin person."));
			return;
		}
		qc::ad_GotoNextMap ();
		return;
	}
	if (G->ad_intermission_running == qk::ad_INTERMISSION_ENDGAME)
	{
		if (!QI (bi::cvar (QS ("registered"))))
		{
			qc::WriteByte (to::everyone (), qk::SVC_SELLSCREEN);
			return;
		}
		if (!((float)((int)G->serverflags & (int)qk::ad_SVR_RUNE_ALL) == qk::ad_SVR_RUNE_ALL))
		{
			return;
		}
		qc::WriteByte (to::everyone (), qk::SVC_FINALE);
		// WriteString (ad_MSG_ALL, "Now, you have all four Runes. You sense\ntremendous invisible forces moving to\nunseal ancient barriers. Shub-Niggurath\nhad hoped to
		qc::WriteString (to::everyone (),
		                 QS ("Now, you have all four Runes. You sense\ntremendous invisible forces moving to\nunseal ancient barriers. Shub-Niggurath\nhad hoped to use the Runes Herself to\nclear off the Earth, but now instead,\nyou will use them to enter her home and\nconfront her as an avatar of avenging\nEarth-life. If you defeat her, you will\nbe remembered forever as the savior of\nthe planet. If she conquers, it will be\nas if you had never been born."));
		return;
	}
	qc::ad_GotoNextMap ();
}

// ad/ad_client_camera.qc:154
void ad_NextIntermissionCamera ()
{
	QCPP_FN (ad_NextIntermissionCamera);
	const Ent self = game::self ();
	if ((E (G->ad_camera_ent)->count > 1.0f) && (G->ad_intermission_running > 0.0f) &&
	    (G->ad_intermission_running < qk::ad_INTERMISSION_CAMERA))
	{
		while (frame.turn () && ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_CAMERA_NOINTERMIS) != 0.0f))
		{
			self.set (&qfields::goalentity, E (self->goalentity)->owner);
		}
	}
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (G->self, E (self->goalentity)->origin);
	glm::vec3 v0 = E (self->goalentity)->mangle;
	self.set (&qfields::v_angle, v0);
	self.set (&qfields::angles, v0);
	self.set (&qfields::fixangle, 1.0f);
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_CAMERA_SOLID) != 0.0f)
	{
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
		bi::setsize (G->self, qk::ad_VEC_HULLE_MIN, qk::ad_VEC_HULLE_MAX);
	}
	else
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
		bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	}
	if (QI (QCPP_SNE (E (self->goalentity)->target, QS (""))))
	{
		qc::ad_trigger_strs (Str (QI (E (self->goalentity)->target.bits ())), G->self);
		self->goalentity.set (&qfields::target, QS (""));
	}
	if (G->ad_fog_active && (G->ad_fog_active != 0.0f) && (E (self->goalentity)->fog_density > 0.0f))
	{
		qc::ad_fade_fog (E (self->goalentity)->fog_density, E (self->goalentity)->ad_fog_colour, E (self->goalentity)->speed);
	}
	if (G->ad_fog_active && (G->ad_fog_active != 0.0f) && (E (self->goalentity)->ad_skyfog_density > 0.0f))
	{
		qc::ad_fade_skyfog (E (self->goalentity)->ad_skyfog_density, E (self->goalentity)->speed);
	}
	if (QI (QCPP_SNE (E (self->goalentity)->ad_skybox, QS (""))))
	{
		G->ad_trig_skybox = E (self->goalentity)->ad_skybox;
		qc::ad_trigger_skybox_change (G->self);
	}
}

// ad/ad_client_camera.qc:218
void ad_CycleIntermissionCamera ()
{
	QCPP_FN (ad_CycleIntermissionCamera);
	const Ent self = game::self ();
	if (G->ad_intermission_running < qk::ad_INTERMISSION_ACTIVE)
	{
		return;
	}
	// delay input from keyboard
	if (self->waitmin > G->time)
	{
		return;
	}
	if (self->button1 || self->button2 || (self->button0 && (E (G->ad_camera_ent)->count == 1.0f)))
	{
		self.set (&qfields::button2, 0.0f);
		self.set (&qfields::button1, 0.0f);
		self.set (&qfields::button0, 0.0f);
		if (!(G->ad_intermission_running != qk::ad_INTERMISSION_CAMERA))
		{
			return;
		}
		self.set (&qfields::waitmin, G->time + 1.0f);
		if (!(G->time > G->ad_intermission_exittime))
		{
			return;
		}
		qc::ad_FinishIntermissionCamera ();
		return;
	}
	if (self->button0 != 0.0f)
	{
		self.set (&qfields::button2, 0.0f);
		self.set (&qfields::button1, 0.0f);
		self.set (&qfields::button0, 0.0f);
		self.set (&qfields::waitmin, G->time + 0.5f);
		self.set (&qfields::goalentity, E (self->goalentity)->owner);
		qc::ad_NextIntermissionCamera ();
	}
}

// ad/ad_client_camera.qc:244
void ad_StartIntermissionCamera ()
{
	QCPP_FN (ad_StartIntermissionCamera);
	if (G->ad_camera_ent)
	{
		G->self = G->ad_client_ent;
		// self.flags = self.flags + (ad_FL_NOTARGET || ad_FL_GODMODE);
		game::self ().set (&qfields::flags, E (G->self)->flags + 1.0f);
		game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		// no more movement
		game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
		// no more damage
		game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
		// Hide player model
		bi::setmodel (G->self, Str (G->ad_MODEL_EMPTY));
		bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// No vmodel updates
		game::self ().set (&qfields::weaponmodel, G->ad_string_null);
		// reset all frames
		game::self ().set (&qfields::weaponframe, 0.0f);
		game::self ().set (&qfields::frame, 0.0f);
		// Delay before start
		game::self ().set (&qfields::waitmin, G->time + 0.5f);
		// Stop player.qc
		game::self ().set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
		qc::ad_ResetPowerSystem (G->self, 0.0f, 0.0f);
		game::self ().set (&qfields::goalentity, G->ad_camera_ent);
		if ((E (G->ad_camera_ent)->count > 1.0f) && (G->ad_intermission_running > 0.0f))
		{
			game::self ().set (&qfields::lip, qbi::rint (qbi::random () * E (G->ad_camera_ent)->count));
			while (frame.turn () && (E (G->self)->lip > 0.0f))
			{
				// Cycle through list
				game::self ().set (&qfields::goalentity, E (E (G->self)->goalentity)->owner);
				// Keep looping
				game::self ().set (&qfields::lip, E (G->self)->lip - 1.0f);
			}
		}
		qc::ad_NextIntermissionCamera ();
		if (G->ad_intermission_running == 0.0f)
		{
			G->ad_intermission_running = qk::ad_INTERMISSION_CAMERA;
			return;
		}
		G->ad_intermission_running = qk::ad_INTERMISSION_ACTIVE;
		return;
	}
	qc::ad_FinishIntermissionCamera ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
