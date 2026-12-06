// QVR: odd-sized mip levels halved exactly, as GL sizes them (NPOT image files).
// Moved as it was out of gl_texmgr.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
TexMgr_MipMapOdd -- QVR: halve an odd number of texels (width or height: n) to n >> 1, as GL's mip levels are sized,
each new texel the exact average of the n / (n >> 1) old ones it covers (a box filter with fractional ends). The
pair averaging below takes an odd width's rows as one stream of pairs, so each row of the next level starts half a
texel further on: the image shears (a 321 wide image's left edge moves a fifth of its width from top to bottom, and
what passes the right edge comes in on the left); an odd height's last row would just be dropped. In place: `count`
lines of n texels, `step` bytes apart along a line (4: a row; a row's bytes: a column), lines `pitch` bytes apart and
written `outpitch` apart; `lanes` byte lanes side by side per line (4: one texel; a row's bytes: a whole row's
columns at once). Every line reads only texels at or past the ones it writes, so nothing is overwritten unread.
================
*/
// (skinmips: TexMgr_MipMapOddTo is the same loop with the source and the destination apart, and only the new texels
// [j0, j1), written from `dst`'s start `outstep` apart: a band of rows made out of place, vr/iw/gl_texmgr_mipjobs.c.
// The in-place call below is it on the whole line, so both are the same arithmetic, byte for byte.)
static void TexMgr_MipMapOddTo (const byte *src, byte *dst, int n, int j0, int j1, int count, int step, int outstep, int pitch, int outpitch, int lanes)
{
	const int	m = n >> 1;
	const float	scale = (float) m / (float) n; // one old texel's share of a new one
	int		line, j, lane;

	for (line = 0; line < count; line++)
	{
		const byte	*in = src + (size_t) line * pitch;
		byte		*out = dst + (size_t) line * outpitch;

		for (j = j0; j < j1; j++)
		{
			// new texel j covers old texels [j n / m, (j + 1) n / m): whole ones, and a part at either end
			const float	a = (float) j * n / m;
			const float	b = (float) (j + 1) * n / m;
			const int	i0 = (int) a;
			const int	i1 = q_min ((int) ceilf (b - 1e-4f), n); // past the last
			for (lane = 0; lane < lanes; lane++)
			{
				float	sum = 0.f;
				int		i;
				for (i = i0; i < i1; i++)
				{
					const float	w = q_min (b, (float) (i + 1)) - q_max (a, (float) i);
					sum += w * in[(size_t) i * step + lane];
				}
				sum = sum * scale + 0.5f;
				out[(size_t) (j - j0) * outstep + lane] = (byte) q_min (sum, 255.f);
			}
		}
	}
}

static void TexMgr_MipMapOdd (byte *data, int n, int count, int step, int pitch, int outpitch, int lanes)
{
	TexMgr_MipMapOddTo (data, data, n, 0, n >> 1, count, step, step, pitch, outpitch, lanes);
}

