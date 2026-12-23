// vr_servertext.cpp -- see vr_servertext.hpp.

#include "vr_servertext.hpp"
#include "vr_serverrules.hpp"
#include "q_types.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cvar_type.h"
#include "cmd.h"
#include "console.h"
#include "vr_testkit.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::servertext
{
namespace
{

// What a command's arguments must be.
enum class Args
{
    Numbers,
    Name,        // a skybox's: no way out of its folder
    SoundVolume, // a sound's name, then a number
    Filter       // a texture filter's name
};

struct Allowed
{
    const char* name;
    Args        args;
    int         least, most; // how many arguments
    const char* setting;     // the setting it changes, the player's own kept (nullptr: none)
};

// What the server (host_cmd.c, sv_main.c), the game code and the mods' (Quake/game: every stuffcmd) send, less what has
// its own messages (`//st`, `vr_toolact_reply`: server commands, cmd.c src_server). A new stuffcmd needs its line here.
// clang-format off
constexpr Allowed allowedCommands[] = {
    {"reconnect",         Args::Numbers,     0, 0, nullptr},             // a map change
    {"disconnect",        Args::Numbers,     0, 0, nullptr},             // Rogue's team play: sent away
    {"bf",                Args::Numbers,     0, 0, nullptr},             // the pickup flash: every game
    {"v_cshift",          Args::Numbers,     4, 4, nullptr},             // AD's and Copper's tints
    {"fog",               Args::Numbers,     1, 8, nullptr},             // AD (a map's own extra numbers after), Honey
    {"sky",               Args::Name,        1, 1, nullptr},             // AD's trigger_skybox
    {"playvol",           Args::SoundVolume, 2, 2, nullptr},             // a disarm's sting
    {"vr_comfort_fade",   Args::Numbers,     0, 0, nullptr},             // MG3's Chthon
    {"noclip",            Args::Numbers,     0, 0, nullptr},             // Honey's end: goes back to that server
    {"color",             Args::Numbers,     1, 1, "_cl_color"},         // Rogue's team play
    {"teamplay",          Args::Numbers,     1, 1, "teamplay"},          // ... for its status bar
    {"r_skyfog",          Args::Numbers,     1, 1, "r_skyfog"},          // AD, Copper
    {"r_wateralpha",      Args::Numbers,     1, 1, "r_wateralpha"},      // AD
    {"gl_texturemode",    Args::Filter,      1, 1, "gl_texturemode"},    // AD
    {"r_part_rain",       Args::Numbers,     1, 1, "r_part_rain"},       // AD (other engines': none here)
    {"cl_particles_rain", Args::Numbers,     1, 1, "cl_particles_rain"}, // AD (as above)
    {"cl_particles_snow", Args::Numbers,     1, 1, "cl_particles_snow"}, // AD (as above)
    {"v_iyaw_level",      Args::Numbers,     1, 1, "v_iyaw_level"},      // Honey's end camera
    {"v_iroll_level",     Args::Numbers,     1, 1, "v_iroll_level"},
    {"v_ipitch_level",    Args::Numbers,     1, 1, "v_ipitch_level"},
};
// clang-format on

constexpr za::SizeT nameMost   = 64; // a skybox's or sound's name
constexpr za::SizeT toldMost   = 32; // refused commands told apart (a hostile server's names have no end)
constexpr za::SizeT shownChars = 80; // of a refused command, in the console

[[nodiscard]] bool plainName(const char* s)
{
    const za::SizeT n = ZA_STRLEN(s);
    if (n == 0 || n >= nameMost || s[0] == '/' || ZA_STRSTR(s, ".."))
    {
        return false;
    }
    for (za::SizeT i = 0; i < n; i++)
    {
        const char c      = s[i];
        const bool letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        if (!letter && !(c >= '0' && c <= '9') && c != '_' && c != '-' && c != '.' && c != '/')
        {
            return false;
        }
    }
    return true;
}

// The allowed command the tokens (Cmd_Argv) are, or nullptr.
[[nodiscard]] const Allowed* allowedNow()
{
    const int args = Cmd_Argc() - 1;
    for (const Allowed& a : allowedCommands)
    {
        if (q_strcasecmp(Cmd_Argv(0), a.name) != 0)
        {
            continue;
        }
        if (args < a.least || args > a.most)
        {
            return nullptr;
        }
        for (int i = 1; i <= args; i++)
        {
            const char* s = Cmd_Argv(i);
            const bool good = a.args == Args::Filter
                                  ? !ZA_STRCMP(s, "GL_LINEAR_MIPMAP_LINEAR") || !ZA_STRCMP(s, "GL_NEAREST_MIPMAP_LINEAR")
                              : a.args == Args::Name || (a.args == Args::SoundVolume && i == 1)
                                  ? plainName(s)
                                  : serverrules::isFiniteNumber(s);
            if (!good)
            {
                return nullptr;
            }
        }
        return &a;
    }
    return nullptr;
}

// A setting's value from the server, the player's own kept.
void keepOwn(State& state, cvar_t* var, const char* value)
{
    for (Kept& k : state.kept)
    {
        if (k.var == var)
        {
            if (k.sent != var->string)
            {
                k.own = var->string; // (he changed it since the server's last)
            }
            k.sent = value;
            return;
        }
    }
    state.kept.pushBack(Kept{var, za::String{var->string}, za::String{value}, nullptr});
}

void run(State& state, const Allowed& a)
{
    if (cvar_t* var = a.setting ? Cvar_FindVar(a.setting) : nullptr)
    {
        char value[64];
        if (!ZA_STRCMP(a.setting, "_cl_color"))
        {
            const int c = q_min(Q_atoi(Cmd_Argv(1)) & 15, 13); // (Host_Color_f's)
            q_snprintf(value, sizeof(value), "%i", c * 17);
        }
        else
        {
            q_strlcpy(value, Cmd_Argv(1), sizeof(value));
        }
        keepOwn(state, var, value);
        if (ZA_STRCMP(a.setting, a.name) == 0)
        {
            Cvar_SetQuick(var, value);
            return;
        }
    }
    else if (a.setting)
    {
        return; // (another engine's)
    }
    // Written again from the words checked, so that the console reads nothing else in it.
    char line[512];
    q_strlcpy(line, a.name, sizeof(line));
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        q_strlcat(line, " \"", sizeof(line));
        q_strlcat(line, Cmd_Argv(i), sizeof(line));
        q_strlcat(line, "\"", sizeof(line));
    }
    Cbuf_AddText(line);
    Cbuf_AddText("\n");
}

void refuse(State& state, From from, const char* command)
{
    for (const za::String& t : state.told)
    {
        if (!q_strcasecmp(t.cStr(), Cmd_Argv(0)))
        {
            return;
        }
    }
    if (state.told.size() >= toldMost)
    {
        return;
    }
    state.told.pushBack(za::String{Cmd_Argv(0)});
    Con_Printf(from == From::Demo ? "The demo has \"%.*s\": not a command a demo may run in your game, left out\n"
                                  : "The server sent \"%.*s\": not a command a server may run in your game, ignored\n",
               static_cast<int>(shownChars),
               command);
}

// One line of a remote server's (or a demo's) text, split at its `;`s as the console does (Cbuf_Execute): each command,
// its words in Cmd_Argv, to `each`.
template <class F>
void forEachCommand(const char* text, za::SizeT length, F&& each)
{
    char      command[1024];
    za::SizeT n      = 0;
    bool      quoted = false;
    for (za::SizeT i = 0; i <= length; i++)
    {
        const char c   = i < length ? text[i] : '\n';
        const bool end = c == '\n' || c == '\0' || (c == ';' && !quoted) ||
                         (!quoted && c == '/' && i + 1 < length && text[i + 1] == '/');
        if (!end)
        {
            quoted = c == '"' ? !quoted : quoted;
            if (n + 1 < sizeof(command) && (n > 0 || c > ' '))
            {
                command[n++] = c;
            }
            continue;
        }
        command[n] = '\0';
        n          = 0;
        Cmd_TokenizeString(command);
        if (Cmd_Argc() > 0)
        {
            each(command);
        }
        if (c != ';')
        {
            return; // (the line's end, or a comment to it)
        }
    }
}

// vr_servertext_test: which lines a remote server or a demo may run, and which of their commands. No server: only checked.
void test_f()
{
    struct Case
    {
        const char* text;
        const char* allowed; // the commands allowed, a space after each
    };
    static constexpr Case cases[] = {
        {"bf\n", "bf "},
        {"reconnect\n", "reconnect "},
        {"v_cshift 0 200 0 80\n", "v_cshift "},
        {"v_cshift  12   0  0  0\n", "v_cshift "},
        {"fog 0.05 0.3 0.3 0.4\n", "fog "},
        {"fog 0.05 0.3 0.3 0.4 1 0 8192\n", "fog "},
        {"r_skyfog 0.5\n", "r_skyfog "},
        {"sky ad_night-1\n", "sky "},
        {"gl_texturemode GL_NEAREST_MIPMAP_LINEAR\n", "gl_texturemode "},
        {"playvol vr/disarm_sting.wav 0.7\n", "playvol "},
        {"color 4\n", "color "},
        {"teamplay 4\n", "teamplay "},
        {"bf; v_cshift 1 2 3 4;r_wateralpha 0.5\n", "bf v_cshift r_wateralpha "},
        {"bf; unbindall; bf\n", "bf bf "},
        {"bf // quit\n", "bf "},
        {"\n", ""},
        {"unbindall\n", ""},
        {"quit\n", ""},
        {"bind w \"say hi\"\n", ""},
        {"vr_enabled 0\n", ""},
        {"condump x\n", ""},
        {"exec evil.cfg\n", ""},
        {"alias bf quit\n", ""},
        {"\"bf;quit\"\n", ""},
        {"bf 1\n", ""},
        {"v_cshift 1 2 3\n", ""},
        {"v_cshift 1 2 3 $x\n", ""},
        {"fog nan\n", ""},
        {"r_skyfog \"0;quit\"\n", ""},
        {"sky ../../x\n", ""},
        {"sky c:x\n", ""},
        {"sky /x\n", ""},
        {"gl_texturemode x\n", ""},
        {"playvol ../x.wav 1\n", ""},
        {"playvol a.wav 1 b.wav 1\n", ""},
    };
    testkit::Tally tally;
    for (const Case& c : cases)
    {
        char got[128] = "";
        forEachCommand(c.text,
                       ZA_STRLEN(c.text),
                       [&got](const char*)
        {
            if (const Allowed* a = allowedNow())
            {
                q_strlcat(got, a->name, sizeof(got));
                q_strlcat(got, " ", sizeof(got));
            }
        });
        tally.check(!ZA_STRCMP(got, c.allowed), c.text, got[0] ? got : "nothing allowed");
    }
    tally.verdict("vr_servertext_test");
}

} // namespace

void configWrite(State& state, bool begin)
{
    if (begin == state.swapped)
    {
        return;
    }
    for (Kept& k : state.kept)
    {
        if (begin)
        {
            k.live = k.var->string;
            if (k.sent == k.var->string)
            {
                k.var->string = k.own.cStr();
            }
        }
        else
        {
            k.var->string = k.live;
        }
    }
    state.swapped = begin;
}

void left(State& state)
{
    for (const Kept& k : state.kept)
    {
        if (k.sent == k.var->string)
        {
            Cvar_SetQuick(k.var, k.own.cStr());
        }
    }
    state.kept.clear();
    state.told.clear();
}

void fromRemote(State& state, From from, const char* text, za::SizeT length)
{
    forEachCommand(text,
                   length,
                   [&state, from](const char* command)
    {
        if (const Allowed* a = allowedNow())
        {
            run(state, *a);
        }
        else
        {
            refuse(state, from, command);
        }
    });
}

void registerCommands()
{
    Cmd_AddCommand("vr_servertext_test", test_f);
}

} // namespace qvr::servertext
