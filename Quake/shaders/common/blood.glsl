layout(location=2) uniform vec4 Blood; // hit floor, hit horizontal/vertical bias, health pulse
layout(location=3) uniform vec4 BloodViewport; // origin and reciprocal size
layout(location=4) uniform vec4 BloodSize; // independent hit and health coverage, 0..1
float QvrBloodEdge(vec2 p, float size)
{
    if (size <= 0.0) return 0.0;
    float inner = mix(0.9, 0.15, size);
    float outer = mix(1.4, 0.55, size);
    return smoothstep(inner * inner, outer * outer, dot(p, p));
}
float QvrBloodAlpha()
{
    vec2 p = (gl_FragCoord.xy - BloodViewport.xy) * BloodViewport.zw * 2.0 - 1.0;
    vec2 direction = p / max(length(p), 0.001);
    float hit = clamp(Blood.x + dot(Blood.yz, direction), 0.0, 0.8);
    hit *= QvrBloodEdge(p, BloodSize.x);
    float health = Blood.w * QvrBloodEdge(p, BloodSize.y);
    return min(0.8, 1.0 - (1.0 - hit) * (1.0 - health));
}
