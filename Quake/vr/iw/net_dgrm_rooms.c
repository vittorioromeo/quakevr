// QVR: the random source, the shared server socket and its queues, the room service and the NAT simulator (DgrmRandom, ReadShared, Room*, NatShim).
// Moved as it was out of net_dgrm.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: (review 2026-11-18, finding 2) 32 random bits no other host can predict (a connection's first sequences, a room
// request's nonce): the system's random source, with the clock and a counter mixed in (a failed call still differs)
static unsigned int	dgrmRandomCount; // seat-shared: the process's one random source (was a function-local static)
static unsigned int DgrmRandom (void)
{
	unsigned int	r = 0;
	unsigned long long	x;

#if defined(_WIN32)
	SystemFunction036 (&r, sizeof (r));
#elif defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
	r = arc4random ();
#else
	if (getentropy (&r, sizeof (r)) != 0)
		r = 0;
#endif
	x = (unsigned long long) (Sys_DoubleTime () * 1e9) ^ ((unsigned long long) ++dgrmRandomCount << 32) ^ r; // (splitmix64)
	x += 0x9E3779B97F4A7C15ull;
	x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
	x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
	return r ^ (unsigned int) (x ^ (x >> 31));
}

// QVR: (B23) one server socket for every client (docs/vr-port/archive/MP_DESIGN.md "NAT traversal", step 1). NetQuake's server
// opened a socket on a new port for each client and named that port in its accept: behind a router that doesn't keep a
// port's number outside, that socket's mapping got another, and a host who had forwarded his port still couldn't be
// joined. The server now talks to every client from its listening socket and tells them apart by address and port:
// that socket's datagrams are read here and queued for their client (qsocket_t's qvrIn, which its Datagram_GetMessage
// takes), the rest (connect requests, queries, the room service's) for _Datagram_CheckNewConnections. Bounded: past
// a queue's most its oldest datagram goes, as a full socket buffer would drop one.
#define DGRM_QUEUE_CLIENT	256	// 3.5 s of a client's moves
#define DGRM_QUEUE_CONTROL	64

typedef struct dgrmpacket_s
{
	struct dgrmpacket_s	*next;
	struct qsockaddr	from;
	int		length;
	byte	data[4];	// (length bytes: allocated so)
} dgrmpacket_t;

static dgrmqueue_t	controlQueue[MAX_NET_DRIVERS];	// each LAN driver's listening socket's
static byte		sharedBuffer[NET_DATAGRAMSIZE];
static int		sharedQueueDrops;	// datagrams dropped from a full queue (net_stats)

// QVR: (review O2) the queued datagrams' nodes, each of NET_DATAGRAMSIZE, kept for the next once popped (at most
// DGRM_POOL_MOST kept: ~0.7 MB) instead of a malloc and a free per datagram (72 a second for each player)
#define DGRM_POOL_MOST	512
static dgrmpacket_t	*packetPool; // seat-shared: the datagram driver's packet pool
static int		packetPoolCount; // seat-shared: the packet pool
static int		packetPoolAllocs;	// nodes malloc'ed (net_stats) // seat-shared: the packet pool

static dgrmpacket_t *PacketGet (void)
{
	dgrmpacket_t *p = packetPool;
	if (p)
	{
		packetPool = p->next;
		packetPoolCount--;
		return p;
	}
	packetPoolAllocs++;
	return (dgrmpacket_t *) malloc (sizeof (dgrmpacket_t) + NET_DATAGRAMSIZE);
}

static void PacketPut (dgrmpacket_t *p)
{
	if (packetPoolCount >= DGRM_POOL_MOST)
	{
		free (p);
		return;
	}
	p->next = packetPool;
	packetPool = p;
	packetPoolCount++;
}

static void QueuePush (dgrmqueue_t *q, int most, const byte *data, int length, const struct qsockaddr *from)
{
	dgrmpacket_t *p;
	if (length < 0 || length > NET_DATAGRAMSIZE || !(p = PacketGet ()))
		return;
	p->next = NULL;
	p->from = *from;
	p->length = length;
	memcpy (p->data, data, length);
	if (q->last)
		q->last->next = p;
	else
		q->first = p;
	q->last = p;
	if (++q->count > most)
	{
		dgrmpacket_t *old = q->first;
		q->first = old->next;
		q->count--;
		PacketPut (old);
		sharedQueueDrops++;
	}
}

// The oldest datagram into `out` (at most `size` bytes) -> its length; 0: none
static int QueuePop (dgrmqueue_t *q, byte *out, int size, struct qsockaddr *from)
{
	dgrmpacket_t *p = q->first;
	int length;
	if (!p)
		return 0;
	q->first = p->next;
	if (!q->first)
		q->last = NULL;
	q->count--;
	length = q_min (p->length, size);
	memcpy (out, p->data, length);
	*from = p->from;
	PacketPut (p);
	return length;
}

static void QueueClear (dgrmqueue_t *q)
{
	while (q->first)
	{
		dgrmpacket_t *p = q->first;
		q->first = p->next;
		PacketPut (p);
	}
	q->last = NULL;
	q->count = 0;
}

