// Quake/vk/vk_selftest.c -- runs the core's self-tests: device up, one test, device down, one verdict line. A new test: its function
// in a file of its own, a line in vk_core.h and one in the list below.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_selftest.h"

#if VK_DEVELOPER || defined(QVK_SPEED) // (QVK_SPEED: core_speed.py's build in the release form, with that test alone)
static const vk_selftest tests[] = {
#if VK_DEVELOPER
	{"objects", vk_selftest_objects},
	{"copies", vk_selftest_copies},
	{"queries", vk_selftest_queries},
	{"checker", vk_selftest_checker},
	{"dump", vk_selftest_dump},
	{"record", vk_selftest_record},

	{"draws", vk_selftest_draws},
	{"window", vk_selftest_window, vk_selftest_window_make},
#endif
	{"speed", vk_selftest_speed},
};

static int checks, failures;

void vk_check (bool good, const char *fmt, ...)
{
	char	text[512];
	va_list args;
	checks++;
	if (good)
		return;
	failures++;
	if (failures > 40) // (one broken thing fails thousands of times)
		return;
	va_start (args, fmt);
	q_vsnprintf (text, sizeof (text), fmt, args);
	va_end (args);
	Con_SafePrintf ("VKSELFTEST failed: %s\n", text);
}

bool VK_SelfTestAsked (void) { return COM_CheckParm ("-vkselftest") != 0; }

int VK_SelfTest (void)
{
	const int			p = COM_CheckParm ("-vkselftest");
	const char		   *name = p && p + 1 < com_argc ? com_argv[p + 1] : "";
	qvk_init_desc		d = {.validate = COM_CheckParm ("-vkdebug") != 0, .mobile = COM_CheckParm ("-vkmobile") != 0};
	const vk_selftest  *t = NULL;
	uint32_t			errors, apart;
	bool				validated;
	double				start;
	size_t				i;
	for (i = 0; i < countof (tests); i++)
		if (!strcmp (tests[i].name, name))
			t = &tests[i];
	if (t && t->window)
		d.window = t->window ();
	if (!t || !qvk_init (&d))
	{
		Con_SafePrintf ("VKSELFTEST %s: FAIL (%s)\n", name, t ? "no device" : "no such test");
		return 1;
	}
	checks = failures = 0;
	start = Sys_DoubleTime ();
	t->run ();
	qvk_frame_end ();
	qvk_wait_idle ();
	vk_validation_print ();
	errors = vk_validation_errors ();
	apart = vk_validation_apart_count ();
	validated = vk_validating;
	vk_check (!d.validate || validated, "-vkdebug, and the validation layer isn't there");
	vk_check (!errors, "%u validation errors", errors);
	vk_check (!vk_errors, "%u errors of the core, the last: %s", vk_errors, vk_errortext);
	qvk_shutdown (); // (prints `vk validation: N errors`, with those of the closing: what was never destroyed)
	vk_check (vk_validation_errors () == errors, "%u validation errors while closing", vk_validation_errors () - errors);
	Con_SafePrintf ("VKSELFTEST %s: %s (%d checks, %d failed; %s; %u messages apart; %.1f s)\n", name, failures ? "FAIL" : "PASS", checks, failures,
					validated ? "under validation" : "without validation", apart, Sys_DoubleTime () - start);
	return failures ? 1 : 0;
}
#else
bool VK_SelfTestAsked (void) { return false; }
int	 VK_SelfTest (void) { return 1; }
#endif
