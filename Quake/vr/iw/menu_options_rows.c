// QVR: menumerge: Ironwail's options as the merged Options' rows (ids, cvars, values).
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: menumerge: the merged Options' rows of Ironwail's options (vr_menu.cpp Item::Classic). The ids by their enum's
// names ("OPT_GAMMA"), so the VR menu's pages name them without this file's enum.
static const char *const options_ids[] =
{
	#define ADD_OPTION_ID(id, name) #id,
	OPTIONS_LIST (PP_IGNORE_ARGS, ADD_OPTION_ID, PP_IGNORE_ARGS)
	#undef ADD_OPTION_ID
};

int M_Options_IdOf (const char *id)
{
	int i;
	for (i = 0; i < (int) countof (options_ids); i++)
		if (!strcmp (options_ids[i], id))
			return i;
	return -1;
}

const char *M_Options_Name (int id)
{
	return (unsigned int) id < countof (options_names) ? options_names[id] : "";
}

// QVR (ironwailrows): the settings an option's row changes (M_AdjustSliders), the first its own: the VR menu's changed
// mark, Reset This Page, Changed Settings and Search treat its row as one of their own settings. None: a screen or an
// action (Display, Key Setup, Reset All...), or the window's video mode (applied by Ironwail's Display screen).
static const char *M_Options_CvarNames (int id)
{
	switch (id)
	{
	case OPT_PREVIEW:			return "ui_live_preview";
	case OPT_GAMMA:				return "gamma";
	case OPT_CONTRAST:			return "contrast";
	case OPT_MOUSESPEED:		return "sensitivity";
	case OPT_INVMOUSE:			return "m_pitch";
	case OPT_SNDVOL:			return "volume";
	case OPT_MUSICVOL:			return "bgmvolume";
	case OPT_UISCALE:			return "scr_conscale scr_menuscale scr_sbarscale scr_crosshairscale";
	case OPT_PIXELASPECT:		return "scr_pixelaspect";
	case OPT_UIMOUSE:			return "ui_mouse ui_mouse_sound";
	case OPT_HUDSTYLE:			return "scr_hudstyle";
	case OPT_SBALPHA:			return "scr_sbaralpha";
	case OPT_HUDLEVEL:			return "viewsize";
	case OPT_CROSSHAIR:			return "crosshair";
	case OPT_SHOWSPEED:			return "scr_showspeed";
	case OPT_SHOWTIME:			return "scr_clock";
	case OPT_SHOWFPS:			return "scr_showfps";
	case OPT_MENUBGSTYLE:		return "scr_menubgstyle";
	case OPT_MENUBGALPHA:		return "scr_menubgalpha";
	case OPT_CENTERPRINTBG:		return "scr_centerprintbg";
	case OPT_CONALPHA:			return "scr_conalpha";
	case OPT_CONBRIGHTNESS:		return "scr_conbrightness";
	case OPT_CONFIRMQUIT:		return "cl_confirmquit";
	case OPT_VSYNC:				return "vid_vsync";
	case OPT_FPSLIMIT:			return "host_maxfps";
	case OPT_SOFTEMU:			return "r_softemu";
	case OPT_SOFTEMU_MDL:		return "r_softemu_mdl_warp";
	case OPT_ENHANCEDMODELS:	return "r_enhancedmodels";
	case OPT_ANIMLERP:			return "r_lerpmodels r_lerpmove";
	case OPT_TEXFILTER:			return "gl_texturemode";
	case OPT_ANISO:				return "gl_texture_anisotropy";
	case OPT_FSAA_MODE:			return "vid_fsaamode";
	case OPT_ALPHAMODE:			return "r_oit r_alphasort";
	case OPT_PARTICLES:			return "r_particles";
	case OPT_WATERWARP:			return "r_waterwarp";
	case OPT_DLIGHTS:			return "r_dynamic";
	case OPT_FOV:				return "fov";
	case OPT_FOVDISTORT:		return "cl_gun_fovscale";
	case OPT_FLASHALPHA:		return "gl_cshiftpercent";
	case OPT_RECOIL:			return "v_gunkick";
	case OPT_VIEWBOB:			return "cl_bob cl_rollangle";
	case OPT_ANGLELIMITS:		return "cl_maxpitch cl_minpitch";
	case OPT_ALWAYSRUN:			return "cl_alwaysrun cl_forwardspeed cl_backspeed";
	case OPT_ALWAYSMLOOK:		return "freelook";
	case OPT_LOOKSTRAFE:		return "lookstrafe";
	case OPT_LOOKSPRING:		return "lookspring";
	case OPT_LANGUAGE:			return "language";
	case OPT_MUSICEXT:			return "bgm_extmusic";
	case OPT_WATERSNDFX:		return "snd_waterfx";
	default:					return "";
	}
}

int M_Options_Cvars (int id, cvar_t **out, int max)
{
	const char *names = M_Options_CvarNames (id);
	int n = 0;
	while (*names && n < max)
	{
		char name[64];
		int len = 0;
		while (names[len] && names[len] != ' ' && len < (int) sizeof (name) - 1)
		{
			name[len] = names[len];
			len++;
		}
		name[len] = 0;
		names += len;
		while (*names == ' ')
			names++;
		if ((out[n] = Cvar_FindVar (name)) != NULL)
			n++;
	}
	return n;
}

// Its value as this menu draws it: the text, and 0 (text), 1 (a bar, *frac 0..1) or 2 (a switch, *frac 0 or 1).
int M_Options_Value (int id, char *buf, int size, float *frac)
{
	m_options_capture.on = true;
	M_OptCap_Text (0, 0.f, "");
	m_options_override = id; // (its draw asks whether it is selected: never a grabbed slider)
	M_Options_DrawItem (0, id);
	m_options_override = -1;
	m_options_capture.on = false;
	q_strlcpy (buf, m_options_capture.text, size);
	*frac = m_options_capture.frac;
	return m_options_capture.kind;
}

// Left (-1) or right (+1) on it, as on this menu's row.
void M_Options_Adjust (int id, int dir)
{
	if ((unsigned int) id >= countof (options_names))
		return;
	m_options_override = id;
	M_AdjustSliders (dir);
	m_options_override = -1;
}

// An item that opens a screen or does something (Key Setup, Display, Reset All...): its enter (M_Options_Enter)
qboolean M_Options_Opens (int id)
{
	switch (id)
	{
	case OPT_VIDEO: case OPT_CUSTOMIZE: case OPT_GAMEPAD: case OPT_CTRLBIND: case OPT_CONSOLE:
	case OPT_DEFAULTS: case OPT_BUGREPORT:
		return true;
	default:
		return false;
	}
}

static void M_Options_ResetDefaults (void);

void M_Options_Enter (int id)
{
	m_entersound = true;
	switch (id)
	{
	case OPT_CUSTOMIZE:		M_Menu_Keys_f (); break;
	case OPT_CONSOLE:		m_state = m_none; Con_ToggleConsole_f (); break;
	case OPT_BUGREPORT:		Cbuf_AddText ("bugreport\n"); break;
	case OPT_DEFAULTS:
		M_Confirm ("This will reset all controls\nand stored cvars. Continue?", "Reset", "Cancel", 15.f, M_Options_ResetDefaults);
		break;
	case OPT_VIDEO:			M_Menu_Video_f (); break;
	case OPT_GAMEPAD:		M_Menu_Gamepad_f (); break;
	case OPT_CTRLBIND:		VR_BindSetup_Open (); break;
	default:				M_Options_Adjust (id, 1); break;
	}
}