// QVR: (B23) hosting and joining by room code (archive/MP_DESIGN.md "NAT traversal", step 2; the service: Misc/rendezvous/).
// A host whose vr_mp_room is on registers with the room service (vr_mp_rendezvous) from his listening socket every
// ROOM_REGISTER_EVERY seconds: the service sees his router's outside address and port for that socket and gives him
// a room code. A joiner asks the service for the room's host from the socket he will play on; the service tells each
// the other's outside address, and both send at once -- the joiner his connect requests, the host ROOM_PUNCH
// datagrams -- so each router sees its side's datagram go out first and lets the other's in (UDP hole punching: cone
// NATs; a symmetric NAT on either side maps each destination to another port and the join fails with the reason).
// The wire format (Misc/rendezvous/qvr_rendezvous.py has the service's side): "QVRR", version, type, two zero bytes,
// then the type's fields; requests are ROOM_REQUEST bytes, replies ROOM_REPLY (a reply never outgrows its request).
// (review 2026-11-18, finding 11; version 2) A REGISTER carries the cookie the service gave this host's address
// (ROOM_COOKIE: an HMAC of it, so spoofed registrations from addresses that can't read the reply make no room), and
// every reply the host acts on has the nonce of his last request (a REFUSED or BADVERSION forged from the service's
// address stopped registering for 600 s).
// (2026-11-21, the port check; version 3) Once registered, the host asks the service (ROOM_PROBECHECK, the one
// request of version 3: REGISTER and JOIN stay version 2, so a version 2 service still gives room codes) to send a
// ROOM_PROBE from another of its ports to his outside IP address at his game port (net_hostport). His router has
// never sent to that port, so the probe gets in only through a forward (or a router that lets anything in): it arrives
// -> reachable (anyone can join, a player behind a symmetric NAT too); ROOM_PROBING (the probe sent) and no probe
// within ROOM_PROBE_WAIT -> not reachable (room codes still work for most players: hole punching); a version 2 service
// (BADVERSION) or none -> unknown. NET_PortCheck* (net.h): the Host Game page, the net HUD, vr_mp_roomcode.
#define ROOM_MAGIC	"QVRR"
#define ROOM_VERSION	2
#define ROOM_VERSION_PROBE	3	// (the port check's request only)
#define ROOM_COOKIE_LEN	8
#define ROOM_REQUEST	64
#define ROOM_REPLY	32
#define ROOM_CODE_LEN	6
#define ROOM_REGISTER	0x01	// host -> service: code wanted (6 bytes or zeros) at 8, nonce at 14, cookie at 18 (or zeros)
#define ROOM_JOIN	0x02	// joiner -> service: code at 8, nonce at 14
#define ROOM_PROBECHECK	0x03	// host -> service (version 3): code at 8, nonce at 14, his game port at 22
#define ROOM_REGISTERED	0x81	// -> host: code at 8, nonce at 14, his outside IPv4 at 18, port at 22
#define ROOM_PEER	0x82	// -> joiner: code, nonce, the host's outside address
#define ROOM_INCOMING	0x83	// -> host: code, 0, the joiner's outside address (punch it)
#define ROOM_NOROOM	0x84	// -> joiner: code, nonce: no such room
#define ROOM_REFUSED	0x85	// -> host: code, nonce, why at 18 (1: the service is full)
#define ROOM_BADVERSION	0x86	// -> either: code, nonce, the service's version at 18
#define ROOM_COOKIE	0x87	// -> host: code, nonce, his address's cookie at 24 (to be echoed in a REGISTER)
#define ROOM_PROBING	0x88	// -> host: code, nonce, the probes sent at 18 (0: this registration's was used)
#define ROOM_PROBE	0x89	// -> host's game port, from the service's other port: code, nonce, where it was sent
#define ROOM_PUNCH	0x90	// host -> joiner: opens the host's router to him (the joiner ignores it)
#define ROOM_DEFAULT_PORT	26100
#define ROOM_REGISTER_EVERY	20.0	// s (the service forgets a room 120 s after its last registration)
#define ROOM_RETRY_EVERY	2.0	// s, until the first reply
#define ROOM_PUNCH_FOR		1.0	// s a host punches towards a joiner (mpfix A4: 8 s at 0.1 s before -- 80 punches for one forged JOIN
					// with a victim's source; his router is open to the joiner after the first, and his connect
					// requests, which go on 8 s, are answered directly)
#define ROOM_PUNCH_EVERY	0.2	// s (5 punches)
#define ROOM_JOIN_WAIT		3.0	// s a joiner waits for the service's answer
#define ROOM_CONNECT_TRIES	32	// a room's connect requests (punches), ROOM_CONNECT_EVERY apart
#define ROOM_CONNECT_EVERY	0.25	// s
#define ROOM_PEERS	8
#define ROOM_PROBE_WAIT		2.0	// s after ROOM_PROBING without the probe: not reachable
#define ROOM_PROBE_GIVEUP	6.0	// s without ROOM_PROBING: unknown (asked again at the next registration)

typedef struct
{
	struct qsockaddr	addr;
	double	until;
	double	next;
} roompeer_t;

