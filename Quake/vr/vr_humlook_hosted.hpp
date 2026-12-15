#pragma once
namespace qvr::humlook
{
struct HostedLook
{
    int  num{}, look{};
    char name[96]{};
};
bool  hostedLook(int seat, int requested, HostedLook& out);
float hurtToDeath(int num, float damage, int after);
void  registerAttributes();
} // namespace qvr::humlook
