#pragma once
#include "vr_brushes_internal.hpp"
namespace qvr::brushes::detail
{
struct Entry;
int  idArg(int i);
void submitGroups();
bool beginUpload();
void finishUpload();
bool currentDrawMap();
} // namespace qvr::brushes::detail
namespace qvr::brushview
{
// Only the interactive renderer registers these synchronous notifications.
// The registry joins readers before mutation. No delivery queue, no extra frame.
struct Uploads
{
    void (*sync)();
    void (*cancel)(int);
    void (*dropLayouts)();
    void (*clear)();
    void (*installed)(brushes::detail::Entry&);
    void (*removed)(brushes::detail::Entry&);
    void (*writeSlots)(bool all, bool settle);
    void (*writeNow)(const za::Vector<brushes::detail::Entry*>& list);
};
void            attach(const Uploads& uploads);
void            registerUploads();
const char*     modelName(int index);
const char*     modelStatus(int ent, const qmodel_t* model);
const qmodel_t* drawMap();
const qmodel_t* loadingMap();
} // namespace qvr::brushview
namespace qvr::brushes
{
void brushModels(za::FunctionRef<void(const detail::Built&, int, int, const qmodel_t*, const qmodel_t*)> visit);
}
