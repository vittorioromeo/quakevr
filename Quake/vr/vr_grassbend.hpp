// vr_grassbend.hpp -- the grass's bend map (grassv2): a top-down map round the view of what bends and crushes the
// blades, each texel the push (a direction on the floor and its strength), the crush, the bottom of what did it, when
// and how long it takes to spring back. Every frame the benders are splatted into it as shapes (a circle per foot,
// a body, a footprint, a blast's ring); a texel left alone springs back on its own (its age through the decay curve,
// in the shader: frame-rate independent). The vertex shader reads one texel per blade (grass_vertex_shader).
//
// 512 x 512 texels of 4 units (2048 units across) on the CPU and in a GL_RGBA32UI texture (GLES 3.0 safe:
// texelFetch, no float blending or render target). Toroidal: a world cell always has the same texel, so the map
// recentres on the view in whole texels without moving what is in it; the cells leaving the window are cleared.
// Only the texels written in a frame are uploaded (in tile runs).

#pragma once

#include "Zancle/Base/IntTypes.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace qvr
{
class SeatCtx;
}

namespace qvr::grass::bendmap
{

inline constexpr int   SIZE  = 512; // texels across (a power of two)
inline constexpr float TEXEL = 4.f; // units a texel

// A bender's shape this frame: a circle that pushes the blades out of it (full inside half its radius, toward where it
// goes by its speed) and crushes what is under it (full inside 0.75 of its footprint, none past 1.2 of it).
struct Circle
{
    glm::vec3 bottom{0.f}; // its bottom (a blade whose top is under it is crushed; one far above or below: untouched)
    glm::vec2 vel{0.f};
    float     pushRadius{0.f};    // 0: no push
    float     push{1.f};          // its push's strength (radians at full, before vr_grass_bend)
    float     footprint{0.f};     // 0: crushes nothing
    float     crush{1.f};         // 0..1
    float     duration{1.8f};     // seconds its marks take to spring back once it has gone (vr_grass_recover)
    bool      brushTips{false};   // hand or prop: the blade must reach its bottom
    float     verticalReach{0.f}; // an animation's box can extend below its actual feet
};

// What a texel says now (its decay applied): the push, the crush (< 0: springing back past upright), the bottom of what
// made it, the push's vertical reach (negative: hands and props, limited above by blade height).
struct Texel
{
    glm::vec2 push{0.f};
    float     crush{0.f};
    float     bottomZ{0.f};
    float     reach{0.f};
    float     age{-1.f}; // seconds since written (< 0: nothing there)
};

struct Stats
{
    za::U32 writtenTexels{0}; // this frame
    za::U32 uploadCalls{0};
    za::U32 uploadBytes{0};
    za::U32 clearedTexels{0}; // (recentring)
    za::U32 shapes{0};
    za::U32 skipped{0}; // (still: the same circle splatted within the refresh time, its texels still holding)
    za::U32 pulled{0};  // (still, but overlapping a shape splatted this frame: splatted too, grassjit)
    double  splatMs{0.0};
};

// Starts a frame: recentred on `view` (cells leaving the window cleared), `now` the clock the shader is given, `spring`
// the frame's vr_grass_spring (a splat compares itself with what a texel holds after its decay).
void frameBegin(const glm::vec3& view, float now, float spring);
void splatCircle(const Circle& c);
// A blast's front this frame: blades between inner and outer pushed out of `centre`, most on `front` (a smooth ring),
// times `env` by distance (full to 0.45 of maxRadius, none past it).
void splatRing(const glm::vec3& centre, float front, float width, float maxRadius, float strength, float duration);
// Uploads what the frame wrote (the texture made on first use).
void frameEnd();

void clear(const SeatCtx& ctx); // everything springs up at once (a new map, interaction turned off)
void release();                 // the texture and the CPU copy freed (grass off)
// vr_grass_bend_verify [frames] (jobpool): the next frames' splats also done as the single pass on one thread first and
// the bands' map compared with it, texel by texel; "vr_grass_bend_verify: ... PASS|FAIL" after the last.
void verify(int frames);

[[nodiscard]] unsigned texture(); // GLuint, 0 if none
[[nodiscard]] bool     live();
// The shader's uniforms: x: texel size, y: size, zw: the window's centre cell.
[[nodiscard]] glm::vec4 uniform0();
// The radius (from the view) its bends fade out over: x start, y end (inside the window).
[[nodiscard]] glm::vec2    fadeSpan();
[[nodiscard]] const Stats& stats();
// Texels holding a bend not yet sprung back, and the bytes kept (CPU + GPU).
[[nodiscard]] za::U32 activeTexels();
[[nodiscard]] za::U32 bytes();

// The texel under `p` now (as the shader reads it: its age through the decay curve with `spring`), and its raw age.
[[nodiscard]] Texel read(const glm::vec3& p, float spring);

// The last frame's shapes whose boxes cover `p`, a console line each (vr_grass_bend_info).
void printShapesOver(const char* who, const glm::vec3& p);
// How many of them have their bottom within `zReach` of `p` (vr_grass_bodies_test: a body's own splats).
[[nodiscard]] int shapesAt(const glm::vec3& p, float zReach);

} // namespace qvr::grass::bendmap
