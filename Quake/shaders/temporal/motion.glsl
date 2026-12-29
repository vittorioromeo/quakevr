// The attachment can contain another view's data or an occluded surface.
bool CurrentMotion(vec4 m, float depth, float stamp)
{
    return abs(floor(m.w) - stamp) < 0.5 && abs(m.z - depth) <= max(abs(depth) * 2e-5, 1.5e-7);
}
