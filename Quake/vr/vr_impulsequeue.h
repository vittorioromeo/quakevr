// vr_impulsequeue.h -- the impulses waiting their turn, in order: a seat's on its client (seatinput_t: one goes with
// each move) and a player's on the server (vr_server.cpp: one is given to the game code each server frame, whose
// .impulse holds one). Impulses are Quake's one-shot commands; flat play's kicks, shoves, holsters and grenades are
// impulses too. Two in one frame left only the second before. Plain C (client_seat.h, cl_input.c); all zeros: empty.

#ifndef VR_IMPULSEQUEUE_H
#define VR_IMPULSEQUEUE_H

#define QVR_IMPULSES_MAX 16 // (more waiting than this, over a fifth of a second of them: the oldest goes)

typedef struct
{
    int waiting[QVR_IMPULSES_MAX]; // the oldest first
    int count;
} qvr_impulsequeue_t;

static inline void QVR_ImpulseClear(qvr_impulsequeue_t* q)
{
    q->count = 0;
}

// The oldest, taken out; 0: none waits.
static inline int QVR_ImpulseTake(qvr_impulsequeue_t* q)
{
    int i, taken;
    if (q->count <= 0)
        return 0;
    taken = q->waiting[0];
    q->count--;
    for (i = 0; i < q->count; i++)
        q->waiting[i] = q->waiting[i + 1];
    return taken;
}

// `impulse` waits behind the others (0: no impulse, nothing).
static inline void QVR_ImpulseAdd(qvr_impulsequeue_t* q, int impulse)
{
    if (!impulse)
        return;
    if (q->count >= QVR_IMPULSES_MAX)
        (void)QVR_ImpulseTake(q);
    q->waiting[q->count++] = impulse;
}

// All but the newest dropped.
static inline void QVR_ImpulseKeepNewest(qvr_impulsequeue_t* q)
{
    if (q->count > 1)
    {
        q->waiting[0] = q->waiting[q->count - 1];
        q->count      = 1;
    }
}

#endif // VR_IMPULSEQUEUE_H
