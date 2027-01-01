/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/

// Common socket lifetime, driver dispatch and server discovery. Driver
// selection, listen limits and broadcasts to server clients stay in net_main.
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "net.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "host_local.h"
#include "cvar_type.h"
#include "q_stdinc.h"
#include <string.h>
#include "net_defs.h"
#include "vr/vr_tracy.h"
#ifdef _WIN32
#include "q_winsock.h"
#else
#include <netinet/in.h>
#endif
// QVR BEGIN: NET_Random's system random source
#if defined(_WIN32)
#pragma comment (lib, "advapi32.lib")
unsigned char __stdcall SystemFunction036 (void *buffer, unsigned long length); // (RtlGenRandom: no header declares it)
#elif !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) && !defined(__NetBSD__)
#include <unistd.h> // (getentropy)
#endif
// QVR END

qsocket_t	*net_activeSockets = NULL;
qsocket_t	*net_freeSockets = NULL;
int		net_numsockets = 0;

qboolean	ipxAvailable = false;
qboolean	tcpipAvailable = false;

int		net_hostport;
int		DEFAULTnet_hostport = 26000;

char		my_ipx_address[NET_NAMELEN];
char		my_tcpip_address[NET_NAMELEN];

qboolean	slistInProgress = false;
qboolean	slistSilent = false;
qboolean	slistLocal = true;
static double	slistStartTime;
static int		slistLastShown;

static void Slist_Send (void *);
static void Slist_Poll (void *);
static PollProcedure	slistSendProcedure = {NULL, 0.0, Slist_Send};
static PollProcedure	slistPollProcedure = {NULL, 0.0, Slist_Poll};

sizebuf_t	net_message;
// QVR BEGIN: (B20) the message NET_GetMessage just read came overtaken (qsocket_t.qvrAcceptStale)
qboolean	net_stalemessage; // QVR: (B20) the message NET_GetMessage just read came overtaken (qsocket_t.qvrAcceptStale)

// QVR: (B24, tests) -loopbackonly: this game's network talks to 127.0.0.0/8 only. The multiplayer harness starts every
// game with it (a B23 run's dedicated server once looked up the shipped room service and sent it datagrams): a name other
// than "localhost" is never looked up, an address outside 127.0.0.0/8 never resolved nor sent to (a LAN broadcast is
// dropped quietly), no reverse lookups, no IPX, no add-on downloads. Each refusal prints "NET SAFETY:" (the first 16),
// which fails the harness's run.
qboolean	net_loopbackonly;
static int	net_loopbackrefusals;

void NET_LoopbackRefused (const char *what)
{
	if (++net_loopbackrefusals <= 16)
		Con_SafePrintf ("NET SAFETY: refused %s (-loopbackonly: 127.0.0.0/8 only)\n", what);
}

qboolean NET_LoopbackAddr (unsigned int netorder_ipv4)
{
	return ((const unsigned char *) &netorder_ipv4)[0] == 127; // (network order: the first octet first)
}

// The fence on a datagram's destination (an IPv4 driver's Write) -> qtrue: refused, not to be sent (a LAN broadcast
// quietly, anything else printed)
qboolean NET_LoopbackRefusesTo (const struct qsockaddr *addr)
{
	const struct sockaddr_in *in = (const struct sockaddr_in *) addr;
	const byte *ip = (const byte *) &in->sin_addr.s_addr;

	if (!net_loopbackonly || NET_LoopbackAddr (in->sin_addr.s_addr))
		return false;
	if (in->sin_addr.s_addr != 0xFFFFFFFFu) // (INADDR_BROADCAST)
		NET_LoopbackRefused (va ("%d.%d.%d.%d:%d", ip[0], ip[1], ip[2], ip[3], ntohs (in->sin_port)));
	return true;
}

