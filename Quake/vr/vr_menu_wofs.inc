// vr_menu_wofs.inc -- Weapon Offsets: the editor's actions and its pages. Part of vr_menu.cpp (included where it was:
// the same translation unit, so its anonymous namespace).

// Weapon Offsets: the settings of the weapon a hand holds (vr_wofs_*_NN of its slot), built anew
// each time the page is shown, as the weapon in hand changes.
int  weaponOffsetsHand  = 1; // 1 main hand, 0 off hand
bool weaponOffsetsStale = true;
int  weaponOffsetsSlot  = -1;

void showPage(int target);

void weaponOffsetsOtherHand()
{
    weaponOffsetsHand  = 1 - weaponOffsetsHand;
    weaponOffsetsStale = true;
    showPage(qvr::menu::currentPage()); // (the same part of Weapon Offsets)
}

int wofsAttachKind = 1; // seat-shared: the Weapon Offsets editor's (one at a time); Weapon Offsets > Attachments: the
                        // attachment kind edited (vr_attach.hpp: 1 the bayonet)
int weaponOffsetsHeldSlot = -1; // seat-shared: as wofsAttachKind; the weapon in the hand (weaponOffsetsSlot: the same;
                                // each row edits where it reads, weapons::editCvar)
int      weaponOffsetsInherit   = -1; // seat-shared: as wofsAttachKind
unsigned weaponOffsetsOwnership = 0;  // seat-shared: as wofsAttachKind; weapons::ownership of it as the page was built
                                      // (a value going to or from the shared ones rebuilds it)

void weaponOffsetsStopInheriting()
{
    weapons::stopInheriting(weaponOffsetsHeldSlot);
    weaponOffsetsStale = true;
}

void weaponOffsetsReset()
{
    weapons::resetSlotToDefaults(weaponOffsetsSlot, weapons::Part::Offsets);
    weaponOffsetsStale = true;
}

void weaponOffsetsPrint()
{
    weapons::printSlot(weaponOffsetsSlot, weapons::Part::Offsets);
}

// The kind of holster whose Holstered pose the page edits (vr_weapon_holster: 1 hips, 2 chest, 3 back), as the page was
// built: a change rebuilds it.
int weaponOffsetsHolster = -1;

[[nodiscard]] weapons::HolsterKind editedHolster()
{
    if (slotListing.holster >= 0)
    {
        return static_cast<weapons::HolsterKind>(slotListing.holster);
    }
    return static_cast<weapons::HolsterKind>(CLAMP(1, static_cast<int>(vr_weapon_holster.value), weapons::holsterKinds) - 1);
}

// Holstered: the edited kind's six back to 0 (their defaults).
void weaponOffsetsHolsteredReset()
{
    for (int f = 0; f < weapons::holsteredFields; f++)
    {
        if (cvar_t* var = weapons::editCvar(weaponOffsetsSlot, weapons::holsteredKey(editedHolster(), f)))
        {
            Cvar_SetQuick(var, var->default_string);
        }
    }
}

// The hotspot being edited (vr_weapon_hotspot, 1..4) and its type, as the page was built: a change rebuilds it.
int weaponOffsetsHotspot     = -1;
int weaponOffsetsHotspotType = -1;
// Whether the weapon's and the edited hotspot's fingers are set by hand, as the page was built (round 21, third pass).
int weaponOffsetsManual = -1;
int weaponOffsetsPreviewOwn = -1; // the page shows the off hand's controller preview offsets (vr_show_controller_off_own)
int weaponOffsetsHotspotManual = -1;

[[nodiscard]] int editedHotspot()
{
    if (slotListing.hotspot >= 0)
    {
        return slotListing.hotspot;
    }
    return CLAMP(1, static_cast<int>(vr_weapon_hotspot.value), weapons::maxHotspots) - 1;
}

// A hotspot given to a weapon whose two-handed use is forbidden (the axe, Mjolnir, the grappling hook by
// default) would never be taken: giving one allows it (Two-Handed: Allowed).
void allowTwoHands(int slot)
{
    cvar_t* mode = weapons::editCvar(slot, weapons::Key::TwoHMode);
    if (mode && static_cast<int>(mode->value) == 2) // WPN_2H_FORBIDDEN (vr_twohand.cpp)
    {
        Cvar_SetValueQuick(mode, 0.f);
        Con_Printf("Two-handed use allowed for this weapon (it has a hotspot now).\n");
    }
}

// Puts the edited hotspot (a grip) where the other hand is now, on the page's weapon.
void weaponOffsetsHotspotAtHand()
{
    const int slot = weaponOffsetsSlot;
    if (slot < 0)
    {
        return;
    }
    weapons::Hotspot h = weapons::hotspot(slot, editedHotspot());
    glm::vec3        p;
    // A cup is where the other hand's palm is (round 21, third pass); a grip, where its point is.
    const hands::State& hs = hands::current();
    const glm::vec3     at = h.type == weapons::HotspotType::Cup ? hands::palmPoint(hs, 1 - weaponOffsetsHand)
                                                                 : hs.pos[1 - weaponOffsetsHand];
    if (!view::hotspotAt(weaponOffsetsHand, at, p))
    {
        Con_Printf("Hold the weapon in the %s hand to place its hotspot with the other hand.\n",
                   weaponOffsetsHand == 1 ? "main" : "off");
        return;
    }
    if (!weapons::isGripType(h.type))
    {
        h.type = weapons::HotspotType::Grip; // a grip or a cup stays what it is
    }
    h.pos = p;
    weapons::setHotspot(slot, editedHotspot(), h);
    allowTwoHands(slot);
    weaponOffsetsStale = true;
}

// The weapon posing mode (vr_posing.cpp) on the page's weapon: the weapon (hotspot -2), a hotspot (0..3), a new one
// (-1), the edited kind of holster (-3).
void weaponOffsetsPose(int hotspot)
{
    qmodel_t* model = weapons::heldModel(weaponOffsetsHand);
    if (weapons::slotForModel(model) != weaponOffsetsHeldSlot)
    {
        Con_Printf("Posing mode: the %s hand holds another weapon now: reopen the page.\n",
                   weaponOffsetsHand == 1 ? "main" : "off");
        return;
    }
    const int            weaponHand = static_cast<int>(vr_pose_weapon_hand.value) == 0 ? HAND_OFF : HAND_MAIN;
    const posing::Target target     = hotspot == -3   ? posing::Target::Holster
                                      : hotspot == -2 ? posing::Target::Weapon
                                                      : posing::Target::Hotspot;
    if (posing::start(weaponOffsetsHeldSlot,
                      model,
                      weaponHand,
                      target,
                      target == posing::Target::Holster ? static_cast<int>(editedHolster()) : hotspot,
                      qvr::menu::currentPage()))
    {
        weaponOffsetsStale = true;
    }
}

// Align Sights to My Aim (vr_sightalign.cpp) on the page's weapon.
int  weaponOffsetsSightVersion  = -1;
bool weaponOffsetsSightFocus    = false; // the section changed: the cursor to Apply (a result) or Undo (applied)
int  weaponOffsetsSightFocusRow = -1;    // the row it goes to on the page as built last: Apply or Undo (-1: neither)

void sightAlignStart()
{
    sightalign::start(weaponOffsetsHand, qvr::menu::currentPage());
}

void sightAlignApply()
{
    sightalign::apply();
}

void sightAlignCancel()
{
    sightalign::cancel();
}

void sightAlignUndo()
{
    sightalign::undo();
}

const char* sightAlignLine(int i)
{
    const char* line = sightalign::statusLine(i);
    return line ? line : "";
}

const char* sightAlignNone()
{
    return "No sights: a melee weapon, or a gun without a sight line";
}

void weaponOffsetsPoseWeapon()
{
    weaponOffsetsPose(-2);
}

// Edit Blade Shape (vr_bladeedit.cpp) on the page's weapon in its hand, this page reopened on leaving.
void weaponOffsetsEditBlade()
{
    // (The empty hand's page: the fist's line; bladeedit::start checks the hand is still empty.)
    if (weaponOffsetsHeldSlot != weapons::fistSlot() &&
        weapons::slotForModel(weapons::heldModel(weaponOffsetsHand)) != weaponOffsetsHeldSlot)
    {
        Con_Printf("Edit Blade Shape: the %s hand holds another weapon now: reopen the page.\n",
                   weaponOffsetsHand == 1 ? "main" : "off");
        return;
    }
    if (bladeedit::start(weaponOffsetsHand, qvr::menu::currentPage()))
    {
        weaponOffsetsStale = true;
    }
}

void weaponOffsetsPoseHotspot()
{
    weaponOffsetsPose(editedHotspot());
}

void weaponOffsetsPoseNewHotspot()
{
    weaponOffsetsPose(-1);
}

// The weapon posing mode in the edited kind of holster: the holster floats in front, the weapon in it to be carried.
void weaponOffsetsPoseHolster()
{
    weaponOffsetsPose(-3);
}

void weaponOffsetsHotspotRemove()
{
    if (weaponOffsetsSlot >= 0)
    {
        weapons::setHotspot(weaponOffsetsSlot, editedHotspot(), weapons::Hotspot{});
        weaponOffsetsStale = true;
    }
}

// Effects: the page's weapon's effects as if it fired (vr_weaponfx_test).
void weaponOffsetsClipTorch()
{
    Cbuf_AddText(va("vr_flashlight 1; vr_flashlight_clip_gun %s\n", weaponOffsetsHand == 1 ? "right" : "left"));
}

void weaponOffsetsTorchReset()
{
    using weapons::Key;
    for (const Key key : {Key::TorchForward, Key::TorchUp, Key::TorchOut, Key::TorchPitch, Key::TorchYaw, Key::TorchRoll})
    {
        if (cvar_t* var = weapons::editCvar(weaponOffsetsSlot, key))
        {
            Cvar_SetQuick(var, var->default_string);
        }
    }
}

// Paint Barrel Mask (vr_barrelmask.cpp) on the page's weapon in its hand, this page reopened on leaving.
void weaponOffsetsPaintBarrel()
{
    if (weapons::heldSlot(weaponOffsetsHand) != weaponOffsetsHeldSlot)
    {
        Con_Printf("Paint Barrel Mask: the %s hand holds another weapon now: reopen the page.\n",
                   weaponOffsetsHand == 1 ? "main" : "off");
        return;
    }
    (void)barrelmask::start(weaponOffsetsHand, qvr::menu::currentPage());
}

void weaponOffsetsTestEffects()
{
    Cbuf_AddText(va("vr_weaponfx_test %d 3\n", weaponOffsetsHand == 1 ? 1 : 0));
}

// After the posing test: Shot Pitch and Yaw, under Posing Mode and under Muzzle (weapons::shotAngles).
constexpr const char* weaponOffsetsShotHelp =
    "Turns where the weapon's shots, projectiles and beams go (the red line, from the "
    "muzzle) without moving the weapon: line the red line up with the sights. "
    "Degrees, as you hold it (the off hand's yaw mirrored).";

// A slider of the page's weapon's setting (weaponOffsetsSlot's).
[[nodiscard]] Item weaponOffsetsSlider(const char* label, weapons::Key key, float min, float max, float step, const char* format)
{
    return slider(label, weapons::editCvar(weaponOffsetsSlot, key), min, max, step, format);
}

