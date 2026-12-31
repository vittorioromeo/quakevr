// vr_gearlights.hpp -- the light of the player's own gear, and the wrist gadget's side button that turns it down
// (archive/ROUND21.md, "The gadget's side button: gear lights"). The button on the gadget's lower edge (the inner one),
// pressed by the other hand's fingertip (vr_gadget_button; or the bindable vr_gear_lights_toggle), clicks and toggles
// vr_gear_lights: off, the lights the gadget's and the guns' ammo screens cast (which the stealth AI's light on the
// player counts: vr_stealth.cpp) and their glows fall to vr_gear_lights_dim, their faces (text, the hologram) to
// vr_gear_lights_screen_dim, for sneaking about in the dark. The flashlight keeps its own switch. The button's hit
// volume can be moved and sized (vr_gadget_button_x/y/z, vr_gadget_button_size) and shown (vr_debug_gadget_button); a
// press after one is ignored for vr_gadget_button_cooldown.

#pragma once
#include "vr_player_controls.hpp"

#include <glm/vec3.hpp>

namespace qvr::hands
{
struct State;
}

namespace qvr::gearlights
{

struct LightsTransient
{
    bool   pressing    = false; // the fingertip in the hit volume (a press is its arrival; it re-arms well out of it)
    double pressedAt   = -1.0;  // realtime of the last press that counted (vr_gadget_button_cooldown)
    float  level       = -1.f;  // the lights' eased level, 0 (dimmed) .. 1 (on); -1: not yet (starts where the cvar is)
    double easedAt     = -1.0;  // realtime it was eased last
    int    quick       = 0;     // presses in a row, each within vr_doom_light_gap of the last (opening Doom)
    double quickAt     = -1.0;  // realtime of the last of them
    float  lightBefore = 1.f;   // vr_gear_lights before the first of them
};
using State = player::State<GearLightsState, LightsTransient>;
[[nodiscard]] bool   usesArchivedSwitch();
[[nodiscard]] State& lights(); // part of this seat's view

void init(); // vr_gear_lights_toggle, vr_gear_lights_info

// VR_BeginFrame: the lights' level eased.
void frame();

// The view (VR_SetupViewEntities), once a frame, right after the gadget is placed: the button pressed by the other
// hand's fingertip, both as drawn this frame (`s`: the hands as the view draws them; after the move and the turn).
void viewFrame(const hands::State& s);

// The share of their light the gear's screens cast and glow with now (1 on .. vr_gear_lights_dim off, eased): their
// dynamic lights and their glows.
[[nodiscard]] float light();

// The share of their brightness the gear's screens' faces show now (1 on .. vr_gear_lights_screen_dim off, eased).
[[nodiscard]] float screen();

// Toggles the lights with the button's click and tick (`hand`: the hand that pressed it, or -1).
void toggle(int hand);

// The button's hit volume (world): its middle, the way its face points (the cut: only from its side) and its radius
// (units); false while the gadget isn't shown.
[[nodiscard]] bool button(glm::vec3& at, glm::vec3& out, float& radius);

// Where `hand`'s place (hands::State::pos) must be for its fingertip to be on the button, or `units` off its face
// (vr_mock_hand_to ... button [<units>]).
[[nodiscard]] bool buttonHandTarget(int hand, float units, glm::vec3& out);

// The fingertip of `hand` that presses the button (the drawn index fingertip, or the reach ahead of the hand; tuned by
// vr_gadget_fingertip_*): the touchscreen's too (vr_touch.cpp).
[[nodiscard]] glm::vec3 pressingFingertip(const hands::State& s, int hand);

// vr_debug_gadget_button: the button's hit volume (and with 2 the screen tap's zone and the tapping hand's striking
// volume) drawn this frame, as the view tests them (after the gadget is placed: `s` the hands as drawn).
void debugDraw(const hands::State& s);

} // namespace qvr::gearlights
