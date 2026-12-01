# qvr_profile.ps1 -- short commands for qvr.ps1 (the repository root's CMake + Ninja front end: build, run, build and
# run any configuration, flat or VR, no Visual Studio). Dot-source it from your PowerShell profile:
#
#   notepad $PROFILE        (then add this line, with your checkout's path:)
#   . C:\OHWorkspace\quakevr-iw\Misc\quakevr\qvr_profile.ps1
#
# It defines:
#   qvr <command> ...        qvr.ps1 itself, with tab completion of the commands and configurations (Get-Help qvr)
#   qb  [config]             qvr build
#   qr  [config] [-Flat|-VR] [-- game args]    qvr run
#   qbr [config] [-Flat|-VR] [-- game args]    qvr br (build, then run)
# (If PowerShell refuses to run scripts: Set-ExecutionPolicy -Scope CurrentUser RemoteSigned, once.)

$global:QvrPs1 = Join-Path (Split-Path -Parent (Split-Path -Parent $PSScriptRoot)) 'qvr.ps1'
Set-Alias -Name qvr -Value $global:QvrPs1 -Scope Global
function global:qb { & $global:QvrPs1 build @args }
function global:qr { & $global:QvrPs1 run @args }
function global:qbr { & $global:QvrPs1 br @args }
