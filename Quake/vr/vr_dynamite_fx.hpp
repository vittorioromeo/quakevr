// vr_dynamite_fx.hpp -- the client effects on the two carried and thrown props.
#pragma once
#include <glm/vec3.hpp>

namespace qvr::dynamite
{
// End of the unburnt portion on the drawn model, without the cosmetic spring.
[[nodiscard]] bool referenceTip(int number, glm::vec3& tip);
void               frame();      // once per seat, after carried models follow the hands
void               drawOpaque(); // each eye
void               endFrame();   // drop props gone from every seat and silence their loops
} // namespace qvr::dynamite