// The fence on an IPv4 driver's GetAddrFromName: `name` as typed, `parsed` its address when it was one (NULL: a name to
// look up, never looked up but "localhost") -> qtrue: refused (printed)
qboolean NET_LoopbackRefusesName (const char *name, const struct qsockaddr *parsed)
{
	if (!net_loopbackonly)
		return false;
	if (parsed ? NET_LoopbackAddr (((const struct sockaddr_in *) parsed)->sin_addr.s_addr) : !q_strcasecmp (name, "localhost"))
		return false;
	NET_LoopbackRefused (name);
	return true;
}
// QVR: net_message's own buffer. A snapshot's records are parsed with net_message pointed at each (vr_netsnap.cpp), and
// a Host_Error inside one (a damaged record: mp_fuzz) left it there: the next connection's request overflowed its few
// bytes (SZ_GetSpace, "B joined again 1 times"). Host_Error puts it back (NET_RestoreMessage).
static sizebuf_t	net_message_own;

void NET_AcceptStale (qsocket_t *sock, int on)
{
	if (sock)
		sock->qvrAcceptStale = on < 0 ? 0 : on > 2 ? 2 : on;
}

void NET_RestoreMessage (void)
{
	if (!net_message_own.data)
		return;
	net_message = net_message_own;
	SZ_Clear (&net_message);
	msg_readcount = 0;
	msg_badread = false;
}
// QVR END
int		net_activeconnections		= 0;

int		messagesSent			= 0;
int		messagesReceived		= 0;
int		unreliableMessagesSent		= 0;
int		unreliableMessagesReceived	= 0;

static	cvar_t	net_messagetimeout = {"net_messagetimeout","300",CVAR_NONE};
cvar_t	hostname = {"hostname", "UNNAMED", CVAR_NONE};

// these two macros are to make the code more readable
#define sfunc	net_drivers[sock->driver]
#define dfunc	net_drivers[net_driverlevel]

int		net_driverlevel;

double		net_time;


double SetNetTime (void)
{
	net_time = Sys_DoubleTime();
	return net_time;
}

void NET_InitMessages (void)
{
	// allocate space for network message buffer
	SZ_Alloc (&net_message, NET_MAXMESSAGE);
	net_message_own = net_message; // QVR

	Cvar_RegisterVariable (&net_messagetimeout);
	Cvar_RegisterVariable (&hostname);
}

#include "vr/vr_host_status.h"
/*
===================
NET_NewQSocket

Called by drivers when a new communications endpoint is required
The sequence and buffer fields will be filled in properly
===================
*/
qsocket_t *NET_NewQSocket (void)
{
	qsocket_t	*sock;

	if (net_freeSockets == NULL)
		return NULL;

	if (net_activeconnections >= VR_HostCapacity ())
		return NULL;

	// get one from free list
	sock = net_freeSockets;
	net_freeSockets = sock->next;

	// add it to active list
	sock->next = net_activeSockets;
	net_activeSockets = sock;

	sock->disconnected = false;
	sock->connecttime = net_time;
	Q_strcpy (sock->address,"UNSET ADDRESS");
	sock->driver = net_driverlevel;
	sock->socket = 0;
	// QVR BEGIN: Quake VR's qsocket_t fields reset (B13, B20, B23, B25, mpfix, the reliable window)
	sock->qvrShared = false; // QVR: (B23)
	sock->qvrHeard = true; // QVR: (mpfix A1) (false for a server's new client: net_dgrm.c's connect request)
	sock->qvrClosing = false; // QVR: (mpfix A2)
	memset (&sock->qvrIn, 0, sizeof (sock->qvrIn));
	sock->driverdata = NULL;
	sock->localSeat = -1;
	sock->loopServer = false;
	sock->canSend = true;
	sock->sendNext = false;
	sock->lastMessageTime = net_time;
	sock->ackSequence = 0;
	sock->sendSequence = 0;
	sock->sendChunkBase = 0; // QVR
	sock->reliableRtt = 0; // QVR (net_dgrm.c: the reliable window's resends)
	sock->aheadAcks = 0;
	sock->resendBackoff = 0;
	sock->fastResent = false;
	sock->qvrNetVersion = 0; // QVR
	sock->qvrName[0] = 0; // QVR
	sock->qvrKey[0] = 0; // QVR: (B25)
	sock->qvrUnreliableRead = sock->qvrUnreliableSkipped = sock->qvrResent = 0; // QVR: (B13) the net HUD's
	sock->qvrAcceptStale = 0; sock->qvrStaleRead = 0; // QVR: (B20) SV_ReadClientMessage opts in for a remote client
	sock->qvrUnreliableSeen = 0; // QVR: (mpjitter)
	sock->qvrBytesIn = sock->qvrBytesOut = 0;
	sock->qvrUnreliableTime = net_time; // QVR: (review 2026-11-18, finding 2)
	sock->qvrSeeded = false;
	sock->qvrFirstOut = 0;
	// QVR END
	sock->unreliableSendSequence = 0;
	sock->sendMessageLength = 0;
	sock->receiveSequence = 0;
	sock->unreliableReceiveSequence = 0;
	sock->receiveMessageLength = 0;
	memset (sock->chunkAcked, 0, sizeof (sock->chunkAcked)); // QVR (B13)
	memset (sock->heldLength, 0, sizeof (sock->heldLength));

	return sock;
}

