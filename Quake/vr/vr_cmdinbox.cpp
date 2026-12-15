// One append-only command stream per process, spanning map changes and reconnects.
#include "vr_mptest_hosted.hpp"
#include "vr_process.hpp"
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "strl_fn.h"
#include "Zancle/Base/Memchr.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include <stdio.h>

namespace qvr::mptest
{
namespace
{
// The inbox (-cmdinbox): its path and how far it was read.
struct Inbox
{
    char path[MAX_OSPATH]{};
    long offset{0};
    bool on{false};
    bool skipping{false}; // (in a line longer than the read: dropped up to its end, mpreview D8)
};
mem::Process<Inbox> inbox;

} // namespace

[[nodiscard]] long long wallMs() // epoch milliseconds: compared across processes (za::Clock::now's epoch is unspecified)
{
    return za::Clock::nowUnixNanoseconds() / 1'000'000; // (system_clock's, truncated as duration_cast did)
}

void initInbox()
{
    const int i = COM_CheckParm("-cmdinbox");
    if (i && i + 1 < com_argc)
    {
        q_strlcpy(inbox.path, com_argv[i + 1], sizeof(inbox.path));
        inbox.on = true; // (from its start: the harness makes it empty before the game starts, then writes at once)
    }
}

// The new whole lines of the inbox, to the command buffer.
void pollInbox()
{
    if (!inbox.on)
    {
        return;
    }
    FILE* f = fopen(inbox.path, "rb");
    if (!f)
    {
        return;
    }
    char buf[4096];
    if (fseek(f, inbox.offset, SEEK_SET) == 0)
    {
        const za::SizeT got = fread(buf, 1, sizeof(buf) - 1, f);
        if (inbox.skipping)
        {
            // (the rest of a too-long line: dropped up to its newline, the lines after it read from the next frame)
            const void*     nl   = ZA_MEMCHR(buf, '\n', got);
            const za::SizeT drop = nl ? static_cast<za::SizeT>(static_cast<const char*>(nl) - buf) + 1 : got;
            inbox.offset += static_cast<long>(drop);
            inbox.skipping = nl == nullptr;
            fclose(f);
            return;
        }
        za::SizeT end = got;
        while (end > 0 && buf[end - 1] != '\n')
        {
            end--; // (a line still being written waits for the next frame)
        }
        if (end == 0 && got == sizeof(buf) - 1)
        {
            // A line longer than the read would stall the inbox for good: dropped, with a word (mpreview D8).
            Con_Printf("vr_mptest: an inbox line longer than %d bytes dropped\n", static_cast<int>(sizeof(buf) - 1));
            inbox.offset += static_cast<long>(got);
            inbox.skipping = true;
        }
        if (end > 0)
        {
            buf[end] = 0;
            Cbuf_AddText(buf);
            inbox.offset += static_cast<long>(end);
        }
    }
    fclose(f);
}

} // namespace qvr::mptest
