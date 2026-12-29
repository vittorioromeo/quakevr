// The VR menu's pages: their builders, the table of them (pages[], by number) and how a page is known (PageRef).
// Included at the end of vr_menu_internal.hpp, in namespace menu_detail: every menu file links pages by builder
// (pageIndex(pageConsole)), turned into the page's number while compiling.
//
// A page is its number, never its builder's address: the release link folds functions with the same code into one
// (/OPT:ICF), so builders with the same body share an address. Search's, Console's and the Map Library's builders are
// the same line of text (their pages are drawn by vr_menu_search.inc, vr_menu_console.inc and vr_menu_maps.inc), and
// when pages were found by comparing builders, the corner's Console and Map Library buttons opened Search
// (archive/ROUND22.md, "Menu pages known by number, not by builder"). So pages[] holds builders only to call them
// (PageBuild: no ==), and a builder named in the code becomes its page's number at compile time (PageRef's consteval
// constructor), where two functions are always two.

// A page's builder in pages[]: called (pages[p].build()), never compared (no ==; compare pages by number: PageRef).
struct PageBuild
{
    PageFn fn;
    constexpr PageBuild(PageFn f) : fn(f)
    {
    }
    za::Vector<Item> operator()() const
    {
        return fn();
    }
    bool operator==(const PageBuild&) const = delete;
    bool operator==(PageFn) const           = delete;
};

struct Page
{
    const char* title; // over the page; also its name in vr_menu_positions (renamed: its record is ignored)
    PageBuild   build;
    PageBuild home; // the page listing it in the tree (Back after menu_vr <n>; links elsewhere go back where they came from)
    int level{LevelAdvanced};
};

// Pages linked before they are defined.
[[nodiscard]] za::Vector<Item> pageBodyArms();
[[nodiscard]] za::Vector<Item> pageBodyCalibration();
[[nodiscard]] za::Vector<Item> pageBodyCrouch();
[[nodiscard]] za::Vector<Item> pageSeated();
[[nodiscard]] za::Vector<Item> pageSeatedHolsters();
[[nodiscard]] za::Vector<Item> pageWeightDamage();
[[nodiscard]] za::Vector<Item> pageAimingSettings();
[[nodiscard]] za::Vector<Item> pageWeaponDamage();
[[nodiscard]] za::Vector<Item> pageHotBlades();
[[nodiscard]] za::Vector<Item> pageFlail(); // AD support (vr_menu_ad_guns.inc)
[[nodiscard]] za::Vector<Item> pageDamage();
[[nodiscard]] za::Vector<Item> pageBloodFeedback();
[[nodiscard]] za::Vector<Item> pageFingersCollisions();
[[nodiscard]] za::Vector<Item> pageLighter();
[[nodiscard]] za::Vector<Item> pageFlashlightLowGrip();
[[nodiscard]] za::Vector<Item> pageFlashlightOverheadGrip();
[[nodiscard]] za::Vector<Item> pageFlashlightMounts();
[[nodiscard]] za::Vector<Item> pageBodyDisplay();
[[nodiscard]] za::Vector<Item> pageHeadset();
[[nodiscard]] za::Vector<Item> pageDebugViews();
[[nodiscard]] za::Vector<Item> pageDebugLogging();
[[nodiscard]] za::Vector<Item> pageDebugGrass();
[[nodiscard]] za::Vector<Item> pageDebugAmbientFx();
[[nodiscard]] za::Vector<Item> pageDebugAmbient();
[[nodiscard]] za::Vector<Item> pageDebugWebs();
[[nodiscard]] za::Vector<Item> pageDebugAmbShafts();
[[nodiscard]] za::Vector<Item> pageDebugAmbMotes();
[[nodiscard]] za::Vector<Item> pageDebugMoss();
[[nodiscard]] za::Vector<Item> pageDebugProfiling();
[[nodiscard]] za::Vector<Item> pageDebugReports();
[[nodiscard]] za::Vector<Item> pageDebugTools();
[[nodiscard]] za::Vector<Item> pageArmourStudio();
[[nodiscard]] za::Vector<Item> pageTextureStudio();
[[nodiscard]] za::Vector<Item> pageDebugTests();
[[nodiscard]] za::Vector<Item> pageDebugAutomation();
[[nodiscard]] za::Vector<Item> pageDebugCheats();
[[nodiscard]] za::Vector<Item> pageStealth();
[[nodiscard]] za::Vector<Item> pageStealthTests();
[[nodiscard]] za::Vector<Item> pageRagdollTests();
[[nodiscard]] za::Vector<Item> pageRagtool();         // (vr_menu_ragtool.inc)
[[nodiscard]] za::Vector<Item> pageDebugPoseLineup(); // (vr_menu_debug.inc; vr_poselineup.cpp)
[[nodiscard]] za::Vector<Item> pageAnimRecorder();    // (vr_menu_debug.inc; vr_animrec.cpp)
[[nodiscard]] za::Vector<Item> pageRagdolls();
[[nodiscard]] za::Vector<Item> pageSpawnWeapons();
[[nodiscard]] za::Vector<Item> pageHitbox();
[[nodiscard]] za::Vector<Item> pageMonsterHitbox();
[[nodiscard]] za::Vector<Item> pageChanged();
[[nodiscard]] za::Vector<Item> pageShortcuts();
[[nodiscard]] za::Vector<Item> pageFavorites();
[[nodiscard]] za::Vector<Item> pageRecentSettings();
[[nodiscard]] za::Vector<Item> pageRecentPages();
[[nodiscard]] za::Vector<Item> pageSearch();
[[nodiscard]] za::Vector<Item> pageConsole();
[[nodiscard]] za::Vector<Item> pageMaps();
[[nodiscard]] za::Vector<Item> pageRunSetup();
[[nodiscard]] za::Vector<Item> pageStartQuestion();
[[nodiscard]] za::Vector<Item> pageStartFailure();
[[nodiscard]] bool             runSetupStale();   // (vr_menu_runsetup.inc: a row held or let go since it was built)
[[nodiscard]] za::Vector<Item> pageRunSetupHub(); // (vrstart's Next Run panel: the same rows, vr_menu_runsetup.inc)
[[nodiscard]] bool             runSetupHubStale();
[[nodiscard]] bool             runSetupHubStart(); // (the hub's teleporter with that panel: the run started at once)
void openRunSetupCampaign(int index);              // Official Campaigns' row: the Run Setup screen, then the campaign
void openRunSetupExperimental(int index); // AD's, Dwell's row after its experimental notice: the same screen, then its launch
void openRunSetupArena(); // Arena Mode's row after its experimental notice: the arena's own screen, then the arena
// (Settings with their home on another page link to it: one home per setting.)
[[nodiscard]] za::Vector<Item> pageMain();
[[nodiscard]] za::Vector<Item> pageVrsHud();
[[nodiscard]] za::Vector<Item> pageCoopSettings();
[[nodiscard]] za::Vector<Item> pageVrsAppearance();
[[nodiscard]] za::Vector<Item> pageVrsRangerHead();
[[nodiscard]] za::Vector<Item> pageColours();
[[nodiscard]] za::Vector<Item> pageBulletTime();
[[nodiscard]] za::Vector<Item> pageStamina();
[[nodiscard]] za::Vector<Item> pageGibs();
[[nodiscard]] za::Vector<Item> pageGore();
[[nodiscard]] za::Vector<Item> pageDynamicBlood();
[[nodiscard]] za::Vector<Item> pageLimbGore();
[[nodiscard]] za::Vector<Item> pageScreens();
[[nodiscard]] za::Vector<Item> pageDoom();
[[nodiscard]] za::Vector<Item> pageTips();
[[nodiscard]] za::Vector<Item> pageHipHolsters();
[[nodiscard]] za::Vector<Item> pageHolsterZones();
[[nodiscard]] za::Vector<Item> pageClimbing();
[[nodiscard]] za::Vector<Item> pageRecording();
[[nodiscard]] za::Vector<Item> pageReviewTake();

