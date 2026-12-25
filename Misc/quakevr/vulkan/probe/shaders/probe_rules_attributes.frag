#version 460
layout(location = 0) flat in vec4 seen;
layout(location = 1) flat in vec4 filled;
layout(location = 2) flat in vec4 whole;
layout(location = 0) out vec4 a;
layout(location = 1) out vec4 b;
layout(location = 2) out vec4 c;

void main()
{
    a = seen;
    b = filled;
    c = whole;
}
