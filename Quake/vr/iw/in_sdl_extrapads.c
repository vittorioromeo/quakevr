// QVR: IN_RefreshExtraPads, splitscreen's pads 1-3 opened and closed.
// Moved as it was out of in_sdl.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: pads 1-3: every other game controller plugged in, opened into a free pad; the ones unplugged closed (their
// device indices brought up to date). Pad 0 (IN_UseController) is chosen first, as before.
static void IN_RefreshExtraPads (void)
{
	int i, k, count;
	joypad_t *pad;

	if (!SDL_WasInit (SDL_INIT_GAMECONTROLLER))
		return;
	count = SDL_NumJoysticks ();
	for (k = 1; k < MAX_JOYPADS; k++)
	{
		pad = &joy_pads[k];
		if (!pad->controller)
			continue;
		pad->device = -1;
		for (i = 0; i < count; i++)
			if (SDL_JoystickGetDeviceInstanceID (i) == pad->instanceid)
				pad->device = i;
		if (pad->device == -1)
		{
			Con_Printf ("Gamepad removed: %s\n", pad->name);
			IN_ClosePad (pad);
		}
	}
	for (i = 0; i < count; i++)
	{
		if (!SDL_IsGameController (i) || IN_PadForInstance (SDL_JoystickGetDeviceInstanceID (i)))
			continue;
		for (k = 1; k < MAX_JOYPADS && joy_pads[k].controller; k++)
			;
		if (k == MAX_JOYPADS)
			break;
		IN_OpenPad (&joy_pads[k], i);
	}
}
