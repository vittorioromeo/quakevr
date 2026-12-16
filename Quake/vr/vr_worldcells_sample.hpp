#pragma once
namespace qvr::testkit
{
struct Tally;
}
namespace qvr::cells
{
void carvePhase(testkit::Tally& t);
void tookPhase(testkit::Tally& t);
} // namespace qvr::cells
