#!/usr/bin/env python3
"""Battle stances for the "battle-models" mod: which units stand and run on the map with the motions
of the battle scene instead of the retargeted map motions (review of 2026-12-26, one choice per form:
standing with a weapon, standing without, running).

  battle_stances.py MOTIONS_DIR --files DISC_FILES [--only KEY,...]

MOTIONS_DIR is the folder battle_retarget.py wrote (units.txt = map model -> battle model). Adds
  <key>/bat_stand_<w>.ga   standing with weapon type w (the battle paks' own names: sw sp ax bw ja
                           ha ms kn kt mg rd bg cr); "any" = every other weapon; "no" = unarmed
  <key>/bat_move_any.ga, bat_move_<w>.ga   running
The game (port/rvl-extra/battlemodels.cpp fe10_bm_motion) plays them in place of wait / move, a
missing file means the map motion. Standing clips are copies; those marked "t" are turned to the
facing the map model has (chest like the original, face straight ahead). Running clips are resampled
to the step length of the map (rate) and get the map motion's sounds and dust at their own steps.
Pure Python, no packages. Game data: never commit the output.
"""
import argparse
import functools
import math
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import battle_retarget as br  # noqa: E402
from battle_retarget import gmodel, pack  # noqa: E402

# folder key: (choice, running rate, options). Choice = standing armed, standing unarmed, running:
# 3 = battle motion, 2 = map motion on the battle model, 0 = the form carries no weapon
STANCES = {
    "mikaya1": ("323", 0, ""),   # Micaiah, Light Mage
    "mikaya2": ("333", 1.5, ""),   # Micaiah, Light Sage
    "mikaya3": ("223", 1.5, ""),   # Micaiah, Light Priestess
    "sworder1_e": ("333", 1.5, ""),   # Edward, Myrmidon
    "sworder2_e": ("333", 1.3, "t"),   # Edward, Swordmaster
    "sworder3_e": ("333", 1.3, "t"),   # Edward, Trueblade
    "archer1_le": ("333", 0, ""),   # Leonardo, Archer
    "archer2_le": ("333", 0, ""),   # Leonardo, Sniper
    "archer3_le": ("333", 0, ""),   # Leonardo, Marksman
    "fighter1_n": ("223", 1.5, ""),   # Nolan, Fighter
    "fighter2_n": ("333", 1.5, ""),   # Nolan, Warrior
    "fighter3_n": ("333", 1.5, ""),   # Nolan, Reaver
    "thief2_s": ("333", 1.3, ""),   # Sothe, Rogue
    "thief3_s": ("333", 1.3, ""),   # Sothe, Whisper
    "priest_f1": ("333", 1.55, ""),   # Laura, Priest
    "priest2_f": ("333", 1.5, ""),   # Laura, Bishop
    "priest3_f": ("333", 1.5, ""),   # Laura, Saint
    "magef": ("333", 0, ""),   # Ilyana, Thunder Mage
    "mage2_t_e": ("333", 0, ""),   # Ilyana, Thunder Sage
    "mage3_e": ("333", 0, "t"),   # Ilyana, Arch Sage
    "soldier1~": ("333", 1.5, ""),   # Aran, Soldier
    "soldier2_bl": ("333", 1.5, ""),   # Aran, Halberdier
    "soldier3_bl": ("333", 1.5, ""),   # Aran, Sentinel
    "armor1_m": ("333", 2.5, ""),   # Meg, Armr Sword
    "armor2_m": ("333", 3, ""),   # Meg, Sword Gen
    "armor3_m": ("333", 3, ""),   # Meg, Marshall
    "olugh": ("033", 0, ""),   # Volug, Wolf (Menschengestalt)
    "bea_wo_o": ("033", 0, ""),   # Volug, Wolf (verwandelt)
    "d_knight1_j": ("333", 1, ""),   # Jill, Dracoknight
    "d_knight2_j": ("333", 1, ""),   # Jill, Dragonmaster
    "d_knight3_j": ("333", 1, ""),   # Jill, Dragonlord
    "sworder2_z": ("223", 1.3, ""),   # Zihark, Swordmaster
    "sworder3_z": ("223", 1.3, ""),   # Zihark, Trueblade
    "knight1_sp_ｆ": ("333", 1.3, ""),   # Fiona, Lance Kn
    "knight2_f~": ("333", 1.3, ""),   # Fiona, Lance Pal
    "knight3_f~": ("333", 1.3, ""),   # Fiona, Silver Knight
    "nike": ("033", 0, ""),   # Nailah, Wolf Queen
    "bea_wo_n": ("033", 0, ""),   # Nailah, Wolf
    "bird_he_ra": ("032", 0, ""),   # Rafiel, Heron (verwandelt)
    "mage2_t_p": ("333", 0, "t"),   # Pelleas, Dark Sage
    "mage3_p": ("333", 0, ""),   # Pelleas, Arch Sage
    "erincia_p": ("333", 1, ""),   # Elincia, Queen
    "sworder2_r": ("223", 1.2, ""),   # Lucia, Swordmaster
    "sworder3_r": ("223", 1.5, ""),   # Lucia, Trueblade
    "knight2_j~": ("333", 1.3, ""),   # Geoffrey, Lance Pal
    "knight3_j~": ("333", 1.3, ""),   # Geoffrey, Silver Knight
    "mage3_u": ("333", 0, ""),   # Bastian, Arch Sage
    "nealuchi": ("033", 0, ""),   # Nealuchi, Raven (Menschengestalt)
    "bird_cr~crowne": ("033", 0, ""),   # Nealuchi, Raven (verwandelt)
    "learne": ("033", 0, ""),   # Leanne, Heron (Menschengestalt)
    "bird_he_re": ("033", 0, ""),   # Leanne, Heron (verwandelt)
    "p_knight2_m": ("333", 1, ""),   # Marcia, Falconknight
    "p_knignt3_m": ("333", 1, ""),   # Marcia, Seraph Kn
    "d_knight2_h": ("333", 1, ""),   # Haar, Dragonmaster
    "d_knight3_h": ("333", 1, ""),   # Haar, Dragonlord
    "thief2_h": ("333", 1.3, ""),   # Heather, Rogue
    "thief3_h": ("333", 1.3, ""),   # Heather, Whisper
    "knight2_ax_k": ("333", 1.3, ""),   # Kieran, Axe Paladin
    "knight3_k": ("333", 1.3, ""),   # Kieran, Gold Knight
    "knight2_s": ("333", 0, ""),   # Astrid, Bow Paladin
    "knight3_s": ("333", 0, ""),   # Astrid, Silver Knight
    "knight2_sw_m": ("333", 1.3, ""),   # Makalov, Blade Pal
    "knight3_m": ("333", 1.3, ""),   # Makalov, Gold Knight
    "bea_ca~catr": ("033", 0, ""),   # Lethe, Cat (verwandelt)
    "mordy": ("033", 0, ""),   # Mordecai, Tiger (Menschengestalt)
    "bea_ti~tigermo": ("033", 0, ""),   # Mordecai, Tiger (verwandelt)
    "lord2": ("333", 1.35, ""),   # Ike, Hero
    "knight2_t": ("333", 1.3, ""),   # Titania, Axe Paladin
    "knight3_t": ("333", 1.3, ""),   # Titania, Gold Knight
    "mage2_w_s": ("333", 0, ""),   # Soren, Wind Sage
    "mage3_s": ("333", 0, ""),   # Soren, Arch Sage
    "cleric": ("333", 1.5, ""),   # Mist, Cleric
    "cleric2": ("333", 1.3, ""),   # Mist, Valkyrie
    "archer3_l": ("333", 0, ""),   # Rolf, Marksman
    "fighter2_b": ("333", 1.5, ""),   # Boyd, Warrior
    "fighter3_b": ("333", 1.5, ""),   # Boyd, Reaver
    "knight2_o": ("333", 1.3, ""),   # Oscar, Lance Pal
    "knight3_o": ("333", 1.3, ""),   # Oscar, Silver Knight
    "priest2_k": ("333", 1.65, ""),   # Rhys, Bishop
    "priest3_k": ("333", 1.5, ""),   # Rhys, Saint
    "archer2_c": ("333", 0, ""),   # Shinon, Sniper
    "archer3_c": ("333", 0, ""),   # Shinon, Marksman
    "sworder2_w": ("333", 1.2, ""),   # Mia, Swordmaster
    "sworder3_w": ("333", 1.5, "t"),   # Mia, Trueblade
    "bea_ca~": ("033", 0, ""),   # Ranulf, Cat (verwandelt)
    "bea_ti~": ("033", 0, ""),   # Kyza, Tiger (verwandelt)
    "lire": ("033", 0, ""),   # Lyre, Cat (Menschengestalt)
    "bea_ca~catli": ("033", 0, ""),   # Lyre, Cat (verwandelt)
    "rieusion": ("033", 0, ""),   # Reyson, Heron (Menschengestalt)
    "bird_he_r": ("033", 0, ""),   # Reyson, Heron (verwandelt)
    "janaff": ("033", 0, ""),   # Janaff, Hawk (Menschengestalt)
    "bird_ha~": ("033", 0, ""),   # Janaff, Hawk (verwandelt)
    "vulci": ("033", 0, ""),   # Ulki, Hawk (Menschengestalt)
    "bird_ha~hawkv": ("033", 0, ""),   # Ulki, Hawk (verwandelt)
    "mage3_c": ("333", 0, ""),   # Calill, Arch Sage
    "mage2_f_t": ("333", 0, "t"),   # Tormod, Fire Sage
    "mwarim": ("033", 0, ""),   # Muarim, Tiger (Menschengestalt)
    "bea_ti~tigermw": ("033", 0, ""),   # Muarim, Tiger (verwandelt)
    "soldier2_u": ("333", 1.5, ""),   # Danved, Halberdier
    "soldier3_u": ("333", 1.5, ""),   # Danved, Sentinel
    "sworder3_s": ("333", 1.3, "t"),   # Stefan, Trueblade
    "p_knight2_t": ("333", 1, ""),   # Tanith, Falconknight
    "p_knignt3_t": ("333", 1, ""),   # Tanith, Seraph Kn
    "p_knight2_s": ("333", 1, ""),   # Sigrun, Falconknight
    "p_knignt3_s": ("333", 1, ""),   # Sigrun, Seraph Kn
    "nesara": ("033", 0, ""),   # Naesala, Raven King
    "bird_cr_n": ("033", 0, ""),   # Naesala, Raven
    "tibarn": ("033", 0, ""),   # Tibarn, Hawk King (Menschengestalt)
    "bird_ha_t": ("033", 0, ""),   # Tibarn, Hawk King (verwandelt)
    "thief3_v": ("333", 1.3, ""),   # Volke, Assassin
    "skrimir": ("033", 0, ""),   # Skrimir, Lion (Menschengestalt)
    "bea_li_k~lions": ("033", 0, ""),   # Skrimir, Lion (verwandelt)
    "sanaki": ("333", 0, "t"),   # Sanaki, Empress
    "dragon_k": ("033", 0, ""),   # Kurthnaga, Black Dragon
    "ena": ("033", 0, ""),   # Ena, Red Dragon (Menschengestalt)
    "dragon_p": ("033", 0, ""),   # Ena, Red Dragon (verwandelt)
    "kainegis": ("033", 0, ""),   # Caineghis, Lion King
    "bea_li_k~": ("033", 0, ""),   # Caineghis, Lion
    "giffca": ("033", 0, ""),   # Giffca, Lion
    "bea_li_k~lionj": ("033", 0, ""),   # Giffca, Giffca
    "knight3_l": ("333", 1.41, ""),   # Renning, Gold Knight
    "priest3_o": ("333", 1.5, ""),   # Oliver, Saint
    "nasir": ("033", 0, ""),   # Nasir, White Dragon (Menschengestalt)
    "dragon_n": ("033", 0, ""),   # Nasir, White Dragon (verwandelt)
    "dra_g": ("033", 0, ""),   # Gareth, Red Dragon (Menschengestalt)
    "dragon_g": ("033", 0, ""),   # Gareth, Red Dragon (verwandelt)
    "vize": ("033", 0, ""),   # Vika, Raven (Menschengestalt)
    "bird_cr~": ("033", 0, ""),   # Vika, Raven (verwandelt)
    "cepheran": ("333", 1.5, ""),   # Lehran, Chancellor
    # the enemies (and Nephenee), review of 2026-12-26, second page; the last three: other looks of Meg, Gareth and Sothe
    "soldier2_f": ("333", 1.5, ""),   # Nephenee, Halberdier
    "soldier3_f": ("333", 1.5, ""),   # Nephenee, Sentinel
    "soldier1": ("223", 1.5, ""),   # Soldat, Soldier
    "soldier2": ("333", 1.5, ""),   # Soldat, Halberdier
    "sworder1": ("333", 1.5, ""),   # Schwertkämpfer, Myrmidon
    "sworder2": ("333", 1.3, "t"),   # Schwertkämpfer, Swordmaster
    "fighter1": ("223", 1.5, ""),   # Axtkämpfer, Fighter
    "fighter2": ("333", 1.5, ""),   # Axtkämpfer, Warrior
    "barbarian": ("223", 1.5, ""),   # Bandit, Bandit
    "archer1": ("332", 0, ""),   # Bogenschütze, Archer
    "archer2": ("332", 0, ""),   # Bogenschütze, Sniper
    "thief1": ("333", 1.3, ""),   # Dieb, Thief
    "thief2": ("333", 1.3, ""),   # Dieb, Rogue
    "zelgius": ("332", 3, ""),   # Zelgius, General
    "knight1_sw": ("333", 1.3, ""),   # Reiter, Sword Knight
    "knight1_sp": ("333", 1.3, ""),   # Reiter, Lance Knight
    "knight1_ax": ("333", 1.3, ""),   # Reiter, Axe Knight
    "knight1_bw": ("332", 0, ""),   # Reiter, Bow Knight
    "knight2_sw": ("333", 1.3, ""),   # Reiter, Blade Paladin
    "knight2_sp": ("333", 1.3, ""),   # Reiter, Lance Paladin
    "knight2_ax": ("333", 1.3, ""),   # Reiter, Axe Paladin
    "knight2_bw": ("332", 0, ""),   # Reiter, Bow Paladin
    "p_knight1": ("333", 1, ""),   # Pegasusritter, Pegasus Knight
    "p_knight2": ("333", 1, ""),   # Pegasusritter, Falcon Knight
    "d_knight1": ("333", 1, ""),   # Drachenritter, Dracoknight
    "d_knight2": ("333", 1, ""),   # Drachenritter, Dragonmaster
    "mage1_f": ("332", 0, ""),   # Magier, Fire Mage
    "mage1_t": ("332", 0, ""),   # Magier, Thunder Mage
    "mage1_w": ("332", 0, ""),   # Magier, Wind Mage
    "mage2_f": ("332", 0, "t"),   # Magier, Fire Sage
    "mage2_t": ("332", 0, "t"),   # Magier, Thunder Sage
    "mage2_w": ("332", 0, "t"),   # Magier, Wind Sage
    "druid": ("332", 0, ""),   # Dunkelmagier, Druid
    "priest1": ("333", 1.5, ""),   # Priester, Priest
    "priest2": ("333", 1.5, ""),   # Priester, Bishop
    "priest3_h": ("333", 1.5, ""),   # Hetzel, Saint
    "priest3_l": ("332", 0, ""),   # Lekain, Saint
    "bea_ca": ("332", 0, ""),   # Katze, verwandelt
    "bea_ti": ("332", 0, ""),   # Tiger, verwandelt
    "bird_c": ("332", 0, ""),   # Rabe, Menschengestalt
    "bird_cr": ("332", 0, ""),   # Rabe, verwandelt
    "bird_h": ("332", 0, ""),   # Falke, Menschengestalt
    "bird_ha": ("332", 0, ""),   # Falke, verwandelt
    "dra_r": ("332", 0, ""),   # Roter Drache, Menschengestalt
    "dragon_r": ("332", 0, ""),   # Roter Drache, verwandelt
    "dra_w": ("332", 0, ""),   # Weißer Drache, Menschengestalt
    "dragon_w": ("332", 0, ""),   # Weißer Drache, verwandelt
    "degin": ("332", 0, ""),   # Dheginsea, Menschengestalt
    "dragon_d": ("332", 0, ""),   # Dheginsea, verwandelt
    "armor1~": ("333", 2.5, ""),   # Meg
    "dragon_w~": ("033", 0, ""),   # Gareth
    "thief2_s_no": ("333", 1.3, ""),   # Sothe
}
STAND = ("sw", "sp", "ax", "bw", "ja", "ha", "ms", "kn", "kt", "mg", "rd", "bg", "cr", "br")
FIRST = ("sw", "sp", "ax", "bw", "kn", "mg", "rd", "cr", "br", "no")   # "any": the plainest weapon the model has
MOVE = ("sw", "sp", "ax", "kn", "rd", "no")


