// Single-pass stereo (vr/vr_stereo_single.cpp, docs/vr-port/STEREO.md): a multiview twin (QVR_MULTIVIEW) reads each
// view's view-projection and eye position from this block; the blocks that declare ViewProj, EyePos, FrameViewProj and
// FrameEyePos name their own members otherwise there (QVR_MONO), and these macros stand for them. Without
// QVR_MULTIVIEW, nothing.
#if defined(QVR_MULTIVIEW) && !defined(QVR_STEREO_VIEWS)
#define QVR_STEREO_VIEWS
layout(std140, binding=5) uniform QvrStereoUBO
{
	mat4	QvrViewProj[2];
	vec4	QvrEyePos[2];
};
#define ViewProj QvrViewProj[QVR_VIEW]
#define EyePos QvrEyePos[QVR_VIEW].xyz
#define FrameViewProj QvrViewProj[QVR_VIEW]
#define FrameEyePos QvrEyePos[QVR_VIEW].xyz
#endif
