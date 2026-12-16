#pragma once
namespace qvr::testkit
{
struct Tally;
}
namespace qvr::server
{
void soundLoopsCommand(void (*clientReport)(testkit::Tally&));
void init(); // Register the server commands at engine startup.
} // namespace qvr::server
