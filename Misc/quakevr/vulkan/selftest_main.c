// selftest_main.c -- the core's self-tests (`-vkselftest <name>`, Quake/vk/vk_selftest.c) as a program without the game: Quake/vk's own
// files and this one, which stands in for the engine's and SDL's functions that they call. So a headset runs them from adb's
// shell in seconds, with no package installed. Built and run by selftest.py.
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "platform.h"
#include "vr/vr_profile.h"
#include "vk/vk_selftest.h"
#include "SDL.h"
#include "SDL_vulkan.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#endif

void SDL_Delay (Uint32 ms)
{
#ifdef _WIN32
	Sleep (ms);
#else
	usleep (ms * 1000u);
#endif
}
int			 com_argc;
const char **com_argv;

char com_gamedir[MAX_OSPATH] = ".";

int COM_CheckParm (const char *parm)
{
	int i;
	for (i = 1; i < com_argc; i++)
		if (!strcmp (com_argv[i], parm))
			return i;
	return 0;
}

int q_vsnprintf (char *str, size_t size, const char *format, va_list args)
{
	const int n = vsnprintf (str, size, format, args);
	return n < 0 ? (int) size : n;
}

int q_snprintf (char *str, size_t size, const char *format, ...)
{
	va_list args;
	int		n;
	va_start (args, format);
	n = q_vsnprintf (str, size, format, args);
	va_end (args);
	return n;
}

static char	vatexts[16][1024];
static int	vanext;

char *va (const char *format, ...)
{
	char   *text = vatexts[vanext++ % 16];
	va_list args;
	va_start (args, format);
	q_vsnprintf (text, sizeof (vatexts[0]), format, args);
	va_end (args);
	return text;
}

size_t q_strlcpy (char *dst, const char *src, size_t size)
{
	const size_t n = strlen (src);
	if (size)
	{
		const size_t k = n < size ? n : size - 1;
		memcpy (dst, src, k);
		dst[k] = 0;
	}
	return n;
}

size_t q_strlcat (char *dst, const char *src, size_t size)
{
	const size_t n = strlen (dst);
	return n + (n < size ? q_strlcpy (dst + n, src, size - n) : strlen (src));
}

// (vr_crash.cpp's: the callers' names need the game's symbols)
unsigned VR_DescribeCallers (char *out, int outSize, int skip, int depth)
{
	(void) skip, (void) depth;
	if (outSize)
		out[0] = 0;
	return 0;
}

int VR_HeadsetUp (void) { return 0; } // (vr_main.cpp's)
int VR_HiResSleepUntil (double endtime, double *now)
{
	(void) endtime;
	(void) now;
	return 0; // exercise the SDL fallback
}
vr_profcounts_t vr_profcounts;		   // (vr_profile.cpp's: the draws counted)

int Q_atoi (const char *str) { return atoi (str); }

// No console: the self-tests call what the commands call.
cmd_function_t *Cmd_AddCommand2 (const char *name, xcommand_t function, cmd_source_t source, qboolean interceptable)
{
	(void) name, (void) function, (void) source, (void) interceptable;
	return NULL;
}
int			Cmd_Argc (void) { return 0; }
const char *Cmd_Argv (int arg)
{
	(void) arg;
	return "";
}

static void Print (const char *fmt, va_list args)
{
	vprintf (fmt, args);
	fflush (stdout);
}

void Con_SafePrintf (const char *fmt, ...)
{
	va_list args;
	va_start (args, fmt);
	Print (fmt, args);
	va_end (args);
}

void Con_Printf (const char *fmt, ...)
{
	va_list args;
	va_start (args, fmt);
	Print (fmt, args);
	va_end (args);
}

void Con_DPrintf (const char *fmt, ...)
{
	va_list args;
	va_start (args, fmt);
	Print (fmt, args);
	va_end (args);
}

void Sys_ReportError (const char *fmt, ...)
{
	va_list args;
	printf ("ERROR: ");
	va_start (args, fmt);
	Print (fmt, args);
	va_end (args);
	printf ("\n");
	fflush (stdout);
	exit (3);
}

qboolean Sys_IsDebuggerPresent (void) { return false; }
void	 PL_ErrorDialog (const char *text) { (void) text; } // (printed already)

