// vr_radiuslist.h -- what a search round a point finds (QuakeC's findradius), as a list that belongs to the one who asked
// (docs/vr-port/ARCHITECTURE_GUARDS.md, "A search owns what it found").
//
// QuakeC's findradius linked what it found through .chain, one link an entity for the whole game: a blast that hurt as
// it walked that chain lost the rest of its victims when one of them blew up too, as the box it set off looked for its
// own victims and linked them anew (the player beside two boxes was never hurt). No search returns a chain any more:
//
//     RadiusList inRange (at, 160.0f);
//     for (int e = inRange.next (); e; e = inRange.next ())
//         ... // (hurts, removes, searches again: this list stays as it is)
//
// The lists lie on one stack (vr/vr_findradius.cpp): no allocation a search, and a list must end before one made earlier
// goes on, which a local variable does by itself (so it can't be copied, kept or made with new).

#pragma once

#include "game_ent.h"
#include "Zancle/Base/SizeT.hpp"

class RadiusList
{
public:
	// Everything not SOLID_NOT whose middle lies within `radius` of `at`.
	RadiusList (const glm::vec3& at, float radius) : RadiusList (searchNear (at, radius))
	{
	}
	// Only what flies (findradiusmoving, as the engine's comments call it): moving at `minSpeed` or more (any speed for 0), never a player, a monster or a pusher.
	[[nodiscard]] static RadiusList moving (const glm::vec3& at, float radius, float minSpeed)
	{
		return RadiusList (VR_FoundList_Moving (&at.x, radius, minSpeed));
	}
	// Existence only. The weapon's broad check needs no list or edict order.
	[[nodiscard]] static bool anyMoving (const glm::vec3& at, float radius, float minSpeed)
	{
		return VR_FindRadius_AnyMoving (&at.x, radius, minSpeed) != 0;
	}
	// Everything with a model within `range` of `from`, also as a teleporter shows it, in the cone along `aim` (a unit
	// vector) of cosine `minCos` (a little wider: test each again).
	[[nodiscard]] static RadiusList portalCone (const glm::vec3& from, float range, const glm::vec3& aim, float minCos)
	{
		return RadiusList (VR_FoundList_PortalCone (&from.x, range, &aim.x, minCos));
	}
	// Nothing, without a search (`near ? RadiusList (at, r) : RadiusList::none ()`).
	[[nodiscard]] static RadiusList none ()
	{
		return RadiusList (VR_FoundList_End ());
	}
	~RadiusList ()
	{
		VR_FoundList_Drop (begin_);
	}
	RadiusList (const RadiusList&) = delete;
	RadiusList& operator= (const RadiusList&) = delete;
	static void* operator new (za::SizeT) = delete;

	// The next one still there (one removed since the search is passed over), 0 after the last: the last edict first.
	[[nodiscard]] int next ()
	{
		while (at_ > begin_)
		{
			const int e = VR_FoundList_At (--at_);
			if (!game::Ent (e).ed ()->free)
				return e;
		}
		return 0;
	}

private:
	explicit RadiusList (int begin) : begin_ (begin), at_ (VR_FoundList_End ())
	{
		// (the builtin's value, for a reader of OFS_RETURN after the search)
		game::bi::detail::setRet (at_ > begin_ ? VR_FoundList_At (at_ - 1) : 0);
	}
	static int searchNear (const glm::vec3& at, float radius)
	{
		const SvProfScope prof (SVP_BI_FINDRADIUS); // (vr_svtickprof)
		return VR_FoundList_Near (&at.x, radius);
	}

	const int begin_;
	int at_; // the entry after the next one
};

// QuakeC's own walk of .chain, for the few imported mods' blasts that hurt as they walk it: in the original mod too, a
// victim that blows up links its own finds anew and the walk goes on through those. Kept as those mods play (each use
// says which); everything else takes a RadiusList. While one of these lives, every search links its finds through
// .chain, as QuakeC's findradius always did.
class SharedChain
{
public:
	SharedChain (const glm::vec3& at, float radius) : SharedChain (game::Ent ())
	{
		RadiusList found (at, radius); // (links .chain: this one lives already)
		e_ = found.next ();
	}
	// A chain the mod linked itself (Copper's cu_findradiusplus).
	explicit SharedChain (game::Ent head) : e_ (head.ofs ())
	{
		VR_FoundList_Share (1);
	}
	~SharedChain ()
	{
		VR_FoundList_Share (-1);
	}
	SharedChain (const SharedChain&) = delete;
	SharedChain& operator= (const SharedChain&) = delete;
	static void* operator new (za::SizeT) = delete;

	// The first, then each one's .chain as it is by then; 0 after the last.
	[[nodiscard]] int next ()
	{
		if (started_)
			e_ = game::Ent (e_)->chain.ofs ();
		started_ = true;
		return e_;
	}

private:
	int e_;
	bool started_ {false};
};
