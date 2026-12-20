#pragma once
// Only local hosts have physical hand contacts and editable studio subjects. Register
// immutable operations at startup, never cache a player, edict or map here.
namespace qvr
{
namespace held
{
struct Queries;
}
namespace handobs
{
struct Queries;
}
namespace armourstudio::hosted
{
struct Subject;
}
namespace posestudio::pages::hosted
{
struct Subject;
}
namespace localpose
{
struct Hosts
{
    const held::Queries&                      carry;
    const handobs::Queries&                   hands;
    const armourstudio::hosted::Subject&      armour;
    const posestudio::pages::hosted::Subject& poses;
};
[[nodiscard]] const Hosts& host();
#ifndef QVR_CLIENT_TU
void attach(const Hosts&);
#endif
} // namespace localpose
} // namespace qvr
