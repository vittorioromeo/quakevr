/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.
*/

#ifndef Q_ITEMS_H
#define Q_ITEMS_H

#ifdef __cplusplus
extern "C"
{
#endif

    // The client stats and the item bits of id1, Rogue and Hipnotic (quakedef.h's, includes-1).

    //
    // stats are integers communicated to the client by the server
    //
    typedef enum
    {
        MAX_CL_BASE_STATS = 32,
        MAX_CL_STATS      = 256,

        STAT_HEALTH        = 0,
        STAT_FRAGS         = 1,
        STAT_WEAPON        = 2,
        STAT_AMMO          = 3,
        STAT_ARMOR         = 4,
        STAT_WEAPONFRAME   = 5,
        STAT_SHELLS        = 6,
        STAT_NAILS         = 7,
        STAT_ROCKETS       = 8,
        STAT_CELLS         = 9,
        STAT_ACTIVEWEAPON  = 10,
        STAT_NONCLIENT     = 11, // first stat not included in svc_clientdata
        STAT_TOTALSECRETS  = 11,
        STAT_TOTALMONSTERS = 12,
        STAT_SECRETS       = 13, // bumped on client side by svc_foundsecret
        STAT_MONSTERS      = 14, // bumped by svc_killedmonster
        STAT_ITEMS         = 15, // replaces clc_clientdata info
    } stat_t;

    // stock defines
    //
    typedef enum
    {
        IT_SHOTGUN          = 1,
        IT_SUPER_SHOTGUN    = 2,
        IT_NAILGUN          = 4,
        IT_SUPER_NAILGUN    = 8,
        IT_GRENADE_LAUNCHER = 16,
        IT_ROCKET_LAUNCHER  = 32,
        IT_LIGHTNING        = 64,
        IT_SUPER_LIGHTNING  = 128,
        IT_SHELLS           = 256,
        IT_NAILS            = 512,
        IT_ROCKETS          = 1024,
        IT_CELLS            = 2048,
        IT_AXE              = 4096,
        IT_ARMOR1           = 8192,
        IT_ARMOR2           = 16384,
        IT_ARMOR3           = 32768,
        IT_SUPERHEALTH      = 65536,
        IT_KEY1             = 131072,
        IT_KEY2             = 262144,
        IT_INVISIBILITY     = 524288,
        IT_INVULNERABILITY  = 1048576,
        IT_SUIT             = 2097152,
        IT_QUAD             = 4194304,
        IT_SIGIL1           = (1 << 28),
        IT_SIGIL2           = (1 << 29),
        IT_SIGIL3           = (1 << 30),
        IT_SIGIL4           = (1 << 31),
    } items_t;

    //===========================================
    // rogue changed and added defines

    typedef enum
    {
        RIT_SHELLS             = 128,
        RIT_NAILS              = 256,
        RIT_ROCKETS            = 512,
        RIT_CELLS              = 1024,
        RIT_AXE                = 2048,
        RIT_LAVA_NAILGUN       = 4096,
        RIT_LAVA_SUPER_NAILGUN = 8192,
        RIT_MULTI_GRENADE      = 16384,
        RIT_MULTI_ROCKET       = 32768,
        RIT_PLASMA_GUN         = 65536,
        RIT_ARMOR1             = 8388608,
        RIT_ARMOR2             = 16777216,
        RIT_ARMOR3             = 33554432,
        RIT_LAVA_NAILS         = 67108864,
        RIT_PLASMA_AMMO        = 134217728,
        RIT_MULTI_ROCKETS      = 268435456,
        RIT_SHIELD             = 536870912,
        RIT_ANTIGRAV           = 1073741824,
        RIT_SUPERHEALTH        = 2147483648,
    } rogueitems_t;

    // MED 01/04/97 added hipnotic defines
    //===========================================
    // hipnotic added defines
    typedef enum
    {
        HIT_PROXIMITY_GUN_BIT = 16,
        HIT_MJOLNIR_BIT       = 7,
        HIT_LASER_CANNON_BIT  = 23,
        HIT_PROXIMITY_GUN     = (1 << HIT_PROXIMITY_GUN_BIT),
        HIT_MJOLNIR           = (1 << HIT_MJOLNIR_BIT),
        HIT_LASER_CANNON      = (1 << HIT_LASER_CANNON_BIT),
        HIT_WETSUIT           = (1 << (23 + 2)),
        HIT_EMPATHY_SHIELDS   = (1 << (23 + 3)),
    } hipnoticitems_t;

    //===========================================

#ifdef __cplusplus
}
#endif
#endif /* Q_ITEMS_H */
