#pragma once
#include "vr_carveislands.hpp"

namespace qvr::carveislands::detail
{
// An edge or a shared corner carries no weight.
inline constexpr double contactArea = 0.01;
[[nodiscard]] double    areaOf(const glm::dvec3* pts, za::SizeT cnt);
using IsOriginal = bool(const za::Vector<const Piece*>& pieces, double volume);
Found solve(za::Vector<Piece>& pieces, const World& w, double maxVolume, IsOriginal& original);
} // namespace qvr::carveislands::detail
