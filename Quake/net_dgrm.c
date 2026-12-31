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

// QVR BEGIN: includes (the includes rounds: quakedef.h split; DgrmRandom's system random source)
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "net.h"
#include "cmd.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "host_local.h"
#include "filelist.h"
#include "q_sdl.h"
#include "q_stdinc.h"
#include "arch_def.h"
#include "net_sys.h"
#include "net_defs.h"
#include "net_dgrm.h"
#include "vr/vr_api_core.h"
#include "vr/vr_api_host.h"
#include "cvar_type.h"
#include "q_ctype.h" // QVR: (B23) room codes

#if defined(_WIN32)
#pragma comment (lib, "advapi32.lib")
unsigned char __stdcall SystemFunction036 (void *buffer, unsigned long length); // (RtlGenRandom: no header declares it)
#elif !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) && !defined(__NetBSD__)
#include <unistd.h> // (getentropy)
#endif
// QVR END

// This is enables a simple IP banning mechanism
#define BAN_TEST

// these two macros are to make the code more readable
#define sfunc	net_landrivers[sock->landriver]
#define dfunc	net_landrivers[net_landriverlevel]

static int net_landriverlevel;

/* statistic counters */
static int packetsSent = 0;
static int packetsReSent = 0;
static int packetsTimedReSent = 0; // QVR: windows resent at their timeout (B12b)
static int packetsFastReSent = 0; // QVR: ... at acks of later chunks (B12b)
static int packetsReceived = 0;
static int receivedDuplicateCount = 0;
static int shortPacketCount = 0;
static int droppedDatagrams;

static struct
{
	unsigned int	length;
	unsigned int	sequence;
	byte	data[MAX_DATAGRAM];
} packetBuffer;

static int myDriverLevel;

// QVR BEGIN: report progress synchronously to the initiator
static void ConnectProgress (const net_connect_t *request)
{
	if (request->progress)
		request->progress ();
}
// QVR END

#include "net_room_status.h" // QVR: read-only local room status
#include "vr/iw/net_dgrm_rooms.c" // QVR: the random source, the shared server socket and its queues, the room service and the NAT simulator (DgrmRandom, ReadShared, Room*, NatShim) (moved out as it was)

static char *StrAddr (struct qsockaddr *addr)
{
	static char buf[34];
	byte *p = (byte *)addr;
	int n;

	for (n = 0; n < 16; n++)
		sprintf (buf + n * 2, "%02x", *p++);
	return buf;
}


#ifdef BAN_TEST

static struct in_addr	banAddr;
static struct in_addr	banMask;

static void NET_Ban_f (void)
{
	char	addrStr [32];
	char	maskStr [32];
	// QVR BEGIN: (review S1) the console's only: a guest's `ban` is refused before it gets here (cmd.c, B28); was: src_command or SV_ClientPrintf
	void	(*print_fn)(const char *fmt, ...) FUNCP_PRINTF(1,2) = Con_Printf;

	if (!sv.active)
	{
		Cmd_ForwardToServer ();
		return;
	}
	// QVR END

	switch (Cmd_Argc ())
	{
	case 1:
		if (banAddr.s_addr != INADDR_ANY)
		{
			Q_strcpy(addrStr, inet_ntoa(banAddr));
			Q_strcpy(maskStr, inet_ntoa(banMask));
			print_fn("Banning %s [%s]\n", addrStr, maskStr);
		}
		else
			print_fn("Banning not active\n");
		break;

	case 2:
		if (q_strcasecmp(Cmd_Argv(1), "off") == 0)
			banAddr.s_addr = INADDR_ANY;
		else
			banAddr.s_addr = inet_addr(Cmd_Argv(1));
		banMask.s_addr = INADDR_NONE;
		break;

	case 3:
		banAddr.s_addr = inet_addr(Cmd_Argv(1));
		banMask.s_addr = inet_addr(Cmd_Argv(2));
		break;

	default:
		print_fn("BAN ip_address [mask]\n");
		break;
	}
}
#endif	// BAN_TEST


// QVR BEGIN: (B2, B12b, B13) reliable messages in chunks, a window of them in flight, selective acks, resend timeouts
// QVR: a reliable message goes out in chunks of at most DGRM_RELIABLE_CHUNK bytes (each its own UDP datagram, small
// enough never to be IP-fragmented: NetQuake sent up to MAX_DATAGRAM, 64000 B, one lost fragment losing it all and some
// routers dropping fragments), with up to DGRM_RELIABLE_WINDOW chunks in flight (NetQuake waited for each chunk's ack: a
// round trip a chunk) (docs/vr-port/MP_PLAN.md, B2).
//
// Selective acks (B13): NetQuake's receiver acked every data packet but took only the next one in order, so the ack of
// a chunk it dropped (one that overtook a late one) read as delivered once the late one's ack came first: under
// reordering the sender called a message done that the receiver never completed, and the connection stalled (a join
// through 30 ms of jitter: signon keepalives only). A Quake VR receiver now holds the chunks that come before their
// turn (a window's worth: every chunk in flight fits) and acks a chunk only once it has it; the sender marks each chunk
// acked, moves on past the ones acked in order and resends only the ones not acked. A peer that is not Quake VR (no
// network version in its connect request or accept reply) still acks the chunks it drops: it gets a window of one
// chunk, NetQuake's stop and wait, where an ack is always for the chunk in flight.
//
// Resends (B12b): NetQuake's timeout was a fixed second. It is now twice the chunks' smoothed round trip (Karn's: a
// resent chunk's ack not measured) plus DGRM_RESEND_MARGIN, at least DGRM_RESEND_LEAST, doubling with each timeout in a
// row (a peer not reading, a map loading: never more often than NetQuake's backstop allows) up to DGRM_RESEND_MOST. And
// fast: DGRM_FAST_ACKS acks of later chunks (the receiver has them, so one before was lost) send the chunks not acked
// before them again at once, once until the next ack in order.
// (review 2026-11-18, finding 12) Past two timeouts in a row the peer is not reading (a map loading, a game gone without a
// word): the timeout goes on doubling past DGRM_RESEND_MOST to DGRM_RESEND_STALLED, so it is not sent the whole window
// (up to 16 x 1208 B) every second for net_messagetimeout's 300 s.
#define DGRM_RELIABLE_CHUNK		NET_RELIABLE_CHUNK
#define DGRM_RELIABLE_WINDOW	NET_RELIABLE_WINDOW
#define DGRM_RESEND_LEAST		0.15
#define DGRM_RESEND_MOST		1.0
#define DGRM_RESEND_STALLED		4.0
#define DGRM_RESEND_MARGIN		0.05
#define DGRM_FAST_ACKS			2

// QVR: (review 2026-11-18, finding 2) NetQuake's sequences started at 0 and its unreliable test was an unsigned "less
// than" with no bound: anyone who knew a player's address (CCREP_PLAYER_INFO gave it) could send one datagram in his
// name with a sequence far ahead, and every later real one read as stale (frozen), or inject a reliable chunk at the
// next sequence (a stufftext). Each side now draws its own channels' first sequences at random (the client's in its
// CCREQ_CONNECT, the server's in its CCREP_ACCEPT, network version 39: no header byte added), the sequences wrap, and
// an unreliable datagram is taken only within a window around the next one expected: DGRM_UNRELIABLE_AHEAD ahead (a
// second of 72 Hz datagrams lost in a row is 72), DGRM_UNRELIABLE_BEHIND behind for a connection that reads overtaken
// ones (qvrAcceptStale: the server's of a client's moves). One outside it is dropped, unless nothing in the window came
// for DGRM_RESYNC_SILENCE (a link back after a long cut: the peer's sequence went on): then it is the next one. A guess
// lands in the window once in 2^22, and freezes the link for at most DGRM_RESYNC_SILENCE.
#define DGRM_UNRELIABLE_AHEAD	1024
#define DGRM_UNRELIABLE_BEHIND	256
#define DGRM_RESYNC_SILENCE		3.0
static int	outOfWindow;	// unreliable datagrams dropped outside the window (net_stats)

static unsigned int ReliableChunks (const qsocket_t *sock)
{
	return ((unsigned int) sock->sendMessageLength + DGRM_RELIABLE_CHUNK - 1) / DGRM_RELIABLE_CHUNK;
}

// the chunks in flight at most: a Quake VR peer's window, else NetQuake's one (selective acks, above); (mpfix A1) one
// until the peer has acked a chunk (a server's new client: no more sent to an address not shown to take replies)
static unsigned int ReliableWindow (const qsocket_t *sock)
{
	return sock->qvrNetVersion && sock->qvrHeard ? DGRM_RELIABLE_WINDOW : 1;
}

