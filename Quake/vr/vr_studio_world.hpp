#pragma once
#include <glm/vec3.hpp>
namespace qvr::rigstudio::scene
{
struct Stage;
struct Census;
} // namespace qvr::rigstudio::scene
namespace qvr::rigstudio::grid
{
struct Member;
}
namespace qvr::deathstudio
{
struct Scene;
}
namespace qvr::ragtool::physics
{
struct Show;
}
namespace qvr::coopmarkers::hosted
{
struct Player;
}
namespace qvr::wavecatalog
{
struct Catalogue;
struct Playback;
} // namespace qvr::wavecatalog
namespace qvr::studio
{
struct World
{
    struct Rig
    {
        bool (*previewPoint)(int seat, glm::vec3& at, float& facing);
        bool (*findStage)(int seat, rigstudio::scene::Stage&);
        bool (*protect)(int seat, bool enable);
        bool (*valid)(int subject);
        bool (*angle)(int prop, const glm::vec3& at, float& error);
        rigstudio::scene::Census (*census)(int subject);
        int (*spawn)(int seat, const char* name, bool armed, int weapon, int weapon2, const glm::vec3& at, const glm::vec3& angles);
        void (*hold)(int subject, float yaw, bool armed, const glm::vec3& aim, bool on, bool dazzle, bool live, int bayonet);
        bool (*readStrikeTiming)(int subject, float (&times)[4]);
        void (*readSubjectPlacement)(int subject, glm::vec3& origin, float& yaw);
    } rig;

    struct Grid
    {
        int (*spawn)(int seat, int kind, int right, int left, const glm::vec3& at, float yaw);
        bool (*remove)(int ent, int seat);
        void (*hold)(const rigstudio::grid::Member* members, int count, float yaw, const glm::vec3& at, bool aim, bool dazzle);
        int (*countStandIns)(int* strays, bool (*owned)(int));
        int (*sweepStrays)(int seat, bool (*owned)(int));
    } grid;

    struct Death
    {
        void (*tick)(deathstudio::Scene&, int seat);
        void (*selectPoint)(deathstudio::Scene&, const glm::vec3& direction, const glm::vec3& camera);
        void (*endWatch)(int seat);
        float (*deathKind)(int subject);
        bool (*focus)(int subject, glm::vec3& at);
        void (*drawPhysics)(int subject, const ragtool::physics::Show&);
    } death;

    bool (*arrangeLineup)(int seat, const char* name, int kind, int options, float turn);
    void (*reportSequences)(int clientCount, int studioEntity);

    struct Checks
    {
        void (*crowd)(int upTo);
        void (*launchPlayer)(int seat, float up);
        int (*nearestMonster)(int seat, bool alive, glm::vec3& at);
        void (*damageFlash)(int seat, int amount);
        coopmarkers::hosted::Player (*playerAt)(int slot);
        bool (*fits)(const glm::vec3&);
        float (*sightFraction)(const glm::vec3&, const glm::vec3&);
        void (*pin)(int slot, const glm::vec3&);
        void (*setTeamRow)(int slot, int row);
        int (*observeLineup)(const char* spawn, glm::vec3 (&now)[24], int& weaponsHeld);
    } checks;
    struct Map
    {
        void (*refresh)(wavecatalog::Catalogue&);
        wavecatalog::Playback (*playback)();
        bool (*saveForRelight)();
        bool (*savedForRelight)();
    } map;
};

// This port has no transport and is absent on a client visiting a remote game.
[[nodiscard]] const World* local();
#ifdef QVR_CLIENT_TU
[[nodiscard]] bool canOpen(const char* tool);
#endif
#ifdef QVR_SERVER_TU
void install(const World&);
void registerWorld();
#endif
} // namespace qvr::studio
