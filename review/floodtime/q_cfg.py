# floodtime: the Quest's scene, scratch/ft_<name>.cfg: the test hall's eight craters by the pool (geomodwater_test's
# r1..r8), cut one after the other, in segments with the floods on and off (`vr_geomod_water off`: the same craters
# dry: the control), the map loaded anew for each. After each carve 210 frames, then the profile's report over the last
# 3 s (the carve's own frame in it); at a segment's end `vr_geomod_water cost` (a row a carve) and vr_geomod_perf sum.
# One eyeshot at the end of the last "on" segment, after its windows (a shot's PNG costs ~90 ms).
#   python scratch/floodtime_q_cfg.py <name> <segments, e.g. on,off,on,off>
import sys

name, segs = sys.argv[1], sys.argv[2].split(',')
T = 'vr_geomodwater_test'
PTS = ['212 -256 0', '180 -256 0', '150 -256 0', '212 -216 0', '212 -176 0', '196 -256 -30', '120 -256 0', '160 -216 0']
out = ['echo FT CVARS', 'vr_dynres 0', 'vr_render_scale 0.6', 'vr_profile 1', 'vr_geomod 1']
lastOn = max(i for i, s in enumerate(segs) if s == 'on')
count = {}
for i, s in enumerate(segs):
    count[s] = count.get(s, 0) + 1
    seg = '%s%d' % (s, count[s])
    out += ['map vrtesthall'] + ['wait'] * 400
    out += ['god', 'notarget', '%s viewat -80 -150 70 180 -170 0' % T, 'vr_geomod_water %s' % s]
    out += ['wait'] * 230
    out += ['echo FT T %s base' % seg, 'vr_profile_report 3', 'vr_geomod_perf reset', 'vr_geomod_water cost clear']
    for k, p in enumerate(PTS):
        out += ['%s carve %s 0 0 1' % (T, p)] + ['wait'] * 210
        out += ['echo FT T %s c%d' % (seg, k + 1), 'vr_profile_report 3']
    out += ['echo FT END %s' % seg, 'vr_geomod_water cost', 'vr_geomod_perf sum %s' % seg, 'vr_geomod_water']
    if i == lastOn:
        out += ['echo FT SHOT', 'vr_eyeshot 3'] + ['wait'] * 150
out += ['echo FT DONE']
open('C:/OHWorkspace/qvr-agents/mp/scratch/ft_%s.cfg' % name, 'w', newline='\n').write('\n'.join(out) + '\n')
print('ft_%s.cfg: %d lines' % (name, len(out)))
