"""Shared test driver for short, isolated fixed-frame scenes in the mock backend."""
import os
from pathlib import Path
import re
import subprocess
import tempfile


def run(args, name, scene, flat=False, game=None, sound=False):
    commands = []
    script = ("vr_backend mock;sv_autosave 0;vr_mock_fast 2;vr_mock_eye_size 256;"
              "vr_fixed_frames 1;" + scene + ";echo FIXED_SCENE_DONE;disconnect;wait5;quit")
    for step in script.split(";"):
        repeat = re.fullmatch(r"wait(\d+)", step)
        commands.extend(["wait"] * int(repeat[1]) if repeat else [step])
    mount = ["-game", game] if game else []
    log = args.out.resolve() / (name + ".log")
    with tempfile.NamedTemporaryFile("w", dir=args.base / "id1", suffix=".cfg", delete=False) as cfg:
        cfg.write("\n".join(commands) + "\n")
    try:
        env = dict(os.environ, QVR_TEST_HIDDEN="1", QVR_NO_ERROR_DIALOG="1", QVR_TEST_BACKGROUND="1", SDL_ASSERT="abort")
        if sound:
            env["SDL_AUDIODRIVER"] = "dummy"
        argv = [str(args.exe.resolve()), "-basedir", str(args.base.resolve()), *mount, "-game", "quakevr", "-condebug",
                "-condebugfile", str(log), "-foreignconfigs", "-window", "-width", "960", "-height", "540",
                "-noconfigwrite", "-noautoexec", "-noaddons", *([] if sound else ["-nosound"]),
                "-flatscreenmode" if flat else "-vrmode",
                "+vr_backend", "mock", "+exec", Path(cfg.name).name]
        subprocess.run(argv + ["-noudp"], cwd=args.base, env=env, check=True, timeout=180)
    finally:
        Path(cfg.name).unlink()
    output = log.read_text(errors="replace")
    if "FIXED_SCENE_DONE" not in output or re.search(r"Unknown command|Host_Error|ENGINE CRASH|Sys_Error", output):
        raise AssertionError(log)
    return output


def require(result, description):
    if not result:
        raise AssertionError(description)
    print("PASS", description, flush=True)


def settings(label, parser):
    parser.add_argument("agent", nargs="?", help="kit worktree and current test lane, or pass --base and --exe")
    parser.add_argument("--base", type=Path)
    parser.add_argument("--exe", type=Path)
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    if args.agent:
        import qvrtest
        from qvr_paths import exe_path
        tree = Path(qvrtest.tree(args.agent))
        args.base = Path(qvrtest.game_dir(args.agent))
        args.exe = Path(exe_path(root=str(tree)))
        args.out = args.out or tree / "scratch" / f"{label}-{qvrtest.lane()}"
    if not args.base or not args.exe:
        parser.error("provide a kit agent or both --base and --exe")
    args.out = args.out or Path("scratch") / label
    args.out.mkdir(exist_ok=True, parents=True)
    return args
