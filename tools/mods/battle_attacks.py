#!/usr/bin/env python3
"""Battle attacks for the "battle-models" mod: the attack motions of the battle scene for map battles.

  battle_attacks.py MOTIONS_DIR [OUT_DIR] --files DISC_FILES [--only KEY,...]

OUT_DIR: MOTIONS_DIR when left out. Without --only: the forms of ATTACKS. Writes OUT_DIR/<key>/bat_att1_<w>.ga (first attack) and bat_att2_<w>.ga (second attack) for every
weapon type w the battle model has, and bat_ready_<w>.ga (the guard between the blows) (names as in battle_stances.py; laguz: "any"). The game
(port/rvl-extra/battlemodels.cpp fe10_bm_motion) plays them in place of atk / mag, a missing file means
the map motion. Changes against the battle scene's motion:
 - the feet stay where they stand: the way over the ground is only shortened (to about a tile) while no
   foot is on it, and the unit ends where it began;
 - riders in the air fly to the enemy for the hit and home again (the battle scene flies past him);
 - the part the game repeats while a spell burns is the battle motion's own loop, or a calm one is made;
 - the second attack starts from the frame of the first one that fits it;
 - sounds and timing events are the map motion's, moved to the battle motion's own hit; the swing trail
   (0x50 / 0x51) and the steps (0x32) are the battle motion's;
 - bows: the scale of _cam_ says when the arrow is in the hand (1) and how far it has flown (2..3, see
   BMW_ArrowFlag in fn_800F7890.cpp); the hit waits for it (FLIGHT).
Pure Python, no packages. Game data: never commit the output.
"""
import argparse
import math
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import battle_retarget as br  # noqa: E402
import battle_stances as st  # noqa: E402
from battle_retarget import gmodel  # noqa: E402

# the forms that attack on the map like in battle (reviews of 2026-12-26: 78 of 117 forms of
# the player's units, 35 of the enemies'; the others keep the map motion)
ATTACKS = frozenset("""
    archer1 archer1_le archer2 archer2_c archer2_le archer3_c archer3_l archer3_le armor3_m barbarian cepheran
    cleric cleric2 d_knight1 d_knight1_j d_knight2 d_knight2_h d_knight2_j d_knight3_h d_knight3_j dragon_d
    dragon_g dragon_k dragon_n dragon_p dragon_r dragon_w dragon_w~ druid erincia_p fighter2 fighter2_b
    fighter2_n fighter3_b fighter3_n knight1_ax knight1_sp knight1_sp_ｆ knight1_sw knight2_ax knight2_ax_k
    knight2_bw knight2_f~ knight2_j~ knight2_o knight2_sp knight2_sw knight2_sw_m knight2_t knight3_f~
    knight3_j~ knight3_k knight3_l knight3_m knight3_o knight3_t lord2 lord3 mage1_f mage1_t mage1_w mage2_f
    mage2_f_c mage2_f_t mage2_t mage2_t_e mage2_t_p mage2_w mage2_w_s mage3_c mage3_e mage3_p mage3_s mage3_t
    mage3_u magef mikaya1 mikaya2 mikaya3 p_knight1 p_knight2 p_knight2_m p_knight2_s p_knight2_t p_knignt3_m
    p_knignt3_s p_knignt3_t priest2 priest2_f priest2_k priest3_f priest3_h priest3_k priest3_l priest3_o sanaki
    soldier1 soldier1~ soldier2 soldier2_bl soldier2_f soldier2_u soldier3_bl soldier3_f soldier3_u sworder1
    sworder1_e sworder2_r sworder2_w thief1 thief2_h thief3_h thief3_v zelgius
""".split())

WEAPONS = ("sw", "sp", "ax", "bw", "ja", "ha", "ms", "kn", "kt", "mg", "rd", "bg")
FORWARD, BACK, SIDE = 8.0, 10.0, 5.0   # map units (a tile is about 10): most the body may leave its place
# units that shall nearly stay where they are: key -> (forward, back) in place of the above (review of 2026-12-26)
STEADY = {"zelgius": (3.0, 2.0), "mage1_f": (3.0, 1.0), "mage1_t": (3.0, 1.0), "mage1_w": (3.0, 1.0)}
# the battle scene's second attack is a long lunge: body and feet go only this share of the way, the body sinks only the
# second share (else it nearly sits, with the feet so close), the legs bend to fit
SHORT = {"zelgius": (0.3, 1.0), "mage1_f": (0.3, 0.45), "mage1_t": (0.3, 0.45), "mage1_w": (0.3, 0.45)}
TRAIL, STEP, ARROW = (0x50, 0x51), 0x32, 0x0E


