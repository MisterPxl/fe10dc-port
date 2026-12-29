#!/usr/bin/env python3
"""Retarget map-unit motions (ymu/<map>/*.ga) onto a battle skeleton (zu/<battle>/skeleton.g).

Mod "battle models on the map" (docs/port/BATTLE_MODELS.md): the port draws a map unit with
its battle model; with these files it plays the map model's own motions (wait, move, select,
map-battle attacks, ...) instead of battle motions.

Method, per frame: sample the map motion, take the model-space rotation of each mapped map
joint relative to its rest rotation and apply that change to the matching battle joint, after
turning the battle rest bone onto the map rest bone direction (the map skeleton rests with the
arms down, the battle skeleton in a T-pose). Battle joints without a partner (spine between,
roll joints, fingers, hair, cloth) keep their rest local transform. The hip position follows
the map body joint, scaled by the ratio of the hip heights. Output: s16-key .ga files with one
key per frame, the map motion's header values and its event blocks (type 5) copied.

  battle_retarget.py OUTDIR [--files DISC] [--units mikaya1=micL:mg,...] [--sheet PNG]

Writes OUTDIR/<map model>/<motion>.ga for every .ga of the map model (loose and in pack.cmp).
The port reads them from <user dir>/mods/battle-models/motions/ (battlemodels.cpp).
Game data: never commit the output.
"""
import argparse
import ctypes
import functools
import math
import os
import re
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "formats"))
import fe10data  # noqa: E402
import gmodel  # noqa: E402
import isbin  # noqa: E402
import pack  # noqa: E402

open_pack = functools.lru_cache(6)(pack.open_file)   # (a model's two packs are asked for several times)

FOOT_SIZE, MOUNT_SIZE, BEAST_SIZE, WYVERN_SIZE, RIDER_SCALE = 1.8, 1.15, 1.15, 0.8, 1.3
DEFAULT_UNITS = "mikaya1=micL:mg,sworder1_e=swoLe:sw,archer1_le=arcLl:bw"
# per-unit corrections from the review of 2026-12-18 (map model folder / units.txt key):
# size = factor on the drawing size, rider = rider scale on the mount (instead of RIDER_SCALE),
# weapon = factor on the battle weapon (units.txt ^f)
REVIEW = {
    "knight1_sp_ｆ": {"size": 1.21, "rider": 1.45},        # Fiona bigger, horse as before (round 6; until then the game never found this folder on Windows)
    "knight3_s": {"size": 1.15}, "knight3_m": {"size": 1.15}, "knight3_t": {"size": 1.15},   # round 3: bigger
    "knight2_f~": {"size": 1.15, "rider": 1.45}, "knight3_f~": {"size": 1.15, "rider": 1.45},   # Fiona a bit bigger
    "knight2_ax_k": {"size": 1.15},                       # Kieran: horse bigger
    "knight2_sw_m": {"size": 1.15},                       # Makalov bigger
    "knight2_t": {"size": 1.15},                          # Titania bigger
    "knight2_o": {"size": 1.08},                          # Oscar a bit bigger
    "armor_2_ta~": {"size": 1.38}, "armor3_t": {"size": 1.32, "cape_follow": [(r"Mant(1|6|11)$", ["manto1", "manto2", "manto3"], 1.0, 1.0, 1.0)]},   # Tauroneo: as big as the map model
    "armor2_ga": {"size": 1.15}, "armor3_g": {"size": 1.25},    # Gatrie: body bigger
    "armor_2hi": {"size": 1.1, "cloth_held": True},   # round 10: the review keeps the round-2 files (runs\bm\gen\keep_bk_r2); this entry is not used for him   # round 7: cape as in round 1, arms from the current tool                           # Black Knight a bit bigger
    # laguz dragons (2026-12-26): as big as the map ones, the wings of the battle model reach much wider
    **{k: {"size": 0.87} for k in ("dragon_d", "dragon_g", "dragon_k", "dragon_n", "dragon_p", "dragon_r", "dragon_w", "dragon_w~")},
    "cleric": {"flip_weapon": True},                      # Mist: sword the other way round
    "soldier1~": {"no_shield": True, "shield_turn": [("x", -65.0), ("y", 15.0), ("z", -15.0)]},   # Aran: straight wrist; round 3: shield upright
    "rafiel": {"wings": "bind", "hide_wings": True, "arm_r_rest": "in_all"}, "rieusion": {"sleeve_rigid": True, "flies": True},   # Rafiel folded, Reyson spread
    # (Lucia, Mia: stand_yaw 45 of the earlier review taken back 2026-12-26: facing as in the original)
    # Danved as Sentinel: battle motions since round 4 (shield over his head: track_euler()), walk clips from the map
    "soldier3_u": {"battle_motions": True, "cloth_held": True},
    "nesara": {"cape_on_back": True},   # Naesala: coat along the back
    "mage2_w_s": {"arm_r_rest": True},   # Soren: right arm relaxed when standing (round 4)
    "thief2_s": {"arm_l_from": "thief3_s"},              # Sothe: left arm like Whisper (round 3)
    "kainegis": {"cloth_bind": True, "cape_follow": [
        ("Cloth1_1", ["M_front1", "M_front2", "M_front_su1", "M_front_su2", "joint2"], 1.0, 1.0, 1.0),
        ("Cloth2_1", ["M_side3", "M_side4", "M_side_su1", "M_side_su2"], 1.0, 1.0, 1.0),
        ("Cloth3_1", ["M_back_su3", "M_back_su4"], 1.0, 1.0, 1.0),
        ("Cloth4_1", ["M_back1", "M_back2", "M_back_su1", "M_back_su2"], 1.0, 1.0, 1.0)]},                    # Caineghis: cape hangs straight (round 3)
    "sanaki": {"cloth_r4": True, "use_r1": True},   # round 7: the review wants these three as in round 1 -> battle_retarget_r1.py
    # Ilyana as Thunder Mage: standing and fighting as in battle, walking as on the map; the cape
    # stays around the shoulders like in the battle stance (bind pose: spread like wings)
    "magef": {"battle_motions": True, "cloth_held": True},
    "thief2_h": {"arm_r_rest": "left", "cape_back": 0.8, "cape_close": 0.0, "cloth_spread": 0.3},   # round 7: cape off the back, no clipping
    "priest3_k": {"cape_back": 0.25},   # round 6: back / shoulder through the cape
    "p_knight2_m": {"weapon_turn": [("x", -90.0)]},   # v055: lance tip down, not through the cape (round 6)   # Heather: right hand off the hair (round 6)
    "d_knight2_j": {"size": 1.1}, "d_knight3_j": {"size": 1.1, "weapon_turn": [("z", 60.0)]},   # v030: axe blade down (round 6)   # Ilyana: arms close to the body (round 6)   # round 6: Black Knight, Sanaki, Caineghis as in round 4
    # 2026-12-26 (picks on the overview page): capes fly behind the unit while walking, like on the map
    # attacks (2026-12-26): the cape stayed under the armour in the lunge, the map model's flies up
    "armor3_m": {"cape_attack": [(r"Mant(1|7|13|19|25)$", ["manto1", "manto2", "manto3"], 1.0, 1.0, 1.0)]},
    "armor3_c": {"cape_attack": [(r"Mant(1|6|11)$", ["manto1", "manto2", "manto3"], 1.0, 1.0, 1.0)]},
    "mage2_t_e": {"cape_follow": [("magMant", ["manto1", "manto2", "manto3"])]},
    "mage3_p": {"cape_follow": [("Mant", ["manto1", "manto2", "manto3"])]},
    "mage3_s": {"cape_follow": [("Coat", ["skirt_b1", "skirt_b2", "skirt_b3"])]},
    "mage2_f_c": {"cape_follow": [("magMant", ["manto1", "manto2", "manto3"])]},
    "mage1_f": {"cape_follow": [(r"([LR]_)?Mantle[15]$", ["manto1", "manto2", "manto3"])], "cape_always": True},   # Fire Mage: his cape lies flat backwards in the bind pose and stood up over his head
    # the enemies' sages: like Calill's, while running the cape hung in front of the legs
    "mage2_f": {"cape_follow": [(r"[RLC]_(._)?Mantle", ["manto1", "manto2", "manto3"])]},
    "mage2_t": {"cape_follow": [(r"[RLC]_(._)?Mantle", ["manto1", "manto2", "manto3"])]},
    "mage2_w": {"cape_follow": [(r"[RLC]_(._)?Mantle", ["manto1", "manto2", "manto3"])]},
    "mage3_c": {"cape_follow": [("magMant", ["manto1", "manto2", "manto3"])]},
    "mage2_f_t": {"cape_follow": [(r"[RLC]_(._)?Mantle", ["manto1", "manto2", "manto3"])]},
    "mage2_t_p": {"cape_follow": [(r"[RLC]_(._)?Mantle", ["manto1", "manto2", "manto3"])]},
    "mage3_u": {"cape_follow": [("Mant|magMant", ["manto1", "manto2", "manto3"])]},
    "mage3_e": {"cape_follow": [("magMant", ["manto1", "manto2", "manto3"])]},
    "mage3_t": {"cape_follow": [("Mant", ["manto1", "manto2", "manto3"])]},
    "nasir": {"cape_back": 0.6, "cape_follow": [("Cape_", ["manto1", "manto2", "manto3"])]},
    "lord3": {"cape_follow": [(r"manto(N1|R1|L1|N6|N7)$", ["manto1", "manto2", "manto3"])]},
    "ena": {"sleeve_rigid": True},
    "fighter2_b": {"weapon": 1.3}, "fighter3_b": {"weapon": 1.3},   # Boyd: axe a bit bigger
}
# wings turned about their own bones too (2026-12-26, review: "Laufanimation Flügel": the bone direction
# alone left the feathers in the wrong plane, the wings cut the air edge-on)
WING_ROLL = os.environ.get("BM_WING_ROLL", "1") != "0"
CLOTH_WORLD = os.environ.get("BM_CLOTH", "world") == "world"
CLOTH_SPREAD = float(os.environ.get("BM_CLOTH_SPREAD", "0.35"))
MOUNT_SKIRT_OUT = float(os.environ.get("BM_MOUNT_SKIRT_OUT", "0.9"))
MOUNT_SKIRT_BACK = float(os.environ.get("BM_MOUNT_SKIRT_BACK", "0.7"))
ARM_DOWN_UPPER = [float(x) for x in os.environ.get("BM_ARM_UP", "0.3,-1,0.05").split(",")]
ARM_DOWN_FORE = [float(x) for x in os.environ.get("BM_ARM_FORE", "0.3,-0.9,0.5").split(",")]
ARM_TWIST = float(os.environ.get("BM_ARM_TWIST", "-90"))
CAPE_CLOSE = float(os.environ.get("BM_CAPE_CLOSE", "0.15"))
CLOTH_BIND = os.environ.get("BM_CLOTH_BIND", "1") != "0"
CLOTH_CLEAR = float(os.environ.get("BM_CLOTH_CLEAR", "6"))     # degrees beyond the legs (walking)
CLOTH_DRAPE = float(os.environ.get("BM_CLOTH_DRAPE", "0.35"))   # riders' capes: down per unit back
DEBUG_CLOTH = os.environ.get("BM_DEBUG_CLOTH")
CLOTH_NAMES = ("mant", "cape", "cover", "skirt", "muf", "nuno", "cloth", "robe", "cloak", "coat",
               "sode", "sleeve")   # round 3: Soren's sleeves hang down
SEAT_FOLLOW = os.environ.get("BM_SEAT_FOLLOW", "1") != "0"
HEAD_NODES = ("_head_", "head") if os.environ.get("BM_HEAD_BIND", "1") != "0" else ()

# map joint -> (battle joint, map child for the bone direction, battle child) ; None child =
# no direction alignment (torso/head: both skeletons upright) or reuse of the parent's.
JOINTS = [
    ("body", "Hips", None, None),
    ("chest", "Spine", None, None),
    ("head", "Neck", None, None),
    ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"),
    ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
    ("hand_l", "LeftHand", "@arm_l", None),
    ("shoulder_r", "RightArm", "arm_r", "RightForeArm"),
    ("arm_r", "RightForeArm", "hand_r", "RightHand"),
    ("hand_r", "RightHand", "@arm_r", None),
    ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"),
    ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
    ("foot_l", "LeftFoot", "@knee_l", None),
    ("thigh_r", "RightUpLeg", "knee_r", "RightLeg"),
    ("knee_r", "RightLeg", "foot_r", "RightFoot"),
    ("foot_r", "RightFoot", "@knee_r", None),
]


# Lucia's and Mia's Swordmaster battle models use other joint names (no joint was mapped before)
WAIST_NAMES = {"_waist": "Hips", "_spine_0": "Spine", "_spine_1": "Spine1", "_chest": "Spine2", "_neck": "Neck"}
for _s, _S in (("_l_", "Left"), ("_r_", "Right")):
    WAIST_NAMES.update({_s + a: _S + b for a, b in (
        ("shoulder", "Shoulder"), ("arm", "Arm"), ("elbow", "ForeArm"), ("arm_roll", "ForeArmRoll"), ("wrist", "Hand"),
        ("leg", "UpLeg"), ("knee", "Leg"), ("leg_roll", "LegRoll"), ("leg_ankle", "Foot"), ("leg_toe", "ToeBase"))})


# ---------------------------------------------------------------- 3x3 rotation helpers
RIGHT_WEAPON_ALIGN = os.environ.get("BM_RIGHT_WEAPON", "1") != "0"


def rot(m):
    """rotation part of a 3x4 matrix, orthonormalised (removes scale)"""
    # written out, like mul: most of the build time is spent in these two. The order of the
    # additions (from 0, as sum() does) decides the last bit of the result: keep it
    (a, b, c, *_), (d, e, f, *_), (g, h, k, *_) = m
    n = math.sqrt(0 + a * a + d * d + g * g) or 1.0
    o = math.sqrt(0 + b * b + e * e + h * h) or 1.0
    p = math.sqrt(0 + c * c + f * f + k * k) or 1.0
    return [[a / n, b / o, c / p], [d / n, e / o, f / p], [g / n, h / o, k / p]]


def mul(a, b):
    (a0, a1, a2), (a3, a4, a5), (a6, a7, a8) = a
    (b0, b1, b2), (b3, b4, b5), (b6, b7, b8) = b
    return [[0 + a0 * b0 + a1 * b3 + a2 * b6, 0 + a0 * b1 + a1 * b4 + a2 * b7, 0 + a0 * b2 + a1 * b5 + a2 * b8],
            [0 + a3 * b0 + a4 * b3 + a5 * b6, 0 + a3 * b1 + a4 * b4 + a5 * b7, 0 + a3 * b2 + a4 * b5 + a5 * b8],
            [0 + a6 * b0 + a7 * b3 + a8 * b6, 0 + a6 * b1 + a7 * b4 + a8 * b7, 0 + a6 * b2 + a7 * b5 + a8 * b8]]


def tr(a):
    return [[a[j][i] for j in range(3)] for i in range(3)]


def norm(v):
    x, y, z = v
    n = math.sqrt(0 + x * x + y * y + z * z) or 1.0
    return [x / n, y / n, z / n]


