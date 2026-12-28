param([string]$Name = 'loadedmapguns', [switch]$OnlyExisting, [switch]$OneAtATime) # (-OneAtATime: one game after another, not four together)
# Focused mapper-pickup regression. Uses original e1m3 geometry; all replacement entities are synthetic.
# Run from this worktree: powershell -File Misc/quakevr/loadedmapguns/pickup_test.ps1
# One game plays every case (2026-11-22: was a game per case, 295 s; the fixture now holds one mapper weapon of each
# kind, each on its own floor spot of e1m3, an original item's; each case loads the map again with its own settings and
# is set beside its kind's weapon). The fixture is the worktree's quakevr/maps/e1m3.ent while it runs: every game of
# this worktree that loads e1m3 meanwhile sees it (run_test_suite.py runs this test alone, before its lanes).
$ErrorActionPreference = 'Stop'
$tree = (Resolve-Path (Join-Path $PSScriptRoot '../../..')).Path
$fixture = Join-Path $tree 'quakevr/maps/e1m3.ent'
if (Test-Path $fixture) { throw "Refusing to overwrite existing $fixture" }
# Each kind's spot: e1m3's own item origins, 150+ units apart, on the floor (the nailgun's own 60 is on a lift, which the
# fixture has not: -32, the floor under it). The weapon hangs 26 over its spot; a player stands with his origin 24 over it.
$spots = [ordered]@{
    'weapon_nailgun'         = '-712 -1240 -32'
    'weapon_shotgun'         = '184 -1432 -56'
    'weapon_supershotgun'    = '-408 -1800 88'
    'weapon_supernailgun'    = '-352 -1128 48'
    'weapon_grenadelauncher' = '-288 -992 48'
    'weapon_proximity_gun'   = '536 -1464 -64'
    'weapon_rocketlauncher'  = '344 -1288 -152'
    'weapon_lightning'       = '-960 -1616 64'
}
$cases = @(
    @('weapon_shotgun','shells',0,5,0),
    @('weapon_supershotgun','shells',0,2,3),
    @('weapon_nailgun','nails',0,24,6),
    @('weapon_supernailgun','nails',0,30,0),
    @('weapon_grenadelauncher','rockets',0,4,1),
    @('weapon_proximity_gun','rockets',0,4,2),
    @('weapon_rocketlauncher','rockets',0,4,1),
    @('weapon_lightning','cells',0,15,0),
    @('weapon_shotgun','shells',100,8,92),
    @('weapon_supernailgun','nails',200,36,164),
    @('weapon_lightning','cells',100,36,64),
    @('weapon_nailgun','nails',0,0,30,0),
    @('weapon_lightning','cells',0,0,15,0),
    @('weapon_nailgun','nails',0,24,6,2,'main'),
    @('weapon_nailgun','nails',0,24,6,2,'holster')
)
if ($OnlyExisting) { $cases = @($cases | Where-Object { $_.Count -gt 6 }) }
$ents = "{`n`"classname`" `"worldspawn`"`n`"message`" `"Synthetic mapper pickup test`"`n}`n{`n`"classname`" `"info_player_start`"`n`"origin`" `"-712 -1350 56`"`n`"angle`" `"0`"`n}`n"
foreach ($k in $spots.Keys) { $ents += "{`n`"classname`" `"$k`"`n`"origin`" `"$($spots[$k])`"`n}`n" }
# A floating weapon is taken by a hand or a force grab, and by walking into it only with Weapons and Keys on "Touch takes
# them" (vr_item_objects 0; his words 2026-12-20): there the flat Grab cases and the headset's first 8 stand in it and
# have it, into the hand a grab would give it (walkover_test.sh: full hands, co-op, a dropped one). In the others the headset game
# stands 32 units from it and closes a hand on it, the flat-screen game looks at it from 72 units and presses Force Grab
# (mouse 4, impulse 46), or down at it from 12 units and presses Grab (H, impulse 96). The flat games play each of the 8 weapons
# under both values of Weapons and Keys (vr_item_objects 1 Objects, 0 "Touch takes them"); so does the headset's game.
$flatCases = @(foreach ($far in $true, $false) { foreach ($c in $cases[0..7]) { ,@($c, $far) } })
$passed = 0
$failed = 0
function Judge-Case([string]$mode, [string]$output, [int]$i, $case, [bool]$walks = $false) {
    $kind,$pool,$before,$expectedClip,$expectedReserve = $case[0..4]
    $reload = if ($case.Count -gt 5) { $case[5] } else { 2 }
    $expectedHand = if ($case.Count -gt 6 -and $case[6] -ne 'holster') { 'off' } else { 'main' }
    $what = "$mode $kind reload=$reload before=$before"
    $m = [regex]::Match($output, "(?s)PICKUP_BEGIN $i\b(.*?)PICKUP_END $i\b")
    $seg = $m.Groups[1].Value
    $why = ''
    $walk, $taken = $seg -split 'PICKUP_WALKED', 2
    if (-not $m.Success) { $why = 'its run never ended' }
    elseif (-not $taken) { $why = "no walk-over report: $seg" }
    elseif (-not $walks -and $walk -match 'You got') { $why = "walking into it took it: $walk" }
    elseif ($walks -and ([regex]::Matches($seg, 'You got').Count -ne 1 -or $walk -notmatch 'You got')) { $why = "walking into it did not take it, once: $seg" }
    elseif ($taken -notmatch "$expectedHand weapon \d+ #\d+ clip\s+(\d+)") { $why = "no pickup: $seg" }
    else {
        $clip = [int]$Matches[1]
        $reserve = 0 # edict omits zero-valued fields
        if ($taken -match "ammo_$pool\s+(\d+)") { $reserve = [int]$Matches[1] }
        if ($clip -ne $expectedClip -or $reserve -ne $expectedReserve) { $why = "clip $clip/$expectedClip reserve $reserve/$expectedReserve" }
        elseif ($case.Count -gt 6) {
            $location = if ($case[6] -eq 'holster') { 'holster 4' } else { 'main' }
            if ($taken -notmatch "$location weapon 6 #\d+ clip\s+22\b") { $why = "existing used magazine changed: $seg" }
        }
    }
    if ($why) { $script:failed++; Write-Output "mapgun_pickup: FAIL $what : $why" }
    else { $script:passed++; Write-Output "mapgun_pickup: PASS $what : clip=$clip reserve=$reserve total=$($clip+$reserve)" }
}
try {
    Set-Content -Encoding ascii -NoNewline -Value $ents $fixture
    $script = "external_ents 1; vr_fixed_frames 1; vr_item_objects ITEMOBJECTS; vr_body_interactions 1; vr_weapon_grip_mode 1; vr_forcegrab_mode 0"
    for ($i = 0; $i -lt $cases.Count; $i++) {
        $case = $cases[$i]
        $kind,$pool,$before = $case[0..2]
        $reload = if ($case.Count -gt 5) { $case[5] } else { 2 }
        $setup = ''
        if ($case.Count -gt 6) {
            $setup = 'impulse 156; wait5; +attack; wait12; -attack; wait30;'
            if ($case[6] -eq 'holster') { $setup += 'vr_test_weaponinst_slot 4; vr_test_weaponinst 1; impulse 120; wait5;' }
        }
        $x, $y, $z = $spots[$kind] -split ' '
        # (First he stands in it: walking into it leaves it. Then beside it, a hand on it.)
        $hand = if ($case.Count -gt 6 -and $case[6] -eq 'main') { 'off' } else { 'main' }
        # No magnetic pull. Check both hands on the nailgun, with the fist about 1.4 cm off its surface.
        # Close as the hand comes down so the mock's fast jump cannot bat a loose gun away first.
        $height = if ($kind -eq 'weapon_nailgun' -and $reload -eq 2) { 4 } else { 0 }
        $reach = "vr_mock_hand_to $hand nearest $kind 14; wait10; vr_mock_hand_to $hand nearest $kind $height"
        $stand = if ($i -lt 8) { "setpos $x $y $([int]$z + 24); wait60" } else { "STAND[$x $y $([int]$z + 24)]" }
        $script += "; echo PICKUP_BEGIN $i; reset vr_test_weaponinst_slot; reset vr_test_weaponinst; vr_reload_mode $reload; map e1m3; wait90; god; notarget; noclip; $setup give $($pool.Substring(0,1)) $before; wait5; $stand; echo PICKUP_WALKED; setpos $([int]$x - 32) $y $([int]$z + 24) 0 0 0; wait20; $reach; +grab$hand; vr_mock_button $hand grip 1; wait20; vr_test_weaponinst 0; impulse 120; wait5; edict 1; wait3; echo PICKUP_END $i; vr_mock_button $hand grip 0; -grab$hand; wait5"
    }
    # Leave room for every case and the final quit in the Windows command line.
    $script = $script.Replace('; ', ';') + ";toggleconsole;quit"
    # (flat: a player's own settings but Weapons and Keys)
    $flatScript = "external_ents 1; vr_fixed_frames 1; vr_item_objects ITEMOBJECTS"
    for ($i = 0; $i -lt $flatCases.Count; $i++) {
        $case, $far = $flatCases[$i]
        $kind,$pool,$before = $case[0..2]
        $away, $pitch, $impulse = if ($far) { 72, 15, 46 } else { 12, 60, 96 }
        $x, $y, $z = $spots[$kind] -split ' '
        $stand = if ($far) { "STAND[$x $y $([int]$z + 24)]" } else { "setpos $x $y $([int]$z + 24); wait60" }
        $flatScript += "; echo PICKUP_BEGIN $i; vr_reload_mode 2; map e1m3; wait90; god; notarget; noclip; give $($pool.Substring(0,1)) $before; wait5; $stand; echo PICKUP_WALKED; setpos $([int]$x - $away) $y $([int]$z + 24) $pitch 0 0; wait20; impulse $impulse; wait90; vr_test_weaponinst 0; impulse 120; wait5; edict 1; wait3; echo PICKUP_END $i"
    }
    $flatScript += "; toggleconsole; quit"
    $filter = 'weaponinst:|ammo_(shells|nails|rockets|cells)|You got|PICKUP_(BEGIN|WALKED|END)|ERROR|ENGINE|Unknown'
    $play = {
        param($Name, $Script, $Extra, $Filter, $Lane)
        $env:QVR_LANE = $Lane # (run.sh: one game at a time in a lane; '' the agent's own game folder)
        & 'C:/Program Files/Git/bin/bash.exe' C:/OHWorkspace/qvr-kit/run.sh $Name -Script $Script -ExtraArgs $Extra -Filter $Filter -Timeout 600 2>&1 | Out-String
    }
    # (the four games together, each in a lane of its own: they share only the fixture)
    $jobs = [ordered]@{}
    foreach ($objects in 1, 0) {
        # (STAND[place]: the cases that take it by hand stand in it first only where walking into it leaves it)
        $stands = if ($objects) { 'setpos $1; wait60' } else { 'wait1' }
        $jobs["VR objects=$objects"] = Start-Job -ScriptBlock $play -ArgumentList $Name, ($script -replace 'ITEMOBJECTS', $objects -replace 'STAND\[(.*?)\]', $stands), '-nomapindex -noaddons', $filter, "$(1 + $jobs.Count)"
        if ($OneAtATime) { $jobs["VR objects=$objects"] | Wait-Job | Out-Null }
        if (-not $OnlyExisting) {
            $jobs["flat objects=$objects"] = Start-Job -ScriptBlock $play -ArgumentList $Name, ($flatScript -replace 'ITEMOBJECTS', $objects -replace 'STAND\[(.*?)\]', $stands), '-nomapindex -noaddons -flatscreenmode', $filter, "$(1 + $jobs.Count)"
            if ($OneAtATime) { $jobs["flat objects=$objects"] | Wait-Job | Out-Null }
        }
    }
    $outputs = [ordered]@{}
    foreach ($mode in $jobs.Keys) { $outputs[$mode] = Receive-Job $jobs[$mode] -Wait -AutoRemoveJob | Out-String }
    ($outputs.Keys | ForEach-Object { "== $_`n$($outputs[$_])" }) -join "`n" | Set-Content -Encoding ascii (Join-Path $PSScriptRoot "pickups.log")
    foreach ($o in $outputs.Values) { if ($o -cmatch 'ENGINE|ERROR|Unknown|TIMEOUT|exit=[^0]') { throw $o } }
    foreach ($mode in $outputs.Keys) {
        if ($mode -like 'VR*') {
            for ($i = 0; $i -lt $cases.Count; $i++) { Judge-Case $mode $outputs[$mode] $i $cases[$i] ($mode -like '*objects=0' -and $i -lt 8) }
            continue
        }
        for ($i = 0; $i -lt $flatCases.Count; $i++) {
            $case, $far = $flatCases[$i]
            Judge-Case "$mode $(if ($far) { 'force grab' } else { 'grab' })" $outputs[$mode] $i $case ($mode -like '*objects=0' -and -not $far)
        }
    }
} finally {
    if (Test-Path $fixture) { Move-Item -LiteralPath $fixture -Destination (Join-Path $PSScriptRoot 'e1m3.ent.from-tests') -Force }
}
Write-Output "mapgun_pickup: $passed passed, $failed failed"
if ($failed -gt 0) { exit 1 }
