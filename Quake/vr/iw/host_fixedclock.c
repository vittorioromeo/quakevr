// QVR: fixed frames: the clocks from the same values every run.
// Moved as it was out of host.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==================
Host_FixedClockStart -- QVR (qcleak, ROUND26): fixed frames (vr_fixed_frames 1) just found on, once a process: the
clocks start from the same values every run. A test's autoexec turns them on in frame 0, whose time came from the wall
clock; that time left realtime (the mock poses' times: .vr_posetime and the hands' speeds from it), the tick accumulator
(frame 0's server tick, when its map loaded in frame 0 and the frame took more than a tick: a low-impact run's) and the
frame's time apart from run to run. realtime goes on from its next whole second, the accumulator from nothing; with
framedt (frame 0's case: the commands ran) the rest of this frame is a fixed frame of that length (a tick's worth).
==================
*/
static void Host_FixedClockStart (double *accum, double framedt)
{
	realtime = oldrealtime = q_max (1.0, ceil (realtime)) + framedt;
	*accum = 0.0;
	if (framedt > 0.0)
	{
		host_frametime = host_rawframetime = framedt;
		if (host_netinterval)
			*accum = framedt;
	}
	vr_gametime = realtime; // (its slow motion's lag none yet: VR_AdvanceTime)
}

/*
==================
Host_ClockTo -- QVR (setuppics, ROUND28): the clock at `t`, between two frames: what is told from realtime (the mock
poses, lights that pulse) is then the same from there on, however many frames went before. Forward only.
==================
*/
void Host_ClockTo (double t)
{
	if (t > realtime)
		realtime = oldrealtime = vr_gametime = t;
}
