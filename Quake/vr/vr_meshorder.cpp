// vr_meshorder.cpp -- a model's triangles in an order that transforms fewer vertices (VR_MeshOrder, gl_mesh.c's uploads).
//
// The GPU keeps the last vertices it transformed: a corner still among them costs nothing. A .mdl's triangles come in
// whatever order its exporter wrote them, 1.2 to 2 vertices transformed a triangle where a good order needs about 0.8 (most
// of the rest are the skin's seams). A tiler transforms them once to sort the triangles into its tiles and again to draw
// them, for each eye: ad_magna's crowd (131000 triangles in view) is half of its frame on the Quest. The same triangles, the
// same vertices, the same picture.
//
// Tipsify (Sander, Nehab, Barczak: Fast Triangle Reordering for Vertex Locality and Reduced Overdraw, 2007): all the
// triangles left round one vertex, then on to the neighbour that is still in the cache and nearest to leaving it; at a dead
// end back along the vertices drawn. Linear in the triangles. Kept only if it is better than the order there was.

#include "vr_api_render.h"
#include "vr_meshorder.hpp"

#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/Span.hpp"

namespace qvr::meshorder
{
namespace
{
constexpr int cacheSize = 16; // (vertices: fewer than any GPU's: an order good for a small cache is good for a larger)

// The vertices transformed drawing `indices` in order: those not among the last cacheSize transformed.
[[nodiscard]] int misses(const unsigned short* indices, int count, za::Span<int> at)
{
    za::fill(at, -cacheSize - 1);
    int made = 0;
    for (int i = 0; i < count; i++)
    {
        if (made - at[indices[i]] > cacheSize)
        {
            at[indices[i]] = made++;
        }
    }
    return made;
}
void reorder(const unsigned short* indices, int count, int vertices, unsigned short* destination, za::Vector<int>* source)
{
    if (source)
        source->clear();
    const int triangles = count / 3;
    if (triangles < 8 || count != triangles * 3)
    {
        return;
    }

    // Each vertex's triangles: first[v] .. first[v + 1] of `around`; live: those not drawn yet.
    za::Vector<int> first, around, live, at, stack;
    first.assign(static_cast<za::SizeT>(vertices) + 1, 0);
    for (int i = 0; i < count; i++)
    {
        first[indices[i] + 1u]++;
    }
    for (int v = 0; v < vertices; v++)
    {
        first[static_cast<za::SizeT>(v) + 1] += first[static_cast<za::SizeT>(v)];
    }
    live.assign(static_cast<za::SizeT>(vertices), 0);
    around.assign(static_cast<za::SizeT>(count), 0);
    for (int i = 0; i < count; i++)
    {
        const unsigned short v                               = indices[i];
        around[static_cast<za::SizeT>(first[v] + live[v]++)] = i / 3;
    }

    za::Vector<za::U8>         drawn;
    za::Vector<unsigned short> out;
    drawn.assign(static_cast<za::SizeT>(triangles), za::U8{0});
    out.reserve(static_cast<za::SizeT>(count));
    stack.reserve(static_cast<za::SizeT>(count));
    at.assign(static_cast<za::SizeT>(vertices), 0);
    if (source)
        source->reserve(static_cast<za::SizeT>(triangles));
    int made = cacheSize + 1, cursor = 0, fan = indices[0];
    while (fan >= 0)
    {
        const za::SizeT from = out.size();
        for (int k = first[static_cast<za::SizeT>(fan)]; k < first[static_cast<za::SizeT>(fan) + 1]; k++)
        {
            const int t = around[static_cast<za::SizeT>(k)];
            if (drawn[static_cast<za::SizeT>(t)])
            {
                continue;
            }
            drawn[static_cast<za::SizeT>(t)] = 1;
            if (source)
                source->pushBack(t);
            for (int c = 0; c < 3; c++)
            {
                const unsigned short v = indices[t * 3 + c];
                out.pushBack(v);
                stack.pushBack(v);
                live[v]--;
                if (made - at[v] > cacheSize)
                {
                    at[v] = made++;
                }
            }
        }

        // The next: of the vertices just drawn, the oldest that will still be in the cache once its own are drawn.
        int next = -1, best = -1;
        for (za::SizeT i = from; i < out.size(); i++)
        {
            const unsigned short v = out[i];
            if (live[v] <= 0)
            {
                continue;
            }
            const int age = made - at[v];
            const int p   = age + 2 * live[v] <= cacheSize ? age : 0;
            if (p > best)
            {
                best = p;
                next = v;
            }
        }
        while (next < 0 && !stack.empty()) // a dead end: back
        {
            const int v = stack.back();
            stack.popBack();
            next = live[static_cast<za::SizeT>(v)] > 0 ? v : -1;
        }
        for (; next < 0 && cursor < vertices; cursor++)
        {
            next = live[static_cast<za::SizeT>(cursor)] > 0 ? cursor : -1;
        }
        fan = next;
    }

    // Each simulation resets the vertex timestamps, so both can reuse the reorder's buffer.
    if (out.size() == static_cast<za::SizeT>(count) && misses(out.data(), count, at) < misses(indices, count, at))
    {
        if (destination)
            for (int i = 0; i < count; i++)
                destination[i] = out[static_cast<za::SizeT>(i)];
    }
    else if (source)
        source->clear();
}
} // namespace

void sourceTriangles(const unsigned short* indices, int count, int vertices, za::Vector<int>& source)
{
    reorder(indices, count, vertices, nullptr, &source);
}
} // namespace qvr::meshorder

extern "C" void VR_MeshOrder(unsigned short* indices, int count, int vertices)
{
    qvr::meshorder::reorder(indices, count, vertices, indices, nullptr);
}
