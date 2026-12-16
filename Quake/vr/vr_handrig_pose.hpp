#pragma once
namespace qvr::handrig
{
enum Shape : int;
struct Rig;
const Rig& reference();
const Rig& standardRig();
Shape      shapeInUse();
bool       feminineTried();
void       rejectFeminine();
void       installRig(Shape shape, Rig&& rig);
} // namespace qvr::handrig
