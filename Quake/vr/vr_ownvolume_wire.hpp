// vr_ownvolume_wire.hpp -- the server's sounds whose volume is a setting of each player's own (Headshot Sound, Counter
// Sounds, Bash and Parry Sounds, Nail Sizzle Volume, Your Disarm Sound, Countdown Sound). The server (Quake/game) knows
// only its host's settings, so it sends them always, at the loudness the setting's default gives, and marks them: the
// attenuation a 64th (its byte's last step) more, which no other sound has. A client applies its player's setting to a
// marked one as it is read (vr_ownvolume.cpp), and takes the mark off.
//
// The message is as it was: a client from before this (beta 14) plays them at the default loudness (the 64th can't be
// heard), and a server's or a demo's from before it have no mark, and are played as they were sent.
#pragma once

namespace qvr::ownvolume
{

inline constexpr float mark = 1.f / 64.f;

// What each is sent at (its setting's default, but part of the message now: keep them if a default changes).
inline constexpr float headshotSent  = 1.f;
inline constexpr float counterSent   = 0.7f;
inline constexpr float bashSent      = 0.7f;
inline constexpr float nailSent      = 0.5f;
inline constexpr float disarmSent    = 1.f;
inline constexpr float countdownSent = 1.f;
// The disarm's sting is console text to him alone (`playvol`): its mark is a volume over 1, which no setting gave before.
inline constexpr float stingSent = disarmSent + mark;

} // namespace qvr::ownvolume
