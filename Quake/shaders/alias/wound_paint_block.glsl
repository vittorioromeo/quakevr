QVR_BLOCK
{
	vec4 Splats[80];
	vec4 BoxWorld[3]; // its world matrix (transposed 4x3, as the world's Instance.mat)
	vec4 BoxCentre; // xyz its box's centre (the model's frame), w its largest side
	vec4 BoxHalf; // xyz half its sides
	// Five vectors a splat: 0 its centre, radius; 1 its axis (unit), shape; 2 what it paints (r g b a, the most);
	// 3 a direction it is drawn out along (or 0), its seed; 4 how deep it reaches along the axis, the least the surface
	// faces the axis, how far drawn out (a wound's) or its noise's scale (a burn's) or patchiness (a liquid's), a
	// wound's run down (0 none).
	int NumSplats;
};
