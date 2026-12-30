"""Two local players record context without using a microphone. Run with a kit worker name."""
from pathlib import Path
import re
import sys

import qvrtest


def main(agent):
    script = ("deathmatch 0;coop 1;maxplayers 4;map e1m1;wait90;seat_mockpad 0 1;seat_join 0;wait160;"
              "vr_notes 1;seat 1 name FirstNote;seat 2 name SecondNote;"
              "seat 1 impulse 152;seat 2 impulse 154;wait90;"
              "seat 2 vr_note_context;wait25;seat 1 vr_note_context;wait30;echo NOTES_DONE")
    output = qvrtest.run_sh(agent, ["-ExtraArgs", "-flatscreenmode -noudp", "-Script", script,
                                  "-Timeout", "120", "-QuitOn", "NOTES_DONE",
                                  "-Filter", "context saved as|NOTES_DONE|Host_Error|Sys_Error"], timeout=150)
    paths = re.findall(r"context saved as\s+(.+?\.txt)", output)
    if len(paths) != 2 or paths[0] == paths[1] or "NOTES_DONE" not in output:
        raise SystemExit(output)
    tally = qvrtest.Tally("seat_notes_test")
    for path, seat, weapon, own, other in ((paths[0], 2, 4, "SecondNote", "FirstNote"),
                                          (paths[1], 1, 2, "FirstNote", "SecondNote")):
        text = Path(path).read_text(encoding="utf-8", errors="replace")
        tally.check(f"local seat: {seat}\n" in text, f"seat {seat} identified")
        tally.check(f"main weapon: {weapon}," in text and f"main hand: weapon {weapon} " in text,
                    f"seat {seat} client and server agree")
        changes = [line for line in text.splitlines() if line.startswith("setting: _cl_name ")]
        tally.check(len(changes) == 1 and f"-> {own} " in changes[0] and f"-> {other} " not in changes[0],
                    f"seat {seat} own name history only")
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
