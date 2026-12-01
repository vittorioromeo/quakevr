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
	if (held && !pad->joinheld && sv.active && svs.maxclients > 1 && !cls.demoplayback && cls.signon == SIGNONS)
		VR_SeatDropIn (k);
	pad->joinheld = held;
}
