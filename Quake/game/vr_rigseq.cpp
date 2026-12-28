// vr_rigseq.cpp -- the game code of QuakeC's vr_rigseq.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "gview/vr_rigseq.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int VR_RigSeq_Play = 19846;
constexpr int VR_RigSeq_Stop = 19847;
constexpr int VR_RigStudio_Remove = 19848;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
constexpr game::StrImm weapon_inst {53470}; // "weapon_inst"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_rigseq.qc:33
void VR_RigSeq_Play (Ent m, game::Str seq)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RigSeq_Play);
	// m.vr_rigseq = seq;
	m.set (&qfields::vr_rigseq, seq);
	// m.vr_rigseq_t0 = time;
	m.set (&qfields::vr_rigseq_t0, G->time);
	// m.vr_rigseq_len = 0; // (not known yet: the engine says at the frame's end)
	m.set (&qfields::vr_rigseq_len, 0.0f);
	// m.vr_rigseq_frame = -1;
	m.set (&qfields::vr_rigseq_frame, -1.0f);
	// };
}

// vr_rigseq.qc:41
void VR_RigSeq_Stop (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RigSeq_Stop);
	// m.vr_rigseq = "-";
	m.set (&qfields::vr_rigseq, qstr::dash);
	// };
}

// vr_rigseq.qc:49
void VR_RigStudio_Remove (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RigStudio_Remove);
	float t1 = F (86981); // (read before written on a path: the VM's slot)
	float pass, mine, t0;
	int e, o, ternary;
	// if(m == world || (m.flags & FL_CLIENT))
	t0 = m == G->world;
	if (!QI (t0))
	{
		t1 = (float)((int)E (m)->flags & (int)qk::FL_CLIENT);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// for(float pass = 0; pass < 2; pass++)
	pass = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(pass < 2.0f))
			break;
		// entity e = nextent(world);
		e = bi::nextent (G->world).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// entity o = e.owner;
			o = E (e)->owner.ofs ();
			// float mine = pass == 0 ? (o != world && o != m && o.owner == m) : o == m;
			if (pass == 0.0f)
			{
				t1 = o != m.ofs ();
				t0 = (o != G->world.ofs ()) && t1;
				if (QI (t0))
				{
					t1 = E (o)->owner == m;
				}
				ternary = QI (t0 && t1);
			}
			else
			{
				ternary = QI (o == m.ofs ());
			}
			mine = QF (ternary);
			// if(mine && !(e.flags & (FL_CLIENT | FL_MONSTER)))
			t0 = mine != 0.0f;
			if (QI (t0))
			{
				t0 = !(float)((int)E (e)->flags & (int)40.0f);
			}
			if (mine && t0)
			{
				// if(e.classname == "vr_ag_weapon" && e.weaponinst && e.weaponinst.classname == "weapon_inst")
				t1 = E (e)->weaponinst.bits ();
				t0 = QCPP_SEQ (E (e)->classname, qstr::vr_ag_weapon) && t1;
				if (QI (t0))
				{
					t1 = QCPP_SEQ (E (E (e)->weaponinst)->classname, qstr::weapon_inst);
				}
				if (t0 && t1)
				{
					// remove(e.weaponinst);
					bi::remove (E (e)->weaponinst);
					// e.weaponinst = world;
					Ent (e).set (&qfields::weaponinst, G->world);
				}
				// VR_Scene_Remove(e);
				qc::VR_Scene_Remove (Ent (e));
			}
			// e = nextent(e); // (after the removal: nextent skips the freed)
			e = bi::nextent (Ent (e)).ofs ();
		}
		// }
		// }
		pass = pass + 1.0f;
	}
	// if(m.vr_wp_pack)
	if (E (m)->vr_wp_pack)
	{
		// remove(m.vr_wp_pack);
		bi::remove (E (m)->vr_wp_pack);
		// m.vr_wp_pack = world;
		m.set (&qfields::vr_wp_pack, G->world);
	}
	// VR_Scene_Remove(m);
	qc::VR_Scene_Remove (m);
	// };
}

// vr_rigseq.qc:85
void VR_RigSeq_Event (game::Str seq, game::Str ev, float frame)
{
	QCPP_ENTERF (19849);
	// if(self.vr_rigseq_on)
	if (E (G->self)->vr_rigseq_on)
	{
		// self.vr_rigseq_on(seq, ev, frame);
		QCALLD (E (G->self)->vr_rigseq_on, seq, ev, frame);
	}
	// };
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RigSeq_Play ()
{
	float* const qg = qcvm->globals;
	qc::VR_RigSeq_Play (Ent (I (OFS_PARM0)), game::Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_RigSeq_Stop ()
{
	float* const qg = qcvm->globals;
	qc::VR_RigSeq_Stop (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_RigStudio_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_RigStudio_Remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_RigSeq_Event ()
{
	float* const qg = qcvm->globals;
	qc::VR_RigSeq_Event (game::Str (I (OFS_PARM0)), game::Str (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
} // namespace qct