// Every Weapon Offsets page begins so (the main page and its parts, WeaponOffsetsPart): the weapon the hand holds now (an
// empty hand: the hand model), its title and Edit the Other Hand's Weapon; the main page also Inherit From. Returns the
// slot edited (weaponOffsetsSlot: the one the weapon inherits from, if it does), -1 if none (the page says so). What the
// page shows that rebuilds it (the hotspot, the Fingers choices, the holster...) is set again by the part showing it.
[[nodiscard]] int weaponOffsetsBegin(za::Vector<Item>& list, int part)
{
    using weapons::Key;
    za::String& title = listingSlots() ? slotListingTexts.title : pageTexts.weaponOffsetsTitle[part];
    weaponOffsetsHotspot = weaponOffsetsHotspotType = weaponOffsetsManual = weaponOffsetsPreviewOwn = weaponOffsetsHotspotManual = weaponOffsetsHolster = -1;
    int slot = slotListing.weapon >= 0                   ? slotListing.weapon
               : vrActive() || cls.state == ca_connected ? weapons::heldSlot(weaponOffsetsHand)
                                                         : -1;
    if (slot < 0 && cls.state == ca_connected && slotListing.prop < 0)
    {
        slot = weapons::fistSlot(); // an empty hand: the hand model's own settings
    }
    weaponOffsetsSlot         = slot;
    weaponOffsetsSightVersion = sightalign::version();

    const char* hand = weaponOffsetsHand == 1 ? "Main hand" : "Off hand";
    if (slot < 0)
    {
        title = za::String(hand) + ": hold a weapon in a game to adjust it";
        list.pushBack(header(title.cStr()));
        list.pushBack(action("Edit the Other Hand's Weapon", weaponOffsetsOtherHand));
        return -1;
    }

    const char* model = weapons::editCvar(slot, Key::ID)->string;
    title = za::String(hand) + ": " + model + " (_" + (slot + 1 < 10 ? "0" : "") + za::toString(slot + 1) + ")";

    // A weapon inheriting another's settings (InheritFrom: another look of the same model): each row edits the value
    // where this weapon reads it (weapons::editCvar: the other's, shared, or its own where it has one), and the page
    // says so. (Before weaponslots the whole page edited the other's slot, also for the keys this one read as its own.)
    const int heldSlot     = slot;
    weaponOffsetsHeldSlot  = heldSlot;
    weaponOffsetsInherit   = weapons::inheritsFrom(heldSlot);
    weaponOffsetsOwnership = weapons::ownership(heldSlot);
    za::String& inheritTitle = listingSlots() ? slotListingTexts.inheritTitle : pageTexts.weaponOffsetsInheritTitle[part];
    if (weaponOffsetsInherit >= 0)
    {
        inheritTitle = wofsSharedNote(weaponOffsetsInherit);
    }
    list = {
        header(title.cStr()),
        action("Edit the Other Hand's Weapon", weaponOffsetsOtherHand)
            .help("The page shows the weapon the hand held when it was opened: reopen it after changing weapons."),
    };
    if (part != WofsMain || slot == weapons::fistSlot())
    {
        if (weaponOffsetsInherit >= 0)
        {
            list.pushBack(header(inheritTitle.cStr()));
        }
        return slot;
    }
    za::Vector<za::Pair<float, za::String>>& inheritNames = listingSlots() ? slotListingTexts.inheritNames
                                                                           : pageTexts.weaponOffsetsInheritNames;
    inheritNames.clear();
    inheritNames.pushBack({0.f, "None"});
    for (int other = 0; other < weapons::numSlots; other++)
    {
        const char* id = weapons::cvar(other, Key::ID)->string;
        if (other != heldSlot && other != weapons::fistSlot() && id[0] && strcmp(id, "-1") != 0)
        {
            const char* base = strrchr(id, '/');
            inheritNames.pushBack({static_cast<float>(other + 1), base ? base + 1 : id});
        }
    }
    za::Vector<Choice> choices;
    for (const auto& [v, name] : inheritNames)
    {
        choices.pushBack({v, name.cStr()});
    }
    list.pushBack(cycle("Inherit From", weapons::cvar(heldSlot, Key::InheritFrom), ZA_MOVE(choices))
                      .help("Use another weapon's settings (its placement, fingers, hotspots, muzzle, screen): for another "
                            "look of the same model, set once for both. A change on these pages then changes both "
                            "weapons, except a value this one already has as its own."));
    if (weaponOffsetsInherit >= 0)
    {
        list.pushBack(header(inheritTitle.cStr()));
        list.pushBack(action("Stop Inheriting (Copy Them Here)", weaponOffsetsStopInheriting)
                          .help("This weapon gets its own copy of the settings it shares, to change apart."));
    }
    return slot;
}

// A part of Weapon Offsets with nothing for the empty hand (its own settings: Hand and Grip), or no weapon held.
[[nodiscard]] const char* weaponOffsetsFistNote()
{
    return "The empty hand: its placement is under Hand and Grip";
}

[[nodiscard]] za::Vector<Item> weaponOffsetsNoWeapon(za::Vector<Item>& list, int slot)
{
    if (slot >= 0)
    {
        list.pushBack(info(weaponOffsetsFistNote));
        list.pushBack(open("Hand and Grip", pageIndex(pageWofsHand)));
    }
    return ZA_MOVE(list);
}

// Weapon Offsets: the posing mode, the parts' pages (weaponOffsetsPartPages) and the weapon's own actions.
za::Vector<Item> pageWeaponOffsets()
{
    using weapons::Key;
    za::Vector<Item> list;
    const int        slot = weaponOffsetsBegin(list, WofsMain);
    if (slot < 0)
    {
        return list;
    }
    const auto  s        = weaponOffsetsSlider;
    const bool  fist     = slot == weapons::fistSlot(); // the empty hand's "weapon" is the hand model
    const char* shotHelp = weaponOffsetsShotHelp;
    if (!fist)
    {
        // The weapon posing mode (vr_posing.cpp).
        list.pushBackMultiple(
            header("Posing Mode"),
            action("Pose This Weapon", weaponOffsetsPoseWeapon)
                .help("The weapon floats still in front of you: put the weapon hand on it as you want to hold it and "
                      "press the other hand's A/X to set its place in the hand. B/Y undoes, the trigger goes on to the "
                      "hotspots, the stick turns the weapon, the menu button comes back here."),
            action("Edit Blade Shape", weaponOffsetsEditBlade)
                .help("What this weapon's blows strike with, shaped by hand with the weapon in its hand (Show Melee "
                      "Blades on): the other hand's grip drags the tip, the near end, the width, five points of the "
                      "curve and a head's corners. A panel: Undo, Reset Blade, Straighten, Head Box, Cancel, Done (its "
                      "values printed to the console). B/Y undoes, the menu button is Done."),
            cycle("Weapon Hand", vr_pose_weapon_hand, {{1.f, "Main Hand"}, {0.f, "Off Hand (Mirrored)"}})
                .help("The hand that poses the weapon (the settings are shared: the off hand's are mirrored). The other "
                      "hand poses the hotspots and confirms."),
            cycle("Tuning Offsets on Confirm", vr_pose_reset_offsets, {{0.f, "Keep"}, {1.f, "Set to 0"}})
                .help("Keep: the pose is kept with Hand and Weapon Together, Hand Only and Held Hand as they are. "
                      "Set to 0: confirming sets them to 0 (the pose alone places the hand)."),
            s("Shot Pitch (up)", Key::ShotPitch, -10.f, 10.f, 0.1f, "%+.1f").extend(-180.f, 180.f).help(shotHelp),
            s("Shot Yaw (left)", Key::ShotYaw, -10.f, 10.f, 0.1f, "%+.1f").extend(-45.f, 45.f).help(shotHelp));
    }
    else
    {
        // The empty hand's blow line (vr_bladeedit.cpp's fist session: vr_melee_fist_*).
        list.pushBackMultiple(header("Posing Mode"),
                              action("Edit Blade Shape", weaponOffsetsEditBlade)
                                  .help("The empty hand's blow line (what a punch strikes with, gloved, bare or ghost hands alike), shaped "
                                        "by hand (Show Melee Blades on): the other hand's grip drags its knuckles end, its fist end and "
                                        "its width. A panel: Undo, Reset Line, Mirror (the off hand's line the main hand's mirrored), "
                                        "Cancel, Done (its values printed to the console). B/Y undoes, the menu button is Done."));
    }
    list.pushBack(header("Settings"));
    for (const WeaponOffsetsPartPage& part : weaponOffsetsPartPages)
    {
        if (!fist || part.build == pageWofsHand)
        {
            list.pushBack(open(fist ? "The Hand" : part.link, pageIndex(part.build)).help(part.help));
        }
    }
    list.pushBackMultiple(open("Weight, Melee and Throwing", pageIndex(pageWeaponWeights))
                              .help("Weapon Weights: its mass, balance and length, how it follows your hand, its melee and throw damage, "
                                    "its spin thrown."),
                          header("This Weapon"),
                          action("Print Changes to Console", weaponOffsetsPrint)
                              .help("Prints this weapon's offsets that differ from the defaults, ready to be made the shipped defaults."),
                          action("Reset This Weapon", weaponOffsetsReset)
                              .help("This weapon's offsets (every Weapon Offsets page's) back to their defaults. Its weight settings (Weapon "
                                    "Weights) stay."));
    return list;
}

