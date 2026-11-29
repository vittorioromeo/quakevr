//
// builtin functions
//

void(vector ang)    makevectors        = #1;        // sets v_forward, etc globals
void(entity e, vector o) setorigin    = #2;
void(entity e, string m) setmodel    = #3;        // set movetype and solid first
void(entity e, vector min, vector max) setsize = #4;
// #5 was removed
void() break                        = #6;
float() random                        = #7;        // returns 0 - 1

// Frikbot overrides the following:
// void(entity e, float chan, string samp, float vol, float atten) sound = #8;

vector(vector v) normalize            = #9;
void(string e) error                = #10;
void(string e) objerror                = #11;
float(vector v) vlen                = #12;
float(vector v) vectoyaw            = #13;
entity() spawn                        = #14;
void(entity e) remove                = #15;

// sets trace_* globals
// nomonsters can be:
// An entity will also be ignored for testing if forent == test,
// forent->owner == test, or test->owner == forent
// a forent of world is ignored
void(vector v1, vector v2, float nomonsters, entity forent) traceline = #16;

entity() checkclient                = #17;    // returns a client to look for
entity(entity start, .string fld, string match) find = #18;
string(string s) precache_sound        = #19;
string(string s) precache_model        = #20;

// Frikbot overrides the following:
// void(entity client, string s)stuffcmd = #21;

entity(vector org, float rad) findradius = #22;
void(string s) bprint                = #23;

// Frikbot overrides the following:
// void(entity client, string s) sprint = #24;

void(string s) dprint                = #25;
string(float f) ftos                = #26;
string(vector v) vtos                = #27;
void() coredump                        = #28;        // prints all edicts
void() traceon                        = #29;        // turns statment trace on
void() traceoff                        = #30;
void(entity e) eprint                = #31;        // prints an entire edict
float(float yaw, float dist) walkmove    = #32;    // returns TRUE or FALSE
// #33 was removed
float() droptofloor= #34;    // TRUE if landed on floor
void(float style, string value) lightstyle = #35;
float(float v) rint                    = #36;        // round to nearest int
float(float v) floor                = #37;        // largest integer <= v
float(float v) ceil                    = #38;        // smallest integer >= v
// #39 was removed
float(entity e) checkbottom            = #40;        // true if self is on ground
float(vector v) pointcontents        = #41;        // returns a CONTENT_*
// #42 was removed
float(float f) fabs = #43;

// Frikbot overrides the following:
// vector(entity e, float speed) aim = #44;        // returns the shooting vector

float(string s) cvar = #45;                        // return cvar.value
void(string s) localcmd = #46;                    // put string into local que
void(string s) localcmdfirst = #0;                // QVR: ahead of the queue (a script's queued waits): vr_builtins.cpp
entity(entity e) nextent = #47;                    // for looping through all ents
void(vector o, vector d, float color, float count) particle = #48;// start a particle effect
void() ChangeYaw = #49;                        // turn towards self.ideal_yaw
                                            // at self.yaw_speed
// #50 was removed
vector(vector v) vectoangles            = #51;

//
// direct client message generation
//

// Frikbot overrides the following:
// void(float to, float f) WriteByte    = #52;
// void(float to, float f) WriteChar    = #53;
// void(float to, float f) WriteShort   = #54;
// void(float to, float f) WriteLong    = #55;
// void(float to, float f) WriteCoord   = #56;
// void(float to, float f) WriteAngle   = #57;
// void(float to, string s) WriteString = #58;
// void(float to, entity s) WriteEntity = #59;

//
// broadcast client message generation
//

// void(float f) bWriteByte    = #59;
// void(float f) bWriteChar    = #60;
// void(float f) bWriteShort   = #61;
// void(float f) bWriteLong    = #62;
// void(float f) bWriteCoord   = #63;
// void(float f) bWriteAngle   = #64;
// void(string s) bWriteString = #65;
// void(entity e) bWriteEntity = #66;

void(float step) movetogoal                = #67;

string(string s) precache_file        = #68;    // no effect except for -copy
void(entity e) makestatic        = #69;
void(string s) changelevel = #70;

//#71 was removed

void(string var, string val) cvar_set = #72;    // sets cvar.value

// Frikbot overrides the following:
// void(entity client, string s) centerprint = #73;    // sprint, but in middle

void(vector pos, string samp, float vol, float atten) ambientsound = #74;

string(string s) precache_model2    = #75;        // registered version only
string(string s) precache_sound2    = #76;        // registered version only
string(string s) precache_file2        = #77;        // registered version only

// Frikbot overrides the following:
// void(entity e) setspawnparms        = #78;   // set parm1... to the
                                                // values at level start
                                                // for coop respawn

// ----------------------------------------------------------------------------
// Standard extension builtins (numbers as in DP/FTE/QSS/Ironwail)
// ----------------------------------------------------------------------------

float(float angle) sin = #60;           // DP_QC_SINCOSSQRTPOW, radians
float(float angle) cos = #61;           // DP_QC_SINCOSSQRTPOW, radians
float(float v) sqrt = #62;              // DP_QC_SINCOSSQRTPOW
float(float a, float b) min = #94;      // DP_QC_MINMAXBOUND
float(float a, float b) max = #95;      // DP_QC_MINMAXBOUND
float(float base, float exp) pow = #97; // DP_QC_SINCOSSQRTPOW
float(string s) strlen = #114;          // FRIK_FILE
float(string s) stof = #81;             // FRIK_FILE
string(string s, float start, float length) substring = #116; // FRIK_FILE
float(string s, float index) str2chr = #222;                  // FTE_STRINGS
float(float y, float x) atan2 = #474;   // DP_QC_ASINACOSATANATAN2TAN, radians
string(string fmt, ...) sprintf = #627; // DP_QC_SPRINTF
string(string s, ...) strzone = #118;   // FRIK_FILE: a string kept past this frame (saved with the game)

// ----------------------------------------------------------------------------
// Quake VR builtins (#0: bound by name by the engine's VR module)
// ----------------------------------------------------------------------------

