#!/usr/bin/env python3
"""build_probe.py -- builds the Vulkan probes (probe_base.hpp says what they are and how to write one).

  python build_probe.py hello [other ...] [--on windows,quest,linux] [--force]

A probe `hello` is probe_hello.cpp, probe_base.cpp and the shaders whose names begin with probe_hello (or base_) in
shaders/. The stage is the file's ending: .vert, .frag, .comp, .geom, .tesc, .tese, .rgen, ... Each shader becomes
<name>.<stage>.spv, for Vulkan 1.1 (SPIR-V 1.3: what an Adreno 650 takes, and every other device too), checked by
spirv-val. A line in the shader

  // VARIANT half: -DHALF=1 -DTAPS=4

makes <name>.<stage>.half.spv beside it, with those definitions. Shaders may #include files of shaders/ (*.glsl).

Output: scratch/probe/ (elsewhere: QVR_PROBE_OUT) build/<platform>/<probe>/ (the program, shaders/, and gen/probe_functions.inc: all functions of the
SDK's vulkan_core.h). Each probe has a folder of its own, so several can be built at once. What is newer than its sources
isn't built again (--force: it is).

  windows  Visual Studio's clang-cl (found as the game's build finds it), x64, static runtime
  quest    the NDK's clang, arm64, C++ library linked in, Android API 29
  linux    clang++ in the WSL distribution archlinux

Nothing is downloaded. Other places: the environment variables QVR_VULKAN_SDK, QVR_NDK, QVR_WSL.
"""
import argparse
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
TREE = HERE.parents[3]
OUT = Path(os.environ.get("QVR_PROBE_OUT", TREE / "scratch" / "probe"))
NDK = Path(os.environ.get("QVR_NDK", "F:/QuakeVRDev/android-sdk/ndk/27.2.12479018"))
WSL = os.environ.get("QVR_WSL", "archlinux")
PLATFORMS = ("windows", "quest", "linux")
STAGES = ("vert", "frag", "comp", "geom", "tesc", "tese", "rgen", "rmiss", "rchit", "rahit", "mesh", "task")
THREADS = 8  # (others use this PC too)
SPIRV_FOR = "vulkan1.1"

sys.path.insert(0, str(TREE / "Misc" / "quakevr"))
import qvr_paths  # noqa: E402

SDK = Path(os.environ.get("QVR_VULKAN_SDK") or os.environ.get("VULKAN_SDK") or qvr_paths.KIT_VULKAN_SDK)


class BuildError(Exception):
    pass


