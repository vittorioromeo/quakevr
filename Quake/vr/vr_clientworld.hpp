#pragma once
namespace qvr::clientworld
{
void clearClients();
void restoreEquipment();
int  compareModels(const char* const* names, int count, bool verbose);
} // namespace qvr::clientworld
