// QVR: the connect requests' helpers: client keys, accepts, address cookies (SipHash), the control replies' budget, challenges.
// Moved as it was out of net_dgrm.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: (B15) seconds without a message from a connection after which a connect request of the same name from its
// address on another port is that player back from a crash (his game sends moves every frame while it runs)
#define QVR_GHOST_SILENCE 3.0

// QVR: (B25) vr_mp_clientkey made up when empty (16 random hex digits; kept in the config, so
// the same game after a crash and a restart sends the same)
const char *NET_PlayerKey (void)
{
	char		key[24];
	unsigned	a, b;

	if (Cvar_VariableString ("vr_mp_clientkey")[0])
		return Cvar_VariableString ("vr_mp_clientkey");
	a = DgrmRandom (); // (mpfix A12: the system's random source; the clock, rand() and stack addresses before)
	b = DgrmRandom ();
	q_snprintf (key, sizeof (key), "%08x%08x", a, b);
	Cvar_Set ("vr_mp_clientkey", key);
	return Cvar_VariableString ("vr_mp_clientkey");
}

// QVR: a connection's CCREP_ACCEPT (its first, and again for a duplicate request): the listening socket's port (a
// NetQuake client switches to it), (B13) this server's network version (selective acks) and (review finding 2) the
// first sequence of the server's channels to a client that sent his
static void SendAccept (sys_socket_t acceptsock, const struct qsockaddr *to, const qsocket_t *sock)
{
	struct qsockaddr	self;

	SZ_Clear(&net_message);
	// save space for the header, filled in later
	MSG_WriteLong(&net_message, 0);
	MSG_WriteByte(&net_message, CCREP_ACCEPT);
	dfunc.GetSocketAddr(acceptsock, &self);
	MSG_WriteLong(&net_message, dfunc.GetSocketPort(&self));
	MSG_WriteLong(&net_message, QVR_NET_VERSION);
	if (sock->qvrSeeded)
		MSG_WriteLong(&net_message, (int) sock->qvrFirstOut);
	*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
	dfunc.Write (acceptsock, net_message.data, net_message.cursize, (struct qsockaddr *) to);
	SZ_Clear(&net_message);
}

// QVR: (mpfix A1) NetQuake gave a slot (and queued the serverinfo, resent for 300 s) to any CCREQ_CONNECT: 16 forged
// ones filled a server, and one with a spoofed source made it send a victim the serverinfo window again and again. A
// request now gets a slot only with a cookie this server made for its address and port (CCREP_CHALLENGE: smaller than
// the request it answers), a keyed hash (SipHash-2-4, a key drawn once a run) of the address and the time in
// QVR_COOKIE_PERIOD steps (this step's or the last's taken). Stateless: a forged request costs one small reply.
#define QVR_COOKIE_PERIOD	10.0
#define SIP_ROTL(x, b)	(((x) << (b)) | ((x) >> (64 - (b))))
#define SIP_ROUND	do { v0 += v1; v1 = SIP_ROTL (v1, 13); v1 ^= v0; v0 = SIP_ROTL (v0, 32); v2 += v3; v3 = SIP_ROTL (v3, 16); \
	v3 ^= v2; v0 += v3; v3 = SIP_ROTL (v3, 21); v3 ^= v0; v2 += v1; v1 = SIP_ROTL (v1, 17); v1 ^= v2; \
	v2 = SIP_ROTL (v2, 32); } while (0)
static unsigned long long	cookieKey[2];
static qboolean	cookieKeyMade;

