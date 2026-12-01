// QVR: the credits screen at the official campaign's end (the 2021 re-release's menu_credits).
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

static int m_credits_cursor;
static void M_Credits_Draw (void)
{
    const char *title = Cvar_VariableValue("vr_campaign") == 3 ? "Dimension of the Past" :
        Cvar_VariableValue("vr_campaign") == 4 ? "Dimension of the Machine" :
        Cvar_VariableValue("vr_campaign") == 5 ? "Dawn of the Machine" : "Quake";
    M_PrintWhite ((320 - (int)strlen(title) * 8) / 2, 28, title);
    M_Print (96, 52, "Campaign complete");
    M_PrintWhite (72, 80, "Quake: id Software");
    if (Cvar_VariableValue("vr_campaign") >= 3)
        M_PrintWhite (48, 96, "Expansion: MachineGames");
    M_PrintWhite (32, 120, "Quake VR: Vittorio Romeo");
    M_Print (80, 152, "Official Campaigns");
    M_Print (80, 168, "Main Menu");
    M_DrawCharacter (64, 152 + 16 * m_credits_cursor, 12 + ((int)(realtime * 4) & 1));
}
static void M_Credits_Key (int key)
{
    switch (key)
    {
    case K_ESCAPE: case K_BBUTTON: case K_MOUSE2: case K_MOUSE4:
        M_Menu_Main_f (); break;
    case K_UPARROW: case K_DOWNARROW: case K_MWHEELUP: case K_MWHEELDOWN:
        m_credits_cursor ^= 1; S_LocalSound ("misc/menu1.wav"); break;
    case K_ENTER: case K_KP_ENTER: case K_ABUTTON: case K_MOUSE1:
        if (m_credits_cursor == 0) Cbuf_AddText ("vr_campaign_menu\n");
        else M_Menu_Main_f ();
        break;
    }
}
