#pragma once

// vr_menu_internal.hpp -- what vr_menu.cpp (see vr_menu.hpp) shares with its page groups, vr_menu_pages_*.cpp: debug,
// gameplay, body, physics, settings, vrsettings and props (each a list of vr_menu_*.inc files; split for the build's
// speed: one file was the build's long pole, then two of its parts). Internal: included by those alone. What was the
// file's anonymous namespace is namespace menu_detail (each file's own names in it too, none repeated): its types here,
// its variables and the functions another file uses declared here and defined in the file that has them.

#include "cvar_type.h"
#include "vr_aggrip.hpp"
#include "vr_doom.hpp"

#include "vr_modelmetadata.hpp"
#include "vr_backend.hpp"
#include "vr_mgroups.hpp"
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "vr_gadget.hpp"
#include "vr_mem.hpp"
#include "vr_menu.hpp"
#include "vr_menuui.hpp"
#include "vr_motion.hpp"
#include "vr_animrec.hpp"
#include "vr_motion_review.hpp"
#include "vr_weapons.hpp"
#include "vr_posestudio.hpp"
#include "vr_checklist.hpp"
#include "vr_retro.hpp"

#include "Zancle/Base/Macros.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Pair.hpp"

#include <stdlib.h>

extern "C"
{
    extern float  m_mousex, m_mousey;        // menu.c: the mouse in menu coordinates
    extern cvar_t ui_mouse_sound;            // menu.c
    extern cvar_t vr_zone_threadcheck;       // zone.c
    extern cvar_t snd_mixasync;              // snd_dma.c
    extern cvar_t snd_deferstarts;           // snd_dma.c
    extern cvar_t snd_precachenowait;        // snd_dma.c
    extern cvar_t snd_mixasync_lead;         // snd_dma.c
    extern cvar_t snd_mixtrace;              // snd_dma.c
    extern cvar_t snd_testclock;             // snd_dma.c
    const char*   M_Main_RowLabel(void);     // menu.c: the main menu's selected row (menu_vr pos)
    const char*   M_Main_ShownRow(int item); // menu.c: its row `item`'s label, NULL when not shown (vr_menu_quick_test)
    void          M_Main_RowsExtent(float* left, float* right); // menu.c: its rows' ends as last drawn (menu_vr pos)
    void M_Main_RowsSpan(float* top, float* bottom, float* canvasTop, float* canvasBottom); // menu.c: its top, its last
                                                                                            // row's bottom, the canvas's
    extern int m_singleplayer_cursor; // menu.c: Single Player's (menu_vr pos)
    int        M_ContentLeft(void);   // menu.c: the left edge of what its menu shown draws (menu x)
    float M_ContentRightBelow(float y); // menu.c: how far right its menu shown draws below y (the main menu's rows as drawn)
    float M_ContentLeftBelow(float y);        // menu.c: and how far left (1e9: nothing below y)
    void  M_Main_Layout(int* step, int* gap); // menu.c: the main menu's rows' spacing and its groups' gaps
}

using namespace qvr;

namespace menu_detail
{

struct Choice
{
    float       value;
    const char* label;
};

// An icon picker's picture for one choice (Item::icons; vr_menu_icons.inc): a model's thumbnail (the toolgun's icon
// maker, vr_toolgun_icons.cpp), that many of its silhouettes side by side, or a drawn emblem.
struct MenuIcon
{
    enum Emblem : unsigned char
    {
        NoEmblem,
        Easy,      // one chevron
        Normal,    // two
        Hard,      // three
        Nightmare, // a skull
        Hand       // an open hand: nothing in it (bare fists)
    };
    const char* model{nullptr}; // a model's thumbnail, or nullptr (the emblem)
    bool        side{false};    // ... seen from its right side (a gun's length across)
    Emblem      emblem{NoEmblem};
    int         figures{0}; // > 0: that many of the model's silhouettes side by side (Enemy Count)
};

struct Item
{
    enum Kind
    {
        Header,
        Slider,
        Cycle,
        Action,
        Info,   // a line of text (info()), centred, not selectable
        Key,    // a key's bind name kept in a string cvar (keyRow(), QVR_KEY): enter or a click waits for a key
        Classic // one of Ironwail's options (classic(); menu.c M_Options_Value...; arg: its OPT_* number): drawn, changed
                // and greyed as Ironwail's Options does it, in the merged Options (menumerge, docs/vr-port/MENUS.md)
    };

    Kind        kind;
    const char* label;
    cvar_t*     cvar{nullptr};

    // Slider.
    float       min{0.f};
    float       max{1.f};
    float       step{0.1f};
    const char* format{"%.2f"};

    // Cycle.
    za::Vector<Choice> choices;

    // Action: a function, or a page to open, or a console command (command()).
    void (*action)(){nullptr};
    int         page{-1};
    const char* command{nullptr};

    // Info: its text, asked for each time it is drawn.
    const char* (*info)(){nullptr};

    // Info drawn as a progress bar (progressBar()): how far, 0..1 (below 0: an empty row), and its text, right of it.
    float (*progress)(){nullptr};

    // Shown under the list while selected.
    const char* helpText{nullptr};

    // Slider: shown instead of the value while it is negative (-1: a hue following the player's; a class's setting
    // following the global one), the bar's leftmost step; right of it the values from negativeStart on.
    const char* negativeLabel{nullptr};
    float       negativeStart{0.f};

    // Slider: left and right go on past the bar's ends, as far as hardMin..hardMax (extend()).
    bool  extendable{false};
    float hardMin{0.f};
    float hardMax{0.f};

    // A line of a list (the Review Takes page's takes, its details): the text, the help and the action take `arg`
    // (infoLine(), row()). A row (wide) is an action drawn as its text across the whole width.
    int arg{-1};
    const char* (*infoArg)(int){nullptr};
    const char* (*helpArg)(int){nullptr};
    void (*actionArg)(int){nullptr};
    bool wide{false};

    // A row drawn dimmed while dimArg(arg) (the Checklist's ticked items), and a row that goes on the one `partOf` rows
    // above (a long text's next line: selected with it, never on its own).
    bool (*dimArg)(int){nullptr};
    int partOf{0};

    // A row of buttons side by side (the Checklist's Pass, Fail and Test under each item; archive/ROUND22.md,
    // "Checklist: Pass, Fail and Test"): `buttons` of them, each `buttonLabel(arg, b)`, dimmed while `buttonDim(arg,
    // b)`, its text tinted by `buttonTint(arg, b)` (0 none, 1 green, 2 red). The item's first row (the one selected)
    // has `buttonPress`: left and right pick a button (MenuInstance::button), a press presses it; the mouse or laser
    // over the button row picks the one under it, a click there presses it (a click on the item's text does nothing).
    // `markArg`: the item's text tinted likewise (its state).
    int buttons{0};
    const char* (*buttonLabel)(int, int){nullptr};
    bool (*buttonDim)(int, int){nullptr};
    int (*buttonTint)(int, int){nullptr};
    void (*buttonPress)(int, int){nullptr};
    int (*markArg)(int){nullptr};

