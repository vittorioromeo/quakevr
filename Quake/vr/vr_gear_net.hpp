// Client-side replication of gear that travels with a player. The existing
// pose builders own placement (tracked VR or procedural flat hands). Both
// modes sample their active seat, even for a loopback splitscreen move.
// A new piece needs an owner, hand reservation, captures for both modes,
// a pose on the wire, a remote drawer and a persistence route. Gear with
// no player field gets a tagged section in the local game snapshot.
//
// Entity-backed gear follows the entity instead. Dynamite, bundles, grenades
// and loose props are edicts with carry state and entity snapshots. Never
// duplicate those models here. Sheaths, pouch and gadget use VrDrawnGear's
// indexed worn slots. Weapons use VrDrawnHand / VrGunLook.
#pragma once
#include "vr_move.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_savefx.hpp"

namespace qvr::gearNet
{
using Draw    = void(const SeatCtx&, int, const VrDrawnLamp&, const glm::vec3&, view::ViewEntity&);
using Capture = void(const SeatCtx&, VrMove&);
void captureLamp(const SeatCtx&, VrMove&);
void captureLighter(const SeatCtx&, VrMove&);
void drawLamp(const SeatCtx&, int, const VrDrawnLamp&, const glm::vec3&, view::ViewEntity&);
void drawLighter(const SeatCtx&, int, const VrDrawnLamp&, const glm::vec3&, view::ViewEntity&);

// Player fields are flushed before the edict snapshot. A section owns any
// additional local state (e.g. a loose lamp's flight) once hands are valid.
struct Persistence
{
    void (*reset)();
    void (*saveField)(bool levelChange);
    void (*restoreField)();
    savefx::Section section{};
    void (*save)(savefx::Writer&){};
    void (*restore)(savefx::Reader&){};
};

struct Entry
{
    seat::Part owner;
    bool (*held)(int);
    Capture * vr, *flat;
    Draw*     remote;
    za::U8    present;
    glm::vec3 VrDrawnLamp::* position;
    glm::quat VrDrawnLamp::* rotation;
    za::U8                   detached; // lid flag for a world-space pose independent of the body
    Persistence              state;
};

enum Slot
{
    Lamp,
    Lighter,
    Count
};
// The flashlight initializes the shared flags before the lighter adds its
// independent state. Local capture is identical for both modes today.
inline constexpr Entry
    table[Count]{{seat::Part::Flashlight,
                  flashlight::holds,
                  captureLamp,
                  captureLamp,
                  drawLamp,
                  VrDrawnLamp::placedBit,
                  &VrDrawnLamp::origin,
                  &VrDrawnLamp::rot,
                  0,
                  {flashlight::reset,
                   flashlight::saveState,
                   flashlight::restoreState,
                   savefx::Section::LampFlight,
                   flashlight::saveFlight,
                   flashlight::restoreFlight}},
                 {seat::Part::Lighter,
                  lighter::held,
                  captureLighter,
                  captureLighter,
                  drawLighter,
                  VrDrawnLamp::lighterBit,
                  &VrDrawnLamp::lighterAt,
                  &VrDrawnLamp::lighterRot,
                  VrDrawnLamp::loose,
                  {lighter::reset, nullptr, nullptr, savefx::Section::Lighter, lighter::save, lighter::restore}}};

static_assert(
    []
{
    int  flags = 0;
    bool sections[static_cast<int>(savefx::Section::Count)]{};
    for (const Entry& e : table)
    {
        if (!e.held || !e.vr || !e.flat || !e.remote || !e.position || !e.rotation || e.owner == seat::Part::Count ||
            !e.present || (flags & e.present) || !e.state.reset)
            return false;
        const auto& s = e.state;
        if (!!s.saveField != !!s.restoreField)
            return false;
        if (s.section == savefx::Section::PlayerField)
        {
            if (!s.saveField || !s.restoreField || s.save || s.restore)
                return false;
        }
        else
        {
            const int tag = static_cast<int>(s.section);
            if (!s.save || !s.restore || s.section <= savefx::Section::Boughs || s.section >= savefx::Section::Prone ||
                sections[tag])
                return false;
            sections[tag] = true;
        }
        flags |= e.present;
    }
    return true;
}(),
    "Gear requires complete local, remote and save routes with unique flags and section tags");

inline bool held(int h)
{
    for (const Entry& e : table)
        if (e.held(h))
            return true;
    return false;
}
} // namespace qvr::gearNet
