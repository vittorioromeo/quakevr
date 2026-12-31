"""SDR motion proof. Run from repo root with Pillow, numpy and PyAV installed.
    py -3.13 Misc/trailer/overlay/preview.py [--plate <folder of 60fps JPEGs>] [--badge <PNG>]
"""
from pathlib import Path
import argparse

import av
import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageFilter, ImageFont

ROOT = Path(__file__).resolve().parents[3]
ART = ROOT / 'art'
FONT = Path(__file__).resolve().parents[1] / 'titles/fonts/Cinzel-wght.ttf'
W, H, FPS = 1280, 720, 60
LENGTH = 8
TITLE = (2.0, 2.65)
BADGE = (2.75, 3.45)
CREDIT = (3.55, 4.2)
EXIT = (6.7, 7.85)
FX_ORIGIN = (190, 18)
LOGO_ORIGIN = (20, 35)
RESAMPLE = Image.Resampling.LANCZOS


def smooth(a, b, x):
    u = min(1., max(0., (x-a)/(b-a)))
    return u*u*(3-2*u)


def opacity(im, a):
    if a == 1:
        return im
    result = im.copy()
    result.putalpha(im.getchannel('A').point(lambda x: x*a))
    return result


def shadow(im, radius, gain, scale=1):
    # The pad is generous enough for the largest blur used on lettering.
    pad = 32*scale
    result = Image.new("RGBA", (im.width+2*pad, im.height+2*pad))
    alpha = Image.new("L", result.size)
    alpha.paste(im.getchannel("A"), (pad, pad+3*scale))
    soft = alpha.filter(ImageFilter.GaussianBlur(radius*scale)).point(lambda p: gain*p)
    hard = alpha.filter(ImageFilter.GaussianBlur(1.7*scale))
    result.putalpha(ImageChops.screen(soft, hard))
    result.alpha_composite(im, (pad, pad))
    return result


def line(runs, size, weight, tracking, rule=False, scale=1):
    """Tracked Cinzel with a subtle light-to-bronze bevel, rasterized at 4x."""
    s = 4
    font = ImageFont.truetype(FONT, size*s)
    font.set_variation_by_axes([weight])
    mask = Image.new("L", (W*s, size*s*2))
    draw = ImageDraw.Draw(mask)
    x = 10*s
    stops = []
    for label, top, bottom in runs:
        for ch in label:
            draw.text((round(x), size*s), ch, font=font, anchor="ls", fill=255)
            x += font.getlength(ch) + s*tracking
        stops.append((round(x), top, bottom))
    l, t, r, b = mask.getbbox()
    h, w = b-t, r-l
    light = np.linspace(0, 1, h)[:, None]
    pixels = np.zeros((h, w, 3), np.uint8)
    start = 0
    for end, top, bottom in stops:
        pixels[:, start:end-l] = (np.array(top)*(1-light) + np.array(bottom)*light)[:,None,:]
        start = end-l
    im = Image.fromarray(pixels)
    im.putalpha(mask.crop((l, t, r, b)))
    if rule:
        margin = 139*s
        marked = Image.new('RGBA', (w+2*margin, h))
        marked.alpha_composite(im, (margin, 0))
        left = Image.new("RGBA", (margin, h))
        d = ImageDraw.Draw(left)
        mid = h//2
        d.polygon([(0,mid),(101*s,mid-3),(101*s,mid+3)], fill='#b24630')
        d.polygon([(105*s,mid),(110*s,mid-5*s),(115*s,mid),(110*s,mid+5*s)],fill='#9d2c19')
        d.polygon([(105*s,mid),(110*s,mid-5*s),(115*s,mid)], fill='#f4ac68')
        marked.alpha_composite(left)
        marked.alpha_composite(left.transpose(Image.Transpose.FLIP_LEFT_RIGHT), (margin+w,0))
        im = marked
    return shadow(im.resize((round(im.width*scale/s),round(h*scale/s)), RESAMPLE), 7, 3.8, scale)


