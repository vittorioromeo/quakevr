#!/usr/bin/env python3
# transcribe_notes.py -- turns Quake VR's voice notes (vr_notes: off hand at the mouth, hold Y) into
# text, and collects them into one file to read or hand over as feedback.
#
# Each note is quakevr/notes/<map>_<date>_<time>.wav with a .txt of its context beside it. This
# transcribes every note that has no transcript yet (<note>.transcript.txt) with Whisper, locally
# (faster-whisper; https://github.com/SYSTRAN/faster-whisper, MIT; the model is downloaded once
# from Hugging Face into your user cache), and writes quakevr/notes/NOTES.md: the notes in order,
# each with its transcript, its context grouped (where; the checklist item; what the hands hold;
# the monsters near; the settings changed; the instant replay take, console and frame-time files
# beside it: docs/vr-port/VOICENOTES.md) and the screenshot taken as it started (screenshots/,
# same name). `--md-only` rebuilds NOTES.md without transcribing (no Whisper needed).
#
# Usage:
#   python Misc/quakevr/transcribe_notes.py [--notes quakevr/notes] [--model large-v3-turbo]
#       [--device cpu|cuda|auto] [--again]
#
# Setup (once): python -m pip install --user faster-whisper

import argparse
import glob
import os
import sys
import time

# Words Whisper would otherwise mishear: the game's and the port's terms.
VOCABULARY = ("Quake VR playtest notes. Quake, Ironwail, cvar, hitbox, headshot, parry, bash, headbutt, "
              "holster, force grab, gib, grunt, knight, ogre, shambler, fiend, scrag, zombie, shotgun, "
              "super shotgun, nailgun, rocket launcher, grenade launcher, thunderbolt, Mjolnir, axe, sword, "
              "ammo box, health box, bloom, normal maps, relit, e1m1, vrfiringrange, Quest, Virtual Desktop.")


# A note's context (<note>.txt, vr_voicenotes.cpp / vr_notectx.cpp): "key: value" lines, grouped here for NOTES.md.
# Every line is kept (a key not listed goes under "Other"): which of it matters is the reader's call.
GROUPS = [
    ("Where", ("mode", "time", "map", "game time", "position", "view", "health", "skill")),
    # ("menu " the "menu section:" ... "menu kind:" lines of a menu note too: every one of them under Menu)
    ("Menu", ("menu", "menu ")),
    ("Checklist", ("checklist", "last test")),
    ("Hands", ("main ", "off ")),
    ("Nearby", ("nearby",)),
    ("Settings changed", ("setting",)),
    ("Files", ("replay", "console", "frame times")),
]


def context_lines(context):
    groups = {name: [] for name, _ in GROUPS}
    other = []
    for line in context.splitlines():
        line = line.strip()
        if not line:
            continue
        key = line.split(":", 1)[0]
        for name, keys in GROUPS:
            if any(key == k or (k.endswith(" ") and key.startswith(k)) for k in keys):
                groups[name].append(line)
                break
        else:
            other.append(line)
    out = []
    for name, _ in GROUPS:
        items = groups[name]
        if not items:
            continue
        if name == "Where":  # one line: the moment's basics
            out.append("- **Where**: " + "; ".join(items))
            continue
        out.append("- **%s**:" % name)
        out.extend("  - " + l for l in items)
    if other:
        out.append("- **Other**:")
        out.extend("  - " + l for l in other)
    return out


def main():
    # A note may transcribe to any script (Whisper mishears noise as other languages): print it as UTF-8, not the
    # console's code page, which stopped the run on the first character it couldn't show.
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(encoding="utf-8", errors="replace")
    here = os.path.dirname(os.path.abspath(__file__))
    parser = argparse.ArgumentParser(description="Transcribe Quake VR voice notes")
    parser.add_argument("--notes", default=os.path.normpath(os.path.join(here, "..", "..", "quakevr", "notes")))
    parser.add_argument("--model", default="large-v3-turbo")
    parser.add_argument("--device", default="auto", help="cpu, cuda or auto")
    parser.add_argument("--again", action="store_true", help="transcribe notes that already have a transcript")
    parser.add_argument("--md-only", action="store_true", help="only NOTES.md, from the transcripts there are")
    args = parser.parse_args()

    notes = sorted(glob.glob(os.path.join(args.notes, "*.wav")))
    if not notes:
        print("no notes in %s" % args.notes)
        return 0

    todo = [n for n in notes if args.again or not os.path.isfile(n[:-4] + ".transcript.txt")]
    if todo and not args.md_only:
        from faster_whisper import WhisperModel

        compute = "int8" if args.device == "cpu" else "default"
        print("loading %s (the first time downloads it) ..." % args.model, flush=True)
        model = WhisperModel(args.model, device=args.device, compute_type=compute)
        for n in todo:
            start = time.time()
            segments, info = model.transcribe(n, language="en", initial_prompt=VOCABULARY, vad_filter=True,
                                              beam_size=5)
            text = " ".join(s.text.strip() for s in segments).strip()
            with open(n[:-4] + ".transcript.txt", "w", encoding="utf-8") as f:
                f.write(text + "\n")
            print("%s (%.1f s of audio, %.1f s): %s" % (os.path.basename(n), info.duration, time.time() - start,
                                                        text or "(nothing heard)"), flush=True)

    # NOTES.md: every note, oldest first.
    shots = os.path.join(os.path.dirname(os.path.normpath(args.notes)), "screenshots")
    lines = ["# Voice notes", ""]
    for n in notes:
        base = os.path.basename(n)[:-4]
        context = ""
        if os.path.isfile(n[:-4] + ".txt"):
            with open(n[:-4] + ".txt", encoding="utf-8", errors="replace") as f:
                context = f.read().strip()
        transcript = ""
        if os.path.isfile(n[:-4] + ".transcript.txt"):
            with open(n[:-4] + ".transcript.txt", encoding="utf-8") as f:
                transcript = f.read().strip()
        shot = next((p for p in sorted(glob.glob(os.path.join(shots, base + ".*")))), None)
        # The note's mode in its heading (flatvoice: "mode: VR" / "mode: flat-screen", its .txt's first line; older notes
        # have none: VR's, from a headset)
        mode = next((l.split(":", 1)[1].strip() for l in context.splitlines() if l.startswith("mode:")), "")
        lines.append("## " + base + (" [%s]" % mode if mode else ""))
        lines.append("")
        lines.append("> " + (transcript or "(nothing heard)"))
        lines.append("")
        lines.extend(context_lines(context))
        if shot:
            lines.append("- **Screenshot**: `%s`" % os.path.relpath(shot, args.notes).replace(os.sep, "/"))
        lines.append("")
    out = os.path.join(args.notes, "NOTES.md")
    with open(out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print("%d notes -> %s" % (len(notes), out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
