#!/usr/bin/env python3
"""Scripted Dolphin for the state oracle on Windows (docs/port/ORACLE.md).

usage: dolphin_win.py --dolphin Dolphin.exe --game GAME.iso --save DATA_DIR --work DIR SCRIPT

Starts the original game in an own Dolphin user directory (DIR/user, made by this script: the
person's own Dolphin profile and saves are never touched), with FE10_US.dat and banner.bin copied
from DATA_DIR. The Wii Remote is a DSU (cemuhook) pad served by this script, and the game memory is
read and written straight in the Dolphin process, so there is no debugger stop and no click.
The window is put outside the desktop. Windows only, Python stdlib only.

Script, one command per line ('#' comments; @W@ = the work directory):
  wait SEC                    idle
  press MASK [MS] [AFTER_MS]  hold MASK (masks of the port bot: 0x1 down, 0x2 up, 0x4 right, 0x8 left,
                              0x10 plus, 0x100 OK, 0x200 back, 0x800 A) for MS (60: longer ones repeat in menus), then idle (500)
  side S [TIMEOUT] [MASK PERIOD]   until the phase side (gamestate +0x11) was S for 1.5 s, pressing
                              MASK every PERIOD seconds meanwhile
  load C [TIMEOUT]            from the title screen: plus and OK in turn (Start Chapter, the file under the
                              cursor = the one used last) until chapter C is loaded
  chapter C [TIMEOUT] [MASK PERIOD]  until the chapter id is C
  turn N [TIMEOUT] [MASK PERIOD]   until the turn is N and the side is 0 (player)
  need [TIMEOUT] [MASK PERIOD]   until a player unit stands on the map in the player phase (bot: need 0)
  fight [TIMEOUT] [SKIP]      as need, with plus and OK in turn: battle preparations (plus = Fight, OK = yes) and the
                              scenes around them. SKIP: unit flags that do not count as on the map (0x84010;
                              0x4010 for chapters without preparations, whose units keep 0x80000)
  ready [TIMEOUT]             until the map cursor answers the d-pad, as the bot command: OK in between (the conversations
                              at the start of a turn), the cursor goes back to its tile
  endturn [TIMEOUT]           back out of any menu, then map menu, End, yes, until the phase side changes
  act U X Y DOWNS TARGET [CANTO] [via=RLDU]   unit U goes to X,Y and takes menu entry DOWNS; TARGET: the unit it attacks (0: the entry was
                              Wait); CANTO: entry of Wait in the menu after the attack (units that may move again). The values
                              come from the port's bot log, "did ..." (bot command army). via: cursor steps (right, left,
                              down, up; O: OK, !: back) taken first, to repeat the port's cursor exactly
  try U via=...               select unit U, take the steps of via (end it with !!!), no action
  settle [SEC] [TIMEOUT]      until the unit records, the phase and the turn did not change for SEC (4)
  rngset A B C                set the random state, as the bot command
  write ADDR HEX              write bytes (code: only before the JIT compiled it)
  writep PTR OFF HEX          the same at offset OFF of the object whose address is stored at PTR
  info                        print chapter, side, turn, cursor, random state
  dump PREFIX                 PREFIX.mem1.raw and PREFIX.mem2.raw (process suspended meanwhile)
  shot PATH.bmp               screenshot of the render window
  turbo 1|0                   no speed limit (menus need the normal speed: they ignore presses that come too early)
  quit                        close Dolphin (also at the end of the script)
"""
import argparse
import ctypes as C
import ctypes.wintypes as W
import os
import shutil
import socket
import struct
import subprocess
import sys
import threading
import time
import zlib