def run(command, what):
    """Runs a tool; its output only when it fails or has something to say."""
    result = subprocess.run([str(c) for c in command], capture_output=True, text=True, encoding="utf-8", errors="replace",
                            stdin=subprocess.DEVNULL, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    text = "\n".join(line for line in (result.stdout + result.stderr).splitlines()
                     if line.strip() and not line.startswith("wsl: ") and "Failed to mount" not in line)
    if result.returncode != 0:
        raise BuildError(f"{what} failed ({result.returncode})\n" + "\n".join(text.splitlines()[:40]))
    return text


def wsl_path(path):
    """C:/x as WSL sees it."""
    text = Path(path).resolve().as_posix()
    return f"/mnt/{text[0].lower()}{text[2:]}"


def folder_of(platform, probe):
    return OUT / "build" / platform / probe


def program_of(platform, probe):
    return folder_of(platform, probe) / (f"probe_{probe}.exe" if platform == "windows" else f"probe_{probe}")


def is_new(target, sources, force):
    """Whether the target is there and newer than all sources."""
    return not force and target.is_file() and all(target.stat().st_mtime >= s.stat().st_mtime for s in sources)


def write_functions(path):
    """All functions of vulkan_core.h, by who hands out their pointers: PROBE_GLOBAL, PROBE_INSTANCE, PROBE_DEVICE; and,
    in probe_extensions.inc beside it, the names of all its extensions, in probe_later.inc those of the functions that
    are newer than Vulkan 1.1 (a 1.1 device has them only under an extension's name)."""
    header = SDK / "Include" / "vulkan" / "vulkan_core.h"
    found = re.findall(r"^VKAPI_ATTR \w+[\w\s\*]* VKAPI_CALL (vk\w+)\(\s*(?:const )?(\w+)", header.read_text(encoding="utf-8"), re.M)
    owners = {"VkInstance": "INSTANCE", "VkPhysicalDevice": "INSTANCE", "VkDevice": "DEVICE", "VkQueue": "DEVICE",
              "VkCommandBuffer": "DEVICE", "VkExternalComputeQueueNV": "DEVICE"}
    lines = ["// Made by build_probe.py from the SDK's vulkan_core.h."]
    for name, first in found:
        owner = {"vkGetInstanceProcAddr": "GLOBAL", "vkGetDeviceProcAddr": "INSTANCE"}.get(name) or owners.get(first, "GLOBAL")
        lines.append(f"PROBE_{owner}({name})")
    if len(found) < 500:
        raise BuildError(f"only {len(found)} functions found in {header}: has its layout changed?")
    extensions = re.findall(r'^#define \w+_EXTENSION_NAME\s+("VK_\w+")', header.read_text(encoding="utf-8"), re.M)
    core = header.read_text(encoding="utf-8")
    core = core[core.index("#define VK_VERSION_1_2 1"):core.index("#define VK_KHR_surface 1")]
    later = [f'"{name}"' for name, _ in found if re.search(rf" VKAPI_CALL {name}\(", core)]
    if not 60 < len(later) < 200:
        raise BuildError(f"{len(later)} functions found that are newer than Vulkan 1.1 in {header}: has its layout changed?")
    if len(extensions) < 200:
        raise BuildError(f"only {len(extensions)} extensions found in {header}: has its layout changed?")
    path.parent.mkdir(parents=True, exist_ok=True)
    for file, text in ((path, "\n".join(lines) + "\n"), (path.with_name("probe_extensions.inc"), ",\n".join(extensions) + "\n"),
                       (path.with_name("probe_later.inc"), ",\n".join(later) + "\n")):
        if not file.is_file() or file.read_text(encoding="utf-8") != text:
            file.write_text(text, encoding="utf-8", newline="\n")


def shader_jobs(probe, folder):
    """(source, definitions, output) of each shader variant."""
    jobs = []
    for source in sorted((HERE / "shaders").iterdir()):
        if source.suffix[1:] not in STAGES or not re.match(rf"(base|probe_{re.escape(probe)})(_|\.)", source.name):
            continue
        jobs.append((source, [], folder / "shaders" / f"{source.name}.spv"))
        for name, definitions in re.findall(r"^// VARIANT (\w+): (.*)$", source.read_text(encoding="utf-8"), re.M):
            jobs.append((source, definitions.split(), folder / "shaders" / f"{source.name}.{name}.spv"))
    return jobs


def build_shader(job, force):
    source, definitions, output = job
    includes = list((HERE / "shaders").glob("*.glsl"))
    if is_new(output, [source, *includes, Path(__file__)], force):
        return
    output.parent.mkdir(parents=True, exist_ok=True)
    text = run([SDK / "Bin" / "glslang.exe", "--target-env", SPIRV_FOR, "--quiet", "-g0", f"-I{HERE / 'shaders'}", *definitions,
                "-o", output, source], f"{source.name} {' '.join(definitions)}")
    if text:
        print(text)
    run([SDK / "Bin" / "spirv-val.exe", "--target-env", SPIRV_FOR, "--scalar-block-layout", output], f"spirv-val {output.name}")


def compile_command(platform, sources, gen, program):
    # (To clang-cl -Wall means every warning there is: there /W4 says what -Wall -Wextra say elsewhere.)
    warnings = ["-Wno-missing-field-initializers", "-Wno-missing-designated-field-initializers",
                "-Wno-format-security", "-ferror-limit=20"]
    if platform == "windows":
        clang = Path(qvr_paths.find_llvm()) / "clang-cl.exe"
        folder = program.parent
        return [clang, "/nologo", "/std:c++20", "/EHsc", "/O2", "/MT", "/Z7", "/utf-8", "/D_CRT_SECURE_NO_WARNINGS", "/W4", *warnings,
                f"/imsvc{SDK / 'Include'}", f"/I{gen}", *sources, f"/Fo{folder}\\", f"/Fe{program}", "-fuse-ld=lld", "/link",
                "/INCREMENTAL:NO"]
    common = ["-std=c++20", "-O2", "-g1", "-Wall", "-Wextra", "-Wno-unknown-warning-option", *warnings]
    if platform == "quest":
        clang = NDK / "toolchains" / "llvm" / "prebuilt" / "windows-x86_64" / "bin" / "clang++.exe"
        return [clang, "--target=aarch64-linux-android29", *common, "-static-libstdc++", "-fPIE", "-pie", "-isystem", SDK / "Include",
                f"-I{gen}", *sources, "-ldl", "-o", program]
    return ["wsl", "-d", WSL, "--", "clang++", *common, "-isystem", wsl_path(SDK / "Include"), f"-I{wsl_path(gen)}",
            *[wsl_path(s) for s in sources], "-ldl", "-lpthread", "-o", wsl_path(program)]


def build(probe, platform, force=False):
    """Builds one probe for one platform; returns the program's path."""
    folder = folder_of(platform, probe)
    program = program_of(platform, probe)
    sources = [HERE / f"probe_{probe}.cpp", HERE / "probe_base.cpp"]
    if not sources[0].is_file():
        raise BuildError(f"no {sources[0]}")
    folder.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(THREADS) as pool:
        list(pool.map(lambda job: build_shader(job, force), shader_jobs(probe, folder)))
    if not is_new(program, [*sources, *HERE.glob("*.hpp"), Path(__file__)], force):
        write_functions(folder / "gen" / "probe_functions.inc")
        text = run(compile_command(platform, sources, folder / "gen", program), f"probe_{probe} for {platform}")
        said = [line for line in text.splitlines() if line.strip() not in {s.name for s in sources}]  # (clang-cl names its inputs)
        if said:
            print("\n".join(said))
    return program


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("probes", nargs="+", help="names without probe_")
    parser.add_argument("--on", default=",".join(PLATFORMS), help="platforms, comma separated (default: all)")
    parser.add_argument("--force", action="store_true", help="build all of it again")
    arguments = parser.parse_args()
    jobs = [(probe, platform) for probe in arguments.probes for platform in arguments.on.split(",")]
    for _, platform in jobs:
        if platform not in PLATFORMS:
            parser.error(f"no platform {platform}: {', '.join(PLATFORMS)}")

    def one(job):
        try:
            return f"built {build(*job, force=arguments.force)}", True
        except BuildError as error:
            return f"{job[0]} on {job[1]}: {error}", False

    with ThreadPoolExecutor(3) as pool:
        results = list(pool.map(one, jobs))
    for text, _ in results:
        print(text)
    return 0 if all(good for _, good in results) else 1


if __name__ == "__main__":
    sys.exit(main())
