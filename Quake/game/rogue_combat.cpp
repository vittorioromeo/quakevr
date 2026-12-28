// rogue_combat.cpp -- the game code of QuakeC's rogue_combat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/combat.h"
#include "gview/rogue_combat.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int T_EELZap = 7127;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_eel {53522}; // "monster_eel"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_combat.qc:7
void T_EELZap (game::Ent inflictor, game::Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_EELZap);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float points, t0;
	int head;
	glm::vec3 org;
	// head = findradius(inflictor.origin, damage+40);
	RadiusList victims (E (inflictor)->origin, damage + 40.0f); // (listed first: a victim's own blast links .chain anew)
	head = victims.next ();
	// while (head)
	for (;;)
	{
		frame.loop ();
		if (!head)
			break;
		// if(head.takedamage)
		if (E (head)->takedamage != 0.0f)
		{
			// org = head.origin + (head.mins + head.maxs)*0.5;
			org = E (head)->origin + ((E (head)->mins + E (head)->maxs) * 0.5f);
			// points = 0.5*vlen(inflictor.origin - org);
			points = 0.5f * qbi::vlen (E (inflictor)->origin - org);
			// if(points < 0)
			if (points < 0.0f)
			{
				// points = 0;
				points = 0.0f;
			}
			// points = damage - points;
			points = damage - points;
			// if(head == attacker)
			if (head == attacker.ofs ())
			{
				// points = points * 0.5;
				points = points * 0.5f;
			}
			// if(points > 0)
			if (points > 0.0f)
			{
				// if(CanDamage(head, inflictor))
				t0 = qc::CanDamage (game::self (), game::Ent (head), inflictor) != 0.0f;
				if (QI (t0))
				{
					// if(head.classname != "monster_eel" &&
					t0 = QCPP_SNE (E (head)->classname, qstr::monster_eel);
					if (QI (t0))
					{
						// (head.flags & FL_INWATER))
						t1 = (float)((int)E (head)->flags & (int)qk::FL_INWATER);
					}
					if (t0 && t1)
					{
						// T_Damage(head, inflictor, attacker, points);
						qc::T_Damage (game::Ent (head), inflictor, attacker, points);
					}
					// head = head.chain;
				}
			}
		}
		head = victims.next ();
	}
	// }
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void T_EELZap ()
{
	float* const qg = qcvm->globals;
	qc::T_EELZap (game::Ent (I (OFS_PARM0)), game::Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
} // namespace qct