static struct
{
	char	service[64];		// vr_mp_rendezvous as last resolved ("": none)
	struct qsockaddr	serviceAddr;
	qboolean	resolved;
	double	resolveAt;		// the next look at the lookup (finding 6: its own back-off, vr_netlookup.cpp)
	qboolean	toldNotFound;
	char	code[ROOM_CODE_LEN + 1];	// this host's room ("": none yet)
	unsigned int	nonce;
	byte	cookie[ROOM_COOKIE_LEN];	// the service's last cookie for this host (zeros: none yet)
	double	nextRegister;
	double	firstSent;		// the first unanswered registration's time (0: answered)
	qboolean	toldUnanswered;
	roompeer_t	peers[ROOM_PEERS];
	// (the port check) its state (NET_PORTCHECK_*), its request's nonce, when it was sent (0: none waiting) and
	// answered (PROBING; 0: not yet), the port checked, the outside address it was checked at
	int		probeState;
	unsigned int	probeNonce;
	double	probeSent;
	double	probeAnswered;
	int		probePort;
	struct qsockaddr	probeOutside;
	qboolean	probeAsk;		// a REGISTERED wants a check sent (by RoomHostTick: the socket's)
	qboolean	listening;		// Datagram_Listen's last (a new hosting checks again)
} room;

static const char roomLetters[] = "ABCDEFGHJKLMNPQRSTUVWXYZ"; // (no I or O: read as 1 and 0)

static const char *RoomServiceName (void)
{
	return Cvar_VariableString ("vr_mp_rendezvous");
}

// QVR: (review 2026-11-18, finding 6) "host[:port]" (the port `port` when none is given) into `out` -> 1; 0 a name still
// being looked up (on a worker: vr_netlookup.cpp; none started unless `mayStart`); -1 not found, refused or malformed.
// An address in figures is read at once; a name is never looked up on the game thread (gethostbyname held the frame
// for the resolver's timeout, seconds, with no working DNS).
static int LookupAddr (const char *text, int port, struct qsockaddr *out, qboolean mayStart)
{
	char	host[64];
	char	*colon;
	unsigned int	ip;
	int		found;

	q_strlcpy (host, text, sizeof (host));
	if (!host[0])
		return -1;
	if (net_landriverlevel != 0) // (not the IPv4 driver: IPX's names are its own, read at once)
		return dfunc.GetAddrFromName (host, out) == -1 ? -1 : 1;
	if ((colon = strrchr (host, ':')) != NULL)
	{
		*colon = 0;
		port = Q_atoi (colon + 1);
	}
	if (port <= 0 || port > 65535)
		return -1;
	if (host[0] >= '0' && host[0] <= '9')
	{
		if (dfunc.GetAddrFromName (host, out) == -1)
			return -1;
	}
	else
	{
		if (NET_LoopbackRefusesName (host, NULL))
			return -1;
		found = VR_NetLookup (host, &ip, mayStart);
		if (found != 1)
			return found;
		memset (out, 0, sizeof (*out));
		out->qsa_family = AF_INET;
		((struct sockaddr_in *) out)->sin_addr.s_addr = ip;
	}
	dfunc.SetSocketPort (out, port);
	return 1;
}

// QVR: (finding 6) a lookup may start: no remote client is connected (a hosted game in play keeps its worker)
static qboolean LookupMayStart (void)
{
	qsocket_t *s;
	for (s = net_activeSockets; s; s = s->next)
		if (s->qvrShared)
			return false;
	return true;
}

static void RoomWrite (sys_socket_t s, int type, const char *code, unsigned int nonce, const byte *cookie, int size,
	const struct qsockaddr *to)
{
	byte	pkt[ROOM_REQUEST];

	memset (pkt, 0, sizeof (pkt));
	memcpy (pkt, ROOM_MAGIC, 4);
	pkt[4] = type == ROOM_PROBECHECK ? ROOM_VERSION_PROBE : ROOM_VERSION;
	pkt[5] = (byte) type;
	if (type == ROOM_PROBECHECK) // (the port checked: this game's)
	{
		pkt[22] = (byte) (net_hostport >> 8);
		pkt[23] = (byte) net_hostport;
	}
	if (code)
		memcpy (pkt + 8, code, q_min ((int) strlen (code), ROOM_CODE_LEN));
	pkt[14] = (byte) (nonce >> 24);
	pkt[15] = (byte) (nonce >> 16);
	pkt[16] = (byte) (nonce >> 8);
	pkt[17] = (byte) nonce;
	if (cookie)
		memcpy (pkt + 18, cookie, ROOM_COOKIE_LEN);
	dfunc.Write (s, pkt, size, (struct qsockaddr *) to);
}

static qboolean IsRoomPacket (const byte *data, int length)
{
	return length >= 8 && memcmp (data, ROOM_MAGIC, 4) == 0;
}

static unsigned int RoomNonce (const byte *pkt)
{
	return ((unsigned int) pkt[14] << 24) | ((unsigned int) pkt[15] << 16) | ((unsigned int) pkt[16] << 8) | pkt[17];
}

// The address a reply carries (IPv4 at 18, port at 22, network order)
static void RoomAddr (const byte *pkt, struct qsockaddr *out)
{
	memset (out, 0, sizeof (*out));
	out->qsa_family = AF_INET;
	memcpy (&((struct sockaddr_in *) out)->sin_addr, pkt + 18, 4);
	memcpy (&((struct sockaddr_in *) out)->sin_port, pkt + 22, 2);
}

