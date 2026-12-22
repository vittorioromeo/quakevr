// Client material loaders from gl_model.c. Included by gl_model_view.c.
/*
=================
Mod_CheckFullbrights -- johnfitz
=================
*/
qboolean Mod_CheckFullbrights (byte *pixels, int count) // QVR: not static (vr_modelload.cpp)
{
	extern uint32_t is_fullbright[];
	int i;
	for (i = 0; i < count; i++)
	{
		if (GetBit (is_fullbright, *pixels++))
			return true;
	}
	return false;
}

static void Mod_LoadMD5Skins (qmodel_t *mod, aliashdr_t *surf, const char *shader)
{
	char texname[MAX_QPATH];
	// QVR BEGIN: Quake VR's body skins (shader "vrbody": VR_MD5SharedSkins) are one copy for all its builds and bare/bracer
	// models, which use the same four skins: unowned and kept for the session (TEXPREF_PERSIST), as are their normal maps
	// (a normal map takes its skin's owner and persistence); a model's own skins are its own as before
	qmodel_t *skinowner = VR_MD5SharedSkins (shader) ? NULL : mod;
	int skinpersist = skinowner ? 0 : TEXPREF_PERSIST;
	// Older installs can still have the numbered damage skins. Do not decode or upload those.
	const int skinlimit = !skinowner ? 4 : !q_strcasecmp (shader, "hand_rig") ? 1 : MAX_SKINS;

	if (VR_RangerHeadSkins (surf, shader)) // QVR: the detailed head's mesh: his own skin, from his model (vr_rangerhead.cpp)
		return;

	VR_MD5SkinsReset (); // QVR: (VR_MD5SkinNormalMap) the islands made anew for this surface
	// QVR END

	//MD5 violation: the skin is a single material. adding prefixes/postfixes here is the wrong thing to do.
	//but we do so anyway, because rerelease compat.
	for (surf->numskins = 0; surf->numskins < skinlimit; surf->numskins++)
	{
		unsigned int fwidth, fheight, f;
		enum srcformat fmt = SRC_RGBA;
		void *data;
		int mark = Hunk_LowMark ();
		for (f = 0; f < countof(surf->gltextures[0]); f++)
		{
			q_snprintf(texname, sizeof(texname), "progs/%s_%02u_%02u", shader, surf->numskins, f);

			// QVR BEGIN: a shared skin another model loaded already (its normal map is linked to it already)
			if (!skinowner && (surf->gltextures[surf->numskins][f] = TexMgr_FindTexture (NULL, texname)) != NULL)
			{
				gltexture_t *fb = TexMgr_FindTexture (NULL, va ("%s_glow", texname));
				surf->fbtextures[surf->numskins][f] = fb ? fb : TexMgr_FindTexture (NULL, va ("%s_luma", texname));
				continue;
			}

			// QVR END
			double t0 = Sys_DoubleTime (); // QVR: load timing (vr_startup_times)
			data = Image_LoadImage (texname, (int*)&fwidth, (int*)&fheight, &fmt);
			VR_TimeAdd ("        md5: skin images read and decoded", Sys_DoubleTime () - t0); // QVR
			//now load whatever we found
			if (data) //load external image
			{
				t0 = Sys_DoubleTime (); // QVR
				surf->gltextures[surf->numskins][f] = TexMgr_LoadImage (skinowner, texname, fwidth, fheight, fmt, data, texname, 0, TEXPREF_ALPHA|TEXPREF_NOBRIGHT|TEXPREF_MIPMAP|skinpersist ); // QVR: skinowner, skinpersist
				VR_TimeAdd ("        md5: skins prepared and uploaded", Sys_DoubleTime () - t0); // QVR
				surf->fbtextures[surf->numskins][f] = NULL;
				if (fmt == SRC_INDEXED)
				{	//8bit base texture. use it for fullbrights.
					if (Mod_CheckFullbrights (data, fwidth*fheight))
						surf->fbtextures[surf->numskins][f] = TexMgr_LoadImage (skinowner, va("%s_luma", texname), fwidth, fheight, fmt, data, texname, 0, TEXPREF_ALPHA|TEXPREF_FULLBRIGHT|TEXPREF_MIPMAP|skinpersist ); // QVR: the shared body skins' owner (skinowner)
				}
				else
				{	//we found a 32bit base texture.
					// QVR BEGIN: its glow (or luma) picture read here: TexMgr_LoadImage reads no file itself, so the engine made a texture
					// of no size for every such skin (GL_INVALID_VALUE), a glow picture there or not: never shown, black when there was none
					int g;
					for (g = 0; g < 2 && !surf->fbtextures[surf->numskins][f]; g++)
					{
						int glowwidth, glowheight;
						enum srcformat glowfmt = SRC_RGBA;
						byte *glow;
						char glowname[MAX_QPATH];
						q_snprintf(glowname, sizeof(glowname), "progs/%s_%02u_%02u_%s", shader, surf->numskins, f, g ? "luma" : "glow");
						glow = Image_LoadImage (glowname, &glowwidth, &glowheight, &glowfmt);
						if (glow)
							surf->fbtextures[surf->numskins][f] = TexMgr_LoadImage(skinowner, glowname, glowwidth, glowheight, glowfmt, glow, glowname, 0, TEXPREF_MIPMAP|skinpersist); // (the shared body skins' owner)
					}
					// QVR END
				}

				VR_MD5SkinNormalMap (surf, surf->gltextures[surf->numskins][f], shader, surf->numskins, f, (byte *) data, fmt, fwidth, fheight); // QVR

				//now try to load glow/luma image from the same place
				Hunk_FreeToLowMark (mark);
			}
			else
				break;
		}
		if (f == 0)
			break;	//no images loaded...

		//this stuff is hideous.
		if (f < 2)
		{
			surf->gltextures[surf->numskins][1] = surf->gltextures[surf->numskins][0];
			surf->fbtextures[surf->numskins][1] = surf->fbtextures[surf->numskins][0];
		}
		if (f == 3)
			Con_Warning("progs/%s_%02u_##: 3 skinframes found...\n", shader, surf->numskins);
		if (f < 4)
		{
			surf->gltextures[surf->numskins][3] = surf->gltextures[surf->numskins][1];
			surf->gltextures[surf->numskins][2] = surf->gltextures[surf->numskins][0];

			surf->fbtextures[surf->numskins][3] = surf->fbtextures[surf->numskins][1];
			surf->fbtextures[surf->numskins][2] = surf->fbtextures[surf->numskins][0];
		}
	}
	VR_MD5SkinsReset (); // QVR
	surf->skinwidth = surf->gltextures[0][0]?surf->gltextures[0][0]->width:1;
	surf->skinheight = surf->gltextures[0][0]?surf->gltextures[0][0]->height:1;
}