def align(a, b):
    """rotation taking unit direction a onto b (shortest arc)"""
    a, b = norm(a), norm(b)
    v = [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
    c = 0 + a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
    if c < -0.9999:
        return [[-1, 0, 0], [0, -1, 0], [0, 0, 1]]
    k = 1.0 / (1.0 + c)
    vx = [[0, -v[2], v[1]], [v[2], 0, -v[0]], [-v[1], v[0], 0]]
    vx2 = mul(vx, vx)
    return [[(1 if i == j else 0) + vx[i][j] + k * vx2[i][j] for j in range(3)] for i in range(3)]


def euler_xyz(m):
    """degrees (rx, ry, rz) with m = Rz * Ry * Rx (rotation order 1)"""
    sy = -m[2][0]
    sy = max(-1.0, min(1.0, sy))
    ry = math.asin(sy)
    if abs(sy) < 0.99999:
        rx = math.atan2(m[2][1], m[2][2])
        rz = math.atan2(m[1][0], m[0][0])
    else:
        rx = math.atan2(-m[1][2], m[1][1])
        rz = 0.0
    return [math.degrees(rx), math.degrees(ry), math.degrees(rz)]


def _strip(n):
    """what track_euler puts before and after a turn of battle node n: None or (before, after), either None"""
    st = n.__dict__.get("strip", 0)
    if st == 0:
        f, v = n.flags, n.values
        st = (tr(rot(gmodel.mat_euler(v[9], v[10], v[11], n.rot_order))) if f & 0x40 else None,
              tr(rot(gmodel.mat_euler(v[24], v[25], v[26], n.rot_order))) if f & 0x800 else None)
        st = n.strip = st if f & 0x840 else None
    return st


def track_euler(n, m):
    """rotation track values of battle node n for the local rotation m: the game puts the node's
    joint orient (flag 0x40) and rotate axis (0x800) around the track again"""
    st = _strip(n)
    if st:
        if st[0]:
            m = mul(st[0], m)
        if st[1]:
            m = mul(m, st[1])
    return euler_xyz(m)


def eulers(local, strips):
    """{joint: track_euler}; strips: _strip of every joint"""
    out = {}
    for i, m in local.items():
        st = strips[i]
        if st and st[0]:
            m = mul(st[0], m)
        if st and st[1]:
            m = mul(m, st[1])
        out[i] = euler_xyz(m)
    return out


def turns(pairs, mats, order, rest):
    """the battle joints' turns: pairs [(joint, tr(rot(map rest)), correction, rot(battle rest))], mats: the map
    joints' world matrices, order [(joint, parent)] parents first, rest [rot(local)]
    -> ({joint: world turn}, {mapped joint: turn on its parent})"""
    want, bw, local = {}, {}, {}
    for (bi, m0, c, b0), m in zip(pairs, mats):
        want[bi] = mul(mul(mul(rot(m), m0), c), b0)
    for i, p in order:
        pr = bw[p] if p >= 0 else [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
        if i in want:
            local[i] = mul(tr(pr), want[i])
            bw[i] = want[i]
        else:
            bw[i] = mul(pr, rest[i])
    return bw, local


def turner(pairs, order, rest):
    """turns for these pairs, as a function of the map joints' matrices"""
    if not _turns:
        return lambda mats: turns(pairs, mats, order, rest)
    flat = lambda ms: struct.pack("=%dd" % (9 * len(ms)), *(x for m in ms for r in m for x in r))  # noqa: E731
    a = struct.pack("=%di" % len(pairs), *(p[0] for p in pairs)), flat([m for p in pairs for m in p[1:]])
    b = struct.pack("=%di" % (2 * len(order)), *(x for o in order for x in o)), flat(rest), tuple(range(len(rest)))
    return lambda mats: _turns(*a, mats, *b)


def pos(m):
    return [m[0][3], m[1][3], m[2][3]]


def mul_v(m, v):
    a, b, c = v
    return [0 + r[0] * a + r[1] * b + r[2] * c for r in m]


def bhead_bind(rt, hi):
    """bind world rotation of a head joint relative to the bind heading of its hips"""
    if not hasattr(rt, "_bw0"):
        rt._bw0 = rt.b.world_matrices()
    nodes = rt.b.nodes
    hp = hi
    while hp >= 0 and nodes[hp].name != "Hips":
        hp = nodes[hp].parent
    return mul(tr(yaw_m(rot(rt._bw0[hp]))), rot(rt._bw0[hi]))


def yaw_m(r):
    """rotation about world y by the heading of r (its local +z projected on the ground)"""
    fx, fz = r[0][2], r[2][2]
    a = math.atan2(fx, fz)
    return [[math.cos(a), 0, math.sin(a)], [0, 1, 0], [-math.sin(a), 0, math.cos(a)]]


def euler_to_m(e):
    """inverse of euler_xyz: degrees (rx, ry, rz) -> Rz * Ry * Rx"""
    x, y, z = (math.radians(a) for a in e)
    rx = [[1, 0, 0], [0, math.cos(x), -math.sin(x)], [0, math.sin(x), math.cos(x)]]
    ry = [[math.cos(y), 0, math.sin(y)], [0, 1, 0], [-math.sin(y), 0, math.cos(y)]]
    rz = [[math.cos(z), -math.sin(z), 0], [math.sin(z), math.cos(z), 0], [0, 0, 1]]
    return mul(rz, mul(ry, rx))


# the same in C, where the library is there (tools/formats/mathfast.c)
rot, mul, tr, norm, align, euler_xyz, eulers, pos, mul_v, yaw_m, euler_to_m = (
    gmodel._FAST.get(f.__name__, f) for f in (rot, mul, tr, norm, align, euler_xyz, eulers, pos, mul_v, yaw_m, euler_to_m))
_pivot, _curve, _turns = (gmodel._FAST.get(k) for k in ("pivot", "curve", "turns"))


# ---------------------------------------------------------------- shields
def align2(a1, a2, b1, b2):
    """rotation taking direction a1 onto b1 and, around it, a2 onto b2 (a2/b2 made
    perpendicular to a1/b1)"""
    def frame(u, w):
        u = norm(u)
        d = sum(x * y for x, y in zip(u, w))
        v = norm([w[k] - d * u[k] for k in range(3)])
        t = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]
        return [[u[k], v[k], t[k]] for k in range(3)]   # columns u, v, t
    A, B = frame(a1, a2), frame(b1, b2)
    return mul(B, tr(A))


def _m3(pts, c, a):
    return sum(sum((p[k] - c[k]) * a[k] for k in range(3)) ** 3 for p in pts)


def _plane_normal(pts, top=None):
    """normal of the best plane through pts (smallest principal axis), and the centroid.
    top: points of the same shield held upright (map rest pose, battle bind pose): the long
    axis then points to the shield's top end (world +y there) instead of the pointed end"""
    n = len(pts)
    c = [sum(p[k] for p in pts) / n for k in range(3)]
    C = [[sum((p[i] - c[i]) * (p[j] - c[j]) for p in pts) / n for j in range(3)] for i in range(3)]
    s = C[0][0] + C[1][1] + C[2][2] + 1e-9
    M = [[(s if i == j else 0) - C[i][j] for j in range(3)] for i in range(3)]   # largest = smallest of C
    v = [0.3, 0.5, 0.8]
    for _ in range(200):
        v = norm([sum(M[i][j] * v[j] for j in range(3)) for i in range(3)])
    # long axis (tower shields): largest principal axis, if clearly longer than the width
    a = [0.8, 0.3, 0.5]
    for _ in range(200):
        a = [sum(C[i][j] * a[j] for j in range(3)) for i in range(3)]
        d = sum(x * y for x, y in zip(a, v))
        a = norm([a[k] - d * v[k] for k in range(3)])
    w = norm([v[1] * a[2] - v[2] * a[1], v[2] * a[0] - v[0] * a[2], v[0] * a[1] - v[1] * a[0]])
    var = lambda u: sum(sum((p[k] - c[k]) * u[k] for k in range(3)) ** 2 for p in pts) / n
    long_ = a if var(a) > 1.5 * var(w) else None
    if long_:
        # sign by the shape (third moment along the axis: the pointed end), the same for the
        # map and the battle shield
        if _m3(pts, c, a) < 0:
            long_ = [-x for x in a]
        if TOP_BY_UP and top is not None:
            # 2026-11-28 (1-6 general): the pointed end is the top of a map tower shield
            # but the bottom of the battle one (spikes at the foot) -> upside down. Upright,
            # the top is world +y; the third moment towards it carries the top over to pts
            n = len(top)
            tc = [sum(p[k] for p in top) / n for k in range(3)]
            ty = [p[1] - tc[1] for p in top]
            vy = sum(x * x for x in ty) / n
            vt = sum(sum((p[k] - tc[k]) ** 2 for k in range(3)) for p in top) / n
            if vy > 0.5 * vt:   # clearly upright
                k = 1 if sum(x ** 3 for x in ty) >= 0 else -1
                if (1 if _m3(pts, c, long_) >= 0 else -1) != k:
                    long_ = [-x for x in long_]
    return v, c, long_


TOP_BY_UP = os.environ.get("BM_SHIELD_TOP", "1") != "0"


SHIELD_NAMES = ("tate", "shield", "sheld", "Shield", "pCylinder1")


def _shield_nodes(scene, hand):
    """the shield nodes (tate, shield, ...) with their subtrees, else the nodes under the
    left-hand marker (not weapon markers _xx_)"""
    out, stack = set(), [n.index for n in scene.nodes if n.name in SHIELD_NAMES]
    for n in ([] if stack else scene.nodes):
        if n.name == hand:
            c = n.child
            while c >= 0:
                if not scene.nodes[c].name.startswith("_"):
                    stack.append(c)
                c = scene.nodes[c].next
            break
    while stack:
        i = stack.pop()
        out.add(i)
        c = scene.nodes[i].child
        while c >= 0:
            stack.append(c)
            c = scene.nodes[c].next
    return out


def map_shield(mscene, model, world):
    """(normal, centroid) of the map model's shield in the rest pose, or None. Map models are
    rigid parts: palette meshes, one node per vertex (PNMTXIDX / 3)."""
    nodes = _shield_nodes(mscene, "_l_hand_")
    if not nodes:
        return None
    pts = []
    for mesh in model.meshes:
        for tri in mesh.triangles():
            for v in tri:
                nd = mesh.palette[v.get("pnmtx", 0) // 3] if mesh.palette else mesh.node
                if nd in nodes and not mesh.uses_envelope:
                    pts.append(gmodel.mat_apply(world[nd], model.positions[v["pos"]]))
    return _plane_normal(pts, top=pts) if len(pts) >= 12 else None


WEAPON_NODES = ("_sw_", "_kn_", "_ja_", "_sp_", "_ax_")


def map_weapon(mscene, model, world):
    """tip direction (world, rest pose) of the map model's right-hand weapon, or None: the
    longest subtree under _r_hand_ (lance/sword/axe meshes _ja_, _sw_, _ax_; not pouches);
    long axis = largest extent, tip = the end farther from the hand (xwp: lance 8.1 vs 6.9).
    Knives are short (2026-12-08, Sothe held his reverse-grip knife like a sword: his
    _sw_ is 3.9 long, tip -z): named weapon nodes count from 2.0, other subtrees from 6.0"""
    rh = next((n for n in mscene.nodes if n.name == "_r_hand_"), None)
    if rh is None:
        return None
    hp = pos(world[rh.index])
    best = None
    c = rh.child
    while c >= 0:
        sub, st = set(), [c]
        while st:
            i = st.pop()
            sub.add(i)
            k = mscene.nodes[i].child
            while k >= 0:
                st.append(k)
                k = mscene.nodes[k].next
        pts = []
        for mesh in model.meshes:
            for tri in mesh.triangles():
                for v in tri:
                    nd = mesh.palette[v.get("pnmtx", 0) // 3] if mesh.palette else mesh.node
                    if nd in sub and not mesh.uses_envelope:
                        pts.append(gmodel.mat_apply(world[nd], model.positions[v["pos"]]))
        if pts:
            mn = [min(p[k] for p in pts) for k in range(3)]
            mx = [max(p[k] for p in pts) for k in range(3)]
            ax = max(range(3), key=lambda k: mx[k] - mn[k])
            ext = mx[ax] - mn[ax]
            name = mscene.nodes[c].name
            ok = ext > (2.0 if name in WEAPON_NODES else 6.0)
            if ok and (best is None or ext > best[0]):
                d = [0.0, 0.0, 0.0]
                d[ax] = 1.0 if mx[ax] - hp[ax] >= hp[ax] - mn[ax] else -1.0
                best = (ext, d)
        c = mscene.nodes[c].next
    return best[1] if best else None


def battle_shield(bscene, model, base=None):
    """(normal, centroid) of the battle model's shield in the skeleton's rest pose (envelope
    vertices whose strongest bone is a shield node), or None. base: the battle idle; the
    retargeted motions hold the shield joints (not mapped, not on a mapped chain) at its first
    frame, which turns the shield against the hand compared to the bind pose: those joints and
    the ones between the hand and the shield take that frame here too"""
    nodes = _shield_nodes(bscene, "_l_hand_")
    if not nodes or not model.envelope:
        return None
    pose = {}
    if base is not None:
        b0 = base.sample(base.start_frame)
        chain = set(nodes)
        for i in list(nodes):
            p = bscene.nodes[i].parent
            while p >= 0 and bscene.nodes[p].name != "LeftHand":
                chain.add(p)
                p = bscene.nodes[p].parent
        pose = {i: b0[i] for i in chain if i in b0}
    sel = [s for s, v in model.envelope.vertices.items() if max(v["influences"], key=lambda t: t[1])[0] in nodes]
    posed = model.envelope.skinned(bscene, pose)
    pts = [posed[s][0] for s in sel]
    bind = model.envelope.skinned(bscene, {}) if pose else posed
    return _plane_normal(pts, top=[bind[s][0] for s in sel]) if len(pts) >= 12 else None


# ---------------------------------------------------------------- joint positions
class MapWorld:
    """map_world's matrices, each worked out when it is asked for (gmodel.World)"""
    __slots__ = "W", "nodes", "out"

    def __init__(self, scene, pose):
        self.W, self.nodes, self.out = scene.world(pose), scene.nodes, [None] * len(scene.nodes)

    def __getitem__(self, i):
        m = self.out[i]
        if m is None:
            m, n = self.W[i], self.nodes[i]
            if n.flags & 0x80 and _pivot:
                m = _pivot(m, n.values)
            elif n.flags & 0x80:
                a, b, c = n.values[12:15]
                m = [[r[0], r[1], r[2], 0 + r[0] * a + r[1] * b + r[2] * c + r[3]] for r in m]
            self.out[i] = m
        return m

    def __len__(self):
        return len(self.out)

    def __iter__(self):
        return (self[i] for i in range(len(self.out)))


def map_world(scene, pose=None):
    """world matrices of a map skeleton with the translation column = the joint position.
    Rigid-part skeletons (generals, soldiers: node flags 0x180, rotate/scale pivots) keep every
    translation 0 and place each joint at its rotate pivot (channels 12..14, Maya style), so
    the joint sits at W * pivot, not at W's origin (all at the origin = no bone directions:
    the retargeted arms stayed in the battle T-pose). Rotations are unchanged."""
    return MapWorld(scene, pose)


def structural_names(scene, W, have):
    """joints the names don't give (soldiers: arml4 > arml2 > arml3 for both arms, legl1..4;
    marshals: hidari_ude3/5 > hidari_ude4 > hidarite2), found from the hand and sole markers:
    _l_hand_ / _r_hand_ hang on hand < arm < shoulder < chest, _s1_ / _s2_ on the foot, the
    legs meet at the body (hips). Returns the keys missing in `have`, and body/chest when
    `have` has no chest (generals: hip > body > shoulders, their "body" is the chest)."""
    first = {}
    for n in scene.nodes:
        first.setdefault(n.name, n.index)
    par = lambda i: scene.nodes[i].parent
    out = {}
    arms = {}
    for side in ("l", "r"):
        h = first.get("_%s_hand_" % side)
        chain = []
        i = par(h) if h is not None else -1
        while i >= 0 and len(chain) < 4:
            chain.append(i)
            i = par(i)
        if len(chain) == 4:
            arms[side] = chain
    legs = {}
    for k, mk in (("1", "_s1_"), ("2", "_s2_")):
        s_ = first.get(mk)
        chain, i = [], par(s_) if s_ is not None else -1
        while i >= 0:
            chain.append(i)
            i = par(i)
        if chain:
            legs[k] = chain
    if len(legs) == 2:
        a, b = legs["1"], legs["2"]
        common = next((i for i in a if i in b), None)
        if common is not None:
            out["body"] = common
            for ch in legs.values():
                ch = ch[:ch.index(common)]
                # zero-length helper joints (hidariashi4 at the ankle) drop out
                kept = []
                for i in ch:
                    if kept and math.dist(pos(W[i]), pos(W[kept[-1]])) < 0.05:
                        kept[-1] = i
                    else:
                        kept.append(i)
                if len(kept) < 3:
                    continue
                side = "l" if pos(W[kept[0]])[0] > 0 else "r"
                out.update({"foot_" + side: kept[0], "knee_" + side: kept[len(kept) // 2],
                            "thigh_" + side: kept[-1]})
    for side, (hand, arm, sh, chest) in arms.items():
        out.update({"hand_" + side: hand, "arm_" + side: arm, "shoulder_" + side: sh, "chest": chest})
    if "chest" in out and "head" not in have:
        shs = {c[2] for c in arms.values()}
        c, best = scene.nodes[out["chest"]].child, None
        while c >= 0:
            if c not in shs and not scene.nodes[c].name.startswith("_") and (
                    best is None or pos(W[c])[1] > pos(W[best])[1]):
                best = c
            c = scene.nodes[c].next
        if best is not None:
            out["head"] = best
    if out.get("body") is not None and out.get("body") == out.get("chest"):
        out.pop("body")
        out.pop("chest")
    elif "chest" in have:
        out.pop("chest", None)
        if "body" in have:
            out.pop("body", None)
    return {k: v for k, v in out.items() if k not in have or k in ("body", "chest")}


# ---------------------------------------------------------------- retarget
def canonical_names(scene):
    """map joint name -> index, with the data's naming slips repaired (Giffca: shoulder_l2 /
    shoulder_l1, the right arm called arm_l, thigh_l1): side joints (<name>_l/_r[digits]) are
    keyed <name>_<side> by the side they are on (left = +x); a joint whose name already matches
    its side wins over a renamed one. Other names stay as they are."""
    import re
    W = map_world(scene)
    out = {}
    side_keys = {}
    for n in scene.nodes:
        # round 5 (Tauroneo: L_shoulder / L_arm / L_hand, his arms were not mapped and kept
        # the battle idle's guard with the shield over the head)
        m2 = re.match(r"^([LR])_(shoulder|arm|hand)$", n.name)
        if m2:
            side_keys.setdefault("%s_%s" % (m2.group(2), m2.group(1).lower()), (n.index, True))
            continue
        m = re.match(r"^(.*)_([lr])\d*$", n.name) if n.file_flags & 2 else None
        if not m:
            out.setdefault(n.name, n.index)
            continue
        x = W[n.index][0][3]
        side = m.group(2) if abs(x) < 0.3 else ("l" if x > 0 else "r")
        key = "%s_%s" % (m.group(1), side)
        exact = n.name == key
        if key not in side_keys or (exact and not side_keys[key][1]):
            side_keys[key] = (n.index, exact)
    for k, (i, _) in side_keys.items():
        out[k] = i
    if any(k not in out for k in ("shoulder_l", "shoulder_r", "thigh_l", "thigh_r", "chest")):
        out.update(structural_names(scene, W, out))
    return out


def wing_chain_by_shape(scene, side):
    """unnamed map wing (Tibarn: joint3..joint6 under chest): the longest straight chain under
    chest that reaches out to |x| > 8 on the given side ("L" = +x)"""
    W = scene.world_matrices()
    cn = canonical_names(scene)
    ch = cn.get("chest")
    if ch is None:
        return []
    best = []
    c = scene.nodes[ch].child
    while c >= 0:
        chain, i = [], c
        while i >= 0 and scene.nodes[i].file_flags & 2:
            chain.append(i)
            i = scene.nodes[i].child
            if i >= 0 and scene.nodes[i].next >= 0:
                break
        xs = [W[k][0][3] for k in [c] + chain]
        # (Naesala: joint4..joint6 also name his hair and coat joints: "#<index>" is unambiguous)
        named = [nm if cn.get(nm) == k else "#%d" % k for k, nm in ((k, scene.nodes[k].name) for k in chain)]
        # only chains without arm/leg names (those are mapped already)
        if chain and not any(t in nm for nm in named for t in ("shoulder", "arm", "hand", "thigh", "knee", "foot")) \
                and (max(xs) > 8 if side == "L" else min(xs) < -8) and len(chain) > len(best):
            best = named
        c = scene.nodes[c].next
    return best


def wing_trails(ms, mmodel, bs, bmodel):
    """for the left and right wing: (map, battle) direction in which the feathers hang off the wing
    bones in the rest pose (mean offset of the wing's vertices from the bone line), or None"""
    MW, BW = map_world(ms), bs.world_matrices()
    mi, out = canonical_names(ms), []
    wj = wing_joints(ms, bs)
    ix = lambda k, names: int(k[1:]) if k[0] == "#" else names[k]
    bn = {}
    for n in bs.nodes:
        bn.setdefault(n.name, n.index)
    mpts = {}
    for mesh in mmodel.meshes:
        for tri in mesh.triangles():
            for v in tri:
                nd = mesh.palette[v.get("pnmtx", 0) // 3] if mesh.palette else mesh.node
                if not mesh.uses_envelope:
                    mpts.setdefault(nd, []).append(mmodel.positions[v["pos"]])   # (model space already)
    if mmodel.envelope:
        sk = mmodel.envelope.skinned(ms, {})
        for k, v in mmodel.envelope.vertices.items():
            mpts.setdefault(max(v["influences"], key=lambda t: t[1])[0], []).append(sk[k][0])
    bpts = {}
    if bmodel.envelope:
        sk = bmodel.envelope.skinned(bs, {})
        for k, v in bmodel.envelope.vertices.items():
            bpts.setdefault(max(v["influences"], key=lambda t: t[1])[0], []).append(sk[k][0])

    def trail(ids, W, pts):
        o, cnt = [0.0, 0.0, 0.0], 0   # offsets from each vertex' own bone (the folded battle wing is bent)
        for q, i in enumerate(ids):
            a, b = (pos(W[ids[q]]), pos(W[ids[q + 1]])) if q + 1 < len(ids) else (pos(W[ids[q - 1]]), pos(W[i]))
            u = norm([y - x for x, y in zip(a, b)])
            for p in pts.get(i, []):
                c = [p[k] - a[k] for k in range(3)]
                t = sum(c[k] * u[k] for k in range(3))
                o = [o[k] + c[k] - t * u[k] for k in range(3)]
                cnt += 1
        return norm(o) if cnt >= 8 else None
    for sgn in (1, -1):
        m_, b_ = [], []
        for t in wj:
            i, j = ix(t[0], mi), ix(t[1], bn)
            if MW[i][0][3] * sgn > 0:
                if i not in m_:
                    m_.append(i)
                b_.append(j)
        ta, tb = (trail(m_, MW, mpts), trail(b_, BW, bpts)) if len(m_) > 1 and len(b_) > 1 else (None, None)
        out.append((ta, tb) if ta and tb else None)
    return out


def wing_joints(mscene, bscene):
    """winged laguz in human form: map wing chains (Wing_L_J1.. / wing1_l..) onto the battle
    wing chains (LeftWing_1.. / LeftWing1.. / Left_Wing_0..), bone by bone"""
    import re
    mn = {n.name for n in mscene.nodes}
    bn = {n.name for n in bscene.nodes}
    out = []
    for side, bside in (("L", "Left"), ("R", "Right")):
        mchain = []
        for pat in ("Wing_%s_J%%d" % side, "wing%%d_%s" % side.lower()):
            c = [pat % i for i in range(1, 8) if pat % i in mn]
            if len(c) > len(mchain):
                mchain = c
        bchain = []
        for pat in (bside + "Wing_%d", bside + "Wing%d", bside + "_Wing_%d"):
            c = [pat % i for i in range(0, 10) if pat % i in bn]
            if len(c) > len(bchain):
                bchain = c
        lw = side.lower() + "_wing"   # Tibarn: l_wing, l_wing2..6
        c = ([lw] if lw in bn else []) + [lw + str(i) for i in range(2, 10) if lw + str(i) in bn]
        if len(c) > len(bchain):
            bchain = c
        if not bchain:   # ravens with a cloak or skirt of their own (Naesala, Vika): l_wind1..6
            bchain = [w for w in (side.lower() + "_wind%d" % i for i in range(1, 10)) if w in bn]
        if not mchain:
            mchain = wing_chain_by_shape(mscene, side)
        if WING_ROLL and bchain:
            # Reyson's right wing bones are called Left_Wing_1..4 too, Tibarn's wing mesh carries the
            # name of the first wing bone: follow the bones down from the root instead of the names
            nodes = bscene.nodes
            root = next(n.index for n in nodes if n.name == bchain[0])
            if len(bchain) < 3 or any(sum(n.name == w for n in nodes) > 1 for w in bchain):
                bchain, i = [], root
                while i >= 0:
                    bchain.append("#%d" % i)
                    i = nodes[i].child
        if len(mchain) >= 3 and len(bchain) >= len(mchain) + 2:
            # battle wing much longer than the map wing (Tibarn: 3 map segments, 5 battle
            # segments): battle bone j follows map segment min(j, last) so the extra battle bones
            # continue the last (long) map segment straight instead of staying folded
            k = len(mchain) - 1
            for j in range(len(bchain) - 1):   # the tip bone keeps its rest pose on its parent
                sg = min(j, k - 1)
                out.append((mchain[sg], bchain[j], mchain[sg + 1], bchain[j + 1]))
            continue
        n = min(len(mchain), len(bchain))
        for i in range(n):
            if i + 1 < n:
                out.append((mchain[i], bchain[i], mchain[i + 1], bchain[i + 1]))
            else:
                out.append((mchain[i], bchain[i], "@" + mchain[i - 1] if i else None, None))
    return out


class Retarget:
    def __init__(self, mscene, bscene, base=None, joints=None, root=("body", "Hips"), shields=None, weapon=None, wings=None, trails=None):
        """base: battle idle motion (pois): joints that have no map partner and are not on a
        mapped chain (hair, scarf, fingers, skirt) hold its first frame instead of the bind
        pose, which has the cloth sticking out"""
        self.m, self.b = mscene, bscene
        self.mi = canonical_names(mscene)
        # round-3 review: swordmasters' map root is "body1" (body turned -25 in wait_1); without it
        # Hips had no track and the standing model faced another way than the map model
        if "body" not in self.mi and "body1" in self.mi and joints is None:
            self.mi["body"] = self.mi["body1"]
        self.bi = {n.name: n.index for n in bscene.nodes}
        self.mrest = map_world(mscene)
        self.brest = bscene.world_matrices()
        self.wing_dbg = {}
        self.pairs = []   # (map idx, battle idx, C)
        cs = {}
        # wings="bind" (folded on the back) / "idle" (the battle idle's spread wings): review fixes
        wj = [] if joints or wings in ("bind", "idle") else wing_joints(mscene, bscene)
        for t in wj:
            for k in t[0], t[2]:
                if k and k[0] == "#":
                    self.mi[k] = int(k[1:])
            for k in t[1], t[3]:
                if k and k[0] == "#":
                    self.bi[k] = int(k[1:])
        wset = {(t[0], t[1]) for t in wj}
        for mj, bj, mc, bc in (joints or (JOINTS + wj)):
            if mj not in self.mi or bj not in self.bi:
                continue
            c = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
            if mc and mc.startswith("@"):
                c = cs.get(mc[1:], c)
            elif mc and mc in self.mi and bc in self.bi:
                dm = [a - b for a, b in zip(pos(self.mrest[self.mi[mc]]), pos(self.mrest[self.mi[mj]]))]
                db = [a - b for a, b in zip(pos(self.brest[self.bi[bc]]), pos(self.brest[self.bi[bj]]))]
                c = align(db, dm)
                if (mj, bj) in wset and trails:
                    sd = 0 if self.brest[self.bi[bc]][0][3] > 0 else 1
                    if trails[sd]:
                        c = align2(db, trails[sd][1], dm, trails[sd][0])
            cs[mj] = c
            self.pairs.append((self.mi[mj], self.bi[bj], c))
        # shields (play-test: the lance soldiers held theirs back to front): the bone direction does
        # not fix the roll of the hand, so the left hand also turns the battle shield's face
        # onto the map shield's face (plane normals of the shield meshes, pointing away from the
        # hand) - shields = (map (normal, centroid), battle (normal, centroid))
        if shields and shields[0] and shields[1] and joints is None and all(
                k in self.mi for k in ("arm_l", "hand_l")) and all(k in self.bi for k in ("LeftForeArm", "LeftHand")):
            mh, bh_ = self.mi["hand_l"], self.bi["LeftHand"]

            def facing(sh, hp):
                n, c = sh[0], sh[1]
                return n if sum(n[k] * (c[k] - hp[k]) for k in range(3)) >= 0 else [-x for x in n]
            mhp, bhp = pos(self.mrest[mh]), pos(self.brest[bh_])
            dm = [a - b for a, b in zip(mhp, pos(self.mrest[self.mi["arm_l"]]))]
            db = [a - b for a, b in zip(bhp, pos(self.brest[self.bi["LeftForeArm"]]))]
            nb, nm = facing(shields[1], bhp), facing(shields[0], mhp)
            # the battle shield often faces along the T-pose forearm (normal || bone): then the
            # bone direction says nothing about it, so the shield face is matched exactly and
            # the roll about it follows the world up axis (forearm if the face points up/down)
            up = [0.0, 1.0, 0.0]
            lb, lm = shields[1][2], shields[0][2]
            if lb and lm:
                # long shields: long axis onto long axis (generals' tower shields lay crosswise
                # otherwise), signed by the shield's shape
                c = align2(nb, lb, nm, lm)
            elif abs(nb[1]) < 0.9 and abs(nm[1]) < 0.9:
                c = align2(nb, up, nm, up)
            else:
                c = align2(nb, db, nm, dm)
            # the map shield hangs on the hand marker _l_hand_, which the map motions turn on
            # its own (generals: _l_hand_ rotateX 68 in wait_1): the battle hand follows that
            # marker, not hand_l
            msh = next((n.index for n in mscene.nodes if n.name == "_l_hand_"), mh)
            self.pairs = [((msh, b_, c) if b_ == bh_ else (m_, b_, c_)) for m_, b_, c_ in self.pairs]
        # weapons (2026-11-26: Aran's lance hung slanted, the map model holds it upright):
        # the bone direction does not fix the roll of the right hand. The weapon hangs on the
        # hand marker _r_hand_ in both skeletons (map: animated on its own, like _l_hand_). The
        # battle RightHand follows the map marker, turned so that the battle weapon's long axis
        # (xwp models: tip along the marker's local +z) lands on the map weapon's (weapon =
        # tip direction of the map model's weapon meshes in the rest pose, world)
        if joints is None and weapon and RIGHT_WEAPON_ALIGN and "_r_hand_" in self.mi \
                and "_r_hand_" in self.bi and "RightHand" in self.bi:
            mrh, brh, bhand = self.mi["_r_hand_"], self.bi["_r_hand_"], self.bi["RightHand"]
            c0 = next((c_ for m_, b_, c_ in self.pairs if b_ == bhand), None)
            if c0 is not None:
                tb = mul(c0, rot(self.brest[brh]))
                tip = [tb[0][2], tb[1][2], tb[2][2]]
                c = mul(align(tip, weapon), c0)
                # the hand follows the marker, not the weapon node: soldier motions turn
                # _sp_/_ja_ on their own (wait_1/poise_1: rotateY 180), following the node
                # tilted the lances in the 1-6 dialogs away from the map pose (2026-12-08)
                self.pairs = [((mrh, b_, c) if b_ == bhand else (m_, b_, c_)) for m_, b_, c_ in self.pairs]
                # javelin clips (2026-12-08: Aran held his javelin tip down): soldier1
                # shows the javelin _ja_ alone (spear _sp_ scaled to 0) in its *_3 clips, and
                # those keys turn _ja_ round against the marker (generals' _ja_ clips do not):
                # there the hand is turned so the tip lands on -weapon (javelin_turned, per clip)
                if "_ja_" in self.mi and "_sp_" in self.mi:
                    self.weapon = weapon
                    self.ja_pair = (mrh, bhand, mul(align(tip, [-x for x in weapon]), c0))
        # wings that follow map wing bones (Rafiel, Reyson, bird tribe): the rest of the wing
        # stays folded; without map wing bones (Tibarn) the battle idle's spread wings are kept,
        # like the map model
        self.fold_wings = bool(wj) or wings == "bind"
        self.scaled = {}
        mb, bh = self.mi.get(root[0]), self.bi.get(root[1])
        mh = pos(self.mrest[mb])[1] if mb is not None else 0.0
        self.hscale = pos(self.brest[bh])[1] / mh if bh is not None and abs(mh) > 1e-3 else 0.0
        if not 0.3 <= self.hscale <= 1.3:
            # body joint near the ground (armour skeletons): ratio of the skeleton heights
            top = lambda sc, w: max([pos(w[n.index])[1] for n in sc.nodes if n.file_flags & 2 or n.flags & 0x80] or [0.0])
            tm, tb = top(mscene, self.mrest), top(bscene, self.brest)
            self.hscale = tb / tm if tm > 1e-3 else 0.55
        # moving roots: (map node, battle node, base translation); the battle root follows the
        # map root's movement, scaled by hscale
        self.roots = [(mb, bh, list(self.b.nodes[bh].values[6:9]))] if mb is not None and bh is not None else []
        # people: feet on the map footprints in walk clips (_foot_ik)
        self.size = FOOT_SIZE
        self.legs = []
        if joints is None:
            for side, bs in (("l", "Left"), ("r", "Right")):
                ks = ("foot_" + side, bs + "UpLeg", bs + "Leg", bs + "Foot")
                if ks[0] in self.mi and all(k in self.bi for k in ks[1:]):
                    self.legs.append((self.mi[ks[0]],) + tuple(self.bi[k] for k in ks[1:]))
        self._finish(base)

    def _finish(self, base):
        mapped = {bi for _, bi, _ in self.pairs}
        chain = set()
        for bi in mapped:
            p = self.b.nodes[bi].parent
            while p >= 0:
                chain.add(p)
                p = self.b.nodes[p].parent
        self.held = {}
        # winged laguz in human form (Rafiel, Reyson, Tibarn, ...): the battle idle spreads the
        # wings, the map models keep them folded on the back = the battle bind pose, so wing
        # bones (and their feathers) are not held from the idle
        def winged(i):
            while i >= 0:
                if "wing" in self.b.nodes[i].name.lower() or self.b.nodes[i].name[:6] in ("l_wind", "r_wind"):
                    return True
                i = self.b.nodes[i].parent
            return False
        fold = getattr(self, "fold_wings", False)
        # the head joint below the mapped Neck (2026-12-18 review: heads turned ~35 degrees and
        # tilted): the battle idle turns the head toward the enemy (sideways combat stance); the map
        # head motion already arrives on Neck, so the head keeps its bind pose (straight on the neck)
        head = lambda i: self.b.nodes[i].name.lower() in HEAD_NODES and self.b.nodes[i].parent in mapped
        if base is not None:
            for node, tr_ in base.sample(base.start_frame).items():
                if node not in mapped and node not in chain and not (fold and winged(node)) and not head(node):
                    self.held[node] = tr_
        # cloth (2026-12-18 review: capes and skirts stood out sideways or swung through the arms):
        # held from the idle, a cape turns with the chest, which the map motions bend and turn far
        # from the sideways combat stance. Cloth roots keep their idle WORLD orientation instead,
        # turned only by the yaw of the hips (the cape hangs down as in battle)
        self.cloth = []
        if CLOTH_WORLD and base is not None and not getattr(self, "cloth_held", False):
            s0 = base.sample(base.start_frame)
            nodes = self.b.nodes
            r4_ = getattr(self, "cloth_r4", False)   # (round 6: the review wanted these as in round 4)
            if getattr(self, "cloth_bind", False) or (CLOTH_BIND and not r4_):
                # review (Caineghis: the cape chain stayed blown out sideways): cloth below the
                # roots keeps the bind pose (hanging straight) instead of the idle's
                def under_cloth(i):
                    p_ = nodes[i].parent
                    while p_ >= 0:
                        nm_ = nodes[p_].name.lower()
                        if any(k in nm_ for k in CLOTH_NAMES) and "hair" not in nm_:
                            return True
                        p_ = nodes[p_].parent
                    return False
                drop = [i for i in list(self.held) if under_cloth(i)]
                for i in drop:
                    self.held.pop(i, None)
                s0 = {k: v for k, v in s0.items() if k not in drop}
            iw = self.b.world_matrices(s0)
            if CLOTH_BIND and not getattr(self, "cloth_r4", False):
                # round-4 review (Heather, Ilyana: capes spread wide like in the battle stance):
                # the cloth roots start from the bind pose too, where capes and skirts hang
                # straight; the battle idle blows them out
                bw0 = self.b.world_matrices()
                self.bind_nodes = []
                for i in range(len(nodes)):
                    nm_ = nodes[i].name.lower()
                    if any(k in nm_ for k in CLOTH_NAMES) and "hair" not in nm_ and i not in mapped:
                        self.held.pop(i, None)
                        self.bind_nodes.append(i)   # written at bind (no track = the battle idle's pose)
                # whole bind pose (round 5: from the idle chest the cape kept the combat stance's
                # chest twist, Heather's hung off one shoulder)
                iw = bw0

            def is_cloth(i):
                nm = nodes[i].name.lower()
                if getattr(self, "flies", False) and "skirt" in nm:
                    return False   # (Reyson flies leaning forward: the robe goes with the thighs, it hung straight down and the legs stuck out)
                if getattr(self, "sleeve_rigid", False) and "sleeve" in nm:
                    return False   # (Ena, Reyson: one joint without a direction kept the T-pose's, the sleeves stood out sideways)
                return any(k in nm for k in CLOTH_NAMES) and "hair" not in nm

            def hips_of(i):
                p = nodes[i].parent
                while p >= 0 and nodes[p].name != "Hips":
                    p = nodes[p].parent
                return p
            # (all cloth roots, also those without an idle track: round-3 review, most skirt
            # pieces of the lance knights stayed at bind and the legs went through them)
            raw = []
            for i in range(len(nodes)):
                p = nodes[i].parent
                if p < 0 or i in mapped or not is_cloth(i) or is_cloth(p) or p not in mapped | chain:
                    continue
                h = hips_of(i)
                if h < 0 or "horse" in nodes[nodes[h].parent].name.lower():
                    continue   # (the horse's blanket: posed by the horse's own motion)
                y0 = yaw_m(rot(iw[h]))
                rel0 = mul(tr(y0), rot(iw[i]))
                sub = _subtree(self.b, i)
                tipw = max(sub, key=lambda j: math.dist(pos(iw[j]), pos(iw[i])))
                tw = [a - b for a, b in zip(pos(iw[tipw]), pos(iw[i]))]
                tw = [sum(y0[j][k] * tw[j] for j in range(3)) for k in range(3)]   # yaw frame
                at = [a - b for a, b in zip(pos(iw[i]), pos(iw[h]))]
                at = [sum(y0[j][k] * at[j] for j in range(3)) for k in range(3)]
                # pieces of one cape (round-4 review, Heather: the cape fell apart into strips):
                # all cloth roots on one upper-body joint turn together, keeping the cape's
                # shape; skirt pieces on the hips each on their own (the legs push them apart)
                gid = ("g", p) if nodes[p].name != "Hips" else ("s", i)
                if r4_:
                    gid = ("p", i)
                raw.append((i, p, h, rel0, tw, at, gid))
            groups = {}
            for r in raw:
                groups.setdefault(r[6], []).append(r)
            for gid, rs in groups.items():
                tw = [sum(r[4][k] for r in rs) for k in range(3)]
                at = [sum(r[5][k] for r in rs) / len(rs) for k in range(3)]
                p = rs[0][1]
                G, want_d = None, None
                if math.sqrt(sum(x * x for x in tw)) > 1e-3:
                    # the idle's first frame often has the cloth blown out (Rhys's cape sideways,
                    # Elincia's up): turn it so its tip hangs down, keeping a little of its
                    # spread (CLOTH_SPREAD of the sideways part)
                    d = norm(tw)
                    sp_ = getattr(self, "cloth_spread", None)
                    sp_ = CLOTH_SPREAD if sp_ is None else sp_
                    want_d = norm([d[0] * sp_, -1.0, d[2] * sp_])
                    # round-3 review (knights' capes hung straight down into the horse): on a
                    # mount, capes from the upper body lie back over the horse like the map model
                    if getattr(self, "mounted", False) and nodes[p].name != "Hips":
                        want_d = norm([d[0] * CLOTH_SPREAD, -CLOTH_DRAPE, -1.0])
                    # round 5 (Titania: the red back skirt hung down behind the saddle out of
                    # sight; on the map model it lies over the horse's back)
                    hz_ = math.hypot(at[0], at[2])
                    if getattr(self, "mounted", False) and nodes[p].name == "Hips" and hz_ > 1e-3:
                        if at[2] < -0.25 * hz_:
                            want_d = norm([d[0] * CLOTH_SPREAD, -CLOTH_DRAPE, -1.0])
                        elif abs(at[0]) > 0.25 * hz_:
                            # side skirts lie out over the horse's flanks and back (they hung
                            # straight down into the horse's body)
                            want_d = norm([math.copysign(MOUNT_SKIRT_OUT, at[0]), -1.0, -MOUNT_SKIRT_BACK])
                    if getattr(self, "cape_back", 0) and nodes[p].name != "Hips" and not getattr(self, "mounted", False):
                        # round 6 (Nasir: his stooped back went through the cape): the cape hangs
                        # a little away from the back
                        want_d = norm([want_d[0], want_d[1], want_d[2] - self.cape_back])
                    G = align(d, want_d)
                # front or back piece (where it hangs from, around the hips): the legs swing into it
                hz = math.hypot(at[0], at[2])
                sgn = lambda x: 1 if x > 0.25 * hz else -1 if x < -0.25 * hz else 0
                side = (sgn(at[0]), sgn(at[2])) if hz > 1e-3 else (0, 0)
                if gid[0] == "g" and side[1] < 0:
                    side = (0, -1)   # a cape on the back: swing back only, not sideways
                for i, p_, h, rel0, tw_i, _, _ in rs:
                    Gi = G
                    cc_ = getattr(self, "cape_close", None)
                    cc_ = CAPE_CLOSE if cc_ is None else cc_
                    if cc_ > 0 and gid[0] == "g" and not getattr(self, "mounted", False) and not r4_ \
                            and math.sqrt(sum(x * x for x in tw_i)) > 1e-3:
                        # round 5 (Ilyana: the bind cape fans out like wings): each piece hangs a
                        # little closer to straight down, the cape closes around the body
                        di = norm(mul_v(G, tw_i)) if G else norm(tw_i)
                        wi = norm([di[0] * (1 - cc_), di[1], di[2] * (1 - cc_)])
                        Gi = mul(align(di, wi), G) if G else align(di, wi)
                    self.cloth.append((i, p_, h, mul(Gi, rel0) if Gi else rel0, want_d, side, gid, at))
            if os.environ.get("BM_DEBUG_CLOTH"):
                print("cloth roots", [(nodes[c[0]].name, c[4] and [round(x, 2) for x in c[4]]) for c in self.cloth])
            # legs of each hips, for the walking clearance in frame()
            self.cloth_legs = {}
            if not getattr(self, "mounted", False):
                for _, _, h, _, _, _, _, _ in self.cloth:
                    if h in self.cloth_legs:
                        continue
                    legs = []
                    for side in ("Left", "Right"):
                        # path UpLeg -> Leg -> Foot (roll joints in between): (joint, its local offset)
                        ft = next((j for j in range(len(nodes)) if nodes[j].name == side + "Foot" and hips_of(j) == h), None)
                        path, j = [], ft
                        while j is not None and j >= 0 and nodes[j].name != side + "UpLeg":
                            path.append((j, nodes[j].parent, pos(nodes[j].local_matrix()), nodes[j].name == side + "Leg"))
                            j = nodes[j].parent
                        if ft is not None and j is not None and j >= 0:
                            # (the UpLeg's own offset from the hips first: angles from the cloth pivot)
                            legs.append(([] if r4_ else [(j, h, pos(nodes[j].local_matrix()), False)]) + list(reversed(path)))
                    self.cloth_legs[h] = legs
                    if os.environ.get("BM_DEBUG_CLOTH"):
                        print("cloth legs", nodes[h].name, legs)
        self.gaze = None
        _w0 = self.b.world_matrices()
        self._bw0h = lambda i: rot(_w0[i])
        # battle nodes in hierarchy order (parents first)
        self.order = []

        def rec(i):
            while i >= 0:
                self.order.append(i)
                rec(self.b.nodes[i].child)
                i = self.b.nodes[i].next
        for n in self.b.nodes:
            if n.parent < 0:
                rec(n.index)
        self.order = list(dict.fromkeys(self.order))
        self.links = [(i, self.b.nodes[i].parent) for i in self.order]
        self.restl = [rot(n.local_matrix()) for n in self.b.nodes]
        self.strips = [_strip(n) for n in self.b.nodes]
        # rest translation of every battle node in its parent's frame (for _foot_ik)
        self.tloc = {}
        for n in self.b.nodes:
            p = n.parent
            if p < 0:
                self.tloc[n.index] = pos(self.brest[n.index])
            else:
                d = [a - b for a, b in zip(pos(self.brest[n.index]), pos(self.brest[p]))]
                Rp = rot(self.brest[p])
                self.tloc[n.index] = [sum(Rp[j][k] * d[j] for j in range(3)) for k in range(3)]
        # archers: map bow limbs / arrow -> battle bow joints / AR (see frame())
        self.bow = None
        mi = getattr(self, "mi", {})
        if all(k in mi for k in ("_bwu_", "_bwd_")) and all(k in self.bi for k in ("BW002", "BW003", "BW005", "BW006")):
            limbs = []
            for nm in ("BW002", "BW003", "BW005", "BW006"):
                bi = self.bi[nm]
                v = list(self.b.nodes[bi].values[3:6])
                for ch_, x in self.held.get(bi, {}).get("values", {}).items():
                    if 3 <= ch_ <= 5:
                        v[ch_ - 3] = x
                self.held.pop(bi, None)
                limbs.append((bi, v))
            self.bow = {"u": mi["_bwu_"], "d": mi["_bwd_"], "limbs": limbs,
                        "ar": self.bi.get("_cam_") if "_ar_" in mi else None, "ar_m": mi.get("_ar_")}
            if self.bow["ar"] is not None:
                self.held.pop(self.bow["ar"], None)

    def above(self, joints):
        """these battle joints and the ones they hang on, parents first"""
        need = set()
        for i in joints:
            while i >= 0 and i not in need:
                need.add(i)
                i = self.b.nodes[i].parent
        return [i for i in self.order if i in need]

    def javelin_turned(self, anim):
        """the clip shows the javelin _ja_ alone (spear _sp_ scale 0 at its start) and turns it
        round against the hand marker: the weapon axis carried by _ja_ points against the one
        carried by _r_hand_ (both from their rest pose)"""
        if getattr(self, "ja_pair", None) is None:
            return False
        W = self.m.world_matrices(anim.sample(anim.start_frame))
        size = lambda i: sum(abs(x) for row in rot(W[i]) for x in row)
        ja, sp, mrh = self.mi["_ja_"], self.mi["_sp_"], self.ja_pair[0]
        if size(ja) < 0.1 or size(sp) > 0.1:
            return False
        carry = lambda i: [sum(r[k] * self.weapon[k] for k in range(3))
                           for r in mul(rot(W[i]), tr(rot(self.mrest[i])))]
        return sum(x * y for x, y in zip(carry(ja), carry(mrh))) < 0

    def _piece(self, i, p, h, rel, wd, side, gid, at):
        """an entry of self.cloth for the C function (the conditions of the loop in frame)"""
        legs = getattr(self, "cloth_legs", {}).get(h)
        if legs and wd is not None and CLOTH_CLEAR > 0 and any(side) and "Arm" not in self.b.nodes[p].name:
            legs = [[(pj, off, int(knee or j == path[-1][0])) for j, pj, off, knee in path] for path in legs]
        else:
            legs = None
        return i, p, h, rel, wd, *side, gid, [0.0] * 3 if getattr(self, "cloth_r4", False) else at, legs

    def frame(self, pose, ik=False):
        """map pose -> {battle node: (rx, ry, rz)} local Euler, hips translation"""
        mw = self.mw = map_world(self.m, pose)
        jp = getattr(self, "ja_pair", None)
        if not getattr(self, "javelin_clip", False):
            jp = None
        kept = self.__dict__.setdefault("_pairs", {}).get(jp is None)
        if kept is None or kept[0] is not self.pairs:
            pairs = [jp if jp and b_ == jp[1] else (m_, b_, c_) for m_, b_, c_ in self.pairs]
            kept = self._pairs[jp is None] = (self.pairs, [m_ for m_, _, _ in pairs], turner([
                (b_, tr(rot(self.mrest[m_])), c_, rot(self.brest[b_])) for m_, b_, c_ in pairs], self.links, self.restl))
        # battle world rotations along the hierarchy
        w = mw.W   # (a pivot does not change the turn)
        bw, local = kept[2]([w[i] for i in kept[1]])
        trans = {}
        for mi, bi, base_t in self.roots:
            a, b = mw[mi], self.mrest[mi]
            trans[bi] = [base_t[k] + self.hscale * (a[k][3] - b[k][3]) for k in range(3)]
        if ik and getattr(self, "legs", None) and not getattr(self, "flies", False):
            self._foot_ik(mw, bw, local, trans)
        out = eulers(local, self.strips)
        if getattr(self, "arm_down", None):
            self._arm_down(dict(out), bw)   # (arm pose for the sleeves below; final locals at the end)
        gcorr = {}
        cloth = getattr(self, "cloth", [])
        if cloth and _cloth and not DEBUG_CLOTH and not getattr(self, "cape_on_back", False):
            if getattr(self, "_cloth_of", None) is not cloth:
                self._cloth_of, self._cloth_c = cloth, [self._piece(*c) for c in cloth]
            _cloth(bw, self._cloth_c, out, CLOTH_CLEAR)
            cloth = ()
        for i, p, h, rel, wd, side, gid, at in cloth:
            y = yaw_m(bw[h])
            legs = getattr(self, "cloth_legs", {}).get(h)
            if gid in gcorr:
                if gcorr[gid] is not None:
                    rel = mul(gcorr[gid], rel)
            elif legs and wd is not None and CLOTH_CLEAR > 0 and any(side) and "Arm" not in self.b.nodes[p].name:
                # round-3 review (legs went through skirts and capes while walking): front and
                # back pieces swing out of the way of the thighs and shins (sagittal angle of the
                # cloth tip at least CLOTH_CLEAR degrees beyond each leg's, in the hips' yaw frame)
                # (and side pieces out of the way of the legs spread sideways: round-3, Brom's legs
                # stuck out of his skirt)
                sx, sz = side
                yt = tr(y)
                lv = []
                for path in legs:
                    v = [0.0, 0.0, 0.0]
                    for j, pj, off, knee in path:
                        o = mul_v(bw[pj], off)
                        v = [v[0] + o[0], v[1] + o[1], v[2] + o[2]]
                        if knee or j == path[-1][0]:
                            # round 5: seen from the cloth's pivot (capes hang from the shoulders:
                            # measured from the hips they swung out far too much)
                            o = mul_v(yt, v)
                            lv.append([o[r] - (0 if getattr(self, "cloth_r4", False) else at[r]) for r in range(3)])
                angz = lambda v: math.degrees(math.atan2(v[2], -v[1]))
                angx = lambda v: math.degrees(math.atan2(v[0], -v[1]))

                def clear(a0, vals, s):
                    if not s or not vals:
                        return a0
                    return max(a0, max(vals) + CLOTH_CLEAR) if s > 0 else min(a0, min(vals) - CLOTH_CLEAR)
                az0, ax0 = angz(wd), angx(wd)
                az1 = clear(az0, [angz(v) for v in lv], sz)
                ax1 = clear(ax0, [angx(v) for v in lv if angx(v) * sx > 0], sx)
                if DEBUG_CLOTH:
                    print("cloth", self.b.nodes[i].name, side, "z %.0f->%.0f x %.0f->%.0f" % (az0, az1, ax0, ax1))
                gcorr[gid] = None
                if abs(az1 - az0) > 0.1 or abs(ax1 - ax0) > 0.1:
                    cl = lambda a: math.tan(math.radians(max(-75.0, min(75.0, a))))
                    nd = norm([cl(ax1), -1.0, cl(az1)])
                    gcorr[gid] = align(wd, nd)
                    rel = mul(gcorr[gid], rel)
            loc = mul(tr(bw[p]), mul(y, rel))   # (joint orient left in: capes were approved like this)
            if getattr(self, "cape_on_back", False) and self.b.nodes[p].name != "Hips":
                # Naesala: the hanging coat stood out sideways and fell over his head when he
                # flies; at its bind pose it lies along the back in every motion, like on the map
                loc = euler_to_m(self.b.nodes[i].values[3:6])
            out[i] = euler_xyz(loc)
        if (ik or getattr(self, "attacks", False) or getattr(self, "cape_always", False)) and getattr(self, "cape_follow", None):
            self._cape_follow(mw, bw, out)
        # round-2 review (Laura, Zihark...: the head looked 50-60 degrees to the side): the map
        # neck/head motion carries the map model's head turn toward the camera on top of its
        # body; on the battle body that reads as looking sideways. Gaze straight ahead like the
        # battle model: Neck at bind, head upright and facing the unit's facing (model forward;
        # the hips of the sideways combat stance face 45-90 degrees off it)
        if HEAD_NODES and getattr(self, "gaze", None) is None:
            nodes = self.b.nodes
            self.gaze = []
            for hi, hn in enumerate(nodes):
                nk = hn.parent
                # people: _head_ under Neck (Neck reset to bind too); dragons: _head_ under Neck2
                # (round-3 review: the dragon head pointed down at the chest), only the head
                if hn.name.lower() == "_head_" or (hn.name.lower() in HEAD_NODES and nk >= 0 and nodes[nk].name == "Neck"):
                    hp = nk
                    while hp >= 0 and nodes[hp].name != "Hips":
                        hp = nodes[hp].parent
                    if hp >= 0:
                        self.gaze.append((hi, nk, nodes[nk].parent, hp))
        for hi, nk, sp, hp in getattr(self, "gaze", None) or []:
            if sp not in bw or hp not in bw:
                continue
            if self.b.nodes[nk].name == "Neck":
                nloc = self.restl[nk]
                out[nk] = track_euler(self.b.nodes[nk], nloc)
                nw = mul(bw[sp], nloc)
            else:
                # held neck chain (dragons): world from the held idle rotations up to a posed joint
                chain_, j = [], nk
                while j >= 0 and j not in local and j in self.held:
                    chain_.append(j)
                    j = self.b.nodes[j].parent
                nw = bw[j] if j >= 0 else [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
                for j in reversed(chain_):
                    v = self.held[j]["values"]
                    nw = mul(nw, euler_to_m([v.get(3, 0.0), v.get(4, 0.0), v.get(5, 0.0)]))
            out[hi] = track_euler(self.b.nodes[hi], mul(tr(nw), self._bw0h(hi)))
        self.frame_scale = {}
        bow = getattr(self, "bow", None)
        if bow:
            # bow limbs bend like the map bow (_bwu_/_bwd_ rx while drawing); the battle bow's
            # limb joints BW002/3 and BW005/6 all bend about their local x (att1_bw: -9.8 each
            # at full draw, map: -28 upper / +48 lower): the weapon actor copies these joints
            # (port: rE fn_800F7890.cpp BMW_Bow); the battle model's own bow mesh "AR" hangs
            # on the same joints. Arrow in the right hand while the map shows its _ar_ (scale
            # 1): carried as the scale of the battle camera dummy _cam_ (unused on the map;
            # the port draws xwp/arrow then, BMW_Arrow).
            def ch(i, k, d):
                p = pose.get(i)
                return p["values"].get(k, d) if p else d
            u = ch(bow["u"], 3, self.m.nodes[bow["u"]].values[3])
            d = ch(bow["d"], 3, self.m.nodes[bow["d"]].values[3])
            bend = (d - u) / 2.0
            for bi, rest in bow["limbs"]:
                out[bi] = [rest[0] - 0.26 * bend, rest[1], rest[2]]
            if bow.get("ar") is not None:
                s = ch(bow["ar_m"], 0, 0.0)
                self.frame_scale[bow["ar"]] = 1.0 if s > 0.5 else 0.0
        if getattr(self, "arm_down", None):
            self._arm_down(out)
        return out, trans

    def _cape_follow(self, mw, bw, out):
        """walk clips (2026-12-26, review: capes clip while walking): the cape hung straight down and the
        legs and the robe came through. It now flies behind the unit like the map model's cape: every
        joint of the battle cape takes the direction the map cape has at the same share of its
        length. cape_follow = [(regex of the battle cape roots, [map joints], share at the back, at the
        sides, in front)]; pieces of one cape turn together, so it keeps its shape"""
        import re
        nodes = self.b.nodes
        if not hasattr(self, "_cf"):
            self._cf = []
            for pat, mj, *sh in self.cape_follow:
                ms_ = [self.mi[k] for k in mj]
                chains = []
                for n in nodes:
                    if re.match(pat, n.name) and n.parent >= 0 and not re.match(pat, nodes[n.parent].name):
                        c, i = [], n.index
                        while i >= 0:
                            c.append(i)
                            i = nodes[i].child
                        if len(c) > 1:
                            chains.append(c)
                assert chains and len(ms_) > 1, (pat, mj)
                K = max(len(c) for c in chains)
                sub = lambda a, b: [x - y for x, y in zip(a, b)]
                cx = sum(self.brest[c[0]][0][3] for c in chains) / len(chains)
                zs = [self.brest[c[0]][2][3] for c in chains]
                z0, z1 = min(zs), max(zs)
                back = [c for c, z in zip(chains, zs) if z <= z0 + 0.35 * (z1 - z0) + 1e-6]
                g = []
                for k in range(K):
                    d = [0.0, 0.0, 0.0]
                    for c in back:
                        q = min(k, len(c) - 2)
                        d = [a + b for a, b in zip(d, norm(sub(pos(self.brest[c[q + 1]]), pos(self.brest[c[q]]))))]
                    g.append(norm(d))
                sh = (list(sh) + [1.0, 0.75, 0.45][len(sh):])[:3]
                w = []
                for z in zs:   # 0 back .. 1 front
                    f = (z - z0) / (z1 - z0) if z1 - z0 > 0.2 else 0.0
                    w.append(sh[0] + (sh[1] - sh[0]) * 2 * f if f < 0.5 else sh[1] + (sh[2] - sh[1]) * (2 * f - 1))
                self._cf.append((ms_, chains, w, g, K))
        for ms_, chains, ws, g, K in self._cf:
            p = [pos(mw[i]) for i in ms_]
            r_ = [pos(self.mrest[i]) for i in ms_]
            segs = [norm([b - a for a, b in zip(p[k], p[k + 1])]) for k in range(len(p) - 1)]
            lr = norm([b - a for a, b in zip(r_[-2], r_[-1])])
            segs.append(norm(mul_v(mul(rot(mw[ms_[-1]]), tr(rot(self.mrest[ms_[-1]]))), lr)))

            def along(u):
                x = max(0.0, min(len(segs) - 1.0, u * len(segs) - 0.5))
                k = min(int(x), len(segs) - 2)
                f = x - k
                return norm([a * (1 - f) + b * f for a, b in zip(segs[k], segs[k + 1])])
            for c, w in zip(chains, ws):
                par = nodes[c[0]].parent
                Wp = bw.get(par)
                if Wp is None:
                    continue
                if any(par == c_[0] for c_ in self.cloth):   # (Caineghis: one joint carries the whole cloak: rest pose on the shoulder)
                    lb = rot(nodes[par].local_matrix())
                    out[par] = track_euler(nodes[par], lb)
                    Wp = mul(bw[nodes[par].parent], lb)
                h = par
                while h >= 0 and nodes[h].name != "Hips":
                    h = nodes[h].parent
                Y = yaw_m(bw[h]) if h >= 0 and h in bw else [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
                todo, wd = [(c[0], 0)], {par: Wp}
                while todo:   # (Ike's cape splits into two tails)
                    i, k = todo.pop()
                    j = nodes[i].child
                    while j >= 0:
                        todo.append((j, k + 1))
                        j = nodes[j].next
                    Wp = wd[nodes[i].parent]
                    D = mul_v(tr(Y), along((k + 0.5) / len(c)))
                    gk = g[min(k, K - 1)]
                    D = norm([a * (1 - w) + b * w for a, b in zip(gk, D)])
                    W = mul(Y, mul(align(gk, D), rot(self.brest[i])))
                    out[i] = track_euler(nodes[i], mul(tr(Wp), W))
                    wd[i] = W

    def _arm_down(self, out, bw=None):
        """round 5 (Tauroneo: his rigid map arm is not mapped, the arm kept the battle idle's
        guard with the shield over his head): the shield arm hangs at the side, forearm forward,
        in the hips' yaw frame, under the final (gaze-corrected) torso"""
        nodes = self.b.nodes
        cache = {}

        def world(i):
            if i in cache:
                return cache[i]
            if i in out:
                lr = euler_to_m(out[i])
            elif i in self.held and all(k in self.held[i]["values"] for k in (3, 4, 5)):
                lr = euler_to_m([self.held[i]["values"][k] for k in (3, 4, 5)])
            else:
                lr = rot(nodes[i].local_matrix())
            if i not in out and nodes[i].parent >= 0:
                out[i] = euler_xyz(lr)   # (written: without a track the game keeps the battle idle's)
            cache[i] = mul(world(nodes[i].parent), lr) if nodes[i].parent >= 0 else lr
            return cache[i]
        yh = yaw_m(world(self.hips_i))
        for nm1 in [k for k in ("LeftArm", "LeftForeArm", "RightArm", "RightForeArm") if k in self.arm_down]:
            i1 = next(k for k, n_ in enumerate(nodes) if n_.name == nm1)
            i2, wd_ = self.arm_down[nm1][:2]
            tw_ = self.arm_down[nm1][2] if len(self.arm_down[nm1]) > 2 else 0.0
            bd = [x - y for x, y in zip(pos(self.brest[i2]), pos(self.brest[i1]))]
            Wd = mul(align(norm(bd), norm(wd_)), rot(self.brest[i1]))
            if tw_:
                # turn about the forearm: the shield stands upright at the side
                x, y, z = norm(wd_)
                c_, s_ = math.cos(math.radians(tw_)), math.sin(math.radians(tw_))
                Rt = [[c_ + x * x * (1 - c_), x * y * (1 - c_) - z * s_, x * z * (1 - c_) + y * s_],
                      [y * x * (1 - c_) + z * s_, c_ + y * y * (1 - c_), y * z * (1 - c_) - x * s_],
                      [z * x * (1 - c_) - y * s_, z * y * (1 - c_) + x * s_, c_ + z * z * (1 - c_)]]
                Wd = mul(Rt, Wd)
            Wd = mul(yh, Wd)
            out[i1] = euler_xyz(mul(tr(world(nodes[i1].parent)), Wd))
            cache[i1] = Wd
            if bw is not None:
                bw[i1] = Wd
            if nm1.endswith("ForeArm") and not tw_:   # (a relaxed hand: straight wrist, palm to the thigh)
                out[i2] = euler_xyz(rot(nodes[i2].local_matrix()))
            for j, n_ in enumerate(nodes):   # roll joints below at bind
                if n_.parent == i1 and "Roll" in n_.name:
                    out[j] = euler_xyz(rot(n_.local_matrix()))
                    cache[j] = mul(Wd, rot(n_.local_matrix()))
                    if bw is not None:
                        bw[j] = cache[j]
                        for k_, m_ in enumerate(nodes):   # (the hand under the roll: for the sleeves)
                            if m_.parent == j and k_ in bw:
                                bw[k_] = mul(bw[j], euler_to_m(out[k_]) if k_ in out else rot(m_.local_matrix()))

    def _foot_ik(self, mw, bw, local, trans):
        """feet on the map model's footprints: the battle legs are longer or shorter than the
        map legs times the drawing size, so copied leg rotations make longer or shorter steps
        than the map unit moves (feet slide). Each battle ankle goes to the map ankle's
        ground position / size (x, z; height of the battle FK pose), two-bone IK on thigh and
        knee with the knee kept in its plane, foot rotation unchanged."""
        n = self.b.nodes
        # battle node positions along the hierarchy from the new rotations
        P = {}
        if not hasattr(self, "leg_order"):
            self.leg_order = self.above(i for leg in self.legs for i in leg[1:])
        for i in self.leg_order:
            p = n[i].parent
            t = trans.get(i, self.tloc[i])
            if p < 0:
                P[i] = list(t)
            else:
                a, b = P[p], mul_v(bw[p], t)
                P[i] = [a[0] + b[0], a[1] + b[1], a[2] + b[2]]
        for mfoot, a, b, c in self.legs:
            A, B, C = P[a], P[b], P[c]
            mf = pos(mw[mfoot])
            T = [mf[0] / self.size, C[1], mf[2] / self.size]
            la = math.dist(A, B)
            lb = math.dist(B, C)
            if _leg:
                pa = n[a].parent
                new = _leg(A, B, C, T, la, lb, bw[a], bw[b], bw[c], bw[pa] if pa >= 0 else None)
                if new:
                    bw[a], bw[b], local[a], local[b], local[c] = new
                continue
            dv = [T[k] - A[k] for k in range(3)]
            d = math.sqrt(sum(x * x for x in dv)) or 1e-6
            d = max(abs(la - lb) + 1e-3, min(la + lb - 1e-3, d))
            uu = [x / (math.sqrt(sum(y * y for y in dv)) or 1e-6) for x in dv]
            ab = [B[k] - A[k] for k in range(3)]
            dot = sum(ab[k] * uu[k] for k in range(3))
            vv = [ab[k] - dot * uu[k] for k in range(3)]
            nv = math.sqrt(sum(x * x for x in vv))
            if nv < 1e-6:
                continue
            vv = [x / nv for x in vv]
            ca = max(-1.0, min(1.0, (la * la + d * d - lb * lb) / (2 * la * d)))
            sa = math.sqrt(1 - ca * ca)
            B2 = [A[k] + la * (ca * uu[k] + sa * vv[k]) for k in range(3)]
            T2 = [A[k] + d * uu[k] for k in range(3)]
            r1 = align(ab, [B2[k] - A[k] for k in range(3)])
            wa = mul(r1, bw[a])
            bc = [sum(r1[k][j] * (C[j] - B[j]) for j in range(3)) for k in range(3)]
            r2 = align(bc, [T2[k] - B2[k] for k in range(3)])
            wb = mul(r2, mul(r1, bw[b]))
            pa = n[a].parent
            local[a] = mul(tr(bw[pa]) if pa >= 0 else [[1, 0, 0], [0, 1, 0], [0, 0, 1]], wa)
            local[b] = mul(tr(wa), wb)
            local[c] = mul(tr(wb), bw[c])
            bw[a], bw[b] = wa, wb


# ---------------------------------------------------------------- mounted units
# Map skeletons of riders hang the rider on the mount (horse/pegasus: hip_j > body_j > hip,
# wyvern: body_d > chest_d > body); battle skeletons keep two separate trees, horse_all or
# dragon_all and human_all, with the same joint names in both. Map names are compared in
# lower case (knights: rider arms shoulder_L.., horse legs shoulder_l..; "food_r" typo).
MOUNT_JOINTS = {
    "horse": [
        ("hip_j", "Hips", None, None), ("body_j", "Spine1", None, None), ("neck_j", "Neck", None, None),
        ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
        ("hand_l", "LeftHand", "@arm_l", None),
        ("shoulder_r", "RightArm", "arm_r", "RightForeArm"), ("arm_r", "RightForeArm", "hand_r", "RightHand"),
        ("hand_r", "RightHand", "@arm_r", None),
        # hind legs (2026-12-18 review: hocks bent the wrong way): the map leg has three bones,
        # hip > hock (knee_l) > hoof; the battle leg four, UpLeg > Leg (stifle) > Foot (hock) >
        # ToeBase. The map thigh turns UpLeg (aimed at the hock, Leg keeps its bind bend), the
        # map cannon bone turns Foot, the map foot ToeBase
        ("thigh_l", "LeftUpLeg", "knee_l", "LeftFoot"), ("knee_l", "LeftFoot", "foot_l", "LeftToeBase"),
        ("foot_l", "LeftToeBase", "@knee_l", None),
        ("thigh_r", "RightUpLeg", "knee_r", "RightFoot"), ("knee_r", "RightFoot", "foot_r", "RightToeBase"),
        ("foot_r", "RightToeBase", "@knee_r", None),
        ("tail1", "Tale1", "tail2", "Tale3"), ("tail2", "Tale3", "tail3", "Tale5"), ("tail3", "Tale5", "@tail2", None),
        ("wing_l_1", "LeftWing1", "wing_l_2", "LeftWing2"), ("wing_l_2", "LeftWing2", "wing_l_3", "LeftWing4"),
        ("wing_l_3", "LeftWing4", "@wing_l_2", None),
        ("wing_r_1", "RightWing1", "wing_r_2", "RightWing2"), ("wing_r_2", "RightWing2", "wing_r_3", "RightWing4"),
        ("wing_r_3", "RightWing4", "@wing_r_2", None),
    ],
    "dragon": [
        ("body_d", "Hips", None, None), ("chest_d", "Spine2", None, None),
        ("neck1", "Neck", "neck2", "Neck1"), ("neck2", "Neck1", "neck3", "Neck2"), ("neck3", "Neck2", "@neck2", None),
        ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
        ("hand_l", "LeftHand", "@arm_l", None),
        ("shoulder_r", "RightArm", "arm_r", "RightForeArm"), ("arm_r", "RightForeArm", "hand_r", "RightHand"),
        ("hand_r", "RightHand", "@arm_r", None),
        ("wing_l1", "LeftWing_1", "wing_l2", "LeftWing_2"), ("wing_l2", "LeftWing_2", "wing_l3", "LeftWing_3"),
        ("wing_l3", "LeftWing_3", "@wing_l2", None),
        ("wing_r1", "RightWing_1", "wing_r2", "RightWing_2"), ("wing_r2", "RightWing_2", "wing_r3", "RightWing_3"),
        ("wing_r3", "RightWing_3", "@wing_r2", None),
        ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
        ("foot_l", "LeftFoot", "@knee_l", None),
        ("thigh_r", "RightUpLeg", "knee_r", "RightLeg"), ("knee_r", "RightLeg", "foot_r", "RightFoot"),
        ("foot_r", "RightFoot", "@knee_r", None),
        ("tail1", "Tale1", "tail2", "Tale3"), ("tail2", "Tale3", "tail3", "Tale5"), ("tail3", "Tale5", "@tail2", None),
    ],
}
RIDER_JOINTS = [
    ("hip", "Hips", None, None), ("body", "Hips", None, None), ("waist", "Spine", None, None),
    ("chest", "Spine1", None, None), ("head", "Neck", None, None),
    ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
    ("hand_l", "LeftHand", "@arm_l", None),
    ("shoulder_r", "RightArm", "arm_r", "RightForeArm"), ("arm_r", "RightForeArm", "hand_r", "RightHand"),
    ("hand_r", "RightHand", "@arm_r", None),
    ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
    ("foot_l", "LeftFoot", "@knee_l", None),
    ("thigh_r", "RightUpLeg", "knee_r", "RightLeg"), ("knee_r", "RightLeg", "foot_r", "RightFoot"),
    ("foot_r", "RightFoot", "@knee_r", None),
]


def _rebuild_world(scene, iw, bw0):
    """world matrices where cloth nodes take their bind LOCAL transform under the (idle-posed)
    parent: the cloth hangs from the idle body in its bind shape"""
    out = list(iw)
    nodes = scene.nodes
    for i, n in enumerate(nodes):   # parents come first in these skeletons
        nm = n.name.lower()
        if n.parent >= 0 and any(k in nm for k in CLOTH_NAMES) and "hair" not in nm:
            out[i] = _mat_mul(out[n.parent], n.local_matrix())
    return out


def _mat_mul(a, b):
    """3x4 * 3x4 (affine)"""
    r = [[sum(a[i][k] * b[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
    t = [sum(a[i][k] * b[k][3] for k in range(3)) + a[i][3] for i in range(3)]
    return [r[i] + [t[i]] for i in range(3)]


def _subtree(scene, root):
    out, stack = set(), [root]
    while stack:
        i = stack.pop()
        out.add(i)
        c = scene.nodes[i].child
        while c >= 0:
            stack.append(c)
            c = scene.nodes[c].next
    return out


# map horse skeletons with other names (2026-12-18 review: gold/silver knights and Mist's valkyrie
# kept the rider standing inside the horse): third-tier knights "hip_j1"; the valkyrie (cleric2)
# hip > body1 > neck / shoulder_f_l.. (front legs) / body (rider) > chest > ..., hind legs on hip
HORSE_ALIAS = {"hip_j1": "hip_j"}
VALKYRIE_ALIAS = {"hip": "hip_j", "body1": "body_j", "neck": "neck_j",
                  "shoulder_f_l": "shoulder_l", "arm_f_l": "arm_l", "hand_f_l": "hand_l",
                  "shoulder_f_r1": "shoulder_r", "arm_f_r1": "arm_r", "hand_f_r1": "hand_r"}


def horse_style(names):
    if "hip_j" in names or "hip_j1" in names:
        return "knight"
    if "shoulder_f_l" in names and "body1" in names and "hip" in names:
        return "valkyrie"
    return None


def mount_kind(mscene, bscene):
    names = {n.name for n in mscene.nodes}
    bnames = {n.name for n in bscene.nodes}
    if "human_all" not in bnames:
        return None
    if horse_style(names) and "horse_all" in bnames:
        return "horse"
    if "body_d" in names and "dragon_all" in bnames:
        return "dragon"
    return None


class MountRetarget(Retarget):
    def __init__(self, mscene, bscene, base, kind):
        self.m, self.b = mscene, bscene
        self.mrest = map_world(mscene)
        self.brest = bscene.world_matrices()
        mroot = {n.name: n.index for n in mscene.nodes}
        style = horse_style(set(mroot)) if kind == "horse" else None
        alias = VALKYRIE_ALIAS if style == "valkyrie" else HORSE_ALIAS
        if kind == "horse":
            mroot = dict(mroot)
            for k, v in alias.items():
                if k in mroot and v not in mroot:
                    mroot[v] = mroot[k]
        if style == "valkyrie":
            # the rider hangs on body1 as "body" (the horse root is "hip")
            body1 = mroot["body_j"]
            rider_root = next((n.index for n in mscene.nodes if n.name == "body" and n.parent == body1), None)
        else:
            rider_root = mroot.get("hip") if kind == "horse" else mroot.get("body")
        rider_m = _subtree(mscene, rider_root) if rider_root is not None else set()
        mount_m = set(range(len(mscene.nodes))) - rider_m
        broot = {n.name: n.index for n in bscene.nodes}
        rider_b = _subtree(bscene, broot["human_all"])
        mount_b = _subtree(bscene, broot["horse_all" if kind == "horse" else "dragon_all"])

        def names(scene, sub, norm, al=None):
            d = {}
            for i in sorted(sub):
                k = scene.nodes[i].name
                if al and k in al:
                    k = al[k]
                if norm:
                    k = k.lower().replace("food", "foot")
                d[k] = i   # duplicates (pegasus rider "chest" > "chest"): the deeper one wins
            if norm and "head" not in d and "face" in d:
                d["head"] = d["face"]   # gold knights: the rider's head joint is "face"
            return d
        self.pairs = []
        self.mi, self.bi = {}, {}
        for joints, ms, bs in ((MOUNT_JOINTS[kind], mount_m, mount_b), (RIDER_JOINTS, rider_m, rider_b)):
            mi, bi = names(mscene, ms, True, alias if ms is mount_m and kind == "horse" else None), names(bscene, bs, False)
            cs = {}
            for mj, bj, mc, bc in joints:
                if mj not in mi or bj not in bi or any(p[1] == bi[bj] for p in self.pairs):
                    continue
                c = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
                if mc and mc.startswith("@"):
                    c = cs.get(mc[1:], c)
                elif mc and mc in mi and bc in bi:
                    dm = [a - b for a, b in zip(pos(self.mrest[mi[mc]]), pos(self.mrest[mi[mj]]))]
                    db = [a - b for a, b in zip(pos(self.brest[bi[bc]]), pos(self.brest[bi[bj]]))]
                    c = align(db, dm)
                cs[mj] = c
                self.pairs.append((mi[mj], bi[bj], c))
        mount_root_m = mroot.get("hip_j" if kind == "horse" else "body_d")
        mount_hips = min((i for i in mount_b if bscene.nodes[i].name == "Hips"), default=None)
        rider_hips = min((i for i in rider_b if bscene.nodes[i].name == "Hips"), default=None)
        mh = pos(self.mrest[mount_root_m])[1] if mount_root_m is not None else 0.0
        self.hscale = pos(self.brest[mount_hips])[1] / mh if mount_hips is not None and abs(mh) > 1e-3 else 1.0
        # base translations: the battle idle's riding pose (rider sits on the mount), not the bind
        # pose (rider standing at the origin)
        b0 = base.sample(base.start_frame) if base is not None else {}

        def base_t(bi):
            v = list(bscene.nodes[bi].values[6:9])
            for ch, x in b0.get(bi, {}).get("values", {}).items():
                if 6 <= ch <= 8:
                    v[ch - 6] = x
            return v
        self.roots = []
        if mount_root_m is not None and mount_hips is not None:
            self.roots.append((mount_root_m, mount_hips, base_t(mount_hips)))
        if rider_root is not None and rider_hips is not None:
            self.roots.append((rider_root, rider_hips, base_t(rider_hips)))
        # the rider is tiny next to the battle mount on the map: scale the rider tree at
        # its hips (constant scale channels on that track; skinning follows the bone matrices)
        self.fold_wings = False
        self.mounted = True
        # wyverns are drawn at WYVERN_SIZE: their riders get scaled up to infantry height
        rs = FOOT_SIZE / WYVERN_SIZE if kind == "dragon" else RIDER_SCALE
        self.scaled = {rider_hips: rs} if rider_hips is not None else {}
        if os.environ.get("BM_SCALE_NODE") and rider_hips is not None:   # (test: where a scale shows in game)
            self.scaled = {bscene.nodes[rider_hips].parent if os.environ["BM_SCALE_NODE"] == "up" else min(i for i in rider_b if bscene.nodes[i].name == os.environ["BM_SCALE_NODE"]): rs}
        self._finish(base)
        # the rider sits on the saddle (2026-12-18 review: riders floated in front of or behind the
        # saddle, or sank into the horse, whenever the mount's hips moved or turned): the rider hips
        # follow the battle saddle joint (mount Spine1 / Spine2) with the battle idle's offset, plus
        # the map rider's own movement against the map saddle (bobbing while walking)
        self.seat = None
        msad = mroot.get("body_j" if kind == "horse" else "chest_d")
        bsad = min((i for i in mount_b if bscene.nodes[i].name == ("Spine1" if kind == "horse" else "Spine2")), default=None)
        if SEAT_FOLLOW and None not in (msad, bsad, rider_root, rider_hips):
            iw = bscene.world_matrices(b0) if b0 else self.brest
            off = [a - b for a, b in zip(pos(iw[rider_hips]), pos(iw[bsad]))]
            r_idle = rot(iw[bsad])
            off = [sum(r_idle[j][k] * off[j] for j in range(3)) for k in range(3)]   # in the saddle frame
            self.seat = (msad, rider_root, bsad, rider_hips, off)

    def frame(self, pose, ik=False):
        out, trans = super().frame(pose, ik)
        if not self.seat:
            return out, trans
        msad, mrid, bsad, bhip, off = self.seat
        mw = self.mw
        n = self.b.nodes
        # battle world rotations / positions from the new local rotations and translations
        R, P = {}, {}
        if not hasattr(self, "seat_order"):
            self.seat_order = self.above((bsad, n[bhip].parent))
        for i in self.seat_order:
            p = n[i].parent
            if i in out:
                lr = euler_to_m(out[i])
            else:
                lr = self.restl[i]
            t = trans.get(i, self.tloc[i])
            if p < 0:
                R[i], P[i] = lr, list(t)
            else:
                R[i] = mul(R[p], lr)
                a, b = P[p], mul_v(R[p], t)
                P[i] = [a[0] + b[0], a[1] + b[1], a[2] + b[2]]
        tgt = [P[bsad][k] + sum(R[bsad][k][j] * off[j] for j in range(3)) for k in range(3)]
        # map rider against the map saddle, change from the rest pose, in world axes
        dm = mul(rot(mw[msad]), tr(rot(self.mrest[msad])))
        rest_rel = [a - b for a, b in zip(pos(self.mrest[mrid]), pos(self.mrest[msad]))]
        now_rel = [a - b for a, b in zip(pos(mw[mrid]), pos(mw[msad]))]
        bob = [now_rel[k] - sum(dm[k][j] * rest_rel[j] for j in range(3)) for k in range(3)]
        tgt = [tgt[k] + self.hscale * bob[k] for k in range(3)]
        p = n[bhip].parent
        if p >= 0:
            d = [tgt[k] - P[p][k] for k in range(3)]
            trans[bhip] = [sum(R[p][j][k] * d[j] for j in range(3)) for k in range(3)]
        else:
            trans[bhip] = tgt
        return out, trans


# ---------------------------------------------------------------- laguz beast / dragon forms
# Transformed laguz have their own map folders (bea_ti, bird_ha, dragon_w, ...) and battle
# models without hands (tiger, hawk, ddraW). Joint lists per body type; right side mirrored.
def _mirror(js):
    out = list(js)
    for mj, bj, mc, bc in js:
        r = lambda x: x if x is None else (x.replace("_l", "_r").replace("L_", "R_").replace("Left", "Right"))
        if any(k in (mj or "") for k in ("_l", "L_")):
            out.append((r(mj), r(bj), r(mc) if mc and not mc.startswith("@") else ("@" + r(mc[1:]) if mc else None), r(bc)))
    return out


BEAST_JOINTS = {
    "beast": _mirror([
        ("hip", "Hips", None, None), ("Bodyup_J0", "Spine1", None, None), ("Bodyup_J1", "Neck", None, None),
        ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
        ("hand_l", "LeftHand", "@arm_l", None),
        ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
        ("foot_l", "LeftFoot", "toe_l", "LeftToeBase"), ("toe_l", "LeftToeBase", "@foot_l", None),
        ("tail1", "Tale1", "tail2", "Tale3"), ("tail2", "Tale3", "tail3", "Tale5"), ("tail3", "Tale5", "@tail2", None),
    ]),
    "bird": _mirror([
        ("Body_J", "Hips", None, None),
        ("L_wing1", "LeftWing1", "L_wing2", "LeftWing6"), ("L_wing2", "LeftWing6", "L_wing3", "LeftWing2"),
        ("L_wing3", "LeftWing2", "L_wing4", "LeftWing3"), ("L_wing4", "LeftWing3", "L_wing5", "LeftWing4"),
        ("L_wing5", "LeftWing4", "@L_wing4", None),
        ("Feather_tail_J1", "tale_0", "Feather_tail_J2", "tale_1"),
    ]),
    "dragon": _mirror([
        # neck not mapped (round-2 review: with the map neck the head hung toward the chest; the
        # battle idle holds the neck up and the head looking forward)
        ("hip", "Hips", None, None), ("bleast", "Spine2", None, None),
        ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
        ("hand_l", "LeftHand", "@arm_l", None),
        ("wing1_l", "LeftWing_1", "wing2_l", "LeftWing_2"), ("wing2_l", "LeftWing_2", "wing3_l", "LeftWing_3"),
        ("wing3_l", "LeftWing_3", "@wing2_l", None),
        ("tight_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "heel_l", "LeftFoot"),
        ("heel_l", "LeftFoot", "toe_l", "LeftToeBase"), ("toe_l", "LeftToeBase", "@heel_l", None),
    ]),
}
_LEGS = [
    ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
    ("hand_l", "LeftHand", "@arm_l", None),
    ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
    ("foot_l", "LeftFoot", "toe_l", "LeftToeBase"), ("toe_l", "LeftToeBase", "@foot_l", None),
    ("tail1", "Tale1", "tail2", "Tale3"), ("tail2", "Tale3", "tail3", "Tale5"), ("tail3", "Tale5", "@tail2", None),
]
# cats (hip > body > chest > head) and the lion king (body > chest > Face_J0)
BEAST_JOINTS["cat"] = _mirror([("hip", "Hips", None, None), ("body", "Spine", None, None),
                               ("chest", "Spine2", None, None), ("head", "Neck", None, None)] + _LEGS)
BEAST_JOINTS["lion"] = _mirror([("body", "Hips", None, None), ("chest", "Spine2", None, None),
                                ("Face_J0", "Neck", None, None)] + _LEGS)
# herons: no LeftWing6 in the battle wing chain, long neck
BEAST_JOINTS["heron"] = _mirror([
    ("Body_J", "Hips", None, None),
    ("Neck_J", "Neck", "Neck_J2", "Neck1"), ("Neck_J2", "Neck1", "Neck_J4", "Neck2"), ("Neck_J4", "Neck2", "@Neck_J2", None),
    ("L_wing1", "LeftWing1", "L_wing2", "LeftWing2"), ("L_wing2", "LeftWing2", "L_wing3", "LeftWing3"),
    ("L_wing3", "LeftWing3", "L_wing4", "LeftWing4"), ("L_wing4", "LeftWing4", "L_wing5", "LeftWing5"),
    ("L_wing5", "LeftWing5", "@L_wing4", None),
    ("Feather_tail_J1", "tale_0", "Feather_tail_J2", "tale_1"),
])
# Rafiel's heron walks on the ground: legs, four wing bones on the map, a neck of five in battle
BEAST_JOINTS["heron_walk"] = _mirror([
    ("Body_J", "Hips", None, None),
    ("Neck_J", "Neck", "Neck_J1", "Neck1"), ("Neck_J1", "Neck1", "Neck_J2", "Neck2"), ("Neck_J2", "Neck2", "Neck_J3", "Neck3"),
    ("Neck_J3", "Neck3", "Neck_J4", "Neck4"), ("Neck_J4", "Neck4", "@Neck_J3", None),
    ("thigh_l", "LeftUpLeg", "knee_l", "LeftFoot"), ("knee_l", "LeftFoot", "foot_l", "LeftToeBase"), ("foot_l", "LeftToeBase", None, None),
    ("Feather_tail_J1", "tale_0", "Feather_tail_J2", "tale_1"),
])
BEAST_JOINTS["heron_sing"] = BEAST_JOINTS["heron_walk"] + _mirror([
    ("L_wing1", "LeftWing1", "L_wing2", "LeftWing2"), ("L_wing2", "LeftWing2", "L_wing3", "LeftWing3"),
    ("L_wing3", "LeftWing3", "L_wing4", "LeftWing4"), ("L_wing4", "LeftWing4", "@L_wing3", None),
])
# clips of a fight on the map (REVIEW "cape_attack")
ATTACK_CLIPS = ("atk", "arc", "mag", "tack", "avoid", "damage", "flip")
BEAST_ROOT = {"heron_walk": "Body_J", "beast": "hip", "bird": "Body_J", "dragon": "hip", "cat": "hip", "lion": "body", "heron": "Body_J"}


def extent_ratio(mscene, bscene):
    """largest skinning-joint extent of the map skeleton / of the battle skeleton"""
    def ext(sc):
        W = sc.world_matrices()
        P = [pos(W[n.index]) for n in sc.nodes if n.file_flags & 2]
        return max(max(p[k] for p in P) - min(p[k] for p in P) for k in range(3)) if P else 1.0
    b = ext(bscene)
    return ext(mscene) / b if b > 1e-3 else 1.0


def beast_kind(mscene, bscene):
    names = {n.name for n in mscene.nodes}
    if any(n.name in ("_r_hand_", "_l_hand_") for n in bscene.nodes):
        return None
    if "Bodyup_J0" in names:
        return "beast"
    if "Body_J" in names and "thigh_l" in names and "L_wing1" in names:
        return "heron_walk"
    if "Body_J" in names and "L_wing1" in names:
        return "bird" if any(n.name == "LeftWing6" for n in bscene.nodes) else "heron"
    if "thigh_l" in names and "tail1" in names and "Face_J0" in names:
        return "lion"
    if "thigh_l" in names and "tail1" in names and "hip" in names:
        return "cat"
    if "bleast" in names:
        return "dragon"
    return None


def unwrap(seq):
    out, prev = [], None
    for v in seq:
        if prev is not None:
            while v - prev > 180:
                v -= 360
            while v - prev < -180:
                v += 360
        out.append(v)
        prev = v
    return out


unwrap = gmodel._FAST.get("unwrap", unwrap)


# ---------------------------------------------------------------- .ga writer (s16 keys)
def sort_tracks(raw):
    """a finished .ga with its track records in node order (see write_ga)"""
    n, off = struct.unpack_from(">II", raw, 0x1C)
    rec = [raw[off + 16 * i:off + 16 * i + 16] for i in range(n)]
    return raw[:off] + b"".join(sorted(rec, key=lambda r: r[:4])) + raw[off + 16 * n:]


def key_tables(tracks, frames):
    """the track, curve and key tables of a .ga: tracks as for write_ga"""
    tbuf, cbuf, kbuf = bytearray(), bytearray(), bytearray()
    ncurve = nkey = 0
    buf = bytearray(4 * len(frames) + 4)
    at = ctypes.addressof(ctypes.c_char.from_buffer(buf))
    for node, flags, chans in tracks:
        tbuf += struct.pack(">IIII", node, flags, ncurve, len(chans))
        for ch in sorted(chans):
            vals = chans[ch]
            fast = _curve(vals, frames, at) if _curve and type(vals) is list and vals else None
            if fast:
                shift, last, n, raw = fast
                cbuf += struct.pack(">HBBHHI", ch, shift, 0, last, n, nkey)
                kbuf += raw
                nkey += n
                ncurve += 1
                continue
            mx = max(abs(v) for v in vals) or 1.0
            shift = 0
            while shift < 15 and mx * (1 << (shift + 1)) < 32000:
                shift += 1
            keys = []
            for f, v in zip(frames, vals):
                raw = int(round(v * (1 << shift)))
                if keys and len(keys) >= 2 and keys[-1][1] == raw and keys[-2][1] == raw:
                    keys[-1] = (f, raw)   # flat run: move the last key
                else:
                    keys.append((f, raw))
            cbuf += struct.pack(">HBBHHI", ch, shift, 0, keys[-1][0], len(keys), nkey)
            for f, raw in keys:
                kbuf += struct.pack(">hh", f, raw)
            nkey += len(keys)
            ncurve += 1
    return tbuf, cbuf, kbuf


def write_ga(src, tracks, start, end):
    """src: original GAnim (header values, event blocks); tracks: [(node, flags, {ch: [v per frame]})]"""
    # by node number: while two motions are blended the game merges their track lists (rA
    # fn_8000BEA8) and takes a joint out of order for missing: shields, capes, hair and fingers
    # jumped to the bind pose at every change of motion (review of 2026-12-26: Meg's shield)
    tracks = sorted(tracks, key=lambda t: t[0])
    frames = list(range(start, end + 1))
    tbuf, cbuf, kbuf = key_tables(tracks, frames)
    curves_off = 0x30 + len(tbuf)
    keys_off = curves_off + len(cbuf)
    body = bytearray(0x30) + tbuf + cbuf + kbuf
    while len(body) % 32:
        body.append(0)
    raw = src.raw
    ev_off = 0
    kept = []
    if src.has_events and src.event_off:
        # copy the event region (list nodes + blocks, after the keys in every map motion)
        lo = src.event_off
        for t, p in src.events:
            lo = min(lo, p)
        delta = len(body) - lo
        tail = bytearray(raw[lo:])
        # keep only the event blocks (type 5: sounds, hit timing). Type 0 (node visibility, scale
        # 0 by node index, fn_8000DB10), 6 and 9 (material alpha / UV by material index) name
        # nodes and materials of the MAP model: on the battle model they hid wings and hands.
        kept = []
        o = src.event_off
        while o:
            typ, ptr, nxt = struct.unpack_from(">III", raw, o)
            if typ == 5:
                kept.append((o, typ, ptr))
            o = nxt
        for k, (o, typ, ptr) in enumerate(kept):
            nxt = kept[k + 1][0] + delta if k + 1 < len(kept) else 0
            struct.pack_into(">III", tail, o - lo, typ, ptr + delta, nxt)
        if kept:
            ev_off = kept[0][0] + delta
            body += tail
    struct.pack_into(">IIB3xIIiiIIIII", body, 0, ev_off, 0, len(kept) if ev_off else 0, src.flags,
                     src.unk10, start, end, len(tracks), 0x30, curves_off, 0, keys_off)
    return bytes(body)


def columns(frames):
    """[{joint: three numbers}, one per frame] -> {joint: one list per axis}"""
    out = _columns(frames) if _columns else None
    if out is None:
        out = {}
        for d in frames:
            for i, e in d.items():
                out.setdefault(i, []).append(e)
        out = {i: [list(c) for c in zip(*v)] for i, v in out.items()}
    return out


_columns, _leg, _cloth = (gmodel._FAST.get(k) for k in ("columns", "leg", "cloth"))


def retarget_anim(rt, anim, ik=False, yaw=0.0):
    start, end = anim.start_frame, anim.end_frame
    per, trans, scl = [], [], {}
    hips = next((i for i, n in enumerate(rt.b.nodes) if n.name == "Hips"), None) if yaw else None
    if hips is not None:
        a_ = math.radians(yaw)
        ry = [[math.cos(a_), 0, math.sin(a_)], [0, 1, 0], [-math.sin(a_), 0, math.cos(a_)]]
    for f in range(start, end + 1):
        out, tr_ = rt.frame(anim.sample(f, True) if type(anim) is gmodel.GAnim else anim.sample(f), ik)
        if getattr(rt, "arm_src", None):
            sa, idx = rt.arm_src
            n_ = max(1, end - start)
            fs = sa.start_frame + round((f - start) * (sa.end_frame - sa.start_frame) / n_)
            ss = sa.sample(fs)
            for i, j in idx.items():
                v = ss.get(j, {}).get("values", {})
                if all(k in v for k in (3, 4, 5)):
                    out[i] = [v[3], v[4], v[5]]
        if hips is not None and hips in out:
            # review: turn the standing model (Lucia, Mia: their stance faced front-left)
            out[hips] = euler_xyz(mul(ry, euler_to_m(out[hips])))
        for i, v in getattr(rt, "frame_scale", {}).items():
            scl.setdefault(i, []).append(v)
        per.append(out)
        trans.append(tr_)
    per, trans = columns(per), columns(trans)
    tracks = []
    for i in sorted(set(per) | set(trans) | set(scl) | set(getattr(rt, "scaled", {}))):
        chans = {}
        if i in per:
            chans.update({3 + k: unwrap(per[i][k]) for k in range(3)})
        if i in trans:
            chans.update({6 + k: trans[i][k] for k in range(3)})
        flags = (0x10 if i in per else 0) | (0x20 if i in trans else 0)
        if i in getattr(rt, "scaled", {}):
            chans.update({k: [rt.scaled[i]] * (end - start + 1) for k in range(3)})
            flags |= 0x8
        elif i in scl:
            chans.update({k: scl[i] for k in range(3)})
            flags |= 0x8
        tracks.append((i, flags, chans))
    n = end - start + 1
    done = {i: k for k, (i, _, _) in enumerate(tracks)}
    # round-2 review: Spine1/Spine2/Neck/_head_ had no track at all, so the game kept them from
    # the battle idle (head turned toward the enemy, ~60 degrees sideways). Write them at bind.
    if HEAD_NODES:
        nodes = rt.b.nodes
        for hi, hn in enumerate(nodes):
            if hn.name.lower() not in HEAD_NODES:
                continue
            j = hi
            # (Hips too: without a Hips track (swordmasters) the game kept the battle idle's
            # turned hips, while frame() posed everything from Hips at bind)
            while j >= 0 and nodes[j].name != "all":
                if j not in done and j not in rt.held:
                    # (Danved's Sentinel model: Spine2 and Neck have a joint orient; written on
                    # top of it, the upper body tipped over and the shield stood above his head)
                    e = track_euler(nodes[j], rot(nodes[j].local_matrix()))
                    tracks.append((j, 0x10, {3 + k: [e[k]] * n for k in range(3)}))
                    done[j] = len(tracks) - 1
                j = nodes[j].parent
    for i, e in getattr(rt, "fixed_rot", {}).items():
        t_ = (i, 0x10, {3 + k: [e[k]] * n for k in range(3)})
        if i in done:
            tracks[done[i]] = t_
        else:
            tracks.append(t_)
            done[i] = len(tracks) - 1
    for i in getattr(rt, "bind_nodes", []):
        if i not in done and i not in rt.held:
            e = euler_xyz(rot(rt.b.nodes[i].local_matrix()))
            tracks.append((i, 0x10, {3 + k: [e[k]] * n for k in range(3)}))
            done[i] = len(tracks) - 1
    for i, t in sorted(rt.held.items()):
        if i in done:
            # cloth roots turned per frame (frame(): CLOTH): the held track adds its other channels
            j, fl, ch_ = tracks[done[i]]
            for ch, v in t["values"].items():
                if ch not in ch_:
                    ch_[ch] = [v] * n
            tracks[done[i]] = (j, fl | t["flags"], ch_)
            continue
        tracks.append((i, t["flags"], {ch: [v] * n for ch, v in t["values"].items()}))
    return write_ga(anim, tracks, start, end)


class ArmFrom:
    """review: the left arm of another map model's motion of the same name (round-3: Sothe's
    raised left arm -> Whisper's, "natürliche Pose wie bei Sothe Whisper-Klasse")"""
    NAMES = ("shoulder_l", "arm_l", "hand_l", "_l_hand_")

    def __init__(self, anim, ms, files, other, name):
        self.anim, self.start_frame, self.end_frame = anim, anim.start_frame, anim.end_frame
        self.other = None
        try:
            om = motions(files, other)
            src = om.get(name) or om.get(name.split("_")[0] + "_1.ga")
            os_ = gmodel.GScene(open_pack(os.path.join(files, "ymu", other, "pack.cmp")).get("skeleton.g"))
        except Exception:  # noqa: BLE001
            return
        if src is None:
            return
        self.other = gmodel.GAnim(src)
        oi = {n.name: n.index for n in os_.nodes}
        self.map = [(n.index, oi[n.name]) for n in ms.nodes if n.name in self.NAMES and n.name in oi]

    def __getattr__(self, k):
        return getattr(self.anim, k)

    def sample(self, f):
        p = self.anim.sample(f)
        if self.other is None:
            return p
        s, e, o = self.start_frame, self.end_frame, self.other
        fo = o.start_frame + (round((f - s) * (o.end_frame - o.start_frame) / (e - s)) if e > s else 0)
        q = o.sample(fo)
        for mi, oi in self.map:
            if oi in q:
                p[mi] = q[oi]
            else:
                p.pop(mi, None)
        return p


def review_hand(rt, rv):
    """review: turn the battle left hand (and its shield) about the forearm ("arm") or the hand's
    own x/y/z axis in the battle rest pose, by degrees (round-3: Aran's shield lay flat,
    Tauroneo's stood above his head)"""
    st = rv.get("shield_turn")
    if st and os.environ.get("BM_SHIELD_TURN"):
        st = [(a[0], float(a[1:])) for a in os.environ["BM_SHIELD_TURN"].split(",")]
    if st:
        # round 5 (Aran: turning the whole hand bent the wrist): turn only the shield node
        # under the hand, the wrist stays straight
        nodes = rt.b.nodes
        for i, n in enumerate(nodes):
            if n.name.lower() in ("tate", "_shield_") and (n.name == "tate" or not any(m.name == "tate" for m in nodes)):
                R = rot(n.local_matrix())
                for axis, deg in st:
                    k = "xyz".index(axis)
                    c_, s_ = math.cos(math.radians(deg)), math.sin(math.radians(deg))
                    M = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
                    a, b = [(1, 2), (2, 0), (0, 1)][k]
                    M[a][a], M[a][b], M[b][a], M[b][b] = c_, -s_, s_, c_
                    # (about the hand's own axis: through the nodes between hand and shield)
                    C = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
                    q = n.parent
                    while q >= 0 and nodes[q].name != "LeftHand":
                        C = mul(rot(nodes[q].local_matrix()), C)
                        q = nodes[q].parent
                    R = mul(mul(tr(C), mul(M, C)), R)
                rt.fixed_rot = getattr(rt, "fixed_rot", {})
                rt.fixed_rot[i] = euler_xyz(R)
                break
    wt = rv.get("weapon_turn")
    if os.environ.get("BM_WEAPON_TURN"):
        wt = [(a[0], float(a[1:])) for a in os.environ["BM_WEAPON_TURN"].split(",")]
    if wt:
        # round 6 (pegasus knight: the lance's butt went back through the cape): turn the
        # weapon node in the right hand about its own axes
        for i, n in enumerate(rt.b.nodes):
            if n.name == "_r_hand_":
                R = rot(n.local_matrix())
                for axis, deg in wt:
                    k = "xyz".index(axis)
                    c_, s_ = math.cos(math.radians(deg)), math.sin(math.radians(deg))
                    M = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
                    a, b = [(1, 2), (2, 0), (0, 1)][k]
                    M[a][a], M[a][b], M[b][a], M[b][b] = c_, -s_, s_, c_
                    R = mul(R, M)
                rt.fixed_rot = getattr(rt, "fixed_rot", {})
                rt.fixed_rot[i] = euler_xyz(R)
                break
    turn = rv.get("hand_turn")
    if not turn or "LeftHand" not in rt.bi:
        return
    bh = rt.bi["LeftHand"]
    for axis, deg in turn:
        if axis == "arm" and "LeftForeArm" in rt.bi:
            ax = norm([a - b for a, b in zip(pos(rt.brest[bh]), pos(rt.brest[rt.bi["LeftForeArm"]]))])
        else:
            r0 = rot(rt.brest[bh])
            k = "xyz".index(axis)
            ax = [r0[0][k], r0[1][k], r0[2][k]]
        c_, s_ = math.cos(math.radians(deg)), math.sin(math.radians(deg))
        x, y, z = ax
        R = [[c_ + x * x * (1 - c_), x * y * (1 - c_) - z * s_, x * z * (1 - c_) + y * s_],
             [y * x * (1 - c_) + z * s_, c_ + y * y * (1 - c_), y * z * (1 - c_) - x * s_],
             [z * x * (1 - c_) - y * s_, z * y * (1 - c_) + x * s_, c_ + z * z * (1 - c_)]]
        rt.pairs = [((m_, b_, mul(c, R)) if b_ == bh else (m_, b_, c)) for m_, b_, c in rt.pairs]


def motions(files, mid):
    d = os.path.join(files, "ymu", mid)
    out = {}
    for n, b in open_pack(os.path.join(d, "pack.cmp")).items():
        if n.endswith(".ga"):
            out[n] = b
    for n in sorted(os.listdir(d)):
        if n.endswith(".ga"):
            out[n] = open(os.path.join(d, n), "rb").read()
    return out


# ---------------------------------------------------------------- map model -> battle model
def _str(b, off):
    try:
        return b.str_at_ptr(off) if off in b.pointer_set else None
    except Exception:
        return None


# 2026-12-10: Izuka's map model looks better than his battle model -> keeps it
KEEP_MAP = {"summoner"}
# event folder -> plan key of the same unit's regular folder
EXTRA_NAMED = {"bea_li_k": {"lionS": ["bea_li_s"], "lionJ": ["bea_li_g"]}}
EVENT_FOLDERS = {"thief2_s_no": "thief2_s", "armor_2_ta_ev": "armor_2_ta~"}


def build_mapping(files):
    """Like the game picks a battle unit, for every map model folder ymu/<dir>/:
    FE10Anim.cms FE10AnimData: AID -> map texture name (ymu/<dir>/<tex>.tpl);
    FE10Battle.cms FE10BAnimData: (AID, PID, JID) -> battle unit name (AID match, else the
    generic record of a class whose FE10Data animation set is that AID);
    FE10BUnit: battle unit -> zu/<model>/, FE10BTex: its textures (first = own army).
    Returns {dir: {"zu", "tex": {map tpl: battle tpl}, "aid", "unit"}}."""
    an = isbin.ISBin(__import__("lz10").load(os.path.join(files, "FE10Anim.cms")))
    bt = isbin.ISBin(__import__("lz10").load(os.path.join(files, "FE10Battle.cms")))
    jobs = fe10data.parse_jobs(fe10data.load(os.path.join(files, "FE10Data.cms")))
    aid_tex = {}
    for p in sorted(an.pointer_set):
        a = _str(an, p)
        if a and a.startswith("AID_") and p + 0x10 <= len(an.data):
            t = _str(an, p + 0xC)
            if t:
                aid_tex[a] = t
    end = min(o for n, o in bt.labels.items() if o > 0)
    banim = []
    for o in range(4, end - 0x13, 0x14):
        rec = [_str(bt, o + k) for k in (0, 4, 8, 0xC)]
        if rec[3]:
            banim.append(rec)
    by_aid, by_jid = {}, {}
    for aid, pid, jid, unit in banim:
        if aid and aid not in by_aid:
            by_aid[aid] = unit
        if jid and not aid and not pid and jid not in by_jid:
            by_jid[jid] = unit
    # a class record whose AID names no animation set of FE10Anim (Izuka: AID_SHAMAN2 +
    # JID_SUMMONER -> izka, while his map set is AID_SUMMONER): the record of that class
    for aid, pid, jid, unit in banim:
        if jid and aid and not pid and aid not in aid_tex and jid not in by_jid:
            by_jid[jid] = unit
    jid_of_aid = {}
    for j in jobs:
        if j.get("anim"):
            jid_of_aid.setdefault(j["anim"], []).append(j["jid"])
    ob, ot = bt.labels["FE10BUnit"], bt.labels["FE10BTex"]
    units, t, i = {}, ot + 4, 0
    while True:
        e = ob + 4 + 0x154 * i
        name, model = _str(bt, e), _str(bt, e + 4)
        if name is None:
            break
        n = bt.data[e + 0x14D]
        tex = [(_str(bt, t + 8 * k), _str(bt, t + 8 * k + 4)) for k in range(n)]
        t += 8 * n
        units[name] = (model, tex)
        i += 1

    # FE10BTex rows keyed by a PID (PID_JELD -> zu/solU/jeld.tpl): the unit's own colours in
    # the generic battle model (Jarod's purple Halberdier, Rommitana, Rao, Laberthon); the
    # PID comes from the person whose animation sets name the AID
    pids_of_aid, job_of_pid = {}, {}
    for pr in fe10data.parse_persons(fe10data.load(os.path.join(files, "FE10Data.cms"))):
        job_of_pid[pr["pid"]] = pr.get("job")
        for a2 in pr.get("anims") or []:
            if a2:
                pids_of_aid.setdefault(a2, []).append(pr["pid"])

    def btex(u, aid, zu, tx=None):
        rows = units[u][1]
        have = [v for k, v in rows if v and os.path.exists(os.path.join(files, "zu", zu, v + ".tpl"))]
        pids = pids_of_aid.get(aid, [])
        own = next((v for k, v in rows if k in pids and v in have), None)
        if own:
            return own
        # army colour by the map texture's suffix (knight_sp_d -> knilL_d), if the unit lists it
        suf = "_" + tx.rsplit("_", 1)[1] if tx and "_" in tx else None
        if suf and zu + suf in have:
            return zu + suf
        return have[0] if have else None

    def unit_of(aid):
        if aid in by_aid:
            return by_aid[aid]
        for jid in jid_of_aid.get(aid, []):
            if jid in by_jid:
                return by_jid[jid]
        return None

    def unit_by_pid(aid):
        # a named unit's set without a battle record of its own (AID_SOLDIER_2_J, Jarod): the
        # game takes the generic record of the person's class (only adds textures to a folder
        # another set already maps; the person's class here is the one FE10Data starts with)
        for pid in pids_of_aid.get(aid, []):
            if job_of_pid.get(pid) in by_jid:
                return by_jid[job_of_pid[pid]]
        return None
    ymu = os.path.join(files, "ymu")
    out = {}
    for d in sorted(os.listdir(ymu)):
        if not os.path.exists(os.path.join(ymu, d, "pack.cmp")):
            continue
        tpls = {f[:-4] for f in os.listdir(os.path.join(ymu, d)) if f.endswith(".tpl")}
        for n, _ in open_pack(os.path.join(ymu, d, "pack.cmp")).items():
            if n.endswith(".tpl"):
                tpls.add(n[:-4])
        cands = []
        for aid, tx in aid_tex.items():
            if tx in tpls:
                u = unit_of(aid)
                if u in units and units[u][0] and os.path.exists(os.path.join(files, "zu", units[u][0], "pack.cmp")):
                    # prefer the animation set named like the folder (armor_2_ta: AID_ARMOR2_TA,
                    # Tauroneo, not the generic AID_ARMOR2 that shares the folder)
                    named = aid[4:].replace("_", "").lower() == d.replace("_", "").lower()
                    cands.append((not named, tx != d, aid, tx, u))
        if not cands:
            continue
        cands.sort()
        _, _, aid, tx, u = cands[0]
        zu = units[u][0]
        texmap = {}
        for _, _, a2, tx2, u2 in cands:
            if units[u2][0] == zu and tx2 not in texmap:
                bt_tex = btex(u2, a2, zu, tx2)
                if bt_tex:
                    texmap[tx2] = bt_tex
        for a2, tx2 in sorted(aid_tex.items()):
            if tx2 in tpls and tx2 not in texmap and unit_of(a2) is None:
                u2 = unit_by_pid(a2)
                if u2 in units and units[u2][0] == zu:
                    bt_tex = btex(u2, a2, zu, tx2)
                    if bt_tex:
                        texmap[tx2] = bt_tex
        # colour variants without an animation set of their own (archer1_b, ...): the battle
        # texture with the same suffix (arcL_b) if there is one, else the main one
        main_tex = texmap.get(tx) or next(iter(texmap.values()), None)
        for t2 in sorted(tpls):
            if not main_tex:
                break
            suf = t2[len(d):] if t2.startswith(d) else ""
            # "_re" = Crimean rebels on the map, "_h" in the battle data (PID_REBELLION*)
            alt = zu + ("_h" if suf == "_re" else suf)
            if suf and os.path.exists(os.path.join(files, "zu", zu, alt + ".tpl")):
                texmap[t2] = alt
            elif t2 not in texmap:
                texmap[t2] = main_tex
        # a folder shared by a named unit and generic ones (armor_2_ta: Tauroneo + generic
        # generals): picked by the folder name, only the named unit's own textures get the
        # battle model; every other unit of the folder keeps its map model ("only")
        named_pick = not cands[0][0] and "一般" not in u   # "一般" = generic in the unit names
        own = {tx2 for _, _, a2, tx2, u2 in cands if units[u2][0] == zu}
        only = named_pick and any(units[u2][0] != zu for _, _, a2, tx2, u2 in cands)
        if only:
            # the generic units of the folder (generic generals in Tauroneo's folder) get the
            # battle model of their own class (play-test: every enemy with a battle model); the named
            # unit's set goes to the virtual folder ymu/<dir>~/ (units.txt key "<dir>~")
            # (only generic classes: Fiona's and Geoffrey's folders share textures of two named
            # units and keep the named-only plan)
            gen = [c for c in cands if units[c[4]][0] != zu and "一般" in c[4]]
            if not gen:
                out[d + "~"] = {"zu": zu, "tex": {k: v for k, v in texmap.items() if k in own}, "aid": aid,
                                "unit": u, "only": True, "dir": d}
                continue
            gen.sort()
            gzu = units[gen[0][4]][0]
            gtex = {}
            for _, _, a2, tx2, u2 in gen:
                if units[u2][0] == gzu and tx2 not in gtex:
                    bt_tex = btex(u2, a2, gzu, tx2)
                    if bt_tex:
                        gtex[tx2] = bt_tex
            gmain = next(iter(gtex.values()), None)
            for t2 in sorted(tpls):
                if t2 not in own and t2 not in gtex and gmain:
                    gtex[t2] = gmain
            out[d] = {"zu": gzu, "tex": gtex, "aid": gen[0][2], "unit": gen[0][4], "only": False}
            out[d + "~"] = {"zu": zu, "tex": {k: v for k, v in texmap.items() if k in own}, "aid": aid,
                            "unit": u, "only": True, "dir": d}
            continue
        out[d] = {"zu": zu, "tex": texmap, "aid": aid, "unit": u, "only": only}
        # named units with their own battle model in a folder the generic ones lead (Aran,
        # PID_BRAD, AID_SOLDIER_BL in soldier1: zu/solLb; with the generic solL he wore red
        # Begnion armour): only their textures get it, from the virtual folder ymu/<dir>~/
        named = [c for c in cands if units[c[4]][0] != zu and "一般" not in c[4]]
        # several named units in one folder (bea_ca: Ranulf, Lethe, Lyre; bea_li_k: Caineghis,
        # Skrimir, Giffca): the first battle model keeps "<dir>~", the others get "<dir>~<zu>" (lower case: the game lower-cases DVD paths)
        # (2026-12-18 review: Lethe, Lyre, Mordecai, Muarim wore the generic cat/tiger)
        if named and not only:
            seen = []
            for c in named:
                if units[c[4]][0] not in seen:
                    seen.append(units[c[4]][0])
            for k, nzu in enumerate(seen):
                ntex, first = {}, None
                for _, _, a2, tx2, u2 in named:
                    if units[u2][0] == nzu and tx2 not in ntex:
                        bt_tex = btex(u2, a2, nzu, tx2)
                        if bt_tex:
                            ntex[tx2] = bt_tex
                            first = first or (a2, u2)
                if ntex:
                    out[d + "~" + ("" if k == 0 else nzu.lower())] = {"zu": nzu, "tex": ntex, "aid": first[0],
                                                              "unit": first[1], "only": True, "dir": d}
    # event-only folders of a named unit (cutscene models: Sothe without weapons, Tauroneo in the
    # 1-8 tent talk): the battle model of the unit's regular folder, every texture of the event
    # folder onto its main battle texture
    # named laguz the unit data does not tie to their battle model (Skrimir, Giffca as lions:
    # zu/lionS, zu/lionJ): same set as the folder's named unit, their own model and texture
    for d, extra in EXTRA_NAMED.items():
        base = out.get(d + "~")
        for zu, texs in extra.items():
            if base and os.path.exists(os.path.join(files, "zu", zu, zu + ".tpl")):
                out[d + "~" + zu.lower()] = dict(base, zu=zu, tex={t: zu for t in texs})
    for d, src in EVENT_FOLDERS.items():
        if d in out or src not in out or not os.path.exists(os.path.join(ymu, d, "pack.cmp")):
            continue
        p = out[src]
        main = next(iter(p["tex"].values()), p["zu"])
        tex = {f[:-4]: main for f in os.listdir(os.path.join(ymu, d)) if f.endswith(".tpl")}
        out[d] = {"zu": p["zu"], "tex": tex, "aid": p["aid"], "unit": p["unit"], "only": False}
    # event figures (FE10Data PID_<X>_EV, PID_<X>2_EV ...) have animation sets of their own
    # (AID_ARMOR2_TA_EV in ymu/armor_2_ta_ev/): their plans take the review rules of the same
    # person's regular plan (Tauroneo's size, Sothe's arm), like the PoR port maps PID_X_EV to PID_X
    for d, src in event_sources(an, files, out).items():
        if d in out and src in out and src != d:
            out[d]["src"] = src
    # the goddess's army (Part IV and the endgame) is gold: "_sei" on the map, "_s" in the battle
    # data (PID_APOSTLE*), generals one texture per weapon (armU_ssw/_ssp/_sax)
    for p in out.values():
        for t in p["tex"]:
            if t.endswith("_sei"):
                stem = re.sub(r"_[a-z]$", "", p["tex"][t])   # knilU_b (the unit's first army) -> knilU
                gold = [s for s in (stem + "_s", stem + "_ssw")
                        if os.path.exists(os.path.join(files, "zu", p["zu"], s + ".tpl"))]
                if gold:
                    p["tex"][t] = gold[0]
    for d in KEEP_MAP:
        out.pop(d, None)
    return out


def event_sources(an, files, out):
    """{event folder: plan key of the person's regular folder} for every event person of
    FE10Data whose animation set lies in another folder than the regular person's set of the
    same slot. FE10AnimData record: +0 AID, +0xC map texture, +0x10 model record (+0 folder)."""
    aid_dir = {}
    for p in sorted(an.pointer_set):
        a = _str(an, p)
        if a and a.startswith("AID_") and p + 0x14 <= len(an.data) and p + 0x10 in an.pointer_set:
            r = int.from_bytes(an.data[p + 0x10:p + 0x14], "big")
            d, t = _str(an, r), _str(an, p + 0xC)
            if d and t:
                aid_dir.setdefault(a, (d, t))
    persons = {pr["pid"]: pr for pr in fe10data.parse_persons(fe10data.load(os.path.join(files, "FE10Data.cms")))}

    def key_of(aid):
        if aid not in aid_dir:
            return None
        d, t = aid_dir[aid]
        named = sorted(k for k in out if k.startswith(d + "~") and t in out[k]["tex"])
        if named:
            return named[0]
        return d if d in out and t in out[d]["tex"] else None
    res = {}
    for pid, pr in persons.items():
        if not pid.endswith("_EV"):
            continue
        reg = persons.get(re.sub(r"(\d+(_\d+)?)?_EV$", "", pid))
        if not reg:
            continue
        ra = reg.get("anims") or []
        for i, a in enumerate(pr.get("anims") or []):
            if not a or a not in aid_dir:
                continue
            cands = ([ra[i]] if i < len(ra) and ra[i] else []) + [x for x in ra if x]
            src = next((k for k in map(key_of, cands) if k), None)
            if src and aid_dir[a][0] != src.split("~")[0]:
                res.setdefault(aid_dir[a][0], src)
    return res


def battle_paks(files, zu):
    d = os.path.join(files, "zu", zu)
    return sorted((f[:-4] for f in os.listdir(d) if f.endswith(".pak")), key=lambda w: (w in ("ms", "no"), w))


# ---------------------------------------------------------------- check image (stick figures)
def sheet(path, items):
    """items: [(scene, pose, scale)] drawn as stick figures, front view, one cell each"""
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "port", "playtest"))
    import img
    cw, ch = 200, 260
    W, H = cw * len(items), ch
    px = bytearray(b"\xff" * (W * H * 3))

    def put(x, y, col):
        if 0 <= x < W and 0 <= y < H:
            o = (y * W + x) * 3
            px[o:o + 3] = col

    def line(a, b, col):
        n = int(max(abs(b[0] - a[0]), abs(b[1] - a[1]))) + 1
        for t in range(n + 1):
            put(int(a[0] + (b[0] - a[0]) * t / n), int(a[1] + (b[1] - a[1]) * t / n), col)
    for k, (scene, pose, s, side) in enumerate(items):
        w = map_world(scene, pose)
        for n in scene.nodes:
            if n.parent < 0 or not (n.file_flags & 0x2):
                continue
            pa, pb = pos(w[n.parent]), pos(w[n.index])
            if scene.nodes[n.parent].parent < 0:
                continue
            ax = 2 if side else 0
            a = (k * cw + cw / 2 + pa[ax] * s, ch - 10 - pa[1] * s)
            b = (k * cw + cw / 2 + pb[ax] * s, ch - 10 - pb[1] * s)
            line(a, b, b"\x20\x40\xc0" if not side else b"\xc0\x40\x20")
    img.write_png(img.Img(W, H, bytes(px)), path)


def main(argv=None, todo=None):
    """todo: what build_mapping gives, for a caller that has it (build_battle_models.py)"""
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("out")
    ap.add_argument("--files", default=os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                                     "..", "..", "orig", "RFEE01", "files"))
    ap.add_argument("--units", help="only these: <map model>=<battle model>[:<weapon pak>],... "
                                    "(default: every map model the battle data maps)")
    ap.add_argument("--only", help="comma list of map models (with the automatic mapping)")
    ap.add_argument("--min-joints", type=int, default=12,
                    help="skip models with fewer mapped joints (beasts, dragons, mounts)")
    ap.add_argument("--sheet", help="PNG with stick figures (map motion vs retargeted) for a check")
    ap.add_argument("--sheet-motion", default="wait_1.ga")
    a = ap.parse_args(argv)
    figs = []
    if a.units:
        todo = {}
        for item in a.units.split(","):
            mid, bid = item.split("=")
            todo[mid] = {"zu": bid.partition(":")[0], "tex": {}, "pak": bid.partition(":")[2]}
    else:
        todo = todo or build_mapping(a.files)
        if a.only:
            todo = {k: v for k, v in todo.items() if k.split("~")[0] in a.only.split(",")}
    os.makedirs(a.out, exist_ok=True)
    lines = []
    for mid, m in sorted(todo.items()):
        bid = m["zu"]
        rvk = mid if mid in REVIEW else m.get("src", mid)   # event folders: the person's rules
        mdir = m.get("dir", mid)   # "<dir>~": named unit of a shared folder (virtual folder in the port)
        try:
            ms = gmodel.GScene(open_pack(os.path.join(a.files, "ymu", mdir, "pack.cmp")).get("skeleton.g"))
            bs = gmodel.GScene(open_pack(os.path.join(a.files, "zu", bid, "pack.cmp")).get("skeleton.g"))
        except Exception as e:  # noqa: BLE001
            print("%s <- %s: skipped (%s)" % (mid, bid, e))
            continue
        for n_ in bs.nodes if any(n.name == "_waist" for n in bs.nodes) else ():
            n_.name = WAIST_NAMES.get(n_.name, n_.name)
        paks = ([m["pak"]] if m.get("pak") else []) + [p for p in battle_paks(a.files, bid) if p != "no"] + ["no"]
        if any(n.name == "_bwu_" for n in ms.nodes) and "bw" in paks:
            # map archers hold a bow: the bow motions (Shinon's battle model also has "bg")
            paks.insert(0, "bw")
        base, weapon = None, ""
        for w in paks:
            pk = os.path.join(a.files, "zu", bid, w + ".pak")
            if os.path.exists(pk):
                try:
                    base = gmodel.GAnim(pack.Pack(open(pk, "rb").read()).get("pois_%s.ga" % w))
                    weapon = w
                    break
                except KeyError:
                    pass
        bkind = beast_kind(ms, bs)
        if not bkind and not any(n.name in ("_r_hand_", "_l_hand_") for n in bs.nodes):
            print("%s <- %s: skipped (no hand nodes and no known beast skeleton: keeps the map model)" % (mid, bid))
            continue
        try:
            kind = mount_kind(ms, bs)
            Retarget.cloth_bind = bool(REVIEW.get(rvk, {}).get("cloth_bind"))
            Retarget.cloth_r4 = bool(REVIEW.get(rvk, {}).get("cloth_r4"))
            Retarget.cape_back = float(os.environ.get("BM_CAPE_BACK", REVIEW.get(rvk, {}).get("cape_back", 0.0)))
            Retarget.cape_close = REVIEW.get(rvk, {}).get("cape_close")
            Retarget.cloth_held = bool(REVIEW.get(rvk, {}).get("cloth_held"))   # (round 7: Black Knight, cloth as in round 1)
            Retarget.cape_on_back = bool(REVIEW.get(rvk, {}).get("cape_on_back"))
            Retarget.cloth_spread = REVIEW.get(rvk, {}).get("cloth_spread")
            Retarget.cape_follow = REVIEW.get(rvk, {}).get("cape_follow")
            Retarget.cape_always = bool(REVIEW.get(rvk, {}).get("cape_always"))
            Retarget.flies = bool(REVIEW.get(rvk, {}).get("flies"))
            Retarget.sleeve_rigid = bool(REVIEW.get(rvk, {}).get("sleeve_rigid"))
            if bkind:
                rt = Retarget(ms, bs, base, BEAST_JOINTS[bkind], (BEAST_ROOT[bkind], "Hips"))
            elif kind:
                rt = MountRetarget(ms, bs, base, kind)
            else:
                sh = None
                wp = None
                trails = None
                try:
                    mp = open_pack(os.path.join(a.files, "ymu", mdir, "pack.cmp"))
                    bp = open_pack(os.path.join(a.files, "zu", bid, "pack.cmp"))
                    mmodel = gmodel.GModel(mp.get("body.gs"))
                    sh = (map_shield(ms, mmodel, ms.world_matrices()),
                          battle_shield(bs, gmodel.GModel(bp.get("body.gs")), base))
                    wp = map_weapon(ms, mmodel, ms.world_matrices())
                    if WING_ROLL and wing_joints(ms, bs):
                        trails = wing_trails(ms, mmodel, bs, gmodel.GModel(bp.get("body.gs")))
                        print("  %s: wing trails %s" % (mid, [t and [[round(x, 2) for x in d] for d in t] for t in trails]))
                except Exception as e:  # noqa: BLE001
                    print("  %s: no shield check (%s)" % (mid, e))
                rv0 = REVIEW.get(rvk, {})
                if rv0.get("flip_weapon") and wp:
                    wp = [-x for x in wp]   # review: the weapon tip points the other way
                rt = Retarget(ms, bs, base, shields=None if rv0.get("no_shield") else sh, weapon=wp,
                              wings=rv0.get("wings"), trails=trails)
        except Exception as e:  # noqa: BLE001
            print("%s <- %s: skipped (%s)" % (mid, bid, e))
            continue
        rv = REVIEW.get(rvk, {})
        if rv.get("rider") and getattr(rt, "scaled", None):
            rt.scaled = {k: rv["rider"] for k in rt.scaled}
        review_hand(rt, rv)
        if rv.get("hide_wings"):
            # round-3 review (Rafiel: "Flügel einklappen wie beim Original"): the map model shows
            # no wings (folded under the cloak); the battle wing roots are scaled to nothing
            bn = rt.b.nodes
            for i, n_ in enumerate(bn):
                if "wing" in n_.name.lower() and not (n_.parent >= 0 and "wing" in bn[n_.parent].name.lower()):
                    rt.scaled[i] = 0.001
        if rv.get("arm_down") and isinstance(rt, Retarget):
            nm_ = {n_.name: k_ for k_, n_ in enumerate(rt.b.nodes)}
            rt.hips_i = nm_.get("Hips")
            rt.arm_down = {"LeftArm": (nm_["LeftForeArm"], ARM_DOWN_UPPER), "LeftForeArm": (nm_["LeftHand"], ARM_DOWN_FORE, ARM_TWIST)}
        if rv.get("arm_r_rest") and isinstance(rt, Retarget):
            # round 5 (Soren: the right arm stood out bent with an open hand, the map model's
            # knife hold): standing, the right arm hangs relaxed at the side
            nm_ = {n_.name: k_ for k_, n_ in enumerate(rt.b.nodes)}
            rt.hips_i = nm_.get("Hips")
            rt.arm_rest_r = {"RightArm": (nm_["RightForeArm"], [-0.25, -1.0, 0.0]),
                             "RightForeArm": (nm_["RightHand"], [-0.15, -1.0, 0.35])}
            if rv.get("arm_r_rest") == "both":   # (Rafiel: both arms clear of the robe)
                rt.arm_rest_r.update({"LeftArm": (nm_["LeftForeArm"], [0.3, -1.0, 0.0]),
                                      "LeftForeArm": (nm_["LeftHand"], [0.2, -1.0, 0.35])})
                rt.arm_rest_r["RightArm"] = (nm_["RightForeArm"], [-0.3, -1.0, 0.0])
                rt.arm_rest_r["RightForeArm"] = (nm_["RightHand"], [-0.2, -1.0, 0.35])
            if rv.get("arm_r_rest") == "left":   # (Heather: her left hand stood at her hair)
                rt.arm_rest_r = {"LeftArm": (nm_["LeftForeArm"], [0.25, -1.0, 0.0]),
                                 "LeftForeArm": (nm_["LeftHand"], [0.15, -1.0, 0.35])}
            if rv.get("arm_r_rest") in ("in", "in_all"):
                # round 6 (Ilyana, Rafiel: arms close to the body, under the cloak as on the map)
                ux, fx, fz = [float(v) for v in os.environ.get("BM_ARM_IN", "0.1,0.05,0.3").split(",")]
                rt.arm_rest_r = {"LeftArm": (nm_["LeftForeArm"], [ux, -1.0, 0.0]),
                                 "LeftForeArm": (nm_["LeftHand"], [fx, -1.0, fz]),
                                 "RightArm": (nm_["RightForeArm"], [-ux, -1.0, 0.0]),
                                 "RightForeArm": (nm_["RightHand"], [-fx, -1.0, fz])}
            if isinstance(rv.get("arm_r_rest"), list) or os.environ.get("BM_ARM_R"):
                # round 9 (Black Knight: the raised sword arm looked odd from the left, the
                # sword may sit closer to the body): explicit upper / forearm directions
                v_ = rv.get("arm_r_rest") if isinstance(rv.get("arm_r_rest"), list) else \
                    [float(x) for x in os.environ["BM_ARM_R"].split(",")]
                rt.arm_rest_r = {"RightArm": (nm_["RightForeArm"], list(v_[0:3])),
                                 "RightForeArm": (nm_["RightHand"], list(v_[3:6]))}
            rt.arm_rest_all = rv.get("arm_r_rest") in ("in_all", "left")
        if len(rt.pairs) < a.min_joints:
            print("%s <- %s: skipped (%d joints mapped)" % (mid, bid, len(rt.pairs)))
            continue
        od = os.path.join(a.out, mid)
        os.makedirs(od, exist_ok=True)
        n = 0
        # round 6 (Danved as Sentinel, Ilyana as Thunder Mage: the retargeted standing pose
        # looked twisted): battle_motions = no standing files, the game plays the battle motions instead.
        # Except the walk clips: the mage and lance paks have no "move", the game then showed the
        # standing pose and the unit slid over the map (Ilyana, Danved; 2026-12-22)
        sing = None
        for name, raw in motions(a.files, mdir).items():
            # (2026-12-26: only the standing clips; the battle scene's own spell motion threw Ilyana
            # two tiles back out of the picture, so attacks are the retargeted map motions again)
            if rv.get("battle_motions") and name.startswith(("wait", "twait", "poise")):
                continue
            try:
                anim = gmodel.GAnim(raw)
                # walk clips: feet on the map footprints (frame(ik=True), _foot_ik)
                rt.javelin_clip = isinstance(rt, Retarget) and rt.javelin_turned(anim)
                if getattr(rt, "arm_rest_r", None):
                    rt.arm_down = None if name.startswith(("move", "walk")) and not getattr(rt, "arm_rest_all", False) else rt.arm_rest_r
                if rv.get("arm_l_from") and (rv.get("arm_l_all") or name.startswith(("wait", "twait"))):
                    anim = ArmFrom(anim, ms, a.files, rv["arm_l_from"], name)
                rt.arm_src = None
                if rv.get("battle_arm_l_from"):
                    # round 5 (Tauroneo: his map arm is a rigid part that lifts the shield over
                    # the head on the battle arm): the battle left arm of another generated unit
                    src_mid, src_zu = rv["battle_arm_l_from"]
                    sp = os.path.join(a.out, src_mid, name)
                    if os.path.exists(sp):
                        sbs = gmodel.GScene(open_pack(os.path.join(a.files, "zu", src_zu, "pack.cmp")).get("skeleton.g"))
                        snm = {n_.name: k_ for k_, n_ in enumerate(sbs.nodes)}
                        idx = {i: snm[n_.name] for i, n_ in enumerate(rt.b.nodes)
                               if n_.name in snm and n_.name.startswith(("LeftShoulder", "LeftArm", "LeftForeArm", "LeftHand"))
                               and not n_.name.startswith(("LeftHandThumb", "LeftHandIndex", "LeftHandMiddle", "LeftHandRing", "LeftHandPinky"))}
                        rt.arm_src = (gmodel.GAnim(open(sp, "rb").read()), idx)
                rt.attacks = False
                if rv.get("cape_attack"):
                    rt.attacks = name.startswith(ATTACK_CLIPS)
                    rt.cape_follow = rv["cape_attack"] if rt.attacks else None
                rs = rt
                if bkind == "heron_walk" and name.startswith(("mag", "rod")):
                    # Rafiel's heron sings with open wings on the map (standing they stay folded)
                    rs = sing = sing or Retarget(ms, bs, base, BEAST_JOINTS["heron_sing"], (BEAST_ROOT[bkind], "Hips"))
                data = retarget_anim(rs, anim, name.startswith(("move", "walk")),
                                     rv.get("stand_yaw", 0.0) if name.startswith(("wait", "twait", "poise")) else 0.0)
                gmodel.GAnim(data)   # parses
            except Exception as e:  # noqa: BLE001
                print("  %s/%s: %s" % (mid, name, e))
                continue
            open(os.path.join(od, name), "wb").write(data)
            n += 1
            if a.sheet and name == a.sheet_motion and len(figs) < 18:
                mid_f = (anim.start_frame + anim.end_frame) // 2
                ra = gmodel.GAnim(data)
                for f in (anim.start_frame, mid_f):
                    figs.append((ms, anim.sample(f), 9, False))
                    figs.append((bs, ra.sample(f), 9 / rt.hscale, False))
        tex = ",".join("%s=%s" % kv for kv in sorted(m["tex"].items()))
        # size on the map: the battle model is drawn rt.hscale times smaller than the map model
        # (hip/mount heights), so it gets 1/hscale (1.8 for people, ~1.2 for riders)
        # one factor per kind keeps the battle models' own size differences (a general is bigger
        # than a myrmidon in battle and should stay so on the map): people 1.8 (map models are
        # ~1.8x the battle height on average), riders 1.15 (mounts are big in battle)
        size = MOUNT_SIZE if isinstance(rt, MountRetarget) else FOOT_SIZE
        if isinstance(rt, MountRetarget) and kind == "dragon":
            size = WYVERN_SIZE   # wyverns are long in battle: two tiles at the rider size
        if bkind:   # laguz beast forms: battle beasts are about as big as the map ones
            size = BEAST_SIZE
            if bkind in ("beast", "cat", "lion"):
                # quadrupeds: as big as the map beast relative to its skeleton extent (wolves
                # are longer on the map, their tail reaches into the next tile)
                size = max(BEAST_SIZE, BEAST_SIZE * extent_ratio(ms, bs))
                if bkind == "beast":   # wolves/tigers: the map beast's tail reaches into the
                    size *= 1.15       # next tile (play-test, Volug)
        size *= rv.get("size", 1.0)
        lines.append("%s=%s:%s*%.2f%s%s%s" % (mid, bid, weapon, size, ("^%.2f" % rv["weapon"]) if rv.get("weapon") else "",
                                              "!" if m.get("only") else "",
                                            (";" + tex) if tex else ""))
        print("%s <- %s (%s): %d motions, %d joints mapped, %d held, hip scale %.3f" % (
            mid, bid, m.get("unit", ""), n, len(rt.pairs), len(rt.held), rt.hscale), flush=True)
    # units.txt: the map models this folder covers, for the port (battlemodels.cpp):
    # <map model>=<battle model>:<weapon pak>[*<scale>][!][;<map tpl>=<battle tpl>,...]
    # "!": only units wearing one of the listed map textures get the battle model
    with open(os.path.join(a.out, "units.txt"), "w", encoding="utf-8", newline="\n") as f:
        f.write("# generated by tools/mods/battle_retarget.py\n")
        f.write("\n".join(lines) + "\n")
    if a.sheet and figs:
        sheet(a.sheet, figs)


if __name__ == "__main__":
    main()
