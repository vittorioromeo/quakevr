// QVR: LOG_OpenRun, the run's console.log opened.
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
LOG_OpenRun

QVR: the run's console.log (vr/vr_runlogs.cpp; null: none, the buffer goes to qconsole.log alone): the lines so far
(from the first) written into it, then every line, beside -condebug's qconsole.log
================
*/
void LOG_OpenRun (const char *path)
{
	time_t	now = time (NULL);
	char	session[64];

	SDL_AtomicLock (&log_lock);
	if (path)
	{
		log_run_fd = open (path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
		if (log_run_fd == -1)
			fprintf (stderr, "Error: Unable to create log file %s\n", path);
		else
		{
			strftime (session, sizeof(session), "LOG started on: %m/%d/%Y %H:%M:%S \n", localtime(&now));
			LOG_WriteFd (&log_run_fd, session, (int) strlen (session));
		}
	}
	log_run_ready = true;
	LOG_FlushLocked ();
	SDL_AtomicUnlock (&log_lock);
}
