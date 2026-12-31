// vr_menu_physics.inc -- throwing, carrying, burning (wall torches, AD), rocks and bricks, crates, gibs, corpse damage,
// the ragdoll pages. Part of vr_menu.cpp (included where it was: the same translation unit, so its anonymous
// namespace).

[[nodiscard]] za::Vector<Item> pageThrowing()
{
    return {
        row(opt::vr_2h_throw_velocity_mult),
        row(opt::vr_throw_release),
        row(opt::vr_throw_slowmo_stroke_time),
        row(opt::vr_throw_slowmo_real_strength),
        row(opt::vr_throw_spin_from_pose),
        row(opt::vr_angvel_frame),
        header("Throws by Weight"),
        row(opt::vr_throw_wrist_dist),
        header("Physics"),
        row(opt::vr_throw_spin_drag),
        header("Thrown Axes"),
        row(opt::vr_axestick),
        row(opt::vr_embed),
        row(opt::vr_embed_fire),
        open("Each Monster Group's Skewer", pageIndex(pageMonsterParam<static_cast<int>(mgroups::Param::Skewer)>))
            .help("How far a blade stuck in each monster group throws it about: a stab's stagger, how hard the blade moves its ragdoll."),
        header("Flung Props"),
        row(opt::vr_prop_impact_damage),
        row(opt::vr_prop_impact_players),
        row(opt::vr_gib_spawn_harmless),
        row(opt::vr_prop_drop_grace),
        row(opt::vr_prop_drop_falls_only),
        row(opt::vr_prop_drop_pass_inside),
        row(opt::vr_prop_impact_min_speed),
        row(opt::vr_prop_impact_mult),
        row(opt::vr_prop_impact_speed_max),
        row(opt::vr_prop_impact_weight_curve),
        row(opt::vr_prop_impact_weight_ref),
        row(opt::vr_prop_impact_weight_max),
        row(opt::vr_prop_impact_min_mass),
        header("Shots Push Props"),
        row(opt::vr_shot_push),
        header("Wall Buttons"),
        row(opt::vr_button_throw),
    };
}

// Carrying ammo and health boxes, explosive boxes, armour and pickups.
[[nodiscard]] za::Vector<Item> pageCarrying()
{
    return {
        header("Carrying Boxes"),
        row(opt::vr_carry),
        row(opt::vr_carry_take),
        row(opt::vr_carry_autocollect),
        row(opt::vr_forcegrab_pack_collect),
        row(opt::vr_carry_full_cue),
        row(opt::vr_collect_fx),
        row(opt::vr_collect_fx_time),
        row(opt::vr_collect_fx_size),
        row(opt::vr_weapon_grab_slack),
        row(opt::vr_weapon_grab_handle_leniency),
        row(opt::vr_weapon_catch_handle_leniency),
        row(opt::vr_weapon_grab_hotspots),
        row(opt::vr_weapon_grab_anywhere),
        row(opt::vr_weapon_grab_anywhere_min),
        row(opt::vr_weapon_anygrip_mode),
        row(opt::vr_pole_slide),
        row(opt::vr_pole_grip_fixed),
        row(opt::vr_pole_slide_grip),
        row(opt::vr_carry_local),
        row(opt::vr_carry_two_hands),
        row(opt::vr_carry_two_hands_solid),
        row(opt::vr_carry_body_collision),
        row(opt::vr_carry_move_mass),
        row(opt::vr_carry_move_size),
        row(opt::vr_carry_move_min),
        row(opt::vr_carry_drag),
        row(opt::vr_carry_drag_max),
        row(opt::vr_held_surface_fit),
        row(opt::vr_grip_fit),
        row(opt::vr_held_collide),
        row(opt::vr_hand_collide_props_keep_out),
        row(opt::vr_hand_over_ledge),
        row(opt::vr_hand_collide_fingers),
        row(opt::vr_held_collide_walls),
        row(opt::vr_model_collide_rest),
        row(opt::vr_held_collide_monsters),
        row(opt::vr_box3d_hand_props),
        row(opt::vr_box3d_weapon_push),
        row(opt::vr_box3d_gun_pieces),
        row(opt::vr_box3d_throw_grace),
        row(opt::vr_box3d_throw_grace_body),
        row(opt::vr_box3d_press_back),
        row(opt::vr_throw_inherit),
        row(opt::vr_carry_melee_mult),
        open("Flung Props (Throwing and Physics)", pageIndex(pageThrowing))
            .help("Whether props batted, knocked flying or swung on the grapple hurt monsters (and players), and how much."),
        open("Held Object Offsets (Held Prop)", pageIndex(pageHeldObjectOffsets))
            .help("The grip, fingers and melee points of what a hand carries."),
        open("Held Object Weights (Held Prop)", pageIndex(pageHeldObjectWeights))
            .help("The mass, spring and damage of what a hand carries (Aiming: Weight for how weight feels)."),
        header("Physics Sounds"),
        row(opt::vr_physsound),
        open("Climbing Grab Sound: Climbing", pageIndex(pageClimbing)).help("The climbing grab sound is on Movement > Climbing."),
        header("Explosive Boxes"),
        row(opt::vr_explobox_physics),
        row(opt::vr_explobox_impact),
        header("Armour and Pickups"),
        row(opt::vr_armor_wear),
        row(opt::vr_item_objects),
        row(opt::vr_pickup_prop_models),
    };
}