// =======================================================================
// == MD3 Model Loader Helpers ===========================================
// =======================================================================


// Helper function to check if a name already exists in a list.
static qboolean NameInList (const char* name, char** list, int list_count) {
	int i;
	for (i = 0; i < list_count; i++) {
		if (strcmp (name, list[i]) == 0) {
			return true;
		}
	}
	return false;
}

// Bidirectionally validates a loaded skin file buffer against the MD3's surface names
static qboolean Mod_ValidateSkinFile (const char* skinbuffer, char** md3_surface_names, int num_md3_surfaces, const char* skinpath_for_debug)
{
	int validation_hunk_mark = Hunk_LowMark ();
	int i, j;

	char** unique_md3_names = (char**)Hunk_Alloc (num_md3_surfaces * sizeof (char*));
	int num_unique_md3_names = 0;

	for (i = 0; i < num_md3_surfaces; i++) {
		if (!NameInList (md3_surface_names[i], unique_md3_names, num_unique_md3_names)) {
			unique_md3_names[num_unique_md3_names++] = md3_surface_names[i];
		}
	}

	char** unique_skin_names = (char**)Hunk_Alloc (num_md3_surfaces * sizeof (char*));
	char* skin_name_storage = (char*)Hunk_Alloc (num_md3_surfaces * MAX_QPATH);
	int num_unique_skin_names = 0;
	int skin_name_storage_ofs = 0;

	const char* s_check = skinbuffer;
	qboolean skin_parse_valid = true;

	// Skip header line
	const char* first_line_end = strchr (s_check, '\n');
	if (first_line_end && strchr (s_check, ',') > first_line_end) { s_check = first_line_end + 1; }

	while (*s_check) {
		char mesh_name[MAX_QPATH];
		const char* comma;

		while (*s_check && isspace (*s_check)) s_check++;
		if (!*s_check) break;

		comma = strchr (s_check, ',');
		if (!comma) { s_check = strchr (s_check, '\n'); if (!s_check) break; s_check++; continue; }

		j = comma - s_check;
		if (j < MAX_QPATH) {
			strncpy (mesh_name, s_check, j);
			mesh_name[j] = '\0';

			if (!NameInList (mesh_name, unique_skin_names, num_unique_skin_names)) {
				if (num_unique_skin_names >= num_md3_surfaces || (skin_name_storage_ofs + j + 1) > (num_md3_surfaces * MAX_QPATH)) {
					Con_DPrintf2 ("Mod_LoadMD3Model: Skin %s has too many unique surfaces. Rejecting.\n", skinpath_for_debug);
					skin_parse_valid = false;
					break;
				}

				char* new_name = skin_name_storage + skin_name_storage_ofs;
				strcpy (new_name, mesh_name);
				unique_skin_names[num_unique_skin_names++] = new_name;
				skin_name_storage_ofs += (j + 1);
			}
		}

		s_check = strchr (s_check, '\n');
		if (!s_check) break;
		s_check++;
	}

	if (!skin_parse_valid) {
		Hunk_FreeToLowMark (validation_hunk_mark);
		return false;
	}

	if (num_unique_skin_names != num_unique_md3_names) {
		Con_DPrintf2 ("Mod_LoadMD3Model: Skin %s has %d unique surfaces, but MD3 has %d. Rejecting.\n",
			skinpath_for_debug, num_unique_skin_names, num_unique_md3_names);
		Hunk_FreeToLowMark (validation_hunk_mark);
		return false;
	}

	for (i = 0; i < num_unique_skin_names; i++) {
		if (!NameInList (unique_skin_names[i], unique_md3_names, num_unique_md3_names)) {
			Con_DPrintf2 ("Mod_LoadMD3Model: Skin %s references unique surface '%s' not found in MD3. Rejecting.\n",
				skinpath_for_debug, unique_skin_names[i]);
			Hunk_FreeToLowMark (validation_hunk_mark);
			return false;
		}
	}

	Hunk_FreeToLowMark (validation_hunk_mark);
	return true;
}

