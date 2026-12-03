// vr_propose_defaults.hpp -- Save My Settings as Defaults (archive/ROUND22.md, "Proposing his settings as defaults"):
// every setting changed from its shipped default (its cvar's default, vr_defaults.cfg's vr_default included) written to
// a proposal file for the coordinator, quakevr/proposed_defaults/<date>_<time>.cfg: one line a setting,
//   name "value" // default "old", <menu path, or not in the menus>, archived|not archived[, personal?|debug?]
// sorted by area (the menus' pages; the weapon slots, vr_wofs_*; the held objects' slots, vr_prop_*; the rest by their
// names' prefix). Everything is written (debug settings too), the rows that look personal (calibration, comfort,
// height, handedness, the hands' angles, the body's measures, the menus' own) or debug (debug, test, show, dump,
// profile, trace, mock) tagged for the coordinator to filter. Nothing in the game changes: no default is set here.
// First the config and tunables.cfg are written as at quit (Host_WriteConfiguration; not under -noconfigwrite), so his
// changes survive a crash; a console line names both ("Saved your settings to disk: ironwail.cfg and tunables.cfg").
//
// From the console (vr_propose_defaults), Debug > Save My Settings as Defaults, and the menu's corner button (Save
// Default: at Menu Detail: Developer only; a second press within 3 seconds writes, the button then says "Saved N").
// The config's disk work runs on a job; the console's review file follows a few frames later (leftovers1203).

#pragma once

#include "Zancle/String/String.hpp"

namespace qvr::proposedefaults
{

void init(); // vr_propose_defaults

// The menu's corner button (its pages built ahead while armed): the settings saved to disk (on a job: the line saying
// so once done, vr_configsave.hpp), then the proposal file written (writeProposal).
[[nodiscard]] int write(za::String& path);
// Writes the proposal file (its path in `path`) and prints "Saved N settings for review: <path>". The settings written,
// -1 when the file could not be written.
[[nodiscard]] int writeProposal(za::String& path);
// vr_propose_defaults's review file, once the menu pages are built a little each frame (VR_HostFrameEnd) ...
void frame();
// ... or at once (quit, another save or config write: VR_ConfigSaveWait).
void finish();

} // namespace qvr::proposedefaults