[[nodiscard]] za::Vector<Item> pageBurning();

// Split from Carrying and Gibs: the wall torches you can take.
[[nodiscard]] za::Vector<Item> pageWallTorches()
{
    return {
        row(opt::vr_walltorch),
        row(opt::vr_walltorch_grab_time),
        row(opt::vr_walltorch_forcegrab),
        row(opt::vr_walltorch_die_time),
        open("Burning", pageIndex(pageBurning))
            .help("A lit torch's blow sets what it hits on fire: Combat > Burning (its damage, time and flames)."),
        row(opt::vr_walltorch_relight),
        row(opt::vr_walltorch_shot),
        row(opt::vr_walltorch_shadows),
    };
}

// Combat > Burning (QC vr_burning.qc): what a lit torch, a thrown one or a lava nail sets on fire; crates; nails
// through a torch's flame. Combat > Arcane Dimensions (AD support, ARCANE_DIMENSIONS.md decisions 2 and 22): AD's
// projectile pellets and whose projectile rules play (QC vr_ad_bridge.qc AD_Pellets).
[[nodiscard]] za::Vector<Item> pageArcaneDimensions()
{
    return {
        row(opt::vr_ad_projectiles),
        row(opt::vr_ad_pellet_spread),
        row(opt::vr_ad_pellet_speed),
        row(opt::vr_ad_enemy_pellet_speed),
        row(opt::vr_ad_pellet_damage),
        header("Feature Scope"),
        row(opt::vr_ad_ammo_models),
        row(opt::vr_ad_resistance),
        row(opt::vr_ad_upgrades),
        row(opt::vr_ad_evil),
        row(opt::vr_ad_tints),
        row(opt::vr_climb_ladders),
        row(opt::vr_ad_everywhere),
        command("Map Logic / Inventory Override", "")
            .unavailableBecause(
                "AD map logic, key progression and scripted inventory remain AD-map-only. A global override is not supported: it would break triggers, exits and item placement. VR interactions, hit fixes and physics always remain active."),
        open("Soldiers' Guns", pageIndex(pageAdGuns))
            .help("Arcane Dimensions' armed soldiers' own guns, dropped as they die: their damage, ammo and speed."),
        command("AD Status", "vr_ad_info"),
        command("Scope and Ammo Model Test", "vr_ad_test 65")
            .help("Reports the feature scopes, all eight ammo box models and pickup physics; checks both held weapon models stay unchanged."),
    };
}

