// No map or renderer required. Run the same queries on both host binaries.
#ifndef QVR_NO_TESTS
    #include "vr_playerhit_geometry.hpp"
    #include "vr_hose_geometry.hpp"
    #include "vr_selfcollide.hpp"
    #include "vr_testkit.hpp"
    #include "vr_region_shared.h"
    #include <glm/geometric.hpp>

namespace qvr::playerhit
{
void contactTest_f()
{
    testkit::Tally  tally;
    const auto      check = [&](bool ok, const char* why) { tally.check(ok, "contacts", why); };
    const glm::vec3 origin{120.f, -80.f, 24.f};
    Pose            pose;
    pose.head = {0.f, 0.f, 28.f};
    for (int h = 0; h < 2; ++h)
    {
        pose.hasHand[h] = true;
        pose.hand[h]    = {18.f, h ? -13.f : 13.f, 18.f};
    }
    Shape shape;
    build(pose, origin, shape);
    const auto shot = [&](const glm::vec3& point, int want)
    {
        const glm::vec3 side{0.f, 40.f, 0.f};
        glm::vec3       hit, normal;
        float           t;
        int             zone;
        return segment(shape, point - side, point + side, 0.f, 1.f, t, hit, normal, zone) && zone == want;
    };
    check(shape.n == 12 && shot(shape.c[0].a, VR_REGION_HEAD), "standing head and feet");
    check(shot(shape.c[3].b, VR_REGION_ARM), "extended arm");
    check(shot(shape.c[5].b, VR_REGION_LEG), "ankle");
    const auto hips = shape.c[1].b;
    pose.head.y     = 10.f;
    pose.lean       = 1.f;
    build(pose, origin, shape);
    check(shape.c[1].a.y - shape.c[1].b.y > 6.f, "lean keeps hips under the body");
    shape     = {};
    pose.head = {0.f, 0.f, 10.f};
    build(pose, origin, shape);
    check(shape.c[1].b.z < hips.z - 8.f && shape.c[1].b.z > 0.f, "seated pelvis above floor");
    pose.prone  = true;
    pose.head.z = -14.f;
    build(pose, origin, shape);
    check(shape.c[1].b.x < shape.c[1].a.x - 12.f && shape.c[5].b.x < shape.c[1].b.x - 20.f, "prone torso and legs");
    check(shot((shape.c[1].a + shape.c[1].b) * 0.5f, VR_REGION_BODY), "shot through prone torso");
    pose.prone  = false;
    pose.head.z = 28.f;
    for (int h = 0; h < 2; ++h)
    {
        const auto p     = origin + pose.hand[h];
        const auto touch = [&](int hand, unsigned mask) { return flameContact(pose, origin, p, p, 0.2f, hand, mask); };
        check(touch(-1, 3).parts == (1u << h), "map flame touches the right hand of the pair");
        check(touch(h, 3).parts == 1 && touch(h, 3).deepest == 0, "holding hand can drop without self-burn");
        check(touch(1 - h, 3).deepest == 2, "other hand can burn after handoff");
        check(!touch(-1, 48).parts, "body-only mask excludes hands");
        check(!flameContact(pose, origin + glm::vec3{50.f, 0.f, 0.f}, p, p, 1.f, h, 63).parts, "no cross-player contact");
    }

    glm::vec3       line[adtank::hoseNodes];
    const glm::vec3 a{0.f, 0.f, 12.f}, b{20.f, 0.f, 12.f};
    struct Floor
    {
        bool  startsolid;
        float fraction;
    };
    adtank::tether(line, a, b, 25.f, 0.35f, [](auto, auto) { return Floor{false, 1.f}; });
    glm::vec3  at;
    float      share;
    const auto cuts = [&](float z)
    { return adtank::crossLine(line, {10.f, -2.f, z}, {10.f, 2.f, z}, 0.35f, at, share) == 1; };
    check(cuts(4.5f) && share > 0.48f && share < 0.52f, "blade crosses slack hose at its midpoint");
    check(!cuts(12.f), "empty chord above the hose");
    adtank::tether(line, a, b, 25.f, 0.35f, [](auto, auto) { return Floor{false, 0.3f}; });
    check(cuts(10.f), "floor limits hose sag");
    tally.verdict("contacts");
}
} // namespace qvr::playerhit
#endif