void(vector o, vector d, float preset, float count) particle2 = #0; // start a particle2 effect
void(entity e, vector org, vector dir, float kind, float amount, float extra) woundevent = #0; // a wound painted on e's model by every client (vr_wounds.qc)
void(entity e, vector at, vector dir, float part, float damage, float share) hitreact = #0; // a living monster struck: its flinch drawn by every client (vr_hitreact.qc)
float(float kind, entity e, vector at, float strength) goresound = #0; // a gore sound (QVR_GORESND_*; strength 0..1) played by every client (vr_goresound.cpp); a choke drops e's cry for a moment; 0: not sent (gore or its sounds off, a choke too soon)
float QVR_GORESND_SPURT = 0;   // a stump's fountain's pulse
float QVR_GORESND_CHOKE = 2;   // a beheaded or face-smashed monster's choke (instead of its cry)
float QVR_GORESND_TEAR = 3;    // a limb or a head cut off: a wet rip and a bone crack
void(float hand, float delay, float duration, float frequency, float amplitude) haptic = #0; // VR haptics function
void(float hand, float strength, vector dir) handimpact = #0; // knock the `self` player's drawn hand (a parried blow)
// The `self` player's `hand` has just caught `e` from a force grab, which flew at `org` turned `ang`: its client eases the
// weapon now in the hand from there (vr_forcegrab_catch_blend; vr_drawblend.cpp).
void(float hand, entity e, vector org, vector ang) catchblend = #0;
// Where the force grab takes `e`: a weapon by its handle (its origin: its Weapon Offsets hold it there), anything else by
// its drawn middle (modelcentre).
vector(entity e) forcegrabpoint = #0;
// Spent casings out of the weapon in the `self` player's `hand`, `delay` seconds from now: drawn by
// that player's client from its weapon model's port (vr_shells.cpp; vr_shells). `kind`
// QVR_CASING_*; `flags` QVR_EJECT_*.
void(float hand, float kind, float count, float delay, float flags) ejectcasings = #0;
float QVR_CASING_SHOTGUNSHELL = 0;
float QVR_CASING_SLUG = 1; // the heavy revolver's: the blue slug shell (vr_shell.mdl's skin 1)
float QVR_CASING_PUSHED = 2; // (flags) thrown out by the hand's push: on with the port's velocity x vr_revolver_eject_impulse
float QVR_EJECT_FLICK = 1; // a flick reload: flung by the spinning weapon
float QVR_EJECT_AFTER_OPEN = 4; // the super shotgun broken open: `delay` counts from when it is drawn fully open (vr_shells.cpp)
// Weapon effects (engine vr_weaponfx.cpp): `shooter` fired the weapon in its `hand` (-1: a monster's gun): its drawn
// weapon kicks and its muzzle flashes, as that weapon's settings say (Weapon Offsets > Effects); a grunt's gun flashes
// at its muzzle. Sent to the clients, nothing in the game changes. A hand + 2 (2, 3): a stream weapon's flame from that
// hand (the flamethrower, the poison sprayer): no kick or flash, its tremble and light buzz while the flames come.
// QVR_FIRED_ROCKET (4): a monster's own rocket tube (AD's rocket soldier): its flash, smoke and backblast out of the
// tube's back (vr_gunfx.cpp).
void(entity shooter, float hand) weaponfired = #0;
float QVR_FIRED_ROCKET = 4;
// A hitscan pellet (or round) of `shooter`'s, from `from` (the muzzle) to `to` (what it hit, or its range's end): the
// clients may draw a bullet tracer along it (vr_tracers, the weapon's own settings). `hand` -1: a monster's.
void(entity shooter, float hand, vector from, vector to) tracer = #0;
// The lightning gun in water's effects (engine vr_shock.cpp): QVR_SHOCK_SELF the `self` player shocked (its client: a flash
// over the view, arcs over the hands, arms and body, for `duration` s), QVR_SHOCK_SURFACE arcs on a liquid's surface round
// `org` (every client), QVR_SHOCK_BURST arcs out from `org` in a liquid. `radius`: how far the shock reaches.
void(float kind, vector org, float radius, float duration) watershock = #0;
float() watershockdrawn = #0; // how many times this client has drawn QVR_SHOCK_SURFACE so far, a frame each (vr_waterzap_test)
float QVR_SHOCK_SELF = 0;
float QVR_SHOCK_SURFACE = 1;
float QVR_SHOCK_BURST = 2;
float QVR_SHOCK_GUN = 8; // a lasting shock over the `self` player's own gun in hand `radius` (0 off, 1 main), `duration` s (its client: vr_enemyguns.qc VR_EnemyGun_Spent)
// `player` struck by lightning (a shambler's bolt, another's lightning gun, a trap's, the water's shock spreading) for
// `damage` at `at`: its client draws Quad's arcs over its arms, hands and body a while (vr_shock_self_time, by the damage;
// engine vr_shock.cpp KindSelfHit). Nothing else.
void(entity player, float damage, vector at) playershock = #0;
vector(entity e, vector handangles, float grab) carryangles = #0; // a held object's angles: at the grip (grab 1) its turn in the hand is kept; after, it turns with the hand
// Round 21: hotspot `index` (0..3) of the weapon in `hand`: where (a grip's point, a blade grip's middle; '0 0 0' if
// none), and its type (what 0: 0 none, 1 grip, 2 blade), bias (1, units) or a blade's share of the way from the hand
// to the tip (2). The local player's only (as its view draws them).
vector(entity player, float hand, float index) weaponhotspot = #0;
float(entity player, float hand, float index, float what) weaponhotspotinfo = #0;
// A weapon lying about taken by a hotspot (vr_weapon_grab_hotspots): the hotspot (index + 1; 0: its handle) the local
// player's empty `hand` is nearer than the handle of `weapon` (as its view finds it); others' are 0.
float(entity player, float hand, entity weapon) weapongrabspot = #0;
// Weapons held anywhere (vr_weapon_grab_anywhere): how the local player's empty `hand` holds the weapon in its other hand
// (0 not, 1 by a hotspot, 2 anywhere on it, or a moment ago); others' are 0.
float(entity player, float hand) weaponanygrip = #0;
// The weapon the local player's `hand` carries off its handle, as drawn: what 0 its handle's place, 1 its angles as
// CreateThrownWeapon takes them (the pitch negated), 2 '1 0 0' if known ('0 0 0' else), 3 its tip (its muzzle's anchor); 4 its handle and 5 its tip in the frame of
// the hand carrying it as drawn (forward, right, up: makevectors of the hand's angles). what 6, any entity: the muzzle of
// the weapon model `player` itself is drawn with at its origin and angles (its origin if no weapon's: an armed grunt's
// held weapon, vr_armedgrunt.qc weaponmuzzle). what 24: the Weapon Holds (the engine's vr_agholds.inc), `hand` an armed
// humanoid's kind * 1000 + its weapon's code (vr_armedgrunt_pose.qc VR_AGH_Code): '<hands 1 or 2; 0 no row> <its
// setting: 0 Auto, 1 One-Handed, 2 Two-Handed> 0'.
// The Survival Arena's preset (vr_arenawaves.cpp): arenawavesload: the preset chosen for this map and `skill` (or the
// editor's Play) made the running one: its waves (0: none, Default). arenawavesfield: what it holds, as text: (wave, entry,
// field) an entry's (vr_arena.qc AR_F_*); (wave, -1, 0) a wave's entries, (wave, -1, 1) its alive pool; (-1, -1, 0) what
// comes after the last wave (AR_AFTER_*); (-2, 0, 0) "1" when this map has a preset assigned for any skill.
// arenawavesreport: a line for the console and the editor.
float(float skill) arenawavesload = #0;
string(float wave, float entry, float field) arenawavesfield = #0;
void(string s) arenawavesreport = #0;
// Whether a map is an arena map (the engine's one list: arenawaves::arenaMaps).
float(string map) isarenamap = #0;
// The Survival Arena's budget director (vr_arenadirector.hpp has the fields): arenadirstart a run (rows: '0'/'1' per weapon
// ladder row this game has: two 17-bit masks), arenadirplan a wave (its foes), arenadirget(what, i, field) a number of it, arenadirname its
// theme's word (0) or its boss's name (1), arenadirsupply a clear's supplies (their count; arenadirget(2, i, 0) each code).
float(float skill, float seed, float rowsLo, float rowsHi) arenadirstart = #0;
float(float wave) arenadirplan = #0;
float(float what, float i, float field) arenadirget = #0;
string(float what, float i) arenadirname = #0;
float(float wave, float threat, float hp, float dom) arenadirsupply = #0;
vector(entity player, float hand, float what, ...) weapondrawnpose = #0; // (43: [entity taker], the player taking it)
// Embedded blades (vr_embedhold.qc; vr_axestick.cpp stickHeld): the just-made blade w put into the body host at `at`, going at
// `vel` (units/s), from where `hand`'s weapon is drawn: 1 if it stuck (VR_AxeStick_Stuck called), 0 not, -1 not yet: the blade as drawn
// doesn't touch its drawn model, its .vr_stick_depth how far off (units).
float(entity w, entity host, vector at, vector vel, float hand) embedstick = #0;
// float embedproppull(entity prop, vector at, vector target, vector targetVel, float force, float hertz, float lift): a hand's blade
// in a crate pulls its point `at` towards `target` (a spring of `hertz` on its mass, level `force` N at most, up `lift` times its
// weight at most; vr_embedhold.qc VR_Embed_PropSpring). The pull, N; -1 not a solid Box3D prop.
float(entity prop, vector at, vector target, vector targetVel, float force, float hertz, float lift) embedproppull = #0;
// float embedprophold(entity prop, entity player, float hand, vector handle, vector wound, vector shift, float force, float lift): that
// blade held by its handle (Moving: Held by the Handle): a joint from the hand to the prop at the handle (now at `handle`, the blade's
// origin; `wound`: where it went in), holding the handle at the hand plus `shift`, `force` N at most level, `lift` times its weight up.
// Each frame it is held. The pull, N (0 as it begins); -1 not a solid Box3D prop. `force` under 0: the hand's hold is over.
float(entity prop, entity player, float hand, vector handle, vector wound, vector shift, float force, float lift) embedprophold = #0;
// float propdrag(entity prop, entity player, float hand, vector target, float force, float lift, float hertz, float letgo): a big
// prop dragged by its surface (flat-screen Grab / Pull, vr_flatgrab.qc): a joint from the hand to the point of its shape nearest
// `target` (taken as the hold begins), a linear spring of `hertz` pulling that point to the hand, `force` N at most level, `lift`
// times its weight up. Each frame it is held. The pull, N (0 as it begins); -1 not a solid Box3D prop, or let go of (its point
// stayed more than `letgo` units off the hand). `force` under 0: the hand's hold is over. The hand is drawn on that point.
float(entity prop, entity player, float hand, vector target, float force, float lift, float hertz, float letgo) propdrag = #0;
// The armed humanoids' lookups in one call each (archive/PERF_1102.md, "Follow-up"), their results in these globals as
// traceline's in trace_*. agposekey: pose key `code` (VR_AGK_Add; weapondrawnpose(world, code, 11..18, 25, 26) at once):
// '1 0 0' and its parts in vr_agk_k_* (the right target's place and turn, the left's, the elbows' poles, the torso's turn,
// the off hand's grip place and turn on the gun), or '0 0 0' (none: the globals left).
vector(float code) agposekey = #0;
// A strike's keys and their times (agent/posekeys; the engine's agpose::actBlend, keyTime). agstrikeblend: strike
// `code`'s keys (its kind, class and pose) either side of `s` seconds into its act (`times` its wind-up, strike and hold,
// `trec` its recovery: VR_AGP_Times): '<phase a> <phase b> <b's share>', -1 the stance. agkeytime: when key `code` is
// whole in that act (s).
vector(float code, float s, vector times, float trec) agstrikeblend = #0;
float(float code, vector times, float trec) agkeytime = #0;
vector vr_agk_k_rp;
vector vr_agk_k_rr;
vector vr_agk_k_lp;
vector vr_agk_k_lr;
vector vr_agk_k_er;
vector vr_agk_k_el;
vector vr_agk_k_t;
vector vr_agk_k_gp;
vector vr_agk_k_gr;
// agdrawnframe: an armed humanoid's held weapon `p` as drawn lately (weapondrawnpose(p, 0, 30..32) at once): TRUE and its
// origin, forward and up in vr_ag_df_o, vr_ag_df_fw, vr_ag_df_up (VR_AG_DrawnFrame's); FALSE not drawn lately (left).
float(entity p) agdrawnframe = #0;
// agweaponextent: weapon `p`'s drawn model along its long axis (weapondrawnpose(p, 0, 33..35) at once): '<its most off
// that line> <its length> 0' and its back and front ends (its own axes from its origin) in vr_ag_wx_back, vr_ag_wx_front;
// all '0 0 0' with no drawn surface.
vector(entity p) agweaponextent = #0;
vector vr_ag_wx_back;
vector vr_ag_wx_front;
// agposesend: armed humanoid `g`'s pose message (QVR_SVC_ARMPOSE) to MSG_BROADCAST in one call, the bytes VR_AGP_Pose's
// Write calls made, from its globals (vr_agp_*, vr_agk_*, vr_agp_waist) and: `p` its weapon (world: none or reaching),
// `pL` its left one, `fl` the flags byte + 256 x the off-hand block's byte + 65536 with the body's block, `bytes` the IK
// stretch's byte + 256 x the take's, the gun's axes. FALSE: not written (vr_agposesend 0): QC writes it.
float(entity g, entity p, entity pL, float fl, float bytes, vector gx, vector gy, vector gz) agposesend = #0;
// agpose: armed humanoid `g`'s whole pose this server frame (VR_AGP_Pose, weapon `p`) by the engine, the same results as
// VR_AGP_PoseQC (vr_agpose_native; vr_builtins_agpose.inc). FALSE: not done (vr_agpose_native 0, a case it leaves to
// QuakeC: the Pose Studio's, the Grip Editor's, the toolgun's ghost, debug prints): VR_AGP_PoseQC does it.
float(entity g, entity p) agpose = #0;
// agstruck: VR_AG_WeaponStruck answered by the engine when nothing comes at weapon `p` of `g` (nothing moving near it, no
// roll due, no tug, no player within reach): 0, QuakeC's writes made; -1: VR_AG_WeaponStruckQC's to do
// (vr_qc_native_think; vr_builtins_agthink.inc).
float(entity g, entity p) agstruck = #0;
// agparry: VR_AGPar_Frame answered by the engine while nothing comes at armed humanoid `g` (its guard idle, no raise to
// read, no player within reach, no monster's melee begun): TRUE, QuakeC's writes made; FALSE: VR_AGPar_FrameQC's to do.
float(entity g) agparry = #0;
// AD sword kind's (VR_ADMELEE_*) blade at share f of the line from the hand to its tip, off that line (shares of its
// length): x along the line's normal in the blade's plane (the model's +y crossed with the line), y along its +y; z 1
// if it is curved, else 0 (vr_admelee.cpp admelee::bend; QC VR_Melee_At).
vector(float kind, float f) admeleebend = #0;
// AD heavy kind's (VR_ADMELEE_HAMMER, _MACE) head's box in the frame admeleebend uses (shares of the line's length: x
// along it from the hand, y along its normal in the weapon's plane, z along the model's +y): which 0 its low corner, 1
// its high; '0 0 0' for none (AD's data not there). QC VR_Melee_Sweep: the head's volume strikes.
vector(float kind, float which) admeleehead = #0;
// The blade's shape per weapon (vr_blade.hpp; Weapon Offsets > Edit Blade Shape; the VR builtins' numbers are all taken):
// weapondrawnpose(player, hand, 7)_x, the Weapon Offsets slot of the weapon `hand` holds (-1 none); a kind below 0 is
// slot -1 - kind's own shape: admeleebend its own curve (z 1 if it has one), admeleehead `which` 0 and 1 its own head's
// corners ('0 0 0': none), 2 '<near end> <width> <flags>' (the near end's share behind the hand, -1 the kind's own; the
// swept points' radius's multiplier; 1 a curve of its own + 2 a head of its own).
// Magnetic holsters (vr_magholster.qc): what the local player asked since the last call, taken (1 the off hand's bind
// button at a holster, 2 the main hand's, 4 every bound weapon home now: vr_magholster_return); others' 0. And holster
// `slot`'s place (0..5: the holsterweapon<slot> fields' order) as the local player's body has it ('0 0 0': unknown).
float(entity player) magholsterpoll = #0;
vector(entity player, float slot) holsterpos = #0;
vector(entity e, vector handpos, vector palm) carryfit = #0; // at the grip: how far to move it (the way the palm faces) to sit against the palm, not in the fist (vr_held_surface_fit)
vector(entity g, vector at, vector handangles, float what) skewerhold = #0; // a hold on a skewered gib in its frame: what 0 the point `at`, 1 the hand's turn (angles)
vector(entity g, vector handpos, vector handangles, vector at, vector turn) skewerplace = #0; // the gib turned (angles set) and its origin returned so the hand holds it as skewerhold had it
vector(entity e, entity player, float grab) carry2h = #0; // held in both hands: at the second grip (grab 1) the grips are kept; after, where it goes (its angles are set)
void(vector at, float damage) physicsblast = #0; // an explosion throws the rigid bodies round it (Box3D's)
// Held Object Offsets (vr_props.inc, by the prop's model): a setting ("mass": kg, the setting else Box3D's; "throw": the
// share of the hand's throw it keeps; "grip", "two_hands", "forcegrab", ...: see vr_props.inc; its default for a model
// with no settings).
float(entity e, string key) propvalue = #0;
// A prop held the same way every time (its "grip" 1): its turn in the hand set (and its angles now); returns its origin's
// place in the hand (forward, right, up: .carry_offset). lefthand: the left hand's (mirrored).
vector(entity e, vector handangles, float lefthand) propgrip = #0;
// Held props' grips (vr_grip.hpp; Held Object Offsets' Grip: where taken, fixed, in the palm, along the handle, and the
// offset on top). carrygrip: as `player`'s `hand` (lefthand: the left one) at `handangles` takes `e`, its origin at
// `offset` in the hand (forward, right, up: where it was taken): its turn in the hand set (its angles now) and its origin's
// place returned (.carry_offset). carryplace: each frame it is held in one hand, its angles set (turning with the hand)
// and its place in the hand returned (`offset` is .carry_offset; placed again at once when its settings change).
vector(entity e, entity player, float hand, float lefthand, vector handangles, vector offset, float asheld) carrygrip = #0; // asheld 1: no grip fit (the hand already on its drawn surface)
vector(entity e, vector handangles, vector offset) carryplace = #0;
// Keep a solid carried prop outside its carrier's torso, sweeping from its current pose.
// trace_allsolid: trapped between torso and level, release it.
vector(entity e, entity player, vector target) carrybody = #0;
// A hand grenade just taken from the grenade pouch (after carrygrip; `offset` its .carry_offset): turned in the hand by
// vr_grenade_pouch_hold_* (its angles now), its origin's place in the hand returned (.carry_offset).
vector(entity e, vector handangles, vector offset) carrypouch = #0;
// A launcher's round just taken from the ammo pouch on the front of the belt (after carrygrip): as carrypouch, turned in
// the hand by vr_reload_front_hold_* (the same way every time, whatever the round: easy to load butt first).
vector(entity e, vector handangles, vector offset) carryfrontpouch = #0;
// Weapon Offsets and Weapon Weights (vr_weapons.inc) of the weapon drawn with `model` (WeaponIdToModel), by the key its
// cvars have: "w_mass" (kg), "w_meleedmg", "w_throwdmg" (its damage multipliers)... (0: no such weapon or key).
float(string model, string key) weaponvalue = #0;
// Weapon attachments (vr_attach.qc; the engine's vr_attach.cpp): attachment `kind` on the weapon drawn with `model`: what 0
// '1 0 0' if it fits (weapons.txt attN_ok), what 1 its mount and 2 its tip from the weapon's muzzle in its own axes as
// drawn in a hand (x forward, y left, z up); '0 0 0' if it doesn't fit.
vector(string model, float kind, float what) attachinfo = #0;
// The name of the progs' function `i` ("" past the last; 0 is none): VR_MonsterKinds_Unclassified walks them.
string(float i) functionname = #0;
// Runs the function `name` (a spawn function, void()) on self as a map's entity of that class spawns; FALSE: no such
// function (Randomized Pickups' swaps: a row's spawn function by its classname).
float(string name) callspawn = #0;
// Weight and damage (vr_weight_damage_*): a melee blow's or a throw's damage multiplier for a thing of `mass` kg (1 for
// no mass). Heavy leniency (vr_weight_lenient*): the factor on its strikes' and throws' speed thresholds (1: not heavy).
float(float mass) weightdamage = #0;
float(float mass) weightleniency = #0;
// Throws by weight: the velocity (m/s) a thing of `mass` kg leaves `hands` hands (1 or 2) at, from
// the hand's throw estimate `vel` (m/s) and the part of it the wrist's flick gives (VRGetHandThrowFlick): a heavy thing
// keeps less of the flick, the gain of a real throw (vr_throw_gain_*), and its speed limited by its mass.
vector(vector vel, vector flick, float mass, float hands) throwvelocity = #0;
// Throws' hits and spin by weight (vr_throw_hit_*, vr_throw_spin_mass_exp), by `what`: 0 (mass) the factor on a thrown
// thing's speed thresholds (its heavy leniency, lower for a thing too heavy to be thrown vr_throw_hit_top m/s); 1 (mass,
// minmult) the least speed (units/s) it hurts at (times the weapon's own: Weapon Weights' Throw Speed Needed); 2 (mass,
// minmult, curvemult, speed, fullspeed) its damage factor hitting at `speed` units/s, 0 under it (speed over `fullspeed`,
// the base damage's, over that factor, times `curvemult`, eased in); 3 (mass, hands, rate) a throw's spin rate (rad/s)
// limited by its mass. VR_Thrown_*, VR_Throw_Spin.
float(float what, float mass, ...) throwweight = #0;
// The map's style round `p` (Quake/vr/vr_mapstyle.cpp; DYNAMIC_SPAWNS.md): VR_STYLE_* (0 unknown, 1 base, 2 medieval,
// 3 runic, 4 water, 5 slime, 6 lava). For the dynamic spawns' placement rules; nothing reads it yet.
float(vector p) mapstyle = #0;
float VR_STYLE_UNKNOWN = 0;
float VR_STYLE_BASE = 1;
float VR_STYLE_MEDIEVAL = 2;
float VR_STYLE_RUNIC = 3;
float VR_STYLE_WATER = 4;
float VR_STYLE_SLIME = 5;
float VR_STYLE_LAVA = 6;
// Rocks and bricks lying about (engine vr_debris.cpp; vr_debris.qc): placing them (after the map's entities: how
// many), piece i's model, and putting piece i on an entity with its model set (its skin, size, turn, place on the floor
// and box; its kind: 1 a rock, 2 a brick, 0 none).
float() debrisplan = #0;
string(float i) debrismodel = #0;
float(entity e, float i) debrisput = #0;
float(entity e) debrisplace = #0; // a piece the map placed (vr_debris_piece, its model set): sized, turned by its yaw, resting on the floor at its origin; its kind (0: not a rock or brick model)
// Wooden crates (engine vr_crates.cpp; vr_crates.qc), as the rocks and bricks: placing them (after the map's entities:
// how many), crate i's model, and putting crate i on an entity with its model set (its skin, turn, place and box; its
// kind: 1 small, 2 large, 0 none); a crate the map or a test placed (level, turned by its yaw, on the floor under it).
float() crateplan = #0;
string(float i) cratemodel = #0;
float(entity e, float i) crateput = #0;
float(entity e) crateplace = #0;
float CRATETOP_CROWBAR = 1;  // what lies on a crate's top, bits (crates::TopItem)
float CRATETOP_FLAREGUN = 2;
float(float i) cratecrowbar = #0; // what the plan puts on crate i, bits: a crowbar (vr_crate_crowbar), a flare gun (vr_crate_flaregun)
float(entity e, float i, float xWhat) cratecrowbarput = #0; // lays e, that one of them (lying about, its model set), flat on crate i's top, as the plan says
// The solid prop that blocks monsters' sight (.vr_blocksight: a crate, an explosive box; not one in a hand) between
// `start` and `end`, met by its shape as it lies (Box3D's), not `ignore` nor `ignore2`; world if none.
entity(vector start, vector end, entity ignore, entity ignore2) sightblocked = #0;
float(entity prop, vector start, vector end) heldshape = #0; // where the line meets the shape of prop held in a hand (0..1; 1: not)
float(entity prop, vector mins, vector maxs, float reach) heldbox = #0; // whether the shape of prop held in a hand meets the box grown by reach (1; 0 not; -1 no held body)
vector(entity e, vector angles, vector point) modelpoint = #0; // where a point of e's model (its axes: x forward, y left, z up) is from its origin, turned by angles as drawn
// A hand's push on a rigid body: the point `at` gets at least `vel`'s speed along it (an impulse there: a tall box pushed
// high tips over). FALSE if Box3D doesn't move it. `mass` (kg, 0 or none: no limit): what pushes weighs that much, so the
// point gets only the share of the two masses meeting (a hand's, a gun's: vr_box3d_hand_mass; its Mass and vr_box3d_weapon_arm_mass).
// `bounce` (0..1): its restitution; `most` (m/s, 0 or none: no cap): the point's gain at most (blows on ragdolls).
float(entity e, vector at, vector vel, optional float mass, optional float bounce, optional float most) physicspush = #0;
// Ragdolls (vr_ragdoll; the engine's vr_box3d.cpp, "Ragdolls"): whether e is one; a hand takes the limb of e it is on
// (or catches the one it pulls); a force grab's pull of e's limb nearest the hand's aim (due in `flight` s); let go (a held
// limb keeps `vel`, units/s); 0 nothing held, 1 a limb held, 2 one pulled; how far the held or pulled limb's point is from
// the hand (-1 none); the limb nearest p (-1: not a ragdoll); p into limb `bone`'s space (units) and back (toWorld).
float(entity e) isragdoll = #0;
// float unseenfar(entity e, float near, optional entity e2): 1 when e is farther than `near` from every player's eyes
// and, for each, outside his view (vr_agrunt_pose_lod_cone degrees off his v_angle) or out of his PVS (never sent to
// him; e2, a weapon it holds, out of it too); the armed humanoids' pose LOD (VR_AGP_Lod), the worn packs'.
float(entity e, float near, optional entity e2) unseenfar = #0;
// float thinkcost(entity e, float reset): the QC statements e's thinks ran since its last reset (counted like
// `profile`'s), zeroed after if `reset`. The armed grunts' census (vr_armedgrunt_lod_test.qc).
float(entity e, float reset) thinkcost = #0;
// entity findradiusmoving(vector org, float rad, float minspeed): findradius's chain (the same entities, the same
// order) with only those moving at minspeed units/s or more (any speed for 0), never a player, a monster or a pusher:
// what flies. The armed grunts' scans for shots and thrown things at their weapons (a quiet frame: nothing to loop).
entity(vector org, float rad, float minspeed) findradiusmoving = #0;
// float movernear(vector org, float rad): 1 when findradiusmoving(org, rad, 0) could find something (a mover of this
// server frame's or the last's within rad now), 0 when nothing moves within rad: no search, the engine's movers' lists.
// The armed humanoids' think LOD (VR_AG_ThinkLod: a far, unseen one's weapon scans skipped only then).
float(vector org, float rad) movernear = #0;
// vector turnrpy(vector d, vector c, vector s): d turned about x by the roll, y by the pitch, z by the yaw whose cosines
// are c and sines s (x roll, y pitch, z yaw): VR_AGP_TurnDir's steps, each the float operation QC's would be.
vector(vector d, vector c, vector s) turnrpy = #0;
// (Its optional `tug`: ragdolltug's what + 1, below: the builtins' table is full.)
float(entity e, entity player, float hand, optional float tug, optional vector grip, optional float strength,
      optional float force, optional vector aim) ragdollgrab = #0;
