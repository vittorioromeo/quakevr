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

// vr_api.h -- the interface between the engine and the Quake VR module (Quake/vr/, C++): the hooks
// every QuakeSpasm-lineage engine shares (host, filesystem, protocol, server, QuakeC, physics,
// menu). Engine code calls into VR only through these and vr_api_render.h, at call sites marked
// "QVR"; porting the module to another engine means placing the same calls (docs/vr-port/PORTING.md).
// The renderer's hooks, which each engine's renderer needs its own way, are in vr_api_render.h.

#ifndef QVR_VR_API_H
#define QVR_VR_API_H

// QVR (includes12): by area, vr_api_<area>.h (Misc/quakevr/includes/split_vr_api.py); a file includes the
// areas it calls, this header all of them.
#include "vr_api_core.h"    // liquids, the VR protocol's flags and network version
#include "vr_api_host.h"    // host lifetime, pacing, lockstep, LAN servers, slow motion, frame cap, console
#include "vr_api_runtime.h" // build info, start-up timing and trace, screenshots, jobs, loose files, flat-screen views, images, GL programs' cache, the loading panel
#include "vr_api_fs.h"      // filesystem, GL safe mode, run logs, diagnostics
#if !defined(__cplusplus) || (!defined(QVR_CLIENT_TU) && !defined(QVR_SHARED_TU))
    #include "vr_api_progs.h" // server QuakeC, the edict index, saves
#endif
#include "vr_api_proto.h" // protocol, snapshots, model identities, broadcasts
#include "vr_api_phys.h"  // server physics, hulls, body contacts, hit models
#if !defined(__cplusplus) || (!defined(QVR_SERVER_TU) && !defined(QVR_SHARED_TU))
    #include "vr_api_client.h" // client effects, view, console, screen, sound, menu
#endif
#include "vr_api_content.h" // limits, spatial audio, campaigns, continue and autosaves, music

#endif // QVR_VR_API_H
