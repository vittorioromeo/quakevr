#pragma once
#include "q_defs.h"
#include "q_limits.h"
namespace qvr::permanent
{
// The server also needs the resolved folder when writing the companion file.
void companionPath(const char* map, char (&path)[MAX_OSPATH], char (&game)[MAX_QPATH]);
void companionPath(const char* map, char (&path)[MAX_OSPATH]);
} // namespace qvr::permanent