// the chunk with this sequence (sendChunkBase is the first's)
static int SendReliableChunk (qsocket_t *sock, unsigned int sequence)
{
	unsigned int	offset = (sequence - sock->sendChunkBase) * DGRM_RELIABLE_CHUNK;
	unsigned int	dataLen = q_min ((unsigned int) DGRM_RELIABLE_CHUNK, (unsigned int) sock->sendMessageLength - offset);
	unsigned int	eom = (offset + dataLen >= (unsigned int) sock->sendMessageLength) ? NETFLAG_EOM : 0;
	unsigned int	packetLen = NET_HEADERSIZE + dataLen;

	packetBuffer.length = BigLong(packetLen | (NETFLAG_DATA | eom));
	packetBuffer.sequence = BigLong(sequence);
	Q_memcpy (packetBuffer.data, sock->sendMessage + offset, dataLen);

	if (sfunc.Write (sock->socket, (byte *)&packetBuffer, packetLen, &sock->addr) == -1)
		return -1;

	sock->qvrBytesOut += packetLen; // QVR: (B13) the net HUD's
	if (sequence != sock->sendSequence)
		sock->qvrResent++;
	sock->lastSendTime = net_time;
	sock->chunkResent[sequence % DGRM_RELIABLE_WINDOW] = sequence != sock->sendSequence; // (a first send: the newest)
	sock->chunkSentTime[sequence % DGRM_RELIABLE_WINDOW] = net_time;
	return 1;
}

// the resend timeout (B12b: above)
static double ResendTimeout (const qsocket_t *sock)
{
	double	t;

	// (nothing measured yet: NetQuake's second)
	t = sock->reliableRtt <= 0 ? DGRM_RESEND_MOST : q_max (DGRM_RESEND_LEAST, 2 * sock->reliableRtt + DGRM_RESEND_MARGIN);
	t *= (double) (1 << q_min (sock->resendBackoff, 6));
	if (sock->resendBackoff < 2)
		return q_min (t, DGRM_RESEND_MOST);
	// (two timed resends unanswered: 2 s, then 4 s at most -- finding 12)
	return q_min (t, q_min (DGRM_RESEND_STALLED, DGRM_RESEND_MOST * (double) (1 << q_min (sock->resendBackoff - 1, 6))));
}

// the chunks not sent yet that the window has room for
static int SendMessageNext (qsocket_t *sock)
{
	unsigned int	end = sock->sendChunkBase + ReliableChunks (sock);

	sock->sendNext = false;
	if (sock->canSend)
		return 1; // (all of it acked: nothing in flight)
	while ((int) (end - sock->sendSequence) > 0 && sock->sendSequence - sock->ackSequence < ReliableWindow (sock))
	{
		if (SendReliableChunk (sock, sock->sendSequence) == -1)
			return -1;
		sock->sendSequence++;
		packetsSent++;
	}
	return 1;
}

// the chunks in flight before `upTo` not acked yet, again (B13: the receiver holds the ones acked)
static int ReSendMessage (qsocket_t *sock, unsigned int upTo)
{
	unsigned int	sequence;

	sock->sendNext = false;
	for (sequence = sock->ackSequence; sequence != upTo; sequence++)
	{
		if (sock->chunkAcked[sequence % DGRM_RELIABLE_WINDOW])
			continue;
		if (SendReliableChunk (sock, sequence) == -1)
			return -1;
		packetsReSent++;
	}
	return 1;
}



int Datagram_SendMessage (qsocket_t *sock, sizebuf_t *data)
{
#ifdef DEBUG
	if (data->cursize == 0)
		Sys_Error("Datagram_SendMessage: zero length message");

	if (data->cursize > NET_MAXMESSAGE)
		Sys_Error("Datagram_SendMessage: message too big: %u", data->cursize);

	if (sock->canSend == false)
		Sys_Error("SendMessage: called with canSend == false");
#endif

	Q_memcpy(sock->sendMessage, data->data, data->cursize);
	sock->sendMessageLength = data->cursize;
	sock->sendChunkBase = sock->sendSequence; // QVR: (== ackSequence: the last message all acked)
	sock->canSend = false;

	return SendMessageNext (sock); // QVR: its first chunks, as many as the window takes
}
// QVR END


qboolean Datagram_CanSendMessage (qsocket_t *sock)
{
	if (sock->sendNext)
		SendMessageNext (sock);

	return sock->canSend;
}


qboolean Datagram_CanSendUnreliableMessage (qsocket_t *sock)
{
	return true;
}


int Datagram_SendUnreliableMessage (qsocket_t *sock, sizebuf_t *data)
{
	int	packetLen;

#ifdef DEBUG
	if (data->cursize == 0)
		Sys_Error("Datagram_SendUnreliableMessage: zero length message");

	if (data->cursize > MAX_DATAGRAM)
		Sys_Error("Datagram_SendUnreliableMessage: message too big: %u", data->cursize);
#endif

	packetLen = NET_HEADERSIZE + data->cursize;

	packetBuffer.length = BigLong(packetLen | NETFLAG_UNRELIABLE);
	packetBuffer.sequence = BigLong(sock->unreliableSendSequence++);
	Q_memcpy (packetBuffer.data, data->data, data->cursize);

	if (sfunc.Write (sock->socket, (byte *)&packetBuffer, packetLen, &sock->addr) == -1)
		return -1;

	sock->qvrBytesOut += packetLen; // QVR: (B13) the net HUD's
	packetsSent++;
	return 1;
}


#include "vr/iw/net_dgrm_chunks.c" // QVR: the received reliable chunks taken in order or held, and their acks (TakeChunk, TakeHeldChunks, SendAck; B13 selective acks) (moved out as it was)

