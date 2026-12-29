/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2010-2011 O. Sezer <sezero@users.sourceforge.net>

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

// GetWavinfo from snd_mem.c, with a per-call chunk cursor. No mixer or sample cache required.
#include "vr_wav.h"
#include "q_types.h"
#include "console.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"

namespace
{
[[nodiscard]] int le16(const unsigned char* p)
{
    return p[0] | (p[1] << 8);
}

[[nodiscard]] int le32(const unsigned char* p)
{
    return static_cast<int>(static_cast<za::U32>(le16(p)) | (static_cast<za::U32>(le16(p + 2)) << 16));
}

struct Chunks
{
    const unsigned char* next;
    const unsigned char* end;
    int                  length{};

    // Return the payload and advance past the even-byte padding, if present.
    [[nodiscard]] const unsigned char* find(const char* id)
    {
        while (end - next >= 8)
        {
            const unsigned char* header  = next;
            const unsigned char* payload = header + 8;
            length                       = le32(header + 4);
            if (length < 0 || length > end - payload)
            {
                Con_DPrintf2("bad \"%.4s\" chunk length (%d)\n", reinterpret_cast<const char*>(header), length);
                return nullptr;
            }
            next = payload + length;
            if ((length & 1) && next != end)
                ++next;
            if (!ZA_MEMCMP(header, id, 4))
                return payload;
        }
        return nullptr;
    }
};
} // namespace

extern "C" wavinfo_t GetWavinfo(const char* name, const unsigned char* wav, int wavlength)
{
    wavinfo_t info{};
    if (!wav || wavlength < 0)
        return info;
    Chunks      chunks{wav, wav + wavlength};
    const auto* riff = chunks.find("RIFF");
    if (!riff || chunks.length < 4 || ZA_MEMCMP(riff, "WAVE", 4))
    {
        Con_Printf("%s missing RIFF/WAVE chunks\n", name);
        return info;
    }
    // Preserve Quake's chunk ordering rules. A cue can follow the data.
    const auto* first = riff + 4;
    chunks.next       = first;
    const auto* fmt   = chunks.find("fmt ");
    if (!fmt || chunks.length < 16)
    {
        Con_Warning("%s has a missing or bad fmt chunk\n", name);
        return info;
    }
    if (le16(fmt) != WAV_FORMAT_PCM)
    {
        Con_Printf("%s is not Microsoft PCM format\n", name);
        return info;
    }
    info.channels  = le16(fmt + 2);
    info.rate      = le32(fmt + 4);
    const int bits = le16(fmt + 14);
    if (bits != 8 && bits != 16)
        return info;
    info.width     = bits / 8;
    info.loopstart = -1;
    chunks.next    = first;
    if (const auto* cue = chunks.find("cue "))
    {
        if (chunks.length < 28)
            Con_Warning("%s has a bad cue chunk\n", name);
        else
        {
            info.loopstart = le32(cue + 24);
            if (const auto* list = chunks.find("LIST"))
            {
                if (chunks.length < 24)
                    Con_Warning("%s has a bad LIST chunk\n", name);
                else if (!ZA_MEMCMP(list + 20, "mark", 4))
                {
                    // Cool Edit's loop length marker.
                    const int length = le32(list + 16);
                    if (info.loopstart >= 0 && length >= 0 && length <= wavlength - info.loopstart)
                        info.samples = info.loopstart + length;
                    else
                        Con_Warning("%s has a bad loop length\n", name);
                }
            }
        }
    }
    chunks.next      = first;
    const auto* data = chunks.find("data");
    if (!data)
    {
        Con_Printf("%s is missing data chunk\n", name);
        info.samples   = 0;
        info.loopstart = -1;
        return info;
    }
    const int samples = chunks.length / info.width;
    if (info.samples > samples)
        Con_Warning("%s has a bad loop length\n", name);
    if (info.samples <= 0 || info.samples > samples)
        info.samples = samples;
    if (info.loopstart >= info.samples || info.loopstart < -1)
    {
        Con_Warning("%s has a bad loop start\n", name);
        info.loopstart = -1;
        info.samples   = samples;
    }
    info.dataofs = static_cast<int>(data - wav);
    return info;
}