za::Vector<Item> pageWofsHand()
{
    using weapons::Key;
    za::Vector<Item> list;
    const int        slot = weaponOffsetsBegin(list, WofsHand);
    if (slot < 0)
    {
        return list;
    }
    const auto s    = weaponOffsetsSlider;
    const bool fist = slot == weapons::fistSlot(); // the empty hand's "weapon" is the hand model
    list.pushBackMultiple(header(fist ? "The Hand" : "Weapon in the Hand"),
                          s("Offset X (forward)", Key::OffsetX, -30.f, 30.f, 0.1f, "%.2f")
                              .extend(-150.f, 150.f)
                              .help(fist ? "Moves the drawn hand."
                                         : "Where the weapon sits in the hand (the hand is where the controller is, and its fingers wrap "
                                           "the weapon's grip). Doesn't change where it aims."),
                          s("Offset Y (left)", Key::OffsetY, -30.f, 30.f, 0.1f, "%.2f").extend(-150.f, 150.f),
                          s("Offset Z (up)", Key::OffsetZ, -30.f, 30.f, 0.1f, "%.2f").extend(-150.f, 150.f),
                          s("Pitch", Key::Pitch, -180.f, 180.f, 0.5f, "%.1f").help("How the weapon is turned in the hand."),
                          s("Yaw", Key::Yaw, -180.f, 180.f, 0.5f, "%.1f"),
                          s("Roll", Key::Roll, -180.f, 180.f, 0.5f, "%.1f"),
                          s("Scale", Key::Scale, 0.1f, 3.f, 0.01f, "%.2f").extend(0.02f, 10.f),
                          cycle("Hide Hand", weapons::editCvar(slot, Key::HideHand), {{0.f, "No"}, {1.f, "Yes"}}));
    if (!fist)
    {
        // Round 21, third pass: the tuning offsets, applied last, and the aids to see them by.
        const char* frameHelp =
            "In the controller's aim frame: X forward, Y left, Z up (as for the main hand; the off hand "
            "mirrored).";
        list.pushBackMultiple(header("Tuning Aids"),
                              toggle("Show Controller", vr_show_controller)
                                  .help("Draws each controller as tracked: a Quest 3 controller at its grip, translucent, with its axes (red "
                                        "along the handle, green left, blue up), before any offset; the hand's point (yellow) where the "
                                        "offsets below move it. Line it up with your real controller under Controller Preview."),
                              toggle("Show Controller Laser", vr_show_controller_laser)
                                  .help("White: where the controller points (Gun Angle included). Red: where the weapon's shots go, from "
                                        "its muzzle. Green: the weapon's barrel, as drawn. Turn the weapon (Pitch, Yaw) until green runs "
                                        "along red, or the shots (Shot Pitch, Shot Yaw: Muzzle and Sights) until red meets the sights."));
        // After the posing test: the preview's offsets, to match the real controllers (drawControllerPreview).
        const char* previewHelp =
            "Moves the Show Controller preview (not the hands or weapons) to match your real controller: "
            "centimetres along its axes (red: along the handle, green: left, blue: up), degrees.";
        list.pushBackMultiple(header("Controller Preview (Show Controller)"),
                              cycle("Off Hand Preview",
                                    vr_show_controller_off_own,
                                    {{0.f, "Mirrors the Main Hand's"}, {1.f, "Its Own"}})
                                  .help("The sliders above are the main hand's; the off hand's preview mirrors them (Y, Yaw and Roll the other "
                                        "way), or takes its own."));
        weaponOffsetsPreviewOwn = vr_show_controller_off_own.value != 0.f ? 1 : 0;
        if (weaponOffsetsPreviewOwn)
        {
            list.pushBackMultiple(slider("Off Hand X (red)", vr_show_controller_off_x, -10.f, 10.f, 0.1f, "%+.1f cm")
                                      .extend()
                                      .help(previewHelp),
                                  slider("Off Hand Roll", vr_show_controller_off_roll, -45.f, 45.f, 0.5f, "%+.1f")
                                      .extend(-180.f, 180.f)
                                      .help(previewHelp));
        }
        list.pushBackMultiple(header("Hand and Weapon Together"),
                              s("Together X (forward)", Key::WholeX, -15.f, 15.f, 0.1f, "%+.1f")
                                  .extend()
                                  .help("Moves the hand and the weapon together, last (after the fingers wrap it and the palm fits): the "
                                        "muzzle, the aim and the melee move with them. Use it to put the drawn hand back on the controller. "
                                        "Units."),
                              s("Together Y (left)", Key::WholeY, -15.f, 15.f, 0.1f, "%+.1f").extend().help(frameHelp),
                              s("Together Z (up)", Key::WholeZ, -15.f, 15.f, 0.1f, "%+.1f").extend().help(frameHelp),
                              s("Together Pitch (up)", Key::WholePitch, -45.f, 45.f, 0.5f, "%+.1f")
                                  .extend(-180.f, 180.f)
                                  .help("Turns the hand and the weapon together about the controller's point: the aim turns too."),
                              s("Together Yaw (left)", Key::WholeYaw, -45.f, 45.f, 0.5f, "%+.1f").extend(-180.f, 180.f),
                              s("Together Roll", Key::WholeRoll, -45.f, 45.f, 0.5f, "%+.1f").extend(-180.f, 180.f),
                              header("Hand Only"),
                              s("Hand X (forward)", Key::HandOnlyX, -10.f, 10.f, 0.1f, "%+.1f")
                                  .extend()
                                  .help("Moves the drawn hand alone on the weapon: the weapon, its muzzle and its aim stay; the fingers wrap "
                                        "it again. Units."),
                              s("Hand Y (left)", Key::HandOnlyY, -10.f, 10.f, 0.1f, "%+.1f").extend().help(frameHelp),
                              s("Hand Z (up)", Key::HandOnlyZ, -10.f, 10.f, 0.1f, "%+.1f").extend().help(frameHelp),
                              s("Hand Pitch (up)", Key::HandOnlyPitch, -45.f, 45.f, 0.5f, "%+.1f")
                                  .extend(-180.f, 180.f)
                                  .help("Turns the drawn hand alone about its palm (a bent wrist straightened): the weapon stays."),
                              s("Hand Yaw (left)", Key::HandOnlyYaw, -45.f, 45.f, 0.5f, "%+.1f").extend(-180.f, 180.f),
                              s("Hand Roll", Key::HandOnlyRoll, -45.f, 45.f, 0.5f, "%+.1f").extend(-180.f, 180.f));
        // The reverse grip, blade down (archive/ROUND25.md "revgrip"; vr_view_weapon.cpp reverseTurn).
        list.pushBackMultiple(header("Reverse Grip (Blade Down)"),
                              cycle("Reverse Grip", weapons::editCvar(slot, Key::RevGrip), {{0.f, "No"}, {1.f, "Yes"}})
                                  .help("Yes: taken with its blade pointing to your little finger's side, it is held blade down (turned half "
                                        "round in the hand), and its eject button (B/Y) flips the grip. A force grab always takes it upright. "
                                        "Tune the reversed hold below while holding it so (Debug > Tunables > Weapons > Reverse Grip: on, "
                                        "the flip's time and sound)."));
        {
            const char* revHelp =
                "Held reversed: moves the weapon in the hand on top of the half turn (units; in the controller's "
                "aim frame: X forward, Y left, Z up; the off hand mirrored).";
            list.pushBackMultiple(s("Reversed X (forward)", Key::RevX, -10.f, 10.f, 0.1f, "%+.1f").extend().help(revHelp),
                                  s("Reversed Y (left)", Key::RevY, -10.f, 10.f, 0.1f, "%+.1f").extend().help(revHelp),
                                  s("Reversed Z (up)", Key::RevZ, -10.f, 10.f, 0.1f, "%+.1f").extend().help(revHelp),
                                  s("Reversed Pitch (up)", Key::RevPitch, -45.f, 45.f, 0.5f, "%+.1f")
                                      .extend(-180.f, 180.f)
                                      .help("Held reversed: turns the weapon in the hand on top of the half turn (degrees)."),
                                  s("Reversed Yaw (left)", Key::RevYaw, -45.f, 45.f, 0.5f, "%+.1f").extend(-180.f, 180.f),
                                  s("Reversed Roll", Key::RevRoll, -45.f, 45.f, 0.5f, "%+.1f").extend(-180.f, 180.f),
                                  cycle("Reversed Thumb",
                                        weapons::editCvar(slot, Key::RevThumbTop),
                                        {{0.f, "Wrapped"}, {1.f, "Over the Pommel"}})
                                      .help("Held reversed: the thumb wraps the handle, or lies along the top of the fist over the pommel."),
                                  s("Reversed Thumb Curl", Key::RevThumbBias, -1.f, 1.f, 0.02f, "%+.2f")
                                      .help("Held reversed: closes (+) or opens (-) the thumb on top of the Fingers page's Thumb."));
            // The flip grip (archive/ROUND25.md "flipgrip"): the second hand on the reversed weapon's hotspot, drawn.
            const char* helpHelp =
                "Held reversed: your other hand on its two-handed hotspot holds it as on the upright weapon, turned "
                "with it. This moves that hand as drawn on top (units, as the hotspot's Held Hand X/Y/Z), only "
                "while reversed.";
            const char* helpTurn =
                "Held reversed: turns your other hand on its two-handed hotspot as drawn (degrees, as the "
                "hotspot's Held Hand Pitch/Yaw/Roll), only while reversed.";
            list.pushBackMultiple(s("Reversed 2H Hand X", Key::RevHelpX, -10.f, 10.f, 0.1f, "%+.1f").extend().help(helpHelp),
                                  s("Reversed 2H Hand Y", Key::RevHelpY, -10.f, 10.f, 0.1f, "%+.1f").extend().help(helpHelp),
                                  s("Reversed 2H Hand Z", Key::RevHelpZ, -10.f, 10.f, 0.1f, "%+.1f").extend().help(helpHelp),
                                  s("Reversed 2H Hand Pitch", Key::RevHelpPitch, -45.f, 45.f, 0.5f, "%+.1f")
                                      .extend(-180.f, 180.f)
                                      .help(helpTurn),
                                  s("Reversed 2H Hand Yaw", Key::RevHelpYaw, -45.f, 45.f, 0.5f, "%+.1f")
                                      .extend(-180.f, 180.f)
                                      .help(helpTurn),
                                  s("Reversed 2H Hand Roll", Key::RevHelpRoll, -45.f, 45.f, 0.5f, "%+.1f")
                                      .extend(-180.f, 180.f)
                                      .help(helpTurn));
        }
    }
    return list;
}

za::Vector<Item> pageWofsFingers()
{
    using weapons::Key;
    za::Vector<Item> list;
    const int        slot = weaponOffsetsBegin(list, WofsFingers);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return weaponOffsetsNoWeapon(list, slot);
    }
    const auto  s = weaponOffsetsSlider;
    const char* fingerHelp =
        "Closes (+) or opens (-) this finger on top of how it wraps the weapon on its own "
        "(a share of a full curl).";
    list.pushBackMultiple(header("Fingers on the Weapon"),
                          cycle("Fingers", weapons::editCvar(slot, Key::FingerManual), {{0.f, "Automatic"}, {1.f, "Manual"}})
                              .help("Automatic: the fingers wrap the weapon on their own. Manual: they take the curls set below (no "
                                    "fitting); the index finger still pulls the trigger."));
    weaponOffsetsManual = weapons::value(slot, Key::FingerManual) >= 0.5f ? 1 : 0;
    if (weaponOffsetsManual)
    {
        const char* curlHelp = "How far this finger is curled: 0 open, 1 a fist (the controller's grip still opens it).";
        list.pushBackMultiple(s("Thumb Curl", Key::FingerCurlThumb, 0.f, 1.f, 0.02f, "%.2f").help(curlHelp),
                              s("Thumb Across", Key::FingerThumbAcross, 0.f, 1.f, 0.02f, "%.2f")
                                  .help("How far the thumb turns across the palm: 0 beside the hand, 1 across it."),
                              s("Index Curl", Key::FingerCurlIndex, 0.f, 1.f, 0.02f, "%.2f").help(curlHelp),
                              s("Middle Curl", Key::FingerCurlMiddle, 0.f, 1.f, 0.02f, "%.2f").help(curlHelp),
                              s("Ring Curl", Key::FingerCurlRing, 0.f, 1.f, 0.02f, "%.2f").help(curlHelp),
                              s("Little Curl", Key::FingerCurlPinky, 0.f, 1.f, 0.02f, "%.2f").help(curlHelp));
    }
    else
    {
        list.pushBack(s("Overlap", Key::GripOverlap, 0.f, 1.f, 0.05f, "%.2f")
                          .help("How far the fingers and palm may sink into the weapon: 0 they stop on its surface, 1 a "
                                "centimetre in."));
    }
    list.pushBackMultiple(s("Thumb", Key::FingerThumbBias, -1.f, 1.f, 0.02f, "%+.2f").help(fingerHelp),
                          s("Index Finger", Key::FingerIndexBias, -1.f, 1.f, 0.02f, "%+.2f").help(fingerHelp),
                          s("Middle Finger", Key::FingerMiddleBias, -1.f, 1.f, 0.02f, "%+.2f").help(fingerHelp),
                          s("Ring Finger", Key::FingerRingBias, -1.f, 1.f, 0.02f, "%+.2f").help(fingerHelp),
                          s("Little Finger", Key::FingerPinkyBias, -1.f, 1.f, 0.02f, "%+.2f").help(fingerHelp),
                          s("Thumb X (forward)", Key::FingerThumbX, -4.f, 4.f, 0.05f, "%+.2f")
                              .extend(-20.f, 20.f)
                              .help("Moves the thumb on the hand."),
                          s("Thumb Y (palm)", Key::FingerThumbY, -4.f, 4.f, 0.05f, "%+.2f").extend(-20.f, 20.f),
                          s("Thumb Z (up)", Key::FingerThumbZ, -4.f, 4.f, 0.05f, "%+.2f").extend(-20.f, 20.f));
    return list;
}

