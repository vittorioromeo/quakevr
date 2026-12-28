// Single route manifest. Also read by make_vrspillway_map.py and the mock test.
// Number, title, fixed tablet rows, then panel items. A full retake is appended to every panel.
// (a table: the script reads the first line of each SPILL)
// clang-format off
SPILL(1, "Wall run", "Run at the gold wall", "Jump then kick off", "", "",
      T("Wall jumps", "vr_walljump"))
SPILL(2, "Low beams", "Duck under the beam", "Stand in daylight", "", "",
      T("Crouch toggle", "vr_crouch_button"))
SPILL(3, "Crawlspace", "Get down low", "Pull along the duct", "Stand beyond grate", "",
      T("Hand crawling", "vr_prone_crawl"))
SPILL(4, "Blackout", "Dual super nailguns", "Sweep the lights", "Shatter the screens", "Hear barrels coast",
      B(4, "Restock both guns", "kit"), T("Shoot lights", "vr_shootlights"))
SPILL(5, "Cloudburst", "Look at dry stone", "Rocket the ceiling", "Follow rain to tile", "",
      B(5, "Launcher / rockets", "kit"), command("Cue lightning", "vr_lightning_strike 0.6 90 5"), T("Destruction", "vr_geomod"))
SPILL(6, "Pilot light", "Flick belt lighter", "Blow out the flame", "Relight by hand", "",
      T("Belt lighter", "vr_lighter"))
SPILL(7, "Dazzle", "Flashlight to eyes", "Pull grunt down", "Let him aim prone", "Take his gun",
      B(7, "Fresh shotgun grunt", "grunt"), B(7, "Clear opponent", "clear"), T("Flashlight", "vr_flashlight"))
SPILL(8, "Last rounds", "Leave three rounds", "Wait for dry click", "Offer empty gun", "Reload and return",
      B(8, "Pistol / last rounds", "kit"), B(8, "New scavengers", "scavenge"), B(8, "Clear both", "clear"))
SPILL(9, "Intake cage", "Call wall zombie", "Throw a wooden crate", "Watch it get up", "",
      B(9, "Fresh wall zombie", "wall"), B(9, "Restock crates", "kit"), B(9, "Clear opponent", "clear"))
SPILL(10, "Joint test", "Brace torso / pull", "Flex severed elbow", "Swing arm at foe", "",
      B(10, "Fresh zombie", "zombie"), B(10, "New axe grunt", "axe"), B(10, "Clear opponent", "clear"))
SPILL(11, "Overdrive", "Try without Quad", "Pick up Quad", "Repeat the pull", "",
      B(11, "Fresh grunt", "grunt"), B(11, "Deliver Quad", "quad"), B(11, "Clear opponent", "clear"))
SPILL(12, "Stamp mill", "Lay limb on die", "Stand clear", "Cycle the press", "",
      B(12, "Fresh zombie", "zombie"), B(12, "Cycle press", "press"), B(12, "Clear opponent", "clear"))
SPILL(13, "Specimen", "Call the specimen", "Kill the carrier", "Watch what rises", "",
      B(13, "New specimen", "dog"), B(13, "Restock guns", "kit"), B(13, "Clear opponent", "clear"))
SPILL(14, "Bayonet vise", "Fit socket bayonet", "Try your own dagger", "Fire while lodged", "Reload in place",
      B(14, "Guns / both blades", "kit"), B(14, "Fresh target", "axe"), B(14, "Clear opponent", "clear"))
SPILL(15, "Six shooter", "Spin the revolver", "Flick cylinder open", "Load paired shells", "",
      B(15, "Restock revolvers", "kit"))
SPILL(16, "Hot nails", "Torch at the muzzle", "Switch pistol ammo", "Show lava magazine", "",
      B(16, "Nail weapons", "kit"), B(16, "Lava nails (Rogue)", "lava"))
SPILL(17, "Firebreak", "Brush through grass", "Cut it with a blade", "Light the needles", "",
      B(17, "Axe / dagger", "kit"), T("Belt lighter", "vr_lighter"))
SPILL(18, "Store door", "Rocket wooden door", "Drag a large panel", "Throw a fragment", "",
      B(18, "Launcher / rockets", "kit"), T("Break doors", "vr_geomod_doors"))
SPILL(19, "Bore site", "Grip drill in both", "Bore through timber", "Watch the hot bit", "",
      B(19, "Drill / spare drill", "kit"), T("Destruction", "vr_geomod"))
SPILL(20, "Reservoir", "Light dynamite", "Breach thin wall", "Watch waterline", "Float crate / barrel",
      B(20, "Stick / bundle", "kit"), B(20, "Crate / barrel", "props"))
SPILL(21, "Flood lock", "Blast tank overhead", "Wait for water", "Swim across the gap", "Mantle at far lip",
      B(21, "Launcher / rockets", "kit"), B(21, "Shotgun / nailgun", "guns"))
SPILL(22, "Foundry", "Spawn test subjects", "Aim above the cage", "Drop molten lava", "",
      B(22, "New pair", "pair"), B(22, "Launcher / rockets", "kit"), B(22, "Clear both", "clear"))
SPILL(23, "Cold plunge", "Quench hot nailgun", "Free one ledge hand", "Mantle on shotgun", "",
      B(23, "Shotgun / nailgun", "kit"), B(23, "Ledge grunt", "grunt"), B(23, "Clear opponent", "clear"))
SPILL(24, "Chain ferry", "Swing across", "Try high traverse", "Cut the exit rope", "",
      B(24, "Axe / dagger / spear", "kit"))
SPILL(25, "Plate range", "Inspect tail plates", "Crack one segment", "Show intact plates", "",
      B(25, "Armoured scrag", "scrag"), B(25, "Fiend", "fiend"), B(25, "Shotgun / nailgun", "kit"), B(25, "Clear opponent", "clear"))
SPILL(26, "Gold guard", "Compare gold trim", "Watch reload speeds", "", "",
      B(26, "Normal and elite", "elite"), B(26, "Clear both", "clear"))
SPILL(27, "Riposte", "Watch the wind-up", "Parry and counter", "Try a hammer", "",
      B(27, "Sword / axe / saw", "kit"), B(27, "Sword enforcer", "sword"), B(27, "Hammer grunt", "hammer"))
SPILL(28, "Footwork", "Front kick", "Crouch and sweep", "Look down and stomp", "",
      B(28, "Fresh axe grunt", "axe"), B(28, "Clear opponent", "clear"))
SPILL(29, "Heavyweights", "Shove a grunt", "Try the same on ogre", "Swap ogre loadout", "",
      B(29, "Axe grunt", "axe"), B(29, "Saw / grenade ogre", "ogre"), B(29, "Drill / nail ogre", "driller"))
SPILL(30, "Quench tank", "Drill divider low", "Let steam clear", "Blast obsidian plug", "",
      B(30, "Drill / launcher", "kit"), T("Destruction", "vr_geomod"))
SPILL(31, "Breach", "Open a path", "Walk through wall", "Look back at hole", "",
      B(31, "Launcher / drill", "kit"), T("Destruction", "vr_geomod"))
SPILL(32, "Home signal", "Aim through portal", "Show landing ghost", "Return to the pines", "",
      T("Teleport aiming", "vr_teleport_enabled"))
// clang-format on