k32 = C.WinDLL('kernel32', use_last_error=True)
u32 = C.WinDLL('user32', use_last_error=True)
gdi = C.WinDLL('gdi32', use_last_error=True)
ntdll = C.WinDLL('ntdll')
for f, r, a in (
        (k32.OpenProcess, W.HANDLE, (W.DWORD, W.BOOL, W.DWORD)),
        (k32.ReadProcessMemory, W.BOOL, (W.HANDLE, C.c_void_p, C.c_void_p, C.c_size_t, C.c_void_p)),
        (k32.WriteProcessMemory, W.BOOL, (W.HANDLE, C.c_void_p, C.c_void_p, C.c_size_t, C.c_void_p)),
        (k32.VirtualQueryEx, C.c_size_t, (W.HANDLE, C.c_void_p, C.c_void_p, C.c_size_t)),
        (ntdll.NtSuspendProcess, C.c_long, (W.HANDLE,)),
        (ntdll.NtResumeProcess, C.c_long, (W.HANDLE,)),
        (u32.GetWindowThreadProcessId, W.DWORD, (W.HWND, C.POINTER(W.DWORD))),
        (u32.SetWindowPos, W.BOOL, (W.HWND, W.HWND, C.c_int, C.c_int, C.c_int, C.c_int, W.UINT)),
        (u32.GetDC, W.HDC, (W.HWND,)), (u32.ReleaseDC, C.c_int, (W.HWND, W.HDC)),
        (u32.PrintWindow, W.BOOL, (W.HWND, W.HDC, W.UINT)),
        (gdi.CreateCompatibleDC, W.HDC, (W.HDC,)),
        (gdi.CreateCompatibleBitmap, W.HBITMAP, (W.HDC, C.c_int, C.c_int)),
        (gdi.SelectObject, W.HGDIOBJ, (W.HDC, W.HGDIOBJ)), (gdi.DeleteObject, W.BOOL, (W.HGDIOBJ,)),
        (gdi.DeleteDC, W.BOOL, (W.HDC,)),
        (gdi.GetDIBits, C.c_int, (W.HDC, W.HBITMAP, W.UINT, W.UINT, C.c_void_p, C.c_void_p, W.UINT))):
    f.restype, f.argtypes = r, a


class MBI(C.Structure):
    _fields_ = [('base', C.c_uint64), ('abase', C.c_uint64), ('aprot', W.DWORD), ('part', W.DWORD),
                ('size', C.c_uint64), ('state', W.DWORD), ('prot', W.DWORD), ('type', W.DWORD), ('pad', W.DWORD)]


GAMESTATE, UNITS, RNG = 0x803CAB38, 0x804CB810, 0x804CB5D0
TITLE_PATH = ('Wii', 'title', '00010000', '52464545', 'data')


class Pad(threading.Thread):
    """DSU server with one pad. Dolphin's WiimoteNew.ini below maps its buttons to the remote."""
    # mask -> (byte of the pad data, bit)
    BITS = {0x1: (0, 7), 0x2: (0, 5), 0x4: (0, 6), 0x8: (0, 4),          # d-pad left, right, down, up
            0x10: (0, 3), 0x1000: (0, 0),                                # options = plus, share = minus
            0x200: (1, 6), 0x100: (1, 5), 0x800: (1, 7), 0x400: (1, 4)}  # cross 1, circle 2, square A, triangle B

    def __init__(self):
        super().__init__(daemon=True)
        self.s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.s.bind(('127.0.0.1', 0))
        self.port = self.s.getsockname()[1]
        self.s.settimeout(0.008)
        self.mask, self.turbo, self.client, self.n = 0, False, None, 0

    def send(self, kind, body, to):
        p = struct.pack('<I', kind) + body
        h = b'DSUS' + struct.pack('<HH', 1001, len(p))
        crc = zlib.crc32(h + bytes(4) + struct.pack('<I', 0x46453130) + p)
        try:
            self.s.sendto(h + struct.pack('<II', crc, 0x46453130) + p, to)
        except OSError:
            pass

    @staticmethod
    def info(slot):
        on = slot == 0
        return struct.pack('<BBBB6sB', slot, 2 if on else 0, 2 if on else 0, 1 if on else 0,
                           b'\x02FE10\x01' if on else bytes(6), 5 if on else 0)

    def run(self):
        last = 0
        while True:
            try:
                d, a = self.s.recvfrom(256)
                if d[:4] == b'DSUC' and len(d) >= 20:
                    t = struct.unpack_from('<I', d, 16)[0]
                    if t == 0x100000:
                        self.send(t, struct.pack('<HH', 1001, 0), a)
                    elif t == 0x100001:
                        n = struct.unpack_from('<I', d, 20)[0]
                        for s in d[24:24 + min(n, 4)]:
                            self.send(t, self.info(s) + b'\0', a)
                    elif t == 0x100002:
                        self.client = a
            except (socket.timeout, ConnectionResetError):
                pass
            if self.client and time.time() - last > 0.008:
                last = time.time()
                b = [0, 0]
                for m, (i, bit) in self.BITS.items():
                    if self.mask & m:
                        b[i] |= 1 << bit
                if self.turbo:
                    b[1] |= 1 << 3   # R1, see Hotkeys.ini below
                an = bytes(255 if b[0] >> x & 1 else 0 for x in (7, 6, 5, 4)) + \
                    bytes(255 if b[1] >> x & 1 else 0 for x in range(7, -1, -1))
                self.n += 1
                self.send(0x100002, self.info(0) + b'\1' + struct.pack('<IBBBB4B', self.n, b[0], b[1], 0, 0,
                          128, 128, 128, 128) + an + bytes(12) + struct.pack('<Q6f', int(last * 1e6), 0, 0, 1, 0, 0, 0),
                          self.client)


