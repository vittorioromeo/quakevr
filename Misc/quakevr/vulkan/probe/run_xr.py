#!/usr/bin/env python3
"""run_xr.py -- the OpenXR probe (probe_xr.cpp) as a small app on the headset: builds, installs, runs, reads, uninstalls it.

  python run_xr.py                                all sections, as a Vulkan 1.1 device (what the game asks every Quest for)
  python run_xr.py --serial 2G0Y...               which headset, by adb's serial number (else ANDROID_SERIAL, else the only one)
  python run_xr.py --device13                     instance and device asked for as Vulkan 1.3
  python run_xr.py --validation                   under Khronos' layer, which then lies in the package: right or wrong, no times
  python run_xr.py --build-only                   the packages alone
  python run_xr.py -- --only=frames --repeats=40  what follows -- goes to the probe

Nobody has to wear the headset: it is woken, its sensor told that somebody does (as qvr-kit's quest_smoke.py does it), and
at the end, also after a failure, the sensor is given back and the app uninstalled. It takes the headset's lock. The app is
com.quakevr.vkprobe, debuggable and signed with a debug key made here: never another key. Its answers lie in its own files
folder and are read with run-as.

Results: scratch/probe/results/xr/quest11_<date>_<time>/, as run_probe.py's, with runtime.txt (the runtime's extensions and
formats, the extensions it adds to ours) beside them. Packages: scratch/probe/build/quest/xr/.

Needs what the game's Android build has: the SDK (ANDROID_HOME; build-tools 34.0.0, platforms;android-34), the NDK, a JDK 17
(JAVA_HOME) and Khronos' OpenXR loader unpacked from its AAR (QVR_OPENXR_AAR). Downloads nothing.
"""
import argparse
import io
import json
import os
import re
import shlex
import subprocess
import sys
import time
import zipfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import build_probe
import run_probe
from build_probe import HERE, NDK, OUT, BuildError
from run_probe import adb

PACKAGE = "com.quakevr.vkprobe"
JAVA = Path(os.environ.get("QVR_JAVA_HOME", "F:/QuakeVRDev/jdk-17"))
ANDROID = Path(os.environ.get("QVR_ANDROID_HOME", "F:/QuakeVRDev/android-sdk"))
OPENXR = Path(os.environ.get("QVR_OPENXR_AAR", "F:/QuakeVRDev/openxr/aar"))
TOOLS = ANDROID / "build-tools" / "34.0.0"
EXE = ".exe" if os.name == "nt" else ""
FOLDER = OUT / "build" / "quest" / "xr"
MANIFEST = f"""<?xml version="1.0" encoding="utf-8"?>
<manifest xmlns:android="http://schemas.android.com/apk/res/android" package="{PACKAGE}">
    <uses-feature android:name="android.hardware.vr.headtracking" android:required="true" android:version="1" />
    <uses-permission android:name="org.khronos.openxr.permission.OPENXR" />
    <uses-permission android:name="org.khronos.openxr.permission.OPENXR_SYSTEM" />
    <queries>
        <provider android:authorities="org.khronos.openxr.runtime_broker;org.khronos.openxr.system_runtime_broker" />
        <intent><action android:name="org.khronos.openxr.OpenXRRuntimeService" /></intent>
        <intent><action android:name="org.khronos.openxr.OpenXRApiLayerService" /></intent>
    </queries>
    <application android:label="Vulkan probe" android:hasCode="false" android:extractNativeLibs="true" android:debuggable="true"
        android:allowBackup="false" android:theme="@android:style/Theme.NoTitleBar.Fullscreen">
        <meta-data android:name="com.oculus.supportedDevices" android:value="quest2|questpro|quest3|quest3s" />
        <activity android:name="android.app.NativeActivity" android:exported="true" android:launchMode="singleTask"
            android:screenOrientation="landscape" android:resizeableActivity="false"
            android:configChanges="layoutDirection|locale|orientation|uiMode|screenLayout|screenSize|smallestScreenSize|keyboard|keyboardHidden|navigation|density">
            <meta-data android:name="android.app.lib_name" android:value="vkprobe" />
            <meta-data android:name="com.oculus.vr.focusaware" android:value="true" />
            <intent-filter>
                <action android:name="android.intent.action.MAIN" />
                <category android:name="com.oculus.intent.category.VR" />
                <category android:name="org.khronos.openxr.intent.category.IMMERSIVE_HMD" />
                <category android:name="android.intent.category.LAUNCHER" />
            </intent-filter>
        </activity>
    </application>
</manifest>
"""