static unsigned long long SipHash24 (const unsigned long long k[2], const byte *in, size_t len)
{
	unsigned long long	v0 = 0x736f6d6570736575ull ^ k[0], v1 = 0x646f72616e646f6dull ^ k[1];
	unsigned long long	v2 = 0x6c7967656e657261ull ^ k[0], v3 = 0x7465646279746573ull ^ k[1];
	unsigned long long	m, last = (unsigned long long) len << 56;
	size_t	i, j;

	for (i = 0; i + 8 <= len; i += 8)
	{
		for (m = 0, j = 0; j < 8; j++)
			m |= (unsigned long long) in[i + j] << (8 * j);
		v3 ^= m; SIP_ROUND; SIP_ROUND; v0 ^= m;
	}
	for (j = 0; i + j < len; j++)
		last |= (unsigned long long) in[i + j] << (8 * j);
	v3 ^= last; SIP_ROUND; SIP_ROUND; v0 ^= last;
	v2 ^= 0xff; SIP_ROUND; SIP_ROUND; SIP_ROUND; SIP_ROUND;
	return v0 ^ v1 ^ v2 ^ v3;
}

// the cookie for `addr` (its address and port) in time step `step` (never 0)
static unsigned int ConnectCookie (const struct qsockaddr *addr, int step)
{
	char	text[NET_NAMELEN + 16];
	int		len;

	if (!cookieKeyMade)
	{
		cookieKey[0] = ((unsigned long long) DgrmRandom () << 32) | DgrmRandom ();
		cookieKey[1] = ((unsigned long long) DgrmRandom () << 32) | DgrmRandom ();
		cookieKeyMade = true;
	}
	len = q_snprintf (text, sizeof (text), "%s|%d", dfunc.AddrToString ((struct qsockaddr *) addr), step);
	len = q_min (len, (int) sizeof (text) - 1);
	return (unsigned int) SipHash24 (cookieKey, (const byte *) text, (size_t) q_max (len, 0)) | 1u;
}

// whether `cookie` is one ConnectCookie made for `addr` this step or the last
static qboolean CookieValid (const struct qsockaddr *addr, unsigned int cookie)
{
	const int	step = (int) (net_time / QVR_COOKIE_PERIOD);

	return cookie == ConnectCookie (addr, step) || cookie == ConnectCookie (addr, step - 1);
}

// QVR: (review A10) the replies to connectionless requests (server info, players, rules, rejects) are 5-10x their
// requests and go to whatever address a request names: a reflector. Each source IP address (any port) has a byte budget
// for them, CTL_REPLY_BURST, refilled at CTL_REPLY_RATE a second (a browser's refresh is a few hundred bytes); this
// machine's own (127.0.0.1: the tests, `test`) has none. A table of slots by a keyed hash of the address (ConnectCookie's
// key: no one can aim two addresses at one slot); a slot taken by another address starts full.
#define CTL_REPLY_SLOTS	1024
#define CTL_REPLY_BURST	8192.f
#define CTL_REPLY_RATE	4096.f
typedef struct
{
	unsigned int	tag; // the address's hash (0: never used)
	float			bytes;
	double			time;
} ctlbudget_t;
static ctlbudget_t	ctl_budget[CTL_REPLY_SLOTS]; // seat-shared: the server's control replies
static int			ctl_budget_refused; // replies not sent (vr_net_ctlbudget) // seat-shared: the server's control replies

static qboolean ControlReplyAllowed (const struct qsockaddr *to, int bytes)
{
	struct qsockaddr	ip = *to;
	unsigned int		h;
	ctlbudget_t			*b;

	if (to->qsa_family == AF_INET && ((const struct sockaddr_in *) to)->sin_addr.s_addr == htonl (INADDR_LOOPBACK))
		return true;
	dfunc.SetSocketPort (&ip, 0);
	h = ConnectCookie (&ip, 0); // (never 0)
	b = &ctl_budget[h % CTL_REPLY_SLOTS];
	if (b->tag != h)
	{
		b->tag = h;
		b->bytes = CTL_REPLY_BURST;
	}
	else
		b->bytes = q_min (CTL_REPLY_BURST, b->bytes + (float) (net_time - b->time) * CTL_REPLY_RATE);
	b->time = net_time;
	if (b->bytes < (float) bytes)
	{
		ctl_budget_refused++;
		return false;
	}
	b->bytes -= (float) bytes;
	return true;
}