FLY_BACK, FLY_REACH = 2.5, 11.0   # riders in the air: way back for the swing, farthest the body goes to the enemy
PLANT_UP, PLANT_WAY, LUNGE = 0.6, 0.25, 0.45   # map units: a foot this low and this slow (per frame) stands on the
# ground, unless the body itself is faster than LUNGE (a leap or lunge hides a changed length)
TAIL = 1.6
HOLD, HOLD_WAY = 48, 5.0   # frames of the loop while the spell burns (motions without a loop of their own), clip frames it breathes


def soft(v, limit):
    """v up to 0.8 of the limit, then closer and closer to the limit"""
    a = limit * 0.8
    return v if abs(v) <= a else math.copysign(a + (limit - a) * math.tanh((abs(v) - a) / (limit - a)), v)


def ease(u):
    u = min(1.0, max(0.0, u))
    return u * u * u * (u * (6 * u - 15) + 10)


def anchor(sets):
    for want in (0, 2, 0x12):   # hit, spell, arrow leaves
        for f, ev in sets:
            if any(i == want for i, _ in ev):
                return f, want
    return None, None


FLIGHT = 6   # frames an arrow flies (the map motion hits 3 frames after the shot, its arrow is never seen flying)


def events(own, map_raw, s, e, bow, loop, chain, fly=False):
    """the map motion's events at the times of the battle motion. loop: frames of 3 / 4 (the game repeats
    this part while the spell burns), chain: frame of 5 (the second attack follows from here) or None"""
    mp = st.event_sets(map_raw)
    ma = gmodel.GAnim(map_raw)
    mh, kind = anchor(mp)
    if mh is None:
        return None
    # (projectiles: the battle scene has no hit of its own, the shot is the common moment)
    bh = next((f for want in ([0, 2, 0x12] if kind == 0 else [kind, 0, 2, 0x12]) for f, ev in own if any(i == want for i, _ in ev)), None)
    if bh is None:
        return None
    shot = next((f for f, ev in mp if any(i == 0x12 for i, _ in ev)), None)
    if shot is not None and any(i == 0x12 for _, ev in own for i, _ in ev):
        mh = shot
        bh = next(f for f, ev in own if any(i == 0x12 for i, _ in ev))
    left = bh   # the frame the arrow leaves
    if fly and shot is None:   # riders: the map motion has no shot, only the hit
        bh = min(e - 2, left + FLIGHT)
    new = {}
    for f, ev in mp:
        d = f - mh
        if abs(d) <= 6:
            t = bh + d
        elif d < 0:
            t = bh - 6 + (d + 6) * max(0, bh - 6 - s) / float(max(1, mh - 6 - ma.start_frame))
        else:
            t = bh + 6 + (d - 6) * max(0, e - bh - 6) / float(max(1, ma.end_frame - mh - 6))
        if fly and shot is not None and d > 0:
            t += FLIGHT - 3
        keep = [x for x in ev if x[0] not in TRAIL and x[0] not in (STEP, 3, 4, 5, 6)]
        if keep:
            new.setdefault(int(min(e - 1, max(s, round(t)))), []).extend(keep)
    for f, ev in own:
        keep = [x for x in ev if x[0] in TRAIL and not bow or x[0] == STEP]
        if keep and s <= f < e:
            new.setdefault(f, []).extend((i, 0) for i, _ in keep)
    if fly:   # the blue trail follows the arrow on its way
        new.setdefault(left + 1, []).append((TRAIL[0], 0))
        new.setdefault(min(e - 1, left + FLIGHT), []).append((TRAIL[1], 0))
    has = {i for _, ev in mp for i, _ in ev}
    for i, f in ((3, loop and loop[0]), (4, loop and loop[1]), (5, chain), (6, s)):
        if i in has and f is not None:
            new.setdefault(int(min(e - 1, f)), []).append((i, 0))
    if not bow and not any(i in TRAIL for ev in new.values() for i, _ in ev):
        for f, ev in mp:
            for x in ev:
                if x[0] in TRAIL:
                    new.setdefault(int(min(e - 1, max(s, bh + f - mh))), []).append(x)
    return new


