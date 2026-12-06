// vr_flatfeet.hpp -- flatfeet: the drawn feet against the floor under them (vr_feet_floor, vr_flat_feet_test).
#pragma once

namespace qvr::flatfeet
{

// A body's feet, per side (0 the body's left, 1 its right), world z: the lowest point of the foot as drawn, the floor
// under it, and the posed ankle less its height over the sole.
struct Feet
{
    float sole[2]{0.f, 0.f};
    float floor[2]{0.f, 0.f};
    float ankleSole[2]{0.f, 0.f};
    bool  found[2]{false, false}; // ownFeet: the foot's vertices found (else its sole is the posed one)
    float ahead[2]{0.f, 0.f}; // ownFeet: the lowest vertex along the foot from the ankle, a share of the ankle to the toe
};

// This seat's own body as last posed (its lowest foot vertex, skinned as drawn). False: no body with legs posed.
[[nodiscard]] bool ownFeet(Feet& out);
// Player `player`'s body as this seat posed it this frame (its posed soles). False: not posed.
[[nodiscard]] bool otherFeet(int player, Feet& out);
// The lower foot's height over its floor (below 0: sunk in it).
[[nodiscard]] float gap(const Feet& f);

void init(); // vr_feet_floor, vr_flat_feet_test
void testFrame();
void seatDrawn(int seat); // seat `seat`'s view just drawn (gl_screen.c's seat pass: VR_FlatFeetSeatDrawn)

} // namespace qvr::flatfeet