// QVR: socket release and accessors moved to net_transport.c
void NET_FreeQSocket(qsocket_t *sock)
{
	qsocket_t	*s;

	// remove it from active list
	if (sock == net_activeSockets)
		net_activeSockets = net_activeSockets->next;
	else
	{
		for (s = net_activeSockets; s; s = s->next)
		{
			if (s->next == sock)
			{
				s->next = sock->next;
				break;
			}
		}

		if (!s)
			Sys_Error ("NET_FreeQSocket: not active");
	}

	// add it to free list
	sock->next = net_freeSockets;
	net_freeSockets = sock;
	sock->disconnected = true;
	sock->localSeat = -1; // QVR: no seat after close
	sock->loopServer = false; // QVR
}


double NET_QSocketGetTime (const qsocket_t *s)
{
	return s->connecttime;
}


// QVR BEGIN: the player's name its connect request carried ("": none; net_dgrm.c)
const char *NET_QSocketGetQvrName (const qsocket_t *s)
{
	return s->qvrName;
}

// QVR: (B25) the vr_mp_clientkey its connect request carried ("": none, an older client's; net_dgrm.c)
const char *NET_QSocketGetQvrKey (const qsocket_t *s)
{
	return s->qvrKey;
}

// QVR: (review 2026-11-18, finding 2) 32 random bits no other host can predict (a connection's first sequences, a room
// request's nonce): the system's random source, with the clock and the caller's count mixed in (a failed call still differs)
unsigned int NET_Random (unsigned int count)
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
	x = (unsigned long long) (Sys_DoubleTime () * 1e9) ^ ((unsigned long long) count << 32) ^ r; // (splitmix64)
	x += 0x9E3779B97F4A7C15ull;
	x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
	x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
	return r ^ (unsigned int) (x ^ (x >> 31));
}

// QVR: (B25) vr_mp_clientkey made up when empty (16 random hex digits; kept in the config, so
// the same game after a crash and a restart sends the same)
const char *NET_PlayerKey (void)
{
	char		key[24];
	unsigned	a, b;

	if (Cvar_VariableString ("vr_mp_clientkey")[0])
		return Cvar_VariableString ("vr_mp_clientkey");
	a = NET_Random (1); // (mpfix A12: the system's random source; the clock, rand() and stack addresses before)
	b = NET_Random (2);
	q_snprintf (key, sizeof (key), "%08x%08x", a, b);
	Cvar_Set ("vr_mp_clientkey", key);
	return Cvar_VariableString ("vr_mp_clientkey");
}
// QVR END

const char *NET_QSocketGetAddressString (const qsocket_t *s)
{
	return s->address;
}

