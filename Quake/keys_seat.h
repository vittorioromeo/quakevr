#if defined(__cplusplus) && (defined(QVR_SHARED_TU) || defined(QVR_SERVER_TU)) // QVR BEGIN: compilation boundary
    #error "Unavailable in this module"
#endif // QVR END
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

// keys_seat.h -- QVR (includes-5): a splitscreen seat's keys (keys.h's seatkeys_t, keydest_t), alone for
// vr_seat.hpp's Seat, which embeds them.

#ifndef KEYS_SEAT_H
    #define KEYS_SEAT_H

    #include "q_types.h"

    #ifdef __cplusplus
extern "C"
{
    #endif

    #define MAX_KEYS 256

    typedef enum
    {
        key_game,
        key_console,
        key_message,
        key_menu
    } keydest_t;

    // QVR: splitscreen (docs/vr-port/SPLITSCREEN.md, phase 2): the keys held, the bindings and the device state a
    // player has his own of (Ironwail's keydown[], keybindings[], joy_altmodifier_pressed, the gyro button, the mouse's
    // motion): a seat's. Key_Event acts on the current seat's; a device's events make its seat current first (in_sdl.c:
    // the keyboard and mouse are seat 0's, each game controller its seat's), and the commands its binds queue run as
    // that seat (cmd.c's seat markers). C++: seat::current().keys (vr_seat.hpp).
    typedef struct seatkeys_s
    {
        qboolean down[MAX_KEYS];     // held (was keydown[])
        char*    bindings[MAX_KEYS]; // what each key runs (was keybindings[]); seat 0's are the config's
        qboolean altmodifier;        // +altmodifier held: K_x_BTN turns into K_x_BTN_ALT (was joy_altmodifier_pressed)
        qboolean gyrobutton;         // +gyroaction held (was in_sdl.c's gyro_button_pressed)
        int      mouse_dx, mouse_dy; // the mouse's motion since the last move (only seat 0 has the mouse)
    } seatkeys_t;

    #ifdef __cplusplus
}
    #endif

#endif /* KEYS_SEAT_H */