@functools.lru_cache(8)
def scene(files, sub):
    """a skeleton, kept for the next motion of the same model: do not change it"""
    return gmodel.GScene(br.open_pack(os.path.join(files, *sub.split("/"), "pack.cmp")).get("skeleton.g"))


@functools.lru_cache(3)
def pak(path):
    with open(path, "rb") as f:
        return pack.Pack(f.read())


def clip(files, zu, w, name):
    try:
        raw = pak(os.path.join(files, "zu", zu, w + ".pak")).get("%s_%s.ga" % (name, w))
        if raw and name == "pois":
            raw = calm(zu, raw) if zu in CALM else calm_cloth(zu, raw) if zu in CALM_CLOTH else raw
        return raw
    except (OSError, KeyError):
        return None


# guards with a flourish the map does not need: battle model -> last frame of the calm part (it fits frame 0)
# (Druid: he turns once round himself at the end)
CALM = {"druid": 102}


def calm(zu, raw):
    a = gmodel.GAnim(raw)
    s, e, tr = a.start_frame, a.start_frame + CALM[zu], {}
    first = a.sample(s)
    for t in range(s, e + 1):
        for i, d in (a.sample(t) if t < e else first).items():
            q = tr.setdefault(i, (d["flags"], {}))[1]
            for k, x in d["values"].items():
                q.setdefault(k, []).append(x)
    return br.write_ga(a, [(i, f, {k: (br.unwrap(x) if 3 <= k < 6 else x) for k, x in c.items()}) for i, (f, c) in sorted(tr.items())], 0, CALM[zu])