// QVR BEGIN: only a local pair's server endpoint represents a player on this host.
// Keep address strings for diagnostics. Seat identity is assigned by the transport.
qboolean NET_QSocketIsLocal (const qsocket_t *s)
{
	return s && s->loopServer;
}

qboolean NET_QSocketPeerGone (const qsocket_t *s)
{
	return NET_QSocketIsLocal (s) && !s->driverdata; // (Loop_Close)
}

int NET_QSocketLocalSeat (const qsocket_t *s)
{
	return NET_QSocketIsLocal (s) ? s->localSeat : -1;
}
// QVR END
static void PrintSlistHeader(void)
{
	Con_Printf("Server          Map             Users\n");
	Con_Printf("--------------- --------------- -----\n");
	slistLastShown = 0;
}


// QVR BEGIN: (netmismatch) " needs Quake VR 1.2.0-beta7" after a server of another Quake VR network version, else ""
static const char *SlistMismatch (int n)
{
	if (!hostcache[n].qvrNetVersion || hostcache[n].qvrNetVersion == NET_QvrOwnVersion ())
		return "";
	if (hostcache[n].qvrRelease[0])
		return va (" needs Quake VR %s", hostcache[n].qvrRelease);
	return va (" needs network version %d", hostcache[n].qvrNetVersion);
}
// QVR END

static void PrintSlist(void)
{
	int		n;

	for (n = slistLastShown; n < hostCacheCount; n++)
	{
		if (hostcache[n].maxusers)
			Con_Printf("%-15.15s %-15.15s %2u/%2u%s\n", hostcache[n].name, hostcache[n].map, hostcache[n].users, hostcache[n].maxusers,
				SlistMismatch (n)); // QVR: (netmismatch) another version's server flagged
		else
			Con_Printf("%-15.15s %-15.15s%s\n", hostcache[n].name, hostcache[n].map, SlistMismatch (n)); // QVR: (netmismatch)
	}
	slistLastShown = n;
}


static void PrintSlistTrailer(void)
{
	if (hostCacheCount)
		Con_Printf("== end list ==\n\n");
	else
		Con_Printf("No Quake servers found.\n\n");
}


void NET_Slist_f (void)
{
	if (slistInProgress)
		return;

	if (! slistSilent)
	{
		Con_Printf("Looking for Quake servers...\n");
		PrintSlistHeader();
	}

	slistInProgress = true;
	slistStartTime = Sys_DoubleTime();

	SchedulePollProcedure(&slistSendProcedure, 0.0);
	SchedulePollProcedure(&slistPollProcedure, 0.0); // QVR: (B13) from the next frame on (0.1 s before: the pings)

	hostCacheCount = 0;
}


#include "vr_api_core.h"
#include "vr_api_runtime.h"
#include "vr/iw/net_main_slist.c" // QVR: the server browser's entries and Quake VR's versions (NET_SlistEntry...) (moved out as it was)
static void Slist_Send (void *unused)
{
	for (net_driverlevel = 0; net_driverlevel < net_numdrivers; net_driverlevel++)
	{
		if (!slistLocal && IS_LOOP_DRIVER(net_driverlevel))
			continue;
		if (net_drivers[net_driverlevel].initialized == false)
			continue;
		dfunc.SearchForHosts (true);
	}

	if ((Sys_DoubleTime() - slistStartTime) < 0.5)
		SchedulePollProcedure(&slistSendProcedure, 0.75);
}


