# Mock-hand plays for vr_rope_climb_test (docs/vr-port/ROPES.md, "Tests"): python rope_plays.py <out dir>
# writes rope_climb.txt and rope_jump.txt there. The test hangs a rope half a metre ahead of the player (tracking space:
# +x right, +y up, -z forward; the hands at x +-0.02, z -0.5 are at it); the plays' "cmd vr_rope_climb_check" lines are
# the checks, at the plays' own times (the game clock: the same at any frame rate).
#   rope_climb: the off hand takes the rope at 1.45 m, the main hand higher (1.85 m) and pulls down to 1.25 while the off
#     hand goes up and takes it higher, and pulls down in turn: two pulls, the body up at least 30 units; then down: the
#     main hand under the off one, the off hand lets go, the main hand pushes up 0.6 m (down at least 15); both hands
#     on it, a sideways nudge of its swing (150 units/s), the body swung at least 15 units, let go: the fall keeps the
#     rope's speed at the hands (at least 60 units/s level)
#   rope_jump: up one pull, both hands on it, the nudge, a jump: up at least 0.6 of vr_rope_jump over the rope's own
import os
import sys

REST = {"off": (-0.12, 1.2, -0.3), "main": (0.12, 1.2, -0.3)}
AT = {"off": -0.02, "main": 0.02}
HANDS_JITTER = 1.0  # (ropejitter) units: a drawn palm's, arm's or elbow's jitter a frame at most, pumped (were 2.3-2.7)
HANDS_GAP = 1.5  # units: the palm off the drawn rope, the wrist off the arm, at most (0.9, 0)
WRIST_BEND = "45 60"  # (ropewrist) degrees: a drawn hand's wrist bend (the hand off the forearm's way) on the rope, pole or
# chain: its mean and most at most (were 75-79 and 86-108)
WRIST_BEND_PUMPED = "45 75"  # pumped: the swing's moments bend it further
FWD = -0.5


class Play:
    def __init__(self):
        self.lines = []
        for h, p in REST.items():
            self.key(0.0, h, p)

    def key(self, t, hand, p, roll=0.0, yaw=0.0):
        self.lines.append(f"{t:.3f} {hand} {p[0]:.3f} {p[1]:.3f} {p[2]:.3f} 0 {yaw:.1f} {roll:.1f}")

    def head(self, t, p, yaw=0.0):
        self.lines.append(f"{t:.3f} head {p[0]:.3f} {p[1]:.3f} {p[2]:.3f} 0 {yaw:.1f} 0")

    def rope(self, t, hand, y):
        self.key(t, hand, (AT[hand], y, FWD))

    def cmd(self, t, c):
        self.lines.append(f"{t:.3f} cmd {c}")

    def check(self, t, c):
        self.cmd(t, "vr_rope_climb_check " + c)

    def write(self, path):
        with open(path, "w", newline="\n") as f:
            f.write("\n".join(self.lines) + "\n")


def up_two(p):
    # the off hand takes it, then hand over hand: two pulls
    p.rope(0.5, "off", 1.45)
    p.cmd(0.7, "+graboff")
    p.check(0.9, "held 1")
    p.check(0.9, "mark")
    p.key(0.9, "main", REST["main"])
    p.rope(1.4, "main", 1.85)
    p.cmd(1.5, "+grabmain")
    p.check(1.6, "held 2")
    p.rope(1.6, "main", 1.85)
    p.cmd(1.65, "-graboff")
    p.rope(1.65, "off", 1.45)
    p.rope(2.4, "main", 1.25)
    p.key(1.9, "off", (-0.12, 1.3, -0.3))
    p.rope(2.5, "off", 1.85)
    p.cmd(2.6, "+graboff")
    p.rope(2.6, "off", 1.85)
    p.cmd(2.7, "-grabmain")
    p.rope(2.7, "main", 1.25)
    p.rope(3.4, "off", 1.25)
    p.key(2.9, "main", (0.12, 1.3, -0.3))
    p.check(3.5, "rose 30")


