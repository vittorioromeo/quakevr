// QVR: (textedit) the menus' text fields' editing.
// Moved as it was out of menu.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
QVR (textedit): the menus' text fields (Setup's names, the LAN page's port, address and room code) edited by the one
text-field editor every text entry uses (vr/vr_textedit.h): a field's caret and selection kept while it is the one
edited.
*/
static const char	*m_editfield;			// seat-shared: one menu (the field whose caret is kept)
static int			m_editcaret = -1;		// seat-shared: (as m_editfield)
static int			m_editanchor = -1;		// seat-shared: (as m_editfield)

static textedit_t M_FieldEdit (char *buf, int cap, int maxlen, int (*accept) (int ch))
{
	textedit_t te = TextEdit_Make (buf, cap, 0);
	te.maxlen = maxlen;
	te.accept = accept;
	if (m_editfield == buf && m_editcaret >= 0)
	{
		te.caret = m_editcaret;
		te.anchor = m_editanchor;
		TextEdit_Clamp (&te);
	}
	return te;
}

static void M_FieldDone (const textedit_t *te)
{
	m_editfield = te->text;
	m_editcaret = te->caret;
	m_editanchor = TextEdit_Selection (te, NULL, NULL) ? te->anchor : -1;
}

// A key for the field: true when it took it (Left/Right, Home/End, Backspace/Delete, Shift's and Ctrl's).
static qboolean M_FieldKey (char *buf, int cap, int maxlen, int (*accept) (int ch), int key)
{
	textedit_t te = M_FieldEdit (buf, cap, maxlen, accept);
	int result = TextEdit_KeyEvent (&te, key);
	M_FieldDone (&te);
	return result != TEXTEDIT_IGNORED;
}

static void M_FieldChar (char *buf, int cap, int maxlen, int (*accept) (int ch), int key)
{
	textedit_t te = M_FieldEdit (buf, cap, maxlen, accept);
	TextEdit_Char (&te, key);
	M_FieldDone (&te);
}

// The field's text at (cx, cy), the selection highlighted and (`active`) the caret blinking where it is.
static void M_DrawField (int cx, int cy, char *buf, int cap, qboolean active)
{
	textedit_t te = M_FieldEdit (buf, cap, 0, NULL);
	if (active)
		TextEdit_DrawSelection (&te, 0, cap, (float) cx, (float) cy - 1.f, 8.f, 10.f, 0.6f);
	M_Print (cx, cy, buf);
	if (active)
		M_DrawTextCursor (cx + 8 * te.caret, cy);
}

static int M_AcceptDigit (int ch)
{
	return ch >= '0' && ch <= '9' ? ch : 0;
}

static int M_AcceptRoomLetter (int ch) // QVR: (B23) a room code: its letters, upper case
{
	if (ch >= 'a' && ch <= 'z')
		ch -= 'a' - 'A';
	return ch >= 'A' && ch <= 'Z' ? ch : 0;
}
