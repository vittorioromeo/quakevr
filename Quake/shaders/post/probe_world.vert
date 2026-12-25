// vr_gl_probe 4 and 5: the world's vertices through the frame's ViewProj (4), or the first world instance's matrix
// too (5), in one colour: the world's vertex path cut down to its data.
layout(std140, binding = 0) uniform FrameDataUBO { mat4 ViewProj; };
struct Instance { vec4 mat[3]; };
layout(std430, binding = 2) restrict readonly buffer InstanceBuffer { vec4 instance_words[]; };
layout(location = 0) uniform int Mode;
layout(location = 0) in vec3 in_pos;
void main()
{
    vec3 p = in_pos;
    if(Mode == 5)
    {
        mat4x3 world = transpose(mat3x4(instance_words[0], instance_words[1], instance_words[2]));
        p = mat3(world[0], world[1], world[2]) * p + world[3];
    }
    gl_Position = ViewProj * vec4(p, 1.0);
    if(Mode >= 6) // the world's clip distances: 1 and 2 written (0 too in mode 7), plane 1 on (off in mode 8)
    {
        gl_ClipDistance[1] = 0.0;
        gl_ClipDistance[2] = 1.0;
        if(Mode == 7)
        {
            gl_ClipDistance[0] = 1.0;
        }
    }
}
