// QVR: download_t is in a header now (the VR map index downloads too); local and off-machine hosts refused (Download_LocalHost, -loopbackonly, B24).
// Moved as it was out of host_cmd.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// download_t and Download are declared in quakedef.h: the VR map index (Quake/vr/vr_mapindex.cpp) downloads with them.

// QVR: the local addresses the map library never connects to (Download_LocalHost).
static qboolean Download_LocalIPv4 (const unsigned char *a)
{
	return a[0] == 0 || a[0] == 127 || a[0] == 10 || (a[0] == 172 && (a[1] & 0xf0) == 16) ||
		(a[0] == 192 && a[1] == 168) || (a[0] == 169 && a[1] == 254);
}

static const unsigned char download_ipv4mapped[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xff, 0xff}; // (::ffff:0:0/96)

static qboolean Download_LocalIPv6 (const unsigned char *a)
{
	int i, zero = 1;
	for (i = 0; i < 15; i++)
		zero &= a[i] == 0;
	if (zero && (a[15] == 0 || a[15] == 1)) // :: and ::1
		return true;
	if (!memcmp (a, download_ipv4mapped, sizeof (download_ipv4mapped)))
		return Download_LocalIPv4 (a + 12);
	return (a[0] & 0xfe) == 0xfc || (a[0] == 0xfe && (a[1] & 0xc0) == 0x80); // fc00::/7, fe80::/10
}

#if !defined (WITHOUT_CURL) && defined (__GLIBC__) && defined (_FORTIFY_SOURCE)
// QVR: inet_pton through a pointer when glibc fortifies it: its fortified inline calls __inet_pton_chk with clang (the
// size check isn't folded), a glibc 2.42 symbol that alone would make the Linux build (the Flatpak's binary, also the
// tarball's) need glibc 2.42 instead of 2.38 (docs/vr-port/LINUX.md, "Linux tarball"). volatile: never inlined back.
static int (*volatile download_inet_pton) (int, const char *, void *) = inet_pton;
#define inet_pton download_inet_pton
#endif

qboolean Download_LocalHost (const char *host)
{
	size_t n = strlen (host);
	if (n && host[n - 1] == '.') // ("localhost." is localhost)
		n--;
	if ((n == 9 && !q_strncasecmp (host, "localhost", 9)) || (n > 10 && !q_strncasecmp (host + n - 10, ".localhost", 10)))
		return true;
#ifndef WITHOUT_CURL
	{
		unsigned char a[16];
		if (inet_pton (AF_INET, host, a) == 1)
			return Download_LocalIPv4 (a);
		if (inet_pton (AF_INET6, host, a) == 1)
			return Download_LocalIPv6 (a);
	}
#endif
	return false;
}

#ifndef WITHOUT_CURL
// QVR: CURLOPT_OPENSOCKETFUNCTION when refuse_local is set: each address the name resolved to, checked before it is
// connected to (a redirect's too).
static curl_socket_t Download_OpenSocket (void *clientp, curlsocktype purpose, struct curl_sockaddr *address)
{
	download_t *download = (download_t *) clientp;
	if (purpose == CURLSOCKTYPE_IPCXN && download->refuse_local)
	{
		qboolean local = false;
		if (address->family == AF_INET)
			local = Download_LocalIPv4 ((const unsigned char *) &((const struct sockaddr_in *) &address->addr)->sin_addr);
		else if (address->family == AF_INET6)
			local = Download_LocalIPv6 ((const unsigned char *) &((const struct sockaddr_in6 *) &address->addr)->sin6_addr);
		if (local)
		{
			download->refused_local = true;
			return CURL_SOCKET_BAD;
		}
	}
	return socket (address->family, address->socktype, address->protocol);
}

// QVR: (B24, tests) -loopbackonly (net_main.c): a download's URL host only a literal loopback one (127.x.y.z, localhost,
// [::1]: no name looked up), and each address it connects to 127.0.0.0/8 or ::1 (Download_OpenSocketLoopback: a
// redirect's too)
static const unsigned char download_ipv6loopback[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1};

static qboolean Download_LoopbackURL (const char *url)
{
	const char	*p = strstr (url, "://");
	char		host[64];
	size_t		n;
	p = p ? p + 3 : url;
	n = strcspn (p, "/?#");
	if (memchr (p, '@', n)) // (user info: not ours)
		return false;
	if (p[0] == '[')
		return !q_strncasecmp (p, "[::1]", 5);
	n = q_min (strcspn (p, ":/?#"), sizeof (host) - 1);
	memcpy (host, p, n);
	host[n] = 0;
	if (!q_strcasecmp (host, "localhost"))
		return true;
	{
		unsigned char a[4];
		return inet_pton (AF_INET, host, a) == 1 && a[0] == 127;
	}
}

static curl_socket_t Download_OpenSocketLoopback (void *clientp, curlsocktype purpose, struct curl_sockaddr *address)
{
	download_t *download = (download_t *) clientp;
	if (purpose == CURLSOCKTYPE_IPCXN)
	{
		qboolean loopback = false;
		if (address->family == AF_INET)
			loopback = ((const unsigned char *) &((const struct sockaddr_in *) &address->addr)->sin_addr)[0] == 127;
		else if (address->family == AF_INET6)
			loopback = !memcmp (&((const struct sockaddr_in6 *) &address->addr)->sin6_addr, download_ipv6loopback, 16);
		if (!loopback)
		{
			download->refused_offhost = true;
			return CURL_SOCKET_BAD;
		}
	}
	return Download_OpenSocket (clientp, purpose, address);
}
#endif

// QVR: (syncfix2, tests) -loopbackonly's fence before an HTTP fetch is started (the map index, Slipseer, the update
// check, the add-on list): qtrue when `url` is off this machine and would be refused. Callers on the main thread print
// the refusal (NET_LoopbackRefused) for a fetch asked for, and quietly skip their own start-up fetch; Download refuses
// again on any thread.
qboolean Download_OffhostRefused (const char *url)
{
#ifdef WITHOUT_CURL
	(void) url;
	return false;
#else
	return COM_CheckParm ("-loopbackonly") && !Download_LoopbackURL (url);
#endif
}
