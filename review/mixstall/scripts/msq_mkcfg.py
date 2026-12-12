"""mixstall: the Quest launches' console files (scratch/msq_<scene>.cfg; a release build has no waitN: a `wait` is a
frame; every scene ends on "echo QR DONE"). One scene per variant in VARIANTS (its extra console lines first):
vrstart's first grenade, vrstart's first rocket, e1m1's first grenade, each on the map loaded fresh; before each
blast 40 frames with every mix traced (the ordinary mixes), then the blast with every mix and join of 3 ms traced,
the profile's report over the block, snd_mixstats, the voices' stats."""
import os
import sys

S = os.path.dirname(os.path.abspath(__file__))
VARIANTS = {"M": ""}
for a in sys.argv[1:]:  # name=console lines separated by ';'
    k, v = a.split("=", 1)
    VARIANTS[k] = v.replace(";", "\n") + "\n"


def W(n):
    return "wait\n" * n


HEAD = "vr_geomod 1\nvr_profile 1\nvr_profile_hitch 1.5\nvr_dynres\nvr_render_scale\nvr_jobs_info\n"
LOAD = W(150) + "god\nnotarget\nimpulse 9\n" + W(72)


def idle(lab):
    return (W(10) + "snd_mixstats reset\necho QR T %s_idle\nsnd_mixtrace 0.01\n" % lab + W(40)
            + "snd_mixtrace 0\necho QR E %s_idle\nvr_profile_report 1\nsnd_mixstats\n" % lab)


def blast(lab, kind):
    return (W(10) + "vr_geomod_perf reset\nsnd_mixstats reset\nsnd_mixtrace 2\necho QR T %s\n" % lab
            + "vr_geomodx_test perf %s\nvr_geomodx_test perfcheck %s 100\nvr_geomod_perf sum %s\n" % (kind, lab, lab)
            + "echo QR E %s\nsnd_mixtrace 0\nvr_profile_report 8\nsnd_mixstats\nvr_snd_info\nvr_snd_voice_starts_stats\n" % lab)


def scene(extra):
    s = HEAD + extra
    for m, kind in (("vrstart", "grenade"), ("vrstart", "rocket"), ("e1m1", "grenade")):
        lab = "%s_%s" % (m, kind)
        s += "map %s\n" % m + LOAD + "vr_geomodx_test find\n" + idle(lab) + blast(lab, kind)
    return s + "echo QR DONE\n"


# "threads": where the game's threads run and at what priority, quiet and over a grenade's blast (vr_threads_info)
t = HEAD + "map vrstart\n" + LOAD + "vr_geomodx_test find\n" + W(10)
t += "echo QR T quiet\nvr_threads_info reset\n" + W(144) + "vr_threads_info\necho QR E quiet\n"
t += ("vr_geomod_perf reset\nsnd_mixstats reset\nsnd_mixtrace 3\necho QR T blast\nvr_threads_info reset\n"
      "vr_geomodx_test perf grenade\nvr_geomodx_test perfcheck x 100\nvr_threads_info\necho QR E blast\n"
      "snd_mixtrace 0\nsnd_mixstats\nvr_jobs_info\necho QR DONE\n")
open(os.path.join(S, "msq_threads.cfg"), "w", newline="\n").write(t)
print("wrote msq_threads.cfg")

for name, extra in VARIANTS.items():
    if name.startswith("thr"):  # (pass 2) a variant's own threads scene: its console lines, then the threads scene
        open(os.path.join(S, "msq_%s.cfg" % name), "w", newline="\n").write(extra + t)
        print("wrote msq_%s.cfg (threads)" % name)
        continue
    body = scene(extra)
    open(os.path.join(S, "msq_%s.cfg" % name), "w", newline="\n").write(body)
    print("wrote msq_%s.cfg" % name, body.count("\n"), "lines")
