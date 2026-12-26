// A rectangle out of the block: two triangles, a strip or a line.
#include "rect.glsl"
invariant gl_Position;

const uint Corners[6] = uint[6](0u, 1u, 2u, 2u, 1u, 3u);

void main()
{
    uint corner = (Which & 2u) != 0u ? uint(gl_VertexIndex & 1) * 3u : (Which & 1u) != 0u ? uint(gl_VertexIndex & 3) : Corners[gl_VertexIndex % 6];
    vec2 at = vec2((corner & 1u) != 0u ? Rect.z : Rect.x, (corner & 2u) != 0u ? Rect.w : Rect.y);
    float x = at.x; // the planes cut the shape, not the picture: the same in both views, as the game's
    at.x += Shift * float(QVR_VIEW);
#if MANY
    gl_ViewportIndex = gl_InstanceIndex & 15;
#endif
    gl_Position = vec4(at, (corner & 1u) != 0u ? Z.y : Z.x, 1.0);
    QVR_CLIP(0, x - Cut.x);
    QVR_CLIP(1, at.y - Cut.y);
    QVR_CLIP(2, Cut.z - x);
}
