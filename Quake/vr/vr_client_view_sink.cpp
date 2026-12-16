#include "vr_client_view_sink.hpp"
#include "vr_local_sink.hpp"

namespace qvr::clientview
{
namespace
{
seat::LocalSink<Hooks> viewSink;
} // namespace

void attach(const Hooks& hooks)
{
    viewSink.attach(hooks);
}
} // namespace qvr::clientview

extern "C" int VR_MapLoadingWanted(void)
{
    if (const auto* h = qvr::clientview::viewSink.get(); h && h->mapLoadingWanted)
        return h->mapLoadingWanted();
    return 0;
}

extern "C" int VR_MapLoadingFrame(const char* heading, const char* detail, double done, double seconds)
{
    if (const auto* h = qvr::clientview::viewSink.get(); h && h->mapLoadingFrame)
        return h->mapLoadingFrame(heading, detail, done, seconds);
    return 0;
}

extern "C" void VR_MapLoadingDone(const char* map, double seconds)
{
    if (const auto* h = qvr::clientview::viewSink.get(); h && h->mapLoadingDone)
        h->mapLoadingDone(map, seconds);
}

namespace qvr
{
bool debugViewInGame()
{
    if (const auto* h = clientview::viewSink.get(); h && h->debugViewInGame)
        return h->debugViewInGame();
    return false;
}

namespace lines
{
void point(const glm::vec3& p, float size, const glm::vec4& color)
{
    if (const auto* h = clientview::viewSink.get(); h && h->linesPoint)
        h->linesPoint(p, size, color);
}

void line(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    if (const auto* h = clientview::viewSink.get(); h && h->linesLine)
        h->linesLine(a, b, width, colorA, colorB);
}

void sceneLine(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    if (const auto* h = clientview::viewSink.get(); h && h->linesSceneLine)
        h->linesSceneLine(a, b, width, colorA, colorB);
}

void triangle(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec4& color, bool xray)
{
    if (const auto* h = clientview::viewSink.get(); h && h->linesTriangle)
        h->linesTriangle(a, b, c, color, xray);
}
} // namespace lines

namespace text3d
{
void queueOverlay(za::StringView             text,
                  const glm::vec3&           pos,
                  const glm::vec3&           angles,
                  float                      scale,
                  za::Span<const OverlayBar> bars,
                  float                      backing,
                  const glm::vec3*           tint)
{
    if (const auto* h = clientview::viewSink.get(); h && h->text3dQueueOverlay)
        h->text3dQueueOverlay(text, pos, angles, scale, bars, backing, tint);
}
} // namespace text3d

namespace stealth
{
void drawMeter(const glm::vec3& head, const glm::vec3& top, float dist, const char* text, float meter, const glm::vec4& color)
{
    if (const auto* h = clientview::viewSink.get(); h && h->stealthDrawMeter)
        h->stealthDrawMeter(head, top, dist, text, meter, color);
}
} // namespace stealth

namespace axestick
{
void overlayLines(const char* text, glm::vec3 at, const glm::vec3& eye, float scale, int wrap, float step)
{
    if (const auto* h = clientview::viewSink.get(); h && h->axestickOverlayLines)
        h->axestickOverlayLines(text, at, eye, scale, wrap, step);
}
} // namespace axestick

namespace tips
{
void clearLocalHistory(const char* mapName)
{
    if (const auto* h = clientview::viewSink.get(); h && h->tipsClearLocalHistory)
        h->tipsClearLocalHistory(mapName);
}
} // namespace tips

namespace cheats
{
void clientParts(int bits, bool clear)
{
    if (const auto* h = clientview::viewSink.get(); h && h->cheatsClientParts)
        h->cheatsClientParts(bits, clear);
}
} // namespace cheats

namespace ad
{
void skyFogInfo()
{
    if (const auto* h = clientview::viewSink.get(); h && h->adSkyFogInfo)
        h->adSkyFogInfo();
}

void tintInfo()
{
    if (const auto* h = clientview::viewSink.get(); h && h->adTintInfo)
        h->adTintInfo();
}
} // namespace ad

namespace highlights
{
bool active()
{
    if (const auto* h = clientview::viewSink.get(); h && h->highlightsActive)
        return h->highlightsActive();
    return false;
}

void event(const char* kind, float score, const char* subject, const char* detail, double since)
{
    if (const auto* h = clientview::viewSink.get(); h && h->highlightsEvent)
        h->highlightsEvent(kind, score, subject, detail, since);
}
} // namespace highlights

namespace ragdoll
{
void watchGetup(int num, double from, double until)
{
    if (const auto* h = clientview::viewSink.get(); h && h->ragdollWatchGetup)
        h->ragdollWatchGetup(num, from, until);
}
} // namespace ragdoll

namespace drill
{
void observeCarve(int seat, const glm::vec3& centre)
{
    if (const auto* h = clientview::viewSink.get(); h && h->drillObserveCarve)
        h->drillObserveCarve(seat, centre);
}
} // namespace drill

namespace foegrab
{
void printPins()
{
    if (const auto* h = clientview::viewSink.get(); h && h->foegrabPrintPins)
        h->foegrabPrintPins();
}
} // namespace foegrab

namespace motion
{
bool gameClockFixed()
{
    if (const auto* h = clientview::viewSink.get(); h && h->motionGameClockFixed)
        return h->motionGameClockFixed();
    return false;
}

int playbackTarget()
{
    if (const auto* h = clientview::viewSink.get(); h && h->motionPlaybackTarget)
        return h->motionPlaybackTarget();
    return 0;
}

bool wantsEvents()
{
    if (const auto* h = clientview::viewSink.get(); h && h->motionWantsEvents)
        return h->motionWantsEvents();
    return false;
}

void recordEvent(Event&& e)
{
    if (const auto* h = clientview::viewSink.get(); h && h->motionRecordEvent)
        h->motionRecordEvent(static_cast<Event&&>(e));
}
} // namespace motion

namespace disarmviz
{
bool on()
{
    if (const auto* h = clientview::viewSink.get(); h && h->disarmvizOn)
        return h->disarmvizOn();
    return false;
}
} // namespace disarmviz

namespace dirparryviz
{
bool on()
{
    if (const auto* h = clientview::viewSink.get(); h && h->dirparryvizOn)
        return h->dirparryvizOn();
    return false;
}

void observe(const Segment& line)
{
    if (const auto* h = clientview::viewSink.get(); h && h->dirparryvizObserveSegment)
        h->dirparryvizObserveSegment(line);
}

float observe(double now, const Span& span)
{
    if (const auto* h = clientview::viewSink.get(); h && h->dirparryvizObserveSpan)
        return h->dirparryvizObserveSpan(now, span);
    return 0.f;
}

bool observe(double now, const Verdict& note)
{
    if (const auto* h = clientview::viewSink.get(); h && h->dirparryvizObserveVerdict)
        return h->dirparryvizObserveVerdict(now, note);
    return false;
}
} // namespace dirparryviz

namespace meleeshow
{
void add(int seatIndex, int hand, int what, const glm::vec3& a, const glm::vec3& b, float v)
{
    if (const auto* h = clientview::viewSink.get(); h && h->meleeshowAdd)
        h->meleeshowAdd(seatIndex, hand, what, a, b, v);
}

void hostedFoe(int ent, int what, const glm::vec3& a, const glm::vec3& b, float v)
{
    if (const auto* h = clientview::viewSink.get(); h && h->meleeshowHostedFoe)
        h->meleeshowHostedFoe(ent, what, a, b, v);
}

int foeDrawnFrames()
{
    if (const auto* h = clientview::viewSink.get(); h && h->meleeshowFoeDrawnFrames)
        return h->meleeshowFoeDrawnFrames();
    return 0;
}

int foeDrawnSegments()
{
    if (const auto* h = clientview::viewSink.get(); h && h->meleeshowFoeDrawnSegments)
        return h->meleeshowFoeDrawnSegments();
    return 0;
}
} // namespace meleeshow

namespace meleeaudit
{
void trail(const glm::vec3& from, const glm::vec3& to)
{
    if (const auto* h = clientview::viewSink.get(); h && h->meleeauditTrail)
        h->meleeauditTrail(from, to);
}
} // namespace meleeaudit

namespace carveview
{
void replicaBrushes(See see)
{
    if (const auto* h = clientview::viewSink.get(); h && h->carveviewReplicaBrushes)
        h->carveviewReplicaBrushes(see);
}

void throwIslands(za::Vector<IslandBit>& bits, const glm::dvec3& from, za::U32 seed)
{
    if (const auto* h = clientview::viewSink.get(); h && h->carveviewThrowIslands)
        h->carveviewThrowIslands(bits, from, seed);
}

void bore(const glm::vec3& centre, const glm::vec3& normal, float radius, const char* texture, za::U32 seed)
{
    if (const auto* h = clientview::viewSink.get(); h && h->carveviewBore)
        h->carveviewBore(centre, normal, radius, texture, seed);
}

void rubbleFx(za::Vector<IslandBit>& bits,
              const glm::dvec3&      centre,
              const glm::dvec3&      normal,
              double                 radius,
              za::U32                seed,
              const char*            texture,
              double                 standOff)
{
    if (const auto* h = clientview::viewSink.get(); h && h->carveviewRubbleFx)
        h->carveviewRubbleFx(bits, centre, normal, radius, seed, texture, standOff);
}
} // namespace carveview

namespace carvesupport
{
void applyToSeats(const qmodel_s* world, za::U32 grid, za::U32 serial, za::Vector<Item>& items)
{
    if (const auto* h = clientview::viewSink.get(); h && h->carvesupportApplyToSeats)
        h->carvesupportApplyToSeats(world, grid, serial, items);
}
} // namespace carvesupport

namespace carvedecor
{
bool supportGone(const glm::vec3& root, const glm::vec3& into, float depth)
{
    if (const auto* h = clientview::viewSink.get(); h && h->carvedecorSupportGone)
        return h->carvedecorSupportGone(root, into, depth);
    return false;
}
} // namespace carvedecor

namespace rigstudio
{
glm::vec3 strikeQuery(int ent)
{
    if (const auto* h = clientview::viewSink.get(); h && h->rigstudioStrikeQuery)
        return h->rigstudioStrikeQuery(ent);
    return glm::vec3{0.f};
}

bool qcHold(int ent, int kind, int klass, glm::vec3& out)
{
    if (const auto* h = clientview::viewSink.get(); h && h->rigstudioQcHold)
        return h->rigstudioQcHold(ent, kind, klass, out);
    return false;
}
} // namespace rigstudio

namespace posestudio
{
glm::vec3 qcHold(int ent, int kind, int klass)
{
    if (const auto* h = clientview::viewSink.get(); h && h->posestudioQcHold)
        return h->posestudioQcHold(ent, kind, klass);
    return glm::vec3{0.f};
}
} // namespace posestudio

namespace poselive
{
void qcKey(int ent, float arg, double time)
{
    if (const auto* h = clientview::viewSink.get(); h && h->poseliveQcKey)
        h->poseliveQcKey(ent, arg, time);
}
} // namespace poselive

namespace deathstudio
{
bool holds()
{
    if (const auto* h = clientview::viewSink.get(); h && h->deathstudioHolds)
        return h->deathstudioHolds();
    return false;
}
} // namespace deathstudio
} // namespace qvr
