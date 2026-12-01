// QVR: the received reliable chunks taken in order or held, and their acks (TakeChunk, TakeHeldChunks, SendAck; B13 selective acks).
// Moved as it was out of net_dgrm.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

// QVR: (B13) the next reliable chunk in order taken into the message: 1 the message is whole (in net_message), -1 it
// overflows (a broken peer)
static int TakeChunk (qsocket_t *sock, const byte *data, unsigned int length, qboolean eom)
{
	sock->receiveSequence++;
	if ((unsigned int) sock->receiveMessageLength + length > NET_MAXMESSAGE)
	{
		Con_Printf ("Reliable message too long\n");
		sock->receiveMessageLength = 0;
		return -1;
	}
	if (eom)
	{
		SZ_Clear (&net_message);
		SZ_Write (&net_message, sock->receiveMessage, sock->receiveMessageLength);
		SZ_Write (&net_message, data, length);
		sock->receiveMessageLength = 0;
		return 1;
	}
	Q_memcpy (sock->receiveMessage + sock->receiveMessageLength, data, length);
	sock->receiveMessageLength += length;
	return 0;
}

// QVR: (B13) the held chunks next in order taken (selective acks, above): as TakeChunk
static int TakeHeldChunks (qsocket_t *sock)
{
	int	slot, length, ret;

	for (;;)
	{
		slot = sock->receiveSequence % DGRM_RELIABLE_WINDOW;
		length = sock->heldLength[slot];
		if (length <= 0)
			return 0;
		sock->heldLength[slot] = 0;
		ret = TakeChunk (sock, sock->held[slot], (unsigned int) length, sock->heldEom[slot]);
		if (ret)
			return ret;
	}
}

static void SendAck (qsocket_t *sock, unsigned int sequence, struct qsockaddr *to)
{
	packetBuffer.length = BigLong(NET_HEADERSIZE | NETFLAG_ACK);
	packetBuffer.sequence = BigLong(sequence);
	sfunc.Write (sock->socket, (byte *)&packetBuffer, NET_HEADERSIZE, to);
	sock->qvrBytesOut += NET_HEADERSIZE; // QVR: (B13) the net HUD's
}
