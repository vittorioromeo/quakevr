#pragma once

namespace qvr::seat
{
// This records intent. Network messages and prediction still need their own implementations.
enum class Replication
{
    Local,
    Authoritative,
    Predicted,
    Replicated
};
} // namespace qvr::seat
