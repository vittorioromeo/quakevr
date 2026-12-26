// vr_filestamp.hpp -- a file's date asked of the disk on the pool, for the watches the main thread keeps on a file
// every second or so (vr_blender_link, vr_armour_watch): a disk that is busy, asleep or held by a Windows snapshot (a
// restore point) can hold such a question for milliseconds, or seconds, and the frame does not wait for it.

#pragma once

#include "vr_files.hpp"
#include "vr_jobs.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::files
{

class StampAsk
{
public:
    // Asks for the file's date; nothing while the last question is on its way.
    void ask(const char* path)
    {
        if (pending_)
        {
            return;
        }
        // The worker needs its own snapshot even if the caller changes game or reuses its buffer.
        path_.clear();
        path_ += path;
        pending_ = true;
        if (jobs::Pool* pool = jobs::pool())
        {
            task_.post(*pool, query, this);
        }
        else
        {
            query(this);
        }
    }

    // True once for each answer: the date (0: no such file) in `stamp`. The file may have changed since.
    [[nodiscard]] bool take(za::I64& stamp)
    {
        if (!pending_ || !task_.ready())
        {
            return false;
        }
        stamp    = stamp_;
        pending_ = false;
        return true;
    }

private:
    static void query(void* context)
    {
        auto& self  = *static_cast<StampAsk*>(context);
        self.stamp_ = lastWriteTime(self.path_.cStr());
    }

    za::String path_;
    za::I64    stamp_{0};
    bool       pending_{false};
    jobs::Task task_; // destroyed first, joins before the snapshot goes away
};

} // namespace qvr::files
