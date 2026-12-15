#pragma once
#include "vr_brushes_internal.hpp"
namespace qvr::brushview
{
const char*     modelName(int index);
const char*     modelStatus(int ent, const qmodel_t* model);
const qmodel_t* drawMap();
const qmodel_t* loadingMap();
} // namespace qvr::brushview
namespace qvr::brushes
{
void brushModels(za::FunctionRef<void(const detail::Built&, int, int, const qmodel_t*, const qmodel_t*)> visit);
}