#ifdef _WIN32
double Sys_DoubleTime (void)
{
	LARGE_INTEGER now, second;
	QueryPerformanceCounter (&now);
	QueryPerformanceFrequency (&second);
	return (double) now.QuadPart / (double) second.QuadPart;
}
void	  *Sys_LoadLibrary (const char *path) { return (void *) LoadLibraryA (path); }
void Sys_CloseLibrary (void *lib) { FreeLibrary ((HMODULE) lib); }
void	  *Sys_GetLibraryFunction (void *lib, const char *func) { return (void *) GetProcAddress ((HMODULE) lib, func); }
SDL_mutex *SDL_CreateMutex (void)
{
	CRITICAL_SECTION *m = (CRITICAL_SECTION *) calloc (1, sizeof (*m));
	InitializeCriticalSection (m);
	return (SDL_mutex *) m;
}
int SDL_LockMutex (SDL_mutex *m)
{
	EnterCriticalSection ((CRITICAL_SECTION *) m);
	return 0;
}
int SDL_UnlockMutex (SDL_mutex *m)
{
	LeaveCriticalSection ((CRITICAL_SECTION *) m);
	return 0;
}
void SDL_DestroyMutex (SDL_mutex *m) { free (m); }

typedef struct {
	SDL_ThreadFunction fn;
	void			  *data;
	HANDLE			   handle;
} thread_t;

static DWORD WINAPI RunThread (void *t) { return (DWORD) ((thread_t *) t)->fn (((thread_t *) t)->data); }

#undef SDL_CreateThread
SDL_Thread *SDL_CreateThread (SDL_ThreadFunction fn, const char *name, void *data, pfnSDL_CurrentBeginThread begin, pfnSDL_CurrentEndThread end)
{
	thread_t *t = (thread_t *) calloc (1, sizeof (*t));
	(void) name, (void) begin, (void) end;
	t->fn = fn;
	t->data = data;
	t->handle = CreateThread (NULL, 0, RunThread, t, 0, NULL);
	return (SDL_Thread *) t;
}
void SDL_WaitThread (SDL_Thread *thread, int *status)
{
	thread_t *t = (thread_t *) thread;
	(void) status;
	WaitForSingleObject (t->handle, INFINITE);
	CloseHandle (t->handle);
	free (t);
}
SDL_threadID SDL_ThreadID (void) { return (SDL_threadID) GetCurrentThreadId (); }
SDL_sem		*SDL_CreateSemaphore (Uint32 value) { return (SDL_sem *) CreateSemaphoreA (NULL, (LONG) value, 0x7fffffff, NULL); }
void		 SDL_DestroySemaphore (SDL_sem *s) { CloseHandle ((HANDLE) s); }
int			 SDL_SemPost (SDL_sem *s) { return ReleaseSemaphore ((HANDLE) s, 1, NULL) ? 0 : -1; }
int			 SDL_SemWait (SDL_sem *s) { return WaitForSingleObject ((HANDLE) s, INFINITE) == WAIT_OBJECT_0 ? 0 : -1; }
int			 SDL_SemWaitTimeout (SDL_sem *s, Uint32 ms) { return WaitForSingleObject ((HANDLE) s, ms) == WAIT_OBJECT_0 ? 0 : SDL_MUTEX_TIMEDOUT; }
#else
double Sys_DoubleTime (void)
{
	struct timespec t;
	clock_gettime (CLOCK_MONOTONIC, &t);
	return (double) t.tv_sec + (double) t.tv_nsec * 1e-9;
}
void	  *Sys_LoadLibrary (const char *path) { return dlopen (path, RTLD_LAZY); }
void Sys_CloseLibrary (void *lib) { dlclose (lib); }
void	  *Sys_GetLibraryFunction (void *lib, const char *func) { return dlsym (lib, func); }
SDL_mutex *SDL_CreateMutex (void)
{
	pthread_mutex_t	   *m = (pthread_mutex_t *) calloc (1, sizeof (*m));
	pthread_mutexattr_t recursive;
	pthread_mutexattr_init (&recursive);
	pthread_mutexattr_settype (&recursive, PTHREAD_MUTEX_RECURSIVE);
	pthread_mutex_init (m, &recursive);
	return (SDL_mutex *) m;
}
int	 SDL_LockMutex (SDL_mutex *m) { return pthread_mutex_lock ((pthread_mutex_t *) m); }
int	 SDL_UnlockMutex (SDL_mutex *m) { return pthread_mutex_unlock ((pthread_mutex_t *) m); }
void SDL_DestroyMutex (SDL_mutex *m) { free (m); }

