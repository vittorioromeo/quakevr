"""mixstall: two 16-bit stereo WAVs compared sample for sample: how many samples differ, the first one that does (and
its time), the largest difference. Usage: ms_wavdiff.py <dir> <a>:<b> [<a>:<b> ...]   (names without .wav)"""
import os
import sys
import wave
import array


def load(p):
    w = wave.open(p, "rb")
    a = array.array("h")
    a.frombytes(w.readframes(w.getnframes()))
    return a, w.getframerate(), w.getnchannels()


d = sys.argv[1]
for pair in sys.argv[2:]:
    x, y = pair.split(":")
    a, rate, ch = load(os.path.join(d, x + ".wav"))
    b, _, _ = load(os.path.join(d, y + ".wav"))
    n = min(len(a), len(b))
    diff = 0
    first = -1
    worst = 0
    for i in range(n):
        if a[i] != b[i]:
            diff += 1
            if first < 0:
                first = i
            v = abs(a[i] - b[i])
            if v > worst:
                worst = v
    if diff == 0 and len(a) == len(b):
        print("%s vs %s: IDENTICAL, %d samples (%d frames, %.2f s)" % (x, y, n, n // ch, n / ch / rate))
    else:
        print("%s vs %s: %d of %d samples differ (lengths %d, %d), the first at frame %d (%.3f s), largest difference %d"
              % (x, y, diff, n, len(a), len(b), first // ch, first / ch / rate, worst))
