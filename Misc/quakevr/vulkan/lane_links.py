#!/usr/bin/env python3
"""lane_links.py <tree> [lanes, e.g. 11-18,51]: the game folders of a tree's lanes, their data linked.

A lane's folder (qvr-kit/bases/<tree>/<base>.lane<k>/quakevr) has a junction to each data folder of the tree. The kit's
run.ps1 makes them, but Windows PowerShell gives a folder below a junction to another drive (vk_agent.sh: the port's trees
lie on F:) a target on the wrong drive, and New-Item fails: the lane has no models ("progs/v_ksword.mdl not found").
What is made here first, run.ps1 leaves alone. Nothing that exists is changed.
"""
import _winapi
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import qvrtest  # noqa: E402

WRITABLE = {"cache", "screenshots", "eyeshots", "profile", "diagnostics", "logs", "crash", "relit_custom", "scratch", "saves"}  # (run.ps1's)


def link(tree, base, lane):
    """Makes the data links that the lane lacks; how many."""
    source = os.path.realpath(qvrtest.tree(tree) + "/quakevr")
    to = "%s/bases/%s/%s.lane%d/quakevr" % (qvrtest.KIT, tree, base, lane)
    os.makedirs(to, exist_ok=True)
    made = 0
    for e in os.scandir(source):
        path = to + "/" + e.name
        if e.is_dir() and e.name not in WRITABLE and not os.path.lexists(path):
            _winapi.CreateJunction(os.path.realpath(e.path), os.path.normpath(path))
            made += 1
    return made


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    tree, lanes = sys.argv[1], []
    for part in sys.argv[2].split(","):
        a, _, b = part.partition("-")
        lanes += range(int(a), int(b or a) + 1)
    made = 0
    for base in ("qbase", "qrp"):
        if os.path.isdir("%s/bases/%s/%s" % (qvrtest.KIT, tree, base)):
            made += sum(link(tree, base, k) for k in lanes)
    print("lane_links: %d links made for %d lanes of %s" % (made, len(lanes), tree))
    return 0


if __name__ == "__main__":
    sys.exit(main())
