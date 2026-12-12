"""questr29b: the Quest launches' console files (scratch/qb29_<scene>.cfg; a release build has no waitN: a `wait` is
a frame; every scene ends on "echo QR DONE").
  texab   questr29's own (item 1: the same views, dynres off, three 3 s windows a view)
  sound   item 2: vrstart's blast frame -- a rocket, a second rocket in the same map, a grenade, each first one on
          the map loaded fresh, then e1m1's rocket; the profile's hitch lines (their scopes), the report over the
          block (the `sound` row's max), snd_mixstats and vr_snd_info after each
  data    item 0: vrstart and e1m1 loaded once (the sounds a missing folder gave "Couldn't load" for)"""
import os
import shutil

S = os.path.dirname(os.path.abspath(__file__))


def W(n):
    return "wait\n" * n


def write(name, body):
    open(os.path.join(S, "qb29_%s.cfg" % name), "w", newline="\n").write(body)
    print("wrote", name, body.count("\n"), "lines")


shutil.copyfile(os.path.join(S, "qr29_texab.cfg"), os.path.join(S, "qb29_texab.cfg"))
print("copied texab")

HEAD = "vr_geomod 1\nvr_profile 1\nvr_profile_hitch 1.5\nvr_dynres\nvr_render_scale\n"
LOAD = W(150) + "god\nnotarget\nimpulse 9\n" + W(72)


def blast(lab, kind):
    return (W(10) + "vr_geomod_perf reset\nsnd_mixstats reset\necho QR T %s\n" % lab
            + "vr_geomodx_test perf %s\nvr_geomodx_test perfcheck %s 100\nvr_geomod_perf sum %s\n" % (kind, lab, lab)
            + "echo QR E %s\nvr_profile_report 8\nsnd_mixstats\nvr_snd_info\n" % lab)


sound = HEAD
sound += "map vrstart\n" + LOAD + "vr_geomodx_test find\n" + blast("vrstart_rocket", "rocket") + W(72) + blast("vrstart_rocket2", "rocket")
sound += "map vrstart\n" + LOAD + "vr_geomodx_test find\n" + blast("vrstart_grenade", "grenade")
sound += "map e1m1\n" + LOAD + "vr_geomodx_test find\n" + blast("e1m1_rocket", "rocket")
write("sound", sound + "echo QR DONE\n")

data = ("vr_profile 1\nmap vrstart\n" + W(300) + "echo QR T data_vrstart\nvr_snd_info\nmap e1m1\n" + W(300)
        + "echo QR T data_e1m1\nvr_profile_report 2\necho QR DONE\n")
write("data", data)
