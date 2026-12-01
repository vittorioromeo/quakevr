// QVR: the movement buttons let go when a menu opens over a running game (CL_ReleaseMoveButtons).
// Moved as it was out of cl_input.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
============
CL_ReleaseMoveButtons

QVR: a menu opened over a running game (live preview; VR_AdjustMove): the movement buttons let go -- forward, back,
the strafes, turning, up and down (swim, crouch), jump, run -- held by a key or typed at the console alike, so the
player stops and nothing resumes on the menu's close until pressed again (a key still held: its later key up finds
no down, harmless).
============
*/
static const size_t move_buttons[] = { // offsets into seatinput_t: the current seat's buttons
	offsetof (seatinput_t, forward), offsetof (seatinput_t, back), offsetof (seatinput_t, moveleft),
	offsetof (seatinput_t, moveright), offsetof (seatinput_t, left), offsetof (seatinput_t, right),
	offsetof (seatinput_t, lookup), offsetof (seatinput_t, lookdown), offsetof (seatinput_t, up),
	offsetof (seatinput_t, down), offsetof (seatinput_t, jump), offsetof (seatinput_t, speed),
	offsetof (seatinput_t, strafe),
};

static kbutton_t *CL_MoveButton (size_t i)
{
	return (kbutton_t *)((byte *)CL_SeatInput () + move_buttons[i]);
}

void CL_ReleaseMoveButtons (void)
{
	size_t i;
	for (i = 0; i < countof (move_buttons); i++)
	{
		kbutton_t *b = CL_MoveButton (i);
		b->down[0] = b->down[1] = 0;
		b->state = 0;
	}
}

int CL_MoveButtonsHeld (void)
{
	size_t i;
	int held = 0;
	for (i = 0; i < countof (move_buttons); i++)
		held += (CL_MoveButton (i)->state & 1) != 0;
	return held;
}

