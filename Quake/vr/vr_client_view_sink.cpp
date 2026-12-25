#include "vr_client_view_sink.hpp"
#include "vr_local_sink.hpp"
#include "q_limits.h"

namespace qvr::clientview
{
namespace
{
seat::LocalSink<Hooks>      viewSink;
const za::Vector<glm::vec4> emptyFist;
} // namespace

void attach(const Hooks& hooks)
{
    viewSink.attach(hooks);
}
} // namespace qvr::clientview

namespace qvr::climbrope::observation
{
const RopeView* localRopes()
{
    const auto* h = clientview::viewSink.get();
    return h ? h->ropes : nullptr;
}
} // namespace qvr::climbrope::observation
qvr::audio::CarveProbe qvr::audio::carveProbe()
{
    const auto* h = clientview::viewSink.get();
    return h ? h->audioCarve : nullptr;
}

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

namespace seatobs
{
bool signedOn(int s)
{
    if (const auto* h = clientview::viewSink.get(); h && h->seatobsSignedOn)
        return h->seatobsSignedOn(s);
    return false;
}

void aim(int seat, float yaw, float pitch)
{
    if (const auto* h = clientview::viewSink.get(); h && h->seatobsAim)
        h->seatobsAim(seat, yaw, pitch);
}

bool drawnPose(int seat, int entity, const qmodel_s* model, float (&origin)[3], float (&angles)[3])
{
    if (const auto* h = clientview::viewSink.get(); h && h->seatobsDrawnPose)
        return h->seatobsDrawnPose(seat, entity, model, origin, angles);
    return false;
}

void requestJoin(int pad, bool desk)
{
    if (const auto* h = clientview::viewSink.get(); h && h->seatobsRequestJoin)
        h->seatobsRequestJoin(pad, desk);
}

int seatLimit()
{
    return 4;
}
} // namespace seatobs

namespace permanent
{
bool drawnAt(int num, const glm::vec3& at, bool rope)
{
    if (const auto* h = clientview::viewSink.get(); h && h->permanentDrawnAt)
        return h->permanentDrawnAt(num, at, rope);
    return false;
}

int labelCount()
{
    if (const auto* h = clientview::viewSink.get(); h && h->permanentLabelCount)
        return h->permanentLabelCount();
    return 0;
}
} // namespace permanent

namespace playersteps
{
bool localStep(int seatIndex, int ent, bool suppressed)
{
    if (const auto* h = clientview::viewSink.get(); h && h->playerstepsLocalStep)
        return h->playerstepsLocalStep(seatIndex, ent, suppressed);
    return suppressed;
}
} // namespace playersteps

namespace modelcollide
{
Contact localContact(int seat, int hand)
{
    if (const auto* h = clientview::viewSink.get(); h && h->modelcollideLocalContact)
        return h->modelcollideLocalContact(seat, hand);
    return {};
}
} // namespace modelcollide

namespace flatpress::detail
{
bool localWatch(int button)
{
    if (const auto* h = clientview::viewSink.get(); h && h->flatpressLocalWatch)
        return h->flatpressLocalWatch(button);
    return false;
}

void localFired(int buttonNum, int hand)
{
    if (const auto* h = clientview::viewSink.get(); h && h->flatpressLocalFired)
        h->flatpressLocalFired(buttonNum, hand);
}

bool localClaim(int player, int button)
{
    if (const auto* h = clientview::viewSink.get(); h && h->flatpressLocalClaim)
        return h->flatpressLocalClaim(player, button);
    return false;
}

ArmSample sampleArm(int h, bool reset)
{
    if (const auto* hk = clientview::viewSink.get(); hk && hk->flatpressSampleArm)
        return hk->flatpressSampleArm(h, reset);
    return {};
}

avatar::ElbowSteps stepsOf(int hand)
{
    if (const auto* h = clientview::viewSink.get(); h && h->flatpressStepsOf)
        return h->flatpressStepsOf(hand);
    return {};
}
} // namespace flatpress::detail

namespace flatlegsweep
{
void view(float yaw, glm::vec3& angles, glm::vec3& shift)
{
    if (const auto* h = clientview::viewSink.get(); h && h->flatlegsweepView)
        h->flatlegsweepView(yaw, angles, shift);
}
} // namespace flatlegsweep

namespace decals
{
long long laidCount()
{
    if (const auto* h = clientview::viewSink.get(); h && h->decalsLaidCount)
        return h->decalsLaidCount();
    return 0;
}
} // namespace decals

namespace modelobs
{
bool step(int num, float frameLength, Step& out)
{
    if (const auto* h = clientview::viewSink.get(); h && h->modelobsStep)
        return h->modelobsStep(num, frameLength, out);
    return false;
}

bool reacting(int num)
{
    if (const auto* h = clientview::viewSink.get(); h && h->modelobsReacting)
        return h->modelobsReacting(num);
    return false;
}
} // namespace modelobs