// The world: monsters, knights' swords, weapon drops and what you feel (the Gameplay page before the menus were
// reorganized; its damage and knockback are on Damage and Knockback, its voice notes on Debug).
[[nodiscard]] za::Vector<Item> pageEnemyWeapons();
[[nodiscard]] za::Vector<Item> pageGeomodKinds();     // (geomodkinds: vr_menu_gameplay.inc)
[[nodiscard]] za::Vector<Item> pageGeomodMaterials(); // (geomodkinds: vr_menu_gameplay.inc)
[[nodiscard]] za::Vector<Item> pageEnemyShoves();
[[nodiscard]] za::Vector<Item> pageArmedGrunts();
[[nodiscard]] za::Vector<Item> pageArmedRepl();
[[nodiscard]] za::Vector<Item> pageArmedArmour();
[[nodiscard]] za::Vector<Item> pageArmedPacks();
[[nodiscard]] za::Vector<Item> pageArmedPackGrunt();
[[nodiscard]] za::Vector<Item> pageArmedPackKnight();
[[nodiscard]] za::Vector<Item> pageArmedPackDKnight();
[[nodiscard]] za::Vector<Item> pageArmedPackEnforcer();
[[nodiscard]] za::Vector<Item> pageArmedPackOgre();
[[nodiscard]] za::Vector<Item> pageArmedGrips();
[[nodiscard]] za::Vector<Item> pageArmedHolds();
[[nodiscard]] za::Vector<Item> pageArmedStretch();
[[nodiscard]] za::Vector<Item> pageArmedAI();
[[nodiscard]] za::Vector<Item> pageArena();
[[nodiscard]] za::Vector<Item> pageKnockdowns();
[[nodiscard]] za::Vector<Item> pageKdTriggers();
[[nodiscard]] za::Vector<Item> pageKdTrigLedge();
[[nodiscard]] za::Vector<Item> pageKdTrigStairs();
[[nodiscard]] za::Vector<Item> pageKdTrigSlope();
[[nodiscard]] za::Vector<Item> pageKdTrigShotgun();
[[nodiscard]] za::Vector<Item> pageKdTrigWounded();
[[nodiscard]] za::Vector<Item> pageKdTrigBlow();
[[nodiscard]] za::Vector<Item> pageKdTrigBlast();
[[nodiscard]] za::Vector<Item> pageHoldingEnemies();
[[nodiscard]] za::Vector<Item> pageHoldingStruggle();
[[nodiscard]] za::Vector<Item> pageEnemyMelee();
[[nodiscard]] za::Vector<Item> pageSound();

[[nodiscard]] za::Vector<Item> pageMain();
[[nodiscard]] za::Vector<Item> pageGameplayPresets();
[[nodiscard]] za::Vector<Item> pageStartMoving();
[[nodiscard]] za::Vector<Item> pageStartGraphics();
[[nodiscard]] za::Vector<Item> pageStartImmersion();
[[nodiscard]] za::Vector<Item> pageStartGraphicsAdvanced();
[[nodiscard]] za::Vector<Item> pageCalRoomActions();
[[nodiscard]] za::Vector<Item> pageCalRoomSettings();
[[nodiscard]] za::Vector<Item> pageSaves();
[[nodiscard]] za::Vector<Item> pageVrsHeight();
[[nodiscard]] za::Vector<Item> pageVrsHands();
[[nodiscard]] za::Vector<Item> pageVrsHolsters();
[[nodiscard]] za::Vector<Item> pageVrsAmmoPouch();
[[nodiscard]] za::Vector<Item> pageVrsBodyEquipment();
[[nodiscard]] za::Vector<Item> pageVrsItemCollection();
[[nodiscard]] za::Vector<Item> pageVrsGameplay();
[[nodiscard]] za::Vector<Item> pageVrsControls();
[[nodiscard]] za::Vector<Item> pageVrsLocomotion();
[[nodiscard]] za::Vector<Item> pageVrsComfort();
[[nodiscard]] za::Vector<Item> pageVrsTeleport();
[[nodiscard]] za::Vector<Item> pageVrsTurning();
[[nodiscard]] za::Vector<Item> pageVrsFlashlight();
[[nodiscard]] za::Vector<Item> pageVrsLighting();
[[nodiscard]] za::Vector<Item> pageVrsWeapons();
[[nodiscard]] za::Vector<Item> pageVrsBulletTime();
[[nodiscard]] za::Vector<Item> pageVrsBody();
[[nodiscard]] za::Vector<Item> pageVrsHaptics();
[[nodiscard]] za::Vector<Item> pageVrsHud();
[[nodiscard]] za::Vector<Item> pageVrsSound();
[[nodiscard]] za::Vector<Item> pageVrsDisplay();
[[nodiscard]] za::Vector<Item> pageVrsScaling();
[[nodiscard]] za::Vector<Item> pageVrsGraphics();
[[nodiscard]] za::Vector<Item> pageVrsHeightHands();
[[nodiscard]] za::Vector<Item> pageVrsLocoControls();
[[nodiscard]] za::Vector<Item> pageVrsComfortTurning();
[[nodiscard]] za::Vector<Item> pageVrsWeaponsBulletTime();
[[nodiscard]] za::Vector<Item> pageVrsBodyFlashlight();
[[nodiscard]] za::Vector<Item> pageVrsHudHapticsSound();
[[nodiscard]] za::Vector<Item> pageVoiceChat();
[[nodiscard]] za::Vector<Item> pageVrsDisplayGraphics();
[[nodiscard]] za::Vector<Item> pageControlsDesktop();
[[nodiscard]] za::Vector<Item> pageAdvanced();
[[nodiscard]] za::Vector<Item> pageWeaponOffsets();
[[nodiscard]] za::Vector<Item> pageWofsHand();
[[nodiscard]] za::Vector<Item> pageWofsFingers();
[[nodiscard]] za::Vector<Item> pageWofsSights();
[[nodiscard]] za::Vector<Item> pageWofsTwoHanded();
[[nodiscard]] za::Vector<Item> pageWofsStock();
[[nodiscard]] za::Vector<Item> pageWofsScreen();
[[nodiscard]] za::Vector<Item> pageWofsHolstered();
[[nodiscard]] za::Vector<Item> pageWofsEffects();
[[nodiscard]] za::Vector<Item> pageWofsFlashlight();
[[nodiscard]] za::Vector<Item> pageWofsAttachments();
[[nodiscard]] za::Vector<Item> pageCombat();
[[nodiscard]] za::Vector<Item> pageEmbeddedBlades();
[[nodiscard]] za::Vector<Item> pageMovement();
[[nodiscard]] za::Vector<Item> pageCarryingHub();
[[nodiscard]] za::Vector<Item> pageWeaponsHub();
[[nodiscard]] za::Vector<Item> pageHudHub();
[[nodiscard]] za::Vector<Item> pageLightningWater();
[[nodiscard]] za::Vector<Item> pageWeaponEffects();


