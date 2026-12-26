layout(location = 0) in vec4 Pos;   // xyz the world, w across the ribbon (-1 .. 1)
layout(location = 1) in vec4 Side;  // xyz the way across it (unit), w its half width
layout(location = 2) in vec4 Data;  // x its strength here (0 .. 1), y the odometer (units), z its seed
layout(location = 0) uniform mat4 ViewProj;
layout(location = 0) out vec4 WorldPos;
layout(location = 1) out vec4 SideOut;
layout(location = 2) out vec4 DataOut;
void main()
{
    WorldPos = Pos;
    SideOut = Side;
    DataOut = Data;
    gl_Position = ViewProj * vec4(Pos.xyz, 1.0);
}