typedef struct {
	SDL_ThreadFunction fn;
	void			  *data;
	pthread_t		   handle;
} thread_t;

static void *RunThread (void *t) { return (void *) (intptr_t) ((thread_t *) t)->fn (((thread_t *) t)->data); }

SDL_Thread *SDL_CreateThread (SDL_ThreadFunction fn, const char *name, void *data)
{
	thread_t *t = (thread_t *) calloc (1, sizeof (*t));
	(void) name;
	t->fn = fn;
	t->data = data;
	pthread_create (&t->handle, NULL, RunThread, t);
	return (SDL_Thread *) t;
}
void SDL_WaitThread (SDL_Thread *thread, int *status)
{
	thread_t *t = (thread_t *) thread;
	(void) status;
	pthread_join (t->handle, NULL);
	free (t);
}
SDL_threadID SDL_ThreadID (void) { return (SDL_threadID) pthread_self (); }
SDL_sem		*SDL_CreateSemaphore (Uint32 value)
{
	sem_t *s = (sem_t *) calloc (1, sizeof (*s));
	sem_init (s, 0, value);
	return (SDL_sem *) s;
}
void SDL_DestroySemaphore (SDL_sem *s) { free (s); }
int	 SDL_SemPost (SDL_sem *s) { return sem_post ((sem_t *) s); }
int	 SDL_SemWait (SDL_sem *s) { return sem_wait ((sem_t *) s); }
int	 SDL_SemWaitTimeout (SDL_sem *s, Uint32 ms)
{
	struct timespec t;
	clock_gettime (CLOCK_REALTIME, &t);
	t.tv_nsec += (long) (ms % 1000u) * 1000000l;
	t.tv_sec += ms / 1000u + t.tv_nsec / 1000000000l;
	t.tv_nsec %= 1000000000l;
	return sem_timedwait ((sem_t *) s, &t) ? SDL_MUTEX_TIMEDOUT : 0;
}
#endif
void VR_ProfileBegin (const char *name) { (void) name; }
void VR_ProfileEnd (void) {}
void VR_TimeQuitMark (const char *stage) { (void) stage; }
int	 VR_QuitBounded (void) { return 0; } // (each test closes what it opened, all of it)
void VR_QuitNow (const char *why) { (void) why; }
int VR_PreferFastCores (void) { return 0; }
void VR_ThreadsNormalPriority (void) {}
int SDL_AtomicSet (SDL_atomic_t *a, int v) { return __atomic_exchange_n (&a->value, v, __ATOMIC_SEQ_CST); }
int SDL_AtomicGet (SDL_atomic_t *a) { return __atomic_load_n (&a->value, __ATOMIC_SEQ_CST); }

// There is no window here.
int		 SDL_Vulkan_LoadLibrary (const char *path) { return path ? -1 : -1; }
void	*SDL_Vulkan_GetVkGetInstanceProcAddr (void) { return NULL; }
SDL_bool SDL_Vulkan_GetInstanceExtensions (SDL_Window *window, unsigned int *count, const char **names)
{
	(void) window, (void) count, (void) names;
	return SDL_FALSE;
}
void		SDL_Vulkan_UnloadLibrary (void) {}
SDL_bool	SDL_Vulkan_CreateSurface (SDL_Window *window, VkInstance instance, VkSurfaceKHR *surface)
{
	(void) window, (void) instance, (void) surface;
	return SDL_FALSE;
}
void SDL_Vulkan_GetDrawableSize (SDL_Window *window, int *w, int *h) { (void) window, (void) w, (void) h; }
int	 SDL_InitSubSystem (Uint32 flags) { return flags ? -1 : -1; }
SDL_Window *SDL_CreateWindow (const char *title, int x, int y, int w, int h, Uint32 flags)
{
	(void) title, (void) x, (void) y, (void) w, (void) h, (void) flags;
	return NULL;
}
void SDL_SetWindowSize (SDL_Window *window, int w, int h) { (void) window, (void) w, (void) h; }
void SDL_PumpEvents (void) {}
void SDL_MinimizeWindow (SDL_Window *window) { (void) window; }
void SDL_RestoreWindow (SDL_Window *window) { (void) window; }
Uint32 SDL_GetWindowFlags (SDL_Window *window) { return window ? 0 : 0; }
const char *SDL_GetError (void) { return "no SDL here"; }
const char *SDL_GetCurrentVideoDriver (void) { return "none"; }