// QVR BEGIN: (B12b, B13, B20, B23) the chunk window and selective acks, the unreliable window, the shared socket's queue
int	Datagram_GetMessage (qsocket_t *sock)
{
	unsigned int	length;
	unsigned int	flags;
	int				ret = 0;
	struct qsockaddr readaddr;
	unsigned int	sequence;
	unsigned int	count;
	unsigned int	received;
	unsigned int	slot;

	if (!sock->canSend)
		if ((net_time - sock->lastSendTime) > ResendTimeout (sock)) // QVR: (B12b; NetQuake's: a second)
		{
			ReSendMessage (sock, sock->sendSequence);
			sock->resendBackoff++;
			packetsTimedReSent++;
		}

	// QVR: (B13) chunks held behind a message that was whole on the last read
	ret = TakeHeldChunks (sock);
	if (ret)
		return ret;

	while (1)
	{
		length = (unsigned int) ReadDatagram (sock, &readaddr); // QVR: (B23) a server's client's from his queue

	//	if ((rand() & 255) > 220)
	//		continue;

		if (length == 0)
			break;

		if (length == (unsigned int)-1)
		{
			Con_Printf("Read error\n");
			return -1;
		}

		// QVR: (B23) a room's host's punches still coming after the join, the room service's answer to a JOIN sent again
		// (net_dgrm.c's room codes): not game datagrams
		if (IsRoomPacket ((const byte *)&packetBuffer, (int) length))
			continue;

		if (sfunc.AddrCompare(&readaddr, &sock->addr) != 0)
		{
			Con_Printf("Forged packet received\n");
			Con_Printf("Expected: %s\n", StrAddr (&sock->addr));
			Con_Printf("Received: %s\n", StrAddr (&readaddr));
			continue;
		}

		if (length < NET_HEADERSIZE)
		{
			shortPacketCount++;
			continue;
		}

		received = length;
		length = BigLong(packetBuffer.length);
		flags = length & (~NETFLAG_LENGTH_MASK);
		length &= NETFLAG_LENGTH_MASK;

		if (flags & NETFLAG_CTL)
			continue;

		// QVR: the header's length is the peer's word: never less than a header (the data's length below would be
		// negative: a copy of 4 GB) nor more than what came (the last datagram's bytes read as this one's)
		if (length < NET_HEADERSIZE || length > received)
		{
			shortPacketCount++;
			continue;
		}

		sequence = BigLong(packetBuffer.sequence);
		packetsReceived++;
		sock->qvrBytesIn += length; // QVR: (B13) the net HUD's

		if (flags & NETFLAG_UNRELIABLE)
		{
			// QVR: (review finding 2) a window around the next one expected (above); sequences wrap
			int ahead = (int) (sequence - sock->unreliableReceiveSequence);
			if ((ahead >= DGRM_UNRELIABLE_AHEAD || ahead < -DGRM_UNRELIABLE_BEHIND) &&
				net_time - sock->qvrUnreliableTime <= DGRM_RESYNC_SILENCE)
			{
				outOfWindow++;
				Con_DPrintf("An unreliable datagram outside the window (%d)\n", ahead);
				continue;
			}
			if (ahead < 0 && ahead >= -DGRM_UNRELIABLE_BEHIND)
			{
				// QVR: (mpjitter) a client's (2): each once (a duplicate dropped), at most 64 behind (qvrUnreliableSeen):
				// the one-shot events in it are still played (CL_ParseServerMessage), its state is not
				const int behind = -ahead - 1;
				const qboolean once = sock->qvrAcceptStale == 2 && behind < 64 &&
					!(sock->qvrUnreliableSeen & (1ull << behind));
				if (once)
					sock->qvrUnreliableSeen |= 1ull << behind;
				if (sock->qvrAcceptStale == 1 || once)
				{
					// QVR: (B20) read all the same, marked (a remote client's moves at the server: a jittery link
					// reorders them past their repeats, and each is idempotent by its number)
					sock->qvrStaleRead++;
					length -= NET_HEADERSIZE;
					SZ_Clear (&net_message);
					SZ_Write (&net_message, packetBuffer.data, length);
					net_stalemessage = true;
					ret = 2;
					break;
				}
				// QVR: (B13) skipped, the reading goes on (NetQuake stopped reading for the frame at one: under
				// reordering the acks and chunks behind it waited a frame each)
				Con_DPrintf("Got a stale datagram\n");
				continue;
			}
			if (ahead > 0 && ahead < DGRM_UNRELIABLE_AHEAD)
			{
				count = (unsigned int) ahead;
				droppedDatagrams += count;
				sock->qvrUnreliableSkipped += count; // QVR: (B13) the net HUD's loss
				Con_DPrintf("Dropped %u datagram(s)\n", count);
			}
			// QVR: (mpjitter) the ones read behind the next one expected, moved along (a resync's: only this one)
			sock->qvrUnreliableSeen = ahead >= 0 && ahead < 63 ? (sock->qvrUnreliableSeen << (ahead + 1)) | 1 : 1;
			sock->unreliableReceiveSequence = sequence + 1;
			sock->qvrUnreliableTime = net_time; // QVR: (review finding 2)
			sock->qvrUnreliableRead++;

			length -= NET_HEADERSIZE;

			SZ_Clear (&net_message);
			SZ_Write (&net_message, packetBuffer.data, length);

			ret = 2;
			break;
		}

		if (flags & NETFLAG_ACK)
		{
			// QVR: (B13) a chunk in flight not acked yet: the receiver has it (selective acks, above)
			slot = sequence % DGRM_RELIABLE_WINDOW;
			if ((int) (sequence - sock->ackSequence) < 0 || (int) (sequence - sock->sendSequence) >= 0 ||
				sock->chunkAcked[slot])
			{
				Con_DPrintf("Stale ACK received\n");
				continue;
			}
			sock->chunkAcked[slot] = true;
			sock->qvrHeard = true; // QVR: (mpfix A1) (a chunk's random sequence acked: the address takes replies)
			if (!sock->chunkResent[slot]) // QVR: (B12b) its round trip (Karn's: a first send's)
			{
				double rtt = net_time - sock->chunkSentTime[slot];
				sock->reliableRtt = sock->reliableRtt > 0 ? 0.875 * sock->reliableRtt + 0.125 * rtt : rtt;
			}
			if (sequence != sock->ackSequence)
			{
				// QVR: (B12b) a later chunk's: one before it was lost (or is late): enough of them, the ones before it
				// not acked again at once (once until the next in order)
				if (++sock->aheadAcks >= DGRM_FAST_ACKS && !sock->fastResent)
				{
					ReSendMessage (sock, sequence);
					sock->fastResent = true;
					packetsFastReSent++;
				}
				continue;
			}
			while (sock->ackSequence != sock->sendSequence && sock->chunkAcked[sock->ackSequence % DGRM_RELIABLE_WINDOW])
			{
				sock->chunkAcked[sock->ackSequence % DGRM_RELIABLE_WINDOW] = false;
				sock->ackSequence++;
			}
			sock->aheadAcks = 0;
			sock->resendBackoff = 0;
			sock->fastResent = false;
			if (sock->ackSequence - sock->sendChunkBase >= ReliableChunks (sock))
			{
				sock->sendMessageLength = 0;
				sock->canSend = true;
				sock->sendNext = false;
			}
			else
				sock->sendNext = true; // the window's room: the next chunks (after this read)
			continue;
		}

		if (flags & NETFLAG_DATA)
		{
			length -= NET_HEADERSIZE;

			if ((int) (sequence - sock->receiveSequence) < 0)
			{
				SendAck (sock, sequence, &readaddr); // (taken: its ack was lost, or is late)
				receivedDuplicateCount++;
				continue;
			}
			if (sequence != sock->receiveSequence)
			{
				// QVR: (B13) a chunk before its turn: held, and acked only then (selective acks, above); a peer that is
				// not Quake VR: NetQuake's (acked, dropped)
				slot = sequence % DGRM_RELIABLE_WINDOW;
				if (!sock->qvrNetVersion)
					SendAck (sock, sequence, &readaddr);
				else if (sequence - sock->receiveSequence < DGRM_RELIABLE_WINDOW && length > 0 && length <= DGRM_RELIABLE_CHUNK)
				{
					if (sock->heldLength[slot] <= 0)
					{
						Q_memcpy (sock->held[slot], packetBuffer.data, length);
						sock->heldLength[slot] = (int) length;
						sock->heldEom[slot] = (flags & NETFLAG_EOM) != 0;
					}
					SendAck (sock, sequence, &readaddr);
				}
				receivedDuplicateCount++;
				continue;
			}

			SendAck (sock, sequence, &readaddr);
			ret = TakeChunk (sock, packetBuffer.data, length, (flags & NETFLAG_EOM) != 0);
			if (!ret)
				ret = TakeHeldChunks (sock);
			if (ret)
				break;
			continue;
		}
	}

	if (sock->sendNext)
		SendMessageNext (sock);

	return ret;
}
// QVR END


static void PrintStats(qsocket_t *s)
{
	Con_Printf("canSend = %4u   \n", s->canSend);
	Con_Printf("sendSeq = %4u   ", s->sendSequence);
	Con_Printf("recvSeq = %4u   \n", s->receiveSequence);
	Con_Printf("\n");
}

static void NET_Stats_f (void)
{
	qsocket_t	*s;

	if (Cmd_Argc () == 1)
	{
		Con_Printf("unreliable messages sent   = %i\n", unreliableMessagesSent);
		Con_Printf("unreliable messages recv   = %i\n", unreliableMessagesReceived);
		Con_Printf("reliable messages sent     = %i\n", messagesSent);
		Con_Printf("reliable messages received = %i\n", messagesReceived);
		Con_Printf("packetsSent                = %i\n", packetsSent);
		Con_Printf("packetsReSent              = %i\n", packetsReSent);
		Con_Printf("windows resent: timeout    = %i\n", packetsTimedReSent); // QVR (B12b)
		Con_Printf("windows resent: fast       = %i\n", packetsFastReSent);
		Con_Printf("packetsReceived            = %i\n", packetsReceived);
		Con_Printf("receivedDuplicateCount     = %i\n", receivedDuplicateCount);
		Con_Printf("shortPacketCount           = %i\n", shortPacketCount);
		Con_Printf("droppedDatagrams           = %i\n", droppedDatagrams);
		// QVR BEGIN: (B23, review O1) the shared socket's counts
		Con_Printf("server queue drops         = %i\n", sharedQueueDrops); // QVR (B23)
		Con_Printf("server socket reads        = %i\n", sharedReads); // QVR (review O1)
		Con_Printf("server queue nodes         = %i live, %i peak, %i small used, %i large made, %i large kept\n",
			packetPool.live, packetPool.peak, packetPool.used, packetPool.largeAllocs, packetPool.largeKept);
		Con_Printf("out of window              = %i\n", outOfWindow); // QVR (review 2026-11-18, finding 2)
		// QVR END
	}
	else if (Q_strcmp(Cmd_Argv(1), "*") == 0)
	{
		for (s = net_activeSockets; s; s = s->next)
			PrintStats(s);
		for (s = net_freeSockets; s; s = s->next)
			PrintStats(s);
	}
	else
	{
		for (s = net_activeSockets; s; s = s->next)
		{
			if (q_strcasecmp(Cmd_Argv(1), s->address) == 0)
				break;
		}

		if (s == NULL)
		{
			for (s = net_freeSockets; s; s = s->next)
			{
				if (q_strcasecmp(Cmd_Argv(1), s->address) == 0)
					break;
			}
		}

		if (s == NULL)
			return;

		PrintStats(s);
	}
}


// recognize ip:port (based on ProQuake)
// QVR BEGIN: (review A8) the port goes to *port (0: none given) for that one address (GetAddrWithPort), no longer into
// net_hostport for the rest of the session (a favourite without a port was then asked at the last one joined)
static char	strip_port_noport[MAX_QPATH]; /* array size as in Host_Connect_f() */ // seat-shared: an address parse's scratch
static const char *Strip_Port (const char *host, int *port)
{
	char		*p;
	int		given;

	*port = 0;
	if (!host || !*host)
		return host;
	q_strlcpy (strip_port_noport, host, sizeof(strip_port_noport));
	if ((p = Q_strrchr(strip_port_noport, ':')) == NULL)
		return host;
	*p++ = '\0';
	given = Q_atoi (p);
	if (given > 0 && given < 65536)
		*port = given;
	return strip_port_noport;
}

// QVR: (review A8) the address of `host` (no port in it), at `port` when one was given (Strip_Port), else the default
static int GetAddrWithPort (const char *host, int port, struct qsockaddr *addr)
{
	if (dfunc.GetAddrFromName (host, addr) == -1)
		return -1;
	if (port > 0)
		dfunc.SetSocketPort (addr, port);
	return 0;
}
// QVR END


static qboolean testInProgress = false;
static int		testPollCount;
static int		testDriver;
static sys_socket_t	testSocket;

static void Test_Poll (void *);
static PollProcedure	testPollProcedure = {NULL, 0.0, Test_Poll};

