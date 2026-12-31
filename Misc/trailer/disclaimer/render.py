"""Render the flatscreen opener or --end card. Requires numpy, Pillow, av and a local id1/pak0.pak."""
import argparse
import io
import os
import struct
import wave
from fractions import Fraction
from pathlib import Path

import av
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
FONTS = HERE.parent / "titles" / "fonts"
W, H, FPS, RATE = 2560, 1440, 60, 48000
LENGTH = 10 * FPS
END_FADE = 4 * FPS
# Original seven-second cut had a 24-frame fade. Extend its hold by ten seconds.
END_LENGTH = (7 * FPS - 24) + 10 * FPS + END_FADE
# Each cue has one chat sound and one continuous reveal across its rows.
# Start frame, duration in frames, then (baseline, size, copy, amber accents).
CUES = [
    (12, 37, [
        (279, 57, "All gameplay was recorded in", ()),
        (449, 143, "FLATSCREEN MODE", ()),
        (554, 57, "with a mouse and keyboard.", ()),
    ]),
    (92, 27, [(739, 55, "Also fully playable in VR on PC and standalone Quest.", ("VR", "PC", "Quest"))]),
    (169, 26, [(864, 55, "The HUD and crosshair are off for this trailer only.", ("HUD", "crosshair"))]),
    (242, 22, [(989, 55, "All features are optional and customizable.", ("optional", "customizable"))]),
    (318, 38, [(1114, 52, "Fully supports all official expansions, Arcane Dimensions, Dwell & Quoth.",
                ("official expansions", "Arcane Dimensions", "Dwell", "Quoth"))]),
]
ENJOY_START, ENJOY_FADE = 422, 36
END_CUES = [
    (58, 24, [(706, 82, "Download link in the description", ("Download",))]),
    (126, 22, [(874, 82, "Support the project on Ko-fi", ("Ko-fi",))]),
    (192, 15, [(1042, 82, "Join our Discord", ("Discord",))]),
]
FADES = [(CUES[0][0]+CUES[0][1], 12, 600, 637), (ENJOY_START, ENJOY_FADE, 1180, 1360)]
END_FADES = [(3, 32, 215, 495), (20, 22, 510, 581), (210, 32, 1150, 1370)]


