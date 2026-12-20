# opusfile (vendored)

Xiph.Org's library for Opus files (Ogg Opus), BSD-3 (`COPYING`; authors: `AUTHORS`).

- Upstream: https://opus-codec.org (https://github.com/xiph/opusfile), release `0.12`
- Archive: `opusfile-0.12.tar.gz` (https://downloads.xiph.org/releases/opus/), SHA-256
  `118d8601c12dd6a44f52423e68ca9083cc9f2bfe72da7a8c1acb22a80ae3550b`
- Kept: `include/opusfile.h`, `src/opusfile.c`, `info.c`, `internal.c`, `internal.h`, `stream.c` (its file and memory
  streams), `winerrno.h`. Left out: `http.c` and `wincerts.c` (opusurl: no streaming from the network), the examples,
  the build files, the documentation.
- **Patched:** upstream commit 0a4cd796df5b030cb866f3f4a5e41a4b92caddf5 (2022-09-07, CVE-2022-47021: a NULL
  dereference in `op_get_data` and `op_open1` when `ogg_sync_buffer` fails), applied by hand: its two checks,
  `if(OP_UNLIKELY(buffer==NULL))return OP_EFAULT;`, after each `ogg_sync_buffer` call in `src/opusfile.c`.
- Ours: `OP_HAVE_LRINTF` (as its configure sets it on Windows): `Quake/vr/codecs.cmake`.

Used by `Quake/snd_opus.c` (Opus music: `music/trackNN.opus`), in place of `libopusfile-0.dll` and `libopus-0.dll`,
which the Windows build shipped before. Its Opus decoder is the tree's (`external/opus`, 1.6.1, voice chat's): against
the old DLL's libopus a low-bitrate mono file decodes differently (2966 steps of 32768 at most), and the same as
ffmpeg's libopus does (15 at most: staticlibs, 2026-12-20); a 96 kbit/s stereo one is within 8 steps of the DLL.
Built as a static library, always optimised, warnings off: `Quake/vr/codecs.cmake` (`qvr_opusfile`, Windows with
clang-cl only). Linux links the system's opusfile (pkg-config); the Quest's build has none. The release package ships
`COPYING` as `licenses/opusfile.txt`.
