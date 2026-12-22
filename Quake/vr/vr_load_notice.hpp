#pragma once
#include "Zancle/String/String.hpp"
namespace qvr::clientworld
{
// What the player is told once in the game (VR_ShowLoadNotice's centre print).
struct LoadNotices
{
    za::String savedGame;
};
LoadNotices& notices();
} // namespace qvr::clientworld