namespace playerhit
{
bool drawnBody(int num, const Pose& p, const glm::vec3& origin, avatar::Skeleton& k, glm::vec3& shift)
{
    if (const auto* h = clientview::viewSink.get(); h && h->playerhitDrawnBody)
        return h->playerhitDrawnBody(num, p, origin, k, shift);
    return false;
}
} // namespace playerhit

namespace disarmview
{
bool connected()
{
    if (const auto* h = clientview::viewSink.get(); h && h->disarmviewConnected)
        return h->disarmviewConnected();
    return false;
}

bool skinned(int num)
{
    if (const auto* h = clientview::viewSink.get(); h && h->disarmviewSkinned)
        return h->disarmviewSkinned(num);
    return false;
}

bool renderedVertices(int num, za::Vector<glm::vec3>& out)
{
    if (const auto* h = clientview::viewSink.get(); h && h->disarmviewRenderedVertices)
        return h->disarmviewRenderedVertices(num, out);
    out.clear();
    return false;
}
} // namespace disarmview

namespace drawnpose
{
Source bone(int num, int b, rigpose::Rigid& out, float& scale)
{
    if (const auto* h = clientview::viewSink.get(); h && h->drawnposeBone)
        return h->drawnposeBone(num, b, out, scale);
    return Source::None;
}

bool seen(int num, Seen& out)
{
    const auto* h = clientview::viewSink.get();
    return h && h->drawnposeSeen && h->drawnposeSeen(num, out);
}

bool armedMesh(int num, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals, za::U32* build)
{
    if (const auto* h = clientview::viewSink.get(); h && h->drawnposeArmedMesh)
        return h->drawnposeArmedMesh(num, out, normals, build);
    return false;
}

bool armedPoints(int num, const int* vertices, int count, glm::vec3* out)
{
    if (const auto* h = clientview::viewSink.get(); h && h->drawnposeArmedPoints)
        return h->drawnposeArmedPoints(num, vertices, count, out);
    return false;
}

bool armedMeshView(int num, const glm::vec3*& pos, const glm::vec3*& nor, za::SizeT& count, za::U32& build)
{
    if (const auto* h = clientview::viewSink.get(); h && h->drawnposeArmedMeshView)
        return h->drawnposeArmedMeshView(num, pos, nor, count, build);
    return false;
}

bool armedBox(int num, glm::vec3& lo, glm::vec3& hi, za::SizeT& count)
{
    if (const auto* h = clientview::viewSink.get(); h && h->drawnposeArmedBox)
        return h->drawnposeArmedBox(num, lo, hi, count);
    return false;
}
} // namespace drawnpose

namespace crosshair
{
bool target(glm::vec3& from, glm::vec3& dir, glm::vec3& at)
{
    if (const auto* h = clientview::viewSink.get(); h && h->crosshairTarget)
        return h->crosshairTarget(from, dir, at);
    return false;
}
} // namespace crosshair

namespace held
{
const za::Vector<glm::vec4>& fist(int hand)
{
    if (const auto* h = clientview::viewSink.get(); h && h->heldFist)
        return h->heldFist(hand);
    return clientview::emptyFist;
}

void fistInWorld(int hand, const glm::vec3& pos, const glm::vec3& angles, za::Vector<glm::vec4>& out)
{
    if (const auto* h = clientview::viewSink.get(); h && h->heldFistInWorld)
        h->heldFistInWorld(hand, pos, angles, out);
    else
        out.clear();
}

void traceEntity(int num)
{
    if (const auto* h = clientview::viewSink.get(); h && h->heldTraceEntity)
        h->heldTraceEntity(num);
}
} // namespace held

namespace agfeet
{
bool lookOf(int ent, Look& out)
{
    if (const auto* h = clientview::viewSink.get(); h && h->agfeetLookOf)
        return h->agfeetLookOf(ent, out);
    return false;
}
} // namespace agfeet

namespace selfshot
{
bool headsetOwner(int seat, int entity)
{
    if (const auto* h = clientview::viewSink.get(); h && h->selfshotHeadsetOwner)
        return h->selfshotHeadsetOwner(seat, entity);
    return false;
}

Capsules current()
{
    if (const auto* h = clientview::viewSink.get(); h && h->selfshotCurrent)
        return h->selfshotCurrent();
    return {};
}
} // namespace selfshot

namespace stealth
{
float hostedLight(const qmodel_s* world, const glm::vec3& point)
{
    if (const auto* h = clientview::viewSink.get(); h && h->stealthHostedLight)
        return h->stealthHostedLight(world, point);
    return -1.f;
}
} // namespace stealth

