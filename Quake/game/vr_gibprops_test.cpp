// vr_gibprops_test.cpp -- the game code of QuakeC's vr_gibprops_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "gview/vr_gibprops_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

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
constexpr int find = 17;
constexpr int nextent = 41;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int cvar_set = 49;
constexpr int physicsdamp = 191;
constexpr int heldbox = 146;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_GPT_Nearest = 19783;
constexpr int VR_GPT_Count = 19784;
constexpr int VR_GibProps_TestFrame = 19785;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_gibprops_test.qc:23
int VR_GPT_Nearest (float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GPT_Nearest, 4);
	float ok, t0, t1, t2;
	int p, best, e, ternary, ternary_77505;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity best = world;
	best = G->world.ofs ();
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_gib || !e.modelindex || e == p)
		t0 = E(e)->vr_gib;
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			t1 = !E(e)->modelindex;
		}
		t0 = t0 || t1;
		if (t0 || (e == p))
		{
			// continue;
			// float ok = xLive ? ((e.flags & FL_MONSTER) && e.health > 0 && e.takedamage) :
		}
		else
		{
			if (xLive != 0.0f)
			{
				t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
				t1 = t0 != 0.0f;
				if (QI(t1))
				{
					t1 = E(e)->health > 0.0f;
				}
				t0 = t0 && t1;
				ternary = QI(t0 && E(e)->takedamage);
				// (e.vr_corpse || ((e.flags & FL_MONSTER) && e.health <= 0 && e.takedamage));
			}
			else
			{
				t0 = E(e)->vr_corpse;
				t1 = t0 != 0.0f;
				if (!QI(t1))
				{
					t1 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
					t2 = t1 != 0.0f;
					if (QI(t2))
					{
						t2 = E(e)->health <= 0.0f;
					}
					t1 = t1 && t2;
					t1 = t1 && E(e)->takedamage;
				}
				ternary = QI(t0 || t1);
			}
			ok = QF(ternary);
			// if(ok) // (the newest: the one the spawner just made, not a map's own nearer)
			if (ok != 0.0f)
			{
				// best = e;
				best = e;
			}
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// bprint(sprintf("gibprops: no %s monster\n", xLive ? "live" : "dead"));
		if (xLive != 0.0f)
		{
			ternary_77505 = QSTR(57501, "live");
		}
		else
		{
			ternary_77505 = QSTR(54776, "dead");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71072, "gibprops: no %s monster\n"), ternary_77505));
	}
	// return best;
	return best;
}