def build(validation):
    """The package's path."""
    library = FOLDER / "stage" / "libvkprobe.so"
    glue = NDK / "sources" / "android" / "native_app_glue"
    loader = OPENXR / "jni" / "arm64-v8a" / "libopenxr_loader.so"
    headers = OPENXR / "prefab" / "modules" / "headers" / "include"
    for needed in (loader, headers / "openxr" / "openxr.h", TOOLS, JAVA):
        if not needed.exists():
            raise BuildError(f"no {needed}")
    library.parent.mkdir(parents=True, exist_ok=True)
    # The scene and its shaders are probe_passes': the probe has none of its own.
    shaders = build_probe.shader_jobs("passes", FOLDER)
    with ThreadPoolExecutor(build_probe.THREADS) as pool:
        list(pool.map(lambda job: build_probe.build_shader(job, False), shaders))
    sources = [HERE / "probe_xr.cpp", HERE / "probe_base.cpp"]
    if not build_probe.is_new(library, [*sources, *HERE.glob("*.hpp"), Path(__file__)], False):
        build_probe.write_functions(FOLDER / "gen" / "probe_functions.inc")
        command = build_probe.compile_command("quest", sources, FOLDER / "gen", library)
        command = [word for word in command if word not in ("-fPIE", "-pie")]
        command[1:1] = ["-shared", "-fPIC", "-Wl,-soname,libvkprobe.so", "-Wl,--no-undefined", "-u", "ANativeActivity_onCreate",
                        "-isystem", headers, "-isystem", glue]
        glue_object = FOLDER / "glue.o"
        build_probe.run([str(command[0]).replace("clang++", "clang"), "--target=aarch64-linux-android29", "-O2", "-fPIC", "-c",
                         glue / "android_native_app_glue.c", "-o", glue_object], "native_app_glue")
        said = build_probe.run([*command, glue_object, loader, "-landroid", "-llog"], "probe_xr")
        if said:
            print(said)

    java = JAVA / "bin" / f"java{EXE}"
    manifest = FOLDER / "AndroidManifest.xml"
    manifest.write_text(MANIFEST, encoding="utf-8", newline="\n")
    kind = "validated" if validation else "plain"
    raw, aligned, package = (FOLDER / f"{kind}{step}.apk" for step in ("_raw", "_aligned", ""))
    build_probe.run([TOOLS / f"aapt2{EXE}", "link", "-o", raw, "-I", ANDROID / "platforms" / "android-34" / "android.jar", "--manifest", manifest,
                     "--min-sdk-version", "29", "--target-sdk-version", "32", "--version-code", "1", "--version-name", "1"], "aapt2")
    libraries = [library, loader, *([run_probe.QUEST_LAYER] if validation else [])]
    with zipfile.ZipFile(raw, "a", zipfile.ZIP_DEFLATED) as archive:
        for path in libraries:
            archive.write(path, f"lib/arm64-v8a/{path.name}")
        for _, _, path in shaders:
            archive.write(path, f"assets/shaders/{path.name}")
    build_probe.run([TOOLS / f"zipalign{EXE}", "-f", "-p", "4", raw, aligned], "zipalign")
    key = FOLDER / "debug.keystore"
    if not key.is_file():
        build_probe.run([JAVA / "bin" / f"keytool{EXE}", "-genkeypair", "-keystore", key, "-storepass", "android", "-alias", "androiddebugkey",
                         "-keypass", "android", "-keyalg", "RSA", "-keysize", "2048", "-validity", "10000",
                         "-dname", "CN=Android Debug,O=Android,C=US"], "keytool")
    build_probe.run([java, "-jar", TOOLS / "lib" / "apksigner.jar", "sign", "--ks", key, "--ks-pass", "pass:android", "--key-pass",
                     "pass:android", "--ks-key-alias", "androiddebugkey", "--out", package, aligned], "apksigner")
    return package