za::Vector<Item> pageWofsSights()
{
    using weapons::Key;
    za::Vector<Item> list;
    weaponOffsetsSightFocusRow = -1;
    const int slot             = weaponOffsetsBegin(list, WofsSights);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return weaponOffsetsNoWeapon(list, slot);
    }
    const auto  s        = weaponOffsetsSlider;
    const char* shotHelp = weaponOffsetsShotHelp;
    // Align Sights to My Aim (vr_sightalign.cpp).
    list.pushBack(header("Align Sights to My Aim"));
    if (sightalign::alignable(weaponOffsetsHand))
    {
        if (sightalign::phase() == sightalign::Phase::Result)
        {
            weaponOffsetsSightFocusRow = static_cast<int>(list.size());
            list.pushBack(action("Apply", sightAlignApply)
                              .help("Turns the hand and the gun together about your fist (Hand and Weapon Together) so "
                                    "that the sights line up in front of your dominant eye, and the shots onto the "
                                    "sight line (Shot Pitch and Yaw). Undo puts the values back."));
            list.pushBack(action("Cancel", sightAlignCancel).help("Nothing changes."));
        }
        else
        {
            list.pushBack(action("Align Sights to My Aim", sightAlignStart)
                              .help("Close your eyes and lower the gun. After three beeps and a high one, raise it as you "
                                    "raise your own gun, and hold still: a click takes it. Lower it and raise it again "
                                    "after each click, until the chime. Then open your eyes: Apply or Cancel. The menu "
                                    "button stops."));
            if (sightalign::canUndo())
            {
                weaponOffsetsSightFocusRow = static_cast<int>(list.size());
                list.pushBack(action("Undo", sightAlignUndo).help("Puts back the values from before Apply, exactly."));
            }
        }
        for (int i = 0; sightalign::statusLine(i); i++)
        {
            list.pushBack(infoLine(sightAlignLine, i));
        }
    }
    else
    {
        list.pushBack(info(sightAlignNone));
    }
    list.pushBackMultiple(cycle("Dominant Eye", vr_dominant_eye, {{0.f, "Right"}, {1.f, "Left"}})
                              .help("The eye that looks along the sights: pointing at something with both eyes open, the one that stays on "
                                    "it when you close the other."),
                          toggle("Show Sight Line", vr_show_sight_line)
                              .help("Draws each held gun's sight line in blue: its rear point (yellow), its front one (cyan), and the line through "
                                    "them to the wall. Painted sights: the shotguns, the lightning gun; the others a line along the top."));
    {
        const char* placeHelp =
            "Playing on the desktop screen, this gun's ironsight (right mouse button) moved from where its "
            "sights line up through your eye: forward (further from the eye), right and up (units), its "
            "muzzle turned up (degrees). 0: the sights exactly on the crosshair. Changes show at once while "
            "aiming; your shots still go to the crosshair.";
        list.pushBackMultiple(header("Flat-Screen Aim"),
                              cycle("Right Click Aim",
                                    weapons::editCvar(slot, Key::FlatAimMode),
                                    {{0.f, "Ironsight"}, {1.f, "Zoom"}})
                                  .help("Playing on the desktop screen: Ironsight brings this gun up to your eye on its sights and fades the "
                                        "crosshair; Zoom narrows the view the same way but leaves the gun where it is, the crosshair kept "
                                        "(for guns with no sights to look down). Locomotion > Right Click Aim can set every gun's at once."),
                              s("Ironsight Forward", Key::FlatSightFwd, -10.f, 10.f, 0.1f, "%+.1f").help(placeHelp),
                              s("Ironsight Right", Key::FlatSightRight, -10.f, 10.f, 0.1f, "%+.1f").help(placeHelp),
                              s("Ironsight Up", Key::FlatSightUp, -10.f, 10.f, 0.1f, "%+.1f").help(placeHelp),
                              s("Ironsight Pitch (up)", Key::FlatSightPitch, -20.f, 20.f, 0.5f, "%+.1f").help(placeHelp));
    }
    list.pushBackMultiple(header("Muzzle"),
                          s("Muzzle X", Key::MuzzleOffsetX, -30.f, 30.f, 0.1f, "%.2f")
                              .extend(-150.f, 150.f)
                              .help("Where shots and the muzzle flash start, from the muzzle vertex."),
                          s("Muzzle Y", Key::MuzzleOffsetY, -30.f, 30.f, 0.1f, "%.2f").extend(-150.f, 150.f),
                          s("Muzzle Z", Key::MuzzleOffsetZ, -30.f, 30.f, 0.1f, "%.2f").extend(-150.f, 150.f),
                          s("Shot Pitch (up)", Key::ShotPitch, -10.f, 10.f, 0.1f, "%+.1f").extend(-180.f, 180.f).help(shotHelp),
                          s("Shot Yaw (left)", Key::ShotYaw, -10.f, 10.f, 0.1f, "%+.1f").extend(-45.f, 45.f).help(shotHelp));
    return list;
}

za::Vector<Item> pageWofsTwoHanded()
{
    using weapons::Key;
    za::Vector<Item> list;
    const int        slot = weaponOffsetsBegin(list, WofsTwoHanded);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return weaponOffsetsNoWeapon(list, slot);
    }
    const auto s = weaponOffsetsSlider;
    // The two-handed grips: the hotspot being edited.
    const int              index = editedHotspot();
    const weapons::Hotspot h     = weapons::hotspot(slot, index);
    weaponOffsetsHotspot         = index;
    weaponOffsetsHotspotType     = static_cast<int>(h.type);
    const auto hk = [&](int field) { return weapons::editCvar(slot, weapons::hotspotKey(index, field)); };
    list.pushBackMultiple(
        header("Other Hand's Grips (Hotspots)"),
        cycle("Two-Handed",
              weapons::editCvar(slot, Key::TwoHMode),
              {{0.f, "Allowed"}, {1.f, "Allowed, No Stock"}, {2.f, "Not Allowed"}, {3.f, "Sword"}})
            .help("Whether the other hand may hold this weapon. Not Allowed ignores its hotspots (giving it a "
                  "hotspot allows it). No Stock: never steadied at the shoulder. Sword: the other hand below "
                  "the holding hand or on the blade."),
        cycle("Other Hand Anywhere",
              weapons::editCvar(slot, Key::AnyGripMode),
              {{-1.f, "As Carrying Setting"}, {0.f, "As a Foregrip"}, {1.f, "Support Only"}, {2.f, "Rigid"}})
            .help("The other hand gripping this weapon away from its handle and hotspots (Carrying: Weapons "
                  "Anywhere): both hands aim it from there, it only bears the weight, or the weapon follows both "
                  "hands rigidly. As Carrying Setting: Carrying's Other Hand Anywhere. Two-Handed Not Allowed: "
                  "support only."),
        cycle("Hotspot", vr_weapon_hotspot, {{1.f, "1"}, {2.f, "2"}, {3.f, "3"}, {4.f, "4"}})
            .help("Where the other hand may hold the weapon: it takes the one nearest it, less its bias. Pick one to edit."),
        cycle("Type", hk(0), {{0.f, "None"}, {1.f, "Grip"}, {2.f, "Blade"}, {3.f, "Cup"}})
            .help("Grip: a point (a foregrip, a pump, a magazine) the hand is drawn on; the two hands aim the weapon. "
                  "Blade: the half-sword grip along the blade. Cup: a two-handed pistol grip, the hand under and "
                  "round the holding hand (it doesn't aim)."),
        action("Pose This Hotspot", weaponOffsetsPoseHotspot)
            .help("Posing mode on this hotspot (a grip if it has no type): the weapon floats, held by the weapon "
                  "hand; put the other hand where it should hold it and press the weapon hand's A/X."),
        action("Pose a New Hotspot", weaponOffsetsPoseNewHotspot).help("The same on the first free hotspot."));
    if (h.type == weapons::HotspotType::Blade)
    {
        list.pushBack(slider("Along the Blade", hk(1), 0.f, 1.f, 0.01f, "%.2f")
                          .help("Where on the blade the grip is centred: a share of the way from the hand to the tip."));
        list.pushBack(slider("Blade Grip Ends At", hk(2), 0.f, 1.05f, 0.01f, "%.2f")
                          .help("How far towards the tip the hand may hold it and slide along it: a share of the way "
                                "from the hand to the tip (0: just past the tip). The crowbar's ends short of its hook."));
    }
    else
    {
        list.pushBackMultiple(slider("Hotspot X", hk(1), -40.f, 40.f, 0.1f, "%.2f")
                                  .extend(-200.f, 200.f)
                                  .help(h.type == weapons::HotspotType::Cup
                                            ? "Where the helping hand's palm sits, in the weapon's model units: it is taken there (by the "
                                              "palm) and drawn there."
                                            : "The grip's point, in the weapon's model units."),
                              slider("Hotspot Y", hk(2), -40.f, 40.f, 0.1f, "%.2f").extend(-200.f, 200.f),
                              slider("Hotspot Z", hk(3), -40.f, 40.f, 0.1f, "%.2f").extend(-200.f, 200.f),
                              action("Put It Where the Other Hand Is", weaponOffsetsHotspotAtHand)
                                  .help("Makes this hotspot a grip at the other hand, as it is now (a cup: at its palm)."));
    }
    list.pushBackMultiple(slider("Hand Pitch", hk(5), -90.f, 90.f, 1.f, "%.0f")
                              .extend(-180.f, 180.f)
                              .help("How the hand holding it is turned there."),
                          slider("Hand Yaw", hk(6), -90.f, 90.f, 1.f, "%.0f").extend(-180.f, 180.f),
                          slider("Hand Roll", hk(7), -180.f, 180.f, 1.f, "%.0f"),
                          cycle("Thumb", hk(8), {{0.f, "Wraps round"}, {1.f, "Along the top"}})
                              .help("Whether the thumb wraps round it with the fingers, or lies along its top."),
                          cycle("Fingers There", hk(16), {{0.f, "Automatic"}, {1.f, "Manual"}})
                              .help("Automatic: the hand holding it wraps it on its own. Manual: its fingers take the curls set here."));
    weaponOffsetsHotspotManual = h.manual ? 1 : 0;
    if (h.manual)
    {
        const char* curlHelp = "How far this finger is curled: 0 open, 1 a fist.";
        list.pushBackMultiple(slider("Thumb Curl There", hk(17), 0.f, 1.f, 0.02f, "%.2f").help(curlHelp),
                              slider("Thumb Across There", hk(22), 0.f, 1.f, 0.02f, "%.2f")
                                  .help("How far the thumb turns across the palm: 0 beside the hand, 1 across it."),
                              slider("Index Curl There", hk(18), 0.f, 1.f, 0.02f, "%.2f").help(curlHelp),
                              slider("Middle Curl There", hk(19), 0.f, 1.f, 0.02f, "%.2f").help(curlHelp),
                              slider("Ring Curl There", hk(20), 0.f, 1.f, 0.02f, "%.2f").help(curlHelp),
                              slider("Little Curl There", hk(21), 0.f, 1.f, 0.02f, "%.2f").help(curlHelp));
    }
    else
    {
        list.pushBack(slider("Overlap There", hk(9), 0.f, 1.f, 0.05f, "%.2f")
                          .help("How far the hand holding it may sink into the weapon: 0 not at all, 1 a centimetre (into "
                                "the other hand, on a cup: Hand/Gun Calibration's Fit Overlap: Hands)."));
    }
    list.pushBackMultiple(slider("Held Hand X (forward)", hk(10), -10.f, 10.f, 0.1f, "%+.1f")
                              .extend()
                              .help("Moves the hand drawn on this hotspot once it holds it (visual only: where it is taken, and the "
                                    "aim, don't change). In the holding hand's aim frame, units; as for the off hand helping."),
                          slider("Held Hand Y (left)", hk(11), -10.f, 10.f, 0.1f, "%+.1f").extend(),
                          slider("Held Hand Z (up)", hk(12), -10.f, 10.f, 0.1f, "%+.1f").extend(),
                          slider("Held Hand Pitch (up)", hk(13), -45.f, 45.f, 0.5f, "%+.1f")
                              .extend(-180.f, 180.f)
                              .help("Turns it there, about its palm."),
                          slider("Held Hand Yaw (left)", hk(14), -45.f, 45.f, 0.5f, "%+.1f").extend(-180.f, 180.f),
                          slider("Held Hand Roll", hk(15), -45.f, 45.f, 0.5f, "%+.1f").extend(-180.f, 180.f));
    list.pushBackMultiple(slider("Bias", hk(4), 0.f, 10.f, 0.1f, "%.1f")
                              .extend(0.f, 50.f)
                              .help("Units taken off its distance: larger, easier to take than the others."),
                          slider("Stickiness", hk(23), 0.5f, 4.f, 0.05f, "%.2fx")
                              .extend(0.1f, 20.f)
                              .help("Once your other hand holds it, times how far it may go off it (20 units), out of line (Aiming: 2H "
                                    "Aiming Threshold) and past the muzzle before it lets go; times Aiming: 2H Grip Stickiness too, more "
                                    "while swinging. For heavy weapons swung with two hands."));
    if (h.type == weapons::HotspotType::Grip)
    {
        list.pushBack(cycle("Ignore Animation", hk(25), {{0.f, "Off"}, {1.f, "On"}})
                          .help("On: the hand on this grip stays where the grip is, ignoring the weapon's firing "
                                "animation (frame 0 assumed): for a grip beside a barrel that spins. Off: it moves "
                                "with the parts the animation moves, a pump or a slide."));
    }
    if (h.type == weapons::HotspotType::Cup)
    {
        list.pushBack(cycle("Two-Handed Aim", hk(24), {{0.f, "Off"}, {1.f, "On"}})
                          .help("On: this cup aims the weapon as a grip does, by the line between your hands (the "
                                "Widowmaker's front handle). Off: the holding hand alone aims it. A cup beside or under the "
                                "holding hand never aims."));
    }
    list.pushBackMultiple(action("Remove This Hotspot", weaponOffsetsHotspotRemove),
                          toggle("Show Hotspots", vr_show_weapon_hotspots)
                              .help("Marks the held weapons' hotspots (the edited one white)."));
    list.pushBackMultiple(header("Two-Handed Aim"),
                          s("Aim Offset X", Key::TwoHOffsetX, -30.f, 30.f, 0.1f, "%.2f")
                              .extend(-150.f, 150.f)
                              .help("Moves the point the aim is taken from, in the holding hand's frame (nothing drawn moves)."),
                          s("Aim Offset Y", Key::TwoHOffsetY, -30.f, 30.f, 0.1f, "%.2f").extend(-150.f, 150.f),
                          s("Aim Offset Z", Key::TwoHOffsetZ, -30.f, 30.f, 0.1f, "%.2f").extend(-150.f, 150.f),
                          s("Aim Pitch", Key::TwoHPitch, -180.f, 180.f, 0.5f, "%.1f")
                              .help("Turns the two-handed aim (a sword: its blade's direction in the model)."),
                          s("Aim Yaw", Key::TwoHYaw, -180.f, 180.f, 0.5f, "%.1f"),
                          s("Aim Roll", Key::TwoHRoll, -180.f, 180.f, 0.5f, "%.1f"));
    return list;
}

