#pragma once
#include "gl_model.h"

namespace qvr::mdldequant::detail
{
[[nodiscard]] inline const trivertx_t* posesOf(const aliashdr_t* hdr)
{
    return reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
}

[[nodiscard]] inline float decode(unsigned packed, int axis)
{
    return static_cast<float>(static_cast<signed char>((packed >> (8 * axis)) & 255u)) / 254.f;
}
} // namespace qvr::mdldequant::detail
