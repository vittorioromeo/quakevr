// QVR: the pads on the splitscreen join screen (IN_PadsToJoinScreen, IN_PadName, IN_PadDown, IN_PadAxis).
// Moved as it was out of in_sdl.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
IN_PadsToJoinScreen -- QVR (splitscreen phase 10)

While the join screen is up (M_Splitscreen_OwnsPads) every pad is the screen's: a pad's A joins, its B leaves...
whichever seat it drives (vr/vr_splitjoin.cpp reads them with IN_PadDown, IN_PadAxis). No key events: on the first
frame each pad lets go in its seat; then its state is kept as read, so a button still held when the screen shuts
(Start, which starts the game) is not pressed again in the pad's new seat.
================
*/
static qboolean joy_joinscreen = false; // QVR: seat-shared: the join screen had the pads last frame (one screen: seat 1's)

static void IN_PadsToJoinScreen (const joybuttonstate_t *nobuttons, const joyaxisstate_t *noaxes)
{
	joypad_t *pad;
	int k, seat, prev;

	for (k = 0; k < MAX_JOYPADS; k++)
	{
		pad = &joy_pads[k];
		if (!pad->controller && !pad->mock)
			continue;
		if (!joy_joinscreen && pad->seat >= 0) // (let go in its seat: the buttons that opened the screen)
		{
			prev = CL_SeatSet (pad->seat);
			IN_PadEmit (pad, nobuttons, noaxes);
			CL_SeatSet (prev);
		}
		IN_PadKeepAsRead (pad);
	}
	joy_joinscreen = true;
	M_Splitscreen_Pads (); // (it joins and leaves seats)
	for (k = 0; k < MAX_JOYPADS; k++) // (each pad's seat now: no letting go there when the screen shuts)
	{
		pad = &joy_pads[k];
		seat = IN_PadSeat (k);
		if (seat != pad->seat && seat > 0 && !Key_SeatHasBindings (seat))
			Key_SeatCopyBindings (seat, 0);
		pad->seat = seat;
	}
}

// QVR: splitscreen phase 10: pad k's name (NULL: no pad there), a button held, a stick's axis (as last read)
const char *IN_PadName (int k)
{
	if (k < 0 || k >= MAX_JOYPADS || (!joy_pads[k].controller && !joy_pads[k].mock))
		return NULL;
	return joy_pads[k].name;
}

qboolean IN_PadDown (int k, int button)
{
	if (!IN_PadName (k) || button < 0 || button >= SDL_CONTROLLER_BUTTON_MAX)
		return false;
	return joy_pads[k].buttonstate.buttondown[button];
}

float IN_PadAxis (int k, int axis)
{
	if (!IN_PadName (k) || axis < 0 || axis >= SDL_CONTROLLER_AXIS_MAX)
		return 0.f;
	return joy_pads[k].axisstate.axisvalue[axis];
}
