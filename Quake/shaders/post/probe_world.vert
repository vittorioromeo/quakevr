// vr_gl_probe 4 and 5: the world's vertices through the frame's ViewProj (4), or the first world instance's matrix
// too (5), in one colour: the world's vertex path cut down to its data.
#include "common/stereo_views.glsl"
struct Instance { vec4 mat[3]; };
QVR_BUFFER(2) readonly buffer InstanceBuffer { vec4 instance_words[]; };
QVR_BLOCK
{
	int Mode;
};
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
        QVR_CLIP(1, 0.0);
        QVR_CLIP(2, 1.0);
        if(Mode == 7)
        {
            QVR_CLIP(0, 1.0);
        }
    }
}