static void Test_Poll (void *unused)
{
	struct qsockaddr clientaddr;
	int		control;
	int		len;
	char	name[32];
	char	address[64];
	int		colors;
	int		frags;
	int		connectTime;

	net_landriverlevel = testDriver;

	while (1)
	{
		len = dfunc.Read (testSocket, net_message.data, net_message.maxsize, &clientaddr);
		if (len < (int) sizeof(int))
			break;

		net_message.cursize = len;

		MSG_BeginReading ();
		control = BigLong(*((int *)net_message.data));
		MSG_ReadLong();
		if (control == -1)
			break;
		if ((control & (~NETFLAG_LENGTH_MASK)) != (int)NETFLAG_CTL)
			break;
		if ((control & NETFLAG_LENGTH_MASK) != len)
			break;

		if (MSG_ReadByte() != CCREP_PLAYER_INFO)
			break; // QVR: was Sys_Error (any host's datagram closed the program)

		MSG_ReadByte(); /* playerNumber */
		q_strlcpy(name, MSG_ReadString(), sizeof(name)); // QVR: bounded (a remote server's: up to 2047 characters)
		colors = MSG_ReadLong();
		frags = MSG_ReadLong();
		connectTime = MSG_ReadLong();
		q_strlcpy(address, MSG_ReadString(), sizeof(address)); // QVR: bounded

		Con_Printf("%s\n  frags:%3i  colors:%d %d  time:%d\n  %s\n", name, frags, colors >> 4, colors & 0x0f, connectTime / 60, address);
	}

	testPollCount--;
	if (testPollCount)
	{
		SchedulePollProcedure(&testPollProcedure, 0.1);
	}
	else
	{
		dfunc.Close_Socket(testSocket);
		testInProgress = false;
	}
}

static void Test_f (void)
{
	const char	*host;
	int		n;
	int		maxusers = MAX_SCOREBOARD;
	int		port; // QVR: (review A8) Strip_Port's port
	struct qsockaddr sendaddr;

	if (testInProgress)
		return;

	host = Strip_Port (Cmd_Argv(1), &port); // QVR: (review A8)

	if (host && hostCacheCount)
	{
		for (n = 0; n < hostCacheCount; n++)
		{
			if (q_strcasecmp (host, hostcache[n].name) == 0)
			{
				if (hostcache[n].driver != myDriverLevel)
					continue;
				net_landriverlevel = hostcache[n].ldriver;
				maxusers = hostcache[n].maxusers;
				Q_memcpy(&sendaddr, &hostcache[n].addr, sizeof(struct qsockaddr));
				break;
			}
		}

		if (n < hostCacheCount)
			goto JustDoIt;
	}

	for (net_landriverlevel = 0; net_landriverlevel < net_numlandrivers; net_landriverlevel++)
	{
		if (!net_landrivers[net_landriverlevel].initialized)
			continue;

		// see if we can resolve the host name
		if (GetAddrWithPort(host, port, &sendaddr) != -1) // QVR: (review A8) was GetAddrFromName with net_hostport
			break;
	}

	if (net_landriverlevel == net_numlandrivers)
	{
		Con_Printf("Could not resolve %s\n", host);
		return;
	}

JustDoIt:
	testSocket = dfunc.Open_Socket(0);
	if (testSocket == INVALID_SOCKET)
		return;

	testInProgress = true;
	testPollCount = 20;
	testDriver = net_landriverlevel;

	for (n = 0; n < maxusers; n++)
	{
		SZ_Clear(&net_message);
		// save space for the header, filled in later
		MSG_WriteLong(&net_message, 0);
		MSG_WriteByte(&net_message, CCREQ_PLAYER_INFO);
		MSG_WriteByte(&net_message, n);
		*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
		dfunc.Write (testSocket, net_message.data, net_message.cursize, &sendaddr);
	}
	SZ_Clear(&net_message);
	SchedulePollProcedure(&testPollProcedure, 0.1);
}


static qboolean test2InProgress = false;
static int		test2Driver;
static sys_socket_t	test2Socket;

static void Test2_Poll (void *);
static PollProcedure	test2PollProcedure = {NULL, 0.0, Test2_Poll};

static void Test2_Poll (void *unused)
{
	struct qsockaddr clientaddr;
	int		control;
	int		len;
	char	name[256];
	char	value[256];

	net_landriverlevel = test2Driver;
	name[0] = 0;

	len = dfunc.Read (test2Socket, net_message.data, net_message.maxsize, &clientaddr);
	if (len < (int) sizeof(int))
		goto Reschedule;

	net_message.cursize = len;

	MSG_BeginReading ();
	control = BigLong(*((int *)net_message.data));
	MSG_ReadLong();
	if (control == -1)
		goto Error;
	if ((control & (~NETFLAG_LENGTH_MASK)) != (int)NETFLAG_CTL)
		goto Error;
	if ((control & NETFLAG_LENGTH_MASK) != len)
		goto Error;

	if (MSG_ReadByte() != CCREP_RULE_INFO)
		goto Error;

	q_strlcpy(name, MSG_ReadString(), sizeof(name)); // QVR: bounded (a remote server's)
	if (name[0] == 0)
		goto Done;
	q_strlcpy(value, MSG_ReadString(), sizeof(value)); // QVR: bounded

	Con_Printf("%-16.16s  %-16.16s\n", name, value);

	SZ_Clear(&net_message);
	// save space for the header, filled in later
	MSG_WriteLong(&net_message, 0);
	MSG_WriteByte(&net_message, CCREQ_RULE_INFO);
	MSG_WriteString(&net_message, name);
	*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
	dfunc.Write (test2Socket, net_message.data, net_message.cursize, &clientaddr);
	SZ_Clear(&net_message);

Reschedule:
	SchedulePollProcedure(&test2PollProcedure, 0.05);
	return;

Error:
	Con_Printf("Unexpected response to Rule Info request\n");
Done:
	dfunc.Close_Socket(test2Socket);
	test2InProgress = false;
	return;
}

static void Test2_f (void)
{
	const char	*host;
	int		n;
	int		port; // QVR: (review A8) Strip_Port's port
	struct qsockaddr sendaddr;

	if (test2InProgress)
		return;

	host = Strip_Port (Cmd_Argv(1), &port); // QVR: (review A8)

	if (host && hostCacheCount)
	{
		for (n = 0; n < hostCacheCount; n++)
		{
			if (q_strcasecmp (host, hostcache[n].name) == 0)
			{
				if (hostcache[n].driver != myDriverLevel)
					continue;
				net_landriverlevel = hostcache[n].ldriver;
				Q_memcpy(&sendaddr, &hostcache[n].addr, sizeof(struct qsockaddr));
				break;
			}
		}

		if (n < hostCacheCount)
			goto JustDoIt;
	}

	for (net_landriverlevel = 0; net_landriverlevel < net_numlandrivers; net_landriverlevel++)
	{
		if (!net_landrivers[net_landriverlevel].initialized)
			continue;

		// see if we can resolve the host name
		if (GetAddrWithPort(host, port, &sendaddr) != -1) // QVR: (review A8) was GetAddrFromName with net_hostport
			break;
	}

	if (net_landriverlevel == net_numlandrivers)
	{
		Con_Printf("Could not resolve %s\n", host);
		return;
	}

JustDoIt:
	test2Socket = dfunc.Open_Socket(0);
	if (test2Socket == INVALID_SOCKET)
		return;

	test2InProgress = true;
	test2Driver = net_landriverlevel;

	SZ_Clear(&net_message);
	// save space for the header, filled in later
	MSG_WriteLong(&net_message, 0);
	MSG_WriteByte(&net_message, CCREQ_RULE_INFO);
	MSG_WriteString(&net_message, "");
	*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
	dfunc.Write (test2Socket, net_message.data, net_message.cursize, &sendaddr);
	SZ_Clear(&net_message);
	SchedulePollProcedure(&test2PollProcedure, 0.05);
}


static void CtlBudget_f (void); // QVR: (review A10)

int Datagram_Init (void)
{
	int	i, num_inited;
	sys_socket_t	csock;

#ifdef BAN_TEST
	banAddr.s_addr = INADDR_ANY;
	banMask.s_addr = INADDR_NONE;
#endif
	myDriverLevel = net_driverlevel;
	NET_BindRoomStatus (room.code, room.service, &room.probeState); // QVR: stable storage in the datagram driver

	Cmd_AddCommand ("net_stats", NET_Stats_f);
	Cmd_AddCommand ("vr_mp_roomcode", NET_RoomCode_f); // QVR: (B23) this host's room code ("vr_mp_roomcode copy": copied)
	VR_NetLookupInit (); // QVR: (review finding 6) net_lookups

	if (safemode || COM_CheckParm("-nolan"))
		return -1;

	NatShim (); // QVR: (B23, tests)
	num_inited = 0;
	for (i = 0; i < net_numlandrivers; i++)
	{
		csock = net_landrivers[i].Init ();
		if (csock == INVALID_SOCKET)
			continue;
		net_landrivers[i].initialized = true;
		net_landrivers[i].controlSock = csock;
		num_inited++;
	}

	if (num_inited == 0)
		return -1;

#ifdef BAN_TEST
	Cmd_AddCommand ("ban", NET_Ban_f);
#endif
	Cmd_AddCommand ("test", Test_f);
	Cmd_AddCommand ("test2", Test2_f);
	Cmd_AddCommand ("vr_net_ctlbudget", CtlBudget_f); // QVR: (review A10)

	return 0;
}


