#!/bin/bash
# sound_defects_test.sh <agent> [game...] -- the sound's defects of the 2026-12-31 review, each a check that failed before
# its fix (docs/vr-port/AUDIO_REVIEW_2026-12-31.md). Six games side by side, on SDL's dummy sound device (nothing heard):
#   mix      e1m1 in the mock headset, in real time: one mix a frame, in play, with a drill running and with a menu open, and
#            nothing waiting for it while the view is drawn; the drill's loops play, and end as another gun takes its
#            place, and as the game is left just after a picture (screenshot draws one); nothing left in the ring after a long frame (vr_snd_stall_test);
#   level    each sound starts at its category's gain (vr_soundmix_test);
#   offline  a loop replaced by silence ends without a step; the near field from a sound's first block, and when the sound
#            changes sides (vr_snd_test clicks, nearfield);
#   voice    a speaker's ring of samples (Test Microphone on a tone) heard again after the sounds' cache was emptied;
#   menu     the music goes on after the headset's menu closed over a paused game; then, in a PAK made here of two of the
#            soundtrack's Ogg files, a track ends where its entry does and with no error;
#   flat     in flat play a smoking gun asks for no microphone (vr_smoke_blow_check), and -nomic opens none; a sliding prop's
#            scrape is stopped when the prop is removed.
# Needs an Ogg soundtrack (the rerelease's, found in place) for `menu`. Ends "sound_defects: N passed, M failed".
AGENT=${1:?agent}
shift
source "$(dirname "$0")/qvrtest.sh"
OUT="$TREE/scratch/sound_defects"; mkdir -p "$OUT"
LANE0=${QVR_LANE:-8}
ONLY=" $* "
export SDL_AUDIODRIVER=dummy
wanted() { [ "$ONLY" = "  " ] || [[ "$ONLY" == *" $1 "* ]]; }
game() { # <name> <lane> <script> <run.sh's own arguments...>
    local name=$1 lane=$((LANE0 * 10 + $2)) s=$3
    shift 3
    QVR_LANE=$lane bash "$KIT/run.sh" "$AGENT" -Sound -Timeout 200 -QuitOn "^sound_defects: done|^Host_Error|ENGINE CRASH" \
        -Script "$s;echo sound_defects: done" "$@" > "$OUT/$name.log" 2>&1
}
capture() { echo "vr_snd_capture 1 sd_$1;wait120"; } # (a second of the final mix, its level printed)
level() { grep -a "^vr_snd_capture sd_$2:" "$OUT/$1.log" | sed 's/.* rms \(-*[0-9]*\).*/\1/'; } # (whole dB)
heard() { local l; l=$(level "$1" "$2"); check $([ -n "$l" ] && [ "$l" -gt -45 ] && echo 1 || echo 0) "$1: $3 (${l:-no capture} dB)"; }
ended() { check $(grep -aq "^sound_defects: done" "$OUT/$1.log" && ! grep -av "^exit=" "$OUT/$1.log" | grep -qE "_Error|ENGINE CRASH" && echo 1 || echo 0) "$1: the game ran to its last line"; }
LOG='_Error|ENGINE CRASH|exit=|^sound_defects|FAIL'

