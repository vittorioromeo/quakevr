// Live queries from local menus. The server resolves a seat at the time of the query.
#pragma once
namespace qvr::menuserver
{
struct Queries
{
    bool (*monsterHunting)();
    bool (*cheatEnabled)(int seat, const char* command);
    bool (*stationaryInput)(int seat);
    bool (*allLocal)();
    bool (*qcTestsPresent)();
};
void                         bind(const Queries& queries);
void                         registerQueries();
[[nodiscard]] const Queries& local();
[[nodiscard]] bool           deathmatchGame();
} // namespace qvr::menuserver
