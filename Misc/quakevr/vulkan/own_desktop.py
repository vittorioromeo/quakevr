#!/usr/bin/env python3
"""own_desktop.py -- a program on a Windows desktop of its own that nobody ever sees: what it opens is shown, minimised, resized and
presented as on any other, and never appears on the author's, nor takes the focus from it. For tests that need a real window.

  run(["bash.exe", ...], env=None, timeout=300) -> (exit code or None after a timeout, all that it printed)
A timeout ends the whole process tree that was started here, and nothing else (a job object)."""
import ctypes
import os
import subprocess
import tempfile
from ctypes import wintypes

NAME = "qvr_tests"


class Startup(ctypes.Structure):
    _fields_ = [("cb", wintypes.DWORD), ("reserved", wintypes.LPWSTR), ("desktop", wintypes.LPWSTR), ("title", wintypes.LPWSTR),
                ("x", wintypes.DWORD), ("y", wintypes.DWORD), ("w", wintypes.DWORD), ("h", wintypes.DWORD), ("cx", wintypes.DWORD), ("cy", wintypes.DWORD),
                ("fill", wintypes.DWORD), ("flags", wintypes.DWORD), ("show", wintypes.WORD), ("cb2", wintypes.WORD), ("reserved2", ctypes.c_void_p),
                ("stdin", wintypes.HANDLE), ("stdout", wintypes.HANDLE), ("stderr", wintypes.HANDLE)]


class Process(ctypes.Structure):
    _fields_ = [("process", wintypes.HANDLE), ("thread", wintypes.HANDLE), ("pid", wintypes.DWORD), ("tid", wintypes.DWORD)]


def run(command, env=None, timeout=300, cwd=None):
    import msvcrt
    kernel = ctypes.WinDLL("kernel32", use_last_error=True)
    user = ctypes.WinDLL("user32", use_last_error=True)
    user.CreateDesktopW.restype = wintypes.HANDLE
    user.CreateDesktopW.argtypes = [wintypes.LPCWSTR, wintypes.LPCWSTR, ctypes.c_void_p, wintypes.DWORD, wintypes.DWORD, ctypes.c_void_p]
    user.CloseDesktop.argtypes = [wintypes.HANDLE]
    kernel.CreateJobObjectW.restype = wintypes.HANDLE
    for name in ("AssignProcessToJobObject", "TerminateJobObject", "ResumeThread", "WaitForSingleObject", "GetExitCodeProcess", "CloseHandle"):
        getattr(kernel, name).argtypes = {"AssignProcessToJobObject": [wintypes.HANDLE, wintypes.HANDLE], "TerminateJobObject": [wintypes.HANDLE, wintypes.UINT],
                                          "WaitForSingleObject": [wintypes.HANDLE, wintypes.DWORD],
                                          "GetExitCodeProcess": [wintypes.HANDLE, ctypes.POINTER(wintypes.DWORD)]}.get(name, [wintypes.HANDLE])
    desktop = user.CreateDesktopW(NAME, None, None, 0, 0x10000000, None)  # GENERIC_ALL; the one of that name if it is there
    if not desktop:
        raise ctypes.WinError(ctypes.get_last_error())
    with tempfile.TemporaryFile() as out:
        handle = msvcrt.get_osfhandle(out.fileno())
        os.set_handle_inheritable(handle, True)
        startup = Startup(cb=ctypes.sizeof(Startup), desktop="winsta0\\" + NAME, flags=0x100, stdout=handle, stderr=handle)  # STARTF_USESTDHANDLES
        block = "".join("%s=%s\0" % kv for kv in sorted((env or os.environ).items(), key=lambda kv: kv[0].upper())) + "\0"
        process, job = Process(), kernel.CreateJobObjectW(None, None)
        line = ctypes.create_unicode_buffer(subprocess.list2cmdline([str(c) for c in command]))
        # CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT | CREATE_NO_WINDOW
        if not kernel.CreateProcessW(None, line, None, None, True, 0x4 | 0x400 | 0x08000000, ctypes.create_unicode_buffer(block), cwd, ctypes.byref(startup), ctypes.byref(process)):
            raise ctypes.WinError(ctypes.get_last_error())
        kernel.AssignProcessToJobObject(job, process.process)
        kernel.ResumeThread(process.thread)
        code = wintypes.DWORD()
        ended = kernel.WaitForSingleObject(process.process, int(timeout * 1000)) == 0
        if ended:
            kernel.GetExitCodeProcess(process.process, ctypes.byref(code))
        else:
            kernel.TerminateJobObject(job, 1)
        for h in (process.thread, process.process, job):
            kernel.CloseHandle(h)
        user.CloseDesktop(desktop)
        out.seek(0)
        return (code.value if ended else None), out.read().decode("utf-8", "replace")