namespace axestick
{
Placement drawnPose(int seat, int hand, const qmodel_s* model, Pose& out)
{
    if (const auto* h = clientview::viewSink.get(); h && h->axestickDrawnPose)
        return h->axestickDrawnPose(seat, hand, model, out);
    return {};
}
} // namespace axestick

namespace avatar
{
float embedArmGapCmOf(int seatIndex, int hand)
{
    if (const auto* h = clientview::viewSink.get(); h && h->avatarEmbedArmGapCmOf)
        return h->avatarEmbedArmGapCmOf(seatIndex, hand);
    return 0.f;
}

float embedArmPastCmOf(int seatIndex, int hand)
{
    if (const auto* h = clientview::viewSink.get(); h && h->avatarEmbedArmPastCmOf)
        return h->avatarEmbedArmPastCmOf(seatIndex, hand);
    return 0.f;
}

void embedArmPastFromOf(int seatIndex, int hand, glm::vec3& seen, glm::vec3& eye)
{
    if (const auto* h = clientview::viewSink.get(); h && h->avatarEmbedArmPastFromOf)
        h->avatarEmbedArmPastFromOf(seatIndex, hand, seen, eye);
    else
        seen = eye = glm::vec3{0.f};
}
} // namespace avatar

namespace hitreact
{
bool drawnWeapon(int prop, glm::vec3& at, glm::vec3& fw, glm::vec3& up)
{
    if (const auto* h = clientview::viewSink.get(); h && h->hitreactDrawnWeapon)
        return h->hitreactDrawnWeapon(prop, at, fw, up);
    return false;
}

bool drawnWeaponVel(int prop, const glm::vec3& point, glm::vec3& vel)
{
    if (const auto* h = clientview::viewSink.get(); h && h->hitreactDrawnWeaponVel)
        return h->hitreactDrawnWeaponVel(prop, point, vel);
    return false;
}

bool drawnWeaponTurn(int prop, glm::vec3& turn, glm::vec3& off)
{
    if (const auto* h = clientview::viewSink.get(); h && h->hitreactDrawnWeaponTurn)
        return h->hitreactDrawnWeaponTurn(prop, turn, off);
    return false;
}

bool drawnArm(int ent, int side, glm::vec3& shoulder, glm::vec3& elbow, glm::vec3& hand)
{
    if (const auto* h = clientview::viewSink.get(); h && h->hitreactDrawnArm)
        return h->hitreactDrawnArm(ent, side, shoulder, elbow, hand);
    return false;
}

bool drawnHead(int ent, glm::vec3& head)
{
    if (const auto* h = clientview::viewSink.get(); h && h->hitreactDrawnHead)
        return h->hitreactDrawnHead(ent, head);
    return false;
}

bool ragdollWeaponStep(int num, const qmodel_s* src, const qmodel_s* weapon, int side, float scale, rigpose::Rigid& out)
{
    if (const auto* h = clientview::viewSink.get(); h && h->hitreactRagdollWeaponStep)
        return h->hitreactRagdollWeaponStep(num, src, weapon, side, scale, out);
    return false;
}
} // namespace hitreact

namespace rig2
{
bool drawnBone(int num, int b, glm::quat& rot, glm::vec3& pos, bool posedLegs)
{
    if (const auto* h = clientview::viewSink.get(); h && h->rig2DrawnBone)
        return h->rig2DrawnBone(num, b, rot, pos, posedLegs);
    return false;
}
} // namespace rig2

namespace agarms
{
int oldWays()
{
    if (const auto* h = clientview::viewSink.get(); h && h->agarmsOldWays)
        return h->agarmsOldWays();
    return 0;
}

bool drawnArmBone(int num, const qmodel_s* model, const ragdoll::Rig& rig, int bone, glm::quat& rot, glm::vec3& pos)
{
    if (const auto* h = clientview::viewSink.get(); h && h->agarmsDrawnArmBone)
        return h->agarmsDrawnArmBone(num, model, rig, bone, rot, pos);
    return false;
}

bool reachErr(int tag, float& missR, float& missL, float& second, glm::vec3* by)
{
    if (const auto* h = clientview::viewSink.get(); h && h->agarmsReachErr)
        return h->agarmsReachErr(tag, missR, missL, second, by);
    return false;
}

bool drawnHandFromHead(int num, int side, glm::vec3& out, int& frame)
{
    if (const auto* h = clientview::viewSink.get(); h && h->agarmsDrawnHandFromHead)
        return h->agarmsDrawnHandFromHead(num, side, out, frame);
    return false;
}
} // namespace agarms

