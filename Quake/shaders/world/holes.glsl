// The carved world's promoted boxes (Path 3, vr/vr_geomod.cpp; the buffer: vr/vr_geomod_draw.cpp), where the world's
// own faces give way to the runtime brushes promoted from them. The buffer (binding 11 -- the alias shaders'
// PoseFracBuffer is the slot's other reader, bound for the models' draws after the world's, the same sharing as the
// recolour masks' 4 and the decals'; the world's path never binds 11, while 7 is the gather's remap, the array items
// and the casters' FaceBuffer): the boxes' count, the grid's buckets (a power of two), its cells' inverse size (a
// float's bits) and where its lists start (a vec4's index) -- so the vec4s start 16-aligned (std430) -- then each box's
// lo and hi (two vec4s), then a vec4 a bucket (x: its list's first entry, y: how many), then the lists (box indices,
// four a vec4). geomodcap: a fragment tests only the boxes its grid cell's bucket lists (a hash of the cell: a bucket
// may list another cell's boxes too, tested all the same), not every box. Bound per world draw (VR_GeomodBoxesBind,
// r_world.c); the count is 0 while nothing is carved (vr_geomod 0's case), and nothing runs. (geomodflag: the
// blast-carved spheres that came first in it, Path 2, are removed; the branch parked/worldholes keeps them.)
layout(std430, binding=11) restrict readonly buffer WorldHoleBuffer
{
	uint hole_boxes;
	uint hole_buckets, hole_cell, hole_list;
	vec4 holes[];
};
