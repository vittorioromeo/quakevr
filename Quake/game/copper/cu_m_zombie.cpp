// cu_m_zombie.cpp -- the game code of QuakeC's copper/cu_m_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_zombie.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_m_zombie.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int flags = 76;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int setsize = 5;
constexpr int walkmove = 29;
constexpr int pointcontents = 36;
constexpr int setorigin = 3;
constexpr int particle = 42;
constexpr int setmodel = 4;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_zombie_stand1 = 23529;
constexpr int cu_zombie_stand2 = 23530;
constexpr int cu_zombie_stand3 = 23531;
constexpr int cu_zombie_stand4 = 23532;
constexpr int cu_zombie_stand5 = 23533;
constexpr int cu_zombie_stand6 = 23534;
constexpr int cu_zombie_stand7 = 23535;
constexpr int cu_zombie_stand8 = 23536;
constexpr int cu_zombie_stand9 = 23537;
constexpr int cu_zombie_stand10 = 23538;
constexpr int cu_zombie_stand11 = 23539;
constexpr int cu_zombie_stand12 = 23540;
constexpr int cu_zombie_stand13 = 23541;
constexpr int cu_zombie_stand14 = 23542;
constexpr int cu_zombie_stand15 = 23543;
constexpr int cu_zombie_cruc1 = 23544;
constexpr int cu_zombie_cruc2 = 23545;
constexpr int cu_zombie_cruc3 = 23546;
constexpr int cu_zombie_cruc4 = 23547;
constexpr int cu_zombie_cruc5 = 23548;
constexpr int cu_zombie_cruc6 = 23549;
constexpr int cu_zombie_walk1 = 23550;
constexpr int cu_zombie_walk2 = 23551;
constexpr int cu_zombie_walk3 = 23552;
constexpr int cu_zombie_walk4 = 23553;
constexpr int cu_zombie_walk5 = 23554;
constexpr int cu_zombie_walk6 = 23555;
constexpr int cu_zombie_walk7 = 23556;
constexpr int cu_zombie_walk8 = 23557;
constexpr int cu_zombie_walk9 = 23558;
constexpr int cu_zombie_walk10 = 23559;
constexpr int cu_zombie_walk11 = 23560;
constexpr int cu_zombie_walk12 = 23561;
constexpr int cu_zombie_walk13 = 23562;
constexpr int cu_zombie_walk14 = 23563;
constexpr int cu_zombie_walk15 = 23564;
constexpr int cu_zombie_walk16 = 23565;
constexpr int cu_zombie_walk17 = 23566;
constexpr int cu_zombie_walk18 = 23567;
constexpr int cu_zombie_walk19 = 23568;
constexpr int cu_zombie_run1 = 23569;
constexpr int cu_zombie_run2 = 23570;
constexpr int cu_zombie_run3 = 23571;
constexpr int cu_zombie_run4 = 23572;
constexpr int cu_zombie_run5 = 23573;
constexpr int cu_zombie_run6 = 23574;
constexpr int cu_zombie_run7 = 23575;
constexpr int cu_zombie_run8 = 23576;
constexpr int cu_zombie_run9 = 23577;
constexpr int cu_zombie_run10 = 23578;
constexpr int cu_zombie_run11 = 23579;
constexpr int cu_zombie_run12 = 23580;
constexpr int cu_zombie_run13 = 23581;
constexpr int cu_zombie_run14 = 23582;
constexpr int cu_zombie_run15 = 23583;
constexpr int cu_zombie_run16 = 23584;
constexpr int cu_zombie_run17 = 23585;
constexpr int cu_zombie_run18 = 23586;
constexpr int cu_ZombieGrenadeTouch = 23587;
constexpr int cu_ZombieFireGrenade = 23588;
constexpr int cu_zombie_atta1 = 23589;
constexpr int cu_zombie_atta2 = 23590;
constexpr int cu_zombie_atta3 = 23591;
constexpr int cu_zombie_atta4 = 23592;
constexpr int cu_zombie_atta5 = 23593;
constexpr int cu_zombie_atta6 = 23594;
constexpr int cu_zombie_atta7 = 23595;
constexpr int cu_zombie_atta8 = 23596;
constexpr int cu_zombie_atta9 = 23597;
constexpr int cu_zombie_atta10 = 23598;
constexpr int cu_zombie_atta11 = 23599;
constexpr int cu_zombie_atta12 = 23600;
constexpr int cu_zombie_atta13 = 23601;
constexpr int cu_zombie_attb1 = 23602;
constexpr int cu_zombie_attb2 = 23603;
constexpr int cu_zombie_attb3 = 23604;
constexpr int cu_zombie_attb4 = 23605;
constexpr int cu_zombie_attb5 = 23606;
constexpr int cu_zombie_attb6 = 23607;
constexpr int cu_zombie_attb7 = 23608;
constexpr int cu_zombie_attb8 = 23609;
constexpr int cu_zombie_attb9 = 23610;
constexpr int cu_zombie_attb10 = 23611;
constexpr int cu_zombie_attb11 = 23612;
constexpr int cu_zombie_attb12 = 23613;
constexpr int cu_zombie_attb13 = 23614;
constexpr int cu_zombie_attb14 = 23615;
constexpr int cu_zombie_attc1 = 23616;
constexpr int cu_zombie_attc2 = 23617;
constexpr int cu_zombie_attc3 = 23618;
constexpr int cu_zombie_attc4 = 23619;
constexpr int cu_zombie_attc5 = 23620;
constexpr int cu_zombie_attc6 = 23621;
constexpr int cu_zombie_attc7 = 23622;
constexpr int cu_zombie_attc8 = 23623;
constexpr int cu_zombie_attc9 = 23624;
constexpr int cu_zombie_attc10 = 23625;
constexpr int cu_zombie_attc11 = 23626;
constexpr int cu_zombie_attc12 = 23627;
constexpr int cu_zombie_missile = 23628;
constexpr int cu_zombie_paina1 = 23629;
constexpr int cu_zombie_paina2 = 23630;
constexpr int cu_zombie_paina3 = 23631;
constexpr int cu_zombie_paina4 = 23632;
constexpr int cu_zombie_paina5 = 23633;
constexpr int cu_zombie_paina6 = 23634;
constexpr int cu_zombie_paina7 = 23635;
constexpr int cu_zombie_paina8 = 23636;
constexpr int cu_zombie_paina9 = 23637;
constexpr int cu_zombie_paina10 = 23638;
constexpr int cu_zombie_paina11 = 23639;
constexpr int cu_zombie_paina12 = 23640;
constexpr int cu_zombie_painb1 = 23641;
constexpr int cu_zombie_painb2 = 23642;
constexpr int cu_zombie_painb3 = 23643;
constexpr int cu_zombie_painb4 = 23644;
constexpr int cu_zombie_painb5 = 23645;
constexpr int cu_zombie_painb6 = 23646;
constexpr int cu_zombie_painb7 = 23647;
constexpr int cu_zombie_painb8 = 23648;
constexpr int cu_zombie_painb9 = 23649;
constexpr int cu_zombie_painb10 = 23650;
constexpr int cu_zombie_painb11 = 23651;
constexpr int cu_zombie_painb12 = 23652;
constexpr int cu_zombie_painb13 = 23653;
constexpr int cu_zombie_painb14 = 23654;
constexpr int cu_zombie_painb15 = 23655;
constexpr int cu_zombie_painb16 = 23656;
constexpr int cu_zombie_painb17 = 23657;
constexpr int cu_zombie_painb18 = 23658;
constexpr int cu_zombie_painb19 = 23659;
constexpr int cu_zombie_painb20 = 23660;
constexpr int cu_zombie_painb21 = 23661;
constexpr int cu_zombie_painb22 = 23662;
constexpr int cu_zombie_painb23 = 23663;
constexpr int cu_zombie_painb24 = 23664;
constexpr int cu_zombie_painb25 = 23665;
constexpr int cu_zombie_painb26 = 23666;
constexpr int cu_zombie_painb27 = 23667;
constexpr int cu_zombie_painb28 = 23668;
constexpr int cu_zombie_painc1 = 23669;
constexpr int cu_zombie_painc2 = 23670;
constexpr int cu_zombie_painc3 = 23671;
constexpr int cu_zombie_painc4 = 23672;
constexpr int cu_zombie_painc5 = 23673;
constexpr int cu_zombie_painc6 = 23674;
constexpr int cu_zombie_painc7 = 23675;
constexpr int cu_zombie_painc8 = 23676;
constexpr int cu_zombie_painc9 = 23677;
constexpr int cu_zombie_painc10 = 23678;
constexpr int cu_zombie_painc11 = 23679;
constexpr int cu_zombie_painc12 = 23680;
constexpr int cu_zombie_painc13 = 23681;
constexpr int cu_zombie_painc14 = 23682;
constexpr int cu_zombie_painc15 = 23683;
constexpr int cu_zombie_painc16 = 23684;
constexpr int cu_zombie_painc17 = 23685;
constexpr int cu_zombie_painc18 = 23686;
constexpr int cu_zombie_paind1 = 23687;
constexpr int cu_zombie_paind2 = 23688;
constexpr int cu_zombie_paind3 = 23689;
constexpr int cu_zombie_paind4 = 23690;
constexpr int cu_zombie_paind5 = 23691;
constexpr int cu_zombie_paind6 = 23692;
constexpr int cu_zombie_paind7 = 23693;
constexpr int cu_zombie_paind8 = 23694;
constexpr int cu_zombie_paind9 = 23695;
constexpr int cu_zombie_paind10 = 23696;
constexpr int cu_zombie_paind11 = 23697;
constexpr int cu_zombie_paind12 = 23698;
constexpr int cu_zombie_paind13 = 23699;
constexpr int cu_zombie_forget = 23700;
constexpr int cu_zombie_paine1 = 23701;
constexpr int cu_zombie_paine2 = 23702;
constexpr int cu_zombie_paine3 = 23703;
constexpr int cu_zombie_paine4 = 23704;
constexpr int cu_zombie_paine5 = 23705;
constexpr int cu_zombie_paine6 = 23706;
constexpr int cu_zombie_paine7 = 23707;
constexpr int cu_zombie_paine8 = 23708;
constexpr int cu_zombie_paine9 = 23709;
constexpr int cu_zombie_paine10 = 23710;
constexpr int cu_zombie_paine11 = 23711;
constexpr int cu_zombie_paine12 = 23712;
constexpr int cu_zombie_paine13 = 23713;
constexpr int cu_zombie_paine14 = 23714;
constexpr int cu_zombie_paine15 = 23715;
constexpr int cu_zombie_paine16 = 23716;
constexpr int cu_zombie_paine17 = 23717;
constexpr int cu_zombie_paine18 = 23718;
constexpr int cu_zombie_paine19 = 23719;
constexpr int cu_zombie_paine20 = 23720;
constexpr int cu_zombie_paine21 = 23721;
constexpr int cu_zombie_paine22 = 23722;
constexpr int cu_zombie_paine23 = 23723;
constexpr int cu_zombie_paine24 = 23724;
constexpr int cu_zombie_paine25 = 23725;
constexpr int cu_zombie_paine26 = 23726;
constexpr int cu_zombie_paine27 = 23727;
constexpr int cu_zombie_paine28 = 23728;
constexpr int cu_zombie_paine29 = 23729;
constexpr int cu_zombie_paine30 = 23730;
constexpr int cu_zombie_try_stand = 23731;
constexpr int cu_zombie_layidle = 23732;
constexpr int cu_zombie_getup = 23733;
constexpr int cu_zombie_getupw = 23734;
constexpr int cu_zombie_knockdown = 23735;
constexpr int cu_zombie_pain = 23736;
constexpr int cu_zombie_die = 23737;
constexpr int cu_zombie_return = 23738;
constexpr int cu_zombie_crucifix = 23739;
constexpr int cu_monster_zombie_spawn = 23740;
constexpr int cu_monster_zombie_spawner = 23741;
constexpr int cu_monster_zombie = 23742;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_m_zombie.qc:60
void cu_zombie_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand1, 2);
	// void() cu_zombie_stand1 =[ $stand1, cu_zombie_stand2 ] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_zombie_stand2);
	QCPP_CALL(820461, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:61
void cu_zombie_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand2, 2);
	// void() cu_zombie_stand2 =[ $stand2, cu_zombie_stand3 ] {cu_ai_stand();}
	QCPP_STATE(1.0f, G->cu_zombie_stand3);
	QCPP_CALL(820464, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:62
void cu_zombie_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand3, 2);
	// void() cu_zombie_stand3 =[ $stand3, cu_zombie_stand4 ] {cu_ai_stand();}
	QCPP_STATE(2.0f, G->cu_zombie_stand4);
	QCPP_CALL(820467, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:63
void cu_zombie_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand4, 2);
	// void() cu_zombie_stand4 =[ $stand4, cu_zombie_stand5 ] {cu_ai_stand();}
	QCPP_STATE(3.0f, G->cu_zombie_stand5);
	QCPP_CALL(820470, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:64
void cu_zombie_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand5, 2);
	// void() cu_zombie_stand5 =[ $stand5, cu_zombie_stand6 ] {cu_ai_stand();}
	QCPP_STATE(4.0f, G->cu_zombie_stand6);
	QCPP_CALL(820473, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:65
void cu_zombie_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand6, 2);
	// void() cu_zombie_stand6 =[ $stand6, cu_zombie_stand7 ] {cu_ai_stand();}
	QCPP_STATE(5.0f, G->cu_zombie_stand7);
	QCPP_CALL(820476, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:66
void cu_zombie_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand7, 2);
	// void() cu_zombie_stand7 =[ $stand7, cu_zombie_stand8 ] {cu_ai_stand();}
	QCPP_STATE(6.0f, G->cu_zombie_stand8);
	QCPP_CALL(820479, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:67
void cu_zombie_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand8, 2);
	// void() cu_zombie_stand8 =[ $stand8, cu_zombie_stand9 ] {cu_ai_stand();}
	QCPP_STATE(7.0f, G->cu_zombie_stand9);
	QCPP_CALL(820482, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:68
void cu_zombie_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand9, 2);
	// void() cu_zombie_stand9 =[ $stand9, cu_zombie_stand10 ] {cu_ai_stand();}
	QCPP_STATE(8.0f, G->cu_zombie_stand10);
	QCPP_CALL(820485, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:69
void cu_zombie_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand10, 2);
	// void() cu_zombie_stand10 =[ $stand10, cu_zombie_stand11 ] {cu_ai_stand();}
	QCPP_STATE(9.0f, G->cu_zombie_stand11);
	QCPP_CALL(820488, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:70
void cu_zombie_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand11, 2);
	// void() cu_zombie_stand11 =[ $stand11, cu_zombie_stand12 ] {cu_ai_stand();}
	QCPP_STATE(10.0f, G->cu_zombie_stand12);
	QCPP_CALL(820491, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:71
void cu_zombie_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand12, 2);
	// void() cu_zombie_stand12 =[ $stand12, cu_zombie_stand13 ] {cu_ai_stand();}
	QCPP_STATE(11.0f, G->cu_zombie_stand13);
	QCPP_CALL(820494, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:72
void cu_zombie_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand13, 2);
	// void() cu_zombie_stand13 =[ $stand13, cu_zombie_stand14 ] {cu_ai_stand();}
	QCPP_STATE(12.0f, G->cu_zombie_stand14);
	QCPP_CALL(820497, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:73
void cu_zombie_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand14, 2);
	// void() cu_zombie_stand14 =[ $stand14, cu_zombie_stand15 ] {cu_ai_stand();}
	QCPP_STATE(13.0f, G->cu_zombie_stand15);
	QCPP_CALL(820500, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:74
void cu_zombie_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_stand15, 2);
	// void() cu_zombie_stand15 =[ $stand15, cu_zombie_stand1 ] {cu_ai_stand();}
	QCPP_STATE(14.0f, G->cu_zombie_stand1);
	QCPP_CALL(820503, 0, qct::cu_ai_stand);
}

