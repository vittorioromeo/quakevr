// ITU-R BT.2100 PQ from linear Rec.709 in units of 80 nits. The swapchain
// color space is uniform across a frame. Avoid this work for linear scRGB.
vec3 hdr10(vec3 rgb)
{
    const mat3 rec2020 = mat3(0.627404, 0.069097, 0.016391,
                              0.329283, 0.919540, 0.088013,
                              0.043313, 0.011363, 0.895596);
    vec3 y = pow(clamp((rec2020 * rgb) * 0.008, 0.0, 1.0), vec3(2610.0 / 16384.0));
    return pow((3424.0 / 4096.0 + (2413.0 / 128.0) * y) /
               (1.0 + (2392.0 / 128.0) * y), vec3(2523.0 / 32.0));
}