[[nodiscard]] za::Vector<Item> pageBurning()
{
    return {
        header("Corpses"),
        row(opt::vr_burn_corpses),
        row(opt::vr_burn_lava_bodies),
        row(opt::vr_burn_lava_gib),
        header("What Sets Things on Fire"),
        row(opt::vr_burn_touch),
        row(opt::vr_burn_lava_nails),
        row(opt::vr_burn_nail_convert),
        row(opt::vr_burn_nail_burning),
        row(opt::vr_burn_nail_sound),
        row(opt::vr_burn_map_monsters),
        row(opt::vr_burn_water_douse),
        header("Crates"),
        row(opt::vr_burn_crates),
        row(opt::vr_burn_lava),
        row(opt::vr_burn_crate_break),
        row(opt::vr_burn_crate_char),
        row(opt::vr_burn_pieces),
        header("Torch Flame"),
        open("Fire Particles", pageIndex(pageFireParticles)),
        row(opt::vr_walltorch_drips),
        header("Your Own Torch"),
        row(opt::vr_burn_self),
        row(opt::vr_burn_self_time),
        row(opt::vr_burn_drop),
    };
}

// Split from Carrying and Gibs: rocks and bricks lying about.
[[nodiscard]] za::Vector<Item> pageRocksBricks()
{
    return {
        row(opt::vr_debris),
        row(opt::vr_debris_rocks),
        row(opt::vr_debris_bricks),
        debrisMultiplayerSlider(),
    };
}

// Wooden crates (vr_crates*; vr_crates.cpp, QC vr_crates.qc): where they lie, breaking them, what they hold, hiding.
[[nodiscard]] za::Vector<Item> pageCrates()
{
    return {
        header("Where They Lie"),
        row(opt::vr_crates),
        row(opt::vr_dynamite_world),
        row(opt::vr_dynamite_chance),
        header("Breaking"),
        row(opt::vr_crate_health),
        row(opt::vr_prop_break_speed),
        row(opt::vr_prop_blow_wear),
        row(opt::vr_prop_break_wood),
        row(opt::vr_prop_break_glass),
        row(opt::vr_prop_break_stone),
        row(opt::vr_prop_break_metal),
        row(opt::vr_prop_break_explosive),
        row(opt::vr_prop_break_piece),
        row(opt::vr_carry_slam),
        header("Hiding"),
        row(opt::vr_crate_sight),
        row(opt::vr_crate_shield),
    };
}

[[nodiscard]] za::Vector<Item> pageRagdolls(); // (below)
[[nodiscard]] za::Vector<Item> pageRagdollMass();
[[nodiscard]] za::Vector<Item> pageCorpseDamage();

// Split from Carrying and Gibs: taking, throwing and bursting gibs, heads and corpses.
[[nodiscard]] za::Vector<Item> pageGibs()
{
    return {
        row(opt::vr_grab_gibs),
        row(opt::vr_gib_destroy),
        row(opt::vr_corpse_gib),
        row(opt::vr_corpse_nogib),
        open("Corpse Damage and Health", pageIndex(pageCorpseDamage)),
        header("Corpse Collision"),
        row(opt::vr_corpse_collide),
        row(opt::vr_corpse_collide_props),
        row(opt::vr_corpse_collide_thrown),
        row(opt::vr_corpse_collide_held),
        row(opt::vr_corpse_collide_player),
        row(opt::vr_box3d_walk_nudge),
        row(opt::vr_corpse_collide_monsters),
        header("Ragdolls (Experimental)"),
        row(opt::vr_ragdoll),
        open("Ragdoll Settings", pageIndex(pageRagdolls)),
    };
}

// Gibs and Corpses > Corpse Damage and Health (archive/ROUND21.md, "Ragdolls on; corpse health and damage by kind"):
// how much damage it takes to gib a corpse or a ragdoll: each kind of hit's share of its damage (VR_Corpse_DamageKind,
// QC), each monster's corpse health (times Corpse Health, vr_corpse_health_mult).
[[nodiscard]] za::Vector<Item> pageCorpseDamage()
{
    return {
        open("Corpse Health, Never Gib: Gibs and Corpses", pageIndex(pageGibs))
            .help("Corpse Health and Never Gib Corpses are on Gibs and Corpses."),
    };
}

