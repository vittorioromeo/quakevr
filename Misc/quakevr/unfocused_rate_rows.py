"""unfocused_rate_rows.py -- unfocused_rate_test.sh's rows, from the run's output on stdin (its line breaks taken out):
each "row <label>" followed by vr_debug_clock's line, printed as
  <label> <frames> <ms a frame> <presents> <longest swap> <cap's state> <Hz> <held> <longest hold> <found in ms> <trials> <probes>
  <median ms a frame> <the acted-out cap's waits so far> <... in ms>
"""
import re
import sys

number = r"\s*(-?[0-9.]+)\s*"
clock = re.compile(
    r"row ([a-z0-9]+?)\s*vr_debug_clock:(?:(?!row ).)*?;" + number + r"frames\s*since,\s*period" + number
    + r"ms\s*\(median" + number + r";(?:(?!row ).)*?focused\);" + number + r"presents\s*\(swap\s*max" + number
    + r"ms\)(?:(?!row ).)*?driver\s*cap\s*([a-z]+)" + number + r"Hz," + number + r"held\s*\(longest" + number
    + r"ms\),\s*found\s*in" + number + r"ms," + number + r"trials," + number + r"probes;\s*acted\s*out:" + number
    + r"waits," + number + r"ms")
for m in clock.finditer(sys.stdin.read()):
    g = m.groups()
    print(*g[:3], *g[4:13], g[3], *g[13:])
