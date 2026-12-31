// savedata.h -- the save being written (host_cmd.c's save thread, pr_edict.c's writers): split from progs.h
// (includes-4), which declares savedata_t, so that SDL_atomic.h reaches only these files.
#ifndef QUAKE_SAVEDATA_H
#define QUAKE_SAVEDATA_H

#include "SDL_atomic.h"
#include "q_defs.h"
#include "q_filefwd.h" // QVR (includes-8): FILE without <stdio.h>
#include "q_limits.h"
#include "progs.h"

#ifdef __cplusplus
extern "C"
{
#endif

    struct savedata_s
    {
        FILE*        file;
        SDL_atomic_t abort; // < 0 = error, > 0 = aborted by user
        char         path[MAX_OSPATH];
        char         temp[MAX_OSPATH]; // QVR: the file being written, beside `path`: it replaces it once whole
        char         comment[SAVEGAME_COMMENT_LENGTH + 1];
        char         mapname[64];
        double       time;
        float        spawn_parms[NUM_SPAWN_PARMS];
        int          skill;
        int          numknownstrings;
        const char** knownstrings;
        int          num_edicts;
        // QVR BEGIN: was every edict whole: each one's blocks that aren't all zero (vr/iw/pr_edict_savepack.c)
        struct savededict_s* edicts; // num_edicts, after the masks
        uint64_t*            masks;  // which blocks of each edict are kept: maskwords an edict
        int                  maskwords;
        int                  fieldbytes; // an edict's fields (entvars_t and the game's after it)
        int                  tablesize;  // (bytes: the masks and the edicts)
        byte*                blocks;     // in the buffer
        edict_t*             edict;      // in the buffer: the room for one, unpacked (SaveData_UnpackEdict)
        // QVR END
        float*       globals;
        const char*  lightstyles[MAX_LIGHTSTYLES];
        int          nummodels;          // QVR: the model precache list (sv.model_precache[1..]), for the load's
        const char*  models[MAX_MODELS]; // .modelindex values (VR_ReadSaveInfo)
        int          numsounds; // QVR: the sound precache list (sv.sound_precache[1..]): the late ones precached
        const char*  sounds[MAX_SOUNDS]; // again at the load (a monster spawned mid-game: VR_ReadSaveInfo)
        unsigned int progscrc;           // QVR: the progs' CRC (qcvm->crc)
        char vrcontext[8192]; // QVR: what the game is played as (VR_SaveContext: the campaign, the map package, titles;
                              // the run's line, up to 1024, and its settings', up to 6000)
        const char* vrbrushes; // QVR: the runtime brushes' lines (VR_SaveBrushLines; valid until the next fill)
        const char* vrdecals;  // QVR: the permanent decals' lines (VR_SaveDecalLines; valid until the next fill)
        int         vrformat;  // QVR: selected at capture before the save thread runs
        const char* vrcoop;    // QVR: per-player records (VR_SaveCoopLines, valid until the next fill)
        const char* vrwet;     // QVR: the wet things' lines (VR_SaveWetLines; valid until the next fill)
        const char* vrpermanent; // QVR: the map's permanent entities' lines (VR_SavePermanentLines; valid until the next fill)
        const char* vrfx; // QVR: the grass's, moss's and cobwebs' marks' lines (VR_SaveFxLines; valid until the next fill)
        byte* buffer;
        int   buffersize;
    };

#ifdef __cplusplus
}
#endif

#endif /* QUAKE_SAVEDATA_H */