def noise(rng, shape, step):
    h, w = shape
    raw = rng.standard_normal((h // step + 1, w // step + 1), dtype=np.float32)
    return np.asarray(Image.fromarray(raw).resize((w, h), Image.Resampling.BICUBIC))


def blur(mask, radius):
    image = Image.fromarray(np.uint8(mask * 255))
    return np.asarray(image.filter(ImageFilter.GaussianBlur(radius)), np.float32) / 255


def background():
    rng = np.random.default_rng(1201)
    # Fractured, pitted iron with warm light catching the relief at the edges.
    y, x = np.indices((H, W), dtype=np.float32)
    x, y = abs(x - W/2), abs(y - H/2)
    n = lambda step: noise(rng, x.shape, step)
    dust = n(1)
    rock = n(128) + .66*n(48) + .42*n(19) + .25*n(7) + .16*n(3) + .1*dust
    pores = abs(rock + .16*n(8))
    relief = np.gradient(pores, axis=0) - .55*np.gradient(pores, axis=1)
    edge = (x/1280)**4 + .44*(y/720)**4
    light = np.exp(-((y-480)/410)**2) * (x/1280)**3
    patina = np.clip(1 + .35*rock + 1.8*relief + .15*dust, .1, 3.5)
    value = (5 + 2.4*n(330) + .57*dust + (1.7 + 7*edge)*patina).clip(1, 38)
    rgb = value[..., None] * np.array([1.03, .97, .91], np.float32)
    rgb += ((light*14 + 2*edge)*patina)[..., None] * [1, .41, .085]
    rgb *= (1 - .5*(x/1280)**8 - .32*(y/720)**8)[..., None]
    return rgb


def smooth(x):
    x = np.clip(x, 0, 1)
    return x*x*(3-2*x)


class Embers:
    """A repeatable, continuously moving field, sampled at the frame's shutter time."""

    def __init__(self, base, full, end):
        rng = np.random.default_rng(814 if end else 1201)
        n = 440
        def uniform(low, high):
            return rng.uniform(low, high, n).astype(np.float32)

        self.side = rng.choice([-1, 1], n).astype(np.float32)
        self.inset = 26 + rng.exponential(175, n).astype(np.float32)
        self.y0 = uniform(0, H+100)
        self.phase = uniform(0, 2*np.pi)
        self.spin = uniform(1.7, 5.2)
        self.freq = uniform(.75, 1.8)
        self.depth = uniform(.45, 1.45)
        self.hot = uniform(0, 1) > .27
        self.speed = self.depth * np.where(self.hot, uniform(81, 186), uniform(32, 87))
        self.radius = .32 + self.depth * uniform(.3, .92)
        self.life = uniform(3.2, 8.5)
        self.age0 = uniform(0, 1)
        self.brightness = uniform(.35, 1.0)**1.4
        # Feather the exclusion zone around all text before it is typed, so no
        # sparks are suddenly cut off at the cursor. The bright emblem is in base.
        ink = (np.max(abs(full-base), axis=2) > 10) | (base[..., 0] > 80)
        mask = Image.fromarray(ink.astype(np.uint8)*255).resize((W//8, H//8), Image.Resampling.BOX)
        mask = mask.filter(ImageFilter.MaxFilter(9)).filter(ImageFilter.GaussianBlur(3))
        self.clear = 1 - np.asarray(mask.resize((W,H), Image.Resampling.BILINEAR), np.float32)/255
        self.light = np.zeros_like(base)
        self.tiles = {}
        for r in (6, 12, 19):
            dy, dx = np.mgrid[-r:r+1, -r:r+1].reshape(2, -1)
            self.tiles[r] = (dy.astype(np.int32), dx.astype(np.int32))

    def sample(self, frame, base):
        t = frame/FPS
        a = self.phase + self.freq*t
        travel = self.speed*(t + .13*np.sin(a)/self.freq)
        y = (self.y0-travel) % (H+100) - 50
        # Neighbours share the same updraft, with smaller, independent eddies.
        wind = t*1.1 + y*.005 + self.side*1.6
        inset = self.inset + self.depth*(24*np.sin(wind) + 15*np.sin(a) + 4*np.sin(2.6*a))
        x = np.where(self.side < 0, inset, W-1-inset)
        age = (self.age0 + t/self.life) % 1
        intensity = self.brightness * smooth(age/.12) * smooth((1-age)/.36)
        intensity *= smooth((560-inset)/250) * smooth(inset/30)
        intensity *= .88 + .10*np.sin(3.5*a) + .08*np.sin(self.spin*t*3+self.phase)
        ix, iy = np.rint(x).astype(np.int32), np.rint(y).astype(np.int32)
        visible = (intensity > .02) & (iy >= -19) & (iy < H+19)
        intensity *= self.clear[iy.clip(0,H-1), ix.clip(0,W-1)]**2
        roll = np.sin(self.phase + t*self.spin)
        width = self.radius*(.85 + .15*roll)
        height = np.hypot(self.radius*(1.3+.38*roll), self.speed/(2.2*FPS))
        tilt = .25*roll - self.side*.23*np.cos(wind)
        # Bluer ash is cooler and has no halo. Sparks shift from gold to copper.
        heat = (1-age) * (.8 + .2*roll)
        color = np.stack((244+32*heat, 68+94*heat, 12+51*heat), axis=1)
        color[~self.hot] = (104, 89, 72)
        color *= intensity[:, None]
        tiles = np.where(~self.hot, 6, np.where(self.radius < 1, 12, 19))
        coords = []
        for r, (oy, ox) in self.tiles.items():
            idx = np.flatnonzero(visible & (tiles == r) & (intensity > .01))
            if not len(idx):
                continue
            px = ix[idx,None] + ox
            py = iy[idx,None] + oy
            dx = ox.astype(np.float32) + (ix[idx].astype(np.float32)-x[idx])[:,None]
            dy = oy.astype(np.float32) + (iy[idx].astype(np.float32)-y[idx])[:,None]
            core = ((dx+tilt[idx,None]*dy)/width[idx,None])**2 + (dy/height[idx,None])**2
            alpha = np.exp(-.72*core)
            if r > 6:
                alpha += .145*np.exp(-.033*(dx*dx+dy*dy)/self.radius[idx,None]**2)
            k, j = np.nonzero((alpha*intensity[idx,None] > .003) &
                              (px>=0) & (px<W) & (py>=0) & (py<H))
            yy, xx = py[k,j], px[k,j]
            np.add.at(self.light, (yy,xx), color[idx[k]]*alpha[k,j,None])
            coords.append((yy,xx))
        yy, xx = (np.concatenate(arrays) for arrays in zip(*coords))
        rgb = (base[yy,xx]+self.light[yy,xx]).clip(0, 310)
        self.light[yy,xx] = 0
        return yy, xx, rgb


def ornament(rgb, cy, gap, length):
    """Etched, tapered rules ending in faceted arrowheads."""
    y, x = np.mgrid[-18:19, -length:length+1]
    d = abs(x) - gap
    t = np.clip(1 - d/(length-gap), 0, 1)
    blade = np.clip(1.95*t - abs(y), 0, 1) * (d >= 26)
    blade += np.clip(8 - abs(d-11)*.65 - abs(y), 0, 1) * (d >= 0)
    blade += np.clip(5 - abs(d-34)*.4 - abs(y), 0, 1)
    shine = np.where(y < 0, 1, np.where(y == 0, .84, .42))
    m = (blade.clip(0, 1)*shine + .35*np.exp(-abs(y)/3)*(d>8))*t**.8
    rgb[cy-18:cy+19, W//2-length:W//2+length+1] += m[..., None]*[217, 134, 60]


def typeset(rgb, baseline, size, text, accents, display=False, spacing=None):
    """Place glyphs once. Record their right edges for the character reveal."""
    scale = 4
    font = ImageFont.truetype(FONTS / ("dpquake_.ttf" if display else "Cinzel-wght.ttf"), size*scale)
    if not display:
        font.set_variation_by_axes([575])
    fonts = {}
    if "❤️" in text:
        # Draw one color glyph for the emoji plus its variation selector.
        text = text.replace("❤️", "❤")
        fonts["❤"] = ImageFont.truetype(Path(os.environ.get("WINDIR", "C:/Windows")) / "Fonts/seguiemj.ttf",
                                         round(.92*size*scale))
    tracking = size * (spacing if spacing is not None else (.051 if display else .017))
    stroke = 4 if display else 0
    mask = Image.new("L", (W*scale, size*2*scale))
    draw = ImageDraw.Draw(mask)
    entries = []
    x = 0
    for i, char in enumerate(text):
        face = fonts.get(char, font)
        left, _, right, _ = face.getbbox(char, anchor="ls", stroke_width=stroke)
        if char != " ":
            if not entries or display or entries[-1][0] != "Q":
                x = max(x, (entries[-1][2] if entries else 0) + scale*1.6 - left)
            entries.append((char, round(x), round(x+right), i))
        x += face.getlength(char) + tracking*scale
    emoji = None
    for char, px, _, _ in entries:
        baseline_px = size*scale - (round(size*scale*.04) if char == "❤" else 0)
        if char in fonts:
            emoji = Image.new("RGBA", mask.size)
            ImageDraw.Draw(emoji).text((px, baseline_px), char, font=fonts[char], anchor="ls", embedded_color=True)
            mask.paste(emoji.getchannel("A"), mask=emoji.getchannel("A"))
        else:
            draw.text((px, baseline_px), char, 255, font=font, anchor="ls", stroke_width=stroke)
    l, top, r, bottom = mask.getbbox()
    assert r < W*scale and (r-l)/scale < W*.89, text
    left = round((W-(r-l)/scale)/2)
    y0 = round(baseline-size+top/scale)
    width, height = round((r-l)/scale), round((bottom-top)/scale)
    pad = 26
    box = (l-pad*scale, top-pad*scale, r+pad*scale, bottom+pad*scale)
    mask = mask.crop(box)
    a = np.asarray(mask.resize((width+2*pad, height+2*pad), Image.Resampling.LANCZOS), np.float32)/255
    edges = []
    for char, px, end, _ in entries:
        edge = left+round((end-l)/scale)
        # Cinzel's Q tail extends underneath the following letter.
        upper = left+round((px+font.getlength(char)-l)/scale) if char == "Q" and not display else edge
        edges.append((upper, edge))
    colors = np.zeros(a.shape[1], bool)
    for word in accents:
        first = text.index(word)
        for k, (_, _, _, i) in enumerate(entries):
            if first <= i < first+len(word):
                colors[pad+(edges[k-1][0]-left if k else 0):pad+edges[k][1]-left] = True
    crop = rgb[y0-pad:y0+height+pad, left-pad:left+width+pad]
    v = np.linspace(0, 1, len(a), dtype=np.float32)[:, None]
    if display:
        rng = np.random.default_rng(baseline)
        rough = sum(noise(rng, a.shape, s)*p for s, p in ((1,.06),(3,.065),(9,.055),(32,.072)))
        gy, gx = np.gradient(blur(a, 1.4))
        bevel = gy*1.44 + gx*.82
        metal = (1-v[..., None])*[255, 215, 148] + v[..., None]*[197, 83, 24]
        ink = metal*(1+rough[..., None]) + bevel[..., None]*[173, 206, 194]
        crop += blur(a, 9)[..., None]*[52, 18, 3]
    else:
        ink = np.where(colors[None, :, None], [255, 175, 85], [245, 234, 212])*(1.045-.09*v[..., None])
        if emoji is not None:
            pixels = np.asarray(emoji.crop(box).resize((a.shape[1], a.shape[0]), Image.Resampling.LANCZOS))
            ink = np.where(pixels[..., 3:] > 0, pixels[..., :3], ink)
    crop *= (1-.7*np.roll(blur(a, 3), 4, axis=0))[..., None]
    crop += (ink - crop)*a[..., None]
    return y0-pad, y0+height+pad, baseline, edges


def design(end=False):
    rgb = background()
    ornament(rgb, 157 if end else 132, 85, 708)
    typeset(rgb, 189 if end else 164, 119, "Q", (), True)
    base = rgb.copy()
    if end:
        typeset(rgb, 420, 134, "THANKS FOR WATCHING", (), True)
        ornament(rgb, 540, 0, 515)
        ornament(rgb, 1244, 516, 986)
        typeset(rgb, 1264, 55, "with ❤️ by Vittorio Romeo", (), spacing=.082)
    else:
        ornament(rgb, 618, 0, 485)
        ornament(rgb, 1277, 223, 705)
        typeset(rgb, 1310, 113, "Enjoy.", (), True)
    rows = []
    for start, duration, lines in (END_CUES if end else CUES):
        group = [typeset(rgb, y, size, text, accents, size >= 100) for y, size, text, accents in lines]
        total = sum(len(row[-1]) for row in group)
        offset = 0
        for bounds in group:
            rows.append((start, duration, total, offset, *bounds))
            offset += len(bounds[-1])
    return base, rgb, rows


def still(rgb, path):
    Image.fromarray(rgb.clip(0, 255).round().astype("uint8")).save(path)



def soundtrack(pak, end=False):
    with pak.open("rb") as f:
        magic, offset, length = struct.unpack("<4sii", f.read(12))
        assert magic == b"PACK"
        f.seek(offset)
        records = struct.iter_unpack("<56sii", f.read(length))
        offset, length = next((p, n) for name, p, n in records if name.rstrip(b"\0") == b"sound/misc/talk.wav")
        f.seek(offset)
        wav = io.BytesIO(f.read(length))
    with wave.open(wav) as snd:
        assert snd.getsampwidth() == snd.getnchannels() == 1
        data = np.frombuffer(snd.readframes(snd.getnframes()), np.uint8)
        src = av.AudioFrame.from_ndarray(data[None], format="u8", layout="mono")
        src.sample_rate = snd.getframerate()
    resample = av.AudioResampler(format="flt", layout="mono", rate=RATE)
    cue = np.concatenate([a.to_ndarray()[0] for a in resample.resample(src) + resample.resample(None)])
    cue *= 10**(-12/20) / abs(cue).max()
    track = np.zeros((END_LENGTH if end else LENGTH)*RATE//FPS, np.float32)
    for start, *_ in (END_CUES if end else CUES):
        i = start*RATE//FPS
        track[i:i+len(cue)] = cue
    return track


def rec2020_nits(rgb):
    linear = (rgb.clip(0, 360)/255)**2.4 * 203
    return linear @ np.array([[.627404, .069097, .016391],
                              [.329283, .919540, .088013],
                              [.043313, .011363, .895596]], np.float32)


def planes(rgb, hdr):
    # Display RGB to legal-range Y'CbCr. Preserve metallic highlights above diffuse white.
    if hdr:
        wide = rec2020_nits(rgb)
        m = (wide/10000)**(2610/16384)
        rgb = ((3424/4096 + (2413/128)*m)/(1 + (2392/128)*m))**(2523/32)
        kr, kb = .2627, .0593
    else:
        rgb = rgb.clip(0, 255)/255
        kr, kb = .2126, .0722
    r, g, b = np.moveaxis(rgb, -1, 0)
    y = kr*r + (1-kr-kb)*g + kb*b
    cb = (b-y)/(2*(1-kb))
    cr = (r-y)/(2*(1-kr))
    codes = np.stack([16+219*y, 128+224*cb, 128+224*cr])
    return np.round(codes*(4 if hdr else 1)).astype(np.uint16 if hdr else np.uint8)


def animate(base, full, rows, hdr, end=False):
    board = planes(base, hdr)
    final = planes(full, hdr)
    cursor = planes(np.array([[[310, 186, 72]]], np.float32), hdr)
    black = planes(np.zeros((1, 1, 3), np.float32), hdr)
    length = END_LENGTH if end else LENGTH
    fade = END_FADE if end else 24
    embers = Embers(base, full, end)
    for frame in range(length):
        pic = board.copy()
        for start, duration, total, offset, top, bottom, baseline, edges in rows:
            if frame < start:
                break
            age = frame-start
            revealed = 1 + min(age, duration-1)*(total-1)//(duration-1)
            if revealed <= offset:
                break
            count = min(revealed-offset, len(edges))
            upper, lower = edges[count-1]
            if count == len(edges):
                upper = lower = W
            split = baseline+2
            pic[:, top:split, :upper] = final[:, top:split, :upper]
            pic[:, split:bottom, :lower] = final[:, split:bottom, :lower]
            if age < duration and revealed <= offset+len(edges):
                x = edges[count-1][1]+5
                pic[:, baseline+6:baseline+12, x:x+21] = cursor
        for start, duration, top, bottom in (END_FADES if end else FADES):
            if frame < start:
                continue
            region = np.s_[:, top:bottom, :]
            if frame >= start+duration-1:
                pic[region] = final[region]
            else:
                mix = (frame-start+1)/duration
                mix = mix*mix*(3-2*mix)
                pic[region] = np.rint(board[region]*(1-mix) + final[region]*mix)
        # Convert only the affected background pixels. Leave all lettering,
        # animation and the cursor intact, including their antialiased edges.
        yy, xx, rgb = embers.sample(frame, base)
        clear = (pic[0, yy, xx] == board[0, yy, xx])
        pic[:, yy[clear], xx[clear]] = planes(rgb[clear], hdr)
        gain = min(frame/11, 1, (length-1-frame)/fade)
        if gain < 1:
            gain = gain*gain*(3-2*gain)
            # Fade to legal black, keeping chroma centred. A compact LUT avoids
            # allocating a full-resolution floating-point frame during the hold's exit.
            levels = np.arange(1024 if hdr else 256)
            for plane, zero in zip(pic, black[:,0,0]):
                lut = np.rint(levels*gain + float(zero)*(1-gain)).astype(board.dtype)
                plane[:] = lut[plane]
        yield pic


def render(path, base, full, rows, track, hdr, end=False, youtube=False):
    options = {"movflags": "+faststart+write_colr"} if youtube else {}
    with av.open(str(path), "w", options=options) as out:
        video = out.add_stream("libx265" if youtube else "prores_ks" if hdr else "libx264", rate=FPS)
        ctx = video.codec_context
        ctx.width, ctx.height = W, H
        ctx.pix_fmt = "yuv444p10le" if hdr else "yuv420p"
        ctx.options = {"profile": "4", "vendor": "apl0", "bits_per_mb": "3800"} if hdr else {
            "preset": "veryfast", "crf": "14", "tune": "stillimage"}
        if youtube:
            # Synthetic display target, BT.2020 D65, 0.0001 to 1000 nits.
            # The fully revealed title has the highest peak and average MaxRGB.
            values = rec2020_nits(full).max(axis=2)
            cll, fall = int(np.ceil(values.max())), int(np.ceil(values.mean()))
            params = ":".join([
                "log-level=error", "pools=6", "frame-threads=3", "hdr10=1", "hdr10-opt=1",
                "repeat-headers=1", "colorprim=bt2020", "transfer=smpte2084", "colormatrix=bt2020nc",
                "range=limited", "chromaloc=0", "keyint=120", "no-open-gop=1", "aq-mode=3",
                "master-display=G(8500,39850)B(6550,2300)R(35400,14600)WP(15635,16450)L(10000000,1)",
                f"max-cll={cll},{fall}"])
            ctx.pix_fmt, ctx.codec_tag = "yuv420p10le", "hvc1"
            ctx.options = {"preset": "fast", "crf": "12", "profile": "main10", "x265-params": params}
        ctx.color_primaries, ctx.color_trc, ctx.colorspace = (9, 16, 9) if hdr else (1, 1, 1)
        ctx.color_range = 1
        ctx.thread_count = 8
        audio = out.add_stream("pcm_s24le" if hdr and not youtube else "aac", rate=RATE)
        audio.codec_context.layout = "stereo"
        if youtube or not hdr:
            audio.codec_context.bit_rate = 320000 if youtube else 256000
        for index, pic in enumerate(animate(base, full, rows, hdr, end)):
            frame = av.VideoFrame(W, H, "yuv444p10le" if hdr else "yuv444p")
            for p, values in zip(frame.planes, pic):
                p.update(values)
            if youtube:
                frame.color_primaries, frame.color_trc, frame.colorspace, frame.color_range = 9, 16, 9, 1
                frame = frame.reformat(format=ctx.pix_fmt, threads=4)
            frame.pts = index
            frame.time_base = Fraction(1, FPS)
            frame.color_primaries, frame.color_trc, frame.colorspace = ctx.color_primaries, ctx.color_trc, ctx.colorspace
            frame.color_range = 1
            out.mux(video.encode(frame))
            i = index*RATE//FPS
            samples = track[i:i+RATE//FPS]
            a = av.AudioFrame.from_ndarray(np.stack((samples, samples)), format="fltp", layout="stereo")
            a.sample_rate, a.pts, a.time_base = RATE, i, Fraction(1, RATE)
            out.mux(audio.encode(a))
            if index % 120 == 0:
                print(path.name, index, "of", len(track)*FPS//RATE, flush=True)
        out.mux(video.encode())
        out.mux(audio.encode())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path)
    parser.add_argument("--end", action="store_true")
    parser.add_argument("--youtube", action="store_true", help="Render an HEVC Main 10 upload copy only")
    parser.add_argument("--pak", type=Path, default=ROOT.parent / "qvr-kit/qbase/id1/pak0.pak")
    parser.add_argument("--still", action="store_true")
    args = parser.parse_args()
    folder = args.out or ROOT / "out" / "embers"
    stem = "EndScreen_extended" if args.end else "Flatscreen"
    folder.mkdir(exist_ok=True, parents=True)
    base, full, rows = design(args.end)
    poster = full.copy()
    yy, xx, rgb = Embers(base, full, args.end).sample(350 if args.end else 510, base)
    poster[yy, xx] = rgb
    still(poster, folder / f"{stem}.png")
    if not args.still:
        track = soundtrack(args.pak, args.end)
        if args.youtube:
            render(folder / f"{stem}_YouTube_HDR10.mp4", base, full, rows, track, True, args.end, True)
        else:
            render(folder / f"{stem}_preview.mp4", base, full, rows, track, False, args.end)
            render(folder / f"{stem}_HDR.mov", base, full, rows, track, True, args.end)