// Virtual Stock: how far the virtual stock steadies the page's hand's aim now (twohand::stock).
[[nodiscard]] const char* weaponOffsetsStockReadout(int /* unused */)
{
    za::String& text = readouts.weaponOffsetsStock;
    text             = static_cast<int>(vr_2h_mode.value) != 2
                           ? za::String("Now: off (2H Aiming below is not Virtual Stock)")
                           : za::String(va("Now: two-handed %.0f%%, at the shoulder %.0f%%",
                                           100.f * twohand::transition(weaponOffsetsHand),
                                           100.f * twohand::stock(weaponOffsetsHand)));
    return text.cStr();
}

za::Vector<Item> pageWofsStock()
{
    using weapons::Key;
    za::Vector<Item> list;
    const int        slot = weaponOffsetsBegin(list, WofsStock);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return weaponOffsetsNoWeapon(list, slot);
    }
    const auto  s = weaponOffsetsSlider;
    const char* turnHelp =
        "Turns the aim (and the weapon) while it is steadied at your shoulder, on top of the two-handed aim, "
        "as far as the stock is engaged: degrees, up, left and clockwise as you hold it (the off hand's "
        "yaw and roll mirrored). For a weapon that points off where it should when shouldered.";
    list.pushBackMultiple(
        header("Virtual Stock: This Weapon"),
        infoLine(weaponOffsetsStockReadout, 0),
        cycle("Two-Handed",
              weapons::editCvar(slot, Key::TwoHMode),
              {{0.f, "Allowed"}, {1.f, "Allowed, No Stock"}, {2.f, "Not Allowed"}, {3.f, "Sword"}})
            .help("Whether the other hand may hold this weapon; No Stock: never steadied at the shoulder (as on Two-Handed "
                  "and Hotspots)."),
        s("Stock Pitch (up)", Key::StockPitch, -30.f, 30.f, 0.5f, "%+.1f").extend(-180.f, 180.f).help(turnHelp),
        s("Stock Yaw (left)", Key::StockYaw, -30.f, 30.f, 0.5f, "%+.1f").extend(-180.f, 180.f).help(turnHelp),
        s("Stock Roll (right)", Key::StockRoll, -45.f, 45.f, 0.5f, "%+.1f").extend(-180.f, 180.f).help(turnHelp),
        header("Every Weapon"),
        cycle("2H Aiming", "vr_2h_mode", {{0.f, "Disabled"}, {1.f, "Basic"}, {2.f, "Virtual Stock"}})
            .help("Virtual Stock: a two-handed weapon whose holding hand comes near your shoulder aims from the shoulder "
                  "(as on Aiming)."),
        slider("Stock Factor", "vr_2h_virtual_stock_factor", 0.f, 1.f, 0.05f, "%.2f")
            .help("How much the shoulder counts in the aim against the hands (as on Aiming)."),
        toggle("Show Virtual Stock", "vr_show_virtual_stock").help("Marks the shoulders the stock is taken at."),
        toggle("Cup Grips Take the Stock", "vr_2h_cup_stock")
            .help("A Cup hotspot (a two-handed pistol grip, the Widowmaker's) aims from the shoulder too while the holding "
                  "hand is at it: its aim turned towards the line from your shoulder through your hands (Stock Factor of "
                  "the way). Off: a cup never aims from the shoulder. A Cup with Two-Handed Aim takes the stock as a grip."),
        open("Hotspots (the Shoulders)", pageIndex(pageHotspotSettings)));
    return list;
}

za::Vector<Item> pageWofsScreen()
{
    using weapons::Key;
    za::Vector<Item> list;
    const int        slot = weaponOffsetsBegin(list, WofsScreen);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return weaponOffsetsNoWeapon(list, slot);
    }
    const auto s = weaponOffsetsSlider;
    list.pushBackMultiple(
        header("Ammo Screen"),
        cycle("Style", weapons::editCvar(slot, Key::WpnTextStyle), {{0.f, "Regular"}, {1.f, "One-Use"}})
            .help("Regular: the CRT glass of the reloadable guns. One-Use: a gun that is never reloaded (an enemy's, "
                  "the flare gun, the chainsaw's fuel): amber digits between tick bars in a riveted metal bezel of "
                  "its own, red with a big X once spent (its own rows below)."),
        s("Screen X", Key::WpnTextX, -20.f, 20.f, 0.05f, "%.2f").extend(-100.f, 100.f),
        s("Screen Y", Key::WpnTextY, -20.f, 20.f, 0.05f, "%.2f").extend(-100.f, 100.f),
        s("Screen Z", Key::WpnTextZ, -20.f, 20.f, 0.05f, "%.2f").extend(-100.f, 100.f),
        s("Screen Pitch", Key::WpnTextPitch, -180.f, 180.f, 0.5f, "%.1f"),
        s("Screen Yaw", Key::WpnTextYaw, -180.f, 180.f, 0.5f, "%.1f"),
        s("Screen Roll", Key::WpnTextRoll, -180.f, 180.f, 0.5f, "%.1f"),
        s("Screen Scale", Key::WpnTextScale, 0.05f, 3.f, 0.05f, "%.2f").extend(0.01f, 10.f),
        s("Text Size", Key::WpnTextFont, 0.3f, 2.5f, 0.05f, "%.2fx")
            .extend(0.05f, 10.f)
            .help("The numbers' size on the screen, times the font's: the glass and its housing stay as they are. With "
                  "the CRT look, text larger than the glass is cut off at its edge."),
        s("Text Right", Key::WpnTextShiftX, -0.5f, 0.5f, 0.01f, "%.2f")
            .extend(-2.f, 2.f)
            .help("Moves the numbers right on the glass (left if negative), in shares of the glass's width: the glass "
                  "stays."),
        s("Text Up", Key::WpnTextShiftY, -0.5f, 0.5f, 0.01f, "%.2f")
            .extend(-2.f, 2.f)
            .help("Moves the numbers up on the glass (down if negative), in shares of the glass's height: the glass "
                  "stays."),
        cycle("Ammo Screen", weapons::editCvar(slot, Key::WpnTextMode), {{1.f, "Shown"}, {0.f, "Hidden"}})
            .help("Whether this weapon shows its ammunition screen (every weapon's: Screens, Weapon Ammo Screen)."));
    const char* bezelMoveHelp =
        "Moves the One-Use screen's metal bezel off its glass (right, up, out of the glass), in the "
        "screen's pixels: it grows with Screen Scale.";
    const char* bezelTurnHelp =
        "Turns the One-Use screen's metal bezel on its glass (degrees: about the glass's right, up "
        "and out), as to sit it on a sloped part of the gun.";
    list.pushBackMultiple(header("One-Use Screen"),
                          s("Full Count", Key::WpnTextFull, 0.f, 200.f, 1.f, "%.0f")
                              .extend(0.f, 1000.f)
                              .help("The rounds (or fuel) it holds full: the tick bars either side of the digits empty from it. 0, or "
                                    "less than it has: what it has."),
                          cycle("Counts", weapons::editCvar(slot, Key::WpnTextFuel), {{0.f, "Rounds"}, {1.f, "Fuel %"}})
                              .help("Rounds: the rounds left. Fuel %: the fuel left as a percentage of Full Count (the chainsaw, the "
                                    "drill, the flamethrowers)."),
                          s("Bezel X", Key::WpnBezelX, -10.f, 10.f, 0.1f, "%.1f").extend(-50.f, 50.f).help(bezelMoveHelp),
                          s("Bezel Y", Key::WpnBezelY, -10.f, 10.f, 0.1f, "%.1f").extend(-50.f, 50.f).help(bezelMoveHelp),
                          s("Bezel Z", Key::WpnBezelZ, -10.f, 10.f, 0.1f, "%.1f").extend(-50.f, 50.f).help(bezelMoveHelp),
                          s("Bezel Pitch", Key::WpnBezelPitch, -180.f, 180.f, 0.5f, "%.1f").help(bezelTurnHelp),
                          s("Bezel Yaw", Key::WpnBezelYaw, -180.f, 180.f, 0.5f, "%.1f").help(bezelTurnHelp),
                          s("Bezel Roll", Key::WpnBezelRoll, -180.f, 180.f, 0.5f, "%.1f").help(bezelTurnHelp),
                          s("Bezel Scale", Key::WpnBezelScale, 0.f, 3.f, 0.05f, "%.2f")
                              .extend(0.f, 10.f)
                              .help("The bezel's size, times the glass's (0: no bezel)."));
    return list;
}

za::Vector<Item> pageWofsHolstered()
{
    using weapons::Key;
    za::Vector<Item> list;
    const int        slot = weaponOffsetsBegin(list, WofsHolstered);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return weaponOffsetsNoWeapon(list, slot);
    }
    // The weapon in a holster (weapons::holsteredPose), per kind of holster: the page's weapon drawn in both holsters
    // of that kind while one of these is chosen (view: setupHolsters, menu::holsterPreview).
    const weapons::HolsterKind kind = editedHolster();
    weaponOffsetsHolster            = static_cast<int>(kind);
    const auto hs = [&](const char* label, int field, float min, float max, float step, const char* format)
    { return slider(label, weapons::editCvar(slot, weapons::holsteredKey(kind, field)), min, max, step, format); };
    const char* moveHelp =
        "Moves this weapon in the holster (units): X off your body (negative: into it), Y outwards, "
        "away from your middle, Z up. The left holster mirrors the right. Only how it is drawn: "
        "where you reach for the holster doesn't change.";
    const char* turnHelp =
        "Turns this weapon in the holster about its grip, on top of the holster's own turn (Hotspots): "
        "Pitch tips its top off your body, Yaw turns it outwards, Roll tips its top outwards (a "
        "hanging gun's muzzle goes the other way). The left holster mirrors the right.";
    list.pushBackMultiple(header("Holstered"),
                          cycle("Holster", vr_weapon_holster, {{1.f, "Hip"}, {2.f, "Upper (Chest)"}, {3.f, "Shoulder (Back)"}})
                              .help("The holsters whose pose of this weapon the sliders below edit: a weapon lies differently on the hips, "
                                    "the chest and the back, so each has its own."),
                          action("Pose in This Holster", weaponOffsetsPoseHolster)
                              .help("Posing mode in these holsters: the right one floats in front of you, this weapon in it as the "
                                    "sliders below put it. Take the weapon with either grip, carry it, let go where it should sit (it "
                                    "stays there); A/X sets it (B/Y undoes), the menu button sets it and comes back here. The trigger "
                                    "goes on to the next kind of holster, the stick turns it all."),
                          toggle("Preview in Holster", vr_weapon_holster_preview)
                              .help("While a setting of this section is chosen, this weapon is drawn in both holsters of that kind (in place "
                                    "of what they hold): look down at them, or at the body preview, as you tune it."),
                          hs("Holstered X (off body)", 0, -10.f, 10.f, 0.1f, "%+.1f").extend().help(moveHelp),
                          hs("Holstered Y (outwards)", 1, -10.f, 10.f, 0.1f, "%+.1f").extend().help(moveHelp),
                          hs("Holstered Z (up)", 2, -10.f, 10.f, 0.1f, "%+.1f").extend().help(moveHelp),
                          hs("Holstered Pitch", 3, -90.f, 90.f, 1.f, "%+.0f deg").extend(-180.f, 180.f).help(turnHelp),
                          hs("Holstered Yaw", 4, -90.f, 90.f, 1.f, "%+.0f deg").extend(-180.f, 180.f).help(turnHelp),
                          hs("Holstered Roll", 5, -90.f, 90.f, 1.f, "%+.0f deg").extend(-180.f, 180.f).help(turnHelp),
                          action("Holstered Back to 0", weaponOffsetsHolsteredReset)
                              .help("This weapon's pose in these holsters back to 0: as the holster alone places it."));
    return list;
}

