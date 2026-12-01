/*
This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

#ifndef Q_WINDOWS_H
#define Q_WINDOWS_H

// QVR (build speed, includes-1): <windows.h> for the files that call the Windows API, and only those: lean (no
// winsock, OLE, RPC, shell, multimedia or common dialogs: a file that needs one includes its header, e.g. <shellapi.h>,
// <mmsystem.h>, <objbase.h>) and without the min / max macros. Nothing on other platforms.

#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <windows.h>
#endif

#endif /* Q_WINDOWS_H */