static void Slist_Poll (void *unused)
{
	for (net_driverlevel = 0; net_driverlevel < net_numdrivers; net_driverlevel++)
	{
		if (!slistLocal && IS_LOOP_DRIVER(net_driverlevel))
			continue;
		if (net_drivers[net_driverlevel].initialized == false)
			continue;
		dfunc.SearchForHosts (false);
	}

	if (! slistSilent)
		PrintSlist();

	if ((Sys_DoubleTime() - slistStartTime) < 1.5)
	{
		// QVR: (B13) read at every frame's poll (0.1 s apart before): the server browser's pings are the replies'
		// round trips (vr_serverbrowser.cpp)
		SchedulePollProcedure(&slistPollProcedure, 0.0);
		return;
	}

	if (! slistSilent)
		PrintSlistTrailer();
	slistInProgress = false;
	slistSilent = false;
	slistLocal = true;
	// QVR BEGIN: finish the local browser's pending output, if any
	const host_local_t *local = Host_LocalClient ();
	if (local)
		local->browserSearchDone ();
	// QVR END
}


/*
===================
NET_Connect
===================
*/

int hostCacheCount = 0;
hostcache_t hostcache[HOSTCACHESIZE];

// QVR BEGIN: (mpfast) a host given as a numeric IPv4 address (a.b.c.d, a port after it or none): no server name to
// look up in a LAN scan's list. NetQuake scanned the LAN (NET_Slist_f, 1.5 s) before every connect but "local", in
// case the host was a LAN server's name: 1.5 s on every join by address (the server browser's, a typed one, the tests').
static qboolean NET_HostIsNumericAddress (const char *host)
{
	int dots = 0, digits = 0;

	for (; *host && *host != ':'; host++)
	{
		if (*host == '.')
		{
			if (!digits)
				return false;
			dots++;
			digits = 0;
		}
		else if (*host >= '0' && *host <= '9')
		{
			if (++digits > 3)
				return false;
		}
		else
			return false;
	}
	return dots == 3 && digits > 0;
}
// QVR END

qsocket_t *NET_Connect (const char *host, net_connect_t *request) // QVR: caller context
{
	qsocket_t		*ret;
	int				n;
	int				numdrivers = net_numdrivers;

	SetNetTime();
	net_connectrefusal[0] = 0; // QVR: (netmismatch) a refusal of this connect's, by the datagram driver

	if (host && *host == 0)
		host = NULL;

	if (host)
	{
		if (q_strcasecmp (host, "local") == 0)
		{
			numdrivers = 1;
			goto JustDoIt;
		}

		if (hostCacheCount)
		{
			for (n = 0; n < hostCacheCount; n++)
				if (q_strcasecmp (host, hostcache[n].name) == 0)
				{
					host = hostcache[n].cname;
					break;
				}
			if (n < hostCacheCount)
				goto JustDoIt;
		}
		if (NET_HostIsNumericAddress (host)) // QVR: (mpfast) no LAN scan for an address (above)
			goto JustDoIt;
	}

	slistSilent = host ? true : false;
	NET_Slist_f ();

	while (slistInProgress)
		NET_Poll();

	if (host == NULL)
	{
		if (hostCacheCount != 1)
			return NULL;
		host = hostcache[0].cname;
		Con_Printf("Connecting to...\n%s @ %s\n\n", hostcache[0].name, host);
	}

	if (hostCacheCount)
	{
		for (n = 0; n < hostCacheCount; n++)
		{
			if (q_strcasecmp (host, hostcache[n].name) == 0)
			{
				host = hostcache[n].cname;
				break;
			}
		}
	}

JustDoIt:
	for (net_driverlevel = 0; net_driverlevel < numdrivers; net_driverlevel++)
	{
		if (net_drivers[net_driverlevel].initialized == false)
			continue;
		ret = dfunc.Connect (host, request); // QVR: caller context
		if (ret)
			return ret;
	}

	if (host && !net_connectrefusal[0]) // QVR: (netmismatch) not after a refusal: the server answered, with why
	{
		Con_Printf("\n");
		PrintSlistHeader();
		PrintSlist();
		PrintSlistTrailer();
	}

	return NULL;
}

/*
===================
NET_Close
===================
*/
void NET_Close (qsocket_t *sock)
{
	if (!sock)
		return;

	if (sock->disconnected)
		return;

	SetNetTime();

	// call the driver_Close function
	sfunc.Close (sock);

	NET_FreeQSocket(sock);
}


