"""Makes Misc/quakevr/upgrade11/fixtures.zip, the 1.1.0 release's config and saves for upgrade11_test.sh.

usage: python make_fixtures.py <1.1's quakevr folder>

How the inputs were made (2026-12-03, the 1.1.0 build: `git archive v1.1.0` into a scratch folder, built with the kit's
build.sh, run headless with the mock headset by run11.py in this folder; id1, hipnotic, rogue and ad beside it):
  - upg11_user.cfg: a fresh 1.1 config with a player's changes (height, hand angles, world scale, snap turn, Always Run
    Vanilla's speeds, r_scale 2, angle limits, a few vr_ settings incl. vr_messages_hologram 0, binds k and j), written
    by 1.1's writeconfig (sparse, vr_cfg_version 224, vr_bindings_version 3: X +reloadoff, the right stick +reloadmain).
  - upg11_scrambled.cfg: 1.1's `vr_config_test scramble` (every plain vr_ setting 7 or 8) written the same way, its
    version settings put back to 1.1's (224, 3, menu 1, props 68, wofs 78): every setting's line through the upgrade.
  - upg11_*_loaded.cfg: 1.1's own `vr_config_test dumpfull` after `exec <cfg>; vr_migrate_config; vr_checkbindings`:
    what 1.1 made of each config (its clamps), the expectation 1.2 is held to (only the lines' settings are kept here).
  - upg11_*.sav: 1.1's saves: e1m1 with every weapon (impulse 9), the agrunt_shootout scene mid-fight (armed grunts
    shooting, crates, guns shot out), the bench_crowd_ad scene mid-fight (AD and Quake monsters), AD's ad_crucial at its
    start (21 delayed monsters still waiting for their triggers).
"""
import re, sys, zipfile, os

src = sys.argv[1]
here = os.path.dirname(os.path.abspath(__file__))
LINE = re.compile(r'^(\S+) "(.*)"$')


def cfg_names(text):
    return {m.group(1) for m in (LINE.match(l) for l in text.splitlines()) if m and m.group(1) != "bind"}


with zipfile.ZipFile(os.path.join(here, "fixtures.zip"), "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
    for kind in ("user", "scrambled"):
        cfg = open(os.path.join(src, "upg11_%s.cfg" % kind), errors="replace").read()
        names = cfg_names(cfg)
        z.writestr("upg11_%s.cfg" % kind, cfg)
        loaded = open(os.path.join(src, "upg11_%s_loaded.cfg" % kind), errors="replace").read().splitlines()
        keep = [l for l in loaded if LINE.match(l) and LINE.match(l).group(1) in names]
        z.writestr("upg11_%s_expect.txt" % kind, "\n".join(keep) + "\n")
    for name in ("e1m1", "agrunts", "adcrowd", "adcrucial"):
        z.write(os.path.join(src, "upg11_%s.sav" % name), "upg11_%s.sav" % name)
print("fixtures.zip: %d bytes" % os.path.getsize(os.path.join(here, "fixtures.zip")))
