#pragma once
#include "q_types.h"
#include "Zancle/Base/IntTypes.hpp"

struct texture_s;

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
};

void attachClient(const ClientHooks& hooks);
void attachServer(const ServerHooks& hooks);
} // namespace qvr::derivedModels