#ifdef QVR_REPLAY
int VK_Replay (void); // replay/replay.c
#endif

// What the pipelines' threads and their file need beside (vk_pipeline.c).
int	 com_numbasedirs;
char com_basedirs[MAX_BASEDIRS][MAX_OSPATH];

FILE *Sys_fopen (const char *path, const char *mode) { return fopen (path, mode); }
int	  SDL_SetThreadPriority (SDL_ThreadPriority priority) { return (int) priority * 0; }
#ifdef _WIN32
int	  Sys_ReplaceFile (const char *oldname, const char *newname) { return MoveFileExA (oldname, newname, MOVEFILE_REPLACE_EXISTING) ? 0 : -1; }
void  Sys_mkdir (const char *path) { CreateDirectoryA (path, NULL); }
int	  SDL_GetCPUCount (void)
{
	SYSTEM_INFO info;
	GetSystemInfo (&info);
	return (int) info.dwNumberOfProcessors;
}
SDL_cond *SDL_CreateCond (void)
{
	CONDITION_VARIABLE *c = (CONDITION_VARIABLE *) calloc (1, sizeof (*c));
	InitializeConditionVariable (c);
	return (SDL_cond *) c;
}
int SDL_CondSignal (SDL_cond *c)
{
	WakeConditionVariable ((CONDITION_VARIABLE *) c);
	return 0;
}
int SDL_CondBroadcast (SDL_cond *c)
{
	WakeAllConditionVariable ((CONDITION_VARIABLE *) c);
	return 0;
}
int SDL_CondWait (SDL_cond *c, SDL_mutex *m) { return SleepConditionVariableCS ((CONDITION_VARIABLE *) c, (CRITICAL_SECTION *) m, INFINITE) ? 0 : -1; }
int SDL_CondWaitTimeout (SDL_cond *c, SDL_mutex *m, Uint32 ms) { return SleepConditionVariableCS ((CONDITION_VARIABLE *) c, (CRITICAL_SECTION *) m, ms) ? 0 : SDL_MUTEX_TIMEDOUT; }
#else
int	 Sys_ReplaceFile (const char *oldname, const char *newname) { return rename (oldname, newname); }
void Sys_mkdir (const char *path) { mkdir (path, 0777); }
int	 SDL_GetCPUCount (void) { return (int) sysconf (_SC_NPROCESSORS_ONLN); }
SDL_cond *SDL_CreateCond (void)
{
	pthread_cond_t *c = (pthread_cond_t *) calloc (1, sizeof (*c));
	pthread_cond_init (c, NULL);
	return (SDL_cond *) c;
}
int SDL_CondSignal (SDL_cond *c) { return pthread_cond_signal ((pthread_cond_t *) c); }
int SDL_CondBroadcast (SDL_cond *c) { return pthread_cond_broadcast ((pthread_cond_t *) c); }
int SDL_CondWait (SDL_cond *c, SDL_mutex *m) { return pthread_cond_wait ((pthread_cond_t *) c, (pthread_mutex_t *) m); }
int SDL_CondWaitTimeout (SDL_cond *c, SDL_mutex *m, Uint32 ms)
{
	struct timespec t;
	clock_gettime (CLOCK_REALTIME, &t);
	t.tv_nsec += (long) (ms % 1000u) * 1000000l;
	t.tv_sec += ms / 1000u + t.tv_nsec / 1000000000l;
	t.tv_nsec %= 1000000000l;
	return pthread_cond_timedwait ((pthread_cond_t *) c, (pthread_mutex_t *) m, &t) ? SDL_MUTEX_TIMEDOUT : 0;
}
#endif
void SDL_DestroyCond (SDL_cond *c) { free (c); }

#undef main
int main (int argc, char **argv)
{
	com_argc = argc;
	com_argv = (const char **) argv;
#ifdef QVR_REPLAY
	return VK_Replay ();
#else
	return VK_SelfTest ();
#endif
}