// The pages, by their number (menu_vr <n>): the numbers stay as they were, new pages are added last (the menus'
// tree is in the pages' links: Options > Advanced Settings > its groups > their pages; archive/ROUND21.md, "Menus
// reorganized"). Links find their page by its builder (pageIndex).
inline constexpr Page pages[] = {
    {"Options", pageMain, nullptr, LevelStandard},                   // 0
    {"Advanced Settings", pageAdvanced, nullptr},                    // 1 (a root: the main menu's child, menunav4)
    {"Play", pagePlay, pageAdvanced},                                // 2
    {"World", pageGameplay, pageAdvanced},                           // 3 (Gameplay before)
    {"Parry and Bash", pageParryBash, pageCombat},                   // 4 (Parry, Bash and Headbutt before)
    {"Melee", pageMeleeSettings, pageCombat},                        // 5
    {"Motion Recorder", pageMotionRecorder, pageAdvanced},           // 6
    {"Review Takes", pageReviewTakes, pageAdvanced, LevelDeveloper}, // 7
    {"Take", pageReviewTake, pageReviewTakes, LevelDeveloper},       // 8
    {"Gore", pageGore, pageAdvanced},                                // 9
    {"Throwing and Physics", pageThrowing, pageCarryingHub, LevelDeveloper},         // 10
    {"Carrying", pageCarrying, pageCarryingHub},                                     // 11 (Carrying and Gibs before)
    {"Force Grab", pageForceGrab, pageCarryingHub},                                  // 12
    {"Grappling Hook", pageGrapple, pageMovement},                                   // 13
    {"Body", pageBody, pageAdvanced},                                                // 14
    {"Body - Arms and Pauldrons", pageBodyArms, pageBody, LevelDeveloper},           // 15
    {"Body Calibration", pageBodyCalibration, pageBody, LevelStandard},              // 16
    {"Flashlight", pageFlashlight, pageAdvanced},                                    // 17
    {"Player Calibration", pagePlayerCalibration, pageBody},                         // 18
    {"Locomotion", pageLocomotionSettings, pageMovement},                            // 19
    {"Swimming", pageSwimSettings, pageMovement},                                    // 20
    {"Immersion", pageImmersionSettings, pageWeaponsHub},                            // 21
    {"Hand/Gun Calibration", pageHandGunCalibration, pageWeaponsHub},                // 22
    {"Weapon Offsets", pageWeaponOffsets, pageWeaponsHub, LevelDeveloper},           // 23
    {"Aiming", pageAimingSettings, pageWeaponsHub},                                  // 24
    {"Hotspots", pageHotspotSettings, pageWeaponsHub},                               // 25
    {"Wrist Gadget", pageGadget, pageHudHub},                                        // 26
    {"Screens", pageScreens, pageHudHub},                                            // 27
    {"Colours", pageColours, pageHudHub},                                            // 28
    {"Status Bar", pageHudConfiguration, pageHudHub},                                // 29
    {"Crosshair", pageCrosshairSettings, pageHudHub},                                // 30
    {"Menu", pageMenuSettings, pageHudHub},                                          // 31
    {"Graphics", pageGraphics, pageAdvanced},                                        // 32
    {"Graphics - Lights", pageGraphicsLights, pageGraphics},                         // 33
    {"Graphics - Shadows", pageGraphicsShadows, pageGraphics},                       // 34
    {"Graphics - Surfaces", pageGraphicsSurfaces, pageGraphics},                     // 35
    {"Graphics - Liquids", pageGraphicsLiquids, pageGraphics},                       // 36
    {"Graphics - Post-processing", pageGraphicsPost, pageGraphics},                  // 37
    {"Graphics - Models and Effects", pageGraphicsModels, pageGraphics},             // 38
    {"Particles", pageParticleSettings, pageGraphics},                               // 39
    {"Transparency", pageTransparencyOptions, pageGraphics},                         // 40
    {"Held Object Offsets", pageHeldObjectOffsets, pageCarryingHub, LevelDeveloper}, // 41
    {"Weapon Weights", pageWeaponWeights, pageWeaponsHub, LevelDeveloper},           // 42
    {"Held Object Weights", pageHeldObjectWeights, pageCarryingHub, LevelDeveloper}, // 43
    // Added with the menus reorganized (archive/ROUND21.md).
    {"Combat", pageCombat, pageAdvanced},                                                       // 44
    {"Movement", pageMovement, pageAdvanced},                                                   // 45
    {"Carrying and Throwing", pageCarryingHub, pageAdvanced},                                   // 46
    {"Weapons", pageWeaponsHub, pageAdvanced},                                                  // 47
    {"HUD and Menus", pageHudHub, pageAdvanced},                                                // 48
    {"Body and Display", pageBodyDisplay, pageAdvanced, LevelStandard},                         // 49
    {"Headset", pageHeadset, pageAdvanced, LevelStandard},                                      // 50
    {"Damage and Knockback", pageDamage, pageCombat},                                           // 51
    {"Stamina", pageStamina, pageCombat},                                                       // 52
    {"Batting and Catching", pageBatting, pageCombat},                                          // 53
    {"Climbing", pageClimbing, pageMovement},                                                   // 54
    {"Wall Torches", pageWallTorches, pageCarryingHub},                                         // 55
    {"Rocks and Bricks", pageRocksBricks, pageCarryingHub},                                     // 56
    {"Gibs and Corpses", pageGibs, pageCarryingHub},                                            // 57
    {"Flashlight - Low Grip", pageFlashlightLowGrip, pageFlashlight, LevelDeveloper},           // 58
    {"Flashlight - Overhead Grip", pageFlashlightOverheadGrip, pageFlashlight, LevelDeveloper}, // 59
    {"Flashlight - On a Gun or Head", pageFlashlightMounts, pageFlashlight, LevelDeveloper},    // 60
    {"Fingers and Collisions", pageFingersCollisions, pageWeaponsHub, LevelDeveloper},          // 61
    {"Weight and Damage", pageWeightDamage, pageWeaponsHub},                                    // 62
    {"Hip Holsters", pageHipHolsters, pageWeaponsHub},                                          // 63
    {"Debug", pageDebug, pageAdvanced, LevelDeveloper},                                         // 64
    {"Recording", pageRecording, pageGraphics}, // 65 (the desktop window's view)
    // The Debug page's parts (archive/ROUND21.md, "Debug menu; quad sound; grenade catch default; no empty-hand deflection").
    {"Debug - Views", pageDebugViews, pageDebug, LevelDeveloper},                    // 66
    {"Debug - Logging", pageDebugLogging, pageDebug, LevelDeveloper},                // 67
    {"Debug - Profiling and Memory", pageDebugProfiling, pageDebug, LevelDeveloper}, // 68
    {"Debug - Reports", pageDebugReports, pageDebug, LevelDeveloper},                // 69
    {"Debug - Tools", pageDebugTools, pageDebug, LevelDeveloper},                    // 70
    {"Debug - Tests", pageDebugTests, pageDebug, LevelDeveloper},                    // 71
    {"Checklist", pageChecklist, pageDebug, LevelDeveloper},                         // 72 (also the corner's button)
    {"Player Hitbox", pageHitbox, pageMovement, LevelDeveloper},                     // 73
    {"Monster Hitbox", pageMonsterHitbox, pageMovement, LevelDeveloper},             // 74
    {"Lightning Gun in Water", pageLightningWater, pageWeaponsHub},                  // 75
    {"Enemy Weapons", pageEnemyWeapons, pageCombat},                                 // 76
    {"Sound", pageSound, pageAdvanced},                                              // 77
    {"Crates", pageCrates, pageCarryingHub},                                         // 78
    {"Weapon Damage", pageWeaponDamage, pageCombat},                                 // 79
    {"Weapon Effects", pageWeaponEffects, pageWeaponsHub},                           // 80
    {"Enemy Shoves", pageEnemyShoves, pageCombat},                                   // 81
    {"Chainsaw Engine", pageChainsawEngine, pageEnemyWeapons, LevelDeveloper},       // 82
    {"Bullet Time", pageBulletTime, pageCombat},                                     // 83 (vr_menu_recording.inc)
    // Weapon Offsets' parts (archive/ROUND21.md, "Weapon Offsets split; the virtual stock's turn"): its main page links them.
    // clang-format off
    {"Weapon Offsets - Hand and Grip", pageWofsHand, pageWeaponOffsets, LevelDeveloper},           // 84
    {"Weapon Offsets - Fingers", pageWofsFingers, pageWeaponOffsets, LevelDeveloper},              // 85
    {"Weapon Offsets - Muzzle and Sights", pageWofsSights, pageWeaponOffsets, LevelDeveloper},     // 86
    {"Weapon Offsets - Two-Handed", pageWofsTwoHanded, pageWeaponOffsets, LevelDeveloper},        // 87
    {"Weapon Offsets - Virtual Stock", pageWofsStock, pageWeaponOffsets, LevelDeveloper},          // 88
    {"Weapon Offsets - Ammo Screen", pageWofsScreen, pageWeaponOffsets, LevelDeveloper},           // 89
    {"Weapon Offsets - Holstered", pageWofsHolstered, pageWeaponOffsets, LevelDeveloper},          // 90
    {"Weapon Offsets - Effects", pageWofsEffects, pageWeaponOffsets, LevelDeveloper},              // 91
    {"Weapon Offsets - Flashlight", pageWofsFlashlight, pageWeaponOffsets, LevelDeveloper},        // 92
    {"Small Gibs", pageSmallGibs, pageGore, LevelDeveloper},                                       // 93
    {"Burning", pageBurning, pageCombat},                                          // 94
    {"Graphics - Retro Textures", pageGraphicsRetro, pageGraphics},                // 95
    {"Retro Textures - World", pageRetroCategory<retro::Category::World>, pageGraphicsRetro, LevelDeveloper}, // 96
    {"Retro Textures - Brush Entities", pageRetroCategory<retro::Category::Brush>, pageGraphicsRetro, LevelDeveloper}, // 97
    {"Retro Textures - Item Pickups", pageRetroCategory<retro::Category::Items>, pageGraphicsRetro, LevelDeveloper}, // 98
    {"Retro Textures - Props and Debris", pageRetroCategory<retro::Category::Props>, pageGraphicsRetro, LevelDeveloper}, // 99
    {"Retro Textures - Gibs", pageRetroCategory<retro::Category::Gibs>, pageGraphicsRetro, LevelDeveloper}, // 100
    {"Retro Textures - Small Gibs", pageRetroCategory<retro::Category::SmallGibs>, pageGraphicsRetro, LevelDeveloper}, // 101
    {"Retro Textures - Weapons in the World", pageRetroCategory<retro::Category::Weapons>, pageGraphicsRetro, LevelDeveloper}, // 102
    {"Retro Textures - Held Weapons", pageRetroCategory<retro::Category::Held>, pageGraphicsRetro, LevelDeveloper}, // 103
    {"Retro Textures - Monsters", pageRetroCategory<retro::Category::Monsters>, pageGraphicsRetro, LevelDeveloper}, // 104
    {"Retro Textures - Your Hands", pageRetroCategory<retro::Category::Hands>, pageGraphicsRetro, LevelDeveloper}, // 105
    {"Retro Textures - Your Arms", pageRetroCategory<retro::Category::Arms>, pageGraphicsRetro, LevelDeveloper}, // 106
    {"Retro Textures - Your Torso", pageRetroCategory<retro::Category::Torso>, pageGraphicsRetro, LevelDeveloper}, // 107
    {"Retro Textures - Your Legs", pageRetroCategory<retro::Category::Legs>, pageGraphicsRetro, LevelDeveloper}, // 108
    {"Retro Textures - Your Gear", pageRetroCategory<retro::Category::Gear>, pageGraphicsRetro, LevelDeveloper}, // 109
    {"Retro Textures - Decals", pageRetroCategory<retro::Category::Decals>, pageGraphicsRetro, LevelDeveloper}, // 110
    {"Retro Textures - Particles", pageRetroCategory<retro::Category::Particles>, pageGraphicsRetro, LevelDeveloper}, // 111
    {"Retro Textures - Sprites", pageRetroCategory<retro::Category::Sprites>, pageGraphicsRetro, LevelDeveloper}, // 112
    {"Retro Textures - Other Models", pageRetroCategory<retro::Category::Other>, pageGraphicsRetro, LevelDeveloper}, // 113
    {"Retro Textures - Override", pageRetroOverride, pageGraphicsRetro, LevelDeveloper}, // 114
    {"Retro Textures - All Categories", pageRetroAll, pageGraphicsRetro, LevelDeveloper}, // 115
    {"Graphics - Retro Lighting", pageGraphicsRetroLight, pageGraphics},          // 116
    {"Gibs and Corpses - Ragdolls", pageRagdolls, pageGibs, LevelDeveloper},                       // 117
    {"Ragdolls - Grunt", pageRagdollGrunt, pageRagdolls, LevelDeveloper},                          // 118
    {"Ragdolls - Knight", pageRagdollKnight, pageRagdolls, LevelDeveloper},                        // 119
    {"Gibs and Corpses - Corpse Damage and Health", pageCorpseDamage, pageGibs, LevelDeveloper},   // 120
    {"Ragdolls - Ogre", pageRagdollOgre, pageRagdolls, LevelDeveloper},                            // 121
    {"Ragdolls - Enforcer", pageRagdollEnforcer, pageRagdolls, LevelDeveloper},                    // 122
    {"Ragdolls - Death Knight", pageRagdollDeathKnight, pageRagdolls, LevelDeveloper},             // 123
    {"Ragdolls - Rottweiler", pageRagdollRottweiler, pageRagdolls, LevelDeveloper},                // 124
    {"Ragdolls - Scrag", pageRagdollScrag, pageRagdolls, LevelDeveloper},                          // 125
    {"Gore - Decapitation", pageDecapitation, pageGore},                           // 126
    {"Ragdolls - Zombie", pageRagdollZombie, pageRagdolls, LevelDeveloper},                        // 127
    {"Ragdolls - Fiend", pageRagdollFiend, pageRagdolls, LevelDeveloper},                         // 128
    {"Ragdolls - Shambler", pageRagdollShambler, pageRagdolls, LevelDeveloper},                   // 129
    {"Ragdolls - Gremlin", pageRagdollGremlin, pageRagdolls, LevelDeveloper},                     // 130
    {"Ragdolls - Mummy", pageRagdollMummy, pageRagdolls, LevelDeveloper},                         // 131
    {"Modified Settings", pageChanged, pageAdvanced, LevelStandard},                                    // 132 (archive/MENU_REVIEW.md)
    {"Search", pageSearch, pageMain, LevelStandard},                                               // 133 (the corner's Search; vr_menu_search.inc)
    {"Console", pageConsole, pageMain, LevelStandard},                                             // 134 (the corner's Console; vr_menu_console.inc)
    {"Tips", pageTips, pageAdvanced, LevelStandard},                                                   // 135 (vr_tips.cpp)
    {"Graphics - Teleporters", pageGraphicsTeleporters, pageGraphics},                                 // 135 (vr_portals.cpp)
    {"Small Gibs - Per Enemy", pageSmallGibsEnemies, pageSmallGibs, LevelDeveloper},              // 136
    {"Knockdowns", pageKnockdowns, pageCombat},                                                    // 137
    {"Explosion Debris", pageExplosionDebris, pageParticleSettings},
    {"Fire Particles", pageFireParticles, pageParticleSettings},
    {"Spawn Pickup Weapons", pageSpawnWeapons, pageDebugTests, LevelDeveloper},
    {"Download Maps", pageMaps, nullptr, LevelStandard}, // (a root: the main menu's child, menunav4; the corner's Maps, and the main menu's Download Maps; vr_menu_maps.inc; mainmenu3: was "Map Library")
    {"Official Campaigns", pageCampaigns, pagePlay, LevelStandard},
    {"Machine Horde Tests", pageMachineHordeTests, pageDebugAutomation, LevelDeveloper},
    {"Graphics - Relighting", pageGraphicsRelighting, pageGraphics},
    {"Gore - Limb Gore", pageLimbGore, pageGore},
    {"Gore - Dynamic Blood", pageDynamicBlood, pageGore},
    {"Ragdolls - Vore", pageRagdollVore, pageRagdolls, LevelDeveloper},
    {"Ragdolls - Centroid", pageRagdollCentroid, pageRagdolls, LevelDeveloper},
    {"Dawn of the Machine Tests", pageMg3Tests, pageDebugAutomation, LevelDeveloper},
    {"Dawn of the Machine Weapons", pageMg3WeaponTests, pageDebugTests, LevelDeveloper},
    {"Dawn of the Machine Monsters", pageMg3MonsterTests, pageDebugTests, LevelDeveloper},
    {"Dawn of the Machine Bestiary", pageMg3BestiaryTests, pageDebugTests, LevelDeveloper},
    {"Dawn of the Machine: Shub", pageMg3ShubTests, pageDebugAutomation, LevelDeveloper},
    {"Dawn of the Machine: Chthon", pageMg3ChthonTests, pageDebugAutomation, LevelDeveloper},
    {"Debug - Cheats and Recording", pageDebugCheats, pageDebug, LevelDeveloper}, // (vr_menu_cheats.inc)
    {"Reloading", pageReloading, pageWeaponsHub},
    {"Reloading - Shotgun", pageReloadShotgun, pageReloading},
    {"Reloading - Super Shotgun", pageReloadSuperShotgun, pageReloading},
    {"Reloading - Nailgun", pageReloadNailgun, pageReloading},
    {"Reloading - Super Nailgun", pageReloadSuperNailgun, pageReloading},
    {"Reloading - Thunderbolt", pageReloadThunderbolt, pageReloading},
    {"Reloading - Nail Pistol", pageReloadNailPistol, pageReloading},
    {"Reloading - Heavy Revolver", pageReloadRevolver, pageReloading},
    {"Reloading - Launchers", pageReloadLaunchers, pageReloading},
    {"Reloading - Widowmaker", pageReloadWidowmaker, pageReloading},  // AD support
    {"Reloading - Plasma Gun", pageReloadPlasmaGun, pageReloading},   // AD support
    {"Reloading - Cell Cords", pageReloadCellCords, pageReloading},
    {"Per-Weapon Reload Overrides", pageReloadOverrides, pageReloading},
    {"Stealth AI", pageStealth, pageCombat}, // (vr_menu_stealth.inc)
    {"Stealth AI Tests", pageStealthTests, pageDebugAutomation, LevelDeveloper},
    {"Ragdoll Behaviour Tests", pageRagdollTests, pageDebugTests, LevelDeveloper}, // (vr_menu_ragtests.inc)
    {"Holding Enemies", pageHoldingEnemies, pageCombat},
    {"Holding Enemies - Struggle", pageHoldingStruggle, pageHoldingEnemies},
    {"Enemy Melee", pageEnemyMelee, pageCombat},
    {"Body - Crouched Pose", pageBodyCrouch, pageBody},
    {"Seated Play", pageSeated, pageVrsHeightHands, LevelStandard}, // (vr_seated.hpp; SEATED.md)
    {"Seated Holsters", pageSeatedHolsters, pageSeated, LevelStandard},
    {"Doom", pageDoom, pageGadget, LevelStandard},
    {"Arcane Dimensions", pageArcaneDimensions, pageAdvanced}, // AD support: dedicated tweaks page
    {"Arcane Dimensions Monsters", pageAdMonsterTests, pageDebugTests, LevelDeveloper}, // AD support (vr_menu_ad_monsters.inc)
    {"Arcane Dimensions' Guns", pageAdGuns, pageEnemyWeapons}, // AD support: the AD soldiers' guns (vr_ad_enemyguns.qc)
    {"Incandescent Blades", pageHotBlades, pageWeaponsHub}, // (QC vr_hotblade.qc)
    {"Blood Feedback", pageBloodFeedback, pageVrsComfortTurning, LevelStandard},
    // Options' sections as pages (archive/ROUND22.md, "VR Settings' sections as submenus"): vrSettingsParts.
    {"Options - Height and Hand Calibration", pageVrsHeightHands, pageMain, LevelStandard},
    {"Options - Body and Equipment", pageVrsBodyEquipment, pageMain, LevelStandard}, // (archive/ROUND22.md, "Body and Equipment": the holsters and the ammo pouch in it)
    {"Options - Ammo Pouch", pageVrsAmmoPouch, pageVrsBodyEquipment, LevelStandard}, // (its rows also on Body and Equipment)
    {"Options - Locomotion and Controls", pageVrsLocoControls, pageMain, LevelStandard},
    {"Options - Comfort, Teleport and Turning", pageVrsComfortTurning, pageMain, LevelStandard},
    {"Options - Weapons and Bullet Time", pageVrsWeaponsBulletTime, pageMain, LevelStandard},
    {"Options - Body and Flashlight", pageVrsBodyFlashlight, pageMain, LevelStandard},
    {"Options - HUD, Haptics and Sound", pageVrsHudHapticsSound, pageMain, LevelStandard},
    {"Options - Display and Graphics", pageVrsDisplayGraphics, pageMain, LevelStandard},
    {"Options - Player Appearance", pageVrsAppearance, pageMain, LevelStandard}, // (archive/ROUND22.md, "Gloves; Player Appearance")
    {"Ranger Head", pageVrsRangerHead, pageBody}, // (archive/ROUND22.md, "The ranger's head: sliders"; menurows: Advanced Settings > Body, item 8)
    {"Debug - Automation & Self-Tests", pageDebugAutomation, pageDebug, LevelDeveloper}, // (vr_menu_automation.inc)
    {"Holster Zones", pageHolsterZones, pageImmersionSettings}, // (vr_holsterzones.hpp)
    {"Graphics - Loot Beams", pageGraphicsLootBeams, pageGraphics}, // (vr_lootbeams.cpp)
    {"Ragdoll Triggers", pageKdTriggers, pageCombat}, // (QC vr_kdtrig.qc)
    {"Ragdoll Triggers - Ledges", pageKdTrigLedge, pageKdTriggers},
    {"Ragdoll Triggers - Stairs", pageKdTrigStairs, pageKdTriggers},
    {"Ragdoll Triggers - Slopes", pageKdTrigSlope, pageKdTriggers},
    {"Ragdoll Triggers - Shotgun Range", pageKdTrigShotgun, pageKdTriggers},
    {"Ragdoll Triggers - Wounded", pageKdTrigWounded, pageKdTriggers},
    {"Ragdoll Triggers - Strong Blows", pageKdTrigBlow, pageKdTriggers},
    {"Ragdoll Triggers - Explosions", pageKdTrigBlast, pageKdTriggers},
    {"Ragdoll Triggers - Thrown Bodies", pageKdTrigThrown, pageKdTriggers},
    {"Ragdoll Triggers - Shoulder Charges", pageKdTrigTackle, pageKdTriggers},
    // clang-format on
    // Combat > Monster Groups (vr_menu_mgroups.inc): a page for each group, then one for each trigger and action.
    {"Monster Groups", pageMonsterGroups, pageCombat},
#define QVR_MGROUP(g, label, ...) {"Monster Groups - " label, pageMonsterGroup<mgroups::g##Group>, pageMonsterGroups},
#include "vr_mgroups.inc"
#undef QVR_MGROUP
    {"Monster Groups - Ragdoll Triggers", pageMonsterParam<0>, pageMonsterGroups},
    {"Monster Groups - Trigger Resistance", pageMonsterParam<1>, pageMonsterGroups},
    {"Monster Groups - Ledges", pageMonsterParam<2>, pageMonsterGroups},
    {"Monster Groups - Stairs", pageMonsterParam<3>, pageMonsterGroups},
    {"Monster Groups - Slopes", pageMonsterParam<4>, pageMonsterGroups},
    {"Monster Groups - Shotgun Range", pageMonsterParam<5>, pageMonsterGroups},
    {"Monster Groups - Wounded", pageMonsterParam<6>, pageMonsterGroups},
    {"Monster Groups - Strong Blows", pageMonsterParam<7>, pageMonsterGroups},
    {"Monster Groups - Explosions", pageMonsterParam<8>, pageMonsterGroups},
    {"Monster Groups - Thrown Bodies", pageMonsterParam<9>, pageMonsterGroups},
    {"Monster Groups - Tackles", pageMonsterParam<10>, pageMonsterGroups},
    {"Monster Groups - Shove Knockdown", pageMonsterParam<11>, pageMonsterGroups},
    {"Monster Groups - Shove Push", pageMonsterParam<12>, pageMonsterGroups},
    {"Monster Groups - Hits Unbalance", pageMonsterParam<13>, pageMonsterGroups},
    {"Monster Groups - Leg Sweep", pageMonsterParam<14>, pageMonsterGroups},
    {"Monster Groups - Leg Pull and Lift", pageMonsterParam<15>, pageMonsterGroups},
    {"Monster Groups - Lift", pageMonsterParam<16>, pageMonsterGroups},
    {"Monster Groups - Neck Snap", pageMonsterParam<17>, pageMonsterGroups},
    {"Monster Groups - Manhandle", pageMonsterParam<18>, pageMonsterGroups},
    {"Monster Groups - Two-Hand Throw", pageMonsterParam<19>, pageMonsterGroups},
    {"Monster Groups - Hold Strength", pageMonsterParam<20>, pageMonsterGroups},
    {"Monster Groups - Parry Poise", pageMonsterParam<21>, pageMonsterGroups},
    {"Monster Groups - Health", pageMonsterParam<22>, pageMonsterGroups},
    {"Monster Groups - Knockdown Chance", pageMonsterParam<23>, pageMonsterGroups},
    {"Monster Groups - Time Down", pageMonsterParam<24>, pageMonsterGroups},
    {"Monster Groups - Get-Up Speed", pageMonsterParam<25>, pageMonsterGroups},
    {"Monster Groups - Neck Snap Kills", pageMonsterParam<26>, pageMonsterGroups},
    {"Monster Groups - Struggle", pageMonsterParam<27>, pageMonsterGroups},
    {"Monster Groups - Struggle Strength", pageMonsterParam<28>, pageMonsterGroups},
    {"Monster Groups - Struggle Speed", pageMonsterParam<29>, pageMonsterGroups},
    {"Monster Groups - Struggle Arm Drive", pageMonsterParam<30>, pageMonsterGroups},
    {"Monster Groups - Struggle Weaker When Hurt", pageMonsterParam<31>, pageMonsterGroups},
    {"Monster Groups - Blade: Skewer", pageMonsterParam<32>, pageMonsterGroups},
    {"Monster Groups - Limb Grab", pageMonsterParam<33>, pageMonsterGroups},
    {"Monster Groups - Limb Grab: Weight", pageMonsterParam<34>, pageMonsterGroups},
    {"Monster Groups - Limb Grab: Balance", pageMonsterParam<35>, pageMonsterGroups},
    {"Monster Groups - Limb Grab: Recover", pageMonsterParam<36>, pageMonsterGroups},
    {"Monster Groups - Limb Grab: Break Free", pageMonsterParam<37>, pageMonsterGroups},
    {"Monster Groups - Tear Limbs Off", pageMonsterParam<38>, pageMonsterGroups},
    {"Monster Groups - Disarm Resistance", pageMonsterParam<39>, pageMonsterGroups},
    {"Monster Groups - Surprise Shove", pageMonsterParam<40>, pageMonsterGroups},
    {"Monster Groups - Shove Stagger", pageMonsterParam<41>, pageMonsterGroups},
    {"Monster Health", pageMonsterHealth, pageCombat}, // (vr_menu_mgroups.inc)
    {"Ragdoll Tool", pageRagtool, pageDebug},          // (vr_menu_ragtool.inc; vr_ragtool.cpp)
    {"Ragdoll Tool - Motors", pageRagtoolParams<0>, pageRagtool},
    {"Ragdoll Tool - Joint Groups", pageRagtoolParams<1>, pageRagtool},
    {"Ragdoll Tool - Stagger and Balance", pageRagtoolParams<2>, pageRagtool},
    {"Ragdoll Tool - Shove", pageRagtoolParams<3>, pageRagtool},
    {"Ragdoll Tool - Knockdown and Get-Up", pageRagtoolParams<4>, pageRagtool},
    {"Ragdoll Tool - Death and Crawl", pageRagtoolParams<5>, pageRagtool},
    {"Ragdoll Tool - Struggle", pageRagtoolParams<6>, pageRagtool},
    {"Ragdoll Tool - Parry and Hit Stagger", pageRagtoolParams<7>, pageRagtool},
    {"Ragdoll Tool - Flail, Liquids and Hand", pageRagtoolParams<8>, pageRagtool},
    {"Saves and Autosaves", pageSaves, pageMain, LevelStandard}, // (vr_menu_settings.inc; vr_continue.cpp)
    // (The author, 2026-10-22: the holsters' rows on their own page; Carry and Auto-Collect under Playing, then one
    // Item Pickup Mode switch.)
    // clang-format off
    {"Holster Calibration", pageVrsHolsters, pageMain, LevelStandard}, // (2026-10-23: on Options itself)
    {"Options - Item Collection", pageVrsItemCollection, pageMain, LevelStandard},
    {"Options - Gameplay", pageVrsGameplay, pageMain, LevelStandard}, // (BACKLOG "Gameplay page before 1.1")
    {"Armed Grunts", pageArmedGrunts, pageCombat}, // (vr_menu_gameplay.inc; QC vr_armedgrunt.qc)
    {"Armed Grunts - Grip Editor", pageArmedGrips, pageArmedGrunts}, // (vr_menu_gameplay.inc; vr_aggrip.cpp)
    {"Embedded Blades", pageEmbeddedBlades, pageCombat}, // (vr_menu_settings.inc)
    {"Armed Humanoid Replacements", pageArmedRepl, pageArmedGrunts}, // (vr_menu_gameplay.inc; QC vr_armedrepl.qc)
    {"Armour", pageArmedArmour, pageArmedGrunts}, // (vr_menu_gameplay.inc; QC vr_agarmor.qc)
    {"Worn Backpacks", pageArmedPacks, pageArmedGrunts}, // (vr_menu_gameplay.inc; QC vr_wornpack.qc)
    {"Worn Backpacks - Grunts", pageArmedPackGrunt, pageArmedPacks, LevelDeveloper},
    {"Worn Backpacks - Knights", pageArmedPackKnight, pageArmedPacks, LevelDeveloper},
    {"Worn Backpacks - Death Knights", pageArmedPackDKnight, pageArmedPacks, LevelDeveloper},
    {"Worn Backpacks - Enforcers", pageArmedPackEnforcer, pageArmedPacks, LevelDeveloper},
    {"Worn Backpacks - Ogres", pageArmedPackOgre, pageArmedPacks, LevelDeveloper},
    {"Armed Grunts - Weapon Holds", pageArmedHolds, pageArmedGrunts}, // (vr_menu_gameplay.inc; vr_agholds.inc)
    {"Armed Grunts - IK Stretch", pageArmedStretch, pageArmedGrunts}, // (vr_menu_gameplay.inc; agpose::stretch)
    {"Armed Grunts - AI Behaviour", pageArmedAI, pageArmedGrunts}, // (vr_menu_gameplay.inc; QC vr_armedgrunt_ai.qc)
    {"Graphics Presets", pageGraphicsPresets, pageMain, LevelStandard}, // (vr_menu_pages.inc; vr_gfxpresets.cpp)
    {"Gameplay Presets", pageGameplayPresets, pageMain, LevelStandard}, // (vr_menu_settings.inc; vr_gameplaypresets.cpp)
    {"Graphics - Shoreline Foam", pageGraphicsFoam, pageGraphicsLiquids}, // (vr_menu_pages.inc; vr_water.cpp foamLook)
    {"Death Sergeant's Flail", pageFlail, pageMeleeSettings}, // AD support (vr_menu_ad_guns.inc; vr_box3d_flail.cpp)
    {"Survival Arena", pageArena, pageCombat}, // (vr_menu_gameplay.inc; QC vr_arena.qc, vr_arena_perks.qc)
    {"Wrist Gadget Font", pageFontSurface<1>, pageScreens}, // (vr_menu_pages.inc fontRows; vr_fontstyle.cpp Surface::Gadget)
    {"Ammo Screen Font", pageFontSurface<2>, pageScreens}, // (Surface::Ammo)
    {"World Text Font", pageFontSurface<3>, pageScreens}, // (Surface::World)
    {"Armour Studio", pageArmourStudio, pageDebugTools, LevelDeveloper}, // (vr_menu_debug.inc; vr_armourstudio.cpp)
    {"Texture Studio", pageTextureStudio, pageDebugTools, LevelDeveloper}, // (vr_menu_debug.inc; vr_humstudio.cpp)
    {"Pose Line-up", pageDebugPoseLineup, pageDebug, LevelDeveloper}, // (vr_menu_debug.inc; vr_poselineup.cpp)
    {"Animation Recorder", pageAnimRecorder, pageDebug, LevelDeveloper}, // (vr_menu_debug.inc; vr_animrec.cpp, ANIMATIONS.md)
    {"Visor HUD Look", pageVisorSettings, pageLocomotionSettings}, // (vr_menu_pages.inc; vr_visor.cpp)
    {"Third-Person Camera", pageFlatThirdPerson, pageLocomotionSettings}, // (vr_menu_pages.inc; vr_flattp.cpp)
    {"Run Setup", pageRunSetup, pageMaps, LevelStandard}, // (a run's difficulty, presets, mutators: vr_menu_runsetup.inc)
    {"Menu Look", pageMenuLook, pageHudHub}, // (vr_menu_pages.inc: the menus' sizes, gaps, highlights and folds)
    {"Voice Chat", pageVoiceChat, pageMain, LevelStandard}, // (vr_menu_voicechat.inc: multiplayer voice chat, MP B10v)
    {"Weapon Offsets - Attachments", pageWofsAttachments, pageWeaponOffsets, LevelDeveloper}, // (vr_menu_wofs.inc; vr_attach.cpp: the bayonet's mount)
    {"Options - Keyboard, Mouse and Controller", pageControlsDesktop, pageMain, LevelStandard}, // (menumerge: Ironwail's Options' controls; vr_menu_settings.inc)
    {"Debug - Ambient", pageDebugAmbient, pageDebug, LevelDeveloper}, // (vr_menu_debug.inc; ambshafts)
    {"Ambient - Light Shafts", pageDebugAmbShafts, pageDebugAmbient, LevelDeveloper}, // (vr_amb_shafts.cpp)
    {"Ambient - Dust Motes", pageDebugAmbMotes, pageDebugAmbient, LevelDeveloper}, // (vr_amb_motes.cpp)
    {"Debug - Grass", pageDebugGrass, pageDebug, LevelDeveloper}, // (vr_menu_debug.inc; vr_grass.cpp: the grass tools)
    {"Ambient - Moss", pageDebugMoss, pageDebugAmbient, LevelDeveloper}, // (vr_menu_debug.inc; vr_amb_moss.cpp)
    {"Ambient - Embers, Steam and Drips", pageDebugAmbientFx, pageDebugAmbient, LevelDeveloper}, // (vr_menu_debug.inc; vr_amb_fx.cpp: ambfx's tools)
    {"Ambient - Cobwebs and Flies", pageDebugWebs, pageDebugAmbient, LevelDeveloper}, // (vr_menu_debug.inc; vr_amb_webs.cpp, vr_amb_flies.cpp)
    {"Explosion Strength", pageGeomodKinds, pageGameplay}, // (vr_menu_gameplay.inc; geomodkinds: vr_blastkinds.hpp)
    {"Materials", pageGeomodMaterials, pageGameplay}, // (vr_menu_gameplay.inc; geomodkinds: vr_blastkinds.cpp)
    // clang-format on
    // vrtutorial's settings room panels (func_vr_worldui; vr_menu_pages.inc): shown in the world only, linked from no page.
    {"Turning and Looking", pageTutorialTurning, pageLocomotionSettings, LevelStandard},
    {"Moving", pageTutorialMoving, pageLocomotionSettings, LevelStandard},
    {"Force Grab Practice", pageTutorialForceGrab, pageForceGrab, LevelStandard},                 // (gripgrab)
    {"Keys: Moving and Fighting", pageTutorialKeysMoving, pageLocomotionSettings, LevelStandard}, // (tutbinds)
    {"Keys: Hands and More", pageTutorialKeysHands, pageLocomotionSettings, LevelStandard},
    // vrtutorial's pool, firing range and darkness lesson (tutpanels): their buttons' settings and a few more.
    {"Swimming Style", pageTutorialSwimming, pageSwimSettings, LevelStandard},
    {"Mantling", pageTutorialMantling, pageClimbing, LevelStandard}, // (vrmantle: the first climbing area's)
    {"Weapon Settings", pageTutorialWeapons, pageImmersionSettings, LevelStandard},
    {"Flashlight and Darkness", pageTutorialFlashlight, pageFlashlight, LevelStandard},
    {"Melee Practice", pageMeleePractice, pageMeleeSettings, LevelStandard}, // (yardmaps: the map vrmelee's panel)
#define SPILL(n, title, ...) {#n "  " title, pageSpillway##n, pageMeleeSettings, LevelStandard},
#include "vr_spill_stations.inc"
#undef SPILL
    // vrstart's settings pavilion's four panels (vr_menu_settings.inc; hutpanels): shown in the world only.
    {"Moving and Turning", pageStartMoving, pageLocomotionSettings, LevelStandard},
    {"Graphics Quality", pageStartGraphics, pageGraphicsPresets, LevelStandard},
    {"Body and Immersion", pageStartImmersion, pageBodyDisplay, LevelStandard},
    {"Advanced Graphics", pageStartGraphicsAdvanced, pageVrsDisplayGraphics, LevelStandard},
    // vrstart's Next Run panel left of the hub's teleporter (vr_menu_runsetup.inc): Run Setup's rows, both modes'.
    {"Next Run", pageRunSetupHub, pageRunSetup, LevelStandard},
    // the calibration room's two panels (calibpanels, vr_menu_settings.inc): shown in the world only, the headset's.
    {"Calibrations", pageCalRoomActions, pageVrsHeightHands, LevelStandard},
    {"Calibration Settings", pageCalRoomSettings, pageVrsHeightHands, LevelStandard},
#ifndef QVR_RELEASE
    {"Tunables", pageTunables, pageDebug, LevelDeveloper}, // a development build's (vr_menu_tunables.inc; vr_tunables.cpp)
    {"Sound Mixer", pageSoundMixer, pageDebug, LevelDeveloper}, // a development build's (vr_menu_soundmix.inc; vr_soundmix.cpp)
    // Its submenus, a page a depth (titled with the submenu shown: tunablesTitle).
    {"Tunables - Page", pageTunablesAt<1>, pageTunables, LevelDeveloper},
    {"Tunables - Subpage", pageTunablesAt<2>, pageTunablesAt<1>, LevelDeveloper},
    {"Tunables - Third Level", pageTunablesAt<3>, pageTunablesAt<2>, LevelDeveloper},
    {"Tunables - Fourth Level", pageTunablesAt<4>, pageTunablesAt<3>, LevelDeveloper},
#endif
    {"Lighter", pageLighter, pageFlashlight, LevelStandard},

    {"Settings Shortcuts", pageShortcuts, pageMain, LevelStandard},
    {"Favorites", pageFavorites, pageShortcuts, LevelStandard},
    {"Recently Changed", pageRecentSettings, pageShortcuts, LevelStandard},
    {"Recently Visited", pageRecentPages, pageShortcuts, LevelStandard},
    // The start's question and VR that couldn't start (vr_startmode.cpp): opened by the game alone.
    {"VR or Flat Screen?", pageStartQuestion, pageMain, LevelStandard},
    {"VR Didn't Start", pageStartFailure, pageMain, LevelStandard},
    {"Co-op Settings", pageCoopSettings, pageMain, LevelStandard},
};
inline constexpr int pageCount = static_cast<int>(sizeof(pages) / sizeof(pages[0]));

