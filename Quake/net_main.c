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

// QVR BEGIN: includes (the includes rounds: quakedef.h split)
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "net.h"
#include "cmd.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "host_local.h"
#include "client_seat.h"
#include "vr/vr_tracy.h"
#include "vr/vr_api_host.h"
#include "cvar_type.h"
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <string.h>
#include "net_defs.h"
#include "net_dgrm.h"

#ifndef WITHOUT_CURL
#include "q_winsock.h" /* QVR (includes-8): before curl.h, whose <winsock2.h> is all of <windows.h> */
#include <curl/curl.h>
#endif
// QVR END

// QVR: process transport state and time moved to net_transport.c
static qboolean listening = false;
#define dfunc net_drivers[net_driverlevel]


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

	if (net_activeconnections >= svs.maxclients)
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



static void NET_Listen_f (void)
{
	if (Cmd_Argc () != 2)
	{
		Con_Printf ("\"listen\" is \"%d\"\n", listening ? 1 : 0);
		return;
	}

	listening = Q_atoi(Cmd_Argv(1)) ? true : false;

	for (net_driverlevel = 0; net_driverlevel < net_numdrivers; net_driverlevel++)
	{
		if (net_drivers[net_driverlevel].initialized == false)
			continue;
		dfunc.Listen (listening);
	}
}


static void MaxPlayers_f (void)
{
	int	n;

	if (Cmd_Argc () != 2)
	{
		Con_Printf ("\"maxplayers\" is \"%d\"\n", svs.maxclients);
		return;
	}

	if (sv.active)
	{
		Con_Printf ("maxplayers can not be changed while a server is running.\n");
		return;
	}

	n = Q_atoi(Cmd_Argv(1));
	if (n < 1)
		n = 1;
	if (n > svs.maxclientslimit)
	{
		n = svs.maxclientslimit;
		Con_Printf ("\"maxplayers\" set to \"%d\"\n", n);
	}

	if ((n == 1) && listening)
		Cbuf_AddText ("listen 0\n");

	if ((n > 1) && (!listening))
		Cbuf_AddText ("listen 1\n");

	svs.maxclients = n;
	if (n == 1)
		Cvar_Set ("deathmatch", "0");
	else
		Cvar_Set ("deathmatch", "1");
}


static void NET_Port_f (void)
{
	int	n;

	if (Cmd_Argc () != 2)
	{
		Con_Printf ("\"port\" is \"%d\"\n", net_hostport);
		return;
	}

	n = Q_atoi(Cmd_Argv(1));
	if (n < 1 || n > 65534)
	{
		Con_Printf ("Bad value, must be between 1 and 65534\n");
		return;
	}

	DEFAULTnet_hostport = n;
	net_hostport = n;

	if (listening)
	{
		// force a change to the new port
		Cbuf_AddText ("listen 0\n");
		Cbuf_AddText ("listen 1\n");
	}
}

// QVR: discovery and outgoing connections moved to net_transport.c


/*
===================
NET_CheckNewConnections
===================
*/
qsocket_t *NET_CheckNewConnections (void)
{
	qsocket_t	*ret;

	SetNetTime();

	for (net_driverlevel = 0; net_driverlevel < net_numdrivers; net_driverlevel++)
	{
		if (net_drivers[net_driverlevel].initialized == false)
			continue;
		if (!IS_LOOP_DRIVER(net_driverlevel) && listening == false)
			continue;
		ret = dfunc.CheckNewConnections ();
		if (ret)
		{
			return ret;
		}
	}

	return NULL;
}
// QVR: socket I/O moved to net_transport.c



int NET_SendToAll (sizebuf_t *data, double blocktime)
{
	double		start;
	int			i;
	int			count = 0;
	qboolean	msg_init[MAX_SCOREBOARD];	/* did we write the message to the client's connection	*/
	qboolean	msg_sent[MAX_SCOREBOARD];	/* did the msg arrive its destination (canSend state).	*/

	for (i = 0, host_client = svs.clients; i < svs.maxclients; i++, host_client++)
	{
		/*
		if (!host_client->netconnection)
			continue;
		if (host_client->active)
		*/
		if (host_client->netconnection && host_client->active)
		{
			if (IS_LOOP_DRIVER(host_client->netconnection->driver))
			{
				NET_SendMessage(host_client->netconnection, data);
				msg_init[i] = true;
				msg_sent[i] = true;
				continue;
			}
			count++;
			msg_init[i] = false;
			msg_sent[i] = false;
		}
		else
		{
			msg_init[i] = true;
			msg_sent[i] = true;
		}
	}

	start = Sys_DoubleTime();
	while (count)
	{
		count = 0;
		for (i = 0, host_client = svs.clients; i < svs.maxclients; i++, host_client++)
		{
			if (! msg_init[i])
			{
				if (NET_CanSendMessage (host_client->netconnection))
				{
					msg_init[i] = true;
					NET_SendMessage(host_client->netconnection, data);
				}
				else
				{
					NET_GetMessage (host_client->netconnection);
				}
				count++;
				continue;
			}

			if (! msg_sent[i])
			{
				if (NET_CanSendMessage (host_client->netconnection))
				{
					msg_sent[i] = true;
				}
				else
				{
					NET_GetMessage (host_client->netconnection);
				}
				count++;
				continue;
			}
		}
		if ((Sys_DoubleTime() - start) > blocktime)
			break;
	}
	return count;
}


