#pragma once
#include "vr_overlay_bar.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::profile::systems
{
struct Panel
{
    za::String                     text;
    za::Vector<text3d::OverlayBar> bars;
    unsigned                       generation{};
};
[[nodiscard]] const Panel& latestPanel();
} // namespace qvr::profile::systems
