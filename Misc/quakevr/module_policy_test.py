"""Probe the same module classifier used by the development and release builds."""
from pathlib import Path
import re
import subprocess
import tempfile

from boundary_symbols import client_imports, native_imports
from qvr_paths import find_cmake


def check_storage(root):
    # A replicated feature may have purely local presentation caches. The
    # converse is suspicious: a local-only feature cannot own wire state.
    for line in (root / "modules.txt").read_text().splitlines():
        words = line.partition("#")[0].split()
        if not words:
            continue
        side, policy, *files = words
        for name in files:
            if not name.startswith("vr/"):
                continue
            code = (root.parent / (name + ".cpp")).read_text(encoding="utf-8")
            code = re.sub(r"//[^\n]*|/\*.*?\*/", "", code, flags=re.S)
            storage = set(re.findall(r"Replication\s*::\s*(\w+)", code))
            if policy in ("stateless", "process") and storage:
                raise SystemExit(f"{name}: {policy} unit owns {storage}")
            if side == "shared" and policy != "process" and re.search(r"mem\s*::\s*AssetCache\s*<", code):
                raise SystemExit(f"{name}: declare process ownership for the shared asset cache")
            if policy == "local" and storage - {"Local"}:
                raise SystemExit(f"{name}: local unit owns {storage}")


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
set(sided ${{QVR_CLIENT_SRC}} ${{QVR_SERVER_SRC}} ${{QVR_SHARED_SRC}})
list(LENGTH sided count)
if(NOT count EQUAL 2 OR NOT "/Quake/vr/vr_probe.cpp" IN_LIST sided)
    message(FATAL_ERROR "VR sources must each have one compilation target")
endif()
""", encoding="utf-8")

        def check(row, expected="", client="client local", game="server authoritative"):
            (root / "modules.txt").write_text(
                f"{client} vr/vr_probe_client\n{game} game/ad/probe\n{row}\n", encoding="utf-8")
            run = subprocess.run([cmake, "-P", script], capture_output=True, text=True)
            if bool(run.returncode) != bool(expected) or expected not in run.stderr:
                raise RuntimeError(f"{row}: expected {expected or 'success'}\n{run.stderr}")

        check("shared stateless vr/vr_probe")
        check("shared process vr/vr_probe")
        check("client process vr/vr_probe", "Invalid replication policy")
        check("server process vr/vr_probe", "Invalid replication policy")
        check("client replicated vr/vr_probe")
        check("server authoritative vr/vr_probe")
        check("server interactive vr/vr_probe", "Only interactive test modules")
        check("shared interactive vr/vr_probe", "Only interactive test modules")
        check("shared local vr/vr_probe", "Invalid replication policy")
        check("bridge replicated vr/vr_probe # exchanges snapshots", "Unknown module side")
        check("", "Declare side")
        check("client vr/vr_probe", "Expected side")
        check("mixed local vr/vr_probe", "Unknown module side")
        check("bridge predicted vr/vr_probe", "Unknown module side")
        check("server local vr/vr_probe", "Invalid replication policy")
        check("client authoritative vr/vr_probe", "Invalid replication policy")
        check("client local vr/vr_probe vr/missing", "Stale module")
        check("client local vr/vr_probe vr/vr_probe", "Duplicate module")
        check("", "Expected client module", client="shared stateless")
        check("", "Expected server module", game="client local")
        # Exercise both variants. A view-dependent fixture stays on its declared side
        # in interactive builds and never enters a dedicated object library.
        (root / "modules.txt").write_text("server interactive vr/vr_probe_test\n"
                                         "client interactive vr/vr_probe_test_view\n"
                                         "server authoritative vr/vr_logic_test\n", encoding="utf-8")
        script.write_text(f"""cmake_minimum_required(VERSION 3.16)