// Loads fb textures corresponding to a base texture
static void Mod_LoadMD3_LoadGlowLuma (qmodel_t* mod, aliashdr_t* hdr, int skinnum, int frame, const char* base_texture_name_no_ext,	void* base_data, int fwidth, int fheight, enum srcformat fmt)
{
	char glow_path[MAX_QPATH], luma_path[MAX_QPATH];
	struct gltexture_s* fb_tex = NULL;

	q_snprintf (glow_path, sizeof (glow_path), "%s_glow", base_texture_name_no_ext);
	q_snprintf (luma_path, sizeof (luma_path), "%s_luma", base_texture_name_no_ext);

	if (fmt == SRC_INDEXED)
	{
		if (Mod_CheckFullbrights (base_data, fwidth * fheight))
		{
			fb_tex = TexMgr_LoadImage (mod, luma_path, fwidth, fheight, fmt, base_data, luma_path, 0, TEXPREF_MIPMAP | TEXPREF_FULLBRIGHT);
		}
	}
	else
	{
		unsigned int fb_width, fb_height;
		enum srcformat fb_fmt = SRC_RGBA;
		void* fb_data;

		fb_data = Image_LoadImage (glow_path, (int*)&fb_width, (int*)&fb_height, &fb_fmt);
		if (fb_data)
		{
			fb_tex = TexMgr_LoadImage (mod, glow_path, fb_width, fb_height, fb_fmt, fb_data, glow_path, 0, TEXPREF_MIPMAP);
		}
		else
		{
			fb_data = Image_LoadImage (luma_path, (int*)&fb_width, (int*)&fb_height, &fb_fmt);
			if (fb_data)
			{
				fb_tex = TexMgr_LoadImage (mod, luma_path, fb_width, fb_height, fb_fmt, fb_data, luma_path, 0, TEXPREF_MIPMAP);
			}
		}
	}

	if (fb_tex)
	{
		if (!hdr->fbtextures[skinnum][frame]) {
			Con_DPrintf2 ("Mod_LoadMD3Model: Adding %s as fb frame %d for model %s\n", fb_tex->name, frame, mod->name);
			hdr->fbtextures[skinnum][frame] = fb_tex;
		}
	}
}