def climb():
    p = Play()
    up_two(p)
    # down: the main hand under the off one, the off lets go, the main pushes up
    p.rope(3.7, "main", 1.0)
    p.cmd(3.8, "+grabmain")
    p.check(3.85, "mark")
    p.cmd(3.9, "-graboff")
    p.rope(3.9, "main", 1.0)
    p.rope(3.9, "off", 1.25)
    p.rope(4.6, "main", 1.6)
    p.check(4.7, "lowered 15")
    p.check(4.75, "mark")
    # both hands, the nudge, the swing, let go
    p.key(4.1, "off", (-0.12, 1.3, -0.3))
    p.rope(5.0, "off", 1.75)
    p.cmd(5.1, "+graboff")
    p.check(5.3, "held 2")
    p.check(5.3, "grip 2")
    p.check(5.3, "sink 0.3")  # (ropes8a: round the rope, not through it)
    p.check(5.3, "thumb 60")  # (ropes12: the thumbs wrap it the other way round from the fingers)
    p.check(5.3, "mark")
    p.check(5.3, "nudge 150")
    p.check(5.6, "moved 15")
    p.check(5.6, "legjerk 2.5")  # (ropes14: the feet eased as the swing moves the rope, vr_rope_leg_smooth; 4.0 without)
    p.cmd(5.65, "-graboff")
    p.cmd(5.65, "-grabmain")
    p.check(5.72, "flung 60")
    p.check(5.8, "done")
    return p


def lookout(pulls=24):
    # (lookout2) vr_lookout_test vr: hand over hand up vrstart's lookout rope (from its beam 404 up to the ground), no
    # checks of its own: the test watches the feet and, once over the deck, stops the play and jumps. Each pull: the
    # free hand reaches up to 1.85 and takes the rope, the other lets go, the new one pulls down to 1.25.
    p = Play()
    p.rope(0.5, "off", 1.45)
    p.cmd(0.7, "+graboff")
    p.key(0.9, "main", REST["main"])
    p.rope(1.4, "main", 1.85)
    p.cmd(1.5, "+grabmain")
    h, o, t, low = "main", "off", 1.5, {"off": 1.45, "main": 1.85}
    for _ in range(pulls):
        p.rope(t + 0.1, h, 1.85)
        p.rope(t + 0.15, o, low[o])
        p.cmd(t + 0.15, "-grab" + o)
        p.key(t + 0.4, o, (REST[o][0], 1.3, -0.3))
        p.rope(t + 0.9, h, 1.25)
        p.rope(t + 1.0, o, 1.85)
        p.cmd(t + 1.1, "+grab" + o)
        low[h] = 1.25
        h, o, t = o, h, t + 1.1
    return p


def jump():
    p = Play()
    up_two(p)
    p.rope(3.6, "main", 1.75)
    p.cmd(3.7, "+grabmain")
    p.check(3.9, "held 2")
    p.check(3.9, "nudge 150")
    p.cmd(4.2, "+jump")
    p.check(4.25, "jumped")
    p.cmd(4.3, "-jump")
    p.check(4.4, "done")
    return p


def pump():
    # up, both hands, the forward key held 6 s: the swing pumped (pushed only while it swings forward) to the cap
    p = Play()
    up_two(p)
    p.rope(3.6, "main", 1.75)
    p.cmd(3.7, "+grabmain")
    p.check(3.9, "held 2")
    p.check(3.9, "mark")
    # (bugsweep2: run held, +speed: the pump is full at the run's move (vr_climb.cpp pumpFullMove 400); since the Walk
    # default (cl_alwaysrun 0) the forward key alone pumps half: 238 of 250)
    p.cmd(3.9, "+speed")
    p.cmd(3.9, "+forward")
    p.check(9.9, "swing 250")
    p.cmd(9.9, "-forward")
    p.cmd(9.9, "-speed")
    p.check(9.95, "held 2")
    p.check(10.0, "done")
    return p


