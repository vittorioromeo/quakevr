"""mixworkers: the Quest launches' console files (scratch/msq_<scene>.cfg; a release build has no waitN: a `wait` is a
frame; every scene ends on "echo QR DONE"). One scene per variant (its extra console lines first):
  T2 = next as it is (fitCpus: 2 workers), T5 = vr_jobs_threads 5 (5 workers, fitCpus not acting), T3 = 3 workers.
Blocks, each on its map loaded fresh: vrstart's first grenade (the session's first crater), vrstart's first rocket,
vrstart's first grenade again (the same blast with everything used once: the first-use check), e1m1's first grenade,
then ordinary play with no carve (walking forward and back, 360 frames) on e1m1 and on vrstart.
TW = the warm frame's control: vr_geomod off at the load and turned on in play (the holes' program's first use is
then the frame it is turned on), then the first crater."""
import os

S = os.path.dirname(os.path.abspath(__file__))
VARIANTS = {"T2": "", "T5": "vr_jobs_threads 5\n", "T3": "vr_jobs_threads 3\n"}


def W(n):
    return "wait\n" * n


HEAD = "vr_geomod 1\nvr_profile 1\nvr_profile_hitch 1.5\nvr_dynres\nvr_render_scale\n"
LOAD = W(150) + "god\nnotarget\nimpulse 9\n" + W(72)


def idle(lab):
    return (W(10) + "snd_mixstats reset\necho QR T %s_idle\nsnd_mixtrace 0.01\n" % lab + W(40)
            + "snd_mixtrace 0\necho QR E %s_idle\nvr_profile_report 1\nsnd_mixstats\n" % lab)


def blast(lab, kind):
    return (W(10) + "vr_geomod_perf reset\nsnd_mixstats reset\nsnd_mixtrace 2\necho QR T %s\n" % lab
            + "vr_geomodx_test perf %s\nvr_geomodx_test perfcheck %s 100\nvr_geomod_perf sum %s\n" % (kind, lab, lab)
            + "echo QR E %s\nsnd_mixtrace 0\nvr_profile_report 8\nsnd_mixstats\nvr_snd_info\nvr_snd_voice_starts_stats\n" % lab)


def play(lab):
    return (W(20) + "snd_mixstats reset\necho QR T %s\n+forward\n" % lab + W(180) + "-forward\n+back\n" + W(180)
            + "-back\necho QR E %s\nvr_profile_report 5\nsnd_mixstats\n" % lab)


def scene(extra):
    s = HEAD + extra + "vr_jobs_info\n"
    for m, kind, lab, quiet in (("vrstart", "grenade", "vrstart_grenade", True), ("vrstart", "rocket", "vrstart_rocket", True),
                                ("vrstart", "grenade", "vrstart_grenade2", False), ("e1m1", "grenade", "e1m1_grenade", True)):
        s += "map %s\n" % m + LOAD + "vr_geomodx_test find\n" + (idle(lab) if quiet else "") + blast(lab, kind)
    for m in ("e1m1", "vrstart"):
        s += "map %s\n" % m + LOAD + play("%s_play" % m)
    return s + "vr_jobs_info\necho QR DONE\n"


for name, extra in VARIANTS.items():
    body = scene(extra)
    open(os.path.join(S, "msq_%s.cfg" % name), "w", newline="\n").write(body)
    print("wrote msq_%s.cfg" % name, body.count("\n"), "lines")

t = HEAD + "vr_geomod 0\nvr_jobs_info\nmap vrstart\n" + LOAD + W(40)
t += "echo QR T geomod_on\nvr_geomod 1\n" + W(40) + "echo QR E geomod_on\nvr_profile_report 1\n"
t += "vr_geomodx_test find\n" + blast("vrstart_grenade", "grenade") + "echo QR DONE\n"
open(os.path.join(S, "msq_TW.cfg"), "w", newline="\n").write(t)
print("wrote msq_TW.cfg", t.count("\n"), "lines")
