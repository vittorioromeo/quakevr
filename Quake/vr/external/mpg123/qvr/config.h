/* Quake VR's config.h for libmpg123 (README.md): what mpg123's CMake port (ports/cmake/src/config.cmake.h.in) would
   write for Windows x64, with the portable C decoder (OPT_GENERIC: no assembly), 16-bit output only, no ICY (internet
   radio) and no messages on stderr (the DLL's build had them off too). */
#define ACCURATE_ROUNDING 1
#define GAPLESS 1
#define FRAME_INDEX 1
#define INDEX_SIZE 1000
#define CCALIGN 1
#define IEEE_FLOAT 1
#define HAVE_INTTYPES_H 1
#define HAVE_STRERROR 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_WINDOWS_H 1
#define NO_ICY 1
#define NO_8BIT 1
#define NO_32BIT 1
#define NO_REAL 1
#define NO_MOREINFO 1
#define NO_ERRORMSG 1
#define NO_WARNING 1
#define USE_NEW_HUFFTABLE 1
#define OPT_GENERIC 1
#define REAL_IS_FLOAT 1
#define PACKAGE_NAME "mpg123"
#define PACKAGE_VERSION "1.34.1"
#define SIZEOF_OFF_T 4
#define WANT_WIN32_UNICODE 1
#ifdef WANT_WIN32_UNICODE
#define strcasecmp _stricmp
#define strncasecmp _strnicmp
#endif
