// QVR: the buffered console log and the run's console.log (LOG_Flush, LOG_Tick).
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: the console log is buffered (one write a second, not one a line) and goes to the run's console.log too
// (quakevr/logs/<date>_<time>/, every run: vr/vr_runlogs.cpp; LOG_OpenRun), beside -condebug's qconsole.log. Until the
// run's file is opened (after the filesystem) the lines wait in the buffer: the file has them from the first. Flushed at
// LOG_Tick (a second after the last), a full buffer, LOG_Close, exit() and a crash (LOG_Flush, from the crash reporter).
static int	log_run_fd = -1;		// the run's console.log
static qboolean	log_run_ready;		// LOG_OpenRun was called (opened or not): the buffer goes out as it fills
static char	log_buf[65536];
static int	log_len;
static double	log_flushed;		// Sys_DoubleTime of the last flush
static SDL_SpinLock	log_lock;		// (Con_Printf from any thread; the crash reporter flushes with a try)

static void LOG_WriteFd (int *fd, const char *data, int len)
{
	if (*fd == -1 || len <= 0)
		return;
	if (write (*fd, data, len) < 0)
	{
		close (*fd);
		*fd = -1;
		fprintf (stderr, "Error writing to log file\n");
	}
}

static void LOG_FlushLocked (void)
{
	LOG_WriteFd (&log_fd, log_buf, log_len);
	LOG_WriteFd (&log_run_fd, log_buf, log_len);
	log_len = 0;
	log_flushed = Sys_DoubleTime ();
}

/*
================
LOG_Flush

QVR: the buffered lines written out now (the crash reporter, a VR start's failure, a bug report). Never waits: with
the lock held elsewhere (a thread stopped mid-line by the crash) it writes anyway.
================
*/
void LOG_Flush (void)
{
	qboolean locked = SDL_AtomicTryLock (&log_lock);
	if (log_run_ready || log_fd != -1)
		LOG_FlushLocked ();
	if (locked)
		SDL_AtomicUnlock (&log_lock);
}

// QVR: Host_Frame: the lines a second old written out (a hang or a kill loses at most a second's); every frame's
// with vr_log_flush_frames (the kit's -QuitOn: a test's verdict line seen at once).
void LOG_Tick (void)
{
	if (!log_len || !log_run_ready || (Sys_DoubleTime () - log_flushed < 1.0 && !VR_LogFlushFrames ()))
		return;
	SDL_AtomicLock (&log_lock);
	LOG_FlushLocked ();
	SDL_AtomicUnlock (&log_lock);
}

static void LOG_AtExit (void)
{
	LOG_Flush ();
}
