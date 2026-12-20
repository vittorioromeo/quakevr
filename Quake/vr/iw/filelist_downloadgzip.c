// QVR: Download's gzip (staticlibs): the caller that sets download_t.gzip_max gets its text asked for compressed and
// handed over unpacked (the map index's pages and Slipseer's: 4 to 8 times smaller on the wire).
// Included by filelist.c before Download (one translation unit; not compiled on its own: Quake/vr/iw/README.md).
//
// Our own rather than libcurl's: the vendored one (vr/external/curl) is built without zlib. The tree's miniz does the
// deflate; the gzip container around it (RFC 1952: header, CRC-32, length) is read here. The same on every platform
// with a libcurl, so the limits below hold everywhere:
//  - nothing is asked for, and nothing unpacked, without gzip_max, with a Range or an Accept-Encoding header of the
//    caller's, or for a URL that names a packed file (.gz, .zip, .pak, ...): those bytes are the file's own;
//  - a redirect that ends at a .gz: the file itself, untouched, whatever its server calls it;
//  - only a 200's body is unpacked; one that comes plain goes through as it is;
//  - over gzip_max bytes unpacked, broken, or cut off: the download fails and `error` says which.

#ifndef WITHOUT_CURL

static const char dlgzip_broken[] = "the server's gzip data is broken";

typedef enum
{
	DLGZIP_HEADER,	// the fixed 10 bytes
	DLGZIP_EXTRALEN,
	DLGZIP_EXTRA,
	DLGZIP_NAME,
	DLGZIP_COMMENT,
	DLGZIP_HEADERCRC,
	DLGZIP_DEFLATE,
	DLGZIP_TRAILER,	// CRC-32 and length
	DLGZIP_DONE,	// (another member may follow)
} dlgzip_state_t;

#define DLGZIP_FHCRC	2
#define DLGZIP_FEXTRA	4
#define DLGZIP_FNAME	8
#define DLGZIP_FCOMMENT	16

typedef struct
{
	download_t			*download;
	CURL				*curl;
	const char			*error;		// why the body was refused
	long				status;		// the response being read (a redirect's, then its target's)
	qboolean			encoded;	// ... says Content-Encoding: gzip
	qboolean			unknown;	// ... or one that was not asked for
	qboolean			started;	// its first body bytes were looked at
	qboolean			unpacking;

	dlgzip_state_t		state;
	byte				field[10];	// the fixed-size field being collected
	int					fieldlen;
	int					flags;
	int					skip;		// bytes of the extra field left
	mz_ulong			crc;
	size_t				member;		// unpacked bytes of this member, of all
	size_t				total;
	size_t				dictpos;
	tinfl_decompressor	inflator;
	byte				dict[TINFL_LZ_DICT_SIZE];
} dlgzip_t;

// Whether the path of `url` (no query, no fragment) ends in one of `extensions` (NULL at the end).
static qboolean Download_URLHasExtension (const char *url, const char *const *extensions)
{
	const char	*path = strstr (url, "://");
	size_t		n, e;
	path = path ? path + 3 : url;
	n = strcspn (path, "?#");
	for (; *extensions; extensions++)
	{
		e = strlen (*extensions);
		if (n > e && !q_strncasecmp (path + n - e, *extensions, e))
			return true;
	}
	return false;
}

static const char *const dlgzip_packed[] = {".gz", ".tgz", ".zip", ".pak", ".pk3", ".7z", ".rar", ".bz2", ".xz", NULL};
static const char *const dlgzip_gzfiles[] = {".gz", ".tgz", NULL};

static qboolean Download_WantsGzip (const char *url, const download_t *download)
{
	int i;
	if (!download->gzip_max || Download_URLHasExtension (url, dlgzip_packed))
		return false;
	for (i = 0; i < download->num_headers; i++)
		if (!q_strncasecmp (download->headers[i], "Range:", 6) || !q_strncasecmp (download->headers[i], "If-Range:", 9) ||
			!q_strncasecmp (download->headers[i], "Accept-Encoding:", 16))
			return false;
	return true;
}

// CURLOPT_HEADERFUNCTION: the encoding of the response whose body follows; every line goes on to the caller's.
static size_t Download_GzipHeader (char *buffer, size_t size, size_t nitems, void *userdata)
{
	dlgzip_t		*g = (dlgzip_t *) userdata;
	const size_t	n = size * nitems;

	if (n > 5 && !q_strncasecmp (buffer, "HTTP/", 5)) // (a redirect's target starts over)
	{
		g->encoded = g->unknown = false;
	}
	else if (!g->started && n > 17 && !q_strncasecmp (buffer, "Content-Encoding:", 17))
	{
		const char	*p = buffer + 17, *end = buffer + n;
		size_t		len;
		while (p < end && q_isspace (*p))
			p++;
		while (end > p && q_isspace (end[-1]))
			end--;
		len = end - p;
		if ((len == 4 && !q_strncasecmp (p, "gzip", 4)) || (len == 6 && !q_strncasecmp (p, "x-gzip", 6)))
		{
			g->unknown |= g->encoded; // (twice over: never asked for)
			g->encoded = true;
		}
		else if (len && !(len == 8 && !q_strncasecmp (p, "identity", 8)))
			g->unknown = true;
	}
	return g->download->header_fn ? g->download->header_fn (buffer, size, nitems, g->download->header_data) : nitems;
}

static void Download_GzipMember (dlgzip_t *g)
{
	g->state = DLGZIP_HEADER;
	g->fieldlen = 0;
	g->crc = MZ_CRC32_INIT;
	g->member = 0;
	g->dictpos = 0;
	tinfl_init (&g->inflator);
}

