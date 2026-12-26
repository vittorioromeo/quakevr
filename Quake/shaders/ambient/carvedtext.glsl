layout(std140, binding=2) uniform CarvedTextUBO
{
	vec4	Right; // xyz the line's way, w texels a unit
	vec4	Up; // xyz the letters' way up, w how strong the relief is (a greyed one's less)
	vec4	Facing; // xyz out of the surface
	vec4	Cut; // x the walls' slope, y the floor's depth, z the brink's rounding (texels), w the lights
	vec4	Paint; // rgb what the cut's inside is multiplied by, w the light from all round
	vec4	Rim; // rgb what the wood beside a letter is multiplied by, w how far that reaches (texels)
	vec4	Edge; // rgb what its lower right edge is multiplied by, w how wide the edges are (texels; 0 none)
	vec4	Burnt; // rgb the black of the burnt rim
	vec4	Burn; // x how far in the stroke's edges are, y the rim's width (texels), z the grain, w letter from letter
	vec4	CutLights[8]; // xyz where, w how strong it is there on a face turned to it
};
