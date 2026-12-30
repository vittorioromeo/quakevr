"""Fire on both sides of a campaign switch. Requires Dimension of the Machine for the MG1 route."""
import argparse
import re

from fixed_scene import run, settings
from qvrtest import Tally


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mg1", action="store_true", help="switch to the rerelease campaign from vrstart")
    args = settings("snd_precache", parser)
    test = Tally("snd_precache")
    # Start with a populated server sound index. Switching games can reuse the very same world model
    # address with a different precache. A new process for each stage would miss the regression.
    route = ["map vrstart", "vr_campaign_native mg1;wait30;map start" if args.mg1 else "map start",
             "changelevel hub" if args.mg1 else "changelevel e1m1", "restart"]
    fire = ("wait60;god;notarget;vr_debug_sound_log 3;vr_test_give_wid 31;impulse 149;wait30;"
            "+attack;wait8;-attack;wait30;vr_test_give_wid 5;impulse 149;wait30;+attack;wait8;-attack;wait60")
    scene = ("sv_random_seed 37;vr_debug_sound_log 3;bgmvolume 0;volume 0.3;"
             "vr_reload_mode 3;vr_reload_mode_sshot 3;vr_flat_ssg_break 1;vr_flat_autoreload 0;")
    scene += ";".join("echo SOUND_MAP;" + stage + ";" + fire for stage in route)
    log = run(args, "mg1" if args.mg1 else "id1", scene, flat=True, sound=True)
    parts = re.split(r"^SOUND_MAP\s*$", log, flags=re.M)[1:]
    test.check(len(parts) == len(route), "all map transitions completed in one game")
    if args.mg1:
        test.check("The Gateway" in log, "visited Dimension of the Machine")
    for step, part in zip(route, parts):
        missing = re.findall(r"^SV_(?:StartSound|LocalSound): (\S+) not precached", part, re.M)
        test.check(not missing, f"{step} no missing server sounds {missing[:3]}")
        heard = {name for name, left, right in re.findall(
            r"^heardlog: .*? ent 1 chan \d+ (\S+) .*?at the ear (\d+) (\d+)", part, re.M) if int(left) or int(right)}
        for sound in ("vr/derived/revolver_shot.wav", "weapons/shotgn2.wav", "vr/reload_ssg_open.wav",
                      "vr/reload_ssg_eject.wav"):
            test.check(sound in heard, f"{step} heard {sound}")
    return test.verdict()


if __name__ == "__main__":
    raise SystemExit(main())