// vr_gibprops_test.qc:48
void VR_GPT_Count (int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GPT_Count, 9);
	float t1 = F(77509); // (read before written on a path: the VM's slot)
	float t2 = F(86966); // (read before written on a path: the VM's slot)
	float gibs, destroy, grab, adLeft, heads, t0;
	int e, h, ternary;
	// float gibs = 0, destroy = 0, grab = 0, adLeft = 0, heads = 0;
	gibs = 0.0f;
	destroy = 0.0f;
	grab = 0.0f;
	adLeft = 0.0f;
	heads = 0.0f;
	// vr_gpt_head = world;
	G->vr_gpt_head = G->world;
	// vr_gpt_time = time;
	G->vr_gpt_time = G->time;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_gib && e.vr_gib_made == time && !e.vr_sgib)
		t0 = E(e)->vr_gib;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->vr_gib_made == G->time;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !E(e)->vr_sgib;
		}
		if (t0 && t1)
		{
			// if(e.gorging)
			if (E(e)->gorging != 0.0f)
			{
				// heads++;
				heads = heads + 1.0f;
				// if(vr_gpt_head == world || vlen(e.origin - vr_gpt_at) < vlen(vr_gpt_head.origin - vr_gpt_at))
				t0 = G->vr_gpt_head == G->world;
				if (!QI(t0))
				{
					t1 = qbi::vlen(E(e)->origin - G->vr_gpt_at);
					t1 = t1 < qbi::vlen(E(G->vr_gpt_head)->origin - G->vr_gpt_at);
				}
				if (t0 || t1)
				{
					// vr_gpt_head = e;
					G->vr_gpt_head = Ent (e);
				}
				// continue;
				// if(e.vr_limb_bone) // (its own limbs: vr_limbs.qc, counted apart)
			}
			else if (E(e)->vr_limb_bone != 0.0f)
			{
				// continue;
				// gibs++;
			}
			else
			{
				gibs = gibs + 1.0f;
				// grab += (e.flags & FL_FORCEGRABBABLE) != 0;
				grab = grab + ((float)((int)E(e)->flags & (int)G->FL_FORCEGRABBABLE_) != 0.0f);
				// destroy += e.th_die == VR_Gib_Die;
				destroy = destroy + (E(e)->th_die == G->VR_Gib_Die);
				// if(cvar_hget(cvarh_developer) >= 2)
				t0 = qbi::cvar_hget(G->cvarh_developer) >= 2.0f;
				if (QI(t0))
				{
					// bprint(sprintf("gibprops:   gib %s %s flags %g solid %g\n", e.classname, e.model, e.flags, e.solid));
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71073, "gibprops:   gib %s %s flags %g solid %g\n"), E(e)->classname.bits (), E(e)->model.bits (), E(e)->flags, E(e)->solid));
				}
				// else if(e.classname == "item_gib" && !e.vr_gib && e.model != "" && e.ad_pain_finished > time + 9)
			}
		}
		else
		{
			t0 = QCPP_SEQ(E(e)->classname, QSTR(67576, "item_gib"));
			if (QI(t0))
			{
				t1 = !E(e)->vr_gib;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = QCPP_SNE(E(e)->model, QSTR(53425, ""));
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t2 = G->time + 9.0f;
				t1 = E(e)->ad_pain_finished > t2;
			}
			if (t0 && t1)
			{
				// adLeft++; // (AD's own, just thrown: not ours)
				adLeft = adLeft + 1.0f;
			}
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// entity h = vr_gpt_head;
	h = G->vr_gpt_head.ofs ();
	// bprint(sprintf("gibprops: %s %s\n", vr_gpt_class, xHow));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71074, "gibprops: %s %s\n"), G->vr_gpt_class, xHow));
	// bprint(sprintf("gibprops: heads %g head %s grabbable %g destroyable %g;\n", heads, h != world ? h.model : "-",
	if (h != G->world.ofs ())
	{
		ternary = E(h)->model.id ();
	}
	else
	{
		ternary = QSTR(58150, "-");
		// h != world && (h.flags & FL_FORCEGRABBABLE) != 0, h != world && h.th_die == VR_Gib_Die));
	}
	t0 = h != G->world.ofs () && (float)((int)E(h)->flags & (int)G->FL_FORCEGRABBABLE_) != 0.0f;
	t1 = h != G->world.ofs ();
	if (QI(t1))
	{
		t2 = E(h)->th_die == G->VR_Gib_Die;
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71075, "gibprops: heads %g head %s grabbable %g destroyable %g;\n"), heads, ternary, t0, float(t1 && t2)));
	// bprint(sprintf("gibprops: gibs %g grabbable %g destroyable %g; AD's left %g\n", gibs, grab, destroy, adLeft));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71076, "gibprops: gibs %g grabbable %g destroyable %g; AD's left %g\n"), gibs, grab, destroy, adLeft));
	// };
}

