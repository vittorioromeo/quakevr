# Dedicated host on Windows

A current guide: building, running and testing the server without a client (`qvr-dedicated.exe`). Use the build tools of
[BUILD_SPEED.md](BUILD_SPEED.md) from the repository root.

~~~powershell
cmake --preset dedicated
cmake --build --preset dedicated --parallel 4
build/win-dedicated/qvr-dedicated.exe --version
py -3 Misc/quakevr/dedicated_smoke.py build/win-dedicated/qvr-dedicated.exe
~~~

The version check exits before startup. The smoke test uses a generated temporary pack to start a loopback host, execute
a `server.cfg` and quit without installed game data. For a game, point the host at the installation containing id1 and
quakevr.

~~~powershell
build/win-dedicated/qvr-dedicated.exe -basedir C:/Games/Quake -game quakevr -dedicated 4 +map e1m1
~~~

Omit both -dedicated and the count to use eight slots. The ordinary executable still accepts -dedicated. Both hosts use
the same server ticks. A listen host continues to gather local input, send moves, run the simulation and consume the
resulting state in the original frame order.

To test a separate host with regular clients, use the [multiplayer harness](../../Misc/quakevr/mp/mp_test.py) with its
usual game data and client options.

~~~powershell
py -3 Misc/quakevr/mp/mp_test.py --server-exe build/win-dedicated/qvr-dedicated.exe coop
~~~

The dedicated preset excludes `qvr_client`, `qvr_engine_client`, ImGui, Opus/RNNoise, OpenXR, the wrist game, DLSS,
optional playback codecs, and the renderer. The architecture workflow builds and starts the standalone dedicated executable on
Windows, checks that no client objects or graphics/OpenXR/audio DLLs are linked or imported, and runs the loopback smoke
test.

The Windows workflow also runs the regular executable with `-dedicated`. Both hosts must register
`vr_cache_info`, `vr_geomod_dump`, `vr_geomodx_dump` and `vr_scenario` without attaching a local view.
The dedicated import check requires the linked executable and llvm-readobj.

With tests enabled, pass --contacts after the executable path to run the map-free player, torch and hose regressions. CI
runs this on both Windows hosts.
