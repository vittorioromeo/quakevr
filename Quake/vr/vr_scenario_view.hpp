#pragma once
namespace qvr::scenario
{
using ShowHint = void (*)(const char*, float seconds, bool initial);
void update(bool connected, bool signedOn, ShowHint showHint);
struct Validation
{
    int bad{}, tags{}, missing{};
};
using CheckView = Validation (*)(int (*findEntry)(const char*), bool (*exists)(const char*));
Validation validateView(int (*findEntry)(const char*), bool (*exists)(const char*));
void       command(CheckView checkView);
} // namespace qvr::scenario
