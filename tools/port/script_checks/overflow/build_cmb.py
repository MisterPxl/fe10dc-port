"""Adds an event to the prologue's script: as turn 1 begins, Edward is transformed although his class has no other form, or gets
30 skills in his list of 18. usage: build_cmb.py DISC_FILES MOD_DIR MODE   (0: the class, 1: the skills)"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", "formats"))
import cmb  # noqa: E402
import fe10data  # noqa: E402

disc, mod, mode = sys.argv[1:]
with open(os.path.join(disc, "Scripts", "C0101.cmb"), "rb") as f:
    p = cmb.Patch(f.read())
code = p.code()


def edward():
    return code.pushs("PID_EDDIE").callname("UnitGetByPID", 1)


def look(step):
    code.push(step)
    edward().callname("Mod_Look", 2).op(0x20)


look(0)
if mode == "0":
    edward().push(1).callname("InstantUnitTransform", 2).op(0x20)
    look(1)
else:
    skills = fe10data.parse_skills(fe10data.load(os.path.join(disc, "FE10Data.cms")))
    sids = [s["sid"] for s in skills if s["capacity"]][:30]
    assert len(sids) == 30, "30 skills of the disc"
    for sid in sids:
        edward().pushs(sid).callname("UnitAddSkill", 2).op(0x20)
    look(2)
code.push(0).op(0x39)
p.function(code, kind=3, params=(1, 1, 0))
os.makedirs(os.path.join(mod, "files", "Scripts"), exist_ok=True)
with open(os.path.join(mod, "files", "Scripts", "C0101.cmb"), "wb") as f:
    f.write(p.build())