/*
=================
NET_GetMessage

If there is a complete message, return it in net_message

returns 0 if no data is waiting
returns 1 if a message was received
returns -1 if connection is invalid
=================
*/
int	NET_GetMessage (qsocket_t *sock)
{
	VR_TRACY_SCOPE("Network receive"); // QVR: profiling
	int ret;

	if (!sock)
		return -1;

	if (sock->disconnected)
	{
		Con_Printf("NET_GetMessage: disconnected socket\n");
		return -1;
	}
	if (sock->qvrClosing) // QVR: (mpfix A2) closed by its driver: its owner drops it (NET_Close frees it)
		return -1;

	SetNetTime();
	net_stalemessage = false; // QVR: (B20) set by the driver for an overtaken datagram it still reads

	ret = sfunc.QGetMessage(sock);

	// see if this connection has timed out
	if (ret == 0 && !IS_LOOP_DRIVER(sock->driver))
	{
		if (net_time - sock->lastMessageTime > net_messagetimeout.value)
		{
			NET_Close(sock);
			return -1;
		}
		// QVR BEGIN: (mpfix A1) a server's client that never acked a chunk (a forged or lost connect: a slot held for
		// net_messagetimeout's 300 s otherwise)
		if (!sock->qvrHeard && net_time - sock->connecttime > QVR_UNHEARD_TIMEOUT)
		{
			Con_Printf ("%s never answered its accept in %.0f s: dropped\n", sock->address, QVR_UNHEARD_TIMEOUT);
			NET_Close(sock);
			return -1;
		}
		// QVR END
	}

	if (ret > 0)
	{
		if (!IS_LOOP_DRIVER(sock->driver))
		{
			sock->lastMessageTime = net_time;
			if (ret == 1)
				messagesReceived++;
			else if (ret == 2)
				unreliableMessagesReceived++;
		}
	}

	return ret;
}


/*
==================
NET_SendMessage

Try to send a complete length+message unit over the reliable stream.
returns 0 if the message cannot be delivered reliably, but the connection
		is still considered valid
returns 1 if the message was sent properly
returns -1 if the connection died
==================
*/
int NET_SendMessage (qsocket_t *sock, sizebuf_t *data)
{
	int		r;

	if (!sock)
		return -1;

	if (sock->disconnected)
	{
		Con_Printf("NET_SendMessage: disconnected socket\n");
		return -1;
	}

	SetNetTime();
	r = sfunc.QSendMessage(sock, data);
	if (r == 1 && !IS_LOOP_DRIVER(sock->driver))
		messagesSent++;

	return r;
}


int NET_SendUnreliableMessage (qsocket_t *sock, sizebuf_t *data)
{
	int		r;

	if (!sock)
		return -1;

	if (sock->disconnected)
	{
		Con_Printf("NET_SendMessage: disconnected socket\n");
		return -1;
	}

	SetNetTime();
	r = sfunc.SendUnreliableMessage(sock, data);
	if (r == 1 && !IS_LOOP_DRIVER(sock->driver))
		unreliableMessagesSent++;

	return r;
}


/*
==================
NET_CanSendMessage

Returns true or false if the given qsocket can currently accept a
message to be transmitted.
==================
*/
qboolean NET_CanSendMessage (qsocket_t *sock)
{
	if (!sock)
		return false;

	if (sock->disconnected)
		return false;

	SetNetTime();

	return sfunc.CanSendMessage(sock);
}


static PollProcedure *pollProcedureList = NULL;

void NET_Poll(void)
{
	PollProcedure *pp;

	SetNetTime();

	for (pp = pollProcedureList; pp; pp = pp->next)
	{
		if (pp->nextTime > net_time)
			break;
		pollProcedureList = pp->next;
		pp->procedure(pp->arg);
	}
}


