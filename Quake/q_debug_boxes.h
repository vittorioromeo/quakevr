#pragma once
#include "q_types.h"
#include <stddef.h>

// Caller-owned scratch for single-player diagnostics. No VM pointers survive the query.
typedef enum showbboxflags_t
{
	SHOWBBOX_LINK_NONE		= 0,
	SHOWBBOX_LINK_OUTGOING	= 1,
	SHOWBBOX_LINK_INCOMING	= 2,
	SHOWBBOX_LINK_BOTH		= SHOWBBOX_LINK_OUTGOING | SHOWBBOX_LINK_INCOMING,
} showbboxflags_t;

typedef struct
{
    vec3_t origin, mins, maxs;
    int number, modeltype;
    qboolean alive;
    int links;
    size_t name;
} debug_box_t;

typedef struct
{
    debug_box_t *boxes;
    int *linked; // indices in boxes, focus first
    int *lookup; // edict number to box index + 1
    char *names, *fields;
} debug_boxes_t;

typedef struct
{
    int seat, mode, links;
    float think, health;
    qboolean targets, fields;
    vec3_t eye, reciprocal;
    qboolean (*culled)(vec3_t mins, vec3_t maxs);
    qboolean (*matches)(int number, const char *classname);
} debug_query_t;

typedef struct
{
	void (*boxes) (const debug_query_t *query, debug_boxes_t *out);
	void (*classnames) (int seat, const char *partial, void (*visit)(const char *,const char *));
} debug_queries_t;
const debug_queries_t *Host_DebugQueries (void);
#if !defined(QVR_CLIENT_TU) && !defined(QVR_SHARED_TU)
void SV_DebugBoxes (const debug_query_t *query, debug_boxes_t *out);
void SV_DebugClassnames (int seat, const char *partial, void (*visit)(const char *,const char *));
#endif
