#pragma once
#include "Zancle/Container/Vector.hpp"
struct sizebuf_s;
namespace qvr::climbrope
{
[[nodiscard]] za::SizeT restFloats(const za::Vector<float>& rest, bool& same);
void                    writeRest(sizebuf_s* msg, int num, const za::Vector<float>& rest);
// After the entity number. Consume the payload even for an unknown rope.
[[nodiscard]] bool readRest(za::Vector<float>* rest, za::SizeT points);
} // namespace qvr::climbrope