// A room code typed by a player ("abc-def", " ABCDEF") made the service's -> qtrue
static qboolean RoomCleanCode (const char *in, char *out)
{
	int n = 0;
	for (; *in; in++)
	{
		char c = (char) q_toupper (*in);
		if (c == ' ' || c == '-')
			continue;
		if (n >= ROOM_CODE_LEN || !strchr (roomLetters, c))
			return false;
		out[n++] = c;
	}
	out[n] = 0;
	return n == ROOM_CODE_LEN;
}

const char *NET_RoomCode (void)
{
	return room.code;
}

// QVR: (the port check) this host's game port's reachability (NET_PORTCHECK_*; net.h)
int NET_PortCheck (void)
{
	if (!Cvar_VariableValue ("vr_mp_room") || !RoomServiceName ()[0])
		return NET_PORTCHECK_OFF;
	return room.probeState == NET_PORTCHECK_OFF ? NET_PORTCHECK_WAITING : room.probeState;
}

// seat-shared: NET_PortCheckText's scratch
static char portCheckText[160]; // (NET_PortCheckText's)
static const char *const portCheckBriefs[] = {"not checked", "checking", "reachable", "NOT REACHABLE", "unknown", "unknown",
	"unknown"};

// QVR: (the port check) as text: `brief` the net HUD's ("port 26000 reachable"), else the Host Game page's and
// vr_mp_roomcode's ("Port 26000: reachable"). (roomsvc, 2026-12-04: "unknown (room service off)" told him nothing --
// his vr_mp_room was 0; each case now says what happened and what to do: the setting, the service's name, its silence.)
const char *NET_PortCheckText (qboolean brief)
{
	const char *const *briefs = portCheckBriefs;
	const int state = NET_PortCheck ();
	const char *const service = room.service[0] ? room.service : RoomServiceName ();
	if (brief)
		q_snprintf (portCheckText, sizeof (portCheckText), "port %d %s", net_hostport, briefs[state]);
	else if (state == NET_PORTCHECK_CLOSED)
		q_snprintf (portCheckText, sizeof (portCheckText), "Port %d: not reachable from the internet (forward UDP %d "
			"for players behind strict routers)", net_hostport, net_hostport);
	else if (state == NET_PORTCHECK_OFF && !Cvar_VariableValue ("vr_mp_room"))
		q_snprintf (portCheckText, sizeof (portCheckText), "Port %d: not checked (Room Codes are off: turn them on to "
			"check; vr_mp_room 0)", net_hostport);
	else if (state == NET_PORTCHECK_OFF)
		q_snprintf (portCheckText, sizeof (portCheckText), "Port %d: not checked (no room service set: "
			"vr_mp_rendezvous is empty)", net_hostport);
	else if (state == NET_PORTCHECK_NOTFOUND)
		q_snprintf (portCheckText, sizeof (portCheckText), "Port %d: unknown (the room service %s was not found: no "
			"internet, or a wrong vr_mp_rendezvous)", net_hostport, service);
	else if (state == NET_PORTCHECK_NOANSWER)
		q_snprintf (portCheckText, sizeof (portCheckText), "Port %d: unknown (the room service %s does not answer: "
			"try again later)", net_hostport, service);
	else
		q_snprintf (portCheckText, sizeof (portCheckText), "Port %d: %s", net_hostport,
			state == NET_PORTCHECK_WAITING ? "checking..."
			: state == NET_PORTCHECK_REACHABLE ? "reachable"
			: "unknown (the room service is too old to check)");
	return portCheckText;
}

// (the port check) The result found: told once in the console
static void RoomProbeDecide (int state)
{
	if (state == room.probeState)
		return;
	room.probeState = state;
	if (state == NET_PORTCHECK_REACHABLE)
		Con_Printf ("Port %d is reachable from the internet (the room service's probe got in)\n", room.probePort);
	else if (state == NET_PORTCHECK_CLOSED)
		Con_Printf ("Port %d is not reachable from the internet: players behind strict routers can't join (forward UDP "
			"%d to this computer in your router; room codes still work for most players)\n", room.probePort,
			room.probePort);
	else if (state == NET_PORTCHECK_OLDSERVICE)
		Con_Printf ("Port %d: unknown (the room service %s is too old to check it)\n", room.probePort, room.service);
}

