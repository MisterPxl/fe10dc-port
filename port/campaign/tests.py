"""Black-box checks against copies of the SDK project. Standard library only."""
import json
import re
from copy import deepcopy
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

CHECK, EXAMPLE, EXAMPLE2 = map(Path, sys.argv[1:4])
MANIFEST = "campaign.json"
DB = "database.json"
MAP = "chapters/crossing.json"


class Project(unittest.TestCase):
    example = EXAMPLE

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name) / "Une île"
        shutil.copytree(self.example, self.root)

    def read(self, name):
        return json.loads((self.root / name).read_text(encoding="utf-8"))

    def write(self, name, obj):
        (self.root / name).write_text(json.dumps(obj, ensure_ascii=False), encoding="utf-8")

    def check(self, message=None, *, target=False):
        args = [CHECK, *(["--fe10-limits"] if target else []), self.root]
        result = subprocess.run(args, capture_output=True, timeout=10)
        output = result.stdout.decode("utf-8")
        error = result.stderr.decode("utf-8")
        self.assertEqual(result.returncode, int(message is not None), (output, error))
        if message is None:
            self.assertIn("Valid campaign source", output)
            self.assertEqual(error, "")
        else:
            self.assertIn(message, error)
        return output

    def invalid(self, name, cases):
        original = self.read(name)
        for path, replacement, expected in cases:
            with self.subTest(path=path, value=replacement):
                obj = deepcopy(original)
                node = obj
                *parents, field = path.split("/")
                for key in parents:
                    node = node[int(key)] if isinstance(node, list) else node[key]
                node[int(field) if isinstance(node, list) else field] = replacement
                self.write(name, obj)
                self.check(expected)
        self.write(name, original)