// The number of the page `build` builds, while compiling only (at run time two builders may share an address: above).
consteval int pageNumberOf(PageFn build)
{
    for (int p = 0; p < pageCount; p++)
    {
        if (pages[p].build.fn == build)
        {
            return p;
        }
    }
    return -1;
}

// Each page's builder in pages[] once (a link finds the first), and every page's home a page.
consteval bool pageBuildersUnique()
{
    for (int p = 0; p < pageCount; p++)
    {
        for (int q = 0; q < p; q++)
        {
            if (pages[p].build.fn == pages[q].build.fn)
            {
                return false;
            }
        }
    }
    return true;
}
static_assert(pageBuildersUnique(), "a page's builder is in pages[] twice: each page needs its own builder");

struct PageHomes
{
    int of[pageCount]; // by page: its home's number (itself for a root: Options, Advanced Settings, the Map Library)
};

// A page without a home (nullptr) is a root of the tree, the main menu's child (menunav4, his item 7: Options, Advanced
// Settings, the Map Library): its home itself, its crumbs "Main Menu > it", its Back the main menu.
consteval PageHomes pageHomesOf()
{
    PageHomes h{};
    for (int p = 0; p < pageCount; p++)
    {
        h.of[p] = pages[p].home.fn ? pageNumberOf(pages[p].home.fn) : p;
    }
    return h;
}

