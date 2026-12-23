// vr_servertext.hpp -- the console text a server sends (svc_stufftext). NetQuake ran whatever came: a server a player
// joined could change his settings and binds or write files, and so could a demo's file. A server in another process
// and a demo may now run a short list only (allowedCommands, vr_servertext.cpp): what this game's server, its game code
// and the imported mods send. The settings among them (AD's fog and textures, Rogue's team colours) hold while he is on
// that server or the demo plays: his own values are kept, put back when he leaves (the demo ends) and written to his
// config meanwhile. Anything else is refused, said once for each command; a demo plays on without it.
//
// The game's own server (single player, a listen host's own seats): its text runs as before.

#pragma once

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

struct cvar_s;

namespace qvr::servertext
{

// A setting a remote server set: the player's own value meanwhile.
struct Kept
{
    cvar_s*     var;
    za::String  own;
    za::String  sent; // the server's (another now: he changed it since, and that one is his)
    const char* live; // the cvar's string while the config is written
};

// Whose text it is.
enum class From
{
    Server, // one in another process
    Demo
};

// What the remote server's (or the demo's) text did here (vr_serverrules.cpp's state holds it, beside that server's rules).
struct State
{
    za::Vector<Kept>       kept;
    za::Vector<za::String> told; // the commands refused on this server (in this demo), each said once
    bool                   swapped{false};
};

// A whole line from a remote server or a demo that is no server command: its allowed commands run, the others refused.
void fromRemote(State& state, From from, const char* text, za::SizeT length);

// Around the config's writing: the settings a remote server set written as the player's own.
void configWrite(State& state, bool begin);

// Left the server (CL_Disconnect), or the demo ended (CL_StopPlayback): his own settings back, what was refused forgotten.
void left(State& state);

void registerCommands();

} // namespace qvr::servertext
