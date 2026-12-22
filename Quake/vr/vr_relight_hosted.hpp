#pragma once
namespace qvr::relight
{
bool saveForReload();
// Once it is written (Host_IsSaving false): whether it was, whole (the save on disk is an older one otherwise).
bool savedForReload();
} // namespace qvr::relight
