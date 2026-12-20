#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Base/IntTypes.hpp"
struct qmodel_s;
namespace qvr::mocktargets
{
struct Targets;
}
namespace qvr::grass::slidetest::fixture
{
struct Actors;
}
#ifdef QVR_SERVER_TU
namespace qvr::seat
{
void registerSpreadCommands(); // spawnspread: vr_spawn_spread_test (vr_spawnspread_test.cpp)
void spreadTestFrame();
} // namespace qvr::seat
#endif
namespace qvr::magholstertest
{
struct HolsterView;
}
namespace qvr::walljump
{
struct Fixture;
#ifdef QVR_SERVER_TU
extern const Fixture serverFixture;
#endif
} // namespace qvr::walljump
namespace qvr::teleportfixture
{
struct Fixture;
#ifdef QVR_SERVER_TU
extern const Fixture serverFixture;
#endif
} // namespace qvr::teleportfixture
namespace qvr::ledges
{
struct Fixture;
#ifdef QVR_SERVER_TU
extern const Fixture serverFixture;
#endif
} // namespace qvr::ledges
namespace qvr::climbrope
{
struct Fixture;
#ifdef QVR_SERVER_TU
extern const Fixture serverFixture;
#endif
} // namespace qvr::climbrope
namespace qvr::flatmove::probe
{
struct Fixture;
#ifdef QVR_SERVER_TU
extern const Fixture serverFixture;
#endif
} // namespace qvr::flatmove::probe
namespace qvr::motion
{
struct Recorder;
#ifdef QVR_SERVER_TU
extern const Recorder serverRecorder;
#endif
} // namespace qvr::motion
namespace qvr::motion::stage
{
struct Stage;
#ifdef QVR_SERVER_TU
extern const Stage serverStage;
#endif
} // namespace qvr::motion::stage
namespace qvr::seatsync
{
struct Fixture;
}
namespace qvr::seatobs
{
struct Identity
{
    int  entity{};
    int  colors{};
    char name[32]{};
};
// Shared test operations where a client seat and a server slot are distinct.
bool signedOn(int seat);
int  seatLimit();
void aim(int seat, float yaw, float pitch);
bool drawnPose(int seat, int entity, const qmodel_s* model, float (&origin)[3], float (&angles)[3]);
void requestJoin(int pad, bool desk);
struct Mode
{
    float deathmatch, coop;
};
struct Spawn
{
    float     health{-1.f}, dead{-1.f};
    glm::vec3 origin{};
    float     distance{};
};
struct Player
{
    float    origin[3]{}, velocity[3]{}, mins[3]{}, maxs[3]{}, angles[3]{}, view_ofs[3]{}, v_angle[3]{}, ammo_rockets{};
    float    health{}, ammo_nails{}, ammo_shells{}, items{}, weapon{};
    bool     god{}, present{}, grounded{}, walking{}, action{};
    explicit operator bool() const
    {
        return present;
    }
};
inline constexpr int deskFields = 39;
// Only diagnostic and test drivers need these synchronous local host operations.
struct Fixture
{
    void (&probeClimb)(int seat);
    void (&tryHold)(int seat);
    void (&drawNav)(const glm::vec3& eye);
    void (&drawHoles)(const glm::vec3& eye, float yaw);
    void (&drawLedgeZones)(int seat, float yaw, float& lastEdge);
    void (&timeProbe)(int seat, double clientTime);
    void (&timeEntity)();
    double (&studioRate)();
    bool (&boreBy)(int seat);
    void (&buzz)(int seat);
    int (&clip)(int seat);
    void (&damageEntity)(int num, int attacker, float amount);
    bool (&deskMove)(int seat, float (&out)[deskFields]);
    bool (&enterExit)(int seat);
    int (&findGrunt)();
    float (&forwardMove)(int seat);
    void (&gibGrunt)(int grunt);
    void (&hit)(int seat, int attacker);
    Identity (&identity)(int seat);
    void (&knock)(int seat);
    bool (&lamp)(int seat, float& distance);
    bool (&localHands)(int seat, int entity);
    void (&maintainHealth)(int seat);
    Mode (&mode)();
    int (&moveType)(int seat);
    float (&movement)(int seat);
    bool (&obituary)(int from, int to);
    bool (&onRungs)(int seat);
    void (&place)(int seat, glm::vec3 pos, bool stop);
    void (&placeBeside)(int anchor, int visitor);
    Player (&player)(int seat);
    int (&playerSlot)(int seat);
    bool (&playing)();
    void (&printGear)();
    void (&protect)(int seat);
    bool (&sameWorld)(const qmodel_s* world);
    bool (&sendLookMessages)();
    void (&setHealth)(int seat, float h);
    void (&setInventory)(int seat, float health, float nails);
    void (&setNoclip)(int seat, bool enabled);
    void (&setShoulder)(int seat, float weapon, float flags, float* previous);
    void (&setSpeed)(int seat, float speed);
    float (&shells)(int seat);
    bool (&slotActive)(int slot);
    Spawn (&spawn)(int seat);
    bool (&spawnPickup)(const glm::vec3& at);
    int (&spawned)(Spawn* out);
    float (&speed)(int seat);
    bool (&teleport)(int seat, glm::vec3& target);
    bool (&toolsUse)(int seat);
    void (&walk)(int seat);
    const walljump::Fixture&        jump;
    const teleportfixture::Fixture& teleportTests;
    const ledges::Fixture&          ledges;
    const climbrope::Fixture&       rope;
    const flatmove::probe::Fixture& flatMove;
    const motion::Recorder&         recorder;
    const motion::stage::Stage&     stage;
    bool (&ghostTarget)(int seat, const char* wanted, glm::vec3& target);
    const seatsync::Fixture& sync;

    // Interactive tests advance at their existing client-frame milestones.
    const grass::slidetest::fixture::Actors& grassActors;
    void (&spreadFrame)();
    void (&restockFrame)();
    void (&pushFrame)(const char* world);
    void (&magFrame)(magholstertest::HolsterView);
    bool (&classicRules)();
    int (&carrierOf)(int num);
    int (&heldCode)(int hand);
    int (&stowCode)();
    const struct WorldProbes&   world;
    const mocktargets::Targets& mock;
    void (&seedNextMap)(za::U64);
    void (&seedNow)(za::U64);
};
const Fixture& fixture();
#ifdef QVR_SERVER_TU
void registerFixtures();
// Implemented by the mixed headset/desktop fixture.
bool  toolsUse(int seat);
bool  spawnPickup(const glm::vec3& at);
float forwardMove(int seat);
float movement(int seat);
float speed(int seat);
int   clip(int seat);
bool  deskMove(int seat, float (&out)[deskFields]);
void  attach(const Fixture& host);
#endif
} // namespace qvr::seatobs