// makes sure a .skin matches the model that is loaded - prevents issues with different naming conventions
static void Mod_LoadMD3_ValidateAndCacheSkinPath (int skinnum, int* valid_skin_path_id,	const char* md3path, const char* basepath,	char** md3_surface_names, int num_md3_surfaces)
{
	char skinpath[MAX_QPATH], * skinbuffer;

	if (valid_skin_path_id[skinnum] != 0)
		return;

	q_snprintf (skinpath, sizeof (skinpath), "%s_%d.skin", md3path, skinnum);
	skinbuffer = (char*)COM_LoadMallocFile (skinpath, NULL);

	if (skinbuffer) {
		if (Mod_ValidateSkinFile (skinbuffer, md3_surface_names, num_md3_surfaces, skinpath)) {
			valid_skin_path_id[skinnum] = 1;
		}
		VR_HeapFree (skinbuffer); // QVR: the engine's counted heap
		skinbuffer = NULL;
	}

	if (valid_skin_path_id[skinnum] == 0) {
		q_snprintf (skinpath, sizeof (skinpath), "%s_%d.skin", basepath, skinnum);
		skinbuffer = (char*)COM_LoadMallocFile (skinpath, NULL);

		if (skinbuffer) {
			if (Mod_ValidateSkinFile (skinbuffer, md3_surface_names, num_md3_surfaces, skinpath)) {
				valid_skin_path_id[skinnum] = 2;
			}
			VR_HeapFree (skinbuffer); // QVR: the engine's counted heap
			skinbuffer = NULL;
		}
	}

	if (valid_skin_path_id[skinnum] == 0) {
		valid_skin_path_id[skinnum] = -1;
	}
}

// loads textures according to a valid .skin file
static void Mod_LoadMD3_LoadSkinFileTextures (qmodel_t* mod, aliashdr_t* hdr, int skinnum,
	const char* skinbuffer, const char* surface_name,
	const char* md3path_for_debug)
{
	char* s = (char*)skinbuffer;
	char* first_line_end = strchr (s, '\n');
	int j;

	if (first_line_end && strchr (s, ',') > first_line_end) { s = first_line_end + 1; }

	while (*s) {
		char mesh_name[MAX_QPATH], texture_path[MAX_QPATH], original_texture_path[MAX_QPATH];
		char* comma;

		while (*s && isspace (*s)) s++;
		if (!*s) break;

		comma = strchr (s, ',');
		if (!comma) { s = strchr (s, '\n'); if (!s) break; s++; continue; }

		j = comma - s;
		if (j < MAX_QPATH) {
			strncpy (mesh_name, s, j);
			mesh_name[j] = '\0';

			if (strcmp (mesh_name, surface_name) == 0) {
				char* path_start = comma + 1;
				while (*path_start && isspace (*path_start)) path_start++;
				j = 0;
				while (path_start[j] && path_start[j] != '\n' && path_start[j] != '\r') j++;

				if (j < MAX_QPATH) {
					strncpy (texture_path, path_start, j);
					texture_path[j] = '\0';

					if (!strstr (texture_path, "_glow") && !strstr (texture_path, "_luma"))
					{
						q_strlcpy (original_texture_path, texture_path, sizeof (original_texture_path));
						COM_StripExtension (texture_path, texture_path, sizeof (texture_path));

						int mark = Hunk_LowMark ();
						unsigned int fwidth, fheight;
						enum srcformat fmt;
						void* data = Image_LoadImage (texture_path, (int*)&fwidth, (int*)&fheight, &fmt);

						if (data) {
							struct gltexture_s* tex = TexMgr_LoadImage (mod, texture_path, fwidth, fheight, fmt, data, texture_path, 0, TEXPREF_MIPMAP);

							for (int frame = 0; frame < 4; frame++) {
								if (!hdr->gltextures[skinnum][frame])
								{
									Con_DPrintf ("Mod_LoadMD3Model: Adding %s as frame %d for model %s\n", original_texture_path, frame, md3path_for_debug);
									hdr->gltextures[skinnum][frame] = tex;
									Mod_LoadMD3_LoadGlowLuma (mod, hdr, skinnum, frame,
										texture_path, data, fwidth, fheight, fmt);
									break;
								}
							}

						}
						Hunk_FreeToLowMark (mark);
					}
				}
			}
		}
		s = strchr (s, '\n');
		if (!s) break;
		s++;
	}
}

