# Quake VR's changes to the vendored SDL2 headers

These headers are the official SDL2 Windows development release (see `WhatsNew.txt` for the version). Quake VR patches
them in one place; redo it after copying a new release over this folder.

- `include/SDL_endian.h`: the `#include <intrin.h>` block (MSVC's `_byteswap_*` for `SDL_Swap16/32/64`) is skipped
  under clang-cl (`&& !defined(__clang__)`). clang-cl takes the `__builtin_bswap*` branch below it, so the swaps are
  the same code; the block only cost parsing: `<intrin.h>` is every x86 intrinsic header (~250 ms), and it reached
  every file that includes `SDL_video.h`, `SDL_events.h`, `SDL_mouse.h` or `SDL_audio.h` (through `SDL_pixels.h` /
  `SDL_audio.h` -> `SDL_endian.h`). (includes-6, docs/vr-port/BUILD_SPEED.md "Includes".)

`SDL_cpuinfo.h` (through `SDL.h`) still includes `<intrin.h>`: files that need all of SDL include `q_sdl.h`, and the
others include the SDL headers they call.