// the control reply in net_message to `to`, within its address's budget (ControlReplyAllowed)
static void ControlReply (sys_socket_t acceptsock, struct qsockaddr *to)
{
	if (ControlReplyAllowed (to, net_message.cursize))
		dfunc.Write (acceptsock, net_message.data, net_message.cursize, to);
}

// vr_net_ctlbudget [selftest]: the replies refused so far; selftest: a source's budget spent, refused, refilled
static void CtlBudget_f (void)
{
	struct qsockaddr	a, b2;
	const double		was = net_time;
	const int			refusedWas = ctl_budget_refused;
	int					passed = 0, failed = 0, n = 0;
	qboolean			ok;

	Con_Printf ("vr_net_ctlbudget: %d control replies refused (budget %.0f bytes, %.0f a second, per address)\n",
		ctl_budget_refused, CTL_REPLY_BURST, CTL_REPLY_RATE);
	if (Cmd_Argc () < 2 || Q_strcmp (Cmd_Argv (1), "selftest") != 0)
		return;
#define CTL_CHECK(cond, what) do { ok = (cond); if (ok) passed++; else failed++; Con_Printf ("  %s: %s\n", ok ? "PASS" : "FAIL", what); } while (0)
	for (net_landriverlevel = 0; net_landriverlevel < net_numlandrivers; net_landriverlevel++)
		if (net_landrivers[net_landriverlevel].initialized)
			break; // (the UDP driver: dfunc's SetSocketPort, AddrToString)
	if (net_landriverlevel == net_numlandrivers)
	{
		Con_Printf ("vr_net_ctlbudget_selftest: 0 passed, 1 failed (no network driver)\n");
		return;
	}
	memset (&a, 0, sizeof (a));
	a.qsa_family = AF_INET;
	((struct sockaddr_in *) &a)->sin_addr.s_addr = htonl (0xCB007105); // 203.0.113.5 (documentation range)
	b2 = a;
	dfunc.SetSocketPort (&a, 26000);
	dfunc.SetSocketPort (&b2, 26001);
	net_time = 1000000.0;
	memset (ctl_budget, 0, sizeof (ctl_budget));
	while (n < 1000 && ControlReplyAllowed (n & 1 ? &b2 : &a, 100))
		n++;
	CTL_CHECK (n == (int) (CTL_REPLY_BURST / 100), va ("a source's 100-byte replies until its budget is spent: %d (any port)", n));
	net_time += 0.5;
	CTL_CHECK (ControlReplyAllowed (&a, 2000) && !ControlReplyAllowed (&a, 200), "half a second later: half the rate back");
	net_time += 10.0;
	CTL_CHECK (ControlReplyAllowed (&a, (int) CTL_REPLY_BURST) && !ControlReplyAllowed (&a, 1), "later: the full budget, no more");
	((struct sockaddr_in *) &b2)->sin_addr.s_addr = htonl (0xCB007106);
	CTL_CHECK (ControlReplyAllowed (&b2, 4000), "another address: its own budget");
	((struct sockaddr_in *) &b2)->sin_addr.s_addr = htonl (INADDR_LOOPBACK);
	for (n = 0; n < 100 && ControlReplyAllowed (&b2, 1000); n++)
		;
	CTL_CHECK (n == 100, "this machine (127.0.0.1): no budget");
#undef CTL_CHECK
	memset (ctl_budget, 0, sizeof (ctl_budget));
	net_time = was;
	ctl_budget_refused = refusedWas;
	Con_Printf ("vr_net_ctlbudget_selftest: %d passed, %d failed\n", passed, failed);
}

static void SendChallenge (sys_socket_t acceptsock, const struct qsockaddr *to)
{
	SZ_Clear(&net_message);
	MSG_WriteLong(&net_message, 0);
	MSG_WriteByte(&net_message, CCREP_CHALLENGE);
	MSG_WriteLong(&net_message, (int) ConnectCookie (to, (int) (net_time / QVR_COOKIE_PERIOD)));
	*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
	dfunc.Write (acceptsock, net_message.data, net_message.cursize, (struct qsockaddr *) to);
	SZ_Clear(&net_message);
}
