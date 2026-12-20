#!/usr/bin/env python3
"""make_present_shaders.py -- compiles Quake/vr/dlss/qvr_present.hlsl (frame generation's images drawn into the
swapchain) into Quake/vr/dlss/qvr_present_shaders.h with the Windows SDK's fxc. Run it after a change to the .hlsl; the
header is committed, so the game needs no shader compiler, neither at build time nor at run time."""
import glob
import os
import subprocess
import sys
import tempfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
SOURCE = os.path.join(ROOT, 'Quake', 'vr', 'dlss', 'qvr_present.hlsl')
HEADER = os.path.join(ROOT, 'Quake', 'vr', 'dlss', 'qvr_present_shaders.h')
ENTRIES = (('mainVS', 'vs_5_0', 'kPresentVS'), ('realPS', 'ps_5_0', 'kPresentRealPS'),
           ('generatedPS', 'ps_5_0', 'kPresentGeneratedPS'))


def main():
    found = sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))
    if not found:
        sys.exit('make_present_shaders: no fxc.exe (the Windows SDK)')
    out = ['// Generated from qvr_present.hlsl by Misc/quakevr/make_present_shaders.py: do not edit.', '#pragma once', '']
    for entry, profile, name in ENTRIES:
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, 'shader.cso')
            subprocess.run([found[-1], '/nologo', '/O3', '/WX', '/Qstrip_reflect', '/Qstrip_debug', '/T', profile, '/E',
                            entry, '/Fo', path, SOURCE], check=True, stdout=subprocess.DEVNULL)
            with open(path, 'rb') as f:
                data = f.read()
        out.append('inline constexpr unsigned char %s[] = {' % name)
        out += ['    ' + ' '.join('0x%02x,' % b for b in data[i:i + 20]) for i in range(0, len(data), 20)]
        out += ['};', '']
    with open(HEADER, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(out))
    print('make_present_shaders: wrote', os.path.relpath(HEADER, ROOT))


if __name__ == '__main__':
    main()
