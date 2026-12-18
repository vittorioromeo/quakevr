# light.exe (ericw-tools 2.0.0-alpha11-qvr2, Windows, x64)

The `light` the game's relighting runs (Graphics > Relighting, the installer's relight of the official maps:
`Quake/vr/vr_relight.cpp`), shipped in the package as `quakevr\tools\ericw-tools\` (`Windows/package-quakevr.ps1`
copies this folder, with `Misc/quakevr/ericw-tools-NOTICE.txt` as `NOTICE.txt`). It is ericw-tools 2.0.0-alpha11's
`light` with a few patches: with bounced light (the game's default, `vr_relight_bounce 1.2`) a relight takes a fraction
of the time (below), and two runs write the same bytes. The game passes `-bounceextra 2` whenever it relights with bounced light (`vr_relight_bounceextra`, default 2;
0: stock behaviour), and only to a `light.exe` that has the option (stock ericw-tools would stop at it).

- **Source:** https://github.com/vittorioromeo/ericw-tools, branch `qvr-fast`: six commits on top of upstream
  `ericwa/ericw-tools` tag `2.0.0-alpha11` (`c243aa34`), the same changes as `patches/` here (`git am` applies them to
  the tag), tagged `2.0.0-alpha11-qvr2` (`28256cc7`). The Corresponding Source of these binaries is also offered as
  `ericw-tools-2.0.0-alpha11-qvr2-src.zip` (the tag's source with its submodules, the patches committed, `patches\`
  and `README-qvr.md`) on the support-files release `assets-2026-11-17` beside the Windows zip
  `ericw-tools-2.0.0-alpha11-qvr2-win64.zip` the game's Download ericw-tools fetches (docs/vr-port/RELEASING.md,
  "Support files"). qvr1's two zips (tag `2.0.0-alpha11-qvr1`, `4e0f8c9f`) stay there: older releases link them.
- **`0001`, deterministic lightmap packing:** each face's lightmap gets its place in the file in face order once all
  faces are lit, not in the order the threads finish: two runs with the same input write byte-identical
  `.bsp`/`.lit`/`.lux`. It also adds the options below (all off by default).
- **`0001` + `0002`, `-bounceextra N`:** in the indirect (bounced light) pass, each (E/N) x (E/N) block of a face's
  `-extra E` samples traces its bounced light from the one unoccluded sample nearest the block's centre and shares it
  with the block (each sample keeps its own direct light and ambient occlusion; samples on another face or normal, or
  off the grid, are traced alone). With `-extra4 -bounceextra 2` the bounce pass was about 2x faster (qvr1); the lightmaps
  change by a mean of 0.25-0.31 per byte (of 255), 0.3-0.7% of bytes by more than 2, a few small faces up to ~17; the
  `.lux` and the light grid are unchanged. Experimental, unused by the game: `-rtpackets N` (occlusion rays in
  packets: under 10% faster, not bit-exact) and `-bouncegate G` (visibly darker: rejected).
- **`0004`, `0005` (new in qvr2), the same bytes faster:** the light grid's lights and the bounced light's faces and
  samples are laid out in arrays, and those too far or facing away dropped four at a time before the exact test; dirt
  is worked out once a face; a ray that clearly crosses the triangle that blocked an earlier one isn't traced
  (`-occludercache`, on; 0: off; 2: each such answer checked with a trace). With the same options the `.bsp`, `.lit` and
  `.lux` are qvr1's, byte for byte (e1m1, e3m5 and ad_mountain with the game's options; Quake 2 maps not tried).
- **`0003`, `0006`, the version label:** `2.0.0-alpha11-qvr2` (set in `CMakeLists.txt`, so a build from the source zip
  prints it too: `light` prints `---- light / ericw-tools 2.0.0-alpha11-qvr2 ----` at its start).
- **Times**, qvr1 -> the trial build of `0004` and `0005` (2026-12-18, the same patches before the version label),
  medians of 5 runs (ad_mountain 3) interleaved on an otherwise idle PC, the game's inputs and default options with the
  light grid; 8 and 4 threads pinned to as many P-cores:

  | Map | 31 threads | 8 threads | 4 threads |
  |---|---|---|---|
  | e1m1 | 2.33 -> 1.35 s | 4.45 -> 2.70 s | 8.51 -> 5.17 s |
  | e3m5 | 6.75 -> 2.66 s | 11.08 -> 6.45 s | 19.52 -> 10.81 s |
  | ad_mountain | 44.24 -> 18.09 s | 53.77 -> 25.39 s | 95.98 -> 42.46 s |

  ad_mountain's times swing between sessions (qvr1 24 to 46 s), the ratio stayed 2.4 to 2.5. The game no longer asks for
  the light grid, which saves that step too (0.14, 0.40 and 2.85 s of the new times at 31 threads). qvr1 against stock
  2.0.0-alpha11 (2026-11-17, 31 threads): e1m1 8 -> 4 s, e3m5 21 -> 8.5 s, ad_mountain 95-113 -> 50 s.
- **Output** without `-bounceextra` (and the experimental options) is the same light as stock 2.0.0-alpha11: a face by
  face comparison of the `.bsp` lighting, `.lit` and `.lux` (e1m1 and e3m5, with and without bounce) finds 0 bytes
  different and the same light grid; the files differ only in the lightmaps' order (the packing above).
- **Built with** VS 2026 (MSVC 14.52 x64, its CMake and Ninja; qvr1: VS 2022), Embree 4.4.0 and oneTBB 2021.11.0 (their release archives),
  Release, from the source zip's tree:
  `cmake -S <src> -B build -GNinja -DCMAKE_BUILD_TYPE=Release -DENABLE_LIGHTPREVIEW=OFF -DDISABLE_TESTS=ON
  -DDISABLE_DOCS=ON -Dembree_DIR=<embree-4.4.0>\lib\cmake\embree-4.4.0 -DTBB_DIR=<oneapi-tbb-2021.11.0>\lib\cmake\tbb`,
  then `cmake --build build --target light`. The DLLs are those of ericw-tools' own
  `ericw-tools-2.0.0-alpha11-win64.zip`, unchanged. It imports the same functions of the Visual C++ runtime as qvr1 and
  runs with the 14.44 runtime, the oldest the installer accepts (tested).

| File | Bytes | SHA-256 |
|---|---|---|
| `light.exe` | 1,250,816 | `2b6f8352e50f2d8290f789685fb20857d7bb5cb24a7b62b3607dc2e588613e3c` |
| `embree4.dll` | 37,316,096 | `5544154cb033375ef03ce07804bdfe5153a588607f0fa0a23764a3863983c732` |
| `tbb12.dll` | 318,080 | `68c07bc7c2161637f37f11ebf4af5be2f940138cbcaa717bb71282fd55a827ef` |
| `tbbmalloc.dll` | 115,040 | `a53efbc0f996ed45575571b7f65c62856ba890a705ff639d4e701061c7063f8c` |

**Licences.** ericw-tools is GPL-3.0-or-later (`gpl_v3.txt`; Copyright (C) Eric Wasylishen, Kevin Shanahan (Tyrann),
David Walton (Spike) and the ericw-tools contributors; the patches Copyright (C) Vittorio Romeo); its source is at the
link above. `light.exe` runs as a separate program and is never linked into Quake VR. Embree (`embree4.dll`) and oneTBB
(`tbb12.dll`, `tbbmalloc.dll`): Copyright (C) Intel Corporation, Apache-2.0 (`LICENSE-embree.txt`, the same text for
both), which allows redistributing the binaries with the licence text, as ericw-tools' own release does.

To use another `light`: `vr_relight_tool <path>` in the game, `--light` for `Misc/quakevr/relight_maps.py`,
`QVR_ERICW_TOOLS=<folder>` for the packaging. Stock ericw-tools 2.0.0-alpha11 works too (the game then relights at
the full cost of the bounce and says so in the console).
