// Temporal anti-aliasing's motion vectors (vr_temporal.cpp, docs/vr-port/TEMPORAL.md 5): the eye's view-projection a
// frame ago (unjittered) and this frame's jitter; all zero outside the eyes' scenes (TemporalJitter.w 0: none written).
QVR_VIEW_BLOCK(QVR_VB_TEMPORAL) TemporalBlock
{
	mat4	PrevViewProj;
	vec4	TemporalJitter; // xy the jitter in uv, z the eye's stamp, w 1 while the eye collects motion vectors
	vec4	TemporalSize; // xy 1 / the eye's size
};
#define QVR_MOTION ((QVR_SETTINGS & QVR_NO_MOTION) == 0u && TemporalJitter.w > 0.0)