// vr_gibprops_test.qc:90
void VR_GibProps_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GibProps_TestFrame, 2);
	float t2 = F(77530); // (read before written on a path: the VM's slot)
	float request, dmg, ternary, n, g_, d, ad, box3d, held, armed, made, t0, t1;
	int t3 = I(86967); // (read before written on a path: the VM's slot)
	int p, os, m, h, e8, os2, oo2, ternary_77515, e;
	glm::vec3 v4;
	// float request = cvar_hget(cvarh_vr_gibprops_test);
	request = qbi::cvar_hget(G->cvarh_vr_gibprops_test);
	// if(!request)
	if (!QI(request))
	{
		// return;
		return;
	}
	// cvar_set("vr_gibprops_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(52347, "vr_gibprops_test"), QSTR(53525, "0"));
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity os = self;
	os = G->self.ofs ();
	// entity m, h = vr_gpt_head;
	h = G->vr_gpt_head.ofs ();
	// if(request <= 3)
	if (request <= 3.0f)
	{
		// vr_gpt_head = world; // (an old one's, burst and gone: its entity another's now)
		G->vr_gpt_head = G->world;
	}
	// if(request == 1 || request == 2)
	t1 = request == 2.0f;
	if ((request == 1.0f) || t1)
	{
		// m = VR_GPT_Nearest(TRUE);
		m = qc::VR_GPT_Nearest(G->TRUE_);
		// if(m != world)
		if (!(m != G->world.ofs ())) goto s643726;
		// vr_gpt_class = m.classname;
		G->vr_gpt_class = E(m)->classname;
		// vr_gpt_at = m.origin;
		G->vr_gpt_at = E(m)->origin;
		// float dmg = m.health;
		dmg = E(m)->health;
		// if(request == 1)
		if (request == 1.0f)
		{
			// dmg = m.ad_classtype ? m.health - min(m.ad_gibhealth, -40) + 40 : m.health + 100;
			if (E(m)->ad_classtype != 0.0f)
			{
				t0 = E(m)->health;
				t0 = t0 - qbi::min_(E(m)->ad_gibhealth, -40.0f);
				ternary = t0 + 40.0f;
			}
			else
			{
				ternary = E(m)->health + 100.0f;
			}
			dmg = ternary;
		}
		// self = p;
		G->self = Ent (p);
		// T_Damage(m, p, p, dmg);
		qc::T_Damage(m, p, p, dmg);
		// self = os;
		G->self = Ent (os);
		// if(request == 1)
		if (request == 1.0f)
		{
			// VR_GPT_Count("gibbed alive");
			qc::VR_GPT_Count(QSTR(71077, "gibbed alive"));
			// else
			goto s643726;
		}
		// m.modelindex != 0));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71078, "gibprops: %s killed whole: health %g corpse %g drawn %g\n"), G->vr_gpt_class, E(m)->health, E(m)->vr_corpse, float(E(m)->modelindex != 0.0f)));
		// };
		return;
	}
	// else if(request == 3)
	if (request == 3.0f)
	{
		// m = VR_GPT_Nearest(FALSE);
		m = qc::VR_GPT_Nearest(G->cVR_OffHand);
		// if(m != world)
		if (!(m != G->world.ofs ())) goto s643726;
		// vr_gpt_class = m.classname;
		G->vr_gpt_class = E(m)->classname;
		// vr_gpt_at = m.origin;
		G->vr_gpt_at = E(m)->origin;
		// self = p;
		G->self = Ent (p);
		// T_Damage(m, p, p, 1000);
		qc::T_Damage(m, p, p, 1000.0f);
		// self = os;
		G->self = Ent (os);
		// VR_GPT_Count(sprintf("corpse gibbed (corpse %g)", m.vr_corpse));
		qc::VR_GPT_Count(QI(QBUILTINF(qb::sprintf, QSTR(71079, "corpse gibbed (corpse %g)"), E(m)->vr_corpse)));
		// };
		return;
	}
	// else if(request == 8)
	if (request == 8.0f)
	{
		// float n = 0, g = 0, d = 0, ad = 0;
		n = 0.0f;
		g_ = 0.0f;
		d = 0.0f;
		ad = 0.0f;
		// for(entity e8 = nextent(world); e8; e8 = nextent(e8))
		e8 = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (1);
			if (!e8) break;
			// if(e8.vr_gib && !e8.vr_sgib && !e8.gorging && !e8.vr_limb_bone && e8.vr_gib_made >= vr_gpt_time)
			t0 = E(e8)->vr_gib;
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = !E(e8)->vr_sgib;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = !E(e8)->gorging;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = !E(e8)->vr_limb_bone;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = E(e8)->vr_gib_made >= G->vr_gpt_time;
			}
			if (t0 && t1)
			{
				// n++;
				n = n + 1.0f;
				// g += (e8.flags & FL_FORCEGRABBABLE) != 0;
				g_ = g_ + ((float)((int)E(e8)->flags & (int)G->FL_FORCEGRABBABLE_) != 0.0f);
				// d += e8.th_die == VR_Gib_Die;
				d = d + (E(e8)->th_die == G->VR_Gib_Die);
			}
			// ad += (e8.classname == "item_gib" && !e8.vr_gib && e8.model != "");
			t0 = QCPP_SEQ(E(e8)->classname, QSTR(67576, "item_gib"));
			if (QI(t0))
			{
				t1 = !E(e8)->vr_gib;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = QCPP_SNE(E(e8)->model, QSTR(53425, ""));
			}
			ad = ad + (t0 && t1);
			// }
			e8 = QBUILTINI(qb::nextent, e8);
		}
		// bprint(sprintf("gibprops: since: gibs %g grabbable %g destroyable %g; AD's %g\n", n, g, d, ad));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71080, "gibprops: since: gibs %g grabbable %g destroyable %g; AD's %..."), n, g_, d, ad));
		// };
		return;
	}
	// else if(h == world || !h.modelindex || (request == 4 && (!h.vr_gib || !h.handtouch)))
	t0 = h == G->world.ofs ();
	if (!QI(t0))
	{
		t1 = !E(h)->modelindex;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = request == 4.0f;
		if (QI(t1))
		{
			t2 = !E(h)->vr_gib;
			if (!QI(t2))
			{
				t3 = QI(!(E(h)->handtouch));
			}
			t2 = t2 || QF(t3);
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// bprint("gibprops: no head\n");
		QBUILTIN(qb::bprint, QSTR(71081, "gibprops: no head\n"));
		// };
		return;
	}
	// else if(request == 4)
	if (request == 4.0f)
	{
		// float box3d = physicsdamp(h, '0 0 0', 1, 1, 0, '0 0 0');
		box3d = QBUILTINF(qb::physicsdamp, h, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, 1.0f, 0.0f, glm::vec3(0.0f, 0.0f, 0.0f));
		// p.touchinghand = cVR_MainHand;
		Ent (p).set (&qfields::touchinghand, G->TRUE_);
		// VRSetMainHandGrabbingBit(p, TRUE);
		qc::VRSetMainHandGrabbingBit(p, G->TRUE_);
		// VRSetMainHandPrevGrabbingBit(p, FALSE);
		qc::VRSetMainHandPrevGrabbingBit(p, G->cVR_OffHand);
		// entity os2 = self, oo2 = other;
		os2 = G->self.ofs ();
		oo2 = G->other.ofs ();
		// self = h;
		G->self = Ent (h);
		// other = p;
		G->other = Ent (p);
		// h.handtouch();
		QCALLD(E(h)->handtouch);
		// self = os2;
		G->self = Ent (os2);
		// other = oo2;
		G->other = Ent (oo2);
		// h.carry_player == p));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71082, "gibprops: %s head %s: rigid %g box3d %g taken %g\n"), G->vr_gpt_class, E(h)->model.bits (), E(h)->vr_rigid, box3d, float(E(h)->carry_player.ofs () == p)));
		// };
		return;
	}
	// else if(request == 5 || request == 7)
	t1 = request == 7.0f;
	if ((request == 5.0f) || t1)
	{
		// float held = heldbox(h, h.absmin, h.absmax, 4);
		held = QBUILTINF(qb::heldbox, h, E(h)->absmin, E(h)->absmax, 4.0f);
		// request == 5 ? "gripped" : "let go", h.carry_player == p, VR_Carry_Held(p, cVR_MainHand) == h, held != -1,
		if (request == 5.0f)
		{
			ternary_77515 = QSTR(71084, "gripped");
		}
		else
		{
			ternary_77515 = QSTR(53514, "let go");
		}
		t0 = E(h)->carry_player.ofs () == p;
		t1 = qc::VR_Carry_Held(p, G->TRUE_) == h;
		t2 = held != -1.0f;
		// physicsdamp(h, '0 0 0', 1, 1, 0, '0 0 0')));
		QBUILTIN(qb::physicsdamp, h, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, 1.0f, 0.0f, glm::vec3(0.0f, 0.0f, 0.0f));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71083, "gibprops: %s head %s: carried %g in hand %g held body %g box..."), G->vr_gpt_class, ternary_77515, t0, t1, t2, F(OFS_RETURN)));
		// bprint(sprintf(" (hand %.0f from it)\n", vlen(VRGetEntHandPos(p, cVR_MainHand) - (h.absmin + h.absmax) * 0.5)));
		v4 = (E(p)->handpos * 1.0f) + (E(p)->offhandpos * 0.0f);
		F(OFS_RETURN) = qbi::vlen(v4 - ((E(h)->absmin + E(h)->absmax) * 0.5f));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71085, " (hand %.0f from it)\n"), F(OFS_RETURN)));
		// };
		return;
	}
	// else if(request == 6)
	if (request == 6.0f)
	{
		// float armed = h.takedamage != DAMAGE_NO;
		armed = E(h)->takedamage != G->cVR_OffHand;
		// self = p;
		G->self = Ent (p);
		// T_Damage(h, p, p, 1000);
		qc::T_Damage(h, p, p, 1000.0f);
		// self = os;
		G->self = Ent (os);
		// float made = 0;
		made = 0.0f;
		// for(entity e = nextent(world); e; e = nextent(e))
		e = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// made += e.vr_sgib == time;
			made = made + (E(e)->vr_sgib == G->time);
			// }
			e = QBUILTINI(qb::nextent, e);
		}
		// !h.vr_gib && h.th_die != VR_Gib_Die, made));
		t0 = !E(h)->vr_gib;
		if (QI(t0))
		{
			t1 = E(h)->th_die != G->VR_Gib_Die;
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71086, "gibprops: %s head shot: armed %g burst %g small gibs %g\n"), G->vr_gpt_class, armed, float(t0 && t1), made));
		// };
		return;
	}
	// else if(request == 9)
	if (request == 9.0f)
	{
		// bprint(sprintf("gibprops: %s head %s gib %g rigid %g solid %g", vr_gpt_class, h.model, h.vr_gib, h.vr_rigid, h.solid));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71087, "gibprops: %s head %s gib %g rigid %g solid %g"), G->vr_gpt_class, E(h)->model.bits (), E(h)->vr_gib, E(h)->vr_rigid, E(h)->solid));
		// bprint(sprintf(" carry %g hp %g at %v\n", h.carry_player != world, h.vr_gib_hp, h.origin));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71088, " carry %g hp %g at %v\n"), float(E(h)->carry_player != G->world), E(h)->vr_gib_hp, E(h)->origin));
	}
	// };
s643726:
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_GPT_Nearest ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_GPT_Nearest (F(OFS_PARM0));
}
void VR_GPT_Count ()
{
	float *const qg = qcvm->globals;
	qc::VR_GPT_Count (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_GibProps_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_GibProps_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
