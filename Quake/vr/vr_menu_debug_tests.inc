// vr_menu_debug_tests.inc -- Debug > Tests (and the spawn, horde and MG3 test pages; Automation is
// vr_menu_automation.inc, included from here). Part of vr_menu.cpp (included where it was: the same translation unit,
// so its anonymous namespace).

// "Stamina 0.40: heavy x1.35, empty hand 0.8 kg, shake 0.21, run x0.98": the tired arms and legs now (Tests page).
[[nodiscard]] const char* staminaReadout()
{
    char (&text)[96] = readouts.stamina;
    q_snprintf(text,
               sizeof(text),
               "Stamina %.2f: heavy x%.2f, empty hand %.1f kg, shake %.2f, run x%.2f",
               fatigue::staminaLeft(),
               weight::staminaMultiplier(),
               za::max(vr_weight_stamina_empty.value, 0.f) * weight::staminaShare(),
               fatigue::shakeLevel(),
               fatigue::speedScaleFor(fatigue::staminaLeft()));
    return text;
}

// What tests are done with in the headset (single player).
za::Vector<Item> pageSpawnWeapons()
{
    return adSpawnItems(
        {
            header("Grabbable Pickups Ahead of You"),
            command("Shotgun", "vr_physics_spawn weapon_shotgun reach"),
            command("Super Shotgun", "vr_physics_spawn weapon_supershotgun reach"),
            command("Nailgun", "vr_physics_spawn weapon_nailgun reach"),
            command("Super Nailgun", "vr_physics_spawn weapon_supernailgun reach"),
            command("Grenade Launcher", "vr_physics_spawn weapon_grenadelauncher reach"),
            command("Rocket Launcher", "vr_physics_spawn weapon_rocketlauncher reach"),
            command("Lightning Gun", "vr_physics_spawn weapon_lightning reach"),
            command("Crowbar", "vr_physics_spawn weapon_crowbar reach"),
            command("Mjolnir", "vr_physics_spawn weapon_mjolnir reach"),
            command("Laser Gun", "vr_physics_spawn weapon_laser_gun reach"),
            command("Proximity Gun", "vr_physics_spawn weapon_proximity_gun reach"),
            command("Nail Pistol", "vr_physics_spawn weapon_nailpistol reach")
                .help("Quake VR's nail pistol lying ready to be picked up (with 24 nails)."),
            command("Flare Gun", "vr_physics_spawn weapon_flaregun reach")
                .help("Quake VR's disposable flare gun lying ready to be picked up (two flares)."),
            command("Heavy Revolver", "vr_physics_spawn weapon_revolver reach")
                .help("Quake VR's heavy revolver lying ready to be picked up (with 12 shells)."),
            command("Axe", "vr_physics_spawn weapon_axe reach"),
            command("Knight's Sword", "vr_physics_spawn weapon_knight_sword reach"),
            command("Death Knight's Sword", "vr_physics_spawn weapon_hknight_sword reach"),
            command("Dagger", "vr_physics_spawn weapon_dagger reach")
                .help("Quake VR's dagger lying ready to be picked up: the knight's sword's kind, a third of its blade (weapon_dagger)."),
            command("Ogre's Chainsaw", "vr_physics_spawn weapon_chainsaw reach"),
            command("Burst Rifle", "vr_physics_spawn weapon_gruntgun reach")
                .help("The grunt's 3-round burst rifle lying ready to be picked up, its magazine full (weapon_gruntgun)."),
            command("Enforcer's Rifle", "vr_physics_spawn weapon_enfrifle reach")
                .help("The enforcer's laser rifle lying ready to be picked up, its cell full (weapon_enfrifle)."),
            command("Super Axe (Dawn of the Machine)", "vr_physics_spawn weapon_superaxe reach")
                .help("Dawn of the Machine's Super Axe (needs the pack: gone at once without it)."),
            command("Toolgun", "vr_physics_spawn weapon_toolgun reach")
                .help("The toolgun (docs/vr-port/TOOLGUN.md): spawn, remove, physgun, scale and joint tools; B or Y opens its panel, its stick press switches the tool."),
        },
        true);
}

za::Vector<Item> pageMachineHordeTests()
{
    return {
        header("Machine Horde Tests"),
        header("Reload the arena after destructive tests"),
        command("Acceptance", "vr_mg_horde_test 1"),
        command("Wave and Equipment Report", "vr_mg_horde_test 2"),
        command("Complete Current Wave", "vr_mg_horde_test 3"),
        command("Start Boss Wave", "vr_mg_horde_test 4"),
        command("Collect Spawned Key", "vr_mg_horde_test 5"),
        command("Death and Revival Check", "vr_mg_horde_test 6"),
        command("Drop Powerup", "vr_mg_horde_test 7"),
        command("Authored Keyed Button Check", "vr_mg_horde_test 8"),
        command("Reset Source Hunger Timer", "vr_mg_horde_test 9"),
        command("Activate Authored Deferred Monster", "vr_mg_horde_test 10"),
        command("Wave Monitor On", "vr_mg_horde_test 13")
            .help("Log each wave's squad budget and every squad's monsters to the console (developer 1)."),
        command("Wave Monitor Off", "vr_mg_horde_test 14"),
        command("All Players Report", "vr_mg_horde_test 15")
            .help("Coop: every player's health, death state, shared keys and frags (developer 1)."),
        command("Authored Keyed Door Check", "vr_mg_horde_test 18")
            .help("A real keyed door stays shut without shared keys, then spends exactly one and opens."),
        command("Team Wipe", "vr_mg_horde_test 17")
            .help("Destructive: every player dies; press fire to restart the arena (coop: revival needs a living teammate)."),
    };
}

// Dawn of the Machine (MG3) acceptance aids: its campaign only (Official Campaigns, or `vr_campaign_native mg3`),
// "mg3test:" lines with developer 1 (Quake/game/vr_mg3_test.cpp).
za::Vector<Item> pageMg3Tests()
{
    return {
        header("Dawn of the Machine Tests"),
        header("Dawn of the Machine campaign only (Official Campaigns)"),
        command("State Report", "vr_mg3_test 1")
            .help("Print the map, skill, serverflags and the player's health, caps, ammunition and weapons (developer 1)."),
        command("Seed Saved Upgrades", "vr_mg3_test 2")
            .help("Destructive: set every upgrade mask and both bloody weapon bits, for changelevel/save/death carry checks."),
        command("Add an Upgrade Bit", "vr_mg3_test 3")
            .help("Destructive: one more health upgrade bit this level; a death's restart must take it back."),
        command("Capacity Check", "vr_mg3_test 4")
            .help("Destructive, any campaign: print the health/ammo capacities, overfill and bound every ammunition, heal from 1."),
        command("Take This Map's Upgrades", "vr_mg3_test 5")
            .help("Destructive: empty health/ammo, take every capacity upgrade here by its real pickup, check masks, caps and refills."),
        command("Map Triggers Check", "vr_mg3_test 6")
            .help("Destructive, any campaign: silent teleports and door relays here, plus spawned always/multitouch/heal/music/quad/doorgroup/repeater/killmonster triggers."),
        command("Explosion Repeaters Check", "vr_mg3_test 7")
            .help("Destructive, any campaign: use every explosion repeater here (secret2: 60) and count their blasts 20 seconds later."),
        command("Monster Keys and Lore Check", "vr_mg3_test 8")
            .help("Destructive: a health_target monster hit down past its relay (fires once), an aggro_target group woken, a lore text shown and cleared."),
        command("Items Check", "vr_mg3_test 9")
            .help("Destructive: take every armour shard here, touch each draught, wear a lava suit in lava and slime, take the hell knight's head (Bloody Nightmare on)."),
        command("Take This Map's Runes", "vr_mg3_test 10")
            .help("Destructive: bring out a hidden rune and take every rune here by its pickup; prints serverflags."),
        command("Hub Rune Check", "vr_mg3_test 11")
            .help("On the hub: fire its rune check as entering does; 6 s later each rune's doors and the exit (all four runes) are checked."),
        command("Rune Count Report", "vr_mg3_test 12")
            .help("Monsters, items, intermission views and corpses here with this many runes (NOT_IF_n_RUNES removes the others)."),
        command("Walk Into the Exit", "vr_mg3_test 13")
            .help("Destructive: touch this map's first changelevel (its route); then Leave the Intermission."),
        command("Leave the Intermission", "vr_mg3_test 14").help("One button press of the intermission (text, then the next map)."),
        command("Hub Skill Buttons Check", "vr_mg3_test 15")
            .help("On the hub: its Bloody Nightmare relays' state, then skill buttons 4, 1, 4 (Bloody Nightmare on, off, on)."),
        command("Seed a Full Loadout", "vr_mg3_test 16")
            .help("Destructive: guns, a sword, the shotgun and the Super Axe in the holsters, yellow armour, ammunition; then change level."),
        command("Loadout After Bloody Nightmare", "vr_mg3_test 17")
            .help("After a level change: in a Bloody Nightmare game only the axe, shotgun, Super Axe (and the bloody super shotgun) are left."),
        command("Bloody Nightmare Damage Check", "vr_mg3_test 18")
            .help("Destructive: 50 on a monster and 10 from it on you: 80% and 120% on Bloody Nightmare, else 100%."),
        command("Bloody Nightmare New Game Flags", "vr_mg3_test 19")
            .help("Destructive: Bloody Nightmare on, found and its new game (upstream impulses 223/224), skill 3."),
        command("Walk Into the Exit to secret2", "vr_mg3_test 20")
            .help("On the hub: touch its final exit; in Bloody Nightmare's new game it leads to boss2."),
        command("Chthon Beaten (Ending)", "vr_mg3_test 21")
            .help("Destructive: the Chthon ending as if he died: the finale text and the credits, or on Bloody Nightmare its new game on map1. Then Leave the Intermission."),
        command("Shub Beaten (Ending)", "vr_mg3_test 22")
            .help("Destructive: the Shub ending: the final text, then the credits. Then Leave the Intermission."),
        command("Route Carry Report", "vr_mg3_test 31")
            .help("Runes, health, ammunition, upgrade masks and capacities, hands' and holsters' weapons, magazines and ids: compare across a level change, save/load or death (the route sweep's report)."),
        command("Seed Hands and Holsters", "vr_mg3_test 32")
            .help("Destructive: shotgun and nailgun in the hands (magazines 3/7; hold both grips to carry them), six shotguns holstered (1..6), upgrade masks 5 2 8192 16384 1."),
        command("Give the Four Runes", "vr_mg3_test 36")
            .help("Destructive: all four runes (serverflags 15), e.g. to open the hub's exit to secret2 in a Bloody Nightmare new game."),
        row(opt::vr_mg3_ghost_alpha),
        row(opt::vr_mg3_aggro_groups),
    };
}

// Dawn of the Machine's weapons (MG3.md M3-11..14): "mg3wtest:" lines with developer 1 (Quake/game/vr_mg3_weapons_test.cpp).
// The Super Axe works in any campaign when the Dawn of the Machine data is there (its models are read from it in place).
za::Vector<Item> pageMg3WeaponTests()
{
    return {
        header("Dawn of the Machine Weapons"),
        command("A Super Axe in Your Hand", "impulse 168")
            .help("The Super Axe in the main hand (impulse 188: the off hand). Strike a monster twice within Super Axe Burst "
                  "Window (Combat > Weapon Damage) for the lightning burst (15 cells; the head glows while it is ready)."),
        command("A Super Axe Pickup Ahead", "vr_physics_spawn weapon_superaxe reach")
            .help("A weapon_superaxe lying 64 units ahead, as a map places one."),
        command("Weapons Report", "vr_mg3_wtest 1")
            .help("The Dawn of the Machine data, your hands, holsters and cells, the Super Axe's burst chain (developer 1)."),
        command("Super Axe Blows and Burst", "vr_mg3_wtest 2")
            .help("Destructive: two ogres and a zombie ahead, struck by the Super Axe: first blow, burst, window, another "
                  "monster, water, cells, zombie and killing blows checked over a few seconds."),
        command("Super Axe Pickup", "vr_mg3_wtest 3")
            .help("Destructive: a pickup ahead taken by the empty main hand: its target fired, its silent drop (16 units)."),
        command("Map2's Super Axe", "vr_mg3_wtest 4")
            .help("Destructive, Dawn of the Machine's map2: its weapon_mjolnir is a Super Axe; take it: the secret counted, "
                  "dropped 2047 units below, as Dawn of the Machine does."),
        command("Super Axe in Hand and Holster", "vr_mg3_wtest 5")
            .help("Destructive: a Super Axe in the main hand and the first holster (then change level or save and load, "
                  "and Weapons Report)."),
        command("Axe Buttons Check", "vr_mg3_wtest 6")
            .help("Destructive, a Dawn of the Machine map with axe buttons (map6, map7, map8, secret5): each stays shut to "
                  "a shot and a blast, then opens to a blow (fist, Super Axe, thrown weapon, thrown prop, headbutt)."),
        command("Stand Before an Axe Button", "vr_mg3_wtest 7")
            .help("You stand facing the nearest closed axe button: shoot it (it says to use the axe), then strike it."),
        command("Did the Axe Button Open", "vr_mg3_wtest 8").help("The nearest axe button's state (developer 1)."),
        command("Laser Cannon Bolts", "vr_mg3_wtest 9")
            .help("A bolt's damage (Dawn of the Machine's 15, lit 20; elsewhere 18, 25), then 12 bolts at the floor ahead: "
                  "their bounces (0.9 of the damage kept) and stops."),
        command("Take the Nearest Laser Cannon", "vr_mg3_wtest 10")
            .help("Destructive: the nearest weapon_laser_gun into the empty main hand (map2b)."),
        command("Bloody Bits On", "vr_mg3_wtest 11")
            .help("Both bloody shotguns' bits set for this game: every shotgun refires in 0.28 s, every super shotgun "
                  "fires 28 pellets."),
        command("Bloody Bits Off", "vr_mg3_wtest 15"),
        command("Bloody Report", "vr_mg3_wtest 12").help("The bloody bits, the shotgun's refire, your shells (developer 1)."),
        command("Take the Bloody Shotguns", "vr_mg3_wtest 13")
            .help("Destructive: the map's bloody shotguns (none: two spawned ahead) taken by the empty main hand."),
        command("Bloody Nightmare New Game Flag", "vr_mg3_wtest 14")
            .help("Destructive: serverflags 256 set (then change level: the map's bloody shotguns stay)."),
    };
}

// Dawn of the Machine's monsters (MG3.md M3-15..18): "mg3mtest:" lines with developer 1 (Quake/game/vr_mg3_monsters_test.cpp).
// The infected are stock monsters (any campaign); MG3's own monsters need its data (their models read from it in place).
za::Vector<Item> pageMg3MonsterTests()
{
    return {
        header("Dawn of the Machine Monsters"),
        command("An Infected Grunt Ahead", "vr_test_spawn 30; vr_test_spawn_dist 128; impulse 241")
            .help("An infected grunt 128 units ahead: killed, he bursts and gets up as a zombie (counted once, as it)."),
        command("An Infected Knight Ahead", "vr_test_spawn 31; vr_test_spawn_dist 128; impulse 241"),
        command("An Infected Enforcer Ahead", "vr_test_spawn 32; vr_test_spawn_dist 128; impulse 241")
            .help("An infected enforcer: killed, he bursts and gets up as a fiend."),
        command("An Infected Death Knight Ahead", "vr_test_spawn 33; vr_test_spawn_dist 128; impulse 241"),
        command("A Death Knight Lying as a Corpse",
                "vr_test_spawn_flags 65536; vr_test_spawn 33; vr_test_spawn_dist 128; impulse 241; vr_test_spawn_flags 0")
            .help("An infected death knight lying as Dawn of the Machine's corpses lie (not solid) until woken: shoot him, "
                  "or wake him (he rises, his death backwards)."),
        command("Monsters Report", "vr_mg3_mtest 1")
            .help("The map's Dawn of the Machine monsters by kind, the infected turned, the kills (developer 1)."),
        command("Infected Check", "vr_mg3_mtest 2")
            .help("Destructive: an infected grunt, knight, enforcer and death knight ahead, each killed (bursts into a "
                  "zombie or a fiend, not counted), then killed again (counted once each)."),
        command("Lying Death Knight Check", "vr_mg3_mtest 3")
            .help("Destructive: a death knight lying as a corpse (not solid, his last death frame), woken: he rises."),
        command("A Rocket Ogre Ahead", "vr_test_spawn 34; vr_test_spawn_dist 192; impulse 241")
            .help("Dawn of the Machine's rocket ogre (its data read in place): volleys of two rockets; bat them back."),
        command("A Rocket Ogre's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 34; vr_test_spawn_dead 1; vr_test_spawn_dist 128; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0"),
        command("A Demo Dog Ahead", "vr_test_spawn 35; vr_test_spawn_dist 192; impulse 241")
            .help("Dawn of the Machine's demo dog: its leap onto you kills it; however it dies, three grenades spill."),
        command("Demo Dog Check", "vr_mg3_mtest 6")
            .help("Destructive: demo dogs ahead: one shot dead beside a grunt (grenades, the grunt hurt), one landing on "
                  "you, one beheaded (it lies headless, the grenades spill all the same)."),
        command("A Ranged Knight Ahead", "vr_test_spawn 36; vr_test_spawn_dist 256; impulse 241")
            .help("Dawn of the Machine's ranged knight: fans of diamonds at range; bat or parry them."),
        command("A Ranged Knight's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 36; vr_test_spawn_dead 1; vr_test_spawn_dist 128; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0"),
        command("Ranged Knight Check", "vr_mg3_mtest 7")
            .help("Destructive: a ranged knight ahead: its model, class, head zone; made to cast (six diamonds, you hurt), "
                  "killed (its death frames), another gibbed (the death knight's head)."),
        command("Rocket Ogre Check", "vr_mg3_mtest 5")
            .help("Destructive: a rocket ogre ahead: its model, class, head zone; made to shoot (two rockets, you hurt), "
                  "killed (its corpse, no chainsaw dropped)."),
    };
}

// Dawn of the Machine's monsters, M3-19..23 (MG3.md): "mg3btest:" lines with developer 1 (Quake/game/vr_mg3_bestiary_test.cpp).
// They spawn in any campaign when the Dawn of the Machine data is there (read from it in place).
za::Vector<Item> pageMg3BestiaryTests()
{
    return {
        header("Dawn of the Machine Bestiary"),
        command("An Orb Ahead", "vr_test_spawn 40; vr_test_spawn_dist 160; impulse 241")
            .help("Dawn of the Machine's orb 160 units ahead: a flying eye that sees behind it too, bursts spheres at you, and "
                  "blows up where it lands when killed."),
        command("A Slime Ahead", "vr_test_spawn 41; vr_test_spawn_dist 160; impulse 241")
            .help("Dawn of the Machine's slime: a spawn that, blowing up, throws blobs that become spawns, twice over."),
        command("A Ghost Ahead", "vr_test_spawn 42; vr_test_spawn_dist 128; impulse 241")
            .help("Dawn of the Machine's ghost: it drifts about; touch it (a hand will do) and it fades away."),
        command("A Sacrifice Ahead", "vr_test_spawn 43; vr_test_spawn_dist 96; impulse 241")
            .help("A hanging sacrifice (Dawn of the Machine's misc_sacrifice): struck down, it is gibbed."),
        command("A Lava Man Ahead", "vr_test_spawn 44; vr_test_spawn_dist 200; impulse 241")
            .help("Dawn of the Machine's lava man (MG3's model): it rises, stands as it throws lava balls, takes 0.8 of anything "
                  "but the lightning gun and the laser cannon."),
        command("A Super Shambler Ahead", "vr_test_spawn 45; vr_test_spawn_dist 200; impulse 241")
            .help("Dawn of the Machine's blood shambler: 2000 health, plasma sprays on its blows, lightning near and far."),
        command("A Super Shambler's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 45; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on and a super shambler killed at the Distance ahead (Debug > Tests > Ahead of You): he goes limp as he "
                  "falls (his own rig on MG3's model)."),
        command("Bestiary Report", "vr_mg3_btest 1")
            .help("The Dawn of the Machine data each monster needs, and how many of each this map has (developer 1)."),
        command("Orb Test", "vr_mg3_btest 2")
            .help("Destructive: an orb ahead, woken (god mode meanwhile): its eyes, its spheres, its pain, its death and blast "
                  "(developer 1)."),
        command("Ghost, Sacrifice and Slime Test", "vr_mg3_btest 3")
            .help("Destructive: a ghost laid to rest by your touch, a sacrifice struck down (its target fired), a slime's two "
                  "generations of spawns counted as they start and die (developer 1)."),
        command("Lava Man Test", "vr_mg3_btest 5")
            .help("Destructive: a lava man of Dawn of the Machine's ahead (god mode): it rises and flies, its first hit staggers "
                  "it, its damage rule, its throws, its death by a use; a Rogue lava man beside it unchanged (developer 1)."),
        command("Super Shambler Test", "vr_mg3_btest 7")
            .help("Destructive: a super shambler ahead (god mode): its plasma sprays, its lightning, half damage from blasts, its "
                  "parries and head zone; killed: his ragdoll (developer 1)."),
        command("Quake's Monsters in Dawn of the Machine", "vr_mg3_btest 10")
            .help("Destructive: backpacks, skill 3's harder skins and pain rest, the shambler's lightning, the vore's balls, Bloody "
                  "Nightmare's extra lasers, spikes and grenades, hanging and close-throwing zombies; it expects them only in "
                  "Dawn of the Machine (and Bloody Nightmare: the next row) at skill 3 (developer 1)."),
        command("Bloody Nightmare On", "vr_mg3_btest 11")
            .help("Destructive: serverflags 64 (Dawn of the Machine's Bloody Nightmare) for the test above."),
        command("The Map's Sacrifices", "vr_mg3_btest 4")
            .help("Destructive (Dawn of the Machine's map8): every sacrifice used in turn; the counter's count down to its "
                  "target fired (developer 1)."),
    };
}

za::Vector<Item> pageMg3ShubTests()
{
    return {
        header("Dawn of the Machine: Shub"),
        command("Shub Ahead (Free)", "vr_test_spawn 60; vr_test_spawn_dist 256; impulse 241")
            .help("Dawn of the Machine's Shub-Niggurath 256 units ahead (needs room: she is 256 units wide): volleys of diamonds, "
                  "autoguns, lobbed plasma, a sweeping beam, eyes and a seeker by her phase; she raises shub zombies where the "
                  "map has their spawns. One from here is free: killed, she bursts but ends nothing."),
        command("A Shub Zombie Ahead", "vr_test_spawn 61; vr_test_spawn_dist 96; impulse 241")
            .help("One of Shub's zombies: Quake's zombie lying there, up 7 s later and after you; it throws its flesh only up close."),
        command("Shub's Eye Ahead", "vr_test_spawn 62; vr_test_spawn_dist 160; impulse 241")
            .help("One of Shub's eyes: it hangs there and after 2 s spirals 72 spheres at you, then bursts. 120 health."),
        command("Shub's Seeker Ahead", "vr_test_spawn 63; vr_test_spawn_dist 200; impulse 241")
            .help("Shub's seeker eye: it chases you, faster and faster; its touch does 500. 300 health."),
        command("Shub Report", "vr_mg3_shubtest 1")
            .help("Her data, the map's Shub (phase, health), its shub zombie spawns, pillars, zombies and children (developer 1)."),
        command("Shub Phases Test", "vr_mg3_shubtest 2")
            .help("Destructive (god mode meanwhile): the map's Shub (boss2: you are taken to the arena) or a free one ahead: her "
                  "wounds through her four phases, her thrash, her waves, each phase's children, her autoguns, every child "
                  "dead (developer 1)."),
        command("Shub Zombies and Pillars Test", "vr_mg3_shubtest 3")
            .help("Destructive (boss2; god mode meanwhile): her zombies raised at the map's spawns (33 at most), up 7 s later, "
                  "her spheres and their flesh passing each other; the pillars sinking 20 a hit, with you on one: down with it, "
                  "the floor holding you as it sinks on (developer 1)."),
        command("Shub Death Test", "vr_mg3_shubtest 4")
            .help("Destructive (god mode meanwhile): Shub killed: her children cleared, the lights out, her burst; the map's "
                  "then shows the final text and the credits (developer 1)."),
        command("Training Dummy as Shub Test", "vr_mg3_shubtest 5")
            .help("Destructive: a training dummy 300 units ahead as Shub (free), then as her eye: what it is, killed as each, "
                  "nothing ended, a dummy back; Dummy Enemy reset to the grunt (developer 1)."),
    };
}

// Dawn of the Machine's Chthon, M3-24/25 (MG3.md): "mg3ctest:" lines with developer 1 (Quake/game/vr_mg3_chthon_test.cpp).
za::Vector<Item> pageMg3ChthonTests()
{
    return {
        header("Dawn of the Machine: Chthon"),
        command("Chthon Ahead", "vr_test_spawn 50; vr_test_spawn_dist 600; impulse 241")
            .help("Dawn of the Machine's Chthon 600 units ahead (any map with its data), woken at you: fans and volleys of "
                  "spheres, six fits as he is hurt, 0.8 damage but from lightning and lasers. He ends no game here."),
        command("Chthon Report", "vr_mg3_ctest 1")
            .help("This map's Chthon (phase, health, fits), the second arena's points, lava suits, music (developer 1)."),
        command("Chthon Test", "vr_mg3_ctest 2")
            .help("Destructive: a Chthon ahead (god mode): his damage rules, every fit and phase, the spiral, his death, rings "
                  "and gibs (developer 1)."),
        command("The Boss Map's Fight", "vr_mg3_ctest 3")
            .help("Destructive (Dawn of the Machine's boss map, before the fight): you walk into his trigger; each fit and phase "
                  "driven, the waves, both teleports, his death (god mode; developer 1)."),
    };
}

