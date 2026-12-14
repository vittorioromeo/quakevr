// Both the local and remote models use the same origin and axes. +Z points up, +X out through the logo.
#pragma once

#include "vr_flashlight.hpp"

namespace qvr::lighterpose
{
inline constexpr const char* modelName = "progs/vr_lighter.mdl";
[[nodiscard]] bool           pose(const hands::State& s, glm::vec3& origin, glm::quat& rot);
inline constexpr glm::vec3   wickOffset{0.f, -0.15f, 1.18f};

[[nodiscard]] glm::vec3 atClip(const hands::State& s, int hand);
// The flat pose pass precedes s.valid and hand rendering.
glm::vec3          flameInHand(const hands::State& s, int hand);
bool               heldPlace(const hands::State& s, int hand, glm::vec3& origin, glm::vec3& angles);
[[nodiscard]] bool fingers(int hand, flashlight::Fingers& out);
[[nodiscard]] bool beltSlot(const hands::State& s, flashlight::BeltSlot& out);
void               setBeltTurn(const hands::State& s, const glm::quat& rot);
void               setupView(const hands::State& s, view::ViewEntity& ent);
void drawOther(const glm::vec3& origin, const glm::quat& rot, int frame, view::ViewEntity& ent, float scale);
void drawOpaque();
} // namespace qvr::lighterpose
