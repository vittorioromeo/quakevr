#!/bin/bash
# lavapipe.sh build <source tree> [cmake options...]          the game with its tests, natively (clang, Release, /var/tmp/qvr-lavapipe/<tree>/build)
# lavapipe.sh run <source tree> <id1> <lane> <seconds> <autoexec.cfg> [game's options...]
#   One game on lavapipe, Mesa's Vulkan on the processor: its window on an X server of its own that shows it to nobody (Xvfb), no sound, no
#   graphics card. A lane is a game folder of its own (/var/tmp/qvr-lavapipe/<tree>/lane<n>), so that several play at once.
#   Its console's log: <lane>/qconsole.log, what it prints: <lane>/stdout.log. Ends with the game's exit code (124: it took too long).
# <id1>: the folder with Quake's pak files. QVR_LAVAPIPE_EXE: another program than the one that `build` makes.
# Misc/quakevr/vulkan/lavapipe.py uses it from Windows, in WSL; it does as well on a Linux of your own (docs/vr-port/LINUX.md).
# The variables of the environment go through to the game (VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation ...).
set -u
what="${1:?build or run}"
src="$(cd "${2:?the source tree}" && pwd)"
shift 2
home="/var/tmp/qvr-lavapipe/$(basename "$src")"
mkdir -p "$home"

if [ "$what" = build ]; then
    if ! CC="${CC:-clang}" CXX="${CXX:-clang++}" cmake -S "$src" -B "$home/build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DENABLE_USERDIRS=OFF "$@" > "$home/configure.log" 2>&1; then
        tail -20 "$home/configure.log"
        echo "lavapipe: FAILED, configure (log: $home/configure.log)"
        exit 2
    fi
    compile() { nice ninja -C "$home/build" -k 0 -j "${JOBS:-$(nproc)}" > "$home/build.log" 2>&1; }
    # (the unity groups changed: that build stops once and the next configures anew)
    if ! compile && ! { grep -q QVR-GAMEUNITY "$home/build.log" && compile; }; then
        grep -E "error:|undefined reference" "$home/build.log" | sort | uniq | head -40
        echo "lavapipe: BUILD FAILED (log: $home/build.log)"
        exit 1
    fi
    echo "lavapipe: built $home/build/ironwail, $(grep -c 'warning:' "$home/build.log") warnings"
    exit 0
fi

id1="${1:?id1}" lane="${2:?lane}" seconds="${3:?seconds}" script="${4:?autoexec.cfg}"
shift 4
exe="${QVR_LAVAPIPE_EXE:-$home/build/ironwail}"
[ -x "$exe" ] || { echo "lavapipe: no $exe: lavapipe.sh build $src"; exit 2; }
icd="$(ls /usr/share/vulkan/icd.d/lvp_icd*.json /usr/lib/x86_64-linux-gnu/GL/vulkan/icd.d/lvp_icd*.json 2>/dev/null | head -1)"
[ -n "$icd" ] || { echo "lavapipe: no lvp_icd*.json: Arch vulkan-swrast, Debian and Ubuntu mesa-vulkan-drivers"; exit 2; }

# Real folders of links to the data, which is only read; what the game writes stays here.
game="$home/lane$lane"
mkdir -p "$game/quakevr/screenshots" "$game/quakevr/eyeshots"
for pack in id1 hipnotic rogue; do # (the mission packs, where they stand beside id1: the game mounts them)
    mkdir -p "$game/$pack"
    for f in "$id1/../$pack"/*.pak "$id1/../$pack"/*.PAK; do
        [ -f "$f" ] && ln -sfn "$(realpath "$f")" "$game/$pack/$(basename "$f")"
    done
done
for f in "$src"/quakevr/*; do
    case "$(basename "$f")" in
        *.cfg.baseline | ironwail.cfg | tips_seen.txt | tunables.cfg | qvr_openxr.txt | *.log | screenshots | eyeshots | cache | crash | relit_custom | logs | diagnostics | profile | saves | scratch) ;;
        *) ln -sfn "$f" "$game/quakevr/$(basename "$f")" ;;
    esac
done
cp -f "$src/Misc/quakevr/test_baseline.cfg" "$game/quakevr/ironwail.cfg"
cp -f "$script" "$game/id1/autoexec.cfg"
for f in qconsole.log stdout.log qvr_crash.txt qvr_error.txt quakevr/tips_seen.txt quakevr/tunables.cfg; do # (emptied: what the last run left must not be read as this one's)
    : > "$game/$f"
done

unset WAYLAND_DISPLAY DISPLAY
export VK_DRIVER_FILES="$icd" VK_ICD_FILENAMES="$icd" LP_NUM_THREADS="${LP_NUM_THREADS:-4}"
export SDL_VIDEODRIVER=x11 SDL_AUDIODRIVER=dummy SDL_ASSERT=abort QVR_NO_ERROR_DIALOG=1 QVR_TEST_BACKGROUND=1
cd "$game" || exit 2
# The window in the screen's corner: the pointer rests in the middle of the screen, where it must not hover over a menu's row.
nice timeout -k 10 "$seconds" xvfb-run -a -n $((200 + 10 * lane)) -s "-screen 0 2800x1600x24" "$exe" -basedir "$game" -game quakevr -condebug -foreignconfigs \
    -window -windowpos 0 0 -width 960 -height 540 -nosound -noconfigwrite -noaddons "$@" > stdout.log 2>&1
code=$?
for f in qvr_error.txt qvr_crash.txt; do
    [ -s "$f" ] && { echo "ENGINE $f:"; head -24 "$f"; }
done
exit $code