// Loads textures for non-.skin md3s according to naming conventions
static void Mod_LoadMD3_LoadNonSkinFileTextures (qmodel_t* mod, aliashdr_t* hdr, const char* surface_name)
{
	char fallback_path[MAX_QPATH];
	unsigned int fwidth, fheight;
	enum srcformat fmt;
	void* data;
	int mark;
	int skinnum, f;

	for (skinnum = 0; skinnum < MAX_SKINS; skinnum++)
	{
		int frames_found = 0;
		for (f = 0; f < 4; f++)
		{
			mark = Hunk_LowMark ();
			fmt = SRC_RGBA;
			data = NULL;

			// surfacename_X_Y
			q_snprintf (fallback_path, sizeof (fallback_path), "progs/%s_%d_%d", surface_name, skinnum, f);
			data = Image_LoadImage (fallback_path, (int*)&fwidth, (int*)&fheight, &fmt);
			if (!data) {
				q_snprintf (fallback_path, sizeof (fallback_path), "textures/%s_%d_%d", surface_name, skinnum, f);
				data = Image_LoadImage (fallback_path, (int*)&fwidth, (int*)&fheight, &fmt);
			}

			if (data) {
				hdr->gltextures[skinnum][f] = TexMgr_LoadImage (mod, fallback_path, fwidth, fheight, fmt, data, fallback_path, 0, TEXPREF_MIPMAP);
				hdr->numskins = skinnum + 1;
				frames_found++;

				char base_tex_name[MAX_QPATH];
				COM_StripExtension (fallback_path, base_tex_name, sizeof (base_tex_name));
				Mod_LoadMD3_LoadGlowLuma (mod, hdr, skinnum, f,
					base_tex_name, data, fwidth, fheight, fmt);
			}
			else {
				Hunk_FreeToLowMark (mark);
				break;
			}
			Hunk_FreeToLowMark (mark);
		}

		if (frames_found > 0) {
			continue;
		}

		mark = Hunk_LowMark ();
		fmt = SRC_RGBA;
		data = NULL;

		// surfacename_X
		q_snprintf (fallback_path, sizeof (fallback_path), "progs/%s_%d", surface_name, skinnum);
		data = Image_LoadImage (fallback_path, (int*)&fwidth, (int*)&fheight, &fmt);
		if (!data) {
			q_snprintf (fallback_path, sizeof (fallback_path), "textures/%s_%d", surface_name, skinnum);
			data = Image_LoadImage (fallback_path, (int*)&fwidth, (int*)&fheight, &fmt);
		}

		if (data) {
			hdr->gltextures[skinnum][0] = TexMgr_LoadImage (mod, fallback_path, fwidth, fheight, fmt, data, fallback_path, 0, TEXPREF_MIPMAP);
			hdr->numskins = skinnum + 1;

			char base_tex_name[MAX_QPATH];
			COM_StripExtension (fallback_path, base_tex_name, sizeof (base_tex_name));
			Mod_LoadMD3_LoadGlowLuma (mod, hdr, skinnum, 0,
				base_tex_name, data, fwidth, fheight, fmt);

			Hunk_FreeToLowMark (mark);
			continue;
		}
		Hunk_FreeToLowMark (mark);

		if (skinnum == 0) {
			mark = Hunk_LowMark ();
			fmt = SRC_RGBA;
			data = NULL;

			// surfacename
			q_snprintf (fallback_path, sizeof (fallback_path), "progs/%s", surface_name);
			data = Image_LoadImage (fallback_path, (int*)&fwidth, (int*)&fheight, &fmt);
			if (!data) {
				q_snprintf (fallback_path, sizeof (fallback_path), "textures/%s", surface_name);
				data = Image_LoadImage (fallback_path, (int*)&fwidth, (int*)&fheight, &fmt);
			}

			if (data) {
				hdr->gltextures[0][0] = TexMgr_LoadImage (mod, fallback_path, fwidth, fheight, fmt, data, fallback_path, 0, TEXPREF_MIPMAP);
				hdr->numskins = 1;

				char base_tex_name[MAX_QPATH];
				COM_StripExtension (fallback_path, base_tex_name, sizeof (base_tex_name));
				Mod_LoadMD3_LoadGlowLuma (mod, hdr, 0, 0,
					base_tex_name, data, fwidth, fheight, fmt);

				Hunk_FreeToLowMark (mark);
				continue;
			}
			Hunk_FreeToLowMark (mark);
		}

		break;
	}
}

// fills out animation array based on existing data
static void Mod_LoadMD3_PopulateAnimation (struct gltexture_s* textures[4], struct gltexture_s* default_texture)
{
	int i;
	int frame_count = 0;

	if (!textures[0]) {
		textures[0] = default_texture;
	}

	for (i = 0; i < 4; i++) {
		if (textures[i]) {
			frame_count++;
		}
	}

	switch (frame_count) {
	case 1:
		textures[1] = textures[0];
		textures[2] = textures[0];
		textures[3] = textures[0];
		break;
	case 2:
		textures[2] = textures[0];
		textures[3] = textures[1];
		break;
	case 3:
		textures[3] = textures[0];
		break;
	default: // either full or impossible situation, either way nothing to do really
		break;
	}
}