// (the port check) The room service's answers to it -> qtrue: taken. Its PROBE comes from another of the service's
// ports (the same IP address), so it is read before the service's own replies' source check.
static qboolean RoomProbeRead (const byte *pkt, int length, struct qsockaddr *from)
{
	if (!room.resolved || length < ROOM_REPLY || room.probeNonce == 0 || RoomNonce (pkt) != room.probeNonce
		|| memcmp (room.code, pkt + 8, ROOM_CODE_LEN) != 0 || dfunc.AddrCompare (from, &room.serviceAddr) < 0)
		return false;
	if (pkt[5] == ROOM_PROBE)
	{
		room.probeSent = 0;
		RoomProbeDecide (NET_PORTCHECK_REACHABLE);
		return true;
	}
	if (dfunc.AddrCompare (from, &room.serviceAddr) != 0)
		return false;
	switch (pkt[5])
	{
	case ROOM_PROBING:
		if (room.probeSent == 0)
			break;
		if (pkt[18] == 0)
			room.probeSent = 0; // (this registration's probe used: asked again at the next)
		else if (room.probeAnswered == 0)
			room.probeAnswered = net_time;
		break;
	case ROOM_BADVERSION: // (a version 2 service: no check; its room codes still work)
		room.probeSent = 0;
		RoomProbeDecide (NET_PORTCHECK_OLDSERVICE);
		break;
	case ROOM_NOROOM: // (the room not yet his from this address: asked again at the next registration)
		room.probeSent = 0;
		break;
	default:
		return false;
	}
	return true;
}

// A host's datagram from the room service (on his listening socket) -> qtrue: taken (any datagram of the room format
// is: a stray one is dropped)
static qboolean RoomHostRead (const byte *pkt, int length, struct qsockaddr *from)
{
	int i;
	struct qsockaddr peer;

	if (!IsRoomPacket (pkt, length))
		return false;
	if (RoomProbeRead (pkt, length, from))
		return true;
	if (!room.resolved || length < ROOM_REPLY || dfunc.AddrCompare (from, &room.serviceAddr) != 0)
		return true;
	// (finding 11) every reply acted on answers this host's last request (a UDP source is anyone's to write)
	if (pkt[5] != ROOM_INCOMING && RoomNonce (pkt) != room.nonce)
		return true;
	switch (pkt[5])
	{
	case ROOM_COOKIE:
		// (finding 11) the service wants its cookie for this address echoed: registered again at once with it
		memcpy (room.cookie, pkt + 24, ROOM_COOKIE_LEN);
		room.nextRegister = net_time;
		break;
	case ROOM_REGISTERED:
		room.firstSent = 0;
		room.toldUnanswered = false;
		// (the port check) asked for while undecided, and again when his outside address or game port changed
		RoomAddr (pkt, &peer);
		if (room.probeSent == 0 && (room.probeState == NET_PORTCHECK_WAITING || room.probeState == NET_PORTCHECK_NOANSWER
			|| room.probeState == NET_PORTCHECK_NOTFOUND || room.probePort != net_hostport || dfunc.AddrCompare (&peer, &room.probeOutside) != 0))
		{
			if (room.probePort != net_hostport || dfunc.AddrCompare (&peer, &room.probeOutside) != 0)
				room.probeState = NET_PORTCHECK_WAITING;
			room.probeOutside = peer;
			room.probePort = net_hostport;
			room.probeAsk = true;
		}
		if (memcmp (room.code, pkt + 8, ROOM_CODE_LEN) != 0)
		{
			memcpy (room.code, pkt + 8, ROOM_CODE_LEN);
			room.code[ROOM_CODE_LEN] = 0;
			RoomAddr (pkt, &peer);
			Con_Printf ("Room code: %s (players join with it at Multiplayer > Join Game; you are %s to the room "
				"service %s)\n", room.code, dfunc.AddrToString (&peer), room.service);
		}
		room.nextRegister = net_time + ROOM_REGISTER_EVERY;
		break;
	case ROOM_INCOMING:
		if (memcmp (room.code, pkt + 8, ROOM_CODE_LEN) != 0)
			break;
		RoomAddr (pkt, &peer);
		for (i = 0; i < ROOM_PEERS; i++)
			if (room.peers[i].until < net_time || dfunc.AddrCompare (&room.peers[i].addr, &peer) == 0)
				break;
		if (i == ROOM_PEERS)
			break; // (8 joiners in the last 8 s: the next gets punched for at his retry)
		room.peers[i].addr = peer;
		room.peers[i].until = net_time + ROOM_PUNCH_FOR;
		room.peers[i].next = net_time;
		Con_DPrintf ("Room %s: %s is joining\n", room.code, dfunc.AddrToString (&peer));
		break;
	case ROOM_REFUSED:
		if (!room.toldUnanswered)
			Con_Printf ("The room service %s has no room for this game now (players can still join by your IP address)\n",
				room.service);
		room.toldUnanswered = true;
		room.nextRegister = net_time + 60.0;
		break;
	case ROOM_BADVERSION:
		if (!room.toldUnanswered)
			Con_Printf ("The room service %s speaks version %d, this game %d: no room code\n", room.service, pkt[18],
				ROOM_VERSION);
		room.toldUnanswered = true;
		room.nextRegister = net_time + 600.0;
		break;
	}
	return true;
}

