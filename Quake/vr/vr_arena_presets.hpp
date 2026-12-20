// Shared preset storage and editor requests consumed by the arena director.
#pragma once
#include "vr_arenawaves.hpp"
namespace qvr::arenawaves
{
bool selectForMap(const char* map, int skill, Preset& dest, za::String& selected);
void appendReport(const char* text);
int  armourCode(const char* text);
int  piecesMask(const char* text);
void listPresets();
void registerPresetCommands();
} // namespace qvr::arenawaves