consteval bool pageHomesFound()
{
    const PageHomes h = pageHomesOf();
    for (int p = 0; p < pageCount; p++)
    {
        if (h.of[p] < 0)
        {
            return false;
        }
    }
    return true;
}
static_assert(pageHomesFound(), "a page's home is not in pages[]");

inline constexpr PageHomes pageHomes = pageHomesOf();

// Mode tags (menumerge; his words 2026-11-30, item 4: "VR-specific and flatscreen-specific settings/widgets should be
// systematically tagged accordingly"; docs/vr-port/MENUS.md "Mode tags"): the pages one mode alone uses. Every other
// page takes its home's mode, up the tree to the roots (Options, Advanced Settings: both). A row's mode is its own tag,
// else its cvar's (rowMode's lists, vr_menu.cpp), else its page's (stampMode, as the page is built). Flatscreen play
// (the game's gameplay on the desktop screen, FLATPLAY.md) has held weapons, holsters, melee and the body: those pages
// are both modes; only the headset's own (calibration, comfort, turning, its display) are VR-only.
struct PageModeTag
{
    PageFn     page;
    Item::Mode mode;
};
inline constexpr PageModeTag pageModeTags[] = {
    {pageVrsHeightHands, Item::VrOnly},     // height, world scale, the hands on the controllers (and Seated Play)
    {pageVrsBodyEquipment, Item::VrOnly},   // the body fitted to you (and the ammo pouch's place)
    {pageVrsHolsters, Item::VrOnly},        // where the holsters sit on you
    {pageVrsLocoControls, Item::VrOnly},    // the controllers' sticks and buttons
    {pageVrsComfortTurning, Item::VrOnly},  // vignette, teleport, snap turning
    {pageBloodFeedback, Item::BothModes},   // (under Comfort: the hits' look, both)
    {pageHeadset, Item::VrOnly},            // the OpenXR runtime, the eyes' resolution
    {pageHandGunCalibration, Item::VrOnly}, // the guns on the controllers
    {pageBodyCalibration, Item::VrOnly},
    {pagePlayerCalibration, Item::VrOnly},
    {pageRecording, Item::VrOnly},         // the desktop window's view of the headset's
    {pageVisorSettings, Item::FlatOnly},   // flatscreen play's visor HUD
    {pageFlatThirdPerson, Item::FlatOnly}, // flatscreen play's third-person camera
    {pageControlsDesktop, Item::FlatOnly}, // keyboard, mouse and gamepad (Ironwail's)
    {pageDoom, Item::VrOnly},              // Doom on the wrist gadget or its floating panel (optfix)
    {pageStartQuestion, Item::BothModes},
    {pageStartFailure, Item::BothModes},
    {pageCoopSettings, Item::BothModes},
    {pageRunSetupHub, Item::BothModes}, // vrstart's Next Run panel (runpanel2: flat play's too)
    {pageCalRoomActions, Item::VrOnly}, // the calibration room's panels (calibpanels)
    {pageCalRoomSettings, Item::VrOnly},
};

