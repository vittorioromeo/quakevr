// The motion target (colour attachment 1, written while VR_TemporalMotionWrites has it on): xy uv a frame ago minus uv
// now (unjittered), z the depth, w the eye's stamp (-1: the camera's motion; + 0.5: a liquid, its warp animated).
// Written first in main (before any early return: an output left unwritten is undefined).
#if !OIT
layout(location=1) out vec4 out_motion;
layout(location=6) in vec4 in_prevclip;
#define QVR_TEMPORAL_WRITE(liquid) if ((QVR_SETTINGS & QVR_NO_MOTION) == 0u) out_motion = in_prevclip.w == 0.0 ? vec4(0.0, 0.0, 0.0, -1.0) : vec4(in_prevclip.xy / in_prevclip.w * 0.5 + 0.5 - (QVR_FRAGCOORD.xy * TemporalSize.xy - TemporalJitter.xy), QVR_FRAGCOORD.z, TemporalJitter.z + (liquid))
#else
#define QVR_TEMPORAL_WRITE(liquid)
#endif
