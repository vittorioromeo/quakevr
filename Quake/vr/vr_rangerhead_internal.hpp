// Shared geometry and packed skin layout. Only the local view owns GPU objects.
#pragma once
#include "vr_model_fwd.hpp"
#include "q_defs.h"
#include "q_limits.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include "Zancle/Container/Vector.hpp"

namespace qvr::rangerhead::detail
{
constexpr const char* detailShader = "vrrangerhead";
constexpr float       detailU0     = 0.008f;
constexpr float       detailU1     = 0.492f;
constexpr float       detailV0     = 0.447f;
constexpr float       detailV1     = 0.496f;
constexpr float       destU0       = 0.016f;
constexpr float       destU1       = 0.484f;
constexpr float       destV0       = 0.447f;
constexpr float       destV1       = 0.484f;
constexpr int         skinLast     = 127;
constexpr int         faceFirst    = 116;

struct Placed
{
    qmodel_t* mod{nullptr};
    char      name[MAX_QPATH]{};
    int       meshVerts{0}; // the mesh's vertex count (which of the model's meshes)
    int       first{0};     // his first vertex in it (the detailed head: in his own mesh, the model's last)
    bool      detailed{false};
    bool      flip{false}; // his triangles turned over in it
    float     scale{1.f};  // the first version's place: ranger.pos * scale + offset
    glm::vec3 offset{0.f};
    glm::vec3 pivot{0.f};                // there, the bottom of his head at its middle
    float     ringDropMax{0.f};          // how far the neck's top ring may go down
    za::Vector<unsigned short> ring;     // the neck's top ring's vertices (the placeholder's jaw, narrowed)
    za::Vector<glm::vec3>      ringBase; // and where they were
};

struct Rect
{
    float x0{0.f};
    float y0{0.f};
    float x1{1.f};
    float y1{1.f};
};

struct Ranger
{
    bool looked{false}; // vr_body_ranger_head latched and the ranger looked for (once a session: the first body loaded)
    bool on{false};     // the option, as latched
    bool ok{false};     // found and its head taken
    bool detailed{false}; // Quake VR's detailed head (a mesh and skin of its own), else Quake's (painted on the body's)
    za::Vector<glm::vec3>      pos;  // the head's vertices (units, stand1), the cap's last
    za::Vector<glm::vec2>      src;  // their texels in his skin (continuous: s + 0.5; the back half's past skinW / 2)
    za::Vector<unsigned short> tris; // three a triangle, into pos
    glm::vec3                  mins{0.f};
    glm::vec3                  maxs{0.f};
    za::Vector<unsigned char>  skin;     // skin 0, palette indices
    za::Vector<unsigned char>  faceMask; // 1 where `skin` is his skin (faceSkin: the skin mask's R)
    int                        skinW{0};
    int                        skinH{0};
    Rect                       half[2]; // the texels his front (0) and back (1) halves take
    char                       path[MAX_OSPATH]{};
    // The detailed head (packDetailed): his skin's islands (their texels, `from`) side by side in the body's head block
    // (`to`, the body's texture coordinates), his vertices' coordinates there (`st`: the wound masks are the body's,
    // read there) and his skin laid out so (`packed`, packedW x packedH, palette indices: the mesh's own texture).
    struct Island
    {
        Rect from;
        Rect to;
    };
    za::Vector<Island>        islands;
    za::Vector<glm::vec2>     st;
    za::Vector<unsigned char> packed;
    int                       packedW{0};
    int                       packedH{0};
    za::Vector<Placed>        placed;
};

Ranger& loaded();
void    paint(const char* name, unsigned char* pixels, int width, int height, const unsigned* palette);
} // namespace qvr::rangerhead::detail
