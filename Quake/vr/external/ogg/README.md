# libogg (vendored)

Xiph.Org's Ogg container library, BSD-3 (`COPYING`; authors: `AUTHORS`).

- Upstream: https://xiph.org/ogg, release `1.3.6`
- Archive: `libogg-1.3.6.tar.xz` (https://downloads.xiph.org/releases/ogg/), SHA-256
  `5c8253428e181840cd20d41f3ca16557a9cc04bad4a3d04cce84808677fa1061`
- Kept, unchanged: `include/ogg/ogg.h`, `include/ogg/os_types.h` (its Windows branch needs no generated
  `config_types.h`), `src/framing.c`, `src/bitwise.c`, `src/crctable.h`. Left out: the build files, the tests, the
  documentation.

Used by opusfile (`external/opusfile`: Opus music), in place of `libogg-0.dll`, which the Windows build shipped before
(Ogg Vorbis music is stb_vorbis', which reads Ogg itself). Built as a static library, always optimised, warnings off:
`Quake/vr/codecs.cmake` (`qvr_ogg`, Windows with clang-cl only). The release package ships `COPYING` as
`licenses/ogg.txt`.
