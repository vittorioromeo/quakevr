// QVR: Mod_EntsHighestSubmodel, a stale .ent's brush models checked.
// Moved as it was out of gl_model.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
Mod_EntsHighestSubmodel

Quake VR addition: the highest brush submodel ("model" "*N") the entity text uses, or -1 for none.
=================
*/
static int Mod_EntsHighestSubmodel (const char *data)
{
	char	key[64];
	int		highest = -1;

	while ((data = COM_Parse (data)) != NULL)
	{
		if (com_token[0] == '{' || com_token[0] == '}')
			continue;
		q_strlcpy (key, com_token, sizeof (key));
		data = COM_Parse (data);
		if (!data)
			break;
		if (!strcmp (key, "model") && com_token[0] == '*')
			highest = q_max (highest, atoi (com_token + 1));
	}
	return highest;
}