struct PageModes
{
    Item::Mode of[pageCount]; // by page: its mode (never AnyMode)
};

consteval PageModes pageModesOf()
{
    // The tagged pages' modes first (each tag's page number found once: the compiler's step limit), then every page
    // its nearest tagged page's up its homes, else both.
    PageModes tagged{};
    for (const PageModeTag& tag : pageModeTags)
    {
        if (const int p = pageNumberOf(tag.page); p >= 0)
        {
            tagged.of[p] = tag.mode;
        }
    }
    PageModes m{};
    for (int p = 0; p < pageCount; p++)
    {
        int q = p;
        for (int depth = 0; depth < 64 && tagged.of[q] == Item::AnyMode && pageHomes.of[q] != q; depth++)
        {
            q = pageHomes.of[q];
        }
        m.of[p] = tagged.of[q] != Item::AnyMode ? tagged.of[q] : Item::BothModes;
    }
    return m;
}

inline constexpr PageModes pageModes = pageModesOf();

// Every tag names a page of pages[], once.
consteval bool pageModeTagsValid()
{
    constexpr int n = static_cast<int>(sizeof(pageModeTags) / sizeof(pageModeTags[0]));
    for (int t = 0; t < n; t++)
    {
        if (pageNumberOf(pageModeTags[t].page) < 0 || pageModeTags[t].mode == Item::AnyMode)
        {
            return false;
        }
        for (int u = 0; u < t; u++)
        {
            if (pageModeTags[u].page == pageModeTags[t].page)
            {
                return false;
            }
        }
    }
    return true;
}
static_assert(pageModeTagsValid(), "pageModeTags: a page not in pages[], listed twice, or tagged AnyMode");

