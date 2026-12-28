// game_globals.h -- the globals as a struct at their offsets (G->name): converted from QuakeC at the source switch
// (docs/vr-port/QC_TO_CPP.md); edit with the game code (a new global: a member at the end and its definition in
// game_defs.cpp; docs/vr-port/CODE_STYLE.md, "Game code: globals, fields and functions").
// A game file includes its view instead (gview/<file>.h: only the globals it names, at these offsets; made by the
// build with Misc/quakevr/game_gview.py, BUILD_SPEED.md "globsplit"); this whole struct is for the files that need the layout
// (game_defs.cpp's table, game_gview_check.cpp). Its include re-points G's type (QG_VIEW) here, as a view's does.
// A table: one member a line, `\t<type> <name>; // <offset>` (Misc/quakevr/game_gview.py, game_frames.py, game_types.py).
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
	int _86[1];
	game::Fn ClientConnect; // 87
	game::Fn PutClientInServer; // 88
	game::Fn ClientDisconnect; // 89
	game::Fn SetNewParms; // 90
	game::Fn SetChangeParms; // 91
	int _92[1];
	float vr_player_time_offset; // 93
	float vr_hand_time_scale; // 94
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
	int _157[3];
	int modelindex; // 160
	int absmin_x; // 161
	int absmin_y; // 162
	int absmin_z; // 163
	int absmax_x; // 164
	int absmax_y; // 165
	int absmax_z; // 166
	int ltime; // 167
	int _168[1];
	int solid; // 169
	int origin; // 170
	int _171[1];
	int origin_z; // 172
	int oldorigin; // 173
	int oldorigin_y; // 174
	int oldorigin_z; // 175
	int velocity; // 176
	int velocity_y; // 177
	int velocity_z; // 178
	int angles; // 179
	int angles_y; // 180
	int angles_z; // 181
	int avelocity; // 182
	int avelocity_y; // 183
	int avelocity_z; // 184
	int punchangle_x; // 185
	int punchangle_y; // 186
	int punchangle_z; // 187
	int classname; // 188
	int model; // 189
	int frame; // 190
	int skin; // 191
	int effects; // 192
	int mins; // 193
	int mins_y; // 194
	int mins_z; // 195
	int maxs; // 196
	int maxs_y; // 197
	int maxs_z; // 198
	int size; // 199
	int size_y; // 200
	int size_z; // 201
	int touch; // 202
	int use; // 203
	int think; // 204
	int blocked; // 205
	int nextthink; // 206
	int _207[2];
	int frags; // 209
	int weapon; // 210
	int weaponmodel; // 211
	int weaponframe; // 212
	int currentammo; // 213
	int ammo_shells; // 214
	int ammo_nails; // 215
	int ammo_rockets; // 216
	int ammo_cells; // 217
	int items; // 218
	int takedamage; // 219
	int chain; // 220
	int deadflag; // 221
	int view_ofs; // 222
	int view_ofs_y; // 223
	int view_ofs_z; // 224
	int button0; // 225
	int button1; // 226
	int button2; // 227
	int impulse; // 228
	int fixangle; // 229
	int v_angle; // 230
	int v_angle_y; // 231
	int v_angle_z; // 232
	int idealpitch; // 233
	int netname; // 234
	int enemy; // 235
	int flags; // 236
	int colormap; // 237
	int team; // 238
	int max_health; // 239
	int teleport_time; // 240
	int armortype; // 241
	int armorvalue; // 242
	int waterlevel; // 243
	int watertype; // 244
	int ideal_yaw; // 245
	int yaw_speed; // 246
	int aiment; // 247
	int goalentity; // 248
	int spawnflags; // 249
	int target; // 250
	int targetname; // 251
	int dmg_take; // 252
	int dmg_save; // 253
	int dmg_inflictor; // 254
	int owner; // 255
	int movedir; // 256
	int movedir_y; // 257
	int movedir_z; // 258
	int message; // 259
	int sounds; // 260
	int noise; // 261
	int noise1; // 262
	int noise2; // 263
	int noise3; // 264
	int _265[1];
	int ammocounter; // 266
	int _267[1];
	int v_viewangle; // 268
	int v_viewangle_y; // 269
	int _270[1];
	int model_scale; // 271
	int _272[2];
	int model_scale_origin; // 274
	int _275[2];
	int model_offset; // 277
	int _278[2];
	int vr_itemId; // 280
	int handtouch; // 281
	int vr_wpntouch; // 282
	int think2; // 283
	int nextthink2; // 284
	int weaponflags; // 285
	int weapon2; // 286
	int weaponmodel2; // 287
	int weaponframe2; // 288
	int weaponflags2; // 289
	int weaponinst; // 290
	int weaponinst2; // 291
	int holsterweaponinst0; // 292
	int holsterweaponinst1; // 293
	int holsterweaponinst2; // 294
	int holsterweaponinst3; // 295
	int holsterweaponinst4; // 296
	int holsterweaponinst5; // 297
	int wi_uid; // 298
	int wi_clip; // 299
	int weaponclipsize; // 300
	int weaponclipsize2; // 301
	int holsterweapon0; // 302
	int holsterweapon1; // 303
	int holsterweapon2; // 304
	int holsterweapon3; // 305
	int holsterweapon4; // 306
	int holsterweapon5; // 307
	int holsterweaponmodel0; // 308
	int holsterweaponmodel1; // 309
	int _310[1];
	int holsterweaponmodel3; // 311
	int holsterweaponmodel4; // 312
	int holsterweaponmodel5; // 313
	int holsterweaponflags0; // 314
	int holsterweaponflags1; // 315
	int holsterweaponflags2; // 316
	int holsterweaponflags3; // 317
	int holsterweaponflags4; // 318
	int holsterweaponflags5; // 319
	int offhand_hotspot; // 320
	int sawcord; // 321
	int vr_flatscreen; // 322
	int vr_prone; // 323
	int vr_movejump; // 324
	int vr_movewaterjump; // 325
	int vr_movewaterclimb; // 326
	int vr_botswing; // 327
	int vr_botswing_ph; // 328
	int vr_botparry; // 329
	int vr_botparry_at; // 330
	int vr_botparry_until; // 331
	int vr_botparry_next; // 332
	int vr_botparries; // 333
	int vr_botwindup; // 334
	int vr_botaim_err; // 335
	int _336[14];
	int vr_botreach_at; // 350
	int _351[4];
	int vr_bothand_rel; // 355
	int _356[2];
	int vr_botoffhand_rel; // 358
	int _359[6];
	int vr_movegrapple_at; // 365
	int _366[2];
	int vr_movegrapple_rope_x; // 368
	int _369[11];
	int handpos; // 380
	int _381[2];
	int handrot; // 383
	int _384[2];
	int handvel; // 386
	int _387[2];
	int handthrowvel; // 389
	int _390[3];
	int handavel; // 393
	int _394[2];
	int handthrowpos; // 396
	int _397[3];
	int handthrowflick; // 400
	int _401[2];
	int offhandpos; // 403
	int _404[2];
	int offhandrot; // 406
	int _407[2];
	int offhandvel; // 409
	int _410[2];
	int offhandthrowvel; // 412
	int _413[3];
	int offhandavel; // 416
	int _417[2];
	int offhandthrowpos; // 419
	int _420[3];
	int offhandthrowflick; // 423
	int _424[2];
	int headvel; // 426
	int _427[2];
	int headpos; // 429
	int _430[2];
	int muzzlepos; // 432
	int _433[2];
	int offmuzzlepos; // 435
	int _436[2];
	int loadportpos; // 438
	int _439[2];
	int offloadportpos; // 441
	int _442[2];
	int loadportaxis; // 444
	int _445[2];
	int offloadportaxis; // 447
	int _448[2];
	int loadportface; // 450
	int _451[2];
	int offloadportface; // 453
	int _454[2];
	int launchofs; // 456
	int _457[2];
	int offlaunchofs; // 459
	int _460[2];
	int magboxpos; // 462
	int _463[2];
	int magboxx; // 465
	int _466[2];
	int magboxy; // 468
	int _469[2];
	int magboxz; // 471
	int _472[2];
	int offmagboxpos; // 474
	int _475[2];
	int offmagboxx; // 477
	int _478[2];
	int offmagboxy; // 480
	int _481[2];
	int offmagboxz; // 483
	int _484[2];
	int ammopouchpos; // 486
	int _487[2];
	int ammopouchx; // 489
	int _490[2];
	int ammopouchy; // 492
	int _493[2];
	int ammopouchz; // 495
	int _496[2];
	int shotrot; // 498
	int _499[2];
	int offshotrot; // 501
	int _502[10];
	int vr_spin; // 512
	int _513[5];
	int vr_stick_ofs; // 518
	int _519[2];
	int vr_stick_ang; // 521
	int _522[2];
	int vr_stick_anchor; // 524
	int _525[3];
	int vr_stick_at; // 528
	int _529[2];
	int vr_stick_dir; // 531
	int _532[3];
	int vr_stick_vel; // 535
	int _536[2];
	int vr_stick_spin; // 538
	int _539[12];
	int vr_embed_armgap_x; // 551
	int _552[2];
	int vr_embed_armpast_x; // 554
	int _555[2];
	int vr_embed_armseenoff; // 557
	int _558[2];
	int vr_embed_armseenmain; // 560
	int _561[2];
	int vr_embed_armeye; // 563
	int _564[5];
	int vr_stick_lean; // 569
	int _570[46];
	float cVR_OffHand; // 616
	float TRUE_; // 617
	float VR_ATT_DAGGER_; // 618
	float QVR_HS_RIGHT_SHOULDER_HOLSTER_; // 619
	float FL_CLIENT_; // 620
	float QVR_VRBITS0_MAINHAND_PREVGRABBING_; // 621
	float FL_MONSTER_; // 622
	float QVR_VRBITS0_OFFHAND_RELOADING_; // 623
	float VR_HANDGUARD_MAIN_; // 624
	float QVR_VRBITS0_MAINHAND_RELOADING_; // 625
	float FL_ONGROUND_; // 626
	float QVR_VRBITS0_OFFHAND_RELOADFLICKING_; // 627
	float QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_; // 628
	float QVR_VRBITS0_MAINHAND_RELOADFLICKING_; // 629
	float QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_; // 630
	float QVR_VRBITS0_HANDSTRACKED_; // 631
	float FL_FORCEGRABBABLE_; // 632
	float QVR_HS_LEFT_SHOULDER_HOLSTER_; // 633
	float AID_LAVA_NAILS_; // 634
	float QVR_HS_RIGHT_HIP_HOLSTER_; // 635
	float AID_PLASMA_; // 636
	float QVR_HS_RIGHT_UPPER_HOLSTER_; // 637
	float MOVETYPE_BOUNCE_; // 638
	float IID_WETSUIT_; // 639
	float SPAWNFLAG_SF_SILENT_WAKEUP_; // 640
	float SPAWNFLAG_SF_AI_BBOX_CHECK_; // 641
	float QVR_VRBITS0_MAINHAND_BUSY_; // 642
	float QVR_VRBITS0_OFFHAND_SECONDARY_; // 643
	float QVR_VRBITS0_MAINHAND_SECONDARY_; // 644
	float QVR_VRBITS0_OFFHAND_PRIMARY_; // 645
	float QVR_VRBITS0_MAINHAND_PRIMARY_; // 646
	float IT_LASER_CANNON_; // 647
	float MGH_HORDE_SQUAD_CAT_ERROR_; // 648
	float CONTENT_SOLID_; // 649
	float CONTENT_WATER_; // 650
	float CONTENT_SLIME_; // 651
	float CONTENT_LAVA_; // 652
	float CONTENT_SKY_; // 653
	glm::vec3 VEC_ORIGIN_; // 654
	glm::vec3 VEC_HULL_MIN_; // 657
	glm::vec3 VEC_HULL_MAX_; // 660
	glm::vec3 VEC_HULL2_MIN_; // 663
	glm::vec3 VEC_HULL2_MAX_; // 666
	float IID_PLASMA_GUN_; // 669
	float IID_LAVA_SUPER_NAILGUN_; // 670
	float SVC_FOUNDSECRET_; // 671
	float IID_LAVA_NAILGUN_; // 672
	float SVC_KILLEDMONSTER_; // 673
	float IID_MULTI_ROCKET_; // 674
	float SVC_TEMPENTITY_; // 675
	float IID_EMPATHY_SHIELDS_; // 676
	float IID_HORN_OF_CONJURING_; // 677
	float movedist; // 678
	float gameover; // 679
	game::Str string_null; // 680
	int QVR_SOUND_AXHIT_VOICE_; // 681
	game::Ent activator; // 682
	game::Ent damage_attacker; // 683
	float framecount; // 684
	float skill; // 685
	float QVR_WPNFLAG_SSG_SPENT_; // 686
	float VR_GRAB_GRENADE_POUCH_; // 687
	float VR_GRAB_AMMO_POUCH_; // 688
	float QVR_PARTICLE_PRESET_CONTACTSPARKS_; // 689
	float QVR_PARTICLE_PRESET_BATTERYSMOKE_; // 690
	float ad_OGREFISH_FISHING; // 691
	float VR_MELEE_JUMP_; // 692
	float MGP_POISE_; // 693
	float VR_GUARD_NEAR_; // 694
	float IID_NAILS_; // 695
	float IID_ROCKETS_; // 696
	float IID_CELLS_; // 697
	int _698[1];
	float ad_RND_OFFSET; // 699
	float IID_LAVA_NAILS_; // 700
	float IID_PLASMA_AMMO_; // 701
	float IID_MULTI_ROCKETS_; // 702
	float IID_SHIELD_; // 703
	float IID_ANTIGRAV_; // 704
	float IID_EARTHQUAKE_; // 705
	float IID_V_SPHERE_; // 706
	float QVR_DECAL_MELEEMARK_; // 707
	float QVR_GORE_SMASH_; // 708
	float MG3_DEMON_DEATH1_; // 709
	float VR_BMT_FRAME_FIRE_; // 710
	int _711[1];
	float VR_MELEE_RIBS_; // 712
	int _713[1];
	float MG3_BASE_HEALTH_; // 714
	float ad_BMODTYPE_BRICK2; // 715
	float VR_DUMMY_TYPES_; // 716
	float MG3_DEMON_DEATH9_; // 717
	float MG3_HKNIGHT_DEATHB1_; // 718
	float ad_BMODTYPE_BRICK6; // 719
	float AR_NAV_NEAR_; // 720
	float ad_BMODTYPE_BRICK8; // 721
	float ad_CLIENT_CKEYSKIN4; // 722
	float IID_NAILPISTOL_; // 723
	float VR_MELEE_TIPJUMP_; // 724
	float IID_LAST_; // 725
	float vr_pellet_damage; // 726
	float vr_pellet_heavy_mult; // 727
	float vr_pellet_heavy_health; // 728
	int _729[1];
	float vr_pellet_last; // 730
	float vr_pellet_last_part; // 731
	game::Ent vr_pellet_last_ent; // 732
	float vr_tracer_hand; // 733
	glm::vec3 vr_tracer_from; // 734
	float VR_SHOVE_MINSPEED_; // 737
	float QVR_CFX_INTO_PROP_; // 738
	float QVR_CFX_INTO_CHAMBER_; // 739
	float QVR_CFX_INTO_HAND_; // 740
	float QVR_CFX_INTO_GUN_; // 741
	int _742[1];
	float item_taken; // 743
	int _744[11];
	int ITEM_NAME_SHELLS_; // 755
	int ITEM_NAME_SPIKES_; // 756
	int ITEM_NAME_ROCKETS_; // 757
	int ITEM_NAME_LAVA_SPIKES_; // 758
	int ITEM_NAME_MULTI_ROCKETS_; // 759
	int ITEM_NAME_PLASMA_; // 760
	int ITEM_NAME_CELLS_; // 761
	int ITEM_NAME_ARMOR1_; // 762
	int ITEM_NAME_ARMOR2_; // 763
	int ITEM_NAME_ARMORINV_; // 764
	int _765[41];
	int mangle; // 806
	int _807[4];
	int dest; // 811
	int _812[2];
	int dest1_x; // 814
	int _815[2];
	int dest2; // 817
	int _818[3];
	int delay; // 821
	int _822[8];
	int finaldest; // 830
	int _831[2];
	int finalangle; // 833
	int _834[2];
	int count; // 836
	int _837[1];
	int state; // 838
	int pos1; // 839
	int _840[2];
	int pos2; // 842
	int _843[2];
	int height; // 845
	int _846[12];
	int vr_pp_hit; // 858
	int _859[44];
	int mainhand_fgpulled; // 903
	int _904[4];
	float cVR_Forcegrab_AfterFoe; // 908
	int _909[7];
	int fg_origin; // 916
	int _917[2];
	int fg_angles; // 919
	int _920[5];
	float vr_grip_sticky_test; // 925
	int _926[17];
	int headbutt_max_vec; // 943
	int _944[4];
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
	int _1150[84];
	float QVR_WORNPACK_AT_; // 1234
	float QVR_ARMOR_PIECE_BONES_; // 1235
	int _1236[27];
	float HIT_NEAR_; // 1263
	int _1264[24];
	glm::vec3 vr_blow_a; // 1288
	glm::vec3 vr_blow_b; // 1291
	float vr_blow_more_x; // 1294
	int _1295[118];
	game::Ent vr_grab_made; // 1413
	int _1414[13];
	float vr_cvar_handles_bad; // 1427
	int _1428[1];
	float cvarh_deathmatch; // 1429
	float cvarh_developer; // 1430
	float cvarh_fraglimit; // 1431
	float cvarh_gamecfg; // 1432
	float cvarh_noexit; // 1433
	float cvarh_r_wateralpha; // 1434
	float cvarh_registered; // 1435
	float cvarh_samelevel; // 1436
	float cvarh_saved1; // 1437
	float cvarh_saved2; // 1438
	float cvarh_saved3; // 1439
	float cvarh_saved4; // 1440
	float cvarh_scratch1; // 1441
	float cvarh_scratch2; // 1442
	float cvarh_scratch3; // 1443
	float cvarh_scratch4; // 1444
	float cvarh_skill; // 1445
	float cvarh_sv_accelerate; // 1446
	float cvarh_sv_aim; // 1447
	float cvarh_sv_friction; // 1448
	float cvarh_sv_gravity; // 1449
	float cvarh_sv_maxspeed; // 1450
	float cvarh_sv_stopspeed; // 1451
	float cvarh_teamplay; // 1452
	float cvarh_temp1; // 1453
	float cvarh_timelimit; // 1454
	float cvarh_v_ipitch_level; // 1455
	float cvarh_v_iroll_level; // 1456
	float cvarh_v_iyaw_level; // 1457
	game::PrefHandle cvarh_vr_2h_handoff; // 1458
	float cvarh_vr_2h_spread_reduction; // 1459
	float cvarh_vr_2h_throw_velocity_mult; // 1460
	float cvarh_vr_ad_ammo_models; // 1461
	float cvarh_vr_ad_enemy_pellet_speed; // 1462
	float cvarh_vr_ad_everywhere; // 1463
	float cvarh_vr_ad_evil; // 1464
	float cvarh_vr_ad_healthvial_scale; // 1465
	float cvarh_vr_ad_mounted; // 1466
	float cvarh_vr_ad_mtest; // 1467
	float cvarh_vr_ad_pellet_damage; // 1468
	float cvarh_vr_ad_pellet_speed; // 1469
	float cvarh_vr_ad_pellet_spread; // 1470
	float cvarh_vr_ad_plasma_push; // 1471
	float cvarh_vr_ad_plasmagun_cell; // 1472
	float cvarh_vr_ad_plasmagun_speed; // 1473
	float cvarh_vr_ad_projectiles; // 1474
	float cvarh_vr_ad_resistance; // 1475
	float cvarh_vr_ad_rules; // 1476
	float cvarh_vr_ad_status; // 1477
	float cvarh_vr_ad_test; // 1478
	float cvarh_vr_ad_upgrades; // 1479
	float cvarh_vr_ad_widowmaker_handful; // 1480
	float cvarh_vr_ad_widowmaker_refire; // 1481
	float cvarh_vr_ad_widowmaker_shot_pellets; // 1482
	float cvarh_vr_ad_widowmaker_shot_volume; // 1483
	float cvarh_vr_ad_widowmaker_spin; // 1484
	float cvarh_vr_ad_widowmaker_spindown; // 1485
	float cvarh_vr_ad_widowmaker_spinup; // 1486
	float cvarh_vr_ad_widowmaker_tube; // 1487
	float cvarh_vr_adgun_bolt_fx; // 1488
	float cvarh_vr_adgun_crossbow_anim; // 1489
	float cvarh_vr_adgun_crossbow_speed; // 1490
	float cvarh_vr_adgun_drops; // 1491
	float cvarh_vr_adgun_fx_scorch; // 1492
	float cvarh_vr_adgun_hosecut; // 1493
	float cvarh_vr_adgun_hosecut_speed; // 1494
	float cvarh_vr_adgun_stream_alpha; // 1495
	float cvarh_vr_adgun_stream_fire; // 1496
	float cvarh_vr_adgun_tank_burst_burn; // 1497
	float cvarh_vr_adgun_tank_burst_damage; // 1498
	float cvarh_vr_adgun_tank_burst_poison; // 1499
	float cvarh_vr_adgun_tank_burst_poisontime; // 1500
	float cvarh_vr_adgun_tank_burst_radius; // 1501
	float cvarh_vr_adgun_tank_field_cloud; // 1502
	float cvarh_vr_adgun_tank_field_damage; // 1503
	float cvarh_vr_adgun_tank_field_flames; // 1504
	float cvarh_vr_adgun_tank_field_models; // 1505
	float cvarh_vr_adgun_tank_field_radius; // 1506
	float cvarh_vr_adgun_tank_field_smoke; // 1507
	float cvarh_vr_adgun_tank_field_spread; // 1508
	float cvarh_vr_adgun_tank_field_time; // 1509
	float cvarh_vr_adgun_tank_health; // 1510
	float cvarh_vr_adgun_tank_mass; // 1511
	float cvarh_vr_adgun_tank_rope; // 1512
	float cvarh_vr_adgun_tank_world; // 1513
	float cvarh_vr_adgun_tank_worn; // 1514
	float cvarh_vr_adgun_tank_worn_back; // 1515
	float cvarh_vr_adgun_tank_worn_side; // 1516
	float cvarh_vr_adknight_bolt_scale; // 1517
	float cvarh_vr_admelee_drops; // 1518
	float cvarh_vr_admelee_heavy_1h; // 1519
	float cvarh_vr_admelee_heavy_damage; // 1520
	float cvarh_vr_admelee_heavy_speed; // 1521
	float cvarh_vr_admelee_heavy_stamina; // 1522
	float cvarh_vr_admelee_sword_damage; // 1523
	float cvarh_vr_agarmor_beasts; // 1524
	float cvarh_vr_agarmor_block_cuts; // 1525
	float cvarh_vr_agarmor_debris_time; // 1526
	float cvarh_vr_agarmor_debug; // 1527
	float cvarh_vr_agarmor_helmet_head; // 1528
	float cvarh_vr_agarmor_impulse; // 1529
	float cvarh_vr_agarmor_pool_dog; // 1530
	float cvarh_vr_agarmor_pool_fiend; // 1531
	float cvarh_vr_agarmor_pool_ogre; // 1532
	float cvarh_vr_agarmor_pool_scrag; // 1533
	float cvarh_vr_agarmor_rule; // 1534
	float cvarh_vr_agarmor_skill0; // 1535
	float cvarh_vr_agarmor_skill0_pieces; // 1536
	float cvarh_vr_agarmor_skill0_type; // 1537
	float cvarh_vr_agarmor_skill1; // 1538
	float cvarh_vr_agarmor_skill1_pieces; // 1539
	float cvarh_vr_agarmor_skill1_type; // 1540
	float cvarh_vr_agarmor_skill2; // 1541
	float cvarh_vr_agarmor_skill2_pieces; // 1542
	float cvarh_vr_agarmor_skill2_type; // 1543
	float cvarh_vr_agarmor_skill3; // 1544
	float cvarh_vr_agarmor_skill3_pieces; // 1545
	float cvarh_vr_agarmor_skill3_type; // 1546
	float cvarh_vr_agarmor_split; // 1547
	float cvarh_vr_agarmor_split_impulse; // 1548
	float cvarh_vr_agarmor_test; // 1549
	float cvarh_vr_agarms_shoulder; // 1550
	float cvarh_vr_agdknight; // 1551
	float cvarh_vr_agdknight_cast_cooldown; // 1552
	float cvarh_vr_agknight; // 1553
	float cvarh_vr_agknight_ranged_pickup; // 1554
	float cvarh_vr_aglegs; // 1555
	float cvarh_vr_agrunt_ai_accuracy; // 1556
	float cvarh_vr_agrunt_ai_aggression; // 1557
	float cvarh_vr_agrunt_ai_firerate; // 1558
	float cvarh_vr_agrunt_ai_reaction; // 1559
	float cvarh_vr_agrunt_ai_retreat; // 1560
	float cvarh_vr_agrunt_ai_skill; // 1561
	float cvarh_vr_agrunt_aim_error; // 1562
	float cvarh_vr_agrunt_aim_exposed; // 1563
	float cvarh_vr_agrunt_aim_exposed_hold; // 1564
	float cvarh_vr_agrunt_aim_exposed_show; // 1565
	float cvarh_vr_agrunt_aim_twist; // 1566
	float cvarh_vr_agrunt_armor_crack_attn; // 1567
	float cvarh_vr_agrunt_armor_crack_volume; // 1568
	float cvarh_vr_agrunt_atk_stand; // 1569
	float cvarh_vr_agrunt_bayonet_chance_easy; // 1570
	float cvarh_vr_agrunt_bayonet_chance_hard; // 1571
	float cvarh_vr_agrunt_bayonet_chance_nm; // 1572
	float cvarh_vr_agrunt_bayonet_chance_normal; // 1573
	float cvarh_vr_agrunt_blade_arm; // 1574
	float cvarh_vr_agrunt_blade_fx; // 1575
	float cvarh_vr_agrunt_blade_hand_zone; // 1576
	float cvarh_vr_agrunt_blade_least; // 1577
	float cvarh_vr_agrunt_blade_stagger_speed; // 1578
	float cvarh_vr_agrunt_blade_stagger_time; // 1579
	float cvarh_vr_agrunt_blast_safe; // 1580
	float cvarh_vr_agrunt_damage_scale; // 1581
	float cvarh_vr_agrunt_dazzle; // 1582
	float cvarh_vr_agrunt_dazzle_bend; // 1583
	float cvarh_vr_agrunt_dazzle_build; // 1584
	float cvarh_vr_agrunt_dazzle_cone; // 1585
	float cvarh_vr_agrunt_dazzle_dark; // 1586
	float cvarh_vr_agrunt_dazzle_dual; // 1587
	float cvarh_vr_agrunt_dazzle_elbow; // 1588
	float cvarh_vr_agrunt_dazzle_face_fwd; // 1589
	float cvarh_vr_agrunt_dazzle_face_left; // 1590
	float cvarh_vr_agrunt_dazzle_face_up; // 1591
	float cvarh_vr_agrunt_dazzle_fade; // 1592
	float cvarh_vr_agrunt_dazzle_near; // 1593
	float cvarh_vr_agrunt_dazzle_pose; // 1594
	float cvarh_vr_agrunt_dazzle_range; // 1595
	float cvarh_vr_agrunt_dazzle_spread; // 1596
	float cvarh_vr_agrunt_dazzle_threshold; // 1597
	float cvarh_vr_agrunt_debug; // 1598
	float cvarh_vr_agrunt_disarm; // 1599
	float cvarh_vr_agrunt_disarm_damage; // 1600
	float cvarh_vr_agrunt_disarm_deliberate; // 1601
	float cvarh_vr_agrunt_disarm_stagger; // 1602
	float cvarh_vr_agrunt_disarm_swing; // 1603
	float cvarh_vr_agrunt_disarm_throw; // 1604
	float cvarh_vr_agrunt_disarm_yank; // 1605
	float cvarh_vr_agrunt_down_swing; // 1606
	float cvarh_vr_agrunt_dual_chance; // 1607
	float cvarh_vr_agrunt_dual_penalty; // 1608
	float cvarh_vr_agrunt_dual_pickup; // 1609
	float cvarh_vr_agrunt_fall_drop; // 1610
	float cvarh_vr_agrunt_fall_impact_held; // 1611
	float cvarh_vr_agrunt_fall_impact_reach; // 1612
	float cvarh_vr_agrunt_fall_impact_speed; // 1613
	float cvarh_vr_agrunt_fall_impact_time; // 1614
	float cvarh_vr_agrunt_fall_impact_window; // 1615
	float cvarh_vr_agrunt_fall_keep; // 1616
	float cvarh_vr_agrunt_fall_keep_impact; // 1617
	float cvarh_vr_agrunt_flaregun; // 1618
	float cvarh_vr_agrunt_freeze; // 1619
	float cvarh_vr_agrunt_friendly_care; // 1620
	float cvarh_vr_agrunt_friendly_giveup; // 1621
	float cvarh_vr_agrunt_grab_gap; // 1622
	float cvarh_vr_agrunt_grab_leniency; // 1623
	float cvarh_vr_agrunt_grab_slack; // 1624
	float cvarh_vr_agrunt_grab_speed; // 1625
	float cvarh_vr_agrunt_guard_holdfire; // 1626
	float cvarh_vr_agrunt_melee_dmg_axe; // 1627
	float cvarh_vr_agrunt_melee_dmg_bayonet; // 1628
	float cvarh_vr_agrunt_melee_dmg_chainsaw; // 1629
	float cvarh_vr_agrunt_melee_dmg_fist; // 1630
	float cvarh_vr_agrunt_melee_dmg_gunbutt; // 1631
	float cvarh_vr_agrunt_melee_dmg_hammer; // 1632
	float cvarh_vr_agrunt_melee_dmg_sword; // 1633
	float cvarh_vr_agrunt_melee_speed; // 1634
	float cvarh_vr_agrunt_mspace; // 1635
	float cvarh_vr_agrunt_mspace_max; // 1636
	float cvarh_vr_agrunt_mspace_min; // 1637
	float cvarh_vr_agrunt_mspace_reach; // 1638
	float cvarh_vr_agrunt_mspace_speed; // 1639
	float cvarh_vr_agrunt_parry; // 1640
	float cvarh_vr_agrunt_parry_chance; // 1641
	float cvarh_vr_agrunt_parry_cost; // 1642
	float cvarh_vr_agrunt_parry_count; // 1643
	float cvarh_vr_agrunt_parry_damage; // 1644
	float cvarh_vr_agrunt_parry_disarm; // 1645
	float cvarh_vr_agrunt_parry_react; // 1646
	float cvarh_vr_agrunt_parry_react_rand; // 1647
	float cvarh_vr_agrunt_parry_recover; // 1648
	float cvarh_vr_agrunt_parry_strikes_only; // 1649
	float cvarh_vr_agrunt_pcat_fist_chance; // 1650
	float cvarh_vr_agrunt_pcat_fist_delay; // 1651
	float cvarh_vr_agrunt_pcat_fist_guard; // 1652
	float cvarh_vr_agrunt_pcat_fist_pre; // 1653
	float cvarh_vr_agrunt_pcat_fist_range; // 1654
	float cvarh_vr_agrunt_pcat_fist_windup; // 1655
	float cvarh_vr_agrunt_pcat_gun_chance; // 1656
	float cvarh_vr_agrunt_pcat_gun_delay; // 1657
	float cvarh_vr_agrunt_pcat_gun_guard; // 1658
	float cvarh_vr_agrunt_pcat_gun_pre; // 1659
	float cvarh_vr_agrunt_pcat_gun_range; // 1660
	float cvarh_vr_agrunt_pcat_gun_windup; // 1661
	float cvarh_vr_agrunt_pcat_melee_chance; // 1662
	float cvarh_vr_agrunt_pcat_melee_delay; // 1663
	float cvarh_vr_agrunt_pcat_melee_guard; // 1664
	float cvarh_vr_agrunt_pcat_melee_pre; // 1665
	float cvarh_vr_agrunt_pcat_melee_range; // 1666
	float cvarh_vr_agrunt_pcat_melee_windup; // 1667
	float cvarh_vr_agrunt_pcat_prop_chance; // 1668
	float cvarh_vr_agrunt_pcat_prop_delay; // 1669
	float cvarh_vr_agrunt_pcat_prop_guard; // 1670
	float cvarh_vr_agrunt_pcat_prop_pre; // 1671
	float cvarh_vr_agrunt_pcat_prop_range; // 1672
	float cvarh_vr_agrunt_pcat_prop_windup; // 1673
	float cvarh_vr_agrunt_pose_lod; // 1674
	float cvarh_vr_agrunt_pose_lod_frames; // 1675
	float cvarh_vr_agrunt_pose_lod_near; // 1676
	float cvarh_vr_agrunt_preparry; // 1677
	float cvarh_vr_agrunt_preparry_chance; // 1678
	float cvarh_vr_agrunt_preparry_delay_max; // 1679
	float cvarh_vr_agrunt_preparry_delay_min; // 1680
	float cvarh_vr_agrunt_preparry_guard_max; // 1681
	float cvarh_vr_agrunt_preparry_guard_min; // 1682
	float cvarh_vr_agrunt_preparry_interval; // 1683
	float cvarh_vr_agrunt_preparry_melee; // 1684
	float cvarh_vr_agrunt_preparry_range; // 1685
	float cvarh_vr_agrunt_preparry_recover_max; // 1686
	float cvarh_vr_agrunt_preparry_recover_min; // 1687
	float cvarh_vr_agrunt_preparry_shove; // 1688
	float cvarh_vr_agrunt_ragfire; // 1689
	float cvarh_vr_agrunt_ragfire_aim; // 1690
	float cvarh_vr_agrunt_ragfire_cone; // 1691
	float cvarh_vr_agrunt_ragfire_error; // 1692
	float cvarh_vr_agrunt_ragfire_head; // 1693
	float cvarh_vr_agrunt_ragfire_held; // 1694
	float cvarh_vr_agrunt_ragfire_rate; // 1695
	int _1696[1];
	float cvarh_vr_agrunt_ragfire_steer; // 1697
	float cvarh_vr_agrunt_ragfire_wrist; // 1698
	float cvarh_vr_agrunt_ragweapon_check; // 1699
	float cvarh_vr_agrunt_range; // 1700
	float cvarh_vr_agrunt_range_scale; // 1701
	float cvarh_vr_agrunt_range_walkfire; // 1702
	float cvarh_vr_agrunt_react_parry; // 1703
	float cvarh_vr_agrunt_rearm; // 1704
	float cvarh_vr_agrunt_rearm_idle; // 1705
	float cvarh_vr_agrunt_rearm_punch; // 1706
	float cvarh_vr_agrunt_rearm_range; // 1707
	float cvarh_vr_agrunt_reload_ssg; // 1708
	float cvarh_vr_agrunt_reload_time; // 1709
	float cvarh_vr_agrunt_repl; // 1710
	float cvarh_vr_agrunt_repl_ad; // 1711
	float cvarh_vr_agrunt_repl_common; // 1712
	float cvarh_vr_agrunt_repl_crossbow; // 1713
	float cvarh_vr_agrunt_repl_dguard; // 1714
	float cvarh_vr_agrunt_repl_dual; // 1715
	float cvarh_vr_agrunt_repl_gunaxe; // 1716
	float cvarh_vr_agrunt_repl_id; // 1717
	float cvarh_vr_agrunt_repl_mp; // 1718
	float cvarh_vr_agrunt_repl_rare; // 1719
	float cvarh_vr_agrunt_repl_rare_map; // 1720
	float cvarh_vr_agrunt_repl_seed; // 1721
	float cvarh_vr_agrunt_repl_skill0; // 1722
	float cvarh_vr_agrunt_repl_skill1; // 1723
	float cvarh_vr_agrunt_repl_skill2; // 1724
	float cvarh_vr_agrunt_repl_skill3; // 1725
	float cvarh_vr_agrunt_repl_uncommon; // 1726
	float cvarh_vr_agrunt_repl_variants; // 1727
	float cvarh_vr_agrunt_reserve; // 1728
	float cvarh_vr_agrunt_saw_drop_running; // 1729
	float cvarh_vr_agrunt_saw_start; // 1730
	float cvarh_vr_agrunt_second_combat_range; // 1731
	float cvarh_vr_agrunt_second_combat_time; // 1732
	float cvarh_vr_agrunt_second_range; // 1733
	float cvarh_vr_agrunt_second_reach; // 1734
	float cvarh_vr_agrunt_second_time; // 1735
	float cvarh_vr_agrunt_seek_shun; // 1736
	float cvarh_vr_agrunt_seek_timeout; // 1737
	float cvarh_vr_agrunt_shot_drawn; // 1738
	float cvarh_vr_agrunt_shotdisarm; // 1739
	float cvarh_vr_agrunt_shotdisarm_block; // 1740
	float cvarh_vr_agrunt_shotdisarm_chance; // 1741
	float cvarh_vr_agrunt_shotdisarm_chance_scale; // 1742
	float cvarh_vr_agrunt_shotdisarm_cooldown; // 1743
	float cvarh_vr_agrunt_shotdisarm_damage; // 1744
	float cvarh_vr_agrunt_shotdisarm_debug; // 1745
	float cvarh_vr_agrunt_shotdisarm_hand_w; // 1746
	float cvarh_vr_agrunt_shotdisarm_near; // 1747
	float cvarh_vr_agrunt_shotdisarm_parts; // 1748
	float cvarh_vr_agrunt_shotdisarm_proj; // 1749
	float cvarh_vr_agrunt_shotdisarm_proj_chance; // 1750
	float cvarh_vr_agrunt_shotdisarm_proj_max; // 1751
	float cvarh_vr_agrunt_shotdisarm_proj_near; // 1752
	float cvarh_vr_agrunt_shotdisarm_proj_ref; // 1753
	float cvarh_vr_agrunt_shotdisarm_w_blast; // 1754
	float cvarh_vr_agrunt_shotdisarm_w_lightning; // 1755
	float cvarh_vr_agrunt_shotdisarm_w_nail; // 1756
	float cvarh_vr_agrunt_shotdisarm_w_pellet; // 1757
	float cvarh_vr_agrunt_shotdisarm_w_splash; // 1758
	float cvarh_vr_agrunt_shotdisarm_weapon_w; // 1759
	float cvarh_vr_agrunt_shotdisarm_window; // 1760
	float cvarh_vr_agrunt_shove; // 1761
	float cvarh_vr_agrunt_shove_close; // 1762
	float cvarh_vr_agrunt_speed; // 1763
	float cvarh_vr_agrunt_speed_back; // 1764
	float cvarh_vr_agrunt_speed_strafe; // 1765
	float cvarh_vr_agrunt_strafe_lean; // 1766
	float cvarh_vr_agrunt_strafe_turn; // 1767
	float cvarh_vr_agrunt_strike_beat; // 1768
	float cvarh_vr_agrunt_strike_broad; // 1769
	float cvarh_vr_agrunt_strike_demo; // 1770
	float cvarh_vr_agrunt_strike_precise; // 1771
	float cvarh_vr_agrunt_strike_precise_mult; // 1772
	float cvarh_vr_agrunt_strike_raised; // 1773
	float cvarh_vr_agrunt_strike_shoulder; // 1774
	float cvarh_vr_agrunt_strike_torso; // 1775
	float cvarh_vr_agrunt_take_bend; // 1776
	float cvarh_vr_agrunt_take_bend_kneel; // 1777
	float cvarh_vr_agrunt_taunt; // 1778
	float cvarh_vr_agrunt_test; // 1779
	float cvarh_vr_agrunt_test_from; // 1780
	float cvarh_vr_agrunt_test_kind; // 1781
	int _1782[1];
	float cvarh_vr_agrunt_think_lod_frames; // 1783
	float cvarh_vr_agrunt_thrust_back_t; // 1784
	float cvarh_vr_agrunt_thrust_draw_t; // 1785
	float cvarh_vr_agrunt_thrust_drive_t; // 1786
	float cvarh_vr_agrunt_thrust_hit; // 1787
	float cvarh_vr_agrunt_thrust_hold_t; // 1788
	float cvarh_vr_agrunt_thrust_keep; // 1789
	float cvarh_vr_agrunt_thrust_step_draw; // 1790
	float cvarh_vr_agrunt_thrust_step_drive; // 1791
	float cvarh_vr_agrunt_tug; // 1792
	float cvarh_vr_agrunt_tug_break_force; // 1793
	float cvarh_vr_agrunt_tug_break_impulse; // 1794
	float cvarh_vr_agrunt_tug_downed_scale; // 1795
	float cvarh_vr_agrunt_tug_flail; // 1796
	float cvarh_vr_agrunt_tug_hand_channel; // 1797
	float cvarh_vr_agrunt_tug_hand_gap; // 1798
	float cvarh_vr_agrunt_tug_hand_index; // 1799
	float cvarh_vr_agrunt_tug_hand_palm; // 1800
	float cvarh_vr_agrunt_tug_hand_reach; // 1801
	float cvarh_vr_agrunt_tug_hold_max; // 1802
	float cvarh_vr_agrunt_tug_hurt; // 1803
	float cvarh_vr_agrunt_tug_hurt_ease; // 1804
	float cvarh_vr_agrunt_tug_ik_stretch; // 1805
	float cvarh_vr_agrunt_tug_let_go; // 1806
	float cvarh_vr_agrunt_tug_measure; // 1807
	float cvarh_vr_agrunt_tug_pull_force; // 1808
	float cvarh_vr_agrunt_tug_pull_time; // 1809
	float cvarh_vr_agrunt_tug_second_grab; // 1810
	float cvarh_vr_agrunt_tug_snap; // 1811
	float cvarh_vr_agrunt_tug_stiffness; // 1812
	float cvarh_vr_agrunt_tug_strength; // 1813
	float cvarh_vr_agrunt_tug_strike; // 1814
	float cvarh_vr_agrunt_tug_strike_swing; // 1815
	float cvarh_vr_agrunt_tug_sway; // 1816
	float cvarh_vr_agrunt_tug_two_hand_ease; // 1817
	float cvarh_vr_agrunt_tug_two_hand_mult; // 1818
	float cvarh_vr_agrunt_tug_won_stumble; // 1819
	float cvarh_vr_agrunt_upper; // 1820
	float cvarh_vr_agrunt_vol_blow; // 1821
	float cvarh_vr_agrunt_vol_shot_hand; // 1822
	float cvarh_vr_agrunt_vol_shot_weapon; // 1823
	float cvarh_vr_agrunt_vol_strike; // 1824
	float cvarh_vr_agrunt_w_adcenturion; // 1825
	float cvarh_vr_agrunt_w_adcrossbow; // 1826
	float cvarh_vr_agrunt_w_addefender; // 1827
	float cvarh_vr_agrunt_w_adfumigator; // 1828
	float cvarh_vr_agrunt_w_adgrenade; // 1829
	float cvarh_vr_agrunt_w_adheavy; // 1830
	float cvarh_vr_agrunt_w_adplasma; // 1831
	float cvarh_vr_agrunt_w_adpyro; // 1832
	float cvarh_vr_agrunt_w_adrocket; // 1833
	float cvarh_vr_agrunt_w_adsword; // 1834
	float cvarh_vr_agrunt_w_axe; // 1835
	float cvarh_vr_agrunt_w_chainsaw; // 1836
	float cvarh_vr_agrunt_w_crowbar; // 1837
	float cvarh_vr_agrunt_w_dagger; // 1838
	float cvarh_vr_agrunt_w_dprince; // 1839
	float cvarh_vr_agrunt_w_enfrifle; // 1840
	float cvarh_vr_agrunt_w_fists; // 1841
	float cvarh_vr_agrunt_w_gl; // 1842
	float cvarh_vr_agrunt_w_gruntgun; // 1843
	float cvarh_vr_agrunt_w_judge; // 1844
	float cvarh_vr_agrunt_w_justice; // 1845
	float cvarh_vr_agrunt_w_lg; // 1846
	float cvarh_vr_agrunt_w_nailgun; // 1847
	float cvarh_vr_agrunt_w_nailpistol; // 1848
	float cvarh_vr_agrunt_w_packs; // 1849
	float cvarh_vr_agrunt_w_phantom; // 1850
	float cvarh_vr_agrunt_w_plasmagun; // 1851
	float cvarh_vr_agrunt_w_revolver; // 1852
	float cvarh_vr_agrunt_w_rl; // 1853
	float cvarh_vr_agrunt_w_shadowaxe; // 1854
	float cvarh_vr_agrunt_w_shotgun; // 1855
	float cvarh_vr_agrunt_w_sng; // 1856
	float cvarh_vr_agrunt_w_ssg; // 1857
	float cvarh_vr_agrunt_w_sword; // 1858
	float cvarh_vr_agrunt_w_widowmaker; // 1859
	float cvarh_vr_agrunt_weapon_undrawn; // 1860
	float cvarh_vr_agrunt_windup_ahead; // 1861
	float cvarh_vr_agrunt_windup_back; // 1862
	float cvarh_vr_agrunt_windup_chance; // 1863
	float cvarh_vr_agrunt_windup_delay_max; // 1864
	float cvarh_vr_agrunt_windup_delay_min; // 1865
	float cvarh_vr_agrunt_windup_guard_max; // 1866
	float cvarh_vr_agrunt_windup_guard_min; // 1867
	float cvarh_vr_agrunt_windup_high; // 1868
	float cvarh_vr_agrunt_windup_low; // 1869
	float cvarh_vr_agrunt_windup_parry; // 1870
	float cvarh_vr_agrunt_windup_range; // 1871
	float cvarh_vr_agrunt_windup_read; // 1872
	float cvarh_vr_agrunt_windup_rearm; // 1873
	float cvarh_vr_agrunt_windup_recover_max; // 1874
	float cvarh_vr_agrunt_windup_recover_min; // 1875
	float cvarh_vr_agrunt_windup_side; // 1876
	float cvarh_vr_agtune_test; // 1877
	float cvarh_vr_ai_enhanced; // 1878
	float cvarh_vr_ai_prop_push; // 1879
	float cvarh_vr_ai_props; // 1880
	float cvarh_vr_air_supply; // 1881
	float cvarh_vr_ammo_color_debug; // 1882
	float cvarh_vr_ammo_color_seen; // 1883
	float cvarh_vr_ammo_color_seen2; // 1884
	float cvarh_vr_ammo_color_seen3; // 1885
	float cvarh_vr_ammo_color_seen4; // 1886
	float cvarh_vr_ammo_color_warn; // 1887
	game::PrefHandle cvarh_vr_ammo_pouch_mags_max; // 1888
	game::PrefHandle cvarh_vr_ammo_switch_empty_hand; // 1889
	float cvarh_vr_ammobox_drops; // 1890
	float cvarh_vr_ammobox_drops_chance_mult; // 1891
	float cvarh_vr_ammocolor_test; // 1892
	float cvarh_vr_arena; // 1893
	float cvarh_vr_arena_alive_cap; // 1894
	float cvarh_vr_arena_alive_grow; // 1895
	float cvarh_vr_arena_alive_max; // 1896
	float cvarh_vr_arena_armor_every; // 1897
	float cvarh_vr_arena_banners; // 1898
	float cvarh_vr_arena_boss_every; // 1899
	float cvarh_vr_arena_boss_health; // 1900
	float cvarh_vr_arena_burst; // 1901
	float cvarh_vr_arena_corpse_fade; // 1902
	float cvarh_vr_arena_corpse_max; // 1903
	float cvarh_vr_arena_countdown; // 1904
	float cvarh_vr_arena_countdown_sound; // 1905
	float cvarh_vr_arena_director; // 1906
	float cvarh_vr_arena_foe_armor; // 1907
	float cvarh_vr_arena_foe_armor_from; // 1908
	float cvarh_vr_arena_foe_armor_scale; // 1909
	float cvarh_vr_arena_goto; // 1910
	float cvarh_vr_arena_gun_max; // 1911
	float cvarh_vr_arena_item_waves; // 1912
	float cvarh_vr_arena_max_alive; // 1913
	float cvarh_vr_arena_medkits_after; // 1914
	float cvarh_vr_arena_nav; // 1915
	float cvarh_vr_arena_perk_count; // 1916
	float cvarh_vr_arena_perks; // 1917
	float cvarh_vr_arena_perks_test; // 1918
	float cvarh_vr_arena_quick_kill; // 1919
	float cvarh_vr_arena_scatter; // 1920
	float cvarh_vr_arena_score_kill; // 1921
	float cvarh_vr_arena_seed; // 1922
	float cvarh_vr_arena_shards; // 1923
	float cvarh_vr_arena_skill_impact; // 1924
	float cvarh_vr_arena_spawn_gap; // 1925
	float cvarh_vr_arena_test; // 1926
	float cvarh_vr_arena_theme_banner; // 1927
	float cvarh_vr_arena_wave_rest; // 1928
	float cvarh_vr_arena_wave_size; // 1929
	float cvarh_vr_arena_xray; // 1930
	float cvarh_vr_arena_xray_left; // 1931
	float cvarh_vr_arena_xray_shown; // 1932
	float cvarh_vr_armor_scale; // 1933
	float cvarh_vr_armor_wear; // 1934
	float cvarh_vr_armoredfoes_chance; // 1935
	float cvarh_vr_armourstudio_anim; // 1936
	float cvarh_vr_attach_daggers; // 1937
	float cvarh_vr_attach_probe_drawn; // 1938
	float cvarh_vr_attach_probe_x; // 1939
	float cvarh_vr_attach_probe_y; // 1940
	float cvarh_vr_attach_probe_z; // 1941
	float cvarh_vr_attach_pull_button; // 1942
	float cvarh_vr_attach_pull_radius; // 1943
	float cvarh_vr_attach_snap_angle; // 1944
	float cvarh_vr_attach_snap_radius; // 1945
	float cvarh_vr_axestick; // 1946
	float cvarh_vr_axestick_bleed; // 1947
	float cvarh_vr_axestick_tug; // 1948
	float cvarh_vr_bash; // 1949
	float cvarh_vr_bash_damage; // 1950
	float cvarh_vr_bash_deflect_radius; // 1951
	float cvarh_vr_bash_deflect_window; // 1952
	float cvarh_vr_bash_push; // 1953
	float cvarh_vr_bash_sound; // 1954
	float cvarh_vr_bash_speed; // 1955
	float cvarh_vr_blood_tally; // 1956
	float cvarh_vr_blood_tally_drawn; // 1957
	float cvarh_vr_bot_aim_error; // 1958
	float cvarh_vr_bot_dual_wield; // 1959
	float cvarh_vr_bot_freeze; // 1960
	float cvarh_vr_bot_navmesh; // 1961
	float cvarh_vr_bot_navmesh_detour; // 1962
	float cvarh_vr_bot_navmesh_memory; // 1963
	float cvarh_vr_bot_navmesh_range; // 1964
	float cvarh_vr_bot_parry_chance; // 1965
	float cvarh_vr_bot_reaction; // 1966
	float cvarh_vr_bot_swing_windup; // 1967
	float cvarh_vr_box3d_hand_mass; // 1968
	float cvarh_vr_box3d_hand_props; // 1969
	float cvarh_vr_box3d_hand_push; // 1970
	float cvarh_vr_box3d_player_radius; // 1971
	float cvarh_vr_box3d_press_back; // 1972
	float cvarh_vr_box3d_weapon_arm_mass; // 1973
	float cvarh_vr_box3d_weapon_push; // 1974
	float cvarh_vr_burn_blast; // 1975
	float cvarh_vr_burn_blast_flesh; // 1976
	float cvarh_vr_burn_corpse_damage; // 1977
	float cvarh_vr_burn_corpse_time; // 1978
	float cvarh_vr_burn_corpses; // 1979
	float cvarh_vr_burn_crate_break; // 1980
	float cvarh_vr_burn_crate_char; // 1981
	float cvarh_vr_burn_crate_flame_size; // 1982
	float cvarh_vr_burn_crate_flames; // 1983
	float cvarh_vr_burn_crate_gap; // 1984
	float cvarh_vr_burn_crate_spread; // 1985
	float cvarh_vr_burn_crate_time; // 1986
	float cvarh_vr_burn_crates; // 1987
	float cvarh_vr_burn_damage; // 1988
	float cvarh_vr_burn_drop; // 1989
	float cvarh_vr_burn_drop_time; // 1990
	float cvarh_vr_burn_flame_size; // 1991
	float cvarh_vr_burn_flame_small; // 1992
	float cvarh_vr_burn_flame_tilt; // 1993
	float cvarh_vr_burn_flames; // 1994
	float cvarh_vr_burn_flames_max; // 1995
	float cvarh_vr_burn_flesh_catch; // 1996
	float cvarh_vr_burn_lava; // 1997
	float cvarh_vr_burn_lava_bodies; // 1998
	float cvarh_vr_burn_lava_gib; // 1999
	float cvarh_vr_burn_lava_nails; // 2000
	float cvarh_vr_burn_lava_player; // 2001
	float cvarh_vr_burn_map_monsters; // 2002
	float cvarh_vr_burn_nail_burning; // 2003
	float cvarh_vr_burn_nail_convert; // 2004
	float cvarh_vr_burn_nail_reach; // 2005
	float cvarh_vr_burn_nail_sound; // 2006
	float cvarh_vr_burn_piece_flame_size; // 2007
	float cvarh_vr_burn_piece_flames; // 2008
	float cvarh_vr_burn_piece_gap; // 2009
	float cvarh_vr_burn_piece_time; // 2010
	float cvarh_vr_burn_pieces; // 2011
	float cvarh_vr_burn_self; // 2012
	float cvarh_vr_burn_self_haptic; // 2013
	float cvarh_vr_burn_self_time; // 2014
	float cvarh_vr_burn_sound; // 2015
	float cvarh_vr_burn_sound_max; // 2016
	float cvarh_vr_burn_spread; // 2017
	float cvarh_vr_burn_test; // 2018
	float cvarh_vr_burn_time; // 2019
	float cvarh_vr_burn_touch; // 2020
	float cvarh_vr_burn_water_douse; // 2021
	float cvarh_vr_burnmark_test; // 2022
	float cvarh_vr_button_prop; // 2023
	float cvarh_vr_button_prop_reach; // 2024
	float cvarh_vr_button_throw; // 2025
	float cvarh_vr_button_throw_speed; // 2026
	float cvarh_vr_button_weapon_reach; // 2027
	float cvarh_vr_campaign; // 2028
	float cvarh_vr_carry; // 2029
	float cvarh_vr_carry_autocollect; // 2030
	float cvarh_vr_carry_full_cue; // 2031
	float cvarh_vr_carry_melee_mult; // 2032
	float cvarh_vr_carry_nudge; // 2033
	float cvarh_vr_carry_slam; // 2034
	float cvarh_vr_carry_slam_damage; // 2035
	float cvarh_vr_carry_slam_height; // 2036
	float cvarh_vr_carry_slam_speed; // 2037
	float cvarh_vr_carry_slam_window; // 2038
	float cvarh_vr_carry_take; // 2039
	float cvarh_vr_carry_throw_damage; // 2040
	float cvarh_vr_carry_throw_mult; // 2041
	float cvarh_vr_carry_two_hands; // 2042
	float cvarh_vr_carry_two_hands_solid; // 2043
	game::PrefHandle cvarh_vr_cellcord_hammer; // 2044
	game::PrefHandle cvarh_vr_cellcord_lance; // 2045
	game::PrefHandle cvarh_vr_cellcord_laser; // 2046
	game::PrefHandle cvarh_vr_cellcord_superaxe; // 2047
	float cvarh_vr_chainsaw_damage; // 2048
	float cvarh_vr_chainsaw_drop_fuel_min; // 2049
	float cvarh_vr_chainsaw_drop_run; // 2050
	float cvarh_vr_chainsaw_fail_pulls_max; // 2051
	float cvarh_vr_chainsaw_fail_pulls_min; // 2052
	float cvarh_vr_chainsaw_fuel_use; // 2053
	float cvarh_vr_chainsaw_idle_fuel_use; // 2054
	float cvarh_vr_chainsaw_shake_ground; // 2055
	float cvarh_vr_chainsaw_smoke; // 2056
	float cvarh_vr_chainsaw_start_chance; // 2057
	float cvarh_vr_cheat_ammo; // 2058
	float cvarh_vr_clash_cooldown; // 2059
	float cvarh_vr_clash_haptics; // 2060
	float cvarh_vr_clash_melee; // 2061
	float cvarh_vr_clash_ranged; // 2062
	float cvarh_vr_clash_sparks; // 2063
	float cvarh_vr_clash_speed; // 2064
	float cvarh_vr_clash_test; // 2065
	float cvarh_vr_clash_volume; // 2066
	int _2067[1];
	float cvarh_vr_climb_blast_letgo; // 2068
	float cvarh_vr_climb_ladders; // 2069
	float cvarh_vr_climb_stamina; // 2070
	float cvarh_vr_climb_stamina_rate; // 2071
	float cvarh_vr_continue_available; // 2072
	float cvarh_vr_corpse_dmg_bash; // 2073
	float cvarh_vr_corpse_dmg_blades; // 2074
	float cvarh_vr_corpse_dmg_blunt; // 2075
	float cvarh_vr_corpse_dmg_chainsaw; // 2076
	float cvarh_vr_corpse_dmg_explosions; // 2077
	float cvarh_vr_corpse_dmg_fire; // 2078
	float cvarh_vr_corpse_dmg_fists; // 2079
	float cvarh_vr_corpse_dmg_lightning; // 2080
	float cvarh_vr_corpse_dmg_nails; // 2081
	float cvarh_vr_corpse_dmg_other; // 2082
	float cvarh_vr_corpse_dmg_props; // 2083
	float cvarh_vr_corpse_dmg_shots; // 2084
	float cvarh_vr_corpse_dying; // 2085
	float cvarh_vr_corpse_gib; // 2086
	float cvarh_vr_corpse_gib_hit_min; // 2087
	float cvarh_vr_corpse_gib_overkill; // 2088
	float cvarh_vr_corpse_health_dog; // 2089
	float cvarh_vr_corpse_health_eel; // 2090
	float cvarh_vr_corpse_health_enforcer; // 2091
	float cvarh_vr_corpse_health_fiend; // 2092
	float cvarh_vr_corpse_health_fish; // 2093
	float cvarh_vr_corpse_health_gremlin; // 2094
	float cvarh_vr_corpse_health_grunt; // 2095
	float cvarh_vr_corpse_health_hellknight; // 2096
	float cvarh_vr_corpse_health_knight; // 2097
	float cvarh_vr_corpse_health_mult; // 2098
	float cvarh_vr_corpse_health_mummy; // 2099
	float cvarh_vr_corpse_health_ogre; // 2100
	float cvarh_vr_corpse_health_scourge; // 2101
	float cvarh_vr_corpse_health_scrag; // 2102
	float cvarh_vr_corpse_health_shambler; // 2103
	float cvarh_vr_corpse_health_vore; // 2104
	float cvarh_vr_corpse_health_zombie; // 2105
	float cvarh_vr_corpse_nogib; // 2106
	float cvarh_vr_corpse_placed; // 2107
	float cvarh_vr_corpse_placed_wake; // 2108
	float cvarh_vr_counter; // 2109
	float cvarh_vr_counter_damage; // 2110
	float cvarh_vr_counter_haptic; // 2111
	float cvarh_vr_counter_sound; // 2112
	float cvarh_vr_counter_window; // 2113
	float cvarh_vr_crate_ammo; // 2114
	float cvarh_vr_crate_break_volume; // 2115
	float cvarh_vr_crate_health; // 2116
	float cvarh_vr_crate_health_box; // 2117
	float cvarh_vr_crate_hit_volume; // 2118
	float cvarh_vr_crate_impact; // 2119
	float cvarh_vr_crate_item_pop; // 2120
	float cvarh_vr_crate_piece_impact; // 2121
	float cvarh_vr_crate_piece_max; // 2122
	float cvarh_vr_crate_piece_time; // 2123
	float cvarh_vr_crate_pieces; // 2124
	float cvarh_vr_crate_shield; // 2125
	float cvarh_vr_crate_sight; // 2126
	float cvarh_vr_crate_slam_throw_damage; // 2127
	float cvarh_vr_crate_slam_throw_speed; // 2128
	float cvarh_vr_crouch_height; // 2129
	float cvarh_vr_crouch_sight; // 2130
	float cvarh_vr_crouch_test; // 2131
	float cvarh_vr_crowbar_damage; // 2132
	float cvarh_vr_crush_test; // 2133
	float cvarh_vr_dagger_damage; // 2134
	float cvarh_vr_damage_self; // 2135
	float cvarh_vr_damage_to_enemies; // 2136
	float cvarh_vr_damage_to_player; // 2137
	float cvarh_vr_deadanim_test; // 2138
	float cvarh_vr_death_ragdoll_push; // 2139
	game::PrefHandle cvarh_vr_death_view; // 2140
	float cvarh_vr_debug_axestick; // 2141
	float cvarh_vr_debug_box3d; // 2142
	float cvarh_vr_debug_carry; // 2143
	float cvarh_vr_debug_chainsaw; // 2144
	float cvarh_vr_debug_crates; // 2145
	float cvarh_vr_debug_damage_numbers; // 2146
	float cvarh_vr_debug_deadanim; // 2147
	float cvarh_vr_debug_disarm; // 2148
	float cvarh_vr_debug_embed; // 2149
	float cvarh_vr_debug_grab; // 2150
	float cvarh_vr_debug_gunfx; // 2151
	float cvarh_vr_debug_hitzones; // 2152
	float cvarh_vr_debug_impacts; // 2153
	float cvarh_vr_debug_lift; // 2154
	float cvarh_vr_debug_lift_eye; // 2155
	float cvarh_vr_debug_lift_monster; // 2156
	float cvarh_vr_debug_lift_player; // 2157
	float cvarh_vr_debug_melee_blades; // 2158
	float cvarh_vr_debug_shots; // 2159
	float cvarh_vr_debug_spawn_toolgun; // 2160
	float cvarh_vr_debug_wallbuttons; // 2161
	float cvarh_vr_decap; // 2162
	float cvarh_vr_decap_chainsaw; // 2163
	float cvarh_vr_decap_chance_scale; // 2164
	float cvarh_vr_decap_corpses; // 2165
	float cvarh_vr_decap_fountain; // 2166
	float cvarh_vr_decap_head_share; // 2167
	float cvarh_vr_decap_head_size; // 2168
	float cvarh_vr_decap_lightning; // 2169
	float cvarh_vr_decap_neck; // 2170
	float cvarh_vr_decap_pop_always_range; // 2171
	float cvarh_vr_decap_pop_body_speed; // 2172
	float cvarh_vr_decap_pop_club_scale; // 2173
	float cvarh_vr_decap_pop_crowbar_scale; // 2174
	float cvarh_vr_decap_pop_fist_scale; // 2175
	float cvarh_vr_decap_pop_gun_scale; // 2176
	float cvarh_vr_decap_pop_laser; // 2177
	float cvarh_vr_decap_pop_lightning_always; // 2178
	float cvarh_vr_decap_pop_melee_curve; // 2179
	float cvarh_vr_decap_pop_melee_damage_weight; // 2180
	float cvarh_vr_decap_pop_melee_hard_damage; // 2181
	float cvarh_vr_decap_pop_melee_hard_speed; // 2182
	float cvarh_vr_decap_pop_melee_soft_damage; // 2183
	float cvarh_vr_decap_pop_melee_soft_speed; // 2184
	float cvarh_vr_decap_pop_mjolnir_scale; // 2185
	float cvarh_vr_decap_pop_never_range; // 2186
	float cvarh_vr_decap_pop_pellet_weight; // 2187
	float cvarh_vr_decap_pop_pommel_scale; // 2188
	float cvarh_vr_decap_pop_projectile; // 2189
	float cvarh_vr_decap_pop_quad; // 2190
	float cvarh_vr_decap_pop_revolver_falloff; // 2191
	float cvarh_vr_decap_pop_revolver_scale; // 2192
	float cvarh_vr_decap_pop_roll; // 2193
	float cvarh_vr_decap_pop_sg_falloff; // 2194
	float cvarh_vr_decap_pop_sg_scale; // 2195
	float cvarh_vr_decap_pop_ssg_falloff; // 2196
	float cvarh_vr_decap_pop_ssg_scale; // 2197
	float cvarh_vr_decap_pop_thrown; // 2198
	float cvarh_vr_decap_pop_thrown_light_chance; // 2199
	float cvarh_vr_decap_pop_thrown_mass; // 2200
	float cvarh_vr_decap_poptest_body; // 2201
	float cvarh_vr_decap_poptest_dist; // 2202
	float cvarh_vr_decap_poptest_n; // 2203
	float cvarh_vr_decap_poptest_wid; // 2204
	float cvarh_vr_decap_revolver; // 2205
	float cvarh_vr_decap_shotgun; // 2206
	float cvarh_vr_decap_slash_angle; // 2207
	float cvarh_vr_decap_speed; // 2208
	float cvarh_vr_decap_super_shotgun; // 2209
	float cvarh_vr_decap_test; // 2210
	float cvarh_vr_decap_thrown; // 2211
	float cvarh_vr_decap_zombies; // 2212
	float cvarh_vr_deflect; // 2213
	float cvarh_vr_deflect_aim_assist; // 2214
	float cvarh_vr_deflect_bounce; // 2215
	float cvarh_vr_deflect_radius; // 2216
	float cvarh_vr_deflect_run; // 2217
	float cvarh_vr_deflect_speed; // 2218
	float cvarh_vr_deflect_swing; // 2219
	float cvarh_vr_deflect_window; // 2220
	float cvarh_vr_deflect_wrist; // 2221
	float cvarh_vr_dents_test; // 2222
	float cvarh_vr_dirparry_angle; // 2223
	float cvarh_vr_dirparry_angle_zero; // 2224
	float cvarh_vr_dirparry_contact; // 2225
	float cvarh_vr_dirparry_debug; // 2226
	float cvarh_vr_dirparry_falloff; // 2227
	float cvarh_vr_dirparry_late_fade; // 2228
	float cvarh_vr_dirparry_late_grace; // 2229
	float cvarh_vr_dirparry_offtime; // 2230
	float cvarh_vr_dirparry_offtime_fade; // 2231
	float cvarh_vr_dirparry_opening; // 2232
	float cvarh_vr_dirparry_partial; // 2233
	float cvarh_vr_dirparry_stroke; // 2234
	float cvarh_vr_dirparry_threshold; // 2235
	float cvarh_vr_dirparry_through_armed; // 2236
	float cvarh_vr_dirparry_through_monster; // 2237
	float cvarh_vr_dirparry_timed_window; // 2238
	float cvarh_vr_dirparry_window; // 2239
	float cvarh_vr_dm_gibs_max; // 2240
	float cvarh_vr_dm_test; // 2241
	float cvarh_vr_dm_test_who; // 2242
	float cvarh_vr_dm_test_x; // 2243
	float cvarh_vr_dm_test_y; // 2244
	float cvarh_vr_dm_test_z; // 2245
	float cvarh_vr_dm_weapons_max; // 2246
	float cvarh_vr_dmg_ad_plasmagun; // 2247
	float cvarh_vr_dmg_ad_plasmagun_splash; // 2248
	float cvarh_vr_dmg_ad_shadowaxe; // 2249
	float cvarh_vr_dmg_ad_widowmaker; // 2250
	float cvarh_vr_dmg_axe; // 2251
	float cvarh_vr_dmg_chainsaw_swing; // 2252
	float cvarh_vr_dmg_fist; // 2253
	float cvarh_vr_dmg_flaregun; // 2254
	float cvarh_vr_dmg_grenade; // 2255
	float cvarh_vr_dmg_gun_bash; // 2256
	float cvarh_vr_dmg_laser; // 2257
	float cvarh_vr_dmg_lava_nail; // 2258
	float cvarh_vr_dmg_lightning; // 2259
	float cvarh_vr_dmg_mjolnir; // 2260
	float cvarh_vr_dmg_mjolnir_lightning; // 2261
	float cvarh_vr_dmg_multi_grenade; // 2262
	float cvarh_vr_dmg_multi_rocket; // 2263
	float cvarh_vr_dmg_nail; // 2264
	float cvarh_vr_dmg_nailpistol; // 2265
	float cvarh_vr_dmg_plasma; // 2266
	float cvarh_vr_dmg_proximity; // 2267
	float cvarh_vr_dmg_revolver; // 2268
	float cvarh_vr_dmg_rocket; // 2269
	float cvarh_vr_dmg_shotgun; // 2270
	float cvarh_vr_dmg_super_lava_nail; // 2271
	float cvarh_vr_dmg_super_nail; // 2272
	float cvarh_vr_dmg_super_shotgun; // 2273
	float cvarh_vr_dmg_superaxe; // 2274
	float cvarh_vr_dmgcredit_test; // 2275
	float cvarh_vr_dopa_status; // 2276
	float cvarh_vr_drawnhits_result; // 2277
	float cvarh_vr_drawnlerp_result; // 2278
	float cvarh_vr_dropcap_test; // 2279
	float cvarh_vr_dropcap_test_n; // 2280
	float cvarh_vr_dummy_anchored; // 2281
	float cvarh_vr_dummy_attack_damage; // 2282
	float cvarh_vr_dummy_attack_jitter; // 2283
	float cvarh_vr_dummy_attack_period; // 2284
	float cvarh_vr_dummy_attack_reach; // 2285
	float cvarh_vr_dummy_attack_windup; // 2286
	float cvarh_vr_dummy_attacks; // 2287
	float cvarh_vr_dummy_dents; // 2288
	float cvarh_vr_dummy_gib; // 2289
	float cvarh_vr_dummy_gib_respawn; // 2290
	float cvarh_vr_dummy_gore; // 2291
	float cvarh_vr_dummy_health; // 2292
	float cvarh_vr_dummy_healthbar; // 2293
	float cvarh_vr_dummy_regen; // 2294
	float cvarh_vr_dummy_streams; // 2295
	float cvarh_vr_dummy_test; // 2296
	float cvarh_vr_dummy_type; // 2297
	float cvarh_vr_dw_lance_charge; // 2298
	float cvarh_vr_dw_lance_embed_speed; // 2299
	float cvarh_vr_dw_lance_embed_tip; // 2300
	float cvarh_vr_dw_lance_head; // 2301
	float cvarh_vr_dw_lance_hit_smoke; // 2302
	float cvarh_vr_dw_lance_hit_sparks; // 2303
	float cvarh_vr_dw_lance_poke; // 2304
	float cvarh_vr_dw_lance_pole; // 2305
	float cvarh_vr_dw_lance_push; // 2306
	float cvarh_vr_dw_lance_thrust; // 2307
	float cvarh_vr_dw_rotary_gauntlet; // 2308
	float cvarh_vr_dwell_status; // 2309
	float cvarh_vr_elite_accuracy; // 2310
	float cvarh_vr_elite_aggression; // 2311
	float cvarh_vr_elite_aimlag; // 2312
	float cvarh_vr_elite_arena_chance; // 2313
	float cvarh_vr_elite_arena_wave; // 2314
	float cvarh_vr_elite_firerate; // 2315
	float cvarh_vr_elite_getup; // 2316
	float cvarh_vr_elite_glow_light_adapt; // 2317
	float cvarh_vr_elite_glow_light_floor; // 2318
	float cvarh_vr_elite_health; // 2319
	float cvarh_vr_elite_melee; // 2320
	float cvarh_vr_elite_pain; // 2321
	float cvarh_vr_elite_reaction; // 2322
	float cvarh_vr_elite_recover; // 2323
	float cvarh_vr_elite_spawn; // 2324
	float cvarh_vr_elite_spawn_chance; // 2325
	float cvarh_vr_elite_speed; // 2326
	float cvarh_vr_elite_steady; // 2327
	float cvarh_vr_elite_turn; // 2328
	float cvarh_vr_embed; // 2329
	float cvarh_vr_embed_arm_letgo; // 2330
	float cvarh_vr_embed_arm_stretch_ease; // 2331
	float cvarh_vr_embed_brake; // 2332
	float cvarh_vr_embed_brake_speed; // 2333
	float cvarh_vr_embed_cuton; // 2334
	float cvarh_vr_embed_cuton_depth; // 2335
	float cvarh_vr_embed_cuton_fling; // 2336
	float cvarh_vr_embed_drag_slack; // 2337
	float cvarh_vr_embed_enter_time; // 2338
	float cvarh_vr_embed_fire; // 2339
	float cvarh_vr_embed_fire_hold_time; // 2340
	float cvarh_vr_embed_fire_letgo; // 2341
	float cvarh_vr_embed_fire_push; // 2342
	float cvarh_vr_embed_free_ease; // 2343
	float cvarh_vr_embed_hold_axe_rate; // 2344
	float cvarh_vr_embed_hold_axe_stick; // 2345
	float cvarh_vr_embed_hold_axe_tug; // 2346
	float cvarh_vr_embed_hold_axe_tug_speed; // 2347
	float cvarh_vr_embed_hold_axe_tug_time; // 2348
	float cvarh_vr_embed_hold_break; // 2349
	float cvarh_vr_embed_hold_corpse; // 2350
	float cvarh_vr_embed_hold_corpse_slip; // 2351
	float cvarh_vr_embed_hold_corpse_tug_axe; // 2352
	float cvarh_vr_embed_hold_corpse_tug_sword; // 2353
	float cvarh_vr_embed_hold_follow; // 2354
	float cvarh_vr_embed_hold_reach; // 2355
	float cvarh_vr_embed_hold_reach_corpse; // 2356
	float cvarh_vr_embed_hold_reach_down; // 2357
	float cvarh_vr_embed_hold_slide_damage; // 2358
	float cvarh_vr_embed_hold_strength; // 2359
	float cvarh_vr_embed_hold_sword_most; // 2360
	float cvarh_vr_embed_hold_sword_rate; // 2361
	float cvarh_vr_embed_hold_sword_rate_deep; // 2362
	float cvarh_vr_embed_hold_sword_stick; // 2363
	float cvarh_vr_embed_hold_sword_stick_deep; // 2364
	float cvarh_vr_embed_hold_yank; // 2365
	float cvarh_vr_embed_lean_axe; // 2366
	float cvarh_vr_embed_lean_sword; // 2367
	float cvarh_vr_embed_light_hold; // 2368
	float cvarh_vr_embed_move_axe_force; // 2369
	float cvarh_vr_embed_move_axe_lift; // 2370
	int _2371[1];
	float cvarh_vr_embed_move_sword_force; // 2372
	float cvarh_vr_embed_move_sword_force_deep; // 2373
	float cvarh_vr_embed_move_sword_lift; // 2374
	float cvarh_vr_embed_move_sword_lift_deep; // 2375
	float cvarh_vr_embed_move_twohand; // 2376
	float cvarh_vr_embed_probe_eased; // 2377
	float cvarh_vr_embed_probe_ghost; // 2378
	float cvarh_vr_embed_probe_gib; // 2379
	float cvarh_vr_embed_probe_gibctl; // 2380
	float cvarh_vr_embed_probe_gibsnap; // 2381
	float cvarh_vr_embed_probe_grip; // 2382
	float cvarh_vr_embed_probe_hctl; // 2383
	float cvarh_vr_embed_probe_hoff; // 2384
	float cvarh_vr_embed_probe_hturn; // 2385
	float cvarh_vr_embed_probe_jdrawn; // 2386
	float cvarh_vr_embed_probe_jlag; // 2387
	float cvarh_vr_embed_probe_jon; // 2388
	float cvarh_vr_embed_probe_jraw; // 2389
	float cvarh_vr_embed_probe_on; // 2390
	float cvarh_vr_embed_probe_palong; // 2391
	float cvarh_vr_embed_probe_pdist; // 2392
	float cvarh_vr_embed_probe_pmet; // 2393
	float cvarh_vr_embed_probe_pon; // 2394
	float cvarh_vr_embed_probe_pslide; // 2395
	float cvarh_vr_embed_probe_pturn; // 2396
	float cvarh_vr_embed_probe_shots; // 2397
	float cvarh_vr_embed_probe_skew; // 2398
	float cvarh_vr_embed_probe_skewj; // 2399
	float cvarh_vr_embed_probe_skewn; // 2400
	float cvarh_vr_embed_probe_spot; // 2401
	float cvarh_vr_embed_probe_step; // 2402
	float cvarh_vr_embed_probe_wstep; // 2403
	float cvarh_vr_embed_prop_force; // 2404
	int _2405[1];
	float cvarh_vr_embed_prop_lift; // 2406
	float cvarh_vr_embed_prop_stick; // 2407
	float cvarh_vr_embed_props; // 2408
	float cvarh_vr_embed_ragdoll_smooth_max_pos; // 2409
	float cvarh_vr_embed_ragdoll_smooth_time; // 2410
	float cvarh_vr_embed_sag_most; // 2411
	float cvarh_vr_embed_skewer_depth; // 2412
	float cvarh_vr_embed_skewer_gap; // 2413
	float cvarh_vr_embed_skewer_mass_gib; // 2414
	float cvarh_vr_embed_skewer_mass_head; // 2415
	float cvarh_vr_embed_skewer_mass_limb; // 2416
	float cvarh_vr_embed_skewer_most; // 2417
	float cvarh_vr_embed_skewer_swing_burst; // 2418
	float cvarh_vr_embed_skewer_swing_reach; // 2419
	float cvarh_vr_embed_skewer_thick; // 2420
	float cvarh_vr_embed_skewer_throw_burst; // 2421
	float cvarh_vr_embed_skewer_tug_speed; // 2422
	float cvarh_vr_embed_skewer_tug_stretch; // 2423
	float cvarh_vr_embed_slide_blood; // 2424
	float cvarh_vr_embed_slide_sound_cm; // 2425
	float cvarh_vr_embed_slide_sound_vol; // 2426
	float cvarh_vr_embed_stab_angle; // 2427
	float cvarh_vr_embed_stab_speed; // 2428
	float cvarh_vr_embed_stab_tip; // 2429
	float cvarh_vr_embed_stagger_amount; // 2430
	float cvarh_vr_embed_stagger_axe; // 2431
	float cvarh_vr_embed_stagger_axe_speed; // 2432
	float cvarh_vr_embed_stagger_push; // 2433
	float cvarh_vr_embed_stagger_shallow; // 2434
	float cvarh_vr_embed_stagger_sword; // 2435
	float cvarh_vr_embed_stagger_sword_speed; // 2436
	float cvarh_vr_embed_stagger_topple; // 2437
	float cvarh_vr_embed_stagger_twohand; // 2438
	float cvarh_vr_embed_swing_speed; // 2439
	float cvarh_vr_embed_sword_angle; // 2440
	float cvarh_vr_embed_sword_depth_max; // 2441
	float cvarh_vr_embed_test; // 2442
	float cvarh_vr_embed_tether_far; // 2443
	float cvarh_vr_embed_tether_speed; // 2444
	float cvarh_vr_embed_throw_kill_depth; // 2445
	float cvarh_vr_embed_touch; // 2446
	float cvarh_vr_embed_touch_wait; // 2447
	float cvarh_vr_embed_tug_shake_from; // 2448
	float cvarh_vr_embed_wound_stream; // 2449
	float cvarh_vr_enabled; // 2450
	float cvarh_vr_enemy_aim_angle; // 2451
	float cvarh_vr_enemy_aim_cone; // 2452
	float cvarh_vr_enemy_aim_debug; // 2453
	float cvarh_vr_enemy_aim_delay; // 2454
	float cvarh_vr_enemy_aim_fire; // 2455
	float cvarh_vr_enemy_aim_narrow; // 2456
	float cvarh_vr_enemy_aim_show; // 2457
	float cvarh_vr_enemy_aim_wide; // 2458
	float cvarh_vr_enemy_drops; // 2459
	float cvarh_vr_enemy_drops_chance_mult; // 2460
	float cvarh_vr_enemy_held_drops; // 2461
	float cvarh_vr_enemy_held_drops_linger; // 2462
	float cvarh_vr_enemy_liquid_damage; // 2463
	float cvarh_vr_enemy_melee_ag_reach; // 2464
	float cvarh_vr_enemy_melee_arc; // 2465
	float cvarh_vr_enemy_melee_arc_angle; // 2466
	float cvarh_vr_enemy_melee_arc_debug; // 2467
	float cvarh_vr_enemy_melee_arc_show; // 2468
	float cvarh_vr_enemy_melee_arc_size; // 2469
	float cvarh_vr_enemy_melee_arc_wide; // 2470
	float cvarh_vr_enemy_melee_kind; // 2471
	float cvarh_vr_enemy_melee_kind_shove; // 2472
	float cvarh_vr_enemy_melee_reach_size; // 2473
	float cvarh_vr_enemy_melee_space; // 2474
	float cvarh_vr_enemy_melee_turn; // 2475
	float cvarh_vr_enemy_shove; // 2476
	float cvarh_vr_enemy_shove_cooldown; // 2477
	float cvarh_vr_enemy_shove_damage; // 2478
	float cvarh_vr_enemy_shove_delay; // 2479
	float cvarh_vr_enemy_shove_distance; // 2480
	float cvarh_vr_enemy_shove_enforcer_damage; // 2481
	float cvarh_vr_enemy_shove_enforcer_distance; // 2482
	float cvarh_vr_enemy_shove_parry_reduction; // 2483
	float cvarh_vr_enemy_shove_range; // 2484
	float cvarh_vr_enemy_shove_vore; // 2485
	float cvarh_vr_enemy_shove_vore_damage; // 2486
	float cvarh_vr_enemy_shove_vore_distance; // 2487
	float cvarh_vr_enemy_weapon_depleted_loot; // 2488
	float cvarh_vr_enemy_weapon_drop_max; // 2489
	float cvarh_vr_enemygun_spent_crackle; // 2490
	float cvarh_vr_enemygun_spent_smoke; // 2491
	float cvarh_vr_enemygun_spent_volume; // 2492
	float cvarh_vr_enforcer_laser_speed; // 2493
	float cvarh_vr_enfrifle_ammo; // 2494
	float cvarh_vr_enfrifle_damage; // 2495
	float cvarh_vr_enfrifle_speed; // 2496
	float cvarh_vr_explobox_impact; // 2497
	float cvarh_vr_explobox_physics; // 2498
	float cvarh_vr_explosion_rumble; // 2499
	float cvarh_vr_flail_2h; // 2500
	float cvarh_vr_flail_chain; // 2501
	float cvarh_vr_flail_damage; // 2502
	float cvarh_vr_flail_debug; // 2503
	float cvarh_vr_flail_mass; // 2504
	float cvarh_vr_flail_max_damage; // 2505
	float cvarh_vr_flail_min_damage; // 2506
	float cvarh_vr_flail_min_speed; // 2507
	float cvarh_vr_flail_rattle; // 2508
	float cvarh_vr_flail_world; // 2509
	float cvarh_vr_flare_air_fall; // 2510
	float cvarh_vr_flare_air_pitch; // 2511
	float cvarh_vr_flare_air_time; // 2512
	float cvarh_vr_flare_burn; // 2513
	float cvarh_vr_flare_stick_time; // 2514
	float cvarh_vr_flare_test; // 2515
	float cvarh_vr_flaregun_cooldown; // 2516
	float cvarh_vr_flaregun_gravity; // 2517
	float cvarh_vr_flaregun_speed; // 2518
	float cvarh_vr_flaregun_volume; // 2519
	game::PrefHandle cvarh_vr_flat_1h_axe; // 2520
	game::PrefHandle cvarh_vr_flat_1h_dagger; // 2521
	float cvarh_vr_flat_attach_reach_time; // 2522
	float cvarh_vr_flat_attach_return_time; // 2523
	float cvarh_vr_flat_attach_slide_time; // 2524
	game::PrefHandle cvarh_vr_flat_autoreload; // 2525
	int _2526[1];
	float cvarh_vr_flat_dual_reload; // 2527
	float cvarh_vr_flat_dual_reload_down; // 2528
	float cvarh_vr_flat_dual_reload_pause; // 2529
	float cvarh_vr_flat_dual_reload_test_cut; // 2530
	float cvarh_vr_flat_embed_arm; // 2531
	float cvarh_vr_flat_embed_arm_slip; // 2532
	float cvarh_vr_flat_embed_fire_tap; // 2533
	float cvarh_vr_flat_embed_other_hand; // 2534
	float cvarh_vr_flat_embed_pull; // 2535
	float cvarh_vr_flat_embed_pull_hold; // 2536
	float cvarh_vr_flat_embed_pull_time; // 2537
	float cvarh_vr_flat_fg_detach_time; // 2538
	float cvarh_vr_flat_fg_turn_time; // 2539
	float cvarh_vr_flat_fist_guard_cone; // 2540
	float cvarh_vr_flat_fist_guard_push; // 2541
	float cvarh_vr_flat_fist_guard_reduction; // 2542
	float cvarh_vr_flat_grab_carry_dist; // 2543
	float cvarh_vr_flat_grab_catch_reach; // 2544
	float cvarh_vr_flat_grab_catch_window; // 2545
	float cvarh_vr_flat_grab_cone; // 2546
	float cvarh_vr_flat_grab_drag_force; // 2547
	float cvarh_vr_flat_grab_drag_hertz; // 2548
	float cvarh_vr_flat_grab_drag_letgo; // 2549
	float cvarh_vr_flat_grab_drag_lift; // 2550
	float cvarh_vr_flat_grab_drag_mass; // 2551
	float cvarh_vr_flat_grab_preview; // 2552
	float cvarh_vr_flat_grab_ragdoll_throw; // 2553
	float cvarh_vr_flat_grab_reach; // 2554
	float cvarh_vr_flat_grenade; // 2555
	game::PrefHandle cvarh_vr_flat_grenade_arm_mode; // 2556
	float cvarh_vr_flat_grenade_debug; // 2557
	float cvarh_vr_flat_grenade_fetch_time; // 2558
	float cvarh_vr_flat_grenade_speed_max; // 2559
	float cvarh_vr_flat_grenade_speed_min; // 2560
	float cvarh_vr_flat_grenade_speed_scale; // 2561
	float cvarh_vr_flat_grenade_throw_pitch; // 2562
	float cvarh_vr_flat_grenade_throw_up; // 2563
	float cvarh_vr_flat_grenade_wind_full; // 2564
	game::PrefHandle cvarh_vr_flat_holster_drop_ahead; // 2565
	game::PrefHandle cvarh_vr_flat_holsters; // 2566
	game::PrefHandle cvarh_vr_flat_ladder; // 2567
	game::PrefHandle cvarh_vr_flat_mag_eject; // 2568
	float cvarh_vr_flat_mag_eject_delay; // 2569
	float cvarh_vr_flat_mag_eject_speed; // 2570
	float cvarh_vr_flat_overhand_2h_damage; // 2571
	float cvarh_vr_flat_overhand_2h_push; // 2572
	float cvarh_vr_flat_parry_cone; // 2573
	float cvarh_vr_flat_parry_in_time; // 2574
	float cvarh_vr_flat_parry_out_time; // 2575
	float cvarh_vr_flat_prl_giveup; // 2576
	float cvarh_vr_flat_proc_reload; // 2577
	float cvarh_vr_flat_reload; // 2578
	float cvarh_vr_flat_reload_close_delay; // 2579
	float cvarh_vr_flat_reload_down; // 2580
	game::PrefHandle cvarh_vr_flat_reload_hold; // 2581
	float cvarh_vr_flat_reload_up; // 2582
	game::PrefHandle cvarh_vr_flat_revolver_eject; // 2583
	float cvarh_vr_flat_revolver_eject_delay; // 2584
	float cvarh_vr_flat_revolver_open_delay; // 2585
	float cvarh_vr_flat_route_seen; // 2586
	game::PrefHandle cvarh_vr_flat_saw_autostart; // 2587
	game::PrefHandle cvarh_vr_flat_shove; // 2588
	float cvarh_vr_flat_shove_damage; // 2589
	float cvarh_vr_flat_shove_push; // 2590
	float cvarh_vr_flat_shove_reach; // 2591
	float cvarh_vr_flat_shove_swish; // 2592
	float cvarh_vr_flat_shove_swish_pitch; // 2593
	float cvarh_vr_flat_shove_width; // 2594
	float cvarh_vr_flat_slide_charge; // 2595
	float cvarh_vr_flat_slide_charge_speed; // 2596
	float cvarh_vr_flat_slide_charge_stamina; // 2597
	game::PrefHandle cvarh_vr_flat_ssg_break; // 2598
	float cvarh_vr_flat_ssg_break_delay; // 2599
	float cvarh_vr_flat_ssg_eject_delay; // 2600
	float cvarh_vr_flat_swap_seen; // 2601
	int _2602[1];
	float cvarh_vr_flat_swap_vis_faults; // 2603
	float cvarh_vr_flat_throw_charge_time; // 2604
	float cvarh_vr_flat_throw_drop_speed; // 2605
	float cvarh_vr_flat_throw_follow_time; // 2606
	float cvarh_vr_flat_throw_release_pitch; // 2607
	float cvarh_vr_flat_throw_release_time; // 2608
	float cvarh_vr_flat_throw_speed_max; // 2609
	float cvarh_vr_flat_throw_speed_min; // 2610
	float cvarh_vr_flat_throw_spin; // 2611
	float cvarh_vr_flat_throw_spin_time; // 2612
	float cvarh_vr_flat_throw_tap_time; // 2613
	float cvarh_vr_flat_throw_up; // 2614
	float cvarh_vr_flat_unload_volume; // 2615
	float cvarh_vr_flatblood_test; // 2616
	float cvarh_vr_flatgate_test; // 2617
	float cvarh_vr_flatitems_test; // 2618
	float cvarh_vr_flatkeys_test; // 2619
	float cvarh_vr_flatmove_test; // 2620
	float cvarh_vr_flatplay; // 2621
	float cvarh_vr_flatswap_test; // 2622
	float cvarh_vr_foegrab_by_mass; // 2623
	float cvarh_vr_foegrab_lift_time; // 2624
	float cvarh_vr_foegrab_lift_up; // 2625
	float cvarh_vr_foegrab_manhandle_health; // 2626
	float cvarh_vr_foegrab_manhandle_stagger; // 2627
	float cvarh_vr_foegrab_mass_heavy; // 2628
	float cvarh_vr_foegrab_mass_light; // 2629
	float cvarh_vr_foegrab_necksnap_tough; // 2630
	float cvarh_vr_foegrab_shove; // 2631
	float cvarh_vr_foegrab_shove_resist; // 2632
	float cvarh_vr_foegrab_strength_large; // 2633
	float cvarh_vr_foegrab_strength_medium; // 2634
	float cvarh_vr_foegrab_strength_small; // 2635
	float cvarh_vr_foegrab_throw_hurt; // 2636
	float cvarh_vr_foegrab_throw_lift; // 2637
	float cvarh_vr_foegrab_throw_mass_always; // 2638
	float cvarh_vr_foegrab_throw_mass_hurt; // 2639
	float cvarh_vr_foegrab_throw_push; // 2640
	float cvarh_vr_footstep_test; // 2641
	float cvarh_vr_forcegrab_arc; // 2642
	float cvarh_vr_forcegrab_bodies_block; // 2643
	float cvarh_vr_forcegrab_catch_early; // 2644
	float cvarh_vr_forcegrab_catch_late; // 2645
	float cvarh_vr_forcegrab_catch_radius; // 2646
	float cvarh_vr_forcegrab_cone; // 2647
	float cvarh_vr_forcegrab_distance; // 2648
	game::PrefHandle cvarh_vr_forcegrab_eligible_haptics; // 2649
	float cvarh_vr_forcegrab_eligible_particles; // 2650
	float cvarh_vr_forcegrab_flick_speed; // 2651
	float cvarh_vr_forcegrab_flick_turn; // 2652
	float cvarh_vr_forcegrab_miss_speed; // 2653
	game::PrefHandle cvarh_vr_forcegrab_mode; // 2654
	float cvarh_vr_forcegrab_pack_collect; // 2655
	float cvarh_vr_forcegrab_settle; // 2656
	float cvarh_vr_forcegrab_speed; // 2657
	float cvarh_vr_forcegrab_time; // 2658
	float cvarh_vr_forcegrabbable_ammo_boxes; // 2659
	float cvarh_vr_forcegrabbable_box_scale; // 2660
	float cvarh_vr_forcegrabbable_health_boxes; // 2661
	float cvarh_vr_forcegrabbable_return_time_deathmatch; // 2662
	float cvarh_vr_forcegrabbable_return_time_singleplayer; // 2663
	float cvarh_vr_ghost_hands_ignore_embed; // 2664
	float cvarh_vr_gib_blood; // 2665
	float cvarh_vr_gib_bounce; // 2666
	float cvarh_vr_gib_burst_head; // 2667
	float cvarh_vr_gib_burst_on_thrower; // 2668
	float cvarh_vr_gib_burst_small; // 2669
	float cvarh_vr_gib_burst_speed; // 2670
	float cvarh_vr_gib_destroy; // 2671
	float cvarh_vr_gib_health; // 2672
	float cvarh_vr_gib_letgo_spare; // 2673
	float cvarh_vr_gib_limbs; // 2674
	float cvarh_vr_gib_overkill_blade; // 2675
	float cvarh_vr_gib_overkill_melee; // 2676
	float cvarh_vr_gib_overkill_prop; // 2677
	float cvarh_vr_gib_spawn_harmless; // 2678
	float cvarh_vr_gib_speed_heavy; // 2679
	float cvarh_vr_gib_speed_light; // 2680
	float cvarh_vr_gib_speed_melee; // 2681
	float cvarh_vr_gib_splat_speed; // 2682
	float cvarh_vr_gib_splat_throw; // 2683
	float cvarh_vr_gib_throw_damage; // 2684
	float cvarh_vr_gibprops_test; // 2685
	float cvarh_vr_gore; // 2686
	float cvarh_vr_gore_mist_near; // 2687
	float cvarh_vr_gore_stick; // 2688
	float cvarh_vr_gore_stick_speed; // 2689
	float cvarh_vr_gore_stick_thrown; // 2690
	float cvarh_vr_gore_streams_time; // 2691
	float cvarh_vr_gore_test_crowd; // 2692
	float cvarh_vr_gore_trim_age; // 2693
	float cvarh_vr_gore_trim_max; // 2694
	float cvarh_vr_gore_trim_near; // 2695
	float cvarh_vr_grab_gibs; // 2696
	float cvarh_vr_grapple_debug; // 2697
	float cvarh_vr_grapple_drop_grace; // 2698
	float cvarh_vr_grapple_hang_drag; // 2699
	game::PrefHandle cvarh_vr_grapple_haptics; // 2700
	float cvarh_vr_grapple_hook_scale; // 2701
	float cvarh_vr_grapple_huge_mass; // 2702
	float cvarh_vr_grapple_load_drag; // 2703
	float cvarh_vr_grapple_load_max_speed; // 2704
	float cvarh_vr_grapple_loose_slack; // 2705
	float cvarh_vr_grapple_max_length; // 2706
	float cvarh_vr_grapple_medium_speed; // 2707
	float cvarh_vr_grapple_min_length; // 2708
	float cvarh_vr_grapple_move_share; // 2709
	float cvarh_vr_grapple_prop_anchor; // 2710
	float cvarh_vr_grapple_prop_light; // 2711
	float cvarh_vr_grapple_prop_speed; // 2712
	float cvarh_vr_grapple_quick_speed; // 2713
	float cvarh_vr_grapple_quick_time; // 2714
	float cvarh_vr_grapple_reel_home; // 2715
	float cvarh_vr_grapple_reel_speed; // 2716
	float cvarh_vr_grapple_rope; // 2717
	float cvarh_vr_grapple_rope_sim; // 2718
	float cvarh_vr_grapple_shootable; // 2719
	float cvarh_vr_grapple_small_mass; // 2720
	float cvarh_vr_grapple_small_speed; // 2721
	float cvarh_vr_grapple_stagger; // 2722
	float cvarh_vr_grapple_stamina; // 2723
	float cvarh_vr_grapple_test_stuck; // 2724
	float cvarh_vr_grapple_tow_light; // 2725
	float cvarh_vr_grapple_tow_speed; // 2726
	float cvarh_vr_grapple_trigger_release; // 2727
	float cvarh_vr_grapple_unreel_airborne; // 2728
	float cvarh_vr_grapple_unreel_slack; // 2729
	float cvarh_vr_grapple_unreel_speed; // 2730
	float cvarh_vr_grenade_catch; // 2731
	float cvarh_vr_grenade_catch_radius; // 2732
	float cvarh_vr_grenade_catch_window; // 2733
	float cvarh_vr_grenade_countdown; // 2734
	float cvarh_vr_grenade_fuse; // 2735
	float cvarh_vr_grenade_fuse_regrab; // 2736
	float cvarh_vr_grenade_held_fuse; // 2737
	float cvarh_vr_grenade_melee_damage; // 2738
	float cvarh_vr_grenade_melee_speed; // 2739
	float cvarh_vr_grenade_melee_speed_weapon; // 2740
	float cvarh_vr_grenade_return_full; // 2741
	float cvarh_vr_grenade_shoot; // 2742
	float cvarh_vr_grenade_shoot_melee; // 2743
	float cvarh_vr_grenade_shoot_pad; // 2744
	float cvarh_vr_grenfuse_test; // 2745
	float cvarh_vr_grunt_burst; // 2746
	float cvarh_vr_grunt_burst_damage; // 2747
	float cvarh_vr_gruntgun_ammo; // 2748
	float cvarh_vr_gruntgun_damage; // 2749
	game::PrefHandle cvarh_vr_gunangle; // 2750
	float cvarh_vr_gunmodelscale; // 2751
	game::PrefHandle cvarh_vr_gunyaw; // 2752
	game::PrefHandle cvarh_vr_handcal_off_mirror; // 2753
	float cvarh_vr_handgrenade; // 2754
	game::PrefHandle cvarh_vr_handgrenade_arm; // 2755
	float cvarh_vr_haste_full_auto; // 2756
	float cvarh_vr_head_flies; // 2757
	float cvarh_vr_headbutt; // 2758
	float cvarh_vr_headbutt_damage; // 2759
	float cvarh_vr_headbutt_speed; // 2760
	float cvarh_vr_headshot_mult; // 2761
	float cvarh_vr_headshot_sound; // 2762
	float cvarh_vr_heartbeat; // 2763
	float cvarh_vr_heavy_melee_2h; // 2764
	float cvarh_vr_heavy_recoil_time; // 2765
	float cvarh_vr_heavy_swing_arc; // 2766
	float cvarh_vr_heavy_swing_strength; // 2767
	float cvarh_vr_hipnotic_status; // 2768
	float cvarh_vr_hit_head_priority; // 2769
	float cvarh_vr_hit_push; // 2770
	float cvarh_vr_hit_react; // 2771
	float cvarh_vr_hit_react_debug; // 2772
	float cvarh_vr_hit_react_slow; // 2773
	float cvarh_vr_hit_stagger; // 2774
	float cvarh_vr_hit_stagger_chance; // 2775
	float cvarh_vr_hit_stagger_cooldown; // 2776
	float cvarh_vr_hit_stagger_damage; // 2777
	float cvarh_vr_hit_stagger_head; // 2778
	float cvarh_vr_hit_stagger_melee_ref; // 2779
	float cvarh_vr_hit_stagger_min; // 2780
	float cvarh_vr_hit_stagger_push; // 2781
	float cvarh_vr_hit_stagger_resist; // 2782
	float cvarh_vr_hit_stagger_throw_ref; // 2783
	float cvarh_vr_hit_tolerance_guns; // 2784
	float cvarh_vr_holster_haptic_time; // 2785
	game::PrefHandle cvarh_vr_holster_haptics; // 2786
	float cvarh_vr_holster_mode; // 2787
	float cvarh_vr_honey_context; // 2788
	float cvarh_vr_hotblade; // 2789
	float cvarh_vr_hotblade_damage; // 2790
	float cvarh_vr_hotblade_fade; // 2791
	float cvarh_vr_hotblade_heat_time; // 2792
	float cvarh_vr_hotblade_ignite; // 2793
	float cvarh_vr_hotblade_ignite_corpses; // 2794
	float cvarh_vr_hotblade_quench; // 2795
	float cvarh_vr_hotblade_sound; // 2796
	float cvarh_vr_hotblade_test; // 2797
	float cvarh_vr_hotblade_time; // 2798
	float cvarh_vr_hull_hit_head; // 2799
	float cvarh_vr_hull_hit_width; // 2800
	float cvarh_vr_humlook_known; // 2801
	float cvarh_vr_impact_qc_test; // 2802
	float cvarh_vr_ironman_refused; // 2803
	float cvarh_vr_ironman_test; // 2804
	float cvarh_vr_item_float_height; // 2805
	float cvarh_vr_item_objects; // 2806
	float cvarh_vr_kdtrig; // 2807
	float cvarh_vr_kdtrig_blast; // 2808
	float cvarh_vr_kdtrig_blast_min; // 2809
	float cvarh_vr_kdtrig_blast_on; // 2810
	float cvarh_vr_kdtrig_blast_push; // 2811
	float cvarh_vr_kdtrig_blast_range; // 2812
	float cvarh_vr_kdtrig_blow; // 2813
	float cvarh_vr_kdtrig_blow_blade; // 2814
	float cvarh_vr_kdtrig_blow_min; // 2815
	float cvarh_vr_kdtrig_blow_on; // 2816
	float cvarh_vr_kdtrig_blow_push; // 2817
	float cvarh_vr_kdtrig_bump_stagger; // 2818
	float cvarh_vr_kdtrig_cooldown; // 2819
	float cvarh_vr_kdtrig_debug; // 2820
	float cvarh_vr_kdtrig_ledge; // 2821
	float cvarh_vr_kdtrig_ledge_drop; // 2822
	float cvarh_vr_kdtrig_ledge_min; // 2823
	float cvarh_vr_kdtrig_ledge_on; // 2824
	float cvarh_vr_kdtrig_ledge_push; // 2825
	float cvarh_vr_kdtrig_look; // 2826
	float cvarh_vr_kdtrig_resist_size; // 2827
	float cvarh_vr_kdtrig_shotgun; // 2828
	float cvarh_vr_kdtrig_shotgun_on; // 2829
	float cvarh_vr_kdtrig_shotgun_pellets; // 2830
	float cvarh_vr_kdtrig_shotgun_push; // 2831
	float cvarh_vr_kdtrig_shotgun_range; // 2832
	float cvarh_vr_kdtrig_slope; // 2833
	float cvarh_vr_kdtrig_slope_angle; // 2834
	float cvarh_vr_kdtrig_slope_min; // 2835
	float cvarh_vr_kdtrig_slope_on; // 2836
	float cvarh_vr_kdtrig_slope_push; // 2837
	float cvarh_vr_kdtrig_stairs; // 2838
	float cvarh_vr_kdtrig_stairs_min; // 2839
	float cvarh_vr_kdtrig_stairs_on; // 2840
	float cvarh_vr_kdtrig_stairs_push; // 2841
	float cvarh_vr_kdtrig_tackle; // 2842
	float cvarh_vr_kdtrig_tackle_bump; // 2843
	float cvarh_vr_kdtrig_tackle_contact; // 2844
	float cvarh_vr_kdtrig_tackle_cooldown; // 2845
	float cvarh_vr_kdtrig_tackle_face; // 2846
	float cvarh_vr_kdtrig_tackle_feel; // 2847
	float cvarh_vr_kdtrig_tackle_head; // 2848
	float cvarh_vr_kdtrig_tackle_hold; // 2849
	float cvarh_vr_kdtrig_tackle_knock; // 2850
	float cvarh_vr_kdtrig_tackle_leniency; // 2851
	float cvarh_vr_kdtrig_tackle_low; // 2852
	float cvarh_vr_kdtrig_tackle_push; // 2853
	float cvarh_vr_kdtrig_tackle_reach; // 2854
	float cvarh_vr_kdtrig_tackle_runup; // 2855
	float cvarh_vr_kdtrig_tackle_speed; // 2856
	float cvarh_vr_kdtrig_tackle_stamina; // 2857
	float cvarh_vr_kdtrig_tackle_stand; // 2858
	float cvarh_vr_kdtrig_tackle_turn; // 2859
	float cvarh_vr_kdtrig_tackle_weight; // 2860
	float cvarh_vr_kdtrig_test; // 2861
	float cvarh_vr_kdtrig_test_aware; // 2862
	float cvarh_vr_kdtrig_test_class; // 2863
	float cvarh_vr_kdtrig_test_damage; // 2864
	float cvarh_vr_kdtrig_test_dist; // 2865
	float cvarh_vr_kdtrig_test_face; // 2866
	float cvarh_vr_kdtrig_test_health; // 2867
	float cvarh_vr_kdtrig_test_n; // 2868
	float cvarh_vr_kdtrig_test_parry; // 2869
	float cvarh_vr_kdtrig_test_speed; // 2870
	float cvarh_vr_kdtrig_test_wait; // 2871
	float cvarh_vr_kdtrig_test_x; // 2872
	float cvarh_vr_kdtrig_test_y; // 2873
	float cvarh_vr_kdtrig_test_yaw; // 2874
	float cvarh_vr_kdtrig_test_z; // 2875
	float cvarh_vr_kdtrig_thrown; // 2876
	float cvarh_vr_kdtrig_thrown_least; // 2877
	float cvarh_vr_kdtrig_thrown_on; // 2878
	float cvarh_vr_kdtrig_thrown_push; // 2879
	float cvarh_vr_kdtrig_thrown_speed; // 2880
	float cvarh_vr_kdtrig_weight; // 2881
	float cvarh_vr_kdtrig_weight_stagger; // 2882
	float cvarh_vr_kdtrig_weight_topple; // 2883
	float cvarh_vr_kdtrig_wounded; // 2884
	float cvarh_vr_kdtrig_wounded_health; // 2885
	float cvarh_vr_kdtrig_wounded_min; // 2886
	float cvarh_vr_kdtrig_wounded_on; // 2887
	float cvarh_vr_kdtrig_wounded_push; // 2888
	float cvarh_vr_kill_push; // 2889
	float cvarh_vr_knockdown; // 2890
	float cvarh_vr_knockdown_bash; // 2891
	float cvarh_vr_knockdown_chance; // 2892
	float cvarh_vr_knockdown_chance_army; // 2893
	float cvarh_vr_knockdown_chance_crawler; // 2894
	float cvarh_vr_knockdown_chance_demon; // 2895
	float cvarh_vr_knockdown_chance_dog; // 2896
	float cvarh_vr_knockdown_chance_enforcer; // 2897
	float cvarh_vr_knockdown_chance_gremlin; // 2898
	float cvarh_vr_knockdown_chance_hknight; // 2899
	float cvarh_vr_knockdown_chance_knight; // 2900
	float cvarh_vr_knockdown_chance_mummy; // 2901
	float cvarh_vr_knockdown_chance_ogre; // 2902
	float cvarh_vr_knockdown_chance_shambler; // 2903
	float cvarh_vr_knockdown_chance_zombie; // 2904
	float cvarh_vr_knockdown_damage; // 2905
	float cvarh_vr_knockdown_debug; // 2906
	float cvarh_vr_knockdown_getup_force; // 2907
	float cvarh_vr_knockdown_getup_shove; // 2908
	float cvarh_vr_knockdown_getup_shove_late; // 2909
	float cvarh_vr_knockdown_getup_shove_step; // 2910
	float cvarh_vr_knockdown_getup_speed; // 2911
	float cvarh_vr_knockdown_hit_time; // 2912
	float cvarh_vr_knockdown_keep_max; // 2913
	float cvarh_vr_knockdown_keep_time; // 2914
	float cvarh_vr_knockdown_ledge; // 2915
	float cvarh_vr_knockdown_ledge_backpedal; // 2916
	float cvarh_vr_knockdown_ledge_backpedal_balance; // 2917
	float cvarh_vr_knockdown_ledge_backpedal_carry; // 2918
	float cvarh_vr_knockdown_ledge_backpedal_least; // 2919
	float cvarh_vr_knockdown_ledge_backpedal_most; // 2920
	float cvarh_vr_knockdown_ledge_backpedal_push; // 2921
	float cvarh_vr_knockdown_ledge_backpedal_reach; // 2922
	float cvarh_vr_knockdown_ledge_backpedal_speed; // 2923
	float cvarh_vr_knockdown_ledge_backpedal_vary; // 2924
	float cvarh_vr_knockdown_ledge_backpedal_yaw; // 2925
	float cvarh_vr_knockdown_ledge_drop; // 2926
	float cvarh_vr_knockdown_ledge_margin; // 2927
	float cvarh_vr_knockdown_ledge_reach; // 2928
	float cvarh_vr_knockdown_ledge_topple; // 2929
	float cvarh_vr_knockdown_onehand; // 2930
	float cvarh_vr_knockdown_push; // 2931
	float cvarh_vr_knockdown_retry; // 2932
	float cvarh_vr_knockdown_search; // 2933
	float cvarh_vr_knockdown_stamina; // 2934
	float cvarh_vr_knockdown_surprise; // 2935
	float cvarh_vr_knockdown_surprise_angle; // 2936
	float cvarh_vr_knockdown_time_max; // 2937
	float cvarh_vr_knockdown_time_min; // 2938
	float cvarh_vr_knockdown_twohand; // 2939
	float cvarh_vr_knockdown_water_giveup; // 2940
	float cvarh_vr_knockdown_wiggle; // 2941
	float cvarh_vr_legshot_mult; // 2942
	float cvarh_vr_lg_water; // 2943
	float cvarh_vr_lg_water_damage; // 2944
	float cvarh_vr_lg_water_falloff; // 2945
	float cvarh_vr_lg_water_radius; // 2946
	float cvarh_vr_lg_water_self_damage; // 2947
	float cvarh_vr_lg_water_tick_damage; // 2948
	float cvarh_vr_limb_test; // 2949
	float cvarh_vr_limbs; // 2950
	float cvarh_vr_limbs_blast_chance; // 2951
	float cvarh_vr_limbs_blast_radius; // 2952
	float cvarh_vr_limbs_body_speed; // 2953
	float cvarh_vr_limbs_chance_scale; // 2954
	float cvarh_vr_limbs_corpses; // 2955
	float cvarh_vr_limbs_end_fountain; // 2956
	float cvarh_vr_limbs_mass_scale; // 2957
	float cvarh_vr_limbs_max; // 2958
	float cvarh_vr_limbs_zombies; // 2959
	float cvarh_vr_limbshot_mult; // 2960
	float cvarh_vr_magholster; // 2961
	float cvarh_vr_magholster_draw_volume; // 2962
	float cvarh_vr_magholster_flight_time; // 2963
	float cvarh_vr_magholster_land_time; // 2964
	float cvarh_vr_magholster_return_distance; // 2965
	float cvarh_vr_magholster_return_time; // 2966
	float cvarh_vr_magholster_zip_volume; // 2967
	float cvarh_vr_magslide_test; // 2968
	float cvarh_vr_melee_bloodlust; // 2969
	float cvarh_vr_melee_bloodlust_mult; // 2970
	float cvarh_vr_melee_body_damage; // 2971
	float cvarh_vr_melee_body_min_part; // 2972
	float cvarh_vr_melee_body_speed; // 2973
	float cvarh_vr_melee_butt_run; // 2974
	float cvarh_vr_melee_dmg_max; // 2975
	float cvarh_vr_melee_dmg_min; // 2976
	float cvarh_vr_melee_dmg_multiplier; // 2977
	float cvarh_vr_melee_fist_from_x; // 2978
	float cvarh_vr_melee_fist_from_y; // 2979
	float cvarh_vr_melee_fist_from_z; // 2980
	float cvarh_vr_melee_fist_mirror; // 2981
	float cvarh_vr_melee_fist_to_x; // 2982
	float cvarh_vr_melee_fist_to_y; // 2983
	float cvarh_vr_melee_fist_to_z; // 2984
	float cvarh_vr_melee_fist_width; // 2985
	float cvarh_vr_melee_multi_max; // 2986
	float cvarh_vr_melee_pommel_wait; // 2987
	float cvarh_vr_melee_punch_mult; // 2988
	float cvarh_vr_melee_push; // 2989
	float cvarh_vr_melee_push_player; // 2990
	float cvarh_vr_melee_ragdoll_bounce; // 2991
	float cvarh_vr_melee_ragdoll_most; // 2992
	float cvarh_vr_melee_range_multiplier; // 2993
	float cvarh_vr_melee_slap; // 2994
	float cvarh_vr_melee_slap_mult; // 2995
	float cvarh_vr_melee_speed; // 2996
	float cvarh_vr_melee_sweep_test; // 2997
	float cvarh_vr_melee_swish; // 2998
	float cvarh_vr_melee_swish_full; // 2999
	float cvarh_vr_melee_swish_gain; // 3000
	float cvarh_vr_melee_swish_min; // 3001
	float cvarh_vr_melee_swish_sub; // 3002
	float cvarh_vr_melee_wall_hold; // 3003
	float cvarh_vr_melee_wrist_speed; // 3004
	float cvarh_vr_mg1_status; // 3005
	float cvarh_vr_mg3_aggro_groups; // 3006
	float cvarh_vr_mg3_bn_discovered; // 3007
	float cvarh_vr_mg3_bn_start; // 3008
	float cvarh_vr_mg3_btest; // 3009
	float cvarh_vr_mg3_ctest; // 3010
	float cvarh_vr_mg3_ghost_alpha; // 3011
	float cvarh_vr_mg3_mtest; // 3012
	float cvarh_vr_mg3_shubtest; // 3013
	float cvarh_vr_mg3_status; // 3014
	float cvarh_vr_mg3_test; // 3015
	float cvarh_vr_mg3_wtest; // 3016
	float cvarh_vr_mg_horde_test; // 3017
	float cvarh_vr_mg_hub_stage; // 3018
	float cvarh_vr_mg_hub_test; // 3019
	float cvarh_vr_mg_route_stage; // 3020
	float cvarh_vr_mg_trigger_test; // 3021
	float cvarh_vr_mg_world_test; // 3022
	float cvarh_vr_mock_fast; // 3023
	float cvarh_vr_mock_hand_lift; // 3024
	float cvarh_vr_mock_hand_pull; // 3025
	float cvarh_vr_mock_turn_velocity; // 3026
	float cvarh_vr_monster_lean; // 3027
	float cvarh_vr_monster_lean_react; // 3028
	float cvarh_vr_monster_lean_spread; // 3029
	float cvarh_vr_monsters_press_buttons; // 3030
	float cvarh_vr_monsters_press_buttons_mass; // 3031
	float cvarh_vr_nail_scale; // 3032
	float cvarh_vr_nail_speed; // 3033
	float cvarh_vr_nail_test; // 3034
	float cvarh_vr_nailpistol_cooldown; // 3035
	float cvarh_vr_nailpistol_mag; // 3036
	float cvarh_vr_nailpistol_mag_eject_hand; // 3037
	float cvarh_vr_nailpistol_mag_eject_speed; // 3038
	float cvarh_vr_nailpistol_mag_eject_time; // 3039
	game::PrefHandle cvarh_vr_nailpistol_mag_pull; // 3040
	float cvarh_vr_nailpistol_mag_seat_time; // 3041
	float cvarh_vr_nailpistol_screen_ride; // 3042
	float cvarh_vr_nailpistol_slide_cycle; // 3043
	float cvarh_vr_nailpistol_slide_delay; // 3044
	float cvarh_vr_nailpistol_slide_travel; // 3045
	float cvarh_vr_nailpistol_speed; // 3046
	float cvarh_vr_nailpistol_spread; // 3047
	float cvarh_vr_nailpistol_volume; // 3048
	float cvarh_vr_nav; // 3049
	float cvarh_vr_nav_alert; // 3050
	float cvarh_vr_nav_drop_push; // 3051
	float cvarh_vr_nav_level; // 3052
	float cvarh_vr_nav_melee_level; // 3053
	float cvarh_vr_nav_plat_monsters; // 3054
	float cvarh_vr_nav_sidestep; // 3055
	float cvarh_vr_nav_tele_time; // 3056
	float cvarh_vr_nav_test_kinds; // 3057
	float cvarh_vr_nav_trail; // 3058
	float cvarh_vr_nav_trail_carry; // 3059
	float cvarh_vr_nav_trail_search; // 3060
	float cvarh_vr_np_seen_holster; // 3061
	float cvarh_vr_np_seen_prop; // 3062
	float cvarh_vr_np_seen_screen; // 3063
	float cvarh_vr_np_test; // 3064
	game::PrefHandle cvarh_vr_offhandpitch; // 3065
	game::PrefHandle cvarh_vr_offhandyaw; // 3066
	float cvarh_vr_ogre_aim_height; // 3067
	float cvarh_vr_ogre_friendly_care; // 3068
	float cvarh_vr_ogre_friendly_giveup; // 3069
	float cvarh_vr_ogre_friendly_spread; // 3070
	float cvarh_vr_ogre_friendly_step; // 3071
	float cvarh_vr_parry; // 3072
	float cvarh_vr_parry_angle; // 3073
	float cvarh_vr_parry_balance; // 3074
	float cvarh_vr_parry_block_below; // 3075
	float cvarh_vr_parry_cooldown; // 3076
	float cvarh_vr_parry_cooldown_attack; // 3077
	float cvarh_vr_parry_drop_chance; // 3078
	float cvarh_vr_parry_flinch; // 3079
	float cvarh_vr_parry_grip_2h; // 3080
	float cvarh_vr_parry_muzzle_angle; // 3081
	float cvarh_vr_parry_push_enemy; // 3082
	float cvarh_vr_parry_push_player; // 3083
	float cvarh_vr_parry_ragdoll; // 3084
	float cvarh_vr_parry_reach; // 3085
	float cvarh_vr_parry_reduction; // 3086
	float cvarh_vr_parry_repeat; // 3087
	float cvarh_vr_parry_repeat_window; // 3088
	float cvarh_vr_parry_stagger; // 3089
	float cvarh_vr_parry_stagger_frames; // 3090
	float cvarh_vr_parry_stagger_heavy; // 3091
	float cvarh_vr_parry_stagger_max; // 3092
	float cvarh_vr_parry_stagger_min; // 3093
	float cvarh_vr_parry_stagger_sway; // 3094
	float cvarh_vr_parry_stamina; // 3095
	float cvarh_vr_parry_stamina_cost; // 3096
	float cvarh_vr_parry_stamina_cost_2h; // 3097
	float cvarh_vr_parry_stamina_delay; // 3098
	float cvarh_vr_parry_stamina_max; // 3099
	float cvarh_vr_parry_stamina_regen; // 3100
	float cvarh_vr_parry_stamina_warn; // 3101
	float cvarh_vr_parry_test_guard; // 3102
	float cvarh_vr_parry_timed; // 3103
	float cvarh_vr_parry_timed_window; // 3104
	float cvarh_vr_parry_tool_hand; // 3105
	float cvarh_vr_parry_tool_heavy; // 3106
	float cvarh_vr_parry_tool_weapon; // 3107
	float cvarh_vr_parry_unarmed; // 3108
	float cvarh_vr_parry_unarmed_reduction; // 3109
	float cvarh_vr_particle_near_cull; // 3110
	float cvarh_vr_particle_near_fade; // 3111
	float cvarh_vr_pd_test; // 3112
	float cvarh_vr_physsound_living; // 3113
	float cvarh_vr_pickup_float_grace_swat; // 3114
	float cvarh_vr_pickup_float_grace_time; // 3115
	float cvarh_vr_pickup_prop_models; // 3116
	float cvarh_vr_pickup_scale; // 3117
	float cvarh_vr_pickup_test; // 3118
	float cvarh_vr_player_disarm; // 3119
	float cvarh_vr_player_disarm_chance; // 3120
	float cvarh_vr_player_disarm_grab; // 3121
	float cvarh_vr_player_disarm_heavy; // 3122
	float cvarh_vr_player_disarm_jolts; // 3123
	float cvarh_vr_player_disarm_pull; // 3124
	float cvarh_vr_player_disarm_pvp; // 3125
	float cvarh_vr_player_disarm_reach; // 3126
	float cvarh_vr_player_disarm_shot; // 3127
	float cvarh_vr_player_disarm_slip; // 3128
	float cvarh_vr_player_disarm_sound; // 3129
	float cvarh_vr_player_disarm_window; // 3130
	game::PrefHandle cvarh_vr_player_plates; // 3131
	float cvarh_vr_player_plates_morph_time; // 3132
	float cvarh_vr_pmove_bots; // 3133
	float cvarh_vr_poise_chances; // 3134
	float cvarh_vr_portals_ai_test; // 3135
	float cvarh_vr_positional_damage; // 3136
	float cvarh_vr_pp_test; // 3137
	float cvarh_vr_probe_test_spawn; // 3138
	float cvarh_vr_proj_inherit_fast_across; // 3139
	float cvarh_vr_proj_inherit_fast_along; // 3140
	float cvarh_vr_proj_inherit_fast_hand; // 3141
	float cvarh_vr_proj_inherit_lobbed_across; // 3142
	float cvarh_vr_proj_inherit_lobbed_along; // 3143
	float cvarh_vr_proj_inherit_lobbed_hand; // 3144
	float cvarh_vr_proj_inherit_rocket_across; // 3145
	float cvarh_vr_proj_inherit_rocket_along; // 3146
	float cvarh_vr_proj_inherit_rocket_hand; // 3147
	float cvarh_vr_proj_inherit_spray_across; // 3148
	float cvarh_vr_proj_inherit_spray_along; // 3149
	float cvarh_vr_proj_inherit_spray_hand; // 3150
	float cvarh_vr_projinherit_test; // 3151
	float cvarh_vr_prone_height; // 3152
	float cvarh_vr_prop_blow_wear; // 3153
	float cvarh_vr_prop_break_explosive; // 3154
	float cvarh_vr_prop_break_glass; // 3155
	float cvarh_vr_prop_break_metal; // 3156
	float cvarh_vr_prop_break_piece; // 3157
	float cvarh_vr_prop_break_speed; // 3158
	float cvarh_vr_prop_break_stone; // 3159
	float cvarh_vr_prop_break_wood; // 3160
	float cvarh_vr_prop_drop_falls_only; // 3161
	float cvarh_vr_prop_drop_grace; // 3162
	float cvarh_vr_prop_drop_pass_inside; // 3163
	float cvarh_vr_prop_impact_damage; // 3164
	float cvarh_vr_prop_impact_min_mass; // 3165
	float cvarh_vr_prop_impact_min_speed; // 3166
	float cvarh_vr_prop_impact_mult; // 3167
	float cvarh_vr_prop_impact_players; // 3168
	float cvarh_vr_prop_impact_speed_max; // 3169
	float cvarh_vr_prop_impact_test; // 3170
	float cvarh_vr_prop_impact_weight_curve; // 3171
	float cvarh_vr_prop_impact_weight_max; // 3172
	float cvarh_vr_prop_impact_weight_ref; // 3173
	float cvarh_vr_push; // 3174
	float cvarh_vr_qc_scan_share; // 3175
	float cvarh_vr_quad_melee_damage; // 3176
	float cvarh_vr_quad_melee_range; // 3177
	float cvarh_vr_quoth_status; // 3178
	float cvarh_vr_rag1108_test; // 3179
	float cvarh_vr_ragdoll; // 3180
	float cvarh_vr_ragdoll_active; // 3181
	float cvarh_vr_ragdoll_active_drown; // 3182
	float cvarh_vr_ragdoll_active_env; // 3183
	float cvarh_vr_ragdoll_active_getup; // 3184
	float cvarh_vr_ragdoll_active_guard; // 3185
	float cvarh_vr_ragdoll_active_stagger; // 3186
	float cvarh_vr_ragdoll_grab; // 3187
	float cvarh_vr_ragdoll_max; // 3188
	float cvarh_vr_ragimpact; // 3189
	float cvarh_vr_ragimpact_crush; // 3190
	float cvarh_vr_ragimpact_crush_big; // 3191
	float cvarh_vr_ragimpact_crush_big_max; // 3192
	float cvarh_vr_ragimpact_crush_cushion; // 3193
	float cvarh_vr_ragimpact_crush_mass; // 3194
	float cvarh_vr_ragimpact_crush_pop; // 3195
	float cvarh_vr_ragimpact_crush_push; // 3196
	float cvarh_vr_ragimpact_crush_speed; // 3197
	float cvarh_vr_ragimpact_crush_standing; // 3198
	float cvarh_vr_ragimpact_crush_wear; // 3199
	float cvarh_vr_ragimpact_curve; // 3200
	float cvarh_vr_ragimpact_curve_ref; // 3201
	float cvarh_vr_ragimpact_damage; // 3202
	float cvarh_vr_ragimpact_dent; // 3203
	float cvarh_vr_ragimpact_drag_speed; // 3204
	float cvarh_vr_ragimpact_head; // 3205
	float cvarh_vr_ragimpact_held_speed; // 3206
	float cvarh_vr_ragimpact_limb; // 3207
	float cvarh_vr_ragimpact_max; // 3208
	float cvarh_vr_ragimpact_min_speed; // 3209
	float cvarh_vr_ragimpact_mult; // 3210
	float cvarh_vr_ragimpact_piece_hp; // 3211
	float cvarh_vr_ragimpact_stomp; // 3212
	float cvarh_vr_ragimpact_stomp_bounce; // 3213
	float cvarh_vr_ragimpact_stomp_heavy; // 3214
	float cvarh_vr_ragimpact_stomp_speed; // 3215
	float cvarh_vr_ragimpact_time; // 3216
	float cvarh_vr_ragimpact_wear; // 3217
	int _3218[1];
	float cvarh_vr_ragknock_air; // 3219
	float cvarh_vr_ragknock_down; // 3220
	float cvarh_vr_ragknock_low; // 3221
	float cvarh_vr_ragknock_low_ratio; // 3222
	float cvarh_vr_ragknock_stagger; // 3223
	float cvarh_vr_ragknock_sure; // 3224
	float cvarh_vr_ragsmash; // 3225
	float cvarh_vr_ragsmash_cooldown; // 3226
	float cvarh_vr_ragsmash_decal_size; // 3227
	float cvarh_vr_ragsmash_full_speed; // 3228
	float cvarh_vr_ragsmash_min_speed; // 3229
	float cvarh_vr_ragsmash_test; // 3230
	float cvarh_vr_ragsmash_volume; // 3231
	float cvarh_vr_rangedknights_dual; // 3232
	float cvarh_vr_rangedknights_w_chainsaw; // 3233
	float cvarh_vr_rangedknights_w_crossbow; // 3234
	float cvarh_vr_rangedknights_w_gun; // 3235
	float cvarh_vr_rangedknights_w_sword; // 3236
	float cvarh_vr_rangedknights_xbow_sword; // 3237
	float cvarh_vr_reload_battery_smoke_time; // 3238
	float cvarh_vr_reload_battery_sparks; // 3239
	float cvarh_vr_reload_bump_speed; // 3240
	float cvarh_vr_reload_contact; // 3241
	float cvarh_vr_reload_contact_angle; // 3242
	float cvarh_vr_reload_contact_leniency; // 3243
	float cvarh_vr_reload_debug; // 3244
	float cvarh_vr_reload_eject_button; // 3245
	float cvarh_vr_reload_eject_cooldown; // 3246
	game::PrefHandle cvarh_vr_reload_front; // 3247
	float cvarh_vr_reload_front_angle; // 3248
	float cvarh_vr_reload_haptics; // 3249
	float cvarh_vr_reload_hit_reach; // 3250
	float cvarh_vr_reload_loose_max; // 3251
	float cvarh_vr_reload_loose_time; // 3252
	float cvarh_vr_reload_mag_light_radius; // 3253
	float cvarh_vr_reload_mag_light_x; // 3254
	float cvarh_vr_reload_mag_light_y; // 3255
	float cvarh_vr_reload_mag_light_z; // 3256
	float cvarh_vr_reload_mag_nail_radius; // 3257
	float cvarh_vr_reload_mag_nail_x; // 3258
	float cvarh_vr_reload_mag_nail_y; // 3259
	float cvarh_vr_reload_mag_nail_z; // 3260
	float cvarh_vr_reload_mag_npistol_radius; // 3261
	float cvarh_vr_reload_mag_npistol_x; // 3262
	float cvarh_vr_reload_mag_npistol_y; // 3263
	float cvarh_vr_reload_mag_npistol_z; // 3264
	float cvarh_vr_reload_mag_release; // 3265
	float cvarh_vr_reload_mag_seat_time; // 3266
	float cvarh_vr_reload_mag_snail_radius; // 3267
	float cvarh_vr_reload_mag_snail_x; // 3268
	float cvarh_vr_reload_mag_snail_y; // 3269
	float cvarh_vr_reload_mag_snail_z; // 3270
	float cvarh_vr_reload_mode; // 3271
	float cvarh_vr_reload_mode_adplasma; // 3272
	float cvarh_vr_reload_mode_gl; // 3273
	float cvarh_vr_reload_mode_light; // 3274
	float cvarh_vr_reload_mode_nail; // 3275
	float cvarh_vr_reload_mode_npistol; // 3276
	float cvarh_vr_reload_mode_prox; // 3277
	float cvarh_vr_reload_mode_revolver; // 3278
	float cvarh_vr_reload_mode_rl; // 3279
	float cvarh_vr_reload_mode_shot; // 3280
	float cvarh_vr_reload_mode_snail; // 3281
	float cvarh_vr_reload_mode_sshot; // 3282
	float cvarh_vr_reload_mode_widow; // 3283
	float cvarh_vr_reload_port_adplasma_radius; // 3284
	float cvarh_vr_reload_port_gl_radius; // 3285
	float cvarh_vr_reload_port_light_radius; // 3286
	float cvarh_vr_reload_port_nail_radius; // 3287
	float cvarh_vr_reload_port_npistol_radius; // 3288
	float cvarh_vr_reload_port_prox_radius; // 3289
	float cvarh_vr_reload_port_revolver_radius; // 3290
	float cvarh_vr_reload_port_rl_radius; // 3291
	float cvarh_vr_reload_port_shot_radius; // 3292
	float cvarh_vr_reload_port_snail_radius; // 3293
	float cvarh_vr_reload_port_sshot_radius; // 3294
	float cvarh_vr_reload_port_widow_radius; // 3295
	float cvarh_vr_reload_pouch_angle; // 3296
	float cvarh_vr_reload_pouch_catch; // 3297
	float cvarh_vr_reload_pouch_catch_reach; // 3298
	float cvarh_vr_reload_pouch_clearance; // 3299
	float cvarh_vr_reload_pouch_contact; // 3300
	float cvarh_vr_reload_pouch_light; // 3301
	float cvarh_vr_reload_pouch_mag_angle; // 3302
	float cvarh_vr_reload_pouch_mag_contact; // 3303
	float cvarh_vr_reload_pouch_mag_slots; // 3304
	float cvarh_vr_reload_pouch_nail; // 3305
	float cvarh_vr_reload_pouch_npistol; // 3306
	float cvarh_vr_reload_pouch_shot; // 3307
	float cvarh_vr_reload_pouch_snail; // 3308
	float cvarh_vr_reload_pouch_sshot; // 3309
	float cvarh_vr_reload_pouch_sshot_angle; // 3310
	float cvarh_vr_reload_pouch_sshot_contact; // 3311
	float cvarh_vr_reload_pull_apart; // 3312
	float cvarh_vr_reload_pull_reach; // 3313
	float cvarh_vr_reload_pull_snap; // 3314
	float cvarh_vr_reload_pull_speed; // 3315
	float cvarh_vr_reload_reinsert_clearance; // 3316
	float cvarh_vr_reload_reinsert_time; // 3317
	float cvarh_vr_reload_shell_pairs; // 3318
	float cvarh_vr_reload_speed; // 3319
	game::PrefHandle cvarh_vr_reload_ssg_break; // 3320
	game::PrefHandle cvarh_vr_reload_ssg_close_auto; // 3321
	game::PrefHandle cvarh_vr_reload_ssg_close_button; // 3322
	game::PrefHandle cvarh_vr_reload_ssg_close_flick; // 3323
	game::PrefHandle cvarh_vr_reload_ssg_close_hit; // 3324
	game::PrefHandle cvarh_vr_reload_ssg_close_pry; // 3325
	float cvarh_vr_reload_ssg_hit_after_load; // 3326
	float cvarh_vr_reload_ssg_hit_close_angle; // 3327
	float cvarh_vr_reload_ssg_hit_close_speed; // 3328
	float cvarh_vr_reload_ssg_hit_open_angle; // 3329
	float cvarh_vr_reload_ssg_hit_open_speed; // 3330
	float cvarh_vr_reload_ssg_hit_reach; // 3331
	float cvarh_vr_reload_ssg_open_angle; // 3332
	game::PrefHandle cvarh_vr_reload_ssg_open_button; // 3333
	game::PrefHandle cvarh_vr_reload_ssg_open_flick; // 3334
	game::PrefHandle cvarh_vr_reload_ssg_open_hit; // 3335
	game::PrefHandle cvarh_vr_reload_ssg_pry; // 3336
	float cvarh_vr_reload_test; // 3337
	float cvarh_vr_reload_volume; // 3338
	float cvarh_vr_revgrip_blocked_pulse; // 3339
	float cvarh_vr_revgrip_flip_time; // 3340
	float cvarh_vr_revgrip_forcegrab; // 3341
	float cvarh_vr_revgrip_volume; // 3342
	float cvarh_vr_revolver_close_button; // 3343
	float cvarh_vr_revolver_close_flick_angle; // 3344
	float cvarh_vr_revolver_close_flick_speed; // 3345
	float cvarh_vr_revolver_close_flick_time; // 3346
	float cvarh_vr_revolver_close_push; // 3347
	float cvarh_vr_revolver_close_push_speed; // 3348
	float cvarh_vr_revolver_cock_time; // 3349
	float cvarh_vr_revolver_cooldown; // 3350
	float cvarh_vr_revolver_dmg_random; // 3351
	float cvarh_vr_revolver_eject_cone; // 3352
	float cvarh_vr_revolver_eject_impulse; // 3353
	float cvarh_vr_revolver_eject_rod; // 3354
	float cvarh_vr_revolver_eject_rod_reach; // 3355
	float cvarh_vr_revolver_eject_rod_speed; // 3356
	float cvarh_vr_revolver_eject_speed; // 3357
	float cvarh_vr_revolver_eject_travel; // 3358
	float cvarh_vr_revolver_eject_turn; // 3359
	float cvarh_vr_revolver_eject_window; // 3360
	float cvarh_vr_revolver_flick_hand_cap; // 3361
	float cvarh_vr_revolver_flick_hand_weight; // 3362
	float cvarh_vr_revolver_flick_motion_time; // 3363
	float cvarh_vr_revolver_flick_sustain; // 3364
	float cvarh_vr_revolver_flick_wrist_lever; // 3365
	float cvarh_vr_revolver_hand_reach; // 3366
	float cvarh_vr_revolver_heavy_health; // 3367
	float cvarh_vr_revolver_heavy_mult; // 3368
	float cvarh_vr_revolver_open_button; // 3369
	float cvarh_vr_revolver_open_flick; // 3370
	float cvarh_vr_revolver_open_flick_angle; // 3371
	float cvarh_vr_revolver_open_flick_arm_share; // 3372
	float cvarh_vr_revolver_open_flick_speed; // 3373
	float cvarh_vr_revolver_open_flick_time; // 3374
	float cvarh_vr_revolver_open_swing_hold; // 3375
	game::PrefHandle cvarh_vr_revolver_shell_pairs; // 3376
	float cvarh_vr_revolver_smoke; // 3377
	float cvarh_vr_revolver_spent_first; // 3378
	float cvarh_vr_revolver_spin; // 3379
	float cvarh_vr_revolver_spin_friction; // 3380
	float cvarh_vr_revolver_spin_hold; // 3381
	float cvarh_vr_revolver_spin_max; // 3382
	float cvarh_vr_revolver_spin_mult; // 3383
	float cvarh_vr_revolver_spin_speed; // 3384
	float cvarh_vr_revolver_spread; // 3385
	float cvarh_vr_revolver_volume; // 3386
	float cvarh_vr_rig2anim_check_failed; // 3387
	float cvarh_vr_rig2anim_check_passed; // 3388
	float cvarh_vr_rogue_status; // 3389
	float cvarh_vr_ruleset; // 3390
	float cvarh_vr_run_allelites; // 3391
	float cvarh_vr_run_armoredfoes; // 3392
	float cvarh_vr_run_enemycount; // 3393
	float cvarh_vr_run_enemyrandom; // 3394
	float cvarh_vr_run_glasscannon; // 3395
	float cvarh_vr_run_hubgo; // 3396
	float cvarh_vr_run_ironman; // 3397
	float cvarh_vr_run_meleeonly; // 3398
	float cvarh_vr_run_pickups; // 3399
	float cvarh_vr_run_rangedknights; // 3400
	float cvarh_vr_run_seed; // 3401
	float cvarh_vr_run_startgun; // 3402
	float cvarh_vr_run_startmelee; // 3403
	float cvarh_vr_run_test_a; // 3404
	float cvarh_vr_run_test_b; // 3405
	float cvarh_vr_run_test_c; // 3406
	float cvarh_vr_run_test_step; // 3407
	float cvarh_vr_run_test_tally; // 3408
	float cvarh_vr_run_wildweapons; // 3409
	float cvarh_vr_runpickups_test; // 3410
	float cvarh_vr_runsetup_ask; // 3411
	float cvarh_vr_rv_test; // 3412
	float cvarh_vr_selfshot; // 3413
	float cvarh_vr_selfshot_damage; // 3414
	float cvarh_vr_selfshot_debug; // 3415
	float cvarh_vr_selfshot_test; // 3416
	float cvarh_vr_shaft; // 3417
	float cvarh_vr_shaft_margin; // 3418
	float cvarh_vr_shock_burns; // 3419
	float cvarh_vr_shock_death; // 3420
	float cvarh_vr_shock_death_time; // 3421
	float cvarh_vr_shock_hit_test; // 3422
	float cvarh_vr_shock_living; // 3423
	float cvarh_vr_shock_living_time; // 3424
	float cvarh_vr_shock_sound; // 3425
	float cvarh_vr_shockarcs_test; // 3426
	float cvarh_vr_shot_push; // 3427
	float cvarh_vr_shot_push_lightning; // 3428
	float cvarh_vr_shot_push_nail; // 3429
	float cvarh_vr_shot_push_pellet; // 3430
	float cvarh_vr_shot_push_speed; // 3431
	float cvarh_vr_shot_push_supernail; // 3432
	float cvarh_vr_shove_push_onehand; // 3433
	float cvarh_vr_shove_push_twohand; // 3434
	float cvarh_vr_shove_run_carry; // 3435
	float cvarh_vr_shove_speed; // 3436
	float cvarh_vr_shove_stamina; // 3437
	float cvarh_vr_shove_stamina_cost; // 3438
	float cvarh_vr_shove_stamina_cost_2h; // 3439
	float cvarh_vr_smallgibs; // 3440
	float cvarh_vr_smallgibs_blades; // 3441
	float cvarh_vr_smallgibs_blow_burst; // 3442
	float cvarh_vr_smallgibs_blow_grace; // 3443
	float cvarh_vr_smallgibs_blunt; // 3444
	float cvarh_vr_smallgibs_brains; // 3445
	float cvarh_vr_smallgibs_brains_burst; // 3446
	float cvarh_vr_smallgibs_brains_mass; // 3447
	float cvarh_vr_smallgibs_brains_mult_dog; // 3448
	float cvarh_vr_smallgibs_brains_mult_eel; // 3449
	float cvarh_vr_smallgibs_brains_mult_enforcer; // 3450
	float cvarh_vr_smallgibs_brains_mult_fiend; // 3451
	float cvarh_vr_smallgibs_brains_mult_fish; // 3452
	float cvarh_vr_smallgibs_brains_mult_gremlin; // 3453
	float cvarh_vr_smallgibs_brains_mult_grunt; // 3454
	float cvarh_vr_smallgibs_brains_mult_hellknight; // 3455
	float cvarh_vr_smallgibs_brains_mult_knight; // 3456
	float cvarh_vr_smallgibs_brains_mult_mummy; // 3457
	float cvarh_vr_smallgibs_brains_mult_ogre; // 3458
	float cvarh_vr_smallgibs_brains_mult_scourge; // 3459
	float cvarh_vr_smallgibs_brains_mult_scrag; // 3460
	float cvarh_vr_smallgibs_brains_mult_shambler; // 3461
	float cvarh_vr_smallgibs_brains_mult_vore; // 3462
	float cvarh_vr_smallgibs_brains_mult_zombie; // 3463
	float cvarh_vr_smallgibs_brains_pop; // 3464
	float cvarh_vr_smallgibs_brains_size; // 3465
	float cvarh_vr_smallgibs_brains_speed; // 3466
	float cvarh_vr_smallgibs_brains_up; // 3467
	float cvarh_vr_smallgibs_burst; // 3468
	float cvarh_vr_smallgibs_curve; // 3469
	float cvarh_vr_smallgibs_damage_per_gib; // 3470
	float cvarh_vr_smallgibs_destroy; // 3471
	float cvarh_vr_smallgibs_explosions; // 3472
	float cvarh_vr_smallgibs_full_damage; // 3473
	float cvarh_vr_smallgibs_gibbing; // 3474
	float cvarh_vr_smallgibs_grace; // 3475
	float cvarh_vr_smallgibs_mass; // 3476
	float cvarh_vr_smallgibs_max; // 3477
	float cvarh_vr_smallgibs_min_damage; // 3478
	float cvarh_vr_smallgibs_mult_dog; // 3479
	float cvarh_vr_smallgibs_mult_eel; // 3480
	float cvarh_vr_smallgibs_mult_enforcer; // 3481
	float cvarh_vr_smallgibs_mult_fiend; // 3482
	float cvarh_vr_smallgibs_mult_fish; // 3483
	float cvarh_vr_smallgibs_mult_gremlin; // 3484
	float cvarh_vr_smallgibs_mult_grunt; // 3485
	float cvarh_vr_smallgibs_mult_hellknight; // 3486
	float cvarh_vr_smallgibs_mult_knight; // 3487
	float cvarh_vr_smallgibs_mult_mummy; // 3488
	float cvarh_vr_smallgibs_mult_ogre; // 3489
	float cvarh_vr_smallgibs_mult_scourge; // 3490
	float cvarh_vr_smallgibs_mult_scrag; // 3491
	float cvarh_vr_smallgibs_mult_shambler; // 3492
	float cvarh_vr_smallgibs_mult_vore; // 3493
	float cvarh_vr_smallgibs_mult_zombie; // 3494
	float cvarh_vr_smallgibs_nails; // 3495
	float cvarh_vr_smallgibs_other; // 3496
	float cvarh_vr_smallgibs_per_hit; // 3497
	float cvarh_vr_smallgibs_player; // 3498
	float cvarh_vr_smallgibs_props; // 3499
	float cvarh_vr_smallgibs_saw_interval; // 3500
	float cvarh_vr_smallgibs_shots; // 3501
	float cvarh_vr_smallgibs_size_max; // 3502
	float cvarh_vr_smallgibs_size_min; // 3503
	float cvarh_vr_smallgibs_speed; // 3504
	float cvarh_vr_smallgibs_speed_burst; // 3505
	float cvarh_vr_smallgibs_speed_corpse; // 3506
	float cvarh_vr_smallgibs_speed_explosions; // 3507
	float cvarh_vr_smallgibs_speed_gibbing; // 3508
	float cvarh_vr_smallgibs_speed_guns; // 3509
	float cvarh_vr_smallgibs_speed_melee; // 3510
	float cvarh_vr_smallgibs_speed_other; // 3511
	float cvarh_vr_smallgibs_speed_saw; // 3512
	float cvarh_vr_smallgibs_speed_thrown; // 3513
	float cvarh_vr_smallgibs_stomp; // 3514
	float cvarh_vr_smallgibs_stomp_speed; // 3515
	float cvarh_vr_smallgibs_test; // 3516
	float cvarh_vr_smallgibs_test_blasts; // 3517
	float cvarh_vr_smallgibs_test_crowd; // 3518
	float cvarh_vr_smallgibs_test_dist; // 3519
	float cvarh_vr_smallgibs_test_dmg; // 3520
	float cvarh_vr_smallgibs_test_dummy; // 3521
	float cvarh_vr_smallgibs_test_hand; // 3522
	float cvarh_vr_smallgibs_test_n; // 3523
	float cvarh_vr_smallgibs_time; // 3524
	float cvarh_vr_smallgibs_trace; // 3525
	float cvarh_vr_smallgibs_up; // 3526
	float cvarh_vr_smallgibs_up_burst; // 3527
	float cvarh_vr_smallgibs_up_corpse; // 3528
	float cvarh_vr_smallgibs_up_explosions; // 3529
	float cvarh_vr_smallgibs_up_gibbing; // 3530
	float cvarh_vr_smallgibs_up_guns; // 3531
	float cvarh_vr_smallgibs_up_melee; // 3532
	float cvarh_vr_smallgibs_up_other; // 3533
	float cvarh_vr_smallgibs_up_saw; // 3534
	float cvarh_vr_smallgibs_up_thrown; // 3535
	float cvarh_vr_snap_turn; // 3536
	float cvarh_vr_snd_hit_layer; // 3537
	float cvarh_vr_snd_pitch_jitter; // 3538
	float cvarh_vr_sphit_test; // 3539
	float cvarh_vr_ssg_fire_anim_speed; // 3540
	float cvarh_vr_stamina_exhausted_damage; // 3541
	float cvarh_vr_stamina_exhausted_push; // 3542
	float cvarh_vr_stealth_ambush_deaf; // 3543
	float cvarh_vr_stealth_chase_predict; // 3544
	float cvarh_vr_stealth_chase_tele; // 3545
	float cvarh_vr_stealth_chase_trail; // 3546
	float cvarh_vr_stealth_contact; // 3547
	float cvarh_vr_stealth_corpses; // 3548
	float cvarh_vr_stealth_crouch; // 3549
	float cvarh_vr_stealth_debug; // 3550
	float cvarh_vr_stealth_flashlight; // 3551
	float cvarh_vr_stealth_gates; // 3552
	float cvarh_vr_stealth_glimpse; // 3553
	float cvarh_vr_stealth_graze; // 3554
	float cvarh_vr_stealth_hunt_clue; // 3555
	float cvarh_vr_stealth_investigate; // 3556
	float cvarh_vr_stealth_light_bright; // 3557
	float cvarh_vr_stealth_light_dark; // 3558
	float cvarh_vr_stealth_light_force; // 3559
	float cvarh_vr_stealth_lose; // 3560
	float cvarh_vr_stealth_lose_far; // 3561
	float cvarh_vr_stealth_lose_time; // 3562
	float cvarh_vr_stealth_marks; // 3563
	float cvarh_vr_stealth_meter; // 3564
	float cvarh_vr_stealth_meter_decay; // 3565
	float cvarh_vr_stealth_meter_time; // 3566
	float cvarh_vr_stealth_noise; // 3567
	float cvarh_vr_stealth_noise_absorb; // 3568
	float cvarh_vr_stealth_noise_blasts; // 3569
	float cvarh_vr_stealth_noise_guns; // 3570
	float cvarh_vr_stealth_noise_melee; // 3571
	float cvarh_vr_stealth_noise_props; // 3572
	float cvarh_vr_stealth_noise_run; // 3573
	float cvarh_vr_stealth_noise_solid; // 3574
	float cvarh_vr_stealth_noise_wall; // 3575
	float cvarh_vr_stealth_peripheral; // 3576
	float cvarh_vr_stealth_run_speed; // 3577
	float cvarh_vr_stealth_scout_time; // 3578
	float cvarh_vr_stealth_search_time; // 3579
	float cvarh_vr_stealth_seethrough; // 3580
	float cvarh_vr_stealth_senses; // 3581
	float cvarh_vr_stealth_sensitive; // 3582
	float cvarh_vr_stealth_sensitive_time; // 3583
	float cvarh_vr_stealth_share_hear; // 3584
	float cvarh_vr_stealth_share_near; // 3585
	float cvarh_vr_stealth_share_view; // 3586
	float cvarh_vr_stealth_sight_range; // 3587
	float cvarh_vr_stealth_sneak; // 3588
	float cvarh_vr_stealth_still; // 3589
	float cvarh_vr_stealth_test; // 3590
	float cvarh_vr_stealth_test_count; // 3591
	float cvarh_vr_stealth_test_kinds; // 3592
	float cvarh_vr_stealth_test_quitclient; // 3593
	float cvarh_vr_stealth_torch; // 3594
	float cvarh_vr_stealth_turn; // 3595
	float cvarh_vr_strike_stamina; // 3596
	float cvarh_vr_strike_stamina_cost; // 3597
	float cvarh_vr_strike_stamina_cost_2h; // 3598
	float cvarh_vr_strike_stamina_punch; // 3599
	float cvarh_vr_superaxe_burst_window; // 3600
	float cvarh_vr_sword_damage_mult; // 3601
	float cvarh_vr_systems_test; // 3602
	float cvarh_vr_teeth; // 3603
	float cvarh_vr_teeth_blunt; // 3604
	float cvarh_vr_teeth_hardness; // 3605
	float cvarh_vr_teeth_mass; // 3606
	float cvarh_vr_teeth_per_enemy; // 3607
	float cvarh_vr_teeth_per_hit; // 3608
	float cvarh_vr_teeth_size; // 3609
	float cvarh_vr_teeth_speed; // 3610
	float cvarh_vr_test_aimcone; // 3611
	float cvarh_vr_test_axe; // 3612
	float cvarh_vr_test_axe_at; // 3613
	float cvarh_vr_test_axe_damage; // 3614
	float cvarh_vr_test_axe_dist; // 3615
	float cvarh_vr_test_axe_host; // 3616
	float cvarh_vr_test_axe_loft; // 3617
	float cvarh_vr_test_axe_side; // 3618
	float cvarh_vr_test_axe_speed; // 3619
	float cvarh_vr_test_axe_up; // 3620
	float cvarh_vr_test_axe_weapon; // 3621
	float cvarh_vr_test_axe_what; // 3622
	float cvarh_vr_test_collect_chamber_off; // 3623
	float cvarh_vr_test_cut; // 3624
	float cvarh_vr_test_drop_height; // 3625
	float cvarh_vr_test_fling_at; // 3626
	float cvarh_vr_test_fling_away; // 3627
	float cvarh_vr_test_fling_speed; // 3628
	float cvarh_vr_test_give_ad; // 3629
	float cvarh_vr_test_give_flags; // 3630
	float cvarh_vr_test_give_variant; // 3631
	float cvarh_vr_test_give_wid; // 3632
	float cvarh_vr_test_grenade_dist; // 3633
	float cvarh_vr_test_grenade_height; // 3634
	float cvarh_vr_test_grenade_shot; // 3635
	float cvarh_vr_test_grenade_yours; // 3636
	float cvarh_vr_test_guard; // 3637
	float cvarh_vr_test_held_destroy; // 3638
	float cvarh_vr_test_held_hand; // 3639
	float cvarh_vr_test_held_pick; // 3640
	float cvarh_vr_test_hit; // 3641
	float cvarh_vr_test_hit_all; // 3642
	float cvarh_vr_test_hit_calm; // 3643
	float cvarh_vr_test_hit_damage; // 3644
	float cvarh_vr_test_hit_watch; // 3645
	float cvarh_vr_test_humlook_dye; // 3646
	float cvarh_vr_test_humlook_glow; // 3647
	float cvarh_vr_test_humlook_glow_share; // 3648
	float cvarh_vr_test_hurt; // 3649
	float cvarh_vr_test_kill; // 3650
	float cvarh_vr_test_magslide_first; // 3651
	float cvarh_vr_test_magslide_frames; // 3652
	float cvarh_vr_test_magslide_full; // 3653
	float cvarh_vr_test_magslide_last; // 3654
	float cvarh_vr_test_magslide_mode; // 3655
	float cvarh_vr_test_magslide_off; // 3656
	float cvarh_vr_test_magslide_step; // 3657
	float cvarh_vr_test_magslide_x; // 3658
	float cvarh_vr_test_magslide_y; // 3659
	float cvarh_vr_test_magslide_z; // 3660
	float cvarh_vr_test_meleearc; // 3661
	float cvarh_vr_test_monsters; // 3662
	float cvarh_vr_test_projectile; // 3663
	float cvarh_vr_test_projectile_side; // 3664
	float cvarh_vr_test_shove_run; // 3665
	float cvarh_vr_test_spawn; // 3666
	float cvarh_vr_test_spawn_dead; // 3667
	float cvarh_vr_test_spawn_dist; // 3668
	float cvarh_vr_test_spawn_facing; // 3669
	float cvarh_vr_test_spawn_flags; // 3670
	float cvarh_vr_test_spawn_hold; // 3671
	float cvarh_vr_test_spawn_tilt; // 3672
	float cvarh_vr_test_spawn_yaw; // 3673
	float cvarh_vr_test_throw_up_body; // 3674
	float cvarh_vr_test_throw_up_speed; // 3675
	float cvarh_vr_test_walltorch_shot; // 3676
	float cvarh_vr_test_weaponinst; // 3677
	float cvarh_vr_test_weaponinst_slot; // 3678
	float cvarh_vr_throw_2h_damage; // 3679
	float cvarh_vr_throw_2h_melee_immune; // 3680
	float cvarh_vr_throw_2h_nomelee; // 3681
	float cvarh_vr_throw_2h_window; // 3682
	float cvarh_vr_throw_assist; // 3683
	float cvarh_vr_throw_assist_cone; // 3684
	float cvarh_vr_throw_assist_full; // 3685
	float cvarh_vr_throw_assist_range; // 3686
	float cvarh_vr_throw_assist_speed; // 3687
	float cvarh_vr_throw_assist_strength; // 3688
	float cvarh_vr_throw_gravity; // 3689
	float cvarh_vr_throw_heavy_exp; // 3690
	float cvarh_vr_throw_heavy_from; // 3691
	float cvarh_vr_throw_heavy_max; // 3692
	float cvarh_vr_throw_inherit; // 3693
	float cvarh_vr_throw_kill_push; // 3694
	float cvarh_vr_throw_max_speed; // 3695
	float cvarh_vr_throw_point_align; // 3696
	float cvarh_vr_throw_point_rev_blade; // 3697
	float cvarh_vr_throw_point_rev_pole; // 3698
	float cvarh_vr_throw_point_spin; // 3699
	float cvarh_vr_throw_point_time; // 3700
	float cvarh_vr_throw_self_grace; // 3701
	float cvarh_vr_throw_spin_max; // 3702
	float cvarh_vr_throw_weight_influence; // 3703
	float cvarh_vr_timescale; // 3704
	float cvarh_vr_timescale_ramp; // 3705
	float cvarh_vr_trailer_log; // 3706
	float cvarh_vr_trailer_reset; // 3707
	float cvarh_vr_tutorial_goto; // 3708
	float cvarh_vr_tutorial_started; // 3709
	float cvarh_vr_v1116_test; // 3710
	float cvarh_vr_verbosebots; // 3711
	float cvarh_vr_walltorch; // 3712
	float cvarh_vr_walltorch_damage; // 3713
	float cvarh_vr_walltorch_die_time; // 3714
	float cvarh_vr_walltorch_forcegrab; // 3715
	float cvarh_vr_walltorch_grab_time; // 3716
	float cvarh_vr_walltorch_hits; // 3717
	float cvarh_vr_walltorch_reach; // 3718
	float cvarh_vr_walltorch_relight; // 3719
	float cvarh_vr_walltorch_shot; // 3720
	float cvarh_vr_water_jump; // 3721
	float cvarh_vr_waterzap_test; // 3722
	float cvarh_vr_weapon_catch_window; // 3723
	game::PrefHandle cvarh_vr_weapon_cycle_mode; // 3724
	game::PrefHandle cvarh_vr_weapon_grip_mode; // 3725
	float cvarh_vr_weapon_load_grace; // 3726
	float cvarh_vr_weapon_throw_damage_mult; // 3727
	float cvarh_vr_weapon_throw_velocity_mult; // 3728
	float cvarh_vr_weapondrop_particles; // 3729
	float cvarh_vr_weight_drop_velocity; // 3730
	float cvarh_vr_wofs_w_heft_05; // 3731
	float cvarh_vr_wofs_wpntxtmode_37; // 3732
	float cvarh_vr_wofs_wpntxtmode_39; // 3733
	float cvarh_vr_world_scale; // 3734
	float cvarh_vr_worn_backpack_debug; // 3735
	float cvarh_vr_worn_backpack_dknight_pitch; // 3736
	float cvarh_vr_worn_backpack_dknight_scale; // 3737
	float cvarh_vr_worn_backpack_dknight_yaw; // 3738
	float cvarh_vr_worn_backpack_dknight_z; // 3739
	float cvarh_vr_worn_backpack_grunt_pitch; // 3740
	float cvarh_vr_worn_backpack_grunt_scale; // 3741
	float cvarh_vr_worn_backpack_grunt_yaw; // 3742
	float cvarh_vr_worn_backpack_grunt_z; // 3743
	float cvarh_vr_worn_backpack_hit_ref; // 3744
	float cvarh_vr_worn_backpack_hit_roll; // 3745
	float cvarh_vr_worn_backpack_impact; // 3746
	float cvarh_vr_worn_backpack_knight_pitch; // 3747
	float cvarh_vr_worn_backpack_knight_scale; // 3748
	float cvarh_vr_worn_backpack_knight_yaw; // 3749
	float cvarh_vr_worn_backpack_knight_z; // 3750
	float cvarh_vr_worn_backpack_lift_force; // 3751
	float cvarh_vr_worn_backpack_lift_hold; // 3752
	float cvarh_vr_worn_backpack_lift_stiffness; // 3753
	float cvarh_vr_worn_backpack_lod_near; // 3754
	float cvarh_vr_worn_backpack_pool; // 3755
	float cvarh_vr_worn_backpack_pool_blast; // 3756
	float cvarh_vr_worn_backpack_pool_fire; // 3757
	float cvarh_vr_worn_backpack_reserve; // 3758
	float cvarh_vr_worn_backpack_two_hand_mult; // 3759
	float cvarh_vr_worn_backpack_volume; // 3760
	float cvarh_vr_wornpack_test; // 3761
	float cvarh_vr_wounds_wet_time; // 3762
	int _3763[2];
	float vr_weapondrop_particles_on; // 3765
	float vr_forcegrabbable_return; // 3766
	float vr_grab_gibs_level; // 3767
	int _3768[1];
	float vr_save_campaign; // 3769
	int _3770[1];
	float vr_save_packmask; // 3771
	int _3772[7];
	float vr_have_lava; // 3779
	float vr_have_multirockets; // 3780
	float vr_have_plasma; // 3781
	float vr_have_wetsuit; // 3782
	float vr_have_empathy; // 3783
	float vr_have_horn; // 3784
	float vr_have_shield; // 3785
	float vr_have_belt; // 3786
	float vr_have_equake; // 3787
	float vr_have_sphere; // 3788
	float vr_have_fireball; // 3789
	float vr_have_lavarock; // 3790
	float vr_have_statue; // 3791
	float vr_have_ctf; // 3792
	float vr_have_superaxe; // 3793
	float vr_pack_refreshed; // 3794
	int _3795[10];
	float wi_owned_late; // 3805
	int _3806[14];
	float vr_hot_any_until; // 3820
	float qvr_weaponinst_next; // 3821
	float qvr_weaponinst_idtop; // 3822
	int _3823[3];
	game::Fn WeaponInst_FreeUid; // 3826
	int _3827[29];
	float wi_repaired; // 3856
	int _3857[9];
	float vr_spawn_live; // 3866
	int _3867[2];
	game::Ent vr_fire_prop; // 3869
	float vr_wfired_shots; // 3870
	float vr_wfired_propshots; // 3871
	int _3872[14];
	game::Fn VRGetEntHandVelU; // 3886
	int _3887[33];
	float VR_MELEE_RELOAD_DOWN_; // 3920
	int _3921[12];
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
	int _4061[6];
	int stl_point; // 4067
	int _4068[8];
	int stl_post; // 4076
	int _4077[14];
	int stl_walk_from; // 4091
	int _4092[9];
	int stl_lost_at; // 4101
	int _4102[2];
	int stl_lost_vel; // 4104
	int _4105[2];
	int stl_lost_org; // 4107
	int _4108[5];
	int stl_trail_end; // 4113
	int _4114[3];
	int stl_trail_way; // 4117
	int _4118[8];
	int stl_tele_to; // 4126
	int _4127[64];
	game::Fn AD_AmmoModel; // 4191
	int _4192[5];
	game::Fn AD_Frame; // 4197
	int _4198[10];
	game::Fn AD_Run; // 4208
	int _4209[18];
	float vr_grab_adup; // 4227
	int _4228[10];
	float VR_CARRY_GRIP_WINDOW_; // 4238
	int _4239[12];
	int vr_flail_head; // 4251
	int _4252[2];
	int vr_flail_headvel; // 4254
	int _4255[2];
	int vr_flail_offhead; // 4257
	int _4258[2];
	int vr_flail_offheadvel; // 4260
	int _4261[5];
	game::Fn AD_MegaRot; // 4266
	int _4267[2];
	float vr_ad_data; // 4269
	int _4270[11];
	float vr_ad_ammo; // 4281
	float vr_ad_ourdamage; // 4282
	int _4283[1];
	float vr_ad_evil_on; // 4284
	int _4285[19];
	float VR_MELEE_GUN_BUTT_; // 4304
	int _4305[29];
	float QVR_WPNFLAG_SWORD_KIND_; // 4334
	int _4335[1];
	float vr_flail_damage; // 4336
	int _4337[12];
	game::Fn VR_ADMelee_Ensure; // 4349
	int _4350[4];
	game::Fn VR_ADGun_Drop; // 4354
	int _4355[37];
	float dw_variant_shots; // 4392
	int _4393[2];
	float vr_grab_dwvar; // 4395
	int _4396[8];
	float dw_lc_test; // 4404
	float dw_lc_test_press; // 4405
	float dw_lc_starts; // 4406
	float dw_lc_cancels; // 4407
	float dw_lc_fires; // 4408
	int _4409[22];
	game::Fn VR_AD_IsRunning; // 4431
	int _4432[37];
	int vr_ag_wflags; // 4469
	int _4470[21];
	int vr_ag_was_o1; // 4491
	int _4492[2];
	int vr_ag_was_a1; // 4494
	int _4495[2];
	int vr_ag_was_o2; // 4497
	int _4498[2];
	int vr_ag_was_a2; // 4500
	int _4501[8];
	float vr_fire_spread_extra; // 4509
	float vr_fire_dev_sum; // 4510
	float vr_fire_dev_n; // 4511
	int _4512[3];
	float vr_agai_reacts; // 4515
	int _4516[10];
	float vr_dv_on; // 4526
	int _4527[2];
	int vr_agpar_t; // 4529
	int _4530[11];
	float vr_agpar_now; // 4541
	float vr_agbc_stopped; // 4542
	int _4543[1];
	int vr_agbc_mark_x; // 4544
	int _4545[4];
	game::Ent vr_ags_quiet; // 4549
	glm::vec3 vr_ags_quiet_at; // 4550
	int _4553[3];
	int vr_drp_a0; // 4556
	int _4557[2];
	int vr_drp_b0; // 4559
	int _4560[4];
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
	int _4616[1];
	int vr_ag_rb; // 4617
	int vr_ag_rbo; // 4618
	int _4619[2];
	int vr_ag_rbf; // 4621
	int _4622[2];
	int vr_ag_rbu; // 4624
	int _4625[2];
	int vr_ag_pfw; // 4627
	int _4628[2];
	int vr_ag_pup; // 4630
	int _4631[5];
	int vr_ag_took_org; // 4636
	int _4637[2];
	int vr_ag_took_fw; // 4639
	int _4640[2];
	int vr_ag_took_up; // 4642
	int _4643[2];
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
	int _4690[1];
	game::Fn VR_AKN_Replace; // 4691
	int vr_hum_look; // 4692
	int vr_hum_variant; // 4693
	game::Fn VR_HUM_Replace; // 4694
	int _4695[16];
	int vr_ar_hp[15]; // 4711
	int _4726[15];
	int vr_wp_worn; // 4741
	int _4742[22];
	int vr_ag_shield_at; // 4764
	int _4765[26];
	glm::vec3 vr_lean_best; // 4791
	float vr_lean_reaims; // 4794
	game::Fn VR_Lean_Weight; // 4795
	int _4796[5];
	game::Ent sight_entity; // 4801
	float sight_entity_time; // 4802
	int _4803[21];
	float vr_eshove_holdfire; // 4824
	int _4825[17];
	float RUN_STRAIGHT_; // 4842
	int _4843[3];
	float IsExplosionDamage; // 4846
	float vr_melee_slap; // 4847
	float hit_kind; // 4848
	float hit_nobleed; // 4849
	int _4850[1];
	float hit_hand; // 4851
	game::Str hit_weapon; // 4852
	float hit_proj; // 4853
	glm::vec3 hit_pos; // 4854
	glm::vec3 hit_dir; // 4857
	int _4860[1];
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
	int _4892[1];
	float vr_mdmg_core; // 4893
	float vr_mdmg_hand; // 4894
	float hit_depth; // 4895
	float hit_begun; // 4896
	float hit_s_kind[8]; // 4897
	float hit_s_hand[8]; // 4905
	int hit_s_weapon[8]; // 4913
	float hit_s_proj[8]; // 4921
	glm::vec3 hit_s_pos[8]; // 4929
	glm::vec3 hit_s_dir[8]; // 4953
	float hit_s_nobleed[8]; // 4977
	float hit_s_core[8]; // 4985
	int _4993[21];
	int vr_deathdoll_push; // 5014
	int _5015[15];
	float vr_decap_limb; // 5030
	glm::vec3 vr_limb_blast_at; // 5031
	game::Ent vr_limb_blast_by; // 5034
	float vr_limb_blast_time; // 5035
	int _5036[13];
	int vr_kd_mins; // 5049
	int _5050[2];
	int vr_kd_maxs; // 5052
	int _5053[31];
	float vr_decap_weapon; // 5084
	float vr_decap_pellets; // 5085
	glm::vec3 vr_decap_src; // 5086
	int _5089[27];
	game::Str vr_corpse_head; // 5116
	game::Str vr_corpse_gib1; // 5117
	game::Str vr_corpse_gib2; // 5118
	game::Str vr_corpse_gib3; // 5119
	float vr_corpse_healthh; // 5120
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
	float VR_SHOVE_FRICTION_; // 5172
	float MIN_CHARMER_DISTANCE_; // 5173
	int _5174[8];
	float empathyused; // 5182
	float vr_gib_speed; // 5183
	int _5184[1];
	float vr_throw_bladein; // 5185
	float vr_throw_bladestuck; // 5186
	float vr_throw_bladein_count; // 5187
	int _5188[7];
	int vr_death_hitpos; // 5195
	int _5196[17];
	float vr_parry_count; // 5213
	game::Ent vr_parry_count_by; // 5214
	float vr_melee_blows; // 5215
	float vr_melee_blow_dmg; // 5216
	float vr_melee_blow_hand; // 5217
	game::Ent vr_melee_blow_by; // 5218
	game::Ent vr_melee_blow_on; // 5219
	int _5220[1];
	glm::vec3 vr_parry_butt; // 5221
	glm::vec3 vr_parry_end; // 5224
	glm::vec3 vr_parry_at; // 5227
	glm::vec3 vr_parry_from; // 5230
	int _5233[6];
	float vr_parried; // 5239
	int _5240[1];
	float VR_PARRY_ROCK_; // 5241
	int _5242[8];
	float vr_parry_strength; // 5250
	float vr_parry_welltimed; // 5251
	float vr_parry_dir_timed; // 5252
	float vr_parry_timing_cut; // 5253
	float vr_parry_last_stagger; // 5254
	int _5255[1];
	float vr_parry_test_force; // 5256
	float vr_parry_rag_nofall; // 5257
	float vr_parry_noragdoll; // 5258
	int _5259[8];
	float vr_flatguard_parries; // 5267
	int _5268[1];
	float vr_flatfists_parries; // 5269
	int _5270[1];
	float vr_parry_pvp; // 5271
	float vr_melee_blowhand; // 5272
	int _5273[1];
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
	int _5306[1];
	float vr_meleearc_shove; // 5307
	int _5308[13];
	float vr_meleearc_show_print; // 5321
	int _5322[14];
	float VR_AIMCONE_DEG_; // 5336
	float vr_aimcone_last_time; // 5337
	float vr_aimcone_last_off; // 5338
	float vr_aimcone_last_bent; // 5339
	float vr_aimcone_last_wait; // 5340
	float vr_aimcone_last_waited; // 5341
	float vr_aimcone_waits; // 5342
	int _5343[10];
	float vr_aimcone_show_print; // 5353
	int _5354[1];
	int VR_RN_[4][12]; // 5355
	int _5403[19];
	float vr_ammobox_rolled_map; // 5422
	int _5423[1];
	game::Ent vr_ammobox_roller; // 5424
	int _5425[83];
	float vr_backpack_empties; // 5508
	float vr_backpack_last_empty; // 5509
	int _5510[37];
	float VR_BURN_ON_YOU_; // 5547
	float vr_itemutil_flag[62]; // 5548
	float vr_itemutil_category[62]; // 5610
	int _5672[32];
	int VR_WEAPONS_[32][13]; // 5704
	int _6120[21];
	float forcegrabCatching; // 6141
	int _6142[48];
	int carry_offset_x; // 6190
	int _6191[19];
	int vr_skewer_at; // 6210
	int _6211[2];
	int vr_skewer_lastc; // 6213
	int _6214[4];
	int vr_skewer_sum_off; // 6218
	int _6219[2];
	int vr_skewer_sum_main; // 6221
	int _6222[2];
	int vr_skewer_load_off; // 6224
	int _6225[2];
	int vr_skewer_load_main; // 6227
	int _6228[5];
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
	int _6292[11];
	float VR_THROW_MISSILE_SPEED_; // 6303
	int _6304[4];
	glm::vec3 vr_throw_vel; // 6308
	float vr_throw_age; // 6311
	int _6312[6];
	float vr_fling_gibhits; // 6318
	float vr_fling_gibspared; // 6319
	int _6320[1];
	float vr_fling_drophits; // 6321
	float vr_fling_dropspared; // 6322
	int _6323[8];
	game::Ent vr_cfx_ent; // 6331
	float vr_cfx_model; // 6332
	glm::vec3 vr_cfx_org; // 6333
	glm::vec3 vr_cfx_ang; // 6336
	int _6339[6];
	float vr_carry_take_into; // 6345
	int _6346[24];
	float VR_RAGDOLL_LETGO_SPARE_; // 6370
	int _6371[11];
	float vr_sgib_live; // 6382
	int _6383[7];
	int vr_gib_lastvel; // 6390
	int _6391[9];
	float vr_gore_stick_thrown; // 6400
	int _6401[5];
	float VR_PROP_BREAK_HEALTH_; // 6406
	int _6407[1];
	float vr_prop_held_hit; // 6408
	int _6409[20];
	float vr_gib_burstsoundtime; // 6429
	glm::vec3 vr_gib_burst_at; // 6430
	int _6433[5];
	int vr_gib_stuckpos; // 6438
	int _6439[3];
	float vr_gore_sent; // 6442
	int _6443[14];
	float vr_slab_t0; // 6457
	float vr_slab_t1; // 6458
	int _6459[4];
	game::Ent vr_gib_knocked; // 6463
	float vr_gib_knocktime; // 6464
	int _6465[5];
	float VR_MELEE_ARM_; // 6470
	float VR_BLADE_FROM_AXE_; // 6471
	float VR_MELEE_GUN_LAND_; // 6472
	float VR_MELEE_PUNCH_LAND_; // 6473
	float VR_MELEE_PULLBACK_; // 6474
	float VR_MELEE_WRIST_SWING_; // 6475
	float VR_MELEE_WRIST_POMMEL_; // 6476
	float VR_MELEE_POMMEL_RUN_; // 6477
	float VR_MELEE_RELOAD_FROM_; // 6478
	float VR_BLADE_FROM_SWORD_; // 6479
	float VR_BLADE_FROM_CLUB_; // 6480
	float VR_BLADE_FROM_SAW_; // 6481
	float VR_MELEE_STRONGEST_; // 6482
	float VR_MELEE_REARM_TURN_; // 6483
	float VR_MELEE_POMMEL_SWORD_; // 6484
	float VR_SLAP_RADIAL_; // 6485
	float VR_COUNTER_PULSE_EVERY_; // 6486
	float VR_MELEE_CROWBAR_HOOK_; // 6487
	float VR_CROWBAR_HOOK_F_; // 6488
	float VR_CROWBAR_NEAR_; // 6489
	float VR_BASH_TRAVEL_; // 6490
	float VR_BASH_GAP_; // 6491
	float VR_BASH_PALM_RADIAL_; // 6492
	int _6493[1];
	float VR_BASH_BAT_SPEED_; // 6494
	float VR_BASH_BAT_MAX_; // 6495
	int _6496[11];
	int mh_pp[9]; // 6507
	int _6516[18];
	int mh_cp[9]; // 6534
	int _6543[18];
	int mh_hd_lo; // 6561
	int _6562[2];
	int mh_hd_hi; // 6564
	int _6565[2];
	int mh_hd_pg; // 6567
	int _6568[2];
	int mh_hd_pf; // 6570
	int _6571[2];
	int mh_hd_py; // 6573
	int _6574[2];
	int mh_hd_cg; // 6576
	int _6577[2];
	int mh_hd_cf; // 6579
	int _6580[2];
	int mh_hd_cy; // 6582
	int _6583[2];
	int mh_near; // 6585
	int _6586[2];
	int mh_grip; // 6588
	int _6589[2];
	int mh_pgrip; // 6591
	int _6592[2];
	int mh_far; // 6594
	int _6595[2];
	int mh_rnear; // 6597
	int _6598[2];
	int mh_rgrip; // 6600
	int _6601[2];
	int mh_rfar; // 6603
	int _6604[2];
	int mh_rpunch; // 6606
	int _6607[2];
	int mh_vnear; // 6609
	int _6610[2];
	int mh_vgrip; // 6612
	int _6613[2];
	int mh_vfar; // 6615
	int _6616[2];
	int mh_vnear_last; // 6618
	int _6619[2];
	int mh_vgrip_last; // 6621
	int _6622[2];
	int mh_vfar_last; // 6624
	int _6625[3];
	int mh_wall_n; // 6628
	int _6629[2];
	int mh_wall_vnear; // 6631
	int _6632[2];
	int mh_wall_vgrip; // 6634
	int _6635[2];
	int mh_wall_vfar; // 6637
	int _6638[3];
	int mh_wall_bn; // 6641
	int _6642[23];
	int mh_hit_dir; // 6665
	int _6666[25];
	int mh_c_pos; // 6691
	int _6692[2];
	int mh_c_dir; // 6694
	int _6695[2];
	int mh_c_normal; // 6697
	int _6698[17];
	int mh_pend_pos; // 6715
	int _6716[2];
	int mh_pend_dir; // 6718
	int _6719[9];
	int mh_hfar[24]; // 6728
	int _6752[48];
	int mh_hgrip[24]; // 6800
	int _6824[48];
	int mh_hwrist[24]; // 6872
	int _6896[48];
	int mh_rwrist; // 6944
	int _6945[2];
	int mh_hdt[24]; // 6947
	int _6971[1];
	int bat_a[8]; // 6972
	int _6980[16];
	int bat_b[8]; // 6996
	int _7004[16];
	int bat_t[8]; // 7020
	int _7028[2];
	int bat_va[8]; // 7030
	int _7038[16];
	int bat_vb[8]; // 7054
	int _7062[31];
	int vr_bashdef_vel; // 7093
	int _7094[3];
	int vr_bashdef_mvn; // 7097
	int _7098[2];
	int vr_bashdef_mvf; // 7100
	int _7101[2];
	int vr_bashdef_ovn; // 7103
	int _7104[2];
	int vr_bashdef_ovf; // 7106
	int _7107[6];
	float vr_bash_counter; // 7113
	float vr_bash_both; // 7114
	float vr_bash_exhaust_dmg; // 7115
	float vr_bash_exhaust_push; // 7116
	float vr_mpt_f[9]; // 7117
	float vr_mpt_fh[9]; // 7126
	float vr_mpt_kind[9]; // 7135
	int vr_mpt_name[9]; // 7144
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
	int _7194[1];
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
	float VR_MELEE_FREE_GRIP_; // 7216
	int _7217[9];
	float vr_blade_f; // 7226
	int _7227[2];
	float vr_mpart_blunt; // 7229
	int _7230[5];
	float vr_ps_set; // 7235
	float vr_ps_yaw; // 7236
	float vr_ps_cos; // 7237
	float vr_ps_sin; // 7238
	int _7239[15];
	float VR_MELEE_STRENGTH_SPEED_; // 7254
	float VR_MELEE_VEL_SPAN_; // 7255
	int _7256[14];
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
	float VR_SWISH_LEAST_; // 8059
	int _8060[7];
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
	int _8123[21];
	float VR_BAT_MIN_SPEED_; // 8144
	float CHARMED_RADIUS_; // 8145
	int _8146[22];
	int vr_gren_lastvel; // 8168
	int _8169[2];
	int vr_gren_lastorg; // 8171
	int _8172[20];
	float NumProximityGrenades; // 8192
	int _8193[2];
	float vr_gren_fuse_last; // 8195
	float vr_gren_rearms; // 8196
	float vr_gren_ticks; // 8197
	float VR_GREN_BOUNCE_; // 8198
	int _8199[1];
	float VR_LOB_SPEED_; // 8200
	float VR_GRENSHOT_CHAIN_; // 8201
	int _8202[6];
	float vr_grenshot_saw; // 8208
	float VR_GRENSHOT_KNOCK_MIN_; // 8209
	game::Str vr_grenshot_why; // 8210
	int _8211[31];
	int VR_RELOAD_FRONTCLASS_; // 8242
	int VR_RELOAD_ROCKET_; // 8243
	int VR_RELOAD_GRENADE_; // 8244
	int VR_RELOAD_MULTI_; // 8245
	int VR_RELOAD_PROX_; // 8246
	int _8247[23];
	float vr_lob_time; // 8270
	float vr_lob_how; // 8271
	float vr_lob_speed; // 8272
	int _8273[40];
	int VR_RELOAD_SHELL_; // 8313
	int VR_RELOAD_PAIR_; // 8314
	int VR_RELOAD_CLASS_; // 8315
	int VR_RELOAD_MAGCLASS_; // 8316
	float vr_reload_by_pouch; // 8317
	int _8318[10];
	float vr_flatreload_proc_go; // 8328
	int _8329[12];
	float vr_reload_mixed; // 8341
	int _8342[34];
	float vr_reload_make_front; // 8376
	int _8377[15];
	float vr_reload_out_hand_most; // 8392
	game::Ent vr_reload_out_r; // 8393
	glm::vec3 vr_reload_out_at; // 8394
	glm::vec3 vr_reload_out_way; // 8397
	glm::vec3 vr_reload_out_vel; // 8400
	glm::vec3 vr_reload_out_hand; // 8403
	int _8406[13];
	float vr_reload_kind_wid; // 8419
	float vr_reload_kind_front; // 8420
	float vr_reload_kind_slug; // 8421
	int _8422[10];
	int vr_mag_snap_f0; // 8432
	int _8433[2];
	int vr_mag_snap_u0; // 8435
	int _8436[4];
	int vr_mag_snap_f1; // 8440
	int _8441[2];
	int vr_mag_snap_u1; // 8443
	int _8444[7];
	float vr_ssg_eject_after_open; // 8451
	float vr_ssg_keep_live; // 8452
	int _8453[2];
	game::Str vr_ssg_hitdesc; // 8455
	int _8456[28];
	float vr_pouch_mag_count; // 8484
	float vr_pouch_mag_slot; // 8485
	float vr_pouch_mag_across; // 8486
	float vr_pouch_mag_up; // 8487
	int _8488[1];
	float vr_pouch_contact; // 8489
	int _8490[4];
	float vr_reload_props_time; // 8494
	int _8495[9];
	float revgripKeep; // 8504
	int _8505[1];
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
	int _8623[49];
	int vr_sgib_org; // 8672
	int _8673[2];
	int vr_sgib_peak; // 8675
	int _8676[8];
	int vr_sgib_bpos; // 8684
	int _8685[4];
	float vr_sgib_st_n[10]; // 8689
	float vr_sgib_st_h[10]; // 8699
	float vr_sgib_st_v[10]; // 8709
	int vr_sgib_ring[256]; // 8719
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
	float VR_SGIB_INFLICTOR_KINDS_[13]; // 9284
	int _9297[1];
	int VR_SGIB_NAMES_[9]; // 9298
	float VR_SGIB_CDMG_[9]; // 9307
	int _9316[13];
	game::Fn VR_SmallGib_BurstOf; // 9329
	int _9330[4];
	game::Ent vr_mount_last_by; // 9334
	int _9335[4];
	int scale; // 9339
	int _9340[1];
	int wt_home; // 9341
	int _9342[9];
	glm::vec3 WT_HEAD_; // 9351
	int _9354[8];
	float VR_WALLTORCH_KNOCK_SPEED_; // 9362
	float ad_PARTICLE_STYLE_FLAMES; // 9363
	float MAX_CHARMER_DISTANCE_; // 9364
	int _9365[7];
	float VR_WALLTORCH_FIST_MIDDLE_; // 9372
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
	int _10425[6];
	int fog_color; // 10431
	int _10432[17];
	int MG_monster_mins; // 10449
	int _10450[2];
	int MG_monster_maxs; // 10452
	int _10453[14];
	game::Str MG_intermissiontext; // 10467
	game::Ent MG_telefrag_victim; // 10468
	game::Ent MG_telefrag_monster; // 10469
	int _10470[15];
	int TOSS_WAVE_NETNAME_; // 10485
	int _10486[9];
	int LightStyles[26]; // 10495
	int LightStylesHalf[13]; // 10521
	int _10534[16];
	glm::vec3 tdist; // 10550
	int misc_rope_mdl; // 10553
	int _10554[2];
	int MG_poses[38][2]; // 10556
	int _10632[64];
	game::Ent MGH_horde_ent; // 10696
	float MGH_initial_serverflags; // 10697
	float MGH_restart_queued; // 10698
	int _10699[2];
	float MGH_keys_silver; // 10701
	float MGH_keys_gold; // 10702
	float MGH_powerup_chance; // 10703
	float MGH_DEFAULT_POWERUP_CHANCE_; // 10704
	int MGH_CATEGORY_MONSTER_; // 10705
	int _10706[12];
	float MGH_key_spawned; // 10718
	int _10719[24];
	int MGH_SQUADS_[30][6]; // 10743
	int _10923[1];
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
	int _11054[14];
	float GH_BRAKE_; // 11068
	float GH_HOLD_SPEED_; // 11069
	float GH_TAG_MAX_; // 11070
	float GH_HOOK_BACK_; // 11071
	glm::vec3 GH_GUN_MUZZLE_; // 11072
	int _11075[4];
	int gh_ofs; // 11079
	int _11080[42];
	int gh_pvel; // 11122
	int _11123[3];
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
	int _11162[85];
	int vr_eshove_dir; // 11247
	int _11248[3];
	int vr_eshove_from; // 11251
	int _11252[15];
	float stl_was_on; // 11267
	game::Ent stl_players; // 11268
	float stl_anim_guard; // 11269
	int _11270[52];
	glm::vec3 stl_ahead_way; // 11322
	int _11325[24];
	float TOOCLOSE_CHARMER_DISTANCE_; // 11349
	game::Ent ar_nav_first; // 11350
	float ar_nav_scanned; // 11351
	float ar_nav_pick_far; // 11352
	int _11353[4];
	int vr_detour_at; // 11357
	int _11358[12];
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
	int _11508[1];
	float stt4_seed; // 11509
	int _11510[7];
	game::Ent stt5_v; // 11517
	game::Ent stt5_n; // 11518
	game::Ent stt5_s; // 11519
	game::Ent stt5_a; // 11520
	game::Ent stt5_w; // 11521
	game::Ent stt5_f; // 11522
	float stt5_scene; // 11523
	glm::vec3 stt5_booth; // 11524
	int _11527[7];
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
	float vr_restart_queued; // 11697
	float vr_death_menu_hold; // 11698
	float vr_death_menu_asked; // 11699
	float vr_death_menu_respawn; // 11700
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
	float vr_cp_loading; // 12158
	int _12159[6];
	float vr_music_track; // 12165
	int _12166[4];
	float vr_tut_goto_seen; // 12170
	float vr_tut_goto_ready; // 12171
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
	int _12256[2];
	float VR_HEAD_MARGIN_; // 12258
	int _12259[7];
	float positionalHeadshotTime; // 12266
	int _12267[1];
	float vr_laser_bounces; // 12268
	float vr_laser_bounce_ratio; // 12269
	float vr_laser_stops; // 12270
	int _12271[3];
	int vr_shot_to; // 12274
	int _12275[4];
	game::Ent vr_shot_pending; // 12279
	int _12280[33];
	game::Ent multi_ent; // 12313
	float multi_damage; // 12314
	int _12315[5];
	int vr_shot_from; // 12320
	int _12321[8];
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
	float vr_rpk_bad[49]; // 13401
	game::Str vr_rpk_cls; // 13450
	float vr_rpk_sf; // 13451
	float vr_rpk_cat; // 13452
	float vr_rpk_tier; // 13453
	float vr_rpk_wid; // 13454
	float vr_rpk_aid; // 13455
	float vr_rpk_ad; // 13456
	int VR_RPK_ITEMS_[28][5]; // 13457
	int _13597[3];
	int vr_rpk_rcls[48]; // 13600
	float vr_rpk_rsf[48]; // 13648
	float vr_rpk_rcat[48]; // 13696
	float vr_rpk_rtier[48]; // 13744
	float vr_rpk_rwid[48]; // 13792
	float vr_rpk_raid[48]; // 13840
	float vr_rpk_rad[48]; // 13888
	float vr_rpk_nrows; // 13936
	int _13937[13];
	float vr_rpk_cand[49]; // 13950
	float vr_rpk_ncand; // 13999
	int _14000[15];
	float vr_run_er_state; // 14015
	int _14016[3];
	float ad_SPEED_ROCSTEERDIS; // 14019
	float vr_run_er_bad[160]; // 14020
	game::Str vr_run_er_badmap; // 14180
	float vr_run_er_lastrow; // 14181
	float vr_run_er_tm; // 14182
	int _14183[9];
	float vr_run_ec_spawnsolid; // 14192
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
	int _14317[6];
	float VR_FLATRL_RV_SWING_TIME_; // 14323
	int _14324[57];
	float vr_flatholster_swaps; // 14381
	float vr_flatholster_drops; // 14382
	float vr_flatholster_blocked; // 14383
	int _14384[6];
	float vr_flatholster_pa; // 14390
	float vr_flatholster_pb; // 14391
	int _14392[1];
	float vr_flatholster_unloads; // 14393
	int _14394[5];
	float vr_flatholster_cycles; // 14399
	float vr_flatholster_puts; // 14400
	float vr_flatholster_keys; // 14401
	int _14402[9];
	float vr_flatholster_pickup_left; // 14411
	int _14412[16];
	float VR_FDRL_BITS_; // 14428
	float vr_fdrl_starts; // 14429
	float vr_fdrl_refused; // 14430
	float vr_fdrl_ends; // 14431
	float vr_fdrl_interrupts; // 14432
	int _14433[24];
	float vr_hat_mode; // 14457
	int _14458[8];
	float vr_amt_mode; // 14466
	float vr_amt_holster; // 14467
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
	int _14556[1];
	float vr_flatthrow_count; // 14557
	float vr_flatthrow_lastspeed; // 14558
	float vr_flatthrow_lastheld; // 14559
	int _14560[10];
	float vr_flatthrow_cancels; // 14570
	int _14571[1];
	float VR_THROWARC_STEP_; // 14572
	int _14573[2];
	glm::vec3 vr_flatthrow_hitvel; // 14575
	glm::vec3 vr_flatthrow_hitorg; // 14578
	int _14581[6];
	glm::vec3 vr_flatgrab_hitpt; // 14587
	float vr_flatgrab_count; // 14590
	float vr_flatgrab_releases; // 14591
	int _14592[20];
	float vr_flatcatch_count; // 14612
	int _14613[26];
	float vr_saw_sounds_live; // 14639
	float vr_saw_replay_at; // 14640
	int _14641[12];
	int vr_saw_at; // 14653
	int _14654[15];
	glm::vec3 VR_SAW_EXHAUST_; // 14669
	glm::vec3 VR_SAW_BLOCK_; // 14672
	int _14675[4];
	int vr_saw_kick_from; // 14679
	int _14680[13];
	float VR_DECAP_BEAT_; // 14693
	int _14694[1];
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
	int _14738[1];
	game::Str vr_decap_why; // 14739
	int _14740[8];
	game::Str vr_decap_judge_why; // 14748
	float vr_decap_judge_zone; // 14749
	int _14750[17];
	int vr_decap_bat; // 14767
	int _14768[3];
	int vr_decap_bdir; // 14771
	int _14772[5];
	float vr_decap_rolls; // 14777
	float vr_decap_rollpops; // 14778
	int _14779[3];
	game::Ent vr_gore_test_only; // 14782
	float vr_gore_test_quiet; // 14783
	int _14784[2];
	float vr_poptest_spread; // 14786
	int _14787[1];
	float vr_poptest_bn[15]; // 14788
	float vr_poptest_bpop[15]; // 14803
	float vr_poptest_bsum[15]; // 14818
	float VR_DECAP_TEST_SPEED_[3]; // 14833
	float VR_DECAP_TEST_STRENGTH_[3]; // 14836
	int _14839[11];
	float vr_limb_cuts; // 14850
	float vr_limb_pops; // 14851
	game::Ent vr_limb_last; // 14852
	int vr_limb_end; // 14853
	int _14854[3];
	float vr_limb_endspurts; // 14857
	int _14858[2];
	int vr_limb_bdmg[24]; // 14860
	int vr_limb_corpse_dmg[24]; // 14884
	int _14908[1];
	int vr_limb_bat; // 14909
	int _14910[4];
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
	int _14991[2];
	int VR_AR_BREAK_SOUND_; // 14993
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
	int _15159[1];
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
	int _15191[13];
	glm::vec3 VR_BURST_SPREAD_; // 15204
	int _15207[12];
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
	int _15300[7];
	float RV_SWING_; // 15307
	int _15308[30];
	int rvh_up; // 15338
	int _15339[2];
	int rvh_side; // 15341
	int _15342[2];
	int rvh_fwd; // 15344
	int _15345[7];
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
	int _15534[19];
	int vr_hold_lastoff; // 15553
	int _15554[2];
	int vr_hold_lastmain; // 15556
	int _15557[3];
	int vr_hold_off; // 15560
	int _15561[13];
	int vr_hold_lastwound; // 15574
	int _15575[2];
	int vr_hold_lastorg; // 15577
	int _15578[2];
	int vr_hold_lasthost; // 15580
	int _15581[4];
	int vr_hold_rot0; // 15585
	int _15586[8];
	int vr_hold_gapat_x; // 15594
	int _15595[6];
	int vr_embed_waitat_off; // 15601
	int _15602[2];
	int vr_embed_waitat_main; // 15604
	int _15605[2];
	int vr_embed_waitvel_off; // 15607
	int _15608[2];
	int vr_embed_waitvel_main; // 15610
	int _15611[6];
	int vr_hold_flatrel_off; // 15617
	int _15618[2];
	int vr_hold_flatrel_main; // 15620
	int _15621[11];
	int vr_hold_flathandle; // 15632
	int _15633[2];
	int vr_hold_flatroot; // 15635
	int _15636[7];
	int vr_hold_propoff; // 15643
	int _15644[2];
	int vr_hold_proptgt; // 15646
	int _15647[8];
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
	int _15700[1];
	float vr_embed_braked; // 15701
	int _15702[1];
	float vr_embed_fgoff; // 15703
	float vr_embed_fgmain; // 15704
	float vr_embed_fgper; // 15705
	int _15706[8];
	float vr_pfire_shots; // 15714
	float vr_pfire_frames; // 15715
	glm::vec3 vr_pfire_dir; // 15716
	int _15719[1];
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
	int _15744[5];
	int vr_skewer_fw; // 15749
	int _15750[2];
	int vr_skewer_up; // 15752
	int _15753[2];
	int vr_skewer_axis; // 15755
	int _15756[2];
	int vr_skewer_c; // 15758
	int _15759[2];
	int vr_skewer_lastv; // 15761
	int _15762[13];
	int vr_skewer_gripv; // 15775
	int _15776[2];
	int vr_skewer_gripd; // 15778
	int _15779[2];
	int vr_skewer_gripl; // 15781
	int _15782[2];
	int vr_skewer_gript; // 15784
	int _15785[3];
	int vr_skewer_peakv; // 15788
	int _15789[3];
	glm::vec3 vr_skewer_o; // 15792
	glm::vec3 vr_skewer_tip; // 15795
	glm::vec3 vr_skewer_way; // 15798
	int _15801[8];
	float VR_SKEWER_HILT_; // 15809
	int _15810[34];
	int vr_mag_from; // 15844
	int _15845[27];
	float vr_liquid_type; // 15872
	int _15873[16];
	float vr_wound_liquid; // 15889
	float vr_wound_sent; // 15890
	float vr_wound_lastkind; // 15891
	int _15892[14];
	int vr_hr_hitch; // 15906
	int _15907[4];
	glm::vec3 vr_hr_at; // 15911
	glm::vec3 vr_hr_dir; // 15914
	float vr_hr_part; // 15917
	int _15918[2];
	game::Ent vr_hr_watch; // 15920
	float vr_hr_watch_until; // 15921
	int _15922[4];
	float ad_PARTICLE_STYLE_MEGAH; // 15926
	int _15927[21];
	int burn_off; // 15948
	int _15949[5];
	int burn_anchor; // 15954
	int _15955[4];
	int burn_out; // 15959
	int _15960[2];
	float vr_burn_part; // 15962
	glm::vec3 vr_burn_out; // 15963
	int _15966[11];
	float vr_burn_onbody; // 15977
	int _15978[1];
	float vr_burn_ypart; // 15979
	glm::vec3 vr_burn_yat; // 15980
	glm::vec3 vr_burn_yout; // 15983
	int _15986[1];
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
	int _16081[19];
	int vr_flare_last; // 16100
	int _16101[2];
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
	float VR_WZ_REACH_; // 16196
	int _16197[6];
	float vr_sa_case; // 16203
	float vr_sa_frame; // 16204
	float vr_sa_yaw; // 16205
	float vr_sa_pitch; // 16206
	float vr_sa_swing; // 16207
	game::Ent vr_sa_caster; // 16208
	float VR_SA_BEHIND_; // 16209
	int _16210[2];
	float vr_bmt_case; // 16212
	float vr_bmt_frame; // 16213
	game::Ent vr_bmt_caster; // 16214
	game::Ent vr_bmt_mark; // 16215
	glm::vec3 VR_BMT_EYE_; // 16216
	float VR_BMT_FRAME_STOP_; // 16219
	float VR_BMT_FRAME_SAVE_; // 16220
	float VR_BMT_FRAME_LOAD_; // 16221
	float VR_BMT_FRAME_LOADED_; // 16222
	float VR_BMT_FRAME_END_; // 16223
	int _16224[1];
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
	int _16251[1];
	float vr_sgib_test_gore; // 16252
	float vr_sgib_test_wound; // 16253
	float vr_sgib_test_blood; // 16254
	int _16255[10];
	float vr_gst_k; // 16265
	float vr_gst_n; // 16266
	int vr_gst_g[6]; // 16267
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
	float VR_ARC_SETTLE_; // 16598
	float VR_ARC_FRAMES_; // 16599
	int _16600[3];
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
	int _16719[1];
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
	int _16757[1];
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
	int vr_et_noted; // 16791
	int _16792[2];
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
	int _16864[1];
	game::Ent vr_em_box; // 16865
	float vr_eg_on; // 16866
	glm::vec3 vr_eg_handle0; // 16867
	float vr_eg_gap; // 16870
	float vr_eg_ratio; // 16871
	float vr_eg_n; // 16872
	float vr_eg_grip; // 16873
	int _16874[8];
	int vr_ets_g[4]; // 16882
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
	int _16969[1];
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
	int _17042[1];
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
	int _17064[1];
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
	float VR_SP_RUN1_; // 17106
	int _17107[4];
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
	int _17187[4];
	float VR_EF_HEALTH_; // 17191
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
	float vr_at_mode; // 17228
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
	int vr_atg_pks[5]; // 17286
	float vr_atg_2h; // 17291
	game::Str vr_atg_model; // 17292
	int _17293[4];
	float VR_AER_FOR_; // 17297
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
	float VR_TD_FROM_; // 17595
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
	int _17758[1];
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
	int _17806[1];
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
	int _17831[1];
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
	int VR_SST_AIM_POSE_; // 17872
	int VR_SST_THIGH_POSE_; // 17873
	int _17874[15];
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
	float VR_GFT_FRAME_; // 17932
	int _17933[8];
	float vr_fmt_on; // 17941
	float vr_fmt_n; // 17942
	float vr_fmt_same; // 17943
	float vr_fmt_last; // 17944
	glm::vec3 vr_fmt_from; // 17945
	float vr_fmt_jumped; // 17948
	float vr_fmt_found; // 17949
	float VR_FMT_GIVEUP_; // 17950
	int _17951[5];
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
	float VR_FBT_GIVEUP_; // 17980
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
	float vr_rt_load; // 18052
	float vr_rt_frames; // 18053
	float VR_RT_GIVEUP_; // 18054
	int _18055[5];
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
	int _18099[1];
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
	int _18157[2];
	int vr_dummy_home; // 18159
	int _18160[2];
	int vr_dummy_angles; // 18162
	int _18163[2];
	int vr_dummy_lean_x; // 18165
	int _18166[22];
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
	float VR_DUMMY_HEALTH_; // 18199
	glm::vec3 vr_dummy_colour; // 18200
	int _18203[12];
	float vr_dummy_warned; // 18215
	int _18216[15];
	int vr_dummy_pose_x; // 18231
	int _18232[33];
	float vr_imptest_calls; // 18265
	int _18266[10];
	float vr_hl_kills; // 18276
	float vr_hl_blast_depth; // 18277
	game::Str vr_hl_what; // 18278
	int _18279[11];
	float MG_test_targets; // 18290
	game::Ent MG_test_barrel; // 18291
	float MG_test_blood; // 18292
	int _18293[1];
	game::Ent MG_test_actor; // 18294
	int _18295[4];
	float MG_T_started; // 18299
	int _18300[18];
	int MG1_H_origin; // 18318
	int _18319[9];
	float MG1_H_autoran; // 18328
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
	float VR_TRAILER_CLEAN_RADIUS_; // 19751
	int _19752[4];
	game::Fn tbaby_stand1; // 19756
	int _19757[92];
	game::Fn wiz_side6; // 19849
	int _19850[227];
	game::Fn zombie_paine13; // 20077
	int _20078[62];
	game::Ent nullentity; // 20140
	game::Ent bulletholes; // 20141
	game::Ent lastbullet; // 20142
	float numbulletholes; // 20143
	float lastbulletholeroll; // 20144
	int _20145[1];
	float visible_distance; // 20146
	game::Ent damage_inflictor; // 20147
	float footsteps; // 20148
	int _20149[16];
	int spawnmins; // 20165
	int _20166[2];
	int spawnmaxs; // 20168
	int _20169[7];
	float horn_active; // 20176
	game::Ent horn_charmer; // 20177
	int old_velocity; // 20178
	int _20179[6];
	int neworigin; // 20185
	int _20186[2];
	int rotate; // 20188
	int _20189[8];
	float discharged; // 20197
	game::Ent hipdecoy; // 20198
	int _20199[32];
	game::Ent tesla_target; // 20231
	float tesla_numtargets; // 20232
	int _20233[10];
	game::Fn play_sound_triggered; // 20243
	int _20244[166];
	float NumGremlins; // 20410
	float NumSpawnGremlins; // 20411
	int _20412[16];
	game::Fn gremlin_stand5; // 20428
	int _20429[287];
	float hip_earthquake; // 20716
	float quakeactive; // 20717
	int _20718[40];
	float vr_buzzsaws; // 20758
	int _20759[1];
	float VR_BUZZ_FLING_; // 20760
	int _20761[6];
	float earthquake_active; // 20767
	float earthquake_intensity; // 20768
	float cutscene_running; // 20769
	game::Ent tag_token_owner; // 20770
	int _20771[12];
	int elevatorDestination; // 20783
	int _20784[11];
	int dragonAttacking; // 20795
	int _20796[1];
	int dragonLastVelocity; // 20797
	int _20798[6];
	int shieldSoundTime; // 20804
	int _20805[116];
	game::Fn kill_earthquake; // 20921
	int _20922[64];
	game::Ent theActor; // 20986
	game::Ent theMachine; // 20987
	float actorStage; // 20988
	int _20989[88];
	game::Fn lavaman_rise9; // 21077
	int _21078[90];
	game::Fn lavaman_fire8; // 21168
	game::Fn lavaman_fire9; // 21169
	int _21170[2];
	game::Fn lavaman_fire12; // 21172
	int _21173[90];
	game::Fn morph_bigattack13; // 21263
	int _21264[7];
	game::Fn morph_knockback03; // 21271
	game::Fn morph_knockback04; // 21272
	int _21273[4];
	game::Fn morph_knockback09; // 21277
	int _21278[3];
	game::Fn morph_attack; // 21281
	int _21282[87];
	int MOTD_; // 21369
	int _21370[128];
	game::Fn mummy_painb2; // 21498
	int _21499[30];
	game::Fn mummy_painc5; // 21529
	int _21530[55];
	game::Fn mummy_die; // 21585
	game::Fn mummy_pain; // 21586
	game::Fn mummy_sleep; // 21587
	game::Fn mummy_wake; // 21588
	int _21589[12];
	float ELV_BUTN_DIR_; // 21601
	int _21602[1];
	game::Fn dn_and_wait_hit_bottom; // 21603
	int _21604[17];
	game::Fn plat2_crush; // 21621
	int _21622[4];
	float impactVelocity; // 21626
	int _21627[17];
	game::Fn pend_swing18; // 21644
	int _21645[15];
	int rune2_last_noise_time; // 21660
	int _21661[2];
	float runespawn; // 21663
	game::Ent rune_spawn_spot; // 21664
	int _21665[51];
	game::Fn overlord_smash; // 21716
	int _21717[9];
	game::Fn overlord_at_a10; // 21726
	int _21727[8];
	game::Fn overlord_at_b09; // 21735
	game::Fn overlord_at_b10; // 21736
	int _21737[5];
	game::Fn overlord_at_c02; // 21742
	game::Fn overlord_at_c03; // 21743
	int _21744[76];
	game::Ent team1_lastspawn; // 21820
	game::Ent team2_lastspawn; // 21821
	float nextteamupdtime; // 21822
	int _21823[140];
	int ZOMBIE_ONGROUND_; // 21963
	int _21964[1];
	game::Ent endcam; // 21965
	int _21966[13];
	int fog_current_color; // 21979
	int _21980[3];
	glm::vec3 fog_global_color; // 21983
	float fog_global_density; // 21986
	int _21987[1];
	int fog_local_color; // 21988
	int _21989[3];
	int fog_local_colorCurrent; // 21992
	int _21993[3];
	int fog_local_colorBase; // 21996
	int _21997[6];
	int fog_override_color; // 22003
	int _22004[3];
	int fog_override_colorBase; // 22007
	int _22008[6];
	float FOG_OVERRIDE_DIRECT_CONTROL_; // 22014
	int _22015[7];
	float foggroup_cnt; // 22022
	float foggroup_current; // 22023
	int _22024[34];
	game::Ent ghost_boss; // 22058
	int _22059[14];
	glm::vec3 ogre_crownheight; // 22073
	int _22076[14];
	float SKNIGHT_MOVETIME_; // 22090
	int _22091[28];
	int s_p0; // 22119
	int _22120[2];
	int s_p1; // 22122
	int _22123[2];
	int s_p2; // 22125
	int _22126[2];
	int s_p3; // 22128
	int _22129[2];
	int angle_ofs; // 22131
	int _22132[2];
	int s_finalangle; // 22134
	int _22135[12];
	int B1_; // 22147
	int B2_; // 22148
	int B3_; // 22149
	int B4_; // 22150
	int _22151[13];
	float vr_mg3_infected_turned; // 22164
	float MG3_ZOMBIE_PAINE12_; // 22165
	int _22166[3];
	float vr_mg3_infected_drops; // 22169
	int _22170[1];
	int VR_INFECT_ROWS_[10][6]; // 22171
	int _22231[14];
	int MG3_OGRE_ROCKET_MDL_; // 22245
	int _22246[2];
	float vr_mg3_rockets; // 22248
	int _22249[9];
	int MG3_DEMODOG_MDL_; // 22258
	float vr_mg3_demo_grenades; // 22259
	float vr_mg3_demo_blasts; // 22260
	game::Ent vr_mg3_demo_watch; // 22261
	float vr_mg3_demo_nearest; // 22262
	int _22263[8];
	int MG3_RKNIGHT_MDL_; // 22271
	int MG3_DIAMOND_MDL_; // 22272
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
	int _23086[1];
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
	int _23141[5];
	int MG3_CT_W1_; // 23146
	int MG3_CT_W2_; // 23147
	int MG3_CT_W3_; // 23148
	int _23149[24];
	int vr_kd_dir; // 23173
	int _23174[4];
	float vr_kd_room_dead_only; // 23178
	int _23179[10];
	float vr_kd_ledge_past; // 23189
	float vr_kd_ledge_edge; // 23190
	float vr_kd_ledge_zone; // 23191
	int _23192[3];
	float vr_kd_getup_shoves; // 23195
	float vr_kd_getup_shove_how; // 23196
	int _23197[1];
	float vr_hst_test; // 23198
	int _23199[2];
	float vr_hst_impact; // 23201
	int _23202[2];
	int vr_kdt_name[9]; // 23204
	float vr_kdt_on_h[9]; // 23213
	float vr_kdt_chance_h[9]; // 23222
	float vr_kdt_min_h[9]; // 23231
	float vr_kdt_push_h[9]; // 23240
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
	int _23324[10];
	int vr_kdt_slide_run; // 23334
	int _23335[2];
	float vr_kdt_charge_slide; // 23337
	int _23338[7];
	float vr_kdt_took[9]; // 23345
	float vr_kdt_spawn_grunt; // 23354
	float vr_kdt_trial_push; // 23355
	float vr_kdt_trial_downs; // 23356
	float vr_kdt_trial_staggers; // 23357
	int _23358[1];
	int vr_kdt_trial_from_x; // 23359
	int _23360[13];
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
	int _23421[1];
	glm::vec3 vr_rimp_at; // 23422
	int _23425[4];
	glm::vec3 vr_rimp_test_parts[24]; // 23429
	float vr_rimp_test_kept; // 23501
	int _23502[35];
	int b_angle_x; // 23537
	int _23538[5];
	int mouse_emu; // 23543
	int _23544[2];
	int obs_dir; // 23546
	int _23547[2];
	int movevect; // 23549
	int _23550[2];
	int b_dir; // 23552
	int _23553[2];
	int dyn_dest; // 23555
	int _23556[2];
	float AI_POINT_TYPES_; // 23558
	float AI_READAHEAD_TYPES_; // 23559
	float AI_IGNORE_TYPES_; // 23560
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
	float BOT_PARRY_NEAR_; // 23730
	int _23731[8];
	glm::vec3 vr_botfist; // 23739
	glm::vec3 vr_botfistdir; // 23742
	int _23745[14];
	float stagger_think; // 23759
	int _23760[1];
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
	int _23823[7];
	float VR_SLT_GIVEUP_; // 23830
	float vr_slt_n; // 23831
	float vr_slt_bot; // 23832
	int _23833[10];
	float vr_dummy_tried; // 23843
	float vr_dummy_available; // 23844
	float vr_dummy_tried2; // 23845
	float vr_dummy_available2; // 23846
	float vr_dummy_tried3; // 23847
	float vr_dummy_available3; // 23848
	int _23849[1];
	float vr_probe_ready; // 23850
	float vr_probe_counted; // 23851
	int _23852[26];
	glm::vec3 ad_VEC_HULLE_MIN; // 23878
	glm::vec3 ad_VEC_HULLE_MAX; // 23881
	glm::vec3 ad_VEC_HULLT_MIN; // 23884
	glm::vec3 ad_VEC_HULLT_MAX; // 23887
	float ad_ATTN_QUIET; // 23890
	float ad_movedist; // 23891
	float ad_gameover; // 23892
	game::Str ad_string_null; // 23893
	game::Ent ad_newmis; // 23894
	game::Ent ad_activator; // 23895
	game::Ent ad_damage_attacker; // 23896
	float ad_framecount; // 23897
	float ad_skill; // 23898
	float ad_oskill; // 23899
	float ad_developer; // 23900
	int _23901[29];
	int ad_dest0; // 23930
	int _23931[2];
	int ad_dest3; // 23933
	int _23934[12];
	int ad_finaldest; // 23946
	int _23947[3];
	int ad_movedir2; // 23950
	int _23951[2];
	int ad_pos3; // 23953
	int _23954[2];
	int ad_pos4; // 23956
	int _23957[2];
	int ad_pos5; // 23959
	int _23960[2];
	int ad_pos6; // 23962
	int _23963[7];
	int ad_lastorigin; // 23970
	int _23971[7];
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
	float ad_configflag; // 24043
	float ad_temp1flag; // 24044
	float ad_prethink; // 24045
	float ad_postthink; // 24046
	float ad_chaoscount; // 24047
	float ad_coop_cvar; // 24048
	float ad_skill_cvar; // 24049
	float ad_autoaim_cvar; // 24050
	float ad_mapvar_cvar; // 24051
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
	float ad_map_hazarddmg_x; // 24097
	float ad_map_hazarddmg_y; // 24098
	float ad_map_hazarddmg_z; // 24099
	glm::vec3 ad_map_plasmagundmg; // 24100
	glm::vec3 ad_map_bleedingdmg; // 24103
	game::Ent ad_debugent1; // 24106
	game::Ent ad_debugent2; // 24107
	game::Ent ad_debugent3; // 24108
	float ad_mod_version; // 24109
	float ad_mod_patch; // 24110
	float ad_mod_beta; // 24111
	int _24112[34];
	int ad_hazard_dmg; // 24146
	int _24147[2];
	int ad_plasmagun_dmg; // 24149
	int _24150[2];
	int ad_bleeding_dmg; // 24152
	int _24153[2];
	int ad_player_health; // 24155
	int _24156[2];
	int ad_mapvar_update; // 24158
	int _24159[2];
	int ad_modver_check; // 24161
	int _24162[6];
	float ad_fog_active; // 24168
	game::Ent ad_fog_control; // 24169
	int ad_fog_colour; // 24170
	int _24171[6];
	int ad_fog_currcol; // 24177
	int _24178[2];
	int ad_fog_targcol; // 24180
	int _24181[2];
	int ad_fog_diffcol; // 24183
	int _24184[4];
	float ad_skyfog_active; // 24188
	game::Ent ad_skyfog_control; // 24189
	int _24190[6];
	float ad_cinematic_running; // 24196
	float ad_cam_startup; // 24197
	int _24198[1];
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
	int _24233[1];
	float ad_CINECAM_ANGLEBLEND; // 24234
	float ad_secloc_running; // 24235
	game::Ent ad_secloc_cam; // 24236
	int _24237[15];
	int ad_bbmins; // 24252
	int _24253[2];
	int ad_bbmaxs; // 24255
	int _24256[2];
	int ad_idmins; // 24258
	int _24259[2];
	int ad_idmaxs; // 24261
	int _24262[20];
	int ad_dmgskill_x; // 24282
	int _24283[42];
	int ad_anglockx_x; // 24325
	int _24326[2];
	int ad_anglocky_x; // 24328
	int _24329[9];
	int ad_orgladder; // 24338
	int _24339[11];
	int ad_respawn_ofs; // 24350
	int _24351[17];
	int ad_facevector; // 24368
	int _24369[4];
	int ad_faceangle_inc; // 24373
	int _24374[31];
	int ad_brkvelbase_x; // 24405
	int _24406[2];
	int ad_brkveladd_x; // 24408
	int _24409[4];
	int ad_brkvol_x; // 24413
	int _24414[37];
	int ad_move_state; // 24451
	int _24452[9];
	int ad_attack_track; // 24461
	int _24462[2];
	int ad_attack_origin; // 24464
	int _24465[12];
	int ad_attack_offset; // 24477
	int _24478[2];
	int ad_attack_offset2; // 24480
	int _24481[2];
	int ad_attack_offset3; // 24483
	int _24484[2];
	int ad_attack_offset4; // 24486
	int _24487[20];
	int ad_meleeoffset; // 24507
	int _24508[78];
	int ad_jumpdist_x; // 24586
	int _24587[2];
	int ad_jumprange_x; // 24589
	int _24590[8];
	int ad_rotateangles; // 24598
	int _24599[56];
	int ad_gh_dmg_x; // 24655
	int _24656[2];
	int ad_gh_linechain; // 24658
	int _24659[2];
	int ad_gh_jumpchain; // 24661
	int _24662[2];
	int ad_gh_boostchain; // 24664
	int _24665[2];
	int ad_gh_movemonster; // 24667
	int _24668[17];
	int ad_DEF_FOGEXT; // 24685
	int _24686[3];
	float ad_part_debug; // 24689
	float ad_SVR_RUNEFLAG; // 24690
	float ad_SVR_WORLDFLAG; // 24691
	float ad_SVR_HIGHFLAG; // 24692
	float ad_IT_ALLARMOR; // 24693
	float ad_IT_CKEYALL; // 24694
	int _24695[24];
	float ad_ART_JUMPHEIGHT; // 24719
	int _24720[8];
	int ad_MON_ONFLR; // 24728
	float ad_SPEED_PLAYAIM; // 24729
	glm::vec3 ad_SPREAD_SG; // 24730
	glm::vec3 ad_SPREAD_SG2; // 24733
	glm::vec3 ad_SPREAD_SSG; // 24736
	glm::vec3 ad_SPREAD_GRUNT; // 24739
	glm::vec3 ad_SPREAD_DEF; // 24742
	float ad_CT_REFLECTLIGHT; // 24745
	float ad_SPEED_ARMYROCKPROJ; // 24746
	float ad_SPEED_DGQFB; // 24747
	float ad_CG_PROJGRENADES; // 24748
	float ad_CG_OGRE; // 24749
	float ad_SPEED_DEFLECTROCKET; // 24750
	float ad_PARTICLE_STYLE_SRING; // 24751
	glm::vec3 ad_ELEV_VIEW_OFS; // 24752
	glm::vec3 ad_ELEV_SPID_OFS; // 24755
	glm::vec3 ad_DAMAGE_RLPLAYER; // 24758
	glm::vec3 ad_DAMAGE_RLICEG; // 24761
	glm::vec3 ad_DAMAGE_RLBLORD; // 24764
	glm::vec3 ad_DAMAGE_RLSKULLW; // 24767
	glm::vec3 ad_DAMAGE_RLDROLE; // 24770
	glm::vec3 ad_DAMAGE_RLARMY; // 24773
	glm::vec3 ad_DAMAGE_RLSWEEPER; // 24776
	glm::vec3 ad_DAMAGE_RLEIDO; // 24779
	glm::vec3 ad_DAMAGE_RLDGUARDQ; // 24782
	glm::vec3 ad_DAMAGE_RLFIRETOP; // 24785
	glm::vec3 ad_DAMAGE_HMSHAL; // 24788
	glm::vec3 ad_DAMAGE_PLASMA; // 24791
	int _24794[15];
	float ad_MONAI_MELEEGUG; // 24809
	float ad_MONAI_CHARGEDGARDQ2; // 24810
	glm::vec3 ad_MONAI_STOMPIMPACT; // 24811
	int _24814[10];
	int ad_SOUND_EMPTY; // 24824
	int ad_MODEL_EMPTY; // 24825
	int ad_MODEL_BROKEN; // 24826
	int ad_MODEL_IMPACT; // 24827
	int ad_MODEL_CORNER1; // 24828
	int ad_MODEL_CORNER2; // 24829
	int ad_MODEL_BACKPACK; // 24830
	int ad_MODEL_PLAYER; // 24831
	int ad_MODEL_PLAYER_HEAD; // 24832
	int ad_MODEL_PLAYER_EYES; // 24833
	int ad_MODEL_PLAYER_DANCE; // 24834
	int ad_SOUND_PLAYER_JUMP; // 24835
	int ad_SOUND_HEAL05; // 24836
	int ad_SOUND_HEAL15; // 24837
	int ad_SOUND_HEAL25; // 24838
	int ad_SOUND_HEAL100; // 24839
	int ad_SOUND_RESPAWN; // 24840
	int ad_SOUND_TALK; // 24841
	int ad_SOUND_MISFIRE; // 24842
	int ad_SOUND_REXP3; // 24843
	int ad_SOUND_PLASMA_LOAD; // 24844
	int ad_SOUND_PLASMA_FIRE; // 24845
	int ad_SOUND_PLASMA_HIT; // 24846
	int ad_SOUND_LASER_FIRE; // 24847
	int ad_SOUND_LASER_HIT; // 24848
	int ad_SOUND_LASER_RIC; // 24849
	int ad_SOUND_RESIST_ROCKET; // 24850
	int ad_MODEL_HEAL5; // 24851
	int ad_MODEL_HEAL15; // 24852
	int ad_MODEL_HEAL15B; // 24853
	int ad_MODEL_HEAL25; // 24854
	int ad_MODEL_HEAL25B; // 24855
	int ad_MODEL_HEAL100; // 24856
	int ad_MODEL_HEAL100B; // 24857
	int ad_MODEL_PROJ_DIAM2; // 24858
	int ad_MODEL_PROJ_SMOKE; // 24859
	int ad_MODEL_PROJ_SHELLC; // 24860
	int ad_MODEL_PROJ_NG; // 24861
	int ad_MODEL_PROJ_NGRED; // 24862
	int ad_MODEL_PROJ_SNG; // 24863
	int ad_MODEL_PROJ_GRENADE; // 24864
	int ad_MODEL_PROJ_GRENADEGRN; // 24865
	int ad_MODEL_PROJ_RINGSHOCK; // 24866
	int ad_MODEL_PROJ_RINGBLAST; // 24867
	int ad_MODEL_PROJ_ROCKET; // 24868
	int ad_MODEL_PROJ_ROCKETGRN; // 24869
	int ad_MODEL_PROJ_BEAM; // 24870
	int ad_MODEL_PROJ_GHOOK; // 24871
	int ad_MODEL_PROJ_FLESH; // 24872
	int ad_MODEL_PROJ_FLESHP; // 24873
	int ad_MODEL_PROJ_HKN; // 24874
	int ad_MODEL_PROJ_HKNGRN; // 24875
	int ad_MODEL_PROJ_DGUARDQ; // 24876
	int ad_MODEL_PROJ_SERG; // 24877
	int ad_MODEL_PROJ_FURY1; // 24878
	int ad_MODEL_PROJ_FURY2; // 24879
	int ad_MODEL_PROJ_JUDGER; // 24880
	int ad_MODEL_PROJ_DLORD1; // 24881
	int ad_MODEL_PROJ_DPRINCE1B; // 24882
	int ad_MODEL_PROJ_DPRINCE1R; // 24883
	int ad_MODEL_PROJ_DPRINCE2B; // 24884
	int ad_MODEL_PROJ_DPRINCE2R; // 24885
	int ad_MODEL_PROJ_NOUR1; // 24886
	int ad_MODEL_PROJ_NOUR2B; // 24887
	int ad_MODEL_PROJ_NOUR2P; // 24888
	int ad_MODEL_PROJ_NOUR2S; // 24889
	int ad_MODEL_PROJ_BLORD1B; // 24890
	int ad_MODEL_PROJ_BLORD1S; // 24891
	int ad_MODEL_PROJ_BLORDBOLT1; // 24892
	int ad_MODEL_PROJ_BLORDBEAM1; // 24893
	int ad_MODEL_PROJ_BLORD2B; // 24894
	int ad_MODEL_PROJ_BLORDBOLT2; // 24895
	int ad_MODEL_PROJ_BLORDBEAM2; // 24896
	int ad_MODEL_PROJ_SHAMLIT; // 24897
	int ad_MODEL_PROJ_SWEEPER1; // 24898
	int ad_MODEL_PROJ_SWEEPER2B; // 24899
	int ad_MODEL_PROJ_SWEEPER2R; // 24900
	int ad_MODEL_PROJ_WIZ; // 24901
	int ad_MODEL_PROJ_SPID; // 24902
	int ad_MODEL_PROJ_VORE; // 24903
	int ad_MODEL_PROJ_SWAMP; // 24904
	int ad_MODEL_PROJ_SHAL; // 24905
	int ad_MODEL_PROJ_SHALGRN; // 24906
	int ad_MODEL_PROJ_SHOME; // 24907
	int ad_MODEL_PROJ_SHOMEGRN; // 24908
	int ad_MODEL_PROJ_SBALL; // 24909
	int ad_MODEL_PROJ_SEGG; // 24910
	int ad_MODEL_PROJ_SSHELL; // 24911
	int ad_MODEL_PROJ_LAVA; // 24912
	int ad_MODEL_PROJ_SLIME; // 24913
	int ad_MODEL_PROJ_DROLE; // 24914
	int ad_MODEL_PROJ_DROLEGRN; // 24915
	int ad_MODEL_PROJ_LASER; // 24916
	int ad_MODEL_PROJ_LASERGRN; // 24917
	int ad_MODEL_PROJ_LASERBLUE; // 24918
	int ad_MODEL_PROJ_LIGHTNING2; // 24919
	int ad_MODEL_PROJ_PLASMA; // 24920
	int ad_MODEL_PROJ_PLASMAGRN; // 24921
	int ad_MODEL_PROJ_PGPLASMA; // 24922
	int ad_MODEL_PROJ_GAPLASMA; // 24923
	int ad_MODEL_PROJ_GAPLASMAGRN; // 24924
	int ad_MODEL_PROJ_BOLT1; // 24925
	int ad_MODEL_PROJ_BOLT2; // 24926
	int ad_MODEL_PROJ_SWSKULL; // 24927
	int ad_MODEL_PROJ_SWSKULLP; // 24928
	int ad_MODEL_PROJ_SWBALL; // 24929
	int ad_MODEL_PROJ_GARGBALL; // 24930
	int ad_MODEL_PROJ_GARGOYLE; // 24931
	int ad_MODEL_PROJ_GARGBALLGRN; // 24932
	int ad_MODEL_PROJ_GARGOYLEGRN; // 24933
	int ad_MODEL_PROJ_WTRAIL; // 24934
	int ad_MODEL_PROJ_WBALL; // 24935
	int ad_MODEL_PROJ_WBONE; // 24936
	int ad_MODEL_PROJ_WPOISON; // 24937
	int ad_MODEL_PROJ_WEGG; // 24938
	int ad_MODEL_PROJ_WSHELL; // 24939
	int ad_MODEL_PROJ_SCORP; // 24940
	int ad_MODEL_PROJ_MBALL; // 24941
	int ad_MODEL_PROJ_MPLASMA; // 24942
	int ad_MODEL_PROJ_MPOISON; // 24943
	int ad_MODEL_PROJ_MBLOOD; // 24944
	int ad_MODEL_PROJ_GROCK1; // 24945
	int ad_MODEL_PROJ_GROCK2; // 24946
	int ad_MODEL_PROJ_EIDO1; // 24947
	int ad_MODEL_PROJ_GSHARD; // 24948
	int ad_MODEL_PROJ_RAIND; // 24949
	int ad_MODEL_PROJ_ELF; // 24950
	int ad_MODEL_PROJ_SNOWBALL; // 24951
	int ad_MODEL_PROJ_CHTHON1; // 24952
	int ad_MODEL_PROJ_SHUB1; // 24953
	int ad_MODEL_PROJ_SHUB2; // 24954
	int ad_SEXP_SMALL; // 24955
	int ad_SEXP_MED; // 24956
	int ad_SEXP_BIG; // 24957
	int ad_SEXP_PLASMA_SMALL; // 24958
	int ad_SEXP_PLASMA_BIG; // 24959
	int ad_SEXP_POISON_SMALL; // 24960
	int ad_SEXP_POISON_MED; // 24961
	int ad_SEXP_ELECTRIC; // 24962
	int ad_SEXP_ICE_BIG; // 24963
	int ad_SBURST_FLAME; // 24964
	int ad_SBURST_FLAMEDP; // 24965
	int ad_SBURST_POISON; // 24966
	int ad_SBURST_POISONDP; // 24967
	int ad_SBURST_SMOKE; // 24968
	int ad_SBURST_STEAM; // 24969
	int ad_SBUBBLE_DROWN; // 24970
	int ad_SWATER_DRIP; // 24971
	int ad_SWATER_SPLASH; // 24972
	int ad_SBLOOD_DRIP; // 24973
	int ad_SBLOOD_SPLASH; // 24974
	int ad_SSLIME_DRIP; // 24975
	int ad_SSLIME_SPLASH; // 24976
	int ad_SMARSH_SMALL; // 24977
	int ad_SMARSH_MED; // 24978
	int ad_MODEL_GWEAP_AXE; // 24979
	int ad_MODEL_GWEAP_UPAXE; // 24980
	int ad_MODEL_GWEAP_GHOOK; // 24981
	int ad_MODEL_GWEAP_SG; // 24982
	int ad_MODEL_GWEAP_SSG; // 24983
	int ad_MODEL_GWEAP_UPSSG; // 24984
	int ad_MODEL_GWEAP_NG; // 24985
	int ad_MODEL_GWEAP_SNG; // 24986
	int ad_MODEL_GWEAP_GL; // 24987
	int ad_MODEL_GWEAP_RL; // 24988
	int ad_MODEL_GWEAP_LG; // 24989
	int ad_MODEL_GWEAP_UPLG; // 24990
	int ad_MODEL_VWEAP_AXE; // 24991
	int ad_MODEL_VWEAP_UPAXE; // 24992
	int ad_MODEL_VWEAP_GHOOK; // 24993
	int ad_MODEL_VWEAP_SG; // 24994
	int ad_MODEL_VWEAP_SSG; // 24995
	int ad_MODEL_VWEAP_UPSSG; // 24996
	int ad_MODEL_VWEAP_NG; // 24997
	int ad_MODEL_VWEAP_SNG; // 24998
	int ad_MODEL_VWEAP_GL; // 24999
	int ad_MODEL_VWEAP_RL; // 25000
	int ad_MODEL_VWEAP_LG; // 25001
	int ad_MODEL_VWEAP_UPLG; // 25002
	int ad_SOUND_GHOOKFIRE; // 25003
	int ad_SOUND_ARTSUIT1; // 25004
	int ad_SOUND_ARTSUIT2; // 25005
	int ad_SOUND_ARTPENT1; // 25006
	int ad_SOUND_ARTPENT2; // 25007
	int ad_SOUND_ARTPENT3; // 25008
	int ad_SOUND_ARTINV1; // 25009
	int ad_SOUND_ARTINV2; // 25010
	int ad_SOUND_ARTINV3; // 25011
	int ad_SOUND_ARTQUAD1; // 25012
	int ad_SOUND_ARTQUAD2; // 25013
	int ad_SOUND_ARTQUAD3; // 25014
	int ad_SOUND_ARTSHARP1; // 25015
	int ad_SOUND_ARTSHARP2; // 25016
	int ad_SOUND_ARTSHARP3; // 25017
	int ad_SOUND_ARTNAILP1; // 25018
	int ad_SOUND_ARTNAILP2; // 25019
	int ad_SOUND_ARTNAILP3; // 25020
	int ad_SOUND_ARTLSHIELD1; // 25021
	int ad_SOUND_ARTLSHIELD2; // 25022
	int ad_SOUND_ARTLSHIELD3; // 25023
	int ad_SOUND_ARTAIRTANK1; // 25024
	int ad_SOUND_ARTAIRTANK2; // 25025
	int ad_SOUND_ARTAIRTANK3; // 25026
	int ad_SOUND_ARTAIRTANK3B; // 25027
	int ad_SOUND_ARTBLASTBELT1; // 25028
	int ad_SOUND_ARTBLASTBELT2; // 25029
	int ad_SOUND_ARTBLASTBELT3; // 25030
	int ad_SOUND_ARTJUMPBOOTS1; // 25031
	int ad_SOUND_ARTJUMPBOOTS2; // 25032
	int ad_SOUND_ARTJUMPBOOTS3A; // 25033
	int ad_SOUND_ARTJUMPBOOTS3B; // 25034
	int ad_SOUND_ARTJUMPBOOTS3C; // 25035
	int ad_SOUND_HEARTBEAT; // 25036
	int ad_SOUND_FS_SLOW1; // 25037
	int ad_SOUND_FS_SLOW2; // 25038
	int ad_SOUND_FS_SLOW3; // 25039
	int ad_SOUND_FS_SLOW4; // 25040
	int ad_SOUND_FS_SLOW5; // 25041
	int ad_SOUND_FS_DRAG1; // 25042
	int ad_SOUND_FS_DRAG2; // 25043
	int ad_SOUND_FS_DRAG3; // 25044
	int ad_SOUND_FS_DRAG4; // 25045
	int ad_SOUND_FS_DRAG5; // 25046
	int ad_SOUND_FS_LIGHT1; // 25047
	int ad_SOUND_FS_LIGHT2; // 25048
	int ad_SOUND_FS_LIGHT3; // 25049
	int ad_SOUND_FS_LIGHT4; // 25050
	int ad_SOUND_FS_LIGHT5; // 25051
	int ad_SOUND_FS_MEDIUM1; // 25052
	int ad_SOUND_FS_MEDIUM2; // 25053
	int ad_SOUND_FS_MEDIUM3; // 25054
	int ad_SOUND_FS_MEDIUM4; // 25055
	int ad_SOUND_FS_MEDIUM5; // 25056
	int ad_SOUND_FS_HEAVY1; // 25057
	int ad_SOUND_FS_HEAVY2; // 25058
	int ad_SOUND_FS_HEAVY3; // 25059
	int ad_SOUND_FS_HEAVY4; // 25060
	int ad_SOUND_FS_HEAVY5; // 25061
	int ad_SOUND_FS_LARGE1; // 25062
	int ad_SOUND_FS_LARGE2; // 25063
	int ad_SOUND_FS_LARGE3; // 25064
	int ad_SOUND_FS_LARGE4; // 25065
	int ad_SOUND_FS_LARGE5; // 25066
	int ad_SOUND_FS_GIANT1; // 25067
	int ad_SOUND_FS_GIANT2; // 25068
	int ad_SOUND_FS_GIANT3; // 25069
	int ad_SOUND_FS_GIANT4; // 25070
	int ad_SOUND_FS_GIANT5; // 25071
	int _25072[27];
	float ad_CG_ZOMBIE; // 25099
	float ad_CG_BOSS; // 25100
	float ad_CT_MISCCAM; // 25101
	float ad_PARTICLE_STYLE_BLASTBELT; // 25102
	float ad_CT_TETHERENT; // 25103
	float ad_CT_ESTATE; // 25104
	float ad_CT_TEMPSPARK; // 25105
	float ad_CT_TEMPSTREAM; // 25106
	float ad_CT_TEMPTRIG; // 25107
	float ad_CT_REFLECTPLASMA; // 25108
	float ad_CT_SUMMONLIGHT; // 25109
	float ad_CT_TARGETNUMBER; // 25110
	float ad_CT_MONENFORCER; // 25111
	float ad_CT_MONDEMON; // 25112
	float ad_CT_MONDOG; // 25113
	float ad_CT_MONFISH; // 25114
	float ad_CT_MONKNIGHT; // 25115
	float ad_CT_MONOGRE; // 25116
	float ad_CT_MONOGREFISH; // 25117
	float ad_CT_MONSHAL; // 25118
	float ad_CT_MONSHAM; // 25119
	float ad_CT_MONBOGLORD; // 25120
	float ad_CT_MONWIZARD; // 25121
	float ad_CT_CACHEWIZARD; // 25122
	float ad_CT_MINIONWIZARD; // 25123
	float ad_CT_MONZOMBIE; // 25124
	float ad_CT_MONIDCHTHON; // 25125
	float ad_CT_MONXXCHTHON; // 25126
	float ad_CT_MONFIRETOP; // 25127
	float ad_CT_MONIDSHUB; // 25128
	float ad_CT_MONXXSHUB; // 25129
	float ad_CT_MONDCROSS; // 25130
	float ad_CT_MONDFURY; // 25131
	float ad_CT_MONDKNIGHT; // 25132
	float ad_CT_MONDPRINCE; // 25133
	float ad_CT_MONDSERG; // 25134
	float ad_CT_MONLOSTSOUL; // 25135
	float ad_CT_CACHELOSTSOUL; // 25136
	float ad_CT_MINIONLOSTSOUL; // 25137
	float ad_CT_MONHOGRE; // 25138
	float ad_CT_MONHOGREHAM; // 25139
	float ad_CT_MONZOMBIEK; // 25140
	float ad_CT_MONNOUR; // 25141
	float ad_CT_MONARMYROCKET; // 25142
	float ad_CT_MONARMYGRENADE; // 25143
	float ad_CT_MONARMYPLASMA; // 25144
	float ad_CT_MONDEFENDER; // 25145
	float ad_CT_MONELIMATOR; // 25146
	float ad_CT_MONDEFLECTOR; // 25147
	int _25148[1];
	float ad_CT_MONBOIL; // 25149
	float ad_CT_MONSEEKER; // 25150
	float ad_CT_MONSWEEPER; // 25151
	float ad_CT_MONMAMMOTH; // 25152
	float ad_CT_MONJUDGE; // 25153
	float ad_CT_MONJUSTICE; // 25154
	float ad_CT_MONSPIDER; // 25155
	float ad_CT_CACHESPIDER; // 25156
	float ad_CT_MINIONSPIDER; // 25157
	float ad_CT_MONSTEELCLAW; // 25158
	float ad_CT_MONSCORPION; // 25159
	float ad_CT_CACHESCORPION; // 25160
	float ad_CT_MINIONSCORPION; // 25161
	float ad_CT_MONSKULLW; // 25162
	float ad_CT_MONGARGOYLE; // 25163
	float ad_CT_CACHEGARGOYLE; // 25164
	float ad_CT_MINIONGARGOYLE; // 25165
	float ad_CT_MONGOLEM; // 25166
	float ad_CT_MONICEGOLEM; // 25167
	float ad_CT_MONICEGOLEMWAVE; // 25168
	float ad_CT_MONMINOTAUR; // 25169
	float ad_CT_MONEIDOLON; // 25170
	float ad_CT_MONEIDOLONWAVE; // 25171
	float ad_CT_MONWRAITH; // 25172
	float ad_CT_MONMUMMY; // 25173
	float ad_CT_MONEEL; // 25174
	float ad_CT_MONINVSWORD; // 25175
	float ad_CT_MONELF; // 25176
	float ad_CT_MONRAINDEER; // 25177
	float ad_CT_MONSNOWMAN; // 25178
	float ad_CT_MONSANTA; // 25179
	float ad_CT_MONVORELING; // 25180
	float ad_CT_CACHEVORELING; // 25181
	float ad_CT_MINIONVORELING; // 25182
	float ad_CT_MONSWAMPLING; // 25183
	float ad_CT_MONDGUARDQ; // 25184
	float ad_CT_MONDLORD; // 25185
	float ad_CT_MONDROLE; // 25186
	float ad_CT_MONFREDDIE; // 25187
	float ad_CT_MONGAUNT; // 25188
	float ad_CT_CACHEGAUNT; // 25189
	float ad_CT_MINIONGAUNT; // 25190
	float ad_CT_MONJIM; // 25191
	float ad_CT_MONJIMROCKET; // 25192
	float ad_CT_MONSENTINEL; // 25193
	float ad_CT_MONPYRO; // 25194
	float ad_CT_MONFUMIGATOR; // 25195
	float ad_CT_MONCENTURION; // 25196
	float ad_CT_MONFLOYD; // 25197
	float ad_CT_PROJ_TRACE; // 25198
	float ad_CT_PROJ_TRACEPART; // 25199
	float ad_CT_PROJ_SHELLC; // 25200
	float ad_CT_PROJ_SG; // 25201
	float ad_CT_PROJ_SSG; // 25202
	float ad_CT_PROJ_NG; // 25203
	float ad_CT_PROJ_SNG; // 25204
	float ad_CT_PROJ_MONNG; // 25205
	float ad_CT_PROJ_REFNG; // 25206
	float ad_CT_PROJ_HKN; // 25207
	float ad_CT_PROJ_WBONE; // 25208
	float ad_CT_PROJ_GROCK; // 25209
	float ad_CT_PROJ_SCORP; // 25210
	float ad_CT_PROJ_DLORD; // 25211
	float ad_CT_PROJ_SANTA; // 25212
	float ad_CT_PROJ_WIZ; // 25213
	float ad_CT_PROJ_NOUR1; // 25214
	float ad_CT_PROJ_MPOISON; // 25215
	float ad_CT_PROJ_MBLOOD; // 25216
	float ad_CT_PROJ_FURY2; // 25217
	float ad_CT_PROJ_PLASMA; // 25218
	float ad_CT_PROJ_FLAME; // 25219
	float ad_CT_PROJ_LASER; // 25220
	float ad_CT_PROJ_RICLASER; // 25221
	float ad_CT_PROJ_WBOLT; // 25222
	float ad_CT_PROJ_BOLT1; // 25223
	float ad_CT_PROJ_BLBOLT; // 25224
	float ad_CT_PROJ_BLBOLT2; // 25225
	float ad_CT_PROJ_GLMON; // 25226
	float ad_CT_PROJ_MEGG; // 25227
	float ad_CT_PROJ_CHTHON2; // 25228
	float ad_CT_PROJ_SHUB2; // 25229
	float ad_CT_PROJ_NOUR2; // 25230
	float ad_CT_PROJ_FLESH; // 25231
	float ad_CT_PROJ_SPID; // 25232
	float ad_CT_PROJ_VORE; // 25233
	float ad_CT_PROJ_SWAMP; // 25234
	float ad_CT_PROJ_ELF; // 25235
	float ad_CT_PROJ_SWEEPER2; // 25236
	float ad_CT_PROJ_DPRINCE2; // 25237
	float ad_CT_PROJ_ROCKET; // 25238
	float ad_CT_PROJ_ARMY; // 25239
	float ad_CT_PROJ_JIM2; // 25240
	float ad_CT_PROJ_SKULLW; // 25241
	float ad_CT_PROJ_SEEKER; // 25242
	float ad_CT_PROJ_RAINDEER; // 25243
	float ad_CT_PROJ_DGUARDQ; // 25244
	float ad_CT_PROJ_DEFLECT1; // 25245
	float ad_CT_PROJ_SWEEP1; // 25246
	float ad_CT_PROJ_GARG; // 25247
	float ad_CT_PROJ_DROLE; // 25248
	float ad_CT_PROJ_FURY1; // 25249
	float ad_CT_PROJ_DPRINCE1; // 25250
	float ad_CT_PROJ_JUDGER; // 25251
	float ad_CT_PROJ_JUSTICER; // 25252
	float ad_CT_PROJ_LAVA; // 25253
	float ad_CT_PROJ_CHTHON; // 25254
	float ad_CT_PROJ_FIRETOP; // 25255
	float ad_CT_PROJ_EIDO1; // 25256
	float ad_CT_PROJ_ICEG1; // 25257
	float ad_CT_PROJ_BLORD; // 25258
	float ad_CT_PROJ_BLORD2; // 25259
	int _25260[138];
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
	int ad_color_x; // 25417
	int _25418[3];
	float ad_OneEightyOverPi; // 25421
	float ad_PiOverOneEighty; // 25422
	int _25423[1];
	float ad_mathlib_accuracy; // 25424
	int _25425[71];
	int ad_neworigin; // 25496
	int _25497[6];
	int ad_dest; // 25503
	int _25504[51];
	float ad_magicseed_x; // 25555
	float ad_magicseed_y; // 25556
	float ad_magicseed_z; // 25557
	float ad_randomorg; // 25558
	float ad_randomseed[6]; // 25559
	float ad_randomflags; // 25565
	float ad_randomprev[16]; // 25566
	float ad_randomammo; // 25582
	float ad_randomcache; // 25583
	float ad_savegamechaos; // 25584
	float ad_savegameseed; // 25585
	float ad_RND_RANGEMAX; // 25586
	float ad_RND_MAGICB; // 25587
	float ad_RND_NEGATIVE; // 25588
	float ad_RND_POSITIVE; // 25589
	float ad_RND_HIGH; // 25590
	int _25591[80];
	int ad_RND_SURPRISEPOS; // 25671
	int ad_RND_SURPRISENEG; // 25672
	int _25673[120];
	int ad_SOUND_BRK_ROCK; // 25793
	int ad_SOUND_BRK_WOOD; // 25794
	int ad_SOUND_BRK_GLASS; // 25795
	int ad_SOUND_BRK_METAL; // 25796
	int ad_SOUND_BRK_FLESH; // 25797
	int ad_SOUND_BRK_CERAMIC; // 25798
	int ad_SOUND_IMP_ROCK1; // 25799
	int ad_SOUND_IMP_ROCK2; // 25800
	int ad_SOUND_IMP_ROCK3; // 25801
	int ad_SOUND_IMP_ROCK4; // 25802
	int ad_SOUND_IMP_WOOD1; // 25803
	int ad_SOUND_IMP_WOOD2; // 25804
	int ad_SOUND_IMP_WOOD3; // 25805
	int ad_SOUND_IMP_WOOD4; // 25806
	int ad_SOUND_IMP_GLASS1; // 25807
	int ad_SOUND_IMP_GLASS2; // 25808
	int ad_SOUND_IMP_GLASS3; // 25809
	int ad_SOUND_IMP_GLASS4; // 25810
	int ad_SOUND_IMP_METAL1; // 25811
	int ad_SOUND_IMP_METAL2; // 25812
	int ad_SOUND_IMP_METAL3; // 25813
	int ad_SOUND_IMP_METAL4; // 25814
	int ad_SOUND_IMP_FLESH1; // 25815
	int ad_SOUND_IMP_FLESH2; // 25816
	int ad_SOUND_IMP_FLESH3; // 25817
	int ad_SOUND_IMP_FLESH4; // 25818
	int ad_SOUND_IMP_CERAMIC1; // 25819
	int ad_SOUND_IMP_CERAMIC2; // 25820
	int ad_SOUND_IMP_CERAMIC3; // 25821
	int ad_SOUND_IMP_CERAMIC4; // 25822
	int ad_MODEL_BRK_ROCK1A; // 25823
	int ad_MODEL_BRK_ROCK1B; // 25824
	int ad_MODEL_BRK_ROCK1C; // 25825
	int ad_MODEL_BRK_ROCK1D; // 25826
	int ad_MODEL_BRK_ROCK2A; // 25827
	int ad_MODEL_BRK_ROCK2B; // 25828
	int ad_MODEL_BRK_ROCK2C; // 25829
	int ad_MODEL_BRK_ROCK2D; // 25830
	int ad_MODEL_BRK_ROCK3A; // 25831
	int ad_MODEL_BRK_ROCK3B; // 25832
	int ad_MODEL_BRK_ROCK3C; // 25833
	int ad_MODEL_BRK_ROCK3D; // 25834
	int ad_MODEL_BRK_ROCK4A; // 25835
	int ad_MODEL_BRK_ROCK4B; // 25836
	int ad_MODEL_BRK_ROCK4C; // 25837
	int ad_MODEL_BRK_ROCK4D; // 25838
	int ad_MODEL_BRK_ROCK5A; // 25839
	int ad_MODEL_BRK_ROCK5B; // 25840
	int ad_MODEL_BRK_ROCK5C; // 25841
	int ad_MODEL_BRK_ROCK5D; // 25842
	int ad_MODEL_BRK_ROCK6A; // 25843
	int ad_MODEL_BRK_ROCK6B; // 25844
	int ad_MODEL_BRK_ROCK6C; // 25845
	int ad_MODEL_BRK_ROCK6D; // 25846
	int ad_MODEL_BRK_ROCK7A; // 25847
	int ad_MODEL_BRK_ROCK7B; // 25848
	int ad_MODEL_BRK_ROCK7C; // 25849
	int ad_MODEL_BRK_ROCK7D; // 25850
	int ad_MODEL_BRK_ROCK8A; // 25851
	int ad_MODEL_BRK_ROCK8B; // 25852
	int ad_MODEL_BRK_ROCK8C; // 25853
	int ad_MODEL_BRK_ROCK8D; // 25854
	int ad_MODEL_BRK_ROCK9A; // 25855
	int ad_MODEL_BRK_ROCK9B; // 25856
	int ad_MODEL_BRK_ROCK9C; // 25857
	int ad_MODEL_BRK_ROCK9D; // 25858
	int ad_MODEL_BRK_WOOD1A; // 25859
	int ad_MODEL_BRK_WOOD1B; // 25860
	int ad_MODEL_BRK_WOOD1C; // 25861
	int ad_MODEL_BRK_WOOD1D; // 25862
	int ad_MODEL_BRK_WOOD2A; // 25863
	int ad_MODEL_BRK_WOOD2B; // 25864
	int ad_MODEL_BRK_WOOD2C; // 25865
	int ad_MODEL_BRK_WOOD2D; // 25866
	int ad_MODEL_BRK_WOOD3A; // 25867
	int ad_MODEL_BRK_WOOD3B; // 25868
	int ad_MODEL_BRK_WOOD3C; // 25869
	int ad_MODEL_BRK_WOOD3D; // 25870
	int ad_MODEL_BRK_WOOD4A; // 25871
	int ad_MODEL_BRK_WOOD4B; // 25872
	int ad_MODEL_BRK_WOOD4C; // 25873
	int ad_MODEL_BRK_WOOD4D; // 25874
	int ad_MODEL_BRK_GLASS1A; // 25875
	int ad_MODEL_BRK_GLASS1B; // 25876
	int ad_MODEL_BRK_GLASS1C; // 25877
	int ad_MODEL_BRK_GLASS1D; // 25878
	int ad_MODEL_BRK_GLASS2A; // 25879
	int ad_MODEL_BRK_GLASS2B; // 25880
	int ad_MODEL_BRK_GLASS2C; // 25881
	int ad_MODEL_BRK_GLASS2D; // 25882
	int ad_MODEL_BRK_GLASS3A; // 25883
	int ad_MODEL_BRK_GLASS3B; // 25884
	int ad_MODEL_BRK_GLASS3C; // 25885
	int ad_MODEL_BRK_GLASS3D; // 25886
	int ad_MODEL_BRK_GLASS4A; // 25887
	int ad_MODEL_BRK_GLASS4B; // 25888
	int ad_MODEL_BRK_GLASS4C; // 25889
	int ad_MODEL_BRK_GLASS4D; // 25890
	int ad_MODEL_BRK_METAL1A; // 25891
	int ad_MODEL_BRK_METAL1B; // 25892
	int ad_MODEL_BRK_METAL1C; // 25893
	int ad_MODEL_BRK_METAL1D; // 25894
	int ad_MODEL_BRK_METAL2A; // 25895
	int ad_MODEL_BRK_METAL2B; // 25896
	int ad_MODEL_BRK_METAL2C; // 25897
	int ad_MODEL_BRK_METAL2D; // 25898
	int ad_MODEL_BRK_METAL3A; // 25899
	int ad_MODEL_BRK_METAL3B; // 25900
	int ad_MODEL_BRK_METAL3C; // 25901
	int ad_MODEL_BRK_METAL3D; // 25902
	int ad_MODEL_BRK_METAL4A; // 25903
	int ad_MODEL_BRK_METAL4B; // 25904
	int ad_MODEL_BRK_METAL4C; // 25905
	int ad_MODEL_BRK_METAL4D; // 25906
	int ad_MODEL_BRK_METAL5A; // 25907
	int ad_MODEL_BRK_METAL5B; // 25908
	int ad_MODEL_BRK_METAL5C; // 25909
	int ad_MODEL_BRK_METAL5D; // 25910
	int ad_MODEL_BRK_BRICK1A; // 25911
	int ad_MODEL_BRK_BRICK1B; // 25912
	int ad_MODEL_BRK_BRICK1C; // 25913
	int ad_MODEL_BRK_BRICK1D; // 25914
	int ad_MODEL_BRK_BRICK2A; // 25915
	int ad_MODEL_BRK_BRICK2B; // 25916
	int ad_MODEL_BRK_BRICK2C; // 25917
	int ad_MODEL_BRK_BRICK2D; // 25918
	int ad_MODEL_BRK_BRICK3A; // 25919
	int ad_MODEL_BRK_BRICK3B; // 25920
	int ad_MODEL_BRK_BRICK3C; // 25921
	int ad_MODEL_BRK_BRICK3D; // 25922
	int ad_MODEL_BRK_BRICK4A; // 25923
	int ad_MODEL_BRK_BRICK4B; // 25924
	int ad_MODEL_BRK_BRICK4C; // 25925
	int ad_MODEL_BRK_BRICK4D; // 25926
	int ad_MODEL_BRK_BRICK5A; // 25927
	int ad_MODEL_BRK_BRICK5B; // 25928
	int ad_MODEL_BRK_BRICK5C; // 25929
	int ad_MODEL_BRK_BRICK5D; // 25930
	int ad_MODEL_BRK_BRICK6A; // 25931
	int ad_MODEL_BRK_BRICK6B; // 25932
	int ad_MODEL_BRK_BRICK6C; // 25933
	int ad_MODEL_BRK_BRICK6D; // 25934
	int ad_MODEL_BRK_BRICK7A; // 25935
	int ad_MODEL_BRK_BRICK7B; // 25936
	int ad_MODEL_BRK_BRICK7C; // 25937
	int ad_MODEL_BRK_BRICK7D; // 25938
	int ad_MODEL_BRK_BRICK8A; // 25939
	int ad_MODEL_BRK_BRICK8B; // 25940
	int ad_MODEL_BRK_BRICK8C; // 25941
	int ad_MODEL_BRK_BRICK8D; // 25942
	int ad_MODEL_BRK_FLESH1A; // 25943
	int ad_MODEL_BRK_FLESH1B; // 25944
	int ad_MODEL_BRK_FLESH1C; // 25945
	int ad_MODEL_BRK_FLESH1D; // 25946
	int ad_MODEL_BRK_FLESH2A; // 25947
	int ad_MODEL_BRK_FLESH2B; // 25948
	int ad_MODEL_BRK_FLESH2C; // 25949
	int ad_MODEL_BRK_FLESH2D; // 25950
	int ad_MODEL_BRK_FLESH3A; // 25951
	int ad_MODEL_BRK_FLESH3B; // 25952
	int ad_MODEL_BRK_FLESH3C; // 25953
	int ad_MODEL_BRK_FLESH3D; // 25954
	int ad_SOUND_AXE_SWIPE1; // 25955
	int ad_SOUND_AXE_SWIPE2; // 25956
	int ad_SOUND_AXE_WOOD; // 25957
	int ad_SOUND_AXE_GLASS; // 25958
	int ad_SOUND_AXE_METAL; // 25959
	int ad_SOUND_AXE_FLESH; // 25960
	int ad_SOUND_AXE_CERAMIC; // 25961
	int ad_SOUND_AXE_PLAYER; // 25962
	int ad_SOUND_AXE_STONE; // 25963
	int _25964[22];
	int ad_SOUND_PUSH_ROCK1; // 25986
	int ad_SOUND_PUSH_ROCK2; // 25987
	int ad_SOUND_PUSH_ROCK3; // 25988
	int ad_SOUND_PUSH_WOOD1; // 25989
	int ad_SOUND_PUSH_WOOD2; // 25990
	int ad_SOUND_PUSH_WOOD3; // 25991
	int ad_SOUND_PUSH_GLASS1; // 25992
	int ad_SOUND_PUSH_GLASS2; // 25993
	int ad_SOUND_PUSH_GLASS3; // 25994
	int ad_SOUND_PUSH_METAL1; // 25995
	int ad_SOUND_PUSH_METAL2; // 25996
	int ad_SOUND_PUSH_METAL3; // 25997
	int ad_SOUND_PUSH_BRICK1; // 25998
	int ad_SOUND_PUSH_BRICK2; // 25999
	int ad_SOUND_PUSH_BRICK3; // 26000
	int _26001[14];
	int ad_shad_str[10]; // 26015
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
	int _26041[15];
	int ad_dpp_vel; // 26056
	int _26057[6];
	int ad_part_qcdir; // 26063
	int _26064[7];
	int ad_part_qcorigin; // 26071
	int _26072[18];
	int ad_part_ofs; // 26090
	int _26091[3];
	int ad_part_velbase; // 26094
	int _26095[2];
	int ad_part_vel; // 26097
	int _26098[2];
	int ad_part_velrand_x; // 26100
	int _26101[3];
	int ad_part_vol; // 26104
	int _26105[29];
	int ad_DPP_TRBLOOD; // 26134
	int ad_DPP_TRSBLOOD; // 26135
	int ad_DPP_TRPBLOOD; // 26136
	int ad_DPP_TRLASER; // 26137
	int ad_DPP_TEEXPLODE; // 26138
	int ad_DPP_TRPLASMA; // 26139
	int ad_DPP_TEPLASMA; // 26140
	int ad_DPP_TEPLASMABIG; // 26141
	int ad_DPP_TRPOISON; // 26142
	int ad_DPP_TEPOISON; // 26143
	int ad_DPP_TEPOISONMED; // 26144
	int ad_DPP_TEBSMOKE; // 26145
	int ad_DPP_TEBFLAME; // 26146
	int ad_DPP_TEBPOISON; // 26147
	int ad_DPP_PORTALFRONT; // 26148
	int ad_DPP_PORTALSIDE; // 26149
	int ad_DPP_PORTALDOWN; // 26150
	int ad_DPP_PORTALUP; // 26151
	int ad_DPP_FCIRCLE; // 26152
	int ad_DPP_BFCIRCLE; // 26153
	int ad_DPP_JUMPPAD; // 26154
	int ad_DPP_BOOKBLUE; // 26155
	int ad_DPP_BOOKRED; // 26156
	int ad_DPP_BOOKGOLD; // 26157
	int ad_DPP_OPENBOOKBLUE; // 26158
	int ad_DPP_OPENBOOKRED; // 26159
	int ad_DPP_OPENBOOKGOLD; // 26160
	int ad_DPP_ELECTRIC; // 26161
	int ad_DPP_FLAMES; // 26162
	int ad_DPP_FLAMET; // 26163
	int ad_DPP_FLAMEL; // 26164
	int ad_DPP_SKILLPILLAR; // 26165
	int ad_DPP_BSKILLPILLAR; // 26166
	int ad_DPP_GSKILLPILLAR; // 26167
	int ad_DPP_PSKILLPILLAR; // 26168
	int ad_DPP_ALTARRED; // 26169
	int ad_DPP_ALTARGREY; // 26170
	int ad_DPP_RESPAWN; // 26171
	int ad_DPP_MEGAH; // 26172
	int ad_DPP_ARMOR1; // 26173
	int ad_DPP_ARMOR2; // 26174
	int ad_DPP_ARMOR2BLUE; // 26175
	int ad_DPP_ARMOR3; // 26176
	int ad_DPP_KEYSILVER; // 26177
	int ad_DPP_KEYGOLD; // 26178
	int ad_DPP_KEYRED; // 26179
	int ad_DPP_KEYGREEN; // 26180
	int ad_DPP_KEYPURPLE; // 26181
	int ad_DPP_KEYWHITE; // 26182
	int ad_DPP_SIGIL; // 26183
	int ad_DPP_BACKPACK; // 26184
	int ad_DPP_BACKPACKB; // 26185
	int ad_DPP_BACKPACKG; // 26186
	int ad_DPP_BACKPACKR; // 26187
	int ad_DPP_BACKPACKY; // 26188
	int ad_DPP_SUIT; // 26189
	int ad_DPP_PENT; // 26190
	int ad_DPP_SRING; // 26191
	int ad_DPP_QUAD; // 26192
	int ad_DPP_SHARP; // 26193
	int ad_DPP_SHARPG; // 26194
	int ad_DPP_PIERCE; // 26195
	int ad_DPP_LAVASHIELD; // 26196
	int ad_DPP_AIRTANK; // 26197
	int ad_DPP_BLASTBELT; // 26198
	int ad_DPP_BLASTBELT2; // 26199
	int ad_DPP_JBOOTS; // 26200
	int ad_DPP_TOMEOFP; // 26201
	int ad_DPP_TEVORESPIKE; // 26202
	int ad_DPP_WRAITHEXPLODE; // 26203
	int ad_DPP_BURSTFLAME; // 26204
	int ad_DPP_FCIRCLE_RING; // 26205
	int ad_DPP_SIGILPICKUP; // 26206
	int ad_DPP_BURSTSHOCKWAVE1; // 26207
	int ad_DPP_PYROFLAME1; // 26208
	int ad_DPP_PYROFLAME2; // 26209
	int ad_DPP_PYROFLAME3; // 26210
	int ad_DPP_VELSMOKEGREY1; // 26211
	int ad_DPP_VELSMOKEGREY2; // 26212
	int ad_DPP_VELSMOKEWHITE; // 26213
	int ad_DPP_VELSMOKETOXIC; // 26214
	int ad_DPP_VELSMOKEGREEN; // 26215
	int ad_DPP_VELSMOKEPURPLE; // 26216
	int ad_DPP_VELSMOKERED; // 26217
	int ad_DPP_VELSMOKEFIRE; // 26218
	int ad_DPP_RINGPARTY; // 26219
	int ad_DPP_RINGPARTG; // 26220
	int ad_DPP_RINGPARTR; // 26221
	int ad_DPP_RINGPARTB; // 26222
	int ad_DPP_RINGPARTP; // 26223
	int ad_DPP_RINGPARTW; // 26224
	int ad_DPP_BURSTPARTY; // 26225
	int ad_DPP_BURSTPARTG; // 26226
	int ad_DPP_BURSTPARTR; // 26227
	int ad_DPP_BURSTPARTB; // 26228
	int ad_DPP_BURSTPARTP; // 26229
	int ad_DPP_BURSTPARTW; // 26230
	int ad_DPP_TRAILPARTY; // 26231
	int ad_DPP_TRAILPARTG; // 26232
	int ad_DPP_TRAILPARTR; // 26233
	int ad_DPP_TRAILPARTB; // 26234
	int ad_DPP_TRAILPARTP; // 26235
	int ad_DPP_TRAILPARTW; // 26236
	int ad_DPP_FFIELDPARTY; // 26237
	int ad_DPP_FFIELDPARTG; // 26238
	int ad_DPP_FFIELDPARTR; // 26239
	int ad_DPP_FFIELDPARTB; // 26240
	int ad_DPP_FFIELDPARTP; // 26241
	int ad_DPP_FFIELDPARTW; // 26242
	int ad_PART_BUBBLE_BLUE; // 26243
	int ad_PART_DOTMED_BLUE; // 26244
	int ad_PART_DOTSML_BLUE; // 26245
	int ad_PART_DOTMED_DBLUE; // 26246
	int ad_PART_DOTSML_DBLUE; // 26247
	int ad_PART_BUBBLE_YELLOW; // 26248
	int ad_PART_DOTMED_YELLOW; // 26249
	int ad_PART_DOTSML_YELLOW; // 26250
	int ad_PART_DOTSML_GOLD; // 26251
	int ad_PART_BUBBLE_RED; // 26252
	int ad_PART_DOTMED_RED; // 26253
	int ad_PART_DOTSML_RED; // 26254
	int ad_PART_DOTMED_GREEN; // 26255
	int ad_PART_DOTSML_GREEN; // 26256
	int ad_PART_DOTMED_LGREEN; // 26257
	int ad_PART_DOTSML_LGREEN; // 26258
	int ad_PART_DOTSML_PURP; // 26259
	int ad_PART_DOTMED_PURP; // 26260
	int ad_PART_BUBBLE_WHITE; // 26261
	int ad_PART_DOTSML_WHITE; // 26262
	int ad_PART_DOTMED_GREY; // 26263
	int ad_PART_DOTSML_GREY; // 26264
	int ad_PART_TORCH1; // 26265
	int ad_PART_TORCH2; // 26266
	int ad_PART_BOOKRUNE1; // 26267
	int ad_PART_BOOKRUNE2; // 26268
	int _26269[45];
	int ad_gib_ofs; // 26314
	int _26315[18];
	int ad_gib1origin; // 26333
	int _26334[2];
	int ad_gib2origin; // 26336
	int _26337[2];
	int ad_gib3origin; // 26339
	int _26340[5];
	int ad_gibvel_x; // 26345
	int _26346[2];
	int ad_gibmins; // 26348
	int _26349[2];
	int ad_gibmaxs; // 26351
	int _26352[15];
	int ad_gibpartoffset; // 26367
	int _26368[3];
	int ad_GIB_SOUND_HEAVY; // 26371
	int ad_GIB_SOUND_HEAVY2; // 26372
	int ad_GIB_SOUND_METALA; // 26373
	int ad_GIB_SOUND_METALB; // 26374
	int ad_GIB_SOUND_CHAIN; // 26375
	int ad_GIB_SOUND_WOOD; // 26376
	int ad_GIB_SOUND_UDEATH; // 26377
	int ad_GIB_SOUND_ACID; // 26378
	int ad_GIB_SOUND_SDEATH; // 26379
	int ad_GIB1_BLOOD; // 26380
	int ad_GIB2_BLOOD; // 26381
	int ad_GIB3_BLOOD; // 26382
	int ad_GIB4_BLOOD; // 26383
	int ad_GIB5_BLOOD; // 26384
	int ad_GIB1_STONE; // 26385
	int ad_GIB2_STONE; // 26386
	int ad_GIB3_STONE; // 26387
	int ad_GIB4_STONE; // 26388
	int ad_GIB5_STONE; // 26389
	int ad_GIB1_POISON; // 26390
	int ad_GIB2_POISON; // 26391
	int ad_GIB3_POISON; // 26392
	int ad_GIB4_POISON; // 26393
	int ad_GIB5_POISON; // 26394
	int ad_GIB1_SOUND; // 26395
	int ad_GIB3_SOUND; // 26396
	int ad_GIB5_SOUND; // 26397
	int ad_GIBHIT1_SOUND; // 26398
	int ad_GIBHIT2_SOUND; // 26399
	int ad_GIBHIT3_SOUND; // 26400
	int ad_GIBHIT4_SOUND; // 26401
	int ad_GIBHIT5_SOUND; // 26402
	int ad_GIBHIT1_STONESOUND; // 26403
	int ad_GIBHIT3_STONESOUND; // 26404
	int ad_GIBHIT5_STONESOUND; // 26405
	int ad_GIBHIT1_METALSOUND; // 26406
	int ad_GIBHIT3_METALSOUND; // 26407
	int ad_GIBHIT5_METALSOUND; // 26408
	int _26409[145];
	int ad_proj_attqty; // 26554
	int _26555[12];
	int ad_MODEL_PROJ_FLAMETINY; // 26567
	int ad_MODEL_PROJ_FLAMESML; // 26568
	int ad_MODEL_PROJ_FLAMEMED; // 26569
	int ad_MODEL_PROJ_BFLAMETINY; // 26570
	int ad_MODEL_PROJ_BFLAMESML; // 26571
	int ad_MODEL_PROJ_BFLAMEMED; // 26572
	int _26573[86];
	game::Ent ad_lastspawn; // 26659
	int _26660[10];
	game::Ent ad_bodyque_head; // 26670
	int _26671[5];
	int ad_cshift_col; // 26676
	int _26677[5];
	float ad_bitflags[24]; // 26682
	float ad_mapvar[6]; // 26706
	int _26712[20];
	float ad_ALL_ITARTIFACTS; // 26732
	glm::vec3 ad_DEBUFF_BLEED_COL; // 26733
	int _26736[31];
	int ad_GHC_SEARCHSTR; // 26767
	int _26768[79];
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
	int _26920[13];
	float ad_BBOX_CUSTOM; // 26933
	int _26934[15];
	int ad_WEAPON_PICKUP; // 26949
	int ad_AMMO_PICKUP; // 26950
	glm::vec3 ad_VEC_HEAL_MIN; // 26951
	glm::vec3 ad_VEC_HEAL_MAX; // 26954
	int _26957[252];
	int ad_light_style_str[64]; // 27209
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
	int _35812[4];
	int vr_ad_shotfrom; // 35816
	int _35817[2];
	int vr_ad_impactdir; // 35819
	int _35820[2];
	int vr_ad_launchfrom; // 35822
	int _35823[6];
	float vr_ad_skysent; // 35829
	int _35830[1];
	game::Ent vr_ad_spot; // 35831
	float vr_ad_firstframe; // 35832
	int _35833[2];
	int vr_ad_offmins; // 35835
	int _35836[2];
	int vr_ad_offmaxs; // 35838
	int _35839[4];
	float vr_ad_resetinv; // 35843
	int _35844[2];
	float AD_KEY_BITS_[7]; // 35846
	float AD_KEY_WIDS_[7]; // 35853
	int _35860[7];
	int AD_UPGRADES_[3][7]; // 35867
	int _35888[2];
	float ad_vrmodels_made; // 35890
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
	int _35978[1];
	float vr_adb_pass; // 35979
	float vr_adb_fail; // 35980
	int _35981[7];
	float vr_ad_deathprecached; // 35988
	int _35989[2];
	game::Ent vr_ad_kd_ent; // 35991
	float vr_ad_kd_frame; // 35992
	float vr_ad_kd_next; // 35993
	game::Fn vr_ad_kd_think; // 35994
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
	float VR_HOSECUT_ALONG_; // 36047
	int _36048[3];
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
	int _36087[3];
	int vr_tfm_spot; // 36090
	int _36091[7];
	float vr_tankflame_made; // 36098
	int _36099[10];
	float vr_ag_stream_ends; // 36109
	float vr_ag_stream_ends_gone; // 36110
	float vr_fueltank_worn_alerts; // 36111
	int _36112[1];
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
	int _36148[1];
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
	int _36163[1];
	game::Fn VR_ADFred_Think; // 36164
	int _36165[2];
	game::Ent vr_tankfield_testmon; // 36167
	int _36168[7];
	float vr_admelee_dropped; // 36175
	int _36176[3];
	float vr_flail_hits; // 36179
	float vr_flail_rattles; // 36180
	int VR_FLAIL_RATTLE_; // 36181
	int _36182[1];
	float vr_flail_last; // 36183
	float vr_flail_last_speed; // 36184
	float vr_flailhead_made; // 36185
	float vr_flailhead_next; // 36186
	float vr_flailhead_handed; // 36187
	float vr_flailhead_taken; // 36188
	float vr_flailhead_spared; // 36189
	int _36190[1];
	int VR_FLAILHEAD_MODEL_; // 36191
	int _36192[5];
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
	float vr_lm_wait; // 36220
	float vr_lm_frames; // 36221
	float vr_lm_wid; // 36222
	float vr_lm_flags; // 36223
	float vr_lm_up; // 36224
	int _36225[7];
	float vr_lm_got_wid; // 36232
	game::Str vr_lm_got_model; // 36233
	int _36234[3];
	float vr_gp_seen[32]; // 36237
	float vr_gp_order[32]; // 36269
	float vr_gp_n; // 36301
	int _36302[12];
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
	int _36359[1];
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
	int _36390[1];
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
	int _36488[1];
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
	float VR_PROPIMP_FT_GIVEUP_; // 36502
	int _36503[3];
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
	int _36574[1];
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
	int _36591[8];
	int vr_rs_aim; // 36599
	int _36600[3];
	int vr_rs_times; // 36603
	int _36604[5];
	float VR_AM_CLASSES_ALL_; // 36609
	float vr_am_kind; // 36610
	game::Str vr_am_name; // 36611
	game::Str vr_am_spawnname; // 36612
	game::Str vr_am_classname; // 36613
	game::Str vr_am_model; // 36614
	game::Fn vr_am_spawn; // 36615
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
	game::Fn vr_am_spell; // 36689
	float vr_am_filled; // 36690
	int _36691[32];
	int vr_ag_aim; // 36723
	int _36724[7];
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
	int _36779[3];
	float VR_AG_CODE_SHADOWAXE_; // 36782
	float VR_AG_CODE_WIDOWMAKER_; // 36783
	float VR_AG_CODE_PLASMAGUN_; // 36784
	float VR_AG_CODE_HKSWORD_; // 36785
	float vr_ag_dec_wid; // 36786
	float vr_ag_dec_flags; // 36787
	float vr_ag_dec_up; // 36788
	int _36789[7];
	float vr_agp_lod_dt; // 36796
	int _36797[35];
	float vr_ag_aim_mult; // 36832
	float vr_ag_last_aimdev; // 36833
	float vr_ag_last_kick; // 36834
	int _36835[3];
	int vr_ag_xofs; // 36838
	int _36839[8];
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
	int _36883[1];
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
	int _36906[1];
	game::Ent vr_ag_arc_hit; // 36907
	int _36908[55];
	float VR_AG_TAKE_UP_; // 36963
	int _36964[14];
	float vr_am_gun_rolls; // 36978
	float vr_am_gun_casts; // 36979
	int _36980[7];
	float vr_ag_arm_rolled; // 36987
	float vr_ag_arm_roll; // 36988
	float vr_ag_flare_draws; // 36989
	int _36990[7];
	float vr_ogre_ff_held; // 36997
	float vr_ogre_ff_shots; // 36998
	int _36999[5];
	glm::vec3 VR_AGP_SHOULDER_R_; // 37004
	glm::vec3 VR_AGP_SHOULDER_L_; // 37007
	glm::vec3 VR_AGP_GUARD_R_; // 37010
	glm::vec3 VR_AGP_GUARD_L_; // 37013
	glm::vec3 VR_AGP_READY_; // 37016
	glm::vec3 VR_AGP_READY_FW_; // 37019
	glm::vec3 VR_AGP_FREE_L_; // 37022
	glm::vec3 VR_AGP_SAW_READY_; // 37025
	glm::vec3 VR_AGP_SAW_FW_; // 37028
	glm::vec3 VR_AGP_CARRY_R_; // 37031
	glm::vec3 VR_AGP_CARRY_R_FW_; // 37034
	glm::vec3 VR_AGP_PORT_; // 37037
	glm::vec3 VR_AGP_PORT_FW_; // 37040
	int _37043[11];
	int vr_ag_aimdir; // 37054
	int _37055[8];
	int vr_agp_muz; // 37063
	int _37064[2];
	int vr_agp_butt; // 37066
	int _37067[2];
	int vr_agp_sec; // 37069
	int _37070[7];
	int vr_agp_lod_org; // 37077
	int _37078[3];
	int vr_agp_twist_x; // 37081
	int _37082[2];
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
	float VR_AGP_SHOVE_WIND_; // 37164
	float VR_AGP_SHOVE_BACK_; // 37165
	int _37166[5];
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
	int _37212[4];
	glm::vec3 VR_AGP_POLE_READY_; // 37216
	int _37219[1];
	glm::vec3 vr_agp_sawat; // 37220
	glm::vec3 vr_agp_sawfw; // 37223
	int _37226[6];
	glm::vec3 VR_AGP_READY_L_FW_; // 37232
	glm::vec3 vr_agp_fwl; // 37235
	glm::vec3 vr_agp_upl; // 37238
	int _37241[6];
	glm::vec3 vr_agp_sfw; // 37247
	glm::vec3 vr_agp_sup; // 37250
	int _37253[1];
	glm::vec3 VR_AGP_SAW_RDY_FW_; // 37254
	float VR_AGP_SAW_REACH_R_; // 37257
	int _37258[5];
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
	glm::vec3 VR_AGP_WAIST_; // 37300
	int _37303[2];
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
	int _37332[13];
	int vr_agk_home; // 37345
	int _37346[7];
	float vr_agk_live_cheats; // 37353
	game::Ent vr_agk_ltgt; // 37354
	int _37355[9];
	float vr_agp_thrust_out; // 37364
	int _37365[10];
	float VR_AG_DAZZLE_FACE_COS_; // 37375
	glm::vec3 VR_AG_SHIELD_POLE_; // 37376
	int _37379[25];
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
	int _37424[4];
	int vr_ag_fall_last; // 37428
	int _37429[5];
	int vr_ag_fall_v; // 37434
	int _37435[4];
	int vr_ag_fall_ring[4]; // 37439
	int _37443[8];
	int vr_ag_fall_ring_t[4]; // 37451
	int _37455[1];
	int vr_ag_fall_into; // 37456
	int _37457[2];
	int vr_ag_fall_into_was; // 37459
	int _37460[7];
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
	int _37495[1];
	game::Ent vr_ag_last_try_by; // 37496
	float vr_ag_seg_s; // 37497
	float vr_ag_seg_t; // 37498
	int _37499[1];
	glm::vec3 vr_ag_df_fw; // 37500
	glm::vec3 vr_ag_df_up; // 37503
	float vr_ag_wr; // 37506
	int _37507[1];
	int vr_ag_wl_a; // 37508
	int _37509[2];
	int vr_ag_wl_b; // 37511
	int _37512[3];
	int vr_ag_wl_o; // 37515
	int _37516[2];
	int vr_ag_wl_fw; // 37518
	int _37519[2];
	int vr_ag_wl_up; // 37521
	int _37522[2];
	int vr_ag_wl_xb; // 37524
	int _37525[2];
	int vr_ag_wl_xf; // 37527
	int _37528[11];
	glm::vec3 vr_ag_hold_at; // 37539
	int _37542[4];
	float VR_AGS_MAX_CHANCE_; // 37546
	int _37547[2];
	int vr_ags_dir; // 37549
	int _37550[7];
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
	int _37630[9];
	glm::vec3 VR_AGPAR_CHEST_; // 37639
	int _37642[1];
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
	int _37685[1];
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
	float vr_agg_reach; // 37717
	float vr_agg_reach_at; // 37718
	int _37719[4];
	float vr_aglod_skips; // 37723
	float vr_ag_rf_fired; // 37724
	float vr_ag_rf_blocked; // 37725
	float vr_ag_rf_asked; // 37726
	float vr_ag_rf_ang; // 37727
	float vr_ag_rf_ang_at; // 37728
	float vr_ag_rf_shot_ang; // 37729
	int vr_ag_rf_corr; // 37730
	int _37731[7];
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
	int _37824[1];
	glm::vec3 vr_drp_ka0; // 37825
	glm::vec3 vr_drp_kb0; // 37828
	glm::vec3 vr_drp_ka1; // 37831
	glm::vec3 vr_drp_kb1; // 37834
	float vr_drp_pvp_n; // 37837
	int _37838[4];
	int vr_drp_dbg_a0; // 37842
	int _37843[2];
	int vr_drp_dbg_b0; // 37845
	int _37846[3];
	float vr_drp_line_n; // 37849
	float vr_drp_line_worst; // 37850
	int _37851[12];
	int vr_pd_jdir; // 37863
	int _37864[5];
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
	int VR_PDT_POSE_; // 37927
	int _37928[4];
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
	int _37957[1];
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
	float VR_DMT_GIVEUP_; // 37984
	int _37985[1];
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
	int vr_dmt_gibs[8]; // 38010
	int vr_dmt_wpns[5]; // 38018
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
	float VR_BT_FRAMES_; // 38083
	int _38084[11];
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
	float VR_BN_WALK_; // 38129
	int _38130[8];
	float vr_meleearc_swing_sent; // 38138
	float vr_meleearc_swing_fast; // 38139
	int _38140[4];
	int vr_agr_seed; // 38144
	int _38145[5];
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
	int _38186[16];
	float VR_AGR_AXE_NEAR_; // 38202
	int _38203[2];
	int VR_WP_RIP_SOUND_; // 38205
	int _38206[5];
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
	int _38234[1];
	float vr_wp_hit_counted; // 38235
	float vr_wp_deathloots; // 38236
	float vr_hum_made; // 38237
	int _38238[18];
	int VR_WAVE_KINDS_[15][4]; // 38256
	int _38316[1];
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
	glm::vec3 AR_RING_DIRS_[8]; // 39077
	int _39101[1];
	glm::vec3 AR_ASIDE_DIRS_[5]; // 39102
	int _39117[1];
	float ar_place_big; // 39118
	float ar_place_drop; // 39119
	float ar_place_ok; // 39120
	float ar_overlaps; // 39121
	float ar_spawn_scans; // 39122
	int _39123[30];
	float ar_mend_next; // 39153
	int _39154[9];
	int AR_BEEP_TICK_; // 39163
	int AR_BEEP_GO_; // 39164
	int _39165[6];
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
	float ar_bn_on; // 39354
	float ar_bn_wave; // 39355
	float ar_bn_show; // 39356
	float ar_bn_total; // 39357
	float ar_bn_value; // 39358
	float ar_bn_secs; // 39359
	float ar_bn_score; // 39360
	int _39361[5];
	int vr_tw_lo_x; // 39366
	int _39367[2];
	int vr_tw_hi_x; // 39369
	int _39370[8];
	game::Str vr_am_ui_model1; // 39378
	glm::vec3 vr_am_ui_org1; // 39379
	glm::vec3 vr_am_ui_ang1; // 39382
	game::Str vr_am_ui_model2; // 39385
	glm::vec3 vr_am_ui_org2; // 39386
	glm::vec3 vr_am_ui_ang2; // 39389
	int _39392[1];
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
	int vr_agt_row[4]; // 39436
	float vr_agt_row_made; // 39440
	int _39441[1];
	float vr_agt_count; // 39442
	float vr_agt_keep_disarm; // 39443
	float vr_agt_keep_parry; // 39444
	int _39445[1];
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
	float vr_slt_frames; // 39545
	float vr_slt_asked; // 39546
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
	int _39870[1];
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
	int _40206[1];
	float VR_CLASH_TEST_DT_; // 40207
	glm::vec3 vr_clash_test_at; // 40208
	int _40211[3];
	float VR_CLASH_E2E_SLOW_; // 40214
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
	int vr_atl_ents[8]; // 40249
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
	int e3_ents[2]; // 40282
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
	int vr_agbt_row[8]; // 40479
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
	int _40516[1];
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
	int _40572[1];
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
	float VR_AGIT_IMPACT_; // 40596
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
	int _40759[1];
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
	float vr_agdd_knock_at; // 40782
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
	int vr_ogft_ogre[3]; // 40822
	int vr_ogft_friend[3]; // 40825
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
	int _40890[1];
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
	int _40932[1];
	float vr_agrf_hist[780]; // 40933
	float vr_agrf_face; // 41713
	int _41714[2];
	int VR_AGRF_C_; // 41716
	int _41717[14];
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
	int _41851[1];
	float vr_dhv_w; // 41852
	float vr_dhv_t0; // 41853
	float vr_dhv_still; // 41854
	glm::vec3 vr_dhv_last; // 41855
	float vr_dhv_was; // 41858
	float vr_dvt_t0; // 41859
	float vr_dvt_was; // 41860
	glm::vec3 vr_dvt_home; // 41861
	int _41864[1];
	float VR_AGL_PHASE_SECS_; // 41865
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
	int _45207[1];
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
	float vr_at_keep[35]; // 45325
	float vr_at_skill0; // 45360
	float vr_at_dir0; // 45361
	float vr_at_kills0; // 45362
	float vr_at_score0; // 45363
	float vr_at_a[40]; // 45364
	float vr_at_b[40]; // 45404
	int VR_AT_CVARS_[36][2]; // 45444
	int _45516[50];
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
	glm::vec3 AT43_KNIGHT_; // 46089
	glm::vec3 AT43_BARREL_; // 46092
	int _46095[9];
	float AT37_TOL_; // 46104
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
	int vr_at42_g[3]; // 46156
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
	int _46201[1];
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
	int _46264[1];
	float vr_rst_taunt; // 46265
	float vr_rst_waiting; // 46266
	float vr_rst_shout; // 46267
	float vr_rst_tend; // 46268
	int _46269[1];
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
	int _46478[1];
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
	int _46510[1];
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
	int _46591[1];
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
	int _46609[1];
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
	int _46625[1];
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
	int _46649[1];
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
	int _46839[1];
	float vr_flc_x[256]; // 46840
	float vr_flc_y[256]; // 47096
	float vr_flc_z[256]; // 47352
	int _47608[5];
	float vr_v16_on; // 47613
	float vr_v16_s; // 47614
	float vr_v16_case; // 47615
	float vr_v16_t0; // 47616
	game::Ent vr_v16_g; // 47617
	float vr_v16_frames; // 47618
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
	int _47689[8];
	float VR_RVR_LSLS_L_; // 47697
	int _47698[1];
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
	game::Str cu_string_null; // 47725
	game::Ent cu_activator; // 47726
	game::Ent cu_damage_attacker; // 47727
	float cu_framecount; // 47728
	float cu_reset_flag; // 47729
	float cu_startingserverflags; // 47730
	float cu_initCleanup; // 47731
	float cu_clients; // 47732
	float cu_clientsAlive; // 47733
	float cu_skill; // 47734
	game::Str cu_skill_str; // 47735
	float cu_coop_time; // 47736
	float cu_monster_health; // 47737
	float cu_ammo_total; // 47738
	float cu_num_zombies; // 47739
	float cu_num_rockets; // 47740
	float cu_trace_debug; // 47741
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
	float cu_isKex; // 47753
	game::Str cu_keyType; // 47754
	int cu_cdtrack; // 47755
	float cu_sandyMadeThis; // 47756
	int _47757[39];
	int cu_tint_color; // 47796
	int _47797[2];
	int cu_fog_color2; // 47799
	int _47800[5];
	int cu_dest2; // 47805
	int _47806[2];
	int cu_finaldest; // 47808
	int _47809[19];
	int cu_oldvelocity; // 47828
	int _47829[6];
	int cu_fadecolor; // 47835
	int _47836[5];
	int cu_rmovedir; // 47841
	int _47842[5];
	int cu_version_s; // 47847
	float cu_IT_WEAPONS; // 47848
	int _47849[3];
	glm::vec3 cu_VEC_UP; // 47852
	int _47855[4];
	float cu_mathlib_accuracy; // 47859
	int _47860[27];
	float cu_BAD_THETA; // 47887
	int _47888[76];
	game::Str cu_curTgt; // 47964
	int _47965[81];
	game::Ent cu_multi_ent; // 48046
	int _48047[398];
	game::Ent cu_skill_head; // 48445
	int _48446[128];
	int cu_light0; // 48574
	int cu_light1; // 48575
	int cu_light2; // 48576
	int cu_light3; // 48577
	int cu_light4; // 48578
	int cu_light5; // 48579
	int cu_light6; // 48580
	int cu_light7; // 48581
	int cu_light8; // 48582
	int cu_light9; // 48583
	int cu_light10; // 48584
	int cu_light11; // 48585
	int cu_light_off; // 48586
	int _48587[89];
	float cu_noTint; // 48676
	int _48677[475];
	game::Fn cu_knight_painb11; // 49152
	int _49153[1];
	game::Fn cu_knight_bow2; // 49154
	int _49155[909];
	float cu_hknight_type; // 50064
	int _50065[369];
	float dw_boom_count; // 50434
	int _50435[23];
	float dw_vrmodels_made; // 50458
	float dw_lance_pushes; // 50459
	float dw_lance_impacts; // 50460
	glm::vec3 dw_lance_last_from; // 50461
	float dw_lance_aim_test; // 50464
	glm::vec3 dw_lance_aim_src; // 50465
	glm::vec3 dw_lance_aim_dir; // 50468
	int _50471[62];
	int DW_D2_SHIELD_MDL_; // 50533
	int _50534[4];
	int dw_vel; // 50538
	int _50539[19];
	int DW_HELL_[28][11]; // 50558
	int DW_HELL_MDL_; // 50866
	float dw_hell_shots; // 50867
	float dw_hell_hits; // 50868
	int _50869[27];
	int dw_test_emorg; // 50896
	int _50897[6];
	game::Ent dw_wt_a; // 50903
	game::Ent dw_wt_b; // 50904
	float dw_wt_frames; // 50905
	float dw_wt_step; // 50906
	int _50907[7];
	int dw_gt_g[2]; // 50914
	int dw_gt_t[2]; // 50916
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
	int _51030[1];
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
	game::Ent vr_rn_test_p; // 51074
	game::Ent vr_rn_test_m1; // 51075
	game::Ent vr_rn_test_m2; // 51076
	int _51077[2390];
	int ArrayGet_insts; // 53467
	int ArrayGet_wids; // 53468
	int _53469[199];
	int ArraySet_hit_s_kind; // 53668
	int ArraySet_hit_s_hand; // 53669
	int ArraySet_hit_s_weapon; // 53670
	int ArraySet_hit_s_proj; // 53671
	int ArraySet_hit_s_pos; // 53672
	int ArraySet_hit_s_dir; // 53673
	int ArraySet_hit_s_nobleed; // 53674
	int ArraySet_hit_s_core; // 53675
	int _53676[1];
	int ArrayGet_hit_s_kind; // 53677
	int ArrayGet_hit_s_hand; // 53678
	int ArrayGet_hit_s_weapon; // 53679
	int ArrayGet_hit_s_proj; // 53680
	int ArrayGet_hit_s_pos; // 53681
	int ArrayGet_hit_s_dir; // 53682
	int ArrayGet_hit_s_nobleed; // 53683
	int ArrayGet_hit_s_core; // 53684
	int _53685[191];
	int ArrayGet_VR_RN; // 53876
	int _53877[200];
	int ArrayGet_vr_itemutil_flag; // 54077
	int _54078[1];
	int ArrayGet_vr_itemutil_category; // 54079
	int _54080[69];
	int ArrayGet_VR_WEAPONS; // 54149
	int _54150[256];
	int ArraySet_vr_mpt_f; // 54406
	int ArraySet_vr_mpt_fh; // 54407
	int ArraySet_vr_mpt_name; // 54408
	int ArraySet_vr_mpt_kind; // 54409
	int ArrayGet_vr_mpt_kind; // 54410
	int ArrayGet_vr_mpt_f; // 54411
	int ArrayGet_vr_mpt_name; // 54412
	int _54413[10];
	int ArrayGet_mh_hfar; // 54423
	int ArrayGet_mh_hgrip; // 54424
	int ArrayGet_mh_hwrist; // 54425
	int ArrayGet_mh_hdt; // 54426
	int _54427[15];
	int ArrayGet_vr_mpt_fh; // 54442
	int _54443[20];
	int ArraySet_vr_rib_p0; // 54463
	int ArraySet_vr_rib_p1; // 54464
	int ArraySet_vr_rib_i; // 54465
	int ArraySet_vr_rib_r; // 54466
	int _54467[10];
	int ArrayGet_mh_pp; // 54477
	int ArrayGet_mh_cp; // 54478
	int ArrayGet_vr_rib_p0; // 54479
	int ArrayGet_vr_rib_p1; // 54480
	int ArrayGet_vr_rib_r; // 54481
	int _54482[1];
	int ArraySet_vr_rib_wd; // 54483
	int ArrayGet_vr_rib_i; // 54484
	int ArraySet_vr_rib_wat; // 54485
	int ArraySet_vr_rib_wn; // 54486
	int ArrayGet_vr_rib_wd; // 54487
	int ArrayGet_vr_rib_wn; // 54488
	int ArrayGet_vr_rib_wat; // 54489
	int _54490[123];
	int ArrayGet_bat_t; // 54613
	int ArrayGet_bat_a; // 54614
	int ArrayGet_bat_b; // 54615
	int ArrayGet_bat_va; // 54616
	int ArrayGet_bat_vb; // 54617
	int _54618[581];
	int ArrayGet_vr_sgib_ringid; // 55199
	int ArrayGet_vr_sgib_ring; // 55200
	int ArraySet_vr_sgib_ringid; // 55201
	int ArraySet_vr_sgib_ring; // 55202
	int _55203[5];
	int ArrayGet_vr_sgib_st_n; // 55208
	int ArraySet_vr_sgib_st_n; // 55209
	int ArrayGet_vr_sgib_st_v; // 55210
	int ArraySet_vr_sgib_st_v; // 55211
	int ArrayGet_vr_sgib_st_h; // 55212
	int ArraySet_vr_sgib_st_h; // 55213
	int _55214[10];
	int ArrayGet_VR_SGIB_INFLICTORS; // 55224
	int ArrayGet_VR_SGIB_INFLICTOR_KINDS; // 55225
	int _55226[7];
	int ArrayGet_VR_SGIB_NAMES; // 55233
	int _55234[1];
	int ArrayGet_VR_SGIB_CDMG; // 55235
	int _55236[57];
	int ArraySet_vr_fire_spot; // 55293
	int ArraySet_vr_fire_spot_large; // 55294
	int _55295[10];
	int ArrayGet_vr_fire_spot; // 55305
	int ArrayGet_vr_fire_spot_large; // 55306
	int _55307[126];
	int ArrayGet_LightStyles; // 55433
	int ArrayGet_LightStylesHalf; // 55434
	int _55435[50];
	int ArrayGet_MG_poses; // 55485
	int _55486[140];
	int ArrayGet_VR_WAVE_KINDS; // 55626
	int _55627[59];
	int ArrayGet_MGH_SQUADS; // 55686
	int _55687[1];
	int ArrayGet_MGH_WAVES; // 55688
	int _55689[752];
	int ArrayGet_holsterhover; // 56441
	int _56442[207];
	int ArrayGet_VR_OBIT_WEAPONS; // 56649
	int _56650[6];
	int ArrayGet_VR_OBIT_MONSTERS; // 56656
	int _56657[14];
	int ArrayGet_VR_OBIT_TRAPS; // 56671
	int _56672[461];
	int ArrayGet_VR_MONSTER_KINDS; // 57133
	int _57134[30];
	int ArraySet_vr_rpk_rcls; // 57164
	int ArraySet_vr_rpk_rsf; // 57165
	int ArraySet_vr_rpk_rcat; // 57166
	int ArraySet_vr_rpk_rtier; // 57167
	int ArraySet_vr_rpk_rwid; // 57168
	int ArraySet_vr_rpk_raid; // 57169
	int ArraySet_vr_rpk_rad; // 57170
	int _57171[1];
	int ArrayGet_VR_RPK_ITEMS; // 57172
	int ArrayGet_vr_rpk_rcls; // 57173
	int ArrayGet_vr_rpk_rsf; // 57174
	int ArrayGet_vr_rpk_rcat; // 57175
	int ArrayGet_vr_rpk_rtier; // 57176
	int ArrayGet_vr_rpk_rwid; // 57177
	int ArrayGet_vr_rpk_raid; // 57178
	int ArrayGet_vr_rpk_rad; // 57179
	int _57180[11];
	int ArrayGet_vr_rpk_bad; // 57191
	int ArraySet_vr_rpk_cand; // 57192
	int ArrayGet_vr_rpk_cand; // 57193
	int ArraySet_vr_rpk_bad; // 57194
	int _57195[9];
	int ArrayGet_vr_run_er_bad; // 57204
	int ArraySet_vr_run_er_bad; // 57205
	int _57206[42];
	int ArrayGet_holsterprevhover; // 57248
	int _57249[535];
	int ArrayGet_lengths; // 57784
	int _57785[9];
	int ArraySet_vr_poptest_bn; // 57794
	int ArraySet_vr_poptest_bpop; // 57795
	int ArraySet_vr_poptest_bsum; // 57796
	int ArrayGet_vr_poptest_bn; // 57797
	int ArrayGet_vr_poptest_bpop; // 57798
	int ArrayGet_vr_poptest_bsum; // 57799
	int _57800[4];
	int ArrayGet_VR_DECAP_TEST_SPEED; // 57804
	int ArrayGet_VR_DECAP_TEST_STRENGTH; // 57805
	int _57806[51];
	int ArrayGet_vr_limb_wn; // 57857
	int ArrayGet_vr_limb_corpse_dmg; // 57858
	int _57859[4];
	int ArrayGet_vr_limb_bdmg; // 57863
	int _57864[11];
	int ArrayGet_vr_ar_hp; // 57875
	int _57876[107];
	int ArraySet_vr_ar_cut_at; // 57983
	int ArraySet_vr_ar_cut_ang; // 57984
	int ArrayGet_vr_ar_cut_at; // 57985
	int ArrayGet_vr_ar_cut_ang; // 57986
	int _57987[4];
	int ArraySet_vr_ar_pel; // 57991
	int ArrayGet_vr_ar_pel; // 57992
	int _57993[2];
	int ArraySet_vr_ar_share; // 57995
	int ArrayGet_vr_ar_share; // 57996
	int _57997[801];
	int ArraySet_vr_gst_g; // 58798
	int ArrayGet_vr_gst_speed; // 58799
	int ArraySet_vr_gst_speed; // 58800
	int ArrayGet_vr_gst_g; // 58801
	int ArrayGet_vr_gst_stuck; // 58802
	int ArraySet_vr_gst_stuck; // 58803
	int ArrayGet_vr_gst_burst; // 58804
	int ArraySet_vr_gst_burst; // 58805
	int _58806[121];
	int ArraySet_vr_bat_size0; // 58927
	int ArrayGet_vr_bat_size0; // 58928
	int _58929[15];
	int ArrayGet_vr_bat_spread; // 58944
	int ArraySet_vr_bat_spread; // 58945
	int _58946[57];
	int ArrayGet_vr_ttk_res; // 59003
	int _59004[4];
	int ArraySet_vr_ttk_res; // 59008
	int _59009[371];
	int ArrayGet_vr_ets_g; // 59380
	int _59381[1];
	int ArraySet_vr_ets_g; // 59382
	int _59383[796];
	int ArraySet_vr_atg_pks; // 60179
	int _60180[1];
	int ArrayGet_vr_atg_pks; // 60181
	int _60182[129];
	int ArraySet_vr_tp_hit; // 60311
	int ArraySet_vr_tp_angsum; // 60312
	int ArraySet_vr_tp_tumble; // 60313
	int ArraySet_vr_tp_anyb; // 60314
	int ArraySet_vr_tp_spunsw; // 60315
	int ArraySet_vr_tp_tumblesw; // 60316
	int _60317[13];
	int ArrayGet_vr_tp_hit; // 60330
	int ArrayGet_vr_tp_anyb; // 60331
	int ArrayGet_vr_tp_spunsw; // 60332
	int ArrayGet_vr_tp_angsum; // 60333
	int ArrayGet_vr_tp_tumble; // 60334
	int ArrayGet_vr_tp_tumblesw; // 60335
	int ArraySet_vr_tp_axeang; // 60336
	int _60337[11];
	int ArrayGet_vr_tp_axeang; // 60348
	int _60349[9];
	int ArrayGet_vr_rt_ang; // 60358
	int ArrayGet_vr_rt_max; // 60359
	int ArrayGet_vr_rt_stuck; // 60360
	int _60361[8];
	int ArraySet_vr_rt_ang; // 60369
	int ArraySet_vr_rt_max; // 60370
	int ArraySet_vr_rt_stuck; // 60371
	int _60372[217];
	int ArraySet_vr_ffx_gunStep; // 60589
	int ArrayGet_vr_ffx_gunStep; // 60590
	int _60591[394];
	int ArrayGet_names; // 60985
	int _60986[306];
	int ArraySet_spots; // 61292
	int ArrayGet_spots; // 61293
	int ArraySet_targets; // 61294
	int ArrayGet_targets; // 61295
	int ArrayGet_spots_61296; // 61296
	int ArrayGet_targets_61297; // 61297
	int _61298[889];
	int ArrayGet_victimWeapons; // 62187
	int _62188[799];
	int ArrayGet_VR_INFECT_ROWS; // 62987
	int _62988[824];
	int ArraySet_vr_kdt_name; // 63812
	int ArraySet_vr_kdt_on_h; // 63813
	int ArraySet_vr_kdt_chance_h; // 63814
	int ArraySet_vr_kdt_min_h; // 63815
	int ArraySet_vr_kdt_push_h; // 63816
	int ArraySet_vr_kdt_edge; // 63817
	int ArraySet_vr_kdt_throw; // 63818
	int _63819[6];
	int ArrayGet_vr_kdt_min_h; // 63825
	int ArrayGet_vr_kdt_edge; // 63826
	int ArrayGet_vr_kdt_throw; // 63827
	int _63828[5];
	int ArrayGet_vr_kdt_on_h; // 63833
	int ArrayGet_vr_kdt_chance_h; // 63834
	int _63835[1];
	int ArrayGet_vr_kdt_name; // 63836
	int ArrayGet_vr_kdt_push_h; // 63837
	int _63838[62];
	int ArrayGet_vr_kdt_took; // 63900
	int ArraySet_vr_kdt_took; // 63901
	int _63902[45];
	int ArrayGet_vr_rimp_next; // 63947
	int _63948[32];
	int ArrayGet_vr_rimp_test_parts; // 63980
	int ArraySet_vr_rimp_test_parts; // 63981
	int _63982[288];
	int ArraySet_vr_ddt_uid; // 64270
	int ArrayGet_vr_ddt_uid; // 64271
	int _64272[2734];
	int ArraySet_ad_randomseed; // 67006
	int ArrayGet_ad_randomseed; // 67007
	int _67008[57];
	int ArrayGet_ad_randomprev; // 67065
	int _67066[7];
	int ArraySet_ad_randomprev; // 67073
	int _67074[373];
	int ArrayGet_ad_shad_str; // 67447
	int _67448[317];
	int ArraySet_ad_bitflags; // 67765
	int ArraySet_ad_mapvar; // 67766
	int ArrayGet_ad_mapvar; // 67767
	int ArrayGet_ad_bitflags; // 67768
	int _67769[155];
	int ArraySet_ad_nailqty; // 67924
	int ArraySet_ad_shellqty; // 67925
	int ArraySet_ad_cellqty; // 67926
	int ArraySet_ad_rockqty; // 67927
	int _67928[64];
	int ArraySet_ad_asmonent; // 67992
	int ArraySet_ad_asmonqty; // 67993
	int ArraySet_ad_asmonhp; // 67994
	int ArrayGet_ad_asmonent; // 67995
	int ArrayGet_ad_asmonhp; // 67996
	int ArrayGet_ad_asmonqty; // 67997
	int ArraySet_ad_asmonqty_67998; // 67998
	int ArraySet_ad_asmonent_67999; // 67999
	int ArraySet_ad_asmonqty_68000; // 68000
	int ArraySet_ad_asmonhp_68001; // 68001
	int _68002[3];
	int ArrayGet_ad_asmonent_68005; // 68005
	int ArraySet_ad_asmonhp_68006; // 68006
	int ArrayGet_ad_asmonqty_68007; // 68007
	int ArrayGet_ad_asmonhp_68008; // 68008
	int ArrayGet_ad_asmonqty_68009; // 68009
	int _68010[235];
	int ArraySet_ad_light_style_str; // 68245
	int ArrayGet_ad_light_style_str; // 68246
	int _68247[395];
	int ArrayGet_ad_pend_short; // 68642
	int ArraySet_ad_pend_short; // 68643
	int ArrayGet_ad_pend_Y; // 68644
	int ArraySet_ad_pend_X; // 68645
	int ArrayGet_ad_pend_X; // 68646
	int _68647[1715];
	int ArrayGet_AD_KEY_WIDS; // 70362
	int ArrayGet_AD_KEY_BITS; // 70363
	int _70364[1];
	int ArrayGet_order; // 70365
	int _70366[8];
	int ArrayGet_AD_UPGRADES; // 70374
	int _70375[1];
	int ArrayGet_wids_70376; // 70376
	int _70377[1];
	int ArrayGet_wids_70378; // 70378
	int _70379[390];
	int ArrayGet_wids_70769; // 70769
	int _70770[113];
	int ArrayGet_vr_gp_seen; // 70883
	int ArraySet_vr_gp_seen; // 70884
	int ArraySet_vr_gp_order; // 70885
	int _70886[3];
	int ArrayGet_vr_gp_order; // 70889
	int _70890[115];
	int ArraySet_holstered; // 71005
	int ArrayGet_holstered; // 71006
	int ArrayGet_holstered_71007; // 71007
	int _71008[467];
	int ArrayGet_vr_am_rund; // 71475
	int _71476[21];
	int ArrayGet_vr_ag_xshots; // 71497
	int ArraySet_vr_ag_xshots; // 71498
	int _71499[359];
	int ArrayGet_vr_ag_fall_ring_t; // 71858
	int ArrayGet_vr_ag_fall_ring; // 71859
	int _71860[241];
	int ArraySet_vr_dmt_gibs; // 72101
	int ArraySet_vr_dmt_wpns; // 72102
	int ArrayGet_vr_dmt_gibs; // 72103
	int ArrayGet_vr_dmt_wpns; // 72104
	int _72105[25];
	int ArraySet_vr_bt_rate; // 72130
	int ArraySet_vr_bt_fs; // 72131
	int _72132[13];
	int ArraySet_vr_bt_land; // 72145
	int _72146[16];
	int ArraySet_vr_bn_got; // 72162
	int _72163[80];
	int ArraySet_ar_gw; // 72243
	int ArrayGet_ar_gw; // 72244
	int ArraySet_ar_plan_kind; // 72245
	int ArraySet_ar_plan_gun; // 72246
	int ArraySet_ar_plan_boss; // 72247
	int ArraySet_ar_plan_tier; // 72248
	int ArraySet_ar_plan_armour; // 72249
	int ArraySet_ar_plan_amask; // 72250
	int ArraySet_ar_plan_gun2; // 72251
	int ArraySet_ar_plan_infect; // 72252
	int ArraySet_ar_plan_at; // 72253
	int ArrayGet_ar_plan_kind; // 72254
	int ArrayGet_ar_plan_boss; // 72255
	int ArraySet_ar_plan_dealt; // 72256
	int ArrayGet_ar_plan_dealt; // 72257
	int _72258[10];
	int ArraySet_ar_pe_delays; // 72268
	int ArraySet_ar_pe_used; // 72269
	int ArrayGet_ar_pe_used; // 72270
	int ArrayGet_ar_pe_delays; // 72271
	int _72272[2];
	int ArrayGet_AR_RING_DIRS; // 72274
	int ArrayGet_AR_ASIDE_DIRS; // 72275
	int _72276[31];
	int ArrayGet_ar_plan_gun; // 72307
	int ArrayGet_ar_plan_tier; // 72308
	int ArrayGet_ar_plan_armour; // 72309
	int ArrayGet_ar_plan_amask; // 72310
	int _72311[1];
	int ArrayGet_ar_plan_gun2; // 72312
	int ArrayGet_ar_plan_infect; // 72313
	int ArrayGet_ar_plan_at; // 72314
	int _72315[42];
	int ArrayGet_VR_ARK_PERKS; // 72357
	int _72358[1];
	int ArraySet_ark_offer_bit; // 72359
	int _72360[8];
	int ArrayGet_ark_offer_bit; // 72368
	int _72369[18];
	int ArrayGet_ar_sc_at; // 72387
	int ArraySet_ar_sc_at; // 72388
	int _72389[40];
	int ArrayGet_vr_agt_kills_by; // 72429
	int ArraySet_vr_agt_kills_by; // 72430
	int _72431[3];
	int ArraySet_vr_agt_row; // 72434
	int ArrayGet_vr_agt_row; // 72435
	int _72436[49];
	int ArrayGet_w1; // 72485
	int ArrayGet_w2; // 72486
	int _72487[142];
	int ArraySet_vr_rwg_sum_rag; // 72629
	int ArraySet_vr_rwg_sum_wall; // 72630
	int ArraySet_vr_rwg_sum_prop; // 72631
	int ArraySet_vr_rwg_sum_most; // 72632
	int ArraySet_vr_rwg_sum_kd; // 72633
	int ArraySet_vr_rwg_sum_h; // 72634
	int ArraySet_vr_rwg_sum_n; // 72635
	int _72636[1];
	int ArrayGet_vr_rwg_sum_h; // 72637
	int ArrayGet_vr_rwg_sum_n; // 72638
	int _72639[1];
	int ArrayGet_vr_rwg_sum_rag; // 72640
	int ArrayGet_vr_rwg_sum_wall; // 72641
	int ArrayGet_vr_rwg_sum_prop; // 72642
	int ArrayGet_vr_rwg_sum_most; // 72643
	int ArrayGet_vr_rwg_sum_kd; // 72644
	int _72645[556];
	int ArraySet_vr_atl_ents; // 73201
	int ArrayGet_vr_atl_ents; // 73202
	int _73203[16];
	int ArrayGet_e3_ents; // 73219
	int ArrayGet_e3_done; // 73220
	int ArrayGet_e3_rose; // 73221
	int ArraySet_e3_rose; // 73222
	int ArraySet_e3_done; // 73223
	int ArraySet_e3_took; // 73224
	int ArrayGet_e3_n; // 73225
	int ArrayGet_e3_sum; // 73226
	int ArraySet_e3_sum; // 73227
	int ArrayGet_e3_risesum; // 73228
	int ArraySet_e3_risesum; // 73229
	int _73230[7];
	int ArrayGet_e3_took; // 73237
	int _73238[1];
	int ArraySet_e3_n; // 73239
	int _73240[79];
	int ArraySet_vr_agpp_keep; // 73319
	int _73320[2];
	int ArrayGet_vr_agpp_keep; // 73322
	int _73323[72];
	int ArrayGet_vr_agbt_row; // 73395
	int ArraySet_vr_agbt_row; // 73396
	int _73397[25];
	int ArrayGet_vr_aggt_strike_ok; // 73422
	int ArraySet_vr_aggt_strike_ok; // 73423
	int ArrayGet_vr_aggt_strike_n; // 73424
	int ArraySet_vr_aggt_strike_n; // 73425
	int ArrayGet_vr_aggt_all_ok; // 73426
	int ArraySet_vr_aggt_all_ok; // 73427
	int ArrayGet_vr_aggt_all_n; // 73428
	int ArraySet_vr_aggt_all_n; // 73429
	int _73430[106];
	int ArrayGet_lst_vn; // 73536
	int ArrayGet_lst_vsum; // 73537
	int ArrayGet_lst_n; // 73538
	int ArrayGet_lst_gsum; // 73539
	int _73540[1];
	int ArrayGet_lst_vlo; // 73541
	int ArrayGet_lst_vhi; // 73542
	int _73543[17];
	int ArraySet_lst_n; // 73560
	int ArraySet_lst_gsum; // 73561
	int ArraySet_lst_vlo; // 73562
	int ArraySet_lst_vhi; // 73563
	int ArraySet_lst_vsum; // 73564
	int ArraySet_lst_vn; // 73565
	int _73566[7];
	int ArraySet_rth_times; // 73573
	int ArrayGet_rth_times; // 73574
	int _73575[27];
	int ArraySet_rk_downs; // 73602
	int ArraySet_rk_bodydowns; // 73603
	int ArraySet_rk_staggers; // 73604
	int _73605[21];
	int ArrayGet_rk_downs; // 73626
	int ArrayGet_rk_bodydowns; // 73627
	int ArrayGet_rk_staggers; // 73628
	int _73629[8];
	int ArrayGet_aglod_cost; // 73637
	int ArraySet_aglod_cost; // 73638
	int ArrayGet_aglod_count; // 73639
	int ArraySet_aglod_count; // 73640
	int _73641[63];
	int ArrayGet_vr_ogft_ogre; // 73704
	int ArrayGet_vr_ogft_friend; // 73705
	int ArraySet_vr_ogft_ogre; // 73706
	int ArraySet_vr_ogft_friend; // 73707
	int _73708[3];
	int ArraySet_vr_ogft_home; // 73711
	int ArraySet_vr_ogft_winding; // 73712
	int ArraySet_vr_ogft_cross; // 73713
	int ArrayGet_vr_ogft_winding; // 73714
	int ArrayGet_vr_ogft_cross; // 73715
	int ArrayGet_vr_ogft_was; // 73716
	int ArraySet_vr_ogft_was; // 73717
	int ArrayGet_vr_ogft_home; // 73718
	int _73719[61];
	int ArraySet_vr_agrf_hist; // 73780
	int ArrayGet_vr_agrf_hist; // 73781
	int _73782[78];
	int ArraySet_vr_agaim_raw; // 73860
	int ArraySet_vr_agaim_lat; // 73861
	int ArraySet_vr_agaim_cnt; // 73862
	int ArrayGet_vr_agaim_raw; // 73863
	int ArrayGet_vr_agaim_lat; // 73864
	int ArrayGet_vr_agaim_cnt; // 73865
	int _73866[86];
	int ArraySet_vr_agx_pool; // 73952
	int _73953[6];
	int ArraySet_vr_agx_xs0; // 73959
	int ArrayGet_vr_agx_xs0; // 73960
	int _73961[3];
	int ArrayGet_vr_agx_pool; // 73964
	int _73965[32];
	int ArraySet_vr_agait_val; // 73997
	int _73998[20];
	int ArrayGet_vr_agtt_ref; // 74018
	int ArrayGet_vr_agtt_refu; // 74019
	int _74020[4];
	int ArraySet_vr_agtt_ref; // 74024
	int ArraySet_vr_agtt_refu; // 74025
	int _74026[29];
	int ArraySet_vr_agam_e; // 74055
	int ArrayGet_vr_agam_e; // 74056
	int _74057[18];
	int ArraySet_vr_agrt_keep; // 74075
	int ArrayGet_vr_agrt_keep; // 74076
	int _74077[34];
	int ArrayGet_vr_agrt_res; // 74111
	int ArraySet_vr_agrt_res; // 74112
	int _74113[81];
	int ArrayGet_VR_AT_CVARS; // 74194
	int ArraySet_vr_at_keep; // 74195
	int ArrayGet_vr_at_keep; // 74196
	int _74197[438];
	int ArraySet_vr_at12_first; // 74635
	int ArraySet_vr_at12_ntr; // 74636
	int ArraySet_vr_at12_npool; // 74637
	int ArraySet_vr_at12_cnt; // 74638
	int ArrayGet_vr_at12_cnt; // 74639
	int _74640[1];
	int ArrayGet_vr_at12_first; // 74641
	int ArrayGet_vr_at12_npool; // 74642
	int ArrayGet_vr_at12_ntr; // 74643
	int _74644[42];
	int ArraySet_vr_at15_pick; // 74686
	int ArrayGet_vr_at15_pick; // 74687
	int _74688[89];
	int ArraySet_at32_plan; // 74777
	int ArraySet_at32_seen; // 74778
	int _74779[4];
	int ArrayGet_at32_plan; // 74783
	int ArrayGet_at32_seen; // 74784
	int _74785[45];
	int ArraySet_at36_sum_level; // 74830
	int ArraySet_at36_sum_arrive; // 74831
	int ArraySet_at36_sum_stall; // 74832
	int ArraySet_at36_capped; // 74833
	int ArraySet_at36_nolevel; // 74834
	int _74835[4];
	int ArrayGet_at36_sum_level; // 74839
	int ArrayGet_at36_sum_arrive; // 74840
	int ArrayGet_at36_sum_stall; // 74841
	int ArrayGet_at36_capped; // 74842
	int ArrayGet_at36_nolevel; // 74843
	int _74844[13];
	int ArraySet_at41_sum_level; // 74857
	int ArraySet_at41_sum_arrive; // 74858
	int ArraySet_at41_sum_stall; // 74859
	int ArraySet_at41_capped; // 74860
	int ArrayGet_at41_sum_level; // 74861
	int ArrayGet_at41_sum_arrive; // 74862
	int ArrayGet_at41_sum_stall; // 74863
	int ArrayGet_at41_capped; // 74864
	int _74865[121];
	int ArraySet_vr_at42_wid; // 74986
	int _74987[1];
	int ArraySet_vr_at42_g; // 74988
	int _74989[6];
	int ArrayGet_vr_at42_g; // 74995
	int ArrayGet_vr_at42_wid; // 74996
	int _74997[1];
	int ArraySet_vr_at42_at; // 74998
	int ArrayGet_vr_at42_at; // 74999
	int _75000[22];
	int ArraySet_ark_t_keep; // 75022
	int ArrayGet_ark_t_keep; // 75023
	int _75024[161];
	int ArraySet_vr_agpc_rp0; // 75185
	int _75186[5];
	int ArrayGet_vr_agpc_rp0; // 75191
	int _75192[264];
	int ArraySet_vr_flc_x; // 75456
	int ArraySet_vr_flc_y; // 75457
	int ArraySet_vr_flc_z; // 75458
	int ArrayGet_vr_flc_x; // 75459
	int ArrayGet_vr_flc_y; // 75460
	int ArrayGet_vr_flc_z; // 75461
	int _75462[719];
	int ArrayGet_wids_76181; // 76181
	int _76182[94];
	int ArrayGet_DW_HELL; // 76276
	int _76277[19];
	int ArrayGet_dw_gt_g; // 76296
	int ArrayGet_dw_gt_t; // 76297
	int _76298[9];
	int ArraySet_dw_gt_g; // 76307
	int ArraySet_dw_gt_t; // 76308
	int _76309[83];
	int ArraySet_dw_pt_moved; // 76392
	int _76393[162];
	int ArrayGet_w; // 76555
	int _76556[11471];
	game::PrefHandle cvarh_vr_pouch_grab_button; // 88027: pouchtrigger (vr_cvars_gen.cpp's cvarHandleMakes; C++ only, no definition)
	float cvarh_vr_worn_backpack_enforcer_scale; // 88028: enfpack (vr_cvars_gen.cpp's cvarHandleMakes; C++ only, no definition)
	float cvarh_vr_adgun_tank_worn_enforcer_back; // 88029: enftank (as above)
	float cvarh_vr_adgun_tank_worn_enforcer_side; // 88030: enftank
	float cvarh_vr_adgun_tank_worn_enforcer_up; // 88031: enftank
	float cvarh_vr_adgun_tank_worn_enforcer_pitch; // 88032: enftank
	float cvarh_vr_adgun_tank_worn_enforcer_yaw; // 88033: enftank
	float cvarh_vr_adgun_tank_worn_enforcer_roll; // 88034: enftank
	game::PrefHandle cvarh_vr_forcegrab_button; // 88035: gripgrab (as vr_pouch_grab_button's)
	game::PrefHandle cvarh_vr_forcegrab_aim; // 88036
	game::PrefHandle cvarh_vr_forcegrab_leniency; // 88037
	float cvarh_vr_worn_backpack_ogre_scale; // 88038: ogresaw (vr_cvars_gen.cpp's cvarHandleMakes; C++ only, no definition)
	float cvarh_vr_adgun_tank_worn_ogre_back; // 88039: ogresaw (vr_cvars_gen.cpp's cvarHandleMakes; C++ only, no definition)
	float cvarh_vr_adgun_tank_worn_ogre_side; // 88040: ogresaw (vr_cvars_gen.cpp's cvarHandleMakes; C++ only, no definition)
	float cvarh_vr_adgun_tank_worn_ogre_up; // 88041: ogresaw (vr_cvars_gen.cpp's cvarHandleMakes; C++ only, no definition)
	float cvarh_vr_adgun_tank_worn_ogre_pitch; // 88042: ogresaw (vr_cvars_gen.cpp's cvarHandleMakes; C++ only, no definition)
	float cvarh_vr_adgun_tank_worn_ogre_yaw; // 88043: ogresaw (vr_cvars_gen.cpp's cvarHandleMakes; C++ only, no definition)
	float cvarh_vr_adgun_tank_worn_ogre_roll; // 88044: ogresaw (vr_cvars_gen.cpp's cvarHandleMakes; C++ only, no definition)
};
// (new globals go at the struct's end, after its last member: the progs' numglobals is sizeof (qglobals); each named one has its
// line in game_defs.cpp. The offsets above are fixed: the game code reads some by number.)

#endif
#undef QG_VIEW
#define QG_VIEW qglobals
