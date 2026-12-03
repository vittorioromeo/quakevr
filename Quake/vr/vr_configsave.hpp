// vr_configsave.hpp -- the config's and tunables.cfg's disk writes (leftovers1203): each file's text built in memory on
// the main thread (cfgtext.h: Host_WriteConfigurationToFile; vr_tunables.cpp), then written whole through a temporary
// file that replaces the old one in one step (a full disk, a failed write or a crash never leaves half a file). At once
// (quit, a game change, writeconfig), or for a Save Default (the menu's corner button, vr_propose_defaults) on a job:
// its ~7 ms of disk work off the main thread (savelag, ROUND26). The job's results are taken on the main thread: each
// frame (poll), or at once (wait: quit, a game change, any other write of the config, a reader of the files), and only
// then printed ("Wrote ironwail.cfg.") and the config's tracking told (VR_ConfigWritten). The files' bytes are the same
// as fprintf wrote them (text mode).

#pragma once

#include "Zancle/String/String.hpp"

namespace qvr::configsave
{

enum class Outcome
{
    Written,
    NotOpened,  // the temporary file couldn't be made
    NotWritten, // written short, or not put in place (the old file kept)
    Removed,    // (a file to remove: it was there)
    Absent,     // (... it wasn't)
};

[[nodiscard]] inline bool succeeded(Outcome o)
{
    return o == Outcome::Written || o == Outcome::Removed || o == Outcome::Absent;
}

// A file to write whole (or remove), and what to do on the main thread once that's done.
struct File
{
    za::String path;          // where (written through <path>.tmp)
    za::String name;          // as the messages name it
    za::String text;          // the whole file
    bool       remove{false}; // removed instead, if it is there
    int        count{0};      // the writer's own (the config: 1 for the game folder's; tunables.cfg: its constants)
    Outcome    outcome{Outcome::Written};
    void (*report)(const File& f){nullptr}; // on the main thread, once done: its message, its writer's state
};

// Written now (its report called; true: it succeeded), or, while a Save Default gathers its files (saveSoon), on that
// save's job (true: on its way).
bool write(File f);

// Save Default: the config and tunables.cfg as quit writes them (Host_WriteConfiguration: built now), their disk work
// on a job; `done(ok)` on the main thread once both are on disk (ok), or not (a write failed, -noconfigwrite, the
// config not loaded). A save still under way is finished first.
void saveSoon(void (*done)(bool ok));

void               poll();    // each frame (VR_HostFrameEnd): a finished save's results taken
void               wait();    // a save under way finished now and its results taken
[[nodiscard]] bool pending(); // a save's job not yet taken

} // namespace qvr::configsave
