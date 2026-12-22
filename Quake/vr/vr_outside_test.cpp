// vr_outside_test: what guards the game from outside data and from entities that are gone: a number read from a message
// as an index, a name in a command's text, a number written to be read back; with a server, EntRef and PerEdict.
#ifndef QVR_NO_TESTS
    #include "vr_entref.hpp"
    #include "vr_svstatus.hpp"
    #include "vr_testkit.hpp"
    #include "vr_voice_wire.hpp"
    #include "cmd.h"
    #include "common.h"
    #include "host.h"
    #include "Zancle/Base/BitCast.hpp"

    #include <string.h>
    #include <stdlib.h>

namespace qvr::outside
{
namespace
{
using Tally = testkit::Tally;

constexpr const char* testName = "vr_outside_test";

void indexes(Tally& tally)
{
    const auto check = [&](bool ok, const char* why) { tally.check(ok, testName, why); };
    byte       bytes[]{4, 5, 255, 4, 0, 255, 255, 7};
    sizebuf_t  message{};
    message.data    = bytes;
    message.maxsize = message.cursize = sizeof(bytes);
    voicechat::WireRead read{message};
    int                 index = -5;
    check(MSG_TryIndex(1, 5, &index) && index == 4, "a byte under the limit");
    check(!MSG_TryIndex(1, 5, &index) && index == 4, "a byte at the limit refused, the index untouched");
    check(MSG_TryIndex(1, 256, &index) && index == 255, "the highest byte is 255, not -1");
    check(MSG_TryIndex(2, 5, &index) && index == 4, "a short under the limit");
    check(!MSG_TryIndex(2, 65535, &index) && index == 4, "a short past the limit refused, never negative");
    check(!msg_badread, "a refused index is no cut-off message");
    check(!MSG_TryIndex(2, 65536, &index) && index == 4, "a short cut off by the message's end refused");
    read.restore();
}

void names(Tally& tally)
{
    static constexpr struct
    {
        const char *name, *read;
    } cases[] = {{"e1m1", "e1m1"},
                 {"my map; quit", "my map; quit"},
                 {"a\nquit", "a quit"},
                 {"a\r\nquit", "a  quit"},
                 {"a\" ; quit \"", "a' ; quit '"},
                 {"a // b", "a // b"},
                 {"", ""},
                 {"\xc1\xe2", "\xc1\xe2"}};
    for (const auto& c : cases)
    {
        const char* const quoted = Cmd_Quote(c.name);
        int               quotes = 0;
        for (const char* p = quoted; *p; ++p)
        {
            quotes += *p == '"' ? 1 : 0;
        }
        Cmd_TokenizeString(va("map %s after", quoted));
        const bool whole = Cmd_Argc() == 3 && !strcmp(Cmd_Argv(1), c.read) && !strcmp(Cmd_Argv(2), "after");
        tally.check(whole && quotes == 2 && !strpbrk(quoted, "\r\n"), testName, va("the name %s is one word", c.read));
    }
    char longName[2000];
    memset(longName, 'x', sizeof(longName) - 1);
    longName[sizeof(longName) - 1] = 0;
    const char* const cut          = Cmd_Quote(longName);
    const za::SizeT   length       = strlen(cut);
    tally.check(length < 600 && cut[0] == '"' && cut[length - 1] == '"', testName, "a long name is cut, its quotes kept");
    const char* const first = Cmd_Quote("first");
    for (int i = 0; i < 6; ++i)
    {
        (void)Cmd_Quote("other");
    }
    tally.check(!strcmp(first, "\"first\""), testName, "seven names in one command");
}

[[nodiscard]] bool same(float a, float b)
{
    return ZA_BIT_CAST(unsigned int, a) == ZA_BIT_CAST(unsigned int, b);
}

void numbers(Tally& tally)
{
    const auto check = [&](bool ok, const char* why) { tally.check(ok, testName, why); };
    char       text[256];
    const auto written = [&](float v)
    {
        COM_ExactFloats(text, sizeof(text), &v, 1);
        return static_cast<const char*>(text);
    };
    check(!strcmp(written(0.5f), "0.500000") && !strcmp(written(100.f), "100.000000") &&
              !strcmp(written(-3.25f), "-3.250000") && !strcmp(written(0.1f), "0.100000"),
          "the plain ones as they were always written");
    static constexpr float odd[] =
        {0.f, -0.f, 3e-6f, 4e-7f, -1e-9f, 1.17549435e-38f, 1e-45f, 0.123456789f, 16777217.f, 3.4e38f, -3.4e38f};
    int bad = 0;
    for (const float v : odd)
    {
        const char* const t = written(v);
        bad += same(static_cast<float>(atof(t)), v) && !strpbrk(t, "eE") && strlen(t) < 64 ? 0 : 1;
    }
    check(!bad, "tiny, huge and long ones read back exactly, without an exponent");
    bad             = 0;
    unsigned int at = 12345u;
    for (int i = 0; i < 200000; ++i)
    {
        at            = at * 1664525u + 1013904223u;
        const float v = ZA_BIT_CAST(float, at);
        if (v != v || v - v != 0.f)
        {
            continue; // (not a number, an infinity)
        }
        bad += same(static_cast<float>(atof(written(v))), v) ? 0 : 1;
    }
    check(!bad, "200000 numbers of any bits read back exactly");
    const float three[] = {1e-40f, -0.123456789f, 4096.0625f};
    COM_ExactFloats(text, sizeof(text), three, 3);
    float back[3]{};
    char* p = text;
    for (float& f : back)
    {
        f = strtof(p, &p);
    }
    check(same(back[0], three[0]) && same(back[1], three[1]) && same(back[2], three[2]) && !*p, "a vector");
    COM_ExactFloats(text, 8, three, 3);
    check(strlen(text) < 8, "a short buffer is not run over");
}

void entities(Tally& tally)
{
    const auto      check = [&](bool ok, const char* why) { tally.check(ok, testName, why); };
    progs::ServerVm serverVm;
    edict_t* const  ent = ED_Alloc();
    const EntRef    ref{ent};
    PerEdict<int>   kept;
    kept.of(ent)  = 7;
    const int num = ref.number();
    check(ref.get() == ent && ref == EntRef{ent}, "the entity remembered");
    check(kept.of(ent) == 7 && kept.find(ent) && *kept.find(num) == 7, "its own kept state");
    check(!EntRef{} && !EntRef{nullptr} && !EntRef{EDICT_NUM(0)}, "none: no entity, the world");
    ED_Free(ent);
    check(!ref.get() && !kept.find(num), "removed: neither it nor its state");
    check(!EntRef{ent}, "a removed one is not remembered");
    ED_ClearEdict(ent); // (what ED_Alloc does with it for the next one: here at once, in the same moment)
    check(!ref.get() && !(ref == EntRef{ent}), "its number another's: not the one remembered");
    check(!kept.find(ent) && kept.of(ent) == 0, "nor is the state: begun afresh");
    check(EntRef{ent}.get() == ent, "the new one can be remembered");
    ED_Free(ent);
}
} // namespace

void test_f()
{
    Tally tally;
    indexes(tally);
    names(tally);
    numbers(tally);
    if (svstatus::local().active)
    {
        entities(tally);
    }
    else
    {
        Con_Printf("%s: no server: the entities' part left out\n", testName);
    }
    tally.verdict(testName);
}
} // namespace qvr::outside
#endif