// The armed monsters' tug-of-war (vr_armedgrunt_play.qc): what 0, e staggering (standing its ground), the hand holds e's
// limb nearest the weapon's `grip` by a spring of at most `force` N where the hand is (the weapon's lever), e's arm
// pulling it in at `strength` (0..3): 1 if it does (a second hand of the same player: one more hold); 1 the hold's pull
// now (N; -1 none: let go of, torn off); 2 over (both hands let go of; its stagger up again `strength` s on); 3 the
// tug's stretch (m: the hand's flat distance from where it stands its ground, beyond the grab's; -1 none); 4 this hand
// lets go, the tug going on; 5 the ragdoll part the hand's hold takes (-1 none; the tests); 6 begin on a downed or
// staggering one (any ragdoll of it): the hand holds the limb nearest `grip` by a spring of at most `force` N, its arm
// pulling that limb back towards its body at `strength` N (1 if it does); 7 your controller's distance from where the
// hold holds the limb, 8 the distance it lets go at (units; -1 none: the tug readout, VR_AG_TugReadout); 9 its held arm
// drawn up to `strength` times longer towards the hand (VR_AGK_TugStretch; the drawn pose only): 1 if this hand holds it;
// 10 its body in the tug (its torso's lean, its free arm's flail: vr_agrunt_tug_sway, _flail): the pull's share of what
// breaks its grip `strength`, its way to this hand: 1 if it stands in a tug; 11 its free arm's end part (-1 none; the tests);
// 12 a blade stuck in it, any ragdoll of it (vr_embedhold.qc): the hand holds the limb nearest `grip` (where it went in), not a loose piece, by a
// spring of at most `force` N, where the hand is, no manhandling, let go of only by 4: 1 if it does; 13 that spring's `force` now;
// 14 where that spring pulls to, `grip` from the hand.
float(entity e, entity player, float hand, float what, optional vector grip, optional float strength,
      optional float force) ragdolltug =
{
    return ragdollgrab(e, player, hand, what + 1, grip, strength, force);
};
// Flatscreen Grab / Pull: reach-grab a ragdoll limb nearest `target` within `reach` units (preferring a part != `avoidPart`).
// `aim`: the crosshair's direction through `target` (where it enters e's box): the limb it meets beyond is the one taken.
// Returns part + 1 on success, 0 on failure.
float(entity e, entity player, float hand, vector target, float reach, float avoidPart, vector aim) ragdollgrabreach =
{
    return ragdollgrab(e, player, hand, -1, target, reach, avoidPart, aim);
};
// Flatscreen Grab / Pull: release all hands of `player` holding `e`'s ragdoll and launch all non-cut parts with `vel` (u/s).
float(entity e, entity player, vector vel) ragdollthrow =
{
    return ragdollgrab(e, player, 0, -2, vel, 0, 0);
};
// Knockdowns (vr_knockdown.qc; the engine's vr_box3d.cpp, "Knockdowns"): whether e can be knocked down as a ragdoll (a
// monster with a rig, ragdolls on); e's ragdoll made now, alive (.vr_knockdown 1, touchable, not solid); e getting up
// from it: the get-up's first frame (frameA, or frameB if that fits how it lies better; -1 none), room for its box
// mins..maxs looked for within range: 0 none (it stays down), else 1 or 2 (the frame chosen), e moved there and turned.
float(entity e) canragdoll = #0;
float(entity e) ragdollknockdown = #0;
// e, just knocked down by a shove along dir, carried on and turned over about its feet that way (vr_knockdown_shove_*:
// reach, the units the shove carries a standing one, times vr_knockdown_shove_travel); ledge: shoved over a ledge,
// pushed whole so it goes over (reach: the units to past its edge), turned as it falls (vr_knockdown_shove_ledge_topple
// times strength: the shove's push, two hands 1): 0 no ragdoll.
float(entity e, vector dir, float strength, float ledge, float reach) ragdollshovetopple = #0;
// (Its body rising first, vr_ragdoll_active_getup: -1 while it does, then 3 or 4: risen, in its get-up's last frame.)
float(entity e, float frameA, float frameB, vector mins, vector maxs, float range, optional float anywhere) ragdollgetup = #0;
// Active staggers (vr_ragdoll_active_stagger): whether a shove makes e stagger as a ragdoll; e (just knocked down by a
// shove along dir, its ragdoll made) staggering instead (push: the shove's; balance 0 about to fall .. 1 steady; reach:
// the units the shove carries a standing one; 0: it can't); how its stagger goes: 1 on, 0 fallen (down now), 2
// recovered (up where it stands with box mins..maxs, its ragdoll blended into its animation), 3 lost (a loaded game: its
// ragdoll made again without its stagger; the QC begins it again, VR_Knockdown_Think).
float(entity e) ragdollcanstagger = #0;
// Monster groups (the engine's vr_mgroups.cpp; Combat > Monster Groups): e's group (by its classname; Others when in
// none), and a setting of it (MGP_*, the engine's mgroups::Param in its order).
float(entity e) monstergroup = #0;
float(entity e, float xParam) monstergroupget = #0;
float MGP_KDTRIG = 0;    // the ragdoll triggers take it (0/1)
float MGP_RESIST = 1;    // its resistance to them (0: by its size)
float MGP_LEDGE = 2;     // each trigger's chance times this, vr_kdtrig.qc's table order: MGP_LEDGE + its index (the
                         // thrown body 9 and the tackle 10 the last two)