def files_of(name):
    """A file of the app's own, as bytes."""
    return subprocess.run([run_probe.ADB, "-s", run_probe.Headset.serial, "exec-out", "run-as", PACKAGE, "cat", f"files/{name}"],
                          capture_output=True, timeout=60, stdin=subprocess.DEVNULL, creationflags=run_probe.NO_WINDOW)


def shown_grey():
    """How bright the middle of the left eye is on the screen, 0 to 255: the compositor's picture, which isn't kept."""
    from PIL import Image  # (for the section "shown" alone)
    done = subprocess.run([run_probe.ADB, "-s", run_probe.Headset.serial, "exec-out", "screencap", "-p"],
                          capture_output=True, timeout=60, stdin=subprocess.DEVNULL, creationflags=run_probe.NO_WINDOW)
    picture = Image.open(io.BytesIO(done.stdout)).convert("L")
    x, y = picture.width // 4, picture.height // 2
    patch = picture.crop((x - 20, y - 20, x + 20, y + 20))
    whole = picture.resize((64, 64)).tobytes()
    # (0 in the middle and 0 everywhere is a black picture, not a dark eye: seen on the Quest Pro)
    return sum(patch.tobytes()) / 1600, f"{picture.width}x{picture.height}, mean {sum(whole) / len(whole):.1f}, brightest {max(whole)}"


