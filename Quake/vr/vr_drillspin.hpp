#pragma once

// vr_drillspin.hpp -- the drill's spiral bit turning (drillfeel, docs/vr-port/archive/ROUND28.md "drillfeel"): yours in either
// hand, and every other player's, as drawn. It spins up and runs down with the motor's sound (vr_drillsnd_spinup,
// _spindown), turns at vr_drill_spin_rate, slower as the wall loads it (drillsound::loadOf, vr_drill_spin_load), and
// comes to rest where its still frame has it. Its right-handed spiral turns clockwise seen from behind: the way it
// bites. Drawn as the two of the model's spin frames (a whole turn, 15 degrees apart: models_src/drill/export_mdl.py)
// it is between, blended (ViewEntity::poseFrame, VR_AliasPoseOverride): smooth at any frame rate.

namespace qvr::view
{
struct ViewEntity;
}

namespace qvr::drillspin
{

// `ve`, player entity `ent`'s weapon in `hand` as placed this frame, its weapon's `flags`: a drill is drawn with its
// bit turned (its frame set too, the nearer one: what the other players are sent). Any other weapon is left alone. Once
// a view of him: his bit turns once a client frame, however many splitscreen seats draw it.
void pose(int ent, int hand, int flags, view::ViewEntity& ve);

// The tests' look (vr_drill_test spin): the bit's turn (degrees, 0..360) and its speed (degrees a second) now, and
// since the last reset: the most it turned in a frame, how far it turned in all, the frames it was drawn turning, its
// least speed with its trigger held once spun up (the load's).
struct Probe
{
    float turn{0.f};
    float speed{0.f};
    float mostStep{0.f};
    float turned{0.f};
    int   frames{0};
    float slowest{1e9f};
};
[[nodiscard]] Probe probe(int ent, int hand);
void                resetProbe(int ent, int hand);

} // namespace qvr::drillspin
