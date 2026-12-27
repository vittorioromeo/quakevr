// vr_fields.inc -- Quake VR entity fields used by the engine: QVR_FIELD(name).
// Each is a member of qfields (Quake/game/game_fields.h) with its row in game_table.cpp, resolved by name
// when the image loads; a field missing from it has offset -1.

// Head, hands and weapons (written from the VR usercmd).
// A table, laid out by hand: not clang-formatted, to the end of the file (docs/vr-port/CODE_STYLE.md, "Formatting and clang-tidy").
// clang-format off
QVR_FIELD(v_viewangle)
QVR_FIELD(vryaw)
QVR_FIELD(handpos)
QVR_FIELD(handrot)
QVR_FIELD(handvel)
QVR_FIELD(handthrowvel)
QVR_FIELD(handvelmag)
QVR_FIELD(handavel)
QVR_FIELD(handthrowpos)
QVR_FIELD(handthrowage)
QVR_FIELD(handthrowflick)
QVR_FIELD(offhandpos)
QVR_FIELD(offhandrot)
QVR_FIELD(offhandvel)
QVR_FIELD(offhandthrowvel)
QVR_FIELD(offhandvelmag)
QVR_FIELD(offhandavel)
QVR_FIELD(offhandthrowpos)
QVR_FIELD(offhandthrowage)
QVR_FIELD(offhandthrowflick)
QVR_FIELD(headvel)
QVR_FIELD(headpos)
QVR_FIELD(muzzlepos)
QVR_FIELD(offmuzzlepos)
QVR_FIELD(loadportpos)
QVR_FIELD(vr_pouch_kind)
QVR_FIELD(vr_pouch_count)
QVR_FIELD(vr_pouch_kind2)  // ammomags: the pouch's left half (a gun's other kind; 0 none)
QVR_FIELD(vr_pouch_count2)
QVR_FIELD(vr_ammomag)      // ammomags: the hands whose guns' ammo follows the rounds loaded (1 off, 2 main)
QVR_FIELD(ammo_lava_nails)    // Rogue's ammo carried (the visor's ammo grid: STAT_QVR_AMMOLAVA ..)
QVR_FIELD(ammo_multi_rockets)
QVR_FIELD(ammo_plasma)
QVR_FIELD(stl_hud) // the stealth gem's readings (QC vr_stealth.qc; STAT_QVR_STEALTH)
QVR_FIELD(vr_ad_hud)     // AD support: AD's artifacts, debuffs and custom keys held (QC vr_ad_items.qc; STAT_QVR_ADHUD)
QVR_FIELD(vr_ad_hudkeys) // AD support: the custom keys' HUD skins (STAT_QVR_ADKEYS)
QVR_FIELD(vr_ad_hudtime) // AD support: the soonest artifact's seconds left (STAT_QVR_ADTIME)
QVR_FIELD(vr_ad_tint)    // AD support: AD's screen tint's colour (QC vr_ad_player.qc VR_AD_Tint; STAT_QVR_ADTINT)
QVR_FIELD(vr_ad_tintden) // AD support: its density, plus 256 for a cinematic camera's fade (STAT_QVR_ADTINTDEN)
QVR_FIELD(ad_part_emitter) // AD support: an AD light's particle emitter (the toolgun spawn sweep: vr_toolgun.cpp sweepCheck)
QVR_FIELD(vr_ad_hudart1)   // AD support: the gadget's AD page: the artifacts' seconds left (STAT_QVR_ADART1, ADART2)
QVR_FIELD(vr_ad_hudart2)
QVR_FIELD(vr_ad_huddebuff) // AD support: ... the debuffs (STAT_QVR_ADDEBUFF)
QVR_FIELD(vr_ad_hudup)     // AD support: ... the carried weapons' upgrades (STAT_QVR_ADUPGRADES)
QVR_FIELD(vr_dw_hud)       // Dwell support: Dwell's powerups' seconds left (QC dwell/dw_items.qc; STAT_QVR_DWPOWER)
QVR_FIELD(vr_ad_skyfog)    // AD support: the sky fog AD set, + 1 (QC vr_ad_bridge.qc VR_AD_SkyFog; STAT_QVR_ADSKYFOG)
QVR_FIELD(vr_climb_ladder) // AD support: a ladder's volume, climbed by hand (QC vr_ad_player.qc; vr_climb.cpp ladderHold)
QVR_FIELD(offloadportpos)
QVR_FIELD(loadportaxis) // the way a round lies going in at each gun's port (vr_reload.qc VR_Reload_LooseFrame)
QVR_FIELD(offloadportaxis)
QVR_FIELD(loadportface) // and the way its opening faces
QVR_FIELD(offloadportface)
QVR_FIELD(launchofs) // where a held gun's projectile leaves from, from its muzzle in the shot's frame (vr_adcrossbow.cpp)
QVR_FIELD(offlaunchofs)
QVR_FIELD(vr_ammo_pass) // a loose round passing through a player's guns to their ports: the hands (vr_reload.qc; vr_box3d.cpp reachSkips)
QVR_FIELD(vr_ammo_passer) // and the player
QVR_FIELD(vr_ammo_passgun) // a loose round passing through a gun lying about to its port: that gun (vr_reload.qc VR_Reload_PropsFrame; vr_box3d.cpp preSolve)
QVR_FIELD(vr_ammo_wid)   // a magazine: the gun it fits (vr_reload.qc; 0 not one): its loot beam's fullness (vr_server.cpp, U_QVR_WEAPONUID)
QVR_FIELD(vr_ammo_count) // and its rounds
QVR_FIELD(vr_ammo_cap)   // and the rounds it holds full (0: unknown, an older save's)
QVR_FIELD(carry_player)  // a box or round carried in a hand (vr_carry.qc): who carries it (no loot beam while carried)
QVR_FIELD(carry_2h)      // ... in both hands (vr_geomoddoors_test: a piece taken with two)
QVR_FIELD(magboxpos) // the main hand's gun's attached magazine, a box: its middle and half-axes (vr_reload.qc)
QVR_FIELD(magboxx)
QVR_FIELD(magboxy)
QVR_FIELD(magboxz)
QVR_FIELD(offmagboxpos)
QVR_FIELD(offmagboxx)
QVR_FIELD(offmagboxy)
QVR_FIELD(offmagboxz)
QVR_FIELD(ammopouchpos) // where the rounds stand in the ammo pouch, a box: its middle and half-axes, z up along them (vr_reload.qc pouch reloading)
QVR_FIELD(ammopouchx)
QVR_FIELD(ammopouchy)
QVR_FIELD(ammopouchz)
QVR_FIELD(shotrot)
QVR_FIELD(offshotrot)
QVR_FIELD(vrbits0)
QVR_FIELD(mainhand_lastgrabtime)    // the grips pressed and let go (QC VR_HandGrabUtil_StartedHandGrabbing): vr_physics.cpp gripStarted
QVR_FIELD(offhand_lastgrabtime)
QVR_FIELD(mainhand_lastreleasetime)
QVR_FIELD(offhand_lastreleasetime)
QVR_FIELD(offhand_hotspot)
QVR_FIELD(sawcord)
QVR_FIELD(vr_flatscreen) // this player plays flatscreen (-flatscreenmode: his client's move; vr_server.cpp): QC VR_FlatPlay
QVR_FIELD(worldtext) // a button's label: "{vronly}" first, a headset's button (flatpress::refuses)
QVR_FIELD(handdrop)
QVR_FIELD(handsynth)
QVR_FIELD(vr_prone) // the player lies down (vr_prone: vr_hull.cpp isProne; vr_server.cpp): QC PlayerJump does nothing
QVR_FIELD(vr_movejump) // a remote client's jump runs in his moves (vr_predict.cpp): QC PlayerPreThink leaves it (0 there: QC's)
QVR_FIELD(vr_moveswim) // ... and the water's drag (vr_predict.cpp): QC WaterMove leaves it (0 there: QC's)
QVR_FIELD(vr_movewaterjump) // ... and Quake's jump out of the water (QC sets it: CheckWaterJump leaves it to the moves)
QVR_FIELD(vr_movetakes) // what else QC leaves to his moves (vr_predict.cpp sets it: bit 0 the hands' climb out, 1 the grapple's rope)
QVR_FIELD(vr_movegrapple) // the hook whose rope his moves hold and reel him by this frame (QC VR_Grapple_ServiceAnchor; B8j part 4)
QVR_FIELD(vr_movegrapple_at) // ... its rope's first corner from him
QVR_FIELD(vr_movegrapple_rope) // ... x its path beyond the corner, y the shortest, z the reeling hands (bits 0-1) and the gun's hand plus one (bits 2-3)
QVR_FIELD(gh_len) // a grappling hook's rope: its length (vr_grapple.qc; the moves' and grapplehold's, B8j part 4)
QVR_FIELD(gh_speed) // ... the reel's full speed
QVR_FIELD(gh_stamina_mult) // ... its stamina's share
QVR_FIELD(gh_reel) // ... reeling since then (0: not)
QVR_FIELD(gh_payout) // ... the unreel's speed now
QVR_FIELD(gh_taut) // ... taut last frame
QVR_FIELD(vr_stand) // the head's height, a share of his standing (calibrated) eye height (1 standing; vr_server.cpp): QC's shoulder charge
QVR_FIELD(vr_posetime) // the client's poses' time (VrMove::poseClock): QC vr_melee.qc VR_Melee_Track
QVR_FIELD(mainhand_hotspot)
QVR_FIELD(button3)