// copper/cu_m_zombie.qc:76
void cu_zombie_cruc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_cruc1, 2);
	const Ent self = game::self ();
	// void() cu_zombie_cruc1 = [ $cruc_1, cu_zombie_cruc2 ] {
	QCPP_STATE(192.0f, G->cu_zombie_cruc2);
	// if (random() < 0.1 && !(self.cu_customflags & cu_CFL_RETURNED))
	if (qbi::random() < 0.100000001f && !(float)((int)self->cu_customflags & (int)G->TRUE_))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/idle_w2.wav", 1, cu_ATTN_STATIC);}
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55624, "zombie/idle_w2.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
}

// copper/cu_m_zombie.qc:79
void cu_zombie_cruc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_cruc2, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() cu_zombie_cruc2 = [ $cruc_2, cu_zombie_cruc3 ] {self.nextthink = time + 0.1 + random()*0.1;}
	QCPP_STATE(193.0f, G->cu_zombie_cruc3);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// copper/cu_m_zombie.qc:80
void cu_zombie_cruc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_cruc3, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() cu_zombie_cruc3 = [ $cruc_3, cu_zombie_cruc4 ] {self.nextthink = time + 0.1 + random()*0.1;}
	QCPP_STATE(194.0f, G->cu_zombie_cruc4);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// copper/cu_m_zombie.qc:81
void cu_zombie_cruc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_cruc4, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() cu_zombie_cruc4 = [ $cruc_4, cu_zombie_cruc5 ] {self.nextthink = time + 0.1 + random()*0.1;}
	QCPP_STATE(195.0f, G->cu_zombie_cruc5);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// copper/cu_m_zombie.qc:82
void cu_zombie_cruc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_cruc5, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() cu_zombie_cruc5 = [ $cruc_5, cu_zombie_cruc6 ] {self.nextthink = time + 0.1 + random()*0.1;}
	QCPP_STATE(196.0f, G->cu_zombie_cruc6);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// copper/cu_m_zombie.qc:83
void cu_zombie_cruc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_cruc6, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() cu_zombie_cruc6 = [ $cruc_6, cu_zombie_cruc1 ] {self.nextthink = time + 0.1 + random()*0.1;}
	QCPP_STATE(197.0f, G->cu_zombie_cruc1);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// copper/cu_m_zombie.qc:85
void cu_zombie_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk1, 3);
	// void() cu_zombie_walk1  =[ $walk1,  cu_zombie_walk2 ] {cu_ai_walk(0);
	QCPP_STATE(15.0f, G->cu_zombie_walk2);
	qc::cu_ai_walk(0.0f);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN); // defensive hack
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, 48.0f);
	game::self ().set (&qfields::cu_customflags, F(OFS_RETURN));
	// }
}

// copper/cu_m_zombie.qc:88
void cu_zombie_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk2, 3);
	// void() cu_zombie_walk2  =[ $walk2,  cu_zombie_walk3 ] {cu_ai_walk(2);}
	QCPP_STATE(16.0f, G->cu_zombie_walk3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820572, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:89
void cu_zombie_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk3, 3);
	// void() cu_zombie_walk3  =[ $walk3,  cu_zombie_walk4 ] {cu_ai_walk(3);}
	QCPP_STATE(17.0f, G->cu_zombie_walk4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(820576, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:90
void cu_zombie_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk4, 3);
	// void() cu_zombie_walk4  =[ $walk4,  cu_zombie_walk5 ] {cu_ai_walk(2);}
	QCPP_STATE(18.0f, G->cu_zombie_walk5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820580, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:91
void cu_zombie_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk5, 3);
	// void() cu_zombie_walk5  =[ $walk5,  cu_zombie_walk6 ] {cu_ai_walk(1);}
	QCPP_STATE(19.0f, G->cu_zombie_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820584, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:92
void cu_zombie_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk6, 3);
	// void() cu_zombie_walk6  =[ $walk6,  cu_zombie_walk7 ] {cu_ai_walk(0);}
	QCPP_STATE(20.0f, G->cu_zombie_walk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820588, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:93
void cu_zombie_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk7, 3);
	// void() cu_zombie_walk7  =[ $walk7,  cu_zombie_walk8 ] {cu_ai_walk(0);}
	QCPP_STATE(21.0f, G->cu_zombie_walk8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820592, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:94
void cu_zombie_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk8, 3);
	// void() cu_zombie_walk8  =[ $walk8,  cu_zombie_walk9 ] {cu_ai_walk(0);}
	QCPP_STATE(22.0f, G->cu_zombie_walk9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820596, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:95
void cu_zombie_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk9, 3);
	// void() cu_zombie_walk9  =[ $walk9,  cu_zombie_walk10 ] {cu_ai_walk(0);}
	QCPP_STATE(23.0f, G->cu_zombie_walk10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820600, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:96
void cu_zombie_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk10, 3);
	// void() cu_zombie_walk10 =[ $walk10, cu_zombie_walk11 ] {cu_ai_walk(0);}
	QCPP_STATE(24.0f, G->cu_zombie_walk11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820604, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:97
void cu_zombie_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk11, 3);
	// void() cu_zombie_walk11 =[ $walk11, cu_zombie_walk12 ] {cu_ai_walk(2);}
	QCPP_STATE(25.0f, G->cu_zombie_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820608, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:98
void cu_zombie_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk12, 3);
	// void() cu_zombie_walk12 =[ $walk12, cu_zombie_walk13 ] {cu_ai_walk(2);}
	QCPP_STATE(26.0f, G->cu_zombie_walk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820612, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:99
void cu_zombie_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk13, 3);
	// void() cu_zombie_walk13 =[ $walk13, cu_zombie_walk14 ] {cu_ai_walk(1);}
	QCPP_STATE(27.0f, G->cu_zombie_walk14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820616, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:100
void cu_zombie_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk14, 3);
	// void() cu_zombie_walk14 =[ $walk14, cu_zombie_walk15 ] {cu_ai_walk(0);}
	QCPP_STATE(28.0f, G->cu_zombie_walk15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820620, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:101
void cu_zombie_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk15, 3);
	// void() cu_zombie_walk15 =[ $walk15, cu_zombie_walk16 ] {cu_ai_walk(0);}
	QCPP_STATE(29.0f, G->cu_zombie_walk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820624, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:102
void cu_zombie_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk16, 3);
	// void() cu_zombie_walk16 =[ $walk16, cu_zombie_walk17 ] {cu_ai_walk(0);}
	QCPP_STATE(30.0f, G->cu_zombie_walk17);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820628, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:103
void cu_zombie_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk17, 3);
	// void() cu_zombie_walk17 =[ $walk17, cu_zombie_walk18 ] {cu_ai_walk(0);}
	QCPP_STATE(31.0f, G->cu_zombie_walk18);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820632, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:104
void cu_zombie_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk18, 3);
	// void() cu_zombie_walk18 =[ $walk18, cu_zombie_walk19 ] {cu_ai_walk(0);}
	QCPP_STATE(32.0f, G->cu_zombie_walk19);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820636, 1, qct::cu_ai_walk);
}

// copper/cu_m_zombie.qc:105
void cu_zombie_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_walk19, 3);
	// void() cu_zombie_walk19 =[ $walk19, cu_zombie_walk1 ] {
	QCPP_STATE(33.0f, G->cu_zombie_walk1);
	// cu_ai_walk(0);
	qc::cu_ai_walk(0.0f);
	// if (random() < 0.2 && !(self.cu_customflags & cu_CFL_RETURNED))
	if (qbi::random() < 0.200000003f && !(float)((int)E(G->self)->cu_customflags & (int)G->TRUE_))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_IDLE);}
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
}

// copper/cu_m_zombie.qc:110
void cu_zombie_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run1, 3);
	// void() cu_zombie_run1  =[ $run1, cu_zombie_run2 ] {
	QCPP_STATE(34.0f, G->cu_zombie_run2);
	// cu_ai_run(1);
	qc::cu_ai_run(1.0f);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN); // defensive hack
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, 48.0f);
	game::self ().set (&qfields::cu_customflags, F(OFS_RETURN));
	// }
}

// copper/cu_m_zombie.qc:114
void cu_zombie_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run2, 3);
	// void() cu_zombie_run2  =[ $run2, cu_zombie_run3 ] {cu_ai_run(1);}
	QCPP_STATE(35.0f, G->cu_zombie_run3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820667, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:115
void cu_zombie_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run3, 3);
	// void() cu_zombie_run3  =[ $run3, cu_zombie_run4 ] {cu_ai_run(0);}
	QCPP_STATE(36.0f, G->cu_zombie_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820671, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:116
void cu_zombie_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run4, 3);
	// void() cu_zombie_run4  =[ $run4, cu_zombie_run5 ] {cu_ai_run(1);}
	QCPP_STATE(37.0f, G->cu_zombie_run5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820675, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:117
void cu_zombie_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run5, 3);
	// void() cu_zombie_run5  =[ $run5, cu_zombie_run6 ] {cu_ai_run(2);}
	QCPP_STATE(38.0f, G->cu_zombie_run6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820679, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:118
void cu_zombie_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run6, 3);
	// void() cu_zombie_run6  =[ $run6, cu_zombie_run7 ] {cu_ai_run(3);}
	QCPP_STATE(39.0f, G->cu_zombie_run7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(820683, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:119
void cu_zombie_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run7, 3);
	// void() cu_zombie_run7  =[ $run7, cu_zombie_run8 ] {cu_ai_run(4);}
	QCPP_STATE(40.0f, G->cu_zombie_run8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(820687, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:120
void cu_zombie_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run8, 3);
	// void() cu_zombie_run8  =[ $run8, cu_zombie_run9 ] {cu_ai_run(4);}
	QCPP_STATE(41.0f, G->cu_zombie_run9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(820691, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:121
void cu_zombie_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run9, 3);
	// void() cu_zombie_run9  =[ $run9, cu_zombie_run10] {cu_ai_run(2);}
	QCPP_STATE(42.0f, G->cu_zombie_run10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820695, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:122
void cu_zombie_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run10, 3);
	// void() cu_zombie_run10  =[ $run10, cu_zombie_run11] {cu_ai_run(0);}
	QCPP_STATE(43.0f, G->cu_zombie_run11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820699, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:123
void cu_zombie_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run11, 3);
	// void() cu_zombie_run11  =[ $run11, cu_zombie_run12] {cu_ai_run(0);}
	QCPP_STATE(44.0f, G->cu_zombie_run12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820703, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:124
void cu_zombie_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run12, 3);
	// void() cu_zombie_run12  =[ $run12, cu_zombie_run13] {cu_ai_run(0);}
	QCPP_STATE(45.0f, G->cu_zombie_run13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820707, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:125
void cu_zombie_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run13, 3);
	// void() cu_zombie_run13  =[ $run13, cu_zombie_run14] {cu_ai_run(2);}
	QCPP_STATE(46.0f, G->cu_zombie_run14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820711, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:126
void cu_zombie_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run14, 3);
	// void() cu_zombie_run14  =[ $run14, cu_zombie_run15] {cu_ai_run(4);}
	QCPP_STATE(47.0f, G->cu_zombie_run15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(820715, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:127
void cu_zombie_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run15, 3);
	// void() cu_zombie_run15  =[ $run15, cu_zombie_run16] {cu_ai_run(6);}
	QCPP_STATE(48.0f, G->cu_zombie_run16);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(820719, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:128
void cu_zombie_run16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run16, 3);
	// void() cu_zombie_run16  =[ $run16, cu_zombie_run17] {cu_ai_run(7);}
	QCPP_STATE(49.0f, G->cu_zombie_run17);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(820723, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:129
void cu_zombie_run17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run17, 3);
	// void() cu_zombie_run17  =[ $run17, cu_zombie_run18] {cu_ai_run(3);}
	QCPP_STATE(50.0f, G->cu_zombie_run18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(820727, 1, qct::cu_ai_run);
}

// copper/cu_m_zombie.qc:130
void cu_zombie_run18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_run18, 3);
	float t0;
	// void() cu_zombie_run18  =[ $run18, cu_zombie_run1 ] {
	QCPP_STATE(51.0f, G->cu_zombie_run1);
	// cu_ai_run(8);
	qc::cu_ai_run(8.0f);
	// if  (self.cu_customflags & cu_CFL_RETURNED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		return;
	}
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (QI(t0))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// if (random() > 0.8)
	t0 = qbi::random() > 0.800000012f;
	if (QI(t0))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55617, "zombie/z_idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_zombie.qc:148
void cu_ZombieGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ZombieGrenadeTouch, 1);
	float t0;
	// if (cu_CheckProjectilePassthru()) return;
	t0 = qc::cu_CheckProjectilePassthru() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// cu_T_Damage (other, self, self.cu_trueowner, 10 );
		qc::cu_T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->cu_trueowner.bits ()), 10.0f, 0.0f);
		// sound (self, cu_CHAN_WEAPON, "zombie/z_hit.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(55623, "zombie/z_hit.wav"), 1.0f, G->TRUE_);
		// remove (self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// sound (self, cu_CHAN_WEAPON, "zombie/z_miss.wav", 1, cu_ATTN_NORM); // bounce sound
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55197, "zombie/z_miss.wav"), 1.0f, G->TRUE_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.touch = cu_SUB_Remove;
	game::self ().set (&qfields::touch, G->cu_SUB_Remove);
	// }
}

