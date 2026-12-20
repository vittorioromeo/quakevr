# mpg123 (vendored: libmpg123's decoder)

Michael Hipp's MPEG audio decoder, Thomas Orgis' and contributors' (`AUTHORS`), the LGPL 2.1 (`COPYING`).

- Upstream: https://www.mpg123.de, release `1.34.1`
- Archive: `mpg123-1.34.1.tar.bz2` (https://www.mpg123.de/download/), SHA-256
  `e96ff1978a60511fa2e23c06bcd056d81f57e2a11de7d3dcbbaca71975fcb0ad`; its signature
  (`mpg123-1.34.1.tar.bz2.sig`) checked good, by Thomas Orgis' key D021 FF8E CF4B E097 19D6 1A27 231C 4CBC 60D5 CAFE.
- Kept, unchanged: `src/libmpg123`'s headers and the sources mpg123's CMake port builds for a C-only decoder with
  16-bit output (parse, frame, format, dct64, equalizer, id3, optimize, readers, tabinit, libmpg123, index, layer1-3,
  ntom, synth, stringbuf, feature, lfs_wrap, dither), `src/common`'s headers, `src/compat` (compat.c, compat_str.c and
  their headers), `src/include/mpg123.h` and `fmt123.h`, `src/version.h`. Left out: the assembly decoders, libout123,
  libsyn123, the programs, the network code, the tests, the documentation.
- Ours: `qvr/config.h` (the portable C decoder in floating point, OPT_GENERIC and REAL_IS_FLOAT, with
  ACCURATE_ROUNDING; 16-bit output only; no ICY; no messages). Against the DLL's assembly decoder (staticlibs,
  2026-12-20): at most 4 steps of 32768 apart, the difference 73 dB below the music.

Used by `Quake/snd_mpg123.c` (MP3 music: `music/trackNN.mp3`), in place of `libmpg123-0.dll` (mpg123 1.22.4), which
the Windows build shipped before. Linked statically into the exe: the LGPL allows it with its notice and the source
offer the engine's own GPL source already meets (docs/vr-port/CREDITS.md). Built as a static library, always
optimised, warnings off: `Quake/vr/codecs.cmake` (`qvr_mpg123`, Windows with clang-cl only). Linux links the system's
libmpg123 (pkg-config); the Quest's build has none. The release package ships `COPYING` as `licenses/mpg123.txt`.