class Dolphin:
    def __init__(self, a):
        self.work = os.path.abspath(a.work)
        user = os.path.join(self.work, 'user')
        cfg = os.path.join(user, 'Config')
        data = os.path.join(user, *TITLE_PATH)
        os.makedirs(cfg, exist_ok=True)
        os.makedirs(data, exist_ok=True)
        for f in ('FE10_US.dat', 'banner.bin'):
            shutil.copyfile(os.path.join(a.save, f), os.path.join(data, f))
        self.pad = Pad()

        def ini(name, text):
            with open(os.path.join(cfg, name), 'w') as f:
                f.write(text)
        ini('Dolphin.ini', f"""[Core]
GFXBackend = {a.video}
EmulationSpeed = {a.speed}
CPUThread = False
SkipIPL = True
EnableCheats = False
WiimoteEnableSpeaker = False
[DSP]
Backend = No Audio Output
[Interface]
ShowActiveTitle = True
ConfirmStop = False
UsePanicHandlers = False
PauseOnFocusLost = False
ShowToolbar = False
[Input]
BackgroundInput = True
[Analytics]
Enabled = False
PermissionAsked = True
[AutoUpdate]
UpdateTrack =
[Display]
Fullscreen = False
RenderToMain = False
RenderWindowXPos = -6000
RenderWindowYPos = 0
RenderWindowWidth = 854
RenderWindowHeight = 480
[General]
HotkeysRequireFocus = False
UseDiscordPresence = False
""")
        ini('GFX.ini', '[Settings]\nInternalResolution = 1\nMSAA = 1\n[Hardware]\nVSync = False\n')
        ini('DSUClient.ini', f'[Server]\nEnabled = True\nEntries = fe10:127.0.0.1:{self.pad.port};\n')
        ini('Hotkeys.ini', '[Hotkeys]\nDevice = DSUClient/0/fe10\n'
            'Emulation Speed/Disable Emulation Speed Limit = R1\n')
        ini('WiimoteNew.ini', """[Wiimote1]
Source = 1
Device = DSUClient/0/fe10
Buttons/A = Square
Buttons/B = Triangle
Buttons/1 = Cross
Buttons/2 = Circle
Buttons/- = Share
Buttons/+ = Options
D-Pad/Up = `Pad N`
D-Pad/Down = `Pad S`
D-Pad/Left = `Pad W`
D-Pad/Right = `Pad E`
Extension = None
[Wiimote2]
Source = 0
[Wiimote3]
Source = 0
[Wiimote4]
Source = 0
[BalanceBoard]
Source = 0
""")
        self.pad.start()
        si = subprocess.STARTUPINFO()
        si.dwFlags, si.wShowWindow = subprocess.STARTF_USESHOWWINDOW, 4   # SW_SHOWNOACTIVATE
        self.p = subprocess.Popen([a.dolphin, '-u', user, '-b', '-e', a.game], startupinfo=si)
        self.h = k32.OpenProcess(0x0400 | 0x0010 | 0x0020 | 0x0008 | 0x0800, False, self.p.pid)
        self.mem1 = self.mem2 = None
        t = time.time()
        while not self.find():
            self.hide()
            if self.p.poll() is not None or time.time() - t > 90:
                raise SystemExit('Dolphin did not start the game')
            time.sleep(0.3)
        self.hide()

    # -- windows ---------------------------------------------------------------------------
    def windows(self):
        out = []

        @C.WINFUNCTYPE(W.BOOL, W.HWND, W.LPARAM)
        def cb(h, _):
            pid = W.DWORD()
            u32.GetWindowThreadProcessId(h, C.byref(pid))
            if pid.value == self.p.pid and u32.IsWindowVisible(h):
                r = W.RECT()
                u32.GetWindowRect(h, C.byref(r))
                out.append((h, r.right - r.left, r.bottom - r.top))
            return True
        u32.EnumWindows(cb, 0)
        return out

    def hide(self):
        for h, _, _ in self.windows():
            u32.SetWindowPos(h, None, -6000, 0, 0, 0, 0x1 | 0x4 | 0x10)   # NOSIZE NOZORDER NOACTIVATE

    def shot(self, path):
        ws = self.windows()
        if not ws:
            return print('shot: no window')
        h, w, hh = max(ws, key=lambda x: x[1] * x[2])
        dc = u32.GetDC(h)
        m = gdi.CreateCompatibleDC(dc)
        b = gdi.CreateCompatibleBitmap(dc, w, hh)
        old = gdi.SelectObject(m, b)
        u32.PrintWindow(h, m, 2)   # PW_RENDERFULLCONTENT
        gdi.SelectObject(m, old)
        head = struct.pack('<IiiHHIIiiII', 40, w, hh, 1, 24, 0, 0, 0, 0, 0, 0)
        n = (w * 3 + 3) // 4 * 4 * hh
        px = C.create_string_buffer(n)
        gdi.GetDIBits(m, b, 0, hh, px, C.create_string_buffer(head, 44), 0)
        gdi.DeleteObject(b)
        gdi.DeleteDC(m)
        u32.ReleaseDC(h, dc)
        with open(path, 'wb') as f:
            f.write(b'BM' + struct.pack('<IHHI', 54 + n, 0, 0, 54) + head + px.raw)

    # -- memory ----------------------------------------------------------------------------
    def rpm(self, a, n):
        b = C.create_string_buffer(n)
        return b.raw if k32.ReadProcessMemory(self.h, a, b, n, None) else None

    def find(self):
        a, m, maps = 0, MBI(), {}
        while k32.VirtualQueryEx(self.h, a, C.byref(m), C.sizeof(m)):
            if m.type == 0x40000 and m.state == 0x1000:      # MEM_MAPPED, committed
                maps[m.base] = m.size
            a = m.base + m.size
        for b, n in maps.items():
            if n == 0x2000000 and maps.get(b + 0x10000000) == 0x4000000 and self.rpm(b, 8) == b'RFEE01\0\x01':
                self.mem1, self.mem2 = b, b + 0x10000000
                return True
        return False

    def host(self, a):
        return self.mem2 + a - 0x90000000 if a >= 0x90000000 else self.mem1 + a - 0x80000000

    def read(self, a, n): return self.rpm(self.host(a), n) or bytes(n)
    def write(self, a, b): return bool(k32.WriteProcessMemory(self.h, self.host(a), b, len(b), None))
    def rd(self, fmt, a): return struct.unpack('>' + fmt, self.read(a, struct.calcsize('>' + fmt)))

    def state(self):
        """(chapter, side, turn)"""
        return self.rd('BBH', GAMESTATE + 0x10)

    def units(self):
        t = self.rd('I', UNITS)[0]
        if not 0x80000000 <= t < 0x94000000:
            return b''
        b = self.read(t, 0x3F0 * 256)
        return zlib.crc32(b''.join(b[i + 0xEC:i + 0x3F0] for i in range(0, len(b), 0x3F0)))

    def deployed(self, skip=0x84010):
        t = self.rd('I', UNITS)[0]
        if self.state()[1] != 0 or not 0x80000000 <= t < 0x94000000:
            return False
        b = self.read(t, 0x3F0 * 255)
        for i in range(0, len(b), 0x3F0):
            person, team = struct.unpack_from('>I4xI', b, i + 0xEC)
            fl = struct.unpack_from('>I', b, i + 0x10C)[0]
            if person and fl & 0x400 and not fl & skip and any(b[i + 0x102:i + 0x104]) and team and self.rd('b', team + 8)[0] == 0:
                return True
        return False

    def unit(self, i): return self.rd('I', UNITS)[0] + (i - 1) * 0x3F0
    def cursor(self): return tuple(int(v) for v in self.rd('2f', GAMESTATE + 0x934))

    def goto(self, x, y, timeout=40, talk=False):
        """map cursor to x,y; talk: OK while it does not move (a conversation after a battle)"""
        t0, moved = time.time(), time.time()
        while time.time() - t0 < timeout:
            cx, cy = at = self.cursor()
            if at == (x, y):
                time.sleep(0.15)
                if self.cursor() == at: return True
                continue
            self.press(4 if cx < x else 8 if cx > x else 1 if cy < y else 2, 50, 0)
            t = time.time()
            while self.cursor() == at and time.time() - t < 0.5: time.sleep(0.01)
            time.sleep(0.06)
            if self.cursor() != at: moved = time.time()
            elif talk and time.time() - moved > 2: self.press(0x100, 60, 600)
        return False

    def aim(self, target):
        """target selection: next entry until the cursor is on the target, if it is in the game's list"""
        n = min(self.rd('I', 0x803E7320)[0], 127)
        ent = [self.rd('bbB', 0x803E7328 + i * 0x24) for i in range(n)]
        if self.cursor() not in [e[:2] for e in ent if e[2] and self.rd('b', self.rd('I', self.unit(e[2]) + 0xF4)[0] + 8)[0] == 1]: return
        for _ in range(n):
            if self.cursor() in [e[:2] for e in ent if e[2] == target] or target not in [e[2] for e in ent]: return
            self.press(4, 60, 400)

    def keys(self, via):
        for k in via:
            if k in 'O!':   # OK on a tile (the unit walks there), back
                self.press(0x100 if k == 'O' else 0x200, 60, 3000 if k == 'O' else 900)
                continue
            cx, cy = self.cursor()
            dx, dy = {'R': (1, 0), 'L': (-1, 0), 'D': (0, 1), 'U': (0, -1)}[k]
            self.goto(cx + dx, cy + dy, timeout=3)   # fails at the edge of the map, as on the port

    def trial(self, u, via):
        """unit u is selected, walks as in via and is put back without acting"""
        if not self.goto(*self.rd('bb', self.unit(u) + 0x102), timeout=90, talk=True): return False
        self.press(0x100, 60, 1000)
        self.keys(via)
        return True

    def act(self, u, x, y, downs, target=0, canto=None, again=2, via=''):
        a = self.unit(u)
        acted = lambda: self.rd('I', a + 0x10C)[0] & 1
        dead = lambda: not self.rd('I', a + 0xEC)[0] or self.rd('b', a + 0x114)[0] <= 0
        if acted() or not self.goto(*self.rd('bb', a + 0x102), timeout=90, talk=True): return False
        self.press(0x100, 60, 1000)
        ux, uy = self.rd('bb', a + 0x102)
        self.keys(via)
        if not self.goto(x, y): return False
        self.press(0x100, 60, 1800 + 200 * (abs(x - ux) + abs(y - uy)) + 800 * (2 - again))   # the unit walks, then the menu opens
        for _ in range(downs): self.press(1, 60, 350)
        if not target:
            self.press(0x100, 60, 700)
            done = self.until(acted, 0.3, 6)
        else:
            was = self.read(RNG, 6)
            for _ in range(4):
                self.aim(target)
                self.press(0x100, 60, 800)
            done = self.until(lambda: self.read(RNG, 6) != was or acted(), 0, 8)   # the battle has been rolled
        if not done:
            if not again: return False
            for _ in range(6): self.press(0x200, 60, 600)   # a lost press: back to the map, once more
            return self.act(u, x, y, downs, target, canto, again - 1, via)
        if not target: return True
        self.pad.turbo = True
        t0 = time.time()
        while time.time() - t0 < 120 and not (acted() or dead()):   # battle, exp, level up
            self.press(0x100, 60, 700)
            if canto is not None and time.time() - t0 > 25:
                self.pad.turbo = False
                time.sleep(0.5)
                for _ in range(canto): self.press(1, 60, 350)
                self.press(0x100, 60, 700)
        self.pad.turbo = False
        time.sleep(1)
        return bool(acted() or dead())

    def dump(self, prefix):
        ntdll.NtSuspendProcess(self.h)
        try:
            for n, a, size in (('mem1', self.mem1, 0x1800000), ('mem2', self.mem2, 0x4000000)):
                with open(f'{prefix}.{n}.raw', 'wb') as f:
                    f.write(self.rpm(a, size))
        finally:
            ntdll.NtResumeProcess(self.h)

    # -- script ----------------------------------------------------------------------------
    def press(self, mask, ms=120, after=500):
        self.pad.mask = mask
        time.sleep(ms / 1000)
        self.pad.mask = 0
        time.sleep(after / 1000)

    def until(self, test, hold, timeout, mask=0, period=2.0):
        t0 = time.time()
        since, last = None, t0
        while time.time() - t0 < timeout:
            if self.p.poll() is not None:
                raise SystemExit('Dolphin ended')
            if test():
                since = since or time.time()
                if time.time() - since >= hold:
                    return True
            else:
                since = None
                if mask and time.time() - last > period:
                    self.press(mask, 60, 0)
                    last = time.time()
            time.sleep(0.05)
        return False

    def run(self, path):
        for ln in open(path):
            p = ln.split('#')[0].replace('@W@', self.work).split()
            if not p:
                continue
            op, x = p[0], p[1:]

            def num(i, d): return int(x[i], 0) if len(x) > i else d
            def sec(i, d): return float(x[i]) if len(x) > i else d
            ok = True
            if op == 'wait': time.sleep(float(x[0]))
            elif op == 'press': self.press(num(0, 0), num(1, 60), num(2, 500))
            elif op == 'side': ok = self.until(lambda: self.state()[1] == num(0, 0), 1.5, sec(1, 120), num(2, 0), sec(3, 2))
            elif op == 'load':   # plus leaves the title screen and its demos (which are chapters too), OK does the menus
                t0, ok = time.time(), False
                while not ok and time.time() - t0 < sec(1, 120):
                    for m in (0x10, 0x100):
                        ok = ok or self.until(lambda: self.state()[0] == num(0, 0), 0.5, 3)
                        if not ok: self.press(m)
            elif op == 'chapter': ok = self.until(lambda: self.state()[0] == num(0, 0), 0.5, sec(1, 120), num(2, 0), sec(3, 2))
            elif op == 'turn': ok = self.until(lambda: self.state()[1:] == (0, num(0, 1)), 1.5, sec(1, 300), num(2, 0), sec(3, 2))
            elif op == 'need': ok = self.until(self.deployed, 1.0, sec(0, 300), num(1, 0), sec(2, 1))
            elif op == 'fight':
                t0, ok = time.time(), False
                while not ok and time.time() - t0 < sec(0, 300):
                    for m in (0x10, 0x100):
                        ok = ok or self.until(lambda: self.deployed(*([num(1, 0)] if len(x) > 1 else [])), 1.0, 2.2)
                        if not ok: self.press(m)
            elif op == 'ready':
                def cur(): return self.rd('2f', GAMESTATE + 0x934)
                t0, ok = time.time(), False
                while not ok and time.time() - t0 < sec(0, 180):
                    if self.state()[1] == 0:
                        at = cur()
                        there, back = (8, 4) if at[0] >= 1 else (4, 8)
                        self.press(there, 60, 600)
                        dx = -1 if there == 8 else 1
                        if cur() == (at[0] + dx, at[1]):   # one tile: the camera of an event moves the cursor too
                            self.press(back, 60, 600)
                            if cur() == at:
                                ok = True
                                break
                    self.press(0x100, 60, 700)
            elif op == 'endturn':
                t0, ok, was = time.time(), False, self.state()
                while not ok and time.time() - t0 < sec(0, 90):
                    for m, after in ((0x200, 500), (0x200, 500), (0x200, 700), (0x800, 1000), (2, 1000), (0x100, 1000), (0x100, 1500)):
                        if self.state() == was: self.press(m, 60, after)
                    ok = self.state() != was
            elif op == 'try': ok = self.trial(int(x[0]), x[1][4:])
            elif op == 'act': ok = self.act(*(int(v) for v in x if v[:4] != 'via='), via=''.join(v[4:] for v in x if v[:4] == 'via='))
            elif op == 'settle':
                last = [None, time.time()]

                def same():
                    v = (self.state(), self.units())
                    if v != last[0]: last[:] = [v, time.time()]
                    return time.time() - last[1] > sec(0, 4)
                ok = self.until(same, 0, sec(1, 120))
            elif op == 'rngset': ok = self.write(RNG, struct.pack('>3H', *(int(v, 0) for v in x[:3])))
            elif op == 'write': ok = self.write(int(x[0], 16), bytes.fromhex(x[1]))
            elif op == 'writep': ok = self.write(self.rd('I', int(x[0], 16))[0] + int(x[1], 0), bytes.fromhex(x[2]))
            elif op == 'turbo': self.pad.turbo = num(0, 1) != 0
            elif op == 'dump': self.dump(x[0])
            elif op == 'shot': self.shot(x[0])
            elif op == 'quit': return
            elif op != 'info': raise SystemExit('unknown command ' + ln)
            c, s, t = self.state()
            print('%-34s %s  chapter %d side %d turn %d cursor %s rng %s' % (
                ' '.join([op] + [os.path.basename(v) for v in x]), 'ok' if ok else 'FAILED', c, s, t,
                '%g,%g' % self.rd('2f', GAMESTATE + 0x934), self.read(RNG, 6).hex()), flush=True)
            if not ok:
                self.shot(os.path.join(self.work, 'failed.bmp'))
                raise SystemExit(1)

    def close(self):
        if self.p.poll() is None:
            for h, _, _ in self.windows():
                u32.PostMessageW(h, 0x10, 0, 0)
            try:
                self.p.wait(15)
            except subprocess.TimeoutExpired:
                self.p.kill()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--dolphin', required=True)
    ap.add_argument('--game', required=True)
    ap.add_argument('--save', required=True, help='folder with FE10_US.dat and banner.bin')
    ap.add_argument('--work', required=True, help='new folder for the Dolphin user directory')
    ap.add_argument('--video', default='D3D11', help='Dolphin backend (D3D11, D3D12, Vulkan, OGL, Null)')
    ap.add_argument('--speed', default='2', help='EmulationSpeed outside turbo, 1 = real time')
    ap.add_argument('script')
    a = ap.parse_args()
    d = Dolphin(a)
    try:
        d.run(a.script)
    finally:
        d.close()


if __name__ == '__main__':
    sys.exit(main())