static int Mod_LoadMD3Skins (qmodel_t *mod, aliashdr_t *mainhdr, size_t hdrsize, md3Header_t *in_header, const texture_t *missing)
{
	char basepath[MAX_QPATH], md3path[MAX_QPATH];
	int valid_skin_path_id[MAX_SKINS] = {0};
	int i, validation_mark, indexed = 0;
	char **md3_surface_names;
	COM_StripExtension (mod->name, basepath, sizeof (basepath));
	q_snprintf (md3path, sizeof (md3path), "%s.md3", basepath);

	validation_mark = Hunk_LowMark ();
	md3_surface_names = (char**)Hunk_Alloc (in_header->numSurfaces * sizeof (char*));
	md3Surface_t* temp_surf = (md3Surface_t*)((byte*)in_header + in_header->ofsSurfaces);
	for (i = 0; i < in_header->numSurfaces; i++)
	{
		md3_surface_names[i] = temp_surf->name;
		temp_surf = (md3Surface_t*)((byte*)temp_surf + LittleLong (temp_surf->ofsEnd));
	}


	for (int surf_i = 0; surf_i < in_header->numSurfaces; surf_i++)
	{
		aliashdr_t *hdr = (aliashdr_t *)((byte *)mainhdr + surf_i * hdrsize);
		int skinnum;
		for (skinnum = 0; skinnum < MAX_SKINS; skinnum++) {
			char skinpath[MAX_QPATH], * skinbuffer;

			Mod_LoadMD3_ValidateAndCacheSkinPath (skinnum, valid_skin_path_id,
				md3path, basepath,
				md3_surface_names, in_header->numSurfaces);

			skinbuffer = NULL;
			if (valid_skin_path_id[skinnum] == 1) {
				q_snprintf (skinpath, sizeof (skinpath), "%s_%d.skin", md3path, skinnum);
				skinbuffer = (char*)COM_LoadMallocFile (skinpath, NULL);
			}
			else if (valid_skin_path_id[skinnum] == 2) {
				q_snprintf (skinpath, sizeof (skinpath), "%s_%d.skin", basepath, skinnum);
				skinbuffer = (char*)COM_LoadMallocFile (skinpath, NULL);
			}

			if (!skinbuffer) {
				if (skinnum > 0) break;
				continue;
			}


			Mod_LoadMD3_LoadSkinFileTextures (mod, hdr, skinnum, skinbuffer,
				md3_surface_names[surf_i], md3path);

			VR_HeapFree (skinbuffer); // QVR: the engine's counted heap
			skinbuffer = NULL;

			if (hdr->gltextures[skinnum][0] || hdr->fbtextures[skinnum][0]) {
				if (skinnum + 1 > hdr->numskins) hdr->numskins = skinnum + 1;
			}
		}

		if (hdr->numskins == 0) {
			Mod_LoadMD3_LoadNonSkinFileTextures (mod, hdr, md3_surface_names[surf_i]);
		}

		if (hdr->gltextures[0][0]) {
			hdr->skinwidth = hdr->gltextures[0][0]->width;
			hdr->skinheight = hdr->gltextures[0][0]->height;
		}
		else {
			hdr->gltextures[0][0] = missing->gltexture;
			hdr->skinwidth = 64; hdr->skinheight = 64;
		}
		if (hdr->numskins == 0) hdr->numskins = 1;

		for (skinnum = 0; skinnum < hdr->numskins; skinnum++) {
			Mod_LoadMD3_PopulateAnimation (hdr->gltextures[skinnum], hdr->gltextures[0][0]);
			Mod_LoadMD3_PopulateAnimation (hdr->fbtextures[skinnum], hdr->fbtextures[0][0]);
		}


		if (!indexed && surf_i && hdr->gltextures[0][0] && hdr->gltextures[0][0]->source_format == SRC_INDEXED)
			indexed = surf_i;
	}
	// Put the indexed player material first, before any relative mesh offsets exist.
	if (indexed)
	{
		byte *other = (byte *)mainhdr + indexed * hdrsize;
		void *tmp = Hunk_Alloc (hdrsize);
		memcpy (tmp, other, hdrsize);
		memcpy (other, mainhdr, hdrsize);
		memcpy (mainhdr, tmp, hdrsize);
	}
	Hunk_FreeToLowMark (validation_mark);
	return indexed;
}