za::Vector<Item> pageWofsEffects()
{
    using weapons::Key;
    za::Vector<Item> list;
    const int        slot = weaponOffsetsBegin(list, WofsEffects);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return weaponOffsetsNoWeapon(list, slot);
    }
    const auto s = weaponOffsetsSlider;
    list.pushBackMultiple(
        // The programmatic weapon effects (vr_weaponfx.cpp; their global settings: Weapon Effects).
        header("Effects"),
        s("Recoil Kick Back", Key::RecoilKick, 0.f, 10.f, 0.05f, "%.2f cm")
            .extend(0.f, 40.f)
            .help("How far each shot kicks the drawn weapon back (Quake's guns' own kick in their models is taken out: "
                  "this is theirs now), times Weapon Effects' Recoil Amount. Looks only: the aim and the shots don't move. "
                  "0 and Muzzle Rise 0: no recoil."),
        s("Recoil Muzzle Rise", Key::RecoilRise, 0.f, 15.f, 0.05f, "%.2f deg")
            .extend(0.f, 45.f)
            .help("How far each shot tips the muzzle up (and a quarter of that sideways, at random), times Weapon Effects' "
                  "Recoil Amount. Looks only. 0: the muzzle doesn't tip up, only the kick back."),
        s("Recoil Return Time", Key::RecoilReturn, 0.02f, 0.6f, 0.005f, "%.3f s")
            .extend(0.014f, 3.f)
            .help("How long the weapon takes from the kick's peak back to rest (the quick kick up before it takes 35 ms, "
                  "less for a very short Return Time). Longer: a weightier gun; shorter: a lighter one."),
        s("Two-Handed Kick Back", Key::Recoil2hKick, 0.f, 2.f, 0.05f, "%.2fx")
            .extend(0.f, 5.f)
            .help("This weapon held in both hands: its kick back times Weapon Effects' Two-Handed Kick Back times this. "
                  "1: as Weapon Effects' says; 0: none held so; above 1: less steadied by the second hand."),
        s("Two-Handed Muzzle Rise", Key::Recoil2hRise, 0.f, 2.f, 0.05f, "%.2fx")
            .extend(0.f, 5.f)
            .help("This weapon held in both hands: its muzzle rise times Weapon Effects' Two-Handed Muzzle Rise times "
                  "this. 1: as Weapon Effects' says; 0: none held so."),
        s("Two-Handed Return Time", Key::Recoil2hTime, 0.f, 2.f, 0.05f, "%.2fx")
            .extend(0.f, 5.f)
            .help("This weapon held in both hands: its time back to rest times Weapon Effects' Two-Handed Return Time "
                  "times this. 1: as Weapon Effects' says."),
        s("Two-Handed Haptics", Key::Recoil2hHaptic, 0.f, 2.f, 0.05f, "%.2fx")
            .extend(0.f, 5.f)
            .help("This weapon held in both hands: its haptic punch times Weapon Effects' Two-Handed Haptics times this. "
                  "1: as Weapon Effects' says; 0: none held so."),
        s("Haptic Punch", Key::HapticPunch, 0.f, 2.f, 0.05f, "%.2fx")
            .extend(0.f, 5.f)
            .help("How hard this weapon's shot punches the controller: a sharp spike as hard as its recoil, then a short "
                  "rumble as long as its kick (to the end of its Return Time). Times Sound: Gunfire's Haptic Punch. 0: none."),
        s("Stream Shake", Key::StreamShake, 0.f, 3.f, 0.05f, "%.2fx")
            .extend(0.f, 10.f)
            .help("A stream weapon (the flamethrower, the poison sprayer): how much the drawn weapon trembles while it "
                  "fires, a share of its Recoil Kick Back and Muzzle Rise; it settles over a kick's time as you let go. "
                  "Looks only. 0: none."),
        s("Stream Rumble", Key::StreamHaptic, 0.f, 2.f, 0.05f, "%.2fx")
            .extend(0.f, 5.f)
            .help("A stream weapon: how hard the controller rumbles while it fires (1: the light buzz it always had). 0: "
                  "none."),
        s("Gunfire Spark Amount", Key::GunfxSparks, 0.f, 3.f, 0.05f, "%.2fx")
            .extend(0.f, 10.f)
            .help("How many sparks (an energy gun's arcs) this weapon's shots throw out of the muzzle: times Weapon Effects "
                  "> Gunfire Particles' Spark Amount. 0: none."),
        s("Gunfire Spark Size", Key::GunfxSparkSize, 0.25f, 3.f, 0.05f, "%.2fx")
            .extend(0.1f, 10.f)
            .help("How big this weapon's muzzle sparks (an energy gun's arcs) are: times Gunfire Particles' Spark Size."),
        s("Gunfire Smoke Amount", Key::GunfxSmoke, 0.f, 3.f, 0.05f, "%.2fx")
            .extend(0.f, 10.f)
            .help("How many puffs of smoke this weapon's shots billow out of the muzzle (the thunderbolt's: its ozone haze "
                  "where the beam plays): times Gunfire Particles' Smoke Amount. 0: none."),
        s("Gunfire Smoke Size", Key::GunfxSmokeSize, 0.25f, 3.f, 0.05f, "%.2fx")
            .extend(0.1f, 10.f)
            .help("How big this weapon's muzzle smoke (the thunderbolt's ozone haze) is: times Gunfire Particles' Smoke "
                  "Size."),
        s("Muzzle Wisp Opacity", Key::GunfxWisps, 0.f, 3.f, 0.05f, "%.2fx")
            .extend(0.f, 10.f)
            .help("How dense the thin smoke wisps off this weapon's barrels are after it stops firing: times Gunfire "
                  "Particles' Wisp Amount (Wisp Max Opacity still caps it). 0: none."),
        s("Barrel Heat", Key::GunfxHeat, 0.f, 3.f, 0.05f, "%.2fx")
            .extend(0.f, 10.f)
            .help("How fast this weapon's barrel heats as it fires (glowing red-hot, smoking): Weapon Effects' "
                  "Heat-Up Time divided by it (2: it heats in half the time). 0: it never heats."),
        s("Barrel Cool-Down", Key::GunfxCool, 0.f, 3.f, 0.05f, "%.2fx")
            .extend(0.f, 10.f)
            .help("How long this weapon's hot barrel takes to cool: times Weapon Effects' Cool-Down Time (2: twice as "
                  "long). 0: it cools at once."),
        s("Barrel Glow Length", Key::GunfxBarrel, 0.f, 1.f, 0.05f, "%.2f")
            .extend(0.f, 1.f)
            .help("How much of this weapon glows when its barrel is hot: a share of the gun's length from the muzzle "
                  "back towards your hand (0.5: its front half, brightest at the muzzle and fading back), only on its "
                  "barrel (Paint Barrel Mask). 0: none."),
        action("Paint Barrel Mask", weaponOffsetsPaintBarrel)
            .help("Marks which parts of this gun are its barrel (the parts that glow when hot), pre-marked for every "
                  "gun. In VR, point with the other hand. Trigger paints, grip erases and stick sizes the brush. "
                  "On desktop, left paints, right erases, middle rotates and wheel zooms. Cyan shows marked triangles."),
        cycle("Muzzle Flash", weapons::editCvar(slot, Key::Flash), {{0.f, "Off"}, {1.f, "On"}})
            .help("The shotgun's flash at this weapon's muzzle (its Muzzle settings) for a moment at each shot, following "
                  "the gun; gone when it leaves your hand."),
        s("Flash Size", Key::FlashSize, 0.2f, 3.f, 0.05f, "%.2fx").extend(0.f, 10.f).help("Times the shotgun's flash."),
        s("Flash Time", Key::FlashTime, 0.02f, 0.2f, 0.01f, "%.2f s").extend(0.01f, 1.f).help("How long it shows."),
        cycle("Tracers", weapons::editCvar(slot, Key::Tracers), {{0.f, "As Weapon Effects"}, {1.f, "Never"}, {2.f, "Always"}})
            .help("Bullet tracers of this weapon's hitscan shots (the shotguns, the burst rifle): as Weapon Effects' "
                  "Bullet Tracers, never, or always."),
        s("Tracer Speed", Key::TracerSpeed, 0.1f, 5.f, 0.05f, "%.2fx").extend(0.01f, 20.f).help("Times Weapon Effects'."),
        s("Tracer Length", Key::TracerLength, 0.1f, 5.f, 0.05f, "%.2fx").extend(0.01f, 20.f).help("Times Weapon Effects'."),
        s("Tracer Thickness", Key::TracerWidth, 0.1f, 5.f, 0.05f, "%.2fx").extend(0.01f, 20.f).help("Times Weapon Effects'."),
        s("Tracer Chance", Key::TracerChance, 0.f, 4.f, 0.05f, "%.2fx")
            .extend(0.f, 20.f)
            .help("Times Weapon Effects' Chance a Pellet (at most every pellet)."),
        cycle("Tracer Colour", weapons::editCvar(slot, Key::TracerOwnColour), {{0.f, "Weapon Effects'"}, {1.f, "Its Own"}})
            .help("Its Own: the Red, Green and Blue below."),
        s("Tracer Red", Key::TracerRed, 0.f, 1.f, 0.05f, "%.2f"),
        s("Tracer Green", Key::TracerGreen, 0.f, 1.f, 0.05f, "%.2f"),
        s("Tracer Blue", Key::TracerBlue, 0.f, 1.f, 0.05f, "%.2f"),
        action("Test the Effects", weaponOffsetsTestEffects)
            .help("This weapon kicks and flashes as if it fired, with 3 tracers (no shot: vr_weaponfx_test)."),
        open("Weapon Effects (All Weapons)", pageIndex(pageWeaponEffects)));
    return list;
}

za::Vector<Item> pageWofsFlashlight()
{
    using weapons::Key;
    za::Vector<Item> list;
    const int        slot = weaponOffsetsBegin(list, WofsFlashlight);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return weaponOffsetsNoWeapon(list, slot);
    }
    const auto  s = weaponOffsetsSlider;
    const char* moveHelp =
        "Moves the flashlight clipped on this weapon (metres): forward along the barrel, up, and out away "
        "from your body; on top of every weapon's On Gun Forward, Up and Out and the place fitted to the "
        "model. The zone that clips it on (B or Y, or letting go by the gun) moves with it.";
    const char* turnHelp =
        "Turns the flashlight clipped on this weapon about its middle (degrees): Pitch tips the beam up, Yaw "
        "turns it out away from your body, Roll tips its top out (the off hand's mirrored).";
    list.pushBackMultiple(
        header("Flashlight on This Weapon"),
        cycle("Flashlight Can Clip On", weapons::editCvar(slot, Key::TorchClip), {{0.f, "No"}, {1.f, "Yes"}})
            .help("Whether the flashlight clips on this weapon at all: its zone, B or Y by it, and letting go by it (Clip on Gun "
                  "When Let Go). Off by default for the melee weapons (the axe, Mjolnir, the swords, the chainsaw, the crowbar)."),
        action("Clip the Flashlight on It", weaponOffsetsClipTorch)
            .help("Puts the flashlight (switched on) on this weapon now, to tune it in place (vr_flashlight_clip_gun)."),
        s("Flashlight Forward", Key::TorchForward, -0.2f, 0.2f, 0.005f, "%+.3f m").extend(-1.f, 1.f).help(moveHelp),
        s("Flashlight Up", Key::TorchUp, -0.2f, 0.2f, 0.005f, "%+.3f m").extend(-1.f, 1.f).help(moveHelp),
        s("Flashlight Out", Key::TorchOut, -0.2f, 0.2f, 0.005f, "%+.3f m").extend(-1.f, 1.f).help(moveHelp),
        s("Flashlight Pitch (up)", Key::TorchPitch, -45.f, 45.f, 0.5f, "%+.1f deg").extend(-180.f, 180.f).help(turnHelp),
        s("Flashlight Yaw (out)", Key::TorchYaw, -45.f, 45.f, 0.5f, "%+.1f deg").extend(-180.f, 180.f).help(turnHelp),
        s("Flashlight Roll (out)", Key::TorchRoll, -90.f, 90.f, 0.5f, "%+.1f deg").extend(-180.f, 180.f).help(turnHelp),
        action("Flashlight Back to 0", weaponOffsetsTorchReset)
            .help("This weapon's own flashlight place back to 0: as every "
                  "weapon's."),
        open("On a Gun or Head (Every Weapon)", pageIndex(pageFlashlightMounts))
            .help("Every weapon's place for the flashlight and the zone that clips it on, its size (Flashlight)."));
    return list;
}

