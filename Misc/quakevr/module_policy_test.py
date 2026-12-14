"""Probe the same module classifier used by the development and release builds."""
from pathlib import Path
import subprocess
import tempfile

from qvr_paths import find_cmake


def main():
    cmake = find_cmake()
    classifier = Path(__file__).resolve().parents[2] / "Quake/vr/qvr_classify.cmake"
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        script = root / "probe.cmake"
        script.write_text(f"""cmake_minimum_required(VERSION 3.16)
include("{classifier.as_posix()}")
qvr_classify("{root.as_posix()}/modules.txt" "/Quake/vr/vr_probe.cpp"
             "/Quake/vr/vr_probe_client.cpp" "/Quake/game/ad/probe.cpp")
if(NOT "/Quake/vr/vr_probe_client.cpp" IN_LIST QVR_CLIENT_SRC)
    message(FATAL_ERROR "client missing from bucket")
endif()
""", encoding="utf-8")

        def check(row, expected="", legacy="", client="client local", game="server authoritative"):
            (root / "legacy_mixed.txt").write_text(legacy, encoding="utf-8")
            (root / "modules.txt").write_text(
                f"{client} vr/vr_probe_client\n{game} game/ad/probe\n{row}\n", encoding="utf-8")
            run = subprocess.run([cmake, "-P", script], capture_output=True, text=True)
            if bool(run.returncode) != bool(expected) or expected not in run.stderr:
                raise RuntimeError(f"{row}: expected {expected or 'success'}\n{run.stderr}")

        check("shared stateless vr/vr_probe")
        check("bridge replicated vr/vr_probe # exchanges snapshots")
        check("", legacy="vr/vr_probe")
        check("", "Declare side")
        check("client vr/vr_probe", "Expected side")
        check("mixed local vr/vr_probe", "Unknown module side")
        check("bridge predicted vr/vr_probe", "Bridge needs")
        check("server local vr/vr_probe", "Invalid replication policy")
        check("client authoritative vr/vr_probe", "Invalid replication policy")
        check("client local vr/vr_probe vr/missing", "Stale module")
        check("client local vr/vr_probe vr/vr_probe", "Duplicate module")
        check("", "Expected client module", client="shared stateless")
        check("", "Expected server module", game="client local")
        check("shared replicated vr/vr_probe", "Duplicate or stale legacy", legacy="vr/vr_probe")
    print("Module policy checks passed")


if __name__ == "__main__":
    main()