    // A slider row with small toggles left of its label (the Sound Mixer's Mute, Solo and Play, one row a category:
    // vr_menu_soundmix.inc): `toggles` of them, menuToggleWidth columns each from x 0, `toggleLabel(arg, b)` (a
    // letter), tinted by `toggleTint(arg, b)` (0 none, 1 green, 2 red, 3 yellow); a click on one presses it (`togglePress(arg,
    // b)`), Enter / A the last. Then `meter(arg)` (0..1) a bar up to the label. Left and right still move the slider.
    int toggles{0};
    const char* (*toggleLabel)(int, int){nullptr};
    int (*toggleTint)(int, int){nullptr};
    void (*togglePress)(int, int){nullptr};
    float (*meter)(int){nullptr};
    int meterWidth{36}; // (the meter's bar, after the toggles)

    // The menu detail level (vr_menu_level: MenuLevel, below) it is shown from: a row for the curious (advanced()) or
    // for tuning and testing (developer()) is left out of the pages below that level.
    int level{0};

    // A setting that can't be used here (unavailable()): dimmed, shown off, not changed; its help says why.
    bool unavailable{false};
    // Another player's value shown in place of the setting's (shownAs(): a guest's Next Run panel, the host's choices);
    // the setting itself is neither shown, marked as changed nor reset from this row.
    bool  othersValue{false};
    float shownValue{0.f};
    // A button that sets server rules (a gameplay preset): locked while a remote server's rules govern (settingRules()).
    bool setsRules{false};

    // How it is drawn (Menu Look; archive/ROUND25.md, "Menu look"): Minor (minor(): every page's Advanced footer
    // sections, smaller and fainter: vr_menu_minor_*), Big (big(): Run Setup's Difficulty, letters vr_runsetup_big
    // times a row's), Button (button(): Run Setup's Start, a large button of its own, centred, below a gap).
    // A group of list rows (Select Campaign's campaigns; archive/ROUND25.md, "campvis"): Lead (lead(): a group's first
    // row, its letters vr_menu_group_scale, white, a gap above it, vr_menu_group_gap; its tagArg a small dim tag at the
    // right), Sub (sub(): a secondary action under it, indented by vr_menu_group_indent, a play mark before it, its
    // tagArg dim after it), Note (note(): a dim small line under a Sub row, part of it: cut at a word, "...").
    enum Look : unsigned char
    {
        Normal,
        Minor,
        Big,
        Button,
        Lead,
        Sub,
        Note
    };
    Look look{Normal};
    // A Button's picture left of its label: 1 a headset, 2 a monitor (the start's question, vr_menu_startmode.inc).
    unsigned char mark{0};

    // A group's row's small dim text (Look Lead, Sub): tagArg(arg); empty: none.
    const char* (*tagArg)(int){nullptr};
    // A Lead row's small dim tag before its title (Arcane Dimensions' "experimental"): tagLeftArg(arg); empty: none.
    const char* (*tagLeftArg)(int){nullptr};

    // In a folded section (vr_menu_folded; set on the built page by applyFolds, vr_menu.cpp): no height, not reached by
    // the cursor's steps; selected anyway (a path, Search, menu_vr), its section unfolds.
    bool folded{false};
    // Left out by the page's filter panel (its text matches nothing of it, or the other mode's rows hidden:
    // vr_menu_other_mode; set on the built page by applyFilter, vr_menu_filter.inc): no height, no gap, not reached by
    // the cursor's steps, not drawn. A header too, when nothing of its section is shown.
    bool hidden{false};
    // A submenu's row while the page's filter has text: how much below it matches (Search's index, as the panel's
    // suggestions; applyFilter): the row kept shown and marked "N matches" (menufilter2). 0: none.
    int filterMatches{0};

    // An icon picker (iconPicker(): a cycle; vr_menu_icons.inc; archive/ROUND25.md, "iconpick"): one picture a choice
    // (`icons`, as many as `choices`), side by side under the label, each choice's name under its picture; the picked
    // one lit, the rest greyed (vr_menu_icon_dim); a click on one picks it, left and right step. Still a cycle
    // underneath (its cvar, its choices by name: menu paths, menu_vr, the tests).
    const MenuIcon* icons{nullptr};

    // The modifiers below chain (row(...).advanced().help(...)): each on a temporary moves the row on (its choices
    // vector too) rather than copying it; on a named row, a copy changed (archive/REVIEW_NEXT_2026-11-18.md, finding 19).
    [[nodiscard]] Item iconPicker(const MenuIcon* list) const&
    {
        return Item{*this}.iconPicker(list);
    }
    [[nodiscard]] Item iconPicker(const MenuIcon* list) &&
    {
        icons = list;
        return ZA_MOVE(*this);
    }

    [[nodiscard]] Item looking(Look l) const&
    {
        return Item{*this}.looking(l);
    }
    [[nodiscard]] Item looking(Look l) &&
    {
        look = l;
        return ZA_MOVE(*this);
    }
    [[nodiscard]] Item minor() const&
    {
        return looking(Minor);
    }
    [[nodiscard]] Item minor() &&
    {
        return ZA_MOVE(*this).looking(Minor);
    }
    [[nodiscard]] Item big() const&
    {
        return looking(Big);
    }
    [[nodiscard]] Item big() &&
    {
        return ZA_MOVE(*this).looking(Big);
    }
    [[nodiscard]] Item button() const&
    {
        return looking(Button);
    }
    [[nodiscard]] Item button() &&
    {
        return ZA_MOVE(*this).looking(Button);
    }
    [[nodiscard]] Item lead() const&
    {
        return looking(Lead);
    }
    [[nodiscard]] Item lead() &&
    {
        return ZA_MOVE(*this).looking(Lead);
    }
    [[nodiscard]] Item sub() const&
    {
        return looking(Sub);
    }
    [[nodiscard]] Item sub() &&
    {
        return ZA_MOVE(*this).looking(Sub);
    }
    [[nodiscard]] Item note() const&
    {
        return looking(Note);
    }
    [[nodiscard]] Item note() &&
    {
        return ZA_MOVE(*this).looking(Note);
    }

    // The mode a row is for (his words 2026-11-30, item 4; menumerge, docs/vr-port/MENUS.md "Mode tags"): its own tag
    // (vrOnly(), flatOnly(), bothModes()), else its cvar's (rowMode's lists, vr_menu.cpp), else its page's
    // (pageModeTags, vr_menu_table.inc; a link: the page it opens). Stamped on every row as its page is built
    // (stampMode): none is left AnyMode there. The other mode's rows are dimmed, their
    // help saying so, still changed from here (a headset's settings set up from the desktop).
    enum Mode : unsigned char
    {
        AnyMode,  // not tagged yet (its cvar's or page's mode taken as the page is built)
        VrOnly,   // the headset only (does nothing on the flat screen)
        FlatOnly, // the flat screen only (desktop play, Ironwail's display and mouse; does nothing in the headset)
        BothModes // both
    };
    Mode mode{AnyMode};

    // A row kept at least this high, its text centred in it (menu pixels; 0: its own): vrstart's Next Run panel's held
    // line in an icon row's place, so the panel's size never changes (vr_menu_runsetup.inc runSetupRow).
    int minHeight{0};