def hands():
    # (ropejitter, his VR note start 2026-11-30 17:04: the hands and arms jittered and came off a fast-moving rope or
    # chain) up, both hands, the forward key held 6 s: pumped to the cap; from 4.5 s the drawn hands sampled each frame
    # (their jitter, off the drawn rope, the wrists off the arms): smooth and on it. (A regrab higher up while swinging
    # this fast misses: the rope slants, a hold far up it is off to a side; not played.)
    p = Play()
    up_two(p)
    p.rope(3.6, "main", 1.75)
    p.cmd(3.7, "+grabmain")
    p.check(3.9, "held 2")
    p.check(3.9, "mark")
    p.cmd(3.9, "+forward")
    p.check(4.5, "handsmark")
    p.check(9.9, f"wrist {WRIST_BEND_PUMPED}")  # (ropewrist: the wrists' bend; before "hands", which ends the sampling)
    p.check(9.9, f"hands {HANDS_JITTER} {HANDS_GAP}")
    p.check(9.9, "swing 200")
    p.cmd(9.9, "-forward")
    p.check(9.95, "held 2")
    p.check(10.0, "done")
    return p


def calm():
    # (ropes6) climbing up hand over hand, the body close to the rope: four pulls (the main hand, then the off, ...),
    # each regrab higher; the rope's swing at the hands and its free end barely move (calm: at most these units/s)
    p = Play()
    p.rope(0.5, "off", 1.45)
    p.cmd(0.7, "+graboff")
    p.check(0.9, "held 1")
    p.check(1.0, "mark")
    t = 1.0
    hold, free = "off", "main"
    for _ in range(4):
        grab = {"off": "+graboff", "main": "+grabmain"}
        drop = {"off": "-graboff", "main": "-grabmain"}
        p.key(t, free, (AT[free] * 6, 1.3, -0.3))
        p.rope(t + 0.4, free, 1.85)
        p.cmd(t + 0.5, grab[free])
        p.rope(t + 0.6, free, 1.85)
        p.cmd(t + 0.65, drop[hold])
        p.rope(t + 0.65, hold, 1.45)
        p.rope(t + 1.4, free, 1.25)
        p.key(t + 0.9, hold, (AT[hold] * 6, 1.3, -0.3))
        t += 1.4
        hold, free = free, hold
    p.check(t + 0.1, "rose 50")
    p.check(t + 0.1, "calm 25 30")
    p.check(t + 0.2, "done")
    return p


def short():
    # (ropes6; rope_climb_test.sh hangs a short rope for it, its end near the legs) both hands take it overhead and pull
    # him up off the floor: the feet hang under him, not reaching up for its end
    p = Play()
    top, low = 2.05, 1.2
    p.rope(0.5, "off", top)
    p.rope(0.5, "main", top)
    p.cmd(0.6, "+graboff")
    p.cmd(0.7, "+grabmain")
    p.check(0.9, "held 2")
    p.rope(1.0, "off", top)
    p.rope(1.0, "main", top)
    p.rope(1.8, "off", low)
    p.rope(1.8, "main", low)
    p.check(2.6, "held 2")
    p.check(2.6, "legs 10")
    p.check(2.7, "done")
    return p


def pole(material):
    # (ropes7; rope_climb_test.sh stands a pole for it, `vr_rope_climb_test <play> 0 wood|metal`) up hand over hand as on
    # a rope, the feet round it, the grips its material's sound; then down; it never moved
    p = Play()
    up_two(p)
    p.check(3.5, "held 1")
    p.check(3.5, "wrapped 14")
    p.check(3.5, f"sound {material}")
    p.check(3.5, "sink 0.3")  # (ropes8a: the drawn hand round it, not through it)
    p.check(3.5, "thumb 60")  # (ropes12: the thumb wraps it the other way round from the fingers)
    p.check(3.5, "fixed")
    p.check(3.5, "legjerk 2.5")  # (ropes14: the feet eased as he climbs it, vr_rope_leg_smooth)
    p.check(3.5, "thumbmark")  # (ropes14: the thumb's tweaks turn it, by the thickness)
    p.cmd(3.5, "tune vr_rope_thumb_lift 60")
    p.check(3.65, "thumbmoved 6")
    p.cmd(3.65, "tune vr_rope_thumb_lift 0")
    p.rope(3.7, "main", 1.0)
    p.cmd(3.8, "+grabmain")
    p.check(3.85, "mark")
    p.cmd(3.9, "-graboff")
    p.rope(3.9, "main", 1.0)
    p.rope(3.9, "off", 1.25)
    p.rope(4.6, "main", 1.6)
    p.check(4.7, "lowered 15")
    p.check(4.7, "fixed")
    p.check(4.8, "done")
    return p


