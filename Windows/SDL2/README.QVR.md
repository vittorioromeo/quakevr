# Quake VR's changes to the vendored SDL2 headers

These headers are the official SDL2 Windows development release (see `WhatsNew.txt` for the version). Quake VR patches
them in one place; redo it after copying a new release over this folder.

- `include/SDL_endian.h`: the `#include <intrin.h>` block (MSVC's `_byteswap_*` for `SDL_Swap16/32/64`) is skipped
  under clang-cl (`&& !defined(__clang__)`). clang-cl takes the `__builtin_bswap*` branch below it, so the swaps are
  the same code; the block only cost parsing: `<intrin.h>` is every x86 intrinsic header (~250 ms), and it reached
  every file that includes `SDL_video.h`, `SDL_events.h`, `SDL_mouse.h` or `SDL_audio.h` (through `SDL_pixels.h` /
  `SDL_audio.h` -> `SDL_endian.h`). (includes-6, docs/vr-port/BUILD_SPEED.md "Includes".)

- `include/SDL_cpuinfo.h` (includes-7): under clang-cl (`_MSC_VER` and `__clang__`) the `#include <intrin.h>` of the
  MSVC block and the intrinsic headers after it (`mm3dnow.h`, `immintrin.h` or `mm/xmm/emm/pmmintrin.h`) are skipped.
  SDL's own declarations need none of them (the CPU queries are plain functions); they were there for code that wants
  intrinsics after `SDL.h`, and no Quake VR file relies on that (a syntax-only compile of every engine/VR file passes).
  The `__MMX__` / `__SSE__` / `__SSE2__` / `__SSE3__` defines of that block are kept, so every `#if` after it sees the
  same macros. `SDL.h` (`q_sdl.h`: the platform layers, the OpenXR backend files) no longer parses every x86
  intrinsic header (~250 ms a file). Proof: obj_compare of the SDL.h users against the branch point, byte-identical.
