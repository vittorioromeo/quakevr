// The bent mesh (BentDraw, drawBent): gl_VertexID's copy and mesh vertex; the curve's sample at its arc length by a
// binary search (the samples' pos.w), interpolated, extrapolated along the end segments past the ends.
layout(location = 0) uniform mat4 MVP;
layout(location = 1) uniform vec3 Eye;
layout(location = 2) uniform vec4 Counts; // the mesh's first vec4, its vertices, the curve's first vec4, its samples (whole)
layout(location = 3) uniform vec2 Along;   // period, scale
layout(std430, binding = 0) readonly buffer Data
{
    vec4 data[];
};
out vec2 uv;
out vec3 fromEye;
void main()
{
    ivec4 n = ivec4(Counts + 0.5);
    int copy = gl_VertexID / n.y;
    int k = n.x + 2 * (gl_VertexID % n.y);
    vec4 mp = data[k];
    float s = (float(copy) * Along.x + mp.x) * Along.y;
    int lo = 0, hi = n.w - 1; // the segment lo .. lo + 1 holding s
    while(hi - lo > 1)
    {
        int mid = (lo + hi) / 2;
        if(data[n.z + 3 * mid].w <= s)
            lo = mid;
        else
            hi = mid;
    }
    int a = n.z + 3 * lo, b = a + 3;
    float t = (s - data[a].w) / max(data[b].w - data[a].w, 1e-4);
    float tc = clamp(t, 0.0, 1.0);
    vec3 side = normalize(mix(data[a + 1].xyz, data[b + 1].xyz, tc));
    vec3 up = normalize(mix(data[a + 2].xyz, data[b + 2].xyz, tc));
    vec3 pos = mix(data[a].xyz, data[b].xyz, t) + (side * mp.y + up * mp.z) * Along.y;
    uv = data[k + 1].xy;
    fromEye = pos - Eye;
    gl_Position = MVP * vec4(pos, 1.0);
}