// copper/cu_m_zombie.qc:170
void cu_ZombieFireGrenade (glm::vec3 cu_st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ZombieFireGrenade, 6);
	const Ent self = game::self ();
	float cu_dist;
	int cu_missile;
	glm::vec3 cu_org, cu_badvel, cu_goodvel, v0;
	// sound (self, cu_CHAN_WEAPON, "zombie/z_shot1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55618, "zombie/z_shot1.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// cu_org = self.origin + cu_st_x * v_forward + cu_st_y * v_right + cu_st_z * v_up;
	v0 = self->origin + (cu_st.x * G->v_forward);
	v0 = v0 + (cu_st.y * G->v_right);
	cu_org = v0 + (cu_st.z * G->v_up);
	// cu_dist = vlen(cu_enemy_vispos() - cu_org);
	cu_dist = qbi::vlen(qc::cu_enemy_vispos() - cu_org);
	// cu_goodvel = normalize(cu_enemy_vispos() - cu_org);
	cu_goodvel = qbi::normalize(qc::cu_enemy_vispos() - cu_org);
	// cu_badvel = cu_vec_scale(cu_goodvel, '1 1 0') * 600;
	cu_badvel = qc::cu_vec_scale(cu_goodvel, glm::vec3(1.0f, 1.0f, 0.0f)) * 600.0f;
	// cu_badvel_z = 200;
	cu_badvel.z = 200.0f;
	// cu_goodvel = cu_vec_scale(cu_goodvel, '1 1 1.1') * 750;
	cu_goodvel = qc::cu_vec_scale(cu_goodvel, glm::vec3(1.0f, 1.0f, 1.10000002f)) * 750.0f;
	// cu_missile = cu_toss_projectile(cu_org, cu_lerpVector(cu_goodvel, cu_badvel, cu_saturate(0.2 + cu_dist/400)),"zgrenade");
	F(OFS_RETURN) = qc::cu_saturate(0.200000003f + (cu_dist / 400.0f));
	QSETV(OFS_RETURN, qc::cu_lerpVector(cu_goodvel, cu_badvel, F(OFS_RETURN)));
	cu_missile = qc::cu_toss_projectile(cu_org, QV(OFS_RETURN), QSTR(62060, "zgrenade"));
	// cu_missile.cu_lifetime_finished = time + 2.5;
	Ent (cu_missile).set (&qfields::cu_lifetime_finished, G->time + 2.5f);
	// cu_missile.touch = cu_ZombieGrenadeTouch;
	Ent (cu_missile).set (&qfields::touch, G->cu_ZombieGrenadeTouch);
	// cu_missile.cu_th_die = cu_SUB_Remove;
	Ent (cu_missile).set (&qfields::cu_th_die, G->cu_SUB_Remove);
	// cu_SUB_ChangeModel (cu_missile, "progs/zom_gib.mdl");
	qc::cu_SUB_ChangeModel(cu_missile, QSTR(55616, "progs/zom_gib.mdl"));
	// }
}

// copper/cu_m_zombie.qc:198
void cu_zombie_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta1, 2);
	// void() cu_zombie_atta1  =[ $atta1,  cu_zombie_atta2 ] {cu_ai_face();}
	QCPP_STATE(52.0f, G->cu_zombie_atta2);
	QCPP_CALL(820847, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:199
void cu_zombie_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta2, 2);
	// void() cu_zombie_atta2  =[ $atta2,  cu_zombie_atta3 ] {cu_ai_face();}
	QCPP_STATE(53.0f, G->cu_zombie_atta3);
	QCPP_CALL(820850, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:200
void cu_zombie_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta3, 2);
	// void() cu_zombie_atta3  =[ $atta3,  cu_zombie_atta4 ] {cu_ai_face();}
	QCPP_STATE(54.0f, G->cu_zombie_atta4);
	QCPP_CALL(820853, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:201
void cu_zombie_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta4, 2);
	// void() cu_zombie_atta4  =[ $atta4,  cu_zombie_atta5 ] {cu_ai_face();}
	QCPP_STATE(55.0f, G->cu_zombie_atta5);
	QCPP_CALL(820856, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:202
void cu_zombie_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta5, 2);
	// void() cu_zombie_atta5  =[ $atta5,  cu_zombie_atta6 ] {cu_ai_face();}
	QCPP_STATE(56.0f, G->cu_zombie_atta6);
	QCPP_CALL(820859, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:203
void cu_zombie_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta6, 2);
	// void() cu_zombie_atta6  =[ $atta6,  cu_zombie_atta7 ] {cu_ai_face();}
	QCPP_STATE(57.0f, G->cu_zombie_atta7);
	QCPP_CALL(820862, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:204
void cu_zombie_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta7, 2);
	// void() cu_zombie_atta7  =[ $atta7,  cu_zombie_atta8 ] {cu_ai_face();}
	QCPP_STATE(58.0f, G->cu_zombie_atta8);
	QCPP_CALL(820865, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:205
void cu_zombie_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta8, 2);
	// void() cu_zombie_atta8  =[ $atta8,  cu_zombie_atta9 ] {cu_ai_face();}
	QCPP_STATE(59.0f, G->cu_zombie_atta9);
	QCPP_CALL(820868, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:206
void cu_zombie_atta9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta9, 2);
	// void() cu_zombie_atta9  =[ $atta9,  cu_zombie_atta10 ] {cu_ai_face();}
	QCPP_STATE(60.0f, G->cu_zombie_atta10);
	QCPP_CALL(820871, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:207
void cu_zombie_atta10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta10, 2);
	// void() cu_zombie_atta10 =[ $atta10, cu_zombie_atta11 ] {cu_ai_face();}
	QCPP_STATE(61.0f, G->cu_zombie_atta11);
	QCPP_CALL(820874, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:208
void cu_zombie_atta11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta11, 2);
	// void() cu_zombie_atta11 =[ $atta11, cu_zombie_atta12 ] {cu_ai_face();}
	QCPP_STATE(62.0f, G->cu_zombie_atta12);
	QCPP_CALL(820877, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:209
void cu_zombie_atta12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta12, 2);
	// void() cu_zombie_atta12 =[ $atta12, cu_zombie_atta13 ] {cu_ai_face();}
	QCPP_STATE(63.0f, G->cu_zombie_atta13);
	QCPP_CALL(820880, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:210
void cu_zombie_atta13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_atta13, 2);
	// void() cu_zombie_atta13 =[ $atta13, cu_zombie_run1 ] {cu_ai_face();cu_ZombieFireGrenade('10 14 8');}
	QCPP_STATE(64.0f, G->cu_zombie_run1);
	QCPP_CALL(820883, 0, qct::cu_ai_face);
	QSETV(OFS_PARM0, glm::vec3(10.0f, 14.0f, 8.0f));
	QCPP_CALL(820885, 1, qct::cu_ZombieFireGrenade);
}

// copper/cu_m_zombie.qc:212
void cu_zombie_attb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb1, 2);
	// void() cu_zombie_attb1  =[ $attb1,  cu_zombie_attb2 ] {cu_ai_face();}
	QCPP_STATE(65.0f, G->cu_zombie_attb2);
	QCPP_CALL(820888, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:213
void cu_zombie_attb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb2, 2);
	// void() cu_zombie_attb2  =[ $attb2,  cu_zombie_attb3 ] {cu_ai_face();}
	QCPP_STATE(66.0f, G->cu_zombie_attb3);
	QCPP_CALL(820891, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:214
void cu_zombie_attb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb3, 2);
	// void() cu_zombie_attb3  =[ $attb3,  cu_zombie_attb4 ] {cu_ai_face();}
	QCPP_STATE(67.0f, G->cu_zombie_attb4);
	QCPP_CALL(820894, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:215
void cu_zombie_attb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb4, 2);
	// void() cu_zombie_attb4  =[ $attb4,  cu_zombie_attb5 ] {cu_ai_face();}
	QCPP_STATE(68.0f, G->cu_zombie_attb5);
	QCPP_CALL(820897, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:216
void cu_zombie_attb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb5, 2);
	// void() cu_zombie_attb5  =[ $attb5,  cu_zombie_attb6 ] {cu_ai_face();}
	QCPP_STATE(69.0f, G->cu_zombie_attb6);
	QCPP_CALL(820900, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:217
void cu_zombie_attb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb6, 2);
	// void() cu_zombie_attb6  =[ $attb6,  cu_zombie_attb7 ] {cu_ai_face();}
	QCPP_STATE(70.0f, G->cu_zombie_attb7);
	QCPP_CALL(820903, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:218
void cu_zombie_attb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb7, 2);
	// void() cu_zombie_attb7  =[ $attb7,  cu_zombie_attb8 ] {cu_ai_face();}
	QCPP_STATE(71.0f, G->cu_zombie_attb8);
	QCPP_CALL(820906, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:219
void cu_zombie_attb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb8, 2);
	// void() cu_zombie_attb8  =[ $attb8,  cu_zombie_attb9 ] {cu_ai_face();}
	QCPP_STATE(72.0f, G->cu_zombie_attb9);
	QCPP_CALL(820909, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:220
void cu_zombie_attb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb9, 2);
	// void() cu_zombie_attb9  =[ $attb9,  cu_zombie_attb10 ] {cu_ai_face();}
	QCPP_STATE(73.0f, G->cu_zombie_attb10);
	QCPP_CALL(820912, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:221
void cu_zombie_attb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb10, 2);
	// void() cu_zombie_attb10 =[ $attb10, cu_zombie_attb11 ] {cu_ai_face();}
	QCPP_STATE(74.0f, G->cu_zombie_attb11);
	QCPP_CALL(820915, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:222
void cu_zombie_attb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb11, 2);
	// void() cu_zombie_attb11 =[ $attb11, cu_zombie_attb12 ] {cu_ai_face();}
	QCPP_STATE(75.0f, G->cu_zombie_attb12);
	QCPP_CALL(820918, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:223
void cu_zombie_attb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb12, 2);
	// void() cu_zombie_attb12 =[ $attb12, cu_zombie_attb13 ] {cu_ai_face();}
	QCPP_STATE(76.0f, G->cu_zombie_attb13);
	QCPP_CALL(820921, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:224
void cu_zombie_attb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb13, 2);
	// void() cu_zombie_attb13 =[ $attb13, cu_zombie_attb14 ] {cu_ai_face();}
	QCPP_STATE(77.0f, G->cu_zombie_attb14);
	QCPP_CALL(820924, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:225
void cu_zombie_attb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attb14, 2);
	// void() cu_zombie_attb14 =[ $attb13, cu_zombie_run1 ] {cu_ai_face();cu_ZombieFireGrenade('10 -10 16');}
	QCPP_STATE(77.0f, G->cu_zombie_run1);
	QCPP_CALL(820927, 0, qct::cu_ai_face);
	QSETV(OFS_PARM0, glm::vec3(10.0f, -10.0f, 16.0f));
	QCPP_CALL(820929, 1, qct::cu_ZombieFireGrenade);
}

// copper/cu_m_zombie.qc:227
void cu_zombie_attc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc1, 2);
	// void() cu_zombie_attc1  =[ $attc1,  cu_zombie_attc2 ] {cu_ai_face();}
	QCPP_STATE(79.0f, G->cu_zombie_attc2);
	QCPP_CALL(820932, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:228
void cu_zombie_attc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc2, 2);
	// void() cu_zombie_attc2  =[ $attc2,  cu_zombie_attc3 ] {cu_ai_face();}
	QCPP_STATE(80.0f, G->cu_zombie_attc3);
	QCPP_CALL(820935, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:229
void cu_zombie_attc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc3, 2);
	// void() cu_zombie_attc3  =[ $attc3,  cu_zombie_attc4 ] {cu_ai_face();}
	QCPP_STATE(81.0f, G->cu_zombie_attc4);
	QCPP_CALL(820938, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:230
void cu_zombie_attc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc4, 2);
	// void() cu_zombie_attc4  =[ $attc4,  cu_zombie_attc5 ] {cu_ai_face();}
	QCPP_STATE(82.0f, G->cu_zombie_attc5);
	QCPP_CALL(820941, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:231
void cu_zombie_attc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc5, 2);
	// void() cu_zombie_attc5  =[ $attc5,  cu_zombie_attc6 ] {cu_ai_face();}
	QCPP_STATE(83.0f, G->cu_zombie_attc6);
	QCPP_CALL(820944, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:232
void cu_zombie_attc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc6, 2);
	// void() cu_zombie_attc6  =[ $attc6,  cu_zombie_attc7 ] {cu_ai_face();}
	QCPP_STATE(84.0f, G->cu_zombie_attc7);
	QCPP_CALL(820947, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:233
void cu_zombie_attc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc7, 2);
	// void() cu_zombie_attc7  =[ $attc7,  cu_zombie_attc8 ] {cu_ai_face();}
	QCPP_STATE(85.0f, G->cu_zombie_attc8);
	QCPP_CALL(820950, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:234
void cu_zombie_attc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc8, 2);
	// void() cu_zombie_attc8  =[ $attc8,  cu_zombie_attc9 ] {cu_ai_face();}
	QCPP_STATE(86.0f, G->cu_zombie_attc9);
	QCPP_CALL(820953, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:235
void cu_zombie_attc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc9, 2);
	// void() cu_zombie_attc9  =[ $attc9,  cu_zombie_attc10 ] {cu_ai_face();}
	QCPP_STATE(87.0f, G->cu_zombie_attc10);
	QCPP_CALL(820956, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:236
void cu_zombie_attc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc10, 2);
	// void() cu_zombie_attc10 =[ $attc10, cu_zombie_attc11 ] {cu_ai_face();}
	QCPP_STATE(88.0f, G->cu_zombie_attc11);
	QCPP_CALL(820959, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:237
void cu_zombie_attc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc11, 2);
	// void() cu_zombie_attc11 =[ $attc11, cu_zombie_attc12 ] {cu_ai_face();}
	QCPP_STATE(89.0f, G->cu_zombie_attc12);
	QCPP_CALL(820962, 0, qct::cu_ai_face);
}

