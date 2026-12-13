#!/bin/bash
# maptex_test.sh <agent> -- a map's textures without pixels, filled from the player's Quake maps by name
# (Quake/vr/vr_maptex.cpp, Misc/quakevr/maps/bsp_strip_textures.py; ROUND28 "yardmaps s3"):
#   the yard (vrdestruct.bsp, shipped stripped): every one of id's textures found, none missing;
#   a stripped copy of vrtrailer.bsp with one texture renamed to a name no map has
#   : it is not found: said once on the console, a plain check drawn, the map loads and runs.
# The copy is made in quakevr/maps for the run and moved to scratch/ after it. Prints PASS/FAIL, ends on its verdict.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); ROOT="$HERE/../.."; mkdir -p "$ROOT/scratch"
COPY="$ROOT/quakevr/maps/maptex_t.bsp"
cp "$ROOT/quakevr/maps/vrtrailer.bsp" "$COPY"
# (the tool's exit code is 1 here by design: it reports the mission pack's textures)
strip=$(python "$HERE/maps/bsp_strip_textures.py" "$COPY" 2>&1 | tr -d '\r')
# (the mission pack's textures are found all the same: vrstart.bsp and vrtrailer.bsp carry them. So one stripped
# texture of the copy is renamed to a name no map has.)
python -c "import sys;p=sys.argv[1];d=bytearray(open(p,'rb').read());i=d.find(b'rock5_1\0');d[i:i+8]=b'mtx_none';open(p,'wb').write(d)" "$COPY"
log=$(bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Timeout 240 \
	-Script "map vrdestruct;wait30;echo maptex: yard;vr_maptex;vr_textweaks_test;map maptex_t;wait30;echo maptex: copy;vr_maptex;echo maptex: run over;toggleconsole;quit" \
	-QuitOn "maptex: run over" -Filter "^maptex|^textweaks:|is in none of your|ENGINE|TIMEOUT|Host_Error" 2>&1 | tr -d '\r')
mv "$COPY" "$ROOT/scratch/maptex_t.bsp"
has() { grep -qE "$2" <<<"$1" && echo 1 || echo 0; }
yard=$(sed -n '/^maptex: yard/,/^maptex: copy/p' <<<"$log"); copy=$(sed -n '/^maptex: copy/,$p' <<<"$log")
check $(has "$strip" "of id's stripped") "the tool strips a map's id textures ($(head -1 <<<"$strip"))"
check $(has "$yard" "maps/vrdestruct.bsp: [1-9][0-9]* textures filled from your Quake maps, 0 not found") \
	"the yard: every texture filled in by name ($(grep -a -m1 'textures filled' <<<"$yard"))"
check $(has "$copy" "maps/maptex_t.bsp: [1-9][0-9]* textures filled from your Quake maps, [1-9][0-9]* not found") \
	"the copy: the unknown texture is not found, the rest filled ($(grep -a -m1 'textures filled' <<<"$copy"))"
check $(has "$log" "maps/maptex_t.bsp: the texture .* is in none of your Quake maps") "a missing texture is said on the console"
check $(( $(grep -c "is in none of your Quake maps" <<<"$log") == 1 )) "... once a map, not once a texture"
check $(( 1 - $(has "$log" "ENGINE|Host_Error|TIMEOUT") )) "both maps load and run"
expect_verdict "$yard" "textweaks" "stripped textures survive editing and reloading"
verdict; exit $fail
