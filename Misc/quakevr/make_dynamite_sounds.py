"""Two short, non-looping game blast layers. No source recordings."""
from pathlib import Path
import wave
import numpy as np
import genguard

rate = 22050
dest = Path(__file__).resolve().parents[2] / "quakevr/sound/vr"
files = [dest / "dyn_blast.wav", dest / "dyn_heavy.wav"]
guard = genguard.Guard("make_dynamite_sounds.py", files)
for heavy, path in enumerate(files):
    rng = np.random.default_rng(18071 + heavy)
    t = np.arange(int(rate * (1.1 + heavy * 0.65))) / rate

    def rumble(width):
        y = np.convolve(rng.standard_normal(len(t)), np.hanning(width), mode="same")
        return y / np.std(y)

    # Dry crack, compressed low-frequency air, then irregular masonry echoes.
    x = rumble(8) * np.exp(-t / 0.026) + 1.4 * rumble(180 + heavy * 110) * np.exp(-t / (0.16 + 0.1 * heavy))
    x += 0.65 * rumble(40) * np.exp(-t / 0.125)
    for delay in ([0.034, 0.085, 0.172, 0.245] if heavy else [0.061, 0.133]):
        i = int(delay * rate)
        x[i:] += 0.22 * x[:-i].copy()
    y = np.tanh(x * 0.74) * np.minimum(1, t * 2800) * np.minimum(1, (t[-1] - t) * 12)
    with wave.open(str(path), "wb") as out:
        out.setparams((1, 2, rate, 0, "NONE", ""))
        out.writeframes((y * 28000).astype("<i2").tobytes())
guard.finish()