void SchedulePollProcedure(PollProcedure *proc, double timeOffset)
{
	PollProcedure *pp, *prev;

	proc->nextTime = Sys_DoubleTime() + timeOffset;
	for (pp = pollProcedureList, prev = NULL; pp; pp = pp->next)
	{
		if (pp->nextTime >= proc->nextTime)
			break;
		prev = pp;
	}

	if (prev == NULL)
	{
		proc->next = pollProcedureList;
		pollProcedureList = proc;
		return;
	}

	proc->next = pp;
	prev->next = proc;
}


#undef sfunc
#undef dfunc

#include "net_room_status.h"
typedef struct {
	const char *code, *service;
	const int *probe;
	char text[160];
} room_status_t;
static room_status_t room_status = {"", "", NULL, {0}};
void NET_BindRoomStatus (const char *code, const char *service, const int *probe)
{
	room_status.code = code;
	room_status.service = service;
	room_status.probe = probe;
}
const char *NET_RoomCode (void)
{
	return room_status.code;
}

// QVR: (the port check) this host's game port's reachability (NET_PORTCHECK_*; net.h)
int NET_PortCheck (void)
{
	if (!room_status.probe || !Cvar_VariableValue ("vr_mp_room") || !Cvar_VariableString ("vr_mp_rendezvous")[0])
		return NET_PORTCHECK_OFF;
	return *room_status.probe == NET_PORTCHECK_OFF ? NET_PORTCHECK_WAITING : *room_status.probe;
}

// seat-shared: NET_PortCheckText's scratch
static const char *const portCheckBriefs[] = {"not checked", "checking", "reachable", "NOT REACHABLE", "unknown", "unknown",
	"unknown"};

// QVR: (the port check) as text: `brief` the net HUD's ("port 26000 reachable"), else the New Game page's and
// vr_mp_roomcode's ("Port 26000: reachable"). (roomsvc, 2026-12-04: "unknown (room service off)" told him nothing --
// his vr_mp_room was 0; each case now says what happened and what to do: the setting, the service's name, its silence.)
const char *NET_PortCheckText (qboolean brief)
{
	const char *const *briefs = portCheckBriefs;
	const int state = NET_PortCheck ();
	const char *const service = room_status.service[0] ? room_status.service : Cvar_VariableString ("vr_mp_rendezvous");
	if (brief)
		q_snprintf (room_status.text, sizeof (room_status.text), "port %d %s", net_hostport, briefs[state]);
	else if (state == NET_PORTCHECK_CLOSED)
		q_snprintf (room_status.text, sizeof (room_status.text), "Port %d: not reachable from the internet (forward UDP %d "
			"for players behind strict routers)", net_hostport, net_hostport);
	else if (state == NET_PORTCHECK_OFF && !Cvar_VariableValue ("vr_mp_room"))
		q_snprintf (room_status.text, sizeof (room_status.text), "Port %d: not checked (Room Codes are off: turn them on to "
			"check; vr_mp_room 0)", net_hostport);
	else if (state == NET_PORTCHECK_OFF)
		q_snprintf (room_status.text, sizeof (room_status.text), "Port %d: not checked (no room service set: "
			"vr_mp_rendezvous is empty)", net_hostport);
	else if (state == NET_PORTCHECK_NOTFOUND)
		q_snprintf (room_status.text, sizeof (room_status.text), "Port %d: unknown (the room service %s was not found: no "
			"internet, or a wrong vr_mp_rendezvous)", net_hostport, service);
	else if (state == NET_PORTCHECK_NOANSWER)
		q_snprintf (room_status.text, sizeof (room_status.text), "Port %d: unknown (the room service %s does not answer: "
			"try again later)", net_hostport, service);
	else
		q_snprintf (room_status.text, sizeof (room_status.text), "Port %d: %s", net_hostport,
			state == NET_PORTCHECK_WAITING ? "checking..."
			: state == NET_PORTCHECK_REACHABLE ? "reachable"
			: "unknown (the room service is too old to check)");
	return room_status.text;
}