// A host's room each server frame: registered (again), its joiners punched for
static void RoomHostTick (sys_socket_t acceptsock)
{
	const char	*name = RoomServiceName ();
	qsocket_t	*s;
	int		i;

	if (!Cvar_VariableValue ("vr_mp_room") || !name[0])
	{
		room.code[0] = 0;
		room.service[0] = 0;
		room.resolved = false;
		room.probeState = NET_PORTCHECK_OFF;
		return;
	}
	if (Q_strcmp (name, room.service) != 0)
	{
		room.probeState = NET_PORTCHECK_WAITING;
		room.probeSent = 0;
		room.probeAsk = false;
		memset (&room.probeOutside, 0, sizeof (room.probeOutside));
		q_strlcpy (room.service, name, sizeof (room.service));
		room.resolved = false;
		room.resolveAt = 0;
		room.toldNotFound = false;
		room.code[0] = 0;
		memset (room.cookie, 0, sizeof (room.cookie));
		room.nextRegister = 0;
		room.firstSent = 0;
		room.toldUnanswered = false;
	}
	if (!room.resolved)
	{
		int found;
		if (net_time < room.resolveAt)
			return;
		// (finding 6: on a worker, none started while remote clients are connected; a failed name tried again after
		// the lookup's back-off)
		found = LookupAddr (room.service, ROOM_DEFAULT_PORT, &room.serviceAddr, LookupMayStart ());
		if (found != 1)
		{
			if (found == -1 && !room.toldNotFound)
				Con_Printf ("The room service %s was not found: no room code (players can still join by your IP "
					"address)\n", room.service);
			room.toldNotFound |= found == -1;
			if (found == -1 && room.probeState == NET_PORTCHECK_WAITING)
				room.probeState = NET_PORTCHECK_NOTFOUND; // (roomsvc: was NOANSWER, "does not answer")
			room.resolveAt = net_time + (found == -1 ? 1.0 : 0.1);
			return;
		}
		room.resolved = true;
	}
	if (net_time >= room.nextRegister)
	{
		room.nonce = DgrmRandom (); // (finding 11: not guessable)
		RoomWrite (acceptsock, ROOM_REGISTER, room.code, room.nonce, room.cookie, ROOM_REQUEST, &room.serviceAddr);
		if (room.firstSent == 0)
			room.firstSent = net_time;
		room.nextRegister = net_time + (room.code[0] ? ROOM_REGISTER_EVERY / 4 : ROOM_RETRY_EVERY);
		if (net_time - room.firstSent > 3 * ROOM_RETRY_EVERY && !room.toldUnanswered)
		{
			Con_Printf ("The room service %s does not answer: no room code yet (players can still join by your IP "
				"address)\n", room.service);
			room.toldUnanswered = true;
			if (room.probeState == NET_PORTCHECK_WAITING)
				room.probeState = NET_PORTCHECK_NOANSWER;
		}
		if (net_time - room.firstSent > 60.0)
			room.nextRegister = net_time + ROOM_REGISTER_EVERY; // (gone a minute: asked less often)
	}
	// (the port check) asked for by a REGISTERED; decided by the probe (RoomProbeRead) or its absence
	if (room.probeAsk)
	{
		room.probeAsk = false;
		do
			room.probeNonce = DgrmRandom ();
		while (room.probeNonce == 0);
		room.probeSent = net_time;
		room.probeAnswered = 0;
		RoomWrite (acceptsock, ROOM_PROBECHECK, room.code, room.probeNonce, NULL, ROOM_REQUEST, &room.serviceAddr);
	}
	if (room.probeSent != 0 && room.probeAnswered != 0 && net_time - room.probeAnswered > ROOM_PROBE_WAIT)
	{
		room.probeSent = 0;
		RoomProbeDecide (NET_PORTCHECK_CLOSED);
	}
	else if (room.probeSent != 0 && room.probeAnswered == 0 && net_time - room.probeSent > ROOM_PROBE_GIVEUP)
	{
		room.probeSent = 0;
		RoomProbeDecide (NET_PORTCHECK_NOANSWER);
	}
	for (i = 0; i < ROOM_PEERS; i++)
	{
		roompeer_t *p = &room.peers[i];
		if (p->until < net_time || p->next > net_time)
			continue;
		for (s = net_activeSockets; s; s = s->next)
			if (s->qvrShared && dfunc.AddrCompare (&s->addr, &p->addr) == 0)
				break;
		if (s)
		{
			p->until = 0; // (joined)
			continue;
		}
		RoomWrite (acceptsock, ROOM_PUNCH, room.code, 0, NULL, ROOM_REPLY, &p->addr);
		p->next = net_time + ROOM_PUNCH_EVERY;
	}
}

