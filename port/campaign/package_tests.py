"""Packages made without a disc, read again with the Python standard library, and damaged on purpose."""
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest
import zipfile

PACK, CHECK, EXAMPLE2, EXAMPLE1 = map(Path, sys.argv[1:5])


def run(*args):
    result = subprocess.run(args, capture_output=True, timeout=20)
    return result.returncode, (result.stdout + result.stderr).decode("utf-8")


def content(files):
    """The hash as docs/formats/campaign.md describes it."""
    lines = ["%s  %s\n" % (hashlib.sha256(files[name]).hexdigest(), name) for name in sorted(files)]
    return hashlib.sha256(("fe10 campaign package 1\n" + "".join(lines)).encode()).hexdigest()


def tree(root):
    return {p.relative_to(root).as_posix(): p.read_bytes() for p in root.rglob("*") if p.is_file()}


class Packages(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.tmp = Path(tmp.name)
        self.source = self.tmp / "Une île"
        shutil.copytree(EXAMPLE2, self.source)
        manifest = json.loads((self.source / "campaign.json").read_text(encoding="utf-8"))
        manifest["overlays"] = ["river/sign.txt", "river/empty.dat"]
        manifest["rules"] = {"runtime": "fe10.luau@1", "modules": ["main.luau"]}
        self.save(manifest)
        (self.source / "files/river").mkdir(parents=True)
        (self.source / "files/river/sign.txt").write_bytes(b"Ford\r\n\0\xff")
        (self.source / "files/river/empty.dat").write_bytes(b"")
        (self.source / "res").mkdir(exist_ok=True)
        (self.source / "res/main.luau").write_bytes(b"return nil\n")

    def save(self, manifest):
        (self.source / "campaign.json").write_text(json.dumps(manifest), encoding="utf-8")

    def pack(self, out="out.zip", refused=None):
        code, text = run(PACK, self.source, self.tmp / out)
        self.assertEqual(code, int(refused is not None), text)
        if refused is not None:
            self.assertIn(refused, text)
            self.assertFalse((self.tmp / out).exists())
        self.assertFalse((self.tmp / (out + ".part")).exists())
        return text.strip()

    def folder(self):
        self.pack("folder")
        return self.tmp / "folder"

    def refuse(self, root, message):
        code, text = run(CHECK, "--package", root)
        self.assertEqual(code, 1, text)
        self.assertIn(message, text)

    def test_sha256(self):
        texts = [b"", b"abc"] + [b"a" * n for n in (55, 56, 63, 64, 119, 120, 1000)]
        self.assertEqual(run(PACK)[1].split(), [hashlib.sha256(t).hexdigest() for t in texts])

    def test_portraits(self):
        db = json.loads((self.source / "database.json").read_text(encoding="utf-8"))
        db["characters"][0]["portrait"] = db["characters"][1]["portrait"] = "army/nell.png"
        db["items"][0]["icon"] = "knife.png"
        (self.source / "database.json").write_text(json.dumps(db), encoding="utf-8")
        chapter = json.loads((self.source / "chapters/beacon.json").read_text(encoding="utf-8"))
        (self.source / "chapters/beacon.json").write_text(json.dumps({**chapter, "music": "ford.wav"}), encoding="utf-8")
        (self.source / "art/army").mkdir(parents=True)
        (self.source / "art/ford.wav").write_bytes(b"RIFF")
        (self.source / "art/army/nell.png").write_bytes(b"\x89PNG\0")
        (self.source / "art/knife.png").write_bytes(b"\x89PNG\1")
        (self.source / "art/spare.png").write_bytes(b"not declared")
        root = self.folder()
        self.assertEqual(sorted(n for n in tree(root) if n.startswith("art")), ["art/army/nell.png", "art/ford.wav", "art/knife.png"])
        self.assertEqual((root / "art/army/nell.png").read_bytes(), b"\x89PNG\0")
        self.assertEqual(self.pack(), content(tree(root)))
        (root / "art/spare.png").write_bytes(b"")
        self.refuse(root, "art/spare.png: not declared")

    def test_zip_and_folder_hold_the_same(self):
        (self.source / "draft.txt").write_text("not declared")
        (self.source / "chapters/old.json").write_text("not declared")
        files = tree(self.folder())
        self.assertEqual(sorted(files), ["campaign.json", "chapters/beacon.json", "chapters/crossing.json",
                                         "database.json", "files/river/empty.dat", "files/river/sign.txt",
                                         "res/main.luau"])
        self.assertEqual(files["files/river/sign.txt"], b"Ford\r\n\0\xff")
        content_hash = self.pack()
        self.assertEqual(content_hash, content(files))
        with zipfile.ZipFile(self.tmp / "out.zip") as z:
            self.assertIsNone(z.testzip())
            self.assertEqual({n: z.read(n) for n in z.namelist()}, {"river-post/" + n: b for n, b in files.items()})
            for info in z.infolist():
                self.assertEqual((info.date_time, info.external_attr >> 16, info.compress_type),
                                 ((1980, 1, 1, 0, 0, 0), 0o100644, zipfile.ZIP_STORED))
            z.extractall(self.tmp / "unzipped")
        code, text = run(CHECK, "--package", self.tmp / "unzipped/river-post")
        self.assertEqual((code, text.split()[-1]), (0, content_hash), text)

    def test_same_bytes_whatever_the_layout(self):
        first = self.pack("a.zip")
        for name in ("campaign.json", "database.json", "chapters/beacon.json"):
            path = self.source / name
            value = json.loads(path.read_text(encoding="utf-8"))
            path.write_bytes(b"\xef\xbb\xbf" + json.dumps(value, indent=7).replace("\n", "\r\n").encode())
        self.assertEqual(self.pack("b.zip"), first)
        self.assertEqual((self.tmp / "a.zip").read_bytes(), (self.tmp / "b.zip").read_bytes())

    def test_every_change_gives_another_hash(self):
        seen = {self.pack("0.zip")}
        for i, name in enumerate(("files/river/empty.dat", "res/main.luau")):
            with open(self.source / name, "ab") as f:
                f.write(b" ")
            seen.add(self.pack("%d.zip" % (i + 1)))
        manifest = json.loads((self.source / "campaign.json").read_text(encoding="utf-8"))
        manifest["revision"] += 1
        self.save(manifest)
        seen.add(self.pack("3.zip"))
        self.assertEqual(len(seen), 4)

    def test_nothing_is_overwritten(self):
        self.pack()
        before = (self.tmp / "out.zip").read_bytes()
        code, text = run(PACK, self.source, self.tmp / "out.zip")
        self.assertEqual(code, 1)
        self.assertIn("The output exists", text)
        self.assertEqual((self.tmp / "out.zip").read_bytes(), before)
        (self.tmp / "next.zip.part").write_text("mine")
        code, text = run(PACK, self.source, self.tmp / "next.zip")
        self.assertEqual((code, (self.tmp / "next.zip.part").read_text()), (1, "mine"), text)
        self.pack("missing/out.zip", "Cannot write the package")
        self.pack("missing/out", "Cannot create the output folder")

    def test_refused_projects(self):
        manifest = json.loads((self.source / "campaign.json").read_text(encoding="utf-8"))
        for data in (b"\x1bLua\0", b"return '\xff'"):
            (self.source / "res/main.luau").write_bytes(data)
            self.pack(refused="expected Luau source in UTF-8")
        (self.source / "res/main.luau").write_bytes(b"")
        manifest["overlays"] = ["../campaign.json"]
        self.save(manifest)
        self.pack(refused="portable relative path")
        manifest["overlays"] = ["gone.txt"]
        self.save(manifest)
        self.pack(refused="missing, mis-cased or linked file")
        shutil.rmtree(self.source)
        shutil.copytree(EXAMPLE1, self.source)
        self.pack(refused="Only a format 2 campaign")

    def test_folders_that_differ_by_capitals(self):
        probe = self.source / "files/River"
        if probe.exists():
            self.skipTest("this disk does not tell capitals apart")
        probe.mkdir()
        (probe / "b.txt").write_text("b")
        manifest = json.loads((self.source / "campaign.json").read_text(encoding="utf-8"))
        manifest["overlays"].append("River/b.txt")
        self.save(manifest)
        self.pack(refused="other capitals")

    def test_damaged_packages(self):
        root = self.folder()
        for name in ("FE10Data.cms", "files/FE10Data.cms", "files/river/more.txt", "res/extra.luau",
                     ".hidden", "chapters/old.json", "notes/readme.txt"):
            path = root / name
            path.parent.mkdir(exist_ok=True)
            path.write_text("x")
            self.refuse(root, name + ": not declared in campaign.json")
            path.unlink()
        (root / "Thumbs.db").write_text("x")  # left by a file browser
        self.assertEqual(run(CHECK, "--package", root)[0], 0)
        (root / "files/river/sign.txt").unlink()
        self.refuse(root, "missing, mis-cased or linked file")

    def test_links(self):
        root = self.folder()
        outside = self.tmp / "outside"
        outside.mkdir()
        (outside / "secret.txt").write_text("x")
        if os.name == "nt":
            subprocess.run(["cmd", "/c", "mklink", "/J", str(root / "linked"), str(outside)],
                           check=True, capture_output=True)
        else:
            os.symlink(outside, root / "linked")
        self.refuse(root, "linked: a package cannot hold links")
        (os.rmdir if os.name == "nt" else os.unlink)(root / "linked")
        self.assertTrue((outside / "secret.txt").exists())
        self.assertEqual(run(CHECK, "--package", root)[0], 0)

    def test_not_a_package(self):
        self.refuse(EXAMPLE1, "a package has format 2")
        self.refuse(self.tmp, "campaign.json")


if __name__ == "__main__":
    unittest.main(argv=sys.argv[:1])
