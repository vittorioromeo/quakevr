# d3dfail_capture.py <exe path> <out prefix> <seconds> -- watches the game's visible window (the process whose image is
# <exe path>) and captures what DWM shows of it every 0.5 s: PrintWindow(PW_RENDERFULLCONTENT) (a frozen window
# repeats one hash; d3dfail 2026-12-04: the window that held a flip swapchain did, after the D3D12 present failed).
# Logs per capture a hash and the mean absolute difference from the previous capture; saves <out prefix>_<n>.png every
# 4th capture; follows the window when it is replaced (VID_ReplaceWindow). Ends after <seconds> from the window's
# appearance, or 3 s without a window. Run beside run.sh -Visible -RealTime (wall-clock captures of a real display).
# (The screen-grab mode is off: a window behind others captured the desktop instead.)
import ctypes, ctypes.wintypes as W, sys, time, hashlib
import numpy as np
from PIL import Image

exe, prefix, seconds = sys.argv[1].replace('/', '\\').lower(), sys.argv[2], float(sys.argv[3])
u32, g32, k32 = ctypes.windll.user32, ctypes.windll.gdi32, ctypes.windll.kernel32
u32.SetProcessDPIAware()

def proc_path(pid):
    h = k32.OpenProcess(0x1000, False, pid)
    if not h:
        return ''
    buf = ctypes.create_unicode_buffer(1024)
    n = W.DWORD(1024)
    k32.QueryFullProcessImageNameW(h, 0, buf, ctypes.byref(n))
    k32.CloseHandle(h)
    return buf.value.lower()

def find():
    found = []
    PROC = ctypes.WINFUNCTYPE(W.BOOL, W.HWND, W.LPARAM)
    def cb(hwnd, _):
        if u32.IsWindowVisible(hwnd):
            pid = W.DWORD()
            u32.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
            if proc_path(pid.value) == exe:
                r = W.RECT()
                u32.GetClientRect(hwnd, ctypes.byref(r))
                if r.right > 100:
                    found.append(hwnd)
        return True
    u32.EnumWindows(PROC(cb), 0)
    return found[0] if found else None

class BMI(ctypes.Structure):
    _fields_ = [('biSize', W.DWORD), ('biWidth', W.LONG), ('biHeight', W.LONG), ('biPlanes', W.WORD),
                ('biBitCount', W.WORD), ('biCompression', W.DWORD), ('biSizeImage', W.DWORD),
                ('biXPelsPerMeter', W.LONG), ('biYPelsPerMeter', W.LONG), ('biClrUsed', W.DWORD),
                ('biClrImportant', W.DWORD), ('pad', W.DWORD * 4)]

def grab(hwnd, screen):
    r = W.RECT()
    if screen:
        u32.GetClientRect(hwnd, ctypes.byref(r))
        pt = W.POINT(0, 0)
        u32.ClientToScreen(hwnd, ctypes.byref(pt))
        x, y, w, h = pt.x, pt.y, r.right, r.bottom
    else:
        u32.GetWindowRect(hwnd, ctypes.byref(r))
        x, y, w, h = 0, 0, r.right - r.left, r.bottom - r.top
    if w <= 0 or h <= 0:
        return None
    sdc = u32.GetDC(0)
    mdc = g32.CreateCompatibleDC(sdc)
    bmp = g32.CreateCompatibleBitmap(sdc, w, h)
    g32.SelectObject(mdc, bmp)
    if screen:
        g32.BitBlt(mdc, 0, 0, w, h, sdc, x, y, 0x00CC0020)
    else:
        u32.PrintWindow(hwnd, mdc, 2)
    bmi = BMI()
    bmi.biSize, bmi.biWidth, bmi.biHeight, bmi.biPlanes, bmi.biBitCount = 40, w, -h, 1, 32
    buf = ctypes.create_string_buffer(w * h * 4)
    g32.GetDIBits(mdc, bmp, 0, h, buf, ctypes.byref(bmi), 0)
    g32.DeleteObject(bmp); g32.DeleteDC(mdc); u32.ReleaseDC(0, sdc)
    return np.frombuffer(buf.raw, np.uint8).reshape(h, w, 4)[:, :, 2::-1]

t0 = time.time()
hwnd = None
while not hwnd and time.time() - t0 < 90:
    hwnd = find()
    time.sleep(0.2)
if not hwnd:
    print('capture: no window'); sys.exit(1)
pass  # (no topmost: the screen grab showed his desktop; PrintWindow only)
start = time.time()
prev = {True: None, False: None}
n = 0
lost = None
while time.time() - start < seconds:
    if not u32.IsWindow(hwnd) or not u32.IsWindowVisible(hwnd):
        nh = find()
        if nh and nh != hwnd:
            print('capture: the window replaced (%x -> %x)' % (hwnd or 0, nh), flush=True)
            hwnd = nh
            pass
            lost = None
        else:
            lost = lost or time.time()
            if time.time() - lost > 3:
                break
            time.sleep(0.1)
            continue
    line = 't=%5.1f' % (time.time() - start)
    for screen in (False,):
        a = grab(hwnd, screen)
        if a is None:
            break
        d = -1.0 if prev[screen] is None or prev[screen].shape != a.shape else float(np.abs(a.astype(np.int16) - prev[screen]).mean())
        prev[screen] = a.astype(np.int16)
        line += '  %s %s mean=%5.1f diff=%6.2f' % ('screen' if screen else 'pw', hashlib.md5(a.tobytes()).hexdigest()[:8], a.mean(), d)
        if n % 4 == 0 and not screen:
            Image.fromarray(np.ascontiguousarray(a)).save('%s_%02d.png' % (prefix, n))
    print(line, flush=True)
    n += 1
    time.sleep(0.5)
print('capture: done (%d)' % n)
