// QVR: consolemod: the console's cvars, colours, layout and UI state.
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
QVR (consolemod, archive/ROUND26.md): the drop-down console in the menus' look (vr_menupaint.hpp's colours, the same font):
the log over a warm dark panel, a gap, the prompt on its own row, and a status bar at the bottom with buttons (Clear,
Time, A- A+ the font size, Ln- Ln+ the line spacing, Reset) and the accent line along the bottom edge, which the mouse
drags to make the console taller or shorter. A scroll bar right of the log; timestamps right-aligned (con_timestamps);
the buffer re-wrapped, not cut, when its width changes (the font size: scr_conscale). Each button is a `con_view`
command too (and `con_view test`, its self-test).
*/
cvar_t		con_height_vr = {"con_height_vr", "1", CVAR_ARCHIVE};	// QVR: the same in the headset, a part of the menus' central zone
cvar_t		con_height = {"con_height", "0.5", CVAR_ARCHIVE};		// the console's height while down (part of the screen)
cvar_t		con_linespacing = {"con_linespacing", "1", CVAR_ARCHIVE};	// pixels between the log's rows (0..8)
cvar_t		con_timestamps = {"con_timestamps", "0", CVAR_ARCHIVE};	// each message's time right of its first row
cvar_t		con_theme = {"con_theme", "1", CVAR_ARCHIVE};			// 1: the menus' warm dark panel; 0: Quake's picture alone

#define		CON_MIN_HEIGHT	0.2f
#define		CON_MAX_SPACING	8
#define		CON_BAR_HEIGHT	15	// the status bar (canvas pixels): its top line, the buttons, the accent line
#define		CON_PROMPT_PAD	2	// round the line being typed, in its row
#define		CON_LOG_GAP		6	// between the log and the prompt's row
#define		CON_MIN_WIDTH	38	// the narrowest line (vid.conwidth 320): the per-line arrays' size
#define		CON_FONT_STEP	0.25f

// The menus' colours (vr_menupaint.hpp, menupaint::colors).
static const float	con_rgb_panel[3] = {0.07f, 0.055f, 0.04f};	// boxFill
static const float	con_rgb_track[3] = {0.16f, 0.13f, 0.10f};		// track
static const float	con_rgb_border[3] = {0.60f, 0.40f, 0.18f};	// boxBorder
static const float	con_rgb_accent[3] = {1.f, 0.70f, 0.30f};		// highlightEdge
static const float	con_rgb_hover[3] = {0.45f, 0.26f, 0.08f};		// buttonHover
static const float	con_rgb_thumb[3] = {0.86f, 0.55f, 0.18f};		// scrollThumb
static const float	con_rgb_knob[3] = {0.62f, 0.58f, 0.52f};		// knobOff
static const float	con_rgb_label[3] = {0.92f, 0.88f, 0.80f};		// the buttons' labels (Quake's white, warmed)

// Each line of the buffer (by its slot, line % con_totallines): its time (seconds into the day, -1 none) and how it
// began: 0 a new message, 1 a word wrapped onto it, 2 a line too long cut onto it (Con_CheckResize joins those again).
static int				*con_stamps;	// QVR: seat-shared: the one console's
static unsigned char	*con_wrapped;	// QVR: seat-shared: the one console's
static int				con_wrapkind;		// QVR: seat-shared: the one console's; the next line's (Con_Print)
static int				con_used;			// QVR: seat-shared: the one console's; lines printed since the last clear (the scroll bar's and Con_Scroll's end)
static time_t			con_stamptime;		// QVR: seat-shared: the one console's; the last time asked, and its seconds into the day
static int				con_stampsecs;	// QVR: seat-shared: the one console's

// Where the parts go on the console canvas (Con_UpdateLayout): the log's rows go up from logbottom, the newest first.
typedef struct
{
	int		pitch;		// a row's height (8 + con_linespacing)
	int		textofs;	// its text's offset down in it
	int		top;		// the console's top (vid.conheight - con_vislines)
	int		logbottom;
	int		rows;		// the log's rows (the top one perhaps partly shown)
	int		prompttop;	// the prompt row's box
	int		inputy;		// the line being typed
	int		bartop;		// the status bar's
} conlayout_t;
static conlayout_t	con_layout;	// QVR: seat-shared: the one console's

typedef enum
{
	CB_CLEAR,
	CB_TIME,
	CB_FONTDOWN,
	CB_FONTUP,
	CB_LINEDOWN,
	CB_LINEUP,
	CB_RESET,
	CB_COUNT
} conbutton_t;
static const char *const	con_buttonlabels[CB_COUNT] = {"Clear", "Time", "A-", "A+", "Ln-", "Ln+", "Reset"};
static const char *const	con_buttonargs[CB_COUNT] = {"clear", "timestamps", "font-", "font+", "line-", "line+", "reset"};

typedef enum
{
	CUI_NONE,
	CUI_BUTTON,
	CUI_RESIZE,	// the bottom edge (and the bar round the buttons): dragged up and down
	CUI_SCROLL,	// the scroll bar
} conuikind_t;

typedef struct
{
	conuikind_t	kind;
	int			button;
} conhit_t;

static conhit_t	con_uihover;		// QVR: seat-shared: the one console's; under the mouse, not pressed
static conhit_t	con_uipress;		// QVR: seat-shared: the one console's; a press held on a part
static float	con_resizegrab;		// QVR: seat-shared: the one console's; window pixels from the mouse down to the bottom edge, at the press
static float	con_drawalpha = 1.f;	// QVR: seat-shared: the one console's; Con_DrawConsole's fade (the options' previews)

static void Con_ViewAction (const char *arg);
static void Con_View_f (void);