// copper/cu_m_zombie.qc:238
void cu_zombie_attc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_attc12, 2);
	// void() cu_zombie_attc12 =[ $attc12, cu_zombie_run1  ] {cu_ai_face();cu_ZombieFireGrenade('10 14 8');}
	QCPP_STATE(90.0f, G->cu_zombie_run1);
	QCPP_CALL(820965, 0, qct::cu_ai_face);
	QSETV(OFS_PARM0, glm::vec3(10.0f, 14.0f, 8.0f));
	QCPP_CALL(820967, 1, qct::cu_ZombieFireGrenade);
}

// copper/cu_m_zombie.qc:241
void cu_zombie_missile ()
{
	const FnFrame frame (fnum::cu_zombie_missile, 1);
	float cu_r;
	// cu_r = random();
	cu_r = qbi::random();
	// if (cu_r < 0.3)
	if (cu_r < 0.300000012f)
	{
		// cu_zombie_atta1 ();
		qc::cu_zombie_atta1();
		// }
		return;
	}
	// else if (cu_r < 0.6)
	if (cu_r < 0.600000024f)
	{
		// cu_zombie_attb1 ();
		qc::cu_zombie_attb1();
		// }
		return;
	}
	// cu_zombie_attc1 ();
	qc::cu_zombie_attc1();
	// }
}

// copper/cu_m_zombie.qc:263
void cu_zombie_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina1, 7);
	// void() cu_zombie_paina1 =[ $paina1, cu_zombie_paina2 ] {sound (self, cu_CHAN_VOICE, "zombie/z_pain.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(91.0f, G->cu_zombie_paina2);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55620, "zombie/z_pain.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(820987, 5, qct::sound);
}

// copper/cu_m_zombie.qc:264
void cu_zombie_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina2, 3);
	// void() cu_zombie_paina2 =[ $paina2, cu_zombie_paina3 ] {cu_ai_painforward(3);}
	QCPP_STATE(92.0f, G->cu_zombie_paina3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(820991, 1, qct::cu_ai_painforward);
}

// copper/cu_m_zombie.qc:265
void cu_zombie_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina3, 3);
	// void() cu_zombie_paina3 =[ $paina3, cu_zombie_paina4 ] {cu_ai_painforward(1);}
	QCPP_STATE(93.0f, G->cu_zombie_paina4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820995, 1, qct::cu_ai_painforward);
}

// copper/cu_m_zombie.qc:266
void cu_zombie_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina4, 3);
	// void() cu_zombie_paina4 =[ $paina4, cu_zombie_paina5 ] {cu_ai_pain(1);}
	QCPP_STATE(94.0f, G->cu_zombie_paina5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820999, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:267
void cu_zombie_paina5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina5, 3);
	// void() cu_zombie_paina5 =[ $paina5, cu_zombie_paina6 ] {cu_ai_pain(3);}
	QCPP_STATE(95.0f, G->cu_zombie_paina6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(821003, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:268
void cu_zombie_paina6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina6, 3);
	// void() cu_zombie_paina6 =[ $paina6, cu_zombie_paina7 ] {cu_ai_pain(1);}
	QCPP_STATE(96.0f, G->cu_zombie_paina7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821007, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:269
void cu_zombie_paina7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina7, 2);
	// void() cu_zombie_paina7 =[ $paina7, cu_zombie_paina8 ] {}
	QCPP_STATE(97.0f, G->cu_zombie_paina8);
}

// copper/cu_m_zombie.qc:270
void cu_zombie_paina8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina8, 2);
	// void() cu_zombie_paina8 =[ $paina8, cu_zombie_paina9 ] {}
	QCPP_STATE(98.0f, G->cu_zombie_paina9);
}

// copper/cu_m_zombie.qc:271
void cu_zombie_paina9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina9, 2);
	// void() cu_zombie_paina9 =[ $paina9, cu_zombie_paina10 ] {}
	QCPP_STATE(99.0f, G->cu_zombie_paina10);
}

// copper/cu_m_zombie.qc:272
void cu_zombie_paina10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina10, 4);
	const Ent self = game::self ();
	// void() cu_zombie_paina10 =[ $paina10, cu_zombie_paina11 ] {
	QCPP_STATE(100.0f, G->cu_zombie_paina11);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	F(OFS_RETURN) = qc::cu_not(self->cu_customflags, 48.0f);
	self.set (&qfields::cu_customflags, F(OFS_RETURN));
	// }
}

// copper/cu_m_zombie.qc:275
void cu_zombie_paina11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina11, 2);
	// void() cu_zombie_paina11 =[ $paina11, cu_zombie_paina12 ] {}
	QCPP_STATE(101.0f, G->cu_zombie_paina12);
}

// copper/cu_m_zombie.qc:276
void cu_zombie_paina12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paina12, 2);
	// void() cu_zombie_paina12 =[ $paina12, cu_zombie_run1  ] {}
	QCPP_STATE(102.0f, G->cu_zombie_run1);
}

// copper/cu_m_zombie.qc:278
void cu_zombie_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb1, 7);
	// void() cu_zombie_painb1 =[ $painb1, cu_zombie_painb2 ] {sound (self, cu_CHAN_VOICE, "zombie/z_pain1.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(103.0f, G->cu_zombie_painb2);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55621, "zombie/z_pain1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(821032, 5, qct::sound);
}

// copper/cu_m_zombie.qc:279
void cu_zombie_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb2, 3);
	// void() cu_zombie_painb2 =[ $painb2, cu_zombie_painb3 ] {cu_ai_pain(2);}
	QCPP_STATE(104.0f, G->cu_zombie_painb3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(821036, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:280
void cu_zombie_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb3, 3);
	// void() cu_zombie_painb3 =[ $painb3, cu_zombie_painb4 ] {cu_ai_pain(8);}
	QCPP_STATE(105.0f, G->cu_zombie_painb4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(821040, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:281
void cu_zombie_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb4, 3);
	// void() cu_zombie_painb4 =[ $painb4, cu_zombie_painb5 ] {cu_ai_pain(6);}
	QCPP_STATE(106.0f, G->cu_zombie_painb5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(821044, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:282
void cu_zombie_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb5, 3);
	// void() cu_zombie_painb5 =[ $painb5, cu_zombie_painb6 ] {cu_ai_pain(2);}
	QCPP_STATE(107.0f, G->cu_zombie_painb6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(821048, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:283
void cu_zombie_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb6, 2);
	// void() cu_zombie_painb6 =[ $painb6, cu_zombie_painb7 ] {}
	QCPP_STATE(108.0f, G->cu_zombie_painb7);
}

// copper/cu_m_zombie.qc:284
void cu_zombie_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb7, 2);
	// void() cu_zombie_painb7 =[ $painb7, cu_zombie_painb8 ] {}
	QCPP_STATE(109.0f, G->cu_zombie_painb8);
}

// copper/cu_m_zombie.qc:285
void cu_zombie_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb8, 2);
	// void() cu_zombie_painb8 =[ $painb8, cu_zombie_painb9 ] {}
	QCPP_STATE(110.0f, G->cu_zombie_painb9);
}

// copper/cu_m_zombie.qc:286
void cu_zombie_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb9, 7);
	// void() cu_zombie_painb9 =[ $painb9, cu_zombie_painb10 ] {sound (self, cu_CHAN_BODY, "zombie/z_fall.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(111.0f, G->cu_zombie_painb10);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(55622, "zombie/z_fall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(821062, 5, qct::sound);
}

// copper/cu_m_zombie.qc:287
void cu_zombie_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb10, 2);
	// void() cu_zombie_painb10 =[ $painb10, cu_zombie_painb11 ] {}
	QCPP_STATE(112.0f, G->cu_zombie_painb11);
}

// copper/cu_m_zombie.qc:288
void cu_zombie_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb11, 2);
	// void() cu_zombie_painb11 =[ $painb11, cu_zombie_painb12 ] {}
	QCPP_STATE(113.0f, G->cu_zombie_painb12);
}

// copper/cu_m_zombie.qc:289
void cu_zombie_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb12, 2);
	// void() cu_zombie_painb12 =[ $painb12, cu_zombie_painb13 ] {}
	QCPP_STATE(114.0f, G->cu_zombie_painb13);
}

// copper/cu_m_zombie.qc:290
void cu_zombie_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb13, 2);
	// void() cu_zombie_painb13 =[ $painb13, cu_zombie_painb14 ] {}
	QCPP_STATE(115.0f, G->cu_zombie_painb14);
}

// copper/cu_m_zombie.qc:291
void cu_zombie_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb14, 2);
	// void() cu_zombie_painb14 =[ $painb14, cu_zombie_painb15 ] {}
	QCPP_STATE(116.0f, G->cu_zombie_painb15);
}

// copper/cu_m_zombie.qc:292
void cu_zombie_painb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb15, 2);
	// void() cu_zombie_painb15 =[ $painb15, cu_zombie_painb16 ] {}
	QCPP_STATE(117.0f, G->cu_zombie_painb16);
}

// copper/cu_m_zombie.qc:293
void cu_zombie_painb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb16, 2);
	// void() cu_zombie_painb16 =[ $painb16, cu_zombie_painb17 ] {}
	QCPP_STATE(118.0f, G->cu_zombie_painb17);
}

// copper/cu_m_zombie.qc:294
void cu_zombie_painb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb17, 2);
	// void() cu_zombie_painb17 =[ $painb17, cu_zombie_painb18 ] {}
	QCPP_STATE(119.0f, G->cu_zombie_painb18);
}

// copper/cu_m_zombie.qc:295
void cu_zombie_painb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb18, 2);
	// void() cu_zombie_painb18 =[ $painb18, cu_zombie_painb19 ] {}
	QCPP_STATE(120.0f, G->cu_zombie_painb19);
}

// copper/cu_m_zombie.qc:296
void cu_zombie_painb19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb19, 2);
	// void() cu_zombie_painb19 =[ $painb19, cu_zombie_painb20 ] {}
	QCPP_STATE(121.0f, G->cu_zombie_painb20);
}

// copper/cu_m_zombie.qc:297
void cu_zombie_painb20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb20, 2);
	// void() cu_zombie_painb20 =[ $painb20, cu_zombie_painb21 ] {}
	QCPP_STATE(122.0f, G->cu_zombie_painb21);
}

// copper/cu_m_zombie.qc:298
void cu_zombie_painb21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb21, 2);
	// void() cu_zombie_painb21 =[ $painb21, cu_zombie_painb22 ] {}
	QCPP_STATE(123.0f, G->cu_zombie_painb22);
}

// copper/cu_m_zombie.qc:299
void cu_zombie_painb22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb22, 2);
	// void() cu_zombie_painb22 =[ $painb22, cu_zombie_painb23 ] {}
	QCPP_STATE(124.0f, G->cu_zombie_painb23);
}

// copper/cu_m_zombie.qc:300
void cu_zombie_painb23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb23, 2);
	// void() cu_zombie_painb23 =[ $painb23, cu_zombie_painb24 ] {}
	QCPP_STATE(125.0f, G->cu_zombie_painb24);
}

// copper/cu_m_zombie.qc:301
void cu_zombie_painb24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb24, 2);
	// void() cu_zombie_painb24 =[ $painb24, cu_zombie_painb25 ] {}
	QCPP_STATE(126.0f, G->cu_zombie_painb25);
}

// copper/cu_m_zombie.qc:302
void cu_zombie_painb25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb25, 3);
	// void() cu_zombie_painb25 =[ $painb25, cu_zombie_painb26 ] {cu_ai_painforward(1);}
	QCPP_STATE(127.0f, G->cu_zombie_painb26);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821096, 1, qct::cu_ai_painforward);
}

// copper/cu_m_zombie.qc:303
void cu_zombie_painb26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb26, 4);
	const Ent self = game::self ();
	// void() cu_zombie_painb26 =[ $painb26, cu_zombie_painb27 ] {
	QCPP_STATE(128.0f, G->cu_zombie_painb27);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	F(OFS_RETURN) = qc::cu_not(self->cu_customflags, 48.0f);
	self.set (&qfields::cu_customflags, F(OFS_RETURN));
	// }
}

// copper/cu_m_zombie.qc:306
void cu_zombie_painb27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb27, 2);
	// void() cu_zombie_painb27 =[ $painb27, cu_zombie_painb28 ] {}
	QCPP_STATE(129.0f, G->cu_zombie_painb28);
}

// copper/cu_m_zombie.qc:307
void cu_zombie_painb28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painb28, 2);
	// void() cu_zombie_painb28 =[ $painb28, cu_zombie_run1  ] {}
	QCPP_STATE(130.0f, G->cu_zombie_run1);
}

// copper/cu_m_zombie.qc:309
void cu_zombie_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc1, 7);
	// void() cu_zombie_painc1 =[ $painc1, cu_zombie_painc2 ] {sound (self, cu_CHAN_VOICE, "zombie/z_pain1.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(131.0f, G->cu_zombie_painc2);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55621, "zombie/z_pain1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(821115, 5, qct::sound);
}

// copper/cu_m_zombie.qc:310
void cu_zombie_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc2, 2);
	// void() cu_zombie_painc2 =[ $painc2, cu_zombie_painc3 ] {}
	QCPP_STATE(132.0f, G->cu_zombie_painc3);
}

// copper/cu_m_zombie.qc:311
void cu_zombie_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc3, 3);
	// void() cu_zombie_painc3 =[ $painc3, cu_zombie_painc4 ] {cu_ai_pain(3);}
	QCPP_STATE(133.0f, G->cu_zombie_painc4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(821121, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:312
void cu_zombie_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc4, 3);
	// void() cu_zombie_painc4 =[ $painc4, cu_zombie_painc5 ] {cu_ai_pain(1);}
	QCPP_STATE(134.0f, G->cu_zombie_painc5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821125, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:313
void cu_zombie_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc5, 2);
	// void() cu_zombie_painc5 =[ $painc5, cu_zombie_painc6 ] {}
	QCPP_STATE(135.0f, G->cu_zombie_painc6);
}

