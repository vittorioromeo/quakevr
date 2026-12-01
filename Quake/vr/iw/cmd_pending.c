// QVR: the text still to run (Cbuf_Pending, Cbuf_TailToFront: vr_mock_key, vr_waitquiton).
// Moved as it was out of cmd.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
============
Cbuf_Pending, Cbuf_TailToFront -- QVR

The text still to run (its length), and the last `bytes` of it moved to run next: vr_mock_key's key press (Key_Event adds
a bound command at the end) runs its bind before the rest of a script already queued, as a real key's runs between two
frames.
============
*/
int Cbuf_Pending (void)
{
	return cmd_text.cursize - cbuf_start;
}

// QVR: the text still to run (Cbuf_Pending bytes, not NUL-terminated), and dropping it: vr_waitquiton holds a batch's
// rest aside while the game's own commands (QC's localcmd) run, as after the script of a run alone (vr/vr_testbatch.cpp)
const char *Cbuf_PendingText (void)
{
	return (const char *) cmd_text.data + cbuf_start;
}

void Cbuf_DropPending (void)
{
	cmd_text.cursize = cbuf_start = 0;
}

void Cbuf_TailToFront (int bytes)
{
	char *tail;

	if (bytes <= 0 || bytes > cmd_text.cursize - cbuf_start)
		return;
	tail = (char *) VR_HeapMalloc (bytes + 1);
	if (!tail)
		return;
	memcpy (tail, cmd_text.data + cmd_text.cursize - bytes, bytes);
	tail[bytes] = 0;
	cmd_text.cursize -= bytes;
	cbuf_tailseat = Cbuf_SeatAtEnd (); // QVR: splitscreen: a marker may have left with the tail
	if (tail[bytes - 1] == '\n')
		tail[bytes - 1] = 0; // (InsertText adds its own)
	Cbuf_InsertText (tail);
	VR_HeapFree (tail);
}