def pole_hands():
    # (ropewrist, his note 2026-12-01: the wrists bent at extreme angles) up a pole hand over hand, then hanging on it 2 s
    # with both hands: the drawn wrists' bend (the hand's way off the forearm's) at most WRIST_BEND, the hands smooth on it
    p = Play()
    up_two(p)
    p.rope(3.5, "main", 1.55)
    p.cmd(3.6, "+grabmain")
    p.check(3.7, "held 2")
    p.check(4.0, "handsmark")
    p.check(6.0, f"wrist {WRIST_BEND}")
    p.check(6.0, f"hands {HANDS_JITTER} {HANDS_GAP}")
    p.check(6.0, "fixed")
    p.check(6.1, "done")
    return p


def pole_jump():
    # (ropes10, his notes 2026-11-23 2 and 6; a wooden pole) up hand over hand, both hands on it, jump with the grips
    # still held (as a hand does): a normal jump's speed up and pushed off it, then a free fall to the floor, the held
    # grips never taking it again; let go of them on the floor
    p = Play()
    up_two(p)
    p.rope(3.6, "main", 1.75)
    p.cmd(3.7, "+grabmain")
    p.check(3.9, "held 2")
    p.cmd(4.2, "+jump")
    p.check(4.22, "polejumped")
    p.cmd(4.3, "-jump")
    p.check(5.6, "fellfree")
    p.cmd(5.7, "-graboff")
    p.cmd(5.7, "-grabmain")
    p.check(5.8, "done")
    return p


def monkey(end):
    # (ropes7; rope_climb_test.sh strings a rope level overhead across him, `vr_rope_climb_test <play> 0 strung`) both
    # hands take it overhead (2.0 m), pull down to 1.6 (hanging under it, a monkey traverse, the feet up and hanging),
    # then hand over hand to his right twice (the free hand a step on, both hands drawn back: the body goes along), then
    # `end`: "drop" lets go of both (a fall), "jump" jumps off
    p = Play()
    y0, y1, z = 2.0, 1.6, FWD - 0.15  # (the rope 0.65 m ahead: clear of his box)
    p.key(0.5, "off", (-0.15, y0, z))
    p.key(0.5, "main", (0.15, y0, z))
    p.cmd(0.6, "+graboff")
    p.cmd(0.7, "+grabmain")
    p.check(0.9, "where")
    p.check(0.9, "held 2")
    p.check(0.9, "mark")
    p.key(1.0, "off", (-0.15, y0, z))
    p.key(1.0, "main", (0.15, y0, z))
    p.key(1.8, "off", (-0.15, y1, z))
    p.key(1.8, "main", (0.15, y1, z))
    p.check(1.9, "monkey 10")
    p.check(1.9, "legs 10")
    p.check(1.9, "monkeygrip 2")  # (ropes8b: overhand under it, the knuckles up, the body's arms reaching the hands)
    p.check(1.92, "mark")
    t = 2.0
    hands = [("off", "-graboff", "+graboff", -0.15), ("main", "-grabmain", "+grabmain", 0.15)]
    xs = {"off": -0.15, "main": 0.15}
    for k in range(2):
        hand, drop, grab, _ = hands[k]
        other = hands[1 - k][0]
        p.cmd(t, drop)
        p.key(t, hand, (xs[hand], y1, z))
        p.key(t + 0.2, hand, (xs[hand], y1 - 0.1, z))
        xs[hand] = xs[other] + 0.2
        p.key(t + 0.4, hand, (xs[hand], y1, z))
        p.cmd(t + 0.5, grab)
        p.key(t + 0.6, hand, (xs[hand], y1, z))
        p.key(t + 0.6, other, (xs[other], y1, z))
        for h in ("off", "main"):
            xs[h] -= 0.3
        p.key(t + 1.3, "off", (xs["off"], y1, z))
        p.key(t + 1.3, "main", (xs["main"], y1, z))
        t += 1.4
    p.check(t, "held 2")
    p.check(t, "along 15")
    p.check(t + 0.02, "mark")
    if end == "drop":
        p.cmd(t + 0.1, "-graboff")
        p.cmd(t + 0.1, "-grabmain")
        p.check(t + 0.45, "dropped 5")
    else:
        p.cmd(t + 0.1, "+jump")
        p.check(t + 0.15, "jumped")
        p.cmd(t + 0.2, "-jump")
    p.check(t + 0.5, "done")
    return p


