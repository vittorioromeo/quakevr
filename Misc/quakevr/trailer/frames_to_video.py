"""A recording from the game's frame dump (vr_framedump: framedump/<name>/NNNNN.jpg and frames.txt), for the trailer
scripts without OBS (tests, a dry run of rough_cut.py on the hidden test window).

    python frames_to_video.py FRAMEDIR OUT.mp4 [--wav SOUND.wav] [--crf 23]

Frame n of the dump is the frame drawn n / fps seconds after vr_framedump started; a number missing (a slow frame) is
the frame before it again, so the video's times stay the game's real time. H.264 in MP4 (what OBS records), and a
stereo AAC track: --wav's sound from the dump's start, else silence (rough_cut.py's clips carry a sound track).
"""

import argparse
import os
import sys
import wave

import av
import numpy as np

AUDIO_RATE = 48000


def read_info(folder):
    info = {}
    with open(os.path.join(folder, "frames.txt"), encoding="utf-8") as f:
        for line in f:
            parts = line.split()
            if parts:
                info[parts[0]] = parts[1:]
    return float(info["fps"][0]), int(info["frames"][0])


def read_wav(path):
    with wave.open(path, "rb") as w:
        ch, width, rate, n = w.getnchannels(), w.getsampwidth(), w.getframerate(), w.getnframes()
        raw = w.readframes(n)
    if width == 2:
        a = np.frombuffer(raw, "<i2").astype(np.float32) / 32768.0
    elif width == 3:
        b = np.frombuffer(raw, np.uint8).reshape(-1, 3)
        a = (b[:, 0].astype(np.int32) | (b[:, 1].astype(np.int32) << 8) | (b[:, 2].astype(np.int8).astype(np.int32) << 16))
        a = a.astype(np.float32) / 8388608.0
    else:
        sys.exit(f"{path}: {8 * width}-bit WAV not read")
    a = a.reshape(-1, ch)
    if ch == 1:
        a = np.repeat(a, 2, axis=1)
    a = a[:, :2]
    if rate != AUDIO_RATE:  # (linear resampling: enough for a test's beep and shots)
        t = np.arange(int(a.shape[0] * AUDIO_RATE / rate)) * rate / AUDIO_RATE
        a = np.stack([np.interp(t, np.arange(a.shape[0]), a[:, c]) for c in range(2)], axis=1)
    return a.astype(np.float32)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("frames")
    ap.add_argument("out")
    ap.add_argument("--wav")
    ap.add_argument("--crf", default="23")
    a = ap.parse_args()

    fps, count = read_info(a.frames)
    rate = int(round(fps))
    c = av.open(a.out, "w")
    vs = c.add_stream("libx264", rate=rate)
    vs.pix_fmt = "yuv420p"
    vs.options = {"crf": a.crf, "preset": "veryfast", "g": str(rate)}
    aus = c.add_stream("aac", rate=AUDIO_RATE)
    aus.layout = "stereo"

    with av.open(os.path.join(a.frames, "00000.jpg")) as jc:  # (the size: the first frame's, even numbers)
        first = next(jc.decode(video=0))
        vs.width, vs.height = first.width & ~1, first.height & ~1

    img = None
    missing = 0
    for i in range(count):
        path = os.path.join(a.frames, f"{i:05d}.jpg")
        if os.path.exists(path):
            with av.open(path) as jc:
                img = next(jc.decode(video=0)).to_ndarray(format="rgb24")
        elif img is None:
            continue
        else:
            missing += 1
        h, w = vs.height, vs.width
        frame = av.VideoFrame.from_ndarray(np.ascontiguousarray(img[:h, :w]), format="rgb24")
        frame.pts = i
        for p in vs.encode(frame):
            c.mux(p)
    for p in vs.encode():
        c.mux(p)

    total = int(count / fps * AUDIO_RATE)
    sound = np.zeros((total, 2), np.float32)
    if a.wav:
        s = read_wav(a.wav)[:total]
        sound[: s.shape[0]] = s
    stereo = np.ascontiguousarray(sound.T)
    for s0 in range(0, total, 1024):
        frame = av.AudioFrame.from_ndarray(np.ascontiguousarray(stereo[:, s0:s0 + 1024]), format="fltp", layout="stereo")
        frame.sample_rate = AUDIO_RATE
        frame.pts = s0
        for p in aus.encode(frame):
            c.mux(p)
    for p in aus.encode():
        c.mux(p)
    c.close()
    print(f"frames_to_video: {count} frames at {fps:g} fps ({count / fps:.1f} s, {missing} repeated) -> {a.out}")


if __name__ == "__main__":
    main()