# guards whose cloak blows wide open: battle model -> (frame at which it hangs closest, frames the guard goes to and fro
# there). The whole pose goes, not the cloak alone: the arms came through it
CALM_CLOTH = {"thiL": (14.0, 8.0)}   # Thief


def calm_cloth(zu, raw):
    mid, sway = CALM_CLOTH[zu]
    a = gmodel.GAnim(raw)
    s, e, tr = a.start_frame, a.end_frame, {}
    for t in range(s, e + 1):
        for i, d in a.sample(s + mid + sway * math.sin(2 * math.pi * (t - s) / (e - s))).items():
            q = tr.setdefault(i, (d["flags"], {}))[1]
            for k, x in d["values"].items():
                q.setdefault(k, []).append(x)
    return br.write_ga(a, [(i, f, {k: (br.unwrap(x) if 3 <= k < 6 else x) for k, x in c.items()}) for i, (f, c) in sorted(tr.items())], s, e)


def map_clip(files, folder, name):
    try:
        return br.open_pack(os.path.join(files, "ymu", folder, "pack.cmp")).get(name)
    except KeyError:
        with open(os.path.join(files, "ymu", folder, name), "rb") as f:
            return f.read()


# ---- standing: turned to the map model's facing
def ry(d):
    a = math.radians(d)
    return [[math.cos(a), 0, math.sin(a)], [0, 1, 0], [-math.sin(a), 0, math.cos(a)]]


