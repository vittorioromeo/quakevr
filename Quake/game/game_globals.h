// game_globals.h -- the globals as a struct at their offsets (G->name): converted from QuakeC at the source switch
// (docs/vr-port/QC_TO_CPP.md); edit with the game code (a new global: a member at the end, its initial value, if
// it has one, in game_defs.cpp; docs/vr-port/CODE_STYLE.md, "Game code: globals, fields and functions").
// A game file includes its view instead (gview/<file>.h: only the globals it names, at these offsets; made by the
// build with Misc/quakevr/game_gview.py, BUILD_SPEED.md "globsplit"); this whole struct is for the files that need the layout
// (game_defs.cpp's table, game_gview_check.cpp). Its include re-points G's type (QG_VIEW) here, as a view's does.
// A table: one member a line, `\t<type> <name>; // <offset>` (Misc/quakevr/game_gview.py). The build makes the
// engine's definitions of the globals (saves, lookups by name) from the members' names and types: each float, vec3, Str
// and Ent is defined and saved, an int or Fn isn't. What differs says so after its offset: `no definition` (a
// constant), `not saved`, `saved` (an Fn), `saved as ev_entity` (an int array of entities).
// clang-format off
#ifndef GAME_GLOBALS_H
#define GAME_GLOBALS_H

#include "game_types.h" // (Str, Ent, Fn: the typed members; Misc/quakevr/game_types.py)

