#pragma once
// What the rectangles of `-vkselftest draws` (Quake/vk/vk_selftest_draws.c) are drawn with: everything in the block, nothing to look up.
QVR_BLOCK
{
    vec4 Rect; // left, bottom, right, top in clip space
    vec4 Color;
    vec4 Color1;
    vec4 Color2;
    vec4 Second; // the second view's Color has this added
    vec4 Cut;    // the clip planes: x from, y from, x to
    vec2 Z;      // left and right
    float Shift; // to the right, the second view's
    uint Which;  // 1: a strip's four corners, 2: a line's two ends; from bit 8 on: a number
};