def steps(a):
    return range(a.start_frame, a.end_frame + 1, max(1, (a.end_frame - a.start_frame) // 8))


def chest_yaw(sc, a, left, right, is_map):
    x = z = 0.0
    for f in steps(a):
        w = br.map_world(sc, a.sample(f)) if is_map else sc.world_matrices(a.sample(f))
        x += w[left][0][3] - w[right][0][3]
        z += w[left][2][3] - w[right][2][3]
    return math.degrees(math.atan2(-z, x))


def face_yaw(sc, a, h):
    w0 = sc.world_matrices()
    x = z = 0.0
    for f in steps(a):
        d = br.mul(br.rot(sc.world_matrices(a.sample(f))[h]), br.tr(br.rot(w0[h])))
        x += d[0][2]
        z += d[2][2]
    return math.degrees(math.atan2(x, z))


def turned(ms, map_wait, bs, raw):
    mi = br.canonical_names(ms)
    bn = {}
    for n in bs.nodes:
        bn.setdefault(n.name, n.index)
    node = lambda *k: next(bn[x] for x in k if x in bn)  # noqa: E731
    hip, nk, hd = node("Hips", "_waist"), node("Neck", "_neck"), bn["_head_"]
    an = gmodel.GAnim(raw)
    turn = chest_yaw(ms, gmodel.GAnim(map_wait), mi["shoulder_l"], mi["shoulder_r"], True) \
        - chest_yaw(bs, an, node("LeftArm", "_l_arm"), node("RightArm", "_r_arm"), False)
    turn = (turn + 180) % 360 - 180
    face = (face_yaw(bs, an, hd) + turn + 180) % 360 - 180
    par = lambda i: bs.nodes[i].parent  # noqa: E731
    s, e = an.start_frame, an.end_frame
    ch, fl = {}, {}
    t_ = ry(turn)
    for t in range(s, e + 1):
        p = an.sample(t)
        w = bs.world_matrices(p)
        for i, d in p.items():
            fl[i] = d["flags"]
            for k, x in d["values"].items():
                ch.setdefault(i, {}).setdefault(k, []).append(x)
        rw = {i: br.rot(w[i]) for i in (hip, par(hip), nk, par(nk), hd, par(hd))}
        new = {hip: br.mul(t_, rw[hip]), nk: br.mul(ry(-face / 2), br.mul(t_, rw[nk])),
               hd: br.mul(ry(-face), br.mul(t_, rw[hd]))}
        prw = {hip: rw[par(hip)], nk: br.mul(t_, rw[par(nk)]),
               hd: new[nk] if par(hd) == nk else br.mul(ry(-face / 2), br.mul(t_, rw[par(hd)]))}
        for i in new:
            eu = br.track_euler(bs.nodes[i], br.mul(br.tr(prw[i]), new[i]))
            fl[i] = fl.get(i, 0) | 0x10
            c = ch.setdefault(i, {})
            for k in range(3):
                c.setdefault(3 + k, [])[t - s:] = [eu[k]]
        # the hips' way over the ground turns too
        n = br.mul_v(t_, br.pos(w[hip]))
        fl[hip] |= 0x20
        for k in range(3):
            ch[hip].setdefault(6 + k, [])[t - s:] = [n[k]]
    tracks = [(i, fl[i], {k: (br.unwrap(x) if 3 <= k < 6 else x) for k, x in c.items()}) for i, c in sorted(ch.items())]
    return br.write_ga(an, tracks, s, e)


# ---- long hair of a retargeted map motion
# folder key: (first letters of the battle hair joints, map hair joints). Without it the hair keeps one
# frame of the battle stance and stands off to the side (Lucia)
HAIR = {"sworder2_r": (("_hair_tale", "Lhair_tale", "Rhair_tale", "Hair_tale"), ("hair2", "hair3"))}


def hair_down(ms, map_raw, bs, raw, names, map_names):
    """raw with the hair hanging like the map model's in every frame of the same motion"""
    an, mp = gmodel.GAnim(raw), gmodel.GAnim(map_raw)
    mi = {}
    for n in ms.nodes:
        mi.setdefault(n.name, n.index)
    a, b = (mi[k] for k in map_names)
    mrest, brest = br.map_world(ms), bs.world_matrices()
    hair = [n.index for n in bs.nodes if n.name.startswith(names)]   # parents first
    hd = next(n.index for n in bs.nodes if n.name == "_head_")
    sub = lambda p, q: [x - y for x, y in zip(p, q)]  # noqa: E731
    tip = br.norm(sub(br.pos(mrest[b]), br.pos(mrest[a])))   # (the last map joint's hair goes on the same way)
    s, e = an.start_frame, an.end_frame
    ch, fl = {}, {}
    for t in range(s, e + 1):
        p = an.sample(t)
        w = bs.world_matrices(p)
        mw = br.map_world(ms, mp.sample(min(t, mp.end_frame)))
        up = br.norm(sub(br.pos(mw[b]), br.pos(mw[a])))
        low = br.norm(br.mul_v(br.mul(br.rot(mw[b]), br.tr(br.rot(mrest[b]))), tip))
        y = br.yaw_m(br.mul(br.rot(w[hd]), br.tr(br.rot(brest[hd]))))
        for i, d in p.items():
            fl[i] = d["flags"]
            for k, x in d["values"].items():
                ch.setdefault(i, {}).setdefault(k, []).append(x)
        world = {}
        for i in hair:
            nd = bs.nodes[i]
            pr = world.get(nd.parent) or br.rot(w[nd.parent])
            depth, q = 0, nd.parent
            while q in world:
                depth, q = depth + 1, bs.nodes[q].parent
            if nd.child >= 0:
                g = br.norm(sub(br.pos(brest[nd.child]), br.pos(brest[i])))
                f = min(1.0, depth / 4.0)
                d = br.norm([u * (1 - f) + v * f for u, v in zip(up, low)])
                turn = br.mul(y, br.align(g, br.mul_v(br.tr(y), d)))
                last = turn
            else:
                turn = last
            world[i] = br.mul(turn, br.rot(brest[i]))
            eu = br.track_euler(nd, br.mul(br.tr(pr), world[i]))
            fl[i] = fl.get(i, 0) | 0x10
            for k in range(3):
                ch.setdefault(i, {}).setdefault(3 + k, [])[t - s:] = [eu[k]]
    tracks = [(i, fl[i], {k: (br.unwrap(x) if 3 <= k < 6 else x) for k, x in c.items()}) for i, c in sorted(ch.items())]
    return br.write_ga(an, tracks, s, e)


# ---- running
def event_sets(raw):
    """timing events (type 5) of a motion: [(frame, [(id, value)])]"""
    out = []
    for typ, p in gmodel.GAnim(raw).events:
        if typ != 5:
            continue
        for i in range(struct.unpack_from(">H", raw, p)[0]):
            o = struct.unpack_from(">H", raw, p + 8 + 2 * i)[0]
            if o == 0xFFFF:
                continue
            f, _, n = struct.unpack_from(">HBB", raw, p + o)
            out.append((f, [struct.unpack_from(">Hh", raw, p + o + 4 + 4 * k) for k in range(n)]))
    return sorted(out, key=lambda s: s[0])


STEP = 0x32   # event id: a foot (hoof) meets the ground


def step_frame(sets):
    return next((f for f, ev in sets if any(i == STEP for i, _ in ev)), None)


def running(raw, map_raw, rate, frames0):
    """the battle run at `rate` frames per game frame, first step and events like the map motion's"""
    an, mp = gmodel.GAnim(raw), gmodel.GAnim(map_raw)
    s, length = an.start_frame, an.end_frame - an.start_frame
    n = max(4, int(round(frames0 / rate)))   # (every weapon's run takes as long as the reviewed one)
    tr = {}
    for k in range(n + 1):
        for i, d in an.sample(s + length * k / n).items():
            t = tr.setdefault(i, (d["flags"], {}))
            for c, x in d["values"].items():
                t[1].setdefault(c, []).append(x)
    mute = gmodel.GAnim(raw)
    mute.has_events = 0
    out = bytearray(br.write_ga(mute, [(i, f, c) for i, (f, c) in sorted(tr.items())], 0, n))
    sets, own = event_sets(map_raw), event_sets(raw)
    if sets:
        ml = max(1, mp.end_frame - mp.start_frame)
        a, b = step_frame(sets), step_frame(own)
        shift = (b - s) / float(length) - (a - mp.start_frame) / float(ml) if a is not None and b is not None else 0.0
        new = {}
        for f, ev in sets:
            new.setdefault(min(n - 1, int(round(((f - mp.start_frame) / float(ml) + shift) % 1.0 * n))), []).extend(ev)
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
    return bytes(out)


# ---- the mod's own scale tracks (riders bigger on their mounts, the arrow only while it is drawn)
def fixed_scales(path):
    """{node: (x, y, z)} of the constant scales other than 1 in a retargeted map motion"""
    try:
        with open(path, "rb") as f:
            a = gmodel.GAnim(f.read())
    except OSError:
        return {}
    out = {}
    for t in a.tracks:
        c = {c["channel"]: [k[1] for k in c["keys"]] for c in t["curves"] if c["channel"] < 3}
        if len(c) == 3 and all(max(v) - min(v) < 1e-3 for v in c.values()) and any(abs(v[0] - 1) > 0.02 for v in c.values()):
            out[t["node"]] = tuple(c[k][0] for k in range(3))
    return out


def with_scales(raw, scales):
    """constant scale curves added on those nodes, everything else as it was (file order kept:
    tracks, curves, keys, events; the port swaps the byte order region by region)"""
    a = gmodel.GAnim(raw)
    left = {t["node"]: scales[t["node"]] for t in a.tracks
            if t["node"] in scales and not any(c["channel"] < 3 for c in t["curves"])}
    if not left or a.mode != "s16":
        return raw
    tracks = [list(struct.unpack_from(">IIII", raw, a.tracks_off + 16 * i)) for i in range(len(a.tracks))]
    curves = [raw[a.curves_off + 12 * c:a.curves_off + 12 * c + 12] for c in range(max(t[2] + t[3] for t in tracks))]
    nk = max(struct.unpack(">HBBHHI", c)[5] + struct.unpack(">HBBHHI", c)[4] for c in curves)
    keys = bytearray(raw[a.keys_off:a.keys_off + 4 * nk])
    new = []
    for t in tracks:
        first, cnt = t[2], t[3]
        t[2] = len(new)
        if t[0] in left:
            sc = left.pop(t[0])
            t[1] |= 8
            t[3] += 3
            for ch in range(3):
                new.append(struct.pack(">HBBHHI", ch, 12, 0, a.end_frame, 2, len(keys) // 4))
                for f in (a.start_frame, a.end_frame):
                    keys += struct.pack(">hh", f, round(sc[ch] * 4096))
        new += curves[first:first + cnt]
    b = bytearray(raw[:0x30]) + b"".join(struct.pack(">IIII", *t) for t in tracks) + b"".join(new)
    struct.pack_into(">I", b, 0x2C, len(b))
    b += keys
    if a.has_events and a.event_off:
        lo = min([a.event_off] + [p for _, p in a.events])
        while (len(b) - lo) % 32:
            b.append(0)
        d = len(b) - lo
        tail = bytearray(raw[lo:])
        o = a.event_off
        while o:
            ty, p, n = struct.unpack_from(">III", raw, o)
            struct.pack_into(">III", tail, o - lo, ty, p + d if p else 0, n + d if n else 0)
            o = n
        b += tail
        struct.pack_into(">I", b, 0, a.event_off + d)
    while len(b) % 32:
        b.append(0)
    return bytes(b)


def hair(files, motions, key, zu):
    folder = key.split("~")[0]
    ms, bs = scene(files, "ymu/" + folder), scene(files, "zu/" + zu)
    for f in sorted(os.listdir(os.path.join(motions, key))):
        if f.split("_")[0] in ("wait", "move", "aruki", "twait"):
            path = os.path.join(motions, key, f)
            with open(path, "rb") as h:
                raw = h.read()
            out = hair_down(ms, map_clip(files, folder, f), bs, raw, *HAIR[key])
            with open(path, "wb") as h:
                h.write(br.sort_tracks(out))


# cloth of the battle model moved a little on the body: key -> [(joint name, (x, y, z) in battle units of its parent)]
# (Micaiah as Light Sage: her right shoulder stuck out of the cape, seen from above, standing and casting)
CLOTH_OFF = {
    "mikaya2": [("Mant25", (0.25, 0.35, 0.0)), ("Mant13", (0.10, 0.30, 0.0)), ("Cape7", (0.35, 0.35, 0.0)), ("Cape3", (0.10, 0.20, 0.0))],
}

# more of it, only while the cloth hangs at rest: key -> (fade in the first attack and standing, fade in the second
# attack, moved joints as above, [(joint, (x, y, z) degrees)], these without a fade). A fade: joint to watch, its place at rest, distances
# from there at which the change begins to get less and has reached the last number (0 none, 1 all of it)
# (Micaiah: the wide collar of the battle model shows the bare right shoulder with the side lock across it. The collar
# closes towards the neck, no higher than it was, over a shoulder drawn in a little under the cape; the lock hangs down;
# MantSide5: the side of the cape goes along; Mant14, 26, 27: below, the cape stays off the skirt. The numbers come on top of CLOTH_OFF)
CLOTH_REST = {
    "mikaya2": (("Mant25", (-1.143, 0.567, -0.13), 0.04, 0.3, 0.0), ("Cape7", (-1.03, 0.459, 0.228), 0.3, 0.7, 0.9),
                [("RightShoulder", (0.15, -0.19, 0.00)), ("RightArm", (0.15, -0.19, 0.00)), ("Mant13", (0.15, -0.27, 0.00)), ("Mant25", (0.25, -0.32, 0.00)),
                 ("Cape7", (0.15, -0.32, 0.00)), ("Cape3", (-0.10, -0.20, 0.0)), ("Mant26", (-0.50, 0.0, 0.0)), ("Mant27", (-0.45, 0.0, 0.0)), ("Mant14", (-0.35, 0.0, 0.0)),
                 ("MantSide5", (0.42, 0.0, 0.04))],
                [("Right_monoage1", (18.0, 0.0, 0.0))]),
}


# cloth that hangs into the body in the map's fight motions: key -> (joint, degrees away from the back)
# (Sothe as Rogue: his scarf ran through the back and the belt bag)
CLOTH_TILT = {"thief2_s": ("joint3", 24.0), "thief2_s_no": ("joint3", 24.0)}


def cloth_tilt(files, motions, key, zu):
    name, deg = CLOTH_TILT[key]
    bs = scene(files, "zu/" + zu)
    nd = next(n for n in bs.nodes if n.name == name)
    guard = gmodel.GAnim(next(c for c in (clip(files, zu, w, "pois") for w in FIRST) if c))
    w = bs.world_matrices(guard.sample(guard.start_frame))
    c, d = math.cos(math.radians(deg)), math.sin(math.radians(deg))
    g = [[1.0, 0.0, 0.0], [0.0, c, -d], [0.0, d, c]]   # about the chest's side axis: what hangs down goes to the back
    eu = br.track_euler(nd, br.mul(g, br.mul(br.tr(br.rot(w[nd.parent])), br.rot(w[nd.index]))))
    for f in sorted(os.listdir(os.path.join(motions, key))):
        if f.split("_")[0] not in ("poise", "atk", "atk2", "tack"):
            continue
        path = os.path.join(motions, key, f)
        with open(path, "rb") as h:
            a = gmodel.GAnim(h.read())
        s, e, tr = a.start_frame, a.end_frame, {}
        for t in range(s, e + 1):
            for n, q in a.sample(t).items():
                ch = tr.setdefault(n, [q["flags"], {}])[1]
                for k, x in q["values"].items():
                    ch.setdefault(k, []).append(x)
        q = tr.setdefault(nd.index, [0, {}])
        q[0] |= 0x10
        q[1].update({3 + k: [eu[k]] * (e - s + 1) for k in range(3)})
        out = br.write_ga(a, [(n, fl, {k: (br.unwrap(x) if 3 <= k < 6 else x) for k, x in ch.items()}) for n, (fl, ch) in sorted(tr.items())], s, e)
        with open(path, "wb") as h:
            h.write(br.sort_tracks(out))


def cloth_off(key, bs, raw, rest=0):
    """raw with the joints of CLOTH_OFF moved (constant tracks are added where the motion has none).
    rest: which fade of CLOTH_REST (None: without it)"""
    todo = {n.index: d for name, d in CLOTH_OFF.get(key, []) for n in bs.nodes if n.name == name}
    if not todo:
        return raw
    a = gmodel.GAnim(raw)
    s, e = a.start_frame, a.end_frame
    tr = {}
    for t in range(s, e + 1):
        for i, d in a.sample(t).items():
            f, ch = tr.setdefault(i, [d["flags"], {}])
            for k, x in d["values"].items():
                ch.setdefault(k, []).append(x)
    for i, d in todo.items():
        q = tr.setdefault(i, [0, {}])
        m = bs.nodes[i].local_matrix()
        for k in range(3):
            q[1][6 + k] = [x + d[k] for x in q[1].get(6 + k, [m[k][3]] * (e - s + 1))]
        q[0] |= 0x20
    if key in CLOTH_REST and rest is not None:
        (name, at, near, far, least), (moves, turns) = CLOTH_REST[key][rest], CLOTH_REST[key][2:]
        ix = {n.name: n.index for n in bs.nodes}
        w = []
        for t in range(s, e + 1):
            v = a.sample(t).get(ix[name], {"values": {}})["values"]
            d = min(1.0, max(0.0, math.dist([v.get(6 + k, at[k]) for k in range(3)], at) - near) / (far - near))
            w.append(1.0 - (1.0 - least) * d * d * (3 - 2 * d))
        for first, bit, what in ((6, 0x20, moves), (3, 0x10, turns)):
            for nm, d in what:
                m, q = bs.nodes[ix[nm]].local_matrix(), tr.setdefault(ix[nm], [0, {}])
                for k in range(3):
                    old = q[1].get(first + k, [m[k][3] if first == 6 else 0.0] * (e - s + 1))
                    q[1][first + k] = [x + d[k] * (y if first == 6 else 1.0) for x, y in zip(old, w)]
                q[0] |= bit
    return br.write_ga(a, [(i, f, {k: (br.unwrap(x) if 3 <= k < 6 else x) for k, x in ch.items()}) for i, (f, ch) in sorted(tr.items())], s, e)


# cloaks that billow too wide in the battle motions: key -> (joints, start of the motion's name -> how far they come in,
# 0..1, how far back they hang while the unit leans forward) (Thief, review of 2026-12-26;
# Mia and Lucia as Trueblade: the coat stood off like a wide skirt while they run)
# (then: the limbs that must not come through; how wide the cloak hangs at rest, 1 = as the model is built)
ARMS, LEGS = ("Arm", "ForeArm", "Hand"), ("UpLeg", "Leg", "Foot")
CLOTH_IN = {"thief1": (r"thiMant", {"bat_att": 0.3, "bat_move": 0.3, "bat_": 0.12}, 0.35, ARMS),
            "sworder3_w": (r"Coat", {"bat_move": 0.8}, 1.0, LEGS), "sworder3_r": (r"Coat", {"bat_move": 0.8}, 1.0, LEGS),
            # Ilyana, Pelleas, Bastian, Tormod (review of 2026-12-27)
            "mage2_t_e": (r"magMant", {"bat_att": 0.5, "bat_": 0.6}, 0.15, ARMS + LEGS, 0.65),
            "mage3_p": (r"Mant", {"bat_att": 0.5, "bat_": 0.6}, 0.15, ARMS + LEGS, 0.65),
            "mage3_u": (r"Mant", {"bat_att": 0.65, "bat_": 0.65}, 0.15, ARMS + LEGS, 0.5),
            "mage2_f_t": (r"[RLC]_(._)?Mantle", {"bat_att": 0.5, "bat_": 0.6}, 0.15, ARMS + LEGS, 0.65)}


ARM_R = 0.45   # how thick the arm is (model units)


def crosses(p, q, sheet):
    """(column, piece of it) of the cloak that lie between p and q (sheet: columns of joint places)"""
    d = [y - x for x, y in zip(p, q)]
    out = set()
    for c in range(len(sheet) - 1):
        l, r = sheet[c], sheet[c + 1]
        for k in range(min(len(l), len(r)) - 1):
            for t0, t1, t2 in ((l[k], r[k], l[k + 1]), (r[k + 1], l[k + 1], r[k])):
                e1, e2 = [y - x for x, y in zip(t0, t1)], [y - x for x, y in zip(t0, t2)]
                h = (d[1] * e2[2] - d[2] * e2[1], d[2] * e2[0] - d[0] * e2[2], d[0] * e2[1] - d[1] * e2[0])
                a = e1[0] * h[0] + e1[1] * h[1] + e1[2] * h[2]
                if abs(a) < 1e-9:
                    continue
                s = [y - x for x, y in zip(t0, p)]
                u = (s[0] * h[0] + s[1] * h[1] + s[2] * h[2]) / a
                if not 0 <= u <= 1:
                    continue
                g = (s[1] * e1[2] - s[2] * e1[1], s[2] * e1[0] - s[0] * e1[2], s[0] * e1[1] - s[1] * e1[0])
                v = (d[0] * g[0] + d[1] * g[1] + d[2] * g[2]) / a
                if v >= 0 and u + v <= 1 and 0 <= (e2[0] * g[0] + e2[1] * g[1] + e2[2] * g[2]) / a <= 1:
                    out |= {(c, k), (c + 1, k)}
    return out


crosses = gmodel._FAST.get("crosses", crosses)   # (C: a list)


def cloth_in(key, bs, raw, motion):
    """every piece of the cloak goes part of the way from its battle direction to how it hangs at rest, less
    where an arm would come through it"""
    if key not in CLOTH_IN:
        return raw
    pat, shares, lean, limb, wide = (CLOTH_IN[key] + (1.0,))[:5]
    share = next((v for k, v in shares.items() if motion.startswith(k)), 0)
    if not share:
        return raw
    a = gmodel.GAnim(raw)
    s, e, tr = a.start_frame, a.end_frame, {}
    rest = bs.world_matrices()
    name = {n.name: n.index for n in bs.nodes}
    hip = name["Hips"]
    cloak = [n for n in bs.nodes if re.match(pat, n.name)]   # parents first
    sub = lambda p, q: [x - y for x, y in zip(p, q)]  # noqa: E731
    deep, col, cols = {}, {}, []
    for n in cloak:   # little at the shoulders (they came through), all of it from the third joint on
        deep[n.index] = deep.get(n.parent, -1) + 1
        if n.parent not in col:
            cols.append([])
        col[n.index] = col.get(n.parent, len(cols) - 1)
        cols[col[n.index]].append(n.index)
    tip = {c[0]: br.pos(rest[c[-1]]) for c in cols}   # the columns in their order around the body
    cols.sort(key=lambda c: -math.atan2(tip[c[0]][0], -tip[c[0]][2]))
    col = {i: k for k, c in enumerate(cols) for i in c}
    arms = [[name[x + y] for y in part] for part in (ARMS, LEGS) if part[0] in limb for x in ("Left", "Right")]
    legs = {name[x + y] for y in LEGS for x in ("Left", "Right")}

    def pose(w, y, part):
        world, place = {}, {}
        for n in cloak:
            i = n.index
            if n.parent in world:
                up = world[n.parent]
                o = br.mul_v(br.mul(up, br.tr(br.rot(w[n.parent]))), sub(br.pos(w[i]), br.pos(w[n.parent])))
                place[i] = [p + q for p, q in zip(place[n.parent], o)]
            else:
                place[i] = br.pos(w[i])
            if n.child >= 0:
                d = br.norm(sub(br.pos(w[n.child]), br.pos(w[i])))
                g = br.norm(sub(br.pos(rest[n.child]), br.pos(rest[i])))
                g = br.norm(br.mul_v(y, [g[0] * wide, g[1], g[2] * wide - lean]))
                f = share * part[col[i]][deep[i]] * min(1.0, deep[i] / 2.0)
                turn = br.align(d, br.norm([u * (1 - f) + v * f for u, v in zip(d, g)]))
            else:
                turn = br.mul(world[n.parent], br.tr(br.rot(w[n.parent])))
            world[i] = br.mul(turn, br.rot(w[i]))
        return world, place

    worlds, parts = [], []
    for t in range(s, e + 1):
        p = a.sample(t)
        for i, d in p.items():
            q = tr.setdefault(i, [d["flags"], {}])[1]
            for k, x in d["values"].items():
                q.setdefault(k, []).append(x)
        w = bs.world_matrices(p)
        y = br.yaw_m(br.mul(br.rot(w[hip]), br.tr(br.rot(rest[hip]))))
        worlds.append((w, y))
        lo, hi = br.pos(w[hip]), br.pos(w[name["Neck"]])
        rays, sheet = [], [[br.pos(w[i]) for i in c] for c in cols]
        for arm in arms:   # from the middle of the body to the outer side of the arm
            j = [br.pos(w[i]) for i in arm]
            for u, v, fs in ((j[0], j[1], (0.4, 0.7, 1.0)), (j[1], j[2], (0.35, 0.7, 1.0, 1.3))):
                for f in fs:
                    q = [m + (n - m) * f for m, n in zip(u, v)]
                    k = min(1.0, max(0.0, (q[1] - lo[1]) / ((hi[1] - lo[1]) or 1.0)))
                    o = [m + (n - m) * k for m, n in zip(lo, hi)]
                    d = br.norm(sub(q, o))
                    # (legs: over the lower ones too, the boot is thick; as far out as the battle motion's own coat leaves room)
                    for way, far in ((d, (1.0,) if len(CLOTH_IN[key]) < 5 else (2.0, 1.5, 1.0, 0.5, 0.0)),) if arm[0] not in legs else ((d, (1.0, 0.5, 0.0)), ((0.0, 1.0, 0.0), () if u is j[0] else (1.6, 1.3, 1.0, 0.7, 0.4))):
                        r = next((r for r in ([m + n * x * ARM_R for m, n in zip(q, way)] for x in far) if not crosses(o, r, sheet)), None)
                        if r:
                            rays.append((o, r))
        part = [[1.0] * len(c) for c in cols]
        for _ in range(12):
            place = pose(w, y, part)[1]
            sheet = [[place[i] for i in c] for c in cols]
            hit = set()
            for r in rays:
                hit.update(crosses(r[0], r[1], sheet))
            # (a cloak with its own width: only down to the limb, below it the cloth hangs down over it)
            hit = {(c, d) for c, k in hit for d in range(len(cols[c]) if len(CLOTH_IN[key]) < 5 else k + 1) if part[c][d] > 0}
            if not hit:
                break
            for c, d in hit:
                part[c][d] = max(0.0, part[c][d] - 0.2)
        parts.append(part)
    n = len(parts)
    near = lambda t, r: range(max(0, t - r), min(n, t + r + 1))  # noqa: E731
    low = [[[min(parts[u][c][d] for u in near(t, 3)) for d in range(len(q))] for c, q in enumerate(cols)] for t in range(n)]
    parts = [[[sum(low[u][c][d] for u in near(t, 3)) / len(near(t, 3)) for d in range(len(q))] for c, q in enumerate(cols)] for t in range(n)]
    for t, (w, y) in enumerate(worlds):
        world, _ = pose(w, y, parts[t])
        for m in cloak:
            i, pr = m.index, world.get(m.parent) or br.rot(w[m.parent])
            eu = br.track_euler(m, br.mul(br.tr(pr), world[i]))
            q = tr.setdefault(i, [0, {}])
            q[0] |= 0x10
            for k in range(3):
                q[1].setdefault(3 + k, [])[t:] = [eu[k]]
    return br.write_ga(a, [(i, f, {k: (br.unwrap(x) if 3 <= k < 6 else x) for k, x in c.items()}) for i, (f, c) in sorted(tr.items())], s, e)


def build(files, motions, key, zu):
    if key in HAIR:
        hair(files, motions, key, zu)
    if key in CLOTH_TILT:
        cloth_tilt(files, motions, key, zu)
    if key not in STANCES:
        return []
    choice, rate, opt = STANCES[key]
    armed, bare, run = (int(c) for c in choice)
    folder = key.split("~")[0]
    od = os.path.join(motions, key)
    os.makedirs(od, exist_ok=True)
    for f in os.listdir(od):
        if f.startswith("bat_"):
            os.remove(os.path.join(od, f))
    got = []

    scales = fixed_scales(os.path.join(od, "wait_1.ga"))

    def save(name, data):
        data = cloth_in(key, scene(files, "zu/" + zu), data, name)
        if key in CLOTH_OFF:
            data = cloth_off(key, scene(files, "zu/" + zu), data, None if name.startswith("bat_move") else 0)
        data = br.sort_tracks(with_scales(data, scales))   # (a few battle clips are out of order)
        gmodel.GAnim(data)   # parses
        with open(os.path.join(od, name + ".ga"), "wb") as f:
            f.write(data)
        got.append(name)

    stand = lambda raw: raw  # noqa: E731
    if "t" in opt:
        ms, bs, mw = scene(files, "ymu/" + folder), scene(files, "zu/" + zu), map_clip(files, folder, "wait_1.ga")
        stand = lambda raw: turned(ms, mw, bs, raw)  # noqa: E731
    if (armed or bare) == 3:
        clips = {w: clip(files, zu, w, "pois") for w in STAND + ("no",)}
        clips = {w: c for w, c in clips.items() if c}
        first = next((w for w in FIRST if w in clips), None)
        for w, c in clips.items():
            if w not in ("no", first):
                save("bat_stand_" + w, stand(c))
        if first:
            save("bat_stand_any", stand(clips[first]))
    if bare == 3:
        c = clip(files, zu, "no", "pois")
        if c:
            save("bat_stand_no", stand(c))
    if run == 3 and rate:
        clips = {w: clip(files, zu, w, "move") for w in MOVE}
        first = next((w for w in MOVE if clips[w]), None)
        if first:
            a = gmodel.GAnim(clips[first])
            mv = map_clip(files, folder, "move_1.ga")
            for w in MOVE:
                if clips[w]:
                    save("bat_move_" + ("any" if w == first else w), running(clips[w], mv, rate, a.end_frame - a.start_frame))
    return got


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("motions")
    ap.add_argument("--files", required=True)
    ap.add_argument("--only", help="comma list of folder keys")
    a = ap.parse_args(argv)
    plan = {}
    with open(os.path.join(a.motions, "units.txt"), encoding="utf-8") as f:
        for ln in f:
            if "=" in ln and not ln.startswith("#"):
                key, rest = ln.rstrip("\n").split("=", 1)
                plan[key] = rest.split(":", 1)[0]
    only = a.only.split(",") if a.only else sorted(set(STANCES) | set(HAIR))
    for key in only:
        if key not in plan or not (key in STANCES or key in HAIR):
            continue   # (a test build of a few models)
        print("%s <- %s: %s" % (key, plan[key], " ".join(build(a.files, a.motions, key, plan[key]))), flush=True)


if __name__ == "__main__":
    main()
