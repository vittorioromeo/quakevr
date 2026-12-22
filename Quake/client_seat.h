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

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/

// client_seat.h -- QVR (includes-5): a splitscreen seat's own client state (client.h's seat types), alone
// for vr_seat.hpp's Seat, which embeds them, so that it needs none of client.h's headers.

#ifndef CLIENT_SEAT_H
#define CLIENT_SEAT_H

#include "q_types.h"
#include "vid_rect.h"
#include "vr/vr_impulsequeue.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define MAX_SPLITSEATS 4 // QVR: the seats there are (seat::maxSeats)

    typedef struct
    {
        int   destcolor[3];
        float percent; // 0-256
    } cshift_t;

    // cl_input
    typedef struct
    {
        int down[2]; // key nums holding it down
        int state;   // low bit is down state
    } kbutton_t;

    // QVR: splitscreen (docs/vr-port/SPLITSCREEN.md): the command buttons and the impulses are a seat's own (Ironwail's
    // in_forward, in_attack... globals). Their +commands and the move act on the current seat's (CL_SeatInput); C++
    // reaches them as seat::current().input (vr_seat.hpp).
    typedef struct seatinput_s
    {
        kbutton_t          mlook, klook;
        kbutton_t          left, right, forward, back;
        kbutton_t          lookup, lookdown, moveleft, moveright;
        kbutton_t          strafe, speed, use, jump, attack;
        kbutton_t          up, down;
        qvr_impulsequeue_t impulses; // (not sent yet: one goes with each move)
    } seatinput_t;

// QVR: splitscreen phase 3: a seat's view (view.c's globals and statics) and the window area it is drawn in. The view's
// and HUD's draws take the seat's (V_RenderView, SCR_UpdateScreen's 2D pass: the current seat's, passed down); a
// message or command that changes them (a hit's kick, v_cshift, a centre print, +showscores) the current seat's.
#define SEAT_PROBEGRID 8 // split11: seatview_t's probegrid, blocks a side
    typedef struct seatcomfort_s
    {
        double   fadeStart, fadeEnd;
        float    ceilingShare;
        qboolean shown, messageShown;
    } seatcomfort_t;

    typedef struct seatview_s
    {
        seatcomfort_t comfort;
        vec3_t        punchangles[2]; // cl.punchangle as the view saw it: 0 now, 1 before (johnfitz's v_punchangles)
        float         dmg_time, dmg_roll, dmg_pitch; // a hit's kick (V_ParseDamage)
        float         blend[4];                      // the screen's tint, rgba 0..1 (v_blend)
        cshift_t      contents;         // v_cshift's empty contents' tint (cshift_empty; the demo rewind keeps it)
        float         gunyaw, gunpitch; // CalcGunAngle's smoothing (its old statics)
        float         stepz;            // V_CalcRefdef's stair smoothing (its old static oldz)
        float         bob;   // V_CalcRefdef's walk bob this frame (units up; a flat body is posed without it: flatbob)
        float         liftz; // the view entity's height last frame (a lift's rise followed: VR_ViewLiftRise)
        vrect_t       rect;  // the window area this seat's view and HUD are drawn in: the whole window until
                             // the layouts (SPLITSCREEN.md phases 7, 11: SCR_SeatRect)
        vrect_t viewrect;    // the 3D view's part of it (scr_vrect: viewsize, the status bar's room)
        // phase 7: the seat's last drawn view (gl_screen.c SCR_DrawSeats; vr_seat_render_test reads them)
        int      drawnframes; // its tile drawn this many times
        vrect_t  drawnrect;   // the tile it was drawn in
        vec3_t   drawnorg;    // the view's origin then (r_refdef.vieworg)
        vec3_t   drawnright;  // ... and its right (vright): the seat's sound listener (snd_dma.c)
        byte     probe[4];    // scr_seatmarkers 2: its marker's pixel read back after the frame (rgb)
        unsigned probesum;    // ... and a checksum of the tile's middle (each tile a picture of its own)
        byte probegrid[SEAT_PROBEGRID * SEAT_PROBEGRID]; // split11: its view's picture in blocks (mean luminance; the flash test)
    } seatview_t;

    // QVR: splitscreen phase 3: a seat's HUD state (gl_screen.c's centre print, sbar.c's scores shown).
    typedef struct seathud_s
    {
        char     centerstring[1024]; // the centre print (scr_centerstring...)
        float    centertime_start;   // cl.time it began: the finale's slow printing
        float    centertime_off;     // seconds it has left
        int      center_lines, center_maxcols, erase_lines, erase_center;
        qboolean showscores; // +showscores held (sb_showscores)
    } seathud_t;

    // Phase 7 part 2: the shared effects (one particle pool, drawn in every tile; the world's sounds) fed once per
    // event. Each seat's client reads the same event (an explosion, a puff, a sound) when it is in that seat's sight:
    // the first seat this frame to feed it does, the others skip it (kind, key and the place rounded to a unit; key: an
    // entity's number for its trail, or 0). A seat not drawn feeds nothing; one seat drawn: always true, as before.
    enum
    {
        SEATFX_EXPLOSION,
        SEATFX_EXPLOSION2,
        SEATFX_BLOB,
        SEATFX_EFFECT,
        SEATFX_LAVA,
        SEATFX_TELEPORT,
        SEATFX_TRAIL,
        SEATFX_BRIGHTFIELD,
        SEATFX_DEBRIS,
        SEATFX_SOUND,
        SEATFX_VR
    };
    qboolean CL_SeatEffectFirst(int kind, int key, const float* org);

#ifdef __cplusplus
}
#endif

#endif /* CLIENT_SEAT_H */
