#include "vr_client_view_sink.hpp"

namespace qvr
{
bool debugViewInGameImpl();
namespace shaderload
{
int  mapLoadingWantedImpl();
int  mapLoadingFrameImpl(const char* heading, const char* detail, double done, double seconds);
void mapLoadingDoneImpl(const char* map, double seconds);
} // namespace shaderload
namespace lines
{
void pointImpl(const glm::vec3& p, float size, const glm::vec4& color);
void lineImpl(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB);
void sceneLineImpl(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB);
void triangleImpl(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec4& color, bool xray);
} // namespace lines
namespace text3d
{
void queueOverlayImpl(za::StringView             text,
                      const glm::vec3&           pos,
                      const glm::vec3&           angles,
                      float                      scale,
                      za::Span<const OverlayBar> bars,
                      float                      backing,
                      const glm::vec3*           tint);
}
namespace stealth
{
void drawMeterImpl(const glm::vec3& head, const glm::vec3& top, float dist, const char* text, float meter, const glm::vec4& color);
}
namespace axestick
{
void overlayLinesImpl(const char* text, glm::vec3 at, const glm::vec3& eye, float scale, int wrap, float step);
}
namespace tips
{
void clearLocalHistoryImpl(const char* mapName);
}
namespace cheats
{
void clientPartsImpl(int bits, bool clear);
}
namespace ad
{
void skyFogInfoImpl();
void tintInfoImpl();
} // namespace ad
namespace highlights
{
bool activeImpl();
void eventImpl(const char* kind, float score, const char* subject, const char* detail, double since);
} // namespace highlights
namespace ragdoll
{
void watchGetupImpl(int num, double from, double until);
}
namespace drill
{
void observeCarveImpl(int seat, const glm::vec3& centre);
}
namespace foegrab
{
void printPinsImpl();
}
namespace motion
{
bool gameClockFixedImpl();
int  playbackTargetImpl();
bool wantsEventsImpl();
void recordEventImpl(Event&& e);
} // namespace motion
namespace disarmviz
{
bool onImpl();
}
namespace dirparryviz
{
bool  onImpl();
void  observeSegmentImpl(const Segment& line);
float observeSpanImpl(double now, const Span& span);
bool  observeVerdictImpl(double now, const Verdict& note);
} // namespace dirparryviz
namespace meleeshow
{
void addImpl(int seatIndex, int hand, int what, const glm::vec3& a, const glm::vec3& b, float v);
void hostedFoeImpl(int ent, int what, const glm::vec3& a, const glm::vec3& b, float v);
int  foeDrawnFramesImpl();
int  foeDrawnSegmentsImpl();
} // namespace meleeshow
namespace meleeaudit
{
void trailImpl(const glm::vec3& from, const glm::vec3& to);
}
namespace carveview
{
void replicaBrushesImpl(See see);
void throwIslandsImpl(za::Vector<IslandBit>& bits, const glm::dvec3& from, za::U32 seed);
void boreImpl(const glm::vec3& centre, const glm::vec3& normal, float radius, const char* texture, za::U32 seed);
void rubbleFxImpl(za::Vector<IslandBit>& bits,
                  const glm::dvec3&      centre,
                  const glm::dvec3&      normal,
                  double                 radius,
                  za::U32                seed,
                  const char*            texture,
                  double                 standOff);
} // namespace carveview
namespace carvesupport
{
void applyToSeatsImpl(const qmodel_s* world, za::U32 grid, za::U32 serial, za::Vector<Item>& items);
}
namespace carvedecor
{
bool supportGoneImpl(const glm::vec3& root, const glm::vec3& into, float depth);
}
namespace rigstudio
{
glm::vec3 strikeQueryImpl(int ent);
bool      qcHoldImpl(int ent, int kind, int klass, glm::vec3& out);
} // namespace rigstudio
namespace posestudio
{
glm::vec3 qcHoldImpl(int ent, int kind, int klass);
}
namespace poselive
{
void qcKeyImpl(int ent, float arg, double time);
}
namespace deathstudio
{
bool holdsImpl();
}

namespace clientview
{
void attachAll()
{
    Hooks h{};
    h.mapLoadingWanted          = shaderload::mapLoadingWantedImpl;
    h.mapLoadingFrame           = shaderload::mapLoadingFrameImpl;
    h.mapLoadingDone            = shaderload::mapLoadingDoneImpl;
    h.debugViewInGame           = debugViewInGameImpl;
    h.linesPoint                = lines::pointImpl;
    h.linesLine                 = lines::lineImpl;
    h.linesSceneLine            = lines::sceneLineImpl;
    h.linesTriangle             = lines::triangleImpl;
    h.text3dQueueOverlay        = text3d::queueOverlayImpl;
    h.stealthDrawMeter          = stealth::drawMeterImpl;
    h.axestickOverlayLines      = axestick::overlayLinesImpl;
    h.tipsClearLocalHistory     = tips::clearLocalHistoryImpl;
    h.cheatsClientParts         = cheats::clientPartsImpl;
    h.adSkyFogInfo              = ad::skyFogInfoImpl;
    h.adTintInfo                = ad::tintInfoImpl;
    h.highlightsActive          = highlights::activeImpl;
    h.highlightsEvent           = highlights::eventImpl;
    h.ragdollWatchGetup         = ragdoll::watchGetupImpl;
    h.drillObserveCarve         = drill::observeCarveImpl;
    h.foegrabPrintPins          = foegrab::printPinsImpl;
    h.motionGameClockFixed      = motion::gameClockFixedImpl;
    h.motionPlaybackTarget      = motion::playbackTargetImpl;
    h.motionWantsEvents         = motion::wantsEventsImpl;
    h.motionRecordEvent         = motion::recordEventImpl;
    h.disarmvizOn               = disarmviz::onImpl;
    h.dirparryvizOn             = dirparryviz::onImpl;
    h.dirparryvizObserveSegment = dirparryviz::observeSegmentImpl;
    h.dirparryvizObserveSpan    = dirparryviz::observeSpanImpl;
    h.dirparryvizObserveVerdict = dirparryviz::observeVerdictImpl;
    h.meleeshowAdd              = meleeshow::addImpl;
    h.meleeshowHostedFoe        = meleeshow::hostedFoeImpl;
    h.meleeshowFoeDrawnFrames   = meleeshow::foeDrawnFramesImpl;
    h.meleeshowFoeDrawnSegments = meleeshow::foeDrawnSegmentsImpl;
    h.meleeauditTrail           = meleeaudit::trailImpl;
    h.carveviewReplicaBrushes   = carveview::replicaBrushesImpl;
    h.carveviewThrowIslands     = carveview::throwIslandsImpl;
    h.carveviewBore             = carveview::boreImpl;
    h.carveviewRubbleFx         = carveview::rubbleFxImpl;
    h.carvesupportApplyToSeats  = carvesupport::applyToSeatsImpl;
    h.carvedecorSupportGone     = carvedecor::supportGoneImpl;
    h.rigstudioStrikeQuery      = rigstudio::strikeQueryImpl;
    h.rigstudioQcHold           = rigstudio::qcHoldImpl;
    h.posestudioQcHold          = posestudio::qcHoldImpl;
    h.poseliveQcKey             = poselive::qcKeyImpl;
    h.deathstudioHolds          = deathstudio::holdsImpl;
    attach(h);
}
} // namespace clientview
} // namespace qvr
