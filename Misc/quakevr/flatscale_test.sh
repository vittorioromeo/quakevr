#!/bin/bash
# flatscale_test.sh <agent> [label]: the desktop screen's render scale (vr_flat_render_scale) and upscaling
# (vr_flat_upscale; flatscale, docs/vr-port/ROUND26.md): flatscreen play at e1m1's start, six shots: scale 1 (the
# reference), scale 0.5 with Nearest, Bilinear, FSR and NIS, and scale 1.5 (the scene targets made larger) with FSR.
# flatscale_check.py judges: the 3D view where the reference has it (each shot shrunk 8x against it), the HUD (the
# visor's side panels, drawn solid and still here) at the window's size (the reference's pixels), Nearest pixelated
# (its steps only across 2x2 blocks), the filters not, FSR and NIS sharper than Bilinear (more edge contrast), 1.5
# sharper than Bilinear at 0.5. The shots' middles side by side: scratch/flatscale_<label>_crops.png.
# Ends on its own line (-QuitOn "flatscale: shots done"); prints `flatscale: N passed, M failed`.
AGENT=${1:-dagger}; LABEL=${2:-now}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
HERE=$(dirname "$0"); mkdir -p "$HERE/../../scratch"
S="vr_flat_visor_boot 0; vr_flat_visor_boot_seq 0; vr_flat_visor_opacity 1; vr_flat_visor_crt 0; vr_flat_visor_scanlines 0; vr_flat_visor_sway 0; vr_flat_visor_log 0"
S="$S; map e1m1; god; notarget; viewsize 100; crosshair 0; vr_flat_bob 0; vr_flat_taa 0; wait60"
S="$S; vr_flat_render_scale 1; wait3; screenshot"
S="$S; vr_flat_render_scale 0.5; vr_flat_upscale 3; wait3; screenshot"
S="$S; vr_flat_upscale 0; wait3; screenshot"
S="$S; vr_flat_upscale 1; wait3; screenshot"
S="$S; vr_flat_upscale 2; wait3; screenshot"
S="$S; vr_flat_render_scale 1.5; vr_flat_upscale 1; wait3; screenshot"
S="$S; vr_flat_render_scale 1; echo flatscale: shots done; toggleconsole; quit"
LOG="$HERE/../../scratch/flatscale_$LABEL.log"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" -QuitOn "flatscale: shots done" \
    -Filter "flatscale|ENGINE|TIMEOUT|composed|exit=|rror" -Timeout 300 -Out "flatscale_$LABEL.png" > "$LOG" 2>&1
grep -a -E "ENGINE|TIMEOUT|rror" "$LOG" | cut -c1-160
SHOTS=$(grep -a -h 'full size in' "$LOG" | sed 's/.*full size in //' | tr -d '\r' | tail -1)
python "$HERE/flatscale_check.py" "$SHOTS" "$HERE/../../scratch/flatscale_${LABEL}_crops.png"