float MGP_SHOVE = 11;    // a shove's base chance to knock it down
float MGP_PUSH = 12;     // how far shoves, bashes and unbalancing hits move it, times
float MGP_STAGGER = 13;  // hits' chance to unbalance it, times
float MGP_SWEEP = 14;    // (the engine's: the leg sweep, the leg grabs, the lift, the neck snap, the manhandle, 0/1)
float MGP_LEGGRAB = 15;
float MGP_LIFT = 16;
float MGP_NECKSNAP = 17;
float MGP_MANHANDLE = 18;
float MGP_THROW = 19;    // the two-hand throw: 0 never, 1 only when hurt, 2 always
float MGP_HOLD = 20;     // one hand's hold on it, 0..1 (below 0: by its size)
float MGP_POISE = 21;    // its Parry Poise (below 0: a parry never staggers it; combat.qc VR_Parry_Interrupt)
float MGP_HEALTH = 22;   // its health times this as it appears (the engine's, with Monster Health's curve: .vr_hpscale)
float MGP_SKEWER = 32;   // how far a blade stuck in it throws it about, 0..1 (vr_embedhold.qc VR_Embed_Skewer)
float MGP_KDSCALE = 23;  // every chance to knock it down times this (vr_knockdown.qc VR_KD_Scale; a sure one by it too)
float MGP_DOWNTIME = 24; // its time down times this (VR_KD_DownScale)
float MGP_GETUP = 25;    // its get-up's speed times this (VR_Knockdown_Interval; the engine's active get-up too)
float MGP_SNAPKILLS = 26; // the neck snap kills it (0: it only hurts: vr_foegrab_throw.qc VR_FoeGrab_NeckSnap)
// (27 .. 31: the struggle's Struggle, Strength, Speed, Arm Drive and Weaker When Hurt, the engine's alone: vr_mgroups.hpp Param.)
// A drowning monster struggling as a ragdoll (vr_ragdoll_active_drown; VR_Knockdown_Drown): begin 0 whether e can (its
// kind driven alive, Swim and Flail on); begin 1 its knockdown just made: its swim begun frantic.
float(entity e, float begin) ragdolldrown = #0;
// A living monster's ragdoll (a stagger, knocked down, getting up) guarding its head from a blow coming from `at`
// (vr_ragdoll_active_guard; vr_hitreact.qc VR_Guard_Raise): its arms up before its face for `hold` s. 0: it can't (not
// one of the kinds driven alive, Active Deaths off).
float(entity e, vector at, float hold, optional vector grip, optional float strength, optional vector barrel, optional vector look) ragdollguard = #0;
// An armed one's ragdoll (staggering, down, held) aiming its gun arm, the hand nearest `grip`, at `at` for `hold` s at
// `strength` 0..1 (vr_agrunt_ragfire: vr_armedgrunt_ragfire.qc). `barrel` (a direction; '0 0 0' none): its gun's line
// as drawn on the hand now, its wrist turned to bring it onto `at` (ragfire2). `look` (a point; '0 0 0': `at`): what its
// torso and head turn to while it lies (ragfire3: vr_agrunt_ragfire_torso, _head). 0: it can't (not of the kinds driven
// alive).
float(entity e, vector at, float hold, vector grip, float strength, vector barrel, vector look) ragdollaim =
{
    return ragdollguard(e, at, hold, grip, strength, barrel, look);
};
// (ragdollstagger's optional `recover`: up again that many seconds on, however it stands (a parry's stagger); `sure`:
// it never goes over by itself, level ground; `far`: its travel's limit (4 m) times this, at least 1: a two-hand or a
// running shove's, VR_Bash_Hit. `sure` 2: a backpedal over a ledge, VR_Knockdown_LedgeBackpedal: `reach` its carry in
// units, `far` its first speed in u/s, slowing evenly; it goes over where the floor ends, not before.)
float(entity e, vector dir, float push, float balance, float reach, optional float recover, optional float sure,
      optional float far) ragdollstagger = #0;
