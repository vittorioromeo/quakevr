// QVR: consolemod: Con_CheckResize's re-wrapping walk over the old buffer.
// Moved as it was out of console.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR (consolemod): Con_CheckResize's walk over the old buffer, a message (its wrapped rows joined again) at a time.
typedef struct
{
	const char			*text;		// the old buffer
	const unsigned char	*wrapped;	// its rows' con_wrapped
	int					width, total;	// its line width and lines
	int					line, last;		// the row being read, the newest
	int					col, len;		// the next character in it, its length
	qboolean			pad;			// a word was wrapped after it: a space between
} conreflow_t;

static void Con_ReflowRow (conreflow_t *r)
{
	const char *row = r->text + (r->line % r->total) * r->width;
	int next = r->line < r->last ? r->wrapped[(r->line + 1) % r->total] : 0;
	r->col = 0;
	r->len = r->width;
	if (next != 2) // (cut mid-word onto the next row: all of it; else without the spaces after it)
		while (r->len > 0 && (row[r->len - 1] & 0x7f) == ' ')
			r->len--;
	r->pad = next == 1;
}

// The message's next character, or -1 at its end.
static int Con_ReflowNext (conreflow_t *r)
{
	for (;;)
	{
		if (r->col < r->len)
			return (unsigned char) r->text[(r->line % r->total) * r->width + r->col++];
		if (r->pad)
		{
			r->pad = false;
			return ' ';
		}
		if (r->line >= r->last || !r->wrapped[(r->line + 1) % r->total])
			return -1;
		r->line++;
		Con_ReflowRow (r);
	}
}

// A new row in the new buffer, after *line.
static void Con_ReflowFeed (int *line, int *x, int kind, int stamp)
{
	int slot;
	(*line)++;
	slot = *line % con_totallines;
	Q_memset (con_text + slot * con_linewidth, ' ', con_linewidth);
	con_stamps[slot] = stamp;
	con_wrapped[slot] = (unsigned char) kind;
	*x = 0;
}
