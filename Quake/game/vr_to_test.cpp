// vr_to_test.cpp -- "vr_msgto_test": each kind of write (vr_to.h) to each player lands in that player's buffer alone, with
// the engine's own bytes for it; to everyone in the common one; to a slot nobody human plays, nowhere. Leaves every buffer
// as it was. Needs a game running, with two players for the part that matters (Misc/quakevr/msgto_test.sh).
#include "game_rt.h"
#include "common.h"
#include "console.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr/vr_progs.hpp"
#include "vr/vr_testkit.hpp"
#include "Zancle/Base/Memcmp.hpp"

#ifdef QVR_TESTS

namespace
{
// One of each write, and the same by the engine's functions.
void writeAll (to::Whom whom)
{
	qc::WriteByte (whom, 200.0f);
	qc::WriteChar (whom, -5.0f);
	qc::WriteShort (whom, -1234.0f);
	qc::WriteLong (whom, 123456.0f);
	qc::WriteCoord (whom, 12.5f);
	qc::WriteAngle (whom, 90.0f);
	qc::WriteString (whom, game::Str::engine ("told"));
	qc::WriteEntity (whom, game::Ent (EDICT_TO_PROG (EDICT_NUM (1))));
	qc::WriteVec3 (whom, glm::vec3 (1.0f, -2.0f, 3.0f));
}
void expectAll (sizebuf_t* b)
{
	MSG_WriteByte (b, 200);
	MSG_WriteChar (b, -5);
	MSG_WriteShort (b, -1234);
	MSG_WriteLong (b, 123456);
	MSG_WriteCoord (b, 12.5f, sv.protocolflags);
	MSG_WriteAngle (b, 90.0f, sv.protocolflags);
	MSG_WriteString (b, "told");
	MSG_WriteShort (b, 1);
	MSG_WriteCoord (b, 1.0f, sv.protocolflags);
	MSG_WriteCoord (b, -2.0f, sv.protocolflags);
	MSG_WriteCoord (b, 3.0f, sv.protocolflags);
}
} // namespace

namespace to
{
void test_f ()
{
	constexpr const char* name = "msgto_test";
	if (!sv.active)
	{
		Con_Printf ("msgto_test: no game running\n");
		qvr::testkit::verdict (name, 0, 1);
		return;
	}
	const qvr::progs::ServerVm vm;
	qvr::testkit::Tally t;
	byte bytes[256];
	sizebuf_t expected {};
	expected.data = bytes;
	expected.maxsize = sizeof (bytes);
	expectAll (&expected);

	constexpr int most = 32;
	const int slots = svs.maxclients < most ? svs.maxclients : most;
	int before[most];
	int humans = 0;
	int empty = 0;
	for (int p = 0; p <= slots; p++) // (the last round: everyone)
	{
		const bool all = p == slots;
		const game::Ent player (all ? 0 : EDICT_TO_PROG (EDICT_NUM (p + 1)));
		const bool human = !all && player->ishuman == 1.0f;
		humans += human;
		empty += !all && !human;
		for (int i = 0; i < slots; i++)
			before[i] = svs.clients[i].message.cursize;
		const int failedBefore = t.failed;
		const int commonBefore = sv.reliable_datagram.cursize;
		writeAll (all ? everyone () : one (player));
		for (int i = 0; i < slots; i++)
		{
			sizebuf_t& b = svs.clients[i].message;
			const int grown = b.cursize - before[i];
			const bool his = human && i == p;
			t.check (grown == (his ? expected.cursize : 0),
			         name,
			         his ? "their buffer took it all" : "another's buffer is as it was");
			if (his && grown == expected.cursize)
				t.check (!ZA_MEMCMP (b.data + before[i], bytes, static_cast<za::SizeT> (grown)),
				         name,
				         "the bytes are the engine's");
			b.cursize = before[i];
		}
		const int commonGrown = sv.reliable_datagram.cursize - commonBefore;
		t.check (commonGrown == (all ? expected.cursize : 0),
		         name,
		         all ? "the common buffer took it all" : "the common buffer is as it was");
		if (all && commonGrown == expected.cursize)
			t.check (!ZA_MEMCMP (sv.reliable_datagram.data + commonBefore, bytes, static_cast<za::SizeT> (commonGrown)),
			         name,
			         "the bytes are the engine's");
		sv.reliable_datagram.cursize = commonBefore;
		if (t.failed != failedBefore)
			Con_Printf ("msgto_test: ... in player %d's round (%d: everyone's)\n", p + 1, slots + 1);
	}
	Con_Printf ("msgto_test: %d players, %d slots without one\n", humans, empty);
	t.verdict (name);
}
} // namespace to

#endif
