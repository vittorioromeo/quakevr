#pragma once
namespace qvr::testbatch
{
class CvarSnapshot;
}
namespace qvr::scenario
{
using ShowHint = void (*)(const char*, float seconds, bool initial);
struct Validation
{
    int bad{}, tags{}, missing{};
};
using CheckView = Validation (*)(int (*findEntry)(const char*), bool (*exists)(const char*));
Validation validateView(int (*findEntry)(const char*), bool (*exists)(const char*));
void       command(CheckView checkView);
enum Phase : int
{
    Idle,
    Loading,
    Active
};

struct Status
{
    Phase       phase{Idle};
    const char* id{""}; // points into the active scenario, valid until the next launch
};

// Only local test scenes use this interface. The server owns the run and its
// temporary settings. The UI can inspect them but never gets a live entity.
struct Runner
{
    const Status*                  status;
    const testbatch::CvarSnapshot* previous;
    bool (*start)(const char* id, const char* text, const char* hint);
    bool (*available)(const char* id);
    bool (*reset)();
    void (*stop)();
    void (*command)(CheckView);
    void (*update)(bool connected, bool signedOn, ShowHint);
};
const Runner* runner();
#ifdef QVR_SERVER_TU
void install(const Runner&);
void registerRunner();
#endif
} // namespace qvr::scenario
