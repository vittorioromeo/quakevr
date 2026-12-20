# Dedicated host review

Reviewed Neon's 14 commits from 19ada35e4f (exclusive) through b68ab639b1, then checked the resulting code on next at 1518448ca7. The review covered host lifetime, CMake targets, module boundaries, shared model and geometry helpers, track metadata, optional view callbacks and game tests.

## Findings fixed

1. **Standalone link failure.** A later hub change made game code call a client rendering module. The campaign buttons, replicated stat and listen-host display now share one local selection query. Guests still follow the replicated choice. The hub test switches campaigns and rejoins with a different local preference.
2. **Runtime dedicated mode.** The original regular executable started with -dedicated and listed zero matches for each of vr_cache_info, vr_geomod_dump, vr_geomodx_dump and vr_scenario. Registration now follows the runtime host mode. CI smoke-tests both executables with a synthetic pack.
3. **Mutable headset access.** The view bridge exposed the current client's mutable hands and could raise a fatal error without a view. Rope diagnostics use the selected player's move. The mock strike test requests only four vectors and can end cleanly without a sample. Client hand and wall queries are direct again. Negative compile tests cover both server and shared code.
4. **Missing observations.** The embedded-arm query initializes its outputs without a viewer. The bayonet diagnostic reports skipped grip measurements explicitly while retaining the server ownership check.
5. **Shutdown.** Removed the empty server download hook and duplicate client teardown calls. Downloads still stop before network teardown, and the server joins its workers on both host types.
6. **False green dependency checks.** Missing executables or inspection tools previously skipped the import check. CI now also rejects empty import data and client objects or archives in link inputs. Negative fixtures cover each case.

## Evidence and limits

- Windows builds with and without precompiled headers, release configurations with and without tests, dedicated optimized and Debug links, and Android arm64 native compilation.
- The build boundary suite checked 1,844 modules. The dedicated target builds without either client object library. Interactive builds retain 127 server-to-client references and 860 client imports from the server and mixed host. Shared code has zero direct references to either VR side in the interactive symbol check. No dependency ceilings increased.
- 292 checks passed across 16 local network runs. Dedicated startup and play ran on both executables. Other cases covered hub selection, co-op, both seat matrices, calibration, lag compensation, hoses, climbing, prop grips, disarm, geometry join, water, voice and body synchronization.
- The monkey_drop rope play passed seven checks. A mock crate strike finished a full movement cycle with unchanged health. This exercises the sample path only, without validating impact damage.
- The tests used local processes and simulated input. They do not measure headset latency or prove identical collision geometry on all hosts.

## Follow-up on host parity

1. **Player hits.** With a remote peer, the server uses the same pose reconstruction for everyone, including the host. The remote shot predictor and hit-zone overlay use the received pose, body scale and hit tolerance. The solver includes prone limbs, feet and lean. In offline play the exact local skeleton still refines the shape. This avoids changing local interaction timing. No packet layout or input buffering changed.
2. **Flames and hoses.** Map flames and held torches use the current carrier and hand. A local query runs in the owning seat. The network query tests the player's capsules and distinguishes the holding hand from the hand that can catch fire. Loose network hoses use the same 22 points from the model sockets for cutting and drawing, with a single midpoint floor probe. Local-only games keep the existing rope physics. The severed or relinked pair is checked before using a local sample.
3. **Interactive dependencies.** The server prepares a test wall and supplies trace and carve operations. The client owns the acoustic test simulation and scene. The object check removed 13 interactive imports (127 to 114), with no growth in reverse imports. The follow-up removed the final 114 direct imports. Interactive tests sample the local client through typed probes registered at startup. Rope diagnostics skip the view on a dedicated host. The build rejects any direct VR server-to-client import and still checks all 860 reverse imports against their separate inventory.

### Verification

Run the dedicated smoke script with --contacts against both Windows binaries. It uses synthetic data and checks the same 20 contact cases without a renderer. The host pose test also compares the actual drawn bones and shot results. The old prone fixture assumed a fixed upper limit on spine pitch. The revised check tests the configured hip height and the forward extension of the trunk because the chest rises with eye height. The split-screen fire test ignites a live strand instead of aiming a blast at the former hub layout.

The shared shapes are collision approximations. A networked avatar can still differ from the displayed animation during interpolation or a kick. A single floor probe cannot describe every step or ledge beneath a hose. Check those cases in live play before increasing the cost of the solver.
