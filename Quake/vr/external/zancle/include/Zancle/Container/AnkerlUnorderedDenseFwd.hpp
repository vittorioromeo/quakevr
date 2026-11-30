#pragma once

// Forward declarations of ankerl::unordered_dense's table (`map` and `set` are aliases of it) and its pair, for headers
// that only name them in declarations (Quake VR's vr_mem.hpp: its heldBytes overloads), without the 2.5k-line
// AnkerlUnorderedDense.hpp. That header includes this one, so a version bump that changes these fails there first.

namespace ankerl::unordered_dense::inline v4_8_1
{
namespace detail
{

template <typename A, typename B>
struct pair;

template <class Key, class T, class Hash, class KeyEqual, class Bucket, class BucketContainer, bool IsSegmented>
class table;

} // namespace detail
} // namespace ankerl::unordered_dense::inline v4_8_1
