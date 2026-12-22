// vr_to.cpp -- a message's bytes into the buffer of whom it is for (vr_to.h). Were pr_cmds.c's PF_Write* builtins with
// their WriteDest, vr_builtins.cpp's copy of it, and FrikBot's wrappers.
#include "game_rt.h"
#include "common.h" // (MSG_Write*, LOC_GetString)
#include "vr/vr_api_proto.h" // (VR_BroadcastDest, VR_BroadcastWritten)
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "Zancle/Base/Strlen.hpp"

sizebuf_t* to::Whom::buffer (int len) const
{
	switch (kind_)
	{
		case Kind::One:
		{
			if (player_->ishuman != 1.0f)
				return nullptr; // (a bot: FrikBot's own rule)
			const int num = NUM_FOR_EDICT (player_.ed ());
			if (num < 1 || num > svs.maxclients)
				PR_RunError ("a message to one player: not a client");
			return &svs.clients[num - 1].message;
		}
		case Kind::Everyone:
			return &sv.reliable_datagram;
		case Kind::EveryoneLossy:
			return VR_BroadcastDest (len); // (sv.datagram, or nowhere when full)
	}
	return nullptr;
}

namespace
{
// One write of at most `len` bytes.
template <typename Put>
void write (to::Whom whom, int len, const Put& put)
{
	sizebuf_t* const dest = whom.buffer (len);
	if (!dest)
		return;
	put (dest);
	VR_BroadcastWritten (dest);
}
} // namespace

namespace qc
{
void WriteByte (to::Whom whom, float v)
{
	write (whom, 1, [v] (sizebuf_t* d) { MSG_WriteByte (d, static_cast<int> (v)); });
}
void WriteChar (to::Whom whom, float v)
{
	write (whom, 1, [v] (sizebuf_t* d) { MSG_WriteChar (d, static_cast<int> (v)); });
}
void WriteShort (to::Whom whom, float v)
{
	write (whom, 2, [v] (sizebuf_t* d) { MSG_WriteShort (d, static_cast<int> (v)); });
}
void WriteLong (to::Whom whom, float v)
{
	write (whom, 4, [v] (sizebuf_t* d) { MSG_WriteLong (d, static_cast<int> (v)); });
}
void WriteCoord (to::Whom whom, float v)
{
	write (whom, 4, [v] (sizebuf_t* d) { MSG_WriteCoord (d, v, sv.protocolflags); });
}
void WriteAngle (to::Whom whom, float v)
{
	write (whom, 4, [v] (sizebuf_t* d) { MSG_WriteAngle (d, v, sv.protocolflags); });
}
void WriteString (to::Whom whom, game::Str s)
{
	const char* const text = LOC_GetString (s.c_str ());
	write (whom, static_cast<int> (ZA_STRLEN (text)) + 1, [text] (sizebuf_t* d) { MSG_WriteString (d, text); });
}
void WriteEntity (to::Whom whom, game::Ent e)
{
	write (whom, 2, [e] (sizebuf_t* d) { MSG_WriteShort (d, NUM_FOR_EDICT (e.ed ())); });
}
void WriteVec3 (to::Whom whom, const glm::vec3& v)
{
	write (whom,
	       12,
	       [&v] (sizebuf_t* d)
	{
		MSG_WriteCoord (d, v.x, sv.protocolflags);
		MSG_WriteCoord (d, v.y, sv.protocolflags);
		MSG_WriteCoord (d, v.z, sv.protocolflags);
	});
}
} // namespace qc
