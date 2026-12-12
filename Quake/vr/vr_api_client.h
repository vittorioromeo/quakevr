/*
Copyright (C) 2020-2026 Vittorio Romeo and Quake VR contributors

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
*/

// vr_api_client.h -- vr_api.h's client hooks (includes12: vr_api.h by area; a file includes the areas it
// calls): client effects, view, console, screen, sound, menu.

#ifndef QVR_VR_API_CLIENT_H
#define QVR_VR_API_CLIENT_H

#include "vr_api_types.h"
#include "cfgtext.h" // the config's text in memory (VR_ConfigFileWrite, VR_ConfigWriteTables)

#ifdef __cplusplus
extern "C"
{
#endif

    // Client effects (r_part.c): Quake VR's particles in place of Quake's (nonzero if they took it).
    int VR_RunParticleEffect(const float* org, const float* dir, int color, int count); // impacts, blood (svc_particle)
    int VR_ParticleExplosion(const float* org);                                         // TE_EXPLOSION
    int VR_ParticleExplosion2(const float* org, int colorStart, int colorLength);       // TE_EXPLOSION2
    int VR_BlobExplosion(const float* org);                                             // TE_TAREXPLOSION
    int VR_LavaSplash(const float* org);                                                // TE_LAVASPLASH
    int VR_TeleportSplash(const float* org);                                            // TE_TELEPORT
    int VR_EntityTrail(
        int ent,
        int type); // CL_RocketTrail: rockets, lava balls, grenades, blood, scrag/knight/vore trails (R_RocketTrail's types)
    void VR_ProjectileWaterTrail(int ent); // CL_RelinkEntities: underwater bubble wake for nails, bolts, lasers, plasma

    // Client view (view.c): runs on the main thread, before the renderer.
    void VR_SetupViewEntities(void); // V_RenderView, before R_RenderView
    void VR_AddMpAvatars(void); // V_RenderView, after VR_SetupViewEntities: the other players' hands and weapons (vr_mpavatar.cpp)
    int  VR_BloodActive(void); // peripheral feedback; independent of screen tints
    void VR_BloodBind(void);   // uniforms 2..4 in viewblend/warpscale
    void VR_OnDamage(int armor,
                     int blood,
                     const float* from); // V_ParseDamage: a hit knocks the drawn hands, the controllers buzz (vr_painknock.cpp)
    void VR_FlatHitDraw(
        void); // SCR_UpdateScreen: flatscreen play's marks round the crosshair toward where hits came from (vr_flathit.cpp)
    void VR_CoopMarkersDraw(void); // the seat's 2D pass, flatscreen: the other players' markers over its view (vr_coopmarkers.cpp)
    void VR_PermanentLabelsDraw(void); // the seat's 2D pass, flatscreen: the toolgun's permanent entities' labels (vr_permanent.cpp)

    // Console (console.c).
    int VR_NotifyOnWrist(void); // Con_DrawNotify: nonzero to leave the notify lines to the wrist gadget's log
    int VR_GameLineOnWrist(
        const char* text,
        int length); // Con_DrawNotify: a server's line: nonzero to leave it to the hologram (vr_messages_hologram_only)
    int VR_ConsoleLogLine(const char* text, int length, int server); // Con_DrawNotify: nonzero to leave a line to the
                                                                     // console (vr_hud_console_log 0: not a game message)
    void VR_NotifyLogInfo(void); // vr_notify_info: prints the wrist gadget's log lines

    // Screen (gl_screen.c).
    const char* VR_ExpandMessageTokens(
        const char* text); // SCR_CenterPrint: the text with its {flat} wording and {key:} binds resolved
                           // (vr_msgtokens.cpp); `text` itself when it has none, else valid until the next call; a
                           // key's keycap marked by \1 and \2 round its label (vr_ctrlicons.hpp)
    void VR_DrawKeyCap2D(float x, float y, int columns, float alpha); // SCR_DrawCenterString: a keycap (vr_ctrlicons.cpp)
    void VR_DrawMarkedIcon2D(float x, float y, char code, float alpha); // SCR_DrawCenterString: a mouse button's icon
    void VR_GameCenterPrint(const char* str); // SCR_CenterPrint: a centre print, for the wrist gadget's hologram (vr_gadget.cpp)
    int VR_CenterPrintOnWrist(void); // SCR_CheckDrawCenterString: nonzero while that hologram shows it (not in view)
    int VR_CenterPrintInView(const char* text, float alpha); // SCR_CheckDrawCenterString: nonzero when the headset shows
                                                             // it on its head-following panel in the visor popup's style
                                                             // (vr_panel.cpp, vr_center_panel), not on the 2D canvas
    int VR_CenterPrintOnVisor(const char* text, float alpha); // SCR_CheckDrawCenterString: nonzero when flatscreen
                                                              // play's visor shows it in its popup (vr_visor.cpp)

    // Sound (cl_parse.c).
    int VR_GameSound(int entnum,
                     struct sfx_s* sfx); // CL_ParseStartSoundPacket: nonzero when the wrist gadget plays it instead (its notification)

    // Menu (menu.c).
    void        VR_Menu_Open(void); // Options (the merged Options: the VR menu's root page; menu.c M_Menu_Options_f)
    int         M_Options_IdOf(const char* id); // menu.c (menumerge): Ironwail's option "OPT_GAMMA"'s number, -1 none
    const char* M_Options_Name(int id);         // menu.c: its label in Ironwail's Options
    int M_Options_Value(int id, char* buf, int size, float* frac); // menu.c: its value as drawn: 0 text, 1 bar (*frac), 2 switch
    void     M_Options_Adjust(int id, int dir);                    // menu.c: left (-1) or right (+1) on it
    qboolean M_SetSliderValue(int   option,
                              float f); // menu.c: a bar's option set from where on the bar (0..1): the mouse's drag
    qboolean M_Options_Opens(int id);   // menu.c: it opens a screen or does something (enter: M_Options_Enter)
    void     M_Options_Enter(int id);   // menu.c: enter on it
    qboolean M_Options_Enabled(int id); // menu.c: it can be changed now (not a seat 2-4's machine setting...)
    int M_Options_Cvars(int      id,
                        cvar_t** out,
                        int max); // menu.c (ironwailrows): the settings its row changes, its own first (0: a screen, an action)
    void VR_Menu_OpenFromMain(int advanced); // the main menu's VR Settings (advanced: Advanced Settings) row: Back returns there
    void VR_NavJump(int state); // a jump to Ironwail's menu `state` (Levels: Play Custom Map, the corner's): Back from it returns here
    void VR_NavEntered(int state, int previous); // M_Menu_Maps_f: opened by a jump or by Back (kept), else from its own way in
    int  VR_NavBack(int state);                  // its Back: nonzero if it went back where the jump came from
    void VR_ScreenOpened(
        int state); // one of Ironwail's screens or the bind setup opening (m_state still its opener): Back returns there
    int VR_MenuMouseOnButtons(
        float x,
        float y); // M_Mousemove: the spot (menu x, y) on one of the corner's buttons (the menu's rows left alone)
    int VR_UpdatePanelFocus(
        float y); // the main menu's Right on a row (its middle, menu y): the keys to the Update highlights panel (0: not shown)
    void VR_StartTutorial(void); // the main menu's VR Tutorial, confirmed: as the Play page's Tutorial (its map's command queued)
    void VR_StartHub(void); // the main menu's VR Hub, confirmed: as the Play page's VR Hub (vr_campaign_hub: vrstart)
    void VR_OpenMapLibrary(void); // Single Player > Map Library: the map browser page (vr_menu_maps.inc)
    void VR_RunSetupNewGame(
        void); // Single Player > New Game: the Run Setup screen, its Start then M_NewGameStart (vr_menu_runsetup.inc)
    void VR_RunSetupLevel(
        const char* map); // the Levels list (menu.c): the Run Setup screen for that map, its Start then M_LevelStart
    void M_LevelStart(const char* map, int skill); // menu.c: a fresh start of a map (skill -1: left as it is: the map's
                                                   // own halls choose), the Run Setup screen's Start
    void M_NewGameStart(void); // menu.c: the new game itself (map start), the Run Setup screen's Start
    int VR_RunIronman(void); // the run's Ironman is on (vr_runsetup.cpp): no saving, the menus' Save greyed, no autosaves
    int VR_CoopPickSlot(const char* name,
                        const char* key,
                        int         islocal); // SV_CheckForNewClients: the slot a new player
                                              // takes (-1: the first free; the host's own: 0; vr_coopsave.cpp)
    void VR_CoopNoteLeave(
        int slot); // SV_DropClient (B15): a player leaving a coop game in progress: what he has kept for his return by name
    void VR_CoopRejoinParms(int         slot,
                            const char* name,
                            const char* key); // SV_ConnectClient, a new player: one back by
                                              // name and game key gets his level-start parms (a respawn's)
    void VR_CoopRejoinSpawn(int slot); // Host_Spawn_f, the parms in the globals: one back by name gets what he had when he left
    void VR_CoopLevelChangeParms(void); // SV_SaveSpawnparms (a level change): each leaver's level-start parms what he carries into it
    void VR_CoopNoteBots(
        void); // SV_SaveSpawnparms (MP bots): a coop game's bots at a level change: what each has kept by name, as a leaver's
    int VR_CoopBotParms(int slot, const char* name); // QC botcarryparms (FrikBot's BotConnect, after SetNewParms): a
                                                     // bot of that name kept so -> what it had in the parm globals (1)
    void VR_CoopForgetLeavers(void); // Host_ShutdownServer: the leavers' things forgotten (a new game or a load)
    int VR_ServerIntermission(void); // Host_Savegame_f: the server's QC is in its intermission (intermission_running; vr_progs.cpp)
    int VR_ArenaNoSave(void);           // in Arena Mode (vrarena): no saving of any kind
    int VR_RunIronmanRefusesSave(void); // Host_Savegame_f: 1 when Ironman refuses it (said on the console and the screen)
    void VR_Menu_Draw(void);            // M_Draw, m_vr
    // Several menu panels (vr_menu.cpp; MULTI_MENU.md): M_Draw draws the first panel's menu (the 2D layer's canvas) whichever
    // is focused, the others drawn into their own canvases (vr_panel.cpp, M_DrawPanel). Select: the instance to restore
    // (-1: none, the one drawn is the focused); Restore: nonzero when it switched back (the menu's bounds laid out again).
    int  VR_MenuDrawSelect(void);
    int  VR_MenuDrawRestore(int was);
    void VR_Menu_Key(int key, int repeat);      // M_Keydown, m_vr (repeat: the key's auto-repeat)
    void VR_Menu_Mousemove(float cx, float cy); // M_Mousemove, m_vr
    void VR_Menu_Char(int key);                 // M_Charinput, m_vr: a typed character (the Search page's box)
    // A list menu's filter panel (vr_menu_listfilter.inc; menufilter3): Load Autosave's and Play Custom Map's, the
    // settings pages' panel right of the list's scrollbar. The menu lists its rows again when the version changes:
    // Begin, then Add for each (nonzero: shown, as it matches or nothing is typed), the best match's id selected
    // (Best). Key: a menu key the panel takes first (NOTTAKEN, TAKEN, or a picked suggestion's id); Char: a typed
    // character (nonzero: taken); Mouse: nonzero over the panel.
    enum
    {
        VR_LISTFILTER_AUTOSAVES,
        VR_LISTFILTER_LEVELS,
        VR_LISTFILTER_COUNT,
        VR_LISTFILTER_NOTTAKEN = -1,
        VR_LISTFILTER_TAKEN    = -2
    };
    int         VR_MenuContentRight(void); // the centre area's right inside its edge (menu x): a list's rows end there
    int         VR_ListFilterVersion(int list);
    const char* VR_ListFilterText(int list); // what is typed ("": nothing)
    void        VR_ListFilterClear(int list);
    void        VR_ListFilterBegin(int list);
    int         VR_ListFilterAdd(int list, int id, const char* name, const char* detail);
    int         VR_ListFilterBest(int list);           // -1: no match
    void VR_ListFilterDraw(int list, float listRight); // listRight: the list's right edge, its scrollbar's (menu x)
    int  VR_ListFilterMouse(int list, float x, float y);
    int  VR_ListFilterKey(int list, int key);
    int  VR_ListFilterChar(int list, int key);
    int  VR_ListFilterPadKeyboard(void); // menufix1205: the list shown has the pad keyboard asked for (X) on its box
    int  M_Autosaves_Filterable(void);   // menu_autosaves.c: Load Autosave (not the death menu) has the panel
    int  M_Autosaves_ShownCount(void);   // its autosaves listed (the filter's), the selected one's index (-1: none)
    int  M_Autosaves_CursorIndex(void);
    int  M_Autosaves_CursorRow(void); // the selected row (its actions first), the rows in all (gemrev2 2.4)
    int  M_Autosaves_RowCount(void);
    int  M_Maps_ShownCount(void); // menu.c: Play Custom Map's levels listed, the selected one's name
    const char* M_Maps_CursorName(void);
    int         VR_Menu_TextEntry(void); // M_TextEntry, m_vr: a textmode_t (the Search page takes typing)
    // The Controller Bindings screen (vr_bindsetup.cpp, m_bindsetup). VR_BindSetup_Open: Options > Controller Bindings,
    // the VR menu's Controls, the main menu's Setup Bindings for a controller (the keyboard: Options > Controls).
    void VR_BindSetup_Open(void);
    void VR_BindSetup_Draw(void);
    void VR_BindSetup_Key(int key);
    void VR_BindSetup_Char(int key);
    int  VR_BindSetup_TextEntry(void); // the action list is open: typing searches it
    int  IN_GetGamepadSdlType(void);   // in_sdl.c: SDL's type of the gamepad in use (-1: none)
    int  IN_GamepadLastUsed(void);     // in_sdl.c: a gamepad connected and the device last used
    // The VR menu style's widgets (vr_menuui.cpp): nonzero if they drew it in place of Quake's.
    int VR_MenuDrawSlider(int x, int y, float range, float marker, const char* desc); // M_DrawSliderWithMarkers (marker < 0: none)
    void VR_MenuPanelInFront(void); // the death menu opening: the menu panel in front of the head (not where a hand left it)
    int  VR_MenuDrawCheckbox(int x, int y, int on); // M_DrawCheckbox: a switch
    void VR_MenuScrollbarState(int state,
                               int trackTop,
                               int trackBottom); // the next scrollbar thumb drawn (M_DrawTextBox, width 0): 1 hovered,
                                                 // 2 dragged; its track's top and bottom (menu y)
    int VR_MenuDrawTextBox(int x, int y, int width, int lines); // M_DrawTextBox: a panel
    int VR_MenuDrawHighlight(
        int cx,
        int cy); // M_DrawArrowCursor: the selected row's highlight; nonzero: no cursor (the corner's buttons have the selection)
    int VR_MenuDrawHighlightTo(
        int   cx,
        int   cy,
        float right); // as VR_MenuDrawHighlight, the bar ending at right (the level list's short of its scrollbar)
    int VR_MenuContinueCardFit(
        float       x,
        const char* title,
        const char* detail,
        float*      full,
        float* edge); // M_Main_Draw: where Continue's card from x would end whole, how far right it may go; 0: unstyled
    float VR_MenuDrawContinueCard(
        float       x,
        float       yc,
        const char* title,
        const char* detail,
        float       limit); // M_Main_Draw: Continue's save in a card right of its row (menulayout3), no further
                            // right than limit (the main menu's scrollbar); its right end, -1e9 where not drawn
                            // (Quake's own two lines then)
    void VR_MenuDrawBigHighlight(float x0,
                                 float x1,
                                 float yc,
                                 float half); // Menu Look: a big-letter menu's selected row's soft bar (vr_menu_big_hl)
    int VR_MenuWheelRows(int visible); // the rows a wheel notch scrolls a list with a scroll bar (vr_menu_wheel_scroll; 0: off)
    float VR_MenuFoldStep(float open, float target, float dt); // a fold's animation (vr_menu_fold_time): `open` (0 folded
                                                               // .. 1) after dt seconds towards target; the settings
                                                               // pages' sections and the main menu's (mainmenu3)
    float VR_MenuFoldFade(float open);    // a folding row's opacity at `open` (gone before it is half folded)
    float VR_MenuMainGap(void);           // Menu Look: the main menu's groups' gap over Quake's (vr_menu_main_gap)
    int   VR_MenuSectionHeaderSize(void); // splitmenu3: a settings page's section header's letters (pixels)
    void  VR_MenuDrawSectionHeader(int xc, int y, const char* title); // and one drawn, centred on xc, row y's bottom
    int   VR_MenuDrawButton(int x0, int x1, int y, int selected); // M_Confirm's buttons (x0..x1 across, the label's row
                                                                  // y): the VR menu style's; nonzero if drawn
    // The corner's buttons (vr_menuui.cpp): "Back to game" closing the menu from any page, which reopens
    // there; "Advanced Settings" and "Levels" jumping to those from any page.
    void VR_MenuDrawStatus(void);  // M_Draw, last: the status box (vr_menu_status) in the top right corner
    void VR_MenuDrawOverlay(void); // M_Draw, after the menu: the buttons
    // The flat screen's VR menu layout (vr_menuui.cpp, FlatPanel): the menu canvas in a panel of the window.
    int VR_MenuFlatViewport(int* x,
                            int* y,
                            int* w,
                            int* h); // GL_SetCanvas, Draw_SetClipRect, M_Mousemove: nonzero while it is shown, its rect
                                     // in the window's pixels (x, y its top left, from glx, gly's top)
    int VR_MenuFlatMouse(
        int screenx,
        int screeny); // M_Mousemove, first: the window's mouse seen; nonzero if it took the move (a corner of the panel dragged)
    void VR_MenuDrawFlatPanel(void); // M_Draw, before the page: the panel's background
    void VR_MenuDrawFlatFrame(
        void); // M_Draw, last: the panel's frame and corner handles, on the window (CANVAS_DEFAULT, out of the panel's viewport)
    // The menus' branding (vr_menubrand.cpp): the Quake VR banner at the panel's right edge, and their browns turned red.
    void VR_MenuDrawBannerColumn(
        void); // M_Draw, before the page: the VR menu style's banner, in the left column under the corner's buttons
    void VR_MenuDrawColumn(
        void); // M_Draw, before the page: the VR menu style's content column (menulayout3: a subtle panel round the menu's contents)
    void VR_MenuBrandPreload(
        void); // Host_Init, after Draw_Init: the menus' images (the banner, Ko-fi's logo) loaded, not at the first menu draw
    void VR_MenuDrawVersion(void); // M_Draw, before the page: "Quake VR: UNLEASHED - v1.0" / "by Vittorio Romeo" / a
                                   // "Support on Ko-fi" link, in a box in the bottom right corner (vr_menu_version)
    void VR_MenuRecolor(float* params); // Draw_SetMenuRecolor: the gui shader's MenuRecolor (vr_menu_recolor; x 0: off)
    void VR_HumStudioDraw2D(void); // SCR_UpdateScreen's 2D pass: the Texture Studio's skin view while it paints (vr_humstudio.cpp)
    int VR_WorldUiAttack(int pressed); // IN_AttackDown/Up: a map's menu panel at the view's middle takes the press as its click (vr_worldui.cpp; 1: eaten)
    int VR_WorldUiKey(int key, int down); // Key_Event in the game: the mouse wheel scrolls a map's menu panel at the
                                          // view's middle (vr_worldui.cpp; 1: eaten)
    int VR_WorldUiCapture(int key); // Key_Event in the game, a key going down: a map's keys panel's row waiting for a
                                    // key takes it (vr_worldui.cpp, tutbinds; 1: eaten, the game never sees it)
    int VR_WorldUiWaiting(void);    // 1: such a row waits for a key (Key_Event: no "is unbound" for the key it takes)
    int VR_ClientOnlyClass(const char* classname); // ED_LoadFromFile: a map entity only the client reads
                                                   // (func_vr_worldui): freed quietly, no spawn function
    int VR_HumStudioAttack(
        int pressed); // IN_AttackDown/Up: the Texture Studio's stroke while it paints (vr_humstudio.cpp; 1: eaten)
    int VR_MenuKey(int key,
                   int repeat); // M_Keydown: nonzero if the buttons took the key (a click on one, the sticks' selection on them)
    void VR_MenuBounds(int* left, int* top, int* width, int* height); // M_UpdateBounds: the menus laid out from the
                                                                      // canvas's bounds beside the corner's buttons
    void VR_MenuSavePositions(void); // Host_WriteConfigurationToFile: each VR page's selection and scroll into vr_menu_positions
    void VR_ConfigMergeOthers(const char* path); // Host_WriteConfigurationToFile, the game folder's config: another
                                                 // copy's changes in it kept (vr_cvars.cpp)
    void VR_ConfigNoteWrite(
        void); // Host_WriteConfigurationToFile, the game folder's config: its settings as just written (kept for VR_ConfigWritten)
    void VR_ConfigNoteLive(void); // ... and as they are once it is built (the test scene's swapped back), for VR_ConfigWritten
    void VR_ConfigWritten(const char* path); // and after writing it (in place: not after a failed write)
    // Host_WriteConfigurationToFile (leftovers1203; vr_configsave.cpp): a config's text in memory, then written whole
    // through a temporary file replacing the old in one step, at once or, during a Save Default, on a job (then
    // nonzero: on its way). Prints "Wrote <name>." (or why not) once written; frees `text`.
    cfgtext_t* VR_CfgTextNew(void);
    int        VR_ConfigFileWrite(cfgtext_t* text, const char* name, const char* path, int mainconfig);
    // Host_WriteConfiguration (quit), a game change (`review` 0: the review file left to its frames): a Save Default
    // under way finished now
    void VR_ConfigSaveWait(int review);
    int  VR_ConfigSaves(const struct cvar_s* var); // Cvar_WriteVariables, an archived cvar: nonzero if the config gets
                                                   // its line (a vr_ one only if changed from its default)
    void VR_ServerRulesConfigWrite(
        int begin); // around Cvar_WriteVariables: a remote server's rules written as the player's own (vr_serverrules.cpp)
    void VR_ServerRulesLeft(
        void); // CL_Disconnect: a remote server's rules no longer govern: the player's own back (vr_serverrules.cpp)
    void VR_ScenarioConfigWrite(
        int begin); // around Cvar_WriteVariables: a test scene's settings written as they were before it (vr_scenario.cpp)
    const struct cvar_s* VR_TunableFind(const char* name); // Cvar_VariableValue/String, a name not found: a tuning
                                                           // constant's stand-in (vr_tunables.inc), or NULL
    int VR_TunableSetVar(struct cvar_s* var,
                         const char*    value); // Cvar_SetQuick, a cvar never registered: nonzero if it is a tuning
                                                // constant's stand-in, now set (a Tunables page row; vr_tunables.cpp)
    int VR_TunablesWrite(void); // Host_WriteConfiguration: tunables.cfg, the tuning constants set off their defaults (a
                                // development build); 0 when a write failed
    int VR_TunableCommand(
        void); // Cmd_ExecuteString, an unknown name: a tuning constant typed bare ("vr_x 0.2" sets, "vr_x" shows); nonzero if it was one
    int  VR_IsTunable(const char* name); // Cvar_Set's miss: nonzero if name is a tuning constant (a development build)
    int  VR_TunableSetByName(const char* name, const char* value); // the game code's tune_set: nonzero if set
    void VR_TunableTabList(const char* partial); // BuildTabList: the tuning constants matching partial
    int  VR_RetiredCvar(const char* name); // Cmd_ExecuteString, an unknown name: nonzero if it is a removed Quake VR
                                           // setting (a config's stale line, ignored quietly)
    const char* VR_CvarAlias(const char* name); // Cvar_FindVar, a name not found: a renamed setting's new name
                                                // (vr_carry_throw_inherit: vr_throw_inherit), or NULL
    struct cvar_s* VR_CvarStandIn(
        const char* name); // Cvar_FindVar, a name not found nor renamed: a data table value's stand-in by its old cvar
                           // name (vr_wofs_<key>_NN, vr_prop_<key>_NN: quakevr/data/weapons.txt, props.txt), or NULL
    int VR_StandInSet(struct cvar_s* var,
                      const char*    value); // Cvar_SetQuick, a cvar never registered nor a tuning constant's:
                                             // nonzero if it is a data table value's stand-in, now set
    void VR_ConfigWriteTables(cfgtext_t* f); // Cvar_WriteVariables, last: the data tables' values changed from their data
                                             // files (`vr_wofs_<key>_NN "value"`, `vr_prop_<key>_NN "value"` lines)
    int VR_MenuReopen(void);       // M_ToggleMenu_f, opening: nonzero if it reopened the page left
    int VR_MenuToggleCloses(void); // M_ToggleMenu_f, in a menu: nonzero if it closes from this page at once (VR
                                   // Calibration waiting on Body Calibration's page), not to the main menu first
    int VR_MenuRunsGame(void); // Host_ServerFrame: nonzero if a single player game runs on under the menu (live preview)
    int VR_RuntimeMenuPause(
        void); // Host_ServerFrame, SV_RunClients: nonzero while the runtime's menu pauses a single player game (vr_xr_unfocused_pause)
    int VR_RagtoolHolds(void); // Host_ServerFrame: nonzero while the ragdoll tool is paused (vr_ragtool.cpp; its single steps run)
    int VR_RagtoolView(float* origin,
                       float* angles); // V_CalcRefdef: the ragdoll tool's orbit camera set over the view (nonzero: set)
    void VR_FlatViewDrop(
        float* vieworg,
        const float* viewangles); // V_CalcRefdef: a flatscreen player holding his crouch sees from lower (vr_flatplay.cpp),
                                  // and from wherever vr_flat_cam_fwd / vr_flat_cam_up / vr_flat_cam_side put his eye
                                  // -- forward, up and the view's own right, in the frame of the view being drawn; the
                                  // crosshair's ray that every aiming measurement of the mode uses is taken from this
                                  // same view (flatplay::crosshairRay), so the gun and the crosshair move with it. His
                                  // origin, his collision box and his body are not touched. Outside the mode the view is left as it was
    void VR_FlatDeathView(float* vieworg,
                          float* viewangles); // V_CalcRefdef: dead, the view in the ragdoll's head as the headset's
                                              // (vr_death_view 2, Vomit Mode; flatscreen play only)
    void VR_FlatOrbitView(float* vieworg, float* viewangles); // V_CalcRefdef: vr_flat_orbit, the view off him looking
                                                              // back at his own pose (flatscreen play only)
    float VR_FlatPitchClamp(
        float pitch); // CL_AccumulateCmd, once the frame's looking has all landed in cl.viewangles: the flatscreen look's
                      // window, vr_flat_pitch_up / vr_flat_pitch_down (vr_flatplay.cpp); outside the mode the angle comes
                      // back as it was, so plain play and a headset are bounded by cl_maxpitch / cl_minpitch alone
    int VR_RagtoolKey(int key, int down); // Key_Event in the game: nonzero if the ragdoll tool took the key
    int VR_ArenaCardsKey(
        int key,
        int down); // Key_Event in the game: nonzero if the Survival Arena's perk cards took the key (1 .. their count)
    void VR_RagtoolOverlay(void); // V_RenderView, after R_RenderView: the debug lines over a flat view while the ragdoll tool runs
    int VR_ImGuiEvent(const void* sdlEvent,
                      int quakeKey); // IN_SendKeyEvents, each SDL event first: nonzero when a flat-screen tool's ImGui
                                     // took it (vr_imgui.cpp; the game skips it). quakeKey: a key event's game key (-1
                                     // none): one bound to a tool's toggle (vr_armourstudio_window) is the game's too
    int VR_ImGuiTextMode(void); // Key_TextEntry in the game: -1 no tool's ImGui; else a textmode_t (SDL's text input on
                                // while a tool is open: ImGui's fields get typed chars)
    void VR_ImGuiRender(void); // GL_EndRendering, before the swap: the flat-screen tools' ImGui windows drawn (vr_imgui.cpp)
    int VR_RigStudioView(float* origin,
                         float* angles); // V_CalcRefdef: the Rig Studio's camera over the view (nonzero: set; vr_rigstudio.cpp)
    int VR_RigStudioHolds(void); // Host_ServerFrame: nonzero while the Rig Studio holds the game still (its scene frozen)
    int VR_WeaponStudioView(
        float* origin,
        float* angles); // V_CalcRefdef: the Weapon Studio's camera flown out of his eyes over the view, while its
                        // window is open (nonzero: set; vr_weaponstudio.cpp). While its camera is `off` -- the default,
                        // and what its Close and its reset leave -- the view is left exactly where the engine put it
    // The main menu's lettering as a font (vr_bigfont.cpp): its letters cut from id's menu pictures in the pak, rows of
    // text 24 pixels high whose small capitals end on row 15.
    int VR_BigFont_CanDraw(const char* text);            // M_Main_Draw: nonzero if every letter of `text` is there
    int VR_BigFont_Draw(int x, int y, const char* text); // M_Main_Draw: draws it (its cell's top at y); returns its width
    float VR_BigFont_DrawScaled(
        int   x,
        int   y,
        float scale,
        const char* text); // as VR_BigFont_Draw, `scale` times the size (the main menu's rows closer than 15); its width
    float VR_BigFont_WidthScaled(float scale,
                                 const char* text); // M_Main_Draw: the width VR_BigFont_DrawScaled would draw it (nothing drawn)
    int VR_BigFont_DrawPicture(int         x,
                               int         y,
                               const char* name); // M_DrawRowsPic: the picture of menu rows `name` in the Menu > Fonts
                                                  // style, placed as Draw_Pic would; 0: not drawn (draw it as it is)
    // The 2D font restyled (vr_fontstyle.cpp; Menu > Fonts): upscaled 4x and drawn smooth, outlined and shadowed.
    int VR_FontStyle_CleanGlyph(int num, byte* cell); // Draw_LoadPics: conchars' character num (8 x 8, rows of 8) without
                                                      // its stray texels (dark ones touching none); how many cleared
    void VR_FontStyle_Rebuild(void); // Draw_LoadPics: conchars (char_texture_data) and the text box restyled again
    gltexture_t* VR_FontStyle_Chars(gltexture_t* conchars); // the restyled font to draw for char_texture `conchars`, or NULL (draw it)
    int VR_FontStyle_CharCell(gltexture_t* font,
                              int          num,
                              float*       s,
                              float*       t,
                              float*       size,
                              float* grow); // character num in it: s, t, size (texture coordinates of the square to
                                            // draw), grow (the quad that much bigger round the glyph each side, over
                                            // its size); 1: its outline and shadow, 3: with an outline of its own
    qpic_t* VR_FontStyle_Pic(const char* name,
                             qpic_t*     pic); // M_DrawTextBox: the restyled piece `name` (gfx/box_*.lmp), or `pic`

#ifdef __cplusplus
}
#endif

#endif // QVR_VR_API_CLIENT_H
