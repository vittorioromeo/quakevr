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

#ifndef FILELIST_H
#define FILELIST_H

// The engine's file lists: add-on maps and mods, demos, saves, skies (quakedef.h's, includes-1).

#include "q_defs.h"
#include "q_limits.h"

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct filelist_item_s
    {
        char                    name[MAX_QPATH];
        struct filelist_item_s* next;
    } filelist_item_t;

    typedef enum
    {
        MAPTYPE_CUSTOM_MOD_START,
        MAPTYPE_CUSTOM_MOD_LEVEL,
        MAPTYPE_CUSTOM_MOD_END,
        MAPTYPE_CUSTOM_MOD_DM,

        MAPTYPE_MOD_START,
        MAPTYPE_MOD_LEVEL,
        MAPTYPE_MOD_END,
        MAPTYPE_MOD_DM,

        MAPTYPE_CUSTOM_ID_START,
        MAPTYPE_CUSTOM_ID_LEVEL,
        MAPTYPE_CUSTOM_ID_END,
        MAPTYPE_CUSTOM_ID_DM,

        MAPTYPE_ID_START,
        MAPTYPE_ID_EP1_LEVEL,
        MAPTYPE_ID_EP2_LEVEL,
        MAPTYPE_ID_EP3_LEVEL,
        MAPTYPE_ID_EP4_LEVEL,
        MAPTYPE_ID_END,
        MAPTYPE_ID_DM,
        MAPTYPE_ID_LEVEL,

        MAPTYPE_BMODEL,

        MAPTYPE_COUNT,
    } maptype_t;

    maptype_t   ExtraMaps_GetType(const filelist_item_t* item);
    qboolean    ExtraMaps_IsStart(maptype_t type);
    const char* ExtraMaps_GetMessage(const filelist_item_t* item);

    typedef enum
    {
        MODSTATUS_DOWNLOADABLE,
        MODSTATUS_INSTALLING,
        MODSTATUS_INSTALLED,
    } modstatus_t;

    modstatus_t Modlist_GetStatus(const filelist_item_t* item);
    float       Modlist_GetDownloadProgress(const filelist_item_t* item);
    double      Modlist_GetDownloadSize(const filelist_item_t* item);
    const char* Modlist_GetFullName(const filelist_item_t* item);
    const char* Modlist_GetDescription(const filelist_item_t* item);
    const char* Modlist_GetAuthor(const filelist_item_t* item);
    const char* Modlist_GetDate(const filelist_item_t* item);
    qboolean    Modlist_StartInstalling(const filelist_item_t* item);
    qboolean    Modlist_IsInstalling(void);

    extern filelist_item_t** extralevels_sorted;
    extern int              extralevels_generation; // QVR: changes when extralevels_sorted's items are freed or rebuilt
    extern filelist_item_t* modlist;
    extern filelist_item_t* extralevels;
    extern filelist_item_t* demolist;
    extern filelist_item_t* savelist;
    extern filelist_item_t* skylist;

    void     FileList_RegisterCommands(void);
    void     SaveList_Add(const char* name);
    void     ExtraMaps_Init(void);
    void     Modlist_Init(void);
    qboolean Modlist_IsInstalled(const char* game);
    void     DemoList_Init(void);
    void     SaveList_Init(void);
    void     SkyList_Init(void);

    void ExtraMaps_Clear(void);
    void ExtraMaps_ShutDown(void);

    void DemoList_Rebuild(void);
    void SaveList_Rebuild(void);
    void SkyList_Rebuild(void);

    void Modlist_ShutDown(void);


    void M_CheckMods(void);

#ifdef __cplusplus
}
#endif
#endif /* FILELIST_H */