float(entity e, vector mins, vector maxs) ragdollstaggered = #0;
// e's living ragdoll (just made: VR_Knockdown_Start) paced (an elite's, vr_attrs.qc): its staggers `stagger` times
// quicker (as far in its time, its carry as much shorter: it catches itself sooner), its get-up's rise `rise` times
// quicker; 1 1 as ever. (ragdollstagger's `sure` 4: the builtins' table is full.) 0: no ragdoll.
float(entity e, float stagger, float rise) ragdollpace =
{
    return ragdollstagger(e, '0 0 0', stagger, rise, 0, 0, 4);
};
void(entity player, float hand, vector vel) ragdollrelease = #0;
// e's ragdoll thrown now, every part set going at vel (units/s; '0 0 0': as it goes): the ragdoll triggers' Thrown
// Body watches it strike living monsters (VR_KdTrig_BodyHit). 0: no ragdoll.
float(entity e, vector vel) ragdollfling = #0;
float(entity player, float hand) ragdollheld = #0;
float(entity player, float hand) ragdollreach = #0;
float(entity e, vector p, optional float within, optional vector dir) ragdollbone = #0; // (within: -1 when its surface is farther)
// Ragdolls in a world box (the buzzsaw's blade, rogue_buzzsaw.qc): the next ragdoll after `after` (edict order; world:
// from the first) with a part in mins..maxs, world if none; the next part of e's ragdoll after `after` (-1: from the
// first) in it, -1 none, trace_endpos its point nearest the box's middle.
entity(vector mins, vector maxs, entity after) ragdollinbox = #0;
float(entity e, vector mins, vector maxs, float after) ragdollboxpart = #0;
// (toWorld 2: the part's middle, its mass centre, in the world, `p` unused; '0 0 0' none.)
vector(entity e, float bone, vector p, float toWorld) ragdollpoint = #0;
// Decapitation (vr_decap.qc; the engine's vr_box3d.cpp, "Decapitation"): e's ragdoll (made now for a dead monster with a
// rig) loses its head, launched by `blade` (u/s): 1 if it did; after it, ragdollcut's 0 the head's middle, 1 its angles,
// 2 its velocity, 3 its spin (rad/s: .vr_spin), 4 the neck now, 5 the way out of the stump (6 the head's middle before it); 1 if p
// is on e's ragdoll's head (0 not or
// headless, -1 not a ragdoll).
float(entity e, vector blade, ...) ragdolldecap = #0; // [float settle]: its parts' motion times this at its next step (a head pop's)
vector(entity e, float what, ...) ragdollcut = #0; // [float bone]: 4 and 5 the stump of that limb (-1 the head)
// Limb gore (vr_limbs.qc; the engine's vr_box3d.cpp "Limb gore"): e's limb at joint `bone` (-1 the head) cut off as
// ragdolldecap's head ([float settle]); ragdolllimb the joint a hit at p would cut (the head's bone for the head; -1 the
// torso, -2 no rig); ragdolllimbs: 0 its limb joints not cut (bits, not the head's), 1 its head's bones, 2 its bones cut
// off, 3 its head bone (-1 none), 4 what a cut at [bone] takes now, 5 [bone]'s parent (7: the part holding loose piece
// [bone], a weapon welded in that hand while down, else [bone]; the grab query's limb rule); limbmodel the limb's model ("":
// none; just cut: the piece cut); limbplace where a limb not cut is now: 0 its model's origin, 1 its angles, 2 its
// velocity, 3 a point on its own bone's surface (the tests' hit).
float(entity e, float bone, vector blade, ...) ragdollcutlimb = #0;
float(entity e, vector p) ragdolllimb = #0;
// Armour for the armed humanoids (vr_agarmor.qc; the builtins' table is full, so on two others): ragdollbone(e, p,
// QVR_ARMOR_PIECE_AT) the piece a hit at p strikes (-1 none there, -2 no rig); limbpiece(e, piece, 10 / 11) that piece's
// own model's ("<model>#plate<piece>") origin / angles now, as drawn.
float QVR_ARMOR_PIECE_AT = -1000;
// ragdollbone(e, p, QVR_ARMOR_SHOT, dir): the unbroken plate a shot that met e's model at p going along dir crossed
// first (vr_agarmor.cpp shotPiece: each plate's triangles as drawn, on the shot's line up to where it crosses the skin);
// -1 none (bare skin), -2 no shell.
float QVR_ARMOR_SHOT = -1005;
// limbmodel(e, QVR_ARMOR_HALF - (2 * piece + half)): half 0 / 1 of e's piece split in two (vr_agarmor_split; a
// player: vrbody.mdl's plates), "<model>#plate<piece>h<half>s<axis>", a name the engine keeps; "" none (the helmet).
// limbpiece(e, piece, 16 / 17) that half's model's origin now, as drawn (its angles the whole plate's, 11).
float QVR_ARMOR_HALF = -2000;
// The beasts' armour (vr_beastarmour.cpp; vr_agarmor.qc VR_BeastArmour_*): ragdollbone(e, [what, 0, 0], QVR_ARMOR_BEAST)
// 0 e's kind's worn-mask bits (its slots and its parts breaking on their own, 1024-16384; 0 not a beast), 1 its cuirass
// group, 2 the pieces' entities drawn this frame (the tests), [3, bit] how many pieces that bit has, [4, bit] the slot it
// is worn with (-1 none), [5, bit] the ways its slot's share is split for it (VR_AgArmor_ShareOf); limbmodel(e, QVR_ARMOR_BEAST_MODEL - (bit + 16 x n)) that bit's nth piece's model ("" none), a
// name the engine keeps; limbpiece(e, bit + 16 x n, 10 / 11) its place.
float QVR_ARMOR_BEAST = -1006;
float QVR_ARMOR_BEAST_MODEL = -2100;
float QVR_ARMOR_CLIENT = -1001; // ragdollbone(e, [what, 0, 0], ...): the client's word on e's armour (the tests): 0 type, 1 pieces, 2 wear at 2/3 (.vr_ar_wear), 3 at 1/3 (.vr_ar_wear2); -1 none
// The worn backpack (vr_wornpack.qc; the engine's vr_box3d_wornpack.cpp): ragdollbone(e, [what, player's number, hand],
// QVR_WORNPACK) 0 whether e's ragdoll wears it (1; 0 not, -1 no ragdoll), 1 torn off its ragdoll, 2 the pull (N) of that
// hand's hold if it is on e's pack (-1 none), 3 that hold's stretch (units); ragdollbone(e, p, QVR_WORNPACK_AT) how far
// p is from e's worn pack (-1 none worn); limbpiece(e, 0, 20 / 21 / 22) its model's origin / angles / its box's middle;
// limbpiece(e, 0, 30) all four of 20..23 found at once (its 20 returned), then 31 / 32 / 33 that call's 21 / 22 / 23.
float QVR_WORNPACK = -1003;
float QVR_WORNPACK_AT = -1004;
float QVR_ARMOR_PIECE_BONES = -1002; // ragdollbone(e, [piece, 0, 0], ...): the rig's bones that piece rides (bits, as ragdolllimbs'); 0 none
float(entity e, float what, ...) ragdolllimbs = #0;
string(entity e, float bone) limbmodel = #0;
vector(entity e, float bone, float what) limbplace = #0;
// The piece a cut at `bone` (-1 the head) takes (just cut: the piece cut; a body gibbed whole: the limb as it is): what 0
// {kg it weighs (its share of e's ragdoll's mass by the kind of limb: a hand a little, a thigh a lot), the ragdoll's
// mass, that share}; 1 its
// cut end (the joint) in its model's space (units, unscaled: modelpoint turns it). '0 0 0': none.
vector(entity e, float bone, float what) limbpiece = #0;
float(entity e, vector p, ...) ragdollhead = #0; // [float neck]: units from the neck that count (at least 4)
// The physics sounds' impacts from e (a prop, a ragdoll, a corpse; vr_physsound.cpp): what 0 how many played since the
// map began, 1 the time of the last (-1 none), 2 its volume.
float(entity e, float what) physsoundinfo = #0;
// A shot's push: the first loose prop between `start` and `end` (a health box, a gib, a weapon lying about: traces pass
// through them) pushed as physicspush where the shot goes in. That prop, or world.
entity(vector start, vector end, vector vel, float mass) physicsshot = #0;
// The Box3D prop's velocity relative to `rel` kept by `keep` (0 .. 1), no faster than `maxSpeed` (0: any), `add` added; its
// spin kept by `keepSpin`: on its body, so that a physicspush after it this frame adds to it (a .velocity written would
// override both). FALSE if it is not Box3D's.
float(entity e, vector rel, float keep, float keepSpin, float maxSpeed, vector add) physicsdamp = #0;
// The grappling hook's physical rope (engine vr_ropesim.cpp; vr_grapple.qc VR_Grapple_RopeShape): ropestep steps it (once
// a frame; its chain from `gun` to `end`, falling, lying, never through the world or props but `skipA`, `skipB`) and
// gives the taut path's length from `game` (the body, or the gun) to `end`; ropepivot its first corner from `game` (0),
// from `end` (1), or '(beyond the first, beyond the second, the whole path)' (2); ropesend its points to the clients for
// the beam of `owner` and `beamId` (drawn through them).
float(entity hook, vector gun, vector game, vector end, float length, entity skipA, entity skipB) ropestep = #0;
vector(entity hook, float which) ropepivot = #0;
void(entity hook, entity owner, float beamId) ropesend = #0;
// The quick reel-in along the rope's path: the hook's new place, `remaining` units of the path left from `gun` round its
// corners (the hook now at `end`); the corners passed are gone, and ropepivot reads the path after it (from the gun).
vector(entity hook, vector gun, vector end, float remaining) roperetract = #0;
// The rope of `owner`'s beam `beamId` ended: its hook's rope is another beam's now (the client takes the old one away).
void(entity owner, float beamId) ropeend = #0;
float(entity e, entity player) carry2hoff = #0; // held in both hands: which have been pulled off it (1 the off hand, 2 the main; vr_carry_two_hands_detach)
void(entity e, entity player, float hand) carry2hkeep = #0; // held in both hands, now by `hand` alone: moved onto its grip there
float(entity e, vector point, float hand) carryreach = #0; // whether self's hand can take hold of it: its fist touches its drawn surface (vr_carry_grab_bias; point: the hand's, unused)
void(vector ang) makeforward = #0; // sets v_forward
vector(entity e, float max) modelbounds = #0; // the model's mins (max 0) or maxs, in model space
// The drawn box of e's model (as drawn: a weapon model's own scale and offset, its model_scale and model_offset), not
// turned, about its origin: its mins (max 0) or maxs. modelbounds is the model's raw box, not where a weapon model is drawn.
vector(entity e, float max) drawnbounds = #0;
// The model_offset putting the middle of e's drawn box (its model_scale as now, its model_offset ignored) at `at`.
vector(entity e, vector at) modeloffsetto = #0;
vector(entity e, vector a, vector b) shapenearest = #0; // QVR: the point of e's shape (its Box3D body's, as it lies or is held: its hull, a gun's convex pieces) nearest the segment a..b; without a body its box's
float(entity e, float ssgOpen) loadportof = #0; // QVR: a gun lying about (its model, as it lies): its loading port's point, way in and opening's way into e.loadportpos, .loadportaxis, .loadportface (the super shotgun's barrels turned down ssgOpen degrees); FALSE (them zero) if it has none
vector(entity e) modelcentre = #0; // the middle of the drawn model (turned with it, scaled and offset as drawn), in the world
// findradius's chain (the same order) less what has no model or whose modelcentre is out of the cone from org along dir
// (a unit vector) whose cosine is mincos (a little wider: test each again), or within a unit of org.
entity(vector org, float rad, vector dir, float mincos) findcone = #0;
void(vector v1, vector mins, vector maxs, vector v2, float nomonsters, entity forent) tracebox = #0; // traceline with a box
// Precise hit detection (engine vr_hitmodel.cpp): shots, missiles, the grappling hook, melee
// blows and thrown things meet a monster's (or a corpse's) model as drawn, grown by their class's tolerance
// (vr_hit_tolerance_*), not Quake's box round it. Added to a traceline's "nomonsters" (FALSE, MOVE_HITGIBS): monsters are
// met at their models, the class in the two bits above (a missile's move has it from .vr_hitclass). A monster
// without a model to go by (no Quake .mdl): its box.
float MOVE_HITMODEL = 512;          // a gun's shot (vr_hit_tolerance_guns)
float MOVE_HITMODEL_GRAPPLE = 1536; // the grappling hook's (MOVE_HITMODEL + 1 * 1024)
float MOVE_HITMODEL_MELEE = 2560;   // a melee blow's (+ 2 * 1024)
float MOVE_HITMODEL_THROWN = 3584;  // a thrown thing's (+ 3 * 1024)
float MOVE_PORTALS = 4096;          // QVR, traceline: on through the teleporters it crosses (vr_portals.cpp, vr_portals_walk)
float MOVE_HITPASS = 8192;          // QVR, traceline: the ignored entity is hit too (a shot's piece come out of a teleporter: you, at your own image)
float HITCLASS_GUNS = 0;
float HITCLASS_GRAPPLE = 1;
float HITCLASS_MELEE = 2;
float HITCLASS_THROWN = 3;
float VR_HITMODEL_REACH = 96; // units a model is found out of its box (an ogre's chainsaw reaches 33 out; a walking monster drawn behind it, a dog's step 64): the engine's MOVE_HITMODEL_REACH
float(entity e) hitmodel_target = #0; // whether e's model is what is hit (the option on; a monster or corpse with a Quake model)
// The segment a..b (a sphere of `radius` plus the class's tolerance) against e's model as drawn: where along it (0..1)
// it first meets it (0: it starts in it), -1 missed; -2: e's model is not tested (the option off, not a target).
// hitclass -1 (the hose cut, vr_ad_enemyguns.qc): e a tank lying about, its hose to its gun as the engine draws it: how
// far along the hose (0 at the tank, 1 at the gun) its nearest point within `radius` of a..b is (trace_endpos that
// point), -1 missed, -2 no hose drawn (vr_adtank.cpp, a listen server's).
float(entity e, vector a, vector b, float radius, float hitclass) hitmodel_segment = #0;
// Lag compensation's scope (vr_lagcomp.cpp, MP_PLAN.md B8c): with e a remote client, the players and monsters put back
// where his screen showed them (their places, poses, a player's hands) -> 1, then lagcompend() puts them back keeping
// what the scope did to them; 0 (nothing moved: single player, the listen host's own client, nested): no lagcompend.
// Only queries go inside (melee's sweep, a bash's find): the blow is dealt where they are.
float(entity e) lagcompbegin = #0;
void() lagcompend = #0;
// (tests) the scopes begun since the server started (which 0), or the begins that found one open and skipped (1).
float(float which) lagcompcount = #0;
// The segment a..b, a sphere of `radius`, against any entity's Quake .mdl as drawn (a prop's, an item's: not only a
// monster's): where along it it first meets it (0: it starts in it), -1 missed, -2 no such model (a brush model: its box).
float(entity e, vector a, vector b, float radius) hitmodel_any = #0;
// The level gap between a player's body and a monster's as their moves meet in the engine (units; 0 touching): the boxes
// as the hull code narrows them (vr_hull_ent_width, vr_mhull_ents) and insets them (vr_body_monster_inset), not the
// 32-wide ones QC sees. The shoulder charge's contact.
float(entity player, entity monster) bodygap = #0;
// The point of e's Quake .mdl as drawn (a monster's, a corpse's, a ragdoll's as its parts carry it, a player's) nearest
// p, as an anchor on its surface (x its triangle, y and z where on it); trace_endpos the point, trace_plane_normal the way
// out there, trace_plane_dist how far p is from it. x -1: no such model (the trace globals untouched).
vector(entity e, vector p) modelanchor = #0;
// Where that anchor is on e's model as drawn now (it moves with the model); trace_fraction 0 (and e's origin): no longer
// there (another model).
// An anchor whose x is -2 - n: vertex n (the .mdl's order) of e's model, as drawn now (vr_armedgrunt.qc modelvertex: an
// armed grunt's hands and its model's hidden gun).
vector(entity e, vector anchor) modelanchorpoint = #0;
// The point p on e's drawn model as it is on the model standing (its stand frame), at e's origin, turned with its yaw
// (where positional damage's head sphere and regions are); p itself if e is no target.
vector(entity e, vector p) hitmodel_rest = #0;
// The body part (VR_REGION_*) of the triangle of e's drawn model that p is on (hitmodel_rest's): its rig's bones' (arm
// bones VR_REGION_ARM, legs VR_REGION_LEG, the head VR_REGION_HEAD, the torso VR_REGION_BODY); VR_REGION_NONE when e is
// no target, its model has no rig, or the triangle is of no one part (PositionalPointRegion then decides by its place).
float(entity e, vector p) hitmodel_part = #0;
// Where along the segment a..b (0..1) it first crosses e's model itself as drawn: no tolerance, no thickness (where a
// blade's line meets the flesh, not its grown shell: VR_Decap_ZonePoint); -1 none, or e is no target.
float(entity e, vector a, vector b) hitmodel_skin = #0;
// Shooting yourself (engine vr_selfshot.cpp; vr_selfshot.qc): the segment a..b (a sphere of `radius` swept along it)
// against pl's own drawn body and hands (pl the listen server's own player in a headset, else nothing): how far along
// it first meets a part not in `skip` (1 << QVR_SS_PART_*; 0: it starts inside), -1 none.
float(entity pl, vector a, vector b, float radius, float skip) selfhit_segment = #0;
// 0 the part the last selfhit_segment or missile met (-1 none); 1 the precise wounds painted on you; 2 how far the last
// landed from its point; 3 its part; 4 the parts drawn now.
float(float what) selfhit_info = #0;
// The point `along` the axis of the drawn part (0 one end, 1 the other: a forearm's elbow, wrist); '0 0 0' not drawn.
vector(float part, float along) selfhit_point = #0;
// Debug > Show Hit Zones (vr_debug_hitzones): a zone of e drawn this server frame, in e's own frame (x forward along its
// yaw, y left, z up, from its origin): a box lo..hi (radius 0) or a capsule of `radius` from lo to hi. zone: 0 body, 1
// head, 2 extremities, 3 legs, 4 melee beheading (its colour).
void(entity e, float zone, vector lo, vector hi, float radius) debughitzone = #0;
// (hitzones) The zone (VR_REGION_*) of player e's body as drawn (vr_playerhit.cpp: what shots meet) that a shot along dir
// entering at p met; VR_REGION_NONE: he has no such shape (vr_hit_player_shape 0, single player, his body id's ranger).
float(entity e, vector p, vector dir) playerhitzone = #0;
// (leanaim) Sample point i of player e's drawn body (world): 0 the head's centre, 1 the neck, 2 the torso's middle, 3 and
// 4 the shoulders (off, main), 5 and 6 the hands; '0 0 0': no shape (vr_hit_player_shape 0) or no such point.
// 16 + i: point i of the shape the last call made for e (for points read with no change to him between; questopt2).
vector(entity e, float i) playerbodypoint = #0;
// Debug > Show Disarm Volumes (vr_debug_disarm; vr_disarmviz.qc, the engine's vr_disarmviz.cpp): a shape this server
// frame (world units: a capsule of `radius` round a..b, a sphere where they meet; `kind` VR_DV_*), and a note: `what` 0
// e's state this frame (a label at `at`), 1-5 a disarm-relevant hit there (VR_DV_PARRY...: marked a moment). Nothing
// is kept while it is off.
void(entity e, float kind, vector a, vector b, float radius) debugdisarm = #0;
// Show Directional Parry (vr_dirparry_debug; vr_dirparry.qc VR_DRP_Debug, the engine's vr_dirparryviz.cpp): a line of
// the reading being sent (kind 1 its blade then, 2 and 3 where its way's span begins and ends, 4 your parry line, 5 its
// way, 6 the ideal, 7 the gap), then its note, which ends it: `verdict` (VR_DRP_SHOW_*), where they met, and its numbers
// (score: the score, the threshold, a partial's cut; angle: degrees off the ideal, full marks within, none at; contact:
// the gap, full within, none at; marks: the angle's, the contact's; more: 1 your main hand (0 the off), when on its way
// (s), the swing's speed). 1: shown (0: off, nothing kept).
void(float kind, vector a, vector b) debugdirparry = #0;
// A monster's melee blow as read from its model's frames (vr_blowline.cpp): how many lines its frame now has (0: none), and
// its striker `which` as drawn tau s from now: vr_blow_a its near end, vr_blow_b its far end, vr_blow_more '<how far ahead it
// reaches in its animation> <its length> <its sweep>'.
float(entity m, float tau, float which) blowline = #0;
// Whether monster m's frame now is in a lunge of its block in quakevr/data/monsters.txt (lunge_a_from ..: vr_dirparry.qc VR_DRP_Lunge).
float(entity m) blowlunge = #0;
// Your weapons' lines of late (vr_blowline.cpp; a parry's timing: vr_dirparry.qc VR_DRP_BecameValid): this server frame's (a == b:
// no weapon), and the one `back` frames ago into vr_blow_a, vr_blow_b, returning when it was (-1: none).
void(entity pl, float hand, vector a, vector b) handlineadd = #0;
float(entity pl, float hand, float back) handlineat = #0;
vector vr_blow_a;
vector vr_blow_b;
vector vr_blow_more;
// ... and each held melee weapon's line every server frame as the parry reads it (VR_AG_WeaponLine: back a, front b)
// and last frame's (a0, b0); returns how far (units) its ends are from the drawn weapon's own butt and tip (the
// renderer's last matrix for it), the worse; -1 not measured (off, not drawn lately).
float(entity w, vector a, vector b, vector a0, vector b0) debugdirparryline = #0;
float(float verdict, vector at, vector score, vector angle, vector contact, vector marks, vector more) debugdirparrynote =
    #0;
