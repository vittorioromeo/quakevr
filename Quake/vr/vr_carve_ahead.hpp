#pragma once
#include "vr_brush_query_internal.hpp"
#include "vr_brush_view.hpp"
#include "vr_brush_materials.hpp"

namespace qvr::geomod
{
// An optional continuation of the promotion job. Only the server touches the registry.
// The worker receives the exact ordered brushes that advance will install.
struct Preview
{
    static constexpr int limit       = 64;
    static constexpr int directLimit = 192;
    enum class Result
    {
        Fallback,
        Waiting,
        Published
    };
    bool                          direct{}, published{}, insides{}, fromFlight{};
    brushes::Swap                 finalPieces;
    virtual bool                  unchanged() const = 0;
    brushes::TextureTable         textures;
    brushes::detail::LayoutInput  input;
    const brushview::Uploads*     view{};
    za::Vector<brushes::Prebuilt> built;

    bool current() const
    {
        const auto* materials = brushes::materialView();
        return view && view->currentLayout(input) && (!materials || materials->dark().empty());
    }

    void build(const brushes::Brush& brush, brushes::Prebuilt& out) const
    {
        out = brushes::prebuild(brush, textures);
        view->prepareLayout(input, brush, out);
    }

    virtual void capture(const glm::dvec3& lo, const glm::dvec3& hi) = 0;
    virtual void solve(const za::Vector<brushes::Brush>& pieces)     = 0;
    virtual ~Preview()                                               = default;
};
} // namespace qvr::geomod