// Hand and weapon touching.
QVR_FIELD(handtouch)
QVR_FIELD(vr_wpntouch)
QVR_FIELD(touchinghand)
QVR_FIELD(handtouch_hand)
QVR_FIELD(handtouch_ent)
QVR_FIELD(ishuman)

// Physics.
QVR_FIELD(think2)
QVR_FIELD(vr_rigid)
QVR_FIELD(vr_spin)
QVR_FIELD(vr_pickup_spin) // a weapon pickup drawn as its prop (no EF_ROTATE): drawn spinning as a pickup while not a rigid body (U_QVR_SPIN)
QVR_FIELD(vr_impact) // a prop's hits (vr_box3d.cpp): .void(float speed) called with how hard it hit something (m/s)
QVR_FIELD(throwhit) // QVR_THROWHIT_NEVER_HIT (0) while a thrown thing's throw lasts (vr_box3d.cpp's hit box)
QVR_FIELD(vr_mount) // 1 attached to a wall or a surface (QC vr_mount.qc): the ragdolls' body hits meet it (vr_box3d_step.cpp callBodyHits)
QVR_FIELD(throwstabilize)    // a thrown weapon's settling after it lands: degrees a think towards lying flat (vr_propthink.cpp)
QVR_FIELD(throwstabilizedim) // ... and which of its angles (0 pitch, 1 yaw, 2 roll)
QVR_FIELD(vr_blocksight) // a solid prop monsters can't see through (a crate, an explosive box: sightblocked, vr_crates.cpp)
QVR_FIELD(vr_shot_radius)  // a grenade shots set off (vr_hitmodel.cpp VR_ShotTargetClip): the half size of the cube shots meet round its middle; 0 none
QVR_FIELD(vr_shot_ownfrom) // and when its owner's own shots start to meet it (not as it leaves his launcher or hand)
QVR_FIELD(nextthink2)
QVR_FIELD(lastwatertime)

