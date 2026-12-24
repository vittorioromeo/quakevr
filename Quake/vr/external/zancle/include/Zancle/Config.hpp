#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Zancle version
////////////////////////////////////////////////////////////
#define ZA_VERSION_MAJOR      3
#define ZA_VERSION_MINOR      1
#define ZA_VERSION_PATCH      0
#define ZA_VERSION_IS_RELEASE false


////////////////////////////////////////////////////////////
// Identify the operating system
// see https://sourceforge.net/p/predef/wiki/Home/
////////////////////////////////////////////////////////////
#if defined(_WIN32)

    // Windows
    #define ZA_SYSTEM_WINDOWS
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif

#elif defined(__APPLE__) && defined(__MACH__)

    // Apple platform, see which one it is
    #include "TargetConditionals.h"

    #if TARGET_OS_OSX
        #define ZA_SYSTEM_MACOS

    #else

        // Unsupported Apple system
        #error This Apple operating system is not supported by Zancle library

    #endif

#elif defined(__unix__)

    // UNIX system, see which one it is
    #if defined(__ANDROID__)

        // Only the utility modules (`zancle-system`), and without CMake support
        #define ZA_SYSTEM_ANDROID

    #elif defined(__linux__)
        #define ZA_SYSTEM_LINUX
        #define ZA_SYSTEM_LINUX_OR_BSD

    #elif defined(__FreeBSD__) || defined(__FreeBSD_kernel__)
        #define ZA_SYSTEM_FREEBSD
        #define ZA_SYSTEM_LINUX_OR_BSD

    #elif defined(__OpenBSD__)
        #define ZA_SYSTEM_OPENBSD
        #define ZA_SYSTEM_LINUX_OR_BSD

    #elif defined(__NetBSD__)
        #define ZA_SYSTEM_NETBSD
        #define ZA_SYSTEM_LINUX_OR_BSD

    #elif defined(__EMSCRIPTEN__)
        #define ZA_SYSTEM_EMSCRIPTEN

    #else

        // Unsupported UNIX system
        #error This UNIX operating system is not supported by Zancle library

    #endif

#else

    // Unsupported system
    #error This operating system is not supported by Zancle library

#endif


////////////////////////////////////////////////////////////
// Ensure minimum C++ language standard version is met
////////////////////////////////////////////////////////////
// MSVC reports the standard via `_MSVC_LANG` (`__cplusplus` needs `/Zc:__cplusplus`); clang-cl
// defines `_MSVC_LANG` too, but with an older value, and reports the standard via `__cplusplus`
// clang-format off
#if defined(_MSC_VER) && !defined(__clang__)
    #define ZA_PRIV_CPLUSPLUS _MSVC_LANG
#else
    #define ZA_PRIV_CPLUSPLUS __cplusplus
#endif

#if ZA_PRIV_CPLUSPLUS < 202302L
    #error "Enable C++23 or newer for your compiler (e.g. -std=c++23 for GCC/Clang or /std:c++23 for MSVC)"
#endif

#undef ZA_PRIV_CPLUSPLUS
// clang-format on


////////////////////////////////////////////////////////////
// Portable debug macro
////////////////////////////////////////////////////////////
#if !defined(NDEBUG) && !defined(ZA_DEBUG)

    #define ZA_DEBUG

#endif


////////////////////////////////////////////////////////////
// Helpers to create portable import / export macros for each module
////////////////////////////////////////////////////////////
#if !defined(ZA_STATIC)

    #if defined(ZA_SYSTEM_WINDOWS)

        // Windows compilers need specific (and different) keywords for export and import
        #define ZA_API_EXPORT __declspec(dllexport)
        #define ZA_API_IMPORT __declspec(dllimport)

        // For Visual C++ compilers, we also need to turn off this annoying C4251 & C4275 warning
        #ifdef _MSC_VER

            #pragma warning(disable : 4251) // Using standard library types in our own exported types is okay
            #pragma warning(disable : 4275) // Exporting types derived from the standard library is okay

        #endif

    #else // Linux, FreeBSD, macOS

        // GNU attribute syntax rather than `[[gnu::visibility]]`: like `__declspec`, it may appear among
        // the decl-specifiers (e.g. `static ZA_SYSTEM_API void f();`), where GCC rejects standard attributes
        #define ZA_API_EXPORT __attribute__((visibility("default")))
        #define ZA_API_IMPORT __attribute__((visibility("default")))

    #endif

#else

    // Static build doesn't need import/export macros
    #define ZA_API_EXPORT
    #define ZA_API_IMPORT

#endif


////////////////////////////////////////////////////////////
// Portable import / export macro for the aggregate `zancle-system` library
// (i.e. all utility modules: Base, Trait, Math, Vocabulary, Random,
// Container, Algorithm, String, Geometry, Chrono, Concurrency, Fmt, IO,
// Reflection, Scn, Err, Lifetime, Mixin). Defined here in Config.hpp so
// callers don't need to pull in a per-module Export.hpp.
////////////////////////////////////////////////////////////
#if defined(ZA_SYSTEM_EXPORTS)
    #define ZA_SYSTEM_API ZA_API_EXPORT
#else
    #define ZA_SYSTEM_API ZA_API_IMPORT
#endif


////////////////////////////////////////////////////////////
// ODR Violation Detection Mechanism
////////////////////////////////////////////////////////////
extern "C"
{
#ifdef ZA_ENABLE_LIFETIME_TRACKING
    extern ZA_SYSTEM_API void zancleInternalAbiCheckLifetimeTrackingEnabled();
#else
    extern ZA_SYSTEM_API void zancleInternalAbiCheckLifetimeTrackingDisabled();
#endif
}


#if defined(_MSC_VER) && defined(ZA_STATIC)

    // The linker compares these values between object files, in optimized builds too, and programs that use only
    // the headers need no symbol of `zancle-system`. DLLs are not compared: shared builds use the symbols above.
    #ifdef ZA_ENABLE_LIFETIME_TRACKING
        #pragma detect_mismatch("ZA_ENABLE_LIFETIME_TRACKING", "1")
    #else
        #pragma detect_mismatch("ZA_ENABLE_LIFETIME_TRACKING", "0")
    #endif

#else

namespace za::priv
{
////////////////////////////////////////////////////////////
// The names depend on the setting: the linker keeps only one definition of an inline entity, so with equal names a
// source file with another setting than the first one would go unnoticed
    #ifdef ZA_ENABLE_LIFETIME_TRACKING
inline namespace lifetimeTrackingEnabled
    #else
inline namespace lifetimeTrackingDisabled
    #endif
{
////////////////////////////////////////////////////////////
    #ifdef ZA_ENABLE_LIFETIME_TRACKING
inline void (*const abiCheckFuncPtr)() = &zancleInternalAbiCheckLifetimeTrackingEnabled;
    #else
inline void (*const abiCheckFuncPtr)() = &zancleInternalAbiCheckLifetimeTrackingDisabled;
    #endif

////////////////////////////////////////////////////////////
struct [[maybe_unused]] ABICheckTrigger
{
    ABICheckTrigger()
    {
        // The pointer itself is `volatile`, so that optimized builds keep the store, and with it the symbol reference
        [[maybe_unused]] auto* volatile dummy = reinterpret_cast<void*>(abiCheckFuncPtr);
    }
};

////////////////////////////////////////////////////////////
[[maybe_unused]] inline volatile za::priv::ABICheckTrigger abiCheckTrigger;

} // inline namespace
} // namespace za::priv

#endif
