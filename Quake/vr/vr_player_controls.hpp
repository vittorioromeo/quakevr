// Durable choices are live members of their owning feature. The whole
// record crosses the save boundary. Capture and apply handle feature rules.
#pragma once
#include "vr_player_state.hpp"
#include "vr_signed_index.hpp"

namespace qvr
{
namespace flatplay
{
struct ProneState
{
    bool              prone{}, riseWanted{}; // stand when the ceiling permits it
    float             proneLin{}, lin{};     // linear progress of prone and crouch, before easing
    static ProneState capture();
    void              apply() const;
};
} // namespace flatplay
namespace flatmove
{
struct LeanState
{
    savefx::SignedIndex toggled{}; // left, neutral or right
    float               lin{};
    static LeanState    capture();
    void                apply() const;
};
} // namespace flatmove
namespace flatsight
{
struct AimState
{
    bool            ads{};
    static AimState capture();
    void            apply() const;
};
} // namespace flatsight
namespace seated
{
struct CrouchState
{
    bool               on{};
    float              eased{};
    static CrouchState capture();
    void               apply() const;
};
} // namespace seated
namespace bullettime
{
struct BulletTimeState
{
    bool                   active{};
    float                  cooldown{};
    static BulletTimeState capture();
    void                   apply() const;
};
} // namespace bullettime
namespace gearlights
{
struct GearLightsState
{
    bool                   on{true};
    static GearLightsState capture();
    void                   apply() const;
};
} // namespace gearlights
namespace input
{
struct SprintState
{
    bool               on{}, moved{};
    float              idle{-1.f}; // elapsed still time, negative while moving
    static SprintState capture();
    void               apply() const;
};
} // namespace input
namespace chainsaw
{
struct SawCordState
{
    bool                pulledHere{};
    static SawCordState capture();
    void                apply() const;
};
} // namespace chainsaw
} // namespace qvr