// A thrown axe stuck in something (vr_axestick.cpp, Quake/game/vr_axestick.cpp).
QVR_FIELD(vr_stick_kind)   // 0 not stuck; 1 the level or a brush entity; 2 a prop; 3 a monster's model; 4 a monster's box; -1 came out
QVR_FIELD(vr_stick_ent)    // what it is in (world: the level)
QVR_FIELD(vr_stick_ofs)    // its origin in that thing's frame
QVR_FIELD(vr_stick_ang)    // its turn in that frame (angles as a brush model's)
QVR_FIELD(vr_stick_anchor) // kind 3: the model's triangle, and where on it (tri, u, v)
QVR_FIELD(vr_stick_edge)   // which blade
QVR_FIELD(vr_stick_at)     // the engine's, each frame: the middle of the blade's edge in the world, and
QVR_FIELD(vr_stick_dir)    // the way the blade faces (into what it is in)
QVR_FIELD(vr_stick_wiggle) // QC's: degrees the axe is rocked about its edge (a force grab's tug)
QVR_FIELD(vr_stick_vel)    // in flight: its velocity and
QVR_FIELD(vr_stick_spin)   // spin at the last step (a change: it hit something, and never sticks after)
QVR_FIELD(vr_stick_embed)  // how it stuck (weapons.txt embed: 1 by its point, 2 by its edge)
QVR_FIELD(vr_stick_depth)  // by its point: units from the tip back to where it went in
QVR_FIELD(vr_stick_sag)    // by its point, in the level: degrees it sags under its weight now, and
QVR_FIELD(vr_stick_sagv)   // how fast (degrees a second)
QVR_FIELD(vr_stick_slide)  // QC's: units it has slid along its axis since it stuck (+ deeper, - out: a hand's hold)
QVR_FIELD(vr_stick_goal)   // a held stab's: the depth (units from the tip) it goes on to as it enters (0: there)
QVR_FIELD(vr_stick_bladelen) // a held stab's: the blade's length (units)
QVR_FIELD(vr_stick_loose)  // QC's: in an arm or a leg: its turn follows the limb's eased (vr_embed_limb_follow), not rigidly
QVR_FIELD(vr_stick_base)  // the engine's: its angles before the hand's leeway and the tug's shake (what easeOnBody eases from)
QVR_FIELD(vr_stick_lean)  // the engine's: the leeway's turn now (axis times degrees, eased)
QVR_FIELD(vr_stick_shake) // QC's: how near the tug is to tugging it out (0..1: the shake, vr_embed_tug_shake)
QVR_FIELD(vr_stick_freecheck) // the engine's: when its handle was last checked for being in the body (vr_embed_handle_free)
QVR_FIELD(vr_stick_freed) // the engine's: degrees its handle was turned out of the body, all told (for the test)
QVR_FIELD(vr_stick_lost) // the engine's: since when what it is in can't say where it is (its triangle squashed: QC drops it)
QVR_FIELD(vr_hold_rot0)   // QC's: the handle hand's angles as it took hold (the leeway is from them)
QVR_FIELD(vr_hold_player) // QC's (vr_embedhold.qc): who holds a blade stuck in a body, for the debug view
QVR_FIELD(vr_hold_hands)  // the hands on it (bits: 1 the off hand, 2 the main)
QVR_FIELD(vr_hold_handle) // the hand on it by its handle: the spring's
QVR_FIELD(vr_hold_err)    // units of the hand's motion along its axis the blade hasn't followed
QVR_FIELD(vr_hold_off)    // and off its axis
QVR_FIELD(vr_hold_far)    // QC's: cm further from the wound than the hand held it, and its limit
QVR_FIELD(vr_hold_farmost)
QVR_FIELD(vr_hold_stick)  // QC's: cm the hand moves before it does, now
QVR_FIELD(vr_embed_off)    // on a player: the blade its off hand holds in a body (VR_HOLD_EMBED: QC, world none)
QVR_FIELD(vr_embed_main)   // the main hand's
QVR_FIELD(vr_embed_armgap) // on a player, the engine's: cm each hand drawn on a blade is past its stretched arm (x the off hand, y the main)
QVR_FIELD(vr_embed_armpast) // on a player, the engine's: cm each hand's drawn wrist is past the most its arm reaches, signed (x the off hand, y the main; QC flat play's VR_Embed_FlatGap)
QVR_FIELD(vr_embed_armseenoff) // on a player, the engine's: the blade the off hand was on as the frame of .vr_embed_armpast drew it (its origin)
QVR_FIELD(vr_embed_armseenmain) // the main hand's
QVR_FIELD(vr_embed_armeye) // and the eye in that frame
QVR_FIELD(vr_embed_handle) // bits, 1 the off hand, 2 the main: that hand holds it by its handle (else where it took hold)
QVR_FIELD(vr_pfire_hud)    // on a player: the weapon ids of the props its hands drive (the off hand's + 256 x the main's): STAT_QVR_PROPHUD

// Model transforms (networked as entity update extras).
QVR_FIELD(model_scale)
QVR_FIELD(model_scale_origin)
QVR_FIELD(model_offset)

