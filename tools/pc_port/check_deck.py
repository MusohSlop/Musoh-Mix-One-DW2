#!/usr/bin/env python3
"""Exercise the personal Steam Deck packer with synthetic tracks and headers."""
import hashlib
import os
from pathlib import Path
import struct
import subprocess
import sys
import tarfile
import tempfile
import unittest

import package_deck as deck


def disc(exe, raw):
    size, offset = (2352, 24) if raw else (2048, 0)
    data = bytearray(28 * size)
    header = 16 * size + offset
    data[header + 1:header + 6] = b"CD001"
    struct.pack_into("<I4xI", data, header + 158, 21, 4096)
    record = 22 * size + offset
    name = exe + b";1"
    data[record] = 33 + len(name)
    data[record + 32] = len(name)
    data[record + 33:record + 33 + len(name)] = name
    return data


class DeckTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.archive = self.root / "deck.tar.gz"
        for key, exe in deck.REGIONS.items():
            (self.root / (key + ".bin")).write_bytes(disc(exe, True))
            elf = bytearray(64)
            elf[:6] = b"\x7fELF\x02\x01"
            struct.pack_into("<HH", elf, 16, 3, 62)
            (self.root / ("dw2-" + key)).write_bytes(elf)
        (self.root / "UNDUB.iso").write_bytes(disc(deck.REGIONS["us"], False))
        (self.root / "track 2.bin").write_bytes(bytes(32 * 2352))
        (self.root / "modifications.ini").write_bytes(b"unit_percent=100\r\n")
        (self.root / "memory card").write_bytes(b"private progress")
        (self.root / "dw2.ini").write_bytes(b"gamefiles=private path")
        (self.root / "dw2.log").write_bytes(b"private log")

    def build(self):
        deck.package(list(deck.contents(self.root, self.root, self.root)), self.archive)

    def test_contents(self):
        self.build()
        with tarfile.open(self.archive, "r:gz") as archive:
            root = deck.TOP + "/"
            entries = {m.name[len(root):]: m for m in archive if m.isfile()}
            manifest = entries.pop("SHA256SUMS")
            files = {"game files/" + r + ".bin" for r in deck.REGIONS}
            programs = {"dw2-" + r for r in deck.REGIONS} | {"Dynasty Warriors 2.sh"}
            self.assertEqual(entries.keys(), files | programs | {"game files/undub.iso",
                             "START HERE.txt", "MODIFICATIONS CREDITS.txt", "dw2.ini",
                             "save folder/modifications.ini"})
            sums = []
            for name, member in entries.items():
                self.assertEqual(member.mode, 0o755 if name in programs else 0o644)
                data = archive.extractfile(member).read()
                if name.endswith(".sh"):
                    self.assertTrue(data.startswith(b"#!/bin/sh\n"))
                    self.assertIn(b'export SteamDeck="${SteamDeck:-1}"', data)
                if name == "dw2.ini":
                    self.assertIn(b"aspect=16:10\n", data)
                    self.assertNotIn(b"private", data)
                if name.endswith(".sh") or name.endswith(".ini"):
                    self.assertNotIn(b"\r", data)
                sums.append(f"{hashlib.sha256(data).hexdigest()}  {name}\n")
            self.assertEqual(archive.extractfile(manifest).read(), "".join(sums).encode())
        with self.assertRaises(FileExistsError):
            self.build()

    @unittest.skipUnless(sys.platform.startswith("linux"), "native Linux launch")
    def test_deck_shortcut(self):
        self.build()
        folder = self.root / "Game folder"
        folder.mkdir()
        shortcut = folder / "Dynasty Warriors 2.sh"
        with tarfile.open(self.archive, "r:gz") as archive:
            script = archive.getmember(deck.TOP + "/" + shortcut.name)
            shortcut.write_bytes(archive.extractfile(script).read())
            shortcut.chmod(script.mode)
        probe = folder / "dw2-us"
        probe.write_bytes(b'#!/bin/sh\nprintf "%s\\n" "$SteamDeck" "$@"\n')
        probe.chmod(0o755)
        for value, expected in [(None, "1"), ("", "1"), ("1", "1"), ("0", "0")]:
            env = os.environ.copy()
            if value is None:
                env.pop("SteamDeck", None)
            else:
                env["SteamDeck"] = value
            actual = subprocess.check_output([shortcut, "two words", "42"], cwd=self.root,
                                             env=env, text=True)
            self.assertEqual(actual.splitlines(), [expected, "two words", "42"])

    def test_ambiguous_disc(self):
        (self.root / "second disc.iso").write_bytes(disc(deck.REGIONS["us"], False))
        with self.assertRaisesRegex(ValueError, "More than one image for us"):
            self.build()
        self.assertFalse(self.archive.exists())

    def test_missing_data(self):
        (self.root / "jp.bin").write_bytes(b"")
        with self.assertRaisesRegex(ValueError, "Missing disc data for jp"):
            self.build()
        self.assertFalse(self.archive.exists())

    def test_wrong_binary(self):
        (self.root / "dw2-us").write_bytes(b"MZ" + bytes(62))
        with self.assertRaisesRegex(ValueError, "Expected native x86-64"):
            self.build()
        self.assertFalse(self.archive.exists())


if __name__ == "__main__":
    unittest.main()
