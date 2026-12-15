#include "vr_anchor_text.hpp"
#include <glm/vec3.hpp>
#include <stdlib.h> // strtof

namespace qvr::anchor
{
// Anchor text: "x y z" (separated by spaces, tabs, commas or '_', a motion take header's: vr_motion.cpp).

[[nodiscard]] bool parsePoint(const char* text, glm::vec3& point)
{
    float       n[3]{};
    int         count = 0;
    const char* p     = text ? text : "";
    while (count < 3)
    {
        while (*p == ' ' || *p == '\t' || *p == ',' || *p == '_')
        {
            p++;
        }
        char*       end = nullptr;
        const float f   = strtof(p, &end);
        if (!*p || end == p)
        {
            break;
        }
        n[count++] = f;
        p          = end;
    }
    point = {n[0], n[1], n[2]};
    return count == 3;
}

bool isAnchor(const char* text)
{
    glm::vec3 p;
    return parsePoint(text, p);
}

} // namespace qvr::anchor
