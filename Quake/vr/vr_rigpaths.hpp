#pragma once

namespace qvr::rigdata
{
void cleanName(const char* in, char* out, int size);
// The base name of a model ("progs/vrgrunt.mdl" -> "vrgrunt").
void baseName(const char* model, char* out, int size);

// The folder the files are read from and written to: com_gamedir, or vr_rigdata_dir under it (the tests' own).
void rootDir(char* out, int size);
} // namespace qvr::rigdata
