#pragma once
#include "Zancle/String/String.hpp"
namespace qvr::clientworld
{
// Saved-game notices take precedence over a game-code compatibility warning.
struct LoadNotices
{
    za::String savedGame;
    za::String gameCode;
};
LoadNotices& notices();
} // namespace qvr::clientworld
