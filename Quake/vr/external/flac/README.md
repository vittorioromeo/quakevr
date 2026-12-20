# FLAC (vendored: libFLAC's decoder)

Xiph.Org's Free Lossless Audio Codec, the Xiph licence (BSD-3-like: `COPYING.Xiph`; authors: `AUTHORS`).

- Upstream: https://xiph.org/flac, release `1.5.0`
- Archive: `flac-1.5.0.tar.xz` (https://downloads.xiph.org/releases/flac/), SHA-256
  `f2c1c76592a82ffff8413ba3c4a1299b6c7ab06c734dee03fd88630485c2b920`
- Kept, unchanged: `include/FLAC/*.h`, the `include/share` headers the decoder includes, the decoder's sources from
  `src/libFLAC` (bitmath, bitreader, cpu, crc, fixed, float, format, lpc, md5, memory, stream_decoder; `deduplication/*.c`, which bitreader.c includes) and their
  `include/private` and `include/protected` headers, `src/share/win_utf8_io/win_utf8_io.c` (its file names on Windows).
  Left out: the encoder, the metadata editing API, Ogg FLAC, libFLAC++, the programs, the tests, the documentation.
- Ours: `qvr/config.h`, what FLAC's CMake would write for Windows x64 (no Ogg, the x86 intrinsics on).

Used by `Quake/snd_flac.c` (FLAC music: `music/trackNN.flac`), in place of `libFLAC-8.dll` (FLAC 1.3.0), which the
Windows build shipped before. Built as a static library, always optimised, warnings off: `Quake/vr/codecs.cmake`
(`qvr_flac`, Windows with clang-cl only). Linux links the system's libFLAC (pkg-config); the Quest's build has none.
The release package ships `COPYING.Xiph` as `licenses/flac.txt`.