// Weapons, holsters and ammo (networked as stats).
QVR_FIELD(weaponflags)
QVR_FIELD(steam) // a player's team (rogue_teamplay: the team rules' same-team check)
QVR_FIELD(weapon2)
QVR_FIELD(weaponmodel2)
QVR_FIELD(weaponframe2)
QVR_FIELD(weaponflags2)
QVR_FIELD(weaponinst)  // the weapons' records (QC vr_weaponinst.qc): the main hand's, a weapon prop's
QVR_FIELD(weaponinst2) // the off hand's
QVR_FIELD(wi_uid)      // a record's id (networked: the hands' STAT_QVR_WEAPONUID*, a prop's U_QVR_WEAPONUID)
QVR_FIELD(wi_clip)     // a record's magazine
QVR_FIELD(wi_rv)       // a heavy revolver's record: its chambers (2 bits each: 0 empty, 1 live, 2 spent; QC vr_revolver.qc)
QVR_FIELD(wi_rv_open)  // its cylinder swung out (networked for a revolver lying about or stuck: U_QVR_SSGOPEN, wpnstate)
QVR_FIELD(wi_rv_at)    // the chamber under its hammer
QVR_FIELD(wi_attach)   // a record's attachment (QC vr_attach.qc; vr_attach.cpp: networked by its id, QVR_SVC_WEAPONATTACH)
QVR_FIELD(wi_attach_inst) // the record of the weapon put on it as its attachment (a dagger: daggerattach), kept while it is on
QVR_FIELD(vr_ag_main_inst) // an armed grunt's own gun's record, stowed behind its flare gun (kept: embedbay)
QVR_FIELD(vr_flattg_inst)  // the record of the weapon the flat toolgun (F7) keeps while it is out (kept: ammosync)
QVR_FIELD(weaponclipsize)
QVR_FIELD(weaponclipsize2)
QVR_FIELD(currentammo2)
QVR_FIELD(ammocounter)
QVR_FIELD(ammocounter2)
QVR_FIELD(holsterweapon0)
QVR_FIELD(holsterweapon1)
QVR_FIELD(holsterweapon2)
QVR_FIELD(holsterweapon3)
QVR_FIELD(holsterweapon4)
QVR_FIELD(holsterweapon5)
QVR_FIELD(holsterweaponmodel0)
QVR_FIELD(holsterweaponmodel1)
QVR_FIELD(holsterweaponmodel2)
QVR_FIELD(holsterweaponmodel3)
QVR_FIELD(holsterweaponmodel4)
QVR_FIELD(holsterweaponmodel5)
QVR_FIELD(holsterweaponflags0)
QVR_FIELD(holsterweaponflags1)
QVR_FIELD(holsterweaponflags2)
QVR_FIELD(holsterweaponflags3)
QVR_FIELD(holsterweaponflags4)
QVR_FIELD(holsterweaponflags5)
QVR_FIELD(holsterweaponinst0)
QVR_FIELD(holsterweaponinst1)
QVR_FIELD(holsterweaponinst2)
QVR_FIELD(holsterweaponinst3)
QVR_FIELD(holsterweaponinst4)
QVR_FIELD(holsterweaponinst5)
QVR_FIELD(mainhand_fgtarget) // force grab (vr_wpnforcegrab.qc), for its look (vr_fgfx.cpp)
QVR_FIELD(offhand_fgtarget)
QVR_FIELD(mainhand_fglocked)
QVR_FIELD(offhand_fglocked)
QVR_FIELD(mainhand_fgpulled)
QVR_FIELD(offhand_fgpulled)
QVR_FIELD(mainhand_reach) // what flat play's H reaches for (QC VR_FlatGrab_StartReach)
QVR_FIELD(offhand_reach)
QVR_FIELD(fg_state)
QVR_FIELD(vr_pickup_obj)
// An armed monster's held weapon (QC vr_armedgrunt.qc VR_AG_PropWas): its place and turn the frames before this one's
// (the grab's sweep: vr_physics.cpp handOn, vr_agrunt_grab_sweep), how many of them are known; in a left hand (1).
QVR_FIELD(vr_ag_was_o1)
QVR_FIELD(vr_ag_was_a1)
QVR_FIELD(vr_ag_was_o2)
QVR_FIELD(vr_ag_was_a2)
QVR_FIELD(vr_ag_was_n)
QVR_FIELD(vr_ag_left)
QVR_FIELD(vr_ag_rb) // its ragdoll's bone it rides + 1 (QC VR_AG_RagProp; 0 none yet): the grab query's limb rule
QVR_FIELD(fg_player)
QVR_FIELD(fg_hand)
QVR_FIELD(mainhand_held) // carrying (vr_carry.qc), drawn in the hand (vr_held.cpp)
QVR_FIELD(carry_portal) // held through a portal: its remote pose is not constrained against the local torso
QVR_FIELD(carry_rigid) // solid carried prop (2): torso collision and locomotion load
QVR_FIELD(carry_offset) // a held prop's origin in the hand (vr_carry.qc), kept at a regrip (vr_grip.cpp)
QVR_FIELD(offhand_held)
QVR_FIELD(vr_hold_kind_main) // the hand slot's kind (vr_carry.qc VR_HOLD_*): cleared with the slot when a held ragdoll stands up (vr_box3d_knockdown.cpp handBack)
QVR_FIELD(vr_hold_kind_off)
QVR_FIELD(vr_carry_items) // the hands carrying a thing to put away (vr_carry.qc VR_Carry_IsCollectable): STAT_QVR_CARRYITEM
QVR_FIELD(carry_teleported) // until then what the hands carry follows them from the player (vr_carry.qc VR_Carry_FollowTeleported): set by the VR teleport
QVR_FIELD(vr_hot_hud)   // the hands' incandescent blades' glow (vr_hotblade.qc VR_HotBlade_Hud; STAT_QVR_HOTBLADE: vr_meleehud.cpp)
QVR_FIELD(vr_hot_hud2)  // the holsters' (STAT_QVR_HOTBLADEHOLSTER)
QVR_FIELD(vr_flatrl)    // flat-screen play: the hands on their reload trip: 1 off, 2 main (QC vr_flatreload.qc; STAT_QVR_FLATRELOAD: vr_flatreload.cpp)
QVR_FIELD(vr_fdrl_step)  // flat-screen play: the dual reload's step, 0 none (QC vr_flatdualreload.qc; STAT_QVR_FLATRELOAD's FLATRELOAD_DUALPLAN)
QVR_FIELD(vr_flatrl_full) // flat-screen play: the hands whose UNLOAD is greyed (that ammo full up): 1 off, 2 main (QC vr_flatreload.qc; STAT_QVR_FLATUNLOADFULL: vr_flatholster.cpp)
QVR_FIELD(vr_flatgren)// flat-screen play: the quick grenade's phase + 8 for the main hand (QC vr_flatgrenade.qc; STAT_QVR_FLATGREN: vr_flatgrenade.cpp)
QVR_FIELD(vr_mag_out)   // the hands whose gun's magazine is sliding out: 1 off, 2 main (QC vr_reload.qc; STAT_QVR_MAGOUT: vr_view.cpp magSlideStep)
QVR_FIELD(vr_rv_hud)    // the heavy revolver in the main hand: its chambers, swung out, the rod, the chamber under the hammer (QC vr_revolver.qc; STAT_QVR_REVOLVER: vr_view.cpp setupRevolverParts)
QVR_FIELD(vr_rv_hud2)   // the off hand's (STAT_QVR_REVOLVER2)
QVR_FIELD(vr_rv_cyl)    // its cylinder's turn, degrees (STAT_QVR_REVOLVERCYL)
QVR_FIELD(vr_rv_cyl2)   // the off hand's (STAT_QVR_REVOLVERCYL2)
QVR_FIELD(vr_magbind0)  // magnetic holsters (vr_magholster.qc): each holster's bound weapon's id (0 none; STAT_QVR_MAGBIND0: vr_magholster.cpp)
QVR_FIELD(vr_magbind1)
QVR_FIELD(vr_magbind2)
QVR_FIELD(vr_magbind3)
QVR_FIELD(vr_magbind4)
QVR_FIELD(vr_magbind5)
QVR_FIELD(vr_mag_fly)   // a bound weapon prop's flight home: the time it was called (0 not flying; vr_magholster_test.cpp)
QVR_FIELD(vr_hot_glow)  // a weapon prop's glow 0..1 (vr_hotblade.qc VR_HotBlade_Lying; sent in U_QVR_WEAPONUID's top bits: vr_hotblade.cpp)
QVR_FIELD(vr_melee_hud) // parry stamina and the counter's window, for the gadget and the counter glow (vr_melee.qc VR_Melee_Hud; vr_meleehud.cpp)
QVR_FIELD(vr_projectile) // a projectile (QC VR_Proj_Mark): a small MOVETYPE_FLY one's or a grenade's move meets corpses, gibs and knocked-down bodies (VR_HitModelMoveFlags: MOVE_HITGIBS)
QVR_FIELD(vr_hitclass) // precise hits (vr_hitmodel.cpp): a projectile's class for its tolerance (0 a gun's, 1 the grappling hook's; -1: boxes)
QVR_FIELD(vr_hit_extra) // precise hits: a drawn part of this monster of its own (an entity, not solid: the Armagon's torso) its shots meet as its
QVR_FIELD(vr_stamina_used) // the stamina pool (vr_melee.qc): what is spent, when last, its coming back traced; climbing drains it (vr_climb.cpp)
QVR_FIELD(vr_stamina_time)
QVR_FIELD(vr_stamina_said)
QVR_FIELD(vr_heavy_move) // holding a very heavy melee weapon (the hammer, the mace: vr_melee.qc VR_HeavyMelee_Frame): the move speed's share (0 or 1: full)
QVR_FIELD(vr_climb_drain) // 1 while a hang drains the pool (the gadget shows it: VR_Melee_Hud)
QVR_FIELD(vr_sliding) // on a player: 1 while his flat-screen slide is on the ground (vr_flatmove.cpp): its charge into a monster (vr_kdtrig.qc VR_KdTrig_SlideCharge)
QVR_FIELD(vr_climb_knockoff) // set by the QC: a blast or a shove knocks the player off its holds (vr_climb.cpp lets go, keeps the velocity)
QVR_FIELD(vr_foegrab_hands) // set by the engine on a player: the hands holding an enemy (vr_foegrab.cpp), bit 1 the off hand, 2 the main: no melee blows from them
QVR_FIELD(vr_hand_heldoff) // set by the QC on a player (VR_Hand_HeldOff): the hands drawn off their tracked place by what they hold, bit 1 the off hand, 2 the main (progs::handHeldOff)
QVR_FIELD(vr_foegrab_hold) // set by the engine on a monster: how firmly hands hold it now, 0..1 (0 not held): its shoves are resisted (QC vr_enemyshove.qc)
QVR_FIELD(vr_foegrab_letgo) // set by the QC on a monster: every hand holding it lets go (a shove breaking free, vr_foegrab_shove 1)
QVR_FIELD(vr_mg3_infected) // Dawn of the Machine's infected monster (QC combat.qc): the throw's "infected" kind (vr_foegrab.cpp)
QVR_FIELD(vr_eshove_speed) // a player's slide from an enemy's shove, units/s (QC vr_enemyshove.qc; 0 none): what his hands hold is carried along (vr_foegrab.cpp)
QVR_FIELD(vr_blow_time) // a player's last landed melee blow, shove or bash: its server time (QC vr_melee.qc): bullet time's screen tap waits (vr_bullettime_tap_blow_quiet)
QVR_FIELD(vr_bullettime_spent) // bullet time's meter used up (0 full, 1 empty), kept on the player for saves and the next level (QC parm74): vr_bullettime.cpp
QVR_FIELD(vr_bullettime_earned) // the damage the player dealt living monsters since the engine took it (QC VR_BulletTime_Earn): earned bullet time
QVR_FIELD(vr_sgib) // a small gib: when it was made (QC vr_smallgibs.qc; vr_box3d.cpp: its blow grace, vr_smallgibs_blow_grace)
QVR_FIELD(vr_sgib_id) // its serial (vr_smallgibs_trace's lines)
QVR_FIELD(vr_monster_drop) // a weapon or backpack a monster dropped: when (QC vr_carry.qc; vr_box3d.cpp: made inside a body it passes through it, vr_prop_drop_pass_inside)
QVR_FIELD(vr_fuellink) // AD support: a fuelled gun lying about's tank, the tank's gun; a flail lying about's head, the head's flail (QC vr_ad_enemyguns.qc, vr_ad_melee.qc; vr_box3d.cpp syncPropRopes)
QVR_FIELD(vr_hosecut) // AD support: a gun lying about whose hose a blade cut, or the tank cut free of it: when (QC vr_ad_enemyguns.qc "Cutting the hose"; 0 not); its hose's stub drawn (vr_adtank.cpp)
QVR_FIELD(vr_flail_head) // AD support: a player's main hand's flail's head, after the last step (vr_box3d_flail.cpp; 0 none); QC VR_FlailHead_Taken: where the head lying about was, the hand taking its flail
QVR_FIELD(vr_flail_headvel) // ... its velocity (units/s)
QVR_FIELD(vr_flail_offhead) // ... the off hand's
QVR_FIELD(vr_flail_offheadvel)
QVR_FIELD(vr_flail_taken) // ... QC: when the main hand took a flail lying about with its head (vr_flail_head its place then): the hand's head made there (vr_box3d_flail.cpp make)
QVR_FIELD(vr_flail_offtaken)
QVR_FIELD(vr_skewer_p) // a gib on a blade: whose (QC vr_skewer.qc; 0: none)
QVR_FIELD(vr_skewer_grip) // the hand holding it on the blade, + 1 (0: none)
QVR_FIELD(vr_skewer_gripd) // that hand's place from the gib's middle, on its drawn surface (world axes, as it took hold)
QVR_FIELD(vr_skewer_c) // the gib's middle now
QVR_FIELD(vr_skewer_hand) // the hand whose blade it is on (vr_held.cpp skewerFrame)
QVR_FIELD(vr_skewer_w) // a gib on a thrown blade
QVR_FIELD(vr_skewer_at) // its middle in the blade's frame
QVR_FIELD(vr_skewer_mass) // its kg
QVR_FIELD(vr_skewer_gen) // on the blade: changes as gibs go on or off it
QVR_FIELD(vr_skewer_load_off) // on a player: the gibs on the off hand's blade (kg, kg m, kg m^2 about the grip)
QVR_FIELD(vr_skewer_load_main) // the main hand's
QVR_FIELD(vr_prop_mass) // a prop's own mass, kg (0: its model's, Held Object Offsets): a small gib (QC vr_smallgibs.qc; vr_box3d.cpp massSetting)
QVR_FIELD(vr_xdebris) // an explosion's chunk (vr_explosiondebris.cpp): when it was made (its entry's check; 0: not one)
QVR_FIELD(vr_ar_type) // an armed humanoid's armour (vr_agarmor.qc): 0 none, 1 green, 2 yellow, 3 red (vr_agarmor.cpp sends it to the clients)
QVR_FIELD(vr_ar_mask) // its armour pieces still on (bits: vr_agarmor.hpp's Piece)
QVR_FIELD(vr_xray) // one of a Survival Arena wave's last foes (QC vr_arena.qc VR_ARENA_XrayMark): sent past the PVS, outlined through walls (vr_arenaxray.cpp)
QVR_FIELD(vr_monster_avoid) // a hurting field monsters keep off (QC ad_func.qc's togglewall, hip_part.qc's): SV_movestep refuses a step nearer (vr_hull.cpp VR_MonsterAvoidsField)
QVR_FIELD(vr_hum_look)// an armed humanoid's recolour (QC vr_humrepl.qc VR_HUM_Look): its row * 16 + its weapon category, + 4096 on its worn pack; 0 none (vr_humlook.cpp sends it)
QVR_FIELD(vr_wp_state) // a worn backpack's (QC vr_wornpack.qc): 1 on a living one, 2 on a dead one, 3 off; worn (1, 2) it keeps its angles (U_QVR_NOROTATE: no EF_ROTATE spin)
QVR_FIELD(vr_wp_size) // a worn backpack's (QC vr_wornpack.qc): its size as drawn (its kind's vr_worn_backpack_<kind>_scale)
QVR_FIELD(vr_wp_wearer) // a worn backpack's or lift zone's wearer (QC vr_wornpack.qc): the Rig Studio's census
QVR_FIELD(vr_wp_worn) // a monster's worn backpack (QC vr_wornpack.qc): 1 on its back (its ragdoll made with the pack on its chest: vr_box3d_wornpack.cpp), else 0
QVR_FIELD(vr_ar_wear) // its pieces' damage marks: the worn-mask bits at two thirds of their pool or under (sent with the rest)
QVR_FIELD(vr_ar_wear2) // ... at a third or under (two fields: 2 x 15 bits in one float would not be exact; ROUND26.md, "scragtail")
QVR_FIELD(vr_pp_type) // the player's armour plates, a look alone (QC vr_playerplates.qc): their colour (0 none, 1 green, 2 yellow, 3 red)
QVR_FIELD(vr_pp_mask) // ... and the pieces shown (vr_agarmor.hpp's bits; sent as QVR_SVC_ARMOR, never read as a wearer's .vr_ar_*)
QVR_FIELD(attack_finished) // slow motion with the player in its own time (vr_timescale.cpp: vr_sandevistan, vr_timescale_move_realtime): its timers set in its frame run in its time
QVR_FIELD(offhand_attack_finished)
QVR_FIELD(mainhand_melee_attack_finished)
QVR_FIELD(offhand_melee_attack_finished)
QVR_FIELD(vr_corpse) // 1 dying, 2 a corpse lying still (QC combat.qc VR_Corpse_Arm; vr_box3d.cpp: its body, vr_corpse_collide)
QVR_FIELD(vr_corpse_placed) // a mapper's corpse (QC vr_mg_corpses.qc): 1 asleep (no ragdoll), 2 woken by a player near (vr_box3d.cpp)
QVR_FIELD(vr_gib) // a gib or head (QC): not a corpse (vr_box3d.cpp)
QVR_FIELD(vr_gib_made) // when it was made a gib (QC VR_MakeGibGrabbable): its grace with what it was made in (vr_physics.cpp gibTouchIsNothing)
QVR_FIELD(vr_gib_bornin) // what it was made in, met in its grace (QC VR_Prop_Flung): ...
QVR_FIELD(vr_gib_bornin_t) // ... and when last met
QVR_FIELD(carry_letgo) // the player whose hand last let go of it (QC vr_carry.qc): ...
QVR_FIELD(vr_throw_self) // 2: a hard throw past vr_throw_self_grace, its owner given up (QC VR_Throw_SelfFrame): still its thrower's (vr_axestick.cpp)
QVR_FIELD(vr_headless) // its head cut off (QC vr_decap.qc): its ragdoll is made headless, a saved game's too (vr_box3d.cpp)
QVR_FIELD(vr_necksnapped) // its ragdoll's neck snapped (vr_box3d_knockdown.cpp ragdollNeckSnapped): a saved game's made loose again
QVR_FIELD(vr_limb_bend1) // a jointed cut-off limb's bends (vr_box3d_limb.cpp)
QVR_FIELD(vr_limb_bend2)
QVR_FIELD(vr_limb_bend3)
QVR_FIELD(vr_limbcut) // the ragdoll bones cut off (bits; QC vr_limbs.qc, archive/ROUND21.md "Limb gore"): made so again in a saved game (vr_box3d.cpp)
QVR_FIELD(mdl) // the model an Arcane Dimensions monster takes as it appears (QC defs.qc, ad_monsters.qc): its kind's limbs made as the map loads (vr_limbmodel.cpp prebuild)
QVR_FIELD(MG_deferred) // a map's monster waiting for its trigger, unseen (vr_rules_monsters.cpp, vr_mg_activation.cpp): ...
QVR_FIELD(MG_monster_model) // ... the model it takes when it comes (an armed replacement's: VR_AM_Spawn): its kind's limbs made as the map loads (vr_limbmodel.cpp prebuild)
QVR_FIELD(MG_monster_mins) // ... its box then: its navigation class built as the map loads (vr_nav.cpp)
QVR_FIELD(MG_monster_maxs) // ...
QVR_FIELD(MG_monster_solid) // ... and its solid then
QVR_FIELD(vr_death_hit) // where the blow that killed a monster struck it (QC combat.qc VR_Ragdoll_NoteDeathHit: 1 head, 2 limb, 3 leg, 0 body, -1 unknown): an active death's collapse or held wound (vr_box3d.cpp, vr_ragactive.cpp)
QVR_FIELD(vr_death_hitpos) // ... and the point, from its origin as it died ('0 0 0' unknown)
QVR_FIELD(vr_death_kind) // the killing blow's kind (combat.cpp VR_Ragdoll_NoteDeathBlow: 1 shots, 2 nails, 3 explosions, 5/6/9/11 blunt, 7/8 blades, 10 fire, 12 poison, 13 the world's): an active death's procedural reel (vr_ragactive_death.cpp)
QVR_FIELD(vr_death_dmg) // ... its damage
QVR_FIELD(vr_adpoison) // AD poison: the poison (an entity) ticking on it (vr_ad_enemyguns.cpp); its ticks the death blow a poison's (combat.cpp VR_Ragdoll_NoteDeathBlow; the Death Studio's Poison sets it for its ticks)
QVR_FIELD(vr_death_from) // ... where it came from, from its origin as it died
QVR_FIELD(vr_deathdoll) // a player's ragdoll body's player (an entity; QC vr_deathdoll.qc) (vr_deathview.cpp: the camera follows its head)
QVR_FIELD(vr_deathdoll_pushtime) // when a hit's knockback last pushed a player (QC combat.qc T_Damage): close quarters doesn't brake it (vr_closequarters.cpp)
QVR_FIELD(vr_fallen)    // a co-op arena's fallen player: the camera they look through (vr_fallencam.hpp; vr_arena_coop.cpp)
QVR_FIELD(vr_fallen_at) // ... and where their body fell
QVR_FIELD(vr_deathdoll_body) // a dead player's ragdoll body (an entity; QC vr_deathdoll.qc): he is not sent to the others while it is (sv_main.c)
QVR_FIELD(vr_knockdown) // a monster knocked down by a shove (QC vr_knockdown.qc): 1 a ragdoll while alive (vr_box3d.cpp), 2 getting up
QVR_FIELD(vr_bloodied) // it has bled (QC vr_wounds.qc VR_Wound_Hit: a wound that bleeds, not a shove's): a live ragdoll's limbs flung bleed (box3d::limbsBleed; a progs without vr_bled_at)
QVR_FIELD(vr_bled_at) // when it last bled (QC vr_wounds.qc VR_Wound_Hit): a live ragdoll's limbs flung bleed only for blood drawn as it went down or since (box3d::limbsBleed)
QVR_FIELD(vr_depleted) // a weapon prop that can never be fired again: a single-use enemy gun, empty (QC vr_enemyguns.qc): no loot beam (vr_server.cpp, bit 31 of its id)
QVR_FIELD(vr_shock_until) // lightning killed it or struck it dead (QC vr_shock.qc): its ragdoll convulses until then (vr_box3d.cpp, "Shocked ragdolls")
QVR_FIELD(vr_shock_len) // ... the shock's length (s): the convulsions fade over it