void Datagram_Shutdown (void)
{
	int i;

	VR_NetLookupShutdown (); // QVR: (review finding 6) a lookup under way waited for

//
// shutdown the lan drivers
//
	for (i = 0; i < net_numlandrivers; i++)
	{
		if (net_landrivers[i].initialized)
		{
			net_landrivers[i].Shutdown ();
			net_landrivers[i].initialized = false;
		}
	}
}


void Datagram_Close (qsocket_t *sock)
{
	// QVR BEGIN: (B23) the shared listening socket
	if (sock->qvrShared) // QVR: (B23) the server's listening socket: not his to close
		QueueClear (&sock->qvrIn);
	else
		sfunc.Close_Socket(sock->socket);
	// QVR END
}


void Datagram_Listen (qboolean state)
{
	int i;

	// QVR BEGIN: (the port check) a new hosting checked again (his router's forwards may have changed since)
	if (state && !room.listening)
	{
		room.probePort = 0;
		room.probeSent = 0;
		if (room.probeState != NET_PORTCHECK_OFF)
			room.probeState = NET_PORTCHECK_WAITING;
	}
	room.listening = state;
	// QVR END

	for (i = 0; i < net_numlandrivers; i++)
	{
		if (net_landrivers[i].initialized)
			net_landrivers[i].Listen (state);
	}
}


#include "vr/iw/net_dgrm_control.c" // QVR: the connect requests' helpers: client keys, accepts, address cookies (SipHash), the control replies' budget, challenges (moved out as it was)

