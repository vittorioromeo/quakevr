// QVR: a pad no seat polls kept as read, and split11's drop-in (IN_PadKeepAsRead, IN_PadDropIn).
// Moved as it was out of in_sdl.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
IN_PadKeepAsRead -- QVR (splitscreen)

A pad no seat polls (the join screen has it, or it drives none): its state kept as read, so what it holds when a seat
polls it again is no press there; nor a key repeat (split11: a held Start's repeat, a press to a seat that never saw
the press, opened the seat's menu as the join screen shut).
================
*/
static void IN_PadKeepAsRead (joypad_t *pad)
{
	int i;
	for (i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++)
	{
		pad->buttonstate.buttondown[i] = pad->mock ? pad->mockbuttons.buttondown[i] : SDL_GameControllerGetButton (pad->controller, (SDL_GameControllerButton)i);
		if (pad->buttonstate.buttondown[i])
			pad->buttontimer[i] = Sys_DoubleTime () + 1e9; // (no repeat until it is let go and pressed again)
	}
	for (i = 0; i < SDL_CONTROLLER_AXIS_MAX; i++)
		pad->axisstate.axisvalue[i] = pad->mock ? pad->mockaxes.axisvalue[i] : SDL_GameControllerGetAxis (pad->controller, (SDL_GameControllerAxis)i) / 32768.0f;
}

/*
================
IN_PadDropIn -- QVR (split11)

A pad that drives no seat (one that left its seat, or a spare) in a running local multiplayer game, flatscreen: its
Start or A joins it as the next free seat at once (drop-in, no menu: VR_SeatDropIn).
================
*/
static void IN_PadDropIn (int k)
{
	joypad_t *pad = &joy_pads[k];
	qboolean held;
	if (!pad->controller && !pad->mock)
		return;
	// (its state kept as read, as the join screen keeps it: the buttons held as it joins are no presses in its seat, so
	// the Start that joins opens no seat menu and the A no jump)
	IN_PadKeepAsRead (pad);
	held = pad->buttonstate.buttondown[SDL_CONTROLLER_BUTTON_START] || pad->buttonstate.buttondown[SDL_CONTROLLER_BUTTON_A];
	if (held && !pad->joinheld && VR_HostsWorld () && VR_HostCapacity () > 1 && !cls.demoplayback && cls.signon == SIGNONS)
		VR_SeatDropIn (k);
	pad->joinheld = held;
}

/*
================
IN_RescanPads -- QVR (splitfix)

A game controller SDL knows that no pad has open (its device-added event missed: his two controllers of one model
plugged in as the game started, 2026-12-04: the second one did nothing until plugged in again) opened as a free pad,
looked for once a second (pad 0 first when it has none, as IN_SetupJoystick picks).
================
*/
static double in_padrescan_next; // seat-shared: the next look (Sys_DoubleTime)
static int in_padrescans; // seat-shared: the controllers it found (vr_split_hotplug_test)

static void IN_RescanPads (void)
{
	int i, count;
	const double now = Sys_DoubleTime ();
	if (!SDL_WasInit (SDL_INIT_GAMECONTROLLER) || now < in_padrescan_next)
		return;
	in_padrescan_next = now + 1.0;
	count = SDL_NumJoysticks ();
	for (i = 0; i < count; i++)
		if (SDL_IsGameController (i) && !IN_PadForInstance (SDL_JoystickGetDeviceInstanceID (i)))
			break;
	if (i == count)
		return;
	if (joy_primary->instanceid == -1 && !joy_primary->mock)
		IN_UseController (i);
	IN_RefreshExtraPads ();
	if (IN_PadForInstance (SDL_JoystickGetDeviceInstanceID (i))) // (none free, or it didn't open: quietly next time)
	{
		Con_Printf ("Gamepad found (device %d, no pad had it open)\n", i);
		in_padrescans++;
	}
}

int IN_PadRescans (void)
{
	return in_padrescans;
}

void IN_RescanPadsNow (void)
{
	in_padrescan_next = 0.0;
}
