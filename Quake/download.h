/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.
*/

#ifndef DOWNLOAD_H
#define DOWNLOAD_H

// One HTTP transfer, on libcurl (host_cmd.c; quakedef.h's, includes-1).

#include "q_defs.h"
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
    #include <SDL2/SDL_atomic.h>
#else
    #include "SDL_atomic.h"
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    /* One HTTP transfer (host_cmd.c's Download, on libcurl): the add-on list and installer, and the VR map index
       (Quake/vr/vr_mapindex.cpp). write_fn/write_data are fwrite's shape; abort, when given, is checked between the
       poll cycles. Download returns whether it got a 200; `response` and `error` say what happened instead. */
    typedef struct download_s
    {
        const char** headers;
        int          num_headers;

        size_t (*write_fn)(void* buffer, size_t size, size_t nmemb, void* stream);
        void* write_data;

        /* QVR: for text (a page, a list), not 0: it is asked for gzipped and write_fn gets it unpacked, at most this
           many bytes (more: the download fails); a server that sends it plain is fine. 0, the default, for files: not
           asked for, nothing unpacked (vr/iw/filelist_downloadgzip.c). */
        size_t gzip_max;

        SDL_atomic_t* abort;
        int           response;
        const char*   error;

        /* QVR: when given, each response header line ("ETag: ...\r\n"), as libcurl's CURLOPT_HEADERFUNCTION has it
           (the Slipseer fetch's ETag, Last-Modified and Retry-After: vr/vr_slipseer.cpp). */
        size_t (*header_fn)(char* buffer, size_t size, size_t nitems, void* userdata);
        void* header_data;

        /* QVR: when set, no connection to a local address (Download_LocalHost's: loopback, private / LAN, link-local),
           each address the name resolved to checked as it is connected to (a redirect's too); `refused_local` then says
           one was refused (the VR map library: vr/vr_slipseer.cpp, vr/vr_mapinstall.cpp). */
        qboolean refuse_local;
        qboolean refused_local;
        qboolean refused_offhost; // QVR: (B24, tests) -loopbackonly refused a connection off this machine
    } download_t;

    qboolean Download(const char* url, download_t* download);
    qboolean Download_OffhostRefused(const char* url); // QVR: (syncfix2) -loopbackonly would refuse `url`
    /* QVR: `host` (a host name or an IPv4 / IPv6 address, without brackets) is a local address: "localhost" (or a name
       under it), 0/8, 127/8, 10/8, 172.16/12, 192.168/16, 169.254/16, ::, ::1, fc00::/7, fe80::/10, or an IPv4-mapped
       IPv6 one of those. A name is not resolved here (Download's refuse_local checks what it resolves to). */
    qboolean Download_LocalHost(const char* host);
    /* A thread that is still inside Download at shutdown (cancelled, but held by a blocking lookup): libcurl's global
       state is kept for it (one more curl_global_init: NET_Shutdown's curl_global_cleanup then frees nothing). */
    void Download_KeepGlobalState(void);

#ifdef __cplusplus
}
#endif
#endif /* DOWNLOAD_H */