// QVR BEGIN: (B23) a datagram of the listening socket's that isn't a client's (in net_message: its length `len`, from `from`)
static qsocket_t *_Datagram_ControlRequest (sys_socket_t acceptsock, const struct qsockaddr *from, int len)
{
	struct qsockaddr clientaddr = *from;
	struct qsockaddr newaddr;
	qsocket_t	*sock;
	qsocket_t	*s;
	int			command;
	int			control;
	int			ret;
	int			qvrVersion = 0; // QVR
	char		qvrName[32] = {0}; // QVR: the player's name (a loaded coop game's slot)
	char		qvrKey[24] = {0}; // QVR: (B25) his game's vr_mp_clientkey ("": an older client's request)
	unsigned int	qvrFirstIn = 0; // QVR: (review finding 2) his channels' first sequence ...
	qboolean	qvrSeeded = false; // QVR: ... when he sent it (network version 39)
	unsigned int	qvrCookie = 0; // QVR: (mpfix A1) the cookie this server gave his address (0: none sent)

	if (len < (int) sizeof(int))
		return NULL;
	net_message.cursize = len;

	MSG_BeginReading ();
	control = BigLong(*((int *)net_message.data));
	MSG_ReadLong();
	if (control == -1)
		return NULL;
	if ((control & (~NETFLAG_LENGTH_MASK)) != (int)NETFLAG_CTL)
		return NULL;
	if ((control & NETFLAG_LENGTH_MASK) != len)
		return NULL;

	command = MSG_ReadByte();
	if (command == CCREQ_SERVER_INFO)
	{
		if (Q_strcmp(MSG_ReadString(), "QUAKE") != 0)
			return NULL;

		SZ_Clear(&net_message);
		// save space for the header, filled in later
		MSG_WriteLong(&net_message, 0);
		MSG_WriteByte(&net_message, CCREP_SERVER_INFO);
		dfunc.GetSocketAddr(acceptsock, &newaddr);
		MSG_WriteString(&net_message, dfunc.AddrToString(&newaddr));
		MSG_WriteString(&net_message, hostname.string);
		MSG_WriteString(&net_message, sv.name);
		MSG_WriteByte(&net_message, net_activeconnections);
		MSG_WriteByte(&net_message, svs.maxclients);
		MSG_WriteByte(&net_message, NET_PROTOCOL_VERSION);
		// QVR: (netmismatch) after NetQuake's fields (a client before it reads none of it): "QVR", the Quake VR network
		// version this server takes and its release, the browser's "needs Quake VR 1.2.0-beta7". Only from a server
		// that takes that version only (CCREQ_CONNECT's check below)
		if (sv.active && (sv.protocolflags & PRFL_QUAKEVR))
		{
			MSG_WriteString(&net_message, "QVR");
			MSG_WriteLong(&net_message, QVR_NET_VERSION);
			MSG_WriteString(&net_message, NET_QvrRelease ());
		}
		*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
		ControlReply (acceptsock, &clientaddr); // QVR: (review A10) within its address's budget
		SZ_Clear(&net_message);
		return NULL;
	}

	if (command == CCREQ_PLAYER_INFO)
	{
		int			playerNumber;
		int			activeNumber;
		int			clientNumber;
		client_t	*client;

		playerNumber = MSG_ReadByte();
		activeNumber = -1;

		for (clientNumber = 0, client = svs.clients; clientNumber < svs.maxclients; clientNumber++, client++)
		{
			if (client->active)
			{
				activeNumber++;
				if (activeNumber == playerNumber)
					break;
			}
		}

		if (clientNumber == svs.maxclients)
			return NULL;

		SZ_Clear(&net_message);
		// save space for the header, filled in later
		MSG_WriteLong(&net_message, 0);
		MSG_WriteByte(&net_message, CCREP_PLAYER_INFO);
		MSG_WriteByte(&net_message, playerNumber);
		MSG_WriteString(&net_message, client->name);
		MSG_WriteLong(&net_message, client->colors);
		MSG_WriteLong(&net_message, (int)client->edict->v.frags);
		MSG_WriteLong(&net_message, (int)(net_time - client->netconnection->connecttime));
		// QVR: (review 2026-11-18, finding 2) his port only to an asker on this machine (127.0.0.1: `test`): a
		// stranger had every player's address and port, all a forged request in his name needs
		{
			char	address[NET_NAMELEN];
			char	*colon;
			q_strlcpy(address, client->netconnection->address, sizeof(address));
			if ((clientaddr.qsa_family != AF_INET ||
				((struct sockaddr_in *) &clientaddr)->sin_addr.s_addr != htonl (INADDR_LOOPBACK)) &&
				(colon = strrchr(address, ':')) != NULL)
				*colon = 0;
			MSG_WriteString(&net_message, address);
		}
		*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
		ControlReply (acceptsock, &clientaddr); // QVR: (review A10) within its address's budget
		SZ_Clear(&net_message);

		return NULL;
	}

	if (command == CCREQ_RULE_INFO)
	{
		const char	*prevCvarName;
		cvar_t			*var;

		// find the search start location
		prevCvarName = MSG_ReadString();
		var = Cvar_FindVarAfter (prevCvarName, CVAR_SERVERINFO);

		// send the response
		SZ_Clear(&net_message);
		// save space for the header, filled in later
		MSG_WriteLong(&net_message, 0);
		MSG_WriteByte(&net_message, CCREP_RULE_INFO);
		if (var)
		{
			MSG_WriteString(&net_message, var->name);
			MSG_WriteString(&net_message, var->string);
		}
		*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
		ControlReply (acceptsock, &clientaddr); // QVR: (review A10) within its address's budget
		SZ_Clear(&net_message);

		return NULL;
	}

	if (command != CCREQ_CONNECT)
		return NULL;

	if (Q_strcmp(MSG_ReadString(), "QUAKE") != 0)
		return NULL;

	if (MSG_ReadByte() != NET_PROTOCOL_VERSION)
	{
		SZ_Clear(&net_message);
		// save space for the header, filled in later
		MSG_WriteLong(&net_message, 0);
		MSG_WriteByte(&net_message, CCREP_REJECT);
		MSG_WriteString(&net_message, "Incompatible version.\n");
		*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
		ControlReply (acceptsock, &clientaddr); // QVR: (review A10) within its address's budget
		SZ_Clear(&net_message);
		return NULL;
	}

	// QVR: Quake VR's network version ("QVR" and a long after NetQuake's; vr/vr_api.h): a VR server takes the same only
	{
		char reason[320];
		if (msg_readcount < net_message.cursize && Q_strcmp(MSG_ReadString(), "QVR") == 0)
		{
			qvrVersion = MSG_ReadLong();
			if (msg_readcount < net_message.cursize)
				q_strlcpy(qvrName, MSG_ReadString(), sizeof(qvrName));
			if (msg_readcount < net_message.cursize)
				q_strlcpy(qvrKey, MSG_ReadString(), sizeof(qvrKey));
			if (msg_readcount + 4 <= net_message.cursize)
			{
				qvrFirstIn = (unsigned int) MSG_ReadLong();
				qvrSeeded = true;
			}
			if (msg_readcount + 4 <= net_message.cursize) // QVR: (mpfix A1, network version 40)
				qvrCookie = (unsigned int) MSG_ReadLong();
		}
		reason[0] = 0;
		if (sv.active && (sv.protocolflags & PRFL_QUAKEVR) && qvrVersion != QVR_NET_VERSION)
		{
			// (netmismatch) its release said, what to install: the reason a client shows as it is (a client before it
			// too: its console, its menu's first 31 characters)
			const char *release = NET_QvrRelease ();
			if (qvrVersion == 0)
				q_snprintf(reason, sizeof(reason), "This server runs Quake VR %s (network version %d): join with Quake VR "
					"%s.\n", release, QVR_NET_VERSION, release);
			else if (qvrVersion < QVR_NET_VERSION)
				q_snprintf(reason, sizeof(reason), "This server runs Quake VR %s (network version %d), newer than your game "
					"(network version %d): update to Quake VR %s to join.\n", release, QVR_NET_VERSION, qvrVersion, release);
			else
				q_snprintf(reason, sizeof(reason), "This server runs Quake VR %s (network version %d), older than your game "
					"(network version %d): join with Quake VR %s, or its host updates.\n", release, QVR_NET_VERSION,
					qvrVersion, release);
		}
		if (reason[0])
		{
			Con_Printf("Rejected a connection from %s: %s", dfunc.AddrToString(&clientaddr), reason);
			SZ_Clear(&net_message);
			// save space for the header, filled in later
			MSG_WriteLong(&net_message, 0);
			MSG_WriteByte(&net_message, CCREP_REJECT);
			MSG_WriteString(&net_message, reason);
			*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
			ControlReply (acceptsock, &clientaddr); // QVR: (review A10) within its address's budget
			SZ_Clear(&net_message);
			return NULL;
		}
	}

#ifdef BAN_TEST
	// check for a ban
	if (clientaddr.qsa_family == AF_INET)
	{
		in_addr_t	testAddr;
		testAddr = ((struct sockaddr_in *)&clientaddr)->sin_addr.s_addr;
		if ((testAddr & banMask.s_addr) == banAddr.s_addr)
		{
			SZ_Clear(&net_message);
			// save space for the header, filled in later
			MSG_WriteLong(&net_message, 0);
			MSG_WriteByte(&net_message, CCREP_REJECT);
			MSG_WriteString(&net_message, "You have been banned.\n");
			*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
			ControlReply (acceptsock, &clientaddr); // QVR: (review A10) within its address's budget
			SZ_Clear(&net_message);
			return NULL;
		}
	}
#endif

	// QVR: (mpfix A1) no slot, nor a closed ghost, nor an accept again, but for a request with his address's cookie
	if (!CookieValid (&clientaddr, qvrCookie))
	{
		SendChallenge (acceptsock, &clientaddr);
		return NULL;
	}

	// see if this guy is already connected
	for (s = net_activeSockets; s; s = s->next)
	{
		if (s->driver != net_driverlevel)
			continue;
		ret = dfunc.AddrCompare(&clientaddr, &s->addr);
		// QVR: the same address and port only (ret 0). NetQuake took any client from the same IP (ret 1: another
		// port) as this one back from a crash and closed this one: a second player behind the same router (or a
		// second game on this machine, the multiplayer harness) kicked the first (docs/vr-port/MP_PLAN.md). One back
		// from a crash on a new port leaves his old slot to time out instead -- unless (B15) the request names the same
		// player (his connect request's name) and his old connection has been silent a while (a game in play sends 72
		// moves a second): that is him back, and his old connection is closed as below (his things kept for him by
		// name: vr/vr_coopsave.cpp).
		// (B25) and the same game: his request's key (vr_mp_clientkey) his old connection's. By the name alone, a second
		// game on that address by the same name (the default "player": two players behind one router, the harness's
		// games) closed a live player's connection that a hitch had left silent over 3 s (a busy machine: the suite's
		// joins under load) -- a real player kicked, the newcomer's connection request unanswered.
		if (ret == 1 && qvrName[0] && !Q_strcmp (qvrName, s->qvrName) && qvrKey[0] && !Q_strcmp (qvrKey, s->qvrKey) &&
			net_time - s->lastMessageTime > QVR_GHOST_SILENCE)
		{
			if (!s->qvrClosing)
				Con_Printf ("%s back from %s (his old connection silent %.1f s): the old one closed\n", qvrName,
					dfunc.AddrToString (&clientaddr), net_time - s->lastMessageTime);
			// QVR: (mpfix A2) marked, not freed: a freed qsocket went to the head of the free list while his old slot
			// still held it, and the next request in this call's queue was given the same one (two slots on one
			// qsocket). Its slot drops it at its next read (NET_GetMessage: -1), and a retry then joins.
			s->qvrClosing = true;
			return NULL;
		}
		if (ret == 0)
		{
			// is this a duplicate connection reqeust?
			if (net_time - s->connecttime < 2.0)
			{
				// yes, so send a duplicate reply
				SendAccept (acceptsock, &clientaddr, s);
				return NULL;
			}
			// it's somebody coming back in from a crash/disconnect
			// so close the old qsocket and let their retry get them back in
			// QVR: (review 2026-11-18, finding 2) only once his connection has been silent QVR_GHOST_SILENCE, as for one
			// back on another port above: a UDP source is anyone's to write, so one forged request in a live player's
			// name closed his connection. A game back on the same port retries for 7.5 s: his old connection is closed at
			// a retry once silent, and the next retry joins.
			if (net_time - s->lastMessageTime > QVR_GHOST_SILENCE)
			{
				if (!s->qvrClosing)
					Con_Printf ("%s: a new connection request from a connection silent %.1f s: the old one closed\n",
						dfunc.AddrToString (&clientaddr), net_time - s->lastMessageTime);
				s->qvrClosing = true; // QVR: (mpfix A2) (as above)
			}
			return NULL;
		}
	}

	// allocate a QSocket
	sock = NET_NewQSocket ();
	if (sock == NULL)	// no room; try to let him know
	{
		SZ_Clear(&net_message);
		// save space for the header, filled in later
		MSG_WriteLong(&net_message, 0);
		MSG_WriteByte(&net_message, CCREP_REJECT);
		MSG_WriteString(&net_message, "Server is full.\n");
		*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
		ControlReply (acceptsock, &clientaddr); // QVR: (review A10) within its address's budget
		SZ_Clear(&net_message);
		return NULL;
	}

	// QVR: (B23) no socket of his own: the listening one (net_dgrm.c's ReadShared). The accept still names its port (a
	// NetQuake client switches to it); a Quake VR client of network version 36 or later keeps the address it reached.
	sock->socket = acceptsock;
	sock->qvrShared = true;
	sock->qvrHeard = false; // QVR: (mpfix A1) until he acks a chunk: a window of one, QVR_UNHEARD_TIMEOUT
	sock->landriver = net_landriverlevel;
	sock->addr = clientaddr;
	sock->qvrNetVersion = qvrVersion; // QVR
	q_strlcpy(sock->qvrName, qvrName, sizeof(sock->qvrName)); // QVR
	q_strlcpy(sock->qvrKey, qvrKey, sizeof(sock->qvrKey)); // QVR: (B25)
	Q_strcpy(sock->address, dfunc.AddrToString(&clientaddr));
	if (qvrSeeded) // QVR: (review finding 2) his channels from his first sequence, this server's from its own
	{
		sock->qvrSeeded = true;
		sock->qvrFirstOut = DgrmRandom ();
		sock->receiveSequence = sock->unreliableReceiveSequence = qvrFirstIn;
		sock->sendSequence = sock->ackSequence = sock->sendChunkBase = sock->unreliableSendSequence = sock->qvrFirstOut;
	}

	// send him back the info about the server connection he has been allocated
	SendAccept (acceptsock, &clientaddr, sock);

	return sock;
}
// QVR END

// QVR BEGIN: (B23) the listening socket read (its clients' datagrams queued for them), the host's room kept, then its other
// datagrams answered until one is a new connection
static qsocket_t *_Datagram_CheckNewConnections (void)
{
	struct qsockaddr	from;
	qsocket_t	*sock;
	int		len;
	sys_socket_t	acceptsock = dfunc.CheckNewConnections ();

	if (acceptsock == INVALID_SOCKET)
		return NULL;
	ReadShared (net_landriverlevel, acceptsock);
	RoomHostTick (acceptsock);
	while (1)
	{
		SZ_Clear (&net_message);
		len = QueuePop (&controlQueue[net_landriverlevel], net_message.data, net_message.maxsize, &from);
		if (len <= 0)
			return NULL;
		sock = _Datagram_ControlRequest (acceptsock, &from, len);
		if (sock)
			return sock;
	}
}
// QVR END

qsocket_t *Datagram_CheckNewConnections (void)
{
	qsocket_t *ret = NULL;

	for (net_landriverlevel = 0; net_landriverlevel < net_numlandrivers; net_landriverlevel++)
	{
		if (net_landrivers[net_landriverlevel].initialized)
		{
			if ((ret = _Datagram_CheckNewConnections ()) != NULL)
				break;
		}
	}
	return ret;
}