// The disarm volumes as drawn (vr_disarmhull.cpp PF_disarmhull): what 0 held weapon e, 1/2 humanoid e's hand on side 0/1:
// '<gap of the path a..b to it grown by grow (0 or less: met)> <the path's share where met> <1 found>'; 10-14 the tests'.
vector(entity e, float what, vector a, vector b, float grow) disarmhull = #0;
// Show Disarm Volumes' notes: what 0 e's state this frame (its label), 1-5 a hit (shown a moment), 6 a tug's verdict
// (kept a few seconds over e, printed: VR_AG_TugEnd).
void(entity e, float what, vector at, string text) debugdisarmnote = #0;
// What of you the flame of torch t, held by you, touches (single player: the client's last frame; vr_burn_self,
// vr_burn_drop on): 1 the holding hand, 2 the other hand, 4 the holding arm, 8 the other arm, 16 the torso or legs, 32
// the head (bits), plus 256 times the deepest contact's bit (but the holding hand's); 0 nothing. trace_endpos: where (that
// contact), on the body; trace_plane_normal: the way out of it.
float(entity t) torchflametouch = #0;
// A map flame capsule against player p: same bits, 1/4 off hand/arm, 2/8 main; deepest includes both hands.
// parts selects eligible contacts (15 hands/arms, 48 torso/legs/head, 63 all).
// A negative radius only requests tracked body shapes for the next frame (returns 0).
float(entity p, vector a, vector b, float radius, float parts) mapflametouch = #0;
float(entity p) playerstepsilent = #0; // QVR: the old footsteps' trigger: this player's step is the drawn feet's now, or just was (vr_playersteps.cpp)

