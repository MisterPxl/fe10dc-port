"""Black-box checks against copies of the SDK project. Standard library only."""
import json
from copy import deepcopy
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

CHECK, EXAMPLE = map(Path, sys.argv[1:3])
MANIFEST = "campaign.json"
DB = "database.json"
MAP = "chapters/crossing.json"


class ProjectTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name) / "Une île"
        shutil.copytree(EXAMPLE, self.root)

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
            ("format", 2, "unsupported campaign format"),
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
            ("terrain", [], "unknown terrain"),
        ])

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


if __name__ == "__main__":
    unittest.main(argv=[sys.argv[0]])
