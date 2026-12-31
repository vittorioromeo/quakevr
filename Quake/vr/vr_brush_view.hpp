#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
struct qmodel_s;
namespace qvr::brushes
{
struct ReserveStats;
struct Brush;
class Prebuilt;
} // namespace qvr::brushes
namespace qvr::brushes::detail
{
struct Entry;
struct Group;
struct Built;
struct LayoutInput;
struct LaidLight;
constexpr int slotRest = 4;
int           slotBytes(bool lux);
int           slotBudget(bool lux);
int           slotsNeeded();
int           occupiedSlots();
bool          prepareGroups();
void          resetSlots();
void          rewriteSlots();
int           idArg(int i);
void          uploadGroups();
bool          beginUpload();
void          finishUpload();
bool          currentDrawMap(const qmodel_s* map);
} // namespace qvr::brushes::detail
namespace qvr::brushview
{
// Only the interactive renderer registers these synchronous notifications.
// The registry joins readers before mutation. No delivery queue, no extra frame.
struct Slots
{
    int (*limit)();
    int (*available)(); // -1 when this map has no GPU allocation
    bool (*grow)();
    void (*stats)(brushes::ReserveStats&);
    void (*bind)(brushes::detail::Group&);
    void (*retire)(brushes::detail::Group&);
    void (*publishReadyGroups)();
};
Slots registerSlots();
struct SurfaceView
{
    void (*forget)(const qmodel_s*);
    void (*removeMarks)(int, const glm::vec3&, const glm::vec3&);
    int (*marks)(int, const glm::vec3&, const glm::vec3&);
};
struct Uploads
{
    SurfaceView surfaces;
    Slots       slots;
    const qmodel_s* (*drawingMap)();
    const char* (*modelName)(int);
    const char* (*modelStatus)(int, const qmodel_s*);
    bool (*trySync)();
    void (*sync)();
    void (*cancel)(int);
    void (*dropLayouts)();
    void (*clear)();
    void (*installed)(brushes::detail::Entry&);
    void (*removed)(brushes::detail::Entry&);
    void (*writeSlots)(bool all, bool settle);
    void (*writeNow)(const za::Vector<brushes::detail::Entry*>& list);
    void (*startHiddenLayouts)(double until);
    void (*captureLayout)(brushes::detail::LayoutInput&);
    bool (*currentLayout)(const brushes::detail::LayoutInput&);
    void (*prepareLayout)(const brushes::detail::LayoutInput&, const brushes::Brush&, brushes::Prebuilt&);
    void (*useLayout)(brushes::detail::Entry&, brushes::detail::LaidLight&);
};
void            attach(const Uploads& uploads);
void            registerUploads(const SurfaceView& surfaces);
const char*     modelName(int index);
const char*     modelStatus(int ent, const qmodel_s* model);
const qmodel_s* drawMap();
const qmodel_s* loadingMap();
} // namespace qvr::brushview
namespace qvr::brushes
{
void brushModels(za::FunctionRef<void(const detail::Built&, int, int, const qmodel_s*, const qmodel_s*)> visit);
} // namespace qvr::brushes
