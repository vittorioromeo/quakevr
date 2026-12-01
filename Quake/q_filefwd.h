/*
This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

#ifndef Q_FILEFWD_H
#define Q_FILEFWD_H

// QVR (build speed, includes-8): the C library's FILE declared without <stdio.h>, for headers that only pass a FILE *
// along (common.h, sys.h, cvar.h, keys.h, client.h, vr_api.h...): <stdio.h> is ~20 ms a parse and these reach nearly
// every file. The typedef repeats the C library's own (same type: legal in C11 and C++), named per C library; any other
// gets <stdio.h>. A file that calls stdio functions includes <stdio.h> itself.

#if defined(_MSC_VER) && defined(__clang__)
// QVR (includes14): clang-cl builds on the UCRT; its <sys/types.h> brings the C runtime's base (vcruntime.h, sal.h,
// corecrt.h: ~10 ms a file). time_t (sys.h's Sys_GetFileTime) is the UCRT's: 64 bits (no _USE_32BIT_TIME_T here).
struct _iobuf;
typedef struct _iobuf  FILE;
typedef __INT64_TYPE__ time_t;
#else
    #include <sys/types.h> // the C library's identifying macros (_UCRT, __GLIBC__, __BIONIC__) come with it
#endif

#if defined(_MSC_VER) && defined(__clang__)
#elif defined(_UCRT)
struct _iobuf;
typedef struct _iobuf FILE;
#elif defined(__BIONIC__) || defined(__APPLE__)
struct __sFILE;
typedef struct __sFILE FILE;
#elif defined(__GLIBC__)
struct _IO_FILE;
typedef struct _IO_FILE FILE;
#else
    #include <stdio.h>
#endif

#endif /* Q_FILEFWD_H */