class ProjectTests(Project):
    def test_usage(self):
        for args in ([], ["--unknown"], ["--fe10-limits"], ["--unknown", self.root]):
            result = subprocess.run([CHECK, *args], capture_output=True, timeout=10)
            self.assertEqual(result.returncode, 2)
            self.assertIn(b"Usage", result.stderr)

    def test_minimal_manifest(self):
        m = self.read(MANIFEST)
        del m["rules"], m["overlays"]
        m["chapters"] = ["beacon"]
        self.write(MANIFEST, m)
        shutil.rmtree(self.root / "res")
        shutil.rmtree(self.root / "files")
        (self.root / MAP).write_bytes(b"not declared")
        self.assertIn("overlays 0", self.check())

    def test_no_script_execution_or_project_writes(self):
        (self.root / "res/main.luau").write_text('error("do not run")', encoding="utf-8")

        def contents():
            return {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}

        before = contents()
        self.check(target=True)
        self.assertEqual(contents(), before)

    def test_manifest(self):
        self.invalid(MANIFEST, [
            ("format", 3, "unsupported campaign format"),
            ("format", 0, "unsupported campaign format"),
            ("army", ["nell"], "unknown field army"),
            ("format", "1", "expected an integer"),
            ("revision", 0, "#/revision"),
            ("revision", 1.5, "integer literal"),
            ("revision", True, "#/revision"),
            ("name", "  ", "#/name"),
            ("name", "Text\0rest", "#/name"),
            ("id", "MixedCase", "#/id"),
            ("chapters", [], "at least one chapter"),
            ("chapters", "crossing", "expected an array"),
            ("chapters", ["crossing", "crossing"], "duplicate ID"),
            ("chapters", ["../outside"], "portable lowercase ID"),
            ("chapters", ["nul"], "portable lowercase ID"),
            ("chapters", ["not_here"], "chapters/not_here.json"),
            ("rules/runtime", "fe10.luau@2", "#/rules/runtime"),
            ("rules/modules", [], "expected main.luau"),
            ("rules/modules", ["main.lua"], "expected a .luau module"),
            ("rules/modules", ["main.luau", "test.luau"], "res/test.luau"),
            ("rules/modules", ["main.luau", "main.luau"], "duplicate path"),
            ("overlays", ["river/sign.txt", "RIVER/SIGN.txt"], "duplicate path"),
            ("overlays", ["River/sign.txt"], "mis-cased"),
        ])

    def test_paths(self):
        bad = ["../x", "/tmp/file", "a//b", "a/./b", "a/", "a\\b", "C:/x", "nul.txt",
               "CON", "lpt0.txt", ".hidden", "a.", "a\x00b", "a" * 65, "a:b"]
        self.invalid(MANIFEST, [("overlays", [p], "#/overlays/0: expected") for p in bad])

    def test_module_size(self):
        with (self.root / "res/main.luau").open("wb") as stream:
            stream.truncate(4 * 1024 * 1024 + 1)
        self.check("4 MiB")

    def test_links(self):
        for name in ("database.json", "chapters", "res/main.luau", "files/river"):
            with self.subTest(name=name):
                path = self.root / name
                target = self.root.parent / path.name
                path.rename(target)
                try:
                    path.symlink_to(target, target_is_directory=target.is_dir())
                except OSError as err:
                    if sys.platform == "win32" and err.winerror == 1314:
                        self.skipTest("No privilege to create symlinks")
                    raise
                self.check("link")
                path.unlink()
                target.rename(path)

    def test_json(self):
        source = (self.root / MANIFEST).read_bytes()
        for data, error in [
            (source + b"[]", "trailing"),
            (source.replace(b'"format": 1', b'"format": 1.0000000000000000001'), "integer literal"),
            (source.replace(b'"format": 1', b'"format": 1e0'), "integer literal"),
            (source.replace(b'"format"', b'"format": 99, "format"'), "duplicate field format"),
            (source.replace(b'"modules"', b'"modules": [], "modules"'), "duplicate field modules"),
            (source.replace(b'"name"', b'"title"'), "unknown field title"),
            (source.replace(b'River', b'\xff'), "UTF-8"),
            (b'{}', "missing field format"),
            (b'[]', "expected an object"),
            (b' ' * (2 * 1024 * 1024 + 1), "size limit"),
        ]:
            with self.subTest(error=error):
                (self.root / MANIFEST).write_bytes(data)
                self.check(error)

    def test_database(self):
        self.invalid(DB, [
            ("classes/1/id", "runner", "duplicate ID runner"),
            ("classes/0/move", -1, "#/classes/0/move"),
            ("classes/1/radiant", "../bad", "#/classes/1/radiant"),
            ("characters/0/hp", 0, "#/characters/0/hp"),
            ("characters/1/class", "unknown", "unknown class"),
            ("items/0/uses", 2147483648, "#/items/0/uses"),
            ("items/0/radiant", 31, "#/items/0/radiant"),
            ("terrain/0/name", None, "#/terrain/0/name"),
            ("terrain/1/radiant", "../bad", "#/terrain/1/radiant"),
            ("terrain/1/radiant", 31, "#/terrain/1/radiant"),
            ("terrain/1/cost", 2, "unknown field cost"),
            ("classes/0/base", "PID_EDDIE", "such as JID_NAME"),
            ("characters/0/base", "nell", "such as PID_NAME"),
            ("items/0/base", "IID_IRON SWORD", "such as IID_NAME"),
            ("terrain", [], "unknown terrain"),
        ])

    def test_disc_record(self):
        """Format 1 may name a record of the player's disc, to use it as it is."""
        db = self.read(DB)
        db["classes"][0]["base"] = "JID_BEASTTRIBE_C/F"
        db["characters"][0]["base"] = "PID_IKE"
        db["items"][0]["base"] = "IID_IRONSWORD"
        self.write(DB, db)
        self.check()

    def test_terrain_preset(self):
        db = self.read(DB)
        db["terrain"][1]["radiant"] = "water"
        self.write(DB, db)
        self.check()
        del db["terrain"][1]["radiant"]
        self.write(DB, db)
        self.check()

    def test_chapter(self):
        self.invalid(MAP, [
            ("radiant", None, "#/radiant"),
            ("radiant", {"map": "bmap0101", "x": 1}, "missing field y"),
            ("radiant/map", "../scene", "#/radiant/map"),
            ("radiant/x", -1, "#/radiant/x"),
            ("radiant/y", 1.5, "expected an integer literal"),
            ("map", [], "at least one row"),
            ("map", [[]], "rectangular"),
            ("map/1", ["bank"], "rectangular"),
            ("map/1/1", "road", "#/map/1/1: unknown terrain road"),
            ("units", [], "at least one player"),
            ("units/0/character", "who", "unknown character"),
            ("units/0/items/0", "stone", "unknown item"),
            ("units/0/x", -1, "#/units/0/x"),
            ("units/1/y", 3, "outside map height"),
            ("units/1/id", "courier", "duplicate ID courier"),
            ("units/1/side", "blue", "#/units/1/side"),
            ("units/1", dict(self.read(MAP)["units"][0], id="second"), "tile already occupied"),
            ("victory/x", 5, "outside map width"),
            ("victory/unit", "sentry", "unknown player unit"),
            ("victory", {"kind": "rout", "unit": "courier"}, "unknown field unit"),
            ("victory", {"kind": "wait"}, "#/victory/kind"),
            ("victory/kind", "seize", "#/victory/kind"),
            ("victory/set", [], "unknown field set"),
            ("units/0/deploy", "join", "unknown field deploy"),
            ("units/1/ai", "wait", "unknown field ai"),
            ("units/1/turn", 2, "unknown field turn"),
            ("places", [], "unknown field places"),
            ("moments", [], "unknown field moments"),
            ("events/0/side", "left", "unknown field side"),
            ("events/0/if", "late", "unknown field if"),
            ("defeat/unit", "nell", "unknown player unit"),
            ("events/0/on", "turn", "#/events/0/on"),
            ("events/0/speaker", "courier", "unknown character"),
            ("events/0/text", "", "#/events/0/text"),
        ])
        chapter = self.read(MAP)
        chapter["units"][1]["side"] = "ally"
        chapter["victory"] = {"kind": "rout"}
        self.write(MAP, chapter)
        self.check("rout requires an enemy")

    def test_props(self):
        chapter = self.read(MAP)
        props = [{"model": "house", "x": 0, "y": 0}, {"model": "fence", "x": 1, "y": 2, "turn": 3}]
        for good in ([], props):
            self.write(MAP, dict(chapter, props=good))
            self.check()
        self.write(MAP, dict(chapter, props=props))
        self.invalid(MAP, [
            ("props/0/model", "House 1", "#/props/0/model"),
            ("props/0/x", len(chapter["map"][0]), "#/props/0/x: outside map width"),
            ("props/1/y", len(chapter["map"]), "#/props/1/y: outside map height"),
            ("props/1/turn", 4, "#/props/1/turn: expected an integer in 0..3"),
            ("props/1", {"model": "fence", "x": 1}, "#/props/1"),
            ("props/0/model", "bmap0104/tree_day01", None),
            ("props/0/model", "bmap0407a/x", None),
            ("props/0/model", "bmap0104/" + "a" * 40, None),
            ("props/0/model", "bmap104/x", "#/props/0/model"),
            ("props/0/model", "bmap0104/", "#/props/0/model"),
            ("props/0/model", "bmap0104/../x", "#/props/0/model"),
            ("props/0/model", "bmap0104/A", "#/props/0/model"),
            ("props/0/model", "zmap/x", "#/props/0/model"),
            ("props/0/model", "bmap0104/" + "a" * 41, "#/props/0/model"),
            ("props/0/closed", True, None),
            ("props/0/closed", False, None),
            ("props/0/closed", 1, "#/props/0/closed: expected true or false"),
            ("props/0/closed", "yes", "#/props/0/closed: expected true or false"),
        ])

    def test_heights(self):
        chapter = self.read(MAP)
        w, h = len(chapter["map"][0]), len(chapter["map"])
        level = [[0] * (w + 1) for _ in range(h + 1)]
        rows = f"#/heights: expected {h + 1} rows"
        self.write(MAP, dict(chapter, heights=[[10 * (x + y) % 101 for x in range(w + 1)] for y in range(h + 1)]))
        self.check()
        self.invalid(MAP, [
            ("heights", [], rows),
            ("heights", level[1:], rows),
            ("heights", level + [level[0]], rows),
            ("heights/1", level[1][1:], "#/heights/1: expected"),
            ("heights/2", level[2] + [0], "#/heights/2: expected"),
            ("heights/1/2", 100, None),
            ("heights/1/2", 101, "#/heights/1/2: expected an integer in 0..100"),
            ("heights/1/2", -1, "#/heights/1/2: expected an integer"),
            ("heights/1/2", 1.5, "expected an integer literal"),
            ("heights/1/2", "5", "#/heights/1/2: expected an integer"),
        ])

    def test_target_limits(self):
        m, db, ch = map(self.read, [MANIFEST, DB, MAP])
        for extra in (0, 1):
            db["classes"][0]["move"] = 255 + extra
            db["items"][0]["uses"] = 255 + extra
            db["characters"][0]["hp"] = 127 + extra
            db["terrain"] = db["terrain"][:3] + [
                {"id": f"t{i}", "name": "Tile"} for i in range(253 + extra)]
            self.write(DB, db)
            ch["map"] = [["bank"] * (64 + extra) for _ in range(64)]
            ch["units"] = ch["units"][:2] + [
                dict(ch["units"][1], id=f"u{i}", x=i % 64, y=i // 64 + 2)
                for i in range(252 + extra)]
            ch["units"][0]["items"] = ["lamp"] * (7 + extra)
            self.write(MAP, ch)
            m["chapters"] = ["crossing"] + [f"c{i}" for i in range(59 + extra)]
            for name in m["chapters"][1:]:
                shutil.copyfile(self.root / "chapters/beacon.json", self.root / f"chapters/{name}.json")
            self.write(MANIFEST, m)
            self.check()
            if extra:
                for problem in ("60 chapter", "byte terrain", "64 x 64", "254 live", "7 inventory",
                                "JobData byte", "ItemData byte", "live HP"):
                    self.check(problem, target=True)
            else:
                self.check(target=True)


class Format2Tests(Project):
    """Only what differs from format 1. The same reader handles the rest."""
    example = EXAMPLE2
    LAST = "chapters/beacon.json"

    def test_manifest(self):
        self.check(target=True)
        self.invalid(MANIFEST, [
            ("army", [], "at least one character"),
            ("army", ["nell", "nell"], "duplicate ID nell"),
            ("army", ["nell", "ivo", "who"], "#/army/2: unknown character who"),
            ("army", ["nell"], "unknown army character ivo"),
            ("flags", ["late", "late"], "duplicate ID late"),
            ("flags", [], "unknown flag beacon_warned"),
            ("flags", ["Late"], "portable lowercase ID"),
        ])
        m = self.read(MANIFEST)
        del m["army"]
        self.write(MANIFEST, m)
        self.check("missing field army")

    def test_base(self):
        self.invalid(DB, [
            ("classes/0/base", "PID_EDDIE", "such as JID_NAME"),
            ("characters/0/base", "PID_", "such as PID_NAME"),
            ("characters/0/base", "nell", "such as PID_NAME"),
            ("items/0/base", "IID_IRON SWORD", "such as IID_NAME"),
            ("items/0/base", "IID_" + "A" * 61, "such as IID_NAME"),
            ("classes/0/radiant", "myrmidon", "unknown field radiant"),
        ])
        db = self.read(DB)
        for table in ("classes", "characters", "items"):
            del db[table][0]["base"]
        self.write(DB, db)
        self.check()  # a draft; the target needs all of them
        for table in ("classes", "characters", "items"):
            self.check(f"#/{table}/0: needs a base record", target=True)
        for size, problem in ((15, None), (16, "#/characters/3: ID exceeds 15 characters")):
            shutil.copyfile(self.example / DB, self.root / DB)
            db = self.read(DB)
            db["characters"].append(dict(db["characters"][2], id="w" * size))
            self.write(DB, db)
            self.check(problem, target=True)

    NEW_FIELDS = {
        "classes": {"caps": {"hp": 60, "res": 20}, "ranks": {"sword": "SS", "staff": "E"}, "skills": [],
                    "looks": {"staff": "JID_PRIEST"}, "gains": {"hp": 5, "def": 0}, "sight": 8, "promotes": "warden"},
        "characters": {"level": 5, "stats": {"str": 9, "con": 8}, "growths": {"hp": 80, "res": 0},
                       "ranks": {"sword": "B"}, "skills": ["SID_WRATH", "SID_A/B"]},
        "items": {"might": 9, "hit": 0, "crit": 5, "weight": 7, "rank": "C"},
        "terrain": {"avoid": 20, "def": 1, "res": 0, "heal": 100, "costs": {"foot": 4, "rider": 0}, "fight": "hall"},
    }

    def with_new_fields(self):
        db = self.read(DB)
        for table, fields in self.NEW_FIELDS.items():
            db[table][0].update(deepcopy(fields))
        return db

    def test_values(self):
        db = self.with_new_fields()
        db["terrain"][0]["look"] = "snow"
        self.write(DB, db)
        self.check(target=True)
        self.invalid(DB, [
            ("classes/0/caps", {"con": 1}, "unknown field con"),
            ("classes/0/caps", [], "#/classes/0/caps: expected an object"),
            ("classes/0/ranks", {"spear": "E"}, "unknown field spear"),
            ("classes/0/ranks", {}, "#/classes/0/ranks: expected at least one weapon type"),
            ("classes/0/ranks/sword", "F", "expected one of E D C B A S SS"),
            ("classes/0/looks", {}, "#/classes/0/looks: expected at least one weapon type"),
            ("classes/0/looks", {"spear": "JID_PRIEST"}, "unknown field spear"),
            ("classes/0/looks/staff", "PID_PRIEST", "such as JID_NAME"),
            ("classes/0/looks", {"lance": "JID_SOLDIER"}, "#/classes/0/looks/lance: needs a highest rank in ranks"),
            ("characters/0/looks", {"sword": "JID_BLADE"}, "unknown field looks"),
            ("classes/0/level", 2, "unknown field level"),
            ("characters/0/stats", {"luck": 1}, "unknown field luck"),
            ("characters/0/stats", {"hp": 20}, "unknown field hp"),
            ("characters/0/stats/str", -1, "#/characters/0/stats/str: expected an integer"),
            ("characters/0/stats/str", 1.5, "integer literal"),
            ("characters/0/growths", {"con": 1}, "unknown field con"),
            ("characters/0/growths/hp", "80", "#/characters/0/growths/hp: expected an integer"),
            ("characters/0/ranks/sword", "s", "expected one of"),
            ("characters/0/level", 0, "#/characters/0/level: expected an integer in 1.."),
            ("characters/0/level", 2.5, "integer literal"),
            ("characters/0/caps", {}, "unknown field caps"),
            ("characters/0/skills", "SID_WRATH", "expected an array"),
            ("characters/0/skills", ["SID_WRATH"] * 2, "duplicate skill"),
            ("characters/0/skills", ["wrath"], "such as SID_NAME"),
            ("characters/0/skills", ["SID_"], "such as SID_NAME"),
            ("items/0/might", -1, "#/items/0/might: expected an integer"),
            ("items/0/weight", 0.5, "integer literal"),
            ("items/0/price", -1, "#/items/0/price: expected an integer"),
            ("items/0/rank", "Z", "expected one of"),
            ("items/0/range", 2, "unknown field range"),
            ("items/0/skills", [], "unknown field skills"),
        ])

    def test_portrait(self):
        art = self.root / "art"
        (art / "army").mkdir(parents=True)
        (art / "army/nell.png").write_bytes(b"not read here")
        db = self.read(DB)
        for person in db["characters"][:2]:  # two may share one
            person["portrait"] = "army/nell.png"
        self.write(DB, db)
        self.check(target=True)
        self.invalid(DB, [("characters/0/portrait", path, "#/characters/0/portrait: " + problem) for path, problem in (
            ("", "expected non-blank"), (3, "expected"), ("nell.jpg", "expected a portable"), (".png", "expected a portable"),
            ("../nell.png", "expected a portable"), ("/nell.png", "expected a portable"), ("army\\nell.png", "expected a portable"),
            ("nell.png", "missing, mis-cased or linked file art/nell.png"), ("Army/nell.png", "missing, mis-cased"))])
        with (art / "army/nell.png").open("wb") as stream:
            stream.truncate((4 << 20) + 1)
        self.check("#/characters/0/portrait: unreadable or larger than 4 MiB: art/army/nell.png")

    def test_model(self):
        art = self.root / "art"
        art.mkdir()
        (art / "nell.model").write_bytes(b"not read here")
        db = self.read(DB)
        db["characters"][0]["model"] = "nell.model"
        self.write(DB, db)
        self.check(target=True)
        self.invalid(DB, [("characters/0/model", path, "#/characters/0/model: " + problem) for path, problem in (
            (3, "expected"), ("nell.png", "expected a portable relative path to a .model recipe"), (".model", "expected a portable"),
            ("../nell.model", "expected a portable"), ("Nell.model", "missing, mis-cased or linked file art/Nell.model"))])
        (art / "lance.model").write_bytes(b"not read here")
        db["characters"][0]["model"] = ["nell.model", "lance.model"]
        self.write(DB, db)
        self.check(target=True)
        self.invalid(DB, [("characters/0/model", value, "#/characters/0/model" + problem) for value, problem in (
            ([], ": expected 1..8 recipes"), (["nell.model"] * 9, ": expected 1..8 recipes"),
            (["nell.model", "nell.png"], "/1: expected a portable relative path to a .model recipe"),
            (["nell.model", "spear.model"], ": missing, mis-cased or linked file art/spear.model"))])

    def test_icon(self):
        art = self.root / "art"
        (art / "items").mkdir(parents=True)
        (art / "items/knife.png").write_bytes(b"not read here")
        db = self.read(DB)
        for item in db["items"][:2]:  # two may share one
            item["icon"] = "items/knife.png"
        self.write(DB, db)
        self.check(target=True)
        self.invalid(DB, [("items/0/icon", path, "#/items/0/icon: " + problem) for path, problem in (
            ("", "expected non-blank"), (3, "expected"), ("knife.jpg", "expected a portable"), ("../knife.png", "expected a portable"),
            ("knife.png", "missing, mis-cased or linked file art/knife.png"))])

    def test_music(self):
        art = self.root / "art"
        (art / "songs").mkdir(parents=True)
        (art / "songs/ford.wav").write_bytes(b"not read here")
        chapter = self.read(MAP)
        for music in ("BGM_MAP04", "songs/ford.wav"):
            chapter["music"] = music
            self.write(MAP, chapter)
            self.check(target=True)
        self.invalid(MAP, [("music", value, "#/music: " + problem) for value, problem in (
            ("", "expected non-blank"), (3, "expected"), ("BGM_", "expected a disc record"), ("bgm_map04", "expected a disc record"),
            ("songs/ford.mp3", "expected a disc record"), ("../ford.wav", "expected a portable"),
            ("ford.wav", "missing, mis-cased or linked file art/ford.wav"))])
        with (art / "songs/ford.wav").open("wb") as f:
            f.truncate((64 << 20) + 1)
        self.check(MAP + "#/music: unreadable or larger than 64 MiB: art/songs/ford.wav")

    def test_preparations(self):
        chapter = self.read(self.LAST)
        self.write(self.LAST, dict(chapter, preparations=True))
        self.check(target=True)
        self.invalid(self.LAST, [("preparations", value, "#/preparations: " + problem) for value, problem in (
            (False, "expected true, or no such field"), (1, "expected"), ("yes", "expected"))])

    def test_fog(self):
        chapter, database = self.read(self.LAST), self.read(DB)
        for turn in (1, 98):
            self.write(self.LAST, dict(chapter, fog={"turn": turn}))
            self.check(target=True)
        self.invalid(self.LAST, [("fog", value, "#/fog" + problem) for value, problem in (
            (True, ": expected an object"), ({}, ""), ({"turn": 0}, "/turn: expected"), ({"turn": 99}, "/turn: expected an integer in 1..98"),
            ({"turn": 1, "sight": 3}, ""))])
        self.write(self.LAST, chapter)
        for value, problem in ((0, None), (20, None), (21, "#/classes/0/sight: expected an integer in 0..20"), (-1, "#/classes/0/sight"), ("3", "#/classes/0/sight")):
            with self.subTest(sight=value):
                self.write(DB, dict(database, classes=[dict(database["classes"][0], sight=value)] + database["classes"][1:]))
                self.check(problem, target=True)

    def test_terrain_bonuses(self):
        db = self.read(DB)
        preset = next(i for i, t in enumerate(db["terrain"]) if "radiant" in t)
        at = f"terrain/{preset}"
        db["terrain"][preset].update(avoid=20, heal=0, res=100)
        db["terrain"][preset]["def"] = 1
        self.write(DB, db)
        self.check(target=True)
        self.invalid(DB, [(f"{at}/{field}", value, f"#/{at}/{field}: {problem}") for field, value, problem in (
            ("avoid", -1, "expected an integer"), ("def", "1", "expected an integer"), ("heal", None, "expected an integer"))] +
            [(f"{at}/hit", 5, "unknown field hit"), (f"{at}/costs", {}, f"#/{at}/costs: expected at least one cost"),
             (f"{at}/costs", {"boat": 1}, "unknown field boat"), (f"{at}/costs", {"foot": -1}, f"#/{at}/costs/foot: expected an integer"),
             (f"{at}/costs", 3, f"#/{at}/costs: expected an object"), (f"{at}/fight", "moon", f"#/{at}/fight: expected one of"),
             (f"{at}/look", "moon", f"#/{at}/look: expected one of")])
        self.write(DB, dict(db, terrain=[dict(t, costs={"foot": 21}) if n == preset else t for n, t in enumerate(db["terrain"])]))
        self.check(f"database.json#/{at}/costs/foot: exceeds 20", target=True)
        self.write(DB, dict(db, terrain=[{"id": t["id"], "name": t["name"], "costs": {"foot": 1}} if n == preset else t for n, t in enumerate(db["terrain"])]))
        self.check(f"#/{at}/costs: needs a radiant terrain to change")
        self.write(DB, dict(db, terrain=[{"id": t["id"], "name": t["name"], "fight": "cave"} if n == preset else t for n, t in enumerate(db["terrain"])]))
        self.check(f"#/{at}/fight: needs a radiant terrain to change")
        self.write(DB, dict(db, terrain=[{"id": t["id"], "name": t["name"], "look": "snow"} if n == preset else t for n, t in enumerate(db["terrain"])]))
        self.check(f"#/{at}/look: needs a radiant terrain to change")
        db["terrain"][preset]["heal"] = 101
        self.write(DB, db)
        self.check()  # only the target has limits
        self.check(f"database.json#/{at}/heal: exceeds 100", target=True)
        db["terrain"][preset]["heal"] = 10
        bare = deepcopy(db)
        del bare["terrain"][preset]["radiant"]
        self.write(DB, bare)
        self.check(f"#/{at}/avoid: needs a radiant terrain to change")
        for n in range(20):
            db["terrain"].append(dict(db["terrain"][preset], id=f"own-{n}"))
        self.write(DB, db)
        self.check("database.json#/terrain: exceeds 20 terrains with bonuses, costs or fights of their own", target=True)

    def test_value_limits(self):
        original = self.with_new_fields()
        skills = [f"SID_{i}" for i in range(7)]
        for path, at, over, problem in (
                ("characters/0/stats/str", 127, 128, "exceeds 127"),
                ("classes/0/caps/hp", 127, 128, "exceeds 127"),
                ("characters/0/growths/hp", 255, 256, "exceeds 255"),
                ("items/0/might", 255, 256, "exceeds 255"),
                ("items/0/weight", 255, 256, "exceeds 255"),
                ("characters/0/level", 20, 21, "exceeds 20"),
                ("characters/0/skills", skills[:6], skills, "exceeds the 6 skills"),
                ("classes/0/skills", skills[:6], skills, "exceeds the 6 skills")):
            for value, expected in ((at, None), (over, f"database.json#/{path}: {problem}")):
                with self.subTest(path=path, value=value):
                    db = deepcopy(original)
                    table, index, *keys, field = path.split("/")
                    node = db[table][int(index)]
                    for key in keys:
                        node = node[key]
                    node[field] = value
                    self.write(DB, db)
                    self.check()  # only the target has limits
                    self.check(expected, target=True)

    def test_values_need_format_2(self):
        shutil.rmtree(self.root)
        shutil.copytree(EXAMPLE, self.root)
        self.invalid(DB, [(f"{table}/0/{field}", value, f"unknown field {field}")
                          for table, fields in self.NEW_FIELDS.items() for field, value in fields.items()])
        db = self.read(DB)
        db["terrain"][0]["look"] = "snow"  # the ground texture of a preset, in both formats
        self.write(DB, db)
        self.check("" if "radiant" in db["terrain"][0] else "#/terrain/0/look: needs a radiant terrain to change")
        db["terrain"][0]["radiant"] = "plain"
        self.write(DB, db)
        self.check()

    def test_deployment(self):
        self.invalid(MAP, [
            ("units/0/deploy", "forced", "unknown field items"),
            ("units/0/deploy", "free", "unknown field"),
            ("units/0/deploy", "later", "#/units/0/deploy"),
            ("units/0/side", "enemy", "unknown field deploy"),
            ("units/2/side", "player", "missing field deploy"),
            ("units/0/ai", "wait", "#/units/0/ai: a player unit has none"),
            ("units/2/ai", "flee", "expected one of advance near wait hold idle walk raid"),
            ("units/2/ai", "walk", "#/units/2: missing field to"),
            ("units/2/to", {"x": 0, "y": 0}, "#/units/2/to: only the ai walk goes to a tile"),
            ("units/0/to", {"x": 0, "y": 0}, "unknown field to"),
            ("units/2/ai", 1, "#/units/2/ai"),
            ("units/0/turn", 2, "#/defeat/unit: courier arrives later"),
            ("units/1/turn", 1, "#/units/1/turn: expected an integer in 2..99"),
            ("units/2/turn", 1, "#/units/2/turn: expected an integer in 2..99"),
            ("units/2/turn", 100, "#/units/2/turn: expected an integer in 2..99"),
            ("units/2/turn", "3", "#/units/2/turn"),
            ("units/2/phase", "enemy", "#/units/2: missing field turn"),
            ("units/0/phase", "enemy", "#/units/0/phase: a player unit arrives in the player's phase"),
            ("units/2/deploy", "join", "unknown field deploy"),
            ("units/0/character", "watch", "unknown army character watch"),
            ("units/2/character", "ivo", "#/units/2/character: a character of the army is a player unit, or joins in a talk of this chapter"),
            ("units/1/character", "nell", "placed twice"),
            ("units/0", "courier", "#/units/0: expected an object"),
            ("units/0", {"id": "a", "side": "player", "deploy": "forced", "character": "nell", "x": 0, "y": 1},
             "nell has not joined"),
        ])
        for name, unit in ((MAP, 1), (self.LAST, 1)):  # who joins, and a free place
            ch = self.read(name)
            ch["units"][unit]["turn"] = 2
            self.write(name, ch)
            self.check(target=True)
            del ch["units"][unit]["turn"]
            self.write(name, ch)
        self.invalid(self.LAST, [
            ("units/0", dict(self.read(self.LAST)["units"][0], deploy="join", items=[]), "nell joined in an earlier"),
            ("units/1/character", "ivo", "unknown field character"),
            ("units/1/items", [], "unknown field items"),
        ])
        ch = self.read(MAP)
        ch["units"][0] = {"id": "courier", "side": "player", "deploy": "free", "x": 0, "y": 1}
        ch["units"][1]["deploy"] = "free"
        for field in ("items", "character"):
            del ch["units"][1][field]
        self.write(MAP, ch)
        self.check("at least one player unit that joins or is forced")

    def test_objectives(self):
        self.invalid(MAP, [
            ("victory/kind", "reach", "expected one of rout boss survive seize arrive escape"),
            ("victory/unit", "sentry", "unknown player unit"),
            ("victory/x", 5, "outside map width"),
            ("victory/set", ["other"], "unknown flag other"),
            ("victory/set", ["beacon_warned"] * 2, "duplicate flag"),
            ("victory", {"kind": "rout", "x": 1}, "unknown field x"),
            ("events/0/if", "other", "unknown flag other"),
        ])
        self.invalid(self.LAST, [("victory/unit", "second", "unknown player unit second")])  # nobody yet
        ch = self.read(MAP)
        ch["victory"] = {"kind": "rout", "set": ["beacon_warned"]}
        self.write(MAP, ch)
        self.check(target=True)
        ch["units"][2]["turn"] = 3  # the only enemy: the chapter would be won before it comes
        self.write(MAP, ch)
        self.check("#/victory: rout requires an enemy who is there from the start")

    def test_enemy_phase(self):
        original, db = self.read(MAP), self.read(DB)
        db["characters"].append(dict(next(c for c in db["characters"] if c["id"] == "watch"), id="late"))
        self.write(DB, db)
        def case(problem=None, events=(), moments=(), **more):
            with self.subTest(more=more, moments=moments):
                late = dict(original["units"][2], id="patrol", character="late", x=0, y=0, **more)
                self.write(MAP, dict(original, units=original["units"] + [late], events=original["events"] + list(events), moments=list(moments)))
                self.check(problem, target=True)
        self.assertNotIn((0, 0), [(u["x"], u["y"]) for u in original["units"]])
        case(turn=1, phase="enemy")
        case(turn=99, phase="enemy")
        case("#/units/3/turn: expected an integer in 1..99", turn=0, phase="enemy")
        case("#/units/3/turn: expected an integer in 1..99", turn=100, phase="enemy")
        case("#/units/3/turn: expected an integer in 2..99", turn=1)
        case("#/units/3/phase: expected one of enemy", turn=2, phase="player")
        walk = lambda on: [{"on": on, "walk": [{"unit": "patrol", "x": 0, "y": 1}]}]
        turn = lambda n: [{"id": "dusk", "on": "turn", "turn": n}]
        # The lines of a turn are said in the player's phase, before.
        case("patrol arrives in the enemy phase of turn 2, after this line", walk("dusk"), turn(2), turn=2, phase="enemy")
        case(None, walk("dusk"), turn(3), turn=2, phase="enemy")
        case(None, walk("dusk"), turn(2), turn=2)
        case(None, walk("met"), [{"id": "met", "on": "arrival", "unit": "patrol"}], turn=1, phase="enemy")

    def test_condition(self):
        original, db, manifest = self.read(MAP), self.read(DB), self.read(MANIFEST)
        db["characters"].append(dict(next(c for c in db["characters"] if c["id"] == "watch"), id="late"))
        self.write(DB, db)
        self.write(MANIFEST, dict(manifest, flags=manifest["flags"] + ["alarm"]))
        def case(problem=None, events=(), moments=(), fields={}, **more):
            with self.subTest(more=more, moments=moments):
                late = dict(original["units"][2], id="patrol", character="late", x=0, y=0, **more)
                self.write(MAP, dict(original, units=original["units"] + [late], events=original["events"] + list(events), moments=list(moments), **fields))
                self.check(problem, target=True)
        yes, no, both = {"if": "alarm"}, {"unless": "alarm"}, {"if": "alarm", "unless": manifest["flags"][0]}
        for flags in (yes, no, both):
            case(turn=2, **flags)
            case(turn=1, phase="enemy", **flags)
            case("#/units/3: missing field turn", **flags)
        case("#/units/3/unless: the same flag as if: this unit would never come", turn=2, **yes, **no)
        case("#/units/3/if", turn=2, **{"if": "nobody"})
        two = ["alarm", manifest["flags"][0]]
        for count, problem in (({"of": two, "most": 0}, None), ({"of": two, "most": 1}, None), ({"of": two, "least": 1}, None), ({"of": two, "least": 2}, None),
                               ({"of": two, "most": 2}, "flags/most: expected less than the number of flags"), ({"of": two, "least": 3}, "flags/least: expected no more than the number of flags"),
                               ({"of": two, "least": 0}, "flags/least"), ({"of": two, "least": 1, "most": 1}, "unknown field least"), ({"of": two}, "missing field least"),
                               ({"of": [], "least": 1}, "flags/of: expected at least one flag"), ({"of": ["alarm"] * 2, "most": 1}, "duplicate flag"), ({"of": ["rain"], "most": 0}, "unknown flag rain")):
            case(problem, turn=2, flags=count)
        case("#/units/3: missing field turn", flags={"of": two, "most": 1})
        case("#/victory/unit: patrol comes under a condition, and nobody could win without it", turn=2, **yes, fields={"victory": {"kind": "boss", "unit": "patrol"}})
        self.write(MAP, dict(original, units=[dict(original["units"][0], turn=2, **yes)] + original["units"][1:]))
        self.check("#/victory/unit: nell may never have joined", target=True)
        walk = lambda on: [{"on": on, "walk": [{"unit": "patrol", "x": 0, "y": 1}]}]
        case("patrol comes under a condition: nobody knows whether it is there", walk("dusk"), [{"id": "dusk", "on": "turn", "turn": 9}], turn=2, **yes)
        case(None, walk("met"), [{"id": "met", "on": "arrival", "unit": "patrol"}], turn=2, **yes)

    def test_one_tile(self):
        original = self.read(MAP)
        foe = original["units"][2]
        def case(problem, *arrivals):
            with self.subTest(arrivals=arrivals):
                self.write(MAP, dict(original, units=original["units"] + [dict(foe, id="more_%d" % i, **a) for i, a in enumerate(arrivals)]))
                self.check(problem, target=True)
        late, night = lambda n: {"turn": n}, lambda n: {"turn": n, "phase": "enemy"}
        case(None, night(1), late(2), night(2), late(3))
        case("#/units/3: tile already occupied", {})
        case("#/units/4: tile already occupied by a unit that arrives at the same time", late(2), late(2))
        case("#/units/5: tile already occupied by a unit that arrives at the same time", night(2), late(2), night(2))
        self.write(MAP, dict(original, units=original["units"] + [dict(foe, id="more", x=original["units"][0]["x"], y=original["units"][0]["y"], turn=2)]))
        self.check(target=True)  # the tile of a unit of the player

    def test_other_objectives(self):
        original = self.read(MAP)
        self.assertEqual([u["id"] for u in original["units"]], ["courier", "guide", "sentry"])
        lost = {"kind": "unit_lost", "unit": "courier"}
        leave = {"kind": "escape", "unit": "courier", "x": 4, "y": 1}
        both = dict(lost, others=["guide"])

        def case(victory, defeat, problem=None, turns={}, twice=False, phase=False):
            with self.subTest(victory=victory, defeat=defeat, turns=turns):
                ch = json.loads(json.dumps(original))
                ch.update(victory=victory, defeat=defeat)
                for unit, turn in turns.items():
                    ch["units"][unit]["turn"] = turn
                    if phase: ch["units"][unit]["phase"] = "enemy"
                if twice:
                    ch["units"].append(dict(ch["units"][2], id="again", x=0, y=0))
                self.write(MAP, ch)
                self.check(*([problem] if problem else []), **({} if problem else {"target": True}))

        boss = {"kind": "boss", "unit": "sentry"}
        case(boss, lost)
        case(boss, lost, turns={2: 4})  # a boss may come later
        case(boss, lost, "#/victory/unit: watch is placed twice", twice=True)
        case(dict(boss, unit="guide"), lost, "#/victory/unit: unknown enemy unit guide")
        case(dict(boss, x=1), lost, "unknown field x")
        case({"kind": "survive", "turns": 98, "set": ["beacon_warned"]}, both)
        for turns in (0, 99):
            case({"kind": "survive", "turns": turns}, lost, "#/victory/turns: expected an integer in 1..")
        case({"kind": "survive"}, lost, "missing field turns")
        case(leave, lost)
        case(dict(leave, unit="guide"), lost, "#/victory/unit: an escape needs a unit of the defeat")
        case(dict(leave, unit="guide"), both)
        case(dict(leave, unit="guide"), both, "#/victory/unit: an escape needs a unit of the defeat", turns={1: 2})
        case(leave, dict(lost, turns=98))
        for turns in (0, 99):
            case(leave, dict(lost, turns=turns), "#/defeat/turns: expected an integer in 1..")
        case(boss, dict(both, turns=3), "#/defeat/turns: sentry arrives after the turn limit", turns={2: 4})
        case(boss, dict(both, turns=4), "#/defeat/turns: sentry arrives after the turn limit", turns={2: 4}, phase=True)
        case(boss, dict(both, turns=5), turns={2: 4}, phase=True)
        case(boss, dict(both, turns=4), turns={1: 3, 2: 4})  # a unit of the defeat may come later, not the first one
        case({"kind": "survive", "turns": 5}, dict(lost, turns=5), "#/defeat/turns: the turn limit must be longer than the 5")
        case({"kind": "survive", "turns": 5}, dict(lost, turns=6))
        case(boss, dict(lost, others=["courier"]), "#/defeat/others/0: duplicate unit")
        case({"kind": "survive", "turns": 5}, dict(lost, others=["sentry"]), "#/defeat/others/0: unknown player unit sentry")
        original["units"][2]["side"] = "ally"
        case({"kind": "survive", "turns": 5}, dict(lost, others=["guide", "sentry"]))
        case({"kind": "survive", "turns": 5}, dict(lost, others=["sentry"]), turns={2: 2})
        case({"kind": "survive", "turns": 5}, dict(lost, others=["sentry"]), "#/defeat/others/0: watch is placed twice in this chapter, a defeat needs", twice=True)
        case({"kind": "survive", "turns": 5}, dict(lost, unit="sentry"), "#/defeat/unit: unknown player unit sentry")
        original["units"][2]["side"] = "enemy"
        case(boss, dict(lost, others=["guide", "guide"]), "#/defeat/others/1: duplicate unit")
        case(boss, dict(lost, others=["sentry"]), "#/defeat/others/0: unknown player unit sentry")
        # Whoever a defeat names is alive in the next chapter, and may be its goal.
        last = self.read(self.LAST)
        ivo = {"id": "second", "character": "ivo", "side": "player", "deploy": "forced", "x": last["units"][1]["x"], "y": last["units"][1]["y"]}
        last["units"][1] = ivo
        last["defeat"]["others"] = ["second"]
        self.write(self.LAST, last)
        case(boss, lost, "#/defeat/others/0: ivo may have died before")
        case(boss, both)
        # Whoever has left would take the free place of a later turn.
        last["units"][1] = {"id": "second", "side": "player", "deploy": "free", "x": ivo["x"], "y": ivo["y"]}
        last["victory"]["kind"] = "escape"
        last["defeat"] = {"kind": "unit_lost", "unit": last["victory"]["unit"]}
        self.write(self.LAST, last)
        self.check(target=True)
        last["units"][1]["turn"] = 2
        self.write(self.LAST, last)
        self.check("#/victory: a chapter with an escape has no free place with a turn")

    def test_places(self):
        visit = {"kind": "visit", "x": 1, "y": 0, "text": "Nobody."}
        chest = {"kind": "chest", "x": 0, "y": 0, "item": "lamp"}
        door = {"kind": "door", "x": 0, "y": 0}
        wall = {"kind": "wall", "x": 0, "y": 0, "hp": 20}
        shop = {"kind": "vendor", "x": 1, "y": 0, "items": ["hatchet", "lamp"]}
        arena = {"kind": "arena", "x": 1, "y": 0, "items": ["hatchet"], "opponents": ["watch"]}
        tree = {"kind": "tree", "x": 0, "y": 0, "hp": 20, "to": {"x": 1, "y": 0}, "terrain": "path"}
        original = self.read(MAP)
        for places, problem in (
                ([visit], None), ([dict(visit, speaker="watch", item="lamp"), dict(visit, x=0)], None),
                ([dict(visit, kind="shop")], "#/places/0/kind: expected one of visit armory vendor secret arena chest door wall tree ballista"),
                ([chest, visit], None), ([dict(chest, text="Open.")], "unknown field text"), ([dict(visit, kind="chest", item="lamp")], "unknown field text"),
                ([{"kind": "chest", "x": 0, "y": 0}], "missing field item"),
                ([dict(chest, x=original["units"][2]["x"], y=original["units"][2]["y"])], "#/places/0: a unit stands on the tile of the chest"),
                ([door, visit], None), ([dict(door, set=["beacon_warned"])], None), ([dict(door, set=["beacon_warned"], sealed=True)], "#/places/0/set: no unit opens this door"), ([dict(door, turn=3)], None), ([dict(door, turn=4)], "#/places/0/turn: expected an integer in 0..3"),
                ([dict(door, item="lamp")], "unknown field item"), ([dict(chest, turn=1)], "unknown field turn"),
                ([dict(door, x=original["units"][2]["x"], y=original["units"][2]["y"])], "#/places/0: a unit stands on the tile of the door"),
                ([wall, visit], None), ([dict(wall, turn=2, hp=100)], None), ([dict(wall, hp=0)], "#/places/0/hp"), ([dict(wall, hp=101)], "#/places/0/hp: expected an integer in 1..100"),
                ([tree], None), ([tree, visit], "#/places/1: tile already used"), ([visit, tree], "#/places/1/to: tile already used"),
                ([dict(tree, to={"x": 2, "y": 0})], "#/places/0/to: expected a tile beside the tree"), ([dict(tree, to={"x": 0, "y": 0})], "#/places/0/to: expected a tile beside the tree"),
                ([dict(tree, terrain="moon")], "unknown terrain moon"), ([dict(tree, turn=1)], "unknown field turn"), ([dict(wall, terrain="path")], "unknown field terrain"),
                ([dict(door, kind="wall")], "missing field hp"), ([dict(door, hp=9)], "unknown field hp"),
                ([dict(chest, kind="ballista"), visit], None), ([dict(chest, kind="ballista", turn=3, x=original["units"][2]["x"], y=original["units"][2]["y"])], None),
                ([dict(chest, kind="ballista", turn=4)], "#/places/0/turn: expected an integer in 0..3"), ([dict(door, kind="ballista")], "missing field item"),
                ([dict(chest, kind="ballista", hp=9)], "unknown field hp"), ([dict(chest, kind="ballista", item="gold")], "unknown item gold"),
                ([dict(visit, x=5)], "#/places/0/x: outside map width"),
                ([visit, visit], "#/places/1: tile already used"),
                ([dict(shop, kind="armory"), dict(shop, x=0)], None), ([dict(shop, kind="secret", needs="lamp"), dict(shop, x=0, needs="lamp")], None),
                ([arena, dict(arena, x=0)], None), ([dict(arena, opponents=[])], "#/places/0/opponents: expected at least one character"),
                ([dict(arena, opponents=["watch", "watch"])], "#/places/0/opponents/1: duplicate character"), ([dict(arena, opponents=["nobody"])], "unknown character nobody"),
                ([dict(arena, opponents=["nell"])], "#/places/0/opponents/0: nell is in the army"), ([dict(arena, items=[])], "#/places/0/items: expected at least one item"),
                ([dict(arena, items=["hatchet"] * 2)], "#/places/0/items/1: lent twice here"), ([dict(arena, needs="lamp")], "unknown field needs"),
                ([dict(shop, opponents=["watch"])], "unknown field opponents"),
                ([dict(shop, needs="gold")], "unknown item gold"), ([dict(visit, needs="lamp")], "unknown field needs"), ([dict(shop, items=[])], "#/places/0/items"),
                ([dict(shop, items=["lamp", "lamp"])], "#/places/0/items/1: sold twice here"), ([dict(shop, items=["gold"])], "unknown item gold"),
                ([dict(shop, text="Hello.")], "unknown field text"), ([dict(visit, items=["lamp"])], "unknown field items"),
                ([{"kind": "vendor", "x": 1, "y": 0}], "missing field items"), ([dict(shop, x=4, y=1)], "#/places/0: tile already used by the objective"),
                ([dict(visit, x=4, y=1)], "#/places/0: tile already used by the objective"),
                ([dict(visit, text="")], "#/places/0/text"),
                ([dict(visit, speaker="nobody")], "unknown character nobody"),
                ([dict(visit, item="gold")], "unknown item gold"),
                ([dict(visit, once=True)], "unknown field once"),
                ([dict(visit, set=["beacon_warned"])], None), ([dict(visit, set=["rain"])], "#/places/0/set/0: unknown flag rain"), ([dict(chest, set=["beacon_warned"])], "unknown field set"),
                ([dict(visit, destroyable=True)], None), ([dict(visit, destroyable=False)], "#/places/0/destroyable: expected true, or no such field"),
                ([dict(chest, destroyable=True)], "unknown field destroyable"),
                ([{"kind": "visit", "x": 1, "y": 0}], "missing field text")):
            with self.subTest(places=places):
                self.write(MAP, dict(original, places=places))
                self.check(problem, target=True)
        at = {"x": 0, "y": 0}
        gate = {"id": "gate", "on": "turn", "turn": 2, "opens": [at]}
        said = original["events"] + [dict(original["events"][0], on="gate")]
        for sealed, moment, problem in (
                (door, gate, None), (dict(door, sealed=True), gate, None), (dict(door, sealed=True), dict(gate, opens=[]), "#/moments/0/opens: expected at least one door"),
                (dict(door, sealed=False), gate, "#/places/0/sealed: expected true, or no such field"), (dict(wall, sealed=True), gate, "unknown field sealed"),
                (wall, gate, "#/moments/0/opens: no door stands on 0, 0"), (door, dict(gate, opens=[at, at]), "#/moments/0/opens/1: the same door twice"),
                (door, dict(gate, opens=[dict(at, x=5)]), "#/moments/0/opens/0/x: outside map width")):
            with self.subTest(place=sealed, moment=moment):
                self.write(MAP, dict(original, places=[sealed], moments=[moment], events=said))
                self.check(problem, target=True)
        self.write(MAP, original)
        m = self.read(MANIFEST)
        m["flags"] = ["beacon_warned"] + [f"f{i}" for i in range(94)]
        self.write(MANIFEST, m)
        for count in (1, 2): # each takes one of the 96 positions
            self.write(MAP, dict(original, places=[visit, dict(visit, x=0)][:count]))
            self.check(None if count == 1 else "#/places: exceeds 96 flag positions", target=True)

    def test_prices_and_gold(self):
        db, m = self.read(DB), self.read(MANIFEST)
        uses = db["items"][0]["uses"]
        for price, problem in ((0, None), (uses * 10, None), (uses * 65535, None), (uses * 10 + 1, "expected a multiple of"),
                               (uses * 65536, "expected at most 65535 for each use")):
            with self.subTest(price=price):
                db["items"][0]["price"] = price
                self.write(DB, db)
                self.check(problem, target=True)
        self.write(DB, dict(db, items=[dict(db["items"][0], price=uses)] + db["items"][1:]))
        for gold, problem in ((0, None), (9999999, None), (10000000, "#/gold: expected an integer in 0..9999999"), (-1, "#/gold: expected an integer")):
            with self.subTest(gold=gold):
                self.write(MANIFEST, dict(m, gold=gold))
                self.check(problem, target=True)

    def test_visits_that_bring_a_unit(self):
        original, last = self.read(MAP), self.read(self.LAST)
        visit = {"kind": "visit", "x": 1, "y": 0, "text": "Take me with you.", "unit": "guide"}
        def chapter(*places, turn=None, **more):
            units = json.loads(json.dumps(original["units"]))
            if turn: units[1]["turn"] = turn
            return dict(original, units=units, places=list(places), **more)
        walk = lambda on: [{"on": on, "walk": [{"unit": "guide", "x": 1, "y": 1}]}]
        dusk = lambda turn: [{"id": "dusk", "on": "turn", "turn": turn}]
        arrive = dict(original["victory"], unit="guide")
        for value, problem in (
                (chapter(visit), None), (chapter(visit, turn=3), None),
                (chapter(dict(visit, unit="nobody")), "#/places/0/unit: unknown player unit nobody"),
                (chapter(dict(visit, unit="sentry")), "#/places/0/unit: unknown player unit sentry"),
                (chapter(dict(visit, unit="courier")), "#/places/0/unit: courier arrives later, the defeat needs a unit who is there from the start"),
                (chapter(visit, dict(visit, x=0)), "#/places/1/unit: guide comes with another visit"),
                (chapter(dict(visit, destroyable=True)), None),
                (chapter(dict(visit, destroyable=True, later=True)), None), (chapter(dict(visit, later=True), turn=3), None),
                (chapter(dict(visit, later=False)), "#/places/0/later: expected true, or no such field"),
                (chapter({"kind": "visit", "x": 1, "y": 0, "text": "Go.", "later": True}), "#/places/0/later: the visit brings no unit that could join later"),
                (chapter(dict(visit, later=True), victory=arrive), "#/places/0/unit: nobody has to make this visit, the victory needs guide"),
                (chapter(dict(visit, destroyable=True), turn=3), "#/places/0/destroyable: guide comes at its turn even without the visit"),
                (chapter({"kind": "chest", "x": 0, "y": 0, "item": "lamp", "unit": "guide"}), "unknown field unit"),
                (chapter(dict(visit, gold=1)), None), (chapter(dict(visit, gold=9999999, item="lamp")), None),
                (chapter(dict(visit, gold=0)), "#/places/0/gold"), (chapter(dict(visit, gold=10000000)), "#/places/0/gold: expected an integer in 1..9999999"),
                (chapter(dict(visit, gold="5")), "#/places/0/gold"),
                (chapter({"kind": "chest", "x": 0, "y": 0, "item": "lamp", "gold": 5}), "unknown field gold"),
                (chapter(visit, victory=arrive), "#/places/0/unit: nobody has to make this visit, the victory needs guide"),
                (chapter(visit, turn=3, victory=arrive), None),
                (chapter(visit, events=original["events"] + walk("start")), "guide comes with a visit, which nobody has made before this line"),
                (chapter(visit, turn=3, events=original["events"] + walk("dusk"), moments=dusk(1)), "guide comes with a visit"),
                (chapter(visit, turn=3, events=original["events"] + walk("dusk"), moments=dusk(2)), None),
                # Its arrival has lines of its own, whichever way it comes.
                (chapter(visit, events=original["events"] + walk("met"), moments=[{"id": "met", "on": "arrival", "unit": "guide"}]), None),
                (chapter(turn=3, events=original["events"] + walk("met"), moments=[{"id": "met", "on": "arrival", "unit": "guide"}]), None),
                (chapter(events=original["events"] + walk("met"), moments=[{"id": "met", "on": "arrival", "unit": "guide"}]), "#/moments/0/unit: guide is there from the start")):
            with self.subTest(problem=problem):
                self.write(MAP, value)
                self.check(problem, target=True)
        # Without a turn nobody knows whether the character is in the army later, even when its death would be a defeat.
        others = dict(original["defeat"], others=["guide"])
        later = dict(last, units=[u for u in last["units"] if u.get("deploy") != "free"])
        later["units"] = [u for u in later["units"] if u.get("character") != "ivo"] + [{"id": "friend", "character": "ivo", "side": "player", "deploy": "forced", "x": 0, "y": 0}]
        for named, turn, more, problem in ((False, None, {}, None), (True, None, {}, "ivo may never have joined"), (True, 3, {}, None),
                                           (True, None, {"later": True}, None), (True, None, {"later": True, "destroyable": True}, None)):
            with self.subTest(named=named, turn=turn, more=more):
                self.write(MAP, chapter(dict(visit, **more), turn=turn, defeat=others))
                self.write(self.LAST, dict(later, defeat=dict(later["defeat"], **({"others": ["friend"]} if named else {}))))
                self.check(problem, target=True)

    def test_talks_that_recruit(self):
        original, last, manifest = self.read(MAP), self.read(self.LAST), self.read(MANIFEST)
        self.write(MANIFEST, dict(manifest, army=manifest["army"] + ["watch"]))
        units = [u for u in last["units"] if u.get("deploy") != "free" and u.get("character") != "watch"]
        self.write(self.LAST, dict(last, units=units)) # there it is an enemy
        talk = {"id": "sway", "on": "talk", "unit": "courier", "with": "sentry", "joins": True}
        again = dict(talk, id="plea", unit="guide")
        line = lambda on: {"on": on, "speaker": "watch", "text": "I am with you."}
        def chapter(*moments, more={}, events=(), **fields):
            units = json.loads(json.dumps(original["units"]))
            units[2].update(more)
            return dict(original, units=units, moments=list(moments), events=[line(m["id"]) for m in moments] + list(events), **fields)
        held = original["units"][2]["items"][0]
        leaves = {"on": "start", "walk": [{"unit": "sentry", "x": 1, "y": 1, "leave": True}]}
        for value, problem in (
                (chapter(talk), None), (chapter(talk, again), None), (chapter(talk, more={"turn": 3}), None),
                (chapter(talk, more={"side": "ally"}), None), (chapter(talk, more={"side": "other"}), None),
                (chapter(talk, {"id": "last", "on": "death", "unit": "sentry"}), None),
                (chapter(dict(talk, also=[])), "#/moments/0/also: expected at least one unit"),
                (chapter(dict(talk, also=["sentry"])), "#/moments/0/also/0: sentry joins in this talk already"),
                (chapter(dict(talk, also=["guide"])), "#/moments/0/also/0: guide is a player unit already"),
                (chapter(dict(talk, also=["nobody"])), "#/moments/0/also/0"),
                (chapter({k: v for k, v in dict(talk, also=["sentry"]).items() if k != "joins"}), "#/moments/0/also: only a talk with joins brings others"),
                # Once it has joined it starts a talk itself, wherever that stands in the list.
                (chapter(talk, {"id": "after", "on": "talk", "unit": "sentry", "with": "guide"}), None),
                (chapter({"id": "after", "on": "talk", "unit": "sentry", "with": "guide"}, talk), None),
                (chapter(talk, {"id": "after", "on": "talk", "unit": "sentry", "with": "sentry"}), "#/moments/1/with: a unit cannot talk to itself"),
                (chapter(dict(talk, set=["beacon_warned"])), None),
                (chapter(dict(talk, joins=False)), "#/moments/0/joins: expected true, or no such field"),
                (chapter(dict(talk, joins=1)), "#/moments/0/joins: expected true or false"),
                (chapter(dict(talk, **{"with": "guide"})), "#/moments/0/joins: guide is a player unit already"),
                (chapter({"id": "sway", "on": "battle", "unit": "sentry", "joins": True}), "unknown field joins"),
                (chapter(), "#/units/2/character: a character of the army is a player unit, or joins in a talk of this chapter"),
                (chapter(talk, more={"drop": held}), "#/units/2/drop: sentry joins in a talk and keeps its items"),
                (chapter(talk, victory={"kind": "boss", "unit": "sentry"}), "#/moments/0/joins: sentry is the boss of the victory"),
                (chapter(talk, events=[leaves]), "sentry joins in a talk, it has to stay for it")):
            with self.subTest(problem=problem):
                self.write(MAP, value)
                self.check(problem, target=True)
        # One more unit of another side joins in the same talk. It must not come after the one of the talk.
        database = json.loads((self.root / "database.json").read_text(encoding="utf-8"))
        army = json.loads((self.root / MANIFEST).read_text(encoding="utf-8"))
        scout = dict(next(c for c in database["characters"] if c["id"] == "watch"), id="scout")
        self.write("database.json", dict(database, characters=database["characters"] + [scout]))
        free = next({"x": x, "y": y} for y in range(len(original["map"])) for x in range(len(original["map"][0]))
                    if all((u["x"], u["y"]) != (x, y) for u in original["units"]) and original["map"][y][x] == original["map"][original["units"][0]["y"]][original["units"][0]["x"]])
        def two(turn=None, first=None, enlisted=True, **fields):
            self.write(MANIFEST, dict(army, army=army["army"] + ["scout"] * enlisted))
            value = chapter(dict(talk, also=["scout"]), more={"turn": first} if first else {}, **fields)
            value["units"].append(dict({k: v for k, v in original["units"][2].items() if k not in ("drop", "turn")}, id="scout", character="scout", **free, **({"turn": turn} if turn else {})))
            return value
        for make, problem in ((dict(), None), (dict(turn=3, first=3), None), (dict(first=3), None),
                              (dict(turn=3, first=2), "#/moments/0/also/0: scout arrives after sentry, the talk may be over by then"),
                              (dict(enlisted=False), "#/moments/0/also/0: scout needs to be in the army of the campaign"),
                              (dict(victory={"kind": "boss", "unit": "scout"}), "#/moments/0/also/0: scout is the boss of the victory")):
            with self.subTest(also=make):
                self.write(MAP, two(**make))
                self.check(problem, target=True)
        self.write("database.json", database)
        self.write(MANIFEST, manifest)
        self.write(MAP, chapter(talk))
        self.check("#/moments/0/joins: watch needs to be in the army of the campaign", target=True)
        # Nobody has to talk: later the character may stand here, but no goal can count on it. It joins once.
        self.write(MANIFEST, dict(manifest, army=manifest["army"] + ["watch"]))
        friend = {"id": "friend", "character": "watch", "side": "player", "deploy": "forced", "x": 0, "y": 0}
        foe = dict(original["units"][2], id="friend", x=0, y=0)
        for unit, more, problem in (
                (friend, {}, None), (friend, {"defeat": dict(last["defeat"], others=["friend"])}, "watch may never have joined"),
                (dict(friend, deploy="join", items=[]), {}, "watch joined in an earlier chapter"),
                (foe, {"moments": [dict(talk, unit=units[0]["id"], **{"with": "friend"})], "events": [line("sway")]}, "#/moments/0/joins: watch joined in an earlier chapter")):
            with self.subTest(unit=unit, problem=problem):
                self.write(self.LAST, dict(last, units=units + [unit], **more))
                self.check(problem, target=True)

    def test_drops_prizes_and_personal_weapons(self):
        original, database = self.read(MAP), self.read("database.json")
        foe = lambda **more: dict(original, units=original["units"][:2] + [dict(original["units"][2], **more)] + original["units"][3:])
        held = original["units"][2]["items"][0]
        for chapter, problem in (
                (foe(drop=held), None), (foe(drop="lamp"), "#/units/2/drop: unknown item of this unit lamp"),
                (foe(items=[], drop=held), "#/units/2/drop"), (dict(original, units=[dict(original["units"][0], drop="lamp")] + original["units"][1:]), "unknown field drop"),
                (dict(original, victory=dict(original["victory"], item="lamp")), None),
                (dict(original, victory=dict(original["victory"], item="gold")), "#/victory/item: unknown item gold")):
            with self.subTest(problem=problem):
                self.write(MAP, chapter)
                self.check(problem, target=True)
        self.write(MAP, original)
        for more, problem in (({"only": "nell"}, None), ({"only": "nobody"}, "#/items/0/only: unknown character nobody"),
                              ({"effective": ["horse", "armor"]}, None), ({"effective": []}, "#/items/0/effective: expected at least one kind"),
                              ({"effective": ["horse", "horse"]}, "#/items/0/effective/1: duplicate kind"), ({"effective": ["ship"]}, "#/items/0/effective/0: expected one of"),
                              ({"reaver": True}, None), ({"reaver": False}, "#/items/0/reaver: expected true, or no such field"), ({"reaver": 1}, "#/items/0/reaver"),
                              ({"magic": True}, None), ({"magic": False}, "#/items/0/magic: expected true, or no such field"), ({"effect": "backfires", "magic": True}, None),
                              ({"effect": "drains"}, None), ({"effect": "enrages"}, None), ({"effect": "warps"}, None), ({"effect": "raises-attack"}, None), ({"effect": "raises-luck"}, "#/items/0/effect: expected one of"), ({"effect": "halves", "reaver": True}, None), ({"effect": "burns"}, "#/items/0/effect: expected one of")):
            with self.subTest(more=more):
                self.write("database.json", dict(database, items=[dict(database["items"][0], **more)] + database["items"][1:]))
                self.check(problem, target=True)

    def test_ways(self):
        chapter = self.read(MAP)
        manifest = self.read("campaign.json")
        flag, who, other = manifest["flags"][0], *manifest["army"][:2]
        to = manifest["chapters"][1]
        for ways, problem in (
                ([{"to": to}], None), ([{"to": to, "if": flag}], None), ([], "#/next: expected at least one way"),
                ([{"to": manifest["chapters"][0]}], "#/next/0/to: unknown later chapter"), ([{"to": "nowhere"}], "#/next/0/to: unknown later chapter nowhere"),
                ([{"to": to}, {"to": to}], "#/next/1: the way before it has no condition"),
                ([{"to": to, "if": flag, "unless": flag}], "#/next/0/unless: the same flag as if"), ([{"to": to, "if": "rain"}], "#/next/0/if: unknown flag rain"),
                ([{"to": to, "levels": {"of": [who, other], "least": 9}}], None), ([{"to": to, "levels": {"of": [who, who], "least": 9}}], "#/next/0/levels/of/1: duplicate character"),
                ([{"to": to, "levels": {"of": [], "least": 9}}], "#/next/0/levels/of: expected at least one character"), ([{"to": to, "levels": {"of": [who], "least": 0}}], "#/next/0/levels/least"),
                ([{"to": to, "gained": {"of": [who], "above": [other]}}], None), ([{"to": to, "gained": {"of": [who], "above": [who]}}], "#/next/0/gained/above/0: duplicate character"),
                ([{"to": to, "gained": {"of": ["watch"], "above": [who]}}], "#/next/0/gained/of/0: unknown character of the army watch"),
                ([{"to": to, "turns": 9}], None), ([{"to": to, "turns": 0}], "#/next/0/turns"),
                ([{"to": to, "flags": {"of": [flag], "most": 0}}], None), ([{"to": to, "flags": {"of": [flag], "most": 1}}], "#/next/0/flags/most: expected less than"),
                ([{"to": to, "flags": {"of": [], "most": 0}}], "#/next/0/flags/most"), ([{"to": to, "flags": {"of": [flag, flag], "most": 1}}], "#/next/0/flags/of/1: duplicate flag"),
                ([{"to": to, "ask": {"text": "Go on?"}}], None), ([{"to": to, "ask": {"text": "Go on?", "yes": "On", "no": "Off"}}], None), ([{"to": to, "ask": "Go on?"}], "#/next/0/ask")):
            with self.subTest(ways=ways):
                self.write(MAP, dict(chapter, next=ways))
                self.check(problem, target=True)
        # The ending in place of a chapter.
        for ways, problem in (([{"end": True, "if": flag}], None), ([{"end": True}], f"campaign.json#/chapters/1: no way leads to {to}"),
                              ([{"end": False}], "#/next/0/end: expected true, or the field to"), ([{"end": True, "to": to}], "#/next/0: unknown field to"), ([{}], "#/next/0: missing field to")):
            with self.subTest(ways=ways):
                self.write(MAP, dict(chapter, next=ways))
                self.check(problem, target=True)
        # A third chapter, and a way past the second one.
        last = json.loads(json.dumps(self.read(f"chapters/{to}.json")))
        self.write("chapters/last.json", last)
        self.write("campaign.json", dict(manifest, chapters=manifest["chapters"] + ["last"]))
        self.write(MAP, dict(chapter, next=[{"to": "last"}]))
        self.check(f"campaign.json#/chapters/1: no way leads to {to}", target=True)
        self.write(MAP, dict(chapter, next=[{"to": "last", "if": flag}]))
        self.check(None, target=True)
        # Whoever joins in the second one only may be missing in the last: no goal can need them.
        away = dict(chapter, units=[u for u in chapter["units"] if u.get("character") != other], next=[{"to": "last", "if": flag}])
        middle = json.loads(json.dumps(self.read(f"chapters/{to}.json")))
        self.write(MAP, away)
        for u in middle["units"]:
            if u.get("deploy") == "free":
                u.update(deploy="join", character=other, items=[])
        self.write(f"chapters/{to}.json", middle)
        self.write("chapters/last.json", dict(last, units=[dict(u, deploy="forced", character=other) if u.get("deploy") == "free" else u for u in last["units"]]))
        self.check(None, target=True)
        guest = next(u["id"] for u in last["units"] if u.get("deploy") == "free")
        self.write("chapters/last.json", dict(last, units=[dict(u, deploy="forced", character=other) if u.get("deploy") == "free" else u for u in last["units"]],
                                              defeat=dict(last["defeat"], others=[guest])))
        self.check("may never have joined", target=True)

    def test_departures(self):
        chapter, manifest = self.read(MAP), self.read(MANIFEST)
        lead, other = manifest["army"][:2]
        last = f"chapters/{manifest['chapters'][1]}.json"
        ending = self.read(last)
        for who, problem in (([other], None), ([], "#/depart: expected at least one character"), ([other, other], "#/depart/1: duplicate character"),
                             (["watch"], "#/depart/0: unknown character of the army watch"), ([lead], f"{lead} left the army in an earlier chapter")):
            with self.subTest(who=who):
                self.write(MAP, dict(chapter, depart=who))
                self.check(problem, target=True)
        # Nobody comes back, and nobody goes before coming.
        self.write(MAP, dict(chapter, depart=[other]))
        for deploy in ("join", "forced"):
            self.write(last, dict(ending, units=[dict(u, deploy=deploy, character=other, **({"items": []} if deploy == "join" else {})) if u.get("deploy") == "free" else u for u in ending["units"]]))
            self.check(f"{other} left the army in an earlier chapter")
        self.write(last, ending)
        away = dict(chapter, units=[u for u in chapter["units"] if u.get("character") != other], depart=[other])
        self.write(MAP, away)
        self.check(f"#/depart/0: {other} has not joined yet")

    def test_promotions(self):
        database = self.read(DB)
        first, second = (c["id"] for c in database["classes"][:2])
        seal = {"base": "IID_MASTERPROOF", "classes": [first]}
        for role, item, problem in (
                ({"promotes": second}, {}, None), ({"promotes": first}, {}, "#/classes/0/promotes: expected another class"),
                ({"promotes": "nobody"}, {}, "#/classes/0/promotes: unknown class nobody"), ({"gains": {"hp": 5}}, {}, None),
                ({"gains": {"con": 1}}, {}, "#/classes/0/gains"), ({"promotes": second}, seal, None),
                ({}, seal, f"#/items/1/classes/0: {first} needs the field promotes"),
                ({"promotes": second}, dict(seal, classes=[first, first]), "#/items/1/classes/1: duplicate class"),
                ({"promotes": second}, dict(seal, classes=[]), "#/items/1/classes: expected at least one class"),
                ({"promotes": second}, dict(seal, base="IID_HERB"), "#/items/1/classes: only an item that promotes has classes")):
            with self.subTest(role=role, item=item):
                extra = dict({"id": "seal", "name": "Seal", "uses": 1, "base": "IID_MASTERPROOF"}, **item)
                self.write(DB, dict(database, classes=[dict(database["classes"][0], **role)] + database["classes"][1:],
                                    items=database["items"][:1] + [extra] + database["items"][1:]))
                self.check(problem, target=True)
        self.write(DB, database)
        manifest = self.read("campaign.json")
        for value, problem in (("items", None), ("levels", "#/promotion: expected one of"), (True, "#/promotion")):
            with self.subTest(value=value):
                self.write("campaign.json", dict(manifest, promotion=value))
                self.check(problem, target=True)
        self.write("campaign.json", manifest)

    def test_moments(self):
        original = self.read(MAP)
        line = {"on": "soon", "speaker": "nell", "text": "Now."}
        turn = {"id": "soon", "on": "turn", "turn": 2}
        area = {"id": "soon", "on": "area", "x": 1, "y": 1, "width": 2, "height": 2}
        talk = {"id": "soon", "on": "talk", "unit": "courier", "with": "guide"}
        battle = {"id": "soon", "on": "battle", "unit": "sentry"}
        without = lambda moment, field: {k: v for k, v in moment.items() if k != field}
        columns, rows = len(original["map"][0]), len(original["map"])
        for moments, problem in (
                ([turn], None), ([area], None), ([talk], None), ([dict(talk, **{"with": "sentry"})], None),
                ([battle], None), ([dict(battle, **{"with": "courier"})], None),
                ([dict(turn, id="start")], "#/moments/0/id: duplicate ID start"), ([turn, area], "#/moments/1/id: duplicate ID soon"),
                ([turn, dict(area, id="never")], "#/moments: no line of the dialogue plays at never"), ([turn, dict(area, id="never", item="lamp", chance=9)], None),
                ([dict(area, item="gold")], "unknown item gold"), ([dict(area, item="lamp", chance=100)], "#/moments/0/chance: expected an integer in 1..99"),
                ([dict(area, chance=9)], "#/moments/0/chance: there is no item to find"), ([dict(turn, item="lamp")], "unknown field item"),
                ([dict(turn, on="visit")], "#/moments/0/on: expected one of turn area talk battle death arrival"),
                ([dict(turn, turn=0)], "#/moments/0/turn: expected an integer in 1.."), ([dict(turn, turn=99)], "#/moments/0/turn: expected an integer in 1..98"),
                ([dict(turn, x=1)], "unknown field x"), ([without(turn, "turn")], "missing field turn"),
                ([dict(area, x=0, y=0, width=columns, height=rows)], None), ([dict(area, x=columns)], "#/moments/0/x: outside map width"),
                ([dict(area, width=columns)], "#/moments/0/width: outside map width"), ([dict(area, height=rows)], "#/moments/0/height: outside map height"),
                ([dict(area, width=0)], "#/moments/0/width"), ([without(area, "height")], "missing field height"),
                ([dict(talk, unit="sentry")], "unknown player unit sentry"), ([dict(talk, **{"with": "courier"})], "a unit cannot talk to itself"),
                ([dict(talk, **{"with": "nobody"})], "unknown unit with a character nobody"), ([without(talk, "with")], "missing field with"),
                ([dict(battle, unit="guide")], "unknown enemy unit guide"), ([dict(battle, **{"with": "sentry"})], "unknown player unit sentry"),
                ([dict(battle, on="arrival")], "#/moments/0/unit: sentry is there from the start"), ([dict(battle, on="arrival", unit="nobody")], "unknown unit with a character nobody"),
                ([dict(battle, on="arrival", **{"with": "courier"})], "unknown field with"),
                ([dict(battle, on="death")], None), ([dict(battle, on="death", unit="courier")], None),
                ([dict(battle, on="death", unit="nobody")], "unknown unit with a character nobody"),
                ([dict(battle, on="death", **{"with": "courier"})], "unknown field with"), ([without(dict(battle, on="death"), "unit")], "missing field unit"),
                ([dict(turn, id="outro")], "#/moments/0/id: duplicate ID outro"),
                ([], "#/events/1/on: expected one of start victory defeat intro outro")):
            with self.subTest(moments=moments):
                self.write(MAP, dict(original, moments=moments, events=[original["events"][0], line]))
                self.check(problem, target=True)
        for moment in (turn, area, talk, battle, dict(battle, on="death")):
            for flags, problem in ((["beacon_warned"], None), (["beacon_warned"] * 2, "#/moments/0/set/1: duplicate flag"), (["lit"], "#/moments/0/set/0: unknown flag lit"), ("lit", "#/moments/0/set")):
                with self.subTest(moment=moment, flags=flags):
                    self.write(MAP, dict(original, moments=[dict(moment, set=flags)], events=[original["events"][0], line]))
                    self.check(problem, target=True)
        # Two units of one character: the game cannot tell them apart.
        twin = dict(original["units"][2], id="twin", x=0, y=0)
        for moment, problem in ((battle, "watch is placed twice in this chapter, a battle"), (dict(battle, on="death"), "watch is placed twice in this chapter, a death"), (dict(talk, **{"with": "twin"}), "a talk needs a character of its own"), (turn, None)):
            self.write(MAP, dict(original, units=original["units"] + [twin], moments=[moment], events=[line]))
            self.check(problem, target=True)
        for side, problem in (("left", None), ("right", None), ("top", "#/events/0/side: expected one of far-left mid-left left center right mid-right far-right"),
                              ("center", "#/events/0/side: without a background, expected one of left right")):
            self.write(MAP, dict(original, events=[dict(original["events"][0], side=side)]))
            self.check(problem, target=True)
        m = self.read(MANIFEST)
        m["flags"] = ["beacon_warned"] + [f"f{i}" for i in range(94)]
        self.write(MANIFEST, m)
        visit = {"kind": "visit", "x": 1, "y": 0, "text": "Nobody."}
        for moment, places, fits in ((turn, [visit], True), (area, [], True), (area, [visit], False), (dict(battle, on="death"), [visit], True)): # neither a turn, a death nor an arrival takes a position
            self.write(MAP, dict(original, moments=[moment], events=[line], **({"places": places} if places else {})))
            self.check(None if fits else "#/moments: exceeds 96 flag positions", target=True)

    def test_scenes(self):
        """Lines in front of a picture, before the map, after it or on it."""
        original = self.read(MAP)
        picture = self.root / "art" / "views" / "hall.png"
        picture.parent.mkdir(parents=True)
        picture.write_bytes(b"\x89PNG")
        hall = {"on": "intro", "background": "views/hall.png"}
        nell = {"on": "intro", "speaker": "nell", "text": "Hello."}
        ivo = {"on": "intro", "speaker": "ivo", "text": "Good day."}
        gone = {"on": "intro", "speaker": "nell", "leave": True}
        flag = self.read(MANIFEST)["flags"][0]
        without = lambda line, field: {k: v for k, v in line.items() if k != field}
        crowd = [dict(who, side=side) for side in ("far-left", "left", "center", "right", "far-right") for who in (nell,)]
        for lines, problem in (
                ([hall, nell], None), ([dict(hall, on="outro"), dict(nell, on="outro")], None), ([dict(hall, on="start"), dict(nell, on="start", side="center")], None),
                ([dict(nell, background="s/f94")], None), ([hall, without(nell, "speaker")], None), ([dict(hall, music="BGM_EVT_NORMAL1"), nell], None),
                ([hall, dict(without(nell, "text"), side="left"), ivo], None), ([hall, dict(nell, side="mid-left", mood="smile", eyes="closed"), gone, nell], None),
                ([hall, hall, nell], None), (crowd and [hall] + crowd, None), ([dict(hall, **{"if": flag}), dict(nell, **{"if": flag})], None),
                ([nell], "#/events/0: the intro has no battle map: its first line needs a background, an illustration or a map"),
                ([dict(nell, on="outro"), dict(hall, on="outro")], "#/events/0: the outro has no battle map"),
                ([dict(hall, background="views/none.png"), nell], "#/events/0/background"), ([dict(hall, background="s/hall"), nell], "#/events/0/background"),
                ([dict(hall, background="../hall.png"), nell], "#/events/0/background"),
                ([dict(hall, music="hall.wav"), nell], "#/events/0/music"), ([hall, dict(nell, music="BGM_EVT_NORMAL1")], "#/events/1/music: needs a background"),
                ([dict(hall, on="start", music="BGM_EVT_NORMAL1"), dict(nell, on="start")], "#/events/0/music: needs a background, an illustration or a map, in the intro or the outro"),
                ([hall, dict(nell, **{"if": flag})], "#/events/1: the lines of a scene have the same if as its first line"),
                ([dict(hall, unless=flag), dict(nell, unless=flag)], None),
                ([hall, dict(nell, unless=flag)], "#/events/1: the lines of a scene have the same unless as its first line"),
                ([dict(hall, unless="lit")], "#/events/0/unless: unknown flag lit"),
                ([dict(hall, **{"if": flag, "unless": flag})], "#/events/0/unless: the same flag as if"),
                ([hall, gone], "#/events/1/leave: nell is not in the scene"), ([hall, dict(nell, side="left"), dict(gone, text="Bye.")], "#/events/2/leave: goes without text and side"),
                ([hall, dict(nell, side="left"), dict(ivo, side="left"), gone], "#/events/3/leave: nell is not in the scene"),
                ([hall, dict(nell, side="left"), dict(gone, leave=False)], "#/events/2/leave: expected true"),
                ([hall, {"on": "intro", "speaker": "nell"}], "#/events/1: missing field text"), ([hall, dict(without(nell, "speaker"), side="left")], "#/events/1: missing field speaker"),
                ([hall, dict(nell, eyes="closed")], "#/events/1: mood and eyes need somebody in the scene"), ([hall, dict(nell, side="left", eyes="shut")], "#/events/1/eyes: expected one of closed half"),
                ([hall, dict(nell, side="left", mood="angry")], "#/events/1/mood: expected one of smile"),
                ([dict(gone, on="start")], "#/events/0: missing field text"), ([dict(nell, on="start", eyes="half")], "#/events/0: mood and eyes need a side"),
                ([dict(nell, on="start", side="left", eyes="half")], None), ([dict(nell, on="start", voice="x")], "unknown field voice")):
            with self.subTest(lines=lines):
                self.write(MAP, dict(original, events=lines))
                self.check(problem, target=True)
        # In front of black, or over a picture for the whole screen.
        black, whole = {"on": "intro", "background": "black"}, {"on": "intro", "illustration": "views/hall.png"}
        for lines, problem in (
                ([black, nell], None), ([dict(black, text="Far away."), dict(nell, side="left", mood="smile"), gone], None), ([dict(black, music="BGM_EVT_NORMAL1")], None),
                ([dict(black, on="start"), dict(nell, on="start")], None), ([whole, nell, without(nell, "speaker")], None), ([dict(nell, illustration="s/f94", music="BGM_EVT_NORMAL1")], None),
                ([dict(whole, on="victory"), dict(nell, on="victory")], None), ([hall, dict(nell, side="left"), whole, nell, black, dict(nell, side="right")], None),
                ([dict(whole, illustration="black"), nell], None), ([dict(whole, background="black")], "#/events/0/illustration: a line has an illustration, a map or a background, not two of them"),
                ([dict(whole, map="tellius")], "#/events/0/illustration: a line has an illustration"),
                ([whole, dict(nell, side="left")], "#/events/1/side: nobody stands in front of an illustration"), ([whole, dict(nell, mood="smile")], "#/events/1/mood: nobody stands"),
                ([whole, dict(nell, eyes="half")], "#/events/1/eyes: nobody stands"), ([whole, gone], "#/events/1/leave: nobody stands"),
                ([whole, dict(nell, view={"x": 1, "y": 1, "height": 9})], "#/events/1/view: needs a map before it"),
                ([dict(whole, illustration="views/none.png")], "#/events/0/illustration"), ([dict(whole, illustration="white")], "#/events/0/illustration: expected a portable relative path to a .png file, s/NAME of the disc or black"),
                ([dict(whole, map="black", illustration="s/f94")], "#/events/0/map")):
            with self.subTest(lines=lines):
                self.write(MAP, dict(original, events=lines))
                self.check(problem, target=True)
        # On a world map, own or the disc's.
        sea, there = {"on": "intro", "map": "views/hall.png"}, {"x": 10, "y": 20}
        view, mark, route = dict(there, height=100), dict(there, color="yellow"), {"points": [there, there], "color": "blue"}
        does = lambda **fields: dict({"on": "intro"}, **fields)
        for lines, problem in (
                ([sea, nell], None), ([dict(nell, map="tellius", music="BGM_EVT_NORMAL1", view=view, marks=[mark], route=route)], None), ([dict(sea, on="outro")], None),
                ([sea, does(view=view), does(marks=[]), does(route=route), dict(nell, side="left"), gone], None), ([hall, nell, sea, nell, hall], None),
                ([sea] + [does(route=route)] * 8, None), ([sea] + [does(route=route)] * 9, "#/events/9/route: more than 8 routes on one map"),
                ([sea] + [does(route=route)] * 8 + [sea, does(route=route)], None), ([dict(sea, marks=[mark] * 20)], None), ([dict(sea, marks=[mark] * 21)], "#/events/0/marks: more than 20 marks"),
                ([dict(sea, background="s/f94")], "#/events/0/map: a line has a map or a background, not both"),
                ([dict(sea, on="start"), dict(nell, on="start")], "#/events/0/map: the world map shows in the intro and the outro only"),
                ([hall, does(view=view)], "#/events/1/view: needs a map before it"), ([hall, dict(nell, marks=[])], "#/events/1/marks: needs a map before it"),
                ([hall, sea, hall, does(route=route)], "#/events/3/route: needs a map before it"), ([sea, dict(nell, side="left", mood="smile")], "#/events/1/mood: faces do not move on the world map"),
                ([dict(sea, map="crimea")], "#/events/0/map: expected a portable relative path"), ([dict(sea, map="views/none.png")], "#/events/0/map"), ([dict(sea, map="../hall.png")], "#/events/0/map"),
                ([dict(sea, view=there)], "#/events/0/view: missing field height"), ([dict(sea, view=dict(view, height=0))], "#/events/0/view/height"),
                ([dict(sea, marks=[dict(mark, color="pink")])], "#/events/0/marks/0/color: expected one of red green blue yellow"),
                ([dict(sea, route=dict(route, color="yellow"))], "#/events/0/route/color: expected one of red green blue"),
                ([dict(sea, route=dict(route, points=[there]))], "#/events/0/route/points: expected 2 to 16 points"), ([dict(sea, route=dict(route, points=[there] * 17))], "#/events/0/route/points: expected 2 to 16 points")):
            with self.subTest(lines=lines):
                self.write(MAP, dict(original, events=lines))
                self.check(problem, target=True)
        for name in ("a.png", "b.png"):
            (picture.parent / name).write_bytes(b"\x89PNG")
        for names, problem in ((("hall", "a", "hall"), None), (("hall", "a", "b"), "#/chapters: exceeds 2 world maps of its own")):
            self.write(MAP, dict(original, events=[dict(sea, map="views/%s.png" % n) for n in names] + [dict(sea, map="tellius")]))
            self.check(problem, target=True)
        # Five portraits stand at once.
        db = self.read(DB)
        names = ["p%d" % i for i in range(6)]
        db["characters"] += [dict(db["characters"][1], id=n) for n in names]
        self.write(DB, db)
        places = ("far-left", "mid-left", "left", "center", "right", "mid-right")
        for count, problem in ((5, None), (6, "#/events/6/side: more than 5 portraits in the scene")):
            self.write(MAP, dict(original, events=[hall] + [dict(nell, speaker=n, side=side) for n, side in zip(names[:count], places)]))
            self.check(problem, target=True)
        # The mouth and the eyes of a portrait.
        for name in ("nell.png", "mouth.png"):
            (self.root / "art" / name).write_bytes(b"\x89PNG")
        frames = {"picture": "mouth.png", "x": 8, "y": 40}
        self.write(MAP, original)
        for fields, problem in (({"portrait": "nell.png", "mouth": frames, "eyes": frames}, None), ({"portrait": "nell.png", "eyes": frames}, None),
                                ({"mouth": frames}, "#/characters/0/mouth: needs a portrait"),
                                ({"portrait": "nell.png", "mouth": without(frames, "x")}, "#/characters/0/mouth: missing field x"),
                                ({"portrait": "nell.png", "mouth": dict(frames, x=-1)}, "#/characters/0/mouth/x"),
                                ({"portrait": "nell.png", "eyes": dict(frames, picture="none.png")}, "#/characters/0/eyes/picture")):
            with self.subTest(fields=fields):
                self.write(DB, dict(db, characters=[dict(db["characters"][0], **fields)] + db["characters"][1:]))
                self.check(problem, target=True)

    def test_dead_units(self):
        """A chapter cannot depend on somebody who may have died in an earlier one."""
        ivo = {"id": "second", "character": "ivo", "side": "player", "deploy": "forced", "x": 0, "y": 3}
        ch = self.read(self.LAST)
        ch["units"][1] = ivo
        self.write(self.LAST, ch)
        self.check()  # he may be missing, nothing needs him
        self.invalid(self.LAST, [
            ("victory/unit", "second", "#/victory/unit: ivo may have died before"),
            ("defeat/unit", "second", "#/defeat/unit: ivo may have died before"),
        ])
        # Ivo leads a middle chapter without Nell. A free place there, or his own when he may be dead,
        # can bring her: then she can die too.
        m = self.read(MANIFEST)
        m["chapters"] = ["crossing", "middle", "beacon"]
        self.write(MANIFEST, m)
        first = self.read(MAP)
        first["units"] = [first["units"][0], first["units"][2]]
        self.write(MAP, first)
        middle = self.read(self.LAST)
        middle["units"] = [{"id": "lead", "character": "ivo", "side": "player", "deploy": "join",
                            "x": 1, "y": 3, "items": []}] + middle["units"][2:]
        middle["victory"]["unit"] = middle["defeat"]["unit"] = "lead"
        self.write("chapters/middle.json", middle)
        self.check()
        middle["units"].append({"id": "spare", "side": "player", "deploy": "free", "x": 0, "y": 3})
        self.write("chapters/middle.json", middle)
        self.check("nell may have died before")

    def test_target_limits(self):
        m, db, ch, last = map(self.read, [MANIFEST, DB, MAP, self.LAST])
        for extra in (0, 1):
            m["flags"] = ["beacon_warned"] + [f"f{i}" for i in range(95 + extra)]
            m["army"] = ["nell", "ivo"] + [f"p{i}" for i in range(251 + extra)]
            db["characters"] = db["characters"][:3] + [
                dict(db["characters"][1], id=name) for name in m["army"][2:]]
            m["chapters"] = ["crossing"] + [f"c{i}" for i in range(77 + extra)]
            last["units"] = last["units"][:3]  # one enemy besides the army of 253
            for name in m["chapters"][1:]:
                self.write(f"chapters/{name}.json", last)
            if not extra:  # 19 chapters, then 40 or 19 more: as many as a save remembers
                self.write("chapters/c17.json", dict(last, next=[{"to": "c58", "if": "f1"}]))
                self.write("chapters/c57.json", dict(last, next=[{"end": True}]))
            self.write(DB, db)
            self.write(MANIFEST, m)
            self.check()
            if extra:
                for problem in ("78 chapter slots", "59 chapters in one playthrough", "96 free flag", "254 live"):
                    self.check(problem, target=True)
            else:
                self.check(target=True)

    def test_walks(self):
        """Lines in which units walk on the map."""
        original = self.read(MAP)
        flag = self.read(MANIFEST)["flags"][0]
        db = self.read(DB)
        db["characters"].append(dict(next(c for c in db["characters"] if c["id"] == "watch"), id="late"))
        self.write(DB, db)
        go = lambda unit, x, y, **more: dict({"unit": unit, "x": x, "y": y}, **more)
        line = lambda *walks, on="start", **more: dict({"on": on, "walk": list(walks)}, **more)
        turn = {"id": "dusk", "on": "turn", "turn": 2}
        duel = {"id": "duel", "on": "battle", "unit": "sentry"}
        late = dict(original["units"][2], id="late", character="late", x=4, y=2, turn=3)
        hall = {"on": "start", "background": "s/f94"}
        cases = [
            ([line(go("courier", 1, 1))], {}, None), ([line(go("courier", 1, 1), go("sentry", 4, 0))], {}, None),
            ([line(go("guide", 4, 2, leave=True))], {}, None), ([line(go("sentry", 4, 0), **{"if": flag})], {}, None), ([line(go("sentry", 4, 0), unless=flag)], {}, None),
            ([line(go("guide", 1, 2)), line(go("courier", 0, 2))], {}, None), # one makes room, then in one line
            ([line(go("guide", 1, 2), go("courier", 0, 2))], {}, None),
            ([line(go("sentry", 3, 1), on="victory"), line(go("sentry", 3, 1), on="defeat")], {}, None),
            ([line(go("sentry", 3, 1), on="dusk")], {"moments": [turn]}, None), ([line(go("guide", 3, 1), on="duel")], {"moments": [duel]}, None),
            ([line(go("guide", 1, 2)), hall, {"on": "start", "speaker": "nell", "text": "There."}], {}, None),
            ([line()], {}, "#/events/0/walk: expected at least one unit"),
            ([line(go("nobody", 1, 1))], {}, "#/events/0/walk/0/unit: unknown unit"),
            ([line(go("nell", 1, 1))], {}, "#/events/0/walk/0/unit: unknown unit"),
            ([line(go("courier", 5, 1))], {}, "#/events/0/walk/0/x: outside map width"), ([line(go("courier", 1, 3))], {}, "#/events/0/walk/0/y: outside map height"),
            ([line({"unit": "courier", "x": 1})], {}, "#/events/0/walk/0: missing field y"), ([line(go("courier", 1, 1, run=True))], {}, "unknown field run"),
            ([line(go("guide", 1, 1, leave=False))], {}, "#/events/0/walk/0/leave: expected true"),
            ([line(go("courier", 1, 1), speaker="nell")], {}, "unknown field speaker"), ([line(go("courier", 1, 1), text="Go.")], {}, "unknown field text"),
            ([line(go("courier", 1, 1), on="intro")], {}, "#/events/0/walk: the intro has no map to walk on"),
            ([line(go("courier", 1, 1), on="outro")], {}, "#/events/0/walk: the outro has no map to walk on"),
            ([hall, line(go("courier", 1, 1))], {}, "#/events/1/walk: nobody walks behind a background: put the walk before the scene"),
            ([line(go("courier", 0, 2))], {}, "guide stands on this tile"), ([line(go("courier", 0, 2), go("guide", 1, 2))], {}, "guide stands on this tile"),
            ([line(go("courier", 0, 1))], {}, "courier stands on this tile already"),
            ([line(go("courier", 1, 1), go("courier", 2, 1))], {}, "#/events/0/walk/1/unit: courier walks twice in this line"),
            ([line(go("courier", 1, 1), go("guide", 1, 1))], {}, "#/events/0/walk/1: two units of this line walk to the same tile"),
            ([line(go("guide", 4, 2, leave=True)), line(go("guide", 1, 1))], {}, "#/events/1/walk/0/unit: guide has left before"),
            ([line(go("courier", 1, 1, leave=True))], {}, "#/events/0/walk/0/leave: courier is a unit of the victory or the defeat"),
            ([line(go("courier", 1, 1), on="defeat")], {}, "courier is lost in the defeat"),
            ([line(go("sentry", 3, 1), on="duel")], {"moments": [duel]}, "sentry is about to fight in duel"),
            ([line(go("sentry", 3, 1), on="duel")], {"moments": [dict(duel, on="death")]}, "sentry falls in duel"),
            ([line(go("late", 3, 2))], {"units": original["units"][::2] + [late]}, "late arrives at turn 3, after this line"),
            ([line(go("late", 3, 2), on="dusk")], {"units": original["units"][::2] + [late], "moments": [turn]}, "late arrives at turn 3, after this line"),
            ([line(go("late", 3, 2), on="dusk")], {"units": original["units"][::2] + [late], "moments": [dict(turn, turn=3)]}, None),
            ([line(go("late", 1, 1))], {"units": original["units"] + [dict(late, character="watch", turn=2)]}, "watch is placed twice in this chapter, a walk needs a character of its own"),
            ([line(go("sentry", 2, 1))], {"places": [{"kind": "door", "x": 2, "y": 1}]}, "a door closes this tile")]
        for lines, more, problem in cases:
            with self.subTest(lines=lines, more=more):
                self.write(MAP, {**original, "events": lines, **more})
                self.check(problem, target=True)
        # Nobody knows who takes a free place.
        last = self.read(self.LAST)
        place = next(u["id"] for u in last["units"] if u.get("deploy") == "free")
        self.write(MAP, original)
        self.write(self.LAST, dict(last, events=[line(go(place, 0, 0))]))
        self.check(place + " is a free place: nobody knows who stands there", target=True)

    def test_schemas(self):
        """The editing hints accept both examples and refuse what the checker refuses."""
        folder = EXAMPLE.parent / "schema"

        def fits(value, rule, base):
            if "$ref" in rule:
                name, pointer = rule["$ref"].split("#")
                path = (base.parent / name).resolve() if name else base
                target = json.loads(path.read_text(encoding="utf-8"))
                for key in pointer.strip("/").split("/"):
                    target = target[key]
                return fits(value, target, path)
            kinds = {"object": dict, "array": list, "string": str, "integer": int}
            known = {"$schema", "definitions", "maxItems", "minProperties", "title", "description", "type", "const", "enum", "not", "allOf", "oneOf", "pattern",
                     "maxLength", "minimum", "maximum", "minItems", "uniqueItems", "contains", "items",
                     "required", "additionalProperties", "properties", "dependencies"}
            self.assertLessEqual(set(rule), known)
            if "type" in rule and not isinstance(value, kinds[rule["type"]]):
                return False
            ok = value == rule.get("const", value) and value in rule.get("enum", [value])
            ok = ok and not ("not" in rule and fits(value, rule["not"], base))
            ok = ok and all(fits(value, r, base) for r in rule.get("allOf", []))
            ok = ok and ("oneOf" not in rule or sum(fits(value, r, base) for r in rule["oneOf"]) == 1)
            if isinstance(value, str):
                ok = ok and re.search(rule.get("pattern", ""), value) and len(value) <= rule.get("maxLength", 1 << 30)
            elif isinstance(value, int):
                ok = ok and rule.get("minimum", value) <= value <= rule.get("maximum", value)
            elif isinstance(value, list):
                ok = ok and rule.get("minItems", 0) <= len(value) <= rule.get("maxItems", 1 << 30)
                ok = ok and not (rule.get("uniqueItems") and len(set(value)) != len(value))
                ok = ok and ("contains" not in rule or any(fits(v, rule["contains"], base) for v in value))
                ok = ok and all(fits(v, rule.get("items", {}), base) for v in value)
            elif isinstance(value, dict):
                fields = rule.get("properties", {})
                ok = ok and all(k in value for k in rule.get("required", [])) and len(value) >= rule.get("minProperties", 0)
                ok = ok and all(k in value for name in value for k in rule.get("dependencies", {}).get(name, []))
                ok = ok and not (rule.get("additionalProperties") is False and set(value) - set(fields))
                ok = ok and all(fits(v, fields[k], base) for k, v in value.items() if k in fields)
            return bool(ok)

        def match(root, schemas, name):
            kind = "chapter" if name.startswith("chapters/") else name[:-5]
            path = schemas / f"{kind}.schema.json"
            data = json.loads((root / name).read_text(encoding="utf-8"))
            return fits(data, json.loads(path.read_text(encoding="utf-8")), path)

        for root, schemas, other in ((EXAMPLE, folder, folder / "v2"), (EXAMPLE2, folder / "v2", folder)):
            for name in (MANIFEST, DB, MAP, self.LAST):
                with self.subTest(root=root.name, name=name):
                    self.assertTrue(match(root, schemas, name))
                    # A format 2 database is also a format 1 one: campaign.json says which it is.
                    if not (root == EXAMPLE2 and name == DB):
                        self.assertFalse(match(root, other, name))
        told = self.read(MAP)
        for walk, fine in (([{"unit": "guide", "x": 1, "y": 1}], True), ([{"unit": "guide", "x": 1, "y": 1, "leave": True}], True), ([], False),
                           ([{"unit": "guide", "x": 1}], False), ([{"unit": "guide", "x": 1, "y": 1, "leave": False}], False)):
            self.write(MAP, dict(told, events=[{"on": "start", "walk": walk}]))
            self.assertEqual(match(self.root, folder / "v2", MAP), fine)
        for more, fine in (({"turn": 2}, True), ({"turn": 1}, False), ({"turn": 1, "phase": "enemy"}, True), ({"phase": "enemy"}, False),
                           ({"turn": 2, "if": "dusk", "unless": "dawn"}, True), ({"if": "dusk"}, False), ({"unless": "dusk"}, False), ({"turn": 2, "flags": {"of": ["dusk"], "most": 0}}, True), ({"turn": 2, "flags": {"of": ["dusk"], "least": 1}}, True), ({"turn": 2, "flags": {"of": ["dusk"]}}, False), ({"flags": {"of": ["dusk"], "most": 0}}, False), ({"turn": 2, "if": 1}, False),
                           ({"turn": 2, "phase": "player"}, False), ({"turn": 100, "phase": "enemy"}, False)):
            self.write(MAP, dict(told, units=told["units"][:2] + [dict(told["units"][2], **more)]))
            self.assertEqual(match(self.root, folder / "v2", MAP), fine, more)
        self.write(MAP, told)
        self.write(DB, self.with_new_fields())
        self.assertTrue(match(self.root, folder / "v2", DB))
        for table, field, value in (("classes", "caps", {"con": 1}), ("classes", "gains", {"hp": 128}), ("classes", "sight", 21), ("characters", "sight", 3), ("classes", "promotes", 1), ("items", "classes", []), ("items", "classes", ["runner"] * 2), ("classes", "ranks", {"sword": "F"}),
                                    ("classes", "ranks", {}), ("classes", "looks", {}),
                                    ("classes", "looks", {"sword": "blade"}), ("characters", "looks", {"sword": "JID_BLADE"}),
                                    ("characters", "stats", {"hp": 1}), ("characters", "stats", {"str": 128}),
                                    ("characters", "level", 21), ("characters", "skills", ["SID_A"] * 2),
                                    ("characters", "skills", [f"SID_{i}" for i in range(7)]),
                                    ("characters", "skills", ["wrath"]), ("items", "might", 256),
                                    ("items", "rank", "Z"), ("terrain", "heal", 101), ("terrain", "def", "1"),
                                    ("terrain", "costs", {}), ("terrain", "costs", {"foot": 21}), ("terrain", "costs", {"boat": 1})):
            with self.subTest(table=table, field=field, value=value):
                db = self.with_new_fields()
                db[table][0][field] = value
                self.write(DB, db)
                self.assertFalse(match(self.root, folder / "v2", DB))
            shutil.copyfile(EXAMPLE2 / DB, self.root / DB)
        db = self.with_new_fields()
        del db["terrain"][0]["radiant"]
        self.write(DB, db)
        self.assertFalse(match(self.root, folder / "v2", DB))
        shutil.copyfile(EXAMPLE2 / DB, self.root / DB)
        for ai in ("advance", "near", "wait", "hold", "idle", "raid"):
            obj = self.read(MAP)
            obj["units"][2]["ai"] = ai
            self.write(MAP, obj)
            self.check(target=True)
            self.assertTrue(match(self.root, folder / "v2", MAP))
        obj["units"][2].update(ai="walk", to={"x": 0, "y": 1})
        self.write(MAP, obj)
        self.check(target=True)
        self.assertTrue(match(self.root, folder / "v2", MAP))
        for to in ({"x": 99, "y": 0}, {"x": 0, "y": 99}, {"x": 0}, {"x": 0, "y": 0, "z": 0}, 3):
            self.write(MAP, dict(obj, units=obj["units"][:2] + [dict(obj["units"][2], to=to)]))
            self.check("#/units/2/to")
        for wrong in ({"ai": "wait"}, {"to": 3}, {"to": {"x": 0}}, {"side": "player", "deploy": "join"}):
            self.write(MAP, dict(obj, units=obj["units"][:2] + [dict(obj["units"][2], **wrong)]))
            self.assertFalse(match(self.root, folder / "v2", MAP))
        obj["units"][2].update(ai="idle")
        del obj["units"][2]["to"]
        for turn in (2, 99):
            obj["units"][1]["turn"] = obj["units"][2]["turn"] = turn
            self.write(MAP, obj)
            self.check(target=True)
            self.assertTrue(match(self.root, folder / "v2", MAP))
        obj["places"] = [{"kind": "visit", "x": 1, "y": 0, "text": "Nobody."},
                         {"kind": "visit", "x": 0, "y": 0, "speaker": "watch", "text": "Go.", "item": "lamp", "gold": 2000, "unit": "guide"},
                         {"kind": "chest", "x": 2, "y": 0, "item": "lamp"}, {"kind": "door", "x": 1, "y": 1, "turn": 1}, {"kind": "wall", "x": 2, "y": 1, "hp": 20},
                         {"kind": "tree", "x": 1, "y": 2, "hp": 20, "to": {"x": 0, "y": 2}, "terrain": "path"},
                         {"kind": "armory", "x": 3, "y": 0, "items": ["hatchet"]}]
        obj["units"][2]["drop"] = obj["units"][2]["items"][0]
        obj["victory"]["item"] = "lamp"
        self.write(MAP, obj)
        self.check(target=True)
        self.assertTrue(match(self.root, folder / "v2", MAP))
        moments = [{"id": "dusk", "on": "turn", "turn": 2}, {"id": "gate", "on": "area", "x": 0, "y": 0, "width": 2, "height": 1},
                   {"id": "meet", "on": "talk", "unit": "courier", "with": "guide"}, {"id": "duel", "on": "battle", "unit": "sentry"},
                   {"id": "feud", "on": "battle", "unit": "sentry", "with": "courier"}]
        lines = [{"on": m["id"], "speaker": "nell", "text": "Now.", "side": "right"} for m in moments]
        self.write(MAP, dict(obj, moments=moments, events=lines))
        self.check(target=True)
        self.assertTrue(match(self.root, folder / "v2", MAP))
        for at, field, value in ((0, "on", "area"), (0, "turn", 99), (1, "width", 0), (2, "on", "battles"), (3, "x", 1), (4, "id", "No")):
            wrong = json.loads(json.dumps(moments))
            wrong[at][field] = value
            self.write(MAP, dict(obj, moments=wrong, events=lines))
            self.assertFalse(match(self.root, folder / "v2", MAP))
        for more, fine in (({"joins": True, "also": ["sentry"]}, True), ({"also": ["sentry"]}, False), ({"joins": True, "also": []}, False)):
            self.write(MAP, dict(obj, moments=[dict(m, **more) if m["on"] == "talk" else m for m in moments], events=lines))
            self.assertEqual(match(self.root, folder / "v2", MAP), fine)
        self.write(MAP, dict(obj, moments=moments, events=[dict(lines[0], side="top")]))
        self.assertFalse(match(self.root, folder / "v2", MAP))
        obj["units"][2]["turn"] = 9
        for win in ({"kind": "boss", "unit": "sentry"}, {"kind": "survive", "turns": 3}, {"kind": "escape", "unit": "courier", "x": 4, "y": 1}):
            for loss in ({}, {"others": ["guide"]}, {"others": ["guide"], "turns": 9}):
                fine = dict(obj, victory=win, defeat=dict({"kind": "unit_lost", "unit": "courier"}, **loss))
                self.write(MAP, fine)
                self.check(target=True)
                self.assertTrue(match(self.root, folder / "v2", MAP))
            for wrong in (dict(fine, victory=dict(win, kind="rout")), dict(fine, victory=dict(win, turns=99)), dict(fine, victory=dict(win, z=1)),
                          dict(fine, defeat=dict(fine["defeat"], turns=0)), dict(fine, defeat=dict(fine["defeat"], others=["a", "b", "c", "d"]))):
                self.write(MAP, wrong)
                self.assertFalse(match(self.root, folder / "v2", MAP))
        for i, kind in ((0, "chest"), (2, "visit"), (2, "door"), (3, "chest"), (3, "wall"), (4, "door"), (5, "wall"), (6, "visit")):
            wrong = json.loads(json.dumps(obj))
            wrong["places"][i]["kind"] = kind
            self.write(MAP, wrong)
            self.assertFalse(match(self.root, folder / "v2", MAP))
        shutil.copyfile(EXAMPLE2 / MAP, self.root / MAP)
        for path, value in (("units/0/turn", 1), ("units/2/turn", 1), ("units/0/deploy", "forced"), ("units/2/deploy", "join"), ("victory/kind", "reach"),
                            ("units/0/side", "enemy"), ("units/0/ai", "wait"), ("units/2/ai", "flee"), ("events/0/if", "Late")):
            with self.subTest(path=path):
                obj = self.read(MAP)
                node = obj
                *parents, field = path.split("/")
                for key in parents:
                    node = node[int(key)] if isinstance(node, list) else node[key]
                node[field] = value
                self.write(MAP, obj)
                self.assertFalse(match(self.root, folder / "v2", MAP))
                shutil.copyfile(EXAMPLE2 / MAP, self.root / MAP)


if __name__ == "__main__":
    unittest.main(argv=[sys.argv[0]])
