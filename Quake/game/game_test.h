// Shared assertions for the converted game tests. Keep the VM's sprintf and its
// temporary string lifetime. The caller does not need to read OFS_RETURN again.
#pragma once
#ifdef QVR_TESTS
	#include "decls/vr.h"
	#include "game_bi.h"

namespace game
{
inline void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

template <typename... A>
inline void checkf (float ok, Str format, const A&... args)
{
	qc::VR_Test_Check (ok, bi::sprintf (format, args...));
}
} // namespace game
#endif
