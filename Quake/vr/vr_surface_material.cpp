#include "vr_surface_material.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/String/String.hpp"
#include <ctype.h>
namespace qvr::debris
{
namespace
{
// Materials by texture name

struct Rule
{
    const char* pattern;
    Material    material;
    bool        prefix; // else anywhere in the name
};

// First match wins. Names are compared lowercased, without an animation's "+0"/"+a" or a fence's "{".
constexpr Rule rules[] = {
    {"sky", Material::None, true},
    {"trigger", Material::None, true},
    {"clip", Material::None, true},
    {"skip", Material::None, true},
    {"hint", Material::None, true},
    {"origin", Material::None, true},
    // Brick before anything else that a brick texture's name may hold (a "wbrick", a "bricka").
    {"brick", Material::Brick, false},
    {"city2_", Material::Brick, true}, // id's city2_1..8: brick walls, red, yellow, blue, sooty
    {"city1_4", Material::Brick, true},
    // Rough stone walls: rocks come off them.
    {"wall14", Material::Fieldstone, true},
    {"church1_2", Material::Fieldstone, true},
    {"city6_7", Material::Fieldstone, true},
    {"city6_8", Material::Fieldstone, true},
    {"cobble", Material::Fieldstone, false},
    {"rubble", Material::Fieldstone, false},
    // The ground.
    {"grass", Material::Natural, false},
    {"ground", Material::Natural, false},
    {"wgrnd", Material::Natural, true},
    {"dirt", Material::Natural, false},
    {"mud", Material::Natural, false},
    {"sand", Material::Natural, false},
    {"gravel", Material::Natural, false},
    {"moss", Material::Natural, false},
    {"cliff", Material::Natural, false},
    {"earth", Material::Natural, false},
    {"wswamp1", Material::Natural, true}, // roots in the earth
    // ("rock" followed by digits and "_" or the end: rock1_2, rock4_1; not rock0sid or rockettop, which are machines)
    // Dressed stone.
    {"wswamp2", Material::Masonry, true},
    {"wiz1_", Material::Masonry, true},
    {"stone", Material::Masonry, false},
    {"city4_", Material::Masonry, true},
    {"city3_", Material::Masonry, true},
    {"city5_", Material::Masonry, true},
    {"afloor", Material::Masonry, true},
    {"wall9", Material::Masonry, true},
    {"church", Material::Masonry, true},
    {"column", Material::Masonry, true},
    {"arch", Material::Masonry, true},
    {"altar", Material::Masonry, true},
    {"marble", Material::Masonry, false},
    // Nothing comes off these.
    {"wood", Material::Wood, false},
    {"crate", Material::Wood, true},
    {"metal", Material::Metal, false},
    {"met", Material::Metal, false},
    {"tech", Material::Metal, false},
    {"comp", Material::Metal, false},
    {"cop", Material::Metal, false},
    {"plat", Material::Metal, false},
    {"light", Material::Metal, false},
    {"door", Material::Metal, false},
    {"exit", Material::Metal, false},
    {"switch", Material::Metal, false},
    {"button", Material::Metal, false},
    {"twall", Material::Metal, true},
    {"uwall", Material::Metal, true},
    {"sfloor", Material::Metal, true},
    {"slip", Material::Metal, true},
    {"_box_", Material::Metal, true}, // the explosive boxes' "+0_box_side", "+0_box_top" (a climbing hand's tap on them)
    {"window", Material::Other, false},
};

[[nodiscard]] za::String cleanName(const char* texture)
{
    za::String s = texture ? texture : "";
    if (!s.empty() && (s[0] == '+' || s[0] == '-') && s.size() > 2)
    {
        s = s.substrByPosLen(2); // an animation's frame: "+0lava"
    }
    if (!s.empty() && s[0] == '{')
    {
        s = s.substrByPosLen(1);
    }
    for (char& c : s)
    {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

} // namespace

za::U64 hashString(const char* s, za::U64 h)
{
    for (; *s; s++)
    {
        h = (h ^ static_cast<unsigned char>(*s)) * 1099511628211ull;
    }
    return h;
}

Material materialOf(const char* texture)
{
    const za::String s = cleanName(texture);
    if (s.empty() || s[0] == '*' || s[0] == '!')
    {
        return Material::None; // liquids
    }
    if (!ZA_STRNCMP(s.cStr(), "rock", 4) && s.size() > 4 && isdigit(static_cast<unsigned char>(s[4])))
    {
        za::SizeT i = 4;
        while (i < s.size() && isdigit(static_cast<unsigned char>(s[i])))
        {
            i++;
        }
        if (i == s.size() || s[i] == '_')
        {
            return Material::Natural;
        }
    }
    for (const Rule& r : rules)
    {
        const bool hit = r.prefix ? !ZA_STRNCMP(s.cStr(), r.pattern, ZA_STRLEN(r.pattern))
                                  : s.find(r.pattern) != za::StringView::nPos;
        if (hit)
        {
            return r.material;
        }
    }
    return Material::Other;
}

const char* materialName(Material m)
{
    switch (m)
    {
        case Material::None:
            return "none";
        case Material::Natural:
            return "natural";
        case Material::Fieldstone:
            return "fieldstone";
        case Material::Masonry:
            return "masonry";
        case Material::Brick:
            return "brick";
        case Material::Metal:
            return "metal";
        case Material::Wood:
            return "wood";
        default:
            return "other";
    }
}

} // namespace qvr::debris
