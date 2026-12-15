// Included by cl_host.c. A change of map releases the current seat first, then the
// other allocated seats. None of their old entity tables survive the level hunk.
static void ClearSeat (clientseat_t *net)
{
	net->entities = NULL;
	net->numvisedicts = 0;
	net->max_edicts = 0;
	net->cstatic.signon = 0;
	CL_FreeState ();
}

static void ClearSeats (void)
{
	const int was = CL_SeatIndex ();
	r_viewleaf = NULL;
	ClearSeat (CL_SeatNetIfMade (was));
	for (int i = 0; i < CL_SeatCount (); ++i)
	{
		clientseat_t *net = CL_SeatNetIfMade (i);
		if (i != was && net)
		{
			CL_SeatSet (i);
			ClearSeat (net);
		}
	}
	CL_SeatSet (was);
}
