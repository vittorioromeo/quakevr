// QVR: IN_MockKeyboardKey, vr_seat_test's keyboard.
// Moved as it was out of in_sdl.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: vr_seat_test's keyboard: a real SDL key event for a Quake key (its scancode), handled as the keyboard's
void IN_MockKeyboardKey (int key, qboolean down)
{
	SDL_Event event;
	int sc;

	for (sc = 0; sc < SDL_NUM_SCANCODES && IN_SDL2_ScancodeToQuakeKey ((SDL_Scancode) sc) != key; sc++)
		;
	if (sc == SDL_NUM_SCANCODES)
		return;
	memset (&event, 0, sizeof (event));
	event.type = down ? SDL_KEYDOWN : SDL_KEYUP;
	event.key.state = down ? SDL_PRESSED : SDL_RELEASED;
	event.key.keysym.scancode = (SDL_Scancode) sc;
	SDL_PushEvent (&event);
	IN_SendKeyEvents ();
}