// Weapon attachments (vr_attach.hpp; docs/vr-port/ATTACHMENTS.md): whether each kind fits this weapon and its mount in the
// weapon model's own space, the attachment drawn on the weapon in your hand while this page is open (menu::attachPreview).
za::Vector<Item> pageWofsAttachments()
{
    using weapons::Key;
    za::Vector<Item> list;
    const int        slot = weaponOffsetsBegin(list, WofsAttachments);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return weaponOffsetsNoWeapon(list, slot);
    }
    const auto s = weaponOffsetsSlider;
    // mountoffs (his 2026-11-28): every attachment hangs from the weapon's mount: the mount on the weapon, then every
    // weapon's offset of the kind (vr_attach_<kind>_*), then this weapon's own (attach::mountValues).
    const char* mntMoveHelp =
        "Moves the bayonet's mount on this weapon (the small lug and ring drawn where the bayonet goes; the "
        "weapon model's own units, as its vertices are drawn): forward along the barrel, left, up. The "
        "bayonet and the dagger go with it.";
    const char* mntTurnHelp =
        "Turns the bayonet's mount about its place (degrees): Pitch up, Yaw left, Roll about the barrel. "
        "The bayonet and the dagger turn with it.";
    list.pushBackMultiple(
        header("Bayonet Mount"),
        cycle("Remove Blade", vr_attach_pull_button, {{0.f, "Grip"}, {1.f, "Grip + B/Y"}})
            .help("Hold the gun and put your empty hand on the blade or its mount. On that hand, press Grip and "
                  "Y (left) or B (right) in either order. Grip alone steadies the gun. Choose Grip to remove the "
                  "blade with grip alone instead. This applies to every weapon."),
        cycle("Bayonet Fits", weapons::editCvar(slot, Key::Att1Ok), {{0.f, "No"}, {1.f, "Yes"}})
            .help("Whether a bayonet can be attached to this weapon (brought to its mount in VR, the Attach key in flat "
                  "play), and its mount drawn. By default the shotguns, the nailgun, the grenade, rocket and proximity "
                  "launchers, the lightning gun, the Plasma Gun, the burst rifle, the laser rifle and the heavy revolver."),
        cycle("Show Bayonet Mounts", vr_attach_mount_show, {{0.f, "Never"}, {1.f, "Always"}, {2.f, "Without an Attachment"}})
            .help("The small lug and ring drawn under every weapon a bayonet fits, in your hands, holstered, lying, carried by "
                  "monsters and as map pickups, so that you can see where a bayonet goes. Without an Attachment: hidden "
                  "while a bayonet or a dagger is on it."),
        s("Mount Forward", Key::MntX, -10.f, 60.f, 0.1f, "%+.1f").extend(-200.f, 200.f).help(mntMoveHelp),
        s("Mount Left", Key::MntY, -10.f, 10.f, 0.05f, "%+.2f").extend(-200.f, 200.f).help(mntMoveHelp),
        s("Mount Up", Key::MntZ, -10.f, 20.f, 0.05f, "%+.2f").extend(-200.f, 200.f).help(mntMoveHelp),
        s("Mount Pitch (up)", Key::MntPitch, -45.f, 45.f, 0.5f, "%+.1f deg").extend(-180.f, 180.f).help(mntTurnHelp),
        s("Mount Yaw (left)", Key::MntYaw, -45.f, 45.f, 0.5f, "%+.1f deg").extend(-180.f, 180.f).help(mntTurnHelp),
        s("Mount Roll", Key::MntRoll, -180.f, 180.f, 0.5f, "%+.1f deg").help(mntTurnHelp),
        s("Mount Size", Key::MntSize, 0.5f, 4.f, 0.01f, "%.3f")
            .extend(0.05f, 20.f)
            .help("How big the mount, and the bayonet and the dagger on it, are drawn, times the weapon's own size: 1 / the "
                  "weapon's Scale draws them at their real size (the shotgun's 2.27, the super shotgun's 2.08)."));
    const char* moveHelp =
        "Moves the bayonet from this weapon's mount (and every weapon's bayonet offset below), in the "
        "mount's units: forward along its blade, left, up. 0: on the mount. It is drawn on the weapon in "
        "your hand while this page is open.";
    const char* turnHelp =
        "Turns the bayonet on its mount (degrees): Pitch tips its point up, Yaw turns it left, Roll about "
        "its blade.";
    list.pushBackMultiple(
        header("Bayonet"),
        s("Bayonet Forward", Key::Att1X, -5.f, 5.f, 0.05f, "%+.2f").extend(-50.f, 50.f).help(moveHelp),
        s("Bayonet Left", Key::Att1Y, -2.f, 2.f, 0.02f, "%+.2f").extend(-50.f, 50.f).help(moveHelp),
        s("Bayonet Up", Key::Att1Z, -2.f, 2.f, 0.02f, "%+.2f").extend(-50.f, 50.f).help(moveHelp),
        s("Bayonet Pitch (up)", Key::Att1Pitch, -45.f, 45.f, 0.5f, "%+.1f deg").extend(-180.f, 180.f).help(turnHelp),
        s("Bayonet Yaw (left)", Key::Att1Yaw, -45.f, 45.f, 0.5f, "%+.1f deg").extend(-180.f, 180.f).help(turnHelp),
        s("Bayonet Roll", Key::Att1Roll, -180.f, 180.f, 0.5f, "%+.1f deg").help(turnHelp),
        s("Bayonet Scale", Key::Att1Scale, 0.25f, 3.f, 0.01f, "%.2f")
            .extend(0.05f, 10.f)
            .help("How big the bayonet is drawn on this weapon, times its mount's size (1: as made for it)."),
        header("Every Weapon's Bayonet"),
        slider("Every Bayonet Forward", vr_attach_bayonet_x, -5.f, 5.f, 0.05f, "%+.2f")
            .extend(-50.f, 50.f)
            .help("Moves the bayonet on every weapon from its mount (the mount's units: forward along the blade, left, up), "
                  "under each weapon's own offset above."),
        slider("Every Bayonet Left", vr_attach_bayonet_y, -2.f, 2.f, 0.02f, "%+.2f")
            .extend(-50.f, 50.f)
            .help("Moves the bayonet on every weapon from its mount: left."),
        slider("Every Bayonet Up", vr_attach_bayonet_z, -2.f, 2.f, 0.02f, "%+.2f")
            .extend(-50.f, 50.f)
            .help("Moves the bayonet on every weapon from its mount: up."),
        slider("Every Bayonet Pitch (up)", vr_attach_bayonet_pitch, -45.f, 45.f, 0.5f, "%+.1f deg")
            .extend(-180.f, 180.f)
            .help("Turns the bayonet on every weapon's mount (degrees): its point up."),
        slider("Every Bayonet Yaw (left)", vr_attach_bayonet_yaw, -45.f, 45.f, 0.5f, "%+.1f deg")
            .extend(-180.f, 180.f)
            .help("Turns the bayonet on every weapon's mount (degrees): left."),
        slider("Every Bayonet Roll", vr_attach_bayonet_roll, -180.f, 180.f, 0.5f, "%+.1f deg")
            .help("Turns the bayonet on every weapon's mount (degrees): about its blade."),
        slider("Every Bayonet Scale", vr_attach_bayonet_scale, 0.25f, 3.f, 0.01f, "%.2f")
            .extend(0.05f, 10.f)
            .help("How big the bayonet is drawn on every weapon, times its mount's size (1: as made for it)."));
    // daggerattach (his 2026-11-27): the dagger put on as a bayonet, the same way; its own mount (kind 2: att2_*).
    const char* dgMoveHelp =
        "Moves the dagger on this weapon from the weapon's mount past every weapon's dagger offset below "
        "(the mount's units): forward along the barrel, left, up. The dagger's origin is by its grip; its "
        "blade lies along under the barrel. Drawn on the weapon in your hand while this page is open with "
        "Preview on the dagger.";
    const char* dgTurnHelp =
        "Turns the dagger on its mount (degrees, as the bayonet's): all zero lays its blade along the "
        "barrel with its guard level; Pitch about the guard, Yaw about up, Roll about the blade.";
    list.pushBackMultiple(
        header("Dagger"),
        toggle("Daggers as Bayonets", vr_attach_daggers)
            .help("Whether the dagger goes on a gun as its bayonet (every weapon that fits it: Dagger Fits below): the dagger "
                  "in one hand brought along under the gun in the other, its tip to where the drawn one's would be (flat "
                  "play: the Attach key). On, it is the gun's: it stabs, sticks by its point and fires stuck as the bayonet "
                  "does; pulled off (or the Attach key with that hand empty) it is your dagger again. Off: none goes on (one "
                  "already on still comes off). On by default for testing."),
        action("Preview: Bayonet or Dagger",
               []
    {
        wofsAttachKind = wofsAttachKind == attach::Dagger ? attach::Bayonet : attach::Dagger;
    }).help("Which attachment is drawn on the weapon in your hand while this page is open: the bayonet or the dagger."),
        info([]() -> const char*
    { return wofsAttachKind == attach::Dagger ? "Previewing: the dagger" : "Previewing: the bayonet"; }),
        cycle("Dagger Fits", weapons::editCvar(slot, Key::Att2Ok), {{0.f, "No"}, {1.f, "Yes"}})
            .help("Whether a dagger can be put on this weapon as its bayonet (Daggers as Bayonets). The shotgun and the "
                  "super shotgun by default."),
        s("Dagger Forward", Key::Att2X, -5.f, 5.f, 0.05f, "%+.2f").extend(-50.f, 50.f).help(dgMoveHelp),
        s("Dagger Left", Key::Att2Y, -2.f, 2.f, 0.02f, "%+.2f").extend(-50.f, 50.f).help(dgMoveHelp),
        s("Dagger Up", Key::Att2Z, -2.f, 2.f, 0.02f, "%+.2f").extend(-50.f, 50.f).help(dgMoveHelp),
        s("Dagger Pitch", Key::Att2Pitch, -180.f, 180.f, 0.5f, "%+.1f deg").help(dgTurnHelp),
        s("Dagger Yaw", Key::Att2Yaw, -180.f, 180.f, 0.5f, "%+.1f deg").help(dgTurnHelp),
        s("Dagger Roll", Key::Att2Roll, -180.f, 180.f, 0.5f, "%+.1f deg").help(dgTurnHelp),
        s("Dagger Scale", Key::Att2Scale, 0.25f, 3.f, 0.01f, "%.2f")
            .extend(0.05f, 10.f)
            .help("How big the dagger is drawn on this weapon, times its mount's size (its own Scale on top; 1: the size "
                  "it has in your hand)."),
        header("Every Weapon's Dagger"),
        slider("Every Dagger Forward", vr_attach_dagger_x, -5.f, 5.f, 0.05f, "%+.2f")
            .extend(-50.f, 50.f)
            .help("Moves the dagger on every weapon from its mount (the mount's units: forward along the barrel, left, up), "
                  "under each weapon's own offset above. -2.79: its grip behind the bayonet's socket."),
        slider("Every Dagger Left", vr_attach_dagger_y, -2.f, 2.f, 0.02f, "%+.2f")
            .extend(-50.f, 50.f)
            .help("Moves the dagger on every weapon from its mount: left."),
        slider("Every Dagger Up", vr_attach_dagger_z, -4.f, 2.f, 0.02f, "%+.2f")
            .extend(-50.f, 50.f)
            .help("Moves the dagger on every weapon from its mount: up."),
        slider("Every Dagger Pitch", vr_attach_dagger_pitch, -45.f, 45.f, 0.5f, "%+.1f deg")
            .extend(-180.f, 180.f)
            .help("Turns the dagger on every weapon's mount (degrees): about its guard."),
        slider("Every Dagger Yaw", vr_attach_dagger_yaw, -45.f, 45.f, 0.5f, "%+.1f deg")
            .extend(-180.f, 180.f)
            .help("Turns the dagger on every weapon's mount (degrees): about up."),
        slider("Every Dagger Roll", vr_attach_dagger_roll, -180.f, 180.f, 0.5f, "%+.1f deg")
            .help("Turns the dagger on every weapon's mount (degrees): about its blade."),
        slider("Every Dagger Scale", vr_attach_dagger_scale, 0.25f, 3.f, 0.01f, "%.2f")
            .extend(0.05f, 10.f)
            .help("How big the dagger is drawn on every weapon, times its mount's size (1: the size it has in your hand)."));
    return list;
}