// Gibs and Corpses > Ragdoll Settings (archive/ROUND21.md, "Ragdolls"): on or off, when they go limp and how many;
// their physics for all, each monster's mass; taking them by hand and by force grab; their blood.
[[nodiscard]] za::Vector<Item> pageRagdolls()
{
    return {
        open("Ragdolls On/Off: Gibs and Corpses", pageIndex(pageGibs)).help("Ragdolls on or off is on Gibs and Corpses."),
        row(opt::vr_ragdoll_start),
        row(opt::vr_ragdoll_max),
        row(opt::vr_ragdoll_collide_each),
        header("Active Deaths (Experimental)"),
        open("Test Them", pageIndex(pageRagdollTests))
            .help("Debug > Tests > Ragdoll Behaviours: each behaviour below set going on the nearest grunt, enforcer, "
                  "knight, death knight, ogre or zombie."),
        row(opt::vr_ragdoll_active),
        row(opt::vr_ragdoll_active_dismember),
        row(opt::vr_ragdoll_active_wound),
        row(opt::vr_ragdoll_active_env),
        row(opt::vr_ragdoll_active_crawl),
        row(opt::vr_ragdoll_active_crawl_time),
        row(opt::vr_ragdoll_active_crawl_back),
        row(opt::vr_ragdoll_active_liquids),
        header("Hit Reactions (Living Monsters)"),
        row(opt::vr_hit_react),
        row(opt::vr_hit_react_slow),
        row(opt::vr_ragdoll_active_stagger),
        row(opt::vr_ragdoll_active_stagger_travel),
        row(opt::vr_ragdoll_active_getup),
        row(opt::vr_ragdoll_active_drown),
        row(opt::vr_ragdoll_active_pullup),
        row(opt::vr_ragdoll_active_grab),
        row(opt::vr_ragdoll_active_guard),
        row(opt::vr_corpse_placed),
        header("Physics (All Monsters)"),
        row(opt::vr_ragdoll_inherit),
        header("Each Monster's Own"),
        open("Mass", pageIndex(pageRagdollMass)).help("How much each monster's ragdoll weighs."),
        header("Taking Them"),
        row(opt::vr_ragdoll_grab_reach),
    };
}

// Gibs and Corpses > Ragdoll Settings > Mass (vr_ragdoll_<class>_mass): its own, or Global (vr_ragdoll_mass).
[[nodiscard]] za::Vector<Item> pageRagdollMass()
{
    const auto mass = [](const char* label, cvar_t& cvar, const char* help)
    { return classSlider(label, cvar, 20.f, 200.f, 5.f, "%.0f kg").extend(0.f, 1000.f).help(help); };
    return {
        mass("Grunt", vr_ragdoll_army_mass, "vr_ragdoll_army_mass; Global: Mass."),
        mass("Knight", vr_ragdoll_knight_mass, "vr_ragdoll_knight_mass; Global: Mass."),
        mass("Ogre", vr_ragdoll_ogre_mass, "vr_ragdoll_ogre_mass; Global: Mass."),
        mass("Enforcer", vr_ragdoll_enforcer_mass, "vr_ragdoll_enforcer_mass; Global: Mass."),
        mass("Death Knight", vr_ragdoll_hknight_mass, "vr_ragdoll_hknight_mass; Global: Mass."),
        mass("Rottweiler", vr_ragdoll_dog_mass, "vr_ragdoll_dog_mass; Global: Mass."),
        mass("Scrag", vr_ragdoll_wizard_mass, "vr_ragdoll_wizard_mass; Global: Mass."),
        mass("Fiend", vr_ragdoll_demon_mass, "vr_ragdoll_demon_mass; Global: Mass."),
        mass("Shambler", vr_ragdoll_shambler_mass, "vr_ragdoll_shambler_mass; Global: Mass."),
        mass("Vore", vr_ragdoll_vore_mass, "vr_ragdoll_vore_mass; Global: Mass."),
        mass("Gremlin", vr_ragdoll_gremlin_mass, "vr_ragdoll_gremlin_mass; Global: Mass."),
        mass("Centroid",
             vr_ragdoll_centroid_mass,
             "A centroid's (Scourge of Armagon's scorpion). vr_ragdoll_centroid_mass; Global: Mass."),
        mass("Zombie",
             vr_ragdoll_zombie_mass,
             "A zombie's: only when its head is cut off (Gore > Decapitation). vr_ragdoll_zombie_mass; Global: Mass."),
        mass("Mummy",
             vr_ragdoll_mummy_mass,
             "A mummy's (Dissolution of Eternity): only when its head is cut off (Gore > Decapitation). vr_ragdoll_mummy_mass; Global: Mass."),
    };
}
