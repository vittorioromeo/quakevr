#!/usr/bin/env python3
"""save_replace_test.py <agent> -- a save never costs the one before it (Quake/host_cmd.c Host_WriteSnapshot: written to
<save>.sav.tmp, then swapped in). One headless e1m1 run through the kit, its saves under quakevr/logs/savereplace:
  whole    a save over an old one, a stale .tmp beside it: whole, the .tmp gone, and it loads
  twice    the same name saved twice at once (the first aborted): whole, no .tmp
  noopen   the .tmp can't be opened (a folder of its name): the old save untouched
  locked   another program holds the old save open: the old save untouched, the new one whole beside it, the error said
  slots    two autosaves in a row: both whole, the older one moved on
  rotate   five autosaves that can't be written: the older ones still there
Ends "save_replace_test: N passed, M failed".
"""
import os
import sys

import qvrtest

AGENT = sys.argv[1]
DIR = qvrtest.game_dir(AGENT) + "/quakevr/logs/savereplace"
REL = "logs/savereplace"
t = qvrtest.Tally("save_replace_test")
check = t.check


def put(name, text):
    with open(f"{DIR}/{name}", "w") as f:
        f.write(text)


def read(name):
    try:
        with open(f"{DIR}/{name}", errors="replace") as f:
            return f.read()
    except OSError:
        return None


def whole(text):
    return bool(text) and text.startswith("5\n") and text.rstrip().endswith(" edicts")


os.makedirs(DIR, exist_ok=True)
for blocked in ("noopen", "rotate"):
    os.makedirs(f"{DIR}/{blocked}.sav.tmp", exist_ok=True)
put("whole.sav", "OLD")
put("whole.sav.tmp", "STALE")
for name in ("twice", "noopen", "locked"):
    put(name + ".sav", "OLD")
for name, text in (("slots.sav", "A"), ("slots@2.sav", "B"), ("rotate.sav", "A"), ("rotate@2.sav", "B"), ("rotate@3.sav", "C")):
    put(name, text)

script = ["map e1m1", "wait40", "god", "vr_autosave_slots 3",
          f"save {REL}/whole", "wait5", f"load {REL}/whole", "wait40", "echo STEP loaded",
          f"save {REL}/twice;save {REL}/twice", "wait5",
          f"save {REL}/noopen", "wait5",
          f"save {REL}/locked", "wait2", f"load {REL}/whole", "wait40"]
script += [f"save {REL}/slots 0 rotate", "wait5"] * 2
script += [f"save {REL}/rotate 0 rotate", "wait5"] * 5
script += ["echo STEP end", "toggleconsole", "quit"]
with open(f"{DIR}/locked.sav") as held:  # (the C library's sharing: read and write, not delete)
    out = qvrtest.run_sh(AGENT, ["-Script", ";".join(script), "-Timeout", "240", "-Filter",
                                 "STEP|Save error|couldn't open|rror|Loading game|Saving game|ENGINE"])

check("STEP end" in out and "Host_Error" not in out and "ENGINE" not in out, "the run ended by itself, no error")
check(whole(read("whole.sav")) and read("whole.sav.tmp") is None, "whole: the save replaced, its .tmp gone")
check("STEP loaded" in out and "not found" not in out, "whole: it loads")
check(whole(read("twice.sav")) and read("twice.sav.tmp") is None, "twice: whole after an aborted one")
check(read("noopen.sav") == "OLD" and "couldn't open" in out, "noopen: the old save untouched, said")
check(read("locked.sav") == "OLD" and whole(read("locked.sav.tmp")), "locked: the old save untouched, the new one beside it")
check(out.count("Save error.") == 1, f"locked: the failure said once ({out.count('Save error.')})")
check(whole(read("slots.sav")) and whole(read("slots@2.sav")) and read("slots@3.sav") == "A",
      "slots: two autosaves whole, the one before them moved on")
check(read("rotate@2.sav") == "A" and read("rotate@3.sav") == "B", "rotate: the older autosaves outlive failed ones")
sys.exit(t.verdict())