// The VM's globals: G->name in a function (OFS_RETURN, OFS_PARM*, locals, temps and immediates are
// padding, read by offset).
struct qglobals
{
	int _0[28]; // OFS_NULL, OFS_RETURN, OFS_PARM0..7
	game::Ent self; // 28
	game::Ent other; // 29
	game::Ent world; // 30
	float time; // 31
	float frametime; // 32
	float force_retouch; // 33
	game::Str mapname; // 34
	float deathmatch; // 35
	float coop; // 36
	float teamplay; // 37
	float serverflags; // 38
	float total_secrets; // 39
	float total_monsters; // 40
	float found_secrets; // 41
	float killed_monsters; // 42
	float parm1; // 43
	float parm2; // 44
	float parm3; // 45
	float parm4; // 46
	float parm5; // 47
	float parm6; // 48
	float parm7; // 49
	float parm8; // 50
	float parm9; // 51
	float parm10; // 52
	float parm11; // 53
	float parm12; // 54
	float parm13; // 55
	float parm14; // 56
	float parm15; // 57
	float parm16; // 58
	glm::vec3 v_forward; // 59
	glm::vec3 v_up; // 62
	glm::vec3 v_right; // 65
	float trace_allsolid; // 68
	float trace_startsolid; // 69
	float trace_fraction; // 70
	glm::vec3 trace_endpos; // 71
	glm::vec3 trace_plane_normal; // 74
	float trace_plane_dist; // 77
	game::Ent trace_ent; // 78
	float trace_inopen; // 79
	float trace_inwater; // 80
	int _81[3];
	game::Fn PlayerPreThink; // 84
	game::Fn PlayerPostThink; // 85
	int _86;
	game::Fn ClientConnect; // 87
	game::Fn PutClientInServer; // 88
	game::Fn ClientDisconnect; // 89
	game::Fn SetNewParms; // 90
	game::Fn SetChangeParms; // 91
	int _92;
	float vr_player_time_offset; // 93, not saved
	float vr_hand_time_scale; // 94, not saved
	float spawnServerFromSaveFile; // 95
	float parm17; // 96
	float parm18; // 97
	float parm19; // 98
	float parm20; // 99
	float parm21; // 100
	float parm22; // 101
	float parm23; // 102
	float parm24; // 103
	float parm25; // 104
	float parm26; // 105
	float parm27; // 106
	float parm28; // 107
	float parm29; // 108
	float parm30; // 109
	float parm31; // 110
	float parm32; // 111
	float parm33; // 112
	float parm34; // 113
	float parm35; // 114
	float parm36; // 115
	float parm37; // 116
	float parm38; // 117
	int _118[2];
	float parm41; // 120
	float parm42; // 121
	float parm43; // 122
	float parm44; // 123
	float parm45; // 124
	float parm46; // 125
	float parm47; // 126
	float parm48; // 127
	float parm49; // 128
	float parm50; // 129
	float parm51; // 130
	float parm52; // 131
	float parm53; // 132
	float parm54; // 133
	float parm55; // 134
	float parm56; // 135
	float parm57; // 136
	float parm58; // 137
	float parm59; // 138
	float parm60; // 139
	float parm61; // 140
	float parm62; // 141
	float parm63; // 142
	float parm64; // 143
	float parm65; // 144
	float parm66; // 145
	float parm67; // 146
	float parm68; // 147
	float parm69; // 148
	float parm70; // 149
	float parm71; // 150
	float parm72; // 151
	float parm73; // 152
	float parm74; // 153
	float parm75; // 154
	float parm76; // 155
	float parm77; // 156
	int _157[31];
	int classname; // 188
	int _189[47];
	int flags; // 236
	int _237[379];
	float cVR_OffHand; // 616, no definition
	float TRUE_; // 617, no definition
	float VR_ATT_DAGGER_; // 618, no definition
	float QVR_HS_RIGHT_SHOULDER_HOLSTER_; // 619, no definition
	float FL_CLIENT_; // 620, no definition
	float QVR_VRBITS0_MAINHAND_PREVGRABBING_; // 621, no definition
	float FL_MONSTER_; // 622, no definition
	float QVR_VRBITS0_OFFHAND_RELOADING_; // 623, no definition
	int _624[2];
	float FL_ONGROUND_; // 626, no definition
	int _627[5];
	float FL_FORCEGRABBABLE_; // 632, no definition
	float QVR_HS_LEFT_SHOULDER_HOLSTER_; // 633, no definition
	int _634;
	float QVR_HS_RIGHT_HIP_HOLSTER_; // 635, no definition
	float AID_PLASMA_; // 636, no definition
	float QVR_HS_RIGHT_UPPER_HOLSTER_; // 637, no definition
	int _638[16];
	glm::vec3 VEC_ORIGIN_; // 654, no definition
	int _657[15];
	float IID_LAVA_NAILGUN_; // 672, no definition
	int _673[3];
	float IID_EMPATHY_SHIELDS_; // 676, no definition
	int _677;
	float movedist; // 678
	float gameover; // 679
	int _680[2];
	game::Ent activator; // 682
	game::Ent damage_attacker; // 683
	float framecount; // 684
	float skill; // 685
	int _686[6];
	float VR_MELEE_JUMP_; // 692, no definition
	int _693;
	float VR_GUARD_NEAR_; // 694, no definition
	float IID_NAILS_; // 695, no definition
	float IID_ROCKETS_; // 696, no definition
	float IID_CELLS_; // 697, no definition
	int _698[19];
	float MG3_DEMON_DEATH9_; // 717, no definition
	int _718[8];
	float vr_pellet_damage; // 726
	float vr_pellet_heavy_mult; // 727
	float vr_pellet_heavy_health; // 728
	int _729;
	float vr_pellet_last; // 730
	float vr_pellet_last_part; // 731
	game::Ent vr_pellet_last_ent; // 732
	float vr_tracer_hand; // 733
	glm::vec3 vr_tracer_from; // 734
	float VR_SHOVE_MINSPEED_; // 737, no definition
	int _738[5];
	float item_taken; // 743
	int _744[164];
	float cVR_Forcegrab_AfterFoe; // 908, no definition
	int _909[16];
	int _925;
	int _926[22];
	int holsterhover[6]; // 948
	int holsterprevhover[6]; // 954
	int _960[35];
	float vr_melee_begun_last; // 995
	int _996[119];
	glm::vec3 vr_agk_k_rp; // 1115
	glm::vec3 vr_agk_k_rr; // 1118
	glm::vec3 vr_agk_k_lp; // 1121
	glm::vec3 vr_agk_k_lr; // 1124
	glm::vec3 vr_agk_k_er; // 1127
	glm::vec3 vr_agk_k_el; // 1130
	glm::vec3 vr_agk_k_t; // 1133
	glm::vec3 vr_agk_k_gp; // 1136
	glm::vec3 vr_agk_k_gr; // 1139
	int _1142[2];
	glm::vec3 vr_ag_wx_back; // 1144
	glm::vec3 vr_ag_wx_front; // 1147
	int _1150[113];
	float HIT_NEAR_; // 1263, no definition
	int _1264[24];
	glm::vec3 vr_blow_a; // 1288
	glm::vec3 vr_blow_b; // 1291
	float vr_blow_more_x; // 1294, no definition
	int _1295[118];
	game::Ent vr_grab_made; // 1413, not saved
	int _1414[2351];
	float vr_weapondrop_particles_on; // 3765
	float vr_forcegrabbable_return; // 3766
	float vr_grab_gibs_level; // 3767
	int _3768;
	float vr_save_campaign; // 3769
	int _3770;
	float vr_save_packmask; // 3771
	int _3772[7];
	float vr_have_lava; // 3779, not saved
	float vr_have_multirockets; // 3780, not saved
	float vr_have_plasma; // 3781, not saved
	float vr_have_wetsuit; // 3782, not saved
	float vr_have_empathy; // 3783, not saved
	float vr_have_horn; // 3784, not saved
	float vr_have_shield; // 3785, not saved
	float vr_have_belt; // 3786, not saved
	float vr_have_equake; // 3787, not saved
	float vr_have_sphere; // 3788, not saved
	float vr_have_fireball; // 3789, not saved
	float vr_have_lavarock; // 3790, not saved
	float vr_have_statue; // 3791, not saved
	float vr_have_ctf; // 3792, not saved
	float vr_have_superaxe; // 3793, not saved
	float vr_pack_refreshed; // 3794, not saved
	int _3795[25];
	float vr_hot_any_until; // 3820, not saved
	float qvr_weaponinst_next; // 3821
	float qvr_weaponinst_idtop; // 3822, not saved
	int _3823[33];
	float wi_repaired; // 3856
	int _3857[9];
	float vr_spawn_live; // 3866, not saved
	int _3867[2];
	game::Ent vr_fire_prop; // 3869
	float vr_wfired_shots; // 3870
	float vr_wfired_propshots; // 3871
	int _3872[61];
	float vr_owner_touches; // 3933
	int _3934[8];
	float vr_seg_s; // 3942
	float vr_seg_t; // 3943
	int _3944[29];
	game::Ent vr_ss_ent; // 3973
	float vr_ss_time; // 3974
	glm::vec3 vr_ss_at; // 3975
	glm::vec3 vr_ss_dir; // 3978
	float vr_ss_part; // 3981
	float vr_ss_hand; // 3982
	float vr_ss_hits; // 3983
	float vr_ss_felt; // 3984
	float vr_ss_felt_hand; // 3985
	float vr_ss_last_take; // 3986
	float vr_ss_armed; // 3987
	glm::vec3 vr_ss_armed_muzzle; // 3988
	int _3991[9];
	game::Ent vr_grab_ent; // 4000
	float vr_grab_dist; // 4001
	int _4002[6];
	game::Str vr_test_tag; // 4008
	float vr_test_pass; // 4009
	float vr_test_fail; // 4010
	float vr_test_flags; // 4011
	float vr_test_nested; // 4012
	int _4013[7];
	game::Str vr_test_outer_tag; // 4020
	float vr_test_outer_pass; // 4021
	float vr_test_outer_fail; // 4022
	float vr_test_outer_flags; // 4023
	int _4024[31];
	game::Ent vr_ai_test_monster; // 4055
	game::Ent vr_ai_test_player; // 4056
	glm::vec3 vr_ai_test_origin; // 4057
	float vr_ai_test_yaw; // 4060
	int _4061[166];
	float vr_grab_adup; // 4227, not saved
	int _4228[41];
	float vr_ad_data; // 4269, not saved
	int _4270[11];
	float vr_ad_ammo; // 4281
	float vr_ad_ourdamage; // 4282
	int _4283;
	float vr_ad_evil_on; // 4284
	int _4285[51];
	float vr_flail_damage; // 4336
	int _4337[55];
	float dw_variant_shots; // 4392
	int _4393[2];
	float vr_grab_dwvar; // 4395, not saved
	int _4396[8];
	float dw_lc_test; // 4404
	float dw_lc_test_press; // 4405
	float dw_lc_starts; // 4406
	float dw_lc_cancels; // 4407
	float dw_lc_fires; // 4408
	int _4409[100];
	float vr_fire_spread_extra; // 4509
	float vr_fire_dev_sum; // 4510
	float vr_fire_dev_n; // 4511
	int _4512[3];
	float vr_agai_reacts; // 4515
	int _4516[10];
	float vr_dv_on; // 4526
	int _4527[14];
	float vr_agpar_now; // 4541
	float vr_agbc_stopped; // 4542
	int _4543[6];
	game::Ent vr_ags_quiet; // 4549
	glm::vec3 vr_ags_quiet_at; // 4550
	int _4553[11];
	game::Ent vr_drp_w; // 4564
	int _4565[3];
	float vr_drp_ag_timed; // 4568
	float vr_drp_ag_timing; // 4569
	float vr_drp_deferred; // 4570
	float vr_drp_release; // 4571
	float vr_drp_forced; // 4572
	int _4573[7];
	float vr_drp_cut; // 4580
	float vr_drp_pvp; // 4581
	int _4582[3];
	glm::vec3 vr_agpar_mid; // 4585
	float vr_agpar_mw; // 4588
	int _4589[24];
	glm::vec3 vr_ag_df_o; // 4613
	int _4616[29];
	float vr_ag_grab_fast; // 4645
	int _4646[2];
	float vr_ag_raggrabs; // 4648
	int _4649[22];
	float vr_am_spawning; // 4671
	float vr_map_content_seed; // 4672
	float vr_agr_hold; // 4673
	float vr_agr_native_fire; // 4674
	glm::vec3 vr_agr_native_from; // 4675
	glm::vec3 vr_ag_rf_dir; // 4678
	int _4681[4];
	float vr_agr_shots_grunt; // 4685
	float vr_agr_shots_enf; // 4686
	float vr_agr_pl_hits; // 4687
	float vr_agr_pl_dmg; // 4688
	float vr_agr_pl_raw; // 4689
	int _4690[21];
	int vr_ar_hp[15]; // 4711
	int _4726[65];
	glm::vec3 vr_lean_best; // 4791
	float vr_lean_reaims; // 4794
	int _4795[6];
	game::Ent sight_entity; // 4801
	float sight_entity_time; // 4802
	int _4803[21];
	float vr_eshove_holdfire; // 4824
	int _4825[17];
	float RUN_STRAIGHT_; // 4842, no definition
	int _4843[3];
	float IsExplosionDamage; // 4846
	float vr_melee_slap; // 4847
	float hit_kind; // 4848
	float hit_nobleed; // 4849
	int _4850;
	float hit_hand; // 4851
	game::Str hit_weapon; // 4852
	float hit_proj; // 4853
	glm::vec3 hit_pos; // 4854
	glm::vec3 hit_dir; // 4857
	int _4860;
	game::Ent hit_targ; // 4861
	float hit_time; // 4862
	float hit_zone; // 4863
	glm::vec3 hit_at; // 4864
	float hit_blast; // 4867
	float hit_pellets; // 4868
	glm::vec3 hit_pelparts; // 4869
	float hit_pelhits; // 4872
	glm::vec3 hit_pelsum; // 4873
	glm::vec3 hit_peldir; // 4876
	int _4879[7];
	glm::vec3 hit_where; // 4886
	glm::vec3 hit_whereway; // 4889
	int _4892;
	float vr_mdmg_core; // 4893
	float vr_mdmg_hand; // 4894
	float hit_depth; // 4895
	float hit_begun; // 4896
	float hit_s_kind[8]; // 4897
	float hit_s_hand[8]; // 4905
	int hit_s_weapon[8]; // 4913, saved as ev_string
	float hit_s_proj[8]; // 4921
	glm::vec3 hit_s_pos[8]; // 4929
	glm::vec3 hit_s_dir[8]; // 4953
	float hit_s_nobleed[8]; // 4977
	float hit_s_core[8]; // 4985
	int _4993[37];
	float vr_decap_limb; // 5030
	glm::vec3 vr_limb_blast_at; // 5031
	game::Ent vr_limb_blast_by; // 5034
	float vr_limb_blast_time; // 5035
	int _5036[48];
	float vr_decap_weapon; // 5084
	float vr_decap_pellets; // 5085
	glm::vec3 vr_decap_src; // 5086
	int _5089[27];
	game::Str vr_corpse_head; // 5116
	game::Str vr_corpse_gib1; // 5117
	game::Str vr_corpse_gib2; // 5118
	game::Str vr_corpse_gib3; // 5119
	float vr_corpse_health; // 5120
	int _5121[13];
	float vr_sgib_corpsegib; // 5134
	int _5135[9];
	glm::vec3 vr_limb_wear_at; // 5144
	game::Ent vr_limb_wear_ent; // 5147
	float vr_limb_wear_time; // 5148
	float vr_corpse_bodyscale; // 5149
	float vr_corpse_last_hit; // 5150
	float vr_corpse_last_gibbed; // 5151
	int _5152[6];
	glm::vec3 vr_cstrike_at; // 5158
	float vr_cstrike_blunt; // 5161
	float vr_cstrike_fh; // 5162
	int _5163[2];
	float vr_melee_blunt; // 5165
	int _5166[6];
	float VR_SHOVE_FRICTION_; // 5172, no definition
	int _5173[9];
	float empathyused; // 5182
	float vr_gib_speed; // 5183
	int _5184;
	float vr_throw_bladein; // 5185
	float vr_throw_bladestuck; // 5186
	float vr_throw_bladein_count; // 5187
	int _5188[25];
	float vr_parry_count; // 5213
	game::Ent vr_parry_count_by; // 5214
	float vr_melee_blows; // 5215
	float vr_melee_blow_dmg; // 5216
	float vr_melee_blow_hand; // 5217
	game::Ent vr_melee_blow_by; // 5218
	game::Ent vr_melee_blow_on; // 5219
	int _5220;
	glm::vec3 vr_parry_butt; // 5221
	glm::vec3 vr_parry_end; // 5224
	glm::vec3 vr_parry_at; // 5227
	glm::vec3 vr_parry_from; // 5230
	int _5233[6];
	float vr_parried; // 5239
	int _5240[10];
	float vr_parry_strength; // 5250
	float vr_parry_welltimed; // 5251
	float vr_parry_dir_timed; // 5252
	float vr_parry_timing_cut; // 5253
	float vr_parry_last_stagger; // 5254
	int _5255;
	float vr_parry_test_force; // 5256
	float vr_parry_rag_nofall; // 5257
	float vr_parry_noragdoll; // 5258
	int _5259[8];
	float vr_flatguard_parries; // 5267
	int _5268;
	float vr_flatfists_parries; // 5269
	int _5270;
	float vr_parry_pvp; // 5271
	float vr_melee_blowhand; // 5272
	int _5273;
	float vr_dmg_dealonly; // 5274
	int _5275[10];
	game::Ent vr_test_only; // 5285
	int _5286[3];
	float enemy_vis; // 5289
	float enemy_infront; // 5290
	float enemy_range; // 5291
	float enemy_yaw; // 5292
	int _5293[6];
	float vr_meleearc_yaw0; // 5299
	float vr_meleearc_last_off; // 5300
	float vr_meleearc_last_time; // 5301
	float vr_meleearc_last_hit; // 5302
	float vr_meleearc_reach_base; // 5303
	game::Ent vr_meleearc_reach_of; // 5304
	float vr_melee_ahead; // 5305
	int _5306;
	float vr_meleearc_shove; // 5307
	int _5308[13];
	float vr_meleearc_show_print; // 5321
	int _5322[15];
	float vr_aimcone_last_time; // 5337
	float vr_aimcone_last_off; // 5338
	float vr_aimcone_last_bent; // 5339
	float vr_aimcone_last_wait; // 5340
	float vr_aimcone_last_waited; // 5341
	float vr_aimcone_waits; // 5342
	int _5343[10];
	float vr_aimcone_show_print; // 5353
	int _5354;
	int VR_RN_[4][12]; // 5355
	int _5403[19];
	float vr_ammobox_rolled_map; // 5422
	int _5423;
	game::Ent vr_ammobox_roller; // 5424
	int _5425[83];
	float vr_backpack_empties; // 5508
	float vr_backpack_last_empty; // 5509
	int _5510[38];
	float vr_itemutil_flag[62]; // 5548, no definition
	float vr_itemutil_category[62]; // 5610, no definition
	int _5672[32];
	int VR_WEAPONS_[32][13]; // 5704
	int _6120[21];
	float forcegrabCatching; // 6141
	int _6142[91];
	game::Ent vr_skewer_head; // 6233
	float vr_skewer_listgen; // 6234
	float vr_skewer_walk; // 6235
	float vr_skewer_walked; // 6236
	float vr_skewer_rebuilds; // 6237
	int _6238[2];
	game::Ent vr_skewer_prev; // 6240
	int _6241[49];
	float vr_carry_quiet; // 6290
	float vr_carry_asheld; // 6291
	int _6292[16];
	glm::vec3 vr_throw_vel; // 6308
	float vr_throw_age; // 6311
	int _6312[6];
	float vr_fling_gibhits; // 6318
	float vr_fling_gibspared; // 6319
	int _6320;
	float vr_fling_drophits; // 6321
	float vr_fling_dropspared; // 6322
	int _6323[8];
	game::Ent vr_cfx_ent; // 6331, not saved
	float vr_cfx_model; // 6332, not saved
	glm::vec3 vr_cfx_org; // 6333, not saved
	glm::vec3 vr_cfx_ang; // 6336, not saved
	int _6339[6];
	float vr_carry_take_into; // 6345, not saved
	int _6346[36];
	float vr_sgib_live; // 6382
	int _6383[17];
	float vr_gore_stick_thrown; // 6400
	int _6401[7];
	float vr_prop_held_hit; // 6408
	int _6409[20];
	float vr_gib_burstsoundtime; // 6429
	glm::vec3 vr_gib_burst_at; // 6430
	int _6433[9];
	float vr_gore_sent; // 6442
	int _6443[14];
	float vr_slab_t0; // 6457
	float vr_slab_t1; // 6458
	int _6459[4];
	game::Ent vr_gib_knocked; // 6463
	float vr_gib_knocktime; // 6464
	int _6465[19];
	float VR_MELEE_POMMEL_SWORD_; // 6484, no definition
	int _6485[22];
	int mh_pp[9]; // 6507
	int _6516[18];
	int mh_cp[9]; // 6534
	int _6543[185];
	int mh_hfar[24]; // 6728
	int _6752[48];
	int mh_hgrip[24]; // 6800
	int _6824[48];
	int mh_hwrist[24]; // 6872
	int _6896[51];
	int mh_hdt[24]; // 6947
	int _6971;
	int bat_a[8]; // 6972
	int _6980[16];
	int bat_b[8]; // 6996
	int _7004[16];
	int bat_t[8]; // 7020
	int _7028[2];
	int bat_va[8]; // 7030
	int _7038[16];
	int bat_vb[8]; // 7054
	int _7062[51];
	float vr_bash_counter; // 7113
	float vr_bash_both; // 7114
	float vr_bash_exhaust_dmg; // 7115
	float vr_bash_exhaust_push; // 7116
	float vr_mpt_f[9]; // 7117
	float vr_mpt_fh[9]; // 7126
	float vr_mpt_kind[9]; // 7135
	int vr_mpt_name[9]; // 7144, saved as ev_string
	float vr_mpt_n; // 7153
	int _7154[10];
	glm::vec3 vr_mclub_tip; // 7164
	glm::vec3 vr_mclub_butt; // 7167
	int _7170[3];
	float vr_mline_slot; // 7173
	glm::vec3 vr_mline_shape; // 7174
	glm::vec3 vr_mline_from; // 7177
	glm::vec3 vr_mline_org; // 7180
	glm::vec3 vr_mline_tipofs; // 7183
	int _7186[2];
	glm::vec3 vr_mhead_lo; // 7188
	glm::vec3 vr_mhead_hi; // 7191
	int _7194;
	glm::vec3 vr_mline_near; // 7195
	glm::vec3 vr_mline_grip; // 7198
	glm::vec3 vr_mline_far; // 7201
	float vr_mline_free; // 7204
	float vr_mline_hs; // 7205
	float vr_mline_tip; // 7206
	float vr_mline_gw; // 7207
	float vr_mline_back; // 7208
	float vr_mline_bend; // 7209
	glm::vec3 vr_mline_bend_p; // 7210
	glm::vec3 vr_mline_bend_y; // 7213
	int _7216[10];
	float vr_blade_f; // 7226
	int _7227[2];
	float vr_mpart_blunt; // 7229
	int _7230[5];
	float vr_ps_set; // 7235
	float vr_ps_yaw; // 7236
	float vr_ps_cos; // 7237
	float vr_ps_sin; // 7238
	int _7239[31];
	glm::vec3 vr_mbody_hit; // 7270
	glm::vec3 vr_mbody_dmg; // 7273
	float vr_mclose_blade; // 7276
	float vr_msw_decide; // 7277
	int _7278[11];
	float vr_melee_wallwin; // 7289
	int _7290[11];
	glm::vec3 vr_rib_p0[48]; // 7301
	glm::vec3 vr_rib_p1[48]; // 7445
	float vr_rib_i[48]; // 7589
	float vr_rib_r[48]; // 7637
	float vr_rib_wd[48]; // 7685
	glm::vec3 vr_rib_wat[48]; // 7733
	glm::vec3 vr_rib_wn[48]; // 7877
	float vr_rib_n; // 8021
	float vr_rib_rmax; // 8022
	glm::vec3 vr_rib_lo; // 8023
	glm::vec3 vr_rib_hi; // 8026
	int _8029[8];
	float vr_msw_probe; // 8037
	float vr_msw_more; // 8038
	game::Ent vr_msw_edge; // 8039
	glm::vec3 vr_msw_edge_at; // 8040
	float vr_msw_edge_i; // 8043
	glm::vec3 vr_msw_wall_at; // 8044
	float vr_msw_wall_i; // 8047
	int _8048[4];
	float vr_melee_pommel_last; // 8052
	float vr_melee_slap_last; // 8053
	int _8054[4];
	float vr_melee_whoosh_alt; // 8058
	int _8059[8];
	float vr_swish_blew; // 8067
	float vr_swish_chan; // 8068
	int _8069[40];
	game::Ent vr_bash_victims; // 8109
	float vr_bash_reach_mul; // 8110
	float vr_bash_pad_mul; // 8111
	glm::vec3 vr_bash_across; // 8112
	int _8115[3];
	float vr_kd_surprise; // 8118
	float vr_kd_stagger_recover; // 8119
	float vr_kd_stagger_sure; // 8120
	float vr_kd_stagger_far; // 8121
	float vr_test_shove_run; // 8122
	int _8123[69];
	float NumProximityGrenades; // 8192
	int _8193[2];
	float vr_gren_fuse_last; // 8195
	float vr_gren_rearms; // 8196
	float vr_gren_ticks; // 8197
	int _8198[10];
	float vr_grenshot_saw; // 8208
	int _8209;
	game::Str vr_grenshot_why; // 8210
	int _8211[59];
	float vr_lob_time; // 8270
	float vr_lob_how; // 8271
	float vr_lob_speed; // 8272
	int _8273[44];
	float vr_reload_by_pouch; // 8317
	int _8318[10];
	float vr_flatreload_proc_go; // 8328
	int _8329[12];
	float vr_reload_mixed; // 8341
	int _8342[34];
	float vr_reload_make_front; // 8376
	int _8377[16];
	game::Ent vr_reload_out_r; // 8393
	glm::vec3 vr_reload_out_at; // 8394
	glm::vec3 vr_reload_out_way; // 8397
	glm::vec3 vr_reload_out_vel; // 8400
	glm::vec3 vr_reload_out_hand; // 8403
	int _8406[13];
	float vr_reload_kind_wid; // 8419
	float vr_reload_kind_front; // 8420
	float vr_reload_kind_slug; // 8421
	int _8422[29];
	float vr_ssg_eject_after_open; // 8451
	float vr_ssg_keep_live; // 8452
	int _8453[2];
	game::Str vr_ssg_hitdesc; // 8455
	int _8456[28];
	float vr_pouch_mag_count; // 8484
	float vr_pouch_mag_slot; // 8485
	float vr_pouch_mag_across; // 8486
	float vr_pouch_mag_up; // 8487
	int _8488;
	float vr_pouch_contact; // 8489
	int _8490[4];
	float vr_reload_props_time; // 8494
	int _8495[9];
	float revgripKeep; // 8504
	int _8505;
	float vr_revgrip_flips; // 8506
	float vr_revgrip_refused; // 8507
	int _8508[29];
	float vr_rt_pc_case; // 8537
	float vr_rt_pc_before; // 8538
	float vr_rt_pc_at; // 8539
	float vr_rt_pc_near; // 8540
	float vr_rt_pc_vz; // 8541
	float vr_rt_pc_settle; // 8542
	float vr_rt_pc_from; // 8543
	game::Ent vr_rt_pc_mag; // 8544
	game::Ent vr_rt_pc_watch; // 8545
	int _8546[9];
	float qcconv_bench_sink; // 8555
	int _8556[6];
	game::Ent qcconv_bench_ent; // 8562
	int _8563[5];
	float vr_debris_done; // 8568
	int _8569[10];
	float vr_att_attached; // 8579
	float vr_att_detached; // 8580
	int _8581[20];
	float vr_crates_done; // 8601
	float vr_crate_piecesoundtime; // 8602
	int _8603[13];
	float vr_metal_soundtime; // 8616
	float vr_metal_hits; // 8617
	float vr_splinters_sent; // 8618
	float vr_blood_sent; // 8619
	float vr_ad_blood_sent; // 8620
	game::Ent vr_ad_blood_watch; // 8621
	float vr_ad_blood_watched; // 8622
	int _8623[66];
	float vr_sgib_st_n[10]; // 8689
	float vr_sgib_st_h[10]; // 8699
	float vr_sgib_st_v[10]; // 8709
	int vr_sgib_ring[256]; // 8719, saved as ev_entity
	float vr_sgib_ringid[256]; // 8975
	float vr_sgib_serial; // 9231
	float vr_sgib_head; // 9232
	float vr_sgib_used; // 9233
	float vr_sgib_counted; // 9234
	float vr_sgib_made; // 9235
	float vr_sgib_brains_made; // 9236
	float vr_sgib_rolls; // 9237
	float vr_sgib_rolldmg; // 9238
	float vr_sgib_rocksize; // 9239
	float vr_sgib_blast; // 9240
	float vr_sgib_blastserial; // 9241
	game::Ent vr_sgib_blastlist; // 9242
	game::Ent vr_sgib_blastinf; // 9243
	game::Ent vr_sgib_blastby; // 9244
	game::Ent vr_sgib_blastself; // 9245
	float vr_sgib_flushing; // 9246
	glm::vec3 vr_sgib_at; // 9247
	int _9250[21];
	int VR_SGIB_INFLICTORS_[13]; // 9271
	float VR_SGIB_INFLICTOR_KINDS_[13]; // 9284, no definition
	int _9297;
	int VR_SGIB_NAMES_[9]; // 9298
	float VR_SGIB_CDMG_[9]; // 9307, no definition
	int _9316[18];
	game::Ent vr_mount_last_by; // 9334
	int _9335[29];
	float MAX_CHARMER_DISTANCE_; // 9364, no definition
	int _9365[8];
	float vr_wt_near_dist; // 9373
	int _9374[7];
	glm::vec3 vr_fire_spot[256]; // 9381
	float vr_fire_spot_large[256]; // 10149
	float vr_fire_spots; // 10405
	int _10406[14];
	game::Ent vr_wt_test_target; // 10420
	game::Ent vr_wt_test_missile; // 10421
	float vr_wt_test_until; // 10422
	float vr_wt_test_blood; // 10423
	float vr_wt_test_kind; // 10424
	int _10425[42];
	game::Str MG_intermissiontext; // 10467
	game::Ent MG_telefrag_victim; // 10468
	game::Ent MG_telefrag_monster; // 10469
	int _10470[25];
	int LightStyles[26]; // 10495
	int LightStylesHalf[13]; // 10521
	int _10534[22];
	int MG_poses[38][2]; // 10556
	int _10632[64];
	game::Ent MGH_horde_ent; // 10696
	float MGH_initial_serverflags; // 10697
	float MGH_restart_queued; // 10698, not saved
	int _10699[2];
	float MGH_keys_silver; // 10701
	float MGH_keys_gold; // 10702
	float MGH_powerup_chance; // 10703
	int _10704[14];
	float MGH_key_spawned; // 10718
	int _10719[24];
	int MGH_SQUADS_[30][6]; // 10743
	int _10923;
	int MGH_WAVES_[16][5]; // 10924
	int _11004[26];
	float MG3_upgrade_health; // 11030
	float MG3_upgrade_shells; // 11031
	float MG3_upgrade_nails; // 11032
	float MG3_upgrade_rockets; // 11033
	float MG3_upgrade_cells; // 11034
	float MG3_bloody; // 11035
	int _11036[17];
	float mg3_damage; // 11053
	int _11054[15];
	float GH_HOLD_SPEED_; // 11069, no definition
	int _11070[56];
	float gg_where; // 11126
	game::Ent gg_player; // 11127
	float gg_hand; // 11128
	float gg_slot; // 11129
	game::Ent gg_ent; // 11130
	glm::vec3 gg_at; // 11131
	float gg_moved; // 11134
	float gh_nexttag; // 11135
	int _11136[16];
	float gr_path; // 11152
	glm::vec3 gr_pa; // 11153
	float gr_ba; // 11156
	glm::vec3 gr_pb; // 11157
	float gr_bb; // 11160
	game::Ent gr_sim; // 11161
	int _11162[105];
	float stl_was_on; // 11267
	game::Ent stl_players; // 11268
	float stl_anim_guard; // 11269
	int _11270[52];
	glm::vec3 stl_ahead_way; // 11322
	int _11325[25];
	game::Ent ar_nav_first; // 11350
	float ar_nav_scanned; // 11351
	float ar_nav_pick_far; // 11352
	int _11353[17];
	float vr_nav_trail_steps; // 11370
	float stt2_step; // 11371
	float stt2_stage; // 11372
	float stt2_t0; // 11373
	float stt2_fails; // 11374
	game::Ent stt2_p; // 11375
	glm::vec3 stt2_phome; // 11376
	game::Ent stt2_m1; // 11379
	game::Ent stt2_m2; // 11380
	game::Ent stt2_m3; // 11381
	game::Ent stt2_m4; // 11382
	float stt2_v; // 11383
	float stt2_w; // 11384
	float stt2_x; // 11385
	float stt2_r; // 11386
	float stt2_s; // 11387
	glm::vec3 stt2_at; // 11388
	glm::vec3 stt2_dir; // 11391
	glm::vec3 stt2_mhome; // 11394
	float stt2_kind_i; // 11397
	float stt2_tick; // 11398
	int _11399[10];
	glm::vec3 stt2_way1; // 11409
	glm::vec3 stt2_way2; // 11412
	glm::vec3 stt2_way3; // 11415
	int _11418[15];
	float stt3_gate; // 11433
	glm::vec3 stt3_image; // 11434
	glm::vec3 stt3_spot; // 11437
	glm::vec3 stt3_post; // 11440
	float stt3_room; // 11443
	float stt3_cross; // 11444
	float stt3_near; // 11445
	float stt3_hostile; // 11446
	int _11447[5];
	float stt4_alpha; // 11452
	game::Ent stt4_wall; // 11453
	float stt4_trail; // 11454
	float stt4_near; // 11455
	float stt4_hid; // 11456
	glm::vec3 stt4_ahead; // 11457
	glm::vec3 stt4_side; // 11460
	game::Ent stt4_probe; // 11463
	glm::vec3 stt4_p2; // 11464
	float stt4_min2; // 11467
	float stt4_omni; // 11468
	float stt4_steps0; // 11469
	int _11470[9];
	glm::vec3 stt4_pp; // 11479
	glm::vec3 stt4_c; // 11482
	glm::vec3 stt4_s; // 11485
	glm::vec3 stt4_d; // 11488
	glm::vec3 stt4_mpos; // 11491
	glm::vec3 stt4_fpos; // 11494
	float stt4_cand; // 11497
	float stt4_prog; // 11498
	float stt4_aprog; // 11499
	float stt4_trial; // 11500
	float stt4_nt; // 11501
	float stt4_minD; // 11502
	float stt4_r; // 11503
	glm::vec3 stt4_rej; // 11504
	float stt4_n; // 11507
	int _11508;
	float stt4_seed; // 11509
	int _11510[7];
	game::Ent stt5_v; // 11517
	game::Ent stt5_n; // 11518
	game::Ent stt5_s; // 11519
	game::Ent stt5_a; // 11520
	game::Ent stt5_w; // 11521
	game::Ent stt5_f; // 11522
	float stt5_scene; // 11523
	int _11524[10];
	float stt6_lift; // 11534
	float stt6_stage; // 11535
	float stt6_t0; // 11536
	float stt6_wait; // 11537
	game::Ent stt6_plat; // 11538
	float stt6_speed; // 11539
	game::Ent stt6_m; // 11540
	int _11541[12];
	float stt7_case; // 11553
	float stt7_last; // 11554
	float stt7_out; // 11555
	float stt7_lift; // 11556
	float stt7_stage; // 11557
	float stt7_t0; // 11558
	float stt7_held; // 11559
	float stt7_prev; // 11560
	float stt7_bounces; // 11561
	float stt7_entered; // 11562
	float stt7_wait; // 11563
	game::Ent stt7_plat; // 11564
	game::Ent stt7_m; // 11565
	glm::vec3 stt7_mid; // 11566
	int _11569[12];
	game::Ent stt_m; // 11581
	game::Ent stt_p; // 11582
	glm::vec3 stt_home; // 11583
	float stt_yaw; // 11586
	glm::vec3 stt_phome; // 11587
	float stt_step; // 11590
	float stt_stage; // 11591
	float stt_t0; // 11592
	float stt_n; // 11593
	glm::vec3 stt_at; // 11594
	float stt_v; // 11597
	float stt_fails; // 11598
	float stt_tick; // 11599
	game::Ent stt_gib; // 11600
	int _11601[15];
	game::Str vr_button_how; // 11616
	int _11617[8];
	game::Ent vr_buttons; // 11625
	float vr_buttons_listed; // 11626
	int _11627[2];
	float vr_seg_t0; // 11629
	float vr_seg_t1; // 11630
	int _11631[35];
	float vr_deathdoll_models; // 11666
	int _11667[6];
	float modelindex_eyes; // 11673
	float modelindex_player; // 11674
	float intermission_running; // 11675
	float intermission_exittime; // 11676
	int _11677[11];
	game::Str nextmap; // 11688
	int _11689[3];
	float foundHoneyFogSettings; // 11692
	int _11693[4];
	float vr_restart_queued; // 11697, not saved
	float vr_death_menu_hold; // 11698, not saved
	float vr_death_menu_asked; // 11699, not saved
	float vr_death_menu_respawn; // 11700, not saved
	int _11701[4];
	glm::vec3 vr_dm_beside_at; // 11705
	game::Ent vr_dm_beside; // 11708
	int _11709[31];
	int VR_OBIT_MONSTERS_[48]; // 11740
	int VR_OBIT_TRAPS_[18]; // 11788
	int VR_OBIT_WEAPONS_[12][5]; // 11806
	int _11866[272];
	float vr_tut_precaching; // 12138
	int _12139[19];
	float vr_cp_loading; // 12158, not saved
	int _12159[6];
	float vr_music_track; // 12165
	int _12166[4];
	float vr_tut_goto_seen; // 12170, not saved
	float vr_tut_goto_ready; // 12171, not saved
	int _12172[14];
	float MG3_explosion_blasts; // 12186
	int _12187[38];
	float vr_flatthrow_refused; // 12225
	int _12226[16];
	float vr_clip_short; // 12242
	int _12243[9];
	float xHeadForward; // 12252
	float xHeadUp; // 12253
	float xHeadRadius; // 12254
	float xHeadLeft; // 12255
	int _12256[10];
	float positionalHeadshotTime; // 12266
	int _12267;
	float vr_laser_bounces; // 12268
	float vr_laser_bounce_ratio; // 12269
	float vr_laser_stops; // 12270
	int _12271[8];
	game::Ent vr_shot_pending; // 12279
	int _12280[33];
	game::Ent multi_ent; // 12313
	float multi_damage; // 12314
	int _12315[14];
	game::Ent vr_proj_target; // 12329
	glm::vec3 vr_proj_at; // 12330
	glm::vec3 vr_proj_dir; // 12333
	float vr_proj_factor; // 12336
	float vr_proj_armed; // 12337
	float vr_proj_hits; // 12338
	int _12339[26];
	float vr_lightning_hitpass; // 12365
	int _12366[32];
	float vr_lg_starts; // 12398
	int _12399[23];
	float dump_coord; // 12422
	int _12423[5];
	float vr_test_armor_kind; // 12428
	float vr_test_held_kind; // 12429
	game::Ent vr_test_armor_last; // 12430
	game::Ent vr_test_target; // 12431
	glm::vec3 vr_test_home; // 12432
	float vr_test_shot; // 12435
	float vr_test_on; // 12436
	float vr_test_world; // 12437
	float vr_test_other; // 12438
	game::Ent vr_test_cover_grunt; // 12439
	int _12440[17];
	float vr_lg_trail_draws; // 12457
	int _12458[13];
	float vr_run_hub_touched; // 12471
	int _12472[9];
	int VR_MONSTER_KINDS_[129][7]; // 12481
	int _13384[9];
	float vr_rpk_busy; // 13393
	float vr_rpk_misfit; // 13394
	float vr_rpk_seed; // 13395
	float vr_rpk_heldmask; // 13396
	game::Ent vr_rpk_weapons; // 13397
	float vr_rpk_seen; // 13398
	float vr_rpk_swapped; // 13399
	float vr_rpk_kept; // 13400
	float vr_rpk_bad[49]; // 13401, not saved
	game::Str vr_rpk_cls; // 13450
	float vr_rpk_sf; // 13451
	float vr_rpk_cat; // 13452
	float vr_rpk_tier; // 13453
	float vr_rpk_wid; // 13454
	float vr_rpk_aid; // 13455
	float vr_rpk_ad; // 13456
	int VR_RPK_ITEMS_[28][5]; // 13457
	int _13597[3];
	int vr_rpk_rcls[48]; // 13600, not saved, as ev_string
	float vr_rpk_rsf[48]; // 13648, not saved
	float vr_rpk_rcat[48]; // 13696, not saved
	float vr_rpk_rtier[48]; // 13744, not saved
	float vr_rpk_rwid[48]; // 13792, not saved
	float vr_rpk_raid[48]; // 13840, not saved
	float vr_rpk_rad[48]; // 13888, not saved
	float vr_rpk_nrows; // 13936, not saved
	int _13937[13];
	float vr_rpk_cand[49]; // 13950
	float vr_rpk_ncand; // 13999
	int _14000[15];
	float vr_run_er_state; // 14015
	int _14016[4];
	float vr_run_er_bad[160]; // 14020, not saved
	game::Str vr_run_er_badmap; // 14180, not saved
	float vr_run_er_lastrow; // 14181
	float vr_run_er_tm; // 14182
	int _14183[9];
	float vr_run_ec_spawnsolid; // 14192, not saved
	int _14193[61];
	game::Ent vr_wpn_dropped; // 14254
	int _14255[5];
	float vr_flatreload_go; // 14260
	int _14261[12];
	float vr_holster_refused; // 14273
	int _14274[15];
	float vr_dml_gibs_gone; // 14289
	float vr_dml_weapons_gone; // 14290
	int _14291[3];
	float vr_dml_count; // 14294
	int _14295[3];
	float vr_dml_test_off; // 14298
	int _14299[2];
	float vr_gtrim_next; // 14301
	float vr_gtrim_gone; // 14302
	int _14303[13];
	float vr_rv_keep_live; // 14316
	int _14317[64];
	float vr_flatholster_swaps; // 14381
	float vr_flatholster_drops; // 14382
	float vr_flatholster_blocked; // 14383
	int _14384[6];
	float vr_flatholster_pa; // 14390
	float vr_flatholster_pb; // 14391
	int _14392;
	float vr_flatholster_unloads; // 14393
	int _14394[5];
	float vr_flatholster_cycles; // 14399
	float vr_flatholster_puts; // 14400
	float vr_flatholster_keys; // 14401
	int _14402[9];
	float vr_flatholster_pickup_left; // 14411
	int _14412[17];
	float vr_fdrl_starts; // 14429
	float vr_fdrl_refused; // 14430
	float vr_fdrl_ends; // 14431
	float vr_fdrl_interrupts; // 14432
	int _14433[24];
	float vr_hat_mode; // 14457
	int _14458[8];
	float vr_amt_mode; // 14466
	int _14467;
	float vr_amt_front; // 14468
	float vr_amt_flat; // 14469
	float vr_amt_spikes; // 14470
	float vr_amt_clip; // 14471
	int _14472[33];
	float vr_flatgren_thrown; // 14505
	float vr_flatgren_lastspeed; // 14506
	float vr_flatgren_lastheld; // 14507
	game::Ent vr_flatgren_last; // 14508
	game::Ent vr_flatthrow_last; // 14509
	glm::vec3 vr_flatthrow_from; // 14510
	float vr_flatthrow_watch; // 14513
	game::Ent vr_flatthrow_hitwho; // 14514
	int _14515[21];
	float vr_hgren_stowed; // 14536
	float vr_hgren_stow_refused; // 14537
	int _14538[2];
	glm::vec3 vr_flatthrow_dir; // 14540
	glm::vec3 vr_flatthrow_ang; // 14543
	int _14546[8];
	float vr_flatthrow_ammo0; // 14554
	float vr_flatthrow_ammo1; // 14555
	int _14556;
	float vr_flatthrow_count; // 14557
	float vr_flatthrow_lastspeed; // 14558
	float vr_flatthrow_lastheld; // 14559
	int _14560[10];
	float vr_flatthrow_cancels; // 14570
	int _14571[4];
	glm::vec3 vr_flatthrow_hitvel; // 14575
	glm::vec3 vr_flatthrow_hitorg; // 14578
	int _14581[6];
	glm::vec3 vr_flatgrab_hitpt; // 14587
	float vr_flatgrab_count; // 14590
	float vr_flatgrab_releases; // 14591
	int _14592[20];
	float vr_flatcatch_count; // 14612
	int _14613[26];
	float vr_saw_sounds_live; // 14639, not saved
	float vr_saw_replay_at; // 14640, not saved
	int _14641[54];
	game::Ent vr_decap_ent; // 14695
	game::Ent vr_decap_by; // 14696
	float vr_decap_time; // 14697
	float vr_decap_chance; // 14698
	glm::vec3 vr_decap_vel; // 14699
	glm::vec3 vr_decap_at; // 14702
	float vr_decap_how; // 14705
	glm::vec3 vr_decap_slashvel; // 14706
	float vr_decap_count; // 14709
	game::Ent vr_decap_lasthead; // 14710
	float vr_decap_pops; // 14711
	int _14712[15];
	glm::vec3 vr_decap_zone_top; // 14727
	glm::vec3 vr_decap_zone_bottom; // 14730
	int _14733[3];
	game::Str vr_decap_no; // 14736
	float vr_decap_quiet; // 14737
	int _14738;
	game::Str vr_decap_why; // 14739
	int _14740[8];
	game::Str vr_decap_judge_why; // 14748
	float vr_decap_judge_zone; // 14749
	int _14750[27];
	float vr_decap_rolls; // 14777
	float vr_decap_rollpops; // 14778
	int _14779[3];
	game::Ent vr_gore_test_only; // 14782
	float vr_gore_test_quiet; // 14783
	int _14784[2];
	float vr_poptest_spread; // 14786
	int _14787;
	float vr_poptest_bn[15]; // 14788
	float vr_poptest_bpop[15]; // 14803
	float vr_poptest_bsum[15]; // 14818
	float VR_DECAP_TEST_SPEED_[3]; // 14833, no definition
	float VR_DECAP_TEST_STRENGTH_[3]; // 14836, no definition
	int _14839[11];
	float vr_limb_cuts; // 14850
	float vr_limb_pops; // 14851
	game::Ent vr_limb_last; // 14852
	int _14853[4];
	float vr_limb_endspurts; // 14857
	int _14858[2];
	int vr_limb_bdmg[24]; // 14860
	int vr_limb_corpse_dmg[24]; // 14884
	int _14908[6];
	int vr_limb_wn[24]; // 14914
	int _14938[28];
	float vr_crush_calls; // 14966
	float vr_crush_cuts; // 14967
	float vr_crush_heads; // 14968
	float vr_crush_gibs; // 14969
	float vr_ar_give_exact; // 14970
	int _14971[10];
	float vr_ar_seq; // 14981
	float vr_ar_roll_type; // 14982
	float vr_ar_roll_mask; // 14983
	float vr_ar_hold_roll; // 14984
	int _14985[5];
	float vr_ar_debris_made; // 14990
	int _14991[3];
	float vr_ar_precached; // 14994
	float vr_ar_half_precached; // 14995
	float vr_ar_beast_rolls; // 14996
	float vr_ar_beast_armoured; // 14997
	game::Str vr_ar_break_sound_last; // 14998
	float vr_ar_debris_grabs; // 14999
	int _15000[4];
	float vr_ar_split_made; // 15004
	float vr_ar_split_mass; // 15005
	float vr_ar_split_whole; // 15006
	int _15007[3];
	game::Ent vr_ar_cut_ent; // 15010
	float vr_ar_cut_mask; // 15011
	glm::vec3 vr_ar_cut_at[15]; // 15012
	glm::vec3 vr_ar_cut_ang[15]; // 15057
	game::Ent vr_ar_plate_hit_ent; // 15102
	float vr_ar_plate_hit_time; // 15103
	game::Ent vr_ar_shot_ent; // 15104
	float vr_ar_shot_time; // 15105
	glm::vec3 vr_ar_shot_at; // 15106
	float vr_ar_shot_piece; // 15109
	float vr_ar_shots; // 15110
	game::Ent vr_ar_fly_ent; // 15111
	float vr_ar_fly_time; // 15112
	glm::vec3 vr_ar_fly_from; // 15113
	int _15116[2];
	float vr_ar_fx_sparks; // 15118
	float vr_ar_fx_bled; // 15119
	game::Ent vr_ar_fx_ent; // 15120
	float vr_ar_fx_time; // 15121
	game::Ent vr_ar_pel_ent; // 15122
	float vr_ar_pel[15]; // 15123
	float vr_ar_pel_sum; // 15138
	float vr_ar_share[15]; // 15139
	float vr_ar_last_save; // 15154
	game::Ent vr_ar_block_inf; // 15155
	game::Ent vr_ar_block_ent; // 15156
	float vr_ar_block_time; // 15157
	float vr_ar_last_piece; // 15158
	int _15159;
	float vr_pp_pops; // 15160
	float vr_pp_last_pop; // 15161
	float vr_pp_pulses; // 15162
	float vr_pp_cracks; // 15163
	int _15164[10];
	glm::vec3 vr_teeth_mouth; // 15174
	glm::vec3 vr_teeth_facing; // 15177
	glm::vec3 vr_teeth_side; // 15180
	int _15183[7];
	float vr_limb_test_sgibs; // 15190
	int _15191[28];
	float vr_held_scenery_n; // 15219
	float vr_dropcap_mended; // 15220
	int _15221[11];
	float vr_enemygun_spent_arcs; // 15232
	int _15233[34];
	float vr_np_shots; // 15267
	float vr_np_dry; // 15268
	float vr_np_racks; // 15269
	float vr_np_hits; // 15270
	float vr_np_lastfactor; // 15271
	game::Ent vr_np_target; // 15272
	game::Ent vr_np_lastnail; // 15273
	glm::vec3 vr_np_lastfrom; // 15274
	glm::vec3 vr_np_lastfwd; // 15277
	glm::vec3 vr_np_lasthit; // 15280
	glm::vec3 vr_np_lasthitvel; // 15283
	float vr_np_lasthitat; // 15286
	int _15287[10];
	float vr_np_lavahits; // 15297
	float vr_np_lavashots; // 15298
	float vr_np_lastdmg; // 15299
	int _15300[52];
	float vr_rv_shots; // 15352
	float vr_rv_bot_slugs; // 15353
	float vr_rv_dry; // 15354
	float vr_rv_ej_spent; // 15355
	float vr_rv_ej_live; // 15356
	float vr_rv_loaded; // 15357
	float vr_rv_lastch; // 15358
	float vr_rv_lastch2; // 15359
	float vr_rv_refusals; // 15360
	float vr_rv_spinrefused; // 15361
	float vr_rv_opened; // 15362
	float vr_rv_closed; // 15363
	game::Str vr_rv_lasthow; // 15364
	float vr_rv_lastdmg; // 15365
	float vr_rv_lastpart; // 15366
	game::Ent vr_rv_lasthit; // 15367
	int _15368[12];
	glm::vec3 vr_rv_port; // 15380
	glm::vec3 vr_rv_axis; // 15383
	glm::vec3 vr_rv_up; // 15386
	glm::vec3 vr_rv_left; // 15389
	int _15392[8];
	glm::vec3 vr_rv_ej_vel; // 15400
	int _15403[5];
	float vr_rv_rollrate; // 15408
	float vr_rv_swingrefused; // 15409
	float vr_rv_armshare; // 15410
	float vr_rv_rollmax; // 15411
	float vr_rv_turnrate; // 15412
	int _15413[2];
	glm::vec3 vr_rv_push; // 15415
	float vr_rv_pushmax; // 15418
	float vr_rv_pushturn; // 15419
	int _15420[8];
	float vr_superaxe_bursts; // 15428
	int _15429[26];
	float vr_pickuptest_view; // 15455
	int _15456[19];
	game::Ent vr_classtest_spawner; // 15475
	int _15476[6];
	float keytip_step; // 15482
	float keytip_frames; // 15483
	game::Ent keytip_key; // 15484
	game::Ent keytip_tip; // 15485
	int _15486[2];
	float tutpit_step; // 15488
	float tutpit_frames; // 15489
	int _15490[2];
	float palmrest_step; // 15492
	float palmrest_frames; // 15493
	game::Ent palmrest_gun; // 15494
	int _15495[3];
	float palmgrab_step; // 15498
	float palmgrab_frames; // 15499
	glm::vec3 palmgrab_trk; // 15500
	glm::vec3 palmgrab_mark; // 15503
	game::Ent palmgrab_gun; // 15506
	int _15507[25];
	float vr_embed_woundruns; // 15532
	float vr_embed_stabbing; // 15533
	int _15534[121];
	game::Ent vr_embed_host; // 15655
	float vr_embed_hostmodel; // 15656
	glm::vec3 vr_embed_at; // 15657
	glm::vec3 vr_embed_vel; // 15660
	float vr_embed_gap; // 15663
	float vr_embed_last_hold; // 15664
	float vr_embed_last_amount; // 15665
	int _15666[4];
	float vr_embed_fgarmed; // 15670
	glm::vec3 vr_embed_fgroot; // 15671
	glm::vec3 vr_embed_fgwent; // 15674
	int _15677[21];
	float vr_embed_slidesounds; // 15698
	float vr_embed_slidebloods; // 15699
	int _15700;
	float vr_embed_braked; // 15701
	int _15702;
	float vr_embed_fgoff; // 15703
	float vr_embed_fgmain; // 15704
	float vr_embed_fgper; // 15705
	int _15706[8];
	float vr_pfire_shots; // 15714
	float vr_pfire_frames; // 15715
	glm::vec3 vr_pfire_dir; // 15716
	int _15719;
	float vr_pfire_wid; // 15720
	float vr_pfire_flags; // 15721
	game::Ent vr_pfire_inst; // 15722
	glm::vec3 vr_pfire_pos; // 15723
	glm::vec3 vr_pfire_rot; // 15726
	glm::vec3 vr_pfire_shotrot; // 15729
	glm::vec3 vr_pfire_muzzle; // 15732
	float vr_pfire_wframe; // 15735
	int _15736[7];
	float vr_pfire_settles; // 15743
	int _15744[48];
	glm::vec3 vr_skewer_o; // 15792
	glm::vec3 vr_skewer_tip; // 15795
	glm::vec3 vr_skewer_way; // 15798
	int _15801[71];
	float vr_liquid_type; // 15872
	int _15873[16];
	float vr_wound_liquid; // 15889
	float vr_wound_sent; // 15890
	float vr_wound_lastkind; // 15891
	int _15892[19];
	glm::vec3 vr_hr_at; // 15911
	glm::vec3 vr_hr_dir; // 15914
	float vr_hr_part; // 15917
	int _15918[2];
	game::Ent vr_hr_watch; // 15920
	float vr_hr_watch_until; // 15921
	int _15922[40];
	float vr_burn_part; // 15962
	glm::vec3 vr_burn_out; // 15963
	int _15966[11];
	float vr_burn_onbody; // 15977
	int _15978;
	float vr_burn_ypart; // 15979
	glm::vec3 vr_burn_yat; // 15980
	glm::vec3 vr_burn_yout; // 15983
	int _15986;
	glm::vec3 vr_burn_scorch_out; // 15987
	int _15990[4];
	float vr_burn_crackles; // 15994
	int _15995[5];
	float vr_burn_blasted; // 16000
	game::Ent vr_burn_blast_last; // 16001
	int _16002[3];
	float vr_burn_len; // 16005
	int _16006[11];
	float vr_map_got; // 16017
	glm::vec3 vr_map_at; // 16018
	glm::vec3 vr_map_out; // 16021
	game::Ent vr_map_source; // 16024
	int _16025[8];
	glm::vec3 vr_fv_lo; // 16033
	glm::vec3 vr_fv_hi; // 16036
	float vr_fv_r; // 16039
	int _16040[5];
	float vr_burn_hiss_next; // 16045
	int _16046[2];
	game::Ent vr_burn_mapbody_next; // 16048
	int _16049[2];
	glm::vec3 vr_mb_fire; // 16051
	int _16054[3];
	float vr_burn_lava_next; // 16057
	int _16058[15];
	float vr_st_case; // 16073
	float vr_st_step; // 16074
	float vr_st_t0; // 16075
	float vr_st_n; // 16076
	game::Ent vr_st_a; // 16077
	game::Ent vr_st_b; // 16078
	game::Ent vr_st_c; // 16079
	game::Ent vr_st_d; // 16080
	int _16081[22];
	float vr_fg_shots; // 16103
	float vr_fg_dry; // 16104
	float vr_fg_ignited; // 16105
	float vr_fg_hits; // 16106
	float vr_fg_booms; // 16107
	game::Ent vr_fg_lastflare; // 16108
	glm::vec3 vr_fg_lastfrom; // 16109
	glm::vec3 vr_fg_lastfwd; // 16112
	float vr_fg_lastbarrel; // 16115
	game::Ent vr_fg_out; // 16116
	float vr_fg_out_at; // 16117
	int _16118[30];
	float vr_hot_lying_next; // 16148
	int _16149[6];
	float vr_hot_off_cleared; // 16155
	int _16156[10];
	float vr_shock_carried; // 16166
	float vr_shock_sent; // 16167
	float vr_shock_burnt; // 16168
	int _16169[11];
	float vr_wz_case; // 16180
	float vr_wz_frame; // 16181
	glm::vec3 vr_wz_surface; // 16182
	float vr_wz_yaw; // 16185
	glm::vec3 vr_wz_eye; // 16186
	game::Ent vr_wz_caster; // 16189
	float vr_wz_drawn; // 16190
	float vr_wz_lit; // 16191
	float vr_wz_shot; // 16192
	glm::vec3 vr_wz_knight; // 16193
	int _16196[7];
	float vr_sa_case; // 16203
	float vr_sa_frame; // 16204
	float vr_sa_yaw; // 16205
	float vr_sa_pitch; // 16206
	float vr_sa_swing; // 16207
	game::Ent vr_sa_caster; // 16208
	int _16209[3];
	float vr_bmt_case; // 16212
	float vr_bmt_frame; // 16213
	game::Ent vr_bmt_caster; // 16214
	game::Ent vr_bmt_mark; // 16215
	int _16216[9];
	game::Ent vr_dtest_target; // 16225
	glm::vec3 vr_dtest_at; // 16226
	glm::vec3 vr_dtest_dir; // 16229
	int _16232[10];
	float vr_sgib_test; // 16242
	float vr_sgib_test_step; // 16243
	float vr_sgib_test_t; // 16244
	game::Ent vr_sgib_test_m; // 16245
	game::Ent vr_sgib_test_g; // 16246
	game::Ent vr_sgib_test_e; // 16247
	float vr_sgib_test_id; // 16248
	float vr_sgib_test_a; // 16249
	float vr_sgib_test_b; // 16250
	int _16251;
	float vr_sgib_test_gore; // 16252
	float vr_sgib_test_wound; // 16253
	float vr_sgib_test_blood; // 16254
	int _16255[10];
	float vr_gst_k; // 16265
	float vr_gst_n; // 16266
	int vr_gst_g[6]; // 16267, saved as ev_entity
	float vr_gst_stuck[54]; // 16273
	float vr_gst_burst[54]; // 16327
	float vr_gst_speed[54]; // 16381
	int _16435[7];
	float vr_sgib_mtest_pass; // 16442
	float vr_sgib_mtest_fail; // 16443
	int _16444[3];
	float vr_sgib_sso_pass; // 16447
	float vr_sgib_sso_fail; // 16448
	int _16449[7];
	game::Ent vr_dct_runner; // 16456
	float vr_dct_made; // 16457
	float vr_dct_total; // 16458
	float vr_dct_maxseen; // 16459
	float vr_dct_tookone; // 16460
	float vr_dct_flyfaded; // 16461
	float vr_dct_lastspeed; // 16462
	float vr_dct_done; // 16463
	game::Ent vr_dct_flyer; // 16464
	game::Ent vr_dct_other1; // 16465
	game::Ent vr_dct_other2; // 16466
	game::Ent vr_dct_other3; // 16467
	int _16468[3];
	game::Ent vr_bat_e0; // 16471
	game::Ent vr_bat_e1; // 16472
	game::Ent vr_bat_e2; // 16473
	game::Ent vr_bat_e3; // 16474
	float vr_bat_busy; // 16475
	float vr_bat_state; // 16476
	float vr_bat_wait; // 16477
	float vr_bat_until; // 16478
	float vr_bat_rule; // 16479
	glm::vec3 vr_bat_was0; // 16480
	glm::vec3 vr_bat_was1; // 16483
	glm::vec3 vr_bat_was2; // 16486
	glm::vec3 vr_bat_was3; // 16489
	float vr_bat_gap0; // 16492
	float vr_bat_gap1; // 16493
	float vr_bat_gap2; // 16494
	float vr_bat_gap3; // 16495
	glm::vec3 vr_bat_dead0; // 16496
	glm::vec3 vr_bat_dead1; // 16499
	game::Ent vr_bat_render; // 16502
	float vr_bat_sweep; // 16503
	float vr_bat_size0[40]; // 16504
	float vr_bat_spread[4]; // 16544
	float vr_bat_spreadd; // 16548
	float vr_bat_spawn_health; // 16549
	int _16550[16];
	float vr_bat_took; // 16566
	float vr_bat_debris; // 16567
	int _16568[2];
	game::Ent vr_bat_cut; // 16570
	int _16571[3];
	float vr_dlt_busy; // 16574
	float vr_dlt_case; // 16575
	float vr_dlt_state; // 16576
	float vr_dlt_wait; // 16577
	float vr_dlt_until; // 16578
	float vr_dlt_flew; // 16579
	float vr_dlt_ticks; // 16580
	float vr_dlt_scale0; // 16581
	float vr_dlt_ramp0; // 16582
	float vr_dlt_kd0; // 16583
	game::Ent vr_dlt_e; // 16584
	int _16585[10];
	float vr_arc_busy; // 16595
	float vr_arc_state; // 16596
	float vr_arc_frames; // 16597
	int _16598[5];
	float vr_ttk_busy; // 16603
	float vr_ttk_run; // 16604
	float vr_ttk_trial; // 16605
	float vr_ttk_step; // 16606
	float vr_ttk_shots; // 16607
	float vr_ttk_aim; // 16608
	float vr_ttk_until; // 16609
	float vr_ttk_nail_until; // 16610
	float vr_ttk_frame0; // 16611
	float vr_ttk_own; // 16612
	float vr_ttk_god; // 16613
	glm::vec3 vr_ttk_org; // 16614
	glm::vec3 vr_ttk_ang; // 16617
	game::Ent vr_ttk_e; // 16620
	game::Ent vr_ttk_nail; // 16621
	float vr_ttk_res[72]; // 16622
	int _16694[11];
	game::Ent vr_bmp_ogre; // 16705
	game::Ent vr_bmp_scrag; // 16706
	int _16707[4];
	game::Ent vr_art_a; // 16711
	game::Ent vr_art_b; // 16712
	float vr_art_state; // 16713
	float vr_art_until; // 16714
	float vr_art_rule; // 16715
	float vr_art_helm; // 16716
	float vr_art_cuts; // 16717
	float vr_art_dtime; // 16718
	int _16719;
	game::Ent vr_art_c; // 16720
	float vr_art_cwear; // 16721
	game::Ent vr_art_deb; // 16722
	game::Ent vr_art_deb2; // 16723
	float vr_art_deb_mass; // 16724
	float vr_art_deb_bad; // 16725
	int _16726[11];
	float vr_art_mode; // 16737
	float vr_art_frames; // 16738
	float vr_art_pre0; // 16739
	float vr_art_made0; // 16740
	game::Ent vr_art_k; // 16741
	game::Ent vr_art_dk; // 16742
	float vr_art_kwear; // 16743
	float vr_art_dkwear; // 16744
	int _16745[2];
	glm::vec3 vr_art_kdied; // 16747
	glm::vec3 vr_art_dkdied; // 16750
	int _16753[3];
	float vr_aft_busy; // 16756
	int _16757;
	float vr_ars_busy; // 16758
	int _16759[2];
	game::Ent vr_as_subject; // 16761
	game::Ent vr_dzs_subject; // 16762
	int _16763[7];
	float vr_eh_in0; // 16770
	float vr_eh_sounds; // 16771
	float vr_eh_spurts; // 16772
	float vr_eh_bloods; // 16773
	float vr_eh_travel; // 16774
	float vr_eh_keep_speed; // 16775
	float vr_eh_keep_angle; // 16776
	float vr_et_on; // 16777
	float vr_et_case; // 16778
	float vr_et_s; // 16779
	float vr_et_t0; // 16780
	float vr_et_v; // 16781
	float vr_et_v2; // 16782
	game::Ent vr_et_m; // 16783
	game::Ent vr_et_w; // 16784
	game::Ent vr_et_w2; // 16785
	float vr_ef_strength; // 16786
	glm::vec3 vr_et_at; // 16787
	float vr_et_flags; // 16790
	int _16791[3];
	float vr_rg_scene; // 16794
	int _16795[8];
	float vr_et_up; // 16803
	int _16804[8];
	float vr_eh_for; // 16812
	float vr_eh_flags; // 16813
	glm::vec3 vr_eh_fw; // 16814
	glm::vec3 vr_eh_want; // 16817
	glm::vec3 vr_eh_aim; // 16820
	glm::vec3 vr_eh_end; // 16823
	glm::vec3 vr_eh_start; // 16826
	glm::vec3 vr_eh_home; // 16829
	float vr_eh_ahead; // 16832
	float vr_eh_down; // 16833
	float vr_eh_along; // 16834
	game::Ent vr_ee_target; // 16835
	game::Str vr_eh_givecmd; // 16836
	int _16837[3];
	float vr_eh_part; // 16840
	float vr_eh_limb; // 16841
	int _16842[6];
	float vr_em_free; // 16848
	float vr_em_t1; // 16849
	float vr_em_t2; // 16850
	float vr_em_tax; // 16851
	float vr_em_sword; // 16852
	float vr_em_shallow; // 16853
	float vr_em_axe; // 16854
	float vr_em_share; // 16855
	glm::vec3 vr_em_org; // 16856
	glm::vec3 vr_em_inhand; // 16859
	float vr_em_turned; // 16862
	game::Str vr_em_class; // 16863
	int _16864;
	game::Ent vr_em_box; // 16865
	float vr_eg_on; // 16866
	glm::vec3 vr_eg_handle0; // 16867
	float vr_eg_gap; // 16870
	float vr_eg_ratio; // 16871
	float vr_eg_n; // 16872
	float vr_eg_grip; // 16873
	int _16874[8];
	int vr_ets_g[4]; // 16882, saved as ev_entity
	game::Ent vr_ets_r; // 16886
	float vr_ets_then; // 16887
	float vr_ets_peak; // 16888
	float vr_ets_n; // 16889
	int _16890[7];
	float vr_ets_hb; // 16897
	float vr_ets_ho; // 16898
	glm::vec3 vr_ets_way; // 16899
	int _16902[10];
	float vr_ef_max; // 16912
	glm::vec3 vr_ef_at; // 16913
	glm::vec3 vr_ef_hand; // 16916
	int _16919[2];
	float vr_ec_tries; // 16921
	int _16922[3];
	glm::vec3 vr_la_c0; // 16925
	glm::vec3 vr_la_h0; // 16928
	glm::vec3 vr_la_side; // 16931
	glm::vec3 vr_la_home; // 16934
	float vr_la_peak; // 16937
	int _16938[4];
	game::Ent vr_fs_g; // 16942
	float vr_fs_i; // 16943
	float vr_fs_peak; // 16944
	float vr_fs_synth; // 16945
	float vr_fs_n; // 16946
	int _16947[19];
	float vr_skl_save; // 16966
	float vr_skl_phase; // 16967
	float vr_skl_reb; // 16968
	int _16969;
	float vr_ppt_on; // 16970
	float vr_ppt_s; // 16971
	float vr_ppt_wait; // 16972
	float vr_ppt_t0; // 16973
	float vr_ppt_begun; // 16974
	float vr_ppt_frames; // 16975
	float vr_ppt_start; // 16976
	float vr_ppt_prog0; // 16977
	float vr_ppt_prog; // 16978
	float vr_ppt_case; // 16979
	float vr_ppt_mask; // 16980
	float vr_ppt_shot; // 16981
	float vr_ppt_god; // 16982
	float vr_ppt_invinc; // 16983
	int _16984[12];
	game::Ent vr_ppt_g0; // 16996
	game::Ent vr_ppt_g1; // 16997
	game::Ent vr_ppt_g2; // 16998
	glm::vec3 vr_ppt_at0; // 16999
	glm::vec3 vr_ppt_at1; // 17002
	glm::vec3 vr_ppt_at2; // 17005
	int _17008[4];
	float vr_ppt_samples; // 17012
	int _17013[2];
	float vr_ee_mode; // 17015
	float vr_ee_real; // 17016
	glm::vec3 vr_ee_offhome; // 17017
	game::Ent vr_ee_m2; // 17020
	float vr_ee_blades0; // 17021
	int _17022[11];
	float vr_e8_v; // 17033
	glm::vec3 vr_e8_at; // 17034
	float vr_e8_brake; // 17037
	game::Ent vr_e8_g; // 17038
	float vr_e8_rag; // 17039
	float vr_e8_limbs; // 17040
	float vr_e8_decap; // 17041
	int _17042;
	float vr_e9_snap; // 17043
	float vr_e9_flat; // 17044
	glm::vec3 vr_e9_face; // 17045
	float vr_e9_shots; // 17048
	game::Ent vr_e9_g; // 17049
	float vr_e9_yaw; // 17050
	glm::vec3 vr_e9_at; // 17051
	float vr_ep_props; // 17054
	glm::vec3 vr_ep_at; // 17055
	glm::vec3 vr_ep_off; // 17058
	glm::vec3 vr_ep_from; // 17061
	int _17064;
	game::Ent vr_skl_g1; // 17065
	game::Ent vr_skl_g2; // 17066
	game::Ent vr_skl_old; // 17067
	int _17068[4];
	float vr_eq_gap; // 17072
	float vr_eq_d0; // 17073
	glm::vec3 vr_eq_dir0; // 17074
	float vr_eq_turned; // 17077
	float vr_eq_off; // 17078
	float vr_eq_tries; // 17079
	glm::vec3 vr_eq_hold; // 17080
	glm::vec3 vr_eq_turn; // 17083
	float vr_eq_along; // 17086
	int _17087[3];
	float vr_ed_hand; // 17090
	float vr_ed_swings; // 17091
	float vr_ed_bits; // 17092
	int _17093[4];
	float vr_dg_blade; // 17097
	float vr_dg_hp; // 17098
	int _17099[3];
	float vr_sp_hp; // 17102
	float vr_sp_n; // 17103
	float vr_sp_k; // 17104
	float vr_sp_stuck; // 17105
	int _17106[5];
	float vr_ft_hp; // 17111
	float vr_ft_n; // 17112
	float vr_ft_wid; // 17113
	float vr_ft_flags; // 17114
	float vr_ft_ahead; // 17115
	float vr_ft_stuck; // 17116
	game::Ent vr_ft_held; // 17117
	game::Str vr_ft_name; // 17118
	int _17119[3];
	float vr_ft_shot; // 17122
	int _17123[4];
	glm::vec3 vr_fm5_line; // 17127
	float vr_fm5_thrown0; // 17130
	float vr_fm5_kind; // 17131
	float vr_fm5_cf; // 17132
	float vr_fm5_hit; // 17133
	int _17134[3];
	float vr_fw_gapmain; // 17137
	float vr_fw_gapoff; // 17138
	float vr_fw_frames; // 17139
	float vr_fw_end; // 17140
	float vr_fw_bothmin; // 17141
	float vr_fw_hold; // 17142
	float vr_fw_pastmain; // 17143
	float vr_fw_pastoff; // 17144
	float vr_fw_stillgapm; // 17145
	float vr_fw_stillgapo; // 17146
	float vr_fw_walkpast; // 17147
	float vr_fw_stillin; // 17148
	float vr_fw_dmax; // 17149
	float vr_fw_hp; // 17150
	float vr_fw_dmax6; // 17151
	float vr_fw_dcut; // 17152
	float vr_fw_dcut3; // 17153
	glm::vec3 vr_fw_from; // 17154
	game::Str vr_fw_name; // 17157
	game::Ent vr_fw_w; // 17158
	float vr_fw_saved_kd; // 17159
	float vr_fw_saved_stag; // 17160
	float vr_fw_saved_push; // 17161
	int _17162[6];
	float vr_pe_saved_kd; // 17168
	float vr_pe_saved_stag; // 17169
	float vr_pe_saved_push; // 17170
	float vr_pe_saved_smooth; // 17171
	game::Str vr_pe_name; // 17172
	int _17173[8];
	float vr_vs_s; // 17181
	float vr_vs_t0; // 17182
	float vr_vs_along; // 17183
	float vr_vs_spot; // 17184
	float vr_vs_cm; // 17185
	float vr_vs_last; // 17186
	int _17187[5];
	float vr_ef_flat; // 17192
	float vr_ef_s; // 17193
	float vr_ef_t0; // 17194
	float vr_ef_pressed; // 17195
	float vr_ef_cells; // 17196
	float vr_ef_health; // 17197
	float vr_ef_shots; // 17198
	float vr_ef_pshots; // 17199
	float vr_ef_starts; // 17200
	float vr_ef_pulls; // 17201
	game::Str vr_ef_name; // 17202
	int _17203[8];
	float vr_at_s; // 17211
	float vr_at_t0; // 17212
	float vr_at_n; // 17213
	float vr_at_after; // 17214
	float vr_at_count; // 17215
	float vr_at_health; // 17216
	float vr_at_shells; // 17217
	float vr_at_flat; // 17218
	float vr_at_anim; // 17219
	game::Ent vr_at_dg; // 17220
	float vr_at_kind; // 17221
	float vr_at_wid; // 17222
	game::Ent vr_at_rec; // 17223
	game::Ent vr_at_w; // 17224
	glm::vec3 vr_at_aim; // 17225
	int _17228;
	float vr_at_push; // 17229
	int _17230[2];
	float vr_at_guns; // 17232
	float vr_atg_i; // 17233
	float vr_aer_to; // 17234
	float vr_aer_settle; // 17235
	int _17236[18];
	float vr_at_press; // 17254
	float vr_at_gap0; // 17255
	int _17256[6];
	float vr_arec_u0; // 17262
	float vr_arec_u1; // 17263
	float vr_arec_u2; // 17264
	float vr_arec_u3; // 17265
	float vr_arec_u4; // 17266
	float vr_arec_d0; // 17267
	float vr_arec_d1; // 17268
	float vr_arec_d2; // 17269
	float vr_arec_d3; // 17270
	float vr_arec_d4; // 17271
	int _17272[3];
	game::Ent vr_arec_lying; // 17275
	game::Ent vr_arec_stow; // 17276
	game::Ent vr_arec_bad; // 17277
	int _17278[8];
	int vr_atg_pks[5]; // 17286, saved as ev_entity
	float vr_atg_2h; // 17291
	game::Str vr_atg_model; // 17292
	int _17293[5];
	float vr_aer_shots; // 17298
	float vr_aer_frames; // 17299
	float vr_aer_starts; // 17300
	float vr_aer_n0; // 17301
	float vr_aer_p0; // 17302
	float vr_aer_s0; // 17303
	float vr_aer_fc; // 17304
	float vr_aer_flast; // 17305
	float vr_aer_press; // 17306
	int _17307[6];
	glm::vec3 vr_rg_f0; // 17313
	glm::vec3 vr_rg_u0; // 17316
	glm::vec3 vr_rg_blade; // 17319
	float vr_rg_frames; // 17322
	float vr_rg_mid; // 17323
	float vr_rg_last; // 17324
	float vr_rg_back; // 17325
	float vr_rg_flips0; // 17326
	int _17327[10];
	float vr_fg_spot; // 17337
	glm::vec3 vr_fg_hs0; // 17338
	glm::vec3 vr_fg_line; // 17341
	game::Ent vr_fg_d; // 17344
	glm::vec3 vr_fg_hp; // 17345
	glm::vec3 vr_fg_bl; // 17348
	glm::vec3 vr_fg_aim; // 17351
	float vr_fg_nudges; // 17354
	float vr_fg_tries; // 17355
	int _17356[5];
	glm::vec3 vr_fg_rf0; // 17361
	glm::vec3 vr_fg_ru0; // 17364
	float vr_fg_bend0; // 17367
	glm::vec3 vr_fg_l1; // 17368
	float vr_fg_took0; // 17371
	int _17372[4];
	float vr_fgt_flips; // 17376
	float vr_fgt_refused; // 17377
	float vr_fgt_rev; // 17378
	glm::vec3 vr_fgt_to; // 17379
	int _17382[3];
	float vr_tg_hp; // 17385
	float vr_tg_dead; // 17386
	float vr_tg_count0; // 17387
	float vr_tg_pf; // 17388
	glm::vec3 vr_tg_at; // 17389
	game::Str vr_tg_model; // 17392
	int _17393[4];
	float vr_tg_own; // 17397
	float vr_tg_sword; // 17398
	float vr_tg_axe; // 17399
	float vr_tg_gun; // 17400
	int _17401[4];
	float vr_tp_ang1; // 17405
	float vr_tp_anyb[6]; // 17406
	float vr_tp_spunsw[3]; // 17412
	float vr_tp_tumblesw[3]; // 17415
	float vr_tp_i; // 17418
	float vr_tp_on; // 17419
	float vr_tp_keep; // 17420
	float vr_tp_keeps; // 17421
	float vr_tp_keept; // 17422
	glm::vec3 vr_tp_from; // 17423
	float vr_tp_hit[15]; // 17426
	float vr_tp_angsum[15]; // 17441
	float vr_tp_tumble[6]; // 17456
	float vr_tp_axeang[12]; // 17462
	float vr_tp_early; // 17474
	float vr_tp_yaw; // 17475
	int _17476[10];
	float vr_rt_i; // 17486
	float vr_rt_on; // 17487
	float vr_rt_keepp; // 17488
	float vr_rt_keepb; // 17489
	float vr_rt_soon; // 17490
	float vr_rt_most; // 17491
	float vr_rt_ang[30]; // 17492
	float vr_rt_max[30]; // 17522
	float vr_rt_stuck[30]; // 17552
	int _17582[7];
	float vr_rt_sumok; // 17589
	float vr_rt_sumang; // 17590
	float vr_rt_sumstuck; // 17591
	int _17592[3];
	float VR_TD_FROM_; // 17595, no definition
	float vr_td_case; // 17596
	float vr_td_speed; // 17597
	float vr_td_hp; // 17598
	game::Str vr_td_model; // 17599
	float vr_td_stuck; // 17600
	float vr_td_dead; // 17601
	float vr_td_d0; // 17602
	float vr_td_drift; // 17603
	float vr_td_floatcount; // 17604
	float vr_td_gibs; // 17605
	float vr_td_killed; // 17606
	float vr_td_ptstuck; // 17607
	float vr_td_ptn; // 17608
	float vr_td_otherstuck; // 17609
	float vr_td_blunt; // 17610
	float vr_td_floated; // 17611
	float vr_td_maxdmg; // 17612
	int _17613[6];
	float vr_fa_case; // 17619
	float vr_fa_z0; // 17620
	float vr_fa_model; // 17621
	float vr_fa_floatcount; // 17622
	float vr_fa_keepcut; // 17623
	int _17624[7];
	float vr_as_owned; // 17631
	float vr_as_case; // 17632
	glm::vec3 vr_as_rest; // 17633
	glm::vec3 vr_as_way; // 17636
	glm::vec3 vr_as_side; // 17639
	glm::vec3 vr_as_tip; // 17642
	float vr_as_glide; // 17645
	game::Ent vr_as_g; // 17646
	int _17647[3];
	game::Ent vr_aft_a; // 17650
	game::Ent vr_aft_b; // 17651
	game::Ent vr_aft_c; // 17652
	game::Ent vr_aft_d; // 17653
	float vr_aft_until; // 17654
	float vr_aft_rule; // 17655
	float vr_aft_helm; // 17656
	float vr_aft_cuts; // 17657
	float vr_aft_dtime; // 17658
	float vr_aft_made0; // 17659
	float vr_aft_pb; // 17660
	float vr_aft_broke; // 17661
	float vr_aft_cut; // 17662
	int _17663[7];
	float vr_ars_step; // 17670
	float vr_ars_until; // 17671
	float vr_ars_rule; // 17672
	float vr_ars_dtime; // 17673
	float vr_ars_pdmg; // 17674
	game::Ent vr_ars_e0; // 17675
	game::Ent vr_ars_e1; // 17676
	game::Ent vr_ars_e2; // 17677
	game::Ent vr_ars_e3; // 17678
	float vr_ars_n; // 17679
	float vr_ars_kind; // 17680
	glm::vec3 vr_ars_org; // 17681
	float vr_ars_missed; // 17684
	float vr_ars_react; // 17685
	float vr_ars_god; // 17686
	glm::vec3 vr_ars_at; // 17687
	glm::vec3 vr_ars_pre; // 17690
	glm::vec3 vr_ars_fc0; // 17693
	glm::vec3 vr_ars_fc; // 17696
	float vr_ars_settle_n; // 17699
	float vr_ars_settle; // 17700
	float vr_ars_t0; // 17701
	game::Str vr_ars_why; // 17702
	game::Ent vr_ars_proj; // 17703
	game::Ent vr_ars_targ; // 17704
	float vr_ars_h0; // 17705
	float vr_ars_hp0; // 17706
	float vr_ars_m0; // 17707
	float vr_ars_fails; // 17708
	float vr_ars_noline; // 17709
	float vr_ars_shots0; // 17710
	glm::vec3 vr_ars_dir; // 17711
	float vr_ars_bone1; // 17714
	float vr_ars_ragact; // 17715
	float vr_ars_push; // 17716
	float vr_ars_pspeed; // 17717
	glm::vec3 vr_ars_v1; // 17718
	int _17721[5];
	glm::vec3 vr_ars_lineat; // 17726
	int _17729[11];
	float vr_sphitdps_case; // 17740
	float vr_sphitdps_frame; // 17741
	float vr_sphitdps_dmg; // 17742
	float vr_sphitdps_reaims0; // 17743
	float vr_sphitdps_t0; // 17744
	game::Ent vr_sphitdps_grunt; // 17745
	glm::vec3 vr_sphitdps_spot; // 17746
	float vr_sphitdps_open; // 17749
	float vr_sphitdps_lean; // 17750
	float vr_sphitdps_hidden; // 17751
	int _17752[4];
	float flatkeysTestStep; // 17756
	float flatkeysTestWas; // 17757
	int _17758;
	float vr_ffx_on; // 17759
	float vr_ffx_s; // 17760
	float vr_ffx_case; // 17761
	float vr_ffx_t0; // 17762
	float vr_ffx_wait; // 17763
	float vr_ffx_ammo; // 17764
	glm::vec3 vr_ffx_from; // 17765
	game::Ent vr_ffx_item; // 17768
	int _17769[14];
	float vr_ffx_pressAt; // 17783
	float vr_ffx_flewAt; // 17784
	float vr_ffx_flewHand; // 17785
	float vr_ffx_doubled; // 17786
	game::Ent vr_ffx_item2; // 17787
	int _17788[3];
	float vr_ffx_gruntHp; // 17791
	float vr_ffx_top; // 17792
	float vr_ffx_frames; // 17793
	float vr_ffx_twoHand; // 17794
	float vr_ffx_d0; // 17795
	glm::vec3 vr_ffx_rel; // 17796
	float vr_ffx_swingTop; // 17799
	float vr_ffx_near; // 17800
	game::Ent vr_ffx_grunt; // 17801
	int _17802[3];
	float vr_ffx_shells0; // 17805
	int _17806;
	float vr_ffx_gripGone; // 17807
	float vr_ffx_stepMost; // 17808
	float vr_ffx_offAtFlight; // 17809
	float vr_ffx_shotsLeft; // 17810
	float vr_ffx_actAt; // 17811
	float vr_ffx_gunStep[2]; // 17812
	glm::vec3 vr_ffx_relPrev; // 17814
	int _17817[3];
	float vr_ffx_b0; // 17820
	float vr_ffx_b3; // 17821
	int _17822[7];
	game::Ent vr_ffx_gren; // 17829
	float vr_ffx_thrown; // 17830
	int _17831;
	game::Ent vr_ffx_guideGren; // 17832
	float vr_ffx_guideHit; // 17833
	float vr_ffx_guideCount; // 17834
	int _17835[8];
	float vr_fgt_on; // 17843
	float vr_fgt_s; // 17844
	float vr_fgt_case; // 17845
	float vr_fgt_t0; // 17846
	float vr_fgt_wait; // 17847
	glm::vec3 vr_fgt_last; // 17848
	glm::vec3 vr_fgt_look; // 17851
	int _17854[7];
	float vr_sst_on; // 17861
	float vr_sst_s; // 17862
	float vr_sst_case; // 17863
	float vr_sst_t0; // 17864
	float vr_sst_wait; // 17865
	float vr_sst_hits0; // 17866
	float vr_sst_hp0; // 17867
	float vr_sst_felt0; // 17868
	float vr_sst_wounds0; // 17869
	game::Ent vr_sst_nail; // 17870
	float vr_sst_palm; // 17871
	int _17872[17];
	float vr_pit_on; // 17889
	float vr_pit_s; // 17890
	float vr_pit_t0; // 17891
	float vr_pit_wait; // 17892
	float vr_pit_rocket; // 17893
	float vr_pit_n; // 17894
	glm::vec3 vr_pit_rel; // 17895
	float vr_pit_relt; // 17898
	int _17899[12];
	float vr_gft_on; // 17911
	float vr_gft_s; // 17912
	float vr_gft_case; // 17913
	float vr_gft_t0; // 17914
	float vr_gft_wait; // 17915
	game::Ent vr_gft_g; // 17916
	float vr_gft_arm; // 17917
	float vr_gft_ticks0; // 17918
	float vr_gft_catch; // 17919
	float vr_gft_count; // 17920
	float vr_gft_dmg; // 17921
	game::Ent vr_gft_shooter; // 17922
	game::Ent vr_gft_target; // 17923
	float vr_gft_dt0; // 17924
	float vr_gft_dt1; // 17925
	float vr_gft_dt2; // 17926
	float vr_gft_tk0; // 17927
	float vr_gft_tk1; // 17928
	float vr_gft_tk2; // 17929
	float vr_gft_grab; // 17930
	float vr_gft_rearm0; // 17931
	int _17932[9];
	float vr_fmt_on; // 17941
	float vr_fmt_n; // 17942
	float vr_fmt_same; // 17943
	float vr_fmt_last; // 17944
	glm::vec3 vr_fmt_from; // 17945
	float vr_fmt_jumped; // 17948
	float vr_fmt_found; // 17949
	int _17950[6];
	float vr_fbt_on; // 17956
	float vr_fbt_s; // 17957
	float vr_fbt_case; // 17958
	float vr_fbt_frames; // 17959
	game::Ent vr_fbt_m; // 17960
	glm::vec3 vr_fbt_home; // 17961
	glm::vec3 vr_fbt_fw; // 17964
	float vr_fbt_sent0; // 17967
	float vr_fbt_tally0; // 17968
	float vr_fbt_drawn0; // 17969
	float vr_fbt_clip0; // 17970
	float vr_fbt_ref_tally; // 17971
	float vr_fbt_ref_drawn; // 17972
	float vr_fbt_still; // 17973
	glm::vec3 vr_fbt_last; // 17974
	glm::vec3 vr_fbt_aim; // 17977
	int _17980;
	float vr_fbt_bone; // 17981
	float vr_fbt_pops0; // 17982
	float vr_fbt_fount; // 17983
	float vr_fbt_made6; // 17984
	float vr_fbt_drawn6; // 17985
	float vr_fbt_shots; // 17986
	float vr_fbt_quick; // 17987
	float vr_fbt_ref_sg_corpse; // 17988
	float vr_fbt_ref_sg_sent; // 17989
	int _17990[9];
	float vr_fsw_on; // 17999
	float vr_fsw_s; // 18000
	float vr_fsw_case; // 18001
	float vr_fsw_t0; // 18002
	float vr_fsw_wait; // 18003
	float vr_fsw_shot; // 18004
	game::Ent vr_fsw_bm; // 18005
	game::Ent vr_fsw_bo; // 18006
	int _18007[13];
	float vr_fsw_stance; // 18020
	int _18021[7];
	float vr_fsw_hs; // 18028
	int _18029[4];
	float vr_fnk_base; // 18033
	float vr_fnk_wl; // 18034
	float vr_fnk_wr; // 18035
	float vr_fnk_e0; // 18036
	float vr_fnk_e1; // 18037
	float vr_fnk_e2; // 18038
	float vr_fnk_e3; // 18039
	float vr_fnk_e4; // 18040
	float vr_fnk_e5; // 18041
	game::Str vr_fnk_what; // 18042
	int _18043[9];
	float vr_rt_load; // 18052, not saved
	float vr_rt_frames; // 18053, not saved
	int _18054[6];
	float vr_rt_swapped; // 18060
	float vr_rt_broken; // 18061
	float vr_rt_crossed; // 18062
	float vr_rt_guns; // 18063
	float vr_rt_named; // 18064
	float vr_rt_hash; // 18065
	int _18066[12];
	float vr_itt_fired; // 18078
	int _18079[3];
	float vr_itt_case; // 18082
	int _18083[5];
	float vr_rdt_step; // 18088
	float vr_rdt_frames; // 18089
	float vr_rdt_clip; // 18090
	game::Ent vr_rdt_other; // 18091
	int _18092[6];
	float vr_mswt_fail; // 18098
	int _18099;
	float vr_mswt_hit; // 18100
	glm::vec3 vr_mswt_at; // 18101
	int _18104[6];
	float vr_mmt_probeonly; // 18110
	glm::vec3 vr_mmt_g; // 18111
	glm::vec3 vr_mmt_a; // 18114
	int _18117[9];
	float vr_b1_on; // 18126
	float vr_b1_i; // 18127
	float vr_b1_frames; // 18128
	float vr_b1_slot; // 18129
	float vr_b1_same; // 18130
	float vr_b1_wid; // 18131
	float vr_b1_flags; // 18132
	game::Str vr_b1_name; // 18133
	int _18134[8];
	game::Ent lastspawn; // 18142
	int _18143[13];
	game::Ent bodyque_head; // 18156
	int _18157[31];
	game::Str vr_dt_class; // 18188
	game::Str vr_dt_name; // 18189
	float vr_dt_pack; // 18190
	float vr_dt_stand; // 18191
	float vr_dt_stands; // 18192
	float vr_dt_pain; // 18193
	float vr_dt_pains; // 18194
	float vr_dt_atk; // 18195
	float vr_dt_atks; // 18196
	game::Str vr_dt_snd1; // 18197
	game::Str vr_dt_snd2; // 18198
	int _18199;
	glm::vec3 vr_dummy_colour; // 18200
	int _18203[12];
	float vr_dummy_warned; // 18215, not saved
	int _18216[49];
	float vr_imptest_calls; // 18265
	int _18266[10];
	float vr_hl_kills; // 18276
	float vr_hl_blast_depth; // 18277
	game::Str vr_hl_what; // 18278
	int _18279[11];
	float MG_test_targets; // 18290
	game::Ent MG_test_barrel; // 18291
	float MG_test_blood; // 18292
	int _18293;
	game::Ent MG_test_actor; // 18294
	int _18295[4];
	float MG_T_started; // 18299
	int _18300[28];
	float MG1_H_autoran; // 18328, not saved
	int _18329[5];
	float MG1_H_spotfound; // 18334
	int _18335[9];
	float MGH_test_monitor; // 18344
	float MGH_test_wave; // 18345
	float MGH_test_fodder; // 18346
	float MGH_test_elites; // 18347
	float MGH_test_bosses; // 18348
	float MGH_test_squad; // 18349
	int _18350[7];
	float MG3_T_blasts0; // 18357
	float MG3_T_reps; // 18358
	float MG3_T_repcount; // 18359
	game::Ent MG3_T_player; // 18360
	float MG3_T_health0; // 18361
	int _18362[9];
	game::Ent MG3_T_aggro_m; // 18371
	game::Str MG3_T_aggro_name; // 18372
	float MG3_T_aggro_n; // 18373
	game::Ent MG3_T_lore; // 18374
	int _18375[30];
	game::Ent vr_mat_mon; // 18405
	float vr_mat_mode; // 18406
	float vr_mat_start; // 18407
	float vr_mat_hits; // 18408
	float vr_mat_dmg; // 18409
	float vr_mat_first; // 18410
	float vr_mat_first_off; // 18411
	float vr_mat_stepped; // 18412
	float vr_mat_after; // 18413
	float vr_mat_blows; // 18414
	float vr_mat_landed; // 18415
	float vr_mat_blowtime; // 18416
	int _18417[3];
	game::Ent vr_act_mon; // 18420
	float vr_act_angle; // 18421
	float vr_act_dist; // 18422
	float vr_act_start; // 18423
	float vr_act_hits; // 18424
	float vr_act_dmg; // 18425
	float vr_act_shots; // 18426
	float vr_act_shottime; // 18427
	float vr_act_first; // 18428
	float vr_act_first_off; // 18429
	float vr_act_first_bent; // 18430
	float vr_act_waits0; // 18431
	int _18432[3];
	float mg3wt_step; // 18435
	float mg3wt_next; // 18436
	game::Ent mg3wt_a; // 18437
	game::Ent mg3wt_b; // 18438
	game::Ent mg3wt_z; // 18439
	float mg3wt_h; // 18440
	float mg3wt_lastdmg; // 18441
	float mg3wt_gripmode; // 18442
	int _18443[14];
	float mg3wt_bolts_bounced; // 18457
	float mg3wt_bolts_seen; // 18458
	int _18459[6];
	float mg3wt_blood0; // 18465
	game::Ent mg3wt_target; // 18466
	int _18467[119];
	game::Ent le1; // 18586
	game::Ent le2; // 18587
	float lightning_end; // 18588
	int _18589[379];
	float vr_hk_shot_from; // 18968
	glm::vec3 vr_hk_shot_org; // 18969
	int _18972[169];
	float hknight_type; // 19141
	int _19142[247];
	game::Ent shub; // 19389
	int _19390[348];
	game::Ent vr_trailer; // 19738
	game::Ent vr_trailer_grunt; // 19739
	game::Ent vr_trailer_axe; // 19740
	glm::vec3 vr_trailer_grunt_org; // 19741
	glm::vec3 vr_trailer_grunt_ang; // 19744
	game::Str vr_trailer_grunt_class; // 19747
	float vr_trailer_ready; // 19748
	float vr_trailer_next_log; // 19749
	float vr_trailer_resets; // 19750
	int _19751[390];
	game::Ent bulletholes; // 20141
	game::Ent lastbullet; // 20142
	float numbulletholes; // 20143
	float lastbulletholeroll; // 20144
	int _20145;
	float visible_distance; // 20146
	game::Ent damage_inflictor; // 20147
	float footsteps; // 20148
	int _20149[27];
	float horn_active; // 20176
	game::Ent horn_charmer; // 20177
	int _20178[19];
	float discharged; // 20197
	game::Ent hipdecoy; // 20198
	int _20199[32];
	game::Ent tesla_target; // 20231
	float tesla_numtargets; // 20232
	int _20233[177];
	float NumGremlins; // 20410
	float NumSpawnGremlins; // 20411
	int _20412[304];
	float hip_earthquake; // 20716
	float quakeactive; // 20717
	int _20718[40];
	float vr_buzzsaws; // 20758
	int _20759[8];
	float earthquake_active; // 20767
	float earthquake_intensity; // 20768
	float cutscene_running; // 20769
	game::Ent tag_token_owner; // 20770
	int _20771[215];
	game::Ent theActor; // 20986
	game::Ent theMachine; // 20987
	float actorStage; // 20988
	int _20989[612];
	float ELV_BUTN_DIR_; // 21601, no definition
	int _21602[24];
	float impactVelocity; // 21626
	int _21627[36];
	float runespawn; // 21663
	game::Ent rune_spawn_spot; // 21664
	int _21665[155];
	game::Ent team1_lastspawn; // 21820
	game::Ent team2_lastspawn; // 21821
	float nextteamupdtime; // 21822
	int _21823[142];
	game::Ent endcam; // 21965
	int _21966[17];
	glm::vec3 fog_global_color; // 21983
	float fog_global_density; // 21986
	int _21987[35];
	float foggroup_cnt; // 22022
	float foggroup_current; // 22023
	int _22024[34];
	game::Ent ghost_boss; // 22058
	int _22059[31];
	float SKNIGHT_MOVETIME_; // 22090, no definition
	int _22091[73];
	float vr_mg3_infected_turned; // 22164
	int _22165[4];
	float vr_mg3_infected_drops; // 22169
	int _22170;
	int VR_INFECT_ROWS_[10][6]; // 22171
	int _22231[17];
	float vr_mg3_rockets; // 22248
	int _22249[10];
	float vr_mg3_demo_grenades; // 22259
	float vr_mg3_demo_blasts; // 22260
	game::Ent vr_mg3_demo_watch; // 22261
	float vr_mg3_demo_nearest; // 22262
	int _22263[10];
	float vr_mg3_diamonds; // 22273
	int _22274[131];
	float mg3mt_step; // 22405
	float mg3mt_next; // 22406
	game::Ent mg3mt_m1; // 22407
	game::Ent mg3mt_m2; // 22408
	game::Ent mg3mt_m3; // 22409
	game::Ent mg3mt_m4; // 22410
	float mg3mt_killed; // 22411
	float mg3mt_total; // 22412
	float mg3mt_kd; // 22413
	float mg3mt_h; // 22414
	float mg3mt_n; // 22415
	int _22416[5];
	game::Ent mg3mt_drop; // 22421
	int _22422[6];
	float mg3_orb_spheres; // 22428
	float mg3_orb_blowups; // 22429
	int _22430[29];
	float mg3_ghosts_gone; // 22459
	int _22460[69];
	float mg3_sacrifices; // 22529
	int _22530[12];
	float mg3_slime_blobs; // 22542
	float mg3_slime_children; // 22543
	float mg3_slime_stuck; // 22544
	float mg3_slime_hits; // 22545
	int _22546[11];
	float mg3_supsham_plasma; // 22557
	float mg3_supsham_bolts; // 22558
	int _22559[126];
	float mg3_chthon_spheres; // 22685
	float mg3_chthon_lavaballs; // 22686
	float mg3_chthon_volleys; // 22687
	float mg3_chthon_spirals; // 22688
	float mg3_chthon_gibs; // 22689
	float mg3_chthon_fades; // 22690
	float mg3_chthon_endings; // 22691
	int _22692[146];
	float mg3_bn_extra; // 22838
	int _22839[17];
	float mg3_shub_spammers; // 22856
	float mg3_shub_swipers; // 22857
	float mg3_shub_blasters; // 22858
	float mg3_shub_vortices; // 22859
	float mg3_shub_eyes; // 22860
	float mg3_shub_spheres; // 22861
	float mg3_shub_chunks; // 22862
	float mg3_shub_autogun; // 22863
	float mg3_shub_spam; // 22864
	float mg3_shub_spamblasts; // 22865
	float mg3_shub_blasts; // 22866
	float mg3_shub_gibs; // 22867
	float mg3_shub_waves; // 22868
	float mg3_shub_spamhits; // 22869
	int _22870[185];
	float mg3st_step; // 23055
	float mg3st_next; // 23056
	game::Ent mg3st_m; // 23057
	float mg3st_used; // 23058
	float mg3st_t; // 23059
	float mg3st_k; // 23060
	float mg3st_n; // 23061
	float mg3st_n2; // 23062
	int _23063[8];
	float mg3st_c1; // 23071
	float mg3st_c2; // 23072
	float mg3st_c3; // 23073
	float mg3st_c4; // 23074
	float mg3st_c5; // 23075
	int _23076[6];
	game::Ent mg3st_z; // 23082
	game::Ent mg3st_b; // 23083
	float mg3st_z0; // 23084
	float mg3st_floor; // 23085
	int _23086;
	game::Ent mg3st_d; // 23087
	int _23088[2];
	float mg3bt_step; // 23090
	float mg3bt_next; // 23091
	game::Ent mg3bt_a; // 23092
	game::Ent mg3bt_b; // 23093
	float mg3bt_n; // 23094
	float mg3bt_n2; // 23095
	float mg3bt_t; // 23096
	float mg3bt_k; // 23097
	float mg3bt_used; // 23098
	float mg3bt_c0; // 23099
	float mg3bt_c1; // 23100
	game::Ent mg3bt_ctr; // 23101
	int _23102[20];
	float mg3ct_step; // 23122
	float mg3ct_next; // 23123
	float mg3ct_k; // 23124
	float mg3ct_waited; // 23125
	float mg3ct_t; // 23126
	float mg3ct_kills; // 23127
	float mg3ct_n; // 23128
	float mg3ct_n2; // 23129
	float mg3ct_sph; // 23130
	float mg3ct_w1; // 23131
	float mg3ct_w2; // 23132
	float mg3ct_w3; // 23133
	float mg3ct_tele; // 23134
	float mg3ct_used; // 23135
	float mg3ct_map; // 23136
	float mg3ct_bn; // 23137
	float mg3ct_fades; // 23138
	game::Str mg3ct_nextmap; // 23139
	game::Ent mg3ct_c; // 23140
	int _23141[37];
	float vr_kd_room_dead_only; // 23178
	int _23179[10];
	float vr_kd_ledge_past; // 23189
	float vr_kd_ledge_edge; // 23190
	float vr_kd_ledge_zone; // 23191
	int _23192[3];
	float vr_kd_getup_shoves; // 23195
	float vr_kd_getup_shove_how; // 23196
	int _23197;
	float vr_hst_test; // 23198
	int _23199[2];
	float vr_hst_impact; // 23201
	int _23202[2];
	int vr_kdt_name[9]; // 23204, saved as ev_string
	int _23213[36];
	float vr_kdt_edge[9]; // 23249
	float vr_kdt_throw[9]; // 23258
	float vr_kdt_reach_set; // 23267
	float vr_kdt_launch; // 23268
	float vr_ad_splash; // 23269
	float vr_kdt_ready; // 23270
	int _23271[3];
	float vr_kdt_steps; // 23274
	float vr_kdt_first; // 23275
	float vr_kdt_fall; // 23276
	float vr_kdt_ledge; // 23277
	float vr_kdt_past; // 23278
	glm::vec3 vr_kdt_way; // 23279
	float vr_kdt_weight; // 23282
	float vr_kdt_resist; // 23283
	float vr_kdt_test_damage; // 23284
	float vr_kdt_test_dist; // 23285
	float vr_kdt_test_weapon; // 23286
	float vr_kdt_test_strength; // 23287
	int _23288[8];
	glm::vec3 vr_parry_way; // 23296
	float vr_parry_rag_push_set; // 23299
	float vr_parry_rag_reach_set; // 23300
	int _23301[2];
	float vr_kdt_tweight; // 23303
	int _23304[12];
	float vr_kdt_charge_side; // 23316
	glm::vec3 vr_kdt_charge_m; // 23317
	float vr_kdt_charge_out; // 23320
	float vr_kdt_charge_head; // 23321
	game::Str vr_kdt_charge_why; // 23322
	float vr_kdt_charge_sideon; // 23323
	int _23324[13];
	float vr_kdt_charge_slide; // 23337
	int _23338[7];
	float vr_kdt_took[9]; // 23345
	float vr_kdt_spawn_grunt; // 23354
	float vr_kdt_trial_push; // 23355
	float vr_kdt_trial_downs; // 23356
	float vr_kdt_trial_staggers; // 23357
	int _23358[15];
	int vr_rimp_next[25]; // 23373
	float vr_rimp_test; // 23398
	float vr_rimp_dealt; // 23399
	float vr_rimp_total; // 23400
	float vr_rimp_dents; // 23401
	int _23402[6];
	float vr_rsmash_sounds; // 23408
	float vr_rsmash_bloods; // 23409
	glm::vec3 vr_rsmash_at; // 23410
	float vr_rsmash_strikes; // 23413
	float vr_rsmash_fastest; // 23414
	float vr_rsmash_vol; // 23415
	float vr_rsmash_t; // 23416
	float vr_rimp_last; // 23417
	int _23418[2];
	float vr_rimp_piece; // 23420
	int _23421;
	glm::vec3 vr_rimp_at; // 23422
	int _23425[4];
	glm::vec3 vr_rimp_test_parts[24]; // 23429
	float vr_rimp_test_kept; // 23501
	int _23502[59];
	float active_clients; // 23561
	float max_clients; // 23562
	float real_frametime; // 23563
	float bot_count; // 23564
	float b_options; // 23565
	float waypoint_mode; // 23566
	float dump_mode; // 23567
	float waypoints; // 23568
	float direct_route; // 23569
	float sv_friction; // 23570
	float sv_gravity; // 23571
	float sv_accelerate; // 23572
	float sv_maxspeed; // 23573
	float sv_stopspeed; // 23574
	game::Ent fixer; // 23575
	game::Ent route_table; // 23576
	game::Ent b_temp1; // 23577
	game::Ent b_temp2; // 23578
	game::Ent b_temp3; // 23579
	game::Ent player_head; // 23580
	game::Ent phys_head; // 23581
	game::Ent way_head; // 23582
	float busy_waypoints; // 23583
	float saved_bots; // 23584
	float saved_skills1; // 23585
	float saved_skills2; // 23586
	float current_bots; // 23587
	int _23588[24];
	float bot_pmove; // 23612
	int _23613[83];
	game::Ent way_foot; // 23696
	int _23697[33];
	float BOT_PARRY_NEAR_; // 23730, no definition
	int _23731[8];
	glm::vec3 vr_botfist; // 23739
	glm::vec3 vr_botfistdir; // 23742
	int _23745[14];
	float stagger_think; // 23759
	int _23760;
	game::Ent b_originator; // 23761
	float b_topic; // 23762
	int _23763[28];
	float saved1; // 23791
	float saved2; // 23792
	float saved3; // 23793
	float scratch1; // 23794
	float scratch2; // 23795
	float scratch3; // 23796
	float scratch4; // 23797
	float bytecounter; // 23798
	float filecount; // 23799
	int _23800[12];
	float file; // 23812
	int _23813[2];
	float vr_ddt_uid[8]; // 23815
	int _23823[8];
	float vr_slt_n; // 23831
	float vr_slt_bot; // 23832
	int _23833[10];
	float vr_dummy_tried; // 23843, not saved
	float vr_dummy_available; // 23844, not saved
	float vr_dummy_tried2; // 23845, not saved
	float vr_dummy_available2; // 23846, not saved
	float vr_dummy_tried3; // 23847, not saved
	float vr_dummy_available3; // 23848, not saved
	int _23849;
	float vr_probe_ready; // 23850, not saved
	float vr_probe_counted; // 23851, not saved
	int _23852[39];
	float ad_movedist; // 23891
	float ad_gameover; // 23892
	int _23893;
	game::Ent ad_newmis; // 23894
	game::Ent ad_activator; // 23895
	game::Ent ad_damage_attacker; // 23896
	float ad_framecount; // 23897
	float ad_skill; // 23898
	float ad_oskill; // 23899
	float ad_developer; // 23900
	int _23901[77];
	game::Ent ad_sight_entity; // 23978
	float ad_sight_entity_time; // 23979
	int _23980[2];
	game::Ent ad_sightgroup_entity; // 23982
	float ad_sightgroup_entity_time; // 23983
	int _23984[10];
	float ad_modelindex_eyes; // 23994
	float ad_modelindex_player; // 23995
	float ad_intermission_running; // 23996
	float ad_intermission_exittime; // 23997
	game::Str ad_nextmap; // 23998
	int _23999[12];
	float ad_enemy_vis; // 24011
	float ad_enemy_infront; // 24012
	float ad_enemy_range; // 24013
	float ad_enemy_yaw; // 24014
	int _24015[18];
	game::Ent ad_multi_ent; // 24033
	float ad_multi_damage; // 24034
	int _24035[8];
	float ad_configflag; // 24043, not saved
	float ad_temp1flag; // 24044, not saved
	float ad_prethink; // 24045, not saved
	float ad_postthink; // 24046, not saved
	float ad_chaoscount; // 24047, not saved
	float ad_coop_cvar; // 24048, not saved
	float ad_skill_cvar; // 24049, not saved
	float ad_autoaim_cvar; // 24050, not saved
	float ad_mapvar_cvar; // 24051, not saved
	game::Ent ad_client_ent; // 24052
	game::Ent ad_camera_ent; // 24053
	game::Ent ad_coop_ent; // 24054
	float ad_coop_artifacts; // 24055
	float ad_coop_ammoboxes; // 24056
	float ad_coop_weapons; // 24057
	float ad_coop_health; // 24058
	float ad_coop_powerups; // 24059
	float ad_trig_cdtrack; // 24060
	game::Str ad_trig_skybox; // 24061
	float ad_engine; // 24062
	float ad_ext_active; // 24063
	float ad_ext_dpfog; // 24064
	float ad_ext_dppart; // 24065
	float ad_ext_ftepart; // 24066
	float ad_ext_dpsurf; // 24067
	float ad_ext_dprain; // 24068
	float ad_ext_dpsnow; // 24069
	float ad_ext_dprot; // 24070
	float ad_ext_fteskin; // 24071
	float ad_ext_frikfile; // 24072
	float ad_ext_ftestrings; // 24073
	float ad_ext_sprintf; // 24074
	float ad_pixelmode; // 24075
	float ad_weathersys; // 24076
	float ad_playerprojsize; // 24077
	game::Ent ad_gibitem; // 24078
	float ad_gibstone; // 24079
	float ad_gibpoison; // 24080
	float ad_gibblood; // 24081
	float ad_healthcache; // 24082
	float ad_liquid_alpha; // 24083
	float ad_map_gravity; // 24084
	float ad_map_notargetblock; // 24085
	float ad_mapstyle_start; // 24086
	float ad_map_jumpheight; // 24087
	float ad_map_bodyflrcheck; // 24088
	float ad_map_bodyfadeaway; // 24089
	float ad_map_fallspeedlow; // 24090
	float ad_map_fallspeedhigh; // 24091
	float ad_map_fallspeeddebug; // 24092
	float ad_map_falldmg; // 24093
	float ad_map_falldmgwater; // 24094
	float ad_map_passivestate; // 24095
	float ad_map_notrackondeath; // 24096
	float ad_map_hazarddmg_x; // 24097, no definition
	float ad_map_hazarddmg_y; // 24098, no definition
	float ad_map_hazarddmg_z; // 24099, no definition
	glm::vec3 ad_map_plasmagundmg; // 24100
	glm::vec3 ad_map_bleedingdmg; // 24103
	game::Ent ad_debugent1; // 24106
	game::Ent ad_debugent2; // 24107
	game::Ent ad_debugent3; // 24108
	float ad_mod_version; // 24109
	float ad_mod_patch; // 24110
	float ad_mod_beta; // 24111
	int _24112[56];
	float ad_fog_active; // 24168
	game::Ent ad_fog_control; // 24169
	int _24170[18];
	float ad_skyfog_active; // 24188
	game::Ent ad_skyfog_control; // 24189
	int _24190[6];
	float ad_cinematic_running; // 24196
	float ad_cam_startup; // 24197
	int _24198;
	float ad_cam_hudsize; // 24199
	float ad_cam_crosshair; // 24200
	game::Ent ad_cam_control; // 24201
	float ad_cam_active; // 24202
	float ad_cam_exit; // 24203
	float ad_cam_fakeplay; // 24204
	game::Ent ad_cam_player; // 24205
	game::Ent ad_cam_focus; // 24206
	game::Ent ad_cam_track; // 24207
	game::Ent ad_cam_client; // 24208
	glm::vec3 ad_cam_colour; // 24209
	float ad_cam_locked; // 24212
	float ad_cam_bezier; // 24213
	glm::vec3 ad_cam_angle; // 24214
	float ad_cam_fixangle; // 24217
	float ad_cam_sequence; // 24218
	float ad_cam_movement; // 24219
	int _24220[6];
	glm::vec3 ad_cam_newangle; // 24226
	glm::vec3 ad_cam_lastangle; // 24229
	float ad_cam_lastanglevalid; // 24232
	int _24233[2];
	float ad_secloc_running; // 24235
	game::Ent ad_secloc_cam; // 24236
	int _24237[452];
	float ad_part_debug; // 24689
	int _24690[38];
	int ad_MON_ONFLR; // 24728
	int _24729[23];
	glm::vec3 ad_ELEV_VIEW_OFS; // 24752, no definition
	int _24755[54];
	float ad_MONAI_MELEEGUG; // 24809, no definition
	int _24810[289];
	float ad_CG_ZOMBIE; // 25099, no definition
	int _25100[42];
	float ad_CT_MONARMYROCKET; // 25142, no definition
	float ad_CT_MONARMYGRENADE; // 25143, no definition
	float ad_CT_MONARMYPLASMA; // 25144, no definition
	float ad_CT_MONDEFENDER; // 25145, no definition
	float ad_CT_MONELIMATOR; // 25146, no definition
	int _25147[47];
	float ad_CT_MONPYRO; // 25194, no definition
	float ad_CT_MONFUMIGATOR; // 25195, no definition
	float ad_CT_MONCENTURION; // 25196, no definition
	int _25197[201];
	float ad_gettaginfo_parent; // 25398
	game::Str ad_gettaginfo_name; // 25399
	glm::vec3 ad_gettaginfo_offset; // 25400
	glm::vec3 ad_gettaginfo_forward; // 25403
	glm::vec3 ad_gettaginfo_right; // 25406
	glm::vec3 ad_gettaginfo_up; // 25409
	game::Str ad_worldstatus; // 25412
	float ad_trace_dpstartcontents; // 25413
	float ad_trace_dphitcontents; // 25414
	float ad_trace_dphitq3surfaceflags; // 25415
	game::Str ad_trace_dphittexturename; // 25416
	int _25417[7];
	float ad_mathlib_accuracy; // 25424
	int _25425[130];
	float ad_magicseed_x; // 25555, no definition
	float ad_magicseed_y; // 25556, no definition
	float ad_magicseed_z; // 25557, no definition
	float ad_randomorg; // 25558
	float ad_randomseed[6]; // 25559
	float ad_randomflags; // 25565
	float ad_randomprev[16]; // 25566
	float ad_randomammo; // 25582
	float ad_randomcache; // 25583
	float ad_savegamechaos; // 25584
	float ad_savegameseed; // 25585
	int _25586[429];
	int ad_shad_str[10]; // 26015, saved as ev_string
	int _26025[7];
	float ad_part_message; // 26032
	game::Ent ad_part_control; // 26033
	game::Ent ad_part_start; // 26034
	game::Ent ad_part_end; // 26035
	game::Ent ad_part_free; // 26036
	float ad_part_total; // 26037
	float ad_part_max; // 26038
	float ad_part_multiplier; // 26039
	game::Ent ad_part; // 26040
	int _26041[618];
	game::Ent ad_lastspawn; // 26659
	int _26660[10];
	game::Ent ad_bodyque_head; // 26670
	int _26671[11];
	float ad_bitflags[24]; // 26682
	float ad_mapvar[6]; // 26706
	int _26712[135];
	game::Ent ad_ammocontrol; // 26847
	float ad_shellqty[10]; // 26848
	float ad_nailqty[10]; // 26858
	float ad_rockqty[10]; // 26868
	float ad_cellqty[10]; // 26878
	float ad_as_wpnqty; // 26888
	float ad_as_ammoqty; // 26889
	float ad_as_monqty; // 26890
	float ad_as_monlist; // 26891
	float ad_as_armgrnqty; // 26892
	float ad_as_armyelqty; // 26893
	float ad_as_armredqty; // 26894
	float ad_as_armhpqty; // 26895
	float ad_as_hp15qty; // 26896
	float ad_as_hp25qty; // 26897
	float ad_as_hp100qty; // 26898
	float ad_as_hpqty; // 26899
	float ad_as_backgrnqty; // 26900
	float ad_as_backyelqty; // 26901
	float ad_as_backredqty; // 26902
	float ad_as_hpsec; // 26903
	float ad_as_backarmqty; // 26904
	float ad_as_backarmsec; // 26905
	float ad_as_hpfinal; // 26906
	float ad_as_nightonly; // 26907
	float ad_as_cooponly; // 26908
	float ad_as_backammo; // 26909
	float ad_as_monzombie; // 26910
	float ad_as_mondelay; // 26911
	float ad_as_monnocount; // 26912
	float ad_as_artsuit; // 26913
	float ad_as_artpent; // 26914
	float ad_as_artinv; // 26915
	float ad_as_artquad; // 26916
	float ad_as_finalammo; // 26917
	float ad_as_zombiehp; // 26918
	float ad_as_finalmonhp; // 26919
	int _26920[289];
	int ad_light_style_str[64]; // 27209, saved as ev_string
	int _27273[124];
	float vr_twall_monhits; // 27397
	int _27398[4];
	float vr_twall_sparks; // 27402
	int _27403[319];
	glm::vec3 ad_pend_X[26]; // 27722
	glm::vec3 ad_pend_Y[26]; // 27800
	glm::vec3 ad_pend_short[26]; // 27878
	int _27956[7020];
	game::Ent ad_le1; // 34976
	game::Ent ad_le2; // 34977
	float ad_lightning_end; // 34978
	int _34979[832];
	float vr_ad_melee; // 35811
	int _35812[17];
	float vr_ad_skysent; // 35829, not saved
	int _35830;
	game::Ent vr_ad_spot; // 35831
	float vr_ad_firstframe; // 35832, not saved
	int _35833[10];
	float vr_ad_resetinv; // 35843
	int _35844[2];
	float AD_KEY_BITS_[7]; // 35846, no definition
	float AD_KEY_WIDS_[7]; // 35853, no definition
	int _35860[7];
	int AD_UPGRADES_[3][7]; // 35867
	int _35888[2];
	float ad_vrmodels_made; // 35890, not saved
	int _35891[8];
	float vr_ad_wspin_test; // 35899
	int _35900[5];
	float ad_plasma_shots; // 35905
	int _35906[32];
	float vr_ad_soonest; // 35938
	int _35939[18];
	game::Ent vr_ad_test_a; // 35957
	game::Ent vr_ad_test_b; // 35958
	float vr_ad_test_health; // 35959
	int _35960[16];
	float vr_ad_test_clip; // 35976
	float vr_ad_test_z; // 35977
	int _35978;
	float vr_adb_pass; // 35979
	float vr_adb_fail; // 35980
	int _35981[7];
	float vr_ad_deathprecached; // 35988, not saved
	int _35989[2];
	game::Ent vr_ad_kd_ent; // 35991
	float vr_ad_kd_frame; // 35992
	float vr_ad_kd_next; // 35993
	game::Fn vr_ad_kd_think; // 35994, saved
	game::Ent vr_ad_inflictor; // 35995
	float vr_ad_kd_down; // 35996
	float vr_ad_kd_model; // 35997
	float vr_ad_hl_score; // 35998
	game::Str vr_ad_hl_what; // 35999
	int _36000[13];
	float vr_adgun_hits; // 36013
	int _36014[6];
	float vr_fueltank_bursts; // 36020
	float vr_fueltank_burst_hit; // 36021
	int _36022[3];
	float vr_fueltank_next; // 36025
	float vr_fueltank_made; // 36026
	int _36027[2];
	float vr_fueltank_worn_made; // 36029
	int _36030[12];
	float vr_hosecut_count; // 36042
	float vr_hosecut_refused; // 36043
	float vr_hosecut_speed_test; // 36044
	game::Ent vr_hosecut_tank; // 36045
	game::Ent vr_hosecut_gun; // 36046
	int _36047[4];
	float vr_adgun_freddie_drops; // 36051
	int _36052[19];
	float vr_tankfield_made; // 36071
	float vr_tankfield_hits; // 36072
	float vr_tankfield_loops; // 36073
	float vr_tankfield_whoosh; // 36074
	int _36075[5];
	glm::vec3 vr_tankfield_spot; // 36080
	float vr_tankfield_out; // 36083
	float vr_tankfield_fx_fire; // 36084
	float vr_tankfield_fx_smoke; // 36085
	float vr_tankfield_fx_cloud; // 36086
	int _36087[11];
	float vr_tankflame_made; // 36098
	int _36099[10];
	float vr_ag_stream_ends; // 36109
	float vr_ag_stream_ends_gone; // 36110
	float vr_fueltank_worn_alerts; // 36111
	int _36112;
	game::Ent vr_adgun_test_target; // 36113
	float vr_adgun_test_index; // 36114
	float vr_adgun_test_step; // 36115
	float vr_adgun_test_clip; // 36116
	float vr_adgun_test_grip; // 36117
	float vr_adgun_t90_phase; // 36118
	game::Ent vr_adgun_t90_shot; // 36119
	game::Str vr_adgun_t90_model; // 36120
	glm::vec3 vr_adgun_t90_from; // 36121
	glm::vec3 vr_adgun_t90_gsize; // 36124
	float vr_adgun_t90_gmove; // 36127
	float vr_adgun_t90_gsolid; // 36128
	float vr_adgun_t90_gfuse; // 36129
	float vr_adgun_t90_gspeed; // 36130
	float vr_adgun_t90_gfuncs; // 36131
	int _36132[8];
	game::Fn VR_ADGun_TestThink; // 36140
	game::Ent vr_adgun_t73_mon; // 36141
	float vr_adgun_t73_phase; // 36142
	float vr_adgun_t73_gore; // 36143
	float vr_adgun_t73_wound; // 36144
	float vr_adgun_t73_blood; // 36145
	float vr_adgun_t73_health; // 36146
	float vr_adgun_t73_fly; // 36147
	int _36148;
	game::Fn VR_ADGun_FxTestThink; // 36149
	game::Fn VR_ADGun_ShotsTestThink; // 36150
	float vr_adxb_step; // 36151
	float vr_adxb_ok; // 36152
	float vr_adxb_grip; // 36153
	float vr_adxb_clip; // 36154
	int _36155[3];
	game::Fn VR_ADXbow_Think; // 36158
	float vr_adfred_step; // 36159
	float vr_adfred_ok; // 36160
	float vr_adfred_gib; // 36161
	float vr_adfred_drops; // 36162
	int _36163;
	game::Fn VR_ADFred_Think; // 36164
	int _36165[2];
	game::Ent vr_tankfield_testmon; // 36167
	int _36168[7];
	float vr_admelee_dropped; // 36175
	int _36176[3];
	float vr_flail_hits; // 36179
	float vr_flail_rattles; // 36180
	int _36181[2];
	float vr_flail_last; // 36183
	float vr_flail_last_speed; // 36184
	float vr_flailhead_made; // 36185
	float vr_flailhead_next; // 36186
	float vr_flailhead_handed; // 36187
	float vr_flailhead_taken; // 36188
	float vr_flailhead_spared; // 36189
	int _36190[7];
	float vr_admelee_step; // 36197
	float vr_admelee_ok; // 36198
	float vr_admelee_class; // 36199
	float vr_admelee_flags; // 36200
	float vr_admelee_count; // 36201
	float vr_admelee_grip; // 36202
	int _36203[14];
	float vr_lm_active; // 36217
	float vr_lm_batch; // 36218
	float vr_lm_n; // 36219
	float vr_lm_wait; // 36220, not saved
	float vr_lm_frames; // 36221, not saved
	float vr_lm_wid; // 36222
	float vr_lm_flags; // 36223
	float vr_lm_up; // 36224
	int _36225[7];
	float vr_lm_got_wid; // 36232
	game::Str vr_lm_got_model; // 36233
	int _36234[80];
	float vr_deadanim_count; // 36314
	int _36315[8];
	game::Ent dl_m; // 36323
	game::Ent dl_prey; // 36324
	float dl_ask; // 36325
	float dl_scene; // 36326
	float dl_stage; // 36327
	float dl_t0; // 36328
	float dl_ai; // 36329
	float dl_touch; // 36330
	float dl_far; // 36331
	float dl_poked; // 36332
	glm::vec3 dl_settled; // 36333
	int _36336[10];
	game::Ent adpellets_crate; // 36346
	game::Ent adpellets_grunt; // 36347
	float adpellets_metal; // 36348
	float adpellets_wood; // 36349
	float adpellets_blood; // 36350
	int _36351[2];
	game::Ent vr_projtest_g; // 36353
	game::Ent vr_projtest_m; // 36354
	glm::vec3 vr_projtest_mark; // 36355
	float vr_projtest_hits0; // 36358
	int _36359;
	glm::vec3 vr_projtest_from; // 36360
	glm::vec3 vr_projtest_dir; // 36363
	int _36366[4];
	game::Ent vr_adsa_z1; // 36370
	game::Ent vr_adsa_z2; // 36371
	game::Ent vr_adsa_z3; // 36372
	game::Ent vr_adsa_k; // 36373
	int _36374[6];
	float vr_adpb_phase; // 36380
	float vr_adpb_frames; // 36381
	float vr_adpb_draws; // 36382
	float vr_adpb_shots; // 36383
	float vr_adpb_waited; // 36384
	int _36385[2];
	float vr_adwm_tube; // 36387
	float vr_adwm_end; // 36388
	float vr_adwm_reserve; // 36389
	int _36390;
	float vr_adwm_t0; // 36391
	float vr_adwm_first; // 36392
	float vr_adwm_phase; // 36393
	float vr_adwm_clip; // 36394
	float vr_adwm_rest; // 36395
	int _36396[2];
	game::Ent vr_adph_ball; // 36398
	float vr_adph_frames; // 36399
	int _36400[2];
	game::Ent vr_gpt_head; // 36402
	game::Str vr_gpt_class; // 36403
	glm::vec3 vr_gpt_at; // 36404
	float vr_gpt_time; // 36407
	int _36408[2];
	glm::vec3 vr_wtest_from; // 36410
	glm::vec3 vr_wtest_dir; // 36413
	glm::vec3 vr_wtest_at; // 36416
	int _36419[5];
	game::Ent vr_dctest_target; // 36424
	game::Ent vr_dctest_player; // 36425
	float vr_dctest_index; // 36426
	float vr_dctest_pass; // 36427
	float vr_dctest_ticks; // 36428
	float vr_dctest_hit; // 36429
	float vr_dctest_ownhit; // 36430
	game::Str vr_dctest_by; // 36431
	float vr_dctest_godmode; // 36432
	float vr_dctest_grip; // 36433
	float vr_dctest_end; // 36434
	glm::vec3 vr_dctest_home; // 36435
	int _36438[13];
	float vr_propimp_dead; // 36451
	int _36452[7];
	glm::vec3 vr_propimp_wall; // 36459
	glm::vec3 vr_propimp_walldir; // 36462
	int _36465[6];
	float vr_propimp_lt_next; // 36471
	float vr_propimp_lt_step; // 36472
	game::Ent vr_propimp_lt_crate; // 36473
	game::Ent vr_propimp_lt_thing; // 36474
	float vr_propimp_lt_h0; // 36475
	float vr_propimp_lt_mass; // 36476
	float vr_propimp_lt_dmg; // 36477
	int _36478[3];
	float vr_propimp_bl_next; // 36481
	float vr_propimp_bl_step; // 36482
	game::Ent vr_propimp_bl_crate; // 36483
	glm::vec3 vr_propimp_bl_org; // 36484
	game::Ent vr_propimp_bl_pending; // 36487
	int _36488;
	float vr_propimp_ft_on; // 36489
	float vr_propimp_ft_case; // 36490
	float vr_propimp_ft_phase; // 36491
	float vr_propimp_ft_frames; // 36492
	float vr_propimp_ft_h0; // 36493
	float vr_propimp_ft_bursts; // 36494
	float vr_propimp_ft_tankdmg; // 36495
	float vr_propimp_ft_tankok; // 36496
	game::Ent vr_propimp_ft_mon; // 36497
	game::Ent vr_propimp_ft_gun; // 36498
	game::Ent vr_propimp_ft_prop; // 36499
	game::Ent vr_propimp_ft_at; // 36500
	float vr_propimp_ft_rope; // 36501
	int _36502[4];
	float vr_propimp_fh_on; // 36506
	float vr_propimp_fh_case; // 36507
	float vr_propimp_fh_phase; // 36508
	float vr_propimp_fh_frames; // 36509
	float vr_propimp_fh_h0; // 36510
	float vr_propimp_fh_mass; // 36511
	float vr_propimp_fh_last; // 36512
	float vr_propimp_fh_hits; // 36513
	float vr_propimp_fh_first; // 36514
	float vr_propimp_fh_spared0; // 36515
	float vr_propimp_fh_headdmg; // 36516
	float vr_propimp_fh_headhits; // 36517
	float vr_propimp_fh_chain; // 36518
	float vr_propimp_fh_health; // 36519
	game::Ent vr_propimp_fh_mon; // 36520
	game::Ent vr_propimp_fh_gun; // 36521
	game::Ent vr_propimp_fh_prop; // 36522
	game::Ent vr_propimp_fh_at; // 36523
	int _36524[5];
	float vr_propimp_mt_on; // 36529
	float vr_propimp_mt_case; // 36530
	float vr_propimp_mt_phase; // 36531
	float vr_propimp_mt_frames; // 36532
	float vr_propimp_mt_h0; // 36533
	game::Ent vr_propimp_mt_mon; // 36534
	game::Ent vr_propimp_mt_mag; // 36535
	game::Ent vr_propimp_mt_at; // 36536
	int _36537[2];
	float vr_gt_on; // 36539
	float vr_gt_row; // 36540
	float vr_gt_hurt; // 36541
	float vr_gt_phase; // 36542
	float vr_gt_frames; // 36543
	game::Ent vr_gt_mon; // 36544
	game::Ent vr_gt_prop; // 36545
	glm::vec3 vr_gt_at; // 36546
	float vr_gt_kind; // 36549
	game::Str vr_gt_name; // 36550
	float vr_gt_dmg; // 36551
	float vr_gt_quad; // 36552
	float vr_gt_pk; // 36553
	float vr_gt_speed; // 36554
	float vr_gt_hands; // 36555
	float vr_gt_gibbed_throw; // 36556
	float vr_gt_rows_throw; // 36557
	float vr_gt_gibbed_light; // 36558
	float vr_gt_rows_light; // 36559
	float vr_gt_gibbed_quad; // 36560
	float vr_gt_rows_quad; // 36561
	float vr_gt_gibbed_top; // 36562
	float vr_gt_rows_top; // 36563
	int _36564[8];
	float vr_gt_mean; // 36572
	float vr_gt_was; // 36573
	int _36574;
	float vr_propimp_hp_on; // 36575
	float vr_propimp_hp_case; // 36576
	float vr_propimp_hp_phase; // 36577
	float vr_propimp_hp_frames; // 36578
	float vr_propimp_hp_h0; // 36579
	float vr_propimp_hp_hits; // 36580
	game::Ent vr_propimp_hp_crate; // 36581
	glm::vec3 vr_propimp_hp_fwd; // 36582
	glm::vec3 vr_propimp_hp_from; // 36585
	glm::vec3 vr_propimp_hp_to; // 36588
	int _36591[19];
	float vr_am_kind; // 36610
	game::Str vr_am_name; // 36611
	game::Str vr_am_spawnname; // 36612
	game::Str vr_am_classname; // 36613
	game::Str vr_am_model; // 36614
	game::Fn vr_am_spawn; // 36615, saved
	glm::vec3 vr_am_hand; // 36616
	glm::vec3 vr_am_gun_rear; // 36619
	glm::vec3 vr_am_gun_muzzle; // 36622
	glm::vec3 vr_am_gun_roll; // 36625
	float vr_am_f_stand; // 36628
	float vr_am_n_stand; // 36629
	float vr_am_f_run; // 36630
	float vr_am_rund[8]; // 36631
	float vr_am_f_atk; // 36639
	float vr_am_atk_stand; // 36640
	float vr_am_f_shove; // 36641
	float vr_am_f_reload; // 36642
	float vr_am_n_reload; // 36643
	float vr_am_f_take; // 36644
	float vr_am_n_take; // 36645
	game::Str vr_am_pain1; // 36646
	game::Str vr_am_pain2; // 36647
	float vr_am_loot_aid; // 36648
	float vr_am_loot_n; // 36649
	float vr_am_classes; // 36650
	float vr_am_takes_ranged; // 36651
	glm::vec3 vr_am_fit_scale; // 36652
	glm::vec3 vr_am_fit_shift; // 36655
	glm::vec3 vr_am_back_lo; // 36658
	glm::vec3 vr_am_back_hi; // 36661
	float vr_am_anchor; // 36664
	glm::vec3 vr_am_anchor_at; // 36665
	glm::vec3 vr_am_sh_r; // 36668
	glm::vec3 vr_am_sh_l; // 36671
	float vr_am_arm; // 36674
	glm::vec3 vr_am_eye; // 36675
	glm::vec3 vr_am_grip_r; // 36678
	glm::vec3 vr_am_grip_l; // 36681
	glm::vec3 vr_am_gun_fw; // 36684
	float vr_am_range; // 36687
	float vr_am_range_threat; // 36688
	game::Fn vr_am_spell; // 36689, saved
	float vr_am_filled; // 36690, not saved
	int _36691[40];
	float vr_ag_pool_total; // 36731
	float vr_ag_pool_pick; // 36732
	float vr_ag_shots_fired; // 36733
	float vr_ag_player_dmg; // 36734
	int _36735[11];
	float vr_ag_rmin; // 36746
	float vr_ag_rpref; // 36747
	float vr_ag_rmax; // 36748
	float vr_ag_rthreat; // 36749
	int _36750[5];
	float vr_ag_range_backs; // 36755
	float vr_ag_range_paths; // 36756
	int _36757[5];
	float vr_ag_msp_holds; // 36762
	float vr_ag_msp_closes; // 36763
	float vr_ag_msp_len; // 36764
	float vr_ag_msp_arm; // 36765
	float vr_ag_msp_raw; // 36766
	int _36767[3];
	float vr_ag_blow_arm; // 36770
	float vr_ag_blow_len; // 36771
	int _36772[4];
	float vr_ag_close_steps; // 36776
	float vr_ag_close_holds; // 36777
	float vr_ag_close_shoves; // 36778
	int _36779[7];
	float vr_ag_dec_wid; // 36786
	float vr_ag_dec_flags; // 36787
	float vr_ag_dec_up; // 36788
	int _36789[7];
	float vr_agp_lod_dt; // 36796, not saved
	int _36797[35];
	float vr_ag_aim_mult; // 36832
	float vr_ag_last_aimdev; // 36833
	float vr_ag_last_kick; // 36834
	int _36835[12];
	float vr_ag_xtraces; // 36847
	float vr_ag_xheld; // 36848
	float vr_ag_xshots[14]; // 36849
	int _36863[8];
	float vr_ag_drawn_shots; // 36871
	float vr_ag_drawn_deg; // 36872
	float vr_ag_all_shots; // 36873
	float vr_ag_shot_on; // 36874
	glm::vec3 vr_ag_shot_straight; // 36875
	float vr_ag_miss_n; // 36878
	float vr_ag_miss_d; // 36879
	float vr_ag_miss_raw; // 36880
	float vr_ag_miss_lat; // 36881
	float vr_ag_miss_up; // 36882
	int _36883;
	glm::vec3 vr_ag_dm_dir; // 36884
	float vr_ag_dm_turn; // 36887
	int _36888[2];
	float vr_ag_ff_held; // 36890
	float vr_ag_ff_hits; // 36891
	float vr_ag_ff_dmg; // 36892
	int _36893[7];
	float vr_ag_self_kills; // 36900
	float vr_ag_self_dmg; // 36901
	float vr_ag_held_fire; // 36902
	glm::vec3 vr_ag_blast_at; // 36903
	int _36906;
	game::Ent vr_ag_arc_hit; // 36907
	int _36908[70];
	float vr_am_gun_rolls; // 36978
	float vr_am_gun_casts; // 36979
	int _36980[7];
	float vr_ag_arm_rolled; // 36987
	float vr_ag_arm_roll; // 36988
	float vr_ag_flare_draws; // 36989
	int _36990[7];
	float vr_ogre_ff_held; // 36997
	float vr_ogre_ff_shots; // 36998
	int _36999[85];
	float vr_agp_gunpose; // 37084
	float vr_agp_wr; // 37085
	glm::vec3 vr_agp_v; // 37086
	glm::vec3 vr_agp_fw; // 37089
	glm::vec3 vr_agp_up; // 37092
	float vr_agp_wo; // 37095
	float vr_agp_flags; // 37096
	float vr_agp_wl; // 37097
	glm::vec3 vr_agp_vl; // 37098
	float vr_agp_polel; // 37101
	glm::vec3 vr_agp_f; // 37102
	glm::vec3 vr_agp_r; // 37105
	float vr_agp_events; // 37108
	float vr_agp_quiet; // 37109
	glm::vec3 vr_agk_rp; // 37110
	glm::vec3 vr_agk_rr; // 37113
	glm::vec3 vr_agk_lp; // 37116
	glm::vec3 vr_agk_lr; // 37119
	glm::vec3 vr_agk_er; // 37122
	glm::vec3 vr_agk_el; // 37125
	glm::vec3 vr_agk_t; // 37128
	float vr_agk_on; // 37131
	glm::vec3 vr_agk_gp; // 37132
	glm::vec3 vr_agk_gr; // 37135
	float vr_agk_mode; // 37138
	float vr_agk_gun; // 37139
	glm::vec3 vr_agk_thr_rp; // 37140
	float vr_agk_stretch; // 37143
	int _37144[2];
	float vr_agk_tugs; // 37146
	int _37147[9];
	float vr_agh_set; // 37156
	int _37157[3];
	float vr_agp_tw; // 37160
	float vr_agp_ts; // 37161
	float vr_agp_th; // 37162
	float vr_agp_tr; // 37163
	int _37164[7];
	float vr_am_casts; // 37171
	glm::vec3 vr_am_cast_org; // 37172
	glm::vec3 vr_am_cast_grip; // 37175
	glm::vec3 vr_am_cast_tip; // 37178
	float vr_am_cast_by; // 37181
	float vr_am_cast_shots; // 37182
	int _37183[8];
	float vr_agp_stabs; // 37191
	float vr_agp_stab_dmg; // 37192
	game::Ent vr_agp_stab_on; // 37193
	int _37194[3];
	glm::vec3 vr_agp_kw; // 37197
	glm::vec3 vr_agp_kwfw; // 37200
	glm::vec3 vr_agp_kc; // 37203
	glm::vec3 vr_agp_ke; // 37206
	glm::vec3 vr_agp_kefw; // 37209
	int _37212[8];
	glm::vec3 vr_agp_sawat; // 37220
	glm::vec3 vr_agp_sawfw; // 37223
	int _37226[9];
	glm::vec3 vr_agp_fwl; // 37235
	glm::vec3 vr_agp_upl; // 37238
	int _37241[6];
	glm::vec3 vr_agp_sfw; // 37247
	glm::vec3 vr_agp_sup; // 37250
	int _37253[10];
	glm::vec3 vr_agp_gunat; // 37263
	int _37266[2];
	float vr_agp_onehand; // 37268
	int _37269[4];
	float vr_agp_ww; // 37273
	float vr_agp_wf; // 37274
	glm::vec3 vr_agp_tq; // 37275
	glm::vec3 vr_agp_drawr; // 37278
	glm::vec3 vr_agp_drawl; // 37281
	glm::vec3 vr_agp_waist; // 37284
	glm::vec3 vr_agp_elr; // 37287
	glm::vec3 vr_agp_ell; // 37290
	glm::vec3 vr_agp_shpole; // 37293
	glm::vec3 vr_agp_shturn; // 37296
	float vr_agp_shstretch; // 37299
	int _37300[5];
	glm::vec3 vr_agp_trq; // 37305
	glm::vec3 vr_agp_trc; // 37308
	glm::vec3 vr_agp_trs; // 37311
	int _37314[2];
	float vr_agk_ba; // 37316
	float vr_agk_bb; // 37317
	float vr_agk_bf; // 37318
	float vr_agk_hpose; // 37319
	float vr_agk_hphase; // 37320
	float vr_agk_hplay; // 37321
	float vr_agk_test_hold; // 37322
	float vr_agk_test_phase; // 37323
	int _37324[3];
	game::Ent vr_agk_tgt; // 37327
	int _37328[2];
	float vr_agk_rep; // 37330
	game::Ent vr_agk_repent; // 37331
	int _37332[21];
	float vr_agk_live_cheats; // 37353
	game::Ent vr_agk_ltgt; // 37354
	int _37355[9];
	float vr_agp_thrust_out; // 37364
	int _37365[39];
	game::Str vr_ag_tug_why; // 37404
	int _37405[3];
	float vr_ag_feedbacks; // 37408
	game::Str vr_ag_feedback; // 37409
	glm::vec3 vr_ag_wa; // 37410
	glm::vec3 vr_ag_wb; // 37413
	game::Str vr_ag_reach_why; // 37416
	int _37417[3];
	float vr_ag_tug_test_force; // 37420
	float vr_ag_tug_fjoint; // 37421
	float vr_ag_tug_fstretch; // 37422
	float vr_ag_tug_ease; // 37423
	int _37424[15];
	int vr_ag_fall_ring[4]; // 37439
	int _37443[8];
	int vr_ag_fall_ring_t[4]; // 37451
	int _37455[12];
	float vr_ag_tug_force; // 37467
	float vr_ag_parried_n; // 37468
	int _37469[10];
	float vr_ag_tl_brk; // 37479
	float vr_ag_tl_need; // 37480
	float vr_ag_tl_least; // 37481
	float vr_ag_tl_hold; // 37482
	float vr_ag_tl_snap; // 37483
	int _37484[10];
	float vr_ag_tries; // 37494
	int _37495;
	game::Ent vr_ag_last_try_by; // 37496
	float vr_ag_seg_s; // 37497
	float vr_ag_seg_t; // 37498
	int _37499;
	glm::vec3 vr_ag_df_fw; // 37500
	glm::vec3 vr_ag_df_up; // 37503
	float vr_ag_wr; // 37506
	int _37507[32];
	glm::vec3 vr_ag_hold_at; // 37539
	int _37542[15];
	float vr_ags_s; // 37557
	glm::vec3 vr_ags_ha; // 37558
	glm::vec3 vr_ags_hb; // 37561
	game::Ent vr_ags_mp; // 37564
	float vr_ags_mpart; // 37565
	float vr_ags_mf; // 37566
	float vr_ags_ms; // 37567
	float vr_ags_rolls; // 37568
	float vr_ags_disarms; // 37569
	float vr_ags_hits_w; // 37570
	float vr_ags_hits_h; // 37571
	float vr_ags_absorbed; // 37572
	float vr_ags_last_acc; // 37573
	float vr_ags_exact; // 37574
	float vr_ags_last_chance; // 37575
	float vr_ags_proj_won; // 37576
	glm::vec3 vr_ags_proj_dir; // 37577
	game::Ent vr_ags_proj_by; // 37580
	float vr_ags_proj_dmg; // 37581
	int _37582[6];
	float vr_disarm_chance; // 37588
	float vr_disarm_r; // 37589
	float vr_disarm_acc; // 37590
	glm::vec3 vr_disarm_dir; // 37591
	int _37594[3];
	float vr_ags_hs; // 37597
	int _37598[5];
	game::Ent vr_ags_bp; // 37603
	float vr_ags_bs; // 37604
	int _37605[8];
	float vr_clash_rsparks; // 37613
	float vr_clash_rmat; // 37614
	float vr_clash_rkind; // 37615
	float vr_clash_rslot; // 37616
	float vr_clash_rvol; // 37617
	float vr_clash_rtink; // 37618
	float vr_clash_n; // 37619
	float vr_clash_nsparks; // 37620
	float vr_clash_ntinks; // 37621
	float vr_clash_slow; // 37622
	glm::vec3 vr_clash_x; // 37623
	float vr_clash_spd; // 37626
	float vr_clash_sparked; // 37627
	float vr_clash_vol; // 37628
	game::Str vr_clash_snd; // 37629
	int _37630[13];
	float vr_agpar_n; // 37643
	float vr_agpar_quiet; // 37644
	float vr_agpar_dis; // 37645
	glm::vec3 vr_agpar_x; // 37646
	game::Str vr_agpar_why; // 37649
	int _37650[9];
	glm::vec3 vr_ag_sw_a0; // 37659
	glm::vec3 vr_ag_sw_a1; // 37662
	glm::vec3 vr_ag_sw_b0; // 37665
	glm::vec3 vr_ag_sw_b1; // 37668
	float vr_ag_strike_part; // 37671
	float vr_ag_strike_near; // 37672
	glm::vec3 vr_ag_strike_x; // 37673
	float vr_ag_strike_dis; // 37676
	float vr_ag_strike_where; // 37677
	game::Str vr_ag_strike_why; // 37678
	float vr_agbc_n; // 37679
	float vr_agbc_sparks; // 37680
	float vr_agbc_kicks; // 37681
	game::Str vr_agbc_why; // 37682
	game::Ent vr_ag_strike_g; // 37683
	game::Ent vr_ag_strike_p; // 37684
	int _37685;
	glm::vec3 vr_ag_bx_lo; // 37686
	glm::vec3 vr_ag_bx_hi; // 37689
	float vr_ag_bx_n; // 37692
	float vr_ag_bx_skip; // 37693
	float vr_ag_bx_bad; // 37694
	int _37695[10];
	float vr_agg_raised_n; // 37705
	float vr_agg_rolls; // 37706
	float vr_agg_won; // 37707
	float vr_agg_last_delay; // 37708
	float vr_agg_last_guard; // 37709
	float vr_agg_last_recover; // 37710
	float vr_agg_force_ok; // 37711
	int _37712[5];
	float vr_agg_reach; // 37717, not saved
	float vr_agg_reach_at; // 37718, not saved
	int _37719[4];
	float vr_aglod_skips; // 37723
	float vr_ag_rf_fired; // 37724
	float vr_ag_rf_blocked; // 37725
	float vr_ag_rf_asked; // 37726
	float vr_ag_rf_ang; // 37727
	float vr_ag_rf_ang_at; // 37728
	float vr_ag_rf_shot_ang; // 37729
	int _37730[8];
	float vr_drp_due; // 37738
	float vr_drp_lead; // 37739
	float vr_drp_late; // 37740
	float vr_drp_share; // 37741
	float vr_drp_hand; // 37742
	float vr_drp_score; // 37743
	float vr_drp_gap; // 37744
	float vr_drp_off; // 37745
	float vr_drp_tau; // 37746
	glm::vec3 vr_drp_at; // 37747
	glm::vec3 vr_drp_pa; // 37750
	glm::vec3 vr_drp_pb; // 37753
	glm::vec3 vr_drp_ea; // 37756
	glm::vec3 vr_drp_eb; // 37759
	glm::vec3 vr_drp_sweep; // 37762
	float vr_drp_evals; // 37765
	float vr_drp_parries; // 37766
	float vr_drp_early; // 37767
	float vr_drp_held_n; // 37768
	float vr_drp_held_done; // 37769
	float vr_drp_fx_n; // 37770
	glm::vec3 vr_drp_fx_at; // 37771
	glm::vec3 vr_drp_na; // 37774
	glm::vec3 vr_drp_nb; // 37777
	glm::vec3 vr_drp_sq; // 37780
	glm::vec3 vr_drp_lims; // 37783
	float vr_drp_limz; // 37786
	float vr_drp_amark; // 37787
	float vr_drp_cmark; // 37788
	glm::vec3 vr_drp_ne; // 37789
	glm::vec3 vr_drp_np; // 37792
	glm::vec3 vr_drp_s0a; // 37795
	glm::vec3 vr_drp_s0b; // 37798
	glm::vec3 vr_drp_s1a; // 37801
	glm::vec3 vr_drp_s1b; // 37804
	float vr_drp_dbg_n; // 37807
	float vr_drp_dbg_final; // 37808
	float vr_drp_back; // 37809
	int _37810[2];
	glm::vec3 vr_drp_la; // 37812
	glm::vec3 vr_drp_lb; // 37815
	int _37818[3];
	float vr_drp_m_off; // 37821
	float vr_drp_m_angle; // 37822
	float vr_drp_m_contact; // 37823
	int _37824;
	glm::vec3 vr_drp_ka0; // 37825
	glm::vec3 vr_drp_kb0; // 37828
	glm::vec3 vr_drp_ka1; // 37831
	glm::vec3 vr_drp_kb1; // 37834
	float vr_drp_pvp_n; // 37837
	int _37838[11];
	float vr_drp_line_n; // 37849
	float vr_drp_line_worst; // 37850
	int _37851[18];
	float vr_pd_jolted; // 37869
	float vr_pd_warns; // 37870
	float vr_pd_hits; // 37871
	float vr_pd_rolls; // 37872
	float vr_pd_disarms; // 37873
	float vr_pd_last_hand; // 37874
	float vr_pd_hand; // 37875
	float vr_pd_part; // 37876
	float vr_pd_s; // 37877
	float vr_pd_gap; // 37878
	int _37879[8];
	float vr_pd_sounds; // 37887
	int _37888[11];
	float vr_pd_blows; // 37899
	int _37900[5];
	float vr_pdg_takes; // 37905
	float vr_pdg_slips; // 37906
	int _37907[5];
	float vr_pdt_on; // 37912
	float vr_pdt_s; // 37913
	float vr_pdt_t0; // 37914
	float vr_pdt_wait; // 37915
	float vr_pdt_n; // 37916
	float vr_pdt_dis0; // 37917
	float vr_pdt_hits0; // 37918
	float vr_pdt_chance; // 37919
	float vr_pdt_pve; // 37920
	float vr_pdt_jolts; // 37921
	float vr_pdt_window; // 37922
	float vr_pdt_warn0; // 37923
	game::Ent vr_pdt_shooter; // 37924
	game::Ent vr_pdt_drop; // 37925
	game::Ent vr_pdt_laser; // 37926
	int _37927[5];
	glm::vec3 vr_pdt_from; // 37932
	glm::vec3 vr_pdt_dir; // 37935
	int _37938[4];
	float vr_pdt_case; // 37942
	float vr_pdt_h0; // 37943
	float vr_pdt_hd0; // 37944
	float vr_pdt_pr0; // 37945
	float vr_pdt_rolls0; // 37946
	float vr_pdt_strikes0; // 37947
	float vr_pdt_hurt; // 37948
	float vr_pdt_volblow; // 37949
	game::Ent vr_pdt_g; // 37950
	int _37951[2];
	float vr_pdt_k; // 37953
	float vr_pdt_d0; // 37954
	float vr_pdt_w0; // 37955
	float vr_pdt_j0; // 37956
	int _37957;
	game::Str vr_pdt_name; // 37958
	int _37959[3];
	float vr_dmt_on; // 37962
	float vr_dmt_s; // 37963
	float vr_dmt_n; // 37964
	float vr_dmt_wait; // 37965
	float vr_dmt_chance; // 37966
	float vr_dmt_pve; // 37967
	float vr_dmt_pvp; // 37968
	float vr_dmt_dm; // 37969
	float vr_dmt_wid; // 37970
	float vr_dmt_solid; // 37971
	float vr_dmt_dis0; // 37972
	float vr_dmt_snd0; // 37973
	float vr_dmt_hits0; // 37974
	game::Ent vr_dmt_bot; // 37975
	game::Ent vr_dmt_human; // 37976
	game::Ent vr_dmt_item; // 37977
	game::Ent vr_dmt_drop; // 37978
	game::Ent vr_dmt_foe; // 37979
	glm::vec3 vr_dmt_spot; // 37980
	float vr_dmt_held; // 37983
	int _37984[2];
	float vr_dmt_dual; // 37986
	float vr_dmt_dual_set; // 37987
	int _37988[5];
	float vr_dmt_blows0; // 37993
	float vr_dmt_parry0; // 37994
	float vr_dmt_read0; // 37995
	float vr_dmt_swung; // 37996
	float vr_dmt_ph; // 37997
	int _37998[7];
	float vr_dmt_takes0; // 38005
	float vr_dmt_began; // 38006
	game::Ent vr_dmt_gun; // 38007
	int _38008[2];
	int vr_dmt_gibs[8]; // 38010, saved as ev_entity
	int vr_dmt_wpns[5]; // 38018, saved as ev_entity
	float vr_dmt_gmax; // 38023
	float vr_dmt_wmax; // 38024
	float vr_dmt_wgone; // 38025
	game::Ent vr_dmt_start; // 38026
	float vr_dmt_hp; // 38027
	int _38028[4];
	float vr_dmt_case; // 38032
	float vr_dmt_pchance; // 38033
	float vr_dmt_parries0; // 38034
	float vr_dmt_t0; // 38035
	game::Ent vr_dmt_bot2; // 38036
	int _38037[3];
	game::Ent vr_dmt_grunt; // 38040
	float vr_dmt_bad; // 38041
	int _38042[3];
	float vr_bt_on; // 38045
	float vr_bt_s; // 38046
	float vr_bt_n; // 38047
	float vr_bt_case; // 38048
	float vr_bt_t0; // 38049
	float vr_bt_af; // 38050
	float vr_bt_shots; // 38051
	float vr_bt_hits; // 38052
	float vr_bt_first; // 38053
	float vr_bt_aim; // 38054
	float vr_bt_react; // 38055
	float vr_bt_wind; // 38056
	float vr_bt_pch; // 38057
	float vr_bt_skill; // 38058
	float vr_bt_rate[6]; // 38059
	float vr_bt_fs[6]; // 38065
	float vr_bt_land[2]; // 38071
	glm::vec3 vr_bt_spot; // 38073
	glm::vec3 vr_bt_base; // 38076
	glm::vec3 vr_bt_right; // 38079
	float vr_bt_side; // 38082
	int _38083[12];
	float vr_bg_on; // 38095
	float vr_bg_n; // 38096
	float vr_bg_ready; // 38097
	float vr_bg_filled; // 38098
	game::Ent vr_bg_victim; // 38099
	int _38100[6];
	float vr_bn_on; // 38106
	float vr_bn_s; // 38107
	float vr_bn_n; // 38108
	float vr_bn_case; // 38109
	float vr_bn_nav; // 38110
	float vr_bn_used; // 38111
	float vr_bn_way; // 38112
	float vr_bn_best; // 38113
	float vr_bn_got[2]; // 38114
	glm::vec3 vr_bn_start; // 38116
	glm::vec3 vr_bn_fwd; // 38119
	glm::vec3 vr_bn_seen; // 38122
	glm::vec3 vr_bn_past; // 38125
	game::Ent vr_bn_item; // 38128
	int _38129[9];
	float vr_meleearc_swing_sent; // 38138
	float vr_meleearc_swing_fast; // 38139
	int _38140[10];
	float vr_agr_npending; // 38150
	float vr_agr_made; // 38151
	float vr_agr_code; // 38152
	float vr_agr_code2; // 38153
	float vr_agr_gunaxe; // 38154
	float vr_agr_tier; // 38155
	float vr_agr_s1; // 38156
	float vr_agr_s2; // 38157
	float vr_agr_s3; // 38158
	int _38159[4];
	float vr_agr_bayonets; // 38163
	int _38164[9];
	float vr_agr_n1; // 38173
	float vr_agr_n2; // 38174
	float vr_agr_n3; // 38175
	int _38176[4];
	float vr_agr_cc; // 38180
	float vr_agr_cu; // 38181
	float vr_agr_cr; // 38182
	int _38183[2];
	float vr_akn_ngun; // 38185
	int _38186[25];
	float vr_wp_rips; // 38211
	game::Str vr_wp_rip_why; // 38212
	game::Str vr_wp_rip_sound; // 38213
	game::Ent vr_wp_rip_pack; // 38214
	int _38215[10];
	float vr_wp_two_hands; // 38225
	float vr_wp_lifts; // 38226
	float vr_wp_lift_pull; // 38227
	int _38228[5];
	float vr_ag_removed_with; // 38233
	int _38234;
	float vr_wp_hit_counted; // 38235
	float vr_wp_deathloots; // 38236
	float vr_hum_made; // 38237
	int _38238[18];
	int VR_WAVE_KINDS_[15][4]; // 38256
	int _38316;
	game::Ent ar_mgr; // 38317
	game::Ent ar_fallen; // 38318
	float ar_wave; // 38319
	float ar_score; // 38320
	float ar_foes_left; // 38321
	float ar_run_at; // 38322
	float ar_run_end; // 38323
	float ar_kills; // 38324
	float ar_wave_kills; // 38325
	float ar_plan_n; // 38326
	float ar_plan_left; // 38327
	float ar_plan_live; // 38328
	float ar_plan_kind[40]; // 38329
	float ar_plan_gun[40]; // 38369
	float ar_plan_tier[40]; // 38409
	float ar_plan_boss[40]; // 38449
	float ar_plan_armour[40]; // 38489
	float ar_plan_amask[40]; // 38529
	float ar_plan_gun2[40]; // 38569
	float ar_plan_infect[40]; // 38609
	float ar_plan_at[40]; // 38649
	float ar_arm_type; // 38689
	float ar_arm_mask; // 38690
	float ar_next_spawn; // 38691
	float ar_wave_at; // 38692
	float ar_alive_peak; // 38693
	float ar_drop_health; // 38694
	float ar_drop_armour; // 38695
	float ar_drop_armour_kind; // 38696
	float ar_drop_shards; // 38697
	float ar_supply_say; // 38698
	float ar_shard_mg3; // 38699
	float ar_count_sounds; // 38700
	float ar_sc_n; // 38701
	float ar_sc_high; // 38702
	float ar_spot_next; // 38703
	float ar_item_next; // 38704
	float ar_used_ground; // 38705
	float ar_used_high; // 38706
	float ar_s1; // 38707
	float ar_s2; // 38708
	float ar_s3; // 38709
	float ar_serverflags0; // 38710
	float ar_stripped; // 38711
	float ar_down; // 38712
	float ar_fell_n; // 38713
	float ar_pool; // 38714
	float ar_burst_left; // 38715
	float ar_gap_from; // 38716
	float ar_last_spawn; // 38717
	float ar_wave_peak; // 38718
	float ar_gap_lo; // 38719
	float ar_gap_hi; // 38720
	float ar_gap_n; // 38721
	float ar_count; // 38722
	float ar_count_at; // 38723
	float ar_rest_at; // 38724
	float ar_count_said; // 38725
	float ar_spawn_gun2; // 38726
	float ar_spawn_infect; // 38727
	float ar_preset_n; // 38728
	float ar_preset_after; // 38729
	float ar_preset_over; // 38730
	float ar_listed_asked; // 38731
	float ar_listed; // 38732
	int _38733[72];
	float ar_gr_lo; // 38805
	float ar_gr_hi; // 38806
	float ar_gr_from; // 38807
	float ar_gr_tier; // 38808
	float ar_gr_share; // 38809
	float ar_gr_peak; // 38810
	game::Str ar_gr_name; // 38811
	int _38812[8];
	float ar_gw[34]; // 38820
	float ar_gw_sum; // 38854
	float ar_gw_wave; // 38855
	float ar_gw_planning; // 38856
	int _38857[8];
	float ar_arm_seq; // 38865
	float ar_arm_off; // 38866
	int _38867[12];
	float ar_plan_dealt[40]; // 38879
	float ar_trickle_n; // 38919
	int _38920[3];
	float ar_pe_kind; // 38923
	float ar_pe_gun; // 38924
	float ar_pe_gun2; // 38925
	float ar_pe_armour; // 38926
	float ar_pe_pieces; // 38927
	float ar_pe_count; // 38928
	float ar_pe_infect; // 38929
	float ar_pe_boss; // 38930
	float ar_pe_delays[64]; // 38931
	float ar_pe_used[64]; // 38995
	float vr_ar_preset_skipped; // 39059
	float vr_ar_preset_foes; // 39060
	int _39061[9];
	float ar_said_n; // 39070
	int _39071[6];
	glm::vec3 AR_RING_DIRS_[8]; // 39077, no definition
	int _39101;
	glm::vec3 AR_ASIDE_DIRS_[5]; // 39102, no definition
	int _39117;
	float ar_place_big; // 39118
	float ar_place_drop; // 39119
	float ar_place_ok; // 39120
	float ar_overlaps; // 39121
	float ar_spawn_scans; // 39122
	int _39123[30];
	float ar_mend_next; // 39153
	int _39154[17];
	float ar_dir; // 39171
	float ar_dir_threat; // 39172
	float ar_dir_last; // 39173
	float ar_dir_gap; // 39174
	float ar_dir_warn_at; // 39175
	float ar_dir_spread; // 39176
	float ar_dir_ambush; // 39177
	float ar_dir_sectors; // 39178
	float ar_dir_hp0; // 39179
	float ar_dir_quick; // 39180
	float ar_dir_quick_pts; // 39181
	float ar_dir_groups; // 39182
	float ar_dir_surged; // 39183
	float ar_dir_group_max; // 39184
	float ar_dir_group_cost; // 39185
	float ar_dir_drop_power; // 39186
	float ar_dir_drop_mega; // 39187
	float ar_dir_drop_ammo; // 39188
	int _39189[11];
	int VR_ARK_PERKS_[8][7]; // 39200
	int _39256[14];
	float ark_offer_bit[8]; // 39270
	float ark_offer_n; // 39278
	float ark_open; // 39279
	float ark_open_serial; // 39280
	float ark_open_at; // 39281
	float ark_seen_at; // 39282
	float ark_hold_at; // 39283
	int _39284[15];
	float ar_nav_n; // 39299
	float ar_nav_hi_n; // 39300
	float ar_nav_state; // 39301
	float ar_nav_low; // 39302
	glm::vec3 ar_sc_at[12]; // 39303
	float ar_sc_scattered; // 39339
	float ar_ds1; // 39340
	float ar_ds2; // 39341
	float ar_ds3; // 39342
	int _39343[10];
	float ar_banner_n; // 39353
	float ar_bn_on; // 39354, not saved
	float ar_bn_wave; // 39355, not saved
	float ar_bn_show; // 39356, not saved
	float ar_bn_total; // 39357, not saved
	float ar_bn_value; // 39358, not saved
	float ar_bn_secs; // 39359, not saved
	float ar_bn_score; // 39360, not saved
	int _39361[17];
	game::Str vr_am_ui_model1; // 39378
	glm::vec3 vr_am_ui_org1; // 39379
	glm::vec3 vr_am_ui_ang1; // 39382
	game::Str vr_am_ui_model2; // 39385
	glm::vec3 vr_am_ui_org2; // 39386
	glm::vec3 vr_am_ui_ang2; // 39389
	int _39392;
	float vr_agt_step; // 39393
	float vr_agt_index; // 39394
	float vr_agt_until; // 39395
	float vr_agt_dmg0; // 39396
	float vr_agt_clip; // 39397
	game::Ent vr_agt_grunt; // 39398
	game::Ent vr_agt_player; // 39399
	int _39400[5];
	float vr_agt_weapon2; // 39405
	int _39406[2];
	float vr_agt_was_undrawn; // 39408
	int _39409[4];
	glm::vec3 vr_agt_start; // 39413
	float vr_agt_start_set; // 39416
	int _39417[11];
	float vr_agt_kills0; // 39428
	float vr_agt_kills_by[3]; // 39429
	float vr_agt_yaw0; // 39432
	int _39433[3];
	int vr_agt_row[4]; // 39436, saved as ev_entity
	float vr_agt_row_made; // 39440
	int _39441;
	float vr_agt_count; // 39442
	float vr_agt_keep_disarm; // 39443
	float vr_agt_keep_parry; // 39444
	int _39445;
	float vr_agt_sweep_n; // 39446
	game::Ent vr_agt_sweep2; // 39447
	int _39448[2];
	float vr_agt_keep_err; // 39450
	float vr_agt_keep_pickup; // 39451
	game::Ent vr_agt_g2; // 39452
	float vr_agt_kick_sum; // 39453
	float vr_agt_kick_sum1; // 39454
	float vr_agt_keep_heft; // 39455
	int _39456[2];
	float vr_agt_ds_n; // 39458
	float vr_agt_ds_bad; // 39459
	game::Ent vr_agt_ds_g; // 39460
	int _39461[4];
	float vr_agt_sheet_set; // 39465
	float vr_agt_sheet_pose; // 39466
	float vr_agt_sheet_view; // 39467
	float vr_agt_sheet_at; // 39468
	game::Ent vr_agt_sheet_tgt; // 39469
	float vr_agt_sheet_w2; // 39470
	float vr_agt_sheet_torso; // 39471
	float vr_agt_sheet_shoulder; // 39472
	float vr_agt_sheet_take; // 39473
	int _39474[22];
	float vr_agrf_mode; // 39496
	int _39497[45];
	float vr_agt_running; // 39542
	float vr_slt_phase; // 39543
	float vr_slt_until; // 39544
	float vr_slt_frames; // 39545, not saved
	float vr_slt_asked; // 39546, not saved
	int _39547[2];
	float vr_wpt_state; // 39549
	float vr_wpt_until; // 39550
	float vr_wpt_frames; // 39551
	float vr_wpt_old_chance; // 39552
	float vr_wpt_old_ref; // 39553
	float vr_wpt_old_debug; // 39554
	game::Ent vr_wpt_a; // 39555
	game::Ent vr_wpt_b; // 39556
	game::Ent vr_wpt_c; // 39557
	game::Ent vr_wpt_d; // 39558
	game::Ent vr_wpt_e; // 39559
	game::Ent vr_wpt_f; // 39560
	game::Ent vr_wpt_g; // 39561
	glm::vec3 vr_wpt_pull; // 39562
	float vr_wpt_gapmax; // 39565
	float vr_wpt_old_pool; // 39566
	float vr_wpt_old_roll; // 39567
	int _39568[2];
	glm::vec3 vr_wpt_b0; // 39570
	float vr_wpt_loose0; // 39573
	float vr_wpt_rips0; // 39574
	glm::vec3 vr_wpt_hand; // 39575
	float vr_wpt_one; // 39578
	float vr_wpt_kind; // 39579
	game::Ent vr_wpt_s; // 39580
	game::Ent vr_wpt_u; // 39581
	game::Ent vr_wpt_sm; // 39582
	int _39583[14];
	float vr_wpt_d0; // 39597
	float vr_wpt_lifts0; // 39598
	float vr_wpt_off; // 39599
	int _39600[10];
	glm::vec3 vr_wpp_start; // 39610
	glm::vec3 vr_wpp_end; // 39613
	int _39616[3];
	float vr_r18_state; // 39619
	float vr_r18_frames; // 39620
	float vr_r18_rips; // 39621
	float vr_r18_n; // 39622
	float vr_r18_old; // 39623
	float vr_r18_late; // 39624
	game::Ent vr_r18_a; // 39625
	game::Ent vr_r18_b; // 39626
	game::Ent vr_r18_c; // 39627
	game::Ent vr_r18_d; // 39628
	game::Ent vr_r18_e; // 39629
	int _39630[15];
	float vr_rst_state; // 39645
	float vr_rst_frames; // 39646
	float vr_rst_still; // 39647
	glm::vec3 vr_rst_last; // 39648
	game::Ent vr_rst_g; // 39651
	glm::vec3 vr_rst_way; // 39652
	glm::vec3 vr_rst_wall; // 39655
	glm::vec3 vr_rst_wn; // 39658
	float vr_rst_s0; // 39661
	float vr_rst_b0; // 39662
	float vr_rst_k0; // 39663
	float vr_rst_first; // 39664
	float vr_rst_old_debug; // 39665
	int _39666[5];
	float vr_rwg_state; // 39671
	float vr_rwg_trial; // 39672
	float vr_rwg_hsum; // 39673
	float vr_rwg_frames; // 39674
	float vr_rwg_up; // 39675
	float vr_rwg_rag; // 39676
	float vr_rwg_wallf; // 39677
	float vr_rwg_prop; // 39678
	float vr_rwg_kd; // 39679
	float vr_rwg_stg; // 39680
	float vr_rwg_floor; // 39681
	float vr_rwg_h; // 39682
	float vr_rwg_half; // 39683
	float vr_rwg_wallmost; // 39684
	float vr_rwg_run; // 39685
	glm::vec3 vr_rwg_spot; // 39686
	float vr_rwg_keep_chance; // 39689
	float vr_rwg_keep_active; // 39690
	float vr_rwg_keep_stagger; // 39691
	float vr_rwg_keep_getup; // 39692
	float vr_rwg_keep_env; // 39693
	float vr_rwg_keep_wiggle; // 39694
	float vr_rwg_sum_n[8]; // 39695
	float vr_rwg_sum_rag[8]; // 39703
	float vr_rwg_sum_wall[8]; // 39711
	float vr_rwg_sum_prop[8]; // 39719
	float vr_rwg_sum_most[8]; // 39727
	float vr_rwg_sum_kd[8]; // 39735
	float vr_rwg_sum_h[8]; // 39743
	game::Ent vr_rwg_g; // 39751
	int _39752[8];
	float vr_cst_state; // 39760
	float vr_cst_case; // 39761
	float vr_cst_last; // 39762
	float vr_cst_frames; // 39763
	float vr_cst_still; // 39764
	glm::vec3 vr_cst_mid; // 39765
	game::Ent vr_cst_g; // 39768
	float vr_cst_joint; // 39769
	float vr_cst_arm; // 39770
	float vr_cst_tries; // 39771
	float vr_cst_cut0; // 39772
	float vr_cst_calls0; // 39773
	float vr_cst_gibs0; // 39774
	float vr_cst_z0; // 39775
	int _39776[19];
	glm::vec3 vr_agg_home; // 39795
	float vr_agg_homeyaw; // 39798
	float vr_agg_closed; // 39799
	float vr_agg_cn; // 39800
	float vr_agg_cup; // 39801
	float vr_agg_cup45; // 39802
	float vr_agg_chead; // 39803
	float vr_agg_cpar; // 39804
	float vr_agg_cshove; // 39805
	float vr_agg_cdis; // 39806
	float vr_agg_tn; // 39807
	float vr_agg_tup45; // 39808
	float vr_agg_thead; // 39809
	float vr_agg_tpar; // 39810
	float vr_agg_tdis; // 39811
	float vr_agg_tup; // 39812
	float vr_agg_i; // 39813
	float vr_agg_last; // 39814
	float vr_agg_at; // 39815
	float vr_agg_pain; // 39816
	float vr_agg_hits; // 39817
	float vr_agg_knocked; // 39818
	glm::vec3 vr_agg_centre; // 39819
	glm::vec3 vr_agg_far; // 39822
	game::Ent vr_agg_tgt; // 39825
	int _39826[8];
	game::Ent vr_agpt_a; // 39834
	game::Ent vr_agpt_b; // 39835
	float vr_agpt_h0a; // 39836
	float vr_agpt_h0b; // 39837
	int _39838[7];
	float vr_agpt_sw_ph; // 39845
	float vr_agpt_sw_keep_s; // 39846
	float vr_agpt_sw_keep_f; // 39847
	float vr_agpt_sw_chest; // 39848
	float vr_agpt_sw_free; // 39849
	float vr_agpt_sw_n; // 39850
	float vr_agpt_sw_lean; // 39851
	glm::vec3 vr_agpt_sw_clo; // 39852
	glm::vec3 vr_agpt_sw_chi; // 39855
	glm::vec3 vr_agpt_sw_flo; // 39858
	glm::vec3 vr_agpt_sw_fhi; // 39861
	float vr_agpt_sw_torso0; // 39864
	float vr_agpt_sw_torso1; // 39865
	float vr_agpt_sw_hand0; // 39866
	float vr_agpt_sw_hand1; // 39867
	float vr_agpt_sw_lean0; // 39868
	float vr_agpt_sw_lean1; // 39869
	int _39870;
	float vr_agpt_d0; // 39871
	float vr_agpt_s0; // 39872
	float vr_agpt_k0; // 39873
	float vr_agpt_dmg0; // 39874
	float vr_agpt_path; // 39875
	float vr_agpt_t0; // 39876
	float vr_agpt_seen; // 39877
	float vr_agpt_m0; // 39878
	float vr_agpt_n0; // 39879
	float vr_agpt_actat; // 39880
	glm::vec3 vr_agpt_porg; // 39881
	float vr_agpt_kmask; // 39884
	glm::vec3 vr_agpt_kl0; // 39885
	glm::vec3 vr_agpt_kl1; // 39888
	glm::vec3 vr_agpt_kl2; // 39891
	glm::vec3 vr_agpt_kl3; // 39894
	glm::vec3 vr_agpt_kl4; // 39897
	float vr_agpt_grip0; // 39900
	float vr_agpt_gripset; // 39901
	float vr_agpt_keep_scale; // 39902
	float vr_agpt_th; // 39903
	int _39904[20];
	float vr_agpt_case; // 39924
	glm::vec3 vr_agpt_at; // 39925
	float vr_agpt_tries; // 39928
	int _39929[2];
	float vr_agpt_thgap; // 39931
	float vr_agpt_threach; // 39932
	float vr_agpt_thlast; // 39933
	float vr_agpt_thn; // 39934
	float vr_agpt_thlog; // 39935
	float vr_agpt_thf; // 39936
	float vr_agpt_thh; // 39937
	float vr_agpt_thlag; // 39938
	float vr_agpt_thlagl; // 39939
	float vr_agpt_thpalm; // 39940
	float vr_agpt_thidx; // 39941
	float vr_agpt_thchan; // 39942
	float vr_agpt_thsway; // 39943
	float vr_agpt_thflail; // 39944
	int _39945[7];
	float vr_mrt_case; // 39952
	float vr_mrt_s0; // 39953
	float vr_mrt_d0; // 39954
	float vr_mrt_stepped; // 39955
	float vr_mrt_keep_show; // 39956
	int _39957[3];
	float vr_mrt_sent0; // 39960
	float vr_mrt_fast0; // 39961
	float vr_mrt_drawn0; // 39962
	game::Ent vr_mrt_mon; // 39963
	float vr_mrt_wait; // 39964
	float vr_mrt_p0; // 39965
	float vr_mrt_bites; // 39966
	float vr_mrt_others; // 39967
	float vr_mrt_grip0; // 39968
	float vr_mrt_guard; // 39969
	float vr_agsp_case; // 39970
	float vr_agsp_s0; // 39971
	float vr_agsp_d0; // 39972
	float vr_agsp_shot; // 39973
	game::Ent vr_agsp_tgt; // 39974
	game::Ent vr_agsp_sw; // 39975
	float vr_agsp_n; // 39976
	glm::vec3 vr_agsp_at; // 39977
	glm::vec3 vr_agsp_swat; // 39980
	int _39983[2];
	float vr_agby_case; // 39985
	float vr_agby_n; // 39986
	float vr_agby_s0; // 39987
	float vr_agby_d0; // 39988
	float vr_agby_p0; // 39989
	float vr_agby_thrust; // 39990
	float vr_agby_keep1; // 39991
	float vr_agby_keep2; // 39992
	float vr_agby_keep3; // 39993
	float vr_agby_keep4; // 39994
	game::Ent vr_agby_rec; // 39995
	game::Ent vr_agby_tgt; // 39996
	float vr_agby_shot; // 39997
	int _39998[7];
	float vr_agby_loops; // 40005
	float vr_agby_next; // 40006
	float vr_agby_min; // 40007
	float vr_agby_max; // 40008
	glm::vec3 vr_agby_home; // 40009
	game::Ent vr_agby_lg; // 40012
	float vr_agst_case; // 40013
	float vr_agst_trial; // 40014
	float vr_agst_n; // 40015
	float vr_agst_step; // 40016
	float vr_agst_until; // 40017
	float vr_agst_shots; // 40018
	float vr_agst_d0; // 40019
	float vr_agst_dis; // 40020
	float vr_agst_wrong; // 40021
	float vr_agst_hw0; // 40022
	float vr_agst_hh0; // 40023
	float vr_agst_r0; // 40024
	float vr_agst_loss; // 40025
	float vr_agst_ab0; // 40026
	float vr_agst_h0; // 40027
	game::Ent vr_agst_g; // 40028
	game::Ent vr_agst_right; // 40029
	float vr_agst_rate0; // 40030
	float vr_agst_loss0; // 40031
	float vr_agst_small; // 40032
	float vr_agst_keep_parts; // 40033
	float vr_agst_keep_size; // 40034
	float vr_agst_keep_hand; // 40035
	float vr_agst_keep_absorb; // 40036
	float vr_agst_keep_disarm; // 40037
	game::Str vr_agst_name; // 40038
	float vr_agst_wid; // 40039
	float vr_agst_kind; // 40040
	float vr_agst_count; // 40041
	float vr_agst_dist; // 40042
	float vr_agst_aim; // 40043
	float vr_agst_dual; // 40044
	int _40045[7];
	float vr_agpj_case; // 40052
	float vr_agpj_shot; // 40053
	float vr_agpj_n; // 40054
	float vr_agpj_step; // 40055
	float vr_agpj_until; // 40056
	float vr_agpj_rolls0; // 40057
	float vr_agpj_dis0; // 40058
	float vr_agpj_rolled; // 40059
	float vr_agpj_dis; // 40060
	float vr_agpj_csum; // 40061
	float vr_agpj_keep_proj; // 40062
	float vr_agpj_keep_drop; // 40063
	float vr_agpj_keep_block; // 40064
	float vr_agpj_keep_parts; // 40065
	game::Ent vr_agpj_g; // 40066
	int _40067[7];
	float vr_agcd_until; // 40074
	float vr_agcd_next; // 40075
	float vr_agcd_shots; // 40076
	float vr_agcd_h0; // 40077
	int _40078[4];
	float vr_ag2_phase; // 40082
	glm::vec3 vr_ag2_w0; // 40083
	float vr_ag2_moved; // 40086
	float vr_ag2_back; // 40087
	float vr_ag2_rose; // 40088
	float vr_ag2_one; // 40089
	float vr_ag2_keep_drop; // 40090
	float vr_ag2_keep_scale; // 40091
	glm::vec3 vr_ag2_start; // 40092
	int _40095[4];
	float vr_agtp_yank; // 40099
	float vr_agtp_frames; // 40100
	glm::vec3 vr_agtp_mid; // 40101
	float vr_agtp_s0; // 40104
	int _40105[2];
	float vr_agrb_case; // 40107
	float vr_agrb_t0; // 40108
	float vr_agrb_still; // 40109
	float vr_agrb_track; // 40110
	float vr_agrb_press; // 40111
	float vr_agrb_press2; // 40112
	float vr_agrb_tugged; // 40113
	float vr_agrb_two; // 40114
	float vr_agrb_h; // 40115
	float vr_agrb_gap; // 40116
	float vr_agrb_rag; // 40117
	float vr_agrb_won; // 40118
	float vr_agrb_n; // 40119
	float vr_agrb_bad; // 40120
	float vr_agrb_nost; // 40121
	float vr_agrb_keep_dmg; // 40122
	float vr_agrb_keep_scale; // 40123
	float vr_agrb_keep_impact; // 40124
	float vr_agrb_keep_drop; // 40125
	float vr_agrb_keep_dbg; // 40126
	float vr_agrb_keep_dv; // 40127
	glm::vec3 vr_agrb_home; // 40128
	int _40131[6];
	float vr_agpt2_chance; // 40137
	float vr_agpt2_dual; // 40138
	float vr_agpt2_parry; // 40139
	game::Ent vr_agpt2_ogre; // 40140
	int _40141[4];
	float vr_agpt2_expect; // 40145
	int _40146[4];
	float vr_agpt2_n0; // 40150
	float vr_agpt2_fb0; // 40151
	float vr_agst_keep_beat; // 40152
	float vr_agst_keep_parry; // 40153
	float vr_agst_keep_scale; // 40154
	float vr_agst_keep_armor; // 40155
	game::Ent vr_agst_crate; // 40156
	int _40157[6];
	float vr_agaw_case; // 40163
	float vr_agaw_step; // 40164
	float vr_agaw_until; // 40165
	float vr_agaw_stag; // 40166
	float vr_agaw_round; // 40167
	game::Ent vr_agaw_aim; // 40168
	game::Ent vr_agaw_other; // 40169
	glm::vec3 vr_agaw_way; // 40170
	glm::vec3 vr_agaw_home; // 40173
	float vr_agaw_keep_chance; // 40176
	float vr_agaw_keep_beat; // 40177
	float vr_agaw_keep_scale; // 40178
	float vr_agaw_keep_yank; // 40179
	float vr_agaw_tries0; // 40180
	float vr_agaw_shots; // 40181
	float vr_agaw_gap; // 40182
	int _40183[12];
	float vr_agbl_case; // 40195
	float vr_agbl_until; // 40196
	float vr_agbl_keep_beat; // 40197
	float vr_agbl_keep_parry; // 40198
	float vr_agbl_keep_armor; // 40199
	int _40200[3];
	float vr_agxt_keep; // 40203
	float vr_agxt_front; // 40204
	float vr_agxt_until; // 40205
	int _40206[2];
	glm::vec3 vr_clash_test_at; // 40208
	int _40211[4];
	float vr_clash_e2e; // 40215
	float vr_clash_e2e_f; // 40216
	float vr_clash_e2e_n; // 40217
	float vr_clash_e2e_s; // 40218
	float vr_clash_e2e_slow; // 40219
	int _40220[4];
	float vr_agdz_t0; // 40224
	float vr_agdz_until; // 40225
	float vr_agdz_base; // 40226
	float vr_agdz_kind; // 40227
	float vr_agdz_keepkind; // 40228
	float vr_agdz_mid; // 40229
	game::Ent vr_agdz_box; // 40230
	float vr_agdz_shot; // 40231
	float vr_agdz_keepdual; // 40232
	float vr_agdz_fa_off; // 40233
	float vr_agdz_fa_ang; // 40234
	float vr_agdz_fa_tilt; // 40235
	int _40236[10];
	float vr_atl_frames; // 40246
	float vr_atl_lit_share; // 40247
	float vr_att_dist; // 40248
	int vr_atl_ents[8]; // 40249, saved as ev_entity
	int _40257[7];
	float e3_case; // 40264
	float e3_trial; // 40265
	float e3_frames; // 40266
	float e3_t0; // 40267
	float e3_done[2]; // 40268
	float e3_took[2]; // 40270
	float e3_rose[2]; // 40272
	float e3_sum[2]; // 40274
	float e3_risesum[2]; // 40276
	float e3_n[2]; // 40278
	float e3_keep_min; // 40280
	float e3_keep_max; // 40281
	int e3_ents[2]; // 40282, saved as ev_entity
	int _40284[6];
	float vr_drpt_case; // 40290
	float vr_drpt_lk; // 40291
	float vr_drpt_keep_lust; // 40292
	float vr_drpt_until; // 40293
	float vr_drpt_b_mark; // 40294
	float vr_drpt_b_len; // 40295
	glm::vec3 vr_drpt_b_a; // 40296
	glm::vec3 vr_drpt_b_b; // 40299
	glm::vec3 vr_drpt_b_rel; // 40302
	glm::vec3 vr_drpt_b_pin; // 40305
	glm::vec3 vr_drpt_b_pa; // 40308
	glm::vec3 vr_drpt_b_pb; // 40311
	glm::vec3 vr_drpt_b_rot1; // 40314
	glm::vec3 vr_drpt_b_aside; // 40317
	glm::vec3 vr_drpt_b_way; // 40320
	glm::vec3 vr_drpt_b_sq; // 40323
	float vr_drpt_b_hurt; // 40326
	float vr_drpt_b_n; // 40327
	float vr_drpt_keep_parry; // 40328
	float vr_drpt_keep_contact; // 40329
	float vr_drpt_keep_debug; // 40330
	float vr_drpt_drawn_forced; // 40331
	float vr_drpt_keep_speed; // 40332
	float vr_drpt_hurt_at; // 40333
	float vr_drpt_swung; // 40334
	float vr_drpt_len; // 40335
	float vr_drpt_ref_hurt; // 40336
	float vr_drpt_ref_at; // 40337
	float vr_drpt_ref_swung; // 40338
	float vr_drpt_ref_len; // 40339
	float vr_drpt_gap7; // 40340
	float vr_drpt_dbg0; // 40341
	float vr_drpt_dbgf0; // 40342
	float vr_drpt_ln0; // 40343
	float vr_drpt_keep_knight; // 40344
	float vr_drpt_shot; // 40345
	game::Ent vr_drpt_hurt_by; // 40346
	glm::vec3 vr_drpt_r0a; // 40347
	glm::vec3 vr_drpt_r0b; // 40350
	glm::vec3 vr_drpt_r2a; // 40353
	glm::vec3 vr_drpt_r2b; // 40356
	glm::vec3 vr_drpt_lm; // 40359
	glm::vec3 vr_drpt_lg; // 40362
	glm::vec3 vr_drpt_lf; // 40365
	glm::vec3 vr_drpt_rot; // 40368
	glm::vec3 vr_drpt_center; // 40371
	glm::vec3 vr_drpt_axis; // 40374
	glm::vec3 vr_drpt_home; // 40377
	glm::vec3 vr_drpt_hand; // 40380
	float vr_drpt_posed; // 40383
	float vr_drpt_wid; // 40384
	float vr_drpt_refd; // 40385
	float vr_drpt_t0; // 40386
	float vr_drpt_ev0; // 40387
	float vr_drpt_pr0; // 40388
	float vr_drpt_stag_early; // 40389
	float vr_drpt_fx0; // 40390
	int _40391[20];
	float vr_agpp_case; // 40411
	float vr_agpp_until; // 40412
	float vr_agpp_t0; // 40413
	float vr_agpp_prev; // 40414
	float vr_agpp_t1; // 40415
	float vr_agpp_tR; // 40416
	float vr_agpp_tD; // 40417
	float vr_agpp_tE; // 40418
	float vr_agpp_raises; // 40419
	float vr_agpp_rolls0; // 40420
	float vr_agpp_sub; // 40421
	float vr_agpp_tRaise; // 40422
	float vr_agpp_pose; // 40423
	float vr_agpp_n0; // 40424
	float vr_agpp_ok; // 40425
	float vr_agpp_d_lo; // 40426
	float vr_agpp_d_hi; // 40427
	float vr_agpp_keep[28]; // 40428
	int _40456[15];
	float vr_agbt_case; // 40471
	float vr_agbt_count; // 40472
	float vr_agbt_keep; // 40473
	game::Ent vr_agbt_src; // 40474
	float vr_agbt_val; // 40475
	float vr_agbt_val2; // 40476
	float vr_agbt_care; // 40477
	float vr_agbt_careless; // 40478
	int vr_agbt_row[8]; // 40479, saved as ev_entity
	int _40487[2];
	float vr_agbt_kind; // 40489
	float vr_agbt_wid; // 40490
	float vr_agbt_srcn; // 40491
	float vr_agbt_kd_at; // 40492
	int _40493[9];
	float vr_agct_case; // 40502
	float vr_agct_d; // 40503
	float vr_agct_w; // 40504
	float vr_agct_par; // 40505
	float vr_agct_dis; // 40506
	float vr_agct_keep1; // 40507
	float vr_agct_keep2; // 40508
	float vr_agct_keep3; // 40509
	int _40510[5];
	float vr_agct_repeat; // 40515
	int _40516;
	float vr_aggt_case; // 40517
	float vr_aggt_state; // 40518
	float vr_aggt_pt; // 40519
	float vr_aggt_bt; // 40520
	float vr_aggt_which; // 40521
	float vr_aggt_t0; // 40522
	float vr_aggt_press; // 40523
	float vr_aggt_track; // 40524
	glm::vec3 vr_aggt_last; // 40525
	float vr_aggt_fast0; // 40528
	float vr_aggt_gap; // 40529
	float vr_aggt_dis0; // 40530
	float vr_aggt_line; // 40531
	float vr_aggt_line1; // 40532
	float vr_aggt_hunted; // 40533
	float vr_aggt_reach; // 40534
	float vr_aggt_lt; // 40535
	float vr_aggt_dt; // 40536
	float vr_aggt_tug; // 40537
	float vr_aggt_yank; // 40538
	float vr_aggt_fast; // 40539
	float vr_aggt_off; // 40540
	float vr_aggt_knock; // 40541
	float vr_aggt_none; // 40542
	float vr_aggt_nost; // 40543
	float vr_aggt_all_ok[2]; // 40544
	float vr_aggt_all_n[2]; // 40546
	float vr_aggt_strike_ok[2]; // 40548
	float vr_aggt_strike_n[2]; // 40550
	float vr_aggt_keepscale; // 40552
	glm::vec3 vr_aggt_home; // 40553
	float vr_aggt_far; // 40556
	int _40557[11];
	float vr_aggt_leg; // 40568
	glm::vec3 vr_aggt_spot; // 40569
	int _40572;
	float vr_aggt_case69; // 40573
	float vr_aggt_drop_at; // 40574
	float vr_aggt_still; // 40575
	int _40576[3];
	float vr_agit_case; // 40579
	float vr_agit_t0; // 40580
	float vr_agit_still; // 40581
	float vr_agit_drop_at; // 40582
	float vr_agit_swing; // 40583
	glm::vec3 vr_agit_home; // 40584
	glm::vec3 vr_agit_fw; // 40587
	glm::vec3 vr_agit_wall; // 40590
	float vr_agit_held; // 40593
	float vr_agit_keep_yank; // 40594
	float vr_agit_keep_impact; // 40595
	int _40596;
	float vr_agit_round; // 40597
	float vr_agit_health; // 40598
	float vr_agit_dealt; // 40599
	float vr_agit_phase; // 40600
	int _40601[7];
	float vr_agit_lc; // 40608
	float vr_agit_lz; // 40609
	float vr_agit_lowest; // 40610
	float vr_agit_lkeep1; // 40611
	float vr_agit_lkeep2; // 40612
	glm::vec3 vr_agit_llast; // 40613
	int _40616[2];
	float lst_cell; // 40618
	float lst_rep; // 40619
	float lst_step; // 40620
	float lst_t0; // 40621
	float lst_z0; // 40622
	float lst_shin0; // 40623
	float lst_air; // 40624
	float lst_grounded; // 40625
	float lst_flying; // 40626
	float lst_lipv; // 40627
	float lst_still; // 40628
	glm::vec3 lst_last; // 40629
	float lst_keep_chance; // 40632
	float lst_keep_topple; // 40633
	float lst_keep_reach; // 40634
	float lst_pelvis0; // 40635
	float lst_over_n; // 40636
	float lst_over_ok; // 40637
	float lst_away_ok; // 40638
	float lst_zone_n; // 40639
	float lst_zone_ok; // 40640
	float lst_n[3]; // 40641
	float lst_gsum[3]; // 40644
	float lst_vsum[3]; // 40647
	float lst_vn[3]; // 40650
	float lst_vlo[3]; // 40653
	float lst_vhi[3]; // 40656
	int _40659[7];
	float rth_trial; // 40666
	float rth_step; // 40667
	float rth_t0; // 40668
	float rth_z0; // 40669
	float rth_k0; // 40670
	float rth_land; // 40671
	float rth_still; // 40672
	float rth_n; // 40673
	float rth_keep_chance; // 40674
	float rth_keep_living; // 40675
	float rth_vol; // 40676
	float rth_times[8]; // 40677
	float rth_burst; // 40685
	glm::vec3 rth_last; // 40686
	float rk_case; // 40689
	float rk_trial; // 40690
	float rk_step; // 40691
	float rk_t0; // 40692
	float rk_still; // 40693
	float rk_down; // 40694
	float rk_bumped; // 40695
	float rk_keep_chance; // 40696
	float rk_keep_class; // 40697
	float rk_keep_push; // 40698
	float rk_downs[6]; // 40699
	float rk_bodydowns[6]; // 40705
	float rk_staggers[6]; // 40711
	float rk_timeouts; // 40717
	game::Ent rk_tgt; // 40718
	game::Ent rk_body; // 40719
	glm::vec3 rk_last; // 40720
	int _40723[2];
	float aglod_step; // 40725
	float aglod_frames; // 40726
	float aglod_cost[5]; // 40727
	float aglod_count[5]; // 40732
	float aglod_other; // 40737
	int _40738[5];
	float aglod_trial; // 40743
	float aglod_t0; // 40744
	float aglod_poses; // 40745
	float aglod_lastpose; // 40746
	float aglod_wake; // 40747
	float aglod_attacked; // 40748
	float aglod_every; // 40749
	float aglod_keepnear; // 40750
	float aglod_hash; // 40751
	float aglod_game; // 40752
	float aglod_react_e; // 40753
	float aglod_react_p; // 40754
	float aglod_react_t; // 40755
	glm::vec3 aglod_fw; // 40756
	int _40759;
	float aglod_pk_ang; // 40760
	float aglod_pk_unseen; // 40761
	float aglod_pk_moved; // 40762
	glm::vec3 aglod_pk_last; // 40763
	int _40766[3];
	float aglodc_start; // 40769
	float aglodc_hp; // 40770
	float aglodc_hits; // 40771
	float aglodc_shots; // 40772
	float aglodc_kills; // 40773
	float aglodc_skips0; // 40774
	float aglodc_frames; // 40775
	int _40776[3];
	float vr_agdd_case; // 40779
	float vr_agdd_frames; // 40780
	float vr_agdd_until; // 40781
	int _40782;
	float vr_agdd_gap; // 40783
	float vr_agdd_undrawn; // 40784
	float vr_agdd_bad; // 40785
	game::Str vr_agdd_badwhy; // 40786
	game::Ent vr_agdd_kept; // 40787
	game::Ent vr_agdd_spare; // 40788
	int _40789[7];
	float vr_agsn_case; // 40796
	game::Ent vr_agsn_g; // 40797
	game::Ent vr_agsn_w; // 40798
	glm::vec3 vr_agsn_home; // 40799
	float vr_agsn_t0; // 40802
	float vr_agsn_t1; // 40803
	float vr_agsn_gave; // 40804
	float vr_agsn_keep_pickup; // 40805
	int _40806[3];
	float vr_ogft_kind; // 40809
	float vr_ogft_run; // 40810
	float vr_ogft_until; // 40811
	float vr_ogft_hits; // 40812
	float vr_ogft_dmg; // 40813
	float vr_ogft_shots0; // 40814
	float vr_ogft_held0; // 40815
	float vr_ogft_slid; // 40816
	float vr_ogft_crossed; // 40817
	float vr_ogft_careless_share; // 40818
	float vr_ogft_careless_hits; // 40819
	float vr_ogft_careless_shots; // 40820
	float vr_ogft_care; // 40821
	int vr_ogft_ogre[3]; // 40822, saved as ev_entity
	int vr_ogft_friend[3]; // 40825, saved as ev_entity
	float vr_ogft_winding[3]; // 40828
	float vr_ogft_cross[3]; // 40831
	glm::vec3 vr_ogft_home[3]; // 40834
	glm::vec3 vr_ogft_was[3]; // 40843
	glm::vec3 vr_ogft_at; // 40852
	int _40855[4];
	float vr_agdt_m; // 40859
	float vr_agdt_ph; // 40860
	float vr_agdt_try; // 40861
	float vr_agdt_t0; // 40862
	float vr_agdt_still; // 40863
	float vr_agdt_wasdown; // 40864
	float vr_agdt_track; // 40865
	float vr_agdt_press; // 40866
	float vr_agdt_tugged; // 40867
	float vr_agdt_ok; // 40868
	float vr_agdt_n; // 40869
	float vr_agdt_stuck; // 40870
	float vr_agdt_none; // 40871
	float vr_agdt_nost; // 40872
	float vr_agdt_won; // 40873
	float vr_agdt_yank; // 40874
	float vr_agdt_lost; // 40875
	float vr_agdt_wonsum; // 40876
	glm::vec3 vr_agdt_home; // 40877
	float vr_agdt_keep_impact; // 40880
	float vr_agdt_kd0; // 40881
	float vr_agdt_kd1; // 40882
	float vr_agdt_rag1; // 40883
	int _40884[5];
	float vr_agdt_keep_scale; // 40889
	int _40890;
	float vr_agws_w; // 40891
	float vr_agws_s; // 40892
	float vr_agws_block; // 40893
	float vr_agws_h0; // 40894
	float vr_agws_ab0; // 40895
	float vr_agws_body; // 40896
	float vr_agws_until; // 40897
	float vr_agws_keep_block; // 40898
	float vr_agws_keep_chance; // 40899
	float vr_agws_keep_scale; // 40900
	game::Ent vr_agws_nail; // 40901
	int _40902[4];
	float vr_agrw_case; // 40906
	float vr_agrw_t0; // 40907
	float vr_agrw_down; // 40908
	float vr_agrw_kind0; // 40909
	float vr_agrw_keep; // 40910
	float vr_agrw_check; // 40911
	glm::vec3 vr_agrw_home; // 40912
	int _40915[2];
	float vr_agrf_case; // 40917
	float vr_agrf_t0; // 40918
	float vr_agrf_down; // 40919
	float vr_agrf_on0; // 40920
	float vr_agrf_keep0; // 40921
	float vr_agrf_tmin0; // 40922
	float vr_agrf_tmax0; // 40923
	float vr_agrf_asked0; // 40924
	float vr_agrf_blocked0; // 40925
	float vr_agrf_shots0; // 40926
	float vr_agrf_downtime; // 40927
	float vr_agrf_shots; // 40928
	glm::vec3 vr_agrf_home; // 40929
	int _40932;
	float vr_agrf_hist[780]; // 40933
	float vr_agrf_face; // 41713
	int _41714[17];
	float vr_aknt_case; // 41731
	float vr_aknt_t0; // 41732
	float vr_aknt_flag0; // 41733
	float vr_aknt_hp; // 41734
	glm::vec3 vr_aknt_home; // 41735
	int _41738[7];
	game::Ent vr_kmt_gun1; // 41745
	game::Ent vr_kmt_gun2; // 41746
	float vr_kmt_step; // 41747
	float vr_kmt_t0; // 41748
	float vr_kmt_killed; // 41749
	float vr_kmt_fired; // 41750
	float vr_kmt_state0; // 41751
	game::Ent vr_kmt_k; // 41752
	game::Ent vr_kmt_h; // 41753
	game::Ent vr_kmt_t; // 41754
	game::Ent vr_kmt_keep; // 41755
	int _41756[14];
	float vr_fst_case; // 41770
	float vr_fst_phase; // 41771
	float vr_fst_until; // 41772
	game::Ent vr_fst_mon; // 41773
	game::Ent vr_fst_goal; // 41774
	game::Ent vr_fst_prey; // 41775
	glm::vec3 vr_fst_way; // 41776
	glm::vec3 vr_fst_home; // 41779
	int _41782[6];
	float vr_agrg_saw_d; // 41788
	float vr_agrg_saw_dmg; // 41789
	float vr_agrg_saw_hit; // 41790
	float vr_agrg_w; // 41791
	float vr_agrg_case; // 41792
	float vr_agrg_t0; // 41793
	float vr_agrg_dmin; // 41794
	float vr_agrg_dsum; // 41795
	float vr_agrg_dn; // 41796
	float vr_agrg_inside; // 41797
	float vr_agrg_shots; // 41798
	float vr_agrg_walkshots; // 41799
	float vr_agrg_lastshots; // 41800
	float vr_agrg_movedat; // 41801
	float vr_agrg_backs0; // 41802
	float vr_agrg_shoves0; // 41803
	float vr_agrg_yaw0; // 41804
	float vr_agrg_keepw; // 41805
	float vr_agrg_keepw2; // 41806
	float vr_agrg_keepgrip; // 41807
	glm::vec3 vr_agrg_lastpos; // 41808
	glm::vec3 vr_agrg_start; // 41811
	int _41814[2];
	float vr_agaim_w; // 41816
	float vr_agaim_t0; // 41817
	float vr_agaim_n0; // 41818
	float vr_agaim_keep_err; // 41819
	float vr_agaim_keep_range; // 41820
	float vr_agaim_raw[10]; // 41821
	float vr_agaim_lat[10]; // 41831
	float vr_agaim_cnt[10]; // 41841
	int _41851;
	float vr_dhv_w; // 41852
	float vr_dhv_t0; // 41853
	float vr_dhv_still; // 41854
	glm::vec3 vr_dhv_last; // 41855
	float vr_dhv_was; // 41858
	float vr_dvt_t0; // 41859
	float vr_dvt_was; // 41860
	glm::vec3 vr_dvt_home; // 41861
	int _41864[2];
	float vr_agl_kind; // 41866
	float vr_agl_phase; // 41867
	float vr_agl_t0; // 41868
	glm::vec3 vr_agl_sum; // 41869
	float vr_agl_n; // 41872
	glm::vec3 vr_agl_base; // 41873
	glm::vec3 vr_agl_last; // 41876
	float vr_agl_jump; // 41879
	glm::vec3 vr_agl_fw; // 41880
	glm::vec3 vr_agl_right; // 41883
	glm::vec3 vr_agl_home; // 41886
	glm::vec3 vr_agl_view; // 41889
	game::Ent vr_agl_prey; // 41892
	float vr_agl_i; // 41893
	float vr_agl_shot; // 41894
	int _41895[4];
	float vr_dpt_t0; // 41899
	float vr_dpt_k; // 41900
	int _41901[3];
	float vr_spt_k; // 41904
	float vr_spt_t0; // 41905
	float vr_spt_still; // 41906
	glm::vec3 vr_spt_last; // 41907
	float vr_spt_done; // 41910
	float vr_spt_gap; // 41911
	float vr_spt_disarm; // 41912
	float vr_spt_kind; // 41913
	float vr_spt_armdone; // 41914
	float vr_spt_swing; // 41915
	int _41916[4];
	float vr_dht_k; // 41920
	float vr_dht_w; // 41921
	float vr_dht_t0; // 41922
	float vr_dht_still; // 41923
	glm::vec3 vr_dht_last; // 41924
	float vr_dht_kind; // 41927
	float vr_dht_disarm; // 41928
	float vr_dht_debug; // 41929
	float vr_dht_n; // 41930
	float vr_dht_bad; // 41931
	float vr_dht_srv; // 41932
	float vr_dht_gmax; // 41933
	float vr_dht_gsum; // 41934
	int _41935[7];
	float vr_agx_pool[20]; // 41942
	float vr_agx_w; // 41962
	float vr_agx_case; // 41963
	float vr_agx_mode; // 41964
	float vr_agx_t0; // 41965
	float vr_agx_t1; // 41966
	float vr_agx_shots0; // 41967
	float vr_agx_hits0; // 41968
	float vr_agx_held0; // 41969
	float vr_agx_tr0; // 41970
	float vr_agx_keep; // 41971
	float vr_agx_tr_n; // 41972
	float vr_agx_tr_secs; // 41973
	glm::vec3 vr_agx_start; // 41974
	glm::vec3 vr_agx_fw; // 41977
	glm::vec3 vr_agx_side; // 41980
	glm::vec3 vr_agx_spot; // 41983
	float vr_agx_xs0[14]; // 41986
	int _42000[3];
	glm::vec3 vr_agx_boxc; // 42003
	int _42006[4];
	float vr_agait_case; // 42010
	float vr_agait_t0; // 42011
	float vr_agait_shots0; // 42012
	float vr_agait_first; // 42013
	float vr_agait_gate; // 42014
	float vr_agait_dsum; // 42015
	float vr_agait_dn; // 42016
	float vr_agait_backs0; // 42017
	float vr_agait_aim_sum; // 42018
	float vr_agait_aim_n; // 42019
	float vr_agait_hits; // 42020
	float vr_agait_hp; // 42021
	float vr_agait_went; // 42022
	float vr_agait_skill0; // 42023
	glm::vec3 vr_agait_start; // 42024
	float vr_agait_yaw0; // 42027
	float vr_agait_val[25]; // 42028
	float vr_agait_press_shots; // 42053
	game::Ent vr_agait_lying; // 42054
	float vr_agait_dmg; // 42055
	float vr_agait_kind; // 42056
	float vr_agait_wid; // 42057
	float vr_agait_native; // 42058
	game::Str vr_agait_name; // 42059
	int _42060[4];
	float vr_aglt_phase; // 42064
	float vr_aglt_t0; // 42065
	glm::vec3 vr_aglt_home; // 42066
	glm::vec3 vr_aglt_side; // 42069
	float vr_agtt_case; // 42072
	float vr_agtt_phase; // 42073
	float vr_agtt_t0; // 42074
	float vr_agtt_until; // 42075
	game::Ent vr_agtt_g; // 42076
	game::Ent vr_agtt_pl; // 42077
	float vr_agtt_shots; // 42078
	float vr_agtt_last; // 42079
	float vr_agtt_gap; // 42080
	float vr_agtt_rl0; // 42081
	float vr_agtt_keep[6]; // 42082
	float vr_agtt_k; // 42088
	float vr_agtt_dev; // 42089
	float vr_agtt_wmax; // 42090
	float vr_agtt_dev0; // 42091
	glm::vec3 vr_agtt_home; // 42092
	float vr_agtt_yaw; // 42095
	float vr_agtt_shots0; // 42096
	float vr_agtt_casts0; // 42097
	float vr_agtt_rolls0; // 42098
	float vr_agtt_seen; // 42099
	float vr_agtt_rolls; // 42100
	float vr_agtt_lastatk; // 42101
	glm::vec3 vr_agtt_ref[512]; // 42102
	glm::vec3 vr_agtt_refu[512]; // 43638
	int _45174[12];
	float vr_agam_i; // 45186
	float vr_agam_step; // 45187
	float vr_agam_until; // 45188
	float vr_agam_hits0; // 45189
	float vr_agam_raw0; // 45190
	float vr_agam_dmg0; // 45191
	float vr_agam_reload; // 45192
	float vr_agam_disarmed; // 45193
	float vr_agam_disarm_aid; // 45194
	float vr_agam_nested; // 45195
	game::Str vr_agam_name; // 45196
	game::Ent vr_agam_g; // 45197
	float vr_agam_last; // 45198
	glm::vec3 vr_agam_org; // 45199
	float vr_agam_org_set; // 45202
	int _45203[3];
	game::Str vr_agam_line; // 45206
	int _45207;
	float vr_agam_e[8]; // 45208
	int _45216[3];
	float vr_agrt_step; // 45219
	float vr_agrt_until; // 45220
	float vr_agrt_case; // 45221
	game::Ent vr_agrt_g; // 45222
	glm::vec3 vr_agrt_home; // 45223
	float vr_agrt_keep[16]; // 45226
	float vr_agrt_skill; // 45242
	int _45243[4];
	float vr_agrt_n; // 45247
	float vr_agrt_native; // 45248
	float vr_agrt_t1; // 45249
	float vr_agrt_t2; // 45250
	float vr_agrt_t3; // 45251
	float vr_agrt_dual; // 45252
	float vr_agrt_gunaxe; // 45253
	float vr_agrt_gundagger; // 45254
	float vr_agrt_ssg; // 45255
	float vr_agrt_hash; // 45256
	int _45257[7];
	float vr_agrt_range_keep; // 45264
	float vr_agrt_dsum; // 45265
	float vr_agrt_dn; // 45266
	float vr_agrt_res[32]; // 45267
	float vr_agrt_shots0; // 45299
	float vr_agrt_hits0; // 45300
	float vr_agrt_dmg0; // 45301
	float vr_agrt_killed; // 45302
	int _45303[19];
	float vr_at_case; // 45322
	float vr_at_step; // 45323
	float vr_at_until; // 45324
	int _45325[35];
	float vr_at_skill0; // 45360
	float vr_at_dir0; // 45361
	float vr_at_kills0; // 45362
	float vr_at_score0; // 45363
	float vr_at_a[40]; // 45364
	float vr_at_b[40]; // 45404
	int VR_AT_CVARS_[37][2]; // 45444
	float vr_at_keep[37]; // 45518
	int _45555[11];
	float vr_at6_lo0; // 45566
	float vr_at6_lo1; // 45567
	float vr_at6_delay; // 45568
	float vr_at6_wave; // 45569
	float vr_at6_e0; // 45570
	float vr_at6_d0; // 45571
	float vr_at6_w0; // 45572
	float vr_at6_peak; // 45573
	float vr_at6_long; // 45574
	int _45575[7];
	float vr_at6_gunbad; // 45582
	float vr_at6_gunscans; // 45583
	int _45584[3];
	float vr_at6_blows; // 45587
	int _45588[4];
	game::Ent vr_at7_b0; // 45592
	game::Ent vr_at7_b1; // 45593
	game::Ent vr_at7_b2; // 45594
	game::Ent vr_at7_b3; // 45595
	game::Ent vr_at7_b4; // 45596
	game::Ent vr_at7_b5; // 45597
	game::Ent vr_at7_d1; // 45598
	game::Ent vr_at7_d2; // 45599
	game::Ent vr_at7_d4; // 45600
	game::Ent vr_at7_held0; // 45601
	float vr_at7_let; // 45602
	int _45603[7];
	float vr_at8_n0; // 45610
	float vr_at8_t0; // 45611
	int _45612[3];
	float vr_at9_target; // 45615
	float vr_at9_peak; // 45616
	float vr_at9_kill; // 45617
	float vr_at9_n; // 45618
	int _45619[4];
	float vr_at10_seq; // 45623
	float vr_at10_score; // 45624
	int _45625[2];
	float vr_at10_part; // 45627
	int _45628[14];
	float vr_at12_first[34]; // 45642
	float vr_at12_cnt[34]; // 45676
	float vr_at12_ntr[34]; // 45710
	float vr_at12_npool[34]; // 45744
	float vr_at12_early; // 45778
	float vr_at12_bad; // 45779
	float vr_at12_short; // 45780
	float vr_at12_trickled; // 45781
	float vr_at12_bossDealt; // 45782
	float vr_at12_offrow; // 45783
	float vr_at12_k; // 45784
	float vr_at12_s; // 45785
	int _45786[7];
	float vr_at13_n; // 45793
	float vr_at13_target; // 45794
	float vr_at13_kill; // 45795
	float vr_at13_planned; // 45796
	int _45797[5];
	float vr_at14_state; // 45802
	float vr_at14_from; // 45803
	float vr_at14_count_at; // 45804
	float vr_at14_sounds; // 45805
	int _45806[2];
	float vr_at15_state; // 45808
	float vr_at15_from; // 45809
	float vr_at15_n; // 45810
	float vr_at15_high; // 45811
	glm::vec3 vr_at15_pick[18]; // 45812
	glm::vec3 vr_at15_last; // 45866
	int _45869[6];
	float vr_at16_state; // 45875
	float vr_at16_from; // 45876
	float vr_at16_at; // 45877
	int _45878[12];
	float at32_plan[7]; // 45890
	float at32_seen[7]; // 45897
	float at32_wave; // 45904
	float at32_checked; // 45905
	float at32_waves_done; // 45906
	float at32_rose; // 45907
	game::Ent at32_riser; // 45908
	int _45909[5];
	float at35_kind; // 45914
	float at35_row; // 45915
	float at35_room; // 45916
	float at35_state; // 45917
	float at35_at; // 45918
	float at35_kills; // 45919
	float at35_drops; // 45920
	game::Ent at35_m; // 45921
	game::Ent at35_b1; // 45922
	game::Ent at35_b2; // 45923
	int _45924[5];
	float at36_kind; // 45929
	float at36_dir; // 45930
	float at36_slot; // 45931
	game::Ent at36_m; // 45932
	float at36_state; // 45933
	float at36_t0; // 45934
	float at36_level; // 45935
	float at36_stall; // 45936
	float at36_sample; // 45937
	glm::vec3 at36_was; // 45938
	glm::vec3 at36_stallat; // 45941
	float at36_sum_level[8]; // 45944
	float at36_sum_arrive[8]; // 45952
	float at36_sum_stall[8]; // 45960
	float at36_capped[8]; // 45968
	float at36_nolevel[8]; // 45976
	int _45984[7];
	float at41_kind; // 45991
	float at41_dir; // 45992
	float at41_tower; // 45993
	game::Ent at41_m; // 45994
	float at41_state; // 45995
	float at41_t0; // 45996
	float at41_level; // 45997
	float at41_stall; // 45998
	float at41_sample; // 45999
	glm::vec3 at41_was; // 46000
	glm::vec3 at41_stallat; // 46003
	float at41_sum_level[15]; // 46006
	float at41_sum_arrive[15]; // 46021
	float at41_sum_stall[15]; // 46036
	float at41_capped[15]; // 46051
	int _46066[9];
	float at43_phase; // 46075
	float at43_state; // 46076
	game::Ent at43_m; // 46077
	float at43_t0; // 46078
	float at43_east; // 46079
	float at43_near; // 46080
	float at43_stall; // 46081
	float at43_sample; // 46082
	glm::vec3 at43_was; // 46083
	float at43_wait0; // 46086
	float at43_batches0; // 46087
	float at43_quiet; // 46088
	int _46089[16];
	float at37_row; // 46105
	float at37_done; // 46106
	float at37_np; // 46107
	float at37_rv; // 46108
	float at37_save_mode; // 46109
	float at37_had; // 46110
	game::Ent at37_box; // 46111
	float at37_exp_np; // 46112
	float at37_exp_rv; // 46113
	game::Str at37_name; // 46114
	int _46115[2];
	float vr_at38_state; // 46117
	float vr_at38_at; // 46118
	float vr_at38_wave; // 46119
	float vr_at38_left; // 46120
	float vr_at38_score; // 46121
	float vr_at38_secs; // 46122
	float vr_at38_hwave; // 46123
	float vr_at38_hmid; // 46124
	float vr_at38_htime; // 46125
	float vr_at38_hscore; // 46126
	float vr_at38_bar; // 46127
	int _46128[15];
	float vr_at39_state; // 46143
	float vr_at39_n; // 46144
	float vr_at39_said0; // 46145
	float vr_at39_taken0; // 46146
	float vr_at39_view0; // 46147
	float vr_at39_buzz0; // 46148
	float vr_at39_frames; // 46149
	float vr_at39_ok; // 46150
	int _46151[5];
	int vr_at42_g[3]; // 46156, saved as ev_entity
	glm::vec3 vr_at42_at[3]; // 46159
	float vr_at42_wid[3]; // 46168
	float vr_at42_shot; // 46171
	float vr_at42_wait; // 46172
	int _46173[2];
	float vr_at40_row; // 46175
	float vr_at40_code; // 46176
	float vr_at40_cases; // 46177
	float vr_at40_taken; // 46178
	game::Ent vr_at40_g; // 46179
	float vr_at40_at; // 46180
	glm::vec3 vr_at40_org; // 46181
	float vr_at40_clip; // 46184
	int _46185[4];
	float ark_t_case; // 46189
	float ark_t_step; // 46190
	float ark_t_until; // 46191
	float ark_t_quad_at; // 46192
	game::Ent ark_t_p; // 46193
	float ark_t_health0; // 46194
	float ark_t_max0; // 46195
	float ark_t_armor0; // 46196
	float ark_t_items0; // 46197
	float ark_t_shells0; // 46198
	float ark_t_quad0; // 46199
	float ark_t_saved; // 46200
	int _46201;
	float ark_t_keep[6]; // 46202
	float ark_t_taken0; // 46208
	game::Str ark_t_prefix; // 46209
	int _46210[35];
	float ark_t5_wave; // 46245
	float ark_t5_left; // 46246
	float ark_t5_said; // 46247
	float ark_t5_t0; // 46248
	float ark_t5_bad; // 46249
	float ark_t5_bit; // 46250
	float ark_t5_pick; // 46251
	float ark_t5_frames; // 46252
	int _46253[3];
	float vr_rst_t0; // 46256
	float vr_rst_end; // 46257
	float vr_rst_events; // 46258
	float vr_rst_timely; // 46259
	float vr_rst_stopped; // 46260
	float vr_rst_len; // 46261
	float vr_rst_lastframe; // 46262
	float vr_rst_freeze; // 46263
	int _46264;
	float vr_rst_taunt; // 46265
	float vr_rst_waiting; // 46266
	float vr_rst_shout; // 46267
	float vr_rst_tend; // 46268
	int _46269;
	float vr_rst_hold; // 46270
	float vr_rst_keysframe; // 46271
	int _46272[4];
	game::Ent vr_agpc_g; // 46276
	game::Ent vr_agpc_p; // 46277
	int _46278[3];
	float vr_agpc_step; // 46281
	float vr_agpc_wait; // 46282
	glm::vec3 vr_agpc_rp0[64]; // 46283
	glm::vec3 vr_agpc_want; // 46475
	int _46478;
	float vr_agsh_case; // 46479
	float vr_agsh_step; // 46480
	float vr_agsh_at; // 46481
	float vr_agsh_ph; // 46482
	float vr_agsh_hitat; // 46483
	float vr_agsh_speed; // 46484
	float vr_agsh_keep; // 46485
	float vr_agsh_frames; // 46486
	float vr_agsh_due; // 46487
	float vr_agsh_wind; // 46488
	float vr_agsh_len; // 46489
	glm::vec3 vr_agsh_home; // 46490
	float vr_agsh_yaw; // 46493
	int _46494[5];
	float vr_agmz_kind; // 46499
	float vr_agmz_native; // 46500
	int _46501[2];
	float vr_agmz_sv; // 46503
	float vr_agmz_turn; // 46504
	float vr_agmz_restR; // 46505
	float vr_agmz_restL; // 46506
	float vr_agmz_shot; // 46507
	float vr_agmz_lastR; // 46508
	float vr_agmz_lastL; // 46509
	int _46510;
	float vr_agmz_frames; // 46511
	float vr_agmz_keep_sd; // 46512
	float vr_agsc_trial; // 46513
	float vr_agsc_step; // 46514
	float vr_agsc_at; // 46515
	float vr_agsc_d0; // 46516
	float vr_agsc_backs0; // 46517
	float vr_agsc_steps0; // 46518
	float vr_agsc_band; // 46519
	glm::vec3 vr_agsc_home; // 46520
	float vr_agsc_yaw; // 46523
	float vr_agsc_near_n; // 46524
	float vr_agsc_near_ok; // 46525
	float vr_agsc_band_n; // 46526
	float vr_agsc_band_ok; // 46527
	float vr_agsc_band_shoved; // 46528
	float vr_agsc_far_n; // 46529
	float vr_agsc_far_ok; // 46530
	float vr_agsc_stepins; // 46531
	int _46532[2];
	float vr_agmr_trial; // 46534
	float vr_agmr_phase; // 46535
	float vr_agmr_at; // 46536
	float vr_agmr_n; // 46537
	float vr_agmr_hits; // 46538
	float vr_agmr_all; // 46539
	float vr_agmr_actat; // 46540
	float vr_agmr_actph; // 46541
	float vr_agmr_dmg0; // 46542
	float vr_agmr_strikes; // 46543
	float vr_agmr_dsum; // 46544
	float vr_agmr_dn; // 46545
	float vr_agmr_struck; // 46546
	float vr_agmr_dB; // 46547
	float vr_agmr_tB; // 46548
	float vr_agmr_dC0; // 46549
	float vr_agmr_dC; // 46550
	float vr_agmr_placed; // 46551
	float vr_agmr_d0; // 46552
	float vr_agmr_s; // 46553
	float vr_agmr_stuck; // 46554
	glm::vec3 vr_agmr_home; // 46555
	float vr_agmr_yaw; // 46558
	int _46559[8];
	float vr_aggd_step; // 46567
	float vr_aggd_at; // 46568
	float vr_aggd_still; // 46569
	glm::vec3 vr_aggd_lastR; // 46570
	glm::vec3 vr_aggd_lastL; // 46573
	glm::vec3 vr_aggd_edR; // 46576
	glm::vec3 vr_aggd_edL; // 46579
	float vr_aggd_n; // 46582
	glm::vec3 vr_aggd_sumR; // 46583
	glm::vec3 vr_aggd_sumL; // 46586
	float vr_aggd_worst; // 46589
	float vr_aggd_cross; // 46590
	int _46591;
	float vr_agap_step; // 46592
	float vr_agap_row; // 46593
	float vr_agap_first; // 46594
	float vr_agap_last; // 46595
	float vr_agap_set; // 46596
	float vr_agap_key; // 46597
	float vr_agap_at; // 46598
	float vr_agap_still; // 46599
	float vr_agap_meas; // 46600
	float vr_agap_keys; // 46601
	glm::vec3 vr_agap_lastR; // 46602
	glm::vec3 vr_agap_lastL; // 46605
	float vr_agap_w2; // 46608
	int _46609;
	float vr_agap_pose; // 46610
	float vr_agap_phase; // 46611
	int _46612[3];
	float vr_npt_step; // 46615
	float vr_npt_frames; // 46616
	float vr_npt_last; // 46617
	float vr_npt_seen; // 46618
	float vr_npt_mingap; // 46619
	float vr_npt_slide1; // 46620
	float vr_npt_n; // 46621
	float vr_npt_walkjit; // 46622
	float vr_npt_walkrun; // 46623
	float vr_npt_racks0; // 46624
	int _46625;
	float vr_npt_notarget; // 46626
	float vr_npt_delay; // 46627
	float vr_npt_shots0; // 46628
	float vr_npt_rackf; // 46629
	float vr_npt_dry0; // 46630
	float vr_npt_mode; // 46631
	float vr_npt_grip; // 46632
	game::Ent vr_npt_player; // 46633
	game::Ent vr_npt_g; // 46634
	float vr_npt_h3; // 46635
	float vr_npt_h3f; // 46636
	float vr_npt_h5; // 46637
	float vr_npt_h5f; // 46638
	game::Ent vr_npt_h3i; // 46639
	game::Ent vr_npt_h5i; // 46640
	game::Str vr_npt_h3m; // 46641
	game::Str vr_npt_h5m; // 46642
	int _46643[4];
	game::Ent vr_npt_prop_empty; // 46647
	game::Ent vr_npt_prop_loaded; // 46648
	int _46649;
	float vr_npt_trigger; // 46650
	int _46651[5];
	float vr_npa_on; // 46656
	float vr_npa_case; // 46657
	float vr_npa_sub; // 46658
	float vr_npa_frames; // 46659
	float vr_npa_still; // 46660
	float vr_npa_seen; // 46661
	float vr_npa_spread; // 46662
	float vr_npa_grip; // 46663
	glm::vec3 vr_npa_rot; // 46664
	float vr_npa_offhand; // 46667
	int _46668[3];
	float vr_nph_on; // 46671
	float vr_nph_case; // 46672
	float vr_nph_frames; // 46673
	float vr_nph_n0; // 46674
	float vr_nph_plain; // 46675
	float vr_nph_grip; // 46676
	int _46677[6];
	float vr_npl_on; // 46683
	float vr_npl_step; // 46684
	float vr_npl_frames; // 46685
	float vr_npl_mode; // 46686
	float vr_npl_grip; // 46687
	float vr_npl_flat; // 46688
	float vr_npl_nails0; // 46689
	float vr_npl_lava0; // 46690
	float vr_npl_health0; // 46691
	float vr_npl_shots0; // 46692
	float vr_npl_pulls; // 46693
	int _46694[9];
	float vr_mst_step; // 46703
	float vr_mst_frames; // 46704
	float vr_mst_turn; // 46705
	float vr_mst_hand; // 46706
	float vr_mst_mode0; // 46707
	float vr_mst_mode1; // 46708
	float vr_mst_grip; // 46709
	float vr_mst_seen; // 46710
	float vr_mst_eject0; // 46711
	float vr_mst_seat0; // 46712
	game::Ent vr_mst_player; // 46713
	game::Ent vr_mst_r0; // 46714
	int _46715[7];
	float vr_nlt_step; // 46722
	float vr_nlt_frames; // 46723
	float vr_nlt_case; // 46724
	game::Ent vr_nlt_player; // 46725
	game::Ent vr_nlt_nail; // 46726
	game::Ent vr_nlt_g; // 46727
	game::Ent vr_nlt_t; // 46728
	float vr_nlt_wsent; // 46729
	float vr_nlt_bsent; // 46730
	game::Str vr_nlt_nclass; // 46731
	glm::vec3 vr_nlt_o1; // 46732
	float vr_nlt_t1; // 46735
	float vr_nlt_hitlo; // 46736
	float vr_nlt_hithi; // 46737
	float vr_nlt_hit0; // 46738
	float vr_nlt_k; // 46739
	int _46740[12];
	game::Ent vr_nlt_bag; // 46752
	float vr_nlt_settled; // 46753
	float vr_nlt_axis; // 46754
	glm::vec3 vr_nlt_bx; // 46755
	glm::vec3 vr_nlt_by; // 46758
	glm::vec3 vr_nlt_bz; // 46761
	glm::vec3 vr_nlt_bmid; // 46764
	glm::vec3 vr_nlt_bhalf; // 46767
	glm::vec3 vr_nlt_bat; // 46770
	glm::vec3 vr_nlt_dir; // 46773
	glm::vec3 vr_nlt_side; // 46776
	float vr_nlt_reach; // 46779
	float vr_nlt_reachup; // 46780
	float vr_nlt_bagwide; // 46781
	float vr_nlt_bagoff; // 46782
	float vr_nlt_baghits; // 46783
	float vr_nlt_bagthru; // 46784
	float vr_nlt_uphi; // 46785
	int _46786[10];
	float vr_flt_step; // 46796
	float vr_flt_frames; // 46797
	float vr_flt_t0; // 46798
	float vr_flt_z0; // 46799
	float vr_flt_barrel0; // 46800
	float vr_flt_barrel1; // 46801
	float vr_flt_notarget; // 46802
	float vr_flt_grip; // 46803
	float vr_flt_stick; // 46804
	float vr_flt_air; // 46805
	float vr_flt_fall; // 46806
	float vr_flt_agfg; // 46807
	float vr_flt_dual; // 46808
	float vr_flt_mode; // 46809
	game::Ent vr_flt_player; // 46810
	game::Ent vr_flt_e; // 46811
	glm::vec3 vr_flt_from0; // 46812
	glm::vec3 vr_flt_from1; // 46815
	glm::vec3 vr_flt_fwd0; // 46818
	glm::vec3 vr_flt_up0; // 46821
	int _46824[2];
	float vr_flt_trigger; // 46826
	int _46827[7];
	float vr_flc_frames; // 46834
	float vr_flc_n; // 46835
	float vr_flc_far; // 46836
	float vr_flc_hash; // 46837
	float vr_flc_listed; // 46838
	int _46839;
	float vr_flc_x[256]; // 46840
	float vr_flc_y[256]; // 47096
	float vr_flc_z[256]; // 47352
	int _47608[5];
	float vr_v16_on; // 47613
	float vr_v16_s; // 47614
	float vr_v16_case; // 47615
	float vr_v16_t0; // 47616
	game::Ent vr_v16_g; // 47617
	float vr_v16_frames; // 47618, not saved
	int _47619[6];
	float vr_rvt_step; // 47625
	float vr_rvt_frames; // 47626
	float vr_rvt_seen; // 47627
	float vr_rvt_last; // 47628
	float vr_rvt_mingap; // 47629
	float vr_rvt_maxgap; // 47630
	float vr_rvt_hits; // 47631
	float vr_rvt_saw1; // 47632
	float vr_rvt_saw2; // 47633
	float vr_rvt_n; // 47634
	float vr_rvt_k; // 47635
	float vr_rvt_at0; // 47636
	float vr_rvt_turned; // 47637
	float vr_rvt_prevcyl; // 47638
	float vr_rvt_shots0; // 47639
	float vr_rvt_dry0; // 47640
	float vr_rvt_live0; // 47641
	float vr_rvt_blue0; // 47642
	game::Str vr_rvt_want; // 47643
	game::Str vr_rvt_got; // 47644
	float vr_rvt_mode; // 47645
	float vr_rvt_grip; // 47646
	float vr_rvt_tv; // 47647
	float vr_rvt_notarget; // 47648
	float vr_rvr_step; // 47649
	float vr_rvr_frames; // 47650
	float vr_rvr_mode; // 47651
	float vr_rvr_spent0; // 47652
	float vr_rvr_pairs0; // 47653
	glm::vec3 vr_rvt_flick0; // 47654
	glm::vec3 vr_rvt_flick1; // 47657
	game::Ent vr_rvt_player; // 47660
	game::Ent vr_rvt_target; // 47661
	game::Ent vr_rvt_g; // 47662
	int _47663[13];
	float vr_rvp_on; // 47676
	float vr_rvp_case; // 47677
	float vr_rvp_frames; // 47678
	float vr_rvp_hitat; // 47679
	float vr_rvp_pops0; // 47680
	float vr_rvp_health0; // 47681
	float vr_rvp_ogre; // 47682
	float vr_rvp_proj0; // 47683
	float vr_rvp_roll0; // 47684
	float vr_rvp_spread0; // 47685
	float vr_rvp_random0; // 47686
	float vr_rvp_posdmg0; // 47687
	game::Ent vr_rvp_g; // 47688
	int _47689[10];
	game::Ent vr_act_player; // 47699
	float vr_act_case; // 47700
	float vr_act_frames; // 47701
	float vr_act_hand; // 47702
	float vr_act_loaded; // 47703
	float vr_act_size; // 47704
	float vr_act_expect; // 47705
	float vr_act_warn; // 47706
	float vr_act_debug; // 47707
	float vr_act_grip; // 47708
	float vr_act_npText; // 47709
	float vr_act_rvText; // 47710
	float vr_act_mode; // 47711
	game::Ent vr_act_prop; // 47712
	int _47713[9];
	float cu_gameover; // 47722
	game::Str cu_nextmap; // 47723
	game::Str cu_inter_text; // 47724
	int _47725;
	game::Ent cu_activator; // 47726
	game::Ent cu_damage_attacker; // 47727
	float cu_framecount; // 47728
	float cu_reset_flag; // 47729
	float cu_startingserverflags; // 47730
	float cu_initCleanup; // 47731, not saved
	float cu_clients; // 47732, not saved
	float cu_clientsAlive; // 47733, not saved
	float cu_skill; // 47734
	game::Str cu_skill_str; // 47735
	float cu_coop_time; // 47736
	float cu_monster_health; // 47737
	float cu_ammo_total; // 47738
	float cu_num_zombies; // 47739
	float cu_num_rockets; // 47740
	int _47741;
	float cu_enemy_vis; // 47742
	float cu_enemy_range; // 47743
	game::Ent cu_sight_entity; // 47744
	float cu_sight_entity_time; // 47745
	game::Ent cu_lastspawn; // 47746
	game::Ent cu_bodyqueue_head; // 47747
	float cu_intermission; // 47748
	float cu_intermission_exittime; // 47749
	float cu_modelindex_eyes; // 47750
	float cu_modelindex_player; // 47751
	float cu_icantsee; // 47752
	float cu_isKex; // 47753, not saved
	game::Str cu_keyType; // 47754
	int cu_cdtrack; // 47755, saved as ev_pointer
	float cu_sandyMadeThis; // 47756
	int _47757[91];
	float cu_IT_WEAPONS; // 47848, no definition
	int _47849[3];
	glm::vec3 cu_VEC_UP; // 47852, no definition
	int _47855[4];
	float cu_mathlib_accuracy; // 47859
	int _47860[104];
	game::Str cu_curTgt; // 47964
	int _47965[81];
	game::Ent cu_multi_ent; // 48046
	int _48047[398];
	game::Ent cu_skill_head; // 48445
	int _48446[230];
	float cu_noTint; // 48676, not saved
	int _48677[1387];
	float cu_hknight_type; // 50064
	int _50065[369];
	float dw_boom_count; // 50434
	int _50435[23];
	float dw_vrmodels_made; // 50458, not saved
	float dw_lance_pushes; // 50459
	float dw_lance_impacts; // 50460
	glm::vec3 dw_lance_last_from; // 50461
	float dw_lance_aim_test; // 50464
	glm::vec3 dw_lance_aim_src; // 50465
	glm::vec3 dw_lance_aim_dir; // 50468
	int _50471[87];
	int DW_HELL_[28][11]; // 50558
	int _50866;
	float dw_hell_shots; // 50867, not saved
	float dw_hell_hits; // 50868, not saved
	int _50869[34];
	game::Ent dw_wt_a; // 50903
	game::Ent dw_wt_b; // 50904
	float dw_wt_frames; // 50905
	float dw_wt_step; // 50906
	int _50907[7];
	int dw_gt_g[2]; // 50914, saved as ev_entity
	int dw_gt_t[2]; // 50916, saved as ev_entity
	int _50918[2];
	float dw_mt_frames; // 50920
	int _50921[5];
	float dw_gt_until; // 50926
	int _50927[3];
	game::Ent dw_kt_kami; // 50930
	float dw_kt_born; // 50931
	float dw_kt_booms; // 50932
	float dw_kt_last; // 50933
	float dw_kt_far; // 50934
	int _50935[2];
	float dw_st_until; // 50937
	glm::vec3 dw_st_from; // 50938
	int _50941[2];
	float dw_lt_frames; // 50943
	float dw_lt_was; // 50944
	int _50945[2];
	float dw_ct_step; // 50947
	float dw_ct_frames; // 50948
	float dw_ct_wait; // 50949
	float dw_ct_was; // 50950
	float dw_ct_cells; // 50951
	float dw_ct_shots; // 50952
	float dw_ct_starts; // 50953
	float dw_ct_cancels; // 50954
	float dw_ct_fires; // 50955
	game::Ent dw_ct_a; // 50956
	int _50957[4];
	float dw_pt_step; // 50961
	float dw_pt_frames; // 50962
	float dw_pt_trial; // 50963
	float dw_pt_shots; // 50964
	float dw_pt_overkill; // 50965
	float dw_pt_hitmin; // 50966
	float dw_pt_restore; // 50967
	float dw_pt_low; // 50968
	float dw_pt_moved[5]; // 50969
	glm::vec3 dw_pt_was; // 50974
	game::Ent dw_pt_crate; // 50977
	game::Ent dw_pt_body; // 50978
	int _50979[5];
	float dw_rt_frames; // 50984
	float dw_rt_was; // 50985
	int _50986[2];
	float dw_ot_frames; // 50988
	float dw_ot_late0; // 50989
	int _50990[9];
	float dw_cx_phase; // 50999
	float dw_cx_frames; // 51000
	int _51001[9];
	float vr_quoth_aliased; // 51010
	int _51011[2];
	float vr_quoth_relays; // 51013
	int _51014[3];
	float vr_quoth_kell_trapped; // 51017
	int _51018[8];
	float vr_qt_uses; // 51026
	float vr_qt_before; // 51027
	game::Ent vr_qt_map; // 51028
	game::Ent vr_qt_made; // 51029
	int _51030;
	float vr_qt_more; // 51031
	int _51032[4];
	float vr_qp_round; // 51036
	float vr_qp_killed; // 51037
	float vr_qp_touched; // 51038
	float vr_qp_pressed; // 51039
	float vr_qp_goalused; // 51040
	float vr_qp_after; // 51041
	float vr_qp_made; // 51042
	game::Ent vr_qp_player; // 51043
	int _51044[4];
	game::Ent vr_qf_wall; // 51048
	game::Ent vr_qf_foe; // 51049
	game::Ent vr_qf_player; // 51050
	float vr_qf_end; // 51051
	float vr_qf_hits0; // 51052
	float vr_qf_sparks0; // 51053
	int _51054[3];
	float vr_humt_used; // 51057
	int _51058[5];
	int vr_humt_row; // 51063
	int _51064[10];
	game::Ent vr_rn_test_p; // 51074, not saved
	game::Ent vr_rn_test_m1; // 51075, not saved
	game::Ent vr_rn_test_m2; // 51076, not saved
	int _51077[36968];
	float vr_cst_active; // not saved
	float vr_coop_restart_at; // 88046, not saved
	// test 322 (vr_foeai_melee_test.cpp)
	float vr_fmt_cs; // 88047, not saved
	float vr_fmt_bad; // 88048, not saved
	glm::vec3 vr_fmt_home; // 88049, not saved
	float vr_fmt_yaw; // 88052, not saved
	float vr_fmt_t0; // 88053, not saved
	float vr_fmt_begun; // 88054, not saved
	float vr_fmt_d0; // 88055, not saved
	float vr_fmt_dmg0; // 88056, not saved
	float vr_fmt_top; // 88057, not saved
	float vr_fmt_z0; // 88058, not saved
	float vr_fmt_left; // 88059, not saved
	float vr_fmt_right; // 88060, not saved
	float vr_fmt_put; // 88061, not saved
	float vr_fmt_put_at; // 88062, not saved
	float vr_fmt_hits; // 88063, not saved
	glm::vec3 vr_fmt_chances; // 88064, not saved
	float vr_fmt_keep[7]; // 88067, not saved
	// test 319 (vr_foeai_test.cpp)
	float vr_fat_cs; // 88074, not saved: the case
	float vr_fat_bad; // 88075, not saved: cases failed
	glm::vec3 vr_fat_home; // 88076, not saved: where you stand
	float vr_fat_yaw; // 88079, not saved
	float vr_fat_t0; // 88080, not saved: when the case began
	float vr_fat_clip; // 88081, not saved: its gun's, the frame before
	float vr_fat_eyes; // 88082, not saved: its eyes' height on its feet
	float vr_fat_lowest; // 88083, not saved: ... the lowest they came
	float vr_fat_deepest; // 88084, not saved: the deepest it went down (.vr_fa_crouch_n)
	float vr_fat_near_at; // 88085, not saved: when you stepped up to it
	float vr_fat_up_at; // 88086, not saved: ... and it was up
	float vr_fat_downs; // 88087, not saved: times it went down
	float vr_fat_shots; // 88088, not saved: shots fired on its knee
	float vr_fat_down; // 88089, not saved: on its knee now
	float vr_fat_up; // 88090, not saved: ... up again once
	float vr_fat_chance; // 88091, not saved: the settings as they were
	float vr_fat_foeai; // 88092, not saved
	float vr_fat_others[7]; // 88093, not saved
	// test 323 (vr_foeai_climb_test.cpp)
	float vr_fkt_t0; // 88100, not saved: when its fiend was spawned, or hurt
	float vr_fkt_high; // 88101, not saved: the highest its feet came
	float vr_fkt_hit; // 88102, not saved: it was hurt on the wall
	float vr_fkt_pitched; // 88103, not saved: its body was to the wall
	float vr_fkt_foeai; // 88104, not saved: the settings as they were
	float vr_fkt_climb; // 88105, not saved
	// test 325 (vr_foeai_charge_test.cpp)
	float vr_fcht_cs; // 88106, not saved
	float vr_fcht_bad; // 88107, not saved
	glm::vec3 vr_fcht_home; // 88108, not saved
	float vr_fcht_yaw; // 88111, not saved
	float vr_fcht_was[6]; // 88112, not saved
	float vr_fcht_chance; // 88118, not saved
	float vr_fcht_t0; // 88119, not saved
	float vr_fcht_goes; // 88120, not saved
	float vr_fcht_ended; // 88121, not saved
	float vr_fcht_from; // 88122, not saved
	float vr_fcht_dmg0; // 88123, not saved
	float vr_fcht_dmg; // 88124, not saved
	float vr_fcht_hits; // 88125, not saved
	float vr_fcht_back; // 88126, not saved
	float vr_fcht_aside; // 88127, not saved
	float vr_fcht_reels; // 88128, not saved
	glm::vec3 vr_fcht_you; // 88129, not saved
	glm::vec3 vr_fcht_atgo; // 88132, not saved
	glm::vec3 vr_fcht_way; // 88135, not saved
	float vr_fcht_ran; // 88138, not saved
	float vr_fcht_other; // 88139, not saved
	glm::vec3 vr_fcht_other0; // 88140, not saved
	float vr_fcht_health0; // 88143, not saved
	game::Ent vr_fcht_thing; // 88144, not saved
	// test 320 (vr_foeai_evade_test.cpp)
	float vr_fet_cs; // 88145, not saved
	float vr_fet_bad; // 88146, not saved
	float vr_fet_t0; // 88147, not saved
	float vr_fet_yaw; // 88148, not saved
	glm::vec3 vr_fet_home; // 88149, not saved
	game::Ent vr_fet_other; // 88152, not saved
	game::Ent vr_fet_foe[3]; // 88153, not saved
	float vr_fet_act[3]; // 88156, not saved
	glm::vec3 vr_fet_from[3]; // 88159, not saved
	float vr_fet_far[3]; // 88168, not saved
	float vr_fet_ran[3]; // 88171, not saved
	float vr_fet_took[3]; // 88174, not saved
	float vr_fet_keep[11]; // 88177, not saved
	glm::vec3 vr_fet_tuned; // 88188, not saved
	// test 321 (vr_foeai_cover_test.cpp)
	float vr_fct_cs; // 88191, not saved
	float vr_fct_bad; // 88192, not saved
	glm::vec3 vr_fct_home; // 88193, not saved
	float vr_fct_yaw; // 88196, not saved
	float vr_fct_t0; // 88197, not saved
	float vr_fct_in; // 88198, not saved
	float vr_fct_shots; // 88199, not saved
	float vr_fct_back; // 88200, not saved
	float vr_fct_seen; // 88201, not saved
	float vr_fct_downs; // 88202, not saved
	float vr_fct_both; // 88203, not saved
	float vr_fct_round; // 88204, not saved
	float vr_fct_dry; // 88205, not saved
	float vr_fct_chance; // 88206, not saved
	game::Ent vr_fct_panel; // 88207, not saved
	game::Ent vr_fct_mate; // 88208, not saved
	float vr_fb_level; // 88209: the walls the shamblers of this level broke (vr_foeai_breach.cpp)
	// test 324 (vr_foeai_breach_test.cpp)
	float vr_fbt_cs; // 88210, not saved
	float vr_fbt_bad; // 88211, not saved
	float vr_fbt_t0; // 88212, not saved
	float vr_fbt_carved; // 88213, not saved
	float vr_fbt_blow_at; // 88214, not saved
	float vr_fbt_open_at; // 88215, not saved
	float vr_fbt_here_at; // 88216, not saved
	float vr_fbt_blows; // 88217, not saved
	float vr_fbt_traces; // 88218, not saved
	float vr_fbt_keep[5]; // 88219, not saved
	float vr_fct_keep[7]; // 88224, not saved
	float vr_fct_enters; // 88231, not saved
	float vr_fct_leaves; // 88232, not saved
	float vr_fct_was; // 88233, not saved
	game::Ent vr_fct_nade; // 88234, not saved
	glm::vec3 vr_fct_at; // 88235, not saved
	float vr_fct_off; // 88238, not saved
	game::Ent vr_fmt_mate[2]; // 88239, not saved
	glm::vec3 vr_fmt_go; // 88241, not saved
	float vr_fmt_aside; // 88244, not saved
	float vr_fmt_gone; // 88245, not saved
	float vr_fmt_held; // 88246, not saved
	float vr_fmt_took; // 88247, not saved
	float vr_fmt_open; // 88248, not saved
	float vr_fmt_back; // 88249, not saved
	float vr_fmt_begun_at; // 88250, not saved
	float vr_fcht_stumbles; // 88251, not saved
	float vr_fcht_shots; // 88252, not saved
	float vr_fcht_blasts; // 88253, not saved
	// test 323, second round (vr_foeai_climb_test.cpp)
	float vr_fkt_place; // 88254, not saved
	float vr_fkt_new; // 88255, not saved
	float vr_fkt_good; // 88256, not saved
	float vr_fkt_left; // 88257, not saved
	float vr_fkt_lost; // 88258, not saved
	float vr_fkt_wall; // 88259, not saved
	float vr_fkt_jolt; // 88260, not saved
	float vr_fkt_gap; // 88261, not saved
	glm::vec3 vr_fkt_was; // 88262, not saved
	glm::vec3 vr_fkt_you; // 88265, not saved
	// test 321, second round
	float vr_fct_near; // 88268, not saved
	float vr_fct_faces; // 88269, not saved
	float vr_fct_goes; // 88270, not saved
	float vr_fct_first; // 88271, not saved
	float vr_fct_out; // 88272, not saved
	float vr_fct_outseen; // 88273, not saved
	float vr_fct_hidseen; // 88274, not saved
	// test 324, the places it has to begin from (vr_foeai_breach_test.cpp)
	float vr_fbt_sweep; // 88275, not saved
	float vr_fbt_hits[3]; // 88276, not saved
	float vr_fbt_slowest; // 88279, not saved
	float vr_fbt_ears; // 88280, not saved
	// test 323, the leap down (vr_foeai_climb_down_test.cpp)
	float vr_fkd_round; // 88281, not saved
	float vr_fkd_case; // 88282, not saved
	float vr_fkd_new; // 88283, not saved
	float vr_fkd_t0; // 88284, not saved
	float vr_fkd_first; // 88285, not saved
	float vr_fkd_hits; // 88286, not saved
	float vr_fkd_stage; // 88287, not saved
	float vr_fkd_good; // 88288, not saved
	float vr_fkd_all; // 88289, not saved
	float vr_fkd_height; // 88290, not saved
	float vr_fkd_down; // 88291, not saved
	float vr_fkd_hurt; // 88292, not saved
	// the cover searches' share of a tick (vr_foeai_cover.cpp HasTurn)
	float vr_fa_cv_tick; // 88293, not saved
	float vr_fa_cv_stages; // 88294, not saved
	// test 319, where its head is met (vr_foeai_test.cpp)
	float vr_fat_top; // 88295, not saved
	float vr_fat_lowtop; // 88296, not saved
};
// (new globals go at the struct's end, after its last member: the progs' numglobals is sizeof (qglobals). The offsets above are fixed: the game code reads some by number.)

#endif
#undef QG_VIEW
#define QG_VIEW qglobals
