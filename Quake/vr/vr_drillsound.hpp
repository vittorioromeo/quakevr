#pragma once

// vr_drillsound.hpp -- the drill's motor and its bit's grind on a wall, played here (drillsound,
// docs/vr-port/archive/ROUND28.md "drillsound"; the recorded set: Misc/quakevr/make_drill_recorded.py,
// quakevr/sound/vr/drill/). For each running drill (yours in either hand, and in multiplayer every other player's, from
// his avatar's flags, heard where his drill is): layered loops on channels of their own -- the motor's idle and
// flat-out loops, crossfaded as the bit spins up and down (the trigger), their rates rising with it; one grind layer
// per material of the wall the bit bores (stone, metal, wood: the geomod material of the texture under the tip, its
// mark included; the server's metal flag wins), crossfaded as it changes; the load (how far the tip is pushed past the
// wall's face) bogs the motor down and drives the grind harder. The game (Quake/game/vr_chainsaw.cpp) plays the
// one-shots (the start, the bind, the stop) and the loop of the bit in a body. Tunables: Debug > Tunables > Weapons >
// Drill Sound (vr_drillsnd_*).

namespace qvr
{
class SeatStep;
class WorldStep;
} // namespace qvr

namespace qvr::drillsound
{

// The layers, one channel each (entity channels channelBase + hand * LayerCount + layer: none of the game's).
enum Layer : int
{
    Idle,
    Run,
    Stone,
    Metal,
    Wood,
    LayerCount
};
inline constexpr int channelBase = 1020;

// The hand (HAND_OFF 0, HAND_MAIN 1) a channel of the drill's layers is for, or -1: not one of them (vr_audio.cpp: your
// drill's layers play from its hand, as the weapon channels do).
[[nodiscard]] int channelHand(int entchannel);

// The map's load (vr_main.cpp's prepare list): the layers' sounds.
void prepare();
// Once a local player's view a frame, after its weapons are placed (vr_view.cpp, beside drill::viewFrame).
void step(const WorldStep& world); // the frame's, before the seats': a drill nobody drove last time falls silent
void frame(const SeatStep& own);
// ... and what they ask for set on the sound channels, once the frame's mix is done (VR_LoopSounds). The mix is posted
// before the screen is drawn, so what is set here is heard in the next one, as it was when frame() set it itself: that
// waited for the mix in every frame with a drill running (1.5 ms a frame in ad_tears on a Quest 3, 12 at the worst).
void soundFrame();

// How hard the wall loads player entity `ent`'s drill in `hand` (0 free .. 1 pushed deep: the motor bogs down with it).
[[nodiscard]] float loadOf(int ent, int hand);

// The tests' look (vr_drill_test sound): the current seat's `hand`'s drill's state now and the most since reset().
struct Probe
{
    float level[LayerCount]{}; // each layer's volume now (0..1, before the volumes)
    float motor{0.f};          // the motor's gate (0 silent .. 1 running)
    float spin{0.f};           // the bit's spin (0 idle .. 1 full)
    float load{0.f};           // the load (0 .. 1)
    int   surface{Stone};      // the wall's layer (Stone, Metal, Wood)
    float peakLevel[LayerCount]{};
    float peakLoad{0.f};
    int   playing{0};      // the layers with a channel now
    bool  mixer{false};    // a sound device (none: no layer ever gets a channel; the headless tests)
    int   remoteFrames{0}; // frames another player's drill had a layer up (multiplayer; never reset)
    int   remoteGrind{0};  // ... a grind layer
};
[[nodiscard]] Probe probe(int hand);
void                resetProbe();

} // namespace qvr::drillsound