// The listening socket's datagrams read: each client's queued for him, the room service's taken, the rest queued for
// _Datagram_CheckNewConnections
#define DGRM_SHARED_READS	1024
#define DGRM_SHARED_IDLE	0.001
static double	sharedEmptyAt[MAX_NET_DRIVERS];	// (review O1) when each driver's listening socket was last read empty // seat-shared: the listening sockets (the server's)
static int		sharedReads;	// its reads (net_stats) // seat-shared: the listening sockets' reads
static void ReadShared (int landriver, sys_socket_t acceptsock)
{
	struct qsockaddr	from;
	int		length;
	unsigned int	head;
	qsocket_t	*s;
	net_landriver_t	*driver = &net_landrivers[landriver];

	int		reads = 0;
	const double	now = Sys_DoubleTime ();

	// QVR: (review O1) the socket found empty under DGRM_SHARED_IDLE ago: not read again (every client's
	// Datagram_GetMessage came here: 16 players made 17 reads a frame, 16 of them empty); what came meanwhile waits in
	// the system's buffer for the next read, within the next frame
	if (now - sharedEmptyAt[landriver] < DGRM_SHARED_IDLE && now >= sharedEmptyAt[landriver])
		return;
	net_landriverlevel = landriver; // (dfunc: RoomHostRead's)

	// (mpfix A5) DGRM_SHARED_READS a call at most: a flood as fast as it is read kept the server frame in this loop (the
	// rest waits in the system's buffer for the next call, the next frame's at the latest)
	while (1)
	{
		if (reads++ >= DGRM_SHARED_READS)
			break;
		sharedReads++;
		if ((length = driver->Read (acceptsock, sharedBuffer, sizeof (sharedBuffer), &from)) <= 0)
		{
			sharedEmptyAt[landriver] = now;
			break;
		}
		if (RoomHostRead (sharedBuffer, length, &from))
			continue;
		head = length >= 4 ? ((unsigned int) sharedBuffer[0] << 24) : 0;
		if (length >= NET_HEADERSIZE && !(head & NETFLAG_CTL))
		{
			for (s = net_activeSockets; s; s = s->next)
				if (s->qvrShared && s->landriver == landriver && driver->AddrCompare (&from, &s->addr) == 0)
					break;
			if (s)
				QueuePush (&s->qvrIn, DGRM_QUEUE_CLIENT, sharedBuffer, length, &from);
			continue; // (nobody's: a client gone)
		}
		QueuePush (&controlQueue[landriver], DGRM_QUEUE_CONTROL, sharedBuffer, length, &from);
	}
}

// A connection's next datagram into packetBuffer -> its length (0 none, -1 an error)
static int ReadDatagram (qsocket_t *sock, struct qsockaddr *from)
{
	if (!sock->qvrShared)
		return sfunc.Read (sock->socket, (byte *)&packetBuffer, NET_DATAGRAMSIZE, from);
	if (!sock->qvrIn.first) // (review O1: his queue's own first; the socket read when it is empty)
		ReadShared (sock->landriver, sock->socket);
	return QueuePop (&sock->qvrIn, (byte *)&packetBuffer, NET_DATAGRAMSIZE, from);
}

// QVR: (B23) joining by room code: the room's host asked of the room service from the joiner's socket -> qtrue, his
// outside address in `host`; qfalse: request->reason says why (the console the whole of it)
static qboolean RoomJoin (sys_socket_t sock, const char *typed, struct qsockaddr *host, net_connect_t *request)
{
	char	code[ROOM_CODE_LEN + 1];
	struct qsockaddr	service;
	struct qsockaddr	from;
	const char	*name = RoomServiceName ();
	unsigned int	nonce;
	double	start, sent;
	int		length;

	if (!RoomCleanCode (typed, code))
	{
		Con_Printf ("\"%s\" is not a room code: a room code is %d letters (the host's Multiplayer > Host Game page "
			"shows it)\n", typed, ROOM_CODE_LEN);
		q_strlcpy (request->reason, "A room code is 6 letters", sizeof (request->reason));
		return false;
	}
	if (!name[0])
	{
		Con_Printf ("No room service set (vr_mp_rendezvous): join by the host's IP address\n");
		q_strlcpy (request->reason, "No room service set", sizeof (request->reason));
		return false;
	}
	// (finding 6: looked up on a worker, waited for at most ROOM_JOIN_WAIT: a resolver with no network held the
	// connect for its own timeout)
	start = SetNetTime ();
	while ((length = LookupAddr (name, ROOM_DEFAULT_PORT, &service, true)) == 0 && SetNetTime () - start < ROOM_JOIN_WAIT)
		Sys_Sleep (5);
	if (length != 1)
	{
		Con_Printf ("The room service %s was not found (no internet?): join by the host's IP address\n", name);
		q_strlcpy (request->reason, "Room service not found", sizeof (request->reason));
		return false;
	}
	Con_Printf ("Looking up room %s at %s...\n", code, name);
	ConnectProgress (request);
	nonce = DgrmRandom (); // (finding 11: not guessable)
	start = SetNetTime ();
	sent = -1.0;
	while (SetNetTime () - start < ROOM_JOIN_WAIT)
	{
		if (sent < 0 || net_time - sent >= 0.5)
		{
			RoomWrite (sock, ROOM_JOIN, code, nonce, NULL, ROOM_REQUEST, &service);
			sent = net_time;
		}
		length = dfunc.Read (sock, net_message.data, net_message.maxsize, &from);
		if (length <= 0)
		{
			Sys_Sleep (1);
			continue;
		}
		if (length < ROOM_REPLY || !IsRoomPacket (net_message.data, length) || dfunc.AddrCompare (&from, &service) != 0)
			continue;
		if (RoomNonce (net_message.data) != nonce) // (finding 11: a BADVERSION too)
			continue;
		if (net_message.data[5] == ROOM_BADVERSION)
		{
			Con_Printf ("The room service %s speaks version %d, this game %d: join by the host's IP address\n", name,
				net_message.data[18], ROOM_VERSION);
			q_strlcpy (request->reason, "Room service: other version", sizeof (request->reason));
			return false;
		}
		if (memcmp (net_message.data + 8, code, ROOM_CODE_LEN) != 0)
			continue;
		if (net_message.data[5] == ROOM_NOROOM)
		{
			Con_Printf ("No room %s at %s: check the code (a room ends 2 minutes after its game)\n", code, name);
			q_strlcpy (request->reason, "No room with that code", sizeof (request->reason));
			return false;
		}
		if (net_message.data[5] == ROOM_PEER)
		{
			RoomAddr (net_message.data, host);
			Con_Printf ("Room %s: the host is %s\n", code, dfunc.AddrToString (host));
			return true;
		}
	}
	Con_Printf ("The room service %s does not answer: try again later, or join by the host's IP address\n", name);
	q_strlcpy (request->reason, "Room service not answering", sizeof (request->reason));
	return false;
}