    [[nodiscard]] Item bothModes() const&
    {
        return Item{*this}.bothModes();
    }
    [[nodiscard]] Item bothModes() &&
    {
        mode = BothModes;
        return ZA_MOVE(*this);
    }

    [[nodiscard]] Item vrOnly() const&
    {
        return Item{*this}.vrOnly();
    }
    [[nodiscard]] Item vrOnly() &&
    {
        mode = VrOnly;
        return ZA_MOVE(*this);
    }

    [[nodiscard]] Item flatOnly() const&
    {
        return Item{*this}.flatOnly();
    }
    [[nodiscard]] Item flatOnly() &&
    {
        mode = FlatOnly;
        return ZA_MOVE(*this);
    }

    // A Quest standalone (Android) setting (menurows, his words 2026-11-30 item 2: "Quest standalone specific settings
    // should be tagged accordingly and hidden from PCVR and flatscreen modes"): VR only, and left out of every page
    // (and Search) on a PC, in the headset or not (shownAt, vr_menu.cpp); shown as any row on the Quest.
    bool               standalone{false};
    [[nodiscard]] Item standaloneOnly() const&
    {
        return Item{*this}.standaloneOnly();
    }
    [[nodiscard]] Item standaloneOnly() &&
    {
        mode       = VrOnly;
        standalone = true;
        return ZA_MOVE(*this);
    }

    // A flat-screen row never shown in VR, whatever Grey or Hide says (vrfps, his words 2026-12-04: "Do not show nor
    // apply the frame rate limit in VR and the VSync options at all"): flat only, and while a headset session runs left
    // out of its page (applyFilter) and of Search (searchScore); still built, so its menu path stays.
    bool               vrHidden{false};
    [[nodiscard]] Item hiddenInVr() const&
    {
        return Item{*this}.hiddenInVr();
    }
    [[nodiscard]] Item hiddenInVr() &&
    {
        mode     = FlatOnly;
        vrHidden = true;
        return ZA_MOVE(*this);
    }

    [[nodiscard]] Item advanced() const&
    {
        return Item{*this}.advanced();
    }
    [[nodiscard]] Item advanced() &&
    {
        level = 1;
        return ZA_MOVE(*this);
    }

    [[nodiscard]] Item developer() const&
    {
        return Item{*this}.developer();
    }
    [[nodiscard]] Item developer() &&
    {
        level = 2;
        return ZA_MOVE(*this);
    }

    [[nodiscard]] Item help(const char* text) const&
    {
        return Item{*this}.help(text);
    }
    [[nodiscard]] Item help(const char* text) &&
    {
        helpText = text;
        return ZA_MOVE(*this);
    }

    // Its label another (a colour's row, colorrow: its first setting's slider named for the colour, "Glove Colour").
    [[nodiscard]] Item named(const char* text) const&
    {
        return Item{*this}.named(text);
    }
    [[nodiscard]] Item named(const char* text) &&
    {
        label = text;
        return ZA_MOVE(*this);
    }

    // A button that sets server rules (vr_serverrules.cpp): locked, its help saying why, while a remote server's govern.
    [[nodiscard]] Item settingRules() const
    {
        Item i      = *this;
        i.setsRules = true;
        return i;
    }

    // Dimmed, shown off and not changed, `why` its help (what it needs: See-Through Liquids without VisPatch's data).
    // (`why` null: unchanged, as it is.)
    [[nodiscard]] Item unavailableBecause(const char* why) const&
    {
        return Item{*this}.unavailableBecause(why);
    }
    [[nodiscard]] Item unavailableBecause(const char* why) &&
    {
        if (why)
        {
            unavailable = true;
            helpText    = why;
        }
        return ZA_MOVE(*this);
    }

    [[nodiscard]] Item shownAs(float value) &&
    {
        othersValue = true;
        shownValue  = value;
        return ZA_MOVE(*this);
    }

    // A slider whose value means something past its bar's ends (offsets, positions, angles, scales,
    // distances; not shares, volumes, colours or chances): left and right step on past them, to
    // lo..hi, the bar showing its end (the laser sets it only along the bar).
    [[nodiscard]] Item extend(float lo, float hi) const&
    {
        return Item{*this}.extend(lo, hi);
    }
    [[nodiscard]] Item extend(float lo, float hi) &&
    {
        extendable = true;
        hardMin    = za::fmin(lo, min);
        hardMax    = za::fmax(hi, max);
        return ZA_MOVE(*this);
    }

