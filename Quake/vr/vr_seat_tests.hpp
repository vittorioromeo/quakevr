#pragma once

// Console scenarios can span host frames and map changes. Their steps run only after the
// command starts, on the same side of VR_MenuSeatNote as the checks they make.
namespace qvr::seattest
{
enum class Phase
{
    BeforeMenu,
    AfterMenu
};

using Step   = void (*)();
using Active = bool (*)();

void start(Step step, Active active, Phase phase = Phase::AfterMenu);
void advance(Phase phase);
} // namespace qvr::seattest
