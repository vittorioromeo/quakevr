#pragma once

// vr_entref.hpp -- the server's entities remembered from one frame to the next. An entity's number is used again for
// another one after it is removed, so a number (or an edict_t*) kept past the frame may name a stranger. Each entity
// has a life count of its own (edict_t::vr_life, ED_NewLife: never used twice, not by the next map's or a loaded game's
// entities either); kept with the number, it tells whether the one remembered is still there.
//
//     EntRef foe;                      // kept: a grab's, a goal's
//     foe = EntRef{ent};
//     if (edict_t* e = foe.get()) ...  // still that one, or null
//
//     PerEdict<Track> tracks;          // kept: something about each entity
//     Track& t = tracks.of(ent);       // begun afresh when another entity took the number
//
// For what is KEPT. Within a frame's own code a plain edict_t* is right. The world (number 0) is no entity here.

#include "progs.h"
#include "vr_progs.hpp"

#include <Zancle/Container/Vector.hpp>

namespace qvr
{

// (The server's QuakeC VM is the current one, as wherever its game code runs.)
[[nodiscard]] inline int serverNumOf(const edict_t* ent)
{
    return NUM_FOR_EDICT(const_cast<edict_t*>(ent));
}

class EntRef
{
public:
    EntRef() = default;
    explicit EntRef(const edict_t* ent)
    {
        const int n = ent && !ent->free ? serverNumOf(ent) : 0;
        if (n > 0)
        {
            num  = n;
            life = ent->vr_life;
        }
    }

    // The entity, or null: none, removed, or its number another's by now.
    [[nodiscard]] edict_t* get() const
    {
        edict_t* const ent = progs::edictAt(num);
        return ent && ent->vr_life == life ? ent : nullptr;
    }

    [[nodiscard]] explicit operator bool() const
    {
        return get() != nullptr;
    }

    [[nodiscard]] bool operator==(const EntRef&) const = default;

    // Its number, for a log: not to find it by.
    [[nodiscard]] int number() const
    {
        return num;
    }

private:
    int          num{0};
    unsigned int life{0};
};

// A T for each entity, by its number. References from of() and find() last until the next of() (it may grow the list).
template <typename T>
class PerEdict
{
public:
    // The entity's, a new T{} where it has none yet: its number new here, or another entity's until now.
    [[nodiscard]] T& of(const edict_t* ent)
    {
        const auto n = static_cast<za::SizeT>(serverNumOf(ent));
        if (slots.size() <= n)
        {
            slots.resize(n + 1);
        }
        Slot& s = slots[n];
        if (s.life != ent->vr_life)
        {
            s      = Slot{};
            s.life = ent->vr_life;
        }
        return s.value;
    }

    // The one of() made for this entity, or null (none, or the entity is gone).
    [[nodiscard]] T* find(const int num)
    {
        const edict_t* const ent = progs::edictAt(num);
        return ent && static_cast<za::SizeT>(num) < slots.size() && slots[static_cast<za::SizeT>(num)].life == ent->vr_life
                   ? &slots[static_cast<za::SizeT>(num)].value
                   : nullptr;
    }
    [[nodiscard]] T* find(const edict_t* ent)
    {
        return ent ? find(serverNumOf(ent)) : nullptr;
    }

    // Past the highest number that may have one: for (int n = 1; n < tracks.end(); ++n) if (Track* t = tracks.find(n)) ...
    [[nodiscard]] int end() const
    {
        return static_cast<int>(slots.size());
    }

    void clear()
    {
        slots.clear();
    }

private:
    struct Slot
    {
        unsigned int life{0}; // (0: no entity's)
        T            value{};
    };
    za::Vector<Slot> slots;
};

} // namespace qvr
