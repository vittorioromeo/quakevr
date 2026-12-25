#version 460
layout(location = 0) in vec3 place;
layout(location = 1) in vec3 along;
layout(location = 0) out vec4 result;

void main()
{
    result = vec4(fract(place + along * 0.1), 1.0);
}
