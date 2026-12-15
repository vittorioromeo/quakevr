// Local debug readings for the views of a hosted game.
#pragma once
#include <glm/vec3.hpp>
namespace qvr::dirparryviz
{
struct Segment
{
    int       kind;
    glm::vec3 a, b;
};
struct Span
{
    int       num;
    glm::vec3 a, b, a0, b0;
};
struct Verdict
{
    int       verdict;
    glm::vec3 at, score, angle, contact, marks, more;
};
void  observe(const Segment& line);
float observe(double now, const Span& span);
bool  observe(double now, const Verdict& note);
} // namespace qvr::dirparryviz
