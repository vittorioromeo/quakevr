// The lenses' hidden area: black triangles at the near plane, both eyes' in one buffer. Those of the other eye go outside.
QVR_BLOCK
{
	vec4 Cut; // x, y: scale, z, w: offset of a corner in the view (through a gate: a part of the eye's image)
	int Eye; // the eye whose are drawn; -1: the view's own, in a pass of both
};
layout(location = 0) in vec4 in_corner; // x, y in clip space; the eye

void main()
{
	int eye = Eye < 0 ? QVR_VIEW : Eye;
	gl_Position = int(in_corner.z) == eye ? vec4(in_corner.xy * Cut.xy + Cut.zw, 1.0, 1.0) : vec4(2.0, 2.0, 2.0, 1.0);
}
