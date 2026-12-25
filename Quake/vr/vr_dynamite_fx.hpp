// vr_dynamite_fx.hpp -- the client effects on the two carried and thrown props.
#pragma once
#include <glm/vec3.hpp>

namespace qvr::dynamite
{
// End of the unburnt portion on the drawn model, without the cosmetic spring.
[[nodiscard]] bool referenceTip(int number, glm::vec3& tip);
// Classic explosion events carry a position only. Match a recently drawn prop for cosmetic scaling.
[[nodiscard]] float blastScale(const glm::vec3& at);
[[nodiscard]] bool  soundEntity(int entnum); // a sound's entity is a lit fuse's (its hiss: a loop)
void                frame();                 // once per seat, after carried models follow the hands
void                drawOpaque();            // each eye
void                endFrame();              // drop props gone from every seat and silence their loops
} // namespace qvr::dynamite