run_mix() {
    # (drill_test.sh's way to hold one and start it)
    local GIVE="vr_test_give_wid 14;vr_test_give_flags 1;impulse 149;wait15;impulse 230;wait60"
    local DRILL="vr_weapon_grip_mode 1;vr_mock_hand main 0.2 1.1 -0.3 75 0 0;wait20;$GIVE;echo sound_defects: given"
    DRILL="$DRILL;+attack;wait60;snd_mixstats reset;wait300;vr_snd_loops playing vr/drill/;-attack;echo sound_defects: drill;snd_mixstats reset"
    DRILL="$DRILL;echo sound_defects: taken;vr_test_give_wid 31;impulse 149;wait60;vr_snd_loops playing vr/drill/;snd_mixstats reset"
    # (viewsize 130: the screenshot's own picture, drawn in the frame that leaves the game)
    local LEFT="map e1m1;wait150;notarget;god;$GIVE;+attack;wait300;vr_snd_loops playing vr/drill/;viewsize 130;wait10;screenshot;disconnect;wait40;vr_snd_loops playing vr/drill/;viewsize 100"
    game mix 1 "map e1m1;wait150;notarget;god;snd_mixstats reset;wait400;echo sound_defects: play;snd_mixstats reset;$DRILL;menu_vr;wait400;echo sound_defects: menu;snd_mixstats;togglemenu;wait20;vr_snd_stall_test;vr_snd_mixcheck_test;$LEFT" \
        -RealTime -ExtraArgs "-nomapindex -noaddons" -Filter "$LOG|^snd_mixstats|^  joined|vr_snd_stall_test|^vr_snd_loops|^vr_snd_mixcheck_test"
}
run_level() {
    game level 2 "map start;wait60;notarget;vr_soundmix_test;vr_waitprint 20000 passed,;wait2" -RealTime \
        -ExtraArgs "-nomapindex -noaddons" -Filter "$LOG|soundmix_test"
}
run_offline() { game offline 3 "wait5;vr_snd_test clicks;vr_snd_test nearfield" -Filter "$LOG|^snd_test"; }
run_voice() {
    local on="vr_voicechat_mic_test 1;wait90" off="vr_voicechat_mic_test 0;wait20"
    game voice 4 "map start;wait30;volume 1;ambient_level 0;bgmvolume 0;notarget;vr_voicechat_test_level 0.25;vr_voicechat_test_tone 440;menu_vr title Voice Chat;wait10;$on;$(capture first);$off;$on;$(capture again);$off;flush;wait10;$on;$(capture flushed);$off" \
        -RealTime -ExtraArgs "-nomapindex -noaddons -nomic" -Filter "$LOG|^vr_snd_capture"
}
run_menu() {
    local pak=$KIT/bases/$AGENT/qbase.lane$((LANE0 * 10 + 5))/id1/pak2.pak
    [ -f "$pak" ] && mv "$pak" "$OUT/old.pak" # (a run stopped half-way)
    game menu 5 "map start;wait150;volume 0;bgmvolume 1;wait40;$(capture before);vr_debug_runtime_menu 1;wait20;pause;wait20;vr_debug_runtime_menu 0;wait20;pause;wait60;$(capture after);vr_music_decode 2 3600000;vr_music_decode 3 3600000" \
        -RealTime -ExtraArgs "-nomapindex -noaddons" -Filter "$LOG|^vr_snd_capture|^VR|^\([a-z0-9]+, [a-z_]+\) |^\(from |^VR music|paused|resumed"
    python -I - "$OUT/menu.log" "$pak" <<'EOF' || return
import re, struct, sys
text = re.sub(r"\r?\n(?=\()", "", open(sys.argv[1], encoding="utf-8", errors="replace").read())
files = [m[1] for t in (2, 3) for m in [re.search(r"^VR music decode: track %d -> (.+?) \(ogg," % t, text, re.M)] if m]
if len(files) != 2:
    sys.exit("sound_defects: no Ogg tracks 2 and 3 to make a PAK of")
data, table = b"", b""
for number, path in zip((90, 91), files):
    ogg = open(path, "rb").read()
    table += struct.pack("<56sii", b"music/track%d.ogg" % number, 12 + len(data), len(ogg))
    data += ogg
with open(sys.argv[2], "wb") as pak:
    pak.write(struct.pack("<4sii", b"PACK", 12 + len(data), len(table)) + data + table)
EOF
    game pak 5 "wait5;vr_music_decode 90 3600000;vr_music_decode 91 3600000" -ExtraArgs "-nomapindex -noaddons" -Filter "$LOG|^VR music|^\([a-z0-9]+, [a-z_]+\) "
    mv "$pak" "$OUT/last.pak"
}
run_flat() {
    game flat 6 "vr_test_mic_level 0;map e1m1;wait60;god;notarget;vr_smoke_blow_check;vr_debug_physsound 1;vr_test_spawn 107;impulse 241;wait90;vr_physics_fling vr_crate 200 180;wait14;vr_snd_loops playing scrape_wood;vr_test_remove vr_crate;wait5;vr_snd_loops playing scrape_wood;vr_test_mic_level -1;vr_voicechat_test_tone 0;menu_vr title Voice Chat;wait10;vr_voicechat_mic_test 1;wait200" \
        -ExtraArgs "-flatscreenmode -nomapindex -noaddons -nomic" -Filter "$LOG|smoke_blow_check|Voice chat|scrape"
}
for g in mix level offline voice menu flat; do wanted $g && run_$g & done
wait

