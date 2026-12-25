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
        if (!answer_.valid())
        {
            answer_ = jobs::async([p = za::String{path}] { return lastWriteTime(p.cStr()); });
        }
    }

    // True once for each answer: the date (0: no such file) in `stamp`. The file may have changed since.
    [[nodiscard]] bool take(za::I64& stamp)
    {
        if (!answer_.ready())
        {
            return false;
        }
        stamp = answer_.get();
        return true;
    }

private:
    jobs::Future<za::I64> answer_;
};

} // namespace qvr::files
