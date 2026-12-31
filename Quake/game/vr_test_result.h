#pragma once
#include "game_types.h"
#include "vr/vr_testkit.hpp"

namespace game
{
// The VM stores independent counters as floats. A map transition keeps
// them as separate decimal integers in the existing test-only string cvar.
using TestResult = qvr::testkit::Tally;

constexpr TestResult mergeResults (TestResult parent, TestResult child)
{
	return {parent.passed + child.passed, parent.failed + child.failed};
}

constexpr TestResult readTestResult (const char* text)
{
	if (text && text[0] == '0' && !text[1])
		return {};
	const auto count = [&] (int& out)
	{
		if (!text || *text < '0' || *text > '9')
			return false;
		while (*text >= '0' && *text <= '9')
		{
			out = 10 * out + (*text++ - '0');
			if (out > 16777215)
				return false;
		}
		return true;
	};
	TestResult t {};
	if (!count (t.passed) || *text != ' ' || (++text, !count (t.failed)) || *text)
		return {0, 1}; // an invalid saved result cannot turn green
	return t;
}

static_assert ([]
{
	TestResult t = readTestResult ("19 1000");
	t = mergeResults (t, {2, 1});
	return t.passed == 21 && t.failed == 1001 && readTestResult ("0").failed == 0 &&
	       readTestResult ("0 0").failed == 0 && readTestResult ("20000 1").failed == 1 &&
	       readTestResult ("10 999").failed == 999 && readTestResult ("10").failed && readTestResult ("5 0x").failed &&
	       readTestResult ("-1 0").failed && readTestResult ("999999999 0").failed;
}());

// Synchronous sections share their parent's counters. Only their label
// needs restoring, even on an early return. Multi-frame suites use Nest.
class TestSection
{
	Str& tag;
	Str previous {};

public:
	TestSection (Str& current, Str name) : tag (current), previous (current)
	{
		tag = name;
	}
	~TestSection ()
	{
		tag = previous;
	}
	TestSection (const TestSection&) = delete;
	TestSection& operator= (const TestSection&) = delete;
};
} // namespace game
