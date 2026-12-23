#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Vocabulary/FunctionRef.hpp"
struct client_s;
namespace qvr
{
class SeatCtx;
namespace mapui
{
// Only the setting key and placement are shared. Its value, text and
// whether a VR-only setting is greyed out belong to the viewing seat.
struct Button
{
    char      key[32]{};
    glm::vec3 at{};
    float     yaw{};
};
struct Label
{
    int       num{}, id{};
    glm::vec3 at{}, origin{};
};
using Buttons = za::FunctionRef<void(const Button&)>;
using Labels  = za::FunctionRef<void(const Label&)>;
struct Queries
{
    int (*buttons)(Buttons, int start);
    void (*labels)(Labels, int start);
    void (*drawCheck)(int seat);
    void (*monsters)(za::FunctionRef<void(const char*, const glm::vec3&, const glm::vec3&)>);
};
constexpr int page = 16;
#ifdef QVR_SERVER_TU
void install(const Queries&);
int  buttons(Buttons, int start);
void write(client_s& client, int slot);
#endif
#ifdef QVR_CLIENT_TU
void screens(const SeatCtx&, Buttons);
void labels(const SeatCtx&, za::FunctionRef<void(const glm::vec3&, int)>);
void parse(const SeatCtx&, bool buttons);
#endif
const Queries* local();
} // namespace mapui
} // namespace qvr
