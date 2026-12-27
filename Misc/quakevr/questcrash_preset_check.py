"""questcrash_preset_check.py <mobile.log> <pc.log> -- checks questcrash_preset_test.sh's runs (see its header).
Prints PASS/FAIL lines and "questpreset: N passed, M failed"; exits 1 on a failure."""
import re
import sys


def sections(path):
    out, cur = {}, None
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = re.match(r"^QP (\w+)", line)
            if m:
                cur = out.setdefault(m.group(1), {})
                continue
            m = re.match(r'^"(\w+)" is "([^"]*)"', line)
            if m and cur is not None:
                cur[m.group(1)] = m.group(2)
    return out


def main():
    mobile, pc = sections(sys.argv[1]), sections(sys.argv[2])
    mobile_text = open(sys.argv[1], encoding="utf-8", errors="replace").read()
    passed = failed = 0

    def check(ok, what):
        nonlocal passed, failed
        print(("PASS " if ok else "FAIL ") + what)
        passed += ok
        failed += not ok

    pc_text = open(sys.argv[2], encoding="utf-8", errors="replace").read()
    for profile, text, version in (("Mobile", mobile_text, "1.1"), ("PC", pc_text, "1.3")):
        check("VK_DEVICE:" in text and f"Vulkan {version} of" in text, f"{profile}: Vulkan {version} device")
        check("QP end" in text and not re.search(r"VUID-|vk error|qvk:", text), f"{profile}: completed without Vulkan errors")
    budget = {"vr_render_scale": "0.9", "vr_xr_foveation": "3", "r_oit": "0", "vid_fsaa": "0", "vr_dynres": "1"}
    lighter = dict(budget, vr_render_scale="0.65", vr_xr_foveation="1")
    for name in ("standalone", "off", "low", "medium", "kept", "reverted", "pro", "prooff", "prolow"):
        expected = lighter if name.startswith("pro") else budget
        s = mobile.get(name)
        check(s is not None, f"Mobile {name}: section printed")
        if s is None:
            continue
        bad = {k: s.get(k) for k, v in expected.items() if s.get(k) != v}
        check(not bad, f"Mobile {name}: the budget rows at Standalone's {bad or ''}")
    check(mobile.get("off", {}).get("vr_tonemap") == "0", "Mobile off: Quake (off)'s own look row set (vr_tonemap 0)")
    check(mobile.get("low", {}).get("vr_shadow_dlights") == "0", "Mobile low: Low's shadowed dynamic lights held at 0")
    check(mobile.get("medium", {}).get("vr_shadow_maplights") == "0", "Mobile medium: Medium's shadowed map lights held at 0")
    check(mobile.get("medium", {}).get("vr_normalmaps") == "1", "Mobile medium: Medium's look applied (vr_normalmaps 1)")
    check(mobile.get("kept", {}).get("vr_normalmaps") == "0", "Mobile kept: Low at 20 ms frames kept (vr_normalmaps 0)")
    check(mobile_text.count("put back as before the pick") == 1, "Mobile: exactly one pick put back (the 500 ms one)")
    check(mobile.get("reverted", {}).get("vr_normalmaps") == "0", "Mobile reverted: High put back to Low (vr_normalmaps 0)")
    check(mobile.get("prolow", {}).get("vr_shadow_dlights") == "0", "Mobile Quest 2/Pro: Low keeps shadowed dynamic lights off")
    perf = mobile.get("perf", {})
    check(perf.get("vr_xr_refresh_rate") == "120" and perf.get("vr_render_scale") == "1"
          and perf.get("vr_xr_foveation") == "5", "Mobile keeps an explicit 120 Hz choice across a look change")
    custom = mobile.get("custom", {})
    check(custom.get("vr_xr_refresh_rate") == "90" and custom.get("vr_xr_foveation") == "3",
          f"Mobile config repair stays at 90 Hz for a customized preset {custom}")
    o = mobile.get("oldcfg", {})
    check(o.get("r_oit") == "0" and o.get("vr_dynres") == "1" and o.get("vr_render_scale") in ("0.9", "0.75", "0.65")
          and o.get("vr_xr_foveation") in ("3", "1"),
          f"Mobile oldcfg: a pre-questcrash config's budget rows set at a Standalone level by vr_quest_check {o}")
    check(o.get("vr_normalmaps") == "0", "Mobile oldcfg: the look's rows kept (vr_normalmaps 0)")
    check("vr_quest_check: the config has the PC's values" in mobile_text, "Mobile oldcfg: the repair said on the console")
    p = pc.get("pcoff", {})
    check(p.get("vr_render_scale") not in (None, "0.9") and p.get("vr_xr_foveation") == "0",
          "PC: leaving Standalone puts its rows back as before it (not the budget)")
    print(f"questpreset: {passed} passed, {failed} failed")
    sys.exit(1 if failed else 0)


main()
