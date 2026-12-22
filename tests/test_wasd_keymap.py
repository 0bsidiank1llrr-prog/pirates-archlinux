"""Contract tests for the shipped WASD keymap.

The file is consumed as an INI-style text file by the game. Keep its encoding,
section coverage, command bindings and number-pad direction aliases stable.
"""
from pathlib import Path
import subprocess
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
KEYMAP = ROOT / "dist" / "KeyMap_WASD.ini"

SECTIONS = {"Battle", "Dance", "Duel", "Fight", "Map", "Menu", "Sail", "Shell", "Sneak"}
DIRECTION_KEYS = {
    "num8": ("w", "W", "Key23"),
    "num4": ("a", "A", "Key1"),
    "num2": ("s", "S", "Key19"),
    "num6": ("d", "D", "Key4"),
    "num7": ("q", "Q", "Key17"),
    "num9": ("e", "E", "Key5"),
    "num1": ("z", "Z", "Key26"),
    "num3": ("c", "C", "Key3"),
}
VALID_VALUES = re.compile(r"^(?:[A-Za-z]|Space|Shift|Tab|Key(?:[1-9]|1[0-9]|2[0-6]))$")


def parse_keymap(text):
    sections = {}
    current = None
    for number, raw in enumerate(text.splitlines(), 1):
        line = raw.split(";", 1)[0].strip()
        if not line:
            continue
        if line.startswith("[") and line.endswith("]"):
            current = line[1:-1]
            if current in sections:
                raise AssertionError(f"duplicate section [{current}] at line {number}")
            sections[current] = {}
            continue
        if current is None or "=" not in line:
            raise AssertionError(f"malformed keymap line {number}: {raw!r}")
        command, key = (part.strip() for part in line.split("=", 1))
        if not command or not key:
            raise AssertionError(f"empty command/key at line {number}: {raw!r}")
        if command in sections[current]:
            raise AssertionError(f"duplicate command {command!r} in [{current}]")
        sections[current][command] = key
    return sections


class WasdKeymapTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        raw = KEYMAP.read_bytes() if KEYMAP.exists() else b""
        if not raw.startswith(b"\xef\xbb\xbf"):
            # Sparse CI checkout may omit or leave the path unmaterialized; read the tracked blob.
            raw = subprocess.check_output(
                ["git", "show", "HEAD:dist/KeyMap_WASD.ini"], cwd=ROOT
            )
        # The shipped file is UTF-16 LE with BOM and CRLF; pin the actual on-disk encoding.
        if not raw.startswith(b"\xff\xfe"):
            raise AssertionError(f"KeyMap_WASD.ini must retain its UTF-16 LE BOM; got {raw[:12].hex()} ({len(raw)} bytes)")
        decoded = raw.decode("utf-16")
        if decoded.count("\n") != decoded.count("\r\n"):
            raise AssertionError("KeyMap_WASD.ini must retain CRLF line endings")
        cls.sections = parse_keymap(decoded)

    def test_all_game_keymap_sections_are_present(self):
        self.assertEqual(set(self.sections), SECTIONS)
        # Menu and Shell are intentionally empty sections; all other sections have active bindings.
        self.assertEqual(self.sections["Menu"], {})
        self.assertEqual(self.sections["Shell"], {})
        self.assertTrue(all(self.sections[name] for name in SECTIONS - {"Menu", "Shell"}))

    def test_every_binding_has_a_valid_command_and_key(self):
        total = 0
        for section, bindings in self.sections.items():
            for command, key in bindings.items():
                total += 1
                self.assertRegex(command, r"^[A-Za-z][A-Za-z0-9]*_[A-Za-z0-9]+$")
                self.assertRegex(key, VALID_VALUES)
        self.assertGreaterEqual(total, 80)

    def test_number_pad_directions_match_wasd_and_qezc(self):
        seen = set()
        for section, bindings in self.sections.items():
            for command, key in bindings.items():
                suffix = command.rsplit("_", 1)[-1].lower()
                if suffix not in DIRECTION_KEYS:
                    continue
                seen.add(suffix)
                plain, shifted, control = DIRECTION_KEYS[suffix]
                lowered = command.lower()
                expected = shifted if "shift" in lowered else control if "ctrl" in lowered else plain
                self.assertEqual(
                    key, expected,
                    f"[{section}] {command} should bind to {expected}, not {key}",
                )
        self.assertEqual(seen, set(DIRECTION_KEYS))

    def test_cardinal_wasd_bindings_exist_in_each_navigation_section(self):
        expected = {
            "Battle": {"FullSails_Num8", "ReefedSails_Num2", "TurnLeft_Num4", "TurnRight_Num6"},
            "Sail": {"FullSails_Num8", "ReefedSails_Num2", "TurnLeft_Num4", "TurnRight_Num6"},
            "Dance": {"Forward_Num8", "Back_Num2", "Left_Num4", "Right_Num6"},
            "Fight": {"Forward_Num8", "Back_Num2", "Left_Num4", "Right_Num6"},
            "Map": {"ScrollUp_Num8", "ScrollDown_Num2", "ScrollLeft_Num4", "ScrollRight_Num6"},
            "Sneak": {"Forward_Num8", "Back_Num2", "Left_Num4", "Right_Num6"},
        }
        for section, commands in expected.items():
            self.assertTrue(commands.issubset(self.sections[section]), section)


if __name__ == "__main__":
    unittest.main()