class App(run_probe.Quest):
    """The headset with the app on it."""

    def __init__(self, arguments, package):
        super().__init__(arguments)
        self.package = package
        self.touched = False  # it was woken, the app may be there
        self.asleep = False   # it was asleep before that

    def __exit__(self, *_):
        try:
            if self.touched:
                adb("shell", "am", "force-stop", PACKAGE)
                adb("uninstall", PACKAGE)
                adb("shell", "am", "broadcast", "-a", "com.oculus.vrpowermanager.automation_disable")
                if self.asleep:  # (as it was found: the sensor alone leaves it awake until its own time is up)
                    adb("shell", "input keyevent KEYCODE_SLEEP")
                left = adb("shell", "pm", "list", "packages", PACKAGE)[1]
                print("the app is uninstalled, the sensor given back" if PACKAGE not in left else f"!! {left} is still installed")
        finally:
            super().__exit__()

    def run(self, _, folder, extra):
        before = self.state()
        front = before.get("front", "")
        self.asleep = before.get("power") == "Asleep"
        if front not in ("com.oculus.vrshell", "com.oculus.shellenv", "com.oculus.systemux", "com.oculus.os.clearactivity"):
            raise RuntimeError(f"{front} is in front: not started")
        self.touched = True
        adb("uninstall", PACKAGE)  # (one of a run that was cut off may have another key)
        code, text = adb("install", "-r", str(self.package), timeout=120)
        if code != 0 or "Success" not in text:
            raise RuntimeError(f"adb install: {text}")
        adb("shell", "input keyevent KEYCODE_WAKEUP")
        adb("shell", "am broadcast -a com.oculus.vrpowermanager.prox_close")
        words = shlex.quote(" ".join(extra))
        code, text = adb("shell", f"am start -n {PACKAGE}/android.app.NativeActivity --es args {words}")
        if code != 0 or "Error" in text:
            raise RuntimeError(f"am start: {text}")
        start, clocks, result, gone, pid = time.time(), [], 124, 0, None
        showing, seen = None, []  # the line that says what is shown; lines of our own
        while time.time() - start < self.arguments.timeout:
            time.sleep(2)
            _, text = adb("shell", f"input keyevent KEYCODE_WAKEUP; cat /sys/class/kgsl/kgsl-3d0/clock_mhz; pidof {PACKAGE}; echo .; "
                                   f"run-as {PACKAGE} tail -n 1 files/results.jsonl")
            state, _, last = text.partition("\n.\n")
            numbers = re.findall(r"^\d+$", state, re.M)  # the clock, then the process if there is one
            clocks += numbers[:1]
            alive = len(numbers) > 1
            pid = numbers[1] if alive else pid
            if '"kind":"end"' in last.replace(" ", ""):
                result = 0 if '"ok":true' in last.replace(" ", "") else 1
                break
            if '"xr, shown now"' in last:
                now = json.loads(last)["value"]
                if showing != last:
                    showing = last
                    time.sleep(4)  # (the screen's picture comes seconds late)
                    if self.state().get("front") != PACKAGE:  # (nobody else's window is ever looked at)
                        seen.append({"kind": "value", "name": f"xr, on the screen: {now}", "value": "not ours in front: no picture taken"})
                        continue
                    grey, whole = shown_grey()
                    seen.append({"kind": "value", "name": f"xr, on the screen: {now}", "value": round(grey, 1), "picture": whole})
            gone += not alive
            if gone > 2:  # (it takes a moment to start)
                result = 1
                break
        (folder / "clocks.txt").write_text("the GPU's clock in MHz, every 2 s: " + " ".join(clocks) + "\n", encoding="utf-8")
        for name in ("results.jsonl", "notes.txt", "runtime.txt"):
            if (file := files_of(name)).returncode == 0:  # (runtime.txt is its section's)
                (folder / name).write_bytes(file.stdout)
        with open(folder / "results.jsonl", "a", encoding="utf-8") as file:
            file.writelines(json.dumps(line) + "\n" for line in seen)
        for line in run_probe.read_lines(folder / "results.jsonl"):
            if line["kind"] == "picture":
                (folder / line["file"]).write_bytes(files_of(line["file"]).stdout)
        if result != 0 and pid is not None:  # (our own process's lines alone: other apps' are nobody's business)
            (folder / "logcat.txt").write_text(adb("logcat", "-d", f"--pid={pid}")[1], encoding="utf-8")
        return result


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--serial", help="which headset (adb devices); default: ANDROID_SERIAL, else the only one connected")
    parser.add_argument("--device13", action="store_true", help="instance and device asked for as Vulkan 1.3")
    parser.add_argument("--validation", action="store_true", help="under the validation layer")
    parser.add_argument("--build-only", action="store_true")
    parser.add_argument("--timeout", type=int, default=170, help="seconds a run may take (default: 170)")
    parser.add_argument("--wait", type=int, default=20, help="minutes to wait for the headset (default: 20)")
    parser.add_argument("--holder", default="vkprobe-xr", help="the name on the headset's lock")
    parser.add_argument("--json", action="store_true", help="print the result lines as they are")
    parser.add_argument("extra", nargs="*", help="after --: the probe's own arguments")
    arguments = parser.parse_args()
    arguments.probe = "xr"
    arguments.extra += ([] if arguments.device13 else ["--device11"]) + (["--layer"] if arguments.validation else [])
    try:
        package = build(arguments.validation)
        print(f"built {package}, {package.stat().st_size / 1e6:.1f} MB")
        if arguments.build_only:
            return 0
        with App(arguments, package) as headset:
            return 0 if run_probe.one_run(headset, package, arguments) else 1
    except (BuildError, RuntimeError) as error:
        print(f"xr: {error}")
        return 1


if __name__ == "__main__":
    sys.stdout.reconfigure(line_buffering=True)
    sys.exit(main())