// copper/cu_m_zombie.qc:314
void cu_zombie_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc6, 2);
	// void() cu_zombie_painc6 =[ $painc6, cu_zombie_painc7 ] {}
	QCPP_STATE(136.0f, G->cu_zombie_painc7);
}

// copper/cu_m_zombie.qc:315
void cu_zombie_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc7, 2);
	// void() cu_zombie_painc7 =[ $painc7, cu_zombie_painc8 ] {}
	QCPP_STATE(137.0f, G->cu_zombie_painc8);
}

// copper/cu_m_zombie.qc:316
void cu_zombie_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc8, 2);
	// void() cu_zombie_painc8 =[ $painc8, cu_zombie_painc9 ] {}
	QCPP_STATE(138.0f, G->cu_zombie_painc9);
}

// copper/cu_m_zombie.qc:317
void cu_zombie_painc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc9, 2);
	// void() cu_zombie_painc9 =[ $painc9, cu_zombie_painc10 ] {}
	QCPP_STATE(139.0f, G->cu_zombie_painc10);
}

// copper/cu_m_zombie.qc:318
void cu_zombie_painc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc10, 2);
	// void() cu_zombie_painc10 =[ $painc10, cu_zombie_painc11 ] {}
	QCPP_STATE(140.0f, G->cu_zombie_painc11);
}

// copper/cu_m_zombie.qc:319
void cu_zombie_painc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc11, 3);
	// void() cu_zombie_painc11 =[ $painc11, cu_zombie_painc12 ] {cu_ai_painforward(1);}
	QCPP_STATE(141.0f, G->cu_zombie_painc12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821141, 1, qct::cu_ai_painforward);
}

// copper/cu_m_zombie.qc:320
void cu_zombie_painc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc12, 3);
	// void() cu_zombie_painc12 =[ $painc12, cu_zombie_painc13 ] {cu_ai_painforward(1);}
	QCPP_STATE(142.0f, G->cu_zombie_painc13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821145, 1, qct::cu_ai_painforward);
}

// copper/cu_m_zombie.qc:321
void cu_zombie_painc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc13, 2);
	// void() cu_zombie_painc13 =[ $painc13, cu_zombie_painc14 ] {}
	QCPP_STATE(143.0f, G->cu_zombie_painc14);
}

// copper/cu_m_zombie.qc:322
void cu_zombie_painc14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc14, 2);
	// void() cu_zombie_painc14 =[ $painc14, cu_zombie_painc15 ] {}
	QCPP_STATE(144.0f, G->cu_zombie_painc15);
}

// copper/cu_m_zombie.qc:323
void cu_zombie_painc15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc15, 2);
	// void() cu_zombie_painc15 =[ $painc15, cu_zombie_painc16 ] {}
	QCPP_STATE(145.0f, G->cu_zombie_painc16);
}

// copper/cu_m_zombie.qc:324
void cu_zombie_painc16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc16, 4);
	const Ent self = game::self ();
	// void() cu_zombie_painc16 =[ $painc16, cu_zombie_painc17 ] {
	QCPP_STATE(146.0f, G->cu_zombie_painc17);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	F(OFS_RETURN) = qc::cu_not(self->cu_customflags, 48.0f);
	self.set (&qfields::cu_customflags, F(OFS_RETURN));
	// }
}

// copper/cu_m_zombie.qc:327
void cu_zombie_painc17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc17, 2);
	// void() cu_zombie_painc17 =[ $painc17, cu_zombie_painc18 ] {}
	QCPP_STATE(147.0f, G->cu_zombie_painc18);
}

// copper/cu_m_zombie.qc:328
void cu_zombie_painc18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_painc18, 2);
	// void() cu_zombie_painc18 =[ $painc18, cu_zombie_run1 ] {}
	QCPP_STATE(148.0f, G->cu_zombie_run1);
}

// copper/cu_m_zombie.qc:330
void cu_zombie_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind1, 7);
	// void() cu_zombie_paind1 =[ $paind1, cu_zombie_paind2 ] {sound (self, cu_CHAN_VOICE, "zombie/z_pain.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(149.0f, G->cu_zombie_paind2);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55620, "zombie/z_pain.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(821170, 5, qct::sound);
}

// copper/cu_m_zombie.qc:331
void cu_zombie_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind2, 2);
	// void() cu_zombie_paind2 =[ $paind2, cu_zombie_paind3 ] {}
	QCPP_STATE(150.0f, G->cu_zombie_paind3);
}

// copper/cu_m_zombie.qc:332
void cu_zombie_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind3, 2);
	// void() cu_zombie_paind3 =[ $paind3, cu_zombie_paind4 ] {}
	QCPP_STATE(151.0f, G->cu_zombie_paind4);
}

// copper/cu_m_zombie.qc:333
void cu_zombie_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind4, 2);
	// void() cu_zombie_paind4 =[ $paind4, cu_zombie_paind5 ] {}
	QCPP_STATE(152.0f, G->cu_zombie_paind5);
}

// copper/cu_m_zombie.qc:334
void cu_zombie_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind5, 2);
	// void() cu_zombie_paind5 =[ $paind5, cu_zombie_paind6 ] {}
	QCPP_STATE(153.0f, G->cu_zombie_paind6);
}

// copper/cu_m_zombie.qc:335
void cu_zombie_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind6, 2);
	// void() cu_zombie_paind6 =[ $paind6, cu_zombie_paind7 ] {}
	QCPP_STATE(154.0f, G->cu_zombie_paind7);
}

// copper/cu_m_zombie.qc:336
void cu_zombie_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind7, 2);
	// void() cu_zombie_paind7 =[ $paind7, cu_zombie_paind8 ] {}
	QCPP_STATE(155.0f, G->cu_zombie_paind8);
}

// copper/cu_m_zombie.qc:337
void cu_zombie_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind8, 2);
	// void() cu_zombie_paind8 =[ $paind8, cu_zombie_paind9 ] {}
	QCPP_STATE(156.0f, G->cu_zombie_paind9);
}

// copper/cu_m_zombie.qc:338
void cu_zombie_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind9, 3);
	// void() cu_zombie_paind9 =[ $paind9, cu_zombie_paind10 ] {cu_ai_pain(1);}
	QCPP_STATE(157.0f, G->cu_zombie_paind10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821188, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:339
void cu_zombie_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind10, 2);
	// void() cu_zombie_paind10 =[ $paind10, cu_zombie_paind11 ] {}
	QCPP_STATE(158.0f, G->cu_zombie_paind11);
}

// copper/cu_m_zombie.qc:340
void cu_zombie_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind11, 4);
	const Ent self = game::self ();
	// void() cu_zombie_paind11 =[ $paind11, cu_zombie_paind12 ] {
	QCPP_STATE(159.0f, G->cu_zombie_paind12);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	F(OFS_RETURN) = qc::cu_not(self->cu_customflags, 48.0f);
	self.set (&qfields::cu_customflags, F(OFS_RETURN));
	// }
}

// copper/cu_m_zombie.qc:343
void cu_zombie_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind12, 2);
	// void() cu_zombie_paind12 =[ $paind12, cu_zombie_paind13 ] {}
	QCPP_STATE(160.0f, G->cu_zombie_paind13);
}

// copper/cu_m_zombie.qc:344
void cu_zombie_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paind13, 2);
	// void() cu_zombie_paind13 =[ $paind13, cu_zombie_run1 ] {}
	QCPP_STATE(161.0f, G->cu_zombie_run1);
}

// copper/cu_m_zombie.qc:350
float cu_zombie_forget (int cu_lay, int cu_getup)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_forget, 4);
	// if (self.enemy.classname != "player")
	if (QI(QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"))))
	{
		// if (self.cu_oldenemy.classname == "player")
		if (QCPP_SEQ(E(E(G->self)->cu_oldenemy)->classname, QSTR(53483, "player")))
		{
			// self.enemy = self.cu_oldenemy;
			game::self ().set (&qfields::enemy, E(G->self)->cu_oldenemy);
			// self.goalentity = self.enemy;
			game::self ().set (&qfields::goalentity, E(G->self)->enemy);
			// self.ideal_yaw = cu_enemy_yaw();
			F(OFS_RETURN) = qc::cu_enemy_yaw();
			game::self ().set (&qfields::ideal_yaw, F(OFS_RETURN));
			// else
			// self.enemy = world;
		}
		else
		{
			game::self ().set (&qfields::enemy, G->world);
			// self.cu_oldenemy = world;
		}
		game::self ().set (&qfields::cu_oldenemy, G->world);
	}
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// self.cu_th_stand = cu_lay;
		game::self ().set (&qfields::cu_th_stand, game::Fn (cu_lay));
		// self.cu_th_run = cu_getup;
		game::self ().set (&qfields::cu_th_run, game::Fn (cu_getup));
		// cu_lay();
		QCALLD(cu_lay);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_zombie.qc:377
void cu_zombie_paine1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine1, 11);
	const Ent self = game::self ();
	// void() cu_zombie_paine1 =[ $paine1, cu_zombie_paine2 ] {
	QCPP_STATE(162.0f, G->cu_zombie_paine2);
	// self.cu_customflags = self.cu_customflags | cu_CFL_KNOCKEDDOWN;
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->FL_MONSTER_));
	// sound (self, cu_CHAN_VOICE, "zombie/z_pain.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55620, "zombie/z_pain.wav"), 1.0f, G->TRUE_);
	// }
}

// copper/cu_m_zombie.qc:381
void cu_zombie_paine2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine2, 3);
	// void() cu_zombie_paine2 =[ $paine2, cu_zombie_paine3 ] {cu_ai_pain(8);}
	QCPP_STATE(163.0f, G->cu_zombie_paine3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(821248, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:382
void cu_zombie_paine3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine3, 3);
	// void() cu_zombie_paine3 =[ $paine3, cu_zombie_paine4 ] {cu_ai_pain(5);}
	QCPP_STATE(164.0f, G->cu_zombie_paine4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(821252, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:383
void cu_zombie_paine4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine4, 3);
	// void() cu_zombie_paine4 =[ $paine4, cu_zombie_paine5 ] {cu_ai_pain(3);}
	QCPP_STATE(165.0f, G->cu_zombie_paine5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(821256, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:384
void cu_zombie_paine5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine5, 3);
	// void() cu_zombie_paine5 =[ $paine5, cu_zombie_paine6 ] {cu_ai_pain(1);}
	QCPP_STATE(166.0f, G->cu_zombie_paine6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821260, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:385
void cu_zombie_paine6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine6, 3);
	// void() cu_zombie_paine6 =[ $paine6, cu_zombie_paine7 ] {cu_ai_pain(2);}
	QCPP_STATE(167.0f, G->cu_zombie_paine7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(821264, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:386
void cu_zombie_paine7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine7, 3);
	const Ent self = game::self ();
	// void() cu_zombie_paine7 =[ $paine7, cu_zombie_paine8 ] {cu_ai_pain(1);self.solid = cu_SOLID_NOT;}
	QCPP_STATE(168.0f, G->cu_zombie_paine8);
	qc::cu_ai_pain(1.0f);
	self.set (&qfields::solid, 0.0f);
}

// copper/cu_m_zombie.qc:387
void cu_zombie_paine8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine8, 3);
	// void() cu_zombie_paine8 =[ $paine8, cu_zombie_paine9 ] {cu_ai_pain(1);}
	QCPP_STATE(169.0f, G->cu_zombie_paine9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821274, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:388
void cu_zombie_paine9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine9, 3);
	// void() cu_zombie_paine9 =[ $paine9, cu_zombie_paine10 ] {cu_ai_pain(2);}
	QCPP_STATE(170.0f, G->cu_zombie_paine10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(821278, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:389
void cu_zombie_paine10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine10, 7);
	// void() cu_zombie_paine10 =[ $paine10, cu_zombie_paine11 ] {
	QCPP_STATE(171.0f, G->cu_zombie_paine11);
	// sound (self, cu_CHAN_BODY, "zombie/z_fall.wav", 1, cu_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(55622, "zombie/z_fall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(821286, 5, qct::sound);
	// }
}

// copper/cu_m_zombie.qc:392
void cu_zombie_paine11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine11, 2);
	// void() cu_zombie_paine11 =[ $paine11, cu_zombie_paine12 ] {}
	QCPP_STATE(172.0f, G->cu_zombie_paine12);
}

// copper/cu_m_zombie.qc:393
void cu_zombie_paine12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine12, 7);
	const Ent self = game::self ();
	// void() cu_zombie_paine12 =[ $paine12, cu_zombie_paine13 ] {
	QCPP_STATE(173.0f, G->cu_zombie_paine13);
	// self.nextthink = time + 5;
	self.set (&qfields::nextthink, G->time + 5.0f);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// }
}

// copper/cu_m_zombie.qc:397
void cu_zombie_paine13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine13, 6);
	int t0;
	// void() cu_zombie_paine13 =[ $paine13, cu_zombie_paine14 ]{
	QCPP_STATE(174.0f, G->cu_zombie_paine14);
	// self.health = 60;
	game::self ().set (&qfields::health, 60.0f);
	// if (cu_zombie_forget(cu_zombie_layidle, cu_zombie_paine13)) // don't get up for infights
	t0 = QI(qc::cu_zombie_forget(G->cu_zombie_layidle.num (), G->cu_zombie_paine13.num ()) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// cu_zombie_try_stand(cu_zombie_paine12); // see if ok to stand up
	qc::cu_zombie_try_stand(G->cu_zombie_paine12.num ());
	// self.cu_think1 = cu_zombie_run1;
	game::self ().set (&qfields::cu_think1, G->cu_zombie_run1);
	// }
}

// copper/cu_m_zombie.qc:404
void cu_zombie_paine14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine14, 2);
	// void() cu_zombie_paine14 =[ $paine14, cu_zombie_paine15 ] {}
	QCPP_STATE(175.0f, G->cu_zombie_paine15);
}

