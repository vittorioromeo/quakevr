#include "q_types.h"
#include "q_defs.h"
#include "gl_model.h"
#include "vr_grip_geometry.hpp"
#include "vr_attach.hpp"
#include "vr_grasp.hpp"
#include "vr_model_space.hpp"
#include "vr_weapon_geometry.hpp"
#include "vr_weapons.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/geometric.hpp>
using namespace qvr;
bool qvr::modelgrip::weaponLocalGeometry(qmodel_t* model, glm::vec3& muzzle, glm::vec3& butt, glm::vec3& second, int& secondType)
{
    const int slot = model && model->type == mod_alias ? weapons::slotForModel(model) : -1;
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return false;
    }
    // Drawn as a weapon lying (or held by a monster) is, at the origin unturned: its own frame (x forward, y left, z up).
    const glm::vec3 zero{0.f};
    muzzle = modelspace::muzzle(model, slot, zero, zero);
    // Its butt: the middle of its points within a unit of its rearmost along the line from its handle to the muzzle.
    butt                 = glm::vec3{0.f};
    const glm::vec3 axis = glm::normalize(muzzle + glm::vec3{0.f, 0.f, 1e-6f});
    if (const grasp::Shape* shape = grasp::modelShape(model, 0))
    {
        glm::mat4 m;
        modelspace::baseMatrix(model, zero, zero, false, nullptr, &m[0][0]);
        float rear = 1e30f;
        for (const grasp::Triangle& t : shape->tris)
        {
            for (const glm::vec3& p : t.p)
            {
                rear = za::min(rear, glm::dot(glm::vec3{m * glm::vec4{p, 1.f}}, axis));
            }
        }
        glm::vec3 sum{0.f};
        int       n = 0;
        for (const grasp::Triangle& t : shape->tris)
        {
            for (const glm::vec3& p : t.p)
            {
                const glm::vec3 v{m * glm::vec4{p, 1.f}};
                if (glm::dot(v, axis) <= rear + 1.f)
                {
                    sum += v;
                    n++;
                }
            }
        }
        butt = n > 0 ? sum / static_cast<float>(n) : glm::vec3{0.f};
    }
    (void)secondGrip(model, second, secondType); // (1 a point; 2 a Cup's under the handle; 0 none)
    return true;
}

bool qvr::attach::fromMuzzle(qmodel_t* model, int kind, int what, glm::vec3& out)
{
    out                        = glm::vec3{0.f};
    const int             slot = model ? weapons::slotForModel(model) : -1;
    const Mount           m    = mount(slot, kind);
    const KindInfo* const k    = info(kind);
    glm::vec3             muzzle{0.f}, butt{0.f}, second{0.f};
    int                   secondType = 0;
    if (!m.fits || !k || !modelgrip::weaponLocalGeometry(model, muzzle, butt, second, secondType))
    {
        return false;
    }
    // (onGun's point is in the model's own units: lyingModelPoint, not baseMatrix, which takes the file's raw vertices)
    const glm::vec3 zero{0.f};
    const glm::vec3 pt = onGun(m, what == 2 ? k->tip : what == 3 ? k->base : glm::vec3{0.f});
    out                = view::lyingModelPoint(model, zero, zero, pt) - muzzle;
    return true;
}