    // As far as four times the bar's width beyond each end (none below a bar starting at 0 or more).
    [[nodiscard]] Item extend() const&
    {
        return Item{*this}.extend();
    }
    [[nodiscard]] Item extend() &&
    {
        const float width = max - min;
        const float lo    = min >= 0.f ? min : min - 4.f * width;
        const float hi    = max + 4.f * width;
        return ZA_MOVE(*this).extend(lo, hi);
    }
};

// A page's builder: its rows.
using PageFn = za::Vector<Item> (*)();

// A page: its number in pages[] (vr_menu_table.inc). Pages are known by number, never by their builders' addresses
// (the release link gives builders with the same code one address: vr_menu_table.inc). A builder named in the code
// becomes its page's number while compiling (a builder not in pages[] does not compile); a number at run time: at().
struct PageRef
{
    int index;
    consteval PageRef(PageFn build); // (vr_menu_table.inc)
    [[nodiscard]] static constexpr PageRef at(int p)
    {
        return PageRef{p, 0};
    }
    friend constexpr bool operator==(PageRef, PageRef) = default;

private:
    constexpr PageRef(int p, int) : index(p)
    {
    }
};

// The number of a page (pageIndex(pageConsole)): what a link to it opens.
[[nodiscard]] constexpr int pageIndex(PageRef page)
{
    return page.index;
}

// Texts the menu hands out by pointer (an Item holds const char*):
// - readouts: an info line's or a help's text, valid until the same function's next call (the draw uses it at once);
//   released at a map change like any scratch.
struct MenuReadouts
{
    za::String motionNote, motionLastSaved, extendableHelp, serverRuleHelp, fineHelp;
    za::String modeHelp;               // itemHelp: a row for the other mode (rowMode)
    za::String aimSensHelp;            // aimSensHelp: the ironsight's look speed now
    za::String checklistUndoHelp;      // checklistUndoHelp
    za::String checklistItemHelp;      // checklistHelp
    za::String checklistSectionHelp;   // checklistSectionHelp
    za::String weight[2];              // weightReadout, by hand
    za::String weaponWeightsDamage[2]; // weaponWeightsDamageReadout, by line
    za::String heldObjectMass;
    za::String heldObjectDamage[2];  // by line
    za::String weaponWeightsDrop;    // weaponWeightsDropReadout
    za::String weaponWeightsHeavy;   // weaponWeightsHeavyReadout
    za::String weaponWeightsHits[2]; // weaponWeightsHitsReadout, by line
    za::String weaponOffsetsStock;   // weaponOffsetsStockReadout
    char       checklistSummary[48]; // checklistSummary
    char       checklistTesting[48]; // checklistTesting
    char       checklistSection[48]; // checklistSectionRow
    char       checklistTag[48];     // checklistTagsRow, checklistTagRow
    char       stamina[96];          // staminaReadout
    char       renderScaleHelp[192]; // renderScaleHelp
    char       buildVersion[64];     // buildVersionLine
    auto       members()
    {
        return qvr::mem::list(motionNote,
                              motionLastSaved,
                              extendableHelp,
                              serverRuleHelp,
                              fineHelp,
                              modeHelp,
                              aimSensHelp,
                              weight,
                              weaponWeightsDamage,
                              heldObjectMass,
                              heldObjectDamage,
                              weaponWeightsDrop,
                              weaponWeightsHeavy,
                              weaponWeightsHits,
                              weaponOffsetsStock,
                              checklistSummary,
                              checklistTesting,
                              checklistSection,
                              checklistTag,
                              checklistUndoHelp,
                              checklistItemHelp,
                              checklistSectionHelp,
                              stamina,
                              renderScaleHelp,
                              buildVersion);
    }
};

// - the pages' titles and choice names: the built pages' items point into them (a page writes its own only as it is
//   built again, its old items replaced), so they are kept as long as the built pages (MenuPages): never released.
// The Weapon Offsets pages: the main one and its parts (weaponOffsetsPartPages lists them in this order).
enum WeaponOffsetsPart
{
    WofsMain,
    WofsHand,
    WofsFingers,
    WofsSights,
    WofsTwoHanded,
    WofsStock,
    WofsScreen,
    WofsHolstered,
    WofsEffects,
    WofsFlashlight,
    WofsAttachments,
    WofsParts
};

struct PageTexts
{
    za::String weaponOffsetsTitle[WofsParts], weaponOffsetsInheritTitle[WofsParts]; // by WeaponOffsetsPart
    za::Vector<za::Pair<float, za::String>> weaponOffsetsInheritNames;              // the Inherit From choice's
    za::String                              weaponWeightsTitle, weaponWeightsInheritTitle;
    za::String                              heldObjectOffsetsTitle, heldObjectWeightsTitle;
    za::Vector<za::String>                  checklistSections; // the Checklist's headers
    za::String                              checklistUndone;   // the item Undo Last Tick changed last (its help says)
    za::Vector<za::String> changedSlotTexts; // Changed Settings' weapon and prop headers and rows (listSlotChanges)
    auto                   members()
    {
        return qvr::mem::list(weaponOffsetsTitle,
                              weaponOffsetsInheritTitle,
                              weaponOffsetsInheritNames,
                              weaponWeightsTitle,
                              weaponWeightsInheritTitle,
                              heldObjectOffsetsTitle,
                              heldObjectWeightsTitle,
                              checklistSections,
                              checklistUndone,
                              changedSlotTexts);
    }
};

enum PageId
{
    PageMain,
    PageAdvanced
};

// Who a page is for (vr_menu_level, Menu Detail at the bottom of every page): links to a page above the level are left
// out, and so are the rows marked advanced() or developer() (archive/MENU_REVIEW.md). menu_vr <n> opens any page.
enum MenuLevel
{
    LevelStandard,  // what every player sets: comfort, height, the HUD, the headset, volume
    LevelAdvanced,  // every gameplay, display and graphics setting (the default for a page)
    LevelDeveloper, // tuning (weapon and prop offsets, weights, ragdolls, hitboxes), recording, debug and tests
    LevelCount
};

// Weapon Offsets' parts, as its main page links them (in WeaponOffsetsPart's order). A new part: its builder, a
// WeaponOffsetsPart, a line in `pages` (last) and one here.
struct WeaponOffsetsPartPage
{
    PageRef     build;
    const char* link;
    const char* help;
};

// ----------------------------------------------------------------------------
// Defined in one file, used in another
// ----------------------------------------------------------------------------
extern mem::Scratch<MenuReadouts>  readouts;
extern mem::Cache<PageTexts>       pageTexts;
extern const char* const           menuButtonHelp;
extern const WeaponOffsetsPartPage weaponOffsetsPartPages[WofsParts - 1];
template <int P>
[[nodiscard]] za::Vector<Item> pageMonsterParam();
template <int G>
[[nodiscard]] za::Vector<Item> pageMonsterGroup();
template <int Group>
[[nodiscard]] za::Vector<Item> pageRagtoolParams();
[[nodiscard]] za::Vector<Item> pageCampaigns();
// core
[[nodiscard]] Item               action(const char* label, void (*fn)());
[[nodiscard]] Item               multiplayerName(bool host);
[[nodiscard]] const char*        buildVersionLine();
[[nodiscard]] za::Vector<Choice> bulletTimeChoices();
void                             calibrateHeight();
[[nodiscard]] Item classSlider(const char* label, cvar_t& cvar, float from, float max, float step, const char* format);
[[nodiscard]] Item command(const char* label, const char* text);
[[nodiscard]] Item classic(const char* id, const char* label = nullptr); // Ironwail's option "OPT_..." (menumerge)
[[nodiscard]] Item keyRow(const char* label, cvar_t& cvar);              // a key's bind name in a string cvar
[[nodiscard]] Item bindRow(const char* label, const char* command);      // a Quake bind's keys (tutbinds)
// tutbinds: a keys panel's rows' height (menu pixels): its keycaps 11 high round a key's 8-pixel letters (drawKeyRow).
inline constexpr int      keyRowTall = 14;
[[nodiscard]] inline Item tallRow(Item item)
{
    item.minHeight = keyRowTall;
    return item;
}
// tutbinds: the key rows of `rows` back to their defaults' keyboard and mouse keys (a bind's: default.cfg's; a flat
// key's: its cvar's default, its gamepad button kept).
void resetKeyRows(const za::Vector<Item>& rows);
[[nodiscard]] Item byMode(Item vr, Item flat, const char* label = nullptr); // one row, the active mode's setting (optfix)
[[nodiscard]] Item                    cycle(const char* label, cvar_t* cvar, za::Vector<Choice> choices);
[[nodiscard]] Item                    cycle(const char* label, cvar_t& cvar, za::Vector<Choice> choices);
[[nodiscard]] Item                    cycle(const char* label, const char* cvar, za::Vector<Choice> choices);
[[nodiscard]] Item                    debrisMultiplayerSlider();
[[nodiscard]] za::Vector<Choice>      dummyEnemies();
[[nodiscard]] Item                    dummyHealthSlider();
[[nodiscard]] Item                    dynresMaxSlider();
[[nodiscard]] za::Vector<Choice>      gruntChoices();
[[nodiscard]] Item                    header(const char* label);
void                                  holsterSetupStart();
[[nodiscard]] Item                    hueSlider(const char* label, cvar_t& cvar);
[[nodiscard]] Item                    playerColourRow(); // colorrow: the Player Effects Colour's row
[[nodiscard]] Item                    info(const char* (*text)());
[[nodiscard]] Item                    infoLine(const char* (*text)(int), int arg);
[[nodiscard]] const za::Vector<Item>& items(int page);
extern int                            mainPageSnap;
[[nodiscard]] za::Vector<Choice>      menuButtonChoices();
[[nodiscard]] Item                    open(const char* label, int page);
[[nodiscard]] za::Vector<Item>        pageAdvanced();
[[nodiscard]] za::Vector<Item>        pageAimingSettings();
[[nodiscard]] za::Vector<Item>        pageArmedGrips();
[[nodiscard]] za::Vector<Item>        pageArmedGrunts();
[[nodiscard]] za::Vector<Item>        pageArmedHolds();
[[nodiscard]] za::Vector<Item>        pageArmedStretch();
[[nodiscard]] za::Vector<Item>        pageArmedRepl();
[[nodiscard]] za::Vector<Item>        pageArmedArmour();
[[nodiscard]] za::Vector<Item>        pageBloodFeedback();
[[nodiscard]] za::Vector<Item>        pageBodyArms();
[[nodiscard]] za::Vector<Item>        pageBodyCalibration();
[[nodiscard]] za::Vector<Item>        pageBodyCrouch();
[[nodiscard]] za::Vector<Item>        pageBodyDisplay();
[[nodiscard]] za::Vector<Item>        pageBulletTime();
[[nodiscard]] za::Vector<Item>        pageCarryingHub();
za::Vector<Item>                      pageChanged();
[[nodiscard]] za::Vector<Item>        pageChecklist();
[[nodiscard]] za::Vector<Item>        pageClimbing();
[[nodiscard]] za::Vector<Item>        pageColours();
[[nodiscard]] za::Vector<Item>        pageCombat();
[[nodiscard]] za::Vector<Item>        pageDamage();
[[nodiscard]] za::Vector<Item>        pageDebugAutomation();
[[nodiscard]] za::Vector<Item>        pageDebugCheats();
[[nodiscard]] za::Vector<Item>        pageDebugLogging();
[[nodiscard]] za::Vector<Item>        pageDebugProfiling();
[[nodiscard]] za::Vector<Item>        pageDebugReports();
[[nodiscard]] za::Vector<Item>        pageDebugTests();
[[nodiscard]] za::Vector<Item>        pageDebugTools();
[[nodiscard]] za::Vector<Item>        pageArmourStudio();
[[nodiscard]] za::Vector<Item>        pageTextureStudio();
[[nodiscard]] za::Vector<Item>        pageDebugViews();
[[nodiscard]] za::Vector<Item>        pageDoom();
[[nodiscard]] za::Vector<Item>        pageEnemyMelee();
[[nodiscard]] za::Vector<Item>        pageEnemyShoves();
[[nodiscard]] za::Vector<Item>        pageEnemyWeapons();
[[nodiscard]] za::Vector<Item>        pageFingersCollisions();
[[nodiscard]] za::Vector<Item>        pageFlashlightLowGrip();
[[nodiscard]] za::Vector<Item>        pageFlashlightMounts();
[[nodiscard]] za::Vector<Item>        pageFlashlightOverheadGrip();
[[nodiscard]] za::Vector<Item>        pageForceGrab();
[[nodiscard]] za::Vector<Item>        pageGadget();
[[nodiscard]] za::Vector<Item>        pageGibs();
[[nodiscard]] za::Vector<Item>        pageGore();
[[nodiscard]] za::Vector<Item>        pageGrapple();
[[nodiscard]] za::Vector<Item>        pageHeadset();
[[nodiscard]] za::Vector<Item>        pageHipHolsters();
za::Vector<Item>                      pageHitbox();
[[nodiscard]] za::Vector<Item>        pageHoldingEnemies();
[[nodiscard]] za::Vector<Item>        pageHoldingStruggle();
[[nodiscard]] za::Vector<Item>        pageHolsterZones();
[[nodiscard]] za::Vector<Item>        pageHotBlades();
[[nodiscard]] za::Vector<Item>        pageHudHub();
[[nodiscard]] za::Vector<Item>        pageKdTrigBlast();
[[nodiscard]] za::Vector<Item>        pageKdTrigBlow();
[[nodiscard]] za::Vector<Item>        pageKdTrigLedge();
[[nodiscard]] za::Vector<Item>        pageKdTrigShotgun();
[[nodiscard]] za::Vector<Item>        pageKdTrigSlope();
[[nodiscard]] za::Vector<Item>        pageKdTrigStairs();
[[nodiscard]] za::Vector<Item>        pageKdTrigWounded();
[[nodiscard]] za::Vector<Item>        pageKdTriggers();
[[nodiscard]] za::Vector<Item>        pageKnockdowns();
[[nodiscard]] za::Vector<Item>        pageLightningWater();
[[nodiscard]] za::Vector<Item>        pageLimbGore();
[[nodiscard]] za::Vector<Item>        pageMain();
[[nodiscard]] za::Vector<Item>        pageMonsterGroups();
[[nodiscard]] za::Vector<Item>        pageMonsterHealth();
za::Vector<Item>                      pageMonsterHitbox();
[[nodiscard]] za::Vector<Item>        pageMotionRecorder();
[[nodiscard]] za::Vector<Item>        pageMovement();
[[nodiscard]] za::Vector<Item>        pagePlay();
[[nodiscard]] za::Vector<Item>        pageRagdollTests();
[[nodiscard]] za::Vector<Item>        pageRagdolls();
[[nodiscard]] za::Vector<Item>        pageRagtool();
[[nodiscard]] za::Vector<Item>        pageRecording();
[[nodiscard]] za::Vector<Item>        pageReviewTakes();
[[nodiscard]] za::Vector<Item>        pageSaves();
[[nodiscard]] za::Vector<Item>        pageScreens();
[[nodiscard]] za::Vector<Item>        pageSeated();
[[nodiscard]] za::Vector<Item>        pageSeatedHolsters();
[[nodiscard]] za::Vector<Item>        pageSound();
[[nodiscard]] za::Vector<Item>        pageSpawnWeapons();
[[nodiscard]] za::Vector<Item>        pageStamina();
[[nodiscard]] za::Vector<Item>        pageStealth();
[[nodiscard]] za::Vector<Item>        pageStealthTests();
extern mem::Cache<PageTexts>          pageTexts;
[[nodiscard]] za::Vector<Item>        pageTips();
[[nodiscard]] za::Vector<Item>        pageVrsAmmoPouch();
[[nodiscard]] za::Vector<Item>        pageCoopSettings();
[[nodiscard]] za::Vector<Item>        pageVrsAppearance();
[[nodiscard]] za::Vector<Item>        pageVrsBody();
[[nodiscard]] za::Vector<Item>        pageVrsBodyEquipment();
[[nodiscard]] za::Vector<Item>        pageVrsBodyFlashlight();
[[nodiscard]] za::Vector<Item>        pageVrsBulletTime();
[[nodiscard]] za::Vector<Item>        pageVrsComfort();
[[nodiscard]] za::Vector<Item>        pageVrsComfortTurning();
[[nodiscard]] za::Vector<Item>        pageVrsControls();
[[nodiscard]] za::Vector<Item>        pageVrsDisplay();
[[nodiscard]] za::Vector<Item>        pageVrsDisplayGraphics();
[[nodiscard]] za::Vector<Item>        pageVrsFlashlight();
[[nodiscard]] za::Vector<Item>        pageVrsGraphics();
[[nodiscard]] za::Vector<Item>        pageVrsHands();
[[nodiscard]] za::Vector<Item>        pageVrsHaptics();
[[nodiscard]] za::Vector<Item>        pageVrsHeight();
[[nodiscard]] za::Vector<Item>        pageVrsHeightHands();
[[nodiscard]] za::Vector<Item>        pageVrsHolsters();
[[nodiscard]] za::Vector<Item>        pageVrsHud();
[[nodiscard]] za::Vector<Item>        pageVrsHudHapticsSound();
[[nodiscard]] za::Vector<Item>        pageVrsItemCollection();
[[nodiscard]] za::Vector<Item>        pageVrsGameplay();
[[nodiscard]] za::Vector<Item>        pageVrsLighting();
[[nodiscard]] za::Vector<Item>        pageVrsLocoControls();
[[nodiscard]] za::Vector<Item>        pageVrsLocomotion();
[[nodiscard]] za::Vector<Item>        pageVrsRangerHead();
[[nodiscard]] za::Vector<Item>        pageVrsScaling();
[[nodiscard]] za::Vector<Item>        pageVrsSound();
[[nodiscard]] za::Vector<Item>        pageVrsTeleport();
[[nodiscard]] za::Vector<Item>        pageVrsTurning();
[[nodiscard]] za::Vector<Item>        pageVrsWeapons();
[[nodiscard]] za::Vector<Item>        pageVrsWeaponsBulletTime();
[[nodiscard]] za::Vector<Item>        pageWeaponDamage();
[[nodiscard]] za::Vector<Item>        pageWeaponEffects();
[[nodiscard]] za::Vector<Item>        pageWeaponOffsets();
[[nodiscard]] za::Vector<Item>        pageWeaponsHub();
[[nodiscard]] za::Vector<Item>        pageWeightDamage();
[[nodiscard]] za::Vector<Item>        pageWofsEffects();
[[nodiscard]] za::Vector<Item>        pageWofsFingers();
[[nodiscard]] za::Vector<Item>        pageWofsFlashlight();
[[nodiscard]] za::Vector<Item>        pageWofsAttachments();
[[nodiscard]] za::Vector<Item>        pageWofsHand();
[[nodiscard]] za::Vector<Item>        pageWofsHolstered();
[[nodiscard]] za::Vector<Item>        pageWofsScreen();
[[nodiscard]] za::Vector<Item>        pageWofsSights();
[[nodiscard]] za::Vector<Item>        pageWofsStock();
[[nodiscard]] za::Vector<Item>        pageWofsTwoHanded();
[[nodiscard]] Item                    progressBar(float (*fraction)(), const char* (*text)());
extern mem::Scratch<MenuReadouts>     readouts;
[[nodiscard]] za::Vector<Choice>      reloadChoices();
[[nodiscard]] Item                    flatReloadingRow();
[[nodiscard]] Item                    reloadingRow(Item vr);
void                                  resetAll();
void                                  resetHandOffsets();
void                                  randomAppearance(); // Player Appearance > Randomize (vr_appearance_random)
void                                  resetHolsters();
void                                  restartVr();
[[nodiscard]] Item row(const char* (*text)(int), const char* (*help)(int), void (*pick)(int), int arg, int page);

// Grass (grassmenu; vr_menu_settings.inc): its row, Off / Low / Medium / High (Display and Graphics, Advanced Settings
// > Graphics), and its sliders and switches (Advanced Settings > Graphics' Grass section).
[[nodiscard]] Item             grassRow();
[[nodiscard]] Item             rainRow();
[[nodiscard]] Item             lightningRow();
[[nodiscard]] za::Vector<Item> grassDetailRows();
// Hanging Moss (ambmoss; vr_menu_settings.inc): Off / Low / Medium / High on vr_moss (Display and Graphics > Ambient).
[[nodiscard]] Item mossRow();
[[nodiscard]] Item ambfxRow(int which); // (0 Embers, 1 Steam, 2 Drips)

// The settings' rows, each written once (vr_menu_rows.inc: label, range, step, format, extent, help, choices): a page
// lists `row(opt::<cvar>)`, with .advanced() / .developer() where it shows them.
namespace opt
{
enum Id : int
{
#define QVR_TOGGLE(name, ...)        name,
#define QVR_TOGGLE_BYNAME(name, ...) name,
#define QVR_SLIDER(name, ...)        name,
#define QVR_SLIDER_BYNAME(name, ...) name,
#define QVR_CYCLE(name, ...)         name,
#define QVR_CYCLE_BYNAME(name, ...)  name,
#define QVR_KEY(name, ...)           name,
#include "vr_menu_rows.inc"
#undef QVR_TOGGLE
#undef QVR_TOGGLE_BYNAME
#undef QVR_SLIDER
#undef QVR_SLIDER_BYNAME
#undef QVR_CYCLE
#undef QVR_CYCLE_BYNAME
#undef QVR_KEY
    Count
};
} // namespace opt

[[nodiscard]] Item row(opt::Id id);
void               showPage(int target);
[[nodiscard]] Item slider(const char* label, cvar_t* cvar, float min, float max, float step, const char* format);
[[nodiscard]] Item slider(const char* label, cvar_t& cvar, float min, float max, float step, const char* format);
[[nodiscard]] Item slider(const char* label, const char* cvar, float min, float max, float step, const char* format);
[[nodiscard]] Item toggle(const char* label, cvar_t& cvar);
[[nodiscard]] Item toggle(const char* label, const char* cvar);
// debug
[[nodiscard]] za::Vector<Item> pageAdMonsterTests();
// The files its rows ask for looked up, till `until` (Sys_DoubleTime; 0: all): true once every one is known.
[[nodiscard]] bool adFilesReady(double until);
// The pages made for their links and rows' texts alone: menu paths, Search's index (vr_menu.cpp).
extern bool                    pathsOnly;
[[nodiscard]] za::Vector<Item> pageDebug();
za::Vector<Item>               pageDebugAutomation();
za::Vector<Item>               pageDebugLogging();
za::Vector<Item>               pageDebugProfiling();
za::Vector<Item>               pageDebugReports();
za::Vector<Item>               pageDebugTests();
za::Vector<Item>               pageDebugTools();
za::Vector<Item>               pageDebugViews();
za::Vector<Item>               pageMachineHordeTests();
za::Vector<Item>               pageMg3BestiaryTests();
za::Vector<Item>               pageMg3ChthonTests();
za::Vector<Item>               pageMg3MonsterTests();
za::Vector<Item>               pageMg3ShubTests();
za::Vector<Item>               pageMg3Tests();
za::Vector<Item>               pageMg3WeaponTests();
za::Vector<Item>               pageSpawnWeapons();
extern int                     testsPageSpawn;
#ifndef QVR_RELEASE
[[nodiscard]] za::Vector<Item> pageTunables();   // (vr_menu_tunables.inc)
[[nodiscard]] za::Vector<Item> pageSoundMixer(); // (vr_menu_soundmix.inc: the Sound Mixer, vr_soundmix.cpp)
template <int Depth>
[[nodiscard]] za::Vector<Item> pageTunablesAt();   // a Tunables submenu, Depth pages below it
[[nodiscard]] const char* tunablesTitle(int page); // a Tunables submenu's page: its name, over it (nullptr: not one)
// Search's result on the Tunables page: the submenu with that constant's row (its pages above set to the way down).
[[nodiscard]] int tunablesSearchTarget(int target, const cvar_t* cvar);
void tunablesTreeCheck_f(); // vr_tunables_tree [list]: every constant on one submenu reached from the Tunables page
extern int         tunablesPageKey;
extern bool        tunablesPageUnfiltered;
[[nodiscard]] bool tunablesHelpToMake(); // tunablesMakeHelp has work left (once)
void               tunablesMakeHelp();
[[nodiscard]] int  tunablesPageKeyNow();
void               tunablesShowAll();
#endif
// gameplay
extern int                     armsPageCalibrated;
extern int                     bodycalSeated;
extern int                     bodycalVersion;
extern int                     lighterManual;
[[nodiscard]] za::Vector<Item> pageLighter();
extern int                     flashlightPageManual[2];
[[nodiscard]] za::Vector<Item> pageAdGuns();
[[nodiscard]] za::Vector<Item> pageArcaneDimensions();
[[nodiscard]] za::Vector<Item> pageBatting();
[[nodiscard]] za::Vector<Item> pageBody();
[[nodiscard]] za::Vector<Item> pageBurning();
[[nodiscard]] za::Vector<Item> pageCarrying();
[[nodiscard]] za::Vector<Item> pageChainsawEngine();
[[nodiscard]] za::Vector<Item> pageCorpseDamage();
[[nodiscard]] za::Vector<Item> pageCrates();
[[nodiscard]] za::Vector<Item> pageDecapitation();
[[nodiscard]] za::Vector<Item> pageFlail();
[[nodiscard]] za::Vector<Item> pageFlashlight();
[[nodiscard]] za::Vector<Item> pageGameplay();
[[nodiscard]] za::Vector<Item> pageKdTrigTackle();
[[nodiscard]] za::Vector<Item> pageKdTrigThrown();
[[nodiscard]] za::Vector<Item> pageParryBash();
[[nodiscard]] za::Vector<Item> pageRagdollCentroid();
[[nodiscard]] za::Vector<Item> pageRagdollDeathKnight();
[[nodiscard]] za::Vector<Item> pageRagdollEnforcer();
[[nodiscard]] za::Vector<Item> pageRagdollFiend();
[[nodiscard]] za::Vector<Item> pageRagdollGremlin();
[[nodiscard]] za::Vector<Item> pageRagdollGrunt();
[[nodiscard]] za::Vector<Item> pageRagdollKnight();
[[nodiscard]] za::Vector<Item> pageRagdollMummy();
[[nodiscard]] za::Vector<Item> pageRagdollOgre();
[[nodiscard]] za::Vector<Item> pageRagdollRottweiler();
[[nodiscard]] za::Vector<Item> pageRagdollScrag();
[[nodiscard]] za::Vector<Item> pageRagdollShambler();
[[nodiscard]] za::Vector<Item> pageRagdollVore();
[[nodiscard]] za::Vector<Item> pageRagdollZombie();
[[nodiscard]] za::Vector<Item> pageRocksBricks();
[[nodiscard]] za::Vector<Item> pageSmallGibs();
[[nodiscard]] za::Vector<Item> pageSmallGibsEnemies();
[[nodiscard]] za::Vector<Item> pageThrowing();
[[nodiscard]] za::Vector<Item> pageWallTorches();
// settings
void                               allowTwoHands(int slot);
[[nodiscard]] weapons::HolsterKind editedHolster();
[[nodiscard]] int                  editedHotspot();
extern int                         handCalPageOwn;
extern int                         itemCollectionPageMode;
extern int         visorRowsBuilt[2]; // (menuopts) Visor Panel Size dimmed or not, as built: vr_menu_settings.inc
[[nodiscard]] Item visorScaleRow(int which);
// (dlssopts, his words 2026-12-01 item 1) The antialiasing rows another one leaves without effect, dimmed with why:
// Antialiasing (MSAA) under TAA or DLSS (msaaRowsOff: the reason or null); TAA, TAA Sharpening and Render Scale under
// flat DLSS (flatDlssOn; the upscaler's Sharpening stays: dlsssharpen sharpens DLSS's output). aaRowsState: both as
// bits, a page built for others built again. (menupause, his notes 2026-12-03) Also the upscaler's choice (DLSS Mode
// dimmed unless Upscaling is DLSS) and Frame Generation running (NVIDIA Reflex dimmed while it does): a row they dim
// follows them at once, not only once the menu is opened again.
[[nodiscard]] const char*      msaaRowsOff();
[[nodiscard]] bool             flatDlssOn();
[[nodiscard]] const char*      flatTaaOff();
[[nodiscard]] int              aaRowsState();
void                           matchControllerPreview();
za::Vector<Item>               pageAdvanced();
za::Vector<Item>               pageCarryingHub();
za::Vector<Item>               pageCombat();
[[nodiscard]] za::Vector<Item> pageCrosshairSettings();
[[nodiscard]] za::Vector<Item> pageExplosionDebris();
[[nodiscard]] za::Vector<Item> pageFireParticles();
[[nodiscard]] za::Vector<Item> pageGraphics();
[[nodiscard]] za::Vector<Item> pageGraphicsFoam();
[[nodiscard]] za::Vector<Item> pageGraphicsLights();
[[nodiscard]] za::Vector<Item> pageGraphicsLiquids();
[[nodiscard]] za::Vector<Item> pageGraphicsLootBeams();
[[nodiscard]] za::Vector<Item> pageGraphicsModels();
[[nodiscard]] za::Vector<Item> pageGraphicsPost();
[[nodiscard]] za::Vector<Item> pageGraphicsPresets();
[[nodiscard]] za::Vector<Item> pageGraphicsRelighting();
[[nodiscard]] za::Vector<Item> pageGraphicsRetro();
[[nodiscard]] za::Vector<Item> pageGraphicsRetroLight();
[[nodiscard]] za::Vector<Item> pageGraphicsShadows();
[[nodiscard]] za::Vector<Item> pageGraphicsSurfaces();
[[nodiscard]] za::Vector<Item> pageGraphicsTeleporters();
[[nodiscard]] za::Vector<Item> pageHandGunCalibration();
za::Vector<Item>               pageHeldObjectOffsets();
za::Vector<Item>               pageHeldObjectWeights();
za::Vector<Item>               pageHotBlades();
[[nodiscard]] za::Vector<Item> pageHotspotSettings();
[[nodiscard]] za::Vector<Item> pageHudConfiguration();
za::Vector<Item>               pageHudHub();
[[nodiscard]] za::Vector<Item> pageImmersionSettings();
za::Vector<Item>               pageLightningWater();
[[nodiscard]] za::Vector<Item> pageLocomotionSettings();
[[nodiscard]] za::Vector<Item> pageTutorialTurning();
[[nodiscard]] za::Vector<Item> pageTutorialMoving();
[[nodiscard]] za::Vector<Item> pageTutorialForceGrab();
[[nodiscard]] za::Vector<Item> pageTutorialKeysMoving();
[[nodiscard]] za::Vector<Item> pageTutorialKeysHands();
[[nodiscard]] za::Vector<Item> pageTutorialSwimming();
[[nodiscard]] za::Vector<Item> pageTutorialMantling();
[[nodiscard]] za::Vector<Item> pageTutorialWeapons();
[[nodiscard]] za::Vector<Item> pageTutorialFlashlight();
[[nodiscard]] za::Vector<Item> pageMeleePractice();
#define SPILL(n, ...) [[nodiscard]] za::Vector<Item> pageSpillway##n();
#include "vr_spill_stations.inc"
#undef SPILL
[[nodiscard]] za::Vector<Item> pageVisorSettings();
[[nodiscard]] za::Vector<Item> pageFlatThirdPerson();
za::Vector<Item>               pageMain();
[[nodiscard]] za::Vector<Item> pageMeleeSettings();
[[nodiscard]] za::Vector<Item> pageMenuSettings();
[[nodiscard]] za::Vector<Item> pageMenuLook();
za::Vector<Item>               pageMovement();
[[nodiscard]] za::Vector<Item> pageParticleSettings();
[[nodiscard]] za::Vector<Item> pagePlayerCalibration();
[[nodiscard]] za::Vector<Item> pageReloadCellCords();
[[nodiscard]] za::Vector<Item> pageReloadLaunchers();
[[nodiscard]] za::Vector<Item> pageReloadNailgun();
[[nodiscard]] za::Vector<Item> pageReloadNailPistol();
[[nodiscard]] za::Vector<Item> pageReloadRevolver();
[[nodiscard]] za::Vector<Item> pageReloadOverrides();
[[nodiscard]] za::Vector<Item> pageReloadPlasmaGun();
[[nodiscard]] za::Vector<Item> pageReloadShotgun();
[[nodiscard]] za::Vector<Item> pageReloadSuperNailgun();
[[nodiscard]] za::Vector<Item> pageReloadSuperShotgun();
[[nodiscard]] za::Vector<Item> pageReloadThunderbolt();
[[nodiscard]] za::Vector<Item> pageReloadWidowmaker();
[[nodiscard]] za::Vector<Item> pageReloading();
[[nodiscard]] za::Vector<Item> pageRetroAll();
[[nodiscard]] za::Vector<Item> pageRetroOverride();
za::Vector<Item>               pageSaves();
[[nodiscard]] za::Vector<Item> pageSwimSettings();
[[nodiscard]] za::Vector<Item> pageTransparencyOptions();
za::Vector<Item>               pageWeaponEffects();
za::Vector<Item>               pageWeaponOffsets();
za::Vector<Item>               pageWeaponWeights();
za::Vector<Item>               pageWeaponsHub();
za::Vector<Item>               pageWofsEffects();
za::Vector<Item>               pageWofsFingers();
za::Vector<Item>               pageWofsFlashlight();
za::Vector<Item>               pageWofsHand();
za::Vector<Item>               pageWofsHolstered();
za::Vector<Item>               pageWofsScreen();
za::Vector<Item>               pageWofsSights();
za::Vector<Item>               pageWofsStock();
za::Vector<Item>               pageWofsTwoHanded();
extern int                     relightToolState;
[[nodiscard]] int              relightPageState();
extern int                     weaponOffsetsHand;
extern int                     weaponOffsetsHeldSlot;
extern int                     wofsAttachKind; // Weapon Offsets > Attachments: the kind edited (vr_attach.hpp)
extern int                     weaponOffsetsHolster;
extern int                     weaponOffsetsHotspot;
extern int                     weaponOffsetsHotspotManual;
extern int                     weaponOffsetsHotspotType;
extern int                     weaponOffsetsInherit;
extern unsigned                weaponOffsetsOwnership;
extern int                     weaponOffsetsManual;
extern int                     weaponOffsetsPreviewOwn;
extern bool                    weaponOffsetsSightFocus;
extern int                     weaponOffsetsSightFocusRow;
extern int                     weaponOffsetsSightVersion;
extern int                     weaponOffsetsSlot;
extern bool                    weaponOffsetsStale;
void                           weightPageShown(PageRef build);
[[nodiscard]] bool             weightPageStale(PageRef build);
// A weapon's or prop's own value (a vr_wofs_*_NN or vr_prop_*_NN stand-in: its default that slot's weapons.txt's or
// props.txt's), and Changed Settings' rows for every slot's changed values (each slot's pages built for it, its rows
// under a header per weapon or prop; `seen` the cvars listed already); after Reset This Page on a slot page, that page's
// slot rebuilt (a hotspot's type...). archive/ROUND25.md, "Reset This Page and changes on the weapon and prop pages".
[[nodiscard]] bool   slotValue(const cvar_t& var);
[[nodiscard]] bool   changedSetting(const cvar_t& var); // (vr_menu.cpp: a * by its label)
inline constexpr int rowCvarsMax = 4; // (the most settings one row changes: Ironwail's Menu and HUD Scale)
[[nodiscard]] int  rowCvars(const Item& item, cvar_t* (&out)[rowCvarsMax]); // (vr_menu.cpp: the settings a row changes)
[[nodiscard]] bool rowChanged(const Item& item); // (one of them changed: the row's * mark, Reset This Page's)
int                resetRow(const Item& item);   // (its changed settings back to their defaults: the count)
void               listSlotChanges(za::Vector<Item>& list, za::Vector<const cvar_t*>& seen);
void wofsRowCvars(int slot, za::Vector<cvar_t*>& out); // (vr_wofs_test: the stand-ins its pages' rows edit)
void slotPageReset(PageRef build);
void pinSlotPages(int weaponSlot); // (menu_vr pageresettest: the weapon pages built for that slot; -1: the hands' again)
[[nodiscard]] const char* weightReadout(int hand);
// (the Retro Textures pages' template, below)
[[nodiscard]] za::Vector<Item> retroCategoryItems(retro::Category c, void (*reset)());
[[nodiscard]] bool             resetAllIsArmed();

// Graphics > Retro Textures: a page for each kind (vr_menu_pages.inc).
template <retro::Category C>
void retroResetCategory()
{
    Cbuf_AddText(va("vr_retro_reset %s\n", retro::categoryKey(C)));
}

template <retro::Category C>
za::Vector<Item> pageRetroCategory()
{
    return retroCategoryItems(C, retroResetCategory<C>);
}

// A kind of text's font settings (vr_menu_pages.inc; vr_fontstyle.cpp's Surface): Menu > Fonts and Screens' pages.
[[nodiscard]] za::Vector<Item> fontRows(int surface);
template <int S>
za::Vector<Item> pageFontSurface()
{
    return fontRows(S);
}

#include "vr_menu_table.inc" // pages[], the pages by number

} // namespace menu_detail

using namespace ::menu_detail;