// copper/cu_m_zombie.qc:405
void cu_zombie_paine15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine15, 8);
	const Ent self = game::self ();
	// void() cu_zombie_paine15 =[ $paine15, cu_zombie_paine16 ] {
	QCPP_STATE(176.0f, G->cu_zombie_paine16);
	// self.cu_th_stand = cu_zombie_stand1;
	self.set (&qfields::cu_th_stand, G->cu_zombie_stand1);
	// self.cu_th_walk = cu_zombie_walk1;
	self.set (&qfields::cu_th_walk, G->cu_zombie_walk1);
	// self.cu_th_run = cu_zombie_run1;
	self.set (&qfields::cu_th_run, G->cu_zombie_run1);
	// }
}

// copper/cu_m_zombie.qc:410
void cu_zombie_paine16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine16, 2);
	// void() cu_zombie_paine16 =[ $paine16, cu_zombie_paine17 ] {}
	QCPP_STATE(177.0f, G->cu_zombie_paine17);
}

// copper/cu_m_zombie.qc:411
void cu_zombie_paine17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine17, 2);
	// void() cu_zombie_paine17 =[ $paine17, cu_zombie_paine18 ] {}
	QCPP_STATE(178.0f, G->cu_zombie_paine18);
}

// copper/cu_m_zombie.qc:412
void cu_zombie_paine18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine18, 2);
	// void() cu_zombie_paine18 =[ $paine18, cu_zombie_paine19 ] {}
	QCPP_STATE(179.0f, G->cu_zombie_paine19);
}

// copper/cu_m_zombie.qc:413
void cu_zombie_paine19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine19, 2);
	// void() cu_zombie_paine19 =[ $paine19, cu_zombie_paine20 ] {}
	QCPP_STATE(180.0f, G->cu_zombie_paine20);
}

// copper/cu_m_zombie.qc:414
void cu_zombie_paine20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine20, 2);
	// void() cu_zombie_paine20 =[ $paine20, cu_zombie_paine21 ] {}
	QCPP_STATE(181.0f, G->cu_zombie_paine21);
}

// copper/cu_m_zombie.qc:415
void cu_zombie_paine21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine21, 2);
	// void() cu_zombie_paine21 =[ $paine21, cu_zombie_paine22 ] {}
	QCPP_STATE(182.0f, G->cu_zombie_paine22);
}

// copper/cu_m_zombie.qc:416
void cu_zombie_paine22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine22, 2);
	// void() cu_zombie_paine22 =[ $paine22, cu_zombie_paine23 ] {}
	QCPP_STATE(183.0f, G->cu_zombie_paine23);
}

// copper/cu_m_zombie.qc:417
void cu_zombie_paine23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine23, 2);
	// void() cu_zombie_paine23 =[ $paine23, cu_zombie_paine24 ] {}
	QCPP_STATE(184.0f, G->cu_zombie_paine24);
}

// copper/cu_m_zombie.qc:418
void cu_zombie_paine24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine24, 2);
	// void() cu_zombie_paine24 =[ $paine24, cu_zombie_paine25 ] {}
	QCPP_STATE(185.0f, G->cu_zombie_paine25);
}

// copper/cu_m_zombie.qc:419
void cu_zombie_paine25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine25, 3);
	// void() cu_zombie_paine25 =[ $paine25, cu_zombie_paine26 ] {cu_ai_painforward(5);}
	QCPP_STATE(186.0f, G->cu_zombie_paine26);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(821341, 1, qct::cu_ai_painforward);
}

// copper/cu_m_zombie.qc:420
void cu_zombie_paine26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine26, 3);
	// void() cu_zombie_paine26 =[ $paine26, cu_zombie_paine27 ] {cu_ai_painforward(3);}
	QCPP_STATE(187.0f, G->cu_zombie_paine27);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(821345, 1, qct::cu_ai_painforward);
}

// copper/cu_m_zombie.qc:421
void cu_zombie_paine27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine27, 3);
	const Ent self = game::self ();
	// void() cu_zombie_paine27 =[ $paine27, cu_zombie_paine28 ] {cu_ai_painforward(1);
	QCPP_STATE(188.0f, G->cu_zombie_paine28);
	qc::cu_ai_painforward(1.0f);
	// self.spawnflags = cu_not(self.spawnflags, cu_SPAWN_LYING); // clear lying spawnflag
	F(OFS_RETURN) = qc::cu_not(self->spawnflags, G->VR_ATT_DAGGER_);
	self.set (&qfields::spawnflags, F(OFS_RETURN));
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	F(OFS_RETURN) = qc::cu_not(self->cu_customflags, 48.0f);
	self.set (&qfields::cu_customflags, F(OFS_RETURN));
	// }
}

// copper/cu_m_zombie.qc:425
void cu_zombie_paine28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine28, 3);
	// void() cu_zombie_paine28 =[ $paine28, cu_zombie_paine29 ] {cu_ai_pain(1);}
	QCPP_STATE(189.0f, G->cu_zombie_paine29);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821363, 1, qct::cu_ai_pain);
}

// copper/cu_m_zombie.qc:426
void cu_zombie_paine29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine29, 2);
	// void() cu_zombie_paine29 =[ $paine29, cu_zombie_paine30 ] {}
	QCPP_STATE(190.0f, G->cu_zombie_paine30);
}

// copper/cu_m_zombie.qc:427
void cu_zombie_paine30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_paine30, 3);
	const Ent self = game::self ();
	// void() cu_zombie_paine30 =[ $paine30, cu_zombie_run1  ] {cu_ai_attack_finished (1); self.think = self.cu_think1;}
	QCPP_STATE(191.0f, G->cu_zombie_run1);
	qc::cu_ai_attack_finished(1.0f);
	self.set (&qfields::think, self->cu_think1);
}

// copper/cu_m_zombie.qc:430
void cu_zombie_try_stand (int cu_giveup)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_try_stand, 3);
	const Ent self = game::self ();
	float t0;
	// if (time > self.cu_show_hostile)
	if (G->time > self->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->TRUE_);
	}
	// self.solid = cu_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// if (!walkmove (0, 0))
	t0 = QBUILTINF(qb::walkmove, 0.0f, 0.0f);
	if (!QI(t0))
	{
		// self.think = cu_giveup;
		self.set (&qfields::think, game::Fn (cu_giveup));
		// self.solid = cu_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
	}
	// }
}

// copper/cu_m_zombie.qc:442
void cu_zombie_layidle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_layidle, 2);
	// void() cu_zombie_layidle =[ $paine12, cu_zombie_layidle ] {
	QCPP_STATE(173.0f, G->cu_zombie_layidle);
	// cu_ai_stand();
	qc::cu_ai_stand();
	// self.cu_customflags = self.cu_customflags | (cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	game::self ().set (&qfields::cu_customflags, (float)((int)E(G->self)->cu_customflags | (int)48.0f));
	// self.solid = cu_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// }
}

// copper/cu_m_zombie.qc:448
void cu_zombie_getup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_getup, 9);
	const Ent self = game::self ();
	// void() cu_zombie_getup =[ $paine12, cu_zombie_paine13 ]{
	QCPP_STATE(173.0f, G->cu_zombie_paine13);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// self.cu_customflags = self.cu_customflags | (cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)48.0f));
	// cu_zombie_try_stand(cu_zombie_paine12);
	qc::cu_zombie_try_stand(G->cu_zombie_paine12.num ());
	// self.cu_dmgtime = time + 1.5;
	self.set (&qfields::cu_dmgtime, G->time + 1.5f);
	// }
}

// copper/cu_m_zombie.qc:455
void cu_zombie_getupw ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_getupw, 5);
	const Ent self = game::self ();
	// void() cu_zombie_getupw =[ $paine13, cu_zombie_paine14 ]{
	QCPP_STATE(174.0f, G->cu_zombie_paine14);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// cu_zombie_try_stand(cu_zombie_getupw); // see if ok to stand up
	qc::cu_zombie_try_stand(G->cu_zombie_getupw.num ());
	// self.cu_customflags = self.cu_customflags | (cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)48.0f));
	// self.cu_think1 = cu_zombie_walk1;
	self.set (&qfields::cu_think1, G->cu_zombie_walk1);
	// self.cu_dmgtime = time + 1.5;
	self.set (&qfields::cu_dmgtime, G->time + 1.5f);
	// }
}

// copper/cu_m_zombie.qc:468
void cu_zombie_knockdown (int cu_zom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_knockdown, 5);
	int cu_oself;
	// cu_oself = self;
	cu_oself = G->self.ofs ();
	// self = cu_zom;
	G->self = Ent (cu_zom);
	// if (self.cu_pain_finished < time)
	if (E(G->self)->cu_pain_finished < G->time)
	{
		// self.cu_pain_finished = time + 0.1;
		game::self ().set (&qfields::cu_pain_finished, G->time + 0.100000001f);
	}
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	game::self ().set (&qfields::cu_customflags, F(OFS_RETURN));
	// self.cu_th_pain(cu_oself, 50);
	QCALLD(E(G->self)->cu_th_pain, cu_oself, 50.0f);
	// self = cu_oself;
	G->self = Ent (cu_oself);
	// }
}

// copper/cu_m_zombie.qc:501
void cu_zombie_pain (int, float cu_take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_pain, 4);
	const Ent self = game::self ();
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_r;
	int t0;
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// if (cu_take < 9)
	if (cu_take < 9.0f)
	{
		// return;
		return;
	}
	// if (self.cu_customflags & cu_CFL_KNOCKEDDOWN )
	if ((float)((int)self->cu_customflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// return;
		return;
	}
	// if (cu_take >= 25 || self.cu_pain_finished > time)
	t0 = QI(cu_take >= 25.0f);
	if (!t0)
	{
		t1 = self->cu_pain_finished > G->time;
	}
	if (QF(t0) || t1)
	{
		// self.health = 60;
		self.set (&qfields::health, 60.0f);
		// cu_zombie_paine1();
		qc::cu_zombie_paine1();
		// return;
		return;
	}
	// if (self.cu_customflags & cu_CFL_INPAIN )
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.cu_pain_finished = time + 3;
		self.set (&qfields::cu_pain_finished, G->time + 3.0f);
		// return;
		return;
	}
	// self.cu_customflags = self.cu_customflags | cu_CFL_INPAIN;
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// cu_r = random();
	cu_r = qbi::random();
	// if (cu_r < 0.25)
	if (cu_r < 0.25f)
	{
		// cu_zombie_paina1 ();
		qc::cu_zombie_paina1();
		// }
		return;
	}
	// else if (cu_r <  0.5)
	if (cu_r < 0.5f)
	{
		// cu_zombie_painb1 ();
		qc::cu_zombie_painb1();
		// }
		return;
	}
	// else if (cu_r <  0.75)
	if (cu_r < 0.75f)
	{
		// cu_zombie_painc1 ();
		qc::cu_zombie_painc1();
		// }
		return;
	}
	// cu_zombie_paind1 ();
	qc::cu_zombie_paind1();
	// }
}

// copper/cu_m_zombie.qc:541
void cu_zombie_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_die, 6);
	const Ent self = game::self ();
	float t0;
	int t1;
	// sound (self, cu_CHAN_VOICE, "zombie/z_gib.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55619, "zombie/z_gib.wav"), 1.0f, G->TRUE_);
	// if (self.cu_customflags & cu_CFL_RETURNED)
	if ((float)((int)self->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_GibSpray (VR_ModelOr("progs/h_zombnm.mdl", "progs/h_zombie.mdl"), self.health);
		I(OFS_RETURN) = qc::VR_ModelOr(QSTR(76070, "progs/h_zombnm.mdl"), QSTR(53720, "progs/h_zombie.mdl"));
		qc::cu_GibSpray(QI(F(OFS_RETURN)), self->health);
		// else
		// cu_GibSpray ("progs/h_zombie.mdl", self.health);
	}
	else
	{
		qc::cu_GibSpray(QSTR(53720, "progs/h_zombie.mdl"), self->health);
		// if (cu_skill != 3) return;
	}
	if (G->cu_skill != 3.0f)
	{
		return;
	}
	// if (self.cu_customflags & cu_CFL_RETURNED)
	if ((float)((int)self->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		// self.flags = cu_not(self.flags, cu_FL_MONSTER);
		F(OFS_RETURN) = qc::cu_not(self->flags, G->FL_MONSTER_);
		self.set (&qfields::flags, F(OFS_RETURN));
		// else
		// self.cu_customflags |= cu_CFL_RETURNED; // remember not to count this as a kill again
	}
	else
	{
		self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->TRUE_));
		// self.think = cu_zombie_return;
	}
	self.set (&qfields::think, G->cu_zombie_return);
	// if (cu_has_quad(cu_activator))
	t0 = qc::cu_has_quad(G->cu_activator.ofs ()) != 0.0f;
	if (QI(t0))
	{
		// self.cu_cnt += 2; // quads kill zombies hard enough to keep them away for a minute or two
		self.set (&qfields::cu_cnt, self->cu_cnt + 2.0f);
	}
	// 5 + // initial min
	t0 = G->time + 5.0f;
	// random() * 3 + // randomness on initial min
	t1 = QI(qbi::random() * 3.0f);
	t0 = t0 + QF(t1);
	// (1 + random() + random()) * 15 * self.cu_cnt; // escalating buffer
	t1 = QI(1.0f + qbi::random());
	t1 = QI(QF(t1) + qbi::random());
	t0 = t0 + ((QF(t1) * 15.0f) * self->cu_cnt);
	self.set (&qfields::nextthink, t0);
	// }
}