// The firing range's training dummy (QC vr_dummy.qc): 1 + its enemy (vr_dummy_type) while it stands, else 0.
QVR_FIELD(vr_dummy_kind)
// A limb grab's resistance (vr_foegrab.cpp limbResist; foelimbs s3): its pain animation's end (the QC's pain debounce) and
// when it was last staggered (QC VR_Manhandle_Shaken).
QVR_FIELD(pain_finished)
QVR_FIELD(vr_kd_shaken)
QVR_FIELD(vr_shaft_flee) // lift shafts: till then a monster walks out of one, its reasons set aside (vr_navshaft.cpp)

// When the entity was made (ED_Alloc: VR_OnEdictAlloc, vr_cheats.cpp): the map's own and those placed as it loads
// before its first second is out; vr_scene_clean props (QC VR_Scene_Clean) removes the loose props made later.
QVR_FIELD(vr_born)
// A monster's Monster Health multiplier, set once as it first appears (VR_MonsterHealth_Frame, vr_mgroups.cpp; 0 not yet).
QVR_FIELD(vr_hpscale)
QVR_FIELD(vr_gate_crossed) // a missile carried through a teleporter: when (VR_PortalToss); it meets its owner (VR_PortalHitsOwner)
QVR_FIELD(vr_ss_skip)   // a hand's missile that may strike its shooter's own body (vr_selfshot): 64 + the parts it spares (1 << part); 0 none
QVR_FIELD(vr_ss_struck) // when it struck its shooter's own body (VR_SelfShotMove): its touch meets him (QC VR_OwnerSpared)