def put_events(out, new):
    node, blk = len(out), len(out) + 12
    head = 8 + 2 * len(new) + (2 if len(new) % 2 else 0)
    body, offs = b"", []
    for f in sorted(new):
        offs.append(head + len(body))
        body += struct.pack(">HBB", f, 0, len(new[f])) + b"".join(struct.pack(">Hh", i, x) for i, x in new[f])
    ev = struct.pack(">HHI", len(new), 0, 0) + b"".join(struct.pack(">H", o) for o in offs)
    out += struct.pack(">III", 5, blk, 0) + ev.ljust(head, b"\0") + body
    while len(out) % 32:
        out.append(0)
    struct.pack_into(">I", out, 0, node)
    out[8] = 1


def own_hit(own, s, e):
    return next((f for want in (0, 2, 0x12) for f, ev in own if any(i == want for i, _ in ev)), (s + e) // 2)


def feet(bs):
    f = [n.index for n in bs.nodes if re.fullmatch(r"_[lr]foot2?_", n.name)]
    return f or [n.index for n in bs.nodes if re.search("ToeBase1?$", n.name)] or [n.index for n in bs.nodes if n.name.endswith("Foot")]


def planted(world, ft, scale, hip):
    """runs [first, last] of frames in which a foot stands still on the ground"""
    p = [[br.pos(w[i]) for i in ft] for w in world]
    low = [min(q[k][1] for q in p) for k in range(len(ft))]
    on = []
    for t in range(len(p)):
        a, b = p[max(0, t - 1)], p[min(len(p) - 1, t + 1)]
        n = float(min(len(p) - 1, t + 1) - max(0, t - 1)) or 1.0
        h = [br.pos(world[i][hip]) for i in (max(0, t - 1), min(len(p) - 1, t + 1))]
        fast = math.hypot(h[1][0] - h[0][0], h[1][2] - h[0][2]) * scale / n > LUNGE
        on.append(not fast and any((p[t][k][1] - low[k]) * scale < PLANT_UP and
                      math.hypot(b[k][0] - a[k][0], b[k][2] - a[k][2]) * scale / n < PLANT_WAY for k in range(len(ft))))
    on[0] = on[-1] = True
    runs = []
    for t, o in enumerate(on):
        if o and runs and runs[-1][1] == t - 1:
            runs[-1][1] = t
        elif o:
            runs.append([t, t])
    return [r for r in runs if r[1] - r[0] >= 2 or r[0] == 0 or r[1] == len(p) - 1]


def spread(poses):
    return lambda a, b: sum(math.dist(x, y) for x, y in zip(poses[a], poses[b])) / len(poses[a])


class Clip:
    """a motion of the battle scene as one value per frame, frames may be left out, repeated or mixed"""

    def __init__(self, raw, bs):
        self.bs, self.an = bs, gmodel.GAnim(raw)
        self.own = st.event_sets(raw)
        s, e = self.an.start_frame, self.an.end_frame
        self.own = [(f - s, ev) for f, ev in self.own if s <= f <= e]
        self.hit = own_hit(self.own, 0, e - s)
        self.n = e - s + 1
        self.fl, self.ch = self.an.channels(s, e)
        for c in self.ch.values():
            for k in (3, 4, 5):
                if k in c:
                    c[k] = br.unwrap(c[k])
        self.worlds()

    def worlds(self):
        self.world = self.bs.clip_worlds(self.fl, self.ch, self.n)

    def at(self, x, t):
        t = min(self.n - 1.0, max(0.0, t))
        a = int(t)
        return x[a] if a + 1 >= self.n else x[a] + (x[a + 1] - x[a]) * (t - a)

    def retime(self, times):
        """frame i shows the old frame times[i]; events go to the first frame that shows them"""
        for c in self.ch.values():
            for k in c:
                c[k] = [self.at(c[k], t) for t in times]
        self.own = [(next(i for i, t in enumerate(times) if t >= f - 1e-6), ev) for f, ev in self.own if f <= max(times)]
        self.n = len(times)
        self.hit = own_hit(self.own, 0, self.n - 1)
        self.worlds()


def shifted(c, shift, top):
    """moves the joints that carry the body (top) by shift[t] over the ground"""
    par = [x.parent for x in c.bs.nodes]
    for i in top:
        ch = c.ch.setdefault(i, {})
        for k in (6, 7, 8):
            if k not in ch:
                ch[k] = [c.bs.nodes[i].local_matrix()[k - 6][3]] * c.n
        c.fl[i] = c.fl.get(i, 0) | 0x20
        for t in range(c.n):
            d = br.mul_v(br.tr(br.rot(c.world[t][par[i]])), shift[t]) if par[i] >= 0 else shift[t]
            for k in range(3):
                ch[6 + k][t] += d[k]
    c.worlds()


def carriers(c, cam):
    par = [x.parent for x in c.bs.nodes]
    move = {i for i, h in c.ch.items() if i != cam and any(max(h[k]) - min(h[k]) > 1e-3 for k in (6, 7, 8) if k in h)}

    def under(i):
        i = par[i]
        while i >= 0:
            if i in move:
                return True
            i = par[i]
        return False
    return [i for i in move if not under(i)]


def quick(a, n):
    """frames a..n-1, TAIL times as fast (the long way home of riders in the air and dragons)"""
    return [a + i * TAIL for i in range(int((n - 1 - a) / TAIL) + 1)] + [float(n - 1)]


def shorten(c, share, sink, top, hip, home):
    """body and feet go only share of the way from the guard, forward and back. A foot that stands still still does,
    the steps get shorter; hip and knee turn so that the feet reach their new places (the foot itself keeps its turn)"""
    name = {x.name: x.index for x in c.bs.nodes}
    legs = [[name[s + n] for n in ("UpLeg", "Leg", "Foot")] for s in ("Left", "Right")]
    old = c.world
    guard = [br.pos(old[0][f])[2] for _, _, f in legs]
    shifted(c, [(0.0, (sink - 1) * min(0.0, br.pos(w[hip])[1] - home[1]), (share - 1) * (br.pos(w[hip])[2] - home[2])) for w in old], top)
    sub = lambda p, q: [x - y for x, y in zip(p, q)]  # noqa: E731
    dot = lambda p, q: sum(x * y for x, y in zip(p, q))  # noqa: E731
    par = [x.parent for x in c.bs.nodes]
    tracks = {i: [[], [], []] for leg in legs for i in leg}
    for w, v in zip(old, c.world):
        for (up, kn, ft), g in zip(legs, guard):
            h, k, f = (br.pos(w[i]) for i in (up, kn, ft))
            h2, f2 = br.pos(v[up]), [f[0], f[1], g + share * (f[2] - g)]
            a, b = math.dist(h, k), math.dist(k, f)
            u, u2 = br.norm(sub(f, h)), br.norm(sub(f2, h2))
            d = min((a + b) * 0.9995, max(abs(a - b) * 1.01, math.dist(h2, f2)))
            out = [x - dot(sub(k, h), u) * y for x, y in zip(sub(k, h), u)]   # the way the knee points
            if math.sqrt(dot(out, out)) < 0.02 * a:
                fw = br.mul_v(br.rot(w[up]), [0.0, 0.0, 1.0])
                out = [x - dot(fw, u) * y for x, y in zip(fw, u)]
            out = br.norm(br.mul_v(br.align(u, u2), out))
            along = (a * a + d * d - b * b) / (2 * d)
            side = math.sqrt(max(0.0, a * a - along * along))
            k2 = [h2[i] + u2[i] * along + out[i] * side for i in range(3)]
            f2 = [h2[i] + u2[i] * d for i in range(3)]
            turn = {up: br.align(sub(k, h), sub(k2, h2)), kn: br.align(sub(f, k), sub(f2, k2)), ft: None}
            above = br.rot(v[par[up]])
            before = up
            for i in (up, kn, ft):
                if i != up:   # the roll joints between two joints of the leg go with the upper one
                    above = br.mul(turn[before], br.rot(w[par[i]]))
                new = br.mul(turn[i], br.rot(w[i])) if turn[i] else br.rot(w[i])
                for x, y in zip(tracks[i], br.track_euler(c.bs.nodes[i], br.mul(br.tr(above), new))):
                    x.append(y)
                before = i
    for i, e in tracks.items():
        c.fl[i] = c.fl.get(i, 0) | 0x10
        for k in range(3):
            c.ch.setdefault(i, {})[3 + k] = br.unwrap(e[k])
    c.worlds()


def attack(raw, map_raw, bs, scale, bow, home, flier, reach, prev=None, fly=False, steady=None, short=None):
    """home: place of the hips in the guard; reach: how far the weapon hand goes at the hit on the map
    (riders in the air); prev: (positions at the end of the first attack) for the second one"""
    c = Clip(raw, bs)
    cam = next((x.index for x in bs.nodes if x.name == "_cam_"), None)
    hip = next(x.index for x in bs.nodes if x.name in ("Hips", "_waist"))
    top = carriers(c, cam)
    if not top:
        return None
    if short:
        shorten(c, *short, top, hip, home)
    if flier:
        c.retime(list(range(c.hit + 20)) + quick(c.hit + 20, c.n))
    mapev = {i for _, ev in st.event_sets(map_raw) for i, _ in ev}
    # the spell burns: the game repeats frames 3..4. The battle motion's own loop fits; without one
    # (dragons) the body breathes to and fro at the calmest place after the hit and goes on from there
    own = {i: f for f, ev in reversed(c.own) for i, _ in ev}
    loop = (own[3], own[4]) if 3 in own and 4 in own and own[4] > own[3] else None
    if 3 in mapev and loop is None:
        pos = [[br.pos(m) for m in w] for w in c.world]
        way = spread(pos)
        a = min(range(c.hit + 2, min(c.n - 8, c.hit + 40)), key=lambda t: way(t, t + 3) + way(t - 2, t))
        c.retime(list(range(a)) + [a + HOLD_WAY * (1 - math.cos(2 * math.pi * i / HOLD)) / 2 for i in range(HOLD)] + quick(a, c.n))
        loop = (a, a + HOLD)
    way = [[(br.pos(w[hip])[k] - home[k]) * scale for k in (0, 2)] for w in c.world]
    shift = [[0.0, 0.0] for _ in range(c.n)]
    if flier:
        # nothing holds a rider in the air to the ground: a little back for the swing, to the enemy for
        # the hit, and home again. (The battle scene flies past the enemy and far away behind.)
        hand = next(x.index for x in bs.nodes if x.name == "_r_hand_")
        arm = max((br.pos(w[hand])[2] - br.pos(w[hip])[2]) * scale for w in c.world[max(0, c.hit - 3):c.hit + 4])
        shot = any(i == 0x12 for _, ev in c.own for i, _ in ev)
        far = 0.0 if shot or reach is None else min(FLY_REACH, max(0.0, reach - arm - home[2] * scale))
        stay = c.hit + 6
        out = min(c.n - 1, stay + 60)
        for t in range(c.n):
            go = ease((t - (c.hit - 26)) / 24.0) if t <= c.hit else 1.0 - ease((t - stay) / float(out - stay))
            back = ease(t / 30.0) * (1.0 - ease((t - (c.hit - 26)) / 24.0))
            shift[t] = [-way[t][0], far * go - FLY_BACK * back - way[t][1]]
    else:
        # the battle motions stand firmly: the body is only moved while no foot is on the ground
        ft = feet(bs)
        runs = planted(c.world, ft, scale, hip)
        spell = not any(i == 0 for _, ev in c.own for i, _ in ev)
        want = []
        for a, b in runs:
            m = [sum(way[t][k] for t in range(a, b + 1)) / (b - a + 1) for k in (0, 1)]
            if a - (3 if steady else 0) <= c.hit <= b:
                m = way[max(a, c.hit)]
            ahead, behind = steady or (FORWARD, BACK)
            want.append([soft(m[0], SIDE) - m[0], soft(m[1], ahead if m[1] > 0 else behind) - m[1]])
        if prev is not None or len(runs) == 1:
            want[0] = [-way[0][0], -way[0][1]] if prev is not None else [0.0, 0.0]
        # (a hit in the last run, a step ahead of the guard: it stays there and walks back below)
        if len(runs) > 1 and (spell or runs[-1][0] > c.hit + (3 if steady else 0) or abs(way[-1][1]) <= 2.5):
            want[-1] = [-way[-1][0], -way[-1][1]]
        for (a, b), w in zip(runs, want):
            for t in range(a, b + 1):
                shift[t] = list(w)
        for (_, a), (b, _), u, w in zip(runs, runs[1:], want, want[1:]):
            v = [math.hypot(way[t][0] - way[t - 1][0], way[t][1] - way[t - 1][1]) ** 3 + 1e-6 for t in range(a + 1, b + 1)]
            for t in range(a + 1, b):   # most of it in the frames in which the body is fastest
                q = sum(v[:t - a]) / sum(v)
                shift[t] = [u[k] + (w[k] - u[k]) * q for k in (0, 1)]
        rest = [-(way[-1][k] + shift[-1][k]) for k in (0, 1)]
        if 0.2 < math.hypot(*rest) <= 2.5:   # a little off at the end: while the feet step most
            p = [[br.pos(w[i]) for i in ft] for w in c.world]
            go = [0.0] + [sorted(math.hypot(x[0] - y[0], x[2] - y[2]) for x, y in zip(p[t], p[t - 1]))[len(ft) // 2] ** 2 for t in range(1, c.n)]
            run, all_ = 0.0, sum(go) or 1.0
            for t in range(c.n):
                run += go[t]
                shift[t] = [shift[t][k] + rest[k] * run / all_ for k in (0, 1)]
    if any(abs(x) > 1e-3 for q in shift for x in q):
        shifted(c, [(q[0] / scale, 0.0, q[1] / scale) for q in shift], top)
    left = [(br.pos(c.world[-1][hip])[k] - home[k]) * scale for k in (0, 2)]
    if math.hypot(*left) > 2.5:
        # it ends a step ahead: back the way it came, twice as fast (feet stand as in the step itself)
        z = [(br.pos(w[hip])[2] - home[2]) * scale for w in c.world]
        r = min(c.n - 14, max(c.hit + 14, (loop[1] if loop else 0) + 2))
        a = max((t for t in range(c.hit) if abs(z[t] - z[r]) < 0.5), default=min(range(c.hit), key=lambda t: abs(z[t] - z[r])))
        old = {i: {k: list(x) for k, x in h.items()} for i, h in c.ch.items()}
        back = [max(0.0, a - 1.6 * i) for i in range(int(a / 1.6) + 2)]
        times = list(range(r)) + [r] * len(back)
        c.retime(times)
        for i, h in c.ch.items():
            for k in h:
                for j, t in enumerate(back):
                    u, x = ease((j + 1) / 14.0), old[i][k]
                    q = x[int(t)] + (x[min(len(x) - 1, int(t) + 1)] - x[int(t)]) * (t - int(t))
                    p = old[i][k][min(len(x) - 1, r + j)]
                    if 3 <= k < 6:
                        q += 360.0 * round((p - q) / 360.0)
                    h[k][r + j] = p + (q - p) * u
        c.own = [(f, ev) for f, ev in c.own if f < r]
        c.worlds()
    pos = [[br.pos(m) for m in w] for w in c.world]
    chain = c.n - 2
    if prev is not None:   # first attack: the frame after the hit that fits the start of the second one best
        gap = [sum(math.dist(x, y) for x, y in zip(q, prev)) / len(prev) * scale for q in pos]
        first = max(c.hit + 3, loop[1] + 1 if loop else 0)
        best = min(gap[first:c.n - 1] or [0])
        chain = next((t for t in range(first, c.n - 1) if gap[t] <= best + 0.05), c.n - 2)
    if cam is not None:
        c.ch.pop(cam, None)
        if bow:
            a = next((f for f, ev in c.own if any(i == ARROW for i, _ in ev)), 0)
            b = next((f for f, ev in c.own if any(i == 0x12 for i, _ in ev)), 0)
            v = [1.0 if a <= t < b else 2.0 + (t - b) / float(FLIGHT - 1) if fly and b <= t < b + FLIGHT else 0.0 for t in range(c.n)]
            c.ch[cam], c.fl[cam] = {k: list(v) for k in range(3)}, 8
    new = events(c.own, map_raw, 0, c.n - 1, bow, loop, chain, fly)
    if new is None:
        return None
    mute = gmodel.GAnim(raw)
    mute.has_events = 0
    out = bytearray(br.write_ga(mute, [(i, c.fl[i], {k: (br.unwrap(x) if 3 <= k < 6 else x) for k, x in h.items()}) for i, h in sorted(c.ch.items())], 0, c.n - 1))
    put_events(out, new)
    return bytes(out)


def map_reach(folder, name, a, bs, scale):
    """how far (map units, from the unit's place) the weapon hand goes at the hit of the map motion"""
    mn = next((x for m in (name, "atk2" if a == "att2" else "atk", "atk") for x in sorted(os.listdir(folder)) if x.rsplit("_", 1)[0] == m), None)
    hand = next((x.index for x in bs.nodes if x.name == "_r_hand_"), None)
    if not mn or hand is None:
        return None
    with open(os.path.join(folder, mn), "rb") as f:
        raw = f.read()
    an = gmodel.GAnim(raw)
    hit, _ = anchor(st.event_sets(raw))
    if hit is None:
        return None
    return max(br.pos(bs.world_matrices(an.sample(t))[hand])[2] * scale for t in range(max(an.start_frame, hit - 3), min(an.end_frame, hit + 3) + 1))


def build(files, motions, out, key, zu, scale):
    folder = key.split("~")[0]
    names = os.listdir(os.path.join(files, "ymu", folder))
    try:
        names += br.open_pack(os.path.join(files, "ymu", folder, "pack.cmp")).names()
    except (OSError, KeyError):
        pass
    bs = st.scene(files, "zu/" + zu)
    scales = st.fixed_scales(os.path.join(motions, key, "wait_1.ga"))
    od, got = os.path.join(out, key), []
    os.makedirs(od, exist_ok=True)
    human = any(x.name == "_r_hand_" for x in bs.nodes)
    paks = [(w, w) for w in WEAPONS] if human else [(w, "any") for w in ("cr", "br")]
    flier = key.startswith(("d_knight", "p_kn", "erincia_p"))
    hip = next(x.index for x in bs.nodes if x.name in ("Hips", "_waist"))
    for w, tag in paks:
        guard, start2 = st.clip(files, zu, w, "pois"), None
        if guard:
            g = gmodel.GAnim(guard)
            home = br.pos(bs.world_matrices(g.sample(g.start_frame))[hip])
        for a, own in (("att1", ("mag", "atk") if w in ("mg", "br") else ("atk", "mag")), ("att2", ("mag2", "atk2") if w in ("mg", "br") else ("atk2", "mag2"))):
            raw = st.clip(files, zu, w, a) or (st.clip(files, zu, w, "att1") if a == "att2" else None)
            mn = next((x for m in own for x in sorted(names) if x.rsplit("_", 1)[0] == m and x.endswith(".ga")), None)
            if not raw or not mn or not guard:
                continue
            map_raw = st.map_clip(files, folder, mn)
            if a == "att1":   # the frame the second attack starts with
                second = st.clip(files, zu, w, "att2")
                g = gmodel.GAnim(second or raw)
                start2 = [br.pos(m) for m in bs.world_matrices(g.sample(g.start_frame))]
            reach = map_reach(os.path.join(motions, key), own[0], a, bs, scale) if flier else None
            data = attack(raw, map_raw, bs, scale, w in ("bw", "bg"), home, flier, reach, start2 if a == "att1" else None, w == "bw", STEADY.get(key), SHORT.get(key) if a == "att2" else None)
            if not data:
                continue
            data = st.cloth_off(key, bs, st.cloth_in(key, bs, data, "bat_" + a), 1 if a == "att2" else 0)
            data = br.sort_tracks(st.with_scales(data, {i: v for i, v in scales.items() if bs.nodes[i].name != "_cam_"}))
            gmodel.GAnim(data)
            with open(os.path.join(od, "bat_%s_%s.ga" % (a, tag)), "wb") as f:
                f.write(data)
            got.append("%s_%s" % (a, w))
        # between the blows, only with an attack of its own
        if guard and "att1_" + w in got:
            with open(os.path.join(od, "bat_ready_%s.ga" % tag), "wb") as f:
                f.write(br.sort_tracks(st.with_scales(st.cloth_off(key, bs, st.cloth_in(key, bs, guard, "bat_ready")), scales)))
            got.append("ready_" + w)
    return got


def plans(motions):
    out = {}
    with open(os.path.join(motions, "units.txt"), encoding="utf-8") as f:
        for ln in f:
            if "=" in ln and not ln.startswith("#"):
                key, rest = ln.rstrip("\n").split("=", 1)
                head = rest.split(";", 1)[0]
                out[key] = (head.split(":", 1)[0], float(re.search(r"\*([\d.]+)", head + "*1.8")[1]))
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("motions")
    ap.add_argument("out", nargs="?")
    ap.add_argument("--files", required=True)
    ap.add_argument("--only", help="comma list of folder keys")
    a = ap.parse_args(argv)
    plan = plans(a.motions)
    for key in a.only.split(",") if a.only else sorted(ATTACKS):
        if key in plan:
            print("%s <- %s: %s" % (key, plan[key][0], " ".join(build(a.files, a.motions, a.out or a.motions, key, *plan[key]))), flush=True)


if __name__ == "__main__":
    main()
