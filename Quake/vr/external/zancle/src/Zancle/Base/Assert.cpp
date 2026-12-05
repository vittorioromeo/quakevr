// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/Base/Assert.hpp"

#include "Zancle/Config.hpp" // IWYU pragma: keep

#ifdef ZA_DEBUG

    #include "Zancle/Base/Abort.hpp"
    #include "Zancle/Base/StackTrace.hpp"

    #include <cstdio>

#endif


namespace
{
////////////////////////////////////////////////////////////
constinit za::AssertHandler assertHandler = nullptr; // `nullptr`: default handling

////////////////////////////////////////////////////////////
// A failed assertion within the handler gets the default handling, instead of recursing
constinit thread_local bool inHandler = false;

} // namespace


namespace za
{
////////////////////////////////////////////////////////////
AssertHandler setAssertHandler(const AssertHandler handler) noexcept
{
    const AssertHandler previous = assertHandler;
    assertHandler                = handler;
    inHandler                    = false; // a handler that left by `longjmp` can handle failures again
    return previous;
}

} // namespace za


#ifdef ZA_DEBUG

namespace za::priv
{
////////////////////////////////////////////////////////////
void assertFailure(const char* code, const char* file, const int line)
{
    if (const AssertHandler handler = assertHandler; handler != nullptr && !inHandler)
    {
        inHandler = true;

    #if defined(__cpp_exceptions) || defined(_CPPUNWIND) // `_CPPUNWIND`: MSVC
        // Not a scope guard: jumping over its destructor would make a `longjmp` out of the handler undefined
        try
        {
            handler(code, file, line); // normally does not return
        } catch (...)
        {
            inHandler = false;
            throw;
        }
    #else
        handler(code, file, line); // normally does not return
    #endif

        inHandler = false;
    }

    // Flush pending regular output first, as `abort()` does not flush stdio buffers
    std::fflush(stdout);

    // NOLINTNEXTLINE(modernize-use-std-print)
    std::fprintf(stderr, "\n[[ZANCLE ASSERTION FAILURE]]\n- %s:%d\n- ZA_ASSERT(%s);\n", file, line, code);

    printStackTrace();
    za::abort();
}

} // namespace za::priv

#endif