include("{classifier.as_posix()}")
foreach(QVR_DEDICATED OFF ON)
    qvr_classify("{root.as_posix()}/modules.txt" "/Quake/vr/vr_probe_test.cpp"
                 "/Quake/vr/vr_probe_test_view.cpp" "/Quake/vr/vr_logic_test.cpp")
    if(NOT "/Quake/vr/vr_logic_test.cpp" IN_LIST QVR_SERVER_SRC)
        message(FATAL_ERROR "server tests must remain available")
    endif()
    if(QVR_DEDICATED)
        list(LENGTH QVR_EXCLUDED_SRC count)
        if(QVR_INTERACTIVE_TEST_SRC OR NOT count EQUAL 2 OR QVR_CLIENT_SRC OR "/Quake/vr/vr_probe_test.cpp" IN_LIST QVR_SERVER_SRC)
            message(FATAL_ERROR "dedicated host compiled a view fixture")
        endif()
    elseif(NOT "/Quake/vr/vr_probe_test.cpp" IN_LIST QVR_INTERACTIVE_TEST_SRC OR
           NOT "/Quake/vr/vr_probe_test_view.cpp" IN_LIST QVR_INTERACTIVE_TEST_SRC OR
           "/Quake/vr/vr_logic_test.cpp" IN_LIST QVR_INTERACTIVE_TEST_SRC OR
           NOT "/Quake/vr/vr_probe_test.cpp" IN_LIST QVR_SERVER_SRC OR
           NOT "/Quake/vr/vr_probe_test_view.cpp" IN_LIST QVR_CLIENT_SRC OR QVR_EXCLUDED_SRC)
        message(FATAL_ERROR "interactive test on wrong side")
    endif()
endforeach()
""", encoding="utf-8")
        subprocess.run([cmake, "-P", script], check=True)
        # A platform-specific source may be inactive in the current build.
        engine = root / "Quake"
        engine.mkdir()
        for name in ("cl_probe", "sv_probe", "platform", "util", "host"):
            (engine / (name + ".c")).touch()
        script.write_text(f"""cmake_minimum_required(VERSION 3.16)
include("{classifier.as_posix()}")
set(q "{engine.as_posix()}")
qvr_partition_engine("{root.as_posix()}/engine.txt" "${{q}}/cl_probe.c" "${{q}}/sv_probe.c"
                     "${{q}}/util.c" "${{q}}/host.c")
if(NOT QVR_ENGINE_SERVER_SRC STREQUAL "${{q}}/sv_probe.c"
   OR NOT QVR_ENGINE_CLIENT_SRC STREQUAL "${{q}}/cl_probe.c"
   OR NOT QVR_ENGINE_SHARED_SRC STREQUAL "${{q}}/util.c"
   OR NOT IWAIL_SRC STREQUAL "${{q}}/host.c")
    message(FATAL_ERROR "Wrong native partitions")
endif()
""", encoding="utf-8")

        def native(row, expected=""):
            (root / "engine.txt").write_text("shared util platform\nmixed host\n" + row, encoding="utf-8")
            run = subprocess.run([cmake, "-P", script], cwd=root, capture_output=True, text=True)
            if bool(run.returncode) != bool(expected) or expected not in run.stderr:
                raise RuntimeError(f"{row}: expected {expected or 'success'}\\n{run.stderr}")

        native("client cl_probe\nserver sv_probe")
        native("client cl_probe", "Unclassified engine file")
        native("client cl_probe util", "Duplicate or stale")
        native("server absent", "Duplicate or stale")
        native("server cl_probe", "Wrong engine side")
        native("mixed sv_probe", "Wrong engine side")
        native("host util", "Invalid engine classification")
    check_storage(classifier.parent)
    objects = {
        "qvr_client": ({"view", "inline"}, set()),
        "qvr_engine_client": ({"draw"}, set()),
        "qvr_server": (set(), {"view", "draw"}),
        "qvr_shared": (set(), {"inline"}),
        "qvr_engine_shared": ({"inline"}, {"draw"}),
        "qvr_engine_server": (set(), {"view"}),
        "ironwail": (set(), {"view", "inline", "external"}),
    }
    if native_imports(objects) != {"qvr_server -> client draw", "qvr_engine_shared -> client draw",
                                  "qvr_engine_server -> client view", "ironwail -> client view"}:
        raise SystemExit("Incorrect dedicated engine dependency inventory")
    objects["qvr_client"][1].update({"server", "native", "inline", "host", "external"})
    objects["qvr_server"][0].update({"server", "inline"})
    objects["qvr_engine_server"][0].add("native")
    objects["ironwail"][0].add("host")
    if client_imports(objects) != {"server", "native", "host"}:
        raise SystemExit("Incorrect reverse dependency inventory")
    print("Module policy checks passed")


if __name__ == "__main__":
    main()