float(string s) cvar_hmake = #0;
float(float h) cvar_hget = #0;
void() cvar_hclear = #0;
// QVR: setting h (a cvar_hmake handle) as player p chose it: a per-player preference (vr_clientprefs.cpp: grip, reload,
// holster modes, gun angles...) in multiplayer is his own; else cvar_hget(h). (cvar_hget itself answers a preference
// with self's when self is a player -- the server's if he has none: a bot -- else other's when other is one.)
float(entity p, float h) clientpref = #0;

float() worldtext_hmake = #0;
void(float h, string s) worldtext_hsettext = #0;
string(float h) worldtext_hgettext = #0; // (what the server's list holds; the tests read it)
// The tests' look at the panel boards' image (gadget::panelBoardRead): a part of it (the panel's pixels: 250 x 40, y down). what
// 0 how much is inked, 1 its checksum, 2 1 while there is an image at all, 3 its ink's red over its green; -1 when it doesn't hold
// `text` yet.
float(string text, float x, float y, float w, float h, float what) panelboard_read = #0;
void(float h, vector v) worldtext_hsetpos = #0;
void(float h, vector v) worldtext_hsetangles = #0;
float(entity trig, entity who) portal_handles = #0; // QVR: the engine carries this player (or monster: vr_portals_monsters) through the teleporter (vr_portals_walk)
float() portal_crossings = #0;       // QVR: how many teleporters the last MOVE_PORTALS traceline went through (0 none)
vector(float i) portal_entry = #0;   // QVR: ... where it went into the i-th (from 0)
vector(float i) portal_exit = #0;    // QVR: ... where it came out of it
vector(vector v) portal_turn = #0;   // QVR: v turned as that traceline was by its teleporters
float() portal_from_image = #0;      // QVR: 1 if that traceline began at your image, a muzzle held through a teleporter (it may hit you: MOVE_HITPASS)
entity(vector from, float range, vector aim, float mincos) findportalcone = #0;
vector(vector from, vector point) portal_pullimage = #0;
vector(entity e, vector hand, float begin) portal_pulltarget = #0;
void(float h, float v) worldtext_hsethalign = #0;
void(float h, float v) worldtext_hsetscale = #0;

// A tip for new players placed in a map (func_vr_tip, QC/vr_tips.qc; Quake/vr/vr_tips.cpp). The server owns the list
// and sends it to every client (and the whole list to each client as it spawns); a handle is one of its tips.
float() vr_tip_make = #0;
void(float h, string s) vr_tip_setname = #0;   // its name: its key in tips_seen.txt, with the map's
void(float h, string s) vr_tip_settext = #0;   // its text (\n new lines)
void(float h, vector v) vr_tip_setpos = #0;    // its point in the map
void(float h, entity e) vr_tip_setentity = #0; // what it follows, live (world: a fixed point)
void(float h, float v) vr_tip_setdistance = #0; // how near it must be (units; 0: vr_tips_distance)
void(float h, float v) vr_tip_setsize = #0;    // its screen's text size (0: vr_tips_size)
void(float h, float v) vr_tip_setdelay = #0;   // seconds near before it shows (< 0: vr_tips_delay)
void(float h, float v) vr_tip_setflags = #0;   // qvr::tips::Flags (QVR_TIP_* below)

void(vector org, string text, vector colour, float scale) floattext = #0; // a text rising from `org` and fading (1.5 s), facing the viewer, for every client
// `text` floating in the middle of `player`'s view (eye level, as VR Calibration's text; not the wrist's hologram) for
// `seconds`; without a headset, a centre print held that long (target_vr_message; vr_server.hpp). No new tip meanwhile.
// `kind` 1: the Survival Arena's (VR_ARENA_Show): the wrist gadget's hologram shows it instead, with the player's
// vr_arena_wrist (gadget::arenaMessage). panelboard_read's what 4..8 read them there (the tests': vr_gadget.hpp).
void(entity player, string text, float seconds, optional float kind) viewmessage = #0;
// The places the player can walk to from `start` (his origin, standing): a walk over a lattice `grid` apart, each move
// as he walks (his box, a step up or down of 18 at most, never off a ledge or up a slope too steep), `most` at most;
// how many: navplace(-1, start, grid, most)_x (vr_builtins.cpp; Survival Arena's supplies, vr_arena_supply.qc).
// navplace(i): the last walk's place i (his origin standing there; '0 0 0' past the last).
vector(float i, ...) navplace = #0;

void(float to, vector v) WriteVec3 = #0; // three WriteCoords

float() highlighting = #0; // a highlight log is running (vr_highlights; vr_highlights.qc)
// A moment for the highlight log: its kind, score (0: the kind's own), what it was done to, with what, and the game time
// it began (0: now).
void(string kind, float score, entity subject, string detail, float since) highlight = #0;
float(vector at) stealthlight = #0; // QVR: the light at a point (128: Quake's full light; the dynamic lights too, not the host's own flashlight's); -1 unknown (vr_stealth.cpp)
vector(entity player, float what) flashlightbeam = #0; // QVR: the player's flashlight as his client lit it (each coop player's own): what 0 its lens, 1 its axis, 2 '<on> <range> <cos of its cone's half angle>' ('0 0 0' off)
vector(float kind, float dual, float field) dazzletweak = #0; // QVR: the Dazzle Studio's tweak of an armed humanoid kind's shield pose (quakevr/data/dazzle.txt; vr_dazzledata.cpp): its single (0) or dual-wielding (1) set, field 0 the hand's offset, 1 the hand's turn (pitch yaw roll), 2 the elbow's pole, 3 '<twist> 0 0', 4 the gun hand's offset, 5 the gun hand's turn, 6 field 1 as a rotation vector (axis x degrees) ('0 0 0' none)
float(entity player) clientlight = #0; // QVR: the light on that player as his own client measured it (as stealthlight); -1 unknown (vr_stealth.cpp)
void(float what) stealthprofile = #0; // QVR: 1 begins, 0 ends the stealth AI's work as the profiler's "stealth" scope (vr_profile); -1 at a frame's start (vr_stealth.cpp)
float(vector a, vector b) pvsvisible = #0; // QVR: whether b is in a's potentially visible set (a noise round a corner, not through solid walls)
// QVR: traceline (its trace_* globals) on through what can be seen through: fences and grates ('{' alpha-tested
// textures) and entities drawn see-through (alpha under 1); how many it went through (vr_stealth.cpp)
float(vector v1, vector v2, float nomonsters, entity forent) traceseethrough = #0;
float(float v) anglemod = #0; // v wrapped into [0, 360) (vr_builtins.cpp)