//=============================================================================

/*
====================
NET_Init
====================
*/

// QVR BEGIN: transport IDs stay fixed even when no client is linked.
static const net_driver_t datagram_driver = {	"Datagram",
	false,
	Datagram_Init,
	Datagram_Listen,
	Datagram_SearchForHosts,
	Datagram_Connect,
	Datagram_CheckNewConnections,
	Datagram_GetMessage,
	Datagram_SendMessage,
	Datagram_SendUnreliableMessage,
	Datagram_CanSendMessage,
	Datagram_CanSendUnreliableMessage,
	Datagram_Close,
	Datagram_Shutdown
};

void NET_Init (const net_driver_t *loopback)
{
	net_drivers[0] = loopback ? *loopback : (net_driver_t){0};
	net_drivers[1] = datagram_driver;
	// QVR END
	int			i;
	qsocket_t	*s;

	// QVR BEGIN: (B24, tests) before the drivers start
	net_loopbackonly = COM_CheckParm ("-loopbackonly") != 0; // QVR: (B24, tests) before the drivers start
	if (net_loopbackonly)
		Con_SafePrintf ("NET: -loopbackonly: 127.0.0.0/8 only\n");
	// QVR END

	i = COM_CheckParm ("-port");
	if (!i)
		i = COM_CheckParm ("-udpport");
	if (!i)
		i = COM_CheckParm ("-ipxport");

	if (i)
	{
		if (i < com_argc-1)
			DEFAULTnet_hostport = Q_atoi (com_argv[i+1]);
		else
			Sys_Error ("NET_Init: you must specify a number after -port");
	}
	net_hostport = DEFAULTnet_hostport;

	net_numsockets = svs.maxclientslimit;
	if (!isDedicated) // QVR: host mode
		net_numsockets += MAX_SPLITSEATS; // QVR: splitscreen: each local seat's client side of its loopback pair (was 1: seat 0's; seats 3-4 found none)
	if (COM_CheckParm("-listen") || isDedicated) // QVR: host mode
		listening = true;

	SetNetTime();

	for (i = 0; i < net_numsockets; i++)
	{
		s = (qsocket_t *)Hunk_AllocName(sizeof(qsocket_t), "qsocket");
		s->next = net_freeSockets;
		net_freeSockets = s;
		s->disconnected = true;
	}

// QVR: message buffer and timeout setup moved to net_transport.c
	NET_InitMessages ();

	Cmd_AddCommand ("slist", NET_Slist_f);
	Cmd_AddCommand ("listen", NET_Listen_f);
	Cmd_AddCommand ("maxplayers", MaxPlayers_f);
	Cmd_AddCommand ("port", NET_Port_f);

	// initialize all the drivers
	for (i = net_driverlevel = 0; net_driverlevel < net_numdrivers; net_driverlevel++)
	{
		if (!dfunc.Init || dfunc.Init () == -1) // QVR: dedicated hosts omit loopback
			continue;
		i++;
		net_drivers[net_driverlevel].initialized = true;
		if (listening)
			net_drivers[net_driverlevel].Listen (true);
	}

	// QVR: dedicated hosts need a working network driver.
	if (i == 0
			&& isDedicated // QVR: host mode
	   )
	{
		Sys_Error("Network not available!");
	}

	if (*my_ipx_address)
	{
		Con_DPrintf("IPX address %s\n", my_ipx_address);
	}
	if (*my_tcpip_address)
	{
		Con_DPrintf("TCP/IP address %s\n", my_tcpip_address);
	}

#ifndef WITHOUT_CURL
	curl_global_init (CURL_GLOBAL_DEFAULT);
#endif
}

/*
====================
NET_Shutdown
====================
*/

void NET_Shutdown (void)
{
	qsocket_t	*sock;

#ifndef WITHOUT_CURL
	curl_global_cleanup ();
#endif
	SetNetTime();

	for (sock = net_activeSockets; sock; sock = sock->next)
		NET_Close(sock);

//
// shutdown the drivers
//
	for (net_driverlevel = 0; net_driverlevel < net_numdrivers; net_driverlevel++)
	{
		if (net_drivers[net_driverlevel].initialized == true)
		{
			net_drivers[net_driverlevel].Shutdown ();
			net_drivers[net_driverlevel].initialized = false;
		}
	}
}

// QVR: the poll scheduler lives in net_transport.c.
