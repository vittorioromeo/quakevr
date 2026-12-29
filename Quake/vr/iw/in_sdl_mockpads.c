// QVR: IN_Pads_f and the tests' mock pads (IN_MockPad*, vr_seat_test).
// Moved as it was out of in_sdl.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
IN_Pads_f -- QVR (splitscreen)

in_pads: the controllers open and the seat each drives (Debug menu: Splitscreen pads)
================
*/
static void IN_Pads_f (void)
{
	int k, seat;
	const joypad_t *pad;

	Con_Printf ("%d seat(s) in play; seat 1: keyboard and mouse\n", CL_SeatsInPlay ());
	for (k = 0; k < MAX_JOYPADS; k++)
	{
		pad = &joy_pads[k];
		seat = IN_PadSeat (k);
		if (!pad->controller && !pad->mock)
			Con_Printf ("pad %d: -\n", k + 1);
		else
			Con_Printf ("pad %d: %s (device %d)%s, %s%s\n", k + 1, pad->mock ? "mock pad" : pad->name, pad->device,
				k == 0 ? ", the Options menu's" : "", seat < 0 ? "drives no seat" : "drives seat ",
				seat < 0 ? "" : va ("%d", seat + 1));
	}
}

/*
================
IN_MockPad, IN_MockPadButton, IN_MockPadAxes -- QVR (vr_seat_test)

A pad without a controller, its buttons and sticks set by the test, polled by IN_Commands as a real one is. split12: a
real controller plugged in at k is stood in for while the mock is on (its reads are the mock's: every read takes
mockbuttons / mockaxes when pad->mock), so the tests run the same with a controller attached (the seat tests' pad 0 was
the plugged-in one, its stick at rest).
================
*/
// QVR BEGIN: IN_HoldOverPads (Astra's review of next, follow-up 4)
// While the game waits for SteamVR (vr_startmode.cpp): every pad's button that went down since the game last read it
// is the wait's: up for the game till it is let go (IN_PadPoll), so neither half of that press reaches the game
void IN_HoldOverPads (void)
{
	int k, i;
	for (k = 0; k < MAX_JOYPADS; k++)
	{
		joypad_t *pad = &joy_pads[k];
		if (!pad->controller && !pad->mock)
			continue;
		for (i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++)
		{
			const qboolean down = pad->mock ? pad->mockbuttons.buttondown[i] : SDL_GameControllerGetButton (pad->controller, (SDL_GameControllerButton)i);
			if (down && !pad->buttonstate.buttondown[i])
				pad->heldover[i] = true;
		}
		for (i = 0; i < 2; i++) // the triggers past their press threshold (K_LTRIGGER, K_RTRIGGER) alike
		{
			const int axis = i ? SDL_CONTROLLER_AXIS_TRIGGERRIGHT : SDL_CONTROLLER_AXIS_TRIGGERLEFT;
			const float now = pad->mock ? pad->mockaxes.axisvalue[axis] : SDL_GameControllerGetAxis (pad->controller, (SDL_GameControllerAxis)axis) / 32768.0f;
			if (now > joy_deadzone_trigger.value && pad->axisstate.axisvalue[axis] <= joy_deadzone_trigger.value)
				pad->heldtrigger[i] = true;
		}
	}
}
// QVR END

void IN_MockPad (int k, qboolean on)
{
	joypad_t *pad;

	if (k < 0 || k >= MAX_JOYPADS)
		return;
	pad = &joy_pads[k];
	// Release in the old seat before clearing its button and trigger history,
	// exactly as when a physical controller is closed or reassigned.
	if (pad->mock || pad->controller)
		IN_ReleasePad (pad);
	if (pad->controller)
	{
		pad->mock = on;
		memset (&pad->mockbuttons, 0, sizeof (pad->mockbuttons));
		memset (&pad->mockaxes, 0, sizeof (pad->mockaxes));
		return;
	}
	memset (pad, 0, sizeof (*pad));
	pad->instanceid = -1;
	pad->device = -1;
	pad->seat = -1;
	pad->mock = on;
	if (on)
		q_strlcpy (pad->name, "mock pad", sizeof (pad->name));
}

void IN_MockPadButton (int k, int button, qboolean down)
{
	if (k >= 0 && k < MAX_JOYPADS && button >= 0 && button < SDL_CONTROLLER_BUTTON_MAX)
		joy_pads[k].mockbuttons.buttondown[button] = down;
}

void IN_MockPadAxes (int k, float lx, float ly, float rx, float ry)
{
	if (k < 0 || k >= MAX_JOYPADS)
		return;
	joy_pads[k].mockaxes.axisvalue[SDL_CONTROLLER_AXIS_LEFTX] = lx;
	joy_pads[k].mockaxes.axisvalue[SDL_CONTROLLER_AXIS_LEFTY] = ly;
	joy_pads[k].mockaxes.axisvalue[SDL_CONTROLLER_AXIS_RIGHTX] = rx;
	joy_pads[k].mockaxes.axisvalue[SDL_CONTROLLER_AXIS_RIGHTY] = ry;
}

void IN_MockPadTriggers (int k, float left, float right)
{
	if (k < 0 || k >= MAX_JOYPADS)
		return;
	joy_pads[k].mockaxes.axisvalue[SDL_CONTROLLER_AXIS_TRIGGERLEFT] = left;
	joy_pads[k].mockaxes.axisvalue[SDL_CONTROLLER_AXIS_TRIGGERRIGHT] = right;
}
