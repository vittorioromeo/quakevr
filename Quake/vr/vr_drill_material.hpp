#pragma once
namespace qvr::drillfx
{
// The effects' materials (blastkinds' folded: brick, rock and the unknown grind as stone).
enum class Mat : int
{
    Metal,
    Stone,
    Wood,
    Dirt,
    Count
};
Mat matOf(const char* tex, bool metalFlag);
} // namespace qvr::drillfx
