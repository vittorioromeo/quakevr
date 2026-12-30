QVR_BLOCK
{
	mat4 Mvps[2]; // each eye's (a pass of one view: the first)
	vec4 Eyes[2]; // xyz where it is (PARTICLES, TUBE_PATTERN, PortalCount)
	vec4 Params;
	vec4 Frame; // Mode 4 as rounded glass (State::frame): corner radius, bevel (pixels), vignette, sheen
	vec4 Glass; // and the glass's colour under the face (rgb), the digits' softness (a)
	vec4 PortalPlanes[8];
	vec4 PortalLo[8];
	vec4 PortalHi[8];
	// (ropetex) Pattern 3, a braided rope: `Braid` strands (x) laid round it, a full turn every |y| thicknesses (y > 0:
	// the grooves also shift with the view, parallax, on desktop GL), their relief (z: 0 flat, 1 round strands) and colour
	// variation (w). (One uniform, used by every build: the GLES one has no parallax.)
	vec4 Braid;
	vec3 FlatFovEye;
	vec3 FlatFovAxis;
	vec3 FlatFovNumbers;
	vec3 Size; // Mode 4's virtual screen: pixels across, down, scanlines a pixel
	vec2 Band; // the falloffs drawn: above x, up to y (State::once's bands; else all)
	float TrueColor; // Mode 4: 1 the texture's own colours, 0 its brightness in the vertex colour
	float Taper; // and its shape (State::taper): a trapezoid, its top this much of its bottom
	float LodBias; // Mode 4 (State::lodBias): texture levels sharper
	float InkAlpha; // Mode 4 (State::inkAlpha): > 0 its face translucent, its lit strokes opaque, all times this
	int SoftOn; // State::sceneDistances on unit 1
	// Teleporters shown in this view (vr_portals.cpp VR_PortalFrameData; set for the particles only, else none): what lies
	// behind one, seen through its aperture from the eye, is hidden by the view through it (a translucent gate surface,
	// vr_teleporter_surface_opacity under 1, writes no depth: torch fire behind it showed over it).
	int PortalCount;
	float WasteFaint;
	int RetroSet; // retro textures' set (common/retro.glsl; 0 none): blocks in world units
	// vr_particle_retro_min_blocks: at least this many retro blocks across a particle's texture (0: the world-unit grid
	// alone). A drop smaller than a block was one flat square, big and untextured near the eye.
	float MinBlocks; // (94-96: QVR_FLATFOV_GFX_GLSL's)
	QVR_TEX Tex_;
#if PARTICLES
	vec4 TrimView; // actual target width, height, atlas width, height
	vec4 Support[16]; // guarded base-level support in atlas UVs (40-55: 20 and 21 are the fragment shader's Taper and InkAlpha)
	vec3 Right;
	vec3 Up;
	// Near the eye (vr_particle_near_fade, _near_cull): x fading from this far (units), y nothing nearer; z: none larger
	// across than this part of the view's height (vr_particle_max_screen, 0 no cap), shrunk round its centre.
	vec3 NearFade;
	vec2 Trim; // enable, world block size (0 plain)
	vec2 ViewSize;      // the scene's viewport, in PixelScale's pixels
	// Flickering ones (flags.w < 0: Particle::flicker): x the flicker's clock (cycles of its slowest wave, wrapped every
	// 4096: each wave a whole number of cycles then), y its depth (vr_amb_ember_flicker_depth; 0 off).
	vec2 Flicker;
	int Pull;
	int Pass;           // ParticlePass: 0 all, 1 the small ones only, 2 the large ones only
	float PixelScale;   // the scene target's pixels across a unit at distance 1
	int Reverse;        // drawn in reverse order: the records' count (0: in their order)
	float LargePixels;  // large: half across at least this many of them
	float WasteBig;     // vr_debug_particle_waste_big: big from this part of the view
#endif
#if BEZEL
    mat4 Model;
    vec3 Light;
#endif
#if TUBE_PATTERN
	// (ropes8a) A tube's surface pattern (drawTube's `pattern`): 0 plain, 1 wood, 2 metal. `q` the surface point: x, y round
	// the tube's axis, z along it (units; the tube vertex shader's worldPos). Value noise, seamless round the tube (3D).
	vec3 Albedo;
	vec3 Rust;
	vec3 Key;
	int Flat;
	int Pattern;
	int Sides;
	float Alpha; // (below 1: blended, drawTube's `alpha`)
#endif
};
#define Tex QVR_2D(Tex_)
#define MVP Mvps[QVR_VIEW]
#define Eye Eyes[QVR_VIEW].xyz
