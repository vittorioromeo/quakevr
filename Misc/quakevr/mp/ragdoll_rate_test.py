"""Regression for a first ragdoll pose larger than one tick of network credit.

python Misc/quakevr/mp/ragdoll_rate_test.py --exe build/win-active/ironwail.exe --base <test game folder>
"""
import argparse
import re
from pathlib import Path

from mp_harness import Session, fields
from mp_test import ARMED_B, put_at, snap_status


def exercise(session):
    host = session.server(dedicated=False, flat=False, name="A").start()
    guest = session.client("B", flat=True).start()
    host.cmd("disconnect; maxplayers 4; listen 1; coop 1; deathmatch 0; skill 1; developer 1; map vrtesthall; vr_mp_status")
    _, joined = host.wait(r"mp_event: .*joined map=vrtesthall", 90)
    put_at(host, host, int(fields(joined)["self"]), (-260., -348., 24.), 90)
    guest.cmd(session.connect_cmd(guest))
    _, joined = guest.wait(r"mp_event: .*joined map=vrtesthall", 90)
    client = int(fields(joined)["self"])
    host.wait(r"mp_seen: .*ent=%d self=0" % client, 30)
    host.cmd("god;notarget;vr_net_ragdolls 1;vr_net_sendhz 72;vr_knockdown_chance 100;vr_knockdown_time_min 30;"
             "vr_knockdown_time_max 30;vr_knockdown_debug 1")
    guest.cmd("god;notarget")
    put_at(host, guest, client, ARMED_B, 90)
    host.cmd("vr_net_rate_max 8000;vr_physics_spawn monster_army 200 70")
    _, spawned = host.wait(r"vr_physics_spawn: \d+ monster_army at", 20)
    actor = re.search(r"vr_physics_spawn: (\d+)", spawned)[1]
    for rate in (8000, 80000):
        host.cmd("vr_net_rate_max %d" % rate)
        before = snap_status(host, client)
        mark = guest.mark()
        guest.cmd("vr_net_bytes reset;vr_mp_bodylog 4 700")
        guest.wait("mp_bodylog: seconds=", 10, mark)
        if rate == 8000:
            guest.wait(r"mp_bl: .* n=%s .*rag=0" % actor, 10, mark)
            host.cmd("vr_knockdown_test 22")
            host.wait("down as a ragdoll", 15)
        guest.wait("mp_bodylog: done", 45, mark)
        drawn = any(re.search(r"mp_bl: .* n=%s .*rag=1" % actor, line) for line in guest.lines[mark:])
        after = snap_status(host, client)
        start = guest.mark()
        guest.cmd("vr_net_bytes")
        _, line = guest.wait("mp_netbytes: ", 10, start)
        stats = fields(line)
        session.metric("rate%d" % rate, dict(before=before, after=after, bytes=stats))
        session.check("guest draws actor %s at %d B/s" % (actor, rate), drawn, line)
        session.check("pose bytes at %d B/s" % rate, int(stats["snap_rag"]) > 0, line)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", required=True, type=Path)
    parser.add_argument("--exe", required=True, type=Path)
    parser.add_argument("--out", default=Path("scratch/mp"), type=Path)
    parser.add_argument("--port", type=int, default=28377)
    args = parser.parse_args()
    session = Session(str(args.exe.resolve()), str(args.base.resolve()), str(args.out.resolve()),
                      "ragdoll_rate", port=args.port)
    session.games = ["-game", "quakevr"]
    error = None
    try:
        exercise(session)
    except Exception as exc:
        error = exc
        raise
    finally:
        passed = session.finish(error)
    raise SystemExit(0 if passed else 1)
