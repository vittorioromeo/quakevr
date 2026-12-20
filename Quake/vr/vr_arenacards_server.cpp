#include "vr_solo.hpp"
#include "console.h"
#include "vr_arenacards_hosted.hpp"
#include "vr_progs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
namespace qvr::arenacards
{
bool canOffer()
{
    return sv.active && svs.maxclients == 1 && sv.qcvm.progs;
}
bool debugOffer()
{
    const progs::ServerVm vm;
    return progs::callQc(progs::bindings().arenaCards.DebugOffer);
}
int pollOffer(Offer& cs, int pick, bool countHeld, bool& accepted)
{
    const progs::ServerVm vm;
    const auto&           api = progs::bindings().arenaCards;
    accepted                  = pick >= 0 && pick < cs.count && cs.serial != 0 &&
                                progs::qcFloat(api.CardPick, static_cast<float>(pick)) != 0.f;
    if (accepted)
        Con_DPrintf("arena cards: card %d picked (%s)\n", pick + 1, cs.cards[pick].name);
    const int serial = static_cast<int>(progs::qcFloat(api.CardSerial));
    if (serial <= 0)
        return 0;
    if (serial != cs.serial)
    {

        cs.count = za::clamp(static_cast<int>(progs::qcFloat(api.CardCount)), 0, maxCards);
        for (int i = 0; i < cs.count; i++)
        {
            Card& c = cs.cards[i];
            c.bit   = static_cast<int>(progs::qcFloat(api.CardBit, static_cast<float>(i)));
            progs::qcText(c.name, sizeof(c.name), api.Name, static_cast<float>(c.bit));
            progs::qcText(c.what, sizeof(c.what), api.What, static_cast<float>(c.bit));
            progs::qcText(c.model, sizeof(c.model), api.Model, static_cast<float>(c.bit));
            c.colour = progs::qcVec(api.Colour, static_cast<float>(c.bit), glm::vec3{0.5f});
        }
        progs::qcText(cs.title, sizeof(cs.title), api.CardTitle);
        cs.pool = za::max(1, static_cast<int>(progs::qcFloat(api.PoolSize)));
    }
    if (countHeld)
        cs.held = static_cast<int>(progs::qcFloat(api.CardsSeen));
    return serial;
}
} // namespace qvr::arenacards

namespace qvr::solo
{
extern constexpr Cards cards{arenacards::canOffer, arenacards::pollOffer, arenacards::debugOffer};
}
