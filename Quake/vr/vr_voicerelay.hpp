#pragma once
#include "Zancle/Vocabulary/FunctionRef.hpp"

namespace qvr::voicechat
{
// A client slot freed or a new map: its frames and counts forgotten.
void serverReset(int slot);
void serverInit();
// vr_voicechat_selftest's relay part (synthetic speakers and a listener: no client slot touched).
void serverSelftest(za::FunctionRef<void(bool ok, const char* what)> check);

} // namespace qvr::voicechat
