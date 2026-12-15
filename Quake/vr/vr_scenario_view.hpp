#pragma once
#include "Zancle/String/String.hpp"
namespace qvr::scenario
{
void update(bool connected, bool signedOn);
void showHint(const za::String& text, float seconds, bool initial);
int  validateSelection(int (*findEntry)(const char*));
} // namespace qvr::scenario