// QVR BEGIN: (B13) the server browser's addresses (its favourites and recent servers, vr_serverbrowser.cpp), asked one by one
// besides the broadcast: their resolved addresses (a reply from one of them is listed under the address he wrote), and
// the last query's time (a reply's round trip: its ping); each LAN driver's own
typedef struct
{
	struct qsockaddr	addr[HOSTCACHESIZE];
	int		index[HOSTCACHESIZE];	// (its VR_BrowserAddress index)
	int		count;
	double	sentTime;
} slistasked_t;
static slistasked_t	slistAskedBy[MAX_NET_DRIVERS];

static void _Datagram_SearchForHosts (qboolean xmit)
{
	int		ret;
	int		n;
	int		i;
	struct qsockaddr readaddr;
	struct qsockaddr myaddr;
	struct qsockaddr fromaddr;
	int		control;
	int		asked;
	const host_local_t *local = Host_LocalClient (); // QVR: favourites belong to the local browser
	slistasked_t	*sa = &slistAskedBy[net_landriverlevel];

	dfunc.GetSocketAddr (dfunc.controlSock, &myaddr);
	if (xmit)
	{
		SZ_Clear(&net_message);
		// save space for the header, filled in later
		MSG_WriteLong(&net_message, 0);
		MSG_WriteByte(&net_message, CCREQ_SERVER_INFO);
		MSG_WriteString(&net_message, "QUAKE");
		MSG_WriteByte(&net_message, NET_PROTOCOL_VERSION);
		*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
		dfunc.Broadcast(dfunc.controlSock, net_message.data, net_message.cursize);
		// QVR: (B13) the browser's addresses; (finding 6) a host name looked up on a worker, asked once it is found (a
		// search sends twice, 0.75 s apart; the browser searches again)
		sa->count = 0;
		asked = local ? local->browserAddressCount () : 0; // QVR: LAN broadcast still works without a browser
		for (i = 0; i < asked && sa->count < HOSTCACHESIZE; i++)
		{
			struct qsockaddr *to = &sa->addr[sa->count];
			if (LookupAddr (local->browserAddress (i), net_hostport, to, LookupMayStart ()) != 1)
				continue;
			dfunc.Write (dfunc.controlSock, net_message.data, net_message.cursize, to);
			sa->index[sa->count++] = i;
		}
		sa->sentTime = Sys_DoubleTime ();
		SZ_Clear(&net_message);
	}

	while ((ret = dfunc.Read (dfunc.controlSock, net_message.data, net_message.maxsize, &readaddr)) > 0)
	{
		if (ret < (int) sizeof(int))
			continue;
		net_message.cursize = ret;

		// don't answer our own query
		// QVR: (B13) only this game's own server's (its accept socket's port); NetQuake left out every server on the
		// same machine (any reply from its address): another game's server on this PC is listed
		if (dfunc.AddrCompare(&readaddr, &myaddr) == 0 ||
			(dfunc.AddrCompare(&readaddr, &myaddr) > 0 && sv.active && dfunc.GetSocketPort (&readaddr) == net_hostport))
			continue;
		fromaddr = readaddr;

		// is the cache full?
		if (hostCacheCount == HOSTCACHESIZE)
			continue;

		MSG_BeginReading ();
		control = BigLong(*((int *)net_message.data));
		MSG_ReadLong();
		if (control == -1)
			continue;
		if ((control & (~NETFLAG_LENGTH_MASK)) != (int)NETFLAG_CTL)
			continue;
		if ((control & NETFLAG_LENGTH_MASK) != ret)
			continue;

		if (MSG_ReadByte() != CCREP_SERVER_INFO)
			continue;

		// QVR: (B13) listed at the address the reply came from (NetQuake: the one the server wrote in it, its own idea
		// of its address: its LAN's behind a router, 0.0.0.0's stand-in on a server bound to every interface); one the
		// browser asked by its address, under the address he wrote
		MSG_ReadString();
		readaddr = fromaddr;
		for (asked = 0; asked < sa->count; asked++)
		{
			if (dfunc.AddrCompare(&fromaddr, &sa->addr[asked]) == 0)
				break;
		}
		// search the cache for this server
		for (n = 0; n < hostCacheCount; n++)
		{
			if (dfunc.AddrCompare(&readaddr, &hostcache[n].addr) == 0)
				break;
		}

		// is it already there?
		if (n < hostCacheCount)
			continue;

		// add it
		hostCacheCount++;
		q_strlcpy(hostcache[n].name, MSG_ReadString(), sizeof(hostcache[n].name)); // QVR: (B13) bounded (a remote server's)
		q_strlcpy(hostcache[n].map, MSG_ReadString(), sizeof(hostcache[n].map));
		hostcache[n].users = MSG_ReadByte();
		hostcache[n].maxusers = MSG_ReadByte();
		hostcache[n].version = MSG_ReadByte(); // QVR: (B13) kept: the browser says why it cannot be joined
		// QVR: (netmismatch) a Quake VR server's network version and release after them (none from a server before it)
		hostcache[n].qvrNetVersion = 0;
		hostcache[n].qvrRelease[0] = 0;
		if (msg_readcount < net_message.cursize && Q_strcmp(MSG_ReadString(), "QVR") == 0 &&
			msg_readcount + 4 <= net_message.cursize)
		{
			hostcache[n].qvrNetVersion = MSG_ReadLong();
			if (msg_readcount < net_message.cursize)
				q_strlcpy(hostcache[n].qvrRelease, MSG_ReadString(), sizeof(hostcache[n].qvrRelease));
		}
		hostcache[n].ping = (int) ((Sys_DoubleTime () - sa->sentTime) * 1000.0 + 0.5);
		if (hostcache[n].version != NET_PROTOCOL_VERSION)
		{
			Q_strcpy(hostcache[n].cname, hostcache[n].name);
			hostcache[n].cname[14] = 0;
			Q_strcpy(hostcache[n].name, "*");
			Q_strcat(hostcache[n].name, hostcache[n].cname);
		}
		Q_memcpy(&hostcache[n].addr, &readaddr, sizeof(struct qsockaddr));
		hostcache[n].driver = net_driverlevel;
		hostcache[n].ldriver = net_landriverlevel;
		// Retain the host name entered in the local browser.
		const char *address = local && asked < sa->count ? local->browserAddress (sa->index[asked]) : NULL;
		q_strlcpy(hostcache[n].cname, address && *address ? address : dfunc.AddrToString(&readaddr), sizeof(hostcache[n].cname));

		// check for a name conflict
		for (i = 0; i < hostCacheCount; i++)
		{
			if (i == n)
				continue;
			if (q_strcasecmp (hostcache[n].name, hostcache[i].name) == 0)
			{
				i = Q_strlen(hostcache[n].name);
				if (i == 0) // QVR: (mpfix A9) an empty name: name[i-1] was the byte before the entry
				{
					Q_strcpy (hostcache[n].name, "*");
					i = 1;
				}
				if (i < 15 && hostcache[n].name[i-1] > '8')
				{
					hostcache[n].name[i] = '0';
					hostcache[n].name[i+1] = 0;
				}
				else
					hostcache[n].name[i-1]++;

				i = -1;
			}
		}
	}
}
// QVR END

void Datagram_SearchForHosts (qboolean xmit)
{
	for (net_landriverlevel = 0; net_landriverlevel < net_numlandrivers; net_landriverlevel++)
	{
		if (hostCacheCount == HOSTCACHESIZE)
			break;
		if (net_landrivers[net_landriverlevel].initialized)
			_Datagram_SearchForHosts (xmit);
	}
}


// QVR BEGIN: a connect request (CCREQ_CONNECT; `cookie`: the server's for this address, mpfix A1, 0 none yet)
static void SendConnectRequest (sys_socket_t sock, struct qsockaddr *to, unsigned int firstOut, unsigned int cookie, const char *playerName)
{
	SZ_Clear(&net_message);
	// save space for the header, filled in later
	MSG_WriteLong(&net_message, 0);
	MSG_WriteByte(&net_message, CCREQ_CONNECT);
	MSG_WriteString(&net_message, "QUAKE");
	MSG_WriteByte(&net_message, NET_PROTOCOL_VERSION);
	// QVR: Quake VR's network version (vr/vr_api.h; vr_net_test_version N: another, the harness's reject test)
	MSG_WriteString(&net_message, "QVR");
	MSG_WriteLong(&net_message, (int) Cvar_VariableValue ("vr_net_test_version") ? (int) Cvar_VariableValue ("vr_net_test_version") : QVR_NET_VERSION);
	MSG_WriteString(&net_message, playerName); // QVR: a loaded coop game gives him his saved slot by it
	MSG_WriteString(&net_message, Cvar_VariableString ("vr_mp_clientkey")); // QVR: (B25) this game's, for "back from a crash"
	MSG_WriteLong(&net_message, (int) firstOut); // QVR: (review finding 2) its channels' first sequence (39)
	if (cookie) // QVR: (mpfix A1) the server's cookie for this address (40)
		MSG_WriteLong(&net_message, (int) cookie);
	*((int *)net_message.data) = BigLong(NETFLAG_CTL | (net_message.cursize & NETFLAG_LENGTH_MASK));
	dfunc.Write (sock, net_message.data, net_message.cursize, to);
	SZ_Clear(&net_message);
}