yes() { "$@" && echo 1 || echo 0; }
has() { grep -aqE "$2" "$OUT/$1.log"; } # <game> <pattern>
# The mixes posted and painted and the joins of one part of `mix`, and its verdict: posted, one paint a mix (5 % and a few
# more: the main thread paints when the lead is short), and joined only once the screen is drawn: by the music's update or
# the weather's sounds before it. Anything else that joins it on more than one frame in twenty makes the frame wait (the
# drill did).
mixes() { # <play|drill|menu>
    python -I - "$OUT/mix.log" "$1" <<'EOF'
import re, sys
text = open(sys.argv[1], encoding="utf-8", errors="replace").read()
part = re.search(r"^sound_defects: %s\s.*?(?=^sound_defects|^vr_snd_stall|\Z)" % sys.argv[2], text, re.M | re.S)
stats = part and re.search(r"(\d+)\s+mixes\s+posted.*?(\d+)\s+paints", part[0], re.S)
if not stats:
    print("0 no snd_mixstats")
    sys.exit()
posted, paints = int(stats[1]), int(stats[2])
sites = re.findall(r"joined at (\S+?):\d+: (\d+)", part[0])
early = sorted(((int(n), file) for file, n in sites if not re.search(r"(^|[\\/])(bgmusic\.c|vr_(rain|wind|thunder)sound\.cpp)$", file)), reverse=True)
good = posted >= 100 and paints <= posted * 1.05 + 5 and all(n <= posted * 0.05 for n, file in early)
print(int(good), "%d mixes posted, %d paints, joined early by %s" % (posted, paints, ", ".join("%s %d" % (f, n) for n, f in early) or "nothing"))
EOF
}
if wanted mix; then
    for part in play drill menu; do
        read -r ok what <<<"$(mixes $part)"
        check "$ok" "mix: one mix a frame, $part ($what)"
    done
    read -r before after again left <<<"$(sed -n 's/^vr_snd_loops: this client plays \([0-9]*\) sounds.*/\1/p' "$OUT/mix.log" | tr '\n' ' ')"
    check $([ "${before:-0}" -gt 0 ] && [ "$after" = 0 ] && echo 1 || echo 0) \
        "mix: the drill's loops play while it runs and end as another gun takes its place (${before:-?}, then ${after:-?})"
    check $([ "${again:-0}" -gt 0 ] && [ "${left%% *}" = 0 ] && echo 1 || echo 0) \
        "mix: and don't start again as the game is left (${again:-?}, then ${left:-?})"
    check $(yes has mix "vr_snd_stall_test: 2 passed, 0 failed") "mix: nothing left in the ring to repeat after a long frame"
    check $(yes has mix "vr_snd_mixcheck_test: [0-9]+ passed, 0 failed") "mix: a loop starts, changes and stops without waiting for it"
    ended mix
fi
if wanted level; then
    check $(yes has level "soundmix_test: [0-9]+ passed, 0 failed") "level: each sound starts at its category's gain (vr_soundmix_test)"
    ended level
fi
if wanted offline; then
    check $(yes has offline "a loop replaced by silence ends without a step: PASS") "offline: a loop replaced by silence ends without a step"
    check $(yes has offline "a new sound's first block at its ears' levels .*: PASS") "offline: the near field from a sound's first block"
    check $(yes has offline "each ear goes on from its own level .*: PASS") "offline: a sound that changes sides"
    check $([ "$(grep -acE "^vr_snd_test: [0-9]+ passed, 0 failed" "$OUT/offline.log")" = 2 ] && echo 1 || echo 0) "offline: the two tests' other checks"
    ended offline
fi
if wanted voice; then
    heard voice first "a voice is heard"
    heard voice again "and after it stopped and began again"
    heard voice flushed "and after the sounds' cache was emptied"
    ended voice
fi
if wanted menu; then
    heard menu before "the music plays"
    heard menu after "and plays on after the headset's menu closed over a paused game"
    ended menu
    decoded() { # <log> <track>: its frames, "error" after them if the decoder stopped on one
        tr -d '\r' < "$OUT/$1.log" 2>/dev/null | tr '\n' ' ' | sed 's/VR music decode/\n&/g; s/sound_defects: done/\n&/g; s/  */ /g' |
            sed -n "s/^VR music decode: track $2 .* ch: \([0-9]*\) frames.*rewind ok\([^ ]*.*[^ ]\)* *$/\1\2/p" | head -1
    }
    for t in 2 3; do
        loose=$(decoded menu $t); packed=$(decoded pak $((t + 88)))
        check $([ -n "$loose" ] && [ "$loose" = "$packed" ] && [[ $loose != *error* ]] && echo 1 || echo 0) \
            "menu: track $t ends in a PAK where the loose file does (${loose:-nothing} frames, in the PAK ${packed:-nothing})"
    done
    ended pak
fi
if wanted flat; then
    check $(yes has flat "vr_smoke_blow_check: 2 passed, 0 failed") "flat: a smoking gun in flat play asks for no microphone"
    check $(yes has flat "Voice chat: no microphone \(-nomic\)") "flat: -nomic opens none"
    read -r before after <<<"$(sed -n 's/^vr_snd_loops: this client plays \([0-9]*\) sounds.*/\1/p' "$OUT/flat.log" | tr '\n' ' ')"
    check $([ "${before:-0}" -gt 0 ] && [ "$after" = 0 ] && echo 1 || echo 0) \
        "flat: a removed prop's scrape is stopped (its sounds playing: ${before:-?} before, ${after:-?} after)"
    ended flat
fi
verdict; exit $fail
