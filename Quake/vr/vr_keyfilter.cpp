/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2005 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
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

// Local keyboard and controller pumping, shared by the host frame and modal UI.
#include "q_stdinc.h"
#include "sys.h"
#include "input.h"

#ifdef _WIN32
    #include "q_windows.h"
    #include "common.h"
    #include "host.h"
    #include "vid.h"
    #include "keys.h"
    #include "menu.h"
    #include "SDL_events.h"
    #include "SDL_scancode.h"

    #include "vr_device.hpp"
    #include "Zancle/Base/IntTypes.hpp"
    #include "Zancle/Math/MinMax.hpp"

namespace
{
struct KeyboardFilter
{
    HHOOK   handle{};
    za::U32 pending{};
    double  lastPump{}, maxGap{};
};
qvr::mem::Device<KeyboardFilter> keyboardFilter;

struct FilteredKey
{
    int          scan;
    SDL_Scancode sdl;
};
constexpr FilteredKey filteredKeys[] = {{0xE037, SDL_SCANCODE_PRINTSCREEN},
                                        {0x3A, SDL_SCANCODE_CAPSLOCK},
                                        {0x46, SDL_SCANCODE_SCROLLLOCK},
                                        {0xE045, SDL_SCANCODE_NUMLOCKCLEAR}};

static LRESULT CALLBACK KeyFilter(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode >= 0 && VID_HasMouseOrInputFocus())
    {
        const auto* p    = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        const int   scan = static_cast<int>(p->scanCode) | (p->flags & 1 ? 0xE000 : 0);
        za::U32     bit  = 1;
        for (const auto& key : filteredKeys)
        {
            if (scan != key.scan)
            {
                bit <<= 1;
                continue;
            }
            // A filtered press needs its release even if the menu opened in between.
            if (!(keyboardFilter.pending & bit) && key.sdl != SDL_SCANCODE_PRINTSCREEN && key_dest != key_game &&
                !M_WaitingForKeyBinding())
                break;
            const bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
            if (down)
                keyboardFilter.pending |= bit;
            else
                keyboardFilter.pending &= ~bit;
            SDL_Event ev{};
            ev.type                = down ? SDL_KEYDOWN : SDL_KEYUP;
            ev.key.state           = down ? SDL_PRESSED : SDL_RELEASED;
            ev.key.keysym.scancode = key.sdl;
            SDL_PushEvent(&ev);
            return 1;
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

} // namespace

// Longest interval between event pumps while the desktop hook was installed.
extern "C" void Sys_KeyFilterStats(qboolean* active, double* maxgap, qboolean reset)
{
    *active = keyboardFilter.handle != nullptr;
    *maxgap = keyboardFilter.maxGap;
    if (reset)
        keyboardFilter.maxGap = 0.0;
}

extern "C" void Sys_ActivateKeyFilter(qboolean active)
{
    if (isDedicated || (active != 0) == (keyboardFilter.handle != nullptr))
        return;

    if (keyboardFilter.handle)
    {
        UnhookWindowsHookEx(keyboardFilter.handle);
        keyboardFilter.handle  = nullptr;
        keyboardFilter.pending = 0;
    }
    else
    {
        keyboardFilter.handle   = SetWindowsHookExW(WH_KEYBOARD_LL, KeyFilter, GetModuleHandleW(nullptr), 0);
        keyboardFilter.lastPump = Sys_DoubleTime();
        if (!keyboardFilter.handle)
            Sys_Printf("Warning: SetWindowsHookExW failed (%lu)\n", GetLastError());
    }
}

#else
extern "C" void Sys_ActivateKeyFilter(qboolean)
{
}

extern "C" void Sys_KeyFilterStats(qboolean* active, double* maxgap, qboolean)
{
    *active = false;
    *maxgap = 0.0;
}

#endif

extern "C" void Sys_SendKeyEvents(void)
{
#ifdef _WIN32
    if (keyboardFilter.handle)
    {
        double now              = Sys_DoubleTime();
        keyboardFilter.maxGap   = za::max(keyboardFilter.maxGap, now - keyboardFilter.lastPump);
        keyboardFilter.lastPump = now;
    }
#endif
    IN_Commands(); // ericw -- allow joysticks to add keys so they can be used to confirm SCR_ModalMessage
    IN_SendKeyEvents();
}
