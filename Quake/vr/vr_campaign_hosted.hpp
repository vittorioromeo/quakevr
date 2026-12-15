#pragma once
namespace qvr::campaign
{
struct SaveOwner
{
    int health{}, armor{};
};
SaveOwner saveOwner();
bool      loadNeedsDisconnect();
} // namespace qvr::campaign