// The melee history of a hand's blow `b` (vr_melee.qc VR_Blow: the ring of its last poses, VR_Melee_Track), looked back
// through from the newest pose (vr_builtins.cpp; the look-back times are in Quake/vr/vr_melee_shared.h):
// - meleerun: how far the far end (or, `xGrip`, the grip) has come towards where it goes now (m): the most of its
//   displacement along its way now, looking back VR_MELEE_RUN_TIME at most (a wave's back and forth cancels).
// - meleewristspeed: the wrist's own speed (m/s): its net travel over the last VR_MELEE_WRIST_TIME, over that time. The
//   hand turned in place (a wiggle: the controller and the tip flick fast) barely moves it; a swing, a stab, a punch
//   carry it along.
// - meleewiggled: whether the grip went back the other way nearly as fast (VR_MELEE_WIGGLE_BACK of its speed now)
//   within VR_MELEE_WIGGLE_TIME: wiggled, not swung (whatever the hand holds: VR_Melee_Wiggled spares fists).
// - meleegripago: where the grip was `xBack` s ago (from the head, in the play space, metres; as far back as the
//   history goes).
float(entity b, float xGrip) meleerun = #0;
float(entity b) meleewristspeed = #0;
float(entity b) meleewiggled = #0;
vector(entity b, float xBack) meleegripago = #0;
// Heavy handling (vr_heavy*): meleearc, the far end's smooth arc just now (m: steady way, no reversal, at least `xFloor`
// m/s; 0 if under vr_heavy_swing_time); weaponheft, a weapon's weight class (0 light .. 1; Weapon Weights' Heft).
float(entity b, float xFloor) meleearc = #0;
// Show Melee Blades (vr_debug_melee_blades; vr_meleeshow.hpp): a hand's sweep or blow for the view, only while it is on
// (VR_Melee_Show). `xWhat` 0 begins the hand's frame (xA the hand, xB the tip, xV 1 fast enough to strike); 1 the near
// end (xA); 2 a swept line (xA to xB); 3 a head's box (admeleehead's corners); 4 the head's line; 5 its model +y (xA);
// 6 a blow landed (xA where, xV its damage or -1).
void(float xHand, float xWhat, vector xA, vector xB, float xV) meleeshow = #0;
// The flat throw key's aim (flatxhair2; vr_flatgrenade.qc VR_FlatThrow_Aim, each frame): `xPlayer`'s hand `xHand` winds up
// a throw that would land at `xAt` let go now (-1: none); the local player's only, for the visor crosshair (flatxhair).
void(entity xPlayer, float xHand, vector xAt) flatthrowaim = #0;
// (xhairmiss) While `xPlayer`'s hand `xHand` winds up a flat throw, how far that hand will have moved when the thing leaves
// it (the follow-through's vr_flat_throw_release_time, as the view poses it); the local player's only, else '0 0 0'.
vector(entity xPlayer, float xHand) flatthrowfrom = #0;
// (xhairmiss) Where a weapon of model `xModel` (precached) thrown has its centre of mass (its Box3D body's hull's centroid),
// in its entity's axes off its origin (x forward, y left, z up); '0 0 0' unknown.
vector(string xModel) weaponmasscentre = #0;
// Show Melee Arcs (vr_enemy_melee_arc_show): an armed humanoid's swinging weapon `xWeapon` this frame, drawn as a hand's
// sweep is (meleeshow's `xWhat` 0, 1, 6; vr_meleerules.qc VR_MeleeArc_ShowSwings); world records nothing. Returns the
// frames the view drew any armed humanoid's swing (the tests). World with `xWhat` -2: 1 if a remote client draws them
// (his own Show Melee Arcs on: the swings go to him, mparcs), else 0.
float(entity xWeapon, float xWhat, vector xA, vector xB, float xV) meleeshowfoe = #0;
// A line on Embedded Blades' debug panel (vr_debug_embed; axestick::debugDraw).
void(string xText) embedsay = #0;
void(entity xBlade, entity xBody, vector xAt, vector xDir, float xStrength) bladewound = #0;
float(entity xBlade) bladewoundage = #0;
// A blade just thrown with `xSpin` (rad/s): the spin about the same axis, within xLeast..xMost times it, that brings its edge
// or point round to lead where its arc meets something (axestick::timeSpin); not a blade, or nothing met: xSpin.
vector(entity xBlade, vector xSpin, float xLeast, float xMost) bladespinto = #0;
// weaponheft's `kick` 1: its heavy recoil in one hand instead (deg/s up a shot: vr_heavy_recoil_kick x heft x its own).
float(string model, optional float kick) weaponheft = #0;
// The impact table (Quake/vr/vr_impacts.cpp; its keys VR_MAT_*, VR_HIT_*: vr_impact_shared.h). impact: the effect of a
// `kind` hit on a thing of `material` at `org` (one particle2 message: its preset, count from `amount`, its direction
// from `dir`), the preset sent (0: none). impactsound: a sample of that row's sound set in `slot` (VR_IMPACT_SOUND,
// _LAYER, _OVER), picked with one random() number; "" when the row has none (no number drawn).
#include "../Quake/vr/vr_impact_shared.h"
float(float material, float kind, vector org, vector dir, float amount) impact = #0;
string(float material, float kind, float slot) impactsound = #0;
// Where on a body a hit struck (positional damage's part, the hit record's hit_zone, the engine's hit reaction regions):
// VR_REGION_* (one vocabulary both sides read).
#include "../Quake/vr/vr_region_shared.h"
float(string path) fileexists = #0; // whether a file is in the search path (data that may not be installed)
// QVR: player p's avatar body as his dead body takes it (vr_deathdoll.qc; the engine's mpavatar::serverBody): x his build (0..3:
// progs/vrdoll_lean, vrdoll, vrdoll_brawny, vrdoll_fem), y its size (the model's units -> world units), z 1; '-1 0 0': none
// (vr_mp_body 0, his body mode none: id's ranger)
vector(entity p) avatarbody = #0;
float(string folder, float track) campaignmusic = #0; // a campaign's own CD track's number (target_vr_music), 0 if not there

// Water splashes (vr_physics.cpp): where a segment first goes into water, slime or lava from the
// open (or out of it), on the surface -- `start` itself if it crosses none (the trace globals are
// left alone); and a splash there, something going `dir` in `strength` hard (4 a shot, 6-15 a hand
// or a thrown thing, 20-50 a body), with its sound (QVR_SPLASH_*; vr_water_splash, vr_water_sounds).
// The next entity after `start` (in edict order) with any of `flags` set in the float field `fld`; world when none: a
// loop over the monsters (findflags(world, flags, FL_MONSTER)...) steps through them alone, in the engine (vr_builtins.cpp).
entity(entity start, .float fld, float flags) findflags = #0;
// Live findflags order, returning only deadline <= now with a nonzero required field; no cached candidates.
entity(entity start, .float fld, float flags, .float deadline, float now, .float required) findflagsdue = #0;
// findflags(), past the entities whose box's centre ((absmin + absmax) * 0.5) is further from `eye` than `range` (vlen) or
// less than `mincos` ahead (normalize(centre - eye) * v_forward), in QuakeC's own float steps: the same entities pass as
// with that test in QuakeC (VR_Stealth_LookAbout's torches and bodies; vr_builtins.cpp).
entity(entity start, .float fld, float flags, vector eye, float range, float mincos) findflagsinview = #0;
// forcegrabbable_think_impl's work on self in the engine (vr_propthink.cpp; `particles`: vr_weapondrop_particles_on):
// water, dust, settling after a throw. FALSE when it did nothing (a progs without the fields).
float(float particles) propthink = #0;
vector(vector start, vector end) liquidentry = #0;
void(vector org, vector dir, float strength, float snd) watersplash = #0;
float(float hands) waterclimb = #0; // QVR: self climbs out of the water by hand now if he can (vr_pmove.cpp waterClimbTry): hands gripping and empty, bit 0 the off hand, 1 the main; 1 lifted out (VR_WaterClimb_Climbed told)
void(entity h, float hand, vector at, float beyond, float reeling, float shortest) grapplehold = #0; // QVR: self held (and reeled while reeling) by hook h's rope this frame (vr_pmove.cpp grappleStep): at its first corner from him, beyond its path past it, shortest the rope's shortest; h.gh_len and h.gh_taut written back (VR_Grapple_Taut told)
float(entity h, float dist, float shortest) grapplereel = #0; // QVR: hook h's reel this frame on a prop or monster dist away (the rope's whole way): h.gh_len shortened (vr_pmove.cpp grappleReel, the player's reel's rule too), never under shortest -> how fast the load should come, braked as it arrives
float(vector move) botmovethink = #0; // QVR: bot self's frame through the moves players' walks run (vr_pmove.cpp, vr_pmove_bots): its stick `move` (.movevect) as one move; 1: it walks through them this frame (botmovewalk), 0: FrikBot's own physics
vector() botmovewalk = #0; // QVR: bot self's walk this frame (gravity, the walk or swim, the steps), linked with its touches -> how far short of its stick's want a wall held it ('0 0 0': not held)
float(entity e) botcarryparms = #0; // QVR: bot e connecting (BotConnect, after SetNewParms): in coop, what a bot of its name had at the last level change (the leavers' rules, vr_coopsave.cpp) into the parm globals -> 1; 0: none kept
float(entity e, vector target, float swingAt, float parry, float windup) botflatpose = #0; // QVR: bot e's hands posed by flat-screen play's code (vr_flatplay.cpp poseBot: one gun or two, aimed at target ('0 0 0': its view), its overhead swing begun at swingAt (0: none) held raised windup s longer than a player's, its guard's share parry) into .handpos/.handrot, .offhandpos/.offhandrot -> its swing's phase: 0 none, 1 the windup, 2 the strike and after
float QVR_SPLASH_SILENT = 0; // the caller plays its own sound
float QVR_SPLASH_SHOT = 1;   // a small plip
float QVR_SPLASH_THING = 2;  // a splash, small or big by strength

void(entity target, float duration) bodyshock = #0;
void(entity target, float left) bodysmoulder = #0; // a burning body's fire goes out in `left` s (0: just out; below 0: doused): it smokes while it burns and a while after (vr_burning.qc)
void(float hand, entity e, float hotspot, float mi, vector org, vector ang) collectfx = #0; // QVR: e, put away by self's hand at that holster or pouch (its model and pose before it was taken), drawn going in on self's client (vr_collect_fx; vr_carry.qc VR_CollectFx_Send); QVR_CFX_INTO_PROP (e the gun lying about): on every client that can see it, whoever self is
void(entity target, float duration) bodyshockdeath = #0; // lightning's lasting shock on a body it killed or struck: arcs crawling over it, fading (vr_shock.qc)
void(entity box, entity player, float hand, float begin) portal_carry = #0;

float(entity observer, entity target, vector from, vector point, float gate) portal_ai_sight = #0;
vector(float gate, vector value, float direction) portal_ai_map = #0;
entity(entity observer) portal_ai_client = #0;
float(float gate, float what) portal_ai_gateinfo = #0;     // QVR: what 0 the gates' count (0: off), 1 a gate's flags (1 active, 2 paired, 4 monsters walk through), 2 its face (an exit: its pair's side; 0 none)
float(entity monster, entity goal) navsteer = #0; // QVR: the yaw toward the next corner of its navmesh path to goal (vr_nav), -1: Quake's chase
float(entity m, float what) navshaft = #0; // QVR: the yaw out of the raised lift's shaft m stands in, -1: in none or it has a reason there (its enemy or goal entity in it); what 1: its reasons set aside (vr_navshaft.cpp)
vector(entity m, vector at) navshaftclear = #0; // QVR: a place for m to walk to, moved out of any raised lift's shaft (vr_navshaft.cpp)
float(entity bot, entity goal, vector wish, float what) navshaftbot = #0; // QVR: a FrikBot bot and the raised lifts' shafts: the yaw out of one it is in with no reason there (its enemy, or goal: its target1 when a thing, world for a waypoint), -2 wait at the edge (its move along wish would take it in), -1 nothing; what 1: it blocked a lift (vr_navshaft.cpp)
float(entity monster) navlink = #0; // QVR: what its last navsteer asks besides the yaw: 0 walk, 1 walk off the ledge (a drop link), 2 stand (waiting for or riding a lift, falling)
float(entity monster, entity goal) navreach = #0; // QVR: 1 a whole navmesh path from the monster's feet to the goal's (vr_nav), 0 none, -1 no navmesh for it (yet)
vector(entity bot, entity goal, float what) navbot = #0; // QVR: a bot's walk on the navmesh (vr_bot_navmesh, frikbot/bot_nav.qc): what 0 plan and steer -> the corner to walk to; 1 that step '<state 1 on, 2 building, 3 no path> <flags 1 walk, 2 hop, 4 arrived, 8 partial> <path left>'; 2 drop its plan; 3 probe '<1 whole, 0 none or partial, -1 building> <length> <corners>'
float(float what) navobstacles = #0; // QVR: props as obstacles (vr_nav_props): 0 what is left to do (0: the navmesh current), 1 props blocking, 2 rebuild batches, 3 tiles rebuilt or given back, 4 the rebuilds' pool ms in all, 5 the worst batch's, 6 its worst main-thread ms
vector(float gate, float what, vector p) portal_ai_gate = #0; // QVR: what 0 its face's middle, 1 its normal (into its room), 2 p held to its aperture, 3 p carried through
