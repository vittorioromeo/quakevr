// QVR: a texture's CPU mip levels made by bands of rows on the job pool (vr_tex_mips_jobs; ROUND26 "skinmips").
// Wholly Quake VR's, a block of gl_texmgr.c, which includes this file before TexMgr_LoadImage32 (it uses its statics:
// TexMgr_MipMapH, TexMgr_MipMapW, TexMgr_MipMapOddTo, GL_TexImage). Not compiled on its own (Quake/vr/iw/README.md).
// The pool, the buffers and the counts: vr/vr_texmips.cpp.

#define TEXMIP_BANDTEXELS	4096 // a band's new texels, about: a smaller level runs whole on the caller
#define TEXMIP_MAXBANDS		64

typedef struct
{
	const byte	*in;	// the level: w x h texels
	byte		*out;	// the next: w2 x h2
	byte		*rows;	// a row of w texels per band
	int			w, h, w2, h2, bands;
} texmipjob_t;

/*
================
TexMgr_MipBand -- QVR: the next level's rows [h2 band / bands, h2 (band + 1) / bands): each halved down as TexMgr_MipMapH
makes it (two rows averaged; an odd height's exact box by TexMgr_MipMapOddTo, the same loop), into the band's own row,
then across by TexMgr_MipMapW itself (one row: the same pairs, or the same box, as in the whole image), and copied out.
Reads only the level, writes only its own rows: the same bytes on any thread, in any order.
================
*/
static void TexMgr_MipBand (void *ctx, int band)
{
	const texmipjob_t	*job = (const texmipjob_t *) ctx;
	const int			rowbytes = job->w * 4;
	const int			r0 = (int) ((long long) job->h2 * band / job->bands);
	const int			r1 = (int) ((long long) job->h2 * (band + 1) / job->bands);
	byte				*row = job->rows + (size_t) band * rowbytes;
	int					y, k;

	for (y = r0; y < r1; y++)
	{
		if (job->h == 1)
			memcpy (row, job->in, rowbytes);
		else if (job->h & 1)
			TexMgr_MipMapOddTo (job->in, row, job->h, y, y + 1, 1, rowbytes, rowbytes, 0, 0, rowbytes);
		else
		{
			const byte	*a = job->in + (size_t) (2 * y) * rowbytes;
			const byte	*b = a + rowbytes;

			k = 0;
#ifdef USE_SSE2
			for (; k + 16 <= rowbytes; k += 16)
				_mm_storeu_si128 ((__m128i *) (row + k), _mm_avg_epu8 (_mm_loadu_si128 ((const __m128i *) (a + k)), _mm_loadu_si128 ((const __m128i *) (b + k))));
#endif
			for (; k < rowbytes; k++)
				row[k] = (byte) ((a[k] + b[k] + 1) >> 1);
		}
		if (job->w > 1)
			TexMgr_MipMapW ((unsigned *) row, job->w, 1, 1);
		memcpy (job->out + (size_t) y * job->w2 * 4, row, (size_t) job->w2 * 4);
	}
}

/*
================
TexMgr_MipNext -- QVR: the level after `in` (w x h) made into `out` by bands (vr_texmips.cpp: on the pool); returns `out`
================
*/
static byte *TexMgr_MipNext (const byte *in, int w, int h, byte *out)
{
	texmipjob_t	job;

	job.in = in;
	job.out = out;
	job.w = w;
	job.h = h;
	job.w2 = w > 1 ? w >> 1 : w;
	job.h2 = h > 1 ? h >> 1 : h;
	job.bands = q_max (1, q_min (q_min (job.h2, TEXMIP_MAXBANDS), job.w2 * job.h2 / TEXMIP_BANDTEXELS));
	job.rows = VR_TexMipsBuffer (1, (size_t) job.bands * w * 4);
	VR_TexMipsBands (job.bands, TexMgr_MipBand, &job);
	return out;
}

/*
================
TexMgr_UploadMipsBands -- QVR: TexMgr_Upload32's mip levels 1 on of a 2D texture (its size final, level 0 uploaded),
each made from the last by TexMgr_MipNext, out of place (the odd levels in a scratch buffer, the even ones back in
`data`, whose level 0 is not needed again) and uploaded as it is made, in the in-place loop's order; an alpha-tested
texture's with its coverage kept (`coveragemip`). Returns the seconds spent making the levels (vr_startup_times).
`check` (vr_tex_mips_jobs 2): the in-place loop's levels made beside them from a copy and compared (vr_tex_mips_info).
(Tried, 2026-12-07: the next level made on a job while the main thread uploads this one: no faster during a map load,
whose job threads are busy with its own work: ROUND26 "skinmips".)
================
*/
static double TexMgr_UploadMipsBands (gltexture_t *glt, byte *data, GLint format, byte *coveragemip, float coverage, qboolean check)
{
	int		miplevel, mipwidth = glt->width, mipheight = glt->height;
	byte	*bufs[2], *level = data, *ref = NULL;
	double	made = 0.0, t;

	bufs[0] = data;
	bufs[1] = VR_TexMipsBuffer (0, (size_t) q_max (mipwidth >> 1, 1) * q_max (mipheight >> 1, 1) * 4);
	if (check)
	{
		ref = VR_TexMipsBuffer (2, (size_t) mipwidth * mipheight * 4);
		memcpy (ref, data, (size_t) mipwidth * mipheight * 4);
	}
	for (miplevel = 1; mipwidth > 1 || mipheight > 1; miplevel++)
	{
		const int	w2 = mipwidth > 1 ? mipwidth >> 1 : mipwidth;
		const int	h2 = mipheight > 1 ? mipheight >> 1 : mipheight;

		t = Sys_DoubleTime ();
		level = TexMgr_MipNext (level, mipwidth, mipheight, bufs[miplevel & 1]);
		made += Sys_DoubleTime () - t;
		if (ref) // the reference: TexMgr_Upload32's in-place loop
		{
			if (mipheight > 1)
				TexMgr_MipMapH ((unsigned *) ref, mipwidth, mipheight, 1);
			if (mipwidth > 1)
				TexMgr_MipMapW ((unsigned *) ref, mipwidth, h2, 1);
			VR_TexMipsNoteChecked (glt->name, miplevel, !memcmp (ref, level, (size_t) w2 * h2 * 4));
		}
		mipwidth = w2;
		mipheight = h2;
		if (coveragemip)
		{
			VR_AlphaCoverageMip (level, coveragemip, mipwidth * mipheight, coverage);
			GL_TexImage (glt, miplevel, format, mipwidth, mipheight, GL_RGBA, GL_UNSIGNED_BYTE, coveragemip);
		}
		else
			GL_TexImage (glt, miplevel, format, mipwidth, mipheight, GL_RGBA, GL_UNSIGNED_BYTE, level);
		VR_TexMipsHashLevel (miplevel, mipwidth, mipheight, coveragemip ? coveragemip : level); // `vr_tex_mips_info hash`
	}
	VR_TexMipsNoteMade ();
	return made;
}