// The Thing (vr_test_spawn) the Tests page was built for: Put It There's lock follows it (AD support: an AD entry
// without its data locks it).
int testsPageSpawn = -1;

za::Vector<Item> pageDebugTests()
{
    testsPageSpawn = static_cast<int>(vr_test_spawn.value);
    return {
        header("Loot Beams"),
        command("Loot Beams: Lay Out Loot", "vr_lootbeam_test 24 18 1")
            .help("vr_lootbeam_test 24 18 1: 24 things ahead of you in rows (weapons, nailgun magazines full and nearly "
                  "empty, ammo, health, armour, quad damage), 18 gibs among them and a toolgun nearer (its own colour, "
                  "a beam twice as high). Graphics > Loot Beams sets which glow."),
        command("Loot Beams: Empty Every Other Weapon", "vr_lootbeam_empty_test")
            .help("vr_lootbeam_empty_test: every other weapon lying about has its magazine emptied: their beams turn the "
                  "empty weapons' colour (red), beside the loaded ones' gold."),
        command("Loot Beams: Report", "vr_lootbeams_report")
            .help("vr_lootbeams_report: each beam this frame (entity, category, model, fade) and the things skipped "
                  "(carried, moving, empty magazines), on the console."),
        row(opt::vr_lootbeam_debug),
        header("Stick Locomotion"),
        row(opt::vr_debug_stick),
        row(opt::vr_display_clock),
        command("Stick: Curve Table", "vr_stick_curve_test table")
            .help("vr_stick_curve_test table: the stick's push against speed, straight and on the 1.6 curve, walking "
                  "and running, and the response's checks, on the console (the full test also drives the stick)."),
        command("Stick: Run Steadiness", "vr_stick_run_test")
            .help("vr_stick_run_test: three 10 s runs from where you stand (put back every 96 units, flat floor "
                  "needed): the stick fully forward, a thumb slipping 0.82..1.0, his thumb as recorded 0.61..0.91; each "
                  "must keep its full speed within 2%, and the steps drawn be even; then pushes at 16 angles, the heading "
                  "within 0.5 degrees. Results on the console."),
        command("Stick: Arm-Swing Sprint", "vr_armrun_test")
            .help("vr_armrun_test: the mock's hands (no headset) with the stick forward and Arm-Swing Sprint on: still "
                  "hands give the base speed; swinging in turn (in front, at the sides, by the chest, by the legs, slow, "
                  "fast, grips held) ramps up to the sprint and back after; one hand pumping alone, a one-handed chop, two "
                  "hands on one weapon, both hands together and slow aiming sweeps never lift "
                  "it. Results on the console."),
        command("Noclip: Flies Where You Look", "vr_noclip_fly_test")
            .help("vr_noclip_fly_test: from where you stand (64 up), noclip and the move pushed at 45 up, 45 down and "
                  "level: the flight climbs as the look does; a strafe stays level, the up key goes straight up; with a "
                  "headset the stick too, the head and a hand steering. Puts you back on foot. Results on the console."),
        command("Teleport: Smooth + Teleport", "vr_teleport_both_test here")
            .help("vr_teleport_both_test here (the mock headset; headless from vrtesthall without \"here\"): Smooth + "
                  "Teleport from where you stand, open floor ahead needed. The moving stick walks and never teleports; "
                  "the turning stick's forward aims (no turn, no walk) and lands still; pulled back cancels; left and "
                  "right still turn; nothing from the air; then Bound Button and Off as before, and the sticks swapped. "
                  "Your Teleport settings are put back. Results on the console."),
        command("Teleport: Snap, Ghost and Gates", "vr_teleport_snap_test shots")
            .help("vr_teleport_snap_test shots (map vrbrushholes, or any map with teleporters: start): the teleport's "
                  "aim resolved as the hand aims. Walls, stairs and ledges snap to the nearest spot you fit (amber), "
                  "never through the bar gate or the pillars; a teleporter is aimed through (landing beyond it) or "
                  "into (it fires). Each landing's ghost shown and screenshotted; moves you. Results on the console."),
        header("Doom"),
        command("Doom: Info", "vr_doom_info")
            .help("vr_doom_info: Doom's state (level, health, ammo, place), its focus, the screen's distance and angle "
                  "from your eye, its cost a frame, Quake's time."),
        row(opt::vr_debug_touch),
        row(opt::vr_debug_doom),
        command("Doom: Restart", "vr_doom_restart 1")
            .help("Doom stopped (its settings saved) and started again, WADs searched again."),
        header("Arcane Dimensions"),
        command("Arcane Dimensions: Play (Developer)", "vr_campaign_native ad")
            .help("AD support in progress (ARCANE_DIMENSIONS.md): a new Arcane Dimensions game at its hub, its own start "
                  "map, with the latest release (1.80 patch 1) in an ad folder. Its maps play by its rules; the console "
                  "says what is missing."),
        command("Quoth: Play (Developer)", "vr_campaign_native quoth") // Quoth support (QUOTH.md)
            .help("Quoth's own maps (its start hub, e1m1quoth, kellbase1, its test maps) by Arcane Dimensions' rules, "
                  "with Quoth 2.2 in a quoth folder and Arcane Dimensions installed. The console says what is missing."),
        command("Quoth: Second Names and Spawners Test", "vr_ad_test 211")
            .help("Any map: an entity used by its second name (Quoth's targetname2), the map's monster spawner (kellbase1's "
                  "exit lock) and two grunts from a made one ahead of you. The console prints each check and a verdict."),
        command("AD and Quoth Variants: Armed Test", "vr_ad_test 219") // vr_humrepl_test.qc
            .help("In Arcane Dimensions' rules (an AD map, or e1m1 in its campaign): each AD and Quoth soldier variant made "
                  "ahead of you is its armed humanoid with its gun, health and recolour; one's death fires its target. The "
                  "console prints each check and a verdict."),
        command("AD and Quoth Variants: Map Census", "vr_ad_test 220")
            .help("This map's monsters, armed humanoids, variants replaced and variants left as AD made them, one line."),
        command("Armed Humanoids: Recolour Row", "vr_ad_test 221")
            .help("Five armed humanoids of the row in scratch1 (0 grunts, 1 enforcers, 2 knights, 3 death knights) ahead of "
                  "you, one per recolour: a shotgun (as it is), a rocket launcher, the thunderbolt, a flamethrower, a "
                  "poison sprayer (AD's guns with AD's data). vr_humlook_info prints the nearest one's look."),
        command("Armed Humanoids: AD Model Beside Its Row", "vr_ad_test 222") // vr_humrepl_test.qc
            .help("With AD's data: one of AD's remaining humanoid models (scratch1 the pair, 0-11: death knight, death "
                  "guard, Quoth's death guard, sergeant, fury, death lord, point knight, zombie knight, justice, centurion, "
                  "judicator, skull wizard) beside the armed row's model nearest its build, as still props: ours, both "
                  "overlaid, AD's, and the overlay side-on (ARMED_MONSTERS.md, \"Audit 2\")."),
        command("Quoth: Drive This Map's Flow", "vr_ad_test 212")
            .help("Plays the map's flow for you, a round a second: every trigger you could walk into touched, every monster "
                  "awake killed by you (god mode), so waves, spawners and counters run. On ne_marb, metmon, lpqsp1, "
                  "kellbase1 and e1m1quoth it ends when the last stage fires; elsewhere after 30 rounds."),
        adSpawnRow(310, command("Arcane Dimensions: Widowmaker Pickup Ahead", "vr_ad_test 5")) // AD support
            .help("In an Arcane Dimensions map: a Widowmaker pickup (AD's upgrade) appears ahead of you, to take with a "
                  "hand. Arcane Dimensions: Upgrades Report then says whether you have the upgrade."),
        adSpawnRow(309, command("Arcane Dimensions: Upgraded Weapons Ahead", "vr_ad_test 96")) // AD support
            .help("The Shadow Axe, the Widowmaker and the Plasma Gun pickups ahead of you, as the toolgun makes them: "
                  "drawn as their VR models (made from your AD's own view models)."),
        // flatparry2: the guard's free hand on the blade or shaft (vr_flat_parry_shaft_at), one weapon alone in the main hand.
        adSpawnRow(309, command("Arcane Dimensions: Fury's Sword Alone in Hand", "vr_ad_test 171"))
            .help("The death fury's sword in your main hand, the off hand emptied: to look at its parry guard (flat screen: "
                  "the right mouse button) and two-handed holds."),
        adSpawnRow(309, command("Arcane Dimensions: Judicator's Sword Alone in Hand", "vr_ad_test 172"))
            .help("The judicator's sword in your main hand, the off hand emptied: to look at its parry guard and two-handed holds."),
        adSpawnRow(309, command("Arcane Dimensions: Ogre Hammer Alone in Hand", "vr_ad_test 173"))
            .help("The hunter ogre's hammer in your main hand, the off hand emptied: to look at its parry guard and two-handed holds."),
        adSpawnRow(309, command("Arcane Dimensions: Ogre Mace Alone in Hand", "vr_ad_test 174"))
            .help("The hunter ogre's mace in your main hand, the off hand emptied: to look at its parry guard and two-handed holds."),
        adSpawnRow(309, command("Arcane Dimensions: Shadow Axe in Hand", "vr_ad_test 97")) // AD support
            .help("The Shadow Axe in your main hand, the Widowmaker and the Plasma Gun in the hip holsters."),
        adSpawnRow(310, command("Arcane Dimensions: Widowmaker in Hand", "vr_ad_test 98")) // AD support
            .help("The Widowmaker in your main hand, the Shadow Axe and the Plasma Gun in the hip holsters."),
        adSpawnRow(311, command("Arcane Dimensions: Plasma Gun in Hand", "vr_ad_test 99")) // AD support
            .help("The Plasma Gun in your main hand, the Shadow Axe and the Widowmaker in the hip holsters."),
        adSpawnRow(311, command("Arcane Dimensions: Plasma Gun Cell Test", "vr_ad_test 141")) // AD support
            .help("The Plasma Gun in your off hand, your main hand free: its cell's well on the gun's inner side is "
                  "found, the cell pops out sideways, and a cell from your pouch brought to the well goes in (adplasma: "
                  "lines in the console). Then eject it (B/Y) and reload it by hand."),
        adSpawnRow(311, command("Arcane Dimensions: Plasma Gun's First Ball", "developer 1; vr_ad_test 103")) // AD support
            .help("The toolgun's Plasma Gun laid ahead (AD's plasma gun model, not the Thunderbolt's), then a plasma ball "
                  "straight down onto the floor: nothing loads as it flies or hits (no \"late precache:\" line after "
                  "\"adplasmahit: fired\" in the console; developer 1 on). Then pick it up and fire: no hitch."),
        command("Arcane Dimensions: Upgraded Weapon Models", "vr_adweapon_models") // AD support
            .help("The Shadow Axe, Widowmaker and Plasma Gun as made from AD's models: each one's triangles and box, then "
                  "\"N made, M not made\" (not made: a stand-in drawn instead, a bug; without AD's data: none made)."),
        command("Arcane Dimensions and Dwell: Write Made Weapon Models", "vr_adweapon_models write") // Dwell support
            .help("As above, and each made model (AD's three, Dwell's three) written to the game folder as "
                  "made_<name>.mdl, for Misc/quakevr/check_mdl_holes.py and a look in a model viewer. Never share them: "
                  "they are made from the mods' own files."),
        adSpawnRow(310, command("Arcane Dimensions: Widowmaker Tube Test", "vr_ad_test 149")) // AD support
            .help("The Widowmaker in your off hand, empty, your main hand free: handfuls from your pouch brought to its "
                  "shell port (the receiver's inner side) fill its tube, then a held trigger fires it full auto for two "
                  "seconds (adwidow: lines in the console). Then load it and fire it yourself."),
        adSpawnRow(310, command("Arcane Dimensions: Widowmaker Barrels Info", "vr_ad_widowmaker_spin_info")) // AD support
            .help("Each hand's Widowmaker barrels: their turn, speed and the frames drawn, the trigger and the last shot, "
                  "the muzzle (the top barrel's front) in the world."),
        adSpawnRow(310, row(opt::vr_ad_widowmaker_spin_at)) // AD support
            .help("Debug: the Widowmakers in the hands drawn with their barrels turned this far (for pictures); -1 as "
                  "they are, turning with the trigger."),
        adSpawnRow(309, command("Arcane Dimensions: Shadow Axe Rules Test", "vr_ad_test 140")) // AD support
            .help("Three AD zombies and an AD knight ahead; two seconds on, AD's Shadow Axe rules are checked through your "
                  "axe's own blows: a zombie in pain gibbed for good, the knight's long pain, a downed zombie chopped by a "
                  "swing, a trigger's upgrade_axe key, the blow's 35. The console prints each (adshadowaxe:). Then the "
                  "Shadow Axe stays in your main hand and one zombie is left: knock it down and chop it."),
        adSpawnRow(307,
                   command("Arcane Dimensions: Health Vials Test",
                           "vr_ad_test 142; wait; vr_ad_test 143; vr_physics_spawn item_healthvial 64 -24; vr_physics_spawn item_healthgem 64 24")) // AD support
            .help("A health vial and a gem are force-grabbed into your main hand and put in the shoulder holster (each "
                  "heals 2-5), and AD's own vial's heal is checked (it once left you at 0 health, unable to act); "
                  "adhealth: lines in the console. Then a shotgun in your main hand and two vials ahead: force grab "
                  "them, and shoot and jump."),
        adSpawnRow(300,
                   command("Arcane Dimensions: Artifacts Ahead",
                           "vr_physics_spawn item_artifact_jumpboots 64 -48; vr_physics_spawn item_artifact_blastbelt 64 0; vr_physics_spawn item_artifact_sharp_shooter 64 48; vr_physics_spawn item_artifact_lavashield 112 -24; vr_physics_spawn item_artifact_airtank 112 24")) // AD support
            .help("Any map, with Arcane Dimensions' data installed: its Jump Boots, Blast Belt, Sharp Shooter, Lava Shield "
                  "and Air Tank ahead of you, to walk into (the wrist gadget shows each one held and the soonest one's "
                  "seconds left)."),
        command("Arcane Dimensions: Screen Tint Report", "vr_ad_tint_info")
            .help("vr_ad_tint_info: the screen tint Arcane Dimensions asks for now (its colour, density, a tint or a "
                  "camera's fade), the one drawn (eased), Screen Tints, the whole colour shift's alpha."),
        command("Arcane Dimensions: Status", "vr_ad_info")
            .help("vr_ad_info: AD's data (the latest release, another version refused), whether this map plays by AD's "
                  "rules and why (the campaign, or the signals found), how many of its entities spawned with AD's code."),
        header("Monsters in the Map"),
        command("Whole-Map Monsters: Report", "vr_test_monsters 1")
            .help("Count this map's monsters: live, awake (hunting someone), dead, waiting for their trigger (one "
                  "monsterstest: line)."),
        command("Whole-Map Monsters: Bring In the Waiting", "vr_test_monsters 4")
            .help("Every monster still waiting for its trigger (the official campaigns' deferred monsters) comes in at "
                  "once: the map's full count. Reload afterward."),
        command("Whole-Map Monsters: Wake All", "vr_test_monsters 2")
            .help("Every live monster of the map hunts you at once, as if it had seen you: the full count's AI "
                  "(the benchmarks' mg3_*_awake). Reload afterward."),
        command("Whole-Map Monsters: Kill All", "vr_test_monsters 3")
            .help("Every live monster of the map dies at once (just enough damage: deaths, corpses and as many ragdolls "
                  "as Most Ragdolls allows (vr_ragdoll_max). The benchmarks' mg3_*_kill. Reload afterward."),
        command("Hit Probe: Nearest Monster", "vr_test_monsters 5")
            .help("Level shots (precise hits) at the nearest live monster every 8 units from below its box to 160 above "
                  "it: the heights from its origin that hit it (one hitprobe: line). A tall model's parts out of reach "
                  "show as gaps."),
        header("Spawn and Behaviour Pages"),
        open("Ragdoll Behaviours", pageIndex(pageRagdollTests))
            .help("Each active-ragdoll behaviour set going on the nearest grunt, enforcer, knight, death knight, ogre or "
                  "zombie: deaths by where struck, stumble, wound, crawl, lost limbs, swim, flail, walls, ledges, flinches, "
                  "staggers, throws, get-ups; the console says whether each began."),
        open("Dawn of the Machine Bestiary", pageIndex(pageMg3BestiaryTests))
            .help("Dawn of the Machine's monsters in any campaign with its data: the orb, ..."),
        open("Dawn of the Machine Weapons", pageIndex(pageMg3WeaponTests))
            .help("The Super Axe (any campaign with the Dawn of the Machine data), the axe buttons, the laser cannon, the bloody shotguns."),
        open("Dawn of the Machine Monsters", pageIndex(pageMg3MonsterTests))
            .help("The infected (any campaign) and Dawn of the Machine's own monsters (with its data): spawns and checks."),
        open("Arcane Dimensions Monsters", pageIndex(pageAdMonsterTests)) // AD support
            .help("Arcane Dimensions' monsters with Quake VR's treatment (ragdolls, beheading, limbs, knockdowns): "
                  "spawns ahead and reports, in an AD map."),
        open("Spawn Pickup Weapons", pageIndex(pageSpawnWeapons)).help("Spawn a physical pickup ahead of you, ready to grab and use."),
        header("Physics Stress"),
        row(opt::vr_test_pile_count),
        row(opt::vr_test_pile_crates),
        command("Pile of Rocks", "vr_physics_bigpile rocks")
            .help("vr_physics_bigpile rocks: Pile Size rocks 96 units ahead of you, in leaning columns that topple into "
                  "one pile (Physics on Threads at work while they fall). Clear the Piles takes them away."),
        command("Pile of Bricks", "vr_physics_bigpile bricks").help("vr_physics_bigpile bricks: the same, of bricks."),
        command("Wall of Crates", "vr_physics_bigpile crates")
            .help("vr_physics_bigpile crates: Crates in the Wall small crates stacked into walls facing you: push, "
                  "shoot or blow them up."),
        command("Mixed Pile", "vr_physics_bigpile mixed")
            .help("vr_physics_bigpile mixed: Pile Size props, rocks and bricks, with every fourth column small crates."),
        command("Water: Floaters and Thrown Hits Test", "vr_box3d_water_test")
            .help("vr_box3d_water_test (map vrliquidtest, vr_geomod 1): crates dropped and thrown into a pool float and "
                  "bob near you, rest asleep far from you, wake when you come near, when touched and when the floods "
                  "change; a thrown axe and crate hurt a grunt on land and one standing in water. Console verdict."),
        command("Props Asleep in the Air", "vr_physics_unsupported")
            .help("vr_physics_unsupported: lists the props asleep with nothing under them (none should be), and how many "
                  "are awake."),
        command("Props Asleep in the Air Test", "vr_box3d_float_test")
            .help("vr_box3d_float_test (map vrteleporters): a crate made asleep in the air falls; a stack's upper crate "
                  "falls when the lower one goes or is moved; a stack left alone stays asleep. On any other map: no prop "
                  "is asleep with nothing under it. Console verdict."),
        command("Clear the Piles", "vr_physics_clearpiles")
            .help("vr_physics_clearpiles: every prop these put there taken away, and every broken crate's pieces."),
        command("Physics Step Time", "vr_physics_steptime")
            .help("vr_physics_steptime: Box3D's step time a frame since the last time (average, median, 95th and 99th "
                  "percentiles, worst, ms), the awake bodies and its threads. Run it, make a pile, play, run it again "
                  "(Profiling and Memory: Physics Threads, Physics Step Time by Awake Bodies)."),
        command("Explosion Debris Ahead", "vr_explosion_debris_test")
            .help("vr_explosion_debris_test: an explosion's look and its chunks (the server's Box3D props) 64 units ahead, "
                  "no blast. Then Explosion Debris List."),
        command("Explosion Debris List", "vr_explosion_debris_list")
            .help("vr_explosion_debris_list: each chunk: its entity, place, speed, resting (asleep) or moving and on what "
                  "(the world, a lift), age, time left, fade. vr_explosion_debris_stats the counts; "
                  "vr_explosion_debris_launch <x y z> <vx vy vz> [size] [life] one chunk where you say."),
        header("Spatial Audio"),
        command("Spatial Audio Info", "vr_snd_info")
            .help("vr_snd_info: Steam Audio loaded or not, the voices, the scene (triangles, doors and lifts), the "
                  "simulations' times, where the listener is."),
        command("32 Sounds Around You", "vr_snd_bench_spawn 32")
            .help("vr_snd_bench_spawn: 32 looping sounds in a ring round you (till the map changes): a load for the "
                  "profiler's sound line, with Spatial Audio on and off."),
        command("Voice Transform Test", "vr_voice_test")
            .help("vr_voice_test: the feminine voice's transform (Player Appearance > Voice) on a synthetic vowel (its "
                  "pitch moved by Voice Pitch within 2%, its length kept, no clipping, its formants raised) and on each "
                  "of the player's voice sounds, with the time each took."),
        command("Export Voice Samples", "vr_voice_export voice_samples")
            .help("vr_voice_export <dir>: five of the player's voice sounds before and after as WAV files, and two "
                  "spectrograms (before above, after below), into voice_samples in the game folder. vr_voice_info: the "
                  "sounds transformed as they loaded and the time it took."),
        command("Five Explosions at Once", "vr_snd_burst weapons/r_exp3.wav 5")
            .help("vr_snd_burst: five rocket explosions at once 2.5 m ahead of you (as explosive boxes blowing up together): "
                  "with the limiter on (Sound, Advanced: Mix Limiter) a loud bang, off a crackle; Record the Mix and "
                  "Spatial Audio Info tell how far over full scale it went."),
        command("Your Shotgun's Report", "vr_snd_play_own weapons/guncock.wav")
            .help("vr_snd_play_own <sample> [channel] [volume]: the shotgun's shot on your gun's channel, as firing plays it "
                  "(from the main hand's muzzle in VR, with its gunfire layers), without a shot. Against Sound > Walls and Rooms: "
                  "Your Sounds' Reverb; with Record the Mix (ROUND26.md, \"muffled\")."),
        command("A Sound 45 Degrees Right", "vr_snd_play_dir misc/r_tele1.wav 45")
            .help("vr_snd_play_dir <sample> <azimuth> [elevation] [metres]: a sound from that direction of your head, 2 m "
                  "away (here the teleport's, 45 degrees right). With Record the Mix: its left/right balance (archive/ROUND21.md, "
                  "HRTF balance)."),
        command("A Sound 45 Degrees Left", "vr_snd_play_dir misc/r_tele1.wav -45")
            .help("vr_snd_play_dir: the same sound 45 degrees left: it should sound as far to the left as the other did to "
                  "the right."),
        command("A 22 kHz Sound Behind You", "vr_snd_play_dir vr/torch_out.wav 180")
            .help("vr_snd_play_dir: the torch going out (a 22 kHz sound, with highs) behind your head. With Sound > "
                  "Full-Band Sound on it should sound behind, and duller than ahead; off (Quake's 11 kHz low-pass) it "
                  "loses the highs that tell (archive/ROUND21.md, \"Full-band sound\")."),
        command("A 22 kHz Sound Ahead", "vr_snd_play_dir vr/torch_out.wav 0")
            .help("vr_snd_play_dir: the same sound straight ahead, to compare."),
        header("Ahead of You"),
        adSpawnChoices(
            cycle("Thing",
                  vr_test_spawn, // AD support
                                 // clang-format off
            {{0.f, "Grunt"}, {1.f, "Ogre"}, {2.f, "Zombie"}, {3.f, "Shambler"}, {4.f, "Scrag"}, {5.f, "Knight"},
             {6.f, "Hell Knight"}, {7.f, "Dog"}, {8.f, "Enforcer"}, {9.f, "Fiend"}, {10.f, "Vore"}, {11.f, "Spawn"},
             {12.f, "Gremlin"}, {13.f, "Centroid"}, {14.f, "Mummy"}, {15.f, "Phantom Swordsman"}, {16.f, "Wrath"},
             {17.f, "Overlord"}, {18.f, "Guardian"}, {19.f, "Dragon"}, {20.f, "Marksman Ogre"},
             {30.f, "Infected Grunt"}, {31.f, "Infected Knight"}, {32.f, "Infected Enforcer"}, {33.f, "Infected Death Knight"},
             {34.f, "Rocket Ogre"}, {35.f, "Demo Dog"}, {36.f, "Ranged Knight"}, {40.f, "Orb"}, {41.f, "Slime"}, {42.f, "Ghost"}, {43.f, "Sacrifice"}, {44.f, "Lava Man (Dawn of the Machine)"}, {45.f, "Super Shambler"},
             {60.f, "Shub-Niggurath (Free)"}, {61.f, "Shub Zombie"}, {62.f, "Shub's Eye"}, {63.f, "Shub's Seeker"},
             {50.f, "Chthon (Dawn of the Machine)"},
             {100.f, "Health Box"}, {101.f, "Shells Box"}, {102.f, "Explosive Box"},
             {103.f, "Small Explosive Box"}, {104.f, "Explosive Box (Never Blows Up)"}, {105.f, "Ogre's Head"},
             {106.f, "Gib"}, {107.f, "Small Crate"}, {108.f, "Large Crate"}, {109.f, "Two Crates Stacked"},
             {110.f, "Rocks and Bricks"}, {111.f, "Barrel"}, {112.f, "Barrel Lying"}, {113.f, "Silver Key"}})) // AD support
            // clang-format on
            .help("What Put It There puts ahead of you, facing you (or as Facing says). The mission packs' monsters need their game installed; Dawn "
                  "of the Machine's (its infected, which burst into zombies and fiends; its own monsters, the orb, the sacrifice: MG3's data, read in place)."),
        row(opt::vr_test_spawn_dist),
        row(opt::vr_test_spawn_facing),
        row(opt::vr_test_spawn_hold),
        row(opt::vr_test_spawn_dead),
        row(opt::vr_test_spawn_yaw),
        row(opt::vr_test_spawn_tilt),
        adSpawnRow(static_cast<int>(vr_test_spawn.value),
                   command("Put It There", "impulse 241").help("Puts the Thing ahead of you.")), // AD support
        command("Armour on Armed Grunts", "developer 1; vr_agarmor_test 1"),
        command("Armour on Beasts", "vr_agarmor_test 15")
            .help("vr_agarmor_test 15: a rottweiler, an ogre, a scrag and a fiend ahead: each kind's pieces, the client told, every "
                  "piece drawn and following the body, shots meeting the cuirass and the helmet, a hit stopped, a helmet broken, "
                  "the skill's roll, two killed (their corpses keep their pieces). Ends on \"beastarmour test: N passed, M failed\"."),
        command("Beasts' Shaped Armour: Look and Debris Check", "vr_beastarmour_lookcheck")
            .help("vr_beastarmour_lookcheck (a map loaded): every beast armour piece armour.txt shapes (\"#tweak\") against its .mdl: the same "
                  "skins and normal map, texture places and shader values (retro textures included); and each piece's debris model (shaped as "
                  "worn), its box the worn piece's. Ends on \"beastlook: N passed, M failed\"."),
        command("Beasts Drawn Smoothly (Slow Motion)", "vr_agarmor_test 21")
            .help("vr_agarmor_test 21: one armoured beast at a time ahead (a rottweiler's leap, run and shoved roll, a scrag, an ogre "
                  "running and swinging its chainsaw, a bare shambler), at a quarter speed then full: watched frame by frame "
                  "(vr_drawnlerp_watch; vr_drawnlerp_log 1 prints each frame), no frame drawn still or jumping, the armour on the drawn "
                  "body: its points within 0.05 units of the shape the shader drew; and shots at each drawn piece's middle every frame "
                  "strike that piece on the server (vr_drawnhits_check; Shots Meet The Drawn Body in Debug > Reports). Ends on "
                  "\"doglerp test: N passed, M failed\"."),
        command("Beast Armour On The Drawn Body: Cost (Ten Ogres)", "vr_agarmor_test 23")
            .help("vr_agarmor_test 23: ten ogres in full armour running at you, 288 frames measured: the console's \"animsmooth: drawn "
                  "points\" line is the time the armour spends reading the drawn body (Beast Armour On The Drawn Body in Debug > "
                  "Reports). Ends on \"armourcost: N passed, M failed\"."),
        command("Beast Armour in Multiplayer: Armoured Ogre and Scrag", "vr_agarmor_test 25")
            .help("vr_agarmor_test 25 (the host or a single game): an ogre and a scrag ahead of you in full yellow armour, calm. Join with a "
                  "second game: it should draw every piece, the leather and the wear as here (Beast Armour Drawn Here on each)."),
        command("Beast Armour in Multiplayer: Break a Part of Each", "vr_agarmor_test 26")
            .help("vr_agarmor_test 26 (after 25): the ogre's left shin and the scrag's third tail segment broken off (their debris), the "
                  "ogre's breastplate worn to two thirds. A remote client drops the same pieces and shows the debris and the wear."),
        command("Beast Armour Drawn Here", "vr_beastarmour_drawn")
            .help("vr_beastarmour_drawn: each armoured beast this game drew last frame: the pieces it was told (the mask), the pieces and "
                  "parts drawn and at which wear, its leather, and the broken pieces' debris in view; \"client-body\" where the body is this "
                  "game's own drawing of a remote server's beast (multiplayer), \"server-body\" a listen host's or a single game's."),
        command("Armour Studio: ImGui Window Test (Flat Screen)", "vr_armourstudio_window test")
            .help("vr_armourstudio_window test: the Armour Studio's ImGui window opened, its Start, a value's + step, Save, Reset Part and Reload the File clicked with a mock mouse (the grunt's bracer), a change made the menu's way shown on the window, Stop, Escape closes it. In a headset: the window refuses to open. Ends on \"armourwin: N passed, M failed\". It writes quakevr/data/armour_wintest.txt."),
        command("Armour Studio: Window Handle (Gizmo) Test (Flat Screen)", "vr_armourstudio_gizmo_test")
            .help("vr_armourstudio_gizmo_test: the Armour Studio's ImGui window and its handle on the part, dragged with a mock mouse: the grunt's cuirass moved 2 units along its forward arrow (then undone), turned 30 degrees round its up ring (yaw), sized 1.25x along its forward arm, scaled 1.5x by its centre; a rottweiler's piece moved along its up arrow. Each drag the values it should make and one undo step. Ends on \"armourgizmo: N passed, M failed\". It writes quakevr/data/armour_gizmotest.txt."),
        command("Armour Studio: Your Clone's Armour Test", "vr_armourstudio_clone_test")
            .help("vr_armourstudio_clone_test (a fresh game, no armour on you): Kind = Player shown (flat screen: the ImGui window; in a headset: the menu's page), your body and its mirror image wear the studio's armour, each tier, then the build switched while shown (2 to 1, 3 and 2 again); none again once the kind is another. Ends on \"armourclone: N passed, M failed\"."),
        command("Rig Studio: Dazzle Shield Keys Test", "vr_rigstudio_test_dazzle")
            .help("vr_rigstudio_test_dazzle (a level loaded; flat screen or headset, nothing opens): a frozen shotgun grunt shielding its eyes, its Dazzle Shield keys zero; each key part (Hand Place, Gun Place, Elbow, Forearm Twist, Hand Turn, Gun Turn, Extra IK Stretch) moves the shield by exactly what it says; each class its own key, the classes held alike sharing one; two revolvers their own; the weapons changed leave the keys alone; the keys put back after. Ends on 'rigstudio_dazzle: N passed, M failed'."),
        command("Rig Studio: Posing Helpers Test", "vr_rigstudio_test_qol")
            .help("vr_rigstudio_test_qol (the studio open on a shotgun grunt, flat screen: vr_rigstudio monster_vr_grunt 4): the Pose Keys overlay on the drawn arms; G X X 2.5 moves the key 2.5 forward (undo, redo), G Z 3 Esc changes nothing; R Z Z 20 turns the weapon 20 degrees; a nudge; the key steps; a snapshot saved, restored, undone; the shipped key's ghost and A/B; a key pushed out of reach listed in Problems and Auto-Fixed (one undo step); ortho, the part framed; Class Pistol equips the nail pistol and back; the Compare grid and a scan of the rifle's keys; Go on a row. Ends on 'rigstudio_qol: N passed, M failed'."),
        command("Rig Studio: Scan and Compare Humanoids Gone Test", "vr_rigstudio_test_grid")
            .help("vr_rigstudio_test_grid (the studio open on a shotgun grunt, flat screen: vr_rigstudio monster_vr_grunt 4): the humanoids a scan and the Compare window stand beside the subject are counted gone after a scan's end, a cancelled Scan This Humanoid, the Compare window closed, a save (none of them in it), that save loaded, a map change and the studio closed. Ends on 'rigstudio_grid: N passed, M failed'."),
        command("Rig Studio: Off-Hand Grip Test", "vr_rigstudio_test_grip")
            .help("vr_rigstudio_test_grip (the studio open on a grunt, flat screen: vr_rigstudio monster_vr_grunt 4): the grunt armed with a weapon that has two two-handed hotspots; Auto holds the first; grip 2 picked puts the off hand on the second, the key's own grip offset kept and the second's starting at zero; an edit there is the second's own; a pick the weapon lacks falls back to Auto and says so; a pose's own pick; two undo steps put it all back. Your picks are put back at the end. Ends on 'rigstudio_grip: N passed, M failed'."),
        command("Rig Studio: Copy Pose Test", "vr_rigstudio_test_copy")
            .help("vr_rigstudio_test_copy (the studio open on a shotgun grunt, flat screen: vr_rigstudio monster_vr_grunt 4): the Copy Pose window's copies: the Ready pose from Axe to Sword (one undo step; the grunt holds a hammer in two hands unless its Weapon Hold says one), to every one-handed melee class, a tuned key kept unless Replace is ticked, only the torso, a strike with its in-between key, mirrored fists, Ctrl+C and Ctrl+V; then the grunt's aimed rifle to every other humanoid by eye (measured against the old fit), Discard, Apply and undo, no humanoid left behind. Your keys are put back at the end. Ends on 'rigstudio_copy: N passed, M failed'."),
        command("Rig Studio: Problems Triage and Auto-Fix Test", "vr_rigstudio_test_autofix")
            .help("vr_rigstudio_test_autofix (the studio open on a shotgun grunt, flat screen: vr_rigstudio monster_vr_grunt 4): the Problems window's triage (Cast only on the death knight, the shared Pickup and the gun categories on the rifle's key one row each, a small problem hidden, a let go listed apart, the stances first); Auto-Fix of a key 30 forward (in reach in one or two rounds, one undo step) and of the off hand 14 off its grip (by its Grip Place, the gun left where it was; one undo step); Fix All Big in View on two keys: a preview (keys put back), Apply (both fixed, one undo step), Undo; what counts as worse (a listed measure larger than before, a new issue, a hand let go), a hand too near its shoulder moved out from it, and a fix whose moves go the wrong way put back with the key as it was. Ends on 'rigstudio_autofix: N passed, M failed'."),
        command("Rig Studio: Off-Hand Offset Far Off Test", "vr_rigstudio_test_solve")
            .help("vr_rigstudio_test_solve (the studio open on a shotgun grunt, flat screen: vr_rigstudio monster_vr_grunt 4): a grip offset 26 forward "
                  "is listed as 'off-hand offset far off', not as a reach or a let go, and its Reset puts the hand back on its grip in one undo step; "
                  "another hotspot in reach is offered, by a trial solve, and its pick solves it as tried; a hotspot that would slide as well is "
                  "not offered (picked all the same, it slides as tried); three drags of the grip handle against the arm's reach no longer add to the key (the old way "
                  "is run first: it adds 24), and a drag in reach moves the key exactly. Ends 'rigstudio_solve: N passed, M failed'."),
        command("Rig Studio: Problems by Cause Test", "vr_rigstudio_test_causes")
            .help("vr_rigstudio_test_causes: a Problems row names its reach by its cause (past the arm at full IK stretch, kept out of the torso, "
                  "held by the shoulder's limit, too near the shoulder, only at a moment of a moving pose) with the button that solves it; "
                  "rows too small to see are not counted unless Cosmetic is ticked. Ends 'rigstudio_causes: N passed, M failed'."),
        command("Armed Humanoids: Sword, Axe, Hammer Keys Test", "vr_agrunt_pose_split_test")
            .help("vr_agrunt_pose_split_test (any level): on the pose keys in effect, Sword, Axe and Hammer read what One-Handed Melee read before they were "
                  "split wherever they have no key of their own, and a key of their own (a shipped or archived row) is drawn as its row says "
                  "(every kind, pose and phase: the keys the game adds, their times, the Pickup and Cast overrides, the IK stretch), then the edits: a "
                  "Ready key kept as it reads moves nothing, one part edited leaves the rest and the other classes alone, a Ready copied to another class is the "
                  "same drawn hand and blade, an old One-Handed Melee key still moves every class without its own. The keys are put back. Ends 'agpose_split: N passed, M failed'."),
        command("Rig Studio: Class Picker Test", "vr_rigstudio_test_classes")
            .help("vr_rigstudio_test_classes [kind] (the studio open, flat screen: vr_rigstudio monster_vr_grunt 4): every armed kind's every Class picker entry (Pole Weapon (Spear) among them) gives the subject its weapon and QC poses it in that class, or the kind holds no weapon of the class (said). Ends on 'rigstudio_classes: N passed, M failed'."),
        command("Rig Studio: Every Weapon's Dazzle Shield", "vr_rigstudio_test_dazzlesweep")
            .help("vr_rigstudio_test_dazzlesweep [zero] [shots] [clips] [kind N] [set S] [most N] [stretch X] [nudge <class>] [noaim] (a level loaded; flat screen or headset): each armed humanoid kind shielding its eyes with every weapon it may hold, one and two: its gun aimed at you (within 5 degrees), its forearm and hand where its Dazzle Shield key's first weapon put them, its weapons clear of its head; then the class isolation (a melee key moves a sword's hand alone, a pistol key a revolver's gun alone). Ends on 'dazzlesweep: N passed, M failed'."),
        toggle("Dazzle Shield: Weapons Out of Its Head", vr_agrunt_dazzle_clear)
            .help("vr_agrunt_dazzle_clear: a humanoid shielding its eyes keeps its weapons' drawn surfaces out of its drawn head (its hand "
                  "turned at the wrist, the gun hand's forearm slid if that is not enough; the shielding forearm stays). Off: as the server "
                  "aims them (the sweep above prints both: \"dazzle5 clear: mesh ... uncorrected ...\")."),
        command("Armour Studio: Every Subject Test", "vr_armourstudio_spawn_test")
            .help("vr_armourstudio_spawn_test (in a map): every Armour Studio subject picked in turn and put ahead of you, each made with its kind's model (AD's death guard and crossbow knight too while AD's data is loaded; without it, not made and said so). Ends on \"armourspawn: N passed, M failed\"."),
        command("Armour Tweaks: Data File Test", "vr_armour_test")
            .help("vr_armour_test: armour.txt's tweaks on the grunt: a bracer override moves those plates alone (the right mirrored), a sleeve's stand-off, rows; saved and read back, edited on disk and read again by the watcher, kept over a map change (it reloads this map), then the shipped file again. Ends on \"armourtest: N passed, M failed\". It writes quakevr/data/armour_test.txt."),
        command("Armour Plates: Pop-through Check", "vr_agarmor_pop_check")
            .help("The body against the plates on every wearer and your own: poses with bent elbows and knees, each part of the armour worn alone; by region, plates off their neighbours. The console has the numbers; vr_pp_test 14 the same in live poses."),
        command("Armour Plates: Broken Halves Check", "vr_agarmor_split_check")
            .help("Every wearer's and your own pieces split in two either way (vr_agarmor_split_<kind> 0 and 1), as their half models have them: each half closed, no face turned in, one island, no plate torn, no new sliver (vr_agarmor_split_check [model] [1: every line]; ends on \"agarmor split check: N passed, M failed\")."),
        command("Armour Plates: Halves and Elbows Sheet", "vr_pp_test 17")
            .help("Screenshots: each armed kind's broken halves laid out (vr_agarmor_split), from the front and behind; then the enforcer's and the grunt's elbows from each side, at rest and bent (vr_agarmor_bend 100). Ends on \"ppshot: done\"."),
        command("Armour Plates: Generator Check", "vr_agarmor_look_check")
            .help("Every wearer and body build: the same seed the same plates, triangles within the budget; the tiers' hues apart (vr_agarmor_look_check; ends on \"agarmor look: N passed, M failed\"). vr_agarmor_seed 1; vr_agarmor_rebuild shows other plates."),
        command("Death Knight's Gun and Casts", "vr_agtune_test 3")
            .help("vr_agtune_test 3 (vrtesthall): an armed death knight with a shotgun hunts you for two minutes of game "
                  "time: his casts against his gun's attacks at Gun Cast Cooldown, printed at the end."),
        command("Armed Humanoid Tuning", "vr_agtune_test 1")
            .help("vr_agtune_test 1 (vrtesthall): the Plasma Gun's fire interval as yours, the super shotgun's reload "
                  "(vr_agrunt_reload_ssg), the Movement / Backpedal / Strafe Speed sliders, a slowed swing's weapon "
                  "steady with its parry dropped, an armed death knight's full fireball sweep. vr_agtune_test 2 on a "
                  "loaded map: its armed humanoids' armour share by the skill."),
        command("Worn Backpacks", "developer 1; vr_wornpack_test 1")
            .help("Armed grunts ahead, packs on those with guns, none on a sword's or fists': shots, blows, knockdowns, "
                  "landings, deaths (vr_wornpack_test 1; 11 knights, 21 death knights; ends on \"wornpack: N passed, M failed\")."),
        command("Grunts Wearing Packs There", "vr_wornpack_test 2")
            .help("Three armed grunts ahead wearing packs: back on, side on and knocked down (vr_wornpack_test 2)."),
        command("Knights Wearing Packs There", "vr_wornpack_test 12")
            .help("Three knights with guns ahead wearing packs: back on, side on and knocked down (vr_wornpack_test 12)."),
        command("Death Knights Wearing Packs There", "vr_wornpack_test 22")
            .help("Three death knights with guns ahead wearing packs: back on, side on and knocked down (vr_wornpack_test 22)."),
        command("Worn Backpacks: Pulling Lifts", "developer 1; vr_wornpack_test 3")
            .help("A grunt held by its pack lifted by a strong pull (not a gentle one), carried and thrown with the pack on "
                  "its chest; a knocked-down one dragged, then lifted; hits and the force grab still take packs off "
                  "(vr_wornpack_test 3; 13 knights, 23 death knights, 33 enforcers; ends on \"wornpull: N passed, M failed\")."),
        command("Enforcer's Lift Zone", "developer 1; vr_wornpack_test 5")
            .help("An enforcer has a lift zone on the pack in its model, whatever it holds; nothing takes "
                  "it off; its own loot drops (vr_wornpack_test 5; ends on \"wornpack: N passed, M failed\")."),
        command("Removed With Its Pack and Tank", "developer 1; vr_rag1108_test 1")
            .help("Three armed grunts ahead: one removed by the toolgun's remover, one killed and cleaned up, one removed "
                  "raw: their packs, weapons and back tanks go with them, none torn off later (vr_rag1108_test 1)."),
        command("Back Tanks Beside the Packs", "vr_rag1108_test 2")
            .help("A grunt, a knight, a death knight and an enforcer with flamethrowers and a grunt with a poison sprayer, "
                  "their backs to you: each tank to the right of the pack, off it (vr_rag1108_test 2)."),
        command("The Gib Rule on Corpses", "developer 1; vr_rag1108_test 3")
            .help("Corpses ahead: small hits wear one out but never gib it; a solid hit then does; one big hit gibs a "
                  "fresh one; blasts by its pool (vr_rag1108_test 3; vr_corpse_gib_overkill, _hit_min)."),
        command("Shoves While Getting Up", "developer 1; vr_rag1108_test 4")
            .help("A grunt knocked down and shoved as it rises: back down; again late in the rise with one hand: a "
                  "balance step or down; one rising the old way: down again (vr_rag1108_test 4; vr_knockdown_getup_shove)."),
        command("Your Armour Plates: the Test", "vr_pp_test 1")
            .help("vr_pp_test 1 (no god): the pieces against the armour for each tier, hits from each side, a shard, new armour and "
                  "an upgrade through the morph, the damage the same on and off, the helmet from the eyes. Ends on \"pptest: N passed, M failed\". "
                  "vr_player_plates_info prints what's drawn."),
        command("Your Armour Plates: Which Model", "vr_player_plates_model_check; vr_player_plates_model_check end")
            .help("Whether your plates are drawn as your body's own armour model (\"<body>#armor\"), not another model "
                  "(after a campaign switch they once were a gib or a door). Wear armour first. Prints \"ppmodel: ok|FAIL ...\"."),
        command("Your Armour Plates: Full", "vr_pp_test 5")
            .help("Red armour at its most (vr_pp_test 5): every plate. See it in a mirror: a Body page's clone, or vr_mock_camera."),
        command("Your Armour Plates: Half", "vr_pp_test 6")
            .help("Red armour at half (vr_pp_test 6): five pieces, restored in order or shed by a hit."),
        command("Your Armour Plates: Torso Only", "vr_pp_test 7").help("Red armour at 1 (vr_pp_test 7): the cuirass alone."),
        command("Armoured Beasts There", "vr_agarmor_test 16")
            .help("A rottweiler (green), an ogre (yellow), a scrag (red) and a fiend (yellow) ahead in full armour, calm (you are "
                  "notarget; vr_agarmor_test 16). 17-20: one of them close, three quarters on."),
        command("Armoured Enforcers There", "vr_agarmor_test 3")
            .help("Three armed enforcers ahead in full green, yellow and red armour (vr_agarmor_test 3)."),
        command("Armour Damage Marks There", "vr_agarmor_test 4")
            .help("Three armed grunts ahead in full yellow armour: every piece whole, at two thirds and at a third of its "
                  "pool (the dented, then battered and scorched skins; vr_agarmor_test 4). vr_agarmor_wear 1 / 2 draws "
                  "every piece so."),
        command("Helmets There: Grunt and Enforcer", "vr_agarmor_test 6")
            .help("An armed grunt and an armed enforcer close ahead in full yellow armour, facing you, standing still "
                  "(vr_agarmor_test 6): the helmets' fit up close. vr_agarmor_headcam 1-4 (the mock headset) puts the "
                  "eyes on their heads: front, side, three-quarter, behind."),
        command("Helmets Alone There: Knight and Death Knight", "vr_agarmor_test 14")
            .help("A knight and a death knight close ahead in yellow helmets and nothing else (vr_agarmor_test 14): the "
                  "fit from every side. vr_agarmor_headcam <1 front | 2 side | 3 three-quarter | 4 behind> 18 1 (the mock "
                  "headset) puts the screenshot's eye on the death knight."),
        command("Helmets There: Knight and Death Knight", "vr_agarmor_test 8")
            .help("An armed knight and an armed death knight close ahead in full yellow armour, facing you "
                  "(vr_agarmor_test 8): the helmets' fit up close. vr_agarmor_headcam <1-4> 26 1 (the mock headset) puts "
                  "the eyes on their heads: front, side, three-quarter, behind."),
        command("Enemy Weapon Drop Cap", "developer 1; vr_dropcap_test 1")
            .help("vr_dropcap_test 1: 60 grunts spawned ahead and killed one by one (vr_dropcap_test_n), the first one's "
                  "rifle taken into an empty hand, a chainsaw thrown up and three other weapons dropped: the burst rifles "
                  "and chainsaws lying about never pass Most Lying About (vr_enemy_weapon_drop_max), the held one, the "
                  "flying one and the others stay (dctest: lines, PASS or FAIL). vr_dropcap_test 2: the count lying about."),
        command("A Knight's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 5; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and a knight killed at the Distance ahead: he goes limp as "
                  "he falls (his sword dropped)."),
        command("An Ogre's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 1; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and an ogre killed at the Distance ahead: he goes limp as he falls (his chainsaw dropped)."),
        command("An Enforcer's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 8; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and an enforcer killed at the Distance ahead: he goes limp as he falls (his laser rifle dropped)."),
        command("A Death Knight's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 6; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and a death knight killed at the Distance ahead: he goes limp as he falls (his sword dropped)."),
        command("A Rottweiler's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 7; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and a rottweiler killed at the Distance ahead: it goes limp as it falls."),
        command("A Scrag's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 4; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and a scrag killed at the Distance ahead: he falls limp."),
        command("A Fiend's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 9; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and a fiend killed at the Distance ahead: it goes limp as it falls."),
        command("A Shambler's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 3; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and a shambler killed at the Distance ahead: he goes limp as he falls."),
        command("A Gremlin's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 12; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and a gremlin killed at the Distance ahead (Scourge of Armagon): it goes limp as it falls (a stolen gun dropped)."),
        command("A Vore's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 10; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and a vore killed at the Distance ahead: it goes limp as it falls."),
        command("A Centroid's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 13; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and a centroid killed at the Distance ahead (Scourge of Armagon): it goes limp as it falls."),
        command("A Grunt's Ragdoll There",
                "vr_ragdoll 1; vr_test_spawn 0; vr_test_spawn_dead 1; impulse 241; wait; wait; wait; wait; wait; vr_test_spawn_dead 0")
            .help("Ragdolls on (Gibs and Corpses > Ragdoll Settings) and a grunt killed at the Distance ahead: he goes limp as "
                  "he falls."),
        command("Go to a Crowbar on a Crate", "vr_crates_goto crowbar")
            .help("vr_crates_goto crowbar: you in front of the next crate with a crowbar lying on it (Crates: Crowbar on Crates)."),
        command("Go to the Next Crate", "vr_crates_goto")
            .help("vr_crates_goto [n]: you in front of the next of the crates placed in this map (or crate n), to look at it."),
        command("Crate Cover", "impulse 223")
            .help("impulse 223: a large crate just ahead to crouch behind, a small one at your right to hold up, and a "
                  "grunt beyond, facing you and not yet awake. Crouched behind the crate it shouldn't see you (it stays "
                  "asleep); standing up, or holding the small crate up, it should (Crates Hide You)."),
        command("Can the Grunt See You?", "impulse 224")
            .help("impulse 224: whether Crate Cover's grunt sees you now, how high your head is, and whether it woke."),
        command("Enemy Footsteps Walkabout", "vr_footstep_test 1")
            .help("vr_footstep_test 1 (load a map with room first; reload it to stop): each biped in turn walks, then runs, "
                  "ahead of you: listen for the steps on its feet, softer walking. The console's report at the end "
                  "(vr_footstep_report). vr_footstep_test 2: 32 grunts hunting you, for the nearest-win budget."),
        command("Shoot Yourself: Aimed", "developer 1; vr_selfshot_test 1")
            .help("vr_selfshot_test 1 (God mode off): your main hand shoots your off hand's palm, your off forearm and "
                  "your thigh, two nails into the forearm (one started inside it) and a flare into it (you catch fire): "
                  "each hits that part, hurts, buzzes the off hand and leaves its wound right there. Your head, the option "
                  "off and another player: never. In a headset it aims from wherever your hands are (hold the off hand out "
                  "ahead)."),
        command("Looping Sounds: Chainsaw Knight", "developer 1; god; notarget; vr_v1116_test 1")
            .help("vr_v1116_test 1 (a map with room ahead): a knight with a chainsaw ahead of you, five times: disarmed, "
                  "killed, gibbed, shoved down then killed, removed. Listen: its engine stops each time (a dropped one "
                  "runs on a few seconds, then stalls). vr_snd_loops lists the loops still playing."),
        command("Wet Check: Nothing Wet Near", "vr_drips_check wetcheck 0")
            .help("vr_drips_check: lists the things (monsters, bodies, gibs) the drips count as wet, and fails if any is: "
                  "near no water, none should be (no wet shine on them)."),
        command("Shoot Yourself: Ordinary Firing", "developer 1; vr_selfshot_test 2")
            .help("vr_selfshot_test 2: both hands fire a blast, a nail and a bolt's line from nine ordinary poses (dual, "
                  "arms crossed, cupped, pointing down, kicked up, from the hip, turned): none may hit you."),
        command("Player Disarm: Shots on Your Gun", "developer 1; vr_pd_test 1")
            .help("vr_pd_test 1 (God mode off): the shotgun in your main hand, a grunt's full blast across it (two jolts) "
                  "knocks it out: it drops to the floor with its clip; a blast across your body (nothing), an enforcer's "
                  "laser across the gun (the warning), a second (knocked out), the option off (never). In a headset, "
                  "hold your gun out ahead."),
        command("Player Disarm: The Rules, Blow by Blow", "developer 1; vr_pd_test 3")
            .help("vr_pd_test 3 (God mode off): the shotgun in your main hand, enemies' blows handed over as landed: "
                  "a blade on your weapon warns (your hand knocked aside, a buzz, a rattle), a second knocks it out, a "
                  "heavy one at once; an armed enemy's fist on your body warns; a bite or a blade on your body does "
                  "nothing; a heavy claw warns; the option off: nothing."),
        command("Deathmatch Rules: Weapons and Bots", "developer 1; vr_dm_test 1")
            .help("vr_dm_test 1, in a deathmatch with a bot (impulse 100): a weapon pickup the bot touches is gone and back "
                  "after its wait (deathmatch 1) or stays (deathmatch 2), the bot's let-go weapon removed; your shot "
                  "across the bot's weapon knocks it out (PvP), a monster's only with You Can Be Disarmed, the bot's "
                  "across yours knocks yours out."),
        command("Deathmatch: Parry a Bot's Swing", "developer 1; vr_dm_test 3")
            .help("vr_dm_test 3, in a deathmatch with a bot (impulse 100): the bot is held in front of you with a sword and "
                  "swings it, its hand across its front; hold your crowbar (given) upright on your left, across its way: "
                  "parried, no damage. vr_dm_test 2: the same with your crowbar at your side: the blow lands."),
        command("Deathmatch: A Bot Punches You", "developer 1; vr_dm_test 4")
            .help("vr_dm_test 4, in a deathmatch with a bot (impulse 100): the bot is held in front of you and punches you "
                  "with its empty off hand, its fist struck by the melee's sweep as a player's punch."),
        command("Deathmatch: A Bot Takes a Gun by Hand", "developer 1; vr_dm_test 5")
            .help("vr_dm_test 5, in a deathmatch with a bot (impulse 100): a nailgun is laid in front of the bot; its open "
                  "off hand goes to it and closes on it, the hand's touch takes it."),
        command("Deathmatch: A Bot Grabs Your Gun", "developer 1; vr_dm_test 6")
            .help("vr_dm_test 6, in a deathmatch with a bot (impulse 100), PvP disarms on for it: hold the shotgun given "
                  "into your main hand (grip held) still; the bot's off hand closes on it and pulls it away."),
        command("Deathmatch: Gib and Weapon Caps", "developer 1; vr_dm_test 7")
            .help("vr_dm_test 7, in a deathmatch with a bot (impulse 100): 8 gibs and 5 shotguns laid in front of you under "
                  "caps of 4 and 3 (vr_dm_gibs_max, vr_dm_weapons_max): out of deathmatch all stay; in it the oldest go."),
        command("Deathmatch: Respawn Beside a Taken Start", "developer 1; vr_dm_test 8")
            .help("vr_dm_test 8, in a deathmatch with a bot (impulse 100): you are put on the only start counted and the bot "
                  "respawned: it comes in beside the start, nobody telefragged."),
        command("Deathmatch: A Bot Parries a Bot", "developer 1; vr_dm_test 9")
            .help("vr_dm_test 9, in a deathmatch with two bots (impulse 100 twice): one bot swings its sword at the other "
                  "(a flat-screen player's overhead swing); the other raises its guard in time and parries it (its parry "
                  "chance 100), then with its chance 0 the blow lands."),
        command("Deathmatch: A Bot Dual Wields", "developer 1; vr_dm_test 10")
            .help("vr_dm_test 10, in a deathmatch with a bot (impulse 100): the bot is given a nailgun and a super nailgun "
                  "and held in front of you: its off hand takes the second gun and it fires both at you."),
        command("Co-op: A Bot Fights Beside You", "developer 1; vr_dm_test 11")
            .help("vr_dm_test 11, in a co-op game with a bot (Add Co-op Bot) on a map with grunts (e1m1): a grunt is "
                  "brought in front of the bot, which kills it and never takes a player for its enemy."),
        command("Player Disarm: Melee on Your Gun", "developer 1; vr_pd_test 2")
            .help("vr_pd_test 2 (God mode off): a grunt with a gun and an axe, then one with an axe alone, swing at you "
                  "holding the shotgun out, 4 blows each: every blow held back for your weapon near its way ends, the "
                  "landed ones hurt, and each roll on your weapon knocks it out (given back). Hold your gun out ahead."),
        command("Toolgun: Armed Humanoid Pairs", "developer 1; vr_toolgun_armed_pair_test")
            .help("vr_toolgun_armed_pair_test: the Armed Humanoid page's Left Hand choices and what the spawn tool makes "
                  "of them: a gun and an axe or a dagger, two guns, two blades; never a blade then a gun."),
        command("Projectiles Keep Your Motion", "developer 1; vr_projinherit_test 1")
            .help("vr_projinherit_test 1: fired strafing at 320 u/s, a nail and a rocket fly off the aim by their strafe share only, running along the aim adds their along share, a grenade keeps "
                  "its share of the strafe (Weapons > Aiming > Projectiles Keep Your Motion); then the main hand swung, "
                  "a grenade keeps its share of the swing, a rocket none. With the mock headset (in a headset: hold the "
                  "hand still, then swing it)."),
        command("Grenade Fuses", "developer 1; vr_grenfuse_test 1")
            .help("vr_grenfuse_test 1: a hand grenade armed ahead of you, your launcher's grenade and an ogre's (thrown away from you) go off one after another: each the same time after its arming (Grenade Fuse), each fizzing and ticking down to it; then a launcher's with Thrown Grenades Tick off, silent. You take no damage meanwhile."),
        command("Projectiles: Flat Turn", "developer 1; cl_yawspeed 1440; +right; vr_projinherit_test 2")
            .help("vr_projinherit_test 2, in flat-screen play: the view turns fast, the hands swinging round with it (made "
                  "up by the game, not a controller's): the hand reports no velocity and a grenade keeps none of it."),
        command("Crouch Shots", "developer 1; vr_crouch_test 12")
            .help("vr_crouch_test 12: a grunt put ahead of you fires 12 bullets at you as it aims them, then goes: whether "
                  "you are crouched (Player Hitbox > Crouching), your eyes' height, the aim's height over your feet and "
                  "the damage you took (crouchtest: line; God mode off). Try it crouched behind the 32-high cover in the "
                  "teleporter test map's crouching room: no damage."),
        command("Crouch Status", "vr_crouch_status")
            .help("Prints your eyes' height over your feet, your crouched box's height (0 standing) and whether you could "
                  "stand."),
        command("Lying Down Status", "vr_prone_status")
            .help("vr_prone_status: whether you lie down (vr_prone), your box's height, your eyes over your feet against "
                  "the limit you lie down under, your speed, on the ground, and whether a crouch fits (you could get up)."),
        command("Lie Down / Get Up (Flat-Screen)", "vr_prone_toggle")
            .help("vr_prone_toggle: flat-screen play's prone key (X). In a headset you lie down for real."),
        command("Flat Swap: Two-Handed Weapons", "vr_flatswap_test 1")
            .help("vr_flatswap_test 1 (-flatscreenmode only): every weapon held alone in the right hand, swapped with 3: the two-handed release, pass and attach, the weapon in the left hand after (flatswap_test: lines)."),
        command("Flat Swap: Props And Weapons", "vr_flatswap_test 2")
            .help("vr_flatswap_test 2 (-flatscreenmode only): a shotgun and a brick, two bricks, a brick and an empty hand, a brick in both, swapped with 3: each hand ends with what the other held (flatswap_test: lines)."),
        command("Flat Holster Number Keys", "vr_flatswap_test 6")
            .help("vr_flatswap_test 6 (-flatscreenmode only): the holsters' number keys pressed: 1/2 cycle each hand through the holsters and the empty hand, 4/5 holster, 6/7 drop, the rocket launcher's grip (flatswap_test: lines)."),
        command("Flat Items: Hold And Shoot", "vr_flatitems_test 1")
            .help("vr_flatitems_test 1 (-flatscreenmode only): armour, a key, the biosuit, a rune, shells and health each grabbed with E into the off hand, the shotgun fired through it (flatitems: lines)."),
        command("Flat Items: Walk Over", "vr_flatitems_test 2")
            .help("vr_flatitems_test 2 (-flatscreenmode only): each kind of pickup ahead of you, walked over: whether it is taken, and for armour whether the plates respond (flatitems: lines)."),
        command("Flat Gate", "vr_flatgate_test 1")
            .help("vr_flatgate_test 1 (-flatscreenmode only, on map vrteleporters): walks you through a straight gate and two turned ones: whether the pitch stays, the yaw turns by the gate alone, and you walk on the way you look (flatgate: lines)."),
        command("Flat Move: Speed", "vr_flatmove_test 1")
            .help("vr_flatmove_test 1 (-flatscreenmode only): run, or run crouched (Left Ctrl), and it prints your top level "
                  "speed once it has settled (flatmove: speed line). 2: how far half a second of swimming took you; 3: "
                  "waits until you climb out of the water onto dry ground, and whether the water jump lifted you."),
        command("Blood at Point Blank", "god; notarget; vr_flatblood_test 1")
            .help("vr_flatblood_test 1 (flat-screen or headset): a grunt, then a corpse, shot with the shotgun, super shotgun and "
                  "nailgun from 60, 30, 12 and 4 units: each shot's blood made and drawn, as at 60 (flatblood: lines)."),
        command("Blood Crouched Over a Corpse", "god; notarget; vr_flatblood_test 2")
            .help("vr_flatblood_test 2 (-flatscreenmode): crouched over a corpse, the shotgun down into it from 20, 12, 6 and 3 "
                  "units: every pellet's blood as from 60 (flatblood: lines). 3: and a screenshot of each shot's blood."),
        command("Blood Near the Eye: Pictures", "god; notarget; vr_flatblood_test 4")
            .help("vr_flatblood_test 4 (flat-screen or headset): a grunt shot with the shotgun from 60, 30, 12 and 4 units, a "
                  "screenshot of each shot's blood: the drops near the eye keep their shape (Retro Particle Detail), no flat squares."),
        command("Blood Fountain of a Limb Popped Close", "god; notarget; vr_flatblood_test 5")
            .help("vr_flatblood_test 5 (flat-screen or headset): crouched by a corpse 30, 12 and 4 units off a limb, keeping "
                  "still, the limb pops: its stump's fountain pours from the first frames (flatblood: lines; a screenshot of each)."),
        command("Flat Ladder", "map vrtutorial; wait60; vr_flatladder_test")
            .help("vr_flatladder_test (-flatscreenmode only; loads vrtutorial): its lesson 3 rung ladder walked into and "
                  "climbed over the top, backed onto from its top and climbed down, down looking down, pushed off with "
                  "jump; and a plain wall, single ledges and stairs walked into: no ladder (flatladder: lines and a verdict)."),
        command("Flat Lookout Ladder", "map vrstart; wait60; vr_flatladder_test")
            .help("vr_flatladder_test on vrstart (-flatscreenmode only): the lookout's ladder up and over, down from its "
                  "top, down looking down, pushed off: every hand hold on a rung, never the tower's beams behind it."),
        command("Flat Lookout Rope", "map vrstart; wait60; vr_lookout_test")
            .help("vr_lookout_test (-flatscreenmode only; loads vrstart): a toolgun rope under the lookout's beam hangs "
                  "from it to the ground; walked into, climbed, jumped off its top onto the deck (lookoutrope: verdict)."),
        command("Flat Ledges", "vr_flatmove_test 9")
            .help("vr_flatmove_test 9 (-flatscreenmode only, floating at the surface): the spots within 512 units where "
                  "Quake's jump out of the water lifts you, with the yaw that faces the ledge (flatmove: ledge lines)."),
        command("Flat Crouch Trace", "vr_flat_crouch_trace 90; +flatcrouch; wait40; -flatcrouch")
            .help("vr_flat_crouch_trace 90 (-flatscreenmode only): crouches 40 frames and stands, printing the view's and "
                  "the main hand's height each frame, then the biggest step either took against what Crouch Time and "
                  "Crouch Ease allow (flatcrouch: lines, PASS or FAIL)."),
        command("Flat Slide: Self-Test", "vr_flatslide_selftest")
            .help("vr_flatslide_selftest: the slide's step on made-up floors -- level friction, downhill up to the top speed, "
                  "uphill to a stop (flatslide_selftest: lines, a verdict)."),
        command("Flat Slide: Run And Slide", "+forward; vr_flatslide_test")
            .help("vr_flatslide_test (-flatscreenmode only, open level ground ahead, cl_alwaysrun 1): runs you forward, "
                  "crouches at full speed (a slide; the prone key mid-slide does nothing, its stamina in parts), lets go, "
                  "slides again and jumps in it (its first stamina part alone), then too tired crouches without a slide "
                  "(flatslide: lines, a verdict). Let go of +forward after (-forward)."),
        command("Flat Slide: Into A Crate", "vr_flatslide_hit_test 0")
            .help("vr_flatslide_hit_test 0 (-flatscreenmode only, map vrtesthall): puts you in the hall's open south-west, a crate "
                  "200 units ahead, runs and slides into it: it goes on and to the side (flatslide_hit: lines, a verdict)."),
        command("Flat Slide: Into A Grunt", "vr_flatslide_hit_test 1")
            .help("vr_flatslide_hit_test 1 (-flatscreenmode only, map vrtesthall; notarget): puts you in the hall's open south-west, a "
                  "grunt 200 units ahead, runs and slides into it: the slide's charge knocks it down or back (flatslide_hit: "
                  "lines, a verdict)."),
        command("Flat Slide: Hands On The Chest", "vr_flatslidehands_test")
            .help("vr_flatslidehands_test [x y z yaw] [shots] [main:off ...] (-flatscreenmode only, open level ground ahead): "
                  "runs and slides with a shotgun, two shotguns, two nail pistols and the super nailgun, straight, with "
                  "the view turned up to 100 degrees off the slide and backwards; each gun's hand on the chest as "
                  "running (flatslidehands: lines, a verdict). Replaces what your hands hold."),
        command("Flat Speed FOV: Walk, Run, Slide, Hop", "vr_flat_speed_fov_test")
            .help("vr_flat_speed_fov_test (-flatscreenmode only, open level ground ahead): walks, runs (the view its own "
                  "field of view), slides (it widens), stands (it eases back), then strafe-jumps a bunny hop chain (it "
                  "widens) (flatspeedfov: lines, the measured speeds and fields of view, a verdict)."),
        command("Flat Third-Person Camera Test", "vr_flat_tp_test")
            .help("vr_flat_tp_test (-flatscreenmode only; where he stands, e1m1 loaded first with no map, the grunt's gun given "
                  "with none in hand): off leaves the view as it was; on, in "
                  "the open the camera is at its offsets; backed into a wall it is pulled in over the shoulder; a walk turning "
                  "and strafing along the walls never has it in a wall or behind one; the shot lands on the crosshair's point; "
                  "the sights go into first person and back, or stay over the shoulder (flattp: lines, a verdict)."),
        command("Flat Third-Person Camera Wall Test", "vr_flat_tp_wall_test")
            .help("vr_flat_tp_wall_test (-flatscreenmode only; loads vrtesthall): flush against a wall, on the platform's "
                  "rungs and backed into a corner, the look turns a full circle: with open space behind the camera stays "
                  "out, with a wall behind it pulls in, never in a wall, never snapping out (flattpwall: lines, a verdict)."),
        command("Flat Third-Person Camera Status", "vr_flat_tp_status")
            .help("vr_flat_tp_status: the third-person camera's settings, how far out it stands, its shoulder, and how much "
                  "of each leg of its sweep is clear now."),
        command("Flat Speed FOV Status", "vr_flat_speed_fov_status")
            .help("vr_flat_speed_fov_status: the speed along the floor, the speed FOV's multiplier now and the speed's "
                  "own, the field of view drawn."),
        command("Flat Aim Sensitivity Test", "vr_flat_aim_sens_test")
            .help("vr_flat_aim_sens_test (-flatscreenmode only, a gun with sights in one hand, standing still): sights in "
                  "and out at fov 95 and 75 with Aim Sensitivity and its Match set and not, turns the mouse 200 counts each "
                  "time and checks the degrees against hipfire's (flataimsens: lines, a verdict). Restores fov and both after."),
        command("Flat Aim Sensitivity Status", "vr_flat_aim_sens_status")
            .help("vr_flat_aim_sens_status: the ironsight's travel, the look's fov, the mouse's scale now and sighted at "
                  "full travel, the stick's."),
        command("Lying Body Test", "vr_body_lie_test")
            .help("vr_body_lie_test (-flatscreenmode, open level ground ahead and behind, a long gun held): lies down (the hips "
                  "on the floor, straight legs, the gear with its bones), gets up, slides twice (no stance turn or bob, straight "
                  "legs, the scrape, the legs the slide's way with the view turned). In a headset game: vr_body_lie_test vr "
                  "(the mock's head lowered). Lines and a verdict (body_lie_test)."),
        command("Crouched Gun Offset Test", "vr_flat_crouchgun_test")
            .help("vr_flat_crouchgun_test (-flatscreenmode, a weapon in the right hand): the held weapon crouched moves by "
                  "vr_flat_crouch_gun_fwd and _up, as deep as the crouch, none standing. Verdict flatcrouchgun."),
        command("Crouched Lean Test", "vr_flatcrouchlean_test")
            .help("vr_flatcrouchlean_test [shot] (-flatscreenmode, standing still on open floor): upright and crouched, straight "
                  "and at a full lean right: the eye's move, the view's roll and the trunk's sideways tilt; crouched no more than "
                  "upright (vr_flat_lean_crouch_*, vr_body_crouch_lean_most). Lines and a verdict (flatcrouchlean)."),
        command("Third-Person Body Walk and Crawl Test", "vr_flattpbody_test")
            .help("vr_flattpbody_test (-flatscreenmode, a one-handed weapon in the right hand, the left empty, open floor ahead): "
                  "standing, walking, running, stopping, then lying down and crawling: the free arm relaxed (elbow bent, never "
                  "stretched) and swinging opposite its leg, the trunk's turn, sway and bob with the walk, the legs and hands "
                  "crawling in turn only while moving (vr_flat_arm_swing*, vr_flat_gait_*, vr_flat_crawl*). Verdict flattpbody."),
        command("Body Lean and Stride Test", "vr_bodylean_test")
            .help("vr_bodylean_test [off] (open floor ahead, flat or headset): standing, turning on the spot, starting, "
                  "running, stopping, strafing right and running a left circle: the body leans forward running, back "
                  "braking, right strafing right, into the curve, steadily, never standing still; the knees bend through "
                  "the stride; the view the same as with the motion off (vr_body_motion, Body > Motion). Verdict bodylean."),
        command("Body on Stairs Test", "vr_body_stairs_test")
            .help("vr_body_stairs_test [verbose] [line <x0> <y0> <x1> <y1> <top z>] (map start, flat or headset): the body "
                  "stood still at spots along lines across stair steps, facing three ways at each: the head on the neck "
                  "under the eye, the shoulders and the arms where the hands expect them, the trunk its own length, no "
                  "foot sunk into a step, all as on level ground (a headset's trunk stays fitted to the head: the foot "
                  "over the lower step hangs). `watch <frames>`: the body as it is played instead. Verdict bodystairs."),
        command("Legs Walk and Run Test", "vr_legs_test")
            .help("vr_legs_test [slopes] [stops] [strip] (map vrarena; slopes: vrtesthall): walking, running, strafing, "
                  "backwards, a circle, turning on the spot and stopping: the planted feet hold, the knees bend, the feet "
                  "roll heel to toe, stopping takes one step (stops: stopping only, at a few points of the cycle and with "
                  "vr_body_gait_duty_walk 0.5); slopes: up the stairs and the ramp. Verdict legs."),
        command("Legs Every Way Test", "vr_legs_test dirs")
            .help("vr_legs_test dirs [shots] (map vrarena, flat-screen for the crouched ones): walking and running forward, "
                  "backwards, strafing and the diagonals, crouch walking: a person's knee and hip angles, the knees hinging "
                  "forward, the feet never crossing, crouched the knees ahead and the feet under the body; shots: a cycle of "
                  "screenshots of each from the side and the front (vr_body_legs_cam). Verdict legs."),
        command("Legs Stopping Test", "vr_legs_test stops")
            .help("vr_legs_test stops (map vrarena): stopping from a run at a few points of the cycle, then with "
                  "vr_body_gait_duty_walk 0.5 (restored after): once stopped no foot lifts off again, one step. Verdict legs."),
        command("Flat Walk Feel Test", "vr_flatfeel_test")
            .help("vr_flatfeel_test (-flatscreenmode, map vrarena): walking and running forward looking level, then straight "
                  "down: the view's bob towards the feet small looking down, as Quake's looking level (vr_flat_bob_look_down); "
                  "the torso's sideways sway small seen from above (vr_body_motion_look_down). Verdict flatfeel."),
        command("Flat Rope Trunk Test", "vr_ropetrunk_test")
            .help("vr_ropetrunk_test (-flatscreenmode, map vrropes): climbs a rope hand over hand: the drawn pelvis, chest "
                  "and shoulders rise as evenly as you do, with no snap when a hand lets go, and the holding hands stay by "
                  "their holds. Add log to print every frame. Verdict ropetrunk."),
        command("Headset Crawl Legs Test", "vr_flattpbody_test vr")
            .help("vr_flattpbody_test vr (a headset game, open floor ahead): the mock's head lowered to lie down, then crawling "
                  "forward: the legs draw up in turn as the flat-screen crawl's (vr_flat_crawl 2), the arms stay on the "
                  "controllers; still again when stopped. Verdict vrcrawllegs."),
        command("Headset Crouch and Floor Test", "vr_body_crouch_test")
            .help("vr_body_crouch_test [<standing> <crouched> <floor> m] | watch (a headset game, the mock's head): standing, a "
                  "deep crouch held 2 s (never lying down, the ammo pouch still, on the belt, in reach; the feet under the hips; "
                  "looking down moves nothing), then down to the floor (lying flat, legs straight behind). \"watch\": a line of "
                  "the stance every quarter second while a take plays (vr_motion_play <take> noplace). Verdict body_crouch_test."),
        command("Crouched Sights Arms Test", "vr_flatcrouchads_test")
            .help("vr_flatcrouchads_test [seat] [shot] (-flatscreenmode, a two-handed gun held): on the sights upright, then "
                  "crouched: each arm's elbow bend, height over the shoulder and upper arm angle, natural and crouched as upright. "
                  "\"seat\": seat 2's player (seat_join first) as seat 1 sees him. Lines and a verdict (flatcrouchads)."),
        command("Underwater Warp per Seat Test", "vr_water_seat_test 1")
            .help("vr_water_seat_test <wet seats> (-flatscreenmode splitscreen, seat_join first; 1: seat 1, 2: seat 2, 3: both, "
                  "0: neither): those seats' views forced under water, the others dry; the window read with and without the "
                  "warp: each wet seat's tile changes, each dry one's not. Verdict water_seat_test."),
        command("Hold Seat 1 Under Water", "vr_water_seat_test 1 hold")
            .help("vr_water_seat_test 1 hold: seat 1's view kept under water and the other seats' dry, to look at the "
                  "splitscreen warp (only seat 1's tile wobbles). Release Seats' Water puts them back."),
        command("Release Seats' Water", "vr_water_seat_test -1").help("vr_water_seat_test -1: the seats' views as they are."),
        command("Lying Body Report", "vr_body_lie_report")
            .help("vr_body_lie_report (run it twice: the first arms it): the body's joints over the real floor, the knees' "
                  "bend, each holster and pouch from its bone and from the eye (body_lie: lines)."),
        command("Lying Roll Test", "vr_prone_roll_test")
            .help("vr_prone_roll_test (a headset game, the mock; open floor): the roll's reading checked at once, then the mock's "
                  "head lowered to the floor on the belly, the right side, the back, the left side: the estimate, the drawn "
                  "body's roll, the legs, the ammo pouch's reach; a roll over and a jittering head (prone_roll_test: lines, a "
                  "verdict). Your mock head and hands are reset at the end."),
        command("Flat Lean Test", "vr_flatlean_test")
            .help("vr_flatlean_test (-flatscreenmode only, room ahead and a wall at a side): leans right (the eye, the roll, "
                  "a shot across the leant head), walks leant and upright, then leans into the nearer wall, away from it, "
                  "and facing it both ways (flatlean: lines, a verdict). It moves you with setpos (noclip on: noclip "
                  "again to walk)."),
        command("Flat Lean Mouse Test", "vr_flatleanmouse_test")
            .help("vr_flatleanmouse_test (-flatscreenmode only): leans right and left at set pitches and moves the mouse "
                  "straight up, down and across: the middle of the screen moves along the tilted screen's axis; upright, "
                  "and with Mouse Follows Lean off, the mouse is Quake's own (flatleanmouse: lines, a verdict). It turns "
                  "your view."),
        command("Flat Prone Test", "vr_flatprone_test")
            .help("vr_flatprone_test (-flatscreenmode only, a gun held, room around): lies down and leans right (the "
                  "smaller lean, the body's roll), presses the crouch (up into a crouch, the gun without a jump), lies "
                  "down again and looks down with the ironsight asked for (the gun flush on the floor, no shot, the "
                  "ironsight waits), then looks level (flatprone: lines, a verdict)."),
        command("Flat Prone Dual Wield Test", "vr_flatpronedual_test 4:4 15:15 29:29")
            .help("vr_flatpronedual_test [main:off ...] (-flatscreenmode only, room around): lies down where you are and "
                  "puts each pair of weapons in your hands (two shotguns, two grunt's guns, two nail pistols), sweeps "
                  "the look from 60 up to 75 down and prints per look and hand whether it fires and what it meets "
                  "(flatpronedual: lines); every gun must fire from 45 up to 15 down (vr_flat_dual_prone_*). Replaces "
                  "what your hands hold."),
        command("Flat Lean / Slide Status", "vr_flatmove_status")
            .help("vr_flatmove_status: the lean's share, the eye's move and the roll, whether you slide and its pose."),
        command("Tutorial Messages: Keys And Wording", "map vrtutorial; vr_msgtokens_test")
            .help("vr_msgtokens_test: the tutorial's tips and boards as they show (vr_msgtokens.hpp): no {flat} or {key:} "
                  "left; flat screen: the grenade tip names vr_flat_key_grenade's key and follows a rebind (J, then none: "
                  "\"not bound\"), its board too, the jump tip follows +jump moved from SPACE to U (all put back after); a "
                  "headset: the headset's wording. Ends on \"msgtokens: N passed, M failed\"."),
        command("Flat Keys", "vr_flatkeys_test 1")
            .help("vr_flatkeys_test 1 (-flatscreenmode only): whether Left Ctrl has him crouched, how "
                  "upright the game sees him (.vr_stand), the height of your eyes over your feet, what each hand holds and "
                  "whether the flashlight is still lit after F (hold Left Ctrl, or +flatcrouch, before asking; flatkeys: "
                  "lines). vr_flatkeys_test 2 sends G: what your main hand held, and whether it is gone after (flat drop: "
                  "line)."),
        header("Melee Sweep"),
        command("Melee Sweep Test", "vr_melee_sweep_test 1")
            .help("vr_melee_sweep_test 1: scripted sweeps of the weapon in your main hand past a box ahead of you and onto "
                  "the floor: whether each strikes and where (meleesweep: lines, PASS or "
                  "FAIL). Give the weapon first (an AD hammer: vr_ad_test 128 with AD's data)."),
        command("One Swing, Many Hits Test", "vr_scenario sword_multi;wait200;vr_melee_sweep_test 6")
            .help("vr_melee_sweep_test 6 on the sword_multi scene (loaded first): scripted sword swings that land: the "
                  "floor then a corpse's limb (cut off), two grunts side by side, the wall then a grunt by it; with One "
                  "Swing, Many Hits off then on (meleemulti: lines, PASS or FAIL with it on)."),
        command("Blade Starts Test", "vr_melee_sweep_test 7")
            .help("vr_melee_sweep_test 7: each bladed weapon (sword, dagger, axe, Super Axe, chainsaw, AD's swords) put in "
                  "your main hand in turn: its drawn Blade Start is where melee, beheading, limb cuts and skewering all "
                  "start its edge; a point on the edge cuts, one between the hand and the start doesn't (bladeone: lines, "
                  "PASS or FAIL). Your main hand's weapon is replaced."),
        header("Parry"),
        command("Check the Parry Pose", "impulse 249")
            .help("Developer 1: whether each held weapon blocks a blow from ahead, and its angle and position."),
        command("Dragon Parry Sequence", "vr_physics_spawn VR_Parry_DragonTest 120")
            .help("Developer 1: a real dragon tail hit and two same-frame follow-ups, then its route recovery. Needs Dissolution of Eternity; grants 500 health. Hold a guard to test the parry: a melee weapon level across in front (a crowbar or sword held up like a gun is no guard), its grip held."),
        command("A Melee Blow Now", "impulse 242")
            .help("The nearest melee monster within 150 units strikes for 10 damage through the actual parry test. With notarget, it attacks only when asked. Parry Stops Attacks also cancels blows asked for during its stagger."),
        header("Ragdoll Triggers"),
        row(opt::vr_kdtrig_debug),
        command("Shotgun the Nearest", "vr_kdtrig_test 1")
            .help("vr_kdtrig_test 1: a shotgun blast (6 pellets) on the live monster nearest you, from where you stand "
                  "(1 damage dealt; its strength a real blast's)."),
        command("Super Shotgun the Nearest", "vr_kdtrig_test 2").help("vr_kdtrig_test 2: a super shotgun blast (14 pellets)."),
        command("Punch the Nearest", "vr_kdtrig_test 5").help("vr_kdtrig_test 5: a 30-damage blunt blow (a fist's)."),
        command("Chop the Nearest", "vr_kdtrig_test 6").help("vr_kdtrig_test 6: a 30-damage blade's blow (an axe's)."),
        command("Blast Before the Nearest", "vr_kdtrig_test 7")
            .help("vr_kdtrig_test 7: a 60-damage blast 48 units before it (1 dealt)."),
        command("Knock Down the Nearest", "vr_kdtrig_test 10")
            .help("vr_kdtrig_test 10: the live monster nearest you knocked down at once (a body to throw)."),
        command("Shoulder Charge the Nearest", "vr_kdtrig_test 14")
            .help("vr_kdtrig_test 14: your shoulder charge connecting with the live monster nearest you at full speed: "
                  "the thud, both controllers' rumble, its knock back and its pain cry."),
        command("Fling the Nearest Body", "vr_kdtrig_test 12")
            .help("vr_kdtrig_test 12: the ragdoll nearest you (a corpse or a knocked-down one) thrown at the live monster "
                  "nearest it at Test Throw Speed (Thrown Bodies: topples, staggers or nothing by their weights)."),
        row(opt::vr_kdtrig_test_speed),
        command("Throw Trials", "vr_kdtrig_test 44")
            .help("vr_kdtrig_test 44: vr_kdtrig_test_n trials of a fresh grunt corpse thrown at a fresh test monster "
                  "(vr_kdtrig_test_class) at vr_kdtrig_test_x _y _z (0 0 0: 64 units ahead of you) at Test Throw Speed: "
                  "each `kdtrig trial` line (down, staggers or stands, how far it was pushed), then the counts and the "
                  "mean push."),
        command("Spawn a Test Monster Ahead", "vr_kdtrig_test 21")
            .help("vr_kdtrig_test 21: a test monster (vr_kdtrig_test_class: 0 a grunt, 4 an ogre, 8 a shambler) 160 "
                  "units ahead of you, facing you (run into it side-on: Shoulder Charges)."),
        header("Holding Enemies"),
        cycle("Show Struggle",
              "vr_struggle_debug",
              {{0.f, "Off"}, {1.f, "Panel"}, {2.f, "Panel and Log"}, {3.f, "Panel, Log, Floor"}})
            .help("vr_struggle_debug: a panel over each knocked-down enemy struggling in your hands (its behaviours' "
                  "weights, effort, fatigue, what you hold, the hold's lag); Panel and Log also prints `struggle:` lines; "
                  "Floor also its pelvis, chest and head over the floor (`struggle sense:`) (Combat > Holding Enemies > "
                  "Struggle)."),
        command("Struggle Status", "vr_struggle_status")
            .help("vr_struggle_status: each struggling enemy's weights and measures, the struggles' cost since the last "
                  "call (ms a frame), and the ragdolls' positions' hash."),
        row(opt::vr_struggle_force),
        command("Nearest Body Contact", "vr_body_contact_status")
            .help("vr_body_contact_status: the live monster nearest you, how far (origins, level), how deep your two "
                  "bodies overlap (> 0) by Body Inset, whether a hand holds it (Step In)."),
        command("Closest Melee Approach", "vr_enemy_melee_space_status")
            .help("vr_enemy_melee_space_status: per kind of monster after you, the closest its box and its middle came to "
                  "your head (level; below 0 your head was inside it), the same while it attacked in melee, and how far "
                  "Melee Space pushed it back."),
        command("Clear Melee Approach Log", "vr_enemy_melee_space_status reset").help("Starts the closest-approach log above again."),
        command("Armed Swings at the Air", "vr_scenario meleeswings")
            .help("A knight, a death knight, an axe and a hammer swinging at the air in turn, their blade tips trailed: "
                  "for tuning the swings' phases (Debug > Tunables, Combat > Armed Grunts - Readable Swings: Phase x "
                  "Wind-Up, Wind-Up Hold, Strike, Follow-Through, Recovery). Slow it with Enemy Melee Speed."),
        command("Unarmed Attacks at You", "vr_scenario unarmed_phases")
            .help("A fist grunt walks up, punches and shoves you (you take no damage): for tuning the unarmed attacks' "
                  "phases (Debug > Tunables, Combat > Armed Grunts - Unarmed Attacks: Phase x Wind-Up, Strike, "
                  "Follow-Through, Recovery). Slow it with Enemy Melee Speed."),
        command("Unarmed Attacks: Phase Multipliers Test", "vr_scenario unarmed_phases;wait200;vr_unarmedtell_test")
            .help("vr_unarmedtell_test in that scene: each punch and shove probed and timed with the multipliers at 1, "
                  "then with Wind-Up 2, Strike 2, Follow-Through 0.5, Recovery 2 (the blow twice as late). The console "
                  "ends with unarmedtell_test: N passed, M failed."),
        command("Trail Blade Tips", "vr_meleeaudit_trail 1")
            .help("vr_meleeaudit_trail 1: each armed humanoid's blade tip leaves a short trail."),
        command("Stop Trailing Blade Tips", "vr_meleeaudit_trail 0"),
        command("Log Armed Swings", "vr_meleeaudit_log 1")
            .help("vr_meleeaudit_log 1 (melee audit, MELEE_AUDIT_1211.md): each frame an MA| console line per armed "
                  "humanoid: its act and swing kind, when it began, its blade's hand and tip, the gap to you. "
                  "Misc/quakevr/meleeaudit/swings.py makes the timing table from them."),
        command("Stop Logging Armed Swings", "vr_meleeaudit_log 0;vr_meleeaudit_shots 0"),
#ifndef QVR_NO_TESTS
        command("Scene: Armed Enemies Running at You", "vr_armjitter_old 0;vr_scenario armjitter_run")
            .help("A sword grunt, a knight and an axe grunt run at you from far off (you take no damage): watch their "
                  "hands and blades while they run (ROUND28 meleesmooth). Scene armjitter_kinds has a death knight, "
                  "an enforcer, a grunt and AD's death guard."),
        command("Running Enemies: Arms as Before", "vr_armjitter_old 31")
            .help("vr_armjitter_old 31: the arms' old ways for a comparison (the elbow from its samples alone, the "
                  "wrist turned out of the torso at once, the hands between two animation frames): the hands and "
                  "blades of running enemies shake. Not kept: the next line or a restart puts the new ways back."),
        command("Running Enemies: Arms as Shipped", "vr_armjitter_old 0"),
        command("Enemy Swings: Path as Before", "vr_swingpath_old 1")
            .help("vr_swingpath_old 1: an enemy's sword or axe between two posed keys as it was (the keys' numbers "
                  "mixed on the swing: a curved, wobbling path) for a comparison. Not kept: back to the straight way "
                  "with the row below or a restart. ROUND28 swings."),
        command("Enemy Swings: Path as Shipped", "vr_swingpath_old 0")
            .help("vr_swingpath_old 0: between two posed keys the weapon turns the shortest way in one plane."),
        command("Scene: Many Enemies Swinging at the Air", "vr_scenario swingcost_16")
            .help("Twenty-eight sword and axe carriers (grunts, knights, death knights) swinging at the air, about "
                  "half of them at any time, for the rows below. ROUND28 swings3."),
        command("Enemy Swings: Measure the Cost", "vr_swingpath_cost 720 16")
            .help("vr_swingpath_cost 720 16: over ten seconds, what the server spends posing the armed enemies a "
                  "frame and, of it, what the straight swing path adds (the two keys' poses for each enemy inside a "
                  "swing); the frames with sixteen swinging apart. The console prints swingcost: lines; compare "
                  "with Path as Before."),
        command("Scene: Blades Drawn Where They Hit", "vr_armjitter_old 0;vr_scenario swingdrawn")
            .help("A death knight with its sword, one with an axe, an enforcer with a sword and one with an axe come "
                  "at you and swing (you take no damage): each drawn blade should pass where its blow is. With Log "
                  "Running Enemies' Arms on, Misc/quakevr/meleeaudit/swingdrawn.py measures it. ROUND28 swings4."),
        command("Enemy Blows: Drawn Hand as Before", "vr_armjitter_old 32")
            .help("vr_armjitter_old 32: in a blow the drawn hand eased after its goal and the blade turned back at "
                  "the wrist's limit, as before (the death knight's axe trails its blow by up to 20 units). Not "
                  "kept: Running Enemies: Arms as Shipped or a restart puts the new way back."),
        command("Scene: Hands on Blades in the Blow", "vr_armjitter_old 0;vr_scenario swingdrawn2")
            .help("A knight, a grunt with a sword, one with an axe and one with a hammer come at you and swing (you "
                  "take no damage): watch each hand through the swing; the wrist should not look broken as the "
                  "blade follows through. vr_swingdrawn_cam and Misc/quakevr/meleeaudit/wriststrip.py make the "
                  "close-up strips. ROUND28 swings5."),
        command("Enemy Blows: Wrist Turned Back as Before", "vr_armjitter_old 64")
            .help("vr_armjitter_old 64: in a blow the hand and its blade turn back at the wrist's limit, as before "
                  "(the blade flicks up to 64 degrees in a frame; the drawn hand keeps up as now). Not kept: Running "
                  "Enemies: Arms as Shipped or a restart puts the new way back."),
#endif
        command("Running Enemies: Measure the Shake", "vr_agarms_lod 0;vr_armjitter_test 3.5")
            .help("vr_armjitter_test 3.5 in that scene, every arm solved every frame: the change of step a frame of "
                  "each right wrist and weapon tip in its enemy's own space while it runs, bounded. The console "
                  "ends with armjitter_test: N passed, M failed. Set Arms' Level of Detail back on afterwards."),
        command("Log Running Enemies' Arms", "vr_armjitter_log 1")
            .help("vr_armjitter_log 1: each drawn frame an MJ| console line per armed humanoid: its chest, hand goal, "
                  "weapon, wrist and elbow in its own space. Misc/quakevr/meleeaudit/armjitter.py makes the "
                  "numbers and the plots from them."),
        command("Stop Logging Running Enemies' Arms", "vr_armjitter_log 0"),
        row(opt::vr_embed_keepblade), // meleedisarm's A/B (Misc/quakevr/meleedisarm_test.py; ROUND28 "meleedisarm")
        command("Scene: Slash a Knight (Sword)", "developer 1;vr_debug_axestick 1;vr_scenario meleeaudit_slash_sword_knight")
            .help("meleedisarm's A/B: a passive knight ahead, the Knight's Sword in hand, the blade's hold logged (embedhold: lines). "
                  "Slash across it with Slashes Never Lodge on and off."),
        command("Scene: Thrust at a Grunt (Sword)", "developer 1;vr_debug_axestick 1;vr_scenario meleedisarm_thrust_grunt")
            .help("meleedisarm's A/B: thrust along the blade (it lodges), or thrust and pull away at once (on: it comes back to "
                  "your hand; off: the arm's reach lets go of it)."),
        row(opt::vr_enemy_melee_arc_debug),
        toggle("Show Melee Arcs", vr_enemy_melee_arc_show)
            .help("Each melee monster after you draws its blows' rule on the floor: its arc and reach (an armed one's from "
                  "its weapon's length), a leap's range (it lands by touch), the dragon's tail all round, a shove's cone; "
                  "red with you inside, green outside (Combat > Enemy Melee > Show Melee Arcs)."),
        command("Melee Arcs Drawn", "vr_enemy_melee_arc_status")
            .help("vr_enemy_melee_arc_status: how many of each rule Show Melee Arcs last drew (arc, leap, all round, "
                  "shove), and each monster's arc, reach and whether you are inside."),
        command("Test: Shot Origins (Muzzles)", "vr_agrunt_test 247")
            .help("vr_agrunt_test 247 (vrtesthall): a vanilla grunt fires from 10 units along its own facing whatever "
                  "ran makevectors before; a replaced grunt's and enforcer's own gun and a picked-up shotgun fire from "
                  "their drawn muzzles (agtest: test 247 over: N passed, M failed)."),
        command("Test: Elite Armed Humanoids", "vr_agrunt_test 233")
            .help("vr_agrunt_test 233 (vrtesthall, god): each armed kind ordinary beside elite: the elite's factors, 1.25x "
                  "steps, health, look, quicker swings, shrugged pains; infected too; the Hard/Nightmare roll and the "
                  "arena's wave rule (agtest: test 233 over: N passed, M failed)."),
        command("Test: Bayonet Grunts", "vr_agrunt_test 240")
            .help("vr_agrunt_test 240 (vrtesthall, god; agbayonet): bayonets fitted at spawn by the chance, a bayonet grunt's "
                  "thrust at you, the thrust parried by your guard, its dropped gun with the bayonet picked up, the "
                  "bayonet taken off and put on a nailgun (agtest: test 240 over: N passed, M failed)."),
        command("Spawn a Bayonet Grunt", "vr_agrunt_test 241")
            .help("vr_agrunt_test 241: a shotgun grunt with a bayonet on its gun, 160 units ahead, hunting you: see its "
                  "bayonet, its thrust up close, parry it, take its gun when it dies."),
        command("Bayonet Thrust Loop (Side View)", "vr_agrunt_test 243")
            .help("vr_agrunt_test 243: a bayonet grunt 110 units ahead thrusting on a loop at a dummy on its right, side on "
                  "to you, harmless. Its look is its kind's Bayonet Thrust pose keys (Rig Studio > Pose Keys, a gun class), "
                  "its timing and step Debug > Tunables > Combat > Armed Grunts > Bayonet Thrust: change them and watch. "
                  "Stop the Loop removes it."),
        command("Bayonet Thrust Loop (At You)", "vr_agrunt_test 244")
            .help("vr_agrunt_test 244: the same, thrusting at you (no blow dealt)."),
        command("Bayonet Thrust Loop: Slow Motion", "vr_slowmo")
            .help("vr_slowmo: the world at vr_slowmo_scale (0.25) or back to full speed, to watch the thrust slowly."),
        command("Bayonet Thrust Loop: Stop", "vr_agrunt_test 245")
            .help("vr_agrunt_test 245: the loop stopped, its grunt and dummy removed."),
        command("Elite Lineup (Screenshot)", "vr_agrunt_freeze 1; vr_agrunt_test 234")
            .help("vr_agrunt_test 234: an ordinary and an elite grunt, enforcer, knight and death knight in a row ahead, "
                  "unarmoured, held still, a screenshot and each elite's dye checked (vr_humlook_dyetest) (Hold Still stays "
                  "on: Debug > Tools > Texture Studio's to turn it off)."),
        command("Test: Melee Rules (Side-step, Arcs)", "vr_agrunt_test 212")
            .help("vr_agrunt_test 212 (vrtesthall): an armed sword's blow lands from ahead, a side-step out of its swing "
                  "dodges it; Show Melee Arcs shows each kind's rule. One agtest: line each."),
        command("Melee Arc: Nearest Faces You", "vr_test_meleearc 1")
            .help("Sets the nearest monster 56 units away facing you, after you; 4 seconds later prints its hits on "
                  "you (your health is held at 1000 meanwhile). From 100 units (a knight's run swing): vr_test_meleearc 1001."),
        command("Melee Arc: Nearest Faces Away", "vr_test_meleearc 2")
            .help("As above, its back to you: with Melee Arc it turns to you before its first blow."),
        command("Melee Arc: You Step Aside", "vr_test_meleearc 3")
            .help("As Faces You, and as its attack starts you are moved to its side (100 degrees off its facing): "
                  "with Melee Arc its swing misses."),
        row(opt::vr_enemy_aim_debug),
        toggle("Show Aim Cones", vr_enemy_aim_show)
            .help("Each ranged monster after you draws its aim cone (red with you inside) and fire cone (orange) ahead of "
                  "it (Combat > Enemy Melee > Show Aim Cones)."),
        command("Aim Cone: You 60 Deg Off", "vr_test_aimcone 300060")
            .help("Sets the nearest monster 300 units away after you and starts its ranged attack; until it ends you are "
                  "held 60 degrees off its facing (circling it faster than it turns). Prints each shot (bent, waited) "
                  "and its hits on you. Other angles and distances: vr_test_aimcone <distance * 1000 + degrees>."),
        command("Who Is Held?", "vr_foegrab_status")
            .help("vr_foegrab_status: each hand holding an enemy, its hold, how firmly the enemy is held in all, how far "
                  "the hand is from the spot it holds (Combat > Holding Enemies); an enemy held on as a ragdoll after a "
                  "throw or a lift: where its pelvis is from you, how far each held limb is from its hand."),
        command("A Grunt Within Reach", "vr_test_spawn 0; vr_test_spawn_dist 36; impulse 241")
            .help("A grunt 36 units ahead, facing you: close enough to hold with both hands and lift (Combat > Holding "
                  "Enemies > Lift: pull up) or judo-throw (turn it over to a side)."),
        command("Walk the Nearest Away", "vr_foegrab_walk_test 110 1")
            .help("vr_foegrab_walk_test 110 1: the live monster nearest you walks straight away from you at 110 units/s "
                  "for a second; how far it got is printed. Held, it should hardly move (A Grunt Ahead first)."),
        row(opt::vr_legsweep_debug),
        command("Leg Sweep Table", "vr_legsweep_table")
            .help("vr_legsweep_table: every weapon's and some props' length, cross-section, slenderness and blade, and "
                  "whether it sweeps legs (Combat > Knockdowns > Leg Sweep)."),
        row(opt::vr_foegrab_debug),
        command("Scene: Tear a Zombie's Limbs Off", "vr_scenario limbrip_zombie")
            .help("A zombie an arm's length ahead, Tear Limbs Off on for the scene: hold an arm, a leg or its head and yank "
                  "very hard, or hold it with the other hand too and pull the hands apart (Limb Grab Print on: each pull's "
                  "speed)."),
        command("Scene: Tear a Grunt's Limbs Off", "vr_scenario limbrip_grunt")
            .help("A grunt an arm's length ahead, Tear Limbs Off on for the scene and Berserk on you for 10 minutes: a "
                  "soldier's limbs give way only with it or with Quad Damage."),
        command("Scene: Tear Limbs Off, Every Kind", "vr_scenario limbrip_lineup")
            .help("Zombies, grunts, an enforcer, a knight and a death knight side by side, standing still, Tear "
                  "Limbs Off at Always for the scene: try an arm, a leg and the head of each."),
        command("Tear Limbs Off: A Zombie Ahead", "vr_test_spawn 2; vr_test_spawn_facing 1; vr_test_spawn_dist 40; impulse 241")
            .help("A zombie an arm's length ahead of you where you are. Tear Limbs Off must be on (Combat > Holding Enemies)."),
        command("Berserk for 30 Seconds", "vr_foegrab_berserk 30")
            .help("vr_foegrab_berserk 30: Dwell's Berserk on you without its item: grunts, knights, enforcers and death "
                  "knights can have a limb torn off (Tear Limbs Off on)."),
        toggle("Neck Snap Diagnostic", "vr_foegrab_necksnap_debug")
            .help("vr_foegrab_necksnap_debug: over the humanoid you hold (else the nearest), its head zone, where each "
                  "hand holds, the hand line's twist against Twist Angle (Combat > Holding Enemies > Neck Snap, Show "
                  "Diagnostic)."),
        toggle("Lift Diagnostic", "vr_foegrab_lift_debug")
            .help("vr_foegrab_lift_debug: over the humanoid you hold (else the nearest), your hands' pull up against Lift "
                  "Speed and 45 degrees, your reach, what stops a lift now and the last try (Combat > Holding Enemies > "
                  "Lift, Show Diagnostic)."),
        toggle("Leg Grab Diagnostic", "vr_foegrab_leggrab_debug")
            .help("vr_foegrab_leggrab_debug: over the humanoid you hold (else the nearest), the part of its legs each hand "
                  "holds, your pull towards you and up against Pull Speed and Leg Lift Speed, what stops a leg pull or "
                  "lift now and the last try (Combat > Holding Enemies > Leg Grabs, Show Diagnostic)."),
        toggle("Judo Throw Diagnostic", "vr_foegrab_throw_debug")
            .help("vr_foegrab_throw_debug: over the enemy you hold (else the nearest), your hands' turn and speed against "
                  "Turn to Throw and Hands' Speed, the turn's way, what stops a throw now and the last try (Combat > "
                  "Holding Enemies > Two-Hand Throw, Show Diagnostic)."),
        command("Hurt the Held to 30%", "vr_foegrab_hurt 0.3")
            .help("vr_foegrab_hurt 0.3: the enemy you hold (else the one nearest you) is left with 30% of its full health: "
                  "a death knight, an ogre or a fiend can then be thrown (Combat > Holding Enemies, Hurt Below)."),
        command("Heal the Held", "vr_foegrab_hurt 1")
            .help("vr_foegrab_hurt 1: the enemy you hold (else the one nearest you) at its full health again."),
        command("Snap the Nearest Neck", "vr_foegrab_necksnap_test")
            .help("vr_foegrab_necksnap_test: the humanoid nearest you has its neck snapped as both hands would (standing, "
                  "knocked down first), no hands holding it: see its head flop (Broken Neck Flops)."),
        command("Throw the Nearest Left", "vr_foegrab_throw_test 0")
            .help("vr_foegrab_throw_test 0: the monster nearest you thrown to your left as both hands' turn would (its kind "
                  "and health decide; no hands needed). The console traces its fall: its torso's lean, its feet, its head "
                  "(Combat > Holding Enemies > Topple)."),
        command("Throw the Nearest Right", "vr_foegrab_throw_test 1").help("vr_foegrab_throw_test 1: the same, to your right."),
        command("Throw the Nearest at You", "vr_foegrab_throw_test 2").help("vr_foegrab_throw_test 2: the same, towards you."),
        command("Smash a Corpse into a Wall", "developer 1; vr_ragsmash_test 1")
            .help("A grunt ahead killed 48 units off the nearest wall, its corpse flung at the wall hard (it thuds and "
                  "bloodies the wall), then softly (nothing): Impact Sound and Blood (vr_ragsmash_test 1; ends on "
                  "\"ragsmash: N passed, M failed\")."),
        command("Shoved into a Wall: Glue A/B", "god; developer 1; vr_ragsmash_test 2")
            .help("A grunt and a dog shoved into the nearest wall (every shove a knockdown), the active ragdoll on and "
                  "off, the wiggle off, and onto the open floor: the seconds each lies propped against the wall and its "
                  "middle's height (vr_ragsmash_test 2, best on vrfiringrange; ends on \"wallglue: N passed, M failed\")."),
        header("Enemy Shoves"),
        command("Shove the Nearest Monster", "impulse 219")
            .help("impulse 219: the nearest monster within 200 units shoved as your two-handed shove does (knocked away, "
                  "staggered). Developer 1 logs grunts', enforcers' and vores' shoves and why one can't shove (Combat > "
                  "Enemy Shoves)."),
        command("Knock Down the Nearest", "vr_knockdown_test 0")
            .help("vr_knockdown_test 0: the nearest monster that can be knocked down is, pushed away from you, whatever "
                  "its chance (A Grunt Ahead first: Debug > Tests)."),
        command("Shove the Nearest Down, One Hand", "vr_knockdown_chance 100; vr_knockdown_test 21")
            .help("Sets Knockdowns' Chance to 100 (every shove; set it back after), then vr_knockdown_test 21: the nearest "
                  "monster shoved as your one-handed open-palm shove does, knocked down, carried on and toppled over its "
                  "feet (Knockdowns' Travel, Topple Angle and Time, Feet Lag, Max Spin). Print Rolls on: its fall "
                  "printed every 0.1 s (\"shove trace\": its lean, its whole turn, how far its feet and pelvis went)."),
        command("Shove the Nearest Down, Two Hands", "vr_knockdown_chance 100; vr_knockdown_test 22")
            .help("The same with a two-handed shove (vr_knockdown_test 22): it goes further."),
        command("Shove the Nearest, Standing, One Hand",
                "vr_knockdown_chance 0; vr_knockdown_debug 1; developer 1; vr_knockdown_test 21")
            .help("Knockdowns' Chance 0 (set it back after) and Print Rolls on, then vr_knockdown_test 21: the nearest "
                  "monster shoved with one hand and staying up; the console prints how far it went (\"shove slide\"), "
                  "what Knockdowns' Travel is a share of."),
        command("Shove the Nearest, Standing, Two Hands",
                "vr_knockdown_chance 0; vr_knockdown_debug 1; developer 1; vr_knockdown_test 22")
            .help("The same with a two-handed shove (vr_knockdown_test 22)."),
        command("Shove the Nearest, Running, Two Hands",
                "vr_knockdown_debug 1; developer 1; vr_test_shove_run 320; vr_knockdown_test 22; vr_test_shove_run 0")
            .help("Print Rolls on, then vr_knockdown_test 22 as if you ran into it at 320 u/s (vr_test_shove_run): "
                  "Running Shove Carry's push (\"bash hit: ... of it your run's\") and its stagger's travel "
                  "(\"stagger: ... carried N units\"), against Shove the Nearest, Stagger."),
        command("Shove the Nearest, Stagger", "vr_knockdown_debug 1; developer 1; vr_knockdown_test 21")
            .help("Print Rolls on, then vr_knockdown_test 21: the nearest monster shoved with one hand, its chance as set; "
                  "with Active Shoves and Throws (Gibs and Corpses > Ragdoll Settings) it staggers: the console prints its "
                  "balance and whether it recovered or fell (\"stagger:\"; vr_debug_ragdoll 2: each frame's lean and "
                  "steps)."),
        command("Shove the Nearest, Steady Stagger",
                "vr_knockdown_chance 0.01; vr_knockdown_debug 1; developer 1; vr_knockdown_test 21")
            .help("Knockdowns' Chance 0.01 (set it back after): its balance all but full, so it staggers and recovers, "
                  "back to its animation and its AI (the hand-back's gap printed: \"handback:\")."),
        command("Hit Stagger: Chances of the Nearest", "developer 1; vr_knockdown_test 40")
            .help("Hits Unbalance (Combat > Knockdowns): the nearest monster's chance to lose its balance to a weak tap, "
                  "a strong blow, a punch to the head, a heavy throw and a thrown weapon (\"hit stagger chances:\")."),
        command("Hit Stagger: Strong Blow on the Nearest", "developer 1; vr_knockdown_test 42")
            .help("The nearest monster struck by a strong blow's stagger alone (no damage): 1 a ragdoll's stagger, 2 "
                  "pushed and flinching, 0 kept its balance, -1 still in its Hit Cooldown."),
        command("Impacts: Print Strikes", "developer 1; vr_knockdown_test 56")
            .help("Impacts (Combat > Knockdowns): every strike of a held or thrown body on a wall or the floor printed "
                  "(\"ragimpact:\": its speed, the mass behind it, the damage, the head or limb worn). vr_knockdown_test 57: off."),
        command("Impacts: State of the Nearest", "developer 1; vr_knockdown_test 50")
            .help("The nearest monster's health, its head's and limbs' worn damage, and the strikes dealt so far."),
        command("Impacts: Throw the Nearest Down One at a Wall", "developer 1; vr_test_throw_up_speed 7; vr_knockdown_test 51")
            .help("The nearest knocked-down monster flung at the nearest wall at 7 m/s and a little up, as if you threw "
                  "it (knock one down first: Shove the Nearest Down)."),
        command("Impacts: Drop You onto the Nearest Down One", "developer 1; vr_knockdown_test 52")
            .help("You put 256 units (2 storeys) over the nearest knocked-down monster: landing on it crushes the part under "
                  "your feet (Landing Crush). vr_knockdown_test 53: 96 units."),
        command("Impacts: Jump onto the Nearest Ragdoll's Head",
                "developer 1; vr_knockdown_test 56; vr_test_drop_height 46; "
                "vr_knockdown_test 60")
            .help("You put over the nearest ragdoll's head (one down or a corpse), your feet 46 units over the floor: a "
                  "jump from the same level (Crush Wear; the third pops it). vr_knockdown_test 61: over its shin; 62: "
                  "the nearest living one killed."),
        command("Impacts: Drop onto the Nearest Ragdoll's Head",
                "developer 1; vr_knockdown_test 56; vr_test_drop_height "
                "112; vr_knockdown_test 60")
            .help("As above from 112 units (two heights, Crush Pop Speed): its head pops at once."),
        command("Impacts: Drop You onto the Nearest Standing One", "developer 1; vr_knockdown_test 56; vr_knockdown_test 59")
            .help("You put Drop Height (vr_test_drop_height, 256) units over the nearest standing monster's head: landing "
                  "on it crushes its head (Landing Crush, Crush Standing Ones)."),
        command("Manhandle: the Nearest Staggered Now", "developer 1; vr_knockdown_debug 1; vr_knockdown_test 54")
            .help("The nearest standing monster counts as just staggered: grab it with one hand within Grab While "
                  "Staggered (Holding Enemies) and it goes down in your hand. vr_knockdown_test 55: its health to a fifth "
                  "(Grab When Weak)."),
        command("Why Can't I Knock It Down?", "developer 1; vr_knockdown_test 10; vr_ragdoll_list")
            .help("vr_knockdown_test 10: why a shove, a throw or a lift of the nearest living monster makes no ragdoll "
                  "now: each gate (its knockdown chance, canragdoll, can stagger, stamina) and the ragdoll pool as the "
                  "game counts it (each ragdoll, whether it can be freed for room), then the engine's ragdolls "
                  "(vr_ragdoll_list). Use it when shoves and lifts stop working, and send the console."),
        command("List Monster Groups", "vr_mgroup_list")
            .help("vr_mgroup_list: every monster classname's group (Combat > Monster Groups), then this map's monsters' "
                  "(any not in the table marked: it is in Others) to the console."),
        command("Get Them Up Now", "vr_knockdown_test 1")
            .help("vr_knockdown_test 1: every knocked-down monster tries to get up now. Combat > Knockdowns, Print Rolls: "
                  "And Get-Ups' Motion prints how smoothly each is drawn getting up."),
        command("Buzzsaw on the Nearest Body", "developer 1; vr_knockdown_test 70")
            .help("vr_knockdown_test 70: a running buzzsaw (Rogue's trap) at the middle of the nearest ragdoll, a corpse "
                  "or a knocked-down monster: its blade cuts the limbs and head in it off and gibs its torso (the "
                  "console prints each strike). Needs Rogue's buzzsaw model."),
        command("Remove Every Monster", "vr_knockdown_test 20")
            .help("Every monster removed, standing, knocked down or dead: a clean slate between shove tests (with a grunt "
                  "ahead: impulse 244). Shove one off vrclimb's long ledge or into its trench to see Over a Ledge, Always."),
        command("A Blast in 3 Seconds", "impulse 221")
            .help("impulse 221: an explosion of 60 at your feet 3 s from now, a little ahead of you (towards a wall you hang "
                  "from): hanging from a ledge or a rung, a blast of Climbing: Blasts Knock You Off or more makes you let go "
                  "and throws you. Developer 1 (and vr_climb_debug 1) logs it."),
        header("Chainsaw"),
        command("A Chainsaw in Your Hand", "impulse 164")
            .help("A full ogre's chainsaw in the main hand (impulse 184: the off "
                  "hand). Take its cord with the other hand and pull."),
        command("Take the Nearest Chainsaw", "impulse 229")
            .help("The chainsaw lying nearest you (an ogre's, dropped) into an "
                  "empty hand, its fuel as it was."),
        command("Start the Engine", "impulse 230").help("The chainsaws in your hands started, as a good pull of the cord does."),
        command("Drop the Chainsaws", "impulse 220")
            .help("impulse 220: the chainsaws in your hands dropped, as letting go does: one running runs on as it lies "
                  "(Runs On When Let Go), smoking and shaking about (Combat > Enemy Weapons > Chainsaw Engine)."),
        command("Nearly Empty Tank", "impulse 227").help("The chainsaws in your hands left with 5% fuel: to see one stall."),
        command("Report the Chainsaws", "impulse 228").help("Prints each chainsaw in your hands: its fuel, engine, chain and cord."),
        command("Chainsaw Fit", "vr_chainsaw_fit")
            .help("vr_chainsaw_fit: with the chainsaw in the main hand, prints where the off hand must move to take its "
                  "cord and each of its hotspots (two, on the front handle), and how many it has."),
        header("Weapon Instances"),
        command("List Your Weapons", "vr_test_weaponinst 0; impulse 120")
            .help("Prints what has which weapon: your hands, your holsters, the weapons lying near you, each with its id "
                  "and magazine (each weapon is one record that goes where it goes: its blood with it), and how many "
                  "records there are."),
        row(opt::vr_test_weaponinst_slot),
        command("Holster the Main Hand's", "vr_test_weaponinst 1; impulse 120").help("Into that holster, as letting go there does."),
        command("Draw into the Main Hand", "vr_test_weaponinst 2; impulse 120").help("From that holster, as gripping there does."),
        command("Drop the Main Hand's", "vr_test_weaponinst 3; impulse 120").help("As letting go does (a throw at the hand's speed)."),
        command("Take the Nearest Weapon", "vr_test_weaponinst 4; impulse 120")
            .help("The weapon lying nearest you into the main hand."),
        command("Hand Off to the Off Hand", "vr_test_weaponinst 5; impulse 120")
            .help("The main hand's weapon carried by the off hand, as letting go of a two-handed weapon does."),
        command("Take It Back", "vr_test_weaponinst 6; impulse 120").help("The main hand takes the carried weapon's handle."),
        command("Switch Hands", "vr_test_weaponinst 7; impulse 120").help("The main hand's weapon into the off hand (8: back)."),
        header("Presets"),
        command("Gameplay Preset and Classic Quake", "vr_gameplay_preset_test")
            .help("Each level sets every row, Unleashed is the defaults, Custom, My Settings kept and set back, Classic "
                  "Quake and Back to My Settings (the console says \"gameplaypreset: N passed, M failed\"). Your own My "
                  "Settings and settings untouched."),
        command("Classic Quake On and Off", "vr_classic_roundtrip_test")
            .help("In a map: Classic Quake pressed twice, as the hub's board does; then every setting and every texture "
                  "read from a file (the gloves' relief too) as before (\"classicroundtrip: N passed, M failed\")."),
        command("Gore Preset", "vr_gore_preset_test").help("The Gore preset's check (in a map)."),
        command("Presets' State", "vr_graphics_preset_status; vr_gore_preset_status; vr_gameplay_preset_status")
            .help("Which level each preset's settings match, and the rows that differ when Custom."),
        header("Reloading"),
        command("Shotgun in the Off Hand", "impulse 154; wait; vr_test_weaponinst 7; impulse 120; give s 40")
            .help("A loaded shotgun into the off hand and 40 shells: the main hand is free for the ammo pouch."),
        command("Nailgun in the Off Hand", "impulse 156; wait; vr_test_weaponinst 7; impulse 120; give n 100")
            .help("A loaded nailgun into the off hand and 100 nails (impulse 157: the super nailgun, 161 the thunderbolt)."),
        command("Rocket Launcher in the Off Hand", "impulse 160; wait; vr_test_weaponinst 7; impulse 120; give r 40")
            .help("A loaded rocket launcher into the off hand and 40 rockets (impulse 158: the grenade launcher, 159 the "
                  "proximity launcher): empty it, then load it at the muzzle."),
        command("Eject the Off Hand's Magazine", "vr_reload_test 6; impulse 125").help("As its B/Y does."),
        command("Ammo Follows the Magazine Test", "vr_reload_test 51; impulse 125")
            .help("Immersive reloading (ammomags): a gun's ammo switch refused, the pouch in halves (plain right, lava or "
                  "multi left), a lava magazine seated makes the nailgun fire lava nails, the launchers take the other kind "
                  "only once empty; the simple mode and flat play keep the switch (\"ammomags: N passed, M failed\")."),
        command("Empty Nailgun in the Off Hand (Pouch Halves)", "vr_reload_test 52; impulse 125")
            .help("An empty nailgun in the off hand, 50 nails and 30 lava nails, immersive reloading: take a plain magazine "
                  "from the pouch's right half or a lava one from its left and seat it."),
        command("Pouch Kinds Test", "vr_reload_test 56; impulse 125")
            .help("Immersive reloading: the pouch is split in halves only while you carry both kinds (plain nails only, "
                  "both, lava only), and a magazine reload straight from the pouch just past the old tolerance (6.5 cm, "
                  "47 deg) seats (\"pouchkinds: N passed, M failed\"; vr_reload_mode 3)."),
        command("Empty the Off Hand's Gun", "vr_reload_test 5; impulse 125")
            .help("Its magazine back into your ammo (to load it again)."),
        command("Take a Shell (Main Hand)", "vr_reload_test 1; impulse 125")
            .help("As gripping at the ammo pouch does: a shell (or a taped pair) for the off hand's gun."),
        command("Load the Held Shell", "vr_reload_test 2; impulse 125")
            .help("The main hand's shell into the off hand's gun, as at its port."),
        command("Drop the Held Shell", "vr_reload_test 3; impulse 125").help("Let go of, as anywhere but the pouch."),
        command("Put It Back", "vr_reload_test 4; impulse 125").help("As letting go at the pouch: refunded."),
        command("Report", "vr_reload_test 0; impulse 125")
            .help("Prints your shells, the off hand's magazine, what each hand holds, the shells lying about."),
        command("Report the Loose Rounds", "vr_reload_test 14; impulse 125")
            .help("Each loose round's distance from the off hand's load point, how it lies against the way in, and "
                  "whether it passes through the gun; the load point's axis and the way its opening faces."),
        command("Put the Off Hand's Gun Down", "vr_reload_test 20; impulse 125")
            .help("The off hand's gun let go of: it lies as a prop, its rounds with it. Guns lying about load as held "
                  "ones do, by hand and by contact."),
        command("Report the Lying Guns", "vr_reload_test 23; impulse 125")
            .help("Each gun lying about: its magazine, whether its magazine is in, whether it is open, its load point."),
        row(opt::vr_reload_debug),
        toggle("Show Load Points", "vr_reload_show_ports")
            .help("Each held gun's load point and radius, a held magazine's top, an attached magazine's box (blue); the "
                  "pouch's magazines as drawn (white), where pouch reloading finds them (cyan) and their reach (green)."),
        command("Pouch Magazines Report", "vr_reload_pouch_mags; toggleconsole")
            .help("vr_reload_pouch_mags: each magazine drawn in the ammo pouch, where pouch reloading finds it and the "
                  "old row's middle (cm off it), and each gun's load point against the nearest one."),
        toggle("Show the Pouches' Reach", "vr_show_grenade_pouch")
            .help("Spheres where the grenade pouch and the ammo pouch are reached."),
        command("Pouch Layout Check", "vr_ammo_pouch_layout; toggleconsole")
            .help("vr_ammo_pouch_layout: every kind of round in the ammo pouch, 1 to the most: how close the nearest two "
                  "come (still and at the wobble's extremes), how far inside the leather, how far off its middle; the "
                  "rounds' sizes as held. Ends OK or FAIL."),
        row(opt::vr_ammo_pouch_wobble_test),
        header("Tutorial (vrtutorial)"),
        command("The Tutorial", "skill 0; map vrtutorial")
            .help("skill 0; map vrtutorial: the tutorial (a military base by day, 12 lessons and an arena; "
                  "Misc/quakevr/maps/vrtutorial_gen.py), on Easy as the start flow and the hub's button start it. Always a "
                  "single-player game of Quake's campaign, however started (VR_TutorialSinglePlayer)."),
        command("First Start Again", "vr_tutorial_started 0")
            .help("vr_tutorial_started 0: the next start of the game goes to the tutorial, as a new install's first start "
                  "does (the tutorial sets it back to 1 as it loads)."),
        row(opt::vr_tutorial_goto),
        command("Lesson 13: Shooters And Pit", "vr_pickup_test 25")
            .help("vr_pickup_test 25 (in the tutorial): a single-player game; lesson 13's SPIKE and GRENADE buttons' "
                  "shots fired at you (the spike batted back by a swing, the grenade caught), then you are dropped into "
                  "its pit: dead within 1 s. Misc/quakevr/tutorial_start_test.sh runs it after a multiplayer test scene."),
        header("Trailer Scene (vrtrailer)"),
        command("The Trailer Scene", "map vrtrailer")
            .help("map vrtrailer: a bridge across a lake at night, the Super Axe on a pedestal half way (Dawn of the "
                  "Machine's data needed), a grunt on the far islet looking at the water, oblivious until hurt "
                  "(Misc/quakevr/maps/vrtrailer_gen.py). You start empty-handed; recording mode is on there: no tips, no "
                  "wrist messages, no head text."),
        command("Reset Trailer Scene", "vr_trailer_reset 1")
            .help("vr_trailer_reset 1: for a retake: the grunt back where he stood (his body, head, gibs, gun and backpack "
                  "gone), the Super Axe back on its pedestal (out of your hands and holsters), you at the start facing "
                  "along the bridge."),
        row(opt::vr_trailer_log),
        header("Climbing"),
        command("Climbing Test Map", "map vrclimb").help("map vrclimb: rungs, ledges, a jump wall, moving and floating ledges."),
        command("To the Jump Wall", "setpos -40 -310 24 0 0 0; noclip")
            .help("In vrclimb: you facing a wall 96 high, 40 units ahead: walk into it, jump and grab its top (Climbing: "
                  "Mid-Air Grab Window)."),
        command("A Large Crate Ahead", "vr_test_spawn_dist 40; vr_test_spawn 120; impulse 241")
            .help("vr_test_spawn 120: a large crate (65 kg, 48 high) 40 units ahead, a face square to you: climb it "
                  "(Climbing: Climb Props). 121: two stacked, 122: one lying on its side, 123: a small one on a large one, "
                  "124: a small one."),
        command("Two Large Crates Stacked Ahead", "vr_test_spawn_dist 40; vr_test_spawn 121; impulse 241")
            .help("vr_test_spawn 121: two large crates, one on the other (96 high), 40 units ahead."),
        command("A Large Crate on Its Side Ahead", "vr_test_spawn_dist 40; vr_test_spawn 122; impulse 241")
            .help("vr_test_spawn 122: a large crate lying on its side (40 high), 40 units ahead."),
        row(opt::vr_climb_prop_mass),
        row(opt::vr_climb_momentum),
        row(opt::vr_climb_push),
        row(opt::vr_climb_push_weapons),
        row(opt::vr_climb_push_water),
        row(opt::vr_climb_push_strict),
        command("Chest-High Ledge (Push Up)", "map vrmantle; wait60; setpos 48 -18 24 0 90 0")
            .help("map vrmantle: you facing its 48-high block (vrmantle's blocks: 48, 64, 80, 96, 128, 160 high, 160 "
                  "apart along x): push down on its top with a hand or a weapon to climb it (Automatic Mantling; a weapon in the hand, or Only With Weapons off). "
                  "vr_climb_debug 1 logs the holds (\", pushing down on it\") and a fling's height (\"fling apex\")."),
        command("Ledge Too High to Push", "map vrmantle; wait60; setpos 528 -18 24 0 90 0")
            .help("map vrmantle: its 96-high block: too high to push down on, only a grip climbs it (A/B Climbing "
                  "Momentum: pull hard and let go)."),
        header("Weapon Pickups (pickuptest: ... in the console)"),
        command("Every Weapon Pickup Ahead", "vr_pickup_test 1")
            .help("vr_pickup_test 1: every weapon pickup (the mission pack's when loaded) in rows ahead of you, each with "
                  "the same weapon dropped beside it, to compare them (Items: Weapon Pickups Look); their models, "
                  "offsets and boxes printed a second later."),
        command("Next Pair Before You", "vr_pickup_test 3")
            .help("vr_pickup_test 3: you moved before the next pickup and dropped weapon of the row above, for a close look."),
        command("Every Enemy Weapon Dropped Ahead", "vr_debug_box3d 1; vr_pickup_test 4")
            .help("vr_pickup_test 4: every weapon a monster can drop (the grunt's and enforcer's guns, the knights' "
                  "swords, the ogre's chainsaw, the random drops') dropped in rows ahead of you as a death drops it; "
                  "their convex pieces' cut times printed (box3d: ..., read from the disk or cut). Setup's preparation "
                  "run does this on the hub."),
        command("Weapons Lying Near", "vr_pickup_test 5")
            .help("vr_pickup_test 5: each weapon lying within 400 units (a map's, a drop): where it is, how fast it moves, "
                  "the lowest point of its turned drawn box and the floor under it: one sunk into or thrown off what it "
                  "lies on shows."),
        command("Floating Pickup Ahead", "vr_pickup_test 6")
            .help("vr_pickup_test 6: a super shotgun pickup hanging 40 units ahead of you, watched: reach into it slowly and "
                  "grip (Debug > Tunables: Floating Grace Time), or swat it; whether it was taken or knocked loose prints (floatgrab: in the "
                  "console; developer 1 also prints each hand's reach and knock)."),
        header("Damage Credit (dmgcredit: ... in the console)"),
        command("Every Model and Limb Precached", "vr_prepare_models")
            .help("vr_prepare_models: every model of the game's folders (progs/*.mdl) and every monster's limbs loaded now, "
                  "so their skins' normal maps are made and kept on disk (cache/normalmaps) instead of at a map's first "
                  "load. Setup's preparation run does this on the hub (2-3 s; the count and time printed)."),
        command("Every Model of This Campaign Precached", "vr_prepare_models campaign")
            .help("vr_prepare_models campaign: the active campaign's own folder's models (progs/, every subfolder) and "
                  "their limbs loaded now. Setup's preparation does this on the start map of each installed campaign "
                  "with a folder of its own (Dimension of the Machine, Dawn of the Machine)."),
        header("Saves"),
        command("Autosave Now", "vr_autosave_now")
            .help("vr_autosave_now: the autosave the game makes as a level starts or at a quiet moment, made now: the "
                  "same name and rotation (Continue and Load Autosave show it), whatever Autosave, the timing or the "
                  "safety wait say. None in co-op or deathmatch, on Quake VR's own maps or in an Ironman run, as the "
                  "game's."),
        command("What Continue Would Load", "vr_continue_info")
            .help("vr_continue_info: the save the main menu's Continue row and the hub's Continue button load (the newest "
                  "loadable save of a campaign's map, an autosave or your own) and the newer ones passed over, printed."),
        command("List the Saves", "vr_save_info")
            .help("vr_save_info: every save in the game folder and autosave/, each with what it was played as (its "
                  "campaign, its Download Maps package), its map's title and its line in the Load menu, printed."),
        command("List the Autosaves", "vr_autosave_list")
            .help("vr_autosave_list: the Load Autosave menu's list (the rotating autosaves kept, vr_autosave_slots per "
                  "map, newest first; this game's only unless vr_autosave_list_all), printed, and how long reading it "
                  "took; vr_autosave_load <n> loads the n-th."),
        command("List the Autosaves: Cold", "vr_autosave_list cold")
            .help("vr_autosave_list cold: as List the Autosaves, every file read again (as at the menu's first "
                  "opening): its time is the menu's hitch."),
        command("Open the Death Menu", "menu_autosaves death")
            .help("The menu a dead player gets (vr_death_menu): Respawn, Restart the Level, the autosaves; here alive, "
                  "to look at it."),
        header("Nail Pistol"),
        command("A Nail Pistol in Your Hand", "vr_np_test 2").help("A loaded nail pistol in the main hand (and 48 nails)."),
        command("Nail Pistols in Both Hands", "vr_np_test 3").help("A loaded nail pistol in each hand."),
        command("Nail Pistols in the Holsters", "vr_np_test 4")
            .help("A loaded nail pistol in the right hip and the right upper holster (replacing what was there)."),
        command("Empty Nail Pistols: Holstered and Lying", "vr_np_test 6")
            .help("An empty nail pistol in the right hip holster and a loaded one in the right upper; an empty and a "
                  "loaded one lying ahead of you: the empty ones' slides drawn locked back, as in a hand."),
        command("Seat a Magazine in the Nail Pistol", "vr_magslide_test 2")
            .help("A full magazine seated in the gun in your main hand, now: watch it slide home up the grip (its eject button slides it out again)."),
        command("Magazine Slide Self-Test", "vr_magslide_test 1")
            .help("Headless checks: magazines stay on the well's line as the gun turns, reach home and fully out, pop out with the hand's velocity; interrupted slides leave nothing stuck."),
        command("Nail Pistol Self-Test", "vr_np_test 1")
            .help("Headless checks: semi-automatic, the cooldown, 12 hits and a dry 13th, the slide, the magazine cycle, two headshots or three body shots a grunt, armed grunts firing one and a pair (\"nptest: N passed, M failed\")."),
        command("Hang Nails Before Your Eyes", "vr_nail_test 2")
            .help("The nailgun's, the super nailgun's and a lava nail (with Dissolution of Eternity) hung still 40 units ahead "
                  "for 30 s, to judge their size (Nail Size in Flight)."),
        command("Nail Speed and Size Test", "vr_nail_test 1")
            .help("Headless: the nailguns', the nail pistol's and an armed grunt's nails' speed (15-20% above 1750 and "
                  "2600), a nail's hit box (a point; a grunt met only within its box and the tolerance, the middle never "
                  "missed), the nails' drawn size and a dropped backpack lying ahead met only where it is drawn "
                  "(\"nailtest: N passed, M failed\")."),
        command("Nails at a Dropped Backpack", "vr_nail_test 3")
            .help("Headless: a backpack dropped as a monster drops it, settled; nails across and over it meet it only at "
                  "its drawn box as it lies, none beyond it (not the pickup box 15 units wider), none flying through it "
                  "(\"nailtest: N passed, M failed\")."),
        command("Nail Wounds Test", "vr_nail_test 4")
            .help("Headless: the nailgun's, the super nailgun's, the nail pistol's and an armed grunt's nail at a grunt: "
                  "each wound a nail's (a dent and blood), blood spawned, nothing set on fire; a lava nail's a burn "
                  "(\"nailtest: N passed, M failed\")."),
        row(opt::vr_nailslide_debug),
        command("Haste on Every Gun Test", "vr_np_test 7")
            .help("Each gun fired 1.5 s with its trigger held, without Haste then with it: the nailgun, the lightning gun and "
                  "the shotgun 1.4 times as often or more; the nail pistol, the heavy revolver and the flare gun one shot a "
                  "pull, hasted full auto (\"nphaste: N passed, M failed\")."),
        command("Nail Pistol Lava Nails Test", "vr_np_test 8")
            .help("A nail pistol with nails and lava nails: its ammo button (flat play: N) switches it to its lava nails and "
                  "its lava look; three lava nails fired into a box (the lava nails used, the nailguns' lava damage ratio); "
                  "back to nails; with immersive reloading the button is refused, the pouch in halves, a lava magazine seated fires lava "
                  "(\"nplava: N passed, M failed\")."),
        command("Nail Pistol Aim Test", "vr_np_test 5")
            .help("Headless (it moves the mock hands): its nails along the shot line (the red laser), flight and impact within "
                  "0.2 degrees, at several poses and distances, both hands (\"npaim: N passed, M failed\"). In the headset: "
                  "Shots and Damage (vr_debug_shots 1) prints each nail's angle off the shot line and what it carried."),
        header("Ammo Screen Colours"),
        command("Low and Empty Guns in Hand", "vr_ammocolor_test 2")
            .help("A shotgun with a fifth of its magazine in the main hand (its numbers orange) and an empty nailgun in the "
                  "off hand (red): Low Ammo Colours (vr_ammo_color_warn)."),
        command("Ammo Colours Self-Test", "vr_ammocolor_test 1")
            .help("Headless checks: the shotgun, nailgun, nail pistol, revolver and Widowmaker full, at a fifth and empty, "
                  "the off hand, the option off (\"ammocolor: N passed, M failed\"; vr_ammo_color_debug prints each readout)."),
        header("Flare Gun"),
        command("A Flare Gun in Your Hand", "vr_flare_test 2").help("A loaded flare gun (two flares) in the main hand."),
        command("Flare Guns in Both Hands", "vr_flare_test 3").help("A loaded flare gun in each hand."),
        command("Flare Guns in the Holsters", "vr_flare_test 4")
            .help("A loaded flare gun in the right hip and the right upper holster (replacing what was there)."),
        command("Flares Scene", "vr_flare_test 6")
            .help("A flare stuck in the wall ahead, one lying on the floor and one drifting down above you: their lights, "
                  "sparks and smoke (and a loaded flare gun in your hand)."),
        command("Flare Gun Self-Test", "vr_flare_test 1")
            .help("Headless checks: two flares then spent (dry click, the skins), a grunt and a crate set on fire, an "
                  "explosive box set off, a flare stuck in a wall burning its time, one fired up drifting down, the crates' "
                  "flare guns the same each load, an armed grunt firing its flare gun then taking its own gun "
                  "(\"flaretest: N passed, M failed\")."),
        command("Flare Gun Muzzles Test", "vr_flare_test 5")
            .help("Headless: each flare leaves its own barrel's muzzle (the top's first) along the barrels "
                  "(\"flaremuzzle: N passed, M failed\")."),
        header("Heavy Revolver"),
        command("A Heavy Revolver in Your Hand", "vr_rv_test 2").help("A loaded heavy revolver in the main hand (and 36 shells)."),
        command("Heavy Revolvers in Both Hands", "vr_rv_test 3").help("A loaded heavy revolver in each hand."),
        command("A Heavy Revolver Swung Out", "vr_rv_test 4")
            .help("One in the main hand with its cylinder swung out, live and spent shells in it (immersive reloading on it: "
                  "vr_reload_mode_revolver 3)."),
        command("An Armed Grunt With One", "vr_rv_test 5").help("An armed grunt with a heavy revolver, 200 units ahead."),
        command("Heavy Revolver Self-Test", "vr_rv_test 1")
            .help("Headless checks: double action, its rate, the hammer, the cylinder turning, a click on an empty chamber, "
                  "B/Y out and its shells dropped, single shells into the chambers, a spin, the flicks home and out, chamber "
                  "tracking, the muzzle up dropping spent and live shells, the flicks' thresholds, a grunt to one headshot "
                  "(popped) or two body shots, an ogre to 4-5, an armed grunt firing one (\"rvtest: N passed, M failed\")."),
        command("Reload Options Self-Test", "vr_rv_test 7")
            .help("Headless checks of Spent Shells First (the spent ones out first, then the live ones) and Slug Pairs (two "
                  "chambers at once, one kept in the hand if only one is empty), and both off as before (\"rvreload: N "
                  "passed, M failed\")."),
        header("Crowbar"),
        command("A Crowbar in Your Hand", "impulse 167").help("A crowbar in the main hand (impulse 187: the off hand)."),
        command("Drop a Crowbar Ahead", "impulse 217")
            .help("A crowbar dropped 48 units ahead of you, as a crate or a map places one (QC VR_Crowbar_Spawn), then the "
                  "report below."),
        command("Take the Nearest Crowbar", "impulse 216").help("The crowbar lying nearest you into an empty hand."),
        command("Report the Crowbars", "impulse 218").help("Prints each crowbar lying about and whether your hands hold one."),
        command("Hotspot Fit", "vr_hotspot_fit")
            .help("vr_hotspot_fit: the weapon in the main hand (any): where the hand and the fist are on its model, its "
                  "tip's distance, and where the off hand must move to take each hotspot (a blade: its ends and middle)."),
        header("Enemy Guns"),
        command("A Grunt's Gun in Your Hand", "impulse 165")
            .help("A full grunt's burst rifle (Enemy Weapons: Rounds) in the main hand (impulse 185: the off hand)."),
        command("An Enforcer's Rifle in Your Hand", "impulse 166")
            .help("A full enforcer's laser rifle (Enemy Weapons: Shots) in the main hand (impulse 186: the off hand)."),
        command("Take the Nearest Enemy Gun", "impulse 212")
            .help("The grunt's gun or enforcer's rifle lying nearest you (dropped) into an empty hand, its ammo as it "
                  "was."),
        command("Report the Enemy Guns", "impulse 213").help("Prints each enemy gun in your hands and its ammo."),
        command("One Shot Left", "impulse 214").help("The enemy guns in your hands left with one shot: to see one run dry."),
        command("Weapon Effects Test", "vr_weaponfx_test 1 3")
            .help("vr_weaponfx_test 1 3: the main hand's weapon kicks and flashes as if it fired (its Effects), with 3 "
                  "tracers (no shot)."),
        command("Gunfire Particles: Shotgun", "vr_gunfx_test 4")
            .help("vr_gunfx_test <weapon id> [count]: a shot's gunfire particles 48 units ahead of you (4 the shotgun)."),
        command("Gunfire Particles: Rocket", "vr_gunfx_test 10").help("vr_gunfx_test 10: the rocket launcher's, with its backblast."),
        command("Gunfire Particles: Thunderbolt", "vr_gunfx_test 11").help("vr_gunfx_test 11: the energy guns' arcs (no smoke)."),
        command("Nearest Monster Fires a Rocket Tube", "vr_gunfx_monster_test 1")
            .help("vr_gunfx_monster_test [rocket]: the nearest grunt, enforcer or AD soldier fires its own gun's effects (1: "
                  "as a rocket tube, AD's rocket soldier's: flash, smoke, backblast out of the gun's back). Nothing else happens."),
        command("Impact Where You Look: Bullet", "vr_impact_test 0 3")
            .help("vr_impact_test <0 bullet, 1 nail, 2 super nail, 3 bolt> [count] [material] [spread]: what that hit throws "
                  "up off the surface you look at, and its sound there, by its material (vr_impacts.cpp)."),
        command("Impact Sounds: Six Pellets Spread", "vr_impact_test 0 6 stone 40")
            .help("vr_impact_test 0 6 stone 40: six bullet hits 40 units apart in one frame on what you look at: two "
                  "sounds, the rest capped (vr_debug_gunsfx 1 prints \"impsnd ...\" for each)."),
        command("Impact Where You Look: Bolt Haze", "vr_impact_test 3 8").help("vr_impact_test 3 8: the thunderbolt's ozone haze."),
        row(opt::vr_debug_impacts),
        command("Every Hit Ladder on Every Material", "vr_impact_qc_test 1")
            .help("vr_impact_qc_test 1: a bullet, a nail, a blow, a projectile pellet, a splash and a blunt blow's sounds "
                  "on the world, wood, metal, flesh, armour, a torch and a grenade, in a row ahead of you, each printed "
                  "(vr_impacts_test.qc)."),
        row(opt::vr_debug_gunfx),
        command("Revolver Spin Test", "vr_revolver_twirl_test")
            .help("vr_revolver_twirl_test (the VR mock; the heavy revolver given): a pitch flick spins it, a second adds "
                  "speed, one the other way brakes, it comes home pointing forward, the trigger catches it sooner and "
                  "fires nothing, a moving hand, a fresh shot or a roll (which swings the cylinder out) spin nothing."),
        command("Revolver Spin Test 2", "vr_revolver_twirl2_test")
            .help("vr_revolver_twirl2_test (the VR mock, in the Revolver spin scene): synthetic spin and close flicks "
                  "classified, the spin's index bend and the fingers' dodge, the early stop, a lateral flick and the "
                  "cylinder's close flick spinning nothing, the nail pistol and the flare gun spinning round their pivots."),
        command("Per-Weapon Recoil Test", "vr_recoil_test")
            .help("vr_recoil_test: the main hand's weapon's own Recoil Kick Back and Muzzle Rise move its recoil only "
                  "(no other weapon's), Recoil Amount scales it, its Return Time 2x / 0.5x takes twice / half as long "
                  "back to rest, and the old multipliers converted (this start's config too) draw the same kick; "
                  "prints PASS/FAIL lines and puts every value back."),
        command("Print Two-Handed Recoil", "vr_recoil_2h_print")
            .help("vr_recoil_2h_print: each hand's weapon as held now: how much it is held in both hands (the other "
                  "hand gripping it at a hotspot or anywhere on it), and the shares of kick back, muzzle rise, return "
                  "time and haptics its next shot takes (1: one-handed)."),
        command("Gunfire Sound and Punch Test", "vr_gunsfx_test")
            .help("vr_gunsfx_test: every shot's layers and room tail, the variation, the casings by surface, the dry "
                  "click, every weapon's haptic punch curve; prints FAIL lines and a verdict, puts every setting back."),
        row(opt::vr_debug_gunsfx),
        row(opt::vr_debug_weaponfx),
        row(opt::vr_autopump_hold),
        row(opt::vr_debug_weapon_frame),
        row(opt::vr_model_watch),
        command("Model Watch Status", "vr_model_watch_status")
            .help("vr_model_watch_status: the model files watched for Read Models Again When Saved, the changes seen, "
                  "the models read again and the time the watch took."),
        command("Edit in Blender", "vr_edit_in_blender")
            .help("vr_edit_in_blender: opens the source .blend of the weapon in your main hand (or, with none, of the "
                  "model you look at) in Blender (vr_blender_path; empty: the newest installed). Ctrl+S there and the "
                  "game reads it again. vr_edit_in_blender <model> | look for another."),
        command("Edit Looked-At Model in Blender", "vr_edit_in_blender look")
            .help("vr_edit_in_blender look: the source .blend of the model nearest where you look (a monster, a "
                  "prop, an item), opened in Blender."),
        command("Edit Skin in Paint Program", "vr_edit_skin")
            .help("vr_edit_skin: the skin of the weapon in your main hand (or of the model you look at, the skin it "
                  "wears) opened in your paint program through Blender (the add-on's Skin Editor; else Krita, "
                  "Aseprite, GIMP or Photoshop). Save it there: Blender saves the .blend, which exports, and the game "
                  "reads it again. vr_edit_skin <model> | look [skin] for another."),
        command("Edit Looked-At Model's Skin", "vr_edit_skin look")
            .help("vr_edit_skin look: the skin the model nearest where you look wears, opened in your paint "
                  "program."),
        row(opt::vr_blender_link),
        command("Hide the Model from Blender", "vr_model_show")
            .help("vr_model_show: hides the model Blender's Show in Game (or vr_model_show <model>) drew in front of "
                  "you."),
        row(opt::vr_debug_draw_blend),
        command("Kick Cancel Test", "vr_kickcancel_test")
            .help("vr_kickcancel_test: every kicking gun's model drawn at each of its frames keeps its body where its rest "
                  "frame draws it (its parts may move); prints each model's body, parts and kicked frames, and a verdict."),
        header("Flung Props"),
        row(opt::vr_test_fling_speed),
        row(opt::vr_test_fling_at),
        row(opt::vr_test_fling_away),
        command("Two-Handed Throw", "developer 1; impulse 204")
            .help("A gib ahead of you as if just thrown with both hands: prints (2h test:) whether each hand may strike "
                  "and the gib can be struck, now and 0.5 s later (Throwing and Physics: Two-Handed Throws)."),
        command("Gib in the Off Hand", "developer 1; impulse 252")
            .help("A gib or head (each press the next kind), or the prop Which Gib picks, in your off hand: take it "
                  "with the other hand too and throw it with both, or let go with the first hand and grip it again. "
                  "'gib:' lines say what burst it (Real Gib, below)."),
        row(opt::vr_test_held_pick),
        row(opt::vr_test_held_hand),
        row(opt::vr_test_held_destroy),
        command("Fling the Nearest Prop", "impulse 232")
            .help("Sends the loose prop nearest you (put a box there first) at it, as if batted or knocked flying; "
                  "developer 1 prints the hit (prop: flung ...)."),
        row(opt::vr_test_throw_up_speed),
        row(opt::vr_test_throw_up_body),
        command("Throw the Nearest Prop Up", "developer 1; impulse 222")
            .help("The loose prop nearest you thrown straight up as yours from just over your head: it falls back on you "
                  "and hurts you (Your Throws Spare You For, on Throwing and Physics). Prints the throw and the hit."),
        header("Embedded Blades"),
        command("Embedded Blades Check", "vr_embed_test 1")
            .help("Destructive: in the open with god and notarget (vrtesthall): swords thrown at the wall ahead (point first, "
                  "flat, by the hilt; its sag), at a live body, a corpse, a knocked down one, a ragdoll; dying, gibbing and "
                  "cutting with one in; a plate; vr_embed 0. Prints embedtest: N passed, M failed."),
        command("Wound Stream Check", "vr_embed_test 22")
            .help("Destructive: a grunt ahead with a blade's stick state and no throw: its wound runs the blood stream, past any timed "
                  "one; out, removed or dead it stops. Prints embedstream: N passed, M failed."),
        command("Held Stabs and Swung Axes Check", "vr_embed_test 7")
            .help("Held stabs and swung axes with the hand driven by the mock: what sticks, the hold's slide, coming free, letting "
                  "go, gripping again, plates, bodies dying or going with it held, vr_embed 0. Prints embedheld: N passed, M failed."),
        command("Moving the Body Check", "vr_embed_test 11")
            .help("Stabs and swings that stagger or don't, pulling and pushing a staggering body, knocked down with it held, dragging "
                  "a standing body, past arm's reach, your speed, a dead body, a heavy one, a boss, vr_embed 0. Prints embedmove: N "
                  "passed, M failed."),
        command("Blade Hold Strength Check", "vr_embed_test 27")
            .help("How closely a body follows the hand on a stuck blade, by Blade Hold Strength and the Moving: tunables: a staggering "
                  "grunt and a dead one, a deep sword and an axe, swung sideways, lifted over your head, pulled slowly. Prints each "
                  "case's follow and lag, then embedforce: N passed, M failed."),
        command("Skewered Gibs Through Stick Turns Check", "vr_embed_test 29")
            .help("A gib on the sword in the hand, then a smooth turn, snap turns, a move and both with the sticks: the drawn gib stays "
                  "on the drawn blade (vr_embed_probe_skew). Prints embed1108b: N passed, M failed."),
        command("Blades in Crates by the Handle, Gibs by the Other Hand Check", "vr_embed_test 34")
            .help("Destructive: in the open with god and notarget (vrtesthall): a gib on the sword taken by the other hand only at its "
                  "drawn model, the hand drawn on its surface; a sword stabbed into a crate and held by its handle: the handle in "
                  "the hand, the crate dragged, the crate pushed takes the blade. Prints propblade: N passed, M failed."),
        command("Blades in Crates and Barrels Check", "vr_embed_test 30")
            .help("Destructive: in the open with god and notarget (vrtesthall): a sword stabbed into a crate, held, dragged, lifted, let "
                  "go of, pulled out, the crate broken; an axe into a barrel; Crates: Blades Stick off. Prints embedprops: N passed, M "
                  "failed."),
        command("Embedded Blades: Skewering Check", "vr_embed_test 21")
            .help("Destructive: in the open with god and notarget (vrtesthall): stabs gibs onto a held sword, up to its most, slashes "
                  "another, takes one off with the other hand, switches weapon. Prints embedskewer: N passed, M failed."),
        command("Embedded Blades: the Hand on the Handle Check", "vr_embed_test 33")
            .help("Destructive: in the open with god and notarget (vrtesthall): a sword stabbed into a grunt and held as it dies, lifted "
                  "20 units, level and with the wrist turning: the handle stays in the real hand, the body comes; the hand on the handle "
                  "is drawn as it held the sword. Prints embedgrip: N passed, M failed."),
        command("Crystal Lance Fired While Stuck Check", "vr_embed_test 77")
            .help("Headset (mock or real) with Dwell's data, destructive: in the open with god and notarget (vrtesthall): the "
                  "Lance charged in the hand then stabbed into a grunt, and stabbed then charged: let go full, one bolt from the "
                  "stuck Lance's tip, 6 cells, the grunt hit; the hand off it fires nothing; pulled out charging, fired from the "
                  "hand. Flat-screen: vr_embed_test 78. Prints embedfire: N passed, M failed."),
        command("Weapon Identity: Lay Every Weapon Sharing an Id", "vr_ad_test 236")
            .help("Lays in front of you every weapon that shares a weapon id with another (the Super Shotgun, Dwell's Rotary "
                  "Shotgun, AD's Widowmaker; the Thunderbolt, the Crystal Lance, the Plasma Gun; the axe and AD's), as the "
                  "toolgun lays them: whichever packs' data is here. Take them in any order, holster, draw, save and load: each "
                  "stays itself (weaponident)."),
        command("Weapon Identity Check", "vr_ad_test 235")
            .help("Headset (mock: both grips held), destructive: every pair of weapons sharing a weapon id taken by the two "
                  "hands in both orders, one holstered and drawn, a weapon key away and back, 4 frames on; then six at once in "
                  "the holsters, saved (weaponident_test.sav) and loaded, twice. Prints weaponident: N passed, M failed."),
        command("Flat Dual Wielding: an Embedded Blade Keeps Its Hand Check", "vr_embed_test 52")
            .help("Flat-screen play only, destructive: in the open with god and notarget (vrtesthall): an axe in one hand and a shotgun "
                  "in the other, the axe swung into a grunt and held: the hand stays drawn on it, the gun one-handed, the ironsight "
                  "refused; pulled out: dual wielding again; let go: the free hand on the gun, the ironsight back. Prints embeddual: N "
                  "passed, M failed."),
        command("Reverse Grip (Blade Down) Check", "vr_embed_test 42")
            .help("Destructive: in the open with god and notarget (vrtesthall): a dagger caught blade down is held reversed, caught "
                  "blade up upright; a force grab's catch upright; the eject button flips the grip (turned over frames); holstered and "
                  "drawn it keeps it; a reversed sword's downward stab sticks and the hand on its handle is drawn as it held it. Prints "
                  "revgrip: N passed, M failed."),
        command("Embedded Blades: the Edges Check", "vr_embed_test 13")
            .help("Destructive: vr_embed off during a hold, a body and its holder through a teleporter, armed enemies, a body going, "
                  "real two-handed stabs, stabs on a knocked down body and an active ragdoll, the other hand on the body, bullet time. "
                  "Prints embededge: N passed, M failed."),
        command("Sword in a Wall and a Corpse", "vr_embed_test 2")
            .help("A sword thrown into the wall ahead and one into a corpse beside it, to look at."),
        header("Thrown Axe"),
        row(opt::vr_test_axe),
        row(opt::vr_test_axe_speed),
        row(opt::vr_test_axe_what),
        row(opt::vr_test_axe_weapon),
        row(opt::vr_test_axe_damage),
        row(opt::vr_test_axe_at),
        row(opt::vr_test_axe_dist),
        row(opt::vr_test_axe_up),
        command("Throw an Axe", "impulse 209").help("An axe thrown straight ahead from your eyes (not yours: a new one)."),
        command("Hand on the Stuck Axe", "impulse 207")
            .help("Moves you so that your main hand is on the handle of the nearest stuck axe: grip to pull it out."),
        command("Report the Axes", "impulse 208").help("Prints each thrown axe: what it is stuck in, where (developer 1)."),
        command("Push the Props Axes Are In", "vr_test_axe_host 1; impulse 208")
            .help("Each prop an axe is stuck in (a box, a crate, a pickup) is pushed up and across: the axe moves with it "
                  "(Report the Axes again to see; vr_test_axe_host 1)."),
        command("Break the Props Axes Are In", "vr_test_axe_host 2; impulse 208")
            .help("Each prop an axe is stuck in is broken (an explosive box blows up, a crate breaks, a pickup is taken by "
                  "you): the axe falls (vr_test_axe_host 2)."),
        command("Slide the Nearest Prop", "vr_physics_fling nearest 150")
            .help("Sends the loose prop nearest you skidding along the floor the way you face, at 150 units/s (5.7 m/s): "
                  "its scrape (Physics Sounds; Logs: Physics Sounds prints it)."),
        header("At You"),
        row(opt::vr_test_projectile),
        row(opt::vr_test_projectile_side),
        command("Fire at Me", "impulse 246").help("Fires the Projectile at you now."),
        command("Make an Ogre Throw", "impulse 240").help("The nearest ogre or zombie throws at you now."),
        row(opt::vr_test_grenade_shot),
        command("Shoot the Nearest Grenade", "developer 1; impulse 210")
            .help("Fires the Grenade Shot at the nearest grenade (an ogre's in flight: Fire at Me with the Ogre's Grenade "
                  "first; yours; a dud). Prints what it shot, how far, its shot box (impulse 210)."),
        row(opt::vr_test_grenade_dist),
        row(opt::vr_test_grenade_height),
        row(opt::vr_test_grenade_yours),
        command("Drop a Dud Ahead", "developer 1; impulse 211")
            .help("Takes a hand grenade from your pouch into your empty off hand, lets go of it unarmed (a dud), and puts it "
                  "on the floor ahead: a trap to shoot from afar (impulse 211)."),
        header("Getting Hit"),
        command("Hit Me From the Left", "vr_pain_test 15 90")
            .help("vr_pain_test 15 90: a 15 point hit from your left (no damage): the hands knocked right, the left one more; "
                  "the controllers buzz (When You're Hit, Damage and Knockback)."),
        command("Hit Me From the Right", "vr_pain_test 15 -90").help("vr_pain_test 15 -90: as above, from your right."),
        command("Hit Me From Ahead", "vr_pain_test 15 0").help("vr_pain_test 15 0: from ahead: both hands knocked back."),
        command("Rocket From Ahead", "vr_pain_test 80 0").help("vr_pain_test 80 0: a big hit: the Largest Knock."),
        command("Fall", "vr_pain_test 10 none").help("vr_pain_test 10 none: a hit from no direction (a fall, lava): the hands drop."),
        row(opt::vr_debug_pain),
        header("Grappling Hook"),
        command("Report the Hooks", "impulse 239")
            .help("Prints every hook: its state, what it is in, where its gun is, the "
                  "rope's length and path (needs Developer Messages)."),
        command("Print the Ropes", "vr_grapple_rope_dump; vr_grapple_rope_draw_dump")
            .help("Prints each rope's corners (the server's) and its drawn chain: points inside the world, pieces through it."),
        header("Climbable Ropes"),
        command("Print the Climbable Ropes", "vr_rope_info")
            .help("vr_rope_info: each climbable rope and chain (a map's, the toolgun's): its settings, its top and bottom, how fast it moves."),
        command("Hang a Rope Ahead", "vr_rope_spawn 0")
            .help("vr_rope_spawn: a rope hung from the ceiling 96 units ahead (the toolgun's Rope Settings), to climb: grip it with either hand, "
                  "hand over hand up or down; let go or jump off mid-swing to keep its speed."),
        command("Hang a Chain Ahead", "vr_rope_spawn 1")
            .help("vr_rope_spawn 1: the same, a chain (drawn as links, climbed the same)."),
        command("Test Climbing Hands and Weapons", "vr_climbhands_test")
            .help("vr_climbhands_test (flat-screen play, on vrropes or vrtesthall): a weapon held in both hands, walked into a rope "
                  "(vrtesthall: its ladder): the helping hand eases off the grip onto it and back after the jump off "
                  "(vr_climb_2h_release_time); a weapon in each hand: no climb (Climbing Needs A Free Hand). Prints PASS/FAIL lines."),
        command("Test the Climbable Ropes", "vr_rope_test")
            .help("vr_rope_test: a rope and a chain made 128 units ahead, settled, thrown by an explosion, shot, pushed by a crate and a dog; "
                  "the client's copy compared (best in vrropes: its own ropes counted too). Prints PASS/FAIL lines."),
        command("Test Idle Ropes Cost Nothing", "vr_rope_idle_test")
            .help("vr_rope_idle_test (map vrropes): more ropes and chains hung, you put in a far corner facing away; once every rope "
                  "sleeps, its cost counted asleep and then awake (vr_rope_sleep 0): steps, sends, builds, draws, times (rope_idle: cost "
                  "lines); then an explosion, a shot, a body, a carried top, a player near, a pole's top moved each wake a sleeping one "
                  "that very frame. Prints PASS/FAIL lines."),
        command("Test Rope Shadows", "vr_rope_shadow_test")
            .help("vr_rope_shadow_test (map vrropesdemo): a test light beside the nearest chain, then rope: Off and Flashlight "
                  "draw no rope into its shadow tiles, All Lights does (texels in front of the world: a shadow); a light "
                  "reaching no rope draws none; your flashlight on: the chain in its tile. Prints PASS/FAIL lines."),
        command("Rope Shadow Test Light", "vr_rope_shadow_light")
            .help("vr_rope_shadow_light [side] [radius] [up]: a lasting light 24 units right of the rope you look at, its shadow "
                  "falling magnified on what is behind it (Graphics > Shadows > Rope Shadows: All Lights)."),
        command("Remove the Rope Shadow Light", "vr_rope_shadow_light 0"),
        command("Print Rope Shadows", "vr_rope_shadow_info")
            .help("vr_rope_shadow_info: the last frame's shadowed lights, the ropes made into shadow tubes, the tiles and draws."),
        command("Rope Shadows Cost", "vr_rope_shadow_bench")
            .help("vr_rope_shadow_bench [frames] [mode]: the frame's time with Rope Shadows off, then on (All Lights)."),
        toggle("Idle Ropes Sleep", vr_rope_sleep)
            .help("vr_rope_sleep: ropes, chains and poles at rest with no player near and nothing on them sleep (not stepped or sent), "
                  "and only the ones in view are built and drawn. Off: every one stepped, built and drawn every frame (to compare)."),
        command("Test the Flat-Screen Rope Climb", "vr_climb_stamina 0; vr_rope_flat_test")
            .help("vr_rope_flat_test (flat-screen play, map vrropes; climbing stamina turned off): a rope walked into, climbed up and down, "
                  "then rope to rope on the swinging row (pumped, let go at the peak, the next caught). Prints PASS/FAIL lines."),
        command("Test the Rope Climb Across Maps", "vr_rope_hop_test")
            .help("vr_rope_hop_test [mode] [seats 1|2] [each] (flat-screen play): the flat rope climb in vrropes, then flat "
                  "scenarios, other maps, a mantle in vrmantle and a disconnect in one game, then vrropes and the climb again "
                  "(a mantle's hand plant once stayed on and drew the next rope's hands off it). `- 2`: two flat seats in "
                  "coop, the second on a rope of its own. Ends on a `vr_rope_hop_test: N passed, M failed` line."),
        command("Test a Chain Down a Hole (e4m1)", "vr_climb_stamina 0; vr_rope_wall_test")
            .help("vr_rope_wall_test [x y z yaw length] (flat-screen play, map e4m1): his permanent chain (down the hole at the "
                  "start) taken in the air, climbed down, swung each way, up and down again; every frame no piece of it "
                  "inside the world (it bends round the hole's rim). Ends on a `vr_rope_wall_test: N passed, M failed` line."),
        command("Test a Rope by the Bridge (e1m1)", "vr_climb_stamina 0; vr_rope_wall_test e1m1")
            .help("vr_rope_wall_test e1m1 (flat-screen play, map e1m1): his permanent rope by the bridge, walked into from "
                  "it, climbed up, swung each way, down under the bridge, swung there and up again; every frame no piece "
                  "of it inside the world (round the bridge's lower edge, off the shaft's wall). Ends on a "
                  "`vr_rope_wall_test: N passed, M failed` line."),
        command("Test a Strung Rope Cut Ahead (vrropesdemo)", "vr_climb_stamina 0; vr_rope_wall_test vrropesdemo_cutahead")
            .help("vr_rope_wall_test vrropesdemo_cutahead (VR, map vrropesdemo): Beat 4's strung rope taken with one "
                  "hand and cut 40 units ahead of it: he and the part he holds fall from its top (not held straight in "
                  "the air). Ends on a `vr_rope_wall_test: N passed, M failed` line."),
        command("Test the Tarzan Swing (vrropesdemo)", "vr_climb_stamina 0; vr_rope_wall_test vrropesdemo_swing")
            .help("vr_rope_wall_test vrropesdemo_swing (VR or flat-screen play, map vrropesdemo): Beat 4's high rope taken "
                  "with one hand, cut behind you, the swing down measured (the body's speed, the rope's at the hand), let "
                  "go by a jump once risen past the bottom; the swing keeps its momentum (VR as the flat screen) and you land "
                  "across the chasm. Ends on a `vr_rope_wall_test: N passed, M failed` line."),
        command("Test Blasted Rope Anchors (vrmantle)", "vr_geomod 1; map vrmantle; wait15; god; notarget; vr_rope_anchor_test")
            .help("vr_rope_anchor_test [nosave|ride] (geomodropes; map vrmantle, vr_geomod 1): ropes strung and hung against "
                  "its walls and ceiling, their anchors carved away one by one: a strung rope whose one end goes hangs from "
                  "the other and is climbed there, one whose every anchor goes falls loose (not climbable) and lies on the "
                  "floor; then saved and loaded, each as it was. `ride` (flat-screen play): you climb a slanted rope, its "
                  "floor anchor is carved, you swing with it. Ends on a `vr_rope_anchor_test: N passed, M failed` line."),
        command("Test Protection Hugs Its Door (e1m1)",
                "vr_geomod 1; map e1m1; wait15; god; vr_geomodprotect_test hug; vr_geomodprotect_test look 6")
            .help("vr_geomodprotect_test hug (geomodprotect2): the green armour room's wall by the secret door blasted "
                  "three times: it opens (no reinforced core); the secret door's own wall keeps its core. Leaves you "
                  "facing the opened wall. Ends on `geomodprotect_hug: N passed, M failed`."),
        command("Test Unrestricted Destruction (e1m2)", "vr_geomod 2; map e1m2; wait15; god; vr_geomodprotect_test extreme")
            .help("vr_geomodprotect_test extreme (geomodprotect2, Destructible World: Unrestricted): no reinforced concrete; "
                  "the walls by a key door and a secret door blasted open; every key and secret door can be blown off. "
                  "Sets Destructible World to Unrestricted. Ends on `geomodprotect_extreme: N passed, M failed`."),
        command("Test Momentum Strikes (vrtesthall)", "map vrtesthall; wait60; god; notarget; vr_systems_test 95")
            .help("vr_systems_test 95 (VR, map vrtesthall): the sword held still; a real rocket jump carries it past a "
                  "grunt (cut down), a snap turn swings it into one (no blow), a 300-unit fall point down onto one (the "
                  "arm hanging down: a stab by momentum, you land beside him). Ends on a `momentumlive: N passed, M "
                  "failed` line."),
        command("Test a Rope Swing's Strike (vrropesdemo)", "map vrropesdemo; wait60; god; notarget; vr_systems_test 96")
            .help("vr_systems_test 96 (VR, map vrropesdemo): the Tarzan swing (the off hand on Beat 4's rope, cut behind "
                  "you) carries the sword, held still out to the side, into a grunt held in the air ahead: a blow by "
                  "momentum that cuts him down; the contact speed printed. Ends on a `momentumrope: N passed, M failed` "
                  "line."),
        command("Test a Chain's Link Spacing (vrropesdemo)", "vr_chain_gap_test")
            .help("vr_chain_gap_test (map vrropesdemo): Beat 1's chain laid with its last links bunched on the ledge above "
                  "(as a throw left it), then a chain three times the drop long hung ahead of you (a heap on the floor); "
                  "after 5 s each link is at least 95% of its spacing apart and the links lie still. "
                  "`vr_chain_gap_test off`: the same without the fix (both fail). Ends on a `vr_chain_gap_test: N passed, "
                  "M failed` line."),
        command("Test Floating Pickups Ride Lifts (e1m4)", "vr_push_float_test")
            .help("vr_push_float_test (map e1m4): the start's two panel triggers touched, the train under the armour "
                  "goes down; the armour, floating at Item Float Height over it, comes down with it as in Quake and "
                  "floats as high over it. Ends on a `vr_push_float_test: N passed, M failed` line."),
        command("Test Chained Weapons Coming Home (water, lava, saves)", "vr_magholster_test")
            .help("vr_magholster_test (maps e1m1, e2m6, e3m4): the right hip's weapon bound to its magnetic holster and "
                  "let go of on the floor, into deep and shallow water, lava and slime, drifting across deep water, from "
                  "a swimming player's hand, through saves (in the air, at rest, afloat, in its flight home) and a level "
                  "change: each time it comes home, never while still moving. Ends on a `vr_magholster_test: N passed, "
                  "M failed` line."),
        command("Test a Hand Reaching onto a Ledge (e1m1, VR)", "vr_hand_reach_test")
            .help("vr_hand_reach_test (VR, map e1m1): before the secret alcove's ledge (the nails), the main hand put over "
                  "the ledge at chest height must get there (it was pushed back out); put into the ledge, the back wall "
                  "and a side wall it must stay out. Ends on a `vr_hand_reach_test: N passed, M failed` line."),
        command("Test Riding the Chains Hard (vrropesdemo, VR)", "vr_chain_ride_test 1 60")
            .help("vr_chain_ride_test [seed] [seconds] [off] (VR; it loads vrropesdemo afresh itself, so a seed always "
                  "plays the same): 60 s of the demo's two chains taken, "
                  "swung back and forth, pulled on, taken again lower and higher, let go of and caught as they swing, "
                  "their tails whipped (you are made god for Beat 2's lava). Every frame no link may come under 60% of its "
                  "spacing, the part over your hands included. `off`: the holds kept slack as before the fix (the links "
                  "bunch). Ends on a `vr_chain_ride_test: N passed, M failed` line."),
        command("Test Slamming the Chain Into the Wall (vrropesdemo, VR)", "vr_chain_slam_test 1")
            .help("vr_chain_slam_test [seed] [off] [trace] (VR, map vrropesdemo): you run at the first chain, take it "
                  "low and swing into the wall ahead, hold on, let go. Held, you're never thrown back faster than you "
                  "came; let go, its links settle evenly spaced (95-105%). Seed 1 is the take of his note, others vary "
                  "the grab and pump the swing. `off`: as before the fix. `vr_rope_info` prints the bunched-link "
                  "counter. Ends on a `vr_chain_slam_test: N passed, M failed` line."),
        command("Test Slamming the Tower Rope Into the Tower (vrstart, VR)", "vr_rope_slam_test 1")
            .help("vr_rope_slam_test [seed] [off] [trace] (VR, map vrstart): the same run, hold and let go on the "
                  "wooden tower's rope, run at the tower's legs and braces. Held, the rope's pieces stay at least 85% "
                  "of their spacing and you're never snapped faster than you came; let go, they settle evenly spaced. "
                  "`off`: as before the fix. Ends on a `vr_rope_slam_test: N passed, M failed` line."),
        command("Test Rope Messages Stay in Step (any time)", "vr_rope_wire_test")
            .help("vr_rope_wire_test (no map needed): a rope's rest lengths written and read back leave the network "
                  "message in step (none, one shared, each its own, over 255), and a rope's message fits the room "
                  "reserved for it without over-reserving. Ends on a `vr_rope_wire_test: N passed, M failed` line."),
        toggle("Chains Bend Round Edges", vr_rope_wrap)
            .help("vr_rope_wrap: a climber's rope or chain bends round the world's edge between its top and him (a hole's rim, "
                  "a ledge's lip) and he swings round it. Off: it hangs straight from its top to his hands, through the edge."),
        command("Test the Poles' Solidity", "vr_pole_solid_test")
            .help("vr_pole_solid_test (map vrropes): each pole's collision boxes on it, a player's box and a shot stopped by them, "
                  "their material (wood, metal), walking under the level pole, the navmesh's obstacles; the chains stopping "
                  "shots, blows and a nail (sparks) while bodies pass them. Prints PASS/FAIL lines."),
        command("Test What Is Climbable", "vr_climbable_test")
            .help("vr_climbable_test (any map): a rope, a chain, a pole and a mod's rope's pole (misc_rope's: drawn by its "
                  "model) spawned over you: each climbable by its capability set at spawn, made by the server and sent to "
                  "you; the mod's rope's pole unsolid, a rope's sounds, not drawn twice. Ends \"climbable_test: N passed, M failed\"."),
        command("Test Falling Beside a Pole", "vr_climb_stamina 0; vr_pole_fall_test upright")
            .help("vr_pole_fall_test upright (map vrropes; flat-screen play for the jump cases; 'slant' in the console for a slanted pole): "
                  "jumped off a pole with keys held and set beside it in the air; every frame he falls at gravity's pace (no slow slide "
                  "against its boxes), and after the jump the same pole is taken again. Prints PASS/FAIL lines."),
        command("Test the Rope and Chain Sounds", "vr_rope_sound_test")
            .help("vr_rope_sound_test: a rope and a chain made ahead; gripped (the chain's metal grip, the rope's slap; a rope is silent "
                  "to a headset's grip), then pushed swinging (the chain's links clink, rate-limited; the rope stays quiet). Prints PASS/FAIL lines."),
        header("Stamina"),
        info([]() -> const char* { return staminaReadout(); }),
        command("Deplete Stamina", "vr_stamina_set 0")
            .help("vr_stamina_set 0: no stamina left (tired arms: heavy hands; shaking while you hang). Hanging with none, your hands let go."),
        command("Nearly Empty", "vr_stamina_set 0.1")
            .help("vr_stamina_set 0.1: a tenth of your stamina left, enough to hang a moment."),
        command("Half Stamina", "vr_stamina_set 0.5").help("vr_stamina_set 0.5: half your stamina left."),
        command("Quarter Stamina", "vr_stamina_set 0.25")
            .help("vr_stamina_set 0.25: a quarter of your stamina left (the run a little slower: Slower When Tired)."),
        command("Restore Stamina", "vr_stamina_set 1").help("vr_stamina_set 1: rested."),
        row(opt::vr_debug_stamina_hold),
        header("Loading Notice"),
        row(opt::vr_loading_notice),
        row(opt::vr_loading_hold),
        command("Preview Loading Notice", "vr_loading_preview 3")
            .help("Shows the notice for 3 seconds without a load (vr_loading_preview [seconds])."),
        command("Restart Map (Shows It)", "restart fresh")
            .help("Starts this map again from its beginning, through the notice (restart fresh)."),
        header("Stuck in Walls"),
        row(opt::vr_unstick),
        command("Stuck Info", "vr_stuck_info")
            .help("Prints where you are, what you're inside of, the doors, buttons and lifts near you, and how often "
                  "you and monsters were freed."),
        row(opt::vr_unstick_monsters),
        row(opt::vr_unstick_monsters_time),
        command("Sink the Nearest Monster", "vr_stuck_sink")
            .help("Puts the live monster nearest you 24 units down into the floor (vr_stuck_sink [edict] [depth]): with "
                  "Unstick Monsters on it should climb out within a second; Stuck Info counts it."),
        command("Trace Ahead", "vr_stuck_trace 32 0 0")
            .help("Prints where your box stops moving 32 units along the world's x axis and the plane it meets, and "
                  "Quake's own hull's answer (vr_stuck_trace <dx> <dy> <dz> [edict])."),
        row(opt::vr_debug_walkmove),
        row(opt::vr_debug_sound_log),
        row(opt::vr_debug_headvel),
        header("Player Hitbox (Prototype)"),
        open("Player Hitbox Settings", pageIndex(pageHitbox)).help("Movement > Player Hitbox: the widths and their toggles."),
        open("Monster Hitbox Settings", pageIndex(pageMonsterHitbox))
            .help("Movement > Monster Hitbox: monsters' widths by class, and their walk tests."),
        command("Hitbox Stats", "vr_hull_stats")
            .help("Prints the map's rebuilt brushes and compiled hull: counts, memory, build times."),
        row(opt::vr_hull_keep),
        row(opt::vr_hull_cache),
        row(opt::vr_nav_cache),
        row(opt::vr_hull_async),
        row(opt::vr_hull_defer),
        row(opt::vr_load_panel_shot),
        header("Teleporters: Crossing One (the start map; developer 1: VR portal: ...)"),
        command("The Gates In This Map", "vr_portals_info")
            .help("vr_portals_info: every teleporter built for this map - its plane, its opening, its trigger brush - and "
                  "where your body is against each: your box, your torso's middle plane, its distance from the gate's "
                  "plane, whether it is over the opening and how near your box can bring it. You are carried through "
                  "only after that plane reaches the gate's and your collision box fits the opening; leaning or reaching "
                  "with the hands does not cross, and a gate's frame stops you as a wall does."),
        command("Check The Monsters", "vr_monster_check")
            .help("vr_monster_check: every live monster must be drawn and hittable where it is drawn. Prints any with "
                  "no model yet solid, a model and not solid, not linked into the world, or stuck in a teleporter (seen "
                  "in part at the far side while its body stands here, so shots there pass through it), and how many "
                  "were got out of a teleporter this session."),
        command("Monster Step Test (this map)", "vr_portals_monster_steptest menu monster_ogre")
            .help("vr_portals_monster_steptest: the map's first ogre stepped into every teleporter 4 to 32 units at a "
                  "time from just in front of it, and put stuck in each as a save could have it: it must always come out "
                  "carried through, teleported or in front, never stuck in the gate. Prints the verdict; the ogre is "
                  "put back (vr_portals_monster_steptest <name> [classname]: any walker with the class left out)."),
        header("Teleporters: Test Map (vrteleporters)"),
        command("Teleporter Test Map", "map vrteleporters")
            .help("map vrteleporters: teleporter pairs of every size (crate, player, shambler, very wide), flush with the floor "
                  "and in frames with sills, at 90 and 45 degrees, a loop, between floor heights and by a pool. Every gate "
                  "goes both ways; each room's buttons spawn a grunt, dog, ogre, shambler or scrag by its far wall."),
        command("To the Flush Gates", "setpos -256 576 24 0 90 0; noclip")
            .help("In vrteleporters: facing the player-sized flush gate (its bottom at the floor). The north gallery behind "
                  "it is where it leads, so a monster chasing you through walks straight into it."),
        command("To the Framed Gates", "setpos 1180 576 24 0 90 0; noclip")
            .help("In vrteleporters: facing the player-sized gate in a frame with a 16-unit sill (a step); the next one east "
                  "has a 32-unit sill (a jump: monsters can't)."),
        command("To the Turning Gates", "setpos -1280 640 24 0 90 0; noclip")
            .help("In vrteleporters: facing the gate that comes out of the next room's east wall (90 degrees); the loop is "
                  "left and right of you, the 45-degree wall behind you to the left."),
        command("Into the Loop", "setpos -1560 560 24 0 180 0; noclip")
            .help("In vrteleporters: 40 units from the loop's west gate, which comes out of the east one: you see your own "
                  "back (with its head) and, through the gate beyond it, yourself again, as many gates deep as Graphics > "
                  "Teleporters > Teleporters Within Teleporters (vr_portals_view prints the views drawn at each depth)."),
        command("To the Heights and Water", "setpos -400 -960 24 0 180 0; noclip")
            .help("In vrteleporters: facing the floor-level gate that comes out over the 128-high platform; the pool's two "
                  "gates are in the east and south walls."),
        row(opt::vr_portals_debug_split),
        row(opt::vr_portals_debug_hide_own),
        command("Into the Loop, Lightning Gun", "setpos -1580 560 24 0 180 0; noclip; impulse 161")
            .help("In vrteleporters: right at the loop's west teleporter with the lightning gun in your main hand. Shoot your "
                  "own back through it: shots, nails, rockets and the bolt come out of the east teleporter and hit you "
                  "(the bolt's 600 units reach round this room only from close to the teleporter; god mode: no damage)."),
        command("Stuck in a Teleporter's Wall?", "vr_portals_stuck")
            .help("vr_portals_stuck: whether your body is in the wall where you stand (a teleporter's split body "
                  "included), the teleporter side nearest your torso and how far in front of its plane it is (under 0: "
                  "behind it), and how many times you were got out of the wall behind a teleporter."),
        row(opt::vr_portals_unstick),
        command("Walk Into Every Teleporter (Test)", "vr_portals_walktest walktest")
            .help("vr_portals_walktest: walks you into every upright face of every teleporter in this map, 5 lines across "
                  "its opening, 5 headings and 4 speeds, from 64 units out: each time you should be carried through "
                  "seamlessly (a pwt| line a try, then 'walktest: N passed, M failed'). On dm5: Teleporters: you walk "
                  "through dm5's teleporters (Checklist Test)."),
        command("Check Teleporter Exits (Test)", "vr_portals_selfview_test sides")
            .help("vr_portals_selfview_test sides: for each teleporter in this map, an eye leant back across where it "
                  "comes out: drawn from the entrance only for a two-way gate (its exit is another gate's face), never "
                  "for a one-way exit in the open (start's by the start), then 'vr_portals_selfview_test: N passed, M "
                  "failed'. The Checklist has a Test scene at start's one-way exit to try it in the headset."),
        command("Pull Through a Teleporter (Test)", "vr_portals_pulltest")
            .help("vr_portals_pulltest: a gib made 64 units past the nearest teleporter you face, then force grabbed by your "
                  "main hand through it: prints whether it could be taken, was the one chosen, and its flight time. The gib "
                  "stays in the map. Point your main hand at the teleporter first."),
        command("Reach Through a Teleporter (Test)", "vr_portals_reachtest")
            .help("vr_portals_reachtest: your main hand as it reaches through a teleporter now: prints which one, where it "
                  "comes out and whether its model is drawn on both sides. Hold it through one first."),
        command("Intermission Stats Shown", "vr_intermission_test")
            .help("vr_intermission_test [unplaced]: the menu's panel left behind you (as a hand or New Panel leaves it), "
                  "then you in the level's exit: the end of level's stats checked shown in front of your head (flat: "
                  "drawn in the window), then 'intermission_test: N passed, M failed'. 'unplaced': the panel not moved "
                  "first; 'finale' (e1m7): then jump pressed on to the episode's end text, checked the same."),
        header("Cheats"),
        command("God Mode", "god").help("god: takes no damage (again: takes damage)."),
        command("Quad Damage", "impulse 255").help("Quad Damage for 30 seconds."),
        command("All Weapons", "impulse 9").help("Every weapon and full ammo."),
        command("Go to the Level's Exit", "vr_goto_exit")
            .help("vr_goto_exit [<slot>]: puts you (hosting a coop game: the player in that slot, 0 the first) in the "
                  "level's exit, as if you walked into it: the intermission (a press goes on) or the next level."),
        command("Take Damage: 1000", "vr_hurt 1000")
            .help("vr_hurt <damage> [<slot>]: you (hosting a coop game: the player in that slot) take that much damage "
                  "from the world, as from a fall: a real death at 1000 (not 'kill', which respawns at once)."),
    };
}

#include "vr_menu_automation.inc" // Debug > Automation & Self-Tests (the rows moved off the Tests, Reports, Tools and Profiling pages)