// copper/cu_m_zombie.qc:569
void cu_zombie_return ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_return, 2);
	float cu_pc, t0, t1;
	glm::vec3 cu_org;
	// cu_pc = pointcontents(self.origin);
	cu_pc = QBUILTINF(qb::pointcontents, E(G->self)->origin);
	// if (cu_pc == cu_CONTENT_SOLID || cu_pc == cu_CONTENT_LAVA || cu_pc == cu_CONTENT_SKY)
	t0 = (cu_pc == G->CONTENT_SOLID_) || (cu_pc == G->CONTENT_LAVA_);
	if (t0 || (cu_pc == G->CONTENT_SKY_))
	{
		// return; // in something
		return;
	}
	// self.cu_customflags |= cu_CFL_OMNIVISION;
	game::self ().set (&qfields::cu_customflags, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	// if (self.velocity != '0 0 0' || cu_has_invis(self.enemy))
	if (qvne(E(G->self)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)) || qc::cu_has_invis(QI(E(G->self)->enemy.bits ())))
	{
		// self.nextthink = time + 5;
		game::self ().set (&qfields::nextthink, G->time + 5.0f);
		// return;
		return;
	}
	// self.cu_cnt += 1;
	game::self ().set (&qfields::cu_cnt, E(G->self)->cu_cnt + 1.0f);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setorigin(self,self.origin + '0 0 25');
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 25.0f));
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.movetype = cu_MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (walkmove(0,0))
	t0 = QBUILTINF(qb::walkmove, 0.0f, 0.0f) != 0.0f;
	if (QI(t0))
	{
		// self.deadflag = 0;
		game::self ().set (&qfields::deadflag, 0.0f);
		// self.spawnflags |= cu_SPAWN_LYING;
		game::self ().set (&qfields::spawnflags, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
		// self.flags |= cu_FL_MONSTER;
		t1 = QF(QCPP_ADDRESS(G->self, fld::flags, 821620));
		QCPP_STOREP(QI(t1), QI((float)((int)E(G->self)->flags | (int)G->FL_MONSTER_)));
		// if (!cu_alive(self.enemy) || self.enemy.classname != "player")
		if (!qc::cu_alive(QI(E(G->self)->enemy.bits ())) || QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player")))
		{
			// self.enemy = world;
			game::self ().set (&qfields::enemy, G->world);
		}
		// self.avelocity = cu_VEC_ORIGIN;
		game::self ().set (&qfields::avelocity, G->VEC_ORIGIN_);
		// cu_org = self.origin - '0 0 16';
		cu_org = E(G->self)->origin - glm::vec3(0.0f, 0.0f, 16.0f);
		// particle(cu_org, '8 8 0', 73, 16);
		QBUILTIN(qb::particle, cu_org, glm::vec3(8.0f, 8.0f, 0.0f), 73.0f, 16.0f);
		// particle(cu_org, '8 -8 0', 73, 16);
		QBUILTIN(qb::particle, cu_org, glm::vec3(8.0f, -8.0f, 0.0f), 73.0f, 16.0f);
		// particle(cu_org, '-8 8 0', 73, 16);
		QBUILTIN(qb::particle, cu_org, glm::vec3(-8.0f, 8.0f, 0.0f), 73.0f, 16.0f);
		// particle(cu_org, '-8 -8 0', 73, 16);
		QBUILTIN(qb::particle, cu_org, glm::vec3(-8.0f, -8.0f, 0.0f), 73.0f, 16.0f);
		// sound (self, cu_CHAN_BODY, "zombie/z_res.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(76071, "zombie/z_res.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// self.angles_y = cu_anglemod(self.angles_y);
		F(OFS_RETURN) = qc::cu_anglemod(E(G->self)->angles.y);
		QSETF(G->self, fld::angles_y, 821665, F(OFS_RETURN));
		// cu_monster_zombie_spawn();
		qc::cu_monster_zombie_spawn();
		// setmodel (self, VR_ModelOr("progs/zombienm.mdl", "progs/zombie.mdl"));
		I(OFS_RETURN) = qc::VR_ModelOr(QSTR(76072, "progs/zombienm.mdl"), QSTR(55615, "progs/zombie.mdl"));
		QBUILTIN(qb::setmodel, G->self, F(OFS_RETURN));
		// setsize (self, '-16 -16 -24', '16 16 40');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
		// return;
		return;
	}
	// dprint ("zreturn in wall at: ");
	QBUILTIN(qb::dprint, QSTR(76073, "zreturn in wall at: "));
	// dprint (vtos(self.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
	// dprint ("\n");
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// self.solid = cu_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = cu_MOVETYPE_BOUNCE;
	game::self ().set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// setsize (self, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// setorigin(self,self.origin - '0 0 25');
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 25.0f));
	// if (self.cu_cnt >= 10)
	if (E(G->self)->cu_cnt >= 10.0f)
	{
		// return;
		return;
	}
	// self.nextthink = time + self.cu_cnt;
	game::self ().set (&qfields::nextthink, G->time + E(G->self)->cu_cnt);
	// }
}

// copper/cu_m_zombie.qc:635
float cu_zombie_crucifix ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_crucifix, 7);
	const Ent self = game::self ();
	float cu_lowflags, cu_hiflags;
	// cu_lowflags = self.spawnflags & 15;
	cu_lowflags = (float)((int)self->spawnflags & (int)15.0f);
	// cu_hiflags = self.spawnflags - cu_lowflags;
	cu_hiflags = self->spawnflags - cu_lowflags;
	// if (cu_lowflags & cu_SPAWN_CRUCIFIEDX)
	if ((float)((int)cu_lowflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_hiflags |= cu_SPAWN_CRUCIFIED;
		cu_hiflags = (float)((int)cu_hiflags | (int)G->FL_FORCEGRABBABLE_);
	}
	// cu_lowflags = floor((cu_lowflags / 2) + 0.5);
	cu_lowflags = qbi::floor((cu_lowflags / 2.0f) + 0.5f);
	// self.spawnflags = cu_lowflags + cu_hiflags;
	self.set (&qfields::spawnflags, cu_lowflags + cu_hiflags);
	// return (self.spawnflags & cu_SPAWN_CRUCIFIED);
	return (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
}

// copper/cu_m_zombie.qc:652
void cu_monster_zombie_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_zombie_spawn, 9);
	// self.classname = "monster_zombie";
	game::self ().set (&qfields::classname, game::Str (QSTR(53635, "monster_zombie")));
	// self.cu_type = "zombie";
	game::self ().set (&qfields::cu_type, game::Str (QSTR(55627, "zombie")));
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/zombie.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55615, "progs/zombie.mdl"));
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "joins the Zombies";
		game::self ().set (&qfields::deathtype, game::Str (QSTR(76074, "joins the Zombies")));
	}
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// if (self.spawnflags & cu_SPAWN_CRUCIFIED)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
	{
		// self.movetype = cu_MOVETYPE_NONE;
		game::self ().set (&qfields::movetype, 0.0f);
		// self.use = cu_zombie_die;
		game::self ().set (&qfields::use, G->cu_zombie_die);
		// cu_zombie_cruc1 ();
		qc::cu_zombie_cruc1();
		// }
		return;
	}
	// self.health = 60;
	game::self ().set (&qfields::health, 60.0f);
	// if (self.spawnflags & cu_SPAWN_LYING) // lying in wait flag for zombehs
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.cu_th_stand = cu_zombie_layidle;
		game::self ().set (&qfields::cu_th_stand, G->cu_zombie_layidle);
		// self.cu_th_walk = cu_zombie_getupw;
		game::self ().set (&qfields::cu_th_walk, G->cu_zombie_getupw);
		// self.cu_th_run = cu_zombie_getup;
		game::self ().set (&qfields::cu_th_run, G->cu_zombie_getup);
		// self.frame = $paine12; // don't display frame 1 in the split second before first think
		game::self ().set (&qfields::frame, 173.0f);
		// else
		// self.cu_th_stand = cu_zombie_stand1;
	}
	else
	{
		game::self ().set (&qfields::cu_th_stand, G->cu_zombie_stand1);
		// self.cu_th_walk = cu_zombie_walk1;
		game::self ().set (&qfields::cu_th_walk, G->cu_zombie_walk1);
		// self.cu_th_run = cu_zombie_run1;
		game::self ().set (&qfields::cu_th_run, G->cu_zombie_run1);
		// self.cu_th_pain = cu_zombie_pain;
	}
	game::self ().set (&qfields::cu_th_pain, G->cu_zombie_pain);
	// self.cu_th_die = cu_zombie_die;
	game::self ().set (&qfields::cu_th_die, G->cu_zombie_die);
	// self.cu_th_missile = cu_zombie_missile;
	game::self ().set (&qfields::cu_th_missile, G->cu_zombie_missile);
	// self.cu_th_checkattack = cu_CheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_CheckAttack);
	// self.skin = 0;
	game::self ().set (&qfields::skin, 0.0f);
	// cu_walkmonster_start();
	qc::cu_walkmonster_start();
	// }
}

// copper/cu_m_zombie.qc:698
void cu_monster_zombie_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_zombie_spawner, 2);
	// void() cu_monster_zombie_spawner = {cu_mon_spawner_use(cu_monster_zombie_spawn);}
	I(OFS_PARM0) = G->cu_monster_zombie_spawn.num ();
	QCPP_CALL(821789, 1, qct::cu_mon_spawner_use);
}

