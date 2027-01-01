// Carve replay protocol. The sender and receiver share the same record and checksum.
#pragma once
#include "vr_geomod_net.hpp"
#include "vr_geomod.hpp"
#include <string.h>
namespace qvr::geomodnet::wire
{
// The records' kinds (QVR_SVC_GEOMOD's): an edit made again, and pieces taken as they are (a saved game's, or a replay
// that came out otherwise: the server's answer).
enum class Kind : za::U8
{
    Promote = 1,
    Cut     = 2,
    Merge   = 3,
    Loaded  = 4, // a saved game's boxes and pieces
    // carvefast6: a crater's cut with its pieces merged where they make one, as one edit (blastcarve::cutMergeIn; a
    // Cut's parameters)
    CutMerge = 5
};
// The messages (QVR_SVC_GEOMOD's first byte).
enum class Msg : za::U8
{
    Op      = 1, // an edit to make again: its parameters, the ids its pieces take, its checksum, its rubble
    Begin   = 2, // pieces as they are: the edit (and its removed ids, checksum) ...
    Pieces  = 3, // ... some of its pieces ...
    End     = 4, // ... all of them sent
    Live    = 5, // the history a joining client is sent is all sent: the records after it are new (their rubble thrown)
    Boxes   = 6, // ... some of its boxes (between Begin and Pieces: a much carved map's list is past a whole message)
    Liquids = 7, // Toolgun-poured liquid injections snapshot
};
constexpr int piecesBytes = 1200;  // a Pieces message's pieces, about (each a reliable message's part)
constexpr int boxesEach   = 25;    // a Boxes message's boxes at most (48 bytes each: about piecesBytes)
constexpr int frameBytes  = 8000;  // written to a client's reliable message in a server frame at most ...
constexpr int messageRoom = 16000; // ... and only while it holds less than this
constexpr int maxSlots    = 16;    // (MAX_SCOREBOARD)
constexpr int floodSlots  = 64;    // of a client's brush room, kept from the carving for its floods' surfaces

using Rubble = carveview::Burst;

// One edit of the carved world (the server's record; a client's decoded one).
struct Op
{
    za::U32                        seq{0};
    Kind                           kind{Kind::Promote};
    glm::dvec3                     lo{0.0}, hi{0.0}; // Promote, Merge
    deform::Carve                  shape;            // Cut
    za::Vector<deform::FacetPlane> facets;
    za::Vector<int>                ids;     // the world pieces it made, in order (a client's replay takes them)
    za::Vector<brushes::Brush>     made;    // ... as made (the server's; an answer's, as they are)
    za::Vector<int>                removed; // the world pieces it removed
    za::Vector<glm::dvec3>         boxes;   // Loaded: every box
    za::U32                        sum{0};
    Rubble                         rubble;
    bool                           asIs{false}; // its pieces as they are (Loaded, or the server's answer)
    bool                           reply{false};
    bool                           live{false}; // client only, captured before this edit can wait behind a repair
};

// ---------------------------------------------------------------------------------------------------------------------
// The checksum: FNV-1a over the world pieces an edit made (id, group, every face's planes, texture and alignment, the
// doubles' own bits) and the ids it removed.

struct Hash
{
    za::U32 h = 2166136261u;
    void    bytes(const void* p, za::SizeT n)
    {
        const auto* b = static_cast<const za::U8*>(p);
        for (za::SizeT i = 0; i < n; ++i)
        {
            h ^= b[i];
            h *= 16777619u;
        }
    }
    void num(double d)
    {
        bytes(&d, sizeof(d));
    }
    void num(int v)
    {
        bytes(&v, sizeof(v));
    }
    void vec(const glm::dvec3& v)
    {
        num(v.x);
        num(v.y);
        num(v.z);
    }
    void brush(const brushes::Brush& b)
    {
        num(b.id);
        num(b.group);
        num(static_cast<int>(b.faces.size()));
        for (const brushes::Face& f : b.faces)
        {
            vec(f.normal);
            num(f.dist);
            bytes(f.texture, strnlen(f.texture, sizeof(f.texture)));
            vec(f.uAxis);
            vec(f.vAxis);
            num(f.uOffset);
            num(f.vOffset);
            num(f.rotation);
            num(f.scaleU);
            num(f.scaleV);
        }
    }
};

inline int removedId(int id)
{
    return id;
}
inline int removedId(const brushes::Brush& b)
{
    return b.id;
}
// Every world piece's, in id order (vr_geomod_net hash: the server's and a replica's compared).
[[nodiscard]] inline za::U32 worldHash(int& pieces)
{
    Hash h;
    pieces = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (geomod::isWorldPiece(b.group))
        {
            h.brush(b);
            ++pieces;
        }
    });
    return h.h;
}

template <class T>
[[nodiscard]] inline za::U32 checksum(const za::Vector<brushes::Brush>& made, const za::Vector<T>& removed)
{
    Hash h;
    for (const brushes::Brush& b : made)
    {
        h.brush(b);
    }
    for (const auto& entry : removed)
    {
        h.num(removedId(entry));
    }
    return h.h;
}
} // namespace qvr::geomodnet::wire
namespace qvr::geomodnet
{
bool meetsPiecesSetting();
void setMeetsPieces(bool enabled);
} // namespace qvr::geomodnet
