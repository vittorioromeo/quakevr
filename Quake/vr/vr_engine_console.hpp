// vr_engine_console.hpp -- engine symbols of the console, commands, keys and the scoreboard (console.c, cmd.c, cvar.c,
// keys.c, sbar.c, common.c) that no engine header declares (vr_engine.hpp's list, split so that a VR file includes only
// the part it uses; docs/vr-port/PORTING.md).

#pragma once

#include "q_defs.h"
#if !defined(QVR_SERVER_TU) && !defined(QVR_SHARED_TU)
    #include "keys.h"
#endif

extern "C"
{
    int         Cmd_AliasCount(void);   // cmd.c
    int         Cmd_CommandCount(void); // cmd.c
    extern char com_gamenames[];        // common.c
#if !defined(QVR_SERVER_TU) && !defined(QVR_SHARED_TU)
    int          Con_NotifyLine(int          age,
                                const char** text,
                                int*         length,
                                double*      seconds,
                                int*         server); // console.c: a notify line (the wrist gadget's log)
    int          Cvar_Count(void);                    // cvar.c
    void         Sbar_SortFrags(void);       // sbar.c: the scoreboard's order (the wrist gadget's scoreboard page)
    extern int   fragsort[];                 // sbar.c: its slots, by frags (Sbar_SortFrags)
    extern int   scoreboardlines;            // sbar.c: how many
    int          Sbar_ColorForMap(int m);    // sbar.c: a shirt or trousers colour's palette index
    void         Key_Console(int key);       // keys.c: a key in the console's line (the VR Console page)
    void         Char_Console(int key);      // keys.c: a letter typed into it
    extern char* con_text;                   // console.c: the console's text (the VR Console page)
    extern int   con_current, con_linewidth; // console.c
    extern char  key_tabpartial[MAXCMDLINE]; // console.c: Tab completion's partial word
#endif
}
