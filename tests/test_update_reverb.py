import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "scripts/update_reverb.py"


class UpdateTest(unittest.TestCase):
    def test_changes(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            upstream = root / "upstream"
            upstream.mkdir()

            def git(*args):
                return subprocess.check_output(["git", "-C", upstream, *args], text=True).strip()

            def change(name):
                path = upstream / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text("new")
                git("add", name)
                git("-c", "user.name=test", "-c", "user.email=test@example.org",
                    "commit", "-qm", name)
                return git("rev-parse", "HEAD")

            def run():
                return subprocess.check_output([sys.executable, SCRIPT, upstream],
                                               cwd=root, text=True).strip()

            git("init", "-q")
            old = change("README.md")
            pin = root / "cmake/HybridReverb2.cmake"
            pin.parent.mkdir()
            pin.write_text(f'set(LDSP_REVERB_REVISION "{old}")\n')
            version = root / "ProjectVersion.cmake"
            version.write_text('set(LDSP_HORN2_VERSION "0.5.0")\n')
            notes = root / "README.md"
            notes.write_text("Current version **0.5.0**\n### 0.5.0\n")
            change("Source/PluginEditor.cpp")
            change("docs/info.md")
            change("Source/Modular/README.md")
            self.assertEqual(run(), "")
            for i, name in enumerate(["ConvolutionManager.h", "IR/a.wav",
                                      "Modular/filter.h", "Utility/math.h",
                                      "ReverbMeterState.h", "LateReverbManager.h"], 1):
                new = change("Source/" + name)
                self.assertEqual(run(), new)
                self.assertEqual(run(), "")
                self.assertIn(new, pin.read_text())
                self.assertIn(f'"0.5.{i}"', version.read_text())
                self.assertEqual(notes.read_text().count(f"### 0.5.{i}\n"), 1)
                self.assertIn(f"Current version **0.5.{i}**", notes.read_text())


if __name__ == "__main__":
    unittest.main()
