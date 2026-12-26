// The shafts' dust (amb_shafts, amb_sunvol): a 3D hash and its value noise.
float AmbHash(vec3 p)
{
    p = fract(p * 0.1031);
    p += dot(p, p.zyx + 31.32);
    return fract((p.x + p.y) * p.z);
}

float AmbNoise(vec3 p)
{
    vec3 i = floor(p);
    vec3 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    float a = mix(AmbHash(i), AmbHash(i + vec3(1.0, 0.0, 0.0)), f.x);
    float b = mix(AmbHash(i + vec3(0.0, 1.0, 0.0)), AmbHash(i + vec3(1.0, 1.0, 0.0)), f.x);
    float c = mix(AmbHash(i + vec3(0.0, 0.0, 1.0)), AmbHash(i + vec3(1.0, 0.0, 1.0)), f.x);
    float d = mix(AmbHash(i + vec3(0.0, 1.0, 1.0)), AmbHash(i + vec3(1.0, 1.0, 1.0)), f.x);
    return mix(mix(a, b, f.y), mix(c, d, f.y), f.z);
}
