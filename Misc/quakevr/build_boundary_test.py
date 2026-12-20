"""Compile positive and negative probes with the actual per-file definitions.
Run python Misc/quakevr/compile_db.py first (Windows clang-cl, no unity/PCH).
"""
import json
import re
from pathlib import Path
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]


def main():
    db = json.loads((ROOT / "compile_commands.json").read_text(encoding="utf-8"))

    # Compare real standalone compiler flags with every declaration. Catch a
    # missing object target or an accidental second side even for leaf units.
    declared = {}
    for line in (ROOT / "Quake/vr/modules.txt").read_text(encoding="utf-8").splitlines():
        fields = line.partition("#")[0].split()
        if fields:
            for name in fields[2:]:
                declared[ROOT / "Quake" / (name + ".cpp")] = fields[0].upper()
    # The native C build excludes inactive platform and audio variants.
    native = {Path(row["file"]) for row in db if Path(row["file"]).parent == ROOT / "Quake"
              and Path(row["file"]).suffix == ".c"}
    for line in (ROOT / "Quake/vr/engine_modules.txt").read_text(encoding="utf-8").splitlines():
        fields = line.partition("#")[0].split()
        if not fields:
            continue
        for name in fields[1:]:
            path = ROOT / "Quake" / (name + ".c")
            if path in native:
                native.remove(path)
                if fields[0] != "mixed":
                    declared[path] = fields[0].upper()
    if native:
        raise SystemExit(f"Unclassified C sources: {sorted(native)}")
    seen = set()
    for entry in db:
        path = Path(entry["file"])
        if path not in declared:
            continue
        flags = re.findall(r"-DQVR_(CLIENT|SERVER|SHARED)_TU\b", entry["command"])
        if flags != [declared[path]]:
            raise SystemExit(f"{path}: expected {declared[path]}, found {flags}")
        seen.add(path)
    if not seen or seen != declared.keys():
        raise SystemExit(f"Missing compilation units: {sorted(declared.keys() - seen)}\n"
                         "(files newer than compile_commands.json? python Misc/quakevr/compile_db.py writes it again)")
    print(f"PASS {len(seen)} modules have the declared side")

    def check(unit, text, expect=""):
        entry = next(row for row in db if Path(row["file"]) == ROOT / "Quake" / unit)
        flags, sep, _ = entry["command"].partition(" /Fo")
        if not sep or "clang-cl" not in flags.lower():
            raise SystemExit("Expected clang-cl flags from Misc/quakevr/compile_db.py")
        result = subprocess.run(flags + (" -fsyntax-only /TC -" if unit.endswith(".c") else " -fsyntax-only /TP -"), cwd=entry["directory"], input=text,
                                capture_output=True, encoding="utf-8", errors="replace")
        if (expect and (not result.returncode or expect not in result.stderr)) or (not expect and result.returncode):
            raise SystemExit(f"{unit}: expected {expect or 'successful compile'}\n{result.stderr[:1000]}")
        print(f"PASS {unit}: {expect or 'control compiled'}")

    for unit in ("cl_host.c", "cl_main.c", "cl_parse.c", "menu.c", "sbar.c", "in_sdl.c", "net_loop.c",
                 "gl_screen.c", "gl_rmain.c", "gl_rmisc.c", "image.c"):
        check(unit, '#include "server.h"', "server.h is unavailable")
    for unit in ("sv_main.c", "sv_user.c", "net_main.c", "net_dgrm.c", "pr_cmds.c", "pr_edict.c", "pr_exec.c",
                 "sv_debug.c", "sv_autosave.c"):
        check(unit, '#include "client.h"', "client.h is unavailable")
    for header in ("server.h", "client.h"):
        for unit in ("mathlib.c", "common.c", "cmd.c", "main_sdl.c", "con_print.c"):
            check(unit, f'#include "{header}"', f"{header} is unavailable")
    for unit in ("sv_user.c", "steam.c", "image_pixels.c", "alias_settings.c"):
        check(unit, '#include "image.h"', "Image loading and encoding belong to the client")
    for unit in ("sv_user.c", "cvar.c"):
        check(unit, '#include "vr/vr_api_client.h"', "Wrong side for vr_api_client.h")
    for unit in ("gl_sky.c", "cvar.c"):
        check(unit, '#include "vr/vr_api_progs.h"', "Wrong side for vr_api_progs.h")
        check(unit, '#include "vr/vr_api_coopsave.h"', "Coop save slots belong to the server")
    client = "vr/vr_lighter.cpp"
    check("vr/vr_timescale_server.cpp", '#include "vr_timescale_tracking.hpp"', "Controller filters belong to the headset")
    check("vr/vr_timescale_server.cpp", '#include "vr_timescale.hpp"\nauto lag = &qvr::timescale::handLag;', "no member named 'handLag'")
    # Pose and model interfaces must also compile outside of a renderer TU with no PCH.
    for header in ("vr_ragdoll.hpp", "vr_rigpose.hpp", "vr_rig2.hpp", "vr_rigdata.hpp", "vr_ragdoll_server.hpp"):
        check("vr/vr_ragdoll_server.cpp", f'#include "{header}"\n'
              '#if defined(GL_MODEL_H) || defined(_QUAKE_RENDER_H)\n#error Unexpected renderer dependency\n#endif\n')
    rag = '#include "vr_ragdoll_server.hpp"\n'
    check("vr/vr_ragdoll_server.cpp", rag + "auto snapshot = &qvr::ragdoll::server::serverPose;")
    check(client, rag + "auto snapshot = &qvr::ragdoll::server::serverPose;", "no member named 'serverPose'")
    check(client, rag + "auto render = &qvr::ragdoll::skinnedVertices;")
    check("vr/vr_ragdoll_server.cpp", rag + "auto render = &qvr::ragdoll::skinnedVertices;", "no member named 'skinnedVertices'")
    check("vr/vr_ragdoll_server.cpp", rag + "auto incoming = &qvr::ragdoll::publishNet;", "no member named 'publishNet'")
    trace = '#include "vr_trace_client.hpp"\n'
    check(client, trace + "auto hullQuery = &SV_HullPointContents;")
    check(client, trace + "auto liveTrace = &SV_Move;", "undeclared identifier 'SV_Move'")
    check(client, trace + "auto liveClip = &SV_ClipMoveToEntity;", "undeclared identifier 'SV_ClipMoveToEntity'")
    check("vr/vr_toolgun.cpp", '#include "vr_toolgun_local.hpp"\nauto currentToolSeat = &qvr::toolgun::local::tg;', "tg")
    check("vr/vr_brushes.cpp", '#include "vr_carve_observations.hpp"', "Carve observations require an interactive test")
    check("vr/vr_brushes.cpp", '#include "vr_replica_publish.hpp"', "Servers cannot publish replica map state")
    check(client, '#include "vr_map_publish.h"', "Client views cannot publish authoritative map state")
    check(client, '#include "vr_moveguard.hpp"', "Use vr_move_limits.hpp for prediction")
    check(client, '#include "vr_bot_pose.hpp"', "Bot poses belong to server simulation")
    check(client, '#include "vr_engine_server.hpp"', "Server engine functions are unavailable")
    player = '#include "vr_progs.hpp"\n'
    check("vr/vr_server.cpp", player + "auto lookup = &qvr::progs::loopbackPlayer;")
    for retired in ("localPlayer", "playerEdict", "seatPlayer", "hostSlot"):
        check("vr/vr_server.cpp", player + f"auto lookup = &qvr::progs::{retired};", "no member named")
    check("vr/vr_server.cpp", '#include "vr_visor.hpp"', "Visor belongs to the client")
    check("vr/vr_server.cpp", '#include "vr_trace_client.hpp"', "Client-only header")
    check(client, '#include "server.h"', "server.h is unavailable")
    check("vr/vr_server.cpp", '#include "client.h"', "client.h is unavailable")
    for header in ("client.h", "server.h"):
        check("vr/vr_handfit.cpp", f'#include "{header}"', header + " is unavailable")
    for header in ("server.h", "client.h"):
        check("vr/vr_pmove.cpp", f'#include "{header}"', header + " is unavailable")
    check("vr/vr_pmove.cpp", '#include "vr_pmove.hpp"\n#include "q_edict_flags.h"\nstatic_assert(FL_ONGROUND == 512);')
    check("vr/vr_particles.cpp", trace + "auto liquid = &qvr::worldtrace::clientLiquidContents;")
    check("vr/vr_particles.cpp", '#include "vr_trace_server.hpp"', "Server-only header")
    check("vr/vr_box3d_step.cpp", '#include "vr_trace_server.hpp"\nauto liquid = &qvr::worldtrace::serverLiquidContents;')
    check("vr/vr_box3d_step.cpp", trace, "Client-only header")
    for unit in ("vr/vr_box3d_mesh.cpp", "vr/vr_box3d_hands.cpp"):
        check(unit, '#include "vr_magmount.hpp"\nauto mount = &qvr::magMountFor;')
        check(unit, '#include "vr_view.hpp"', "Client-only header")
    for header in ("server.h", "client.h"):
        check("vr/vr_magmount.cpp", f'#include "{header}"', header + " is unavailable")
    check("vr/vr_view.cpp", '#include "vr_svstatus.hpp"\nauto status = &qvr::svstatus::local;')
    check("vr/vr_view.cpp", '#include "server.h"', "server.h is unavailable")
    check("vr/vr_svstatus.cpp", '#include "client.h"', "client.h is unavailable")
    check("vr/vr_nethud.cpp", '#include "vr_netmove_server.hpp"', "Server-only movement API")
    check("vr/vr_nethud.cpp", '#include "vr_predict_server.hpp"', "Server-only prediction API")
    check("vr/vr_poselineup.cpp", '#include "vr_progs.hpp"', "Server-only header")
    check("vr/vr_poselineup_server.cpp", '#include "vr_view.hpp"', "Client-only header")
    for header in ("server.h", "client.h"):
        check("vr/vr_jobs.cpp", f'#include "{header}"', header + " is unavailable")
    check("vr/vr_netmove.cpp", '#include "vr_netmove_client.hpp"', "Client-only netmove API")
    check("vr/vr_netmove_client.cpp", '#include "vr_netsnap_server.hpp"', "Server-only netsnap API")
    for header in ("server.h", "client.h"):
        check("vr/vr_netmove_codec.cpp", f'#include "{header}"', header + " is unavailable")
    check("vr/vr_netsnap.cpp", '#include "vr_netsnap_client.hpp"', "Client-only snapshot API")
    check("vr/vr_netsnap_client.cpp", '#include "vr_netsnap_server.hpp"', "Server-only netsnap API")
    for header in ("server.h", "client.h"):
        check("vr/vr_netsnap_codec.cpp", f'#include "{header}"', header + " is unavailable")
    check("vr/vr_predict.cpp", '#include "vr_predict_client.hpp"', "Client-only prediction API")
    check("vr/vr_predict_client.cpp", '#include "vr_predict_server.hpp"', "Server-only prediction API")
    for header in ("server.h", "client.h"):
        check("vr/vr_predict_input.cpp", f'#include "{header}"', header + " is unavailable")
    check("vr/vr_verlet.cpp", trace, "Client-only header")
    check("vr/vr_verlet.cpp", '#include "vr_trace_server.hpp"', "Server-only header")
    check("vr/vr_meleeroom.cpp", '#include "server.h"', "server.h is unavailable")
    check("vr/vr_meleeroom_server.cpp", '#include "client.h"', "client.h is unavailable")
    for unit in ("vr/vr_hull.cpp", "vr/vr_brushes.cpp", "vr/vr_geomod_vis_server.cpp"):
        check(unit, '#include "client.h"', "client.h is unavailable")
    for unit in ("vr/vr_replica_map.cpp", "vr/vr_brush_upload.cpp"):
        check(unit, '#include "server.h"', "server.h is unavailable")
    for unit in ("vr/vr_geomod_vis.cpp", "vr/vr_worldcells.cpp","vr/vr_map_resources.cpp"):
        check(unit, '#include "server.h"', "server.h is unavailable")
        check(unit, '#include "client.h"', "client.h is unavailable")
    held = '#include "vr_weapons.hpp"\nauto held = &qvr::weapons::heldModel;'
    check("vr/vr_weapons_client.cpp", held)
    check("vr/vr_weapons.cpp", held, "heldModel")
    check("vr/vr_hull.cpp", held, "heldModel")
    for name in ("progs", "trace_hosted", "menu_server", "mpdownload_server", "gadgetlock_server"):
        check(f"vr/vr_{name}.cpp", '#include "client.h"', "client.h is unavailable")
    for name in ("progs_client", "trace", "seat", "hands", "flatplay", "menu", "menuui", "gadgetlock", "mpdownload"):
        check(f"vr/vr_{name}.cpp", '#include "vr_progs.hpp"', "Server-only header")
    check("vr/vr_progs.cpp", '#include "vr_local_motion_client.hpp"', "SeatCtx is client-only")
    for name in ("geomod", "geomoddoors", "geomod_sender", "blastcarve", "debris", "geomod_trace"):
        check(f"vr/vr_{name}.cpp", '#include "client.h"', "client.h is unavailable")
    for name in ("geomod_net", "carve_view", "geomoddoors_client", "geomod_trace"):
        check(f"vr/vr_{name}.cpp", '#include "server.h"', "server.h is unavailable")
    net = '#include "vr_geomod_net.hpp"\n'
    check("vr/vr_geomod_net.cpp", net + "auto f = &qvr::geomodnet::serverFrame;", "serverFrame")
    check("vr/vr_geomod_sender.cpp", net + "auto f = &qvr::geomodnet::parse;", "parse")
    for pose in ("roll", "situp", "lieback"):
        check(f"vr/vr_avatar_{pose}.cpp", '#include "server.h"', "server.h is unavailable")
    check("vr/vr_avatar_probe_server.cpp", '#include "client.h"', "client.h is unavailable")
    seat = '#include "vr_seat_ctx.hpp"\nusing namespace qvr; using namespace qvr::seat;\n'
    check(client, '#include "vr_seat.hpp"\nauto f = &qvr::seat::serverSlot;', "no member named 'serverSlot'")
    check(client, '#include "vr_solo.hpp"\nauto f = &qvr::solo::registerHost;', "no member named 'registerHost'")
    check(client, '#include "vr_mock_targets.hpp"\nauto f = &qvr::mocktargets::origin;', "no member named 'origin'")
    check(client, '#include "vr_gadgetlock.hpp"\nauto f = &qvr::gadgetlock::hostedHold;', "no member named 'hostedHold'")
    check("vr/vr_solo_server.cpp", '#include "client.h"', "client.h is unavailable")
    check("vr/vr_carvedecor.cpp", '#include "server.h"', "server.h is unavailable")
    check("vr/vr_carvedecor.cpp", '#include "client.h"', "client.h is unavailable")
    storage = seat + "using Store = PerSeat<int, Lifetime::Managed, Replication::Local>;\n"
    check(client, storage + "int f(Store& s, const SeatCtx& v) { return s.get(v); }")
    check(client, storage + "int f(Store& s) { return s.get(0); }", "SeatCtx")
    check(client, seat + "PerSeat<int> s;", "too few template arguments")
    check(client, seat + "PerSeat<int, Lifetime::Client> s;", "too few template arguments")
    check(client, seat + "PerSeat<int, Lifetime::Managed, Replication::Authoritative> s;",
          "authoritative state belongs to the server")
    for unit in ("vr/vr_server.cpp", "vr/vr_handfit.cpp"):
        check(unit, '#include "vr_seat.hpp"', "Local seat storage is client-only")
        check(unit, '#include "vr_bodyaction.hpp"\nqvr::bodyaction::State action;')
        check(unit, '#include "vr_bodyaction_view.hpp"', "Body action views are client-only")
        check(unit, '#include "vr_voice_wire.hpp"\nqvr::voicechat::Frame voice;')
        check(unit, '#include "vr_voicechat.hpp"', "Voice capture and playback belong to the client")
    for unit in (client, "vr/vr_handfit.cpp"):
        check(unit, '#include "vr_shared_world.hpp"', "Server world storage is unavailable")
    replica = '#include "vr_replicated_map.hpp"\nstruct Cells {}; void clear(){} qvr::mem::ReplicatedMap<Cells,clear> cells{"host","replica"};'
    check("vr/vr_worldcells.cpp", replica)
    for unit in (client, "vr/vr_server.cpp"):
        check(unit, replica, "Replicated map storage belongs to shared modules")
    process = '#include "vr_process.hpp"\nstruct Timer { int ticks{}; }; qvr::mem::Process<Timer> timer;\n'
    for unit in (client, "vr/vr_server.cpp"):
        check(unit, process, "Process services belong to shared process modules")
    device = '#include "vr_device.hpp"\nstruct GPU {}; qvr::mem::Device<GPU> gpu;\n'
    for unit in ("vr/vr_startup.cpp", "vr/vr_server.cpp"):
        check(unit, device, "Device resources belong to a client module")
    render_generation = '#include "vr_main.hpp"\nint frameMap(){return qvr::worldGeneration();}\n'
    check(client, render_generation)
    for unit in ("vr/vr_startup.cpp", "vr/vr_server.cpp"):
        check(unit, render_generation, "no member named 'worldGeneration'")
    scene = '#include "vr_client_scene.hpp"\nstruct Scene {}; qvr::mem::ClientScene<Scene> scene{"test"};\n'
    metrics = '#include "vr_client_metrics.hpp"\nstruct Counts {int n{};}; qvr::mem::ClientMetrics<Counts> counts;\n'
    check(client, metrics)
    check(client, metrics + "auto second = counts;", "deleted")
    for unit in ("vr/vr_startup.cpp", "vr/vr_server.cpp"):
        check(unit, metrics, "Client measurements belong to a client module")
    check(client, scene)
    check(client, scene + "auto second = scene;", "deleted")
    for unit in ("vr/vr_startup.cpp", "vr/vr_server.cpp"):
        check(unit, scene, "Client scene data belongs to a client module")
    check(client, device)
    check(client, device + "auto second = gpu;", "deleted")
    check("vr/vr_startup.cpp", process)
    check("vr/vr_startup.cpp", process + "auto second = timer;", "deleted")
    world = '#include "vr_shared_world.hpp"\nusing namespace qvr::seat;\n'
    check("vr/vr_server.cpp", world + 'SharedWorld<int, Replication::Authoritative> s{"s"};')
    check("vr/vr_server.cpp", world + 'SharedWorld<int, Replication::Local> s{"s"};', "world state must declare")
    check("vr/vr_server.cpp", world + 'SharedWorld<int, Replication::Authoritative, qvr::mem::ResetEvent::ServerConnection> s{"s"};', "world state cannot follow")
    for unit in (client, "vr/vr_handfit.cpp"):
        for symbol in ("qcvm", "EDICT_NUM", "PR_SetServerGlobalFloat", "SV_LinkEdict", "SV_UnlinkEdict"):
            check(unit, '#include "world.h"\nauto test = &' + symbol + ';', "undeclared identifier")
        check(unit, '#include "vr_api_progs.h"', "Wrong side")
    for unit in ("vr/vr_server.cpp", "vr/vr_handfit.cpp"):
        for name in ("vr_seated.hpp", "vr_menu.hpp", "vr_input.hpp"):
            check(unit, '#include "' + name + '"', "Client-only header")
        check(unit, '#include "vr_api_client.h"', "Wrong side")
        check(unit, '#include "vr_hands.hpp"\nauto sample = &qvr::hands::current;', "no member named 'current'")
        check(unit, '#include "vr_handpose.hpp"\nauto push = &qvr::handpose::wallPush;', "no member named 'wallPush'")
    for name in ("keys.h", "keys_seat.h", "screen.h"):
        for unit in ("vr/vr_server.cpp", "vr/vr_handfit.cpp"):
            check(unit, '#include "' + name + '"', "Unavailable in this module")
    for name in ("vr_svstatus.hpp", "vr_engine_render.hpp"):
        check("vr/vr_handfit.cpp", '#include "' + name + '"', "Unavailable in this module")
    check("vr/vr_handfit.cpp", '#include "render.h"\nauto test = &r_refdef;', "undeclared identifier")
    check(client, seat + 'struct Huge { char x[65536]; }; PerSeat<Huge, Lifetime::Client, Replication::Local> value{"test"};', "Use lazy storage")
    check(client, seat + 'void f(const SeatCtx& view) { view.seat().refdefSet = true; }', "returns a const value")
    connection = '#include "vr_connection.hpp"\nusing namespace qvr::seat;\n'
    for unit in (client, "vr/vr_handfit.cpp"):
        check(unit, connection, "PerConnection belongs to the server")
    check("vr/vr_server.cpp", connection + 'PerConnection<int, Replication::Authoritative> s{"c"};')
    check("vr/vr_server.cpp", connection + 'PerConnection<int, Replication::Local> s{"c"};', "connection state must declare")
    counter = '#include "vr_server_counter.hpp"'
    check(client, counter, "Server counters belong to the server")
    check("vr/vr_server.cpp", counter + "\nqvr::mem::ServerCounter counter{};")
    check("vr/vr_server.cpp", connection + 'PerMapConnection<int, Replication::Local> s{"c"};', "connection state must declare")
    probes = '#include "game_rt.h"\n#include "vr_view_probes.hpp"'
    check("game/vr_carry.cpp", probes, "View probes are only available")
    check("game/vr_propguns_test.cpp", probes)
    check("game/vr_propguns_test.cpp", "#define QVR_NO_TESTS\n" + probes + "\nauto fn = &qvr::viewprobes::ownGunLook;", "viewprobes")
    check("game/vr_propguns_test.cpp", "#define QVR_DEDICATED\n" + probes + "\nauto fn = &qvr::viewprobes::ownGunLook;", "viewprobes")


    for unit in ("vr/vr_server.cpp", "game/vr_carry.cpp"):
        check(unit, '#include "render.h"\nauto view = &r_refdef;', "undeclared identifier")
    check("vr/vr_server.cpp", '#include "vr_shared_world.hpp"\nqvr::seat::SharedWorld<int, qvr::seat::Replication::Authoritative, qvr::mem::ResetEvent::ClientWorld> state{"bad"};', "world state cannot follow")
    check("vr/vr_lighter.cpp", '#include "vr_seat_ctx.hpp"\nvoid f(const qvr::SeatCtx& s){ s.mutableSeat().index = 2; }', "const-qualified")
    check("vr/vr_server.cpp", '#include "vr_local_sink.hpp"\nstruct Bad { ~Bad() {} }; qvr::seat::LocalSink<Bad> sink;', "non-owning callback")
    check("vr/vr_server.cpp", '#include "vr_mem_reset.hpp"\nvoid f(const int& a){ qvr::mem::reconstruct(a); }', "reset requires")
    check("vr/vr_server.cpp", '#include "vr_platform.h"\nauto f=&qvr::plat::glCurrentContext;', "no member named")
    check("game/vr_carry.cpp", '#include "vr_hotmodels.hpp"\n#include "vr_pouch_capacity.hpp"')
    check("game/vr_carry.cpp", '#include "vr_hotsources.hpp"', "Visible heat sources belong to the client")
    check("game/vr_carry.cpp", '#include "vr_pouchitems.hpp"', "Pouch layout belongs to the client")
    # Match the inventory against the non-LTO Windows development build.
    # A compilation database alone is also useful on a clean checkout.
    if "--require-symbols" in sys.argv or (ROOT / "build/win-release/build.ninja").exists():
        subprocess.run([sys.executable, str(Path(__file__).with_name("boundary_symbols.py"))], check=True)

if __name__ == "__main__":
    main()