// Collects a field of `want` bytes from the input into g->field. True once it is whole.
static qboolean Download_GzipField (dlgzip_t *g, const byte **in, const byte *end, int want)
{
	while (g->fieldlen < want && *in < end)
		g->field[g->fieldlen++] = *(*in)++;
	if (g->fieldlen < want)
		return false;
	g->fieldlen = 0;
	return true;
}

static unsigned int Download_GzipU32 (const byte *p)
{
	return p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned int) p[3] << 24);
}

// Unpacks these bytes into the caller's write_fn. False: refused (g->error), or the caller's write_fn stopped it.
static qboolean Download_GzipUnpack (dlgzip_t *g, const byte *in, const byte *end)
{
	qboolean pending = false; // (miniz holds more output, also when the input is used up)
	while (in < end || pending)
	{
		switch (g->state)
		{
		case DLGZIP_DONE: // (what follows a member is another one)
			Download_GzipMember (g);
			break;

		case DLGZIP_HEADER:
			if (!Download_GzipField (g, &in, end, 10))
				break;
			if (g->field[0] != 0x1f || g->field[1] != 0x8b || g->field[2] != 8 || (g->field[3] & 0xe0))
			{
				g->error = dlgzip_broken;
				return false;
			}
			g->flags = g->field[3];
			g->state = DLGZIP_EXTRALEN;
			// fall through
		case DLGZIP_EXTRALEN:
			if (g->flags & DLGZIP_FEXTRA)
			{
				if (!Download_GzipField (g, &in, end, 2))
					break;
				g->skip = g->field[0] | (g->field[1] << 8);
			}
			else
				g->skip = 0;
			g->state = DLGZIP_EXTRA;
			// fall through
		case DLGZIP_EXTRA:
		{
			const int n = (int) q_min ((size_t) g->skip, (size_t) (end - in));
			in += n;
			g->skip -= n;
			if (g->skip)
				break;
			g->state = DLGZIP_NAME;
		}
			// fall through
		case DLGZIP_NAME:
		case DLGZIP_COMMENT:
			while (g->state != DLGZIP_HEADERCRC)
			{
				if (g->flags & (g->state == DLGZIP_NAME ? DLGZIP_FNAME : DLGZIP_FCOMMENT)) // (ends with a zero)
				{
					while (in < end && *in)
						in++;
					if (in == end)
						break;
					in++;
				}
				g->state = g->state == DLGZIP_NAME ? DLGZIP_COMMENT : DLGZIP_HEADERCRC;
			}
			if (g->state != DLGZIP_HEADERCRC)
				break;
			// fall through
		case DLGZIP_HEADERCRC:
			if ((g->flags & DLGZIP_FHCRC) && !Download_GzipField (g, &in, end, 2))
				break;
			g->state = DLGZIP_DEFLATE;
			// fall through
		case DLGZIP_DEFLATE:
		{
			size_t			insize = end - in;
			size_t			outsize = TINFL_LZ_DICT_SIZE - g->dictpos;
			byte			*out = g->dict + g->dictpos;
			tinfl_status	status = tinfl_decompress (&g->inflator, in, &insize, g->dict, out, &outsize, TINFL_FLAG_HAS_MORE_INPUT);
			in += insize;
			if (status < TINFL_STATUS_DONE)
			{
				g->error = dlgzip_broken;
				return false;
			}
			if (outsize)
			{
				if (outsize > g->download->gzip_max - g->total)
				{
					g->error = "the server's gzip data unpacks to more than expected: stopped";
					return false;
				}
				g->crc = mz_crc32 (g->crc, out, outsize);
				g->total += outsize;
				g->member += outsize;
				g->dictpos = (g->dictpos + outsize) & (TINFL_LZ_DICT_SIZE - 1);
				if (g->download->write_fn (out, 1, outsize, g->download->write_data) != outsize)
					return false;
			}
			pending = status == TINFL_STATUS_HAS_MORE_OUTPUT;
			if (status == TINFL_STATUS_DONE)
				g->state = DLGZIP_TRAILER;
			break;
		}

		case DLGZIP_TRAILER:
			if (!Download_GzipField (g, &in, end, 8))
				break;
			if (Download_GzipU32 (g->field) != (unsigned int) g->crc || Download_GzipU32 (g->field + 4) != (unsigned int) g->member)
			{
				g->error = dlgzip_broken;
				return false;
			}
			g->state = DLGZIP_DONE;
			break;
		}
	}
	return true;
}

// The transfer ended well: whether the gzip it brought did not.
static qboolean Download_GzipCutOff (const dlgzip_t *g)
{
	return g->unpacking && g->state != DLGZIP_DONE;
}

// CURLOPT_WRITEFUNCTION
static size_t Download_GzipWrite (void *buffer, size_t size, size_t nmemb, void *userdata)
{
	dlgzip_t *g = (dlgzip_t *) userdata;
	if (!g->started)
	{
		char *url = NULL;
		g->started = true;
		curl_easy_getinfo (g->curl, CURLINFO_RESPONSE_CODE, &g->status);
		curl_easy_getinfo (g->curl, CURLINFO_EFFECTIVE_URL, &url);
		if (g->status == 200 && (g->encoded || g->unknown) && !(url && Download_URLHasExtension (url, dlgzip_gzfiles)))
		{
			if (g->unknown)
			{
				g->error = "the server sent an encoding that was not asked for";
				return 0;
			}
			g->unpacking = true;
			Download_GzipMember (g);
		}
	}
	if (!g->unpacking)
		return g->download->write_fn (buffer, size, nmemb, g->download->write_data);
	return Download_GzipUnpack (g, (const byte *) buffer, (const byte *) buffer + size * nmemb) ? nmemb : 0;
}

#endif