namespace physicsview
{
bool strikeHand(StrikeHand& out)
{
    if (const auto* h = clientview::viewSink.get(); h && h->strikeHand)
    {
        h->strikeHand(out);
        return true;
    }
    return false;
}

float scale(int num)
{
    if (const auto* h = clientview::viewSink.get(); h && h->physicsviewScale)
        return h->physicsviewScale(num);
    return 0.f;
}

bool heldVertices(int h, const qmodel_s* model, za::FunctionRef<void(glm::vec3)> emit)
{
    if (const auto* hk = clientview::viewSink.get(); hk && hk->physicsviewHeldVertices)
        return hk->physicsviewHeldVertices(h, model, emit);
    return false;
}

Head head()
{
    if (const auto* h = clientview::viewSink.get(); h && h->physicsviewHead)
        return h->physicsviewHead();
    return {};
}
} // namespace physicsview

namespace adtank
{
int crossLocalHose(int seatIndex, int tank, int gun, const glm::vec3& p0, const glm::vec3& p1, float radius, glm::vec3& at, float& share)
{
    if (const auto* h = clientview::viewSink.get(); h && h->adtankCrossLocalHose)
        return h->adtankCrossLocalHose(seatIndex, tank, gun, p0, p1, radius, at, share);
    return -2;
}
} // namespace adtank

namespace agshotmeasure
{
Observation observed(int num, int prop)
{
    if (const auto* h = clientview::viewSink.get(); h && h->agshotmeasureObserved)
        return h->agshotmeasureObserved(num, prop);
    return {};
}
} // namespace agshotmeasure

namespace armrun::hosted
{
bool runningArms(int seat)
{
    if (const auto* h = clientview::viewSink.get(); h && h->armrunRunningArms)
        return h->armrunRunningArms(seat);
    return false;
}

bool armsInTurn(int seat)
{
    if (const auto* h = clientview::viewSink.get(); h && h->armrunArmsInTurn)
        return h->armrunArmsInTurn(seat);
    return false;
}

void noteSwish(int seat)
{
    if (const auto* h = clientview::viewSink.get(); h && h->armrunNoteSwish)
        h->armrunNoteSwish(seat);
}
} // namespace armrun::hosted

namespace localeffects
{
bool connected()
{
    if (const auto* h = clientview::viewSink.get(); h && h->localeffectsConnected)
        return h->localeffectsConnected();
    return false;
}

glm::vec3 revolver(int seat, int what, int entity, int part)
{
    if (const auto* h = clientview::viewSink.get(); h && h->localeffectsRevolver)
        return h->localeffectsRevolver(seat, what, entity, part);
    return glm::vec3{-1.f};
}

void throwAim(int seat, int hand, const glm::vec3& at)
{
    if (const auto* h = clientview::viewSink.get(); h && h->localeffectsThrowAim)
        h->localeffectsThrowAim(seat, hand, at);
}

glm::vec3 releaseShift(int seat, int hand)
{
    if (const auto* h = clientview::viewSink.get(); h && h->localeffectsReleaseShift)
        return h->localeffectsReleaseShift(seat, hand);
    return glm::vec3{0.f};
}

void animation(int seat, const char* event, int hand, const char* detail)
{
    if (const auto* h = clientview::viewSink.get(); h && h->localeffectsAnimation)
        h->localeffectsAnimation(seat, event, hand, detail);
}

selfcollide::FlameTouch flameTouch(int seat, const glm::vec3& a, const glm::vec3& b, float radius, unsigned mask, int hand, int torch)
{
    if (const auto* h = clientview::viewSink.get(); h && h->localeffectsFlameTouch)
        return h->localeffectsFlameTouch(seat, a, b, radius, mask, hand, torch);
    return {};
}
} // namespace localeffects

namespace ragdoll
{
bool drawnTugStretch(int num, int hand, float& factor, float& gap, float& gapWithout)
{
    if (const auto* h = clientview::viewSink.get(); h && h->ragdollDrawnTugStretch)
        return h->ragdollDrawnTugStretch(num, hand, factor, gap, gapWithout);
    return false;
}
} // namespace ragdoll

namespace bloodstream
{
float bladeWoundAge(int blade)
{
    if (const auto* h = clientview::viewSink.get(); h && h->bloodstreamBladeWoundAge)
        return h->bloodstreamBladeWoundAge(blade);
    return 0.f;
}
} // namespace bloodstream

namespace gadget
{
float panelBoardRead(const char* text, float x, float y, float w, float h, int what)
{
    if (const auto* hk = clientview::viewSink.get(); hk && hk->gadgetPanelBoardRead)
        return hk->gadgetPanelBoardRead(text, x, y, w, h, what);
    return 0.f;
}
} // namespace gadget

namespace shock
{
int surfaceDrawCount()
{
    if (const auto* h = clientview::viewSink.get(); h && h->shockSurfaceDrawCount)
        return h->shockSurfaceDrawCount();
    return 0;
}
} // namespace shock

} // namespace qvr
