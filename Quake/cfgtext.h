/*
This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

#ifndef CFGTEXT_H
#define CFGTEXT_H

// QVR (leftovers1203): the config's text built in memory by its writers (Key_WriteBindings, Cvar_WriteVariables, the
// seats' lines, the data tables' lines: Host_WriteConfigurationToFile), then written to disk whole, at once or on a job
// (Save Default: vr/vr_configsave.cpp). The lines as fprintf wrote them (the file in text mode: the same bytes on disk).

#include "q_defs.h"

#ifdef __cplusplus
extern "C"
{
#endif

    struct cfgtext_s;
    typedef struct cfgtext_s cfgtext_t;

    void CfgText_Printf(cfgtext_t* t, const char* format, ...) FUNC_PRINTF(2, 3);

#ifdef __cplusplus
}
#endif

#endif /* CFGTEXT_H */
