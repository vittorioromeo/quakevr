/*
This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

#ifndef Q_WINSOCK_H
#define Q_WINSOCK_H

// QVR (build speed, includes-8): Winsock 2 on top of the lean <windows.h> of q_windows.h. <winsock2.h> on its own
// includes the whole of <windows.h> (OLE, RPC, shell, multimedia...): ~290 ms a parse against ~145 ms this way.
// A file that includes curl.h on Windows includes this first (curl.h includes <winsock2.h> itself). Nothing on other
// platforms.

#ifdef _WIN32
    #include "q_windows.h"
    #include <winsock2.h>
    #include <ws2tcpip.h>
#endif

#endif /* Q_WINSOCK_H */
