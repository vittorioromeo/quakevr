# curl (vendored: the part of libcurl the Windows build uses)

Daniel Stenberg's transfer library and contributors', the curl licence (MIT-like: `COPYING`).

- Upstream: https://curl.se, release `8.24.0`
- Archive: `curl-8.24.0.tar.xz` (curl.se's download page), SHA-256
  `fc2186817a3966cc99567da5d7284bcd5ed0538d654a634f666ebeeeebe4b174` (as GitHub's release `curl-8_24_0` gives it)
- Vendored, unchanged: the files of `lib/` that hold code with our settings (117 of the release's 193) and the headers
  they include, `include/curl`, `COPYING`. Not vendored: the other TLS libraries' and protocols' files, the command-line
  tool, the tests, the documentation, the build scripts.
- Ours: `qvr/curl_config.h`, the settings. HTTP and HTTPS only; Windows' own TLS (Schannel) and certificate store, so no
  certificate bundle to ship; names looked up on a thread; no logins but a proxy's Basic one; no cookies, no HTTP/2.
- No zlib: the engine asks for gzipped text itself and unpacks it with miniz (`Quake/vr/iw/filelist_downloadgzip.c`).

Used by `Quake/filelist.c` (`Download`: the Map Library, the add-on list, the update check, the relight tool), in place of
`libcurl.dll` and `libz.dll`, which the Windows build shipped before. Built as a static library, always optimised
(NDEBUG), Debug builds too, warnings off: `Quake/vr/vr.cmake` (`qvr_curl`, Windows with clang-cl only). Linux links the
system's libcurl; the Quest's build has no curl. The release package ships `COPYING` as `licenses/curl.txt`
(`Windows/package-quakevr.ps1`).

## Updating

Unpack the new release, compile its `lib/Makefile.inc` files with `qvr/curl_config.h` and the defines of `vr.cmake`, and
take those whose object defines a symbol, plus every header they include (`/showIncludes`). Read the release's
`lib/curl_config-cmake.h.in` for new `CURL_DISABLE_*` settings. Security notices: https://curl.se/docs/security.html.
