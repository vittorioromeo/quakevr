#pragma once
#include "vr_hitmodel.hpp"
#include "vr_playerhit.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
struct qmodel_s;
namespace qvr::hitmodel::detail
{
struct Event
{
    double                  when{0.};
    bool                    hit{false};
    Class                   klass{Class::Guns};
    int                     num{0};
    glm::vec3               a{0.f}, b{0.f}; // the segment (to its hit)
    glm::vec3               point{0.f}, surface{0.f}, normal{0.f};
    za::Array<glm::vec3, 3> tri{};
    float                   grow{0.f};
    za::Vector<glm::vec3>   wire; // the model as drawn then (3 a triangle)
};
constexpr double eventLife = 4.;
struct Zone
{
    int       num{0};
    int       zone{0};
    glm::vec3 lo{0.f}, hi{0.f};
    float     radius{0.f};
};
struct ZoneVertex
{
    glm::vec3 rest, drawn;
};
using ZonePolygon = za::Vector<ZoneVertex>;
struct ZoneSample
{
    int       num, region;
    glm::vec3 rest;
    int       part;
};
struct ZoneReport
{
    za::Vector<ZoneSample> zoneSamples;
    bool zoneSampling = false; // painting positional damage's regions (animatedZones): their pieces are vr_hitzones_check's samples
    int zonePart   = -1; // ... the triangle being painted's body part (cornersRegion; -1 none): its samples'
    int zoneModels = 0, zoneFallbacks = 0;
    za::Array<int, 5> zonePieces{};        // (body, head, extremities, legs; melee beheading's)
    int               zoneDecapModels = 0; // models whose melee beheading zone is painted on as drawn
    za::U32           zonePoseHash    = 0;
};
using EachTriangle = za::FunctionRef<void(const ZonePolygon&, int)>;
bool standingTriangles(int num, const qmodel_s* model, const za::Vector<glm::vec3>& drawn, EachTriangle each);
bool hostedShape(int num, playerhit::Shape& s, glm::vec3& origin);
const za::Vector<Event>& recentEvents(double now);
const za::Vector<Zone>*  recentZones();
const ZoneReport&        zoneReport();

struct FrameInfo
{
    glm::vec3 origin;
    int       previouspose, currentpose;
    double    lerpstart;
    int       lerpflags;
    double    time;
    glm::vec3 angles, currentangles, previousangles, previousorigin, currentorigin;
    double    movelerpstart;
};
using TriangleReader = bool (*)(int, const qmodel_s*, FrameInfo&, za::Vector<glm::vec3>&);
using CaptureReader  = bool (*)(double, const int*, int, glm::vec3*);
void checkView(bool connected, TriangleReader triangles);
void checkZones(bool connected, const ZoneReport& report);
void watchLerp(void (*watchEntity)(int));
void sampleDraw(int num, double time, const DrawnLerp& drawn, const DrawnLerp& armour, CaptureReader capturedPoints);
struct WatchFrame
{
    int    num{0};
    double lastTime{-1.0};
};
const WatchFrame& watchedFrame();
struct Tools
{
    decltype(standingTriangles)& standingTriangles;
    decltype(hostedShape)&       hostedShape;
    decltype(recentEvents)&      recentEvents;
    decltype(recentZones)&       recentZones;
    decltype(checkView)&         checkView;
    decltype(checkZones)&        checkZones;
    decltype(watchLerp)&         watchLerp;
    decltype(sampleDraw)&        sampleDraw;
    decltype(watchedFrame)&      watchedFrame;
};
} // namespace qvr::hitmodel::detail
