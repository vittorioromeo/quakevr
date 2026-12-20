// Live queries from local menus. The server resolves a seat at the time of the query.
#pragma once
namespace qvr::ragtest
{
struct Row;
}
namespace qvr::menuserver
{
struct Queries
{
    bool (*monsterHunting)();
    int (*playerBits)(int seat);
    bool (*stationaryInput)(int seat);
    bool (*allLocal)();
    bool (*qcTestsPresent)();
    int (*ragRows)();
    ragtest::Row (*ragRow)(int);
};
void                         bind(const Queries& queries);
void                         registerQueries();
[[nodiscard]] const Queries& local();
[[nodiscard]] bool           deathmatchGame();
} // namespace qvr::menuserver
