#pragma once
// Optional synchronous local-client presentation, debug overlay, studio, and listen-view sink.
// Attached once by interactive hosts during VR_ClientAttach(). Left empty on dedicated servers.
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

struct qmodel_s;

namespace qvr
{
namespace text3d
{
struct OverlayBar;
}
namespace motion
{
struct Event;
}
namespace dirparryviz
{
struct Segment;
struct Span;
struct Verdict;
} // namespace dirparryviz
namespace carveview
{
struct IslandBit;
using See = za::FunctionRef<void(const char*, const float*, const float*, int, int, bool)>;
} // namespace carveview
namespace carvesupport
{
struct Item;
}

namespace clientview
{
struct Hooks
{
    // Map loading panel progress
    int (*mapLoadingWanted)()                                                                    = nullptr;
    int (*mapLoadingFrame)(const char* heading, const char* detail, double done, double seconds) = nullptr;
    void (*mapLoadingDone)(const char* map, double seconds)                                      = nullptr;

    // Debug overlays & lines
    bool (*debugViewInGame)()                                                  = nullptr;
    void (*linesPoint)(const glm::vec3& p, float size, const glm::vec4& color) = nullptr;
    void (*linesLine)(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& ca, const glm::vec4& cb) = nullptr;
    void (*linesSceneLine)(const glm::vec3& a, const glm::vec3& b, float w, const glm::vec4& ca, const glm::vec4& cb) = nullptr;
    void (*linesTriangle)(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec4& col, bool x) = nullptr;
    void (*text3dQueueOverlay)(za::StringView                     text,
                               const glm::vec3&                   pos,
                               const glm::vec3&                   angles,
                               float                              scale,
                               za::Span<const text3d::OverlayBar> bars,
                               float                              backing,
                               const glm::vec3*                   tint) = nullptr;
    void (*stealthDrawMeter)(const glm::vec3& head,
                             const glm::vec3& top,
                             float            dist,
                             const char*      text,
                             float            meter,
                             const glm::vec4& color)                    = nullptr;
    void (*axestickOverlayLines)(const char* text, glm::vec3 at, const glm::vec3& eye, float scale, int wrap, float step) = nullptr;

    // Local notifications & diagnostics
    void (*tipsClearLocalHistory)(const char* mapName) = nullptr;
    void (*cheatsClientParts)(int bits, bool clear)    = nullptr;
    void (*adSkyFogInfo)()                             = nullptr;
    void (*adTintInfo)()                               = nullptr;
    bool (*highlightsActive)()                         = nullptr;
    void (*highlightsEvent)(const char* kind, float score, const char* subject, const char* detail, double since) = nullptr;
    void (*ragdollWatchGetup)(int num, double from, double until) = nullptr;
    void (*drillObserveCarve)(int seat, const glm::vec3& centre)  = nullptr;
    void (*foegrabPrintPins)()                                    = nullptr;

    // Motion recorder / playback
    bool (*motionGameClockFixed)()               = nullptr;
    int (*motionPlaybackTarget)()                = nullptr;
    bool (*motionWantsEvents)()                  = nullptr;
    void (*motionRecordEvent)(motion::Event&& e) = nullptr;

    // Melee / parry / disarm visualizers
    bool (*disarmvizOn)()                                                                               = nullptr;
    bool (*dirparryvizOn)()                                                                             = nullptr;
    void (*dirparryvizObserveSegment)(const dirparryviz::Segment& line)                                 = nullptr;
    float (*dirparryvizObserveSpan)(double now, const dirparryviz::Span& span)                          = nullptr;
    bool (*dirparryvizObserveVerdict)(double now, const dirparryviz::Verdict& note)                     = nullptr;
    void (*meleeshowAdd)(int seat, int hand, int what, const glm::vec3& a, const glm::vec3& b, float v) = nullptr;
    void (*meleeshowHostedFoe)(int ent, int what, const glm::vec3& a, const glm::vec3& b, float v)      = nullptr;
    int (*meleeshowFoeDrawnFrames)()                                                                    = nullptr;
    int (*meleeshowFoeDrawnSegments)()                                                                  = nullptr;
    void (*meleeauditTrail)(const glm::vec3& from, const glm::vec3& to)                                 = nullptr;

    // Carve visual effects & replica sync
    void (*carveviewReplicaBrushes)(carveview::See see) = nullptr;
    void (*carveviewThrowIslands)(za::Vector<carveview::IslandBit>& bits, const glm::dvec3& from, za::U32 seed) = nullptr;
    void (*carveviewBore)(const glm::vec3& c, const glm::vec3& n, float r, const char* tex, za::U32 seed) = nullptr;
    void (*carveviewRubbleFx)(za::Vector<carveview::IslandBit>& bits,
                              const glm::dvec3&                 centre,
                              const glm::dvec3&                 normal,
                              double                            radius,
                              za::U32                           seed,
                              const char*                       texture,
                              double                            standOff)                                 = nullptr;
    void (*carvesupportApplyToSeats)(const qmodel_s*                 world,
                                     za::U32                         grid,
                                     za::U32                         serial,
                                     za::Vector<carvesupport::Item>& items)                               = nullptr;
    bool (*carvedecorSupportGone)(const glm::vec3& root, const glm::vec3& into, float depth)              = nullptr;

    // Interactive studios (Rig Studio, Pose Studio, PoseLive, Death Studio)
    glm::vec3 (*rigstudioStrikeQuery)(int ent)                            = nullptr;
    bool (*rigstudioQcHold)(int ent, int kind, int klass, glm::vec3& out) = nullptr;
    glm::vec3 (*posestudioQcHold)(int ent, int kind, int klass)           = nullptr;
    void (*poseliveQcKey)(int ent, float arg, double time)                = nullptr;
    bool (*deathstudioHolds)()                                            = nullptr;
};

void attach(const Hooks& hooks);
void attachAll(); // defined in vr_client_view_attach.cpp (qvr_client)
} // namespace clientview
} // namespace qvr