static void NET_RoomCode_f (void)
{
	if (sv.active && svs.maxclients > 1) // (the port check: also without a code)
		Con_Printf ("%s\n", NET_PortCheckText (false));
	if (!room.code[0] || !sv.active)
	{
		Con_Printf ("No room code: %s\n", !sv.active || svs.maxclients < 2 ? "not hosting a multiplayer game"
			: !Cvar_VariableValue ("vr_mp_room") ? "vr_mp_room is 0"
			: !RoomServiceName ()[0] ? "no room service (vr_mp_rendezvous)"
			: room.toldNotFound ? "the room service was not found" // (roomsvc)
			: "the room service has not answered yet");
		return;
	}
	Con_Printf ("Room code: %s\n", room.code);
#ifndef QVR_DEDICATED
	if (!isDedicated && Cmd_Argc () > 1 && !Q_strcmp (Cmd_Argv (1), "copy"))
	{
		if (SDL_SetClipboardText (room.code) == 0)
			Con_Printf ("(copied to the clipboard)\n");
	}
#endif
}


// QVR: (B23, tests) -natgateway <port>: every datagram of the IPv4 driver (the first LAN driver, both platforms) by way of
// the multiplayer harness's NAT simulator on 127.0.0.1:<port> (Misc/quakevr/mp/mp_nat.py), the real address before it
// in 6 bytes (IPv4 and port, network order) both ways; a datagram from anywhere else is dropped (only the NAT reaches
// this game). The driver's Read and Write are wrapped at start-up (NatShim), so the drivers carry no test code.
static struct
{
	struct qsockaddr	gateway;
	int		(*read) (sys_socket_t socketid, byte *buf, int len, struct qsockaddr *addr);
	int		(*write) (sys_socket_t socketid, byte *buf, int len, struct qsockaddr *addr);
	byte	buffer[NET_DATAGRAMSIZE + 6];
} nat;

static int NatRead (sys_socket_t socketid, byte *buf, int len, struct qsockaddr *addr)
{
	struct qsockaddr	from;
	int		ret, skipped;

	for (skipped = 0; skipped < NET_EMPTY_READS; skipped++)
	{
		ret = nat.read (socketid, nat.buffer, sizeof (nat.buffer), &from);
		if (ret <= 0)
			return ret;
		if (ret <= 6 || net_landrivers[0].AddrCompare (&from, &nat.gateway) != 0)
			continue; // (an empty one skipped as the drivers' Read does; another sender's dropped)
		memset (addr, 0, sizeof (*addr));
		addr->qsa_family = AF_INET;
		memcpy (&((struct sockaddr_in *) addr)->sin_addr, nat.buffer, 4);
		memcpy (&((struct sockaddr_in *) addr)->sin_port, nat.buffer + 4, 2);
		ret = q_min (ret - 6, len);
		memcpy (buf, nat.buffer + 6, ret);
		return ret;
	}
	return 0;
}

static int NatWrite (sys_socket_t socketid, byte *buf, int len, struct qsockaddr *addr)
{
	if (NET_LoopbackRefusesTo (addr)) // (the real destination's fence: the gateway's is loopback)
		return len;
	if (len < 0 || len > NET_DATAGRAMSIZE)
		return nat.write (socketid, buf, len, addr);
	memcpy (nat.buffer, &((struct sockaddr_in *) addr)->sin_addr, 4);
	memcpy (nat.buffer + 4, &((struct sockaddr_in *) addr)->sin_port, 2);
	memcpy (nat.buffer + 6, buf, len);
	return nat.write (socketid, nat.buffer, len + 6, &nat.gateway) < 0 ? 0 : len;
}

static void NatShim (void)
{
	struct sockaddr_in	*gw = (struct sockaddr_in *) &nat.gateway;
	int		i = COM_CheckParm ("-natgateway");

	if (!i || i + 1 >= com_argc)
		return;
	memset (&nat.gateway, 0, sizeof (nat.gateway));
	gw->sin_family = AF_INET;
	gw->sin_addr.s_addr = htonl (INADDR_LOOPBACK);
	gw->sin_port = htons ((unsigned short) Q_atoi (com_argv[i + 1]));
	nat.read = net_landrivers[0].Read;
	nat.write = net_landrivers[0].Write;
	net_landrivers[0].Read = NatRead;
	net_landrivers[0].Write = NatWrite;
	Con_SafePrintf ("UDP: every datagram through the NAT simulator on 127.0.0.1:%s\n", com_argv[i + 1]);
}
