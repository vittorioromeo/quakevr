#pragma once
#include "vr_magmount.hpp"
#include "Zancle/Vocabulary/Span.hpp"

namespace view_detail
{
// The guns' loading ports (immersive reloading; docs/vr-port/RELOAD.md): where a round held in the other hand goes
// in, in the model's space (+x forward, +y left, +z up, frame 0; mirrored with the model in the off hand): the shotgun's
// under its receiver (polish_weapons.py loading_port: the opening's middle, a little below its frame). Sent to the server
// with each move (VrMove::loadPort -> .loadportpos, .offloadportpos), which loads a round held within the gun's radius
// of it (QC vr_reload.qc).
// Each moved by its gun's Load Point offsets and sized by its radius (Weapons > Reloading: vr_reload_port_<gun>_x/y/z,
// model units: +x forward, +y left, +z up; _radius, world units), tuned with vr_reload_show_ports.
struct LoadPort
{
    qvr::modelmeta::Id model;
    glm::vec3          point;
    cvar_t*            offset[3];
    cvar_t*            radius;
    bool               magazine; // a magazine's well (the pull's reach too); else a shell port
    bool  front = false; // a launcher's muzzle (front loaded: a round goes in butt first, back along the barrel)
    float depth = 0.f;   // and how far in a round slides (model units: view::loadPath)
    bool side = false; // a shell port on the gun's inner side (+y; mirrored in the off hand): its opening faces out there
};
[[nodiscard]] za::Span<const LoadPort> loadPorts();
// A point of v_revolver.mdl (its Body's frame) on its crane, the crane swung out `swing` degrees.
[[nodiscard]] glm::vec3 revolverCraneTurn(const glm::vec3& p, float swing);
// An attached magazine's shape (magazineBox): the box round its model's vertices (frame 0) in the gun's model space,
// along its length (from its seat to its middle: MagMount) and across it. Kept per model (models' slots: a game change,
// a model reload).
struct MagShape
{
    const qmodel_s* model{nullptr};
    glm::vec3       centre{0.f};
    glm::vec3 axis[3]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}}; // unit: along it (towards the seat), across, through
    float half[3]{0.f, 0.f, 0.f};
};
// Requires a table entry from magMountFor. Its model and bound are cached together.
[[nodiscard]] bool magazineShape(const qvr::MagMount& mount, MagShape& out);
} // namespace view_detail
