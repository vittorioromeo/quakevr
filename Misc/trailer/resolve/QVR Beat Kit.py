"""Floating playhead effects for Resolve Studio 21.1 on Windows.
Run from Workspace > Scripts or with py -3.13 "QVR Beat Kit.py".
Effects are sampled in Edit frames and keyed in the clip's Fusion time.
"""
import json
import math
import os
from pathlib import Path
import random
import subprocess
import sys
from dataclasses import dataclass

TITLE = "QVR Beat Kit"
PREFIX = "QVR Beat Kit 1\n"
MOTION, TEAR = "QVRKick", "QVRTear"
CLIP_ACTIONS = ("Undo", "Redo", "Clear")
HISTORY_LABELS = {"Beat Kit " + action for action in
                  ("Zoom", "Glitch", "Both", "Shake", "Remove", "Clear")}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def frames(tc, fps):
    h, m, s, f = map(int, tc.replace(";", ":").split(":"))
    rate = round(fps)
    count = ((h * 60 + m) * 60 + s) * rate + f
    if ";" in tc:
        require(rate in (30, 60, 120), "Unsupported drop-frame rate.")
        mins = h * 60 + m
        count -= (rate // 15) * (mins - mins // 10)
    return count


@dataclass
class Target:
    item: object
    identity: tuple
    offset: int
    fps: float
    tc: str
    track: int
    rate: float = 1.
    fusion_frame: int | None = None


def source_frame(value):
    # Resolve's nearest retime samples the integer frame containing this time.
    return math.floor(value + 1e-7)


def source_in(item, rate, fps):
    """Source position at the cut, preserving fractional trims after a split."""
    if rate == 1:
        return item.GetLeftOffset()
    # GetSourceStartTime may include a transition handle. LeftOffset(True)
    # is in Edit frames, whereas GetSourceStartFrame is in media frames.
    cut = item.GetSourceStartFrame()
    for pos in (item.GetLeftOffset(True) * rate, item.GetSourceStartTime() * fps):
        if source_frame(pos) == cut:
            return pos
    raise ValueError("Cannot verify the retimed source in-point.")


def playback_rate(item, fps):
    percentage = (item.GetSpeed() or {}).get("Percentage")
    require(percentage and percentage > 0, "Use a constant forward speed. Freeze or reverse detected.")
    rate = percentage / 100
    if rate != 1:
        start = source_in(item, rate, fps)
        end = start + (item.GetDuration() - 1) * rate + 1
        # A transition can extend the rendered range beyond the cut.
        require(item.GetSourceEndTime() * fps >= end - .02 and
                abs(item.GetSourceEndFrame() - (start + item.GetDuration() * rate)) <= 1.01,
                "The retime is not linear. Cannot place a reliable peak.")
    return rate


def target(resolve, at_playhead=True):
    require(resolve and resolve.GetCurrentPage() == "edit", "Open the Edit page in Resolve.")
    project = resolve.GetProjectManager().GetCurrentProject()
    tl = project and project.GetCurrentTimeline()
    require(tl, "Open a timeline.")
    tc = tl.GetCurrentTimecode()
    fps = float(str(tl.GetSetting("timelineFrameRate")).split()[0])
    offset = frames(tc, fps) - frames(tl.GetStartTimecode(), fps)
    if offset < 0:
        offset += frames("24:00:00" + tc[-3] + "00", fps)
    absolute = int(tl.GetStartFrame()) + offset
    items = [i for i in tl.GetSelectedClips() or [] if i.GetType() == "video"]
    require(len(items) == 1, "Select one video clip. Linked audio is fine.")
    item = items[0]
    kind, track = item.GetTrackTypeAndIndex()
    require(kind == "video" and (not at_playhead or item.GetStart() <= absolute < item.GetEnd()),
            "Move the playhead inside the selected clip.")
    require(not tl.GetIsTrackLocked(kind, track), "The selected track is locked.")
    require(tl.GetIsTrackEnabled(kind, track) and item.GetClipEnabled(), "Clip or track is disabled.")
    rate = 1.
    if at_playhead:
        pool = item.GetMediaPoolItem()
        source = pool and pool.GetClipProperty("FPS")
        require(source and abs(float(source) - fps) < .01, "Clip and timeline frame rates must match.")
        rate = playback_rate(item, fps)
    require(item.GetFusionCompCount() <= 1, "Multiple Fusion versions. Select a different clip.")
    return Target(item, (tl.GetUniqueId(), item.GetUniqueId(), item.GetStart(), item.GetEnd(), rate),
                  int(absolute - item.GetStart()), fps, tc, track, rate)


def clip_origin(item, comp, attrs, rate=1., fps=60.):
    """Fusion frame at the Edit cut, excluding any incoming transition handle."""
    pool = item.GetMediaPoolItem()
    media_id = pool.GetMediaId()
    # A nested timeline can expose its own source timecode on MediaIn.
    # Prefer the outer render range when it exactly spans the compound.
    if rate == 1 and "compound" in str(pool.GetClipProperty("Type")).lower():
        if attrs["COMPN_RenderEnd"] - attrs["COMPN_RenderStart"] + 1 == item.GetDuration():
            return int(attrs["COMPN_RenderStart"])
    cut = source_in(item, rate, fps)
    for node in (comp.GetToolList(False, "MediaIn") or {}).values():
        if node.GetInput("MediaSource") != "Timeline":
            continue
        props = node.GetData("MediaProps") or {}
        if media_id and props.get("MEDIA_ID") == media_id and "MEDIA_START_FRAME" in props:
            return props["MEDIA_START_FRAME"] + cut
    if rate != 1:
        require(attrs["COMPN_GlobalEnd"] - attrs["COMPN_GlobalStart"] + 1 ==
                int(pool.GetClipProperty("Frames")), "Cannot verify Fusion's retimed frame range.")
        return attrs["COMPN_GlobalStart"] + cut
    # Some compositions omit MediaProps. A full-source global range still
    # gives an unambiguous mapping from trimmed source frames to Fusion.
    frames_in_source = round(item.GetLeftOffset() + item.GetDuration() + item.GetRightOffset())
    if attrs["COMPN_GlobalEnd"] - attrs["COMPN_GlobalStart"] + 1 == frames_in_source:
        return round(attrs["COMPN_GlobalStart"] + item.GetLeftOffset())
    return int(attrs["COMPN_RenderStart"])


def lead_frames(event):
    # Existing 4- and 7-field events keep their original, instant attack.
    return event[7] if len(event) >= 8 else 0


def key_time(event, k):
    if len(event) < 9:
        return event[1] + k
    rate, phase, _ = event[8]
    return event[1] + source_frame(phase + k * rate)


def envelopes(events):
    # Curves use normalized Fusion coordinates, independent of resolution.
    # Combine overlapping hits without compounding their zoom.
    neutral = (1., .5, .5, 0., 0., .5)
    points = {}
    for event in events:
        kind, a, b, power, *settings = event
        n = event[8][2] if len(event) >= 9 else b - a
        # A four-field entry is an original Beat Kit hit. Its glitch was
        # always two frames and shared the zoom strength multiplier.
        zoom_n, glitch_n, glitch_power = settings[:3] or (n, 2, power)
        lead = lead_frames(event)
        release = zoom_n - lead
        sign = -1 if a % 2 else 1
        rng = random.Random(a)
        # Several slow-motion timeline frames can share a single source
        # image. Keep the sample closest to the beat, especially k == 0.
        samples = {}
        for k in range(-lead - 1, n + 1):
            t = key_time(event, k)
            if t not in samples or abs(k) < abs(samples[t]):
                samples[t] = k
        for t, k in samples.items():
            z, x, y, angle, blend, shift = points.get(t, neutral)
            if kind in ("Zoom", "Both") and -lead <= k < release:
                # The event anchor is the peak. Keep the glitch on that
                # same frame, even when the zoom starts several frames early.
                ramp = 1 + k/(lead + 1) if k < 0 else 1 - k/release
                z = max(z, 1 + .026 * power * ramp**2)
            if 0 <= k < n:
                if kind in ("Glitch", "Both") and k < glitch_n:
                    blend = 1.
                    # Preserve the original snap and reverse, then taper longer bursts.
                    decay = 1 - (k//2 * 2) / glitch_n
                    shift = .5 + sign * (.014 if k % 2 == 0 else -.008) * glitch_power * decay
                if kind == "Shake":
                    gain = power * min(1., (n-k)/max(1, min(n*.35, 5)))
                    z = max(z, 1 + .019 * gain)
                    x += gain * rng.uniform(.0015, .0045) * (-1)**(k//2)
                    y += gain * rng.uniform(-.004, .004)
                    angle += gain * rng.uniform(-.13, .13)
            points[t] = (z, x, y, angle, blend, shift)
    if not points or min(points) > 0:
        points[0] = neutral
    return [{t: {1: vals[i], "Flags": {"Linear": True}} for t, vals in sorted(points.items())}
            for i in range(len(neutral))]


def event_edit(events, mode, f, power, duration, first=None, glitch_frames=2, glitch_power=None,
               clip_start=0, timing=None):
    if mode == "Clear":
        require(events, "No Beat Kit effects on this clip.")
        return []
    if mode == "Remove":
        candidates = [e for e in events if key_time(e, -lead_frames(e)) <= f < e[2]]
        require(candidates, "No hit or shake here.")
        hit = max(candidates, key=lambda e: (e[0] != "Shake", e[1]))
        return [e for e in events if e != hit]
    if mode == "Shake":
        require(first is not None and f > first, "Move forward to the end of the drum roll.")
        a, b = first, f
        if timing:
            b = a + timing[2]
        require(b-a <= 3600, "Use a shorter shake range (up to 3600 frames).")
        new = [mode, a, b, power]
    else:
        require(mode in ("Zoom", "Glitch", "Both"), "Unknown impact.")
        zoom_n = duration if mode != "Glitch" else 0
        glitch_n = glitch_frames if mode != "Zoom" else 0
        lead = min(zoom_n // 3, timing[2] if timing else max(0, f - clip_start))
        a, b = f, f + max(zoom_n - lead, glitch_n)
        new = [mode, a, b, power, zoom_n, glitch_n, power if glitch_power is None else glitch_power, lead]
    if timing:
        rate, phase, _ = timing
        if mode == "Shake":
            new.extend([0, 0, 0, 0])
        new.append([rate, phase, b - a])
        b = new[2] = max(a + 1, key_time(new, b - a - 1) + 1)
    out = [e for e in events if not (e[1] == a and (e[0] == "Shake") == (mode == "Shake"))]
    if mode == "Shake":
        require(all(e[0] != "Shake" or e[2] <= a or b <= e[1] for e in out),
                "Overlapping shake. Remove the old range first.")
    return sorted(out + [new], key=lambda e: e[1])


def node(comp, reg, name, x, y):
    tool = comp.AddTool(reg, x, y)
    require(tool, "Fusion could not create " + name)
    tool.SetAttrs({"TOOLS_Name": name, "TOOLB_NameSet": True})
    require(tool.Name == name, "Fusion name conflict on " + name)
    return tool


def connect(inp, output):
    require(inp.ConnectTo(output), "Fusion could not connect a node.")


def make_motion(comp, output):
    upstream = output.GetConnectedOutput()
    motion = node(comp, "Transform", MOTION, -2, 2)
    connect(motion.Input, upstream)
    motion.Center = comp.XYPath()
    motion.SetInput("Edges", 3)
    connect(output, motion.Output)
    return motion


def make_tear(comp, output, motion):
    tear = node(comp, "Transform", TEAR, 0, 2)
    connect(tear.Input, motion.Output)
    tear.Center = comp.XYPath()
    tear.SetInput("Edges", 3)
    mask = None
    for i, (y, h) in enumerate(((.24, .023), (.442, .073), (.756, .036)), 1):
        rect = node(comp, "RectangleMask", "QVRBand" + str(i), 0, 2 + i)
        rect.SetInput("Width", 1.1)
        rect.SetInput("Height", h)
        rect.SetInput("Center", {1: .5, 2: y})
        if mask:
            connect(rect.EffectMask, mask)
        mask = rect.Mask
    connect(tear.EffectMask, mask)
    connect(output, tear.Output)
    return tear


def modifier(inp, reg="BezierSpline"):
    out = inp.GetConnectedOutput()
    tool = out and out.GetTool()
    require(tool and tool.GetAttrs()["TOOLS_RegID"] == reg, "Beat Kit animation has been changed in Fusion.")
    return tool


def history(comp, mode):
    """Only move the native Fusion history if the next step belongs to us."""
    undo = mode == "Undo"
    stack = (comp.GetUndoStack() if undo else comp.GetRedoStack()) or {}
    label = stack.get(1)
    require(label, "Nothing to " + mode.lower() + " on this clip.")
    require(label in HISTORY_LABELS, "Another Fusion edit is next. Use history on the Fusion page.")
    if undo:
        comp.Undo()
    else:
        comp.Redo()
    opposite = (comp.GetRedoStack() if undo else comp.GetUndoStack()) or {}
    require(opposite.get(1) == label, "Check the clip's Fusion history.")
    motion = comp.FindTool(MOTION)
    if not motion:
        return []
    data = motion.GetInput("Comments") or ""
    require(data.startswith(PREFIX), "Check the QVRKick node in Fusion.")
    return json.loads(data[len(PREFIX):])


def apply(comp, frame, mode, power=1., duration=9, first=None, glitch_frames=2, glitch_power=None,
          clip_start=0, timing=None):
    if mode in ("Undo", "Redo"):
        events = history(comp, mode)
    else:
        events = edit_graph(comp, frame, mode, power, duration, first, glitch_frames, glitch_power,
                            clip_start, timing)
    # Resolve can evaluate keys in Fusion while Edit still has no active
    # composition. Notify the host after EndUndo and Unlock, including on
    # history changes. Resolve may consume the flag immediately.
    comp.SetAttrs({"COMPB_Modified": True})
    return events


def edit_graph(comp, frame, mode, power, duration, first, glitch_frames, glitch_power,
               clip_start, timing):
    outputs = list((comp.GetToolList(False, "MediaOut") or {}).values())
    require(len(outputs) == 1, "This composition needs one MediaOut.")
    output = outputs[0].FindMainInput(1)
    require(output and output.GetConnectedOutput(), "MediaOut has no image connected.")
    motion, tear = comp.FindTool(MOTION), comp.FindTool(TEAR)
    events = []
    if motion:
        data = motion.GetInput("Comments") or ""
        require(data.startswith(PREFIX), "Name conflict with an existing Fusion tool.")
        events = json.loads(data[len(PREFIX):])
        require(output.GetConnectedOutput().GetTool().Name == (TEAR if tear else MOTION),
                "The Beat Kit output chain was changed.")
    if tear:
        require(motion and tear.GetInput("Comments") == PREFIX.strip() and
                tear.Input.GetConnectedOutput().GetTool().Name == MOTION, "QVRTear node conflict.")
    if motion:
        path = modifier(motion.Center, "XYPath")
        for inp in (motion.Size, path.X, path.Y, motion.Angle):
            modifier(inp)
    if tear:
        modifier(tear.Blend)
        modifier(modifier(tear.Center, "XYPath").X)
    elif mode in ("Glitch", "Both"):
        require(not any(comp.FindTool("QVRBand" + str(i)) for i in range(1, 4)),
                "Name conflict with a QVRBand node.")
    if mode not in ("Clear", "Remove"):
        for tool in (outputs[0], motion, tear):
            require(not tool or not tool.GetAttrs().get("TOOLB_PassThrough"),
                    "A Beat Kit or MediaOut node is bypassed in Fusion.")
        if motion:
            require(motion.GetInput("Blend", frame) > 0, "QVRKick Blend is zero in Fusion.")
    events = event_edit(events, mode, frame, power, duration, first, glitch_frames, glitch_power,
                        clip_start, timing)
    curves = envelopes(events)
    comp.Lock()
    try:
        comp.StartUndo("Beat Kit " + mode)
        try:
            if not motion:
                motion = make_motion(comp, output)
            if not tear and mode in ("Glitch", "Both"):
                tear = make_tear(comp, output, motion)
                tear.SetInput("Comments", PREFIX.strip())
            path = modifier(motion.Center, "XYPath")
            inputs = [(motion,"Size"), (path,"X"), (path,"Y"), (motion,"Angle")]
            if tear:
                inputs += [(tear,"Blend"), (modifier(tear.Center, "XYPath"),"X")]
            # Fusion doesn't undo in-place SetKeyFrames edits. Swapping the
            # modifier instead lets Undo restore both the keys and event list.
            for (owner, key), keys in zip(inputs, curves):
                spline = comp.BezierSpline()
                spline.SetKeyFrames(keys, True)
                setattr(owner, key, spline)
            motion.SetInput("Comments", PREFIX + json.dumps(events, separators=(",", ":")))
            require(abs(motion.GetInput("Size", frame) - curves[0].get(frame, {1: 1})[1]) < 1e-5,
                    "Fusion did not accept the zoom keys.")
            if mode in ("Glitch", "Both"):
                require(tear.GetInput("Blend", frame) > .99, "Fusion did not accept the glitch keys.")
        finally:
            comp.EndUndo(True)
    finally:
        comp.Unlock()
    return events


def execute(t, mode, power, duration, anchor=None, glitch_frames=2, glitch_power=None):
    if mode == "Shake":
        require(anchor and anchor.identity == t.identity, "Select the same clip and set the start again.")
        require(t.offset > anchor.offset, "Move forward to the end of the drum roll.")
    item = t.item
    existing = item.GetFusionCompCount()
    require(existing or mode not in (*CLIP_ACTIONS, "Remove"), "No Beat Kit effects on this clip.")
    comp = item.GetFusionCompByIndex(1) if existing else item.AddFusionComp()
    require(comp, "Resolve could not open this clip in Fusion.")
    attrs = comp.GetAttrs()
    if mode in CLIP_ACTIONS:
        return apply(comp, int(attrs["COMPN_RenderStart"]), mode)
    start = clip_origin(item, comp, attrs, t.rate, t.fps)
    frame = source_frame(start + t.offset * t.rate)
    t.fusion_frame = frame
    require(attrs["COMPN_GlobalStart"] <= frame <= attrs["COMPN_GlobalEnd"],
            "Playhead is outside the Fusion source range.")
    require(attrs["COMPN_RenderStart"] <= frame <= attrs["COMPN_RenderEnd"],
            "Hit falls outside the clip's Fusion render range. Check the trim or retime.")
    first = None
    timing = None
    pos = start + (anchor.offset if mode == "Shake" else t.offset) * t.rate
    if mode == "Shake":
        first = source_frame(pos)
    if t.rate != 1:
        timing = (t.rate, pos - source_frame(pos),
                  t.offset - anchor.offset if mode == "Shake" else t.offset)
    return apply(comp, frame, mode, power, duration, first, glitch_frames, glitch_power,
                 source_frame(start), timing)


def resolve_api():
    base = Path(os.environ["PROGRAMDATA"]) / "Blackmagic Design/DaVinci Resolve/Support/Developer/Scripting/Modules"
    sys.path.insert(0, str(base))
    import DaVinciResolveScript as bmd
    app = bmd.scriptapp("Resolve")
    require(app, "Start Resolve Studio and enable local scripting.")
    return app


def number(raw, label, maximum, whole=False):
    message = f"{label} must be " + (f"1–{maximum} whole frames." if whole else f"0.1–{maximum}%.")
    try:
        value = int(raw) if whole else float(raw.strip().replace(",", "."))
    except ValueError:
        raise ValueError(message) from None
    require((1 if whole else .1) <= value <= maximum, message)
    return value


class Panel:
    def __init__(self, win):
        import tkinter as tk
        self.win, self.app, self.anchor = win, None, None
        self.power = 1.
        self.fields = {}
        win.title(TITLE)
        win.resizable(False, False)
        win.attributes("-topmost", True)
        bg, muted, text = "#17191e", "#b6bdc9", "#f7f6f2"
        win.configure(bg=bg, padx=14, pady=12)
        for i in range(3):
            win.columnconfigure(i, weight=1, minsize=108, uniform="col")

        def label(row, caption, color=muted):
            w = tk.Label(win, text=caption, fg=color, bg=bg, font=("Segoe UI", 9, "bold"),
                         anchor="w", justify="left")
            w.grid(row=row, column=0, columnspan=3, sticky="ew", padx=3, pady=(6, 3))
            return w

        def button(row, col, caption, action, span=1, color="#343943"):
            w = tk.Button(win, text=caption, command=action, fg=text, bg=color, relief="flat",
                          activebackground="#8b382b", activeforeground="white", bd=0,
                          font=("Segoe UI", 10, "bold"), cursor="hand2", pady=6)
            w.grid(row=row, column=col, columnspan=span, padx=3, pady=3, sticky="ew")
            return w

        def choices(row, key, options):
            group = {}
            def select(value):
                setattr(self, key, value)
                for k, w in group.items():
                    w.configure(bg="#855237" if k == value else "#292d35")
            for i, (name, value) in enumerate(options):
                group[value] = button(row, i, name, lambda v=value: select(v))
            select(getattr(self, key))

        def field(row, col, key, initial, maximum, step):
            var = tk.StringVar(win, value=str(initial))
            self.fields[key] = var
            entry = tk.Spinbox(win, from_=step, to=maximum, increment=step, textvariable=var,
                               relief="flat", fg=text, bg="#292d35", buttonbackground="#495061",
                               insertbackground=text, justify="center", width=7,
                               font=("Segoe UI", 11, "bold"), highlightthickness=1,
                               highlightbackground="#39404a", highlightcolor="#ffae85")
            entry.grid(row=row, column=col, sticky="ew", padx=3, pady=3, ipady=3)
            entry.bind("<FocusIn>", lambda e: entry.selection_range(0, "end"))

        def caption(row, col, title):
            tk.Label(win, text=title, bg=bg, fg=muted, font=("Segoe UI", 9, "bold")).grid(
                row=row, column=col, padx=2, pady=2)

        label(0, "IMPACT   /   AT PLAYHEAD", "#ffae85")
        caption(1, 0, "Effect")
        caption(1, 1, "Frames")
        caption(1, 2, "Strength %")
        caption(2, 0, "Zoom")
        caption(3, 0, "Glitch")
        field(2, 1, "zoom_len", 9, 600, 1)
        field(2, 2, "zoom_pct", 2.6, 100, .1)
        field(3, 1, "glitch_len", 2, 600, 1)
        field(3, 2, "glitch_pct", 1.4, 25, .1)
        for i, mode in enumerate(("Zoom", "Glitch", "Both")):
            button(4, i, mode, lambda k=mode: self.run(k), color="#a13c2a")
        self.range = label(5, "DRUM ROLL   /   SAME CLIP", "#ffae85")
        choices(6, "power", [("Light", .6), ("Normal", 1.), ("Heavy", 1.6)])
        button(7, 0, "Start Shake", lambda: self.run("Start"))
        button(7, 1, "End Shake", lambda: self.run("Shake"))
        button(7, 2, "Cancel", self.cancel)
        button(8, 0, "Remove effect at playhead", lambda: self.run("Remove"), 3)
        label(9, "BEAT KIT   /   SELECTED CLIP", "#ffae85")
        button(10, 0, "Undo", lambda: self.run("Undo"))
        button(10, 1, "Redo", lambda: self.run("Redo"))
        button(10, 2, "Clear All", lambda: self.run("Clear"), color="#743631")
        for shortcut, action in (("<Control-z>", "Undo"), ("<Control-Shift-Z>", "Redo"),
                                 ("<Control-y>", "Redo")):
            win.bind(shortcut, lambda event, mode=action: self.run(mode))
        self.status = label(11, "Select a video clip and park the playhead.")
        self.status.configure(height=2, width=36, wraplength=320)
        self.win.after(100, self.check)

    def message(self, msg, error=False):
        self.status.configure(text=msg, fg="#ff967e" if error else "#bdddc5")

    def check(self):
        try:
            self.app = resolve_api()
            self.message("Ready  /  Resolve " + self.app.GetVersionString() +
                         "\nSelect one video clip and pause on a beat.")
        except Exception as exc:
            self.message(str(exc), True)

    def cancel(self):
        self.anchor = None
        self.range.configure(text="DRUM ROLL   /   SAME CLIP")
        self.message("Shake start cleared.")

    def run(self, mode):
        try:
            zoom_n, glitch_n, power, glitch_power = 9, 2, self.power, 1.
            if mode in ("Zoom", "Both"):
                zoom_n = number(self.fields["zoom_len"].get(), "Zoom length", 600, True)
                power = number(self.fields["zoom_pct"].get(), "Zoom", 100) / 2.6
            if mode in ("Glitch", "Both"):
                glitch_n = number(self.fields["glitch_len"].get(), "Glitch length", 600, True)
                glitch_power = number(self.fields["glitch_pct"].get(), "Glitch", 25) / 1.4
            if self.app is None:
                self.app = resolve_api()
            t = target(self.app, mode not in CLIP_ACTIONS)
            if mode == "Start":
                self.anchor = t
                self.range.configure(text="DRUM ROLL   /   FROM  " + t.tc)
                self.message("Move to the first steady frame and press End Shake.")
                return
            events = execute(t, mode, power, zoom_n, self.anchor, glitch_n, glitch_power)
            if mode in ("Shake", "Clear"):
                self.cancel()
            verb = {"Remove": "Removed", "Clear": "Cleared"}.get(mode, mode)
            details = t.item.GetName()[:40]
            if t.rate != 1 and mode in ("Zoom", "Glitch", "Both"):
                details = f"{100*t.rate:g}%  /  Fusion frame {t.fusion_frame}"
                if t.rate < 1:
                    details += "  /  shared frames"
            self.message(f"{verb}   /   V{t.track}    {t.tc}   /   {len(events)} on clip\n" + details)
        except Exception as exc:
            self.app = None
            self.message(str(exc) or type(exc).__name__, True)


def main():
    import tkinter as tk
    win = tk.Tk()
    Panel(win)
    win.mainloop()


if "resolve" in globals() or "fusion" in globals() or Path(sys.executable).stem.lower() in ("resolve", "fuscript"):
    # Keep Resolve's UI thread free while the editor moves the playhead.
    script = Path(os.environ["APPDATA"]) / "Blackmagic Design/DaVinci Resolve/Support/Fusion/Scripts/Utility/QVR Beat Kit.py"
    subprocess.Popen(["pyw.exe", "-3.13", str(script)], creationflags=subprocess.CREATE_NO_WINDOW)
elif __name__ == "__main__":
    main()
