// vr_engine_sound.hpp -- engine symbols of sound and music (snd_dma.c, bgmusic.c) that no engine header declares
// (vr_engine.hpp's list, split so that a VR file includes only the part it uses; docs/vr-port/PORTING.md).

#pragma once

#include "q_types.h"
#include "q_defs.h"

extern "C"
{
    int           S_KnownSfxCount(void);                // snd_dma.c (vr_limits)
    int           S_KnownSfxMax(void);                  // snd_dma.c
    int           S_KnownSfxSlots(void);                // snd_dma.c: the slots in use (soundmix)
    struct sfx_s* S_KnownSfxAt(int i);                  // snd_dma.c: one (a forgotten one's name empty)
    void          S_SfxMemory(int* loaded, int* bytes); // snd_dma.c (vr_snd_bench)
    void          S_FlushSfxNamed(qboolean (*match)(
        const char* name)); // snd_dma.c: the matching sounds' samples freed, loaded again as they next play (vr_voice)
    void          BGM_Pause(void);               // bgmusic.c (bgmusic.h: the runtime's menu pausing the game)
    void          BGM_Resume(void);              // bgmusic.c
    qboolean      BGM_TrackAvailable(int track); // bgmusic.c: whether that track would play (vr_progs.cpp)
}
