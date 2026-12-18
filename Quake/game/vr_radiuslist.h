// vr_radiuslist.h -- findradius's entities, listed before any of them is hurt (ROUND28 "cratefeel").
//
// findradius links what it finds through .chain, one link an entity for the whole game. A blast that hurts as it walks
// that chain loses the rest of its victims when one of them blows up too: the explosive box it sets off looks for its own
// victims first, and links them anew (the player beside two boxes was never hurt). A blast takes its list here instead.

#pragma once

#include "game_ent.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

class RadiusList
{
public:
	RadiusList (glm::vec3 at, float radius)
	{
		for (int e = game::bi::findradius (at, radius).ofs (); e; e = game::Ent (e)->chain.ofs ())
			found_.pushBack (e);
	}

	// The next one still there (one removed by an earlier one's damage is passed over), 0 after the last: findradius's order.
	[[nodiscard]] int next ()
	{
		while (next_ < found_.size ())
		{
			const int e = found_[next_++];
			if (!game::Ent (e).ed ()->free)
				return e;
		}
		return 0;
	}

private:
	za::Vector<int> found_;
	za::SizeT next_ {0};
};
