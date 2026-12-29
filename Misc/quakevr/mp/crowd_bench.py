"""Profile a listen server with a paced mock headset, local split seats, a loopback guest and combat bots.

Supply --base with private id1, hipnotic, rogue and quakevr data. The bench and logs go under --out.
The guest's link is measured through the same local proxy as the gameplay tests.
"""
import argparse
import json
from pathlib import Path
import shutil
import time

from mp_harness import Session, StepFailed, default_base_port, fields, free_base_port, kind_rates
from mp_test import frag_table, profile_lines, split_joined


def net_counts(guest, reset=False):
    start = guest.mark()
    guest.cmd("vr_net_bytes reset" if reset else "vr_net_bytes")
    return fields(guest.wait(r"mp_netbytes: ", 10, start)[1])


def scores(host):
    host.mark()
    return sum(score for _, score in frag_table(host).values())


def diagnostics(host, output, hz):
    """Keep the CPU profiler and allocation stacks out of the timed sample and out of each other."""
    folder = Path(host.s.base, "quakevr", "profile")
    previous = set(folder.glob("profile_dm3_*.csv"))
    since = host.mark()
    host.cmd("vr_profile_interval 0; vr_profile_gpu 0; vr_profile 1; vr_mp_after 5 profiled")
    host.wait(r"mp_after: .*profiled", 30, since)
    lines = profile_lines(host, 5, "combat profile")
    (output / "profile.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    since = host.mark()
    host.cmd(f"vr_profile 0; vr_alloc_sites {5 * hz} 50 1")
    begin, _ = host.wait(r"vr_alloc_sites: \d+ heap events", 120, since)
    host.wait(r"vr_alloc_sites peak_host_frame:", 30, begin)
    host.cmd("echo allocations_done")
    end, _ = host.wait(r"^allocations_done", 30, since)
    lines = (line.rstrip() for line in host.lines[begin:end])
    (output / "allocations.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    captures = set(folder.glob("profile_dm3_*.csv")) - previous
    if len(captures) != 1:
        raise StepFailed(f"expected one CPU profile in {folder}, got {len(captures)}")
    shutil.copyfile(captures.pop(), output / "profile.csv")


def run_case(session, args, players, seats):
    label = f"crowd{players}_local{seats}_{args.hz}"
    extra = ["+vr_mock_pace", "1", "+vr_mock_refresh", str(args.hz), "+host_maxfps", str(args.hz)]
    # Reserve the whole scoreboard at startup. The default listen host only allocates seven slots.
    host = session.server(dedicated=False, name="A", flat=seats == 4,
                          extra=["-listen", "16", "+vr_mock_eye_size", str(args.eye_size), *extra])
    host.size = (960, 540)
    host.start()
    host.cmd(f"disconnect; name A; maxplayers 16; listen 1; coop 0; deathmatch 1; skill 1; fraglimit 0; "
             f"timelimit 0; sv_random_seed {args.seed}; vr_fresh_map_seeds 0; map dm3")
    _, joined = host.wait(r"mp_event: .*joined map=dm3", 120)
    if int(fields(joined)["maxclients"]) < players:
        raise StepFailed("not enough player slots for the requested case")
    if seats == 2:
        host.cmd("seat_mockpad 0 1; vr_coop_flatseat 1")
    elif seats == 4:
        for i in range(3):
            host.cmd(f"seat_mockpad {i} 1; seat_join {i}")
    if seats > 1:
        split_joined(host, seats)

    guest = None
    if players > seats:
        guest = session.client("B", flat=True, proxy=True, extra=extra).start()
        guest.cmd(session.connect_cmd(guest))
        guest.wait(r"mp_event: .*joined map=dm3", 120)
    humans = seats + int(guest is not None)
    for count in range(humans, players + 1):
        if count > humans:
            host.cmd("impulse 100")
        deadline = time.monotonic() + 15
        while len(frag_table(host)) < count:
            start = host.mark()
            if len(frag_table(host)) >= count:
                break
            host.wait(r"mp_frags: .*named=1", max(0.1, deadline - time.monotonic()), start, f"player {count}")
            if time.monotonic() > deadline:
                raise StepFailed(f"only {len(frag_table(host))} players of {count}")
    session.check("all players present", len(frag_table(host)) == players)
    start = host.mark()
    host.cmd(f"vr_mp_after {args.warmup} warmup_done")
    host.wait(r"mp_after: .*warmup_done", args.warmup * 4 + 30, start)
    if guest:
        net_counts(guest, reset=True)
        network = guest.proxy.snapshot()
    frags = scores(host)
    start = host.mark()
    host.cmd(f"vr_bench_begin {label} {args.seconds}s")
    host.wait(rf"vr_bench: {label} \d+ frames", 30 + args.seconds * 4, start)
    scored = scores(host) - frags
    if guest:
        window = guest.proxy.window(network, guest.proxy.snapshot())
        rates = kind_rates(net_counts(guest), window["down"]["bytes_s"])
        window["rates"] = rates
        session.check("guest link measured", bool(rates))
        session.metric("guest_link", window)
    if seats > 1:
        split_joined(host, seats)
    start = host.mark()
    host.cmd("vr_mp_edicts; vr_mp_status")
    host.wait(r"mp_edicts:", 15, start)
    bodies = int(fields(host.wait(r"mp_box3d:", 15, start)[1])["bodies"])
    report = Path(session.out, "bench.json")
    shutil.copyfile(Path(session.base, "quakevr", "profile", "bench", label + ".json"), report)
    data = json.loads(report.read_text(encoding="utf-8"))
    row = dict(players=players, local=seats, bots=players - humans, target_hz=args.hz,
               eye_size=args.eye_size if seats != 4 else None, bodies=bodies, frags=scored,
               frame=data["frame"], hitches=data["hitches"], link=window if guest else {})
    sample = row["frame"]["frame_ms"]
    session.check("whole measurement window", sample["n"] * sample["avg"] >= args.seconds * 990 and
                  len(frag_table(host)) == players)
    if args.profile:
        diagnostics(host, report.parent, args.hz)
    session.metric("capture", row)
    cpu = row["frame"]["cpu_busy_ms"]
    print(f"CROWD {label} frame p99 {sample['p99']:.2f} ms, CPU p99 {cpu['p99']:.2f} ms, "
          f"server p99 {row['frame']['server_ms']['p99']:.2f} ms. {report}", flush=True)
    return row


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", type=Path, required=True)
    parser.add_argument("--exe", type=Path, required=True)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--hz", type=int, default=90, choices=[90, 120])
    parser.add_argument("--eye-size", type=int, default=1024)
    parser.add_argument("--seconds", type=int, default=15)
    parser.add_argument("--warmup", type=int, default=4)
    parser.add_argument("--seed", type=int, default=7)
    parser.add_argument("--profile", action="store_true", help="collect separate CPU and allocation profiles after each case")
    parser.add_argument("--cases", nargs="+", default=["1x1", "4x1", "8x1", "16x1", "8x2", "8x4"],
                        help="players x local seats (1 mock VR, 2 headset and desk, 4 flat)")
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    results = []
    for case in args.cases:
        try:
            players, seats = map(int, case.split("x"))
        except ValueError:
            parser.error(f"invalid player and seat counts {case!r}, expected PLAYERSxLOCAL")
        if seats not in (1, 2, 4) or not seats <= players <= 16 or min(args.warmup, args.seconds, args.eye_size) < 1:
            parser.error("check cases and positive durations")
        port, _ = free_base_port(default_base_port(args.out))
        session = Session(args.exe, args.base, args.out, f"crowd_{case}_{args.hz}", port=port)
        try:
            row = run_case(session, args, players, seats)
        except Exception as exc:
            session.finish(exc)
            raise
        if not session.finish():
            raise SystemExit(1)
        results.append(row)
        (args.out / f"crowd_{args.hz}.json").write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