// A link to a builder not in pages[] does not compile: this is not constexpr, and never defined.
void linkedPageIsNotInPagesTable();

consteval PageRef::PageRef(PageFn build) : index(pageNumberOf(build))
{
    if (index < 0)
    {
        linkedPageIsNotInPagesTable();
    }
}

// A world panel's own page (vrtutorial's settings room, vr_menu_pages.inc; vrstart's pavilion, vr_menu_settings.inc;
// shown in the world only): no footer under it (addMenuDetail), and the other mode's rows always hidden on it
// (applyFilter), whatever Hide or Grey says.
[[nodiscard]] inline bool worldPanelPage(int page)
{
    constexpr PageRef worldPages[] =
        {pageTutorialTurning,
         pageTutorialMoving,
         pageTutorialForceGrab,
         pageTutorialKeysMoving,
         pageTutorialKeysHands,
         pageTutorialSwimming,
         pageTutorialMantling,
         pageTutorialWeapons,
         pageTutorialFlashlight,
         pageMeleePractice,
#define SPILL(n, ...) pageSpillway##n,
#include "vr_spill_stations.inc"
#undef SPILL
         pageStartMoving,
         pageStartGraphics,
         pageStartImmersion,
         pageStartGraphicsAdvanced,
         pageRunSetupHub};
    for (const PageRef p : worldPages)
    {
        if (page == pageIndex(p))
        {
            return true;
        }
    }
    return false;
}
