// Weapon launches with their own mod-specific speeds. Apply at the source, before
// target tracking or inherited velocity. Piercing and ricochet reuse the result.
#pragma once

namespace qc::projectile
{
inline constexpr float nailScale = 1.35f;
inline constexpr float pelletScale = 1.3f * nailScale;
inline constexpr float rifleSpeed = 720.0f; // Enforcer lasers and plasma rifles formerly at 600
} // namespace qc::projectile
