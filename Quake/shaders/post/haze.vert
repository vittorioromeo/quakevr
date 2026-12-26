layout(location = 0) in vec4 Pos;
layout(location = 0) uniform mat4 ViewProj;
layout(location = 2) uniform vec4 Params;  // x strength, y the scene's distances bound (1), z mode (0 lava, 1 ellipsoid, 2 lava from the eye), w the layer's depth
layout(location = 3) uniform vec4 Center;  // ellipsoid: centre, w how hot (0..1); mode 2: w the lava's height
layout(location = 4) uniform vec4 Radii;   // ellipsoid: radii, w the shock ring's radius (0..1 of them; < 0 none); lava: x the reach
layout(location = 0) out vec4 WorldPos;
void main()
{
    WorldPos = Params.z == 1.0 ? vec4(Center.xyz + Pos.xyz * Radii.xyz, 0.0) : Pos;
    gl_Position = ViewProj * vec4(WorldPos.xyz, 1.0);
}
