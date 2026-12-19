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

## Remaining design work

1. Compare identical shots against leaning, seated and prone players on both host types. With vr_hit_player_shape 1, serverShape can use a drawn skeleton on a listen host. A dedicated server builds from the replicated pose. Use mode 2 as a comparison before replacing the default. Keep local visual feedback immediate.
2. Compare per-player contact results near hose bends and held flames. The local hose test can sample a curved visual hose, whereas the server fallback tests a straight tether. The held-torch self-contact callback requires a local view. Validate the game-side fallbacks before changing damage or interaction rules.
3. Keep shrinking the interactive imports and narrow optional callbacks as features change. The link gate cannot establish per-seat ownership or replication correctness. Keep the two seat matrices and dedicated play tests alongside it.
