// vr_msgtokens.hpp -- a game message's tokens, resolved as it is shown: its flat-screen wording and the player's own keys.
//
// A message (a centre print, a map tip, a world text board, a view message: the tutorial's, ROUND25 "tutflat") may hold
//   - "{flat}": what comes before it is the headset's wording, what comes after it the flat screen's (no headset:
//     !vrActive()); without it the one text is both;
//   - "{key:<cvar>}": the key a key cvar names (vr_flat_key_grenade: G in a keycap, "{cap:G}"; a mouse button its icon
//     and words, "{btn:mouse4}Mouse 4": vr_ctrlicons.hpp); "{key:<command>}": the first key bound to a
//     command (+jump: SPACE; in flat play not one of the keys flat play reads itself, VR_FlatKeyOwned); none bound:
//     "[<what>: not bound]" (a flat key's Controls label, else the command).
//   - "{fg:button}", "{fg:catch}", "{fg:board}": the force grab's button as the player set it
//     (vr_forcegrab_button: the trigger or the grip) and how it catches, a tip's and a board's words; "{fg:aim}",
//     "{fg:Aim}": what aims it (vr_forcegrab_aim), "point at" or "turn your palm to";
//   - "{vronly}" first (a button's label, func_button's worldtext): a headset's thing. With a headset nothing; without
//     one (flat-screen play, or the headset's session over: "playing flat") the label is greyed ("{off}" put first:
//     worldtext::WorldText::greyed) and the server lets the player press the button no more (flatpress::refuses), nor
//     does a flat-screen hand reach for it. The hub's VR Calibration.
// Resolved on the client from its own binds (a client in a multiplayer game sees his), again whenever they change
// (signature()), so a rebind shows at once on what is up.
#pragma once

#include "Zancle/String/String.hpp"

namespace qvr::msgtokens
{

inline constexpr const char* vrOnlyToken = "{vronly}";
inline constexpr const char* offToken    = "{off}"; // a label greyed out: what it names can't be used now

// Whether `text` holds a token (nothing to resolve otherwise).
[[nodiscard]] bool has(const char* text);

// `text` as shown now: the mode's wording, every key token resolved.
[[nodiscard]] za::String expand(const char* text);

// The key to name for `command` in the current seat's binds, -1 none: the likeliest of those bound to it (`gamepad`: a
// gamepad's first), in flat play not one flat play reads itself (Left Ctrl, bound to +attack, crouches: VR_FlatKeyOwned).
[[nodiscard]] int boundKey(const char* command, bool gamepad);

// Key `key` as the texts name it (tutbinds: the tutorial's keys panels): a keyboard key's "{cap:W}", a mouse button's
// "{btn:mouse1}Left Click" (appended to `out`).
void keyText(za::String& out, int key);

// Changes whenever what expand() reads changes: the mode, a bind, a key cvar.
[[nodiscard]] unsigned signature();

// vr_msgtokens_test (Debug > Tests): its run, once the map's tips have come (a frame each).
void frame();
void test_f();

} // namespace qvr::msgtokens
