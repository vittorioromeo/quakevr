#pragma once
#include "Zancle/String/String.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::mapinstall
{
struct InstalledFile;
// Main-thread installer interface. Readers use installedList() and packageFor().
void                             keepForNextMap(const za::String& sha);
void                             ensureRegistry();
void                             refreshTitles();
const za::Vector<InstalledFile>& installedFiles();
void                             recordFiles(const za::Vector<InstalledFile>& added);
int                              removePackage(const za::String& sha);
const za::String&                addonsRoot();
za::String                       addonDir(const za::String& sha);
bool                             packageHas(const za::String& sha, const char* map);
bool                             assetFolder(const za::String& first);
bool                             safePath(const char* name, za::String& out);
} // namespace qvr::mapinstall
