"""Render the v3 title to straight-alpha Rec.2100 PQ ProRes 4444 for Resolve.
Run with py -3.13 Misc/trailer/overlay/hdr.py [--badge <PNG>] [--shade]
The optional shade is a separate, synchronized layer for V2 under the title.
"""
import argparse
from fractions import Fraction
from pathlib import Path
import av
import numpy as np
from preview import ART, FPS, LENGTH, ROOT, Overlay, strength_at

WHITE = 300.0  # nits, matching the flatscreen recording preset


def pq_yuv(rgb):
    # Display RGB (Rec.709, 2.2 display gamma) to 10-bit limited BT.2020 NCL.
    linear = (rgb.astype(np.float32)/255)**2.2 * (WHITE/10000)
    wide = linear @ np.array([[.627404,.069097,.016391],
                              [.329283,.919540,.088013],
                              [.043313,.011363,.895596]],'f')
    p = wide**(2610/16384)
    r,g,b = np.moveaxis(((3424/4096 + (2413/128)*p)/(1 + (2392/128)*p))**(2523/32),-1,0)
    y = .2627*r + .678*g + .0593*b
    return np.rint(np.stack([64+876*y,512+448*(b-y)/.9407,512+448*(r-y)/.7373])).astype('<u2')


def table():
    # The artwork is 8-bit RGB. Precompute every input colour once and
    # keep the opacity independent of both PQ and legal video range.
    lut = np.empty((3,1<<24),'<u2')
    for start in range(0,1<<24,1<<18):
        keys = np.arange(start,start+(1<<18),dtype='<u4')
        lut[:,start:start+len(keys)] = pq_yuv(keys.view('u1').reshape(-1,4)[:,:3])
    return lut


def render(path,fx,shade):
    w,h=fx.size
    if shade:
        codes=pq_yuv(np.array([[6,2,3]]))[:,0]
        color=np.broadcast_to(codes[:,None,None],(3,h,w)).copy()
        a=np.asarray(fx.shade.getchannel('A'))
    else:
        lut=table()
    with av.open(str(path),'w',options={'movflags':'+write_colr'}) as out:
        v=out.add_stream('prores_ks',rate=FPS)
        ctx=v.codec_context
        ctx.width,ctx.height,ctx.pix_fmt=w,h,'yuva444p10le'
        ctx.options={'profile':'4','alpha_bits':'16','vendor':'apl0','bits_per_mb':'3800'}
        ctx.color_primaries,ctx.color_trc,ctx.colorspace,ctx.color_range=9,16,9,1
        ctx.thread_count=8
        for i in range(LENGTH*FPS):
            t=i/FPS
            fade=strength_at(t)
            frame=av.VideoFrame(w,h,'yuva444p10le')
            planes=[np.frombuffer(p,'<u2').reshape(h,-1)[:,:w] for p in frame.planes]
            if shade:
                for dst,src in zip(planes,color):
                    dst[:]=src
                planes[3][:]=np.rint(np.arange(256)*(1023*fade/255)).astype('<u2')[a]
            else:
                for dst,zero in zip(planes,(64,512,512,0)):
                    dst.fill(zero)
                if fade:
                    scene=fx.frame(t,shaded=False)
                    bounds=scene.getbbox()
                    if bounds:
                        l,top,r,b=bounds
                        region=np.s_[top:b,l:r]
                        pixels=np.asarray(scene.crop(bounds)).view('<u4')[...,0]
                        ids=pixels & 0xFFFFFF
                        for dst,values in zip(planes,lut):
                            dst[region]=values[ids]
                        levels=np.rint(np.arange(256)*(1023*fade/255)).astype('<u2')
                        planes[3][region]=levels[pixels>>24]
            frame.pts=i
            frame.time_base=Fraction(1,FPS)
            frame.color_primaries,frame.color_trc,frame.colorspace,frame.color_range=9,16,9,1
            out.mux(v.encode(frame))
            if i%60==0:print(path.name,i,flush=True)
        out.mux(v.encode())
    print(path,flush=True)


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--out',type=Path,default=ROOT/'out/logo-overlay/v3')
    ap.add_argument('--badge',type=Path,default=ART/'moddb-2026/quake-vr-editors-choice-wide.png')
    ap.add_argument('--shade',action='store_true')
    args=ap.parse_args()
    args.out.mkdir(exist_ok=True,parents=True)
    name='QVR-shade-HDR-alpha.mov' if args.shade else 'QVR-logo-HDR-alpha.mov'
    render(args.out/name,Overlay(args.badge,scale=2),args.shade)