// Quake's drawing extensions, set by the engine on what it makes (vr_explosiondebris.cpp: a chunk's size and its fade).
QVR_FIELD(alpha)
QVR_FIELD(scale)

// A monster in a melee attack: when (Quake/game/fight.cpp ai_charge and kin): kept out of the player's head (vr_bodycontact.cpp).
QVR_FIELD(vr_melee_time)
// Show Melee Arcs (vr_enemy_melee_arc_show; Quake/game/fight.cpp VR_MeleeArc_ShowFrame): a melee monster's arc and reach, drawn (vr_bodycontact.cpp).
QVR_FIELD(vr_melee_arc)
QVR_FIELD(vr_melee_arc_wide)
QVR_FIELD(vr_melee_reach)
QVR_FIELD(vr_melee_shown)
QVR_FIELD(vr_melee_rule)
// Show Aim Cones (vr_enemy_aim_show; Quake/game/vr_aimcone.cpp VR_AimCone_ShowFrame): a ranged monster's aim and fire cones, drawn (vr_bodycontact.cpp).
QVR_FIELD(vr_aim_cone)
QVR_FIELD(vr_aim_fire)
QVR_FIELD(vr_aim_shown)
QVR_FIELD(vr_aim_holding)
// Seamless teleporters (vr_portals.cpp): a gravity-glove flight's teleporter (QC vr_fields.qc), a monster's route
// through one (QC vr_portal_ai.qc).
QVR_FIELD(fg_portal)
QVR_FIELD(vr_ai_gate)
// The setup map's option screens (vr_setup.cpp): a button's label board's top (QC buttons.qc), its rest place (pos1).
QVR_FIELD(vr_button_label_top)
QVR_FIELD(pos1)
// Looked up by name at each use before (2026-10-29 refactor): the weapons' flags and ids, a prop's hand touch and drop
// time, the knockdowns' get-up time, the armed grunts', the rig sequences' and Rig Studio's aim, stealth's state.
QVR_FIELD(vr_drop_born)
QVR_FIELD(vr_kd_until)
QVR_FIELD(vr_ag)
QVR_FIELD(vr_ag_kind) // (its row of the armed humanoids: Quake/game/vr_armedkinds.h; vr_mgroups.cpp's Armed Ogres)
QVR_FIELD(vr_ag_wid)
QVR_FIELD(vr_ag_code) // (its right hand's weapon code as asked: the VR Pose Studio's Subject page)
QVR_FIELD(vr_ag_prop)
QVR_FIELD(vr_ag_act)       // (the melee audit's log, vr_meleeaudit.cpp: an armed humanoid's act, when it began, its kind)
QVR_FIELD(vr_ag_act_at)
QVR_FIELD(vr_ag_act_kind)
QVR_FIELD(vr_ag_act_hit)
QVR_FIELD(vr_ag_act_speed)
QVR_FIELD(vr_ag_wid2)   // (vr_toolgun_armed_pair_test)
QVR_FIELD(vr_ag_gunaxe) // (vr_toolgun_armed_pair_test)
QVR_FIELD(vr_ag_prop2)       // (the Dazzle Studio: its subject's second weapon in hand)
QVR_FIELD(vr_ag_dg_until)    // (the Death Studio: deathgun's gun kept dying until, from, its last shots, fired)
QVR_FIELD(vr_ag_dg_since)
QVR_FIELD(vr_ag_dg_shots)
QVR_FIELD(vr_ag_dg_fired)
QVR_FIELD(vr_ag_shieldw)     // (the Dazzle Studio: its subject's shield's share; QC vr_armedgrunt_dazzle.qc)
QVR_FIELD(vr_ag_shield_at)   // (... where its shielding hand is sent, world)
QVR_FIELD(vr_ag_dazzle_hold) // (... held in its shield pose)
QVR_FIELD(vr_ag_aim)         // (... its gun aimed at you, the Rig Studio's Subject Aims, the dazzle tests: dazzle6)
QVR_FIELD(vr_agp_muz)        // (... its weapon's muzzle, in the weapon's frame: the sweep's aim error)
QVR_FIELD(vr_rigseq)
QVR_FIELD(vr_rigseq_len)
QVR_FIELD(vr_rigseq_frame)
QVR_FIELD(vr_rigseq_t0)
QVR_FIELD(vr_rs_aim)
QVR_FIELD(vr_rs_aimon)
QVR_FIELD(vr_rs_times)
QVR_FIELD(vr_rs_trec)
QVR_FIELD(stl_state)
QVR_FIELD(stl_phase)
QVR_FIELD(stl_meter)
QVR_FIELD(stl_lost_time)
QVR_FIELD(stl_trail)
QVR_FIELD(stl_class)

