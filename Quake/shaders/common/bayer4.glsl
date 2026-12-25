// The 4x4 Bayer matrix's entry (0 .. 15, as a float) at it (0 .. 3 each): 4 B2(it & 1) + B2(it >> 1), B2(x, y) =
// ((x ^ y) << 1) | y; the same as the table {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5} by rows, without an
// array indexed per pixel (on some mobile compilers in scratch memory). A GLSL macro, defined once whichever shader
// splices it first (the world's BoxWounds, the alias' WoundsAt).
#ifndef QVR_BAYER4
#define QVR_BAYER4(it) float(4 * (((((it).x ^ (it).y) & 1) << 1) | ((it).y & 1)) + ((((((it).x ^ (it).y) >> 1) & 1) << 1) | (((it).y >> 1) & 1)))
#endif
