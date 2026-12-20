// QVR: synchronous, optional presentation on hosts with a local client.
#pragma once
#include "q_defs.h"

typedef struct
{
	double (*frameInterval) (void);
	int (*allowsInput) (int multiplayer);
	const struct model_view_s *models;
	const struct net_driver_s *loopback;
	int count;
	const qboolean *consoleReady;
	void (*joinMix) (const char *file, int line);
	int (*browserAddressCount) (void);
	const char *(*browserAddress) (int index);
	void (*browserSearchDone) (void);
	void (*initClient) (void);
	void (*resetDemos) (void);
	qboolean (*confirmQuit) (void);
	void (*quit) (void);
	qboolean (*connected) (void);
	qboolean (*inDemo) (void);
	void (*pauseDemo) (void);
	qboolean (*intermission) (void);
	int (*seatsPlaying) (void);
	qboolean (*printMap) (qboolean verbose);
	int (*deferLoading) (void);
	float (*leaveLevel) (void); // QVR: an exit touched, its intermission next: the s its view takes to be covered (0: not covered)
	void (*buttonCommand) (void); // QVR: a map's button is about to run its command
	int (*loadingWaiting) (void);
	qboolean (*confirmLoad) (void);
	void (*freshStart) (void);
	void (*saveEquipment) (int levelChange); // QVR: 1 at a changelevel: the flashlight put out
	void (*stopLoop) (void);
	void (*disconnect) (void);
	void (*loadDisconnect) (void); // QVR: ... for a save's load
	void (*activate) (void);
	void (*beginLoading) (void);
	void (*loadCount) (int done, int total);
	void (*closeMenu) (void);
	void (*finishLoad) (qboolean connect);
	void (*connectMap) (const char *parms);
	int (*current) (void);
	int (*selectSeat) (int);
	void (*menuOpened) (void);
	void (*forward) (void);
	void (*print) (const char *msg, qboolean safe);
	void (*addCompletion) (const char *name, const char *partial, const char *type);
	void (*link) (const char *addr, const char *msg);
	qboolean (*writeConfig) (const char *name);
	void (*waitConfig) (int review);
	void (*clearPrints) (void);
	void (*clearBoxes) (void);
	void (*clearSky) (void);
	void (*clearSeats) (void);
	void (*endLoading) (void);
	void (*endGame) (qboolean error);
} host_local_t;

extern const host_local_t cl_host;
const host_local_t *Host_LocalClient (void);