/*cu:QUAKED monster_zombie (1 0 0) (-16 -16 -24) (16 16 32) CRUCIFIED AMBUSH LYING ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Zombie, 60 health points.  If crucified, stick the bounding box back 12 pixels into the wall to look right.

Flags:
"crucified" stick the bounding box 12 pixels back into a wall to look right.
"ambush" only wake up on seeing the player, not another monster getting angry
"lying" will spawn knocked down and will get up when awakened - good for hiding in water

"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_zombie.qc:730
void cu_monster_zombie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_zombie, 1);
	float cu_crux, t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// float cu_crux = cu_zombie_crucifix();
	cu_crux = qc::cu_zombie_crucifix();
	// if (!cu_crux)
	if (!QI(cu_crux))
	{
		// if (cu_nomonster()) return;
		t0 = qc::cu_nomonster() != 0.0f;
		if (QI(t0))
		{
			return;
		}
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			return;
		}
		// precache_model ("progs/zombie.mdl");
	}
	QBUILTIN(qb::precache_model, QSTR(55615, "progs/zombie.mdl"));
	// precache_model (VR_ModelOr("progs/zombienm.mdl", "progs/zombie.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(76072, "progs/zombienm.mdl"), QSTR(55615, "progs/zombie.mdl"))));
	// precache_model ("progs/h_zombie.mdl");
	QBUILTIN(qb::precache_model, QSTR(53720, "progs/h_zombie.mdl"));
	// precache_model (VR_ModelOr("progs/h_zombnm.mdl", "progs/h_zombie.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(76070, "progs/h_zombnm.mdl"), QSTR(53720, "progs/h_zombie.mdl"))));
	// precache_model ("progs/zom_gib.mdl");
	QBUILTIN(qb::precache_model, QSTR(55616, "progs/zom_gib.mdl"));
	// precache_sound ("zombie/z_idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(53636, "zombie/z_idle.wav"));
	// precache_sound ("zombie/z_idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55617, "zombie/z_idle1.wav"));
	// precache_sound ("zombie/z_shot1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55618, "zombie/z_shot1.wav"));
	// precache_sound ("zombie/z_gib.wav");
	QBUILTIN(qb::precache_sound, QSTR(55619, "zombie/z_gib.wav"));
	// precache_sound ("zombie/z_pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(55620, "zombie/z_pain.wav"));
	// precache_sound ("zombie/z_pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55621, "zombie/z_pain1.wav"));
	// precache_sound ("zombie/z_fall.wav");
	QBUILTIN(qb::precache_sound, QSTR(55622, "zombie/z_fall.wav"));
	// precache_sound ("zombie/z_miss.wav");
	QBUILTIN(qb::precache_sound, QSTR(55197, "zombie/z_miss.wav"));
	// precache_sound ("zombie/z_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// cu_precache_sound3 ("zombie/z_res.wav");
	qc::cu_precache_sound3(QSTR(76071, "zombie/z_res.wav"));
	// precache_sound ("zombie/idle_w2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55624, "zombie/idle_w2.wav"));
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.cu_type = "zombie";
	game::self ().set (&qfields::cu_type, game::Str (QSTR(55627, "zombie")));
	// if ( !cu_crux )
	if (!QI(cu_crux))
	{
		// if ( cu_monster_spawnsetup( cu_monster_zombie_spawner ) ) return;
		t0 = qc::cu_monster_spawnsetup(G->cu_monster_zombie_spawner.num ()) != 0.0f;
		if (QI(t0))
		{
			return;
		}
		// cu_addmonster(1);
		qc::cu_addmonster(1.0f);
	}
	// cu_monster_zombie_spawn();
	qc::cu_monster_zombie_spawn();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_zombie_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand1 ();
	QCPP_DONEG();
}
void cu_zombie_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand2 ();
	QCPP_DONEG();
}
void cu_zombie_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand3 ();
	QCPP_DONEG();
}
void cu_zombie_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand4 ();
	QCPP_DONEG();
}
void cu_zombie_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand5 ();
	QCPP_DONEG();
}
void cu_zombie_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand6 ();
	QCPP_DONEG();
}
void cu_zombie_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand7 ();
	QCPP_DONEG();
}
void cu_zombie_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand8 ();
	QCPP_DONEG();
}
void cu_zombie_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand9 ();
	QCPP_DONEG();
}
void cu_zombie_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand10 ();
	QCPP_DONEG();
}
void cu_zombie_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand11 ();
	QCPP_DONEG();
}
void cu_zombie_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand12 ();
	QCPP_DONEG();
}
void cu_zombie_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand13 ();
	QCPP_DONEG();
}
void cu_zombie_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand14 ();
	QCPP_DONEG();
}
void cu_zombie_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand15 ();
	QCPP_DONEG();
}
void cu_zombie_cruc1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc1 ();
	QCPP_DONEG();
}
void cu_zombie_cruc2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc2 ();
	QCPP_DONEG();
}
void cu_zombie_cruc3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc3 ();
	QCPP_DONEG();
}
void cu_zombie_cruc4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc4 ();
	QCPP_DONEG();
}
void cu_zombie_cruc5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc5 ();
	QCPP_DONEG();
}
void cu_zombie_cruc6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc6 ();
	QCPP_DONEG();
}
void cu_zombie_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk1 ();
	QCPP_DONEG();
}
void cu_zombie_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk2 ();
	QCPP_DONEG();
}
void cu_zombie_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk3 ();
	QCPP_DONEG();
}
void cu_zombie_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk4 ();
	QCPP_DONEG();
}
void cu_zombie_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk5 ();
	QCPP_DONEG();
}
void cu_zombie_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk6 ();
	QCPP_DONEG();
}
void cu_zombie_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk7 ();
	QCPP_DONEG();
}
void cu_zombie_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk8 ();
	QCPP_DONEG();
}
void cu_zombie_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk9 ();
	QCPP_DONEG();
}
void cu_zombie_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk10 ();
	QCPP_DONEG();
}
void cu_zombie_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk11 ();
	QCPP_DONEG();
}
void cu_zombie_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk12 ();
	QCPP_DONEG();
}
void cu_zombie_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk13 ();
	QCPP_DONEG();
}
void cu_zombie_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk14 ();
	QCPP_DONEG();
}
void cu_zombie_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk15 ();
	QCPP_DONEG();
}
void cu_zombie_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk16 ();
	QCPP_DONEG();
}
void cu_zombie_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk17 ();
	QCPP_DONEG();
}
void cu_zombie_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk18 ();
	QCPP_DONEG();
}
void cu_zombie_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk19 ();
	QCPP_DONEG();
}
void cu_zombie_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run1 ();
	QCPP_DONEG();
}
void cu_zombie_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run2 ();
	QCPP_DONEG();
}
void cu_zombie_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run3 ();
	QCPP_DONEG();
}
void cu_zombie_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run4 ();
	QCPP_DONEG();
}
void cu_zombie_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run5 ();
	QCPP_DONEG();
}
void cu_zombie_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run6 ();
	QCPP_DONEG();
}
void cu_zombie_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run7 ();
	QCPP_DONEG();
}
void cu_zombie_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run8 ();
	QCPP_DONEG();
}
void cu_zombie_run9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run9 ();
	QCPP_DONEG();
}
void cu_zombie_run10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run10 ();
	QCPP_DONEG();
}
void cu_zombie_run11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run11 ();
	QCPP_DONEG();
}
void cu_zombie_run12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run12 ();
	QCPP_DONEG();
}
void cu_zombie_run13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run13 ();
	QCPP_DONEG();
}
void cu_zombie_run14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run14 ();
	QCPP_DONEG();
}
void cu_zombie_run15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run15 ();
	QCPP_DONEG();
}
void cu_zombie_run16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run16 ();
	QCPP_DONEG();
}
void cu_zombie_run17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run17 ();
	QCPP_DONEG();
}
void cu_zombie_run18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run18 ();
	QCPP_DONEG();
}
void cu_ZombieGrenadeTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_ZombieGrenadeTouch ();
	QCPP_DONEG();
}
void cu_ZombieFireGrenade ()
{
	float *const qg = qcvm->globals;
	qc::cu_ZombieFireGrenade (QV(OFS_PARM0));
	QCPP_DONEG();
}
void cu_zombie_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta1 ();
	QCPP_DONEG();
}
void cu_zombie_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta2 ();
	QCPP_DONEG();
}
void cu_zombie_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta3 ();
	QCPP_DONEG();
}
void cu_zombie_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta4 ();
	QCPP_DONEG();
}
void cu_zombie_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta5 ();
	QCPP_DONEG();
}
void cu_zombie_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta6 ();
	QCPP_DONEG();
}
void cu_zombie_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta7 ();
	QCPP_DONEG();
}
void cu_zombie_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta8 ();
	QCPP_DONEG();
}
void cu_zombie_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta9 ();
	QCPP_DONEG();
}
void cu_zombie_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta10 ();
	QCPP_DONEG();
}
void cu_zombie_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta11 ();
	QCPP_DONEG();
}
void cu_zombie_atta12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta12 ();
	QCPP_DONEG();
}
void cu_zombie_atta13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta13 ();
	QCPP_DONEG();
}
void cu_zombie_attb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb1 ();
	QCPP_DONEG();
}
void cu_zombie_attb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb2 ();
	QCPP_DONEG();
}
void cu_zombie_attb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb3 ();
	QCPP_DONEG();
}
void cu_zombie_attb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb4 ();
	QCPP_DONEG();
}
void cu_zombie_attb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb5 ();
	QCPP_DONEG();
}
void cu_zombie_attb6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb6 ();
	QCPP_DONEG();
}
void cu_zombie_attb7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb7 ();
	QCPP_DONEG();
}
void cu_zombie_attb8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb8 ();
	QCPP_DONEG();
}
void cu_zombie_attb9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb9 ();
	QCPP_DONEG();
}
void cu_zombie_attb10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb10 ();
	QCPP_DONEG();
}
void cu_zombie_attb11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb11 ();
	QCPP_DONEG();
}
void cu_zombie_attb12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb12 ();
	QCPP_DONEG();
}
void cu_zombie_attb13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb13 ();
	QCPP_DONEG();
}
void cu_zombie_attb14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb14 ();
	QCPP_DONEG();
}
void cu_zombie_attc1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc1 ();
	QCPP_DONEG();
}
void cu_zombie_attc2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc2 ();
	QCPP_DONEG();
}
void cu_zombie_attc3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc3 ();
	QCPP_DONEG();
}
void cu_zombie_attc4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc4 ();
	QCPP_DONEG();
}
void cu_zombie_attc5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc5 ();
	QCPP_DONEG();
}
void cu_zombie_attc6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc6 ();
	QCPP_DONEG();
}
void cu_zombie_attc7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc7 ();
	QCPP_DONEG();
}
void cu_zombie_attc8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc8 ();
	QCPP_DONEG();
}
void cu_zombie_attc9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc9 ();
	QCPP_DONEG();
}
void cu_zombie_attc10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc10 ();
	QCPP_DONEG();
}
void cu_zombie_attc11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc11 ();
	QCPP_DONEG();
}
void cu_zombie_attc12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc12 ();
	QCPP_DONEG();
}
void cu_zombie_missile ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_missile ();
	QCPP_DONEG();
}
void cu_zombie_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina1 ();
	QCPP_DONEG();
}
void cu_zombie_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina2 ();
	QCPP_DONEG();
}
void cu_zombie_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina3 ();
	QCPP_DONEG();
}
void cu_zombie_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina4 ();
	QCPP_DONEG();
}
void cu_zombie_paina5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina5 ();
	QCPP_DONEG();
}
void cu_zombie_paina6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina6 ();
	QCPP_DONEG();
}
void cu_zombie_paina7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina7 ();
	QCPP_DONEG();
}
void cu_zombie_paina8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina8 ();
	QCPP_DONEG();
}
void cu_zombie_paina9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina9 ();
	QCPP_DONEG();
}
void cu_zombie_paina10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina10 ();
	QCPP_DONEG();
}
void cu_zombie_paina11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina11 ();
	QCPP_DONEG();
}
void cu_zombie_paina12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina12 ();
	QCPP_DONEG();
}
void cu_zombie_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb1 ();
	QCPP_DONEG();
}
void cu_zombie_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb2 ();
	QCPP_DONEG();
}
void cu_zombie_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb3 ();
	QCPP_DONEG();
}
void cu_zombie_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb4 ();
	QCPP_DONEG();
}
void cu_zombie_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb5 ();
	QCPP_DONEG();
}
void cu_zombie_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb6 ();
	QCPP_DONEG();
}
void cu_zombie_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb7 ();
	QCPP_DONEG();
}
void cu_zombie_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb8 ();
	QCPP_DONEG();
}
void cu_zombie_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb9 ();
	QCPP_DONEG();
}
void cu_zombie_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb10 ();
	QCPP_DONEG();
}
void cu_zombie_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb11 ();
	QCPP_DONEG();
}
void cu_zombie_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb12 ();
	QCPP_DONEG();
}
void cu_zombie_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb13 ();
	QCPP_DONEG();
}
void cu_zombie_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb14 ();
	QCPP_DONEG();
}
void cu_zombie_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb15 ();
	QCPP_DONEG();
}
void cu_zombie_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb16 ();
	QCPP_DONEG();
}
void cu_zombie_painb17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb17 ();
	QCPP_DONEG();
}
void cu_zombie_painb18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb18 ();
	QCPP_DONEG();
}
void cu_zombie_painb19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb19 ();
	QCPP_DONEG();
}
void cu_zombie_painb20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb20 ();
	QCPP_DONEG();
}
void cu_zombie_painb21 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb21 ();
	QCPP_DONEG();
}
void cu_zombie_painb22 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb22 ();
	QCPP_DONEG();
}
void cu_zombie_painb23 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb23 ();
	QCPP_DONEG();
}
void cu_zombie_painb24 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb24 ();
	QCPP_DONEG();
}
void cu_zombie_painb25 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb25 ();
	QCPP_DONEG();
}
void cu_zombie_painb26 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb26 ();
	QCPP_DONEG();
}
void cu_zombie_painb27 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb27 ();
	QCPP_DONEG();
}
void cu_zombie_painb28 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb28 ();
	QCPP_DONEG();
}
void cu_zombie_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc1 ();
	QCPP_DONEG();
}
void cu_zombie_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc2 ();
	QCPP_DONEG();
}
void cu_zombie_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc3 ();
	QCPP_DONEG();
}
void cu_zombie_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc4 ();
	QCPP_DONEG();
}
void cu_zombie_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc5 ();
	QCPP_DONEG();
}
void cu_zombie_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc6 ();
	QCPP_DONEG();
}
void cu_zombie_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc7 ();
	QCPP_DONEG();
}
void cu_zombie_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc8 ();
	QCPP_DONEG();
}
void cu_zombie_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc9 ();
	QCPP_DONEG();
}
void cu_zombie_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc10 ();
	QCPP_DONEG();
}
void cu_zombie_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc11 ();
	QCPP_DONEG();
}
void cu_zombie_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc12 ();
	QCPP_DONEG();
}
void cu_zombie_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc13 ();
	QCPP_DONEG();
}
void cu_zombie_painc14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc14 ();
	QCPP_DONEG();
}
void cu_zombie_painc15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc15 ();
	QCPP_DONEG();
}
void cu_zombie_painc16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc16 ();
	QCPP_DONEG();
}
void cu_zombie_painc17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc17 ();
	QCPP_DONEG();
}
void cu_zombie_painc18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc18 ();
	QCPP_DONEG();
}
void cu_zombie_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind1 ();
	QCPP_DONEG();
}
void cu_zombie_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind2 ();
	QCPP_DONEG();
}
void cu_zombie_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind3 ();
	QCPP_DONEG();
}
void cu_zombie_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind4 ();
	QCPP_DONEG();
}
void cu_zombie_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind5 ();
	QCPP_DONEG();
}
void cu_zombie_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind6 ();
	QCPP_DONEG();
}
void cu_zombie_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind7 ();
	QCPP_DONEG();
}
void cu_zombie_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind8 ();
	QCPP_DONEG();
}
void cu_zombie_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind9 ();
	QCPP_DONEG();
}
void cu_zombie_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind10 ();
	QCPP_DONEG();
}
void cu_zombie_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind11 ();
	QCPP_DONEG();
}
void cu_zombie_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind12 ();
	QCPP_DONEG();
}
void cu_zombie_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind13 ();
	QCPP_DONEG();
}
void cu_zombie_forget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_zombie_forget (I(OFS_PARM0), I(OFS_PARM1));
}
void cu_zombie_paine1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine1 ();
	QCPP_DONEG();
}
void cu_zombie_paine2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine2 ();
	QCPP_DONEG();
}
void cu_zombie_paine3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine3 ();
	QCPP_DONEG();
}
void cu_zombie_paine4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine4 ();
	QCPP_DONEG();
}
void cu_zombie_paine5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine5 ();
	QCPP_DONEG();
}
void cu_zombie_paine6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine6 ();
	QCPP_DONEG();
}
void cu_zombie_paine7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine7 ();
	QCPP_DONEG();
}
void cu_zombie_paine8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine8 ();
	QCPP_DONEG();
}
void cu_zombie_paine9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine9 ();
	QCPP_DONEG();
}
void cu_zombie_paine10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine10 ();
	QCPP_DONEG();
}
void cu_zombie_paine11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine11 ();
	QCPP_DONEG();
}
void cu_zombie_paine12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine12 ();
	QCPP_DONEG();
}
void cu_zombie_paine13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine13 ();
	QCPP_DONEG();
}
void cu_zombie_paine14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine14 ();
	QCPP_DONEG();
}
void cu_zombie_paine15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine15 ();
	QCPP_DONEG();
}
void cu_zombie_paine16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine16 ();
	QCPP_DONEG();
}
void cu_zombie_paine17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine17 ();
	QCPP_DONEG();
}
void cu_zombie_paine18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine18 ();
	QCPP_DONEG();
}
void cu_zombie_paine19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine19 ();
	QCPP_DONEG();
}
void cu_zombie_paine20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine20 ();
	QCPP_DONEG();
}
void cu_zombie_paine21 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine21 ();
	QCPP_DONEG();
}
void cu_zombie_paine22 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine22 ();
	QCPP_DONEG();
}
void cu_zombie_paine23 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine23 ();
	QCPP_DONEG();
}
void cu_zombie_paine24 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine24 ();
	QCPP_DONEG();
}
void cu_zombie_paine25 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine25 ();
	QCPP_DONEG();
}
void cu_zombie_paine26 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine26 ();
	QCPP_DONEG();
}
void cu_zombie_paine27 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine27 ();
	QCPP_DONEG();
}
void cu_zombie_paine28 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine28 ();
	QCPP_DONEG();
}
void cu_zombie_paine29 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine29 ();
	QCPP_DONEG();
}
void cu_zombie_paine30 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine30 ();
	QCPP_DONEG();
}
void cu_zombie_try_stand ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_try_stand (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_zombie_layidle ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_layidle ();
	QCPP_DONEG();
}
void cu_zombie_getup ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_getup ();
	QCPP_DONEG();
}
void cu_zombie_getupw ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_getupw ();
	QCPP_DONEG();
}
void cu_zombie_knockdown ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_knockdown (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_zombie_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_zombie_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_die ();
	QCPP_DONEG();
}
void cu_zombie_return ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_return ();
	QCPP_DONEG();
}
void cu_zombie_crucifix ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_zombie_crucifix ();
}
void cu_monster_zombie_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_zombie_spawn ();
	QCPP_DONEG();
}
void cu_monster_zombie_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_zombie_spawner ();
	QCPP_DONEG();
}
void cu_monster_zombie ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_zombie ();
	QCPP_DONEG();
}
} // namespace qct