def reveal_field(size):
    # A fluid front starts in the Q. Nested noise and fine vertical channels
    # stagger the leading edge without distorting any of the original artwork.
    w, h = size
    y, x = np.indices((h, w), dtype=np.float32)
    rng = np.random.default_rng(2026)

    def noise(sx, sy):
        grid = rng.normal(size=(h//sy+2, w//sx+2)).astype(np.float32)
        return np.asarray(Image.fromarray(grid).resize(size, Image.Resampling.BICUBIC))

    distance = np.hypot((x-250)*.86, (y-146)*1.44)
    front = .36 + distance*.0021 + .00029*(x-250)
    front += .075*noise(38,42) + .043*noise(10,21) + .025*noise(4,9) + .009*noise(1,2)
    front -= .056*np.maximum(0,noise(3,53))
    return np.clip(front, .28, 1.77)


def mask8(a):
    return Image.fromarray(np.clip(a*255, 0, 255).astype('uint8'))


def webp_frames(name):
    with Image.open(ART / name) as im:
        frames = []
        for i in range(im.n_frames):
            im.seek(i)
            frames.append(im.convert('RGBA'))
        return frames, im.info['duration']*.001


def sample(animation, t):
    frames, step = animation
    f = t / step
    i = int(f)
    # Interpolate in premultiplied space to avoid dark fringes on the drops.
    return Image.blend(frames[i % len(frames)],frames[(i+1) % len(frames)],f-i)


def strength_at(t):
    return smooth(.08,.98,t)*(1-smooth(*EXIT,t))


class Overlay:
    def __init__(self, badge, scale=1):
        self.scale = scale
        self.size = (W*scale,H*scale)
        self.logo = Image.open(ART / 'horizontal_banner_1.png').convert('RGBA').resize((860*scale,286*scale), RESAMPLE)
        self.arrival = reveal_field((860,286))
        if scale != 1:
            self.arrival = np.asarray(Image.fromarray(self.arrival).resize(self.logo.size,Image.Resampling.BICUBIC))
        self.alpha = self.logo.getchannel('A')
        self.blood = Image.new('RGB', self.logo.size, '#950006')
        self.edge = Image.new('RGB', self.logo.size, '#ff4220')
        self.backing = Image.new("RGBA", (900*scale, 355*scale))
        blur = Image.new("L", self.backing.size)
        blur.paste(self.alpha, tuple(k*scale for k in LOGO_ORIGIN))
        self.backing.putalpha(ImageChops.offset(blur.filter(ImageFilter.GaussianBlur(14*scale)),0,5*scale))

        # The web glow sits below the lettering. Keep its pulse curve but light
        # the original pixels directly, with a small bloom at the same origin.
        glow, step = webp_frames('qvr-glow.webp')
        levels = np.array([im.getchannel('A').getextrema()[1] for im in glow])
        self.cycle = np.arange(len(levels)+1)*step
        self.levels = np.append(levels, levels[0])/levels.max()
        self.bloom = Image.new("RGBA", blur.size, (226, 4, 0))
        self.bloom.putalpha(blur.filter(ImageFilter.GaussianBlur(10*scale)))
        rgb = self.logo.convert('RGB')
        red, green, _ = rgb.split()
        blood = ImageChops.subtract(red, green).filter(ImageFilter.GaussianBlur(2*scale))
        light = Image.merge('RGB', (blood.point(lambda p: 23 + .66*p),
                                    Image.new('L', rgb.size, 5), Image.new('L', rgb.size, 2)))
        self.lit = ImageChops.screen(rgb, light)
        self.lit.putalpha(self.alpha)
        drops, step = webp_frames('qvr-drips.webp')
        self.drips = ([im.crop((135,130,825,640)).convert('RGBa') for im in drops],step)
        ivory = ((255,249,230), (221,185,151))
        copper = ((255,192,109), (218,81,39))
        self.title = line([('v1.2 ', *copper), ('Flatscreen Release Trailer', *ivory)], 41, 660, 1.25, scale=scale)
        badge = Image.open(badge).convert("RGBA")
        self.badge = shadow(badge.resize((372*scale,round(372*scale*badge.height/badge.width)),RESAMPLE),10,1.3,scale)
        self.credit = line([('by ', *copper), ('Vittorio Romeo', *ivory)], 30, 610, 1.8, rule=True, scale=scale)
        y, x = np.indices(self.size[::-1],dtype=np.float32)
        r2 = ((x/scale-W/2)/534)**2 + ((y/scale-H/2)/520)**2
        self.shade = Image.new('RGBA',self.size,(6,2,3))
        self.shade.putalpha(mask8(.14 + .62*np.exp(-r2)))

    def reveal(self,t,logo):
        age = t - self.arrival
        wet = Image.composite(self.edge, self.blood, mask8(1-np.abs(age-.048)*15))
        im = Image.composite(logo.convert('RGB'), wet, mask8((age-.08)/.31))
        im.putalpha(ImageChops.multiply(self.alpha, mask8(age/.085)))
        return im

    def frame(self, t, shaded=True):
        s = self.scale
        x, y = (k*s for k in FX_ORIGIN)
        scene = self.shade.copy() if shaded else Image.new('RGBA',self.size)
        pulse = float(np.interp(t % self.cycle[-1], self.cycle, self.levels))
        scene.alpha_composite(opacity(self.backing, smooth(.56,1.8,t)), (x,y))
        scene.alpha_composite(opacity(self.bloom, .26*pulse*smooth(1.05,2.1,t)),(x,y))
        if t > 1.56:
            drops = sample(self.drips,t).convert('RGBA')
            if s != 1:
                drops = drops.resize((drops.width*s,drops.height*s),RESAMPLE)
            scene.alpha_composite(opacity(drops,smooth(1.56,2.16,t)),(x+135*s,y+130*s))
        logo = Image.blend(self.logo, self.lit, pulse)
        if t < 2.17:
            logo = self.reveal(t, logo)
        scene.alpha_composite(logo,(x+LOGO_ORIGIN[0]*s,y+LOGO_ORIGIN[1]*s))
        for layer, cy, timing in ((self.title,389,TITLE), (self.badge,501,BADGE), (self.credit,617,CREDIT)):
            fade = smooth(*timing,t)
            if fade:
                scene.alpha_composite(opacity(layer,fade), ((self.size[0]-layer.width)//2,round((cy+7*(1-fade))*s-layer.height/2)))
        return scene

    def composite(self, plate, t):
        strength = strength_at(t)
        if not strength:
            return plate
        soft = plate.filter(ImageFilter.GaussianBlur(2.45*self.scale))
        result = Image.alpha_composite(soft.convert("RGBA"), self.frame(t)).convert("RGB")
        return Image.blend(plate,result,strength) if strength < 1 else result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--plate',type=Path, default=ROOT/'scratch/trailer-proof/quakevr/framedump/logo')
    parser.add_argument('--badge',type=Path, default=ART/'moddb-2026/quake-vr-editors-choice-wide.png')
    parser.add_argument('--out',type=Path, default=ROOT/'out/logo-overlay')
    parser.add_argument('--stills',action='store_true')
    args = parser.parse_args()
    args.out.mkdir(exist_ok=True,parents=True)
    fx = Overlay(args.badge)
    files = sorted(args.plate.glob('*.jpg'))
    if len(files) < FPS*LENGTH:
        parser.error(f"Need {FPS*LENGTH} frames in {args.plate}")

    def render(i):
        with Image.open(files[i]) as im:
            plate = im.convert('RGB')
            if plate.size != (W,H):
                plate = plate.resize((W,H), RESAMPLE)
        return fx.composite(plate,i/FPS)

    if args.stills:
        for i in (38,66,100,140,186,233,336,437):
            render(i).save(args.out/f'study-{i}.jpg',quality=95)
        return
    with av.open(str(args.out/'QVR-logo-preview.mp4'),'w',options={'movflags':'+faststart'}) as out:
        video = out.add_stream('libx264',rate=FPS,options={'crf':'14','preset':'veryfast'})
        ctx = video.codec_context
        ctx.width, ctx.height, ctx.pix_fmt = W,H,'yuv420p'
        ctx.colorspace = ctx.color_primaries = ctx.color_trc = ctx.color_range = 1
        for i in range(FPS*LENGTH):
            rgb = render(i)
            if i == 336:
                rgb.save(args.out/'QVR-logo-preview.jpg',quality=96,subsampling=0)
            frame = av.VideoFrame.from_image(rgb).reformat(format='yuv420p',dst_colorspace='ITU709')
            frame.pts = i
            out.mux(video.encode(frame))
        out.mux(video.encode())


if __name__ == '__main__':
    main()
