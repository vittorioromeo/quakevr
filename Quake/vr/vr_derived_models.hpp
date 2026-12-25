#pragma once
#include "q_types.h"
#include "Zancle/Base/IntTypes.hpp"

struct texture_s;

namespace qvr::limbmodel
{
struct Piece;
}

namespace qvr::derivedModels
{
struct ClientHooks
{
    byte* (*rubbleDerivedFile)(const char* name, unsigned int* path_id) = nullptr;
    bool (*paletteOf)(const texture_s* tex, za::U8* out)                = nullptr;
};

struct ServerHooks
{
    byte* (*limbDerivedFile)(const char* name, unsigned int* path_id) = nullptr;
    bool (*limbPieceOf)(const char* name, limbmodel::Piece& out)      = nullptr; // limbmodel::pieceOf
};

void attachClient(const ClientHooks& hooks);
void attachServer(const ServerHooks& hooks);

// What a limb's model was made of (limbmodel::pieceOf). False: not a limb's name, or it can't be made.
[[nodiscard]] bool limbPiece(const char* name, limbmodel::Piece& out);
} // namespace qvr::derivedModels