def pole_through():
    # (ropes14, his VR note 2026-11-23: no collision with it a moment after letting go) up a wooden pole, jump off it with
    # the grips held, then straight back through it at 320 units/s (a jump where he looks, the pole in the way): let
    # through (vr_rope_letgo_pass), on its far side
    p = Play()
    up_two(p)
    p.rope(3.6, "main", 1.75)
    p.cmd(3.7, "+grabmain")
    p.check(3.9, "held 2")
    p.cmd(4.2, "+jump")
    p.check(4.22, "polejumped")
    p.check(4.24, "aimthrough 320")
    p.cmd(4.3, "-jump")
    p.check(4.5, "passedthrough 8")
    p.cmd(4.6, "-graboff")
    p.cmd(4.6, "-grabmain")
    p.check(4.7, "done")
    return p


MONKEY_Y0, MONKEY_Y1, MONKEY_Z = 2.0, 1.6, FWD - 0.15
ROLL = {"off": -90.0, "main": 90.0}  # (the controllers' palms turned the same way along the view: one grip)


def monkey_take(p, roll):
    # both hands take a level pole overhead (rolled: `roll` times ROLL), pulled down to hang under it
    for h, x in (("off", -0.15), ("main", 0.15)):
        p.key(0.5, h, (x, MONKEY_Y0, MONKEY_Z), roll * ROLL[h])
    p.cmd(0.6, "+graboff")
    p.cmd(0.7, "+grabmain")
    p.check(0.9, "held 2")
    for h, x in (("off", -0.15), ("main", 0.15)):
        p.key(1.0, h, (x, MONKEY_Y0, MONKEY_Z), roll * ROLL[h])
        p.key(1.8, h, (x, MONKEY_Y1, MONKEY_Z), roll * ROLL[h])


