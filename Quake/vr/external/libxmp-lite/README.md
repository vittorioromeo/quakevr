# libxmp-lite (vendored)

Claudio Matsuoka's and Hipolito Carraro Jr's Extended Module Player library, its lite subset (MOD, S3M, XM and IT),
the MIT licence (in its `README`, which the release package ships as `licenses/libxmp-lite.txt`).

- Upstream: https://github.com/libxmp/libxmp, release `4.7.4` (libxmp-lite)
- Archive: `libxmp-lite-4.7.4.tar.gz` (the release's assets on GitHub), SHA-256
  `d4b6108b6e8c7ecc106403bc4bab28fb46686867a7b5247567371ad557634c12`
- Kept, unchanged: `include/libxmp-lite/xmp.h`, `src` and `src/loaders` (sources and headers; `md5.c`, which its
  build leaves out, left out too), `README`. Left out: the build files, the tests, the Android files.
- Ours: `LIBXMP_STATIC` (public), `LIBXMP_CORE_PLAYER`, `_USE_MATH_DEFINES`: `Quake/vr/codecs.cmake`.

Used by `Quake/snd_xmp.c` (tracker music: `music/trackNN.mod`, `.s3m`, `.xm`, `.it`; Unreal's `.umx` through
snd_umx.c), in place of `libxmp.dll` (libxmp 4.6.0, every format), which the Windows build shipped before: the
engine never asked for its other formats (bgmusic.c). A MOD decodes to the same samples as with the DLL. Its rewind
(every music track loops) starts the player again (snd_xmp.c): 4.7's seek to the start left the notes playing at that
moment sounding for about 2 ms. Built as a static library, always optimised, warnings off: `Quake/vr/codecs.cmake`
(`qvr_xmp`, Windows with clang-cl only). Linux links the system's libxmp (pkg-config); the Quest's build has none.