// ---------------------------------------------------------------------------------------------------------------------
// Reset This Page and Changed Settings on the weapon and prop pages (archive/ROUND25.md, "Reset This Page and changes
// on the weapon and prop pages").

bool slotValue(const cvar_t& var)
{
    return !q_strncasecmp(var.name, "vr_wofs_", 8) || !q_strncasecmp(var.name, "vr_prop_", 8);
}

void slotPageReset(PageRef build)
{
    weaponOffsetsStale = true; // (a hotspot's type, the Fingers choices: the rows shown)
    if (build == pageWeaponWeights)
    {
        weaponWeightsStale = true;
    }
    if (build == pageHeldObjectOffsets || build == pageHeldObjectWeights)
    {
        heldObjectStale = true;
    }
}

namespace
{

// A row of listSlotChanges' about to be listed: its label is texts[text] (set once every text is made: the vector grows).
struct SlotRow
{
    Item item;
    int  text;
};

// `page` built (slotListing set) and its rows of a changed value of the slot not listed yet taken, labelled "<part>:
// <label>" ("Muzzle and Sights: Muzzle X"), or for the hotspot or holster built for (`sub`: its own values, `own`,
// `ownCount` of them) "<sub>: <label>" ("Hotspot 2: Hotspot X", "Hip: Holstered X (off body)").
void takeSlotRows(za::Vector<SlotRow>&       rows,
                  za::Vector<za::String>&    texts,
                  za::Vector<const cvar_t*>& seen,
                  PageRef                    page,
                  const char*                part,
                  const char*                sub,
                  cvar_t* const*             own,
                  int                        ownCount,
                  const cvar_t*              skip)
{
    for (Item& item : pages[pageIndex(page)].build())
    {
        if (!item.cvar || item.kind == Item::Action || item.kind == Item::Header || !slotValue(*item.cvar) ||
            item.cvar == skip || !changedSetting(*item.cvar) ||
            za::anyOf(seen.begin(), seen.end(), [&](const cvar_t* v) { return v == item.cvar; }))
        {
            continue;
        }
        const bool mine = sub && za::anyOf(own, own + ownCount, [&](const cvar_t* v) { return v == item.cvar; });
        texts.pushBack(za::String(mine ? sub : part) + ": " + item.label);
        seen.pushBack(item.cvar);
        Item copy  = ZA_MOVE(item);
        copy.level = LevelStandard;
        rows.pushBack({ZA_MOVE(copy), static_cast<int>(texts.size()) - 1});
    }
}

[[nodiscard]] bool slotChanged(cvar_t* (*at)(int, int), int slot, int keys)
{
    for (int k = 0; k < keys; k++)
    {
        if (const cvar_t* var = at(slot, k); var && changedSetting(*var))
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] cvar_t* weaponKey(int slot, int key)
{
    return weapons::cvar(slot, static_cast<weapons::Key>(key));
}

[[nodiscard]] cvar_t* propKey(int slot, int key)
{
    return props::cvar(slot, static_cast<props::Key>(key));
}

[[nodiscard]] za::String slotHeader(const char* what, const char* id, int slot)
{
    return za::String(what) + ": " + id + " (_" + (slot + 1 < 10 ? "0" : "") + za::toString(slot + 1) + ")";
}

// The weapon and prop pages' state as they were built for the hands, put back when a walk over the slots' pages
// (slotListing: listSlotChanges, wofsRowCvars) ends; their texts are rebuilt with them (pageChanged).
struct KeptSlotPages
{
    int wSlot = weaponOffsetsSlot, wHeld = weaponOffsetsHeldSlot, wInherit = weaponOffsetsInherit;
    int wHotspot = weaponOffsetsHotspot, wHotspotType = weaponOffsetsHotspotType, wManual = weaponOffsetsManual;
    int wPreview = weaponOffsetsPreviewOwn, wHotspotManual = weaponOffsetsHotspotManual;
    int wHolster = weaponOffsetsHolster, wSight = weaponOffsetsSightVersion, wSightRow = weaponOffsetsSightFocusRow;
    int wwSlot = weaponWeightsSlot, wwHand = weaponWeightsHand, hoHand = heldObjectHand, hoSlot = heldObjectSlot;
    unsigned    wOwnership = weaponOffsetsOwnership;
    bool        wwKeep = weaponWeightsKeepHand, hoKeep = heldObjectKeepHand, hoWeapon = heldObjectWeapon;
    za::String  hoModel = heldObjectModel;
    SlotListing pinned  = slotListing;

    KeptSlotPages()                                = default;
    KeptSlotPages(const KeptSlotPages&)            = delete;
    KeptSlotPages& operator=(const KeptSlotPages&) = delete;

    // The listing the pages had (a pinned slot's, or none) back: the walk's own is done.
    void pin() const
    {
        slotListing = pinned;
    }

    ~KeptSlotPages()
    {
        pin();
        weaponOffsetsSlot = wSlot, weaponOffsetsHeldSlot = wHeld, weaponOffsetsInherit = wInherit;
        weaponOffsetsHotspot = wHotspot, weaponOffsetsHotspotType = wHotspotType, weaponOffsetsManual = wManual;
        weaponOffsetsPreviewOwn = wPreview, weaponOffsetsHotspotManual = wHotspotManual;
        weaponOffsetsHolster = wHolster, weaponOffsetsSightVersion = wSight, weaponOffsetsSightFocusRow = wSightRow;
        weaponWeightsSlot = wwSlot, weaponWeightsHand = wwHand, heldObjectHand = hoHand, heldObjectSlot = hoSlot;
        weaponWeightsKeepHand = wwKeep, heldObjectKeepHand = hoKeep, heldObjectWeapon = hoWeapon;
        weaponOffsetsOwnership = wOwnership;
        heldObjectModel        = hoModel;
        weaponOffsetsStale = weaponWeightsStale = heldObjectStale = true; // (built for the hands again)
    }
};

// Every page of weapon `slot`'s settings in turn, built for it (slotListing; a KeptSlotPages in the caller's scope):
// Weapon Offsets, its parts (Two-Handed once a hotspot, Holstered once a kind of holster) and Weapon Weights.
// `take(page, part, sub, own, ownCount)`: the page to build, its part's name, and for a hotspot's or a holster kind's
// page its name and the stand-ins the slot reads its values from (weapons::editCvar).
template <typename Take>
void eachWeaponSlotPage(int slot, Take&& take)
{
    slotListing         = {};
    slotListing.weapon  = slot;
    slotListing.listing = true;
    take(pageWeaponOffsets, "Weapon Offsets", nullptr, nullptr, 0);
    for (const WeaponOffsetsPartPage& part : weaponOffsetsPartPages)
    {
        if (part.build == pageWofsTwoHanded)
        {
            for (int h = 0; h < weapons::maxHotspots; h++)
            {
                cvar_t* own[26];
                for (int f = 0; f < 26; f++)
                {
                    own[f] = weapons::editCvar(slot, weapons::hotspotKey(h, f));
                }
                slotListing.hotspot   = h;
                const za::String name = za::String("Hotspot ") + za::toString(h + 1); // (not va's: the pages use it)
                take(part.build, part.link, name.cStr(), own, 26);
            }
            slotListing.hotspot = -1;
        }
        else if (part.build == pageWofsHolstered)
        {
            constexpr const char* kinds[weapons::holsterKinds] = {"Hip", "Upper (Chest)", "Shoulder (Back)"};
            for (int k = 0; k < weapons::holsterKinds; k++)
            {
                cvar_t* own[weapons::holsteredFields];
                for (int f = 0; f < weapons::holsteredFields; f++)
                {
                    own[f] = weapons::editCvar(slot, weapons::holsteredKey(static_cast<weapons::HolsterKind>(k), f));
                }
                slotListing.holster = k;
                take(part.build, part.link, kinds[k], own, weapons::holsteredFields);
            }
            slotListing.holster = -1;
        }
        else
        {
            take(part.build, part.link, nullptr, nullptr, 0);
        }
    }
    take(pageWeaponWeights, "Weight", nullptr, nullptr, 0);
}

} // namespace

// vr_wofs_test (vr_weapons_test.cpp): every stand-in a row of weapon `slot`'s pages edits (Weapon Offsets, its parts
// for each hotspot and kind of holster, Weapon Weights), once each.
void wofsRowCvars(int slot, za::Vector<cvar_t*>& out)
{
    const KeptSlotPages kept;
    eachWeaponSlotPage(slot,
                       [&](PageRef page, const char*, const char*, cvar_t* const*, int)
    {
        for (const Item& item : pages[pageIndex(page)].build())
        {
            if (item.cvar && item.kind != Item::Action && item.kind != Item::Header && slotValue(*item.cvar) &&
                !za::anyOf(out.begin(), out.end(), [&](const cvar_t* v) { return v == item.cvar; }))
            {
                out.pushBack(item.cvar);
            }
        }
    });
}

void listSlotChanges(za::Vector<Item>& list, za::Vector<const cvar_t*>& seen)
{
    const KeptSlotPages kept; // (the pages' state as built for the hands: put back when this ends)

    za::Vector<za::String>& texts = pageTexts.changedSlotTexts;
    texts.clear();
    za::Vector<SlotRow> rows;
    za::Vector<int>     headers; // rows' index where a weapon's or prop's header goes, its text's index after
    const auto          headed = [&](za::String text, za::SizeT before)
    {
        if (rows.size() > before)
        {
            texts.pushBack(ZA_MOVE(text));
            headers.pushBack(static_cast<int>(before));
            headers.pushBack(static_cast<int>(texts.size()) - 1);
        }
    };
    for (int slot = 0; slot < weapons::numSlots; slot++)
    {
        // (An inheriting weapon's rows of a value it shares are the other's, listed under it (`seen`: its slot comes
        // first); a changed value of its own is listed here.)
        if (!slotChanged(weaponKey, slot, static_cast<int>(weapons::Key::Count)))
        {
            continue;
        }
        const za::SizeT before  = rows.size();
        const cvar_t*   inherit = weapons::cvar(slot, weapons::Key::InheritFrom); // (its choices: the page's own texts)
        eachWeaponSlotPage(slot, [&](PageRef page, const char* part, const char* sub, cvar_t* const* own, int ownCount) {
            takeSlotRows(rows, texts, seen, page, part, sub, own, ownCount, inherit);
        });
        headed(slotHeader("Weapon", weapons::cvar(slot, weapons::Key::ID)->string, slot), before);
    }
    for (int slot = 0; slot < props::numSlots; slot++)
    {
        if (!slotChanged(propKey, slot, static_cast<int>(props::Key::Count)))
        {
            continue;
        }
        slotListing            = {};
        slotListing.prop       = slot;
        slotListing.listing    = true;
        const za::SizeT before = rows.size();
        takeSlotRows(rows, texts, seen, pageHeldObjectOffsets, "Offsets", nullptr, nullptr, 0, nullptr);
        takeSlotRows(rows, texts, seen, pageHeldObjectWeights, "Weight", nullptr, nullptr, 0, nullptr);
        headed(slotHeader("Prop", props::cvar(slot, props::Key::ID)->string, slot), before);
    }
    kept.pin();

    // The rows, each weapon's or prop's under its header (the texts all made: their addresses kept from here).
    za::SizeT h = 0;
    for (za::SizeT r = 0; r < rows.size(); r++)
    {
        for (; h < headers.size() && headers[h] == static_cast<int>(r); h += 2)
        {
            list.pushBack(header(texts[static_cast<za::SizeT>(headers[h + 1])].cStr()));
        }
        rows[r].item.label = texts[static_cast<za::SizeT>(rows[r].text)].cStr();
        list.pushBack(ZA_MOVE(rows[r].item));
    }
}

void pinSlotPages(int weaponSlot)
{
    slotListing        = {};
    slotListing.weapon = weaponSlot;
    weaponOffsetsStale = weaponWeightsStale = true;
}

// (The page shown, the Back stack: MenuInstance::page, nav.)