static qsocket_t *_Datagram_Connect (const char *host, int port, net_connect_t *request)
{
	struct qsockaddr sendaddr;
	struct qsockaddr readaddr;
	qsocket_t	*sock;
	sys_socket_t		newsock;
	int			ret;
	int			reps;
	double		start_time;
	int			control;
	const char		*reason;
	const qboolean	byRoom = host[0] == '@'; // QVR: (B23) "connect @CODE": a room's host, by the room service
	const unsigned int	firstOut = DgrmRandom (); // QVR: (review finding 2) this client's channels' first sequence
	const int		tries = byRoom ? ROOM_CONNECT_TRIES : 3;
	const double	tryFor = byRoom ? ROOM_CONNECT_EVERY : 2.5;
	unsigned int	cookie = 0; // QVR: (mpfix A1) the server's for this address (CCREP_CHALLENGE; 0: none yet)
	int			challenges = 0; // QVR: ... how many came

	// see if we can resolve the host name
	if (!byRoom && GetAddrWithPort(host, port, &sendaddr) == -1)
	{
		Con_Printf("Could not resolve %s\n", host);
		return NULL;
	}

	newsock = dfunc.Open_Socket (0);
	if (newsock == INVALID_SOCKET)
		return NULL;

	sock = NET_NewQSocket ();
	if (sock == NULL)
		goto ErrorReturn2;
	sock->socket = newsock;
	sock->landriver = net_landriverlevel;

	// QVR: (B23) the room's host asked of the service from this socket: its outside address and port for it is the one
	// the host punches towards while the connect requests below punch his router
	if (byRoom && !RoomJoin (newsock, host + 1, &sendaddr, request))
		goto ErrorReturn; // (RoomJoin's reason given)

	// connect to the host
	if (dfunc.Connect (newsock, &sendaddr) == -1)
		goto ErrorReturn;

	// send the connection request
	Con_Printf("trying...\n");
	ConnectProgress (request);
	start_time = net_time;
	NET_PlayerKey (); // QVR: shared with loopback profiles

	for (reps = 0; reps < tries; reps++)
	{
		SendConnectRequest (newsock, &sendaddr, firstOut, cookie, request->name);
		do
		{
			ret = dfunc.Read (newsock, net_message.data, net_message.maxsize, &readaddr);
			// if we got something, validate it
			if (ret > 0)
			{
				// is it from the right place?
				if (sfunc.AddrCompare(&readaddr, &sendaddr) != 0)
				{
					Con_Printf("wrong reply address\n");
					Con_Printf("Expected: %s | %s\n", dfunc.AddrToString (&sendaddr), StrAddr(&sendaddr));
					Con_Printf("Received: %s | %s\n", dfunc.AddrToString (&readaddr), StrAddr(&readaddr));
					ConnectProgress (request);
					ret = 0;
					continue;
				}

				if (ret < (int) sizeof(int))
				{
					ret = 0;
					continue;
				}

				net_message.cursize = ret;
				MSG_BeginReading ();

				control = BigLong(*((int *)net_message.data));
				MSG_ReadLong();
				if (control == -1)
				{
					ret = 0;
					continue;
				}
				if ((control & (~NETFLAG_LENGTH_MASK)) != (int)NETFLAG_CTL)
				{
					ret = 0;
					continue;
				}
				if ((control & NETFLAG_LENGTH_MASK) != ret)
				{
					ret = 0;
					continue;
				}
				// QVR: (mpfix A1) the server's cookie for this address: the request again with it, the wait going on (a
				// few at most: a server that keeps asking is answered by "No Response")
				if (ret >= 9 && net_message.data[4] == CCREP_CHALLENGE && challenges < 8)
				{
					MSG_ReadByte();
					cookie = (unsigned int) MSG_ReadLong();
					challenges++;
					SendConnectRequest (newsock, &sendaddr, firstOut, cookie, request->name);
					ret = 0;
					continue;
				}
			}
			else if (byRoom)
				Sys_Sleep (1); // QVR: (B23) (NetQuake's loop spins)
		}
		while (ret == 0 && (SetNetTime() - start_time) < tryFor);

		if (ret)
			break;

		if (!byRoom || reps % 4 == 3)
		{
			Con_Printf("still trying...\n");
			ConnectProgress (request);
		}
		start_time = SetNetTime();
	}

	if (ret == 0 && byRoom)
	{
		// QVR: (B23) punched for 8 s without an answer: a router on the way maps each destination to another port
		// (a symmetric NAT), or drops what it hasn't seen asked for whatever was sent
		Con_Printf ("No answer from the room's host at %s: his router or yours doesn't allow a direct link. The host "
			"can forward his game's UDP port (26000 unless he set another) to his PC and be joined by his IP address, or "
			"you both use a virtual LAN.\n", dfunc.AddrToString (&sendaddr));
		q_strlcpy (request->reason, "No direct link to the host", sizeof (request->reason));
		goto ErrorReturn;
	}

	if (ret == 0)
	{
		reason = "No Response";
		Con_Printf("%s\n", reason);
		Q_strcpy(request->reason, reason);
		goto ErrorReturn;
	}

	if (ret == -1)
	{
		reason = "Network Error";
		Con_Printf("%s\n", reason);
		Q_strcpy(request->reason, reason);
		goto ErrorReturn;
	}

	ret = MSG_ReadByte();
	if (ret == CCREP_REJECT)
	{
		// QVR: (netmismatch) kept, one line (CL_EstablishConnection prints it, with the release to install: the console
		// had it here, then the server list and a stack trace)
		reason = MSG_ReadString();
		q_strlcpy(net_connectrefusal, reason, sizeof(net_connectrefusal));
		{
			size_t len = strlen(net_connectrefusal);
			while (len > 0 && (net_connectrefusal[len - 1] == '\n' || net_connectrefusal[len - 1] == '\r'))
				net_connectrefusal[--len] = 0;
		}
		if (!net_connectrefusal[0])
			q_strlcpy(net_connectrefusal, "Refused", sizeof(net_connectrefusal));
		q_strlcpy(request->reason, NET_ConnectRefusal(), sizeof(request->reason));
		goto ErrorReturn;
	}

	if (ret == CCREP_ACCEPT)
	{
		Q_memcpy(&sock->addr, &sendaddr, sizeof(struct qsockaddr));
		dfunc.SetSocketPort (&sock->addr, MSG_ReadLong());
		// QVR: (B13) a Quake VR server's network version after the port (selective acks: net_dgrm.c), none from NetQuake's
		if (msg_readcount + 4 <= net_message.cursize)
			sock->qvrNetVersion = MSG_ReadLong();
		// QVR: (review finding 2) the server's channels' first sequence (network version 39): this client's from its own
		if (msg_readcount + 4 <= net_message.cursize)
		{
			sock->receiveSequence = sock->unreliableReceiveSequence = (unsigned int) MSG_ReadLong();
			sock->sendSequence = sock->ackSequence = sock->sendChunkBase = sock->unreliableSendSequence = firstOut;
		}
		// QVR: (B23) one socket for every client from network version 36: the server goes on at the address it was
		// reached at (the port it names is its own inside its router: another outside it, behind a router that
		// doesn't keep port numbers or by a room code)
		if (sock->qvrNetVersion >= 36)
			Q_memcpy (&sock->addr, &sendaddr, sizeof (struct qsockaddr));
	}
	else
	{
		reason = "Bad Response";
		Con_Printf("%s\n", reason);
		Q_strcpy(request->reason, reason);
		goto ErrorReturn;
	}

	// QVR: (mpquestjoin) the address as numbers, no reverse lookup (NetQuake's GetNameFromAddr: gethostbyaddr): on a
	// Quest whose DNS doesn't answer for LAN addresses it blocked 30 s right after the accept, the server dropped the
	// silent client after QVR_UNHEARD_TIMEOUT's 15 s and the join ended in "Server not responding"
	q_strlcpy (sock->address, dfunc.AddrToString (&sendaddr), sizeof (sock->address));

	Con_Printf ("Connection accepted\n");
	sock->lastMessageTime = SetNetTime();

	// switch the connection to the specified address
	if (dfunc.Connect (newsock, &sock->addr) == -1)
	{
		reason = "Connect to Game failed";
		Con_Printf("%s\n", reason);
		Q_strcpy(request->reason, reason);
		goto ErrorReturn;
	}

	return sock;

ErrorReturn:
	NET_FreeQSocket(sock);
ErrorReturn2:
	dfunc.Close_Socket(newsock);
	return NULL;
}
// QVR END

qsocket_t *Datagram_Connect (const char *host, net_connect_t *request) // QVR: caller context
{
	qsocket_t *ret = NULL;
	int port; // QVR: (review A8) Strip_Port's port

	host = Strip_Port (host, &port); // QVR: (review A8)
	for (net_landriverlevel = 0; net_landriverlevel < net_numlandrivers; net_landriverlevel++)
	{
		if (net_landrivers[net_landriverlevel].initialized)
		{
			if ((ret = _Datagram_Connect (host, port, request)) != NULL) // QVR: (review A8) the port given
				break;
		}
	}
	return ret;
}