def monkey_keep():
    # (ropes14, his VR notes 2026-11-23 vrropes 22-52-01, 22-52-59) a level pole across him taken with the controllers
    # turned (the grip marked); his head turned round and moved across under it (as he looks back at his hands): each hand
    # keeps the grip it took; the main hand let go and taken again turned the other way: that grip; then pulled down with
    # the two grips: up he goes (either grip climbs)
    p = Play()
    monkey_take(p, 1.0)
    p.check(1.9, "monkey 10")
    p.check(1.9, "gripmark")
    p.head(2.0, (0.0, 1.646, 0.0))
    p.head(2.6, (0.0, 1.646, -0.5), 170.0)
    for h, x in (("off", -0.15), ("main", 0.15)):  # (the controllers turned round on it too: the aim's way)
        p.key(2.0, h, (x, MONKEY_Y1, MONKEY_Z), ROLL[h])
        p.key(2.6, h, (x, MONKEY_Y1, MONKEY_Z), ROLL[h], 170.0)
        p.key(3.0, h, (x, MONKEY_Y1, MONKEY_Z), ROLL[h])
    p.check(1.9, "where")
    p.check(2.8, "where")
    p.check(2.8, "held 2")
    p.check(2.8, "gripkept 0.95")
    p.head(3.0, (0.0, 1.646, 0.0))
    p.cmd(3.2, "-grabmain")
    p.key(3.2, "main", (0.15, MONKEY_Y1, MONKEY_Z), ROLL["main"])
    p.key(3.5, "main", (0.15, MONKEY_Y1 - 0.1, MONKEY_Z), -ROLL["main"])
    p.key(3.8, "main", (0.15, MONKEY_Y1, MONKEY_Z), -ROLL["main"])
    p.cmd(3.9, "+grabmain")
    p.check(4.1, "held 2")
    p.check(4.1, "gripflipped 0.9")
    p.check(4.1, "mark")
    p.key(4.2, "off", (-0.15, MONKEY_Y1, MONKEY_Z), ROLL["off"])
    p.key(4.2, "main", (0.15, MONKEY_Y1, MONKEY_Z), -ROLL["main"])
    p.key(4.9, "off", (-0.15, MONKEY_Y1 - 0.25, MONKEY_Z), ROLL["off"])
    p.key(4.9, "main", (0.15, MONKEY_Y1 - 0.25, MONKEY_Z), -ROLL["main"])
    p.check(5.0, "rose 5")
    p.cmd(5.1, "-graboff")
    p.cmd(5.1, "-grabmain")
    p.check(5.3, "done")
    return p


def monkey_support():
    # (ropes14, his VR note vrropes 22-54-18) hanging under a level pole, both hands pushed down (the body lifted over it):
    # the wrists turn over it (the palms on top, the knuckles down); the hands back up (under it again): turned back
    p = Play()
    monkey_take(p, 0.0)
    p.check(1.9, "monkeygrip 2")
    for h, x in (("off", -0.15), ("main", 0.15)):
        p.key(2.0, h, (x, MONKEY_Y1, MONKEY_Z))
        p.key(2.8, h, (x, 0.85, MONKEY_Z))
        p.key(3.2, h, (x, 0.85, MONKEY_Z))
        p.key(4.0, h, (x, MONKEY_Y1, MONKEY_Z))
    p.check(3.1, "where")
    p.check(3.2, "support 2")
    p.check(4.4, "monkeygrip 2")
    p.cmd(4.5, "-graboff")
    p.cmd(4.5, "-grabmain")
    p.check(4.7, "done")
    return p


if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else "."
    os.makedirs(out, exist_ok=True)
    monkey("drop").write(os.path.join(out, "monkey_drop.txt"))
    monkey("jump").write(os.path.join(out, "monkey_jump.txt"))
    monkey("drop").write(os.path.join(out, "pole_monkey.txt"))  # (ropes8a: on a level pole, `... 0 strungpole`)
    pole("wood").write(os.path.join(out, "pole_wood.txt"))
    pole("metal").write(os.path.join(out, "pole_metal.txt"))
    pole_hands().write(os.path.join(out, "pole_hands.txt"))  # (ropewrist: `... 0 wood`)
    pole_jump().write(os.path.join(out, "pole_jump.txt"))
    pole_through().write(os.path.join(out, "pole_through.txt"))
    monkey_keep().write(os.path.join(out, "monkey_keep.txt"))
    monkey_support().write(os.path.join(out, "monkey_support.txt"))
    climb().write(os.path.join(out, "rope_climb.txt"))
    jump().write(os.path.join(out, "rope_jump.txt"))
    pump().write(os.path.join(out, "rope_pump.txt"))
    hands().write(os.path.join(out, "rope_hands.txt"))
    hands().write(os.path.join(out, "chain_hands.txt"))  # (ropejitter: `... 0 chain`)
    calm().write(os.path.join(out, "rope_calm.txt"))
    short().write(os.path.join(out, "rope_short.txt"))
    lookout().write(os.path.join(out, "lookout_climb.txt"))
    print("rope plays written to", out)
