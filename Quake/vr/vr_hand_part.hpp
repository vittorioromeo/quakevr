#pragma once
namespace qvr::view
{
// The parts of a drawn hand (drawnHandSurface): what struck the gadget's screen, in the tap's messages.
enum class HandPart : unsigned char
{
    Hand, // the old models' hand (three spheres along it)
    Palm,
    Back, // the back of the hand
    Knuckles,
    Fingers,
    Fingertips,
    Thumb
};
} // namespace qvr::view