// The navmesh's lift and train rides (vr_nav.cpp gatherRides): a func_plat's bottom (its top: pos1, above), a
// path_corner's wait.
QVR_FIELD(pos2)
QVR_FIELD(wait)
// The navmesh's approach slots (vr_nav.cpp approach): a walker with no missile attack is a melee one.
QVR_FIELD(th_missile)
QVR_FIELD(vr_nav_melee) // set by the QC before each navsteer (vr_ai_props.qc VR_NAV_Melee): 1 a melee walker
// A ragdoll's smash (vr_ragimpact.qc VR_RagSmash): until when it does not sound again; a living one's knock while it
// does is the smash's (vr_physsound.cpp frameEnd: one sound, not two).
QVR_FIELD(vr_rsmash_next)
// The navmesh teleporter metric (vr_nav.cpp placePastGate): a teleport destination's facing (Quake's info_teleport_destination).
QVR_FIELD(mangle)
// Climbable ropes and chains (QC vr_ropes.qc; vr_climbrope.cpp): their map keys (0: the default).
QVR_FIELD(rope_length)
QVR_FIELD(rope_thickness)
QVR_FIELD(rope_segments)
QVR_FIELD(rope_mass)
QVR_FIELD(rope_stiffness)
QVR_FIELD(rope_damping)
QVR_FIELD(rope_style)
QVR_FIELD(rope_pinned)
QVR_FIELD(rope_slack)
QVR_FIELD(rope_end)
QVR_FIELD(vr_climbable) // (sysprefs2, A Loco 9) the climbing capability set at spawn: 1 rope, 2 pole, 3 a pole another entity's model draws (vr_climbrope.cpp climbable)
QVR_FIELD(rope_shape) // (ropefray) a loose cut rope's points as saved ("x y z" each: VR_ClimbRopeBeforeSave)
QVR_FIELD(rope_cut)// (ropefray) a cut rope's ends: x its first point's cut face, y its last's (cutCode), z 1 cut
QVR_FIELD(vr_itemId) // (geomoddoors) a door's key (0: none) and its touch fields (vr_geomoddoors.cpp; its rest place: pos1, above)
QVR_FIELD(trigger_field)
QVR_FIELD(ad_trigger_field) // AD support
QVR_FIELD(ad_moditems)      // AD support: a door's custom keys
QVR_FIELD(count) // (geomoddoors: the self-test's counter)
