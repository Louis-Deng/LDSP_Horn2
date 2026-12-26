"""Advance a consumer's reverb pin, version and README in one candidate PR."""
import re
import subprocess
import sys
from pathlib import Path

INPUTS = ["Source/" + item for item in (
    "ConvolutionManager.h", "LateReverbManager.h", "ReverbMeterState.h",
    "Modular/*.h", "Utility/*.h", "IR/*.wav",
)]


def setting(path, pattern):
    text = path.read_text()
    match, = re.finditer(pattern, text, re.MULTILINE)
    return text, match[1]


def update(upstream):
    def git(*args):
        return subprocess.check_output(["git", "-C", upstream, *args], text=True).strip()

    pin = Path("cmake/HybridReverb2.cmake")
    source, old = setting(pin, r'^set\(LDSP_REVERB_REVISION "([a-f0-9]{40})"\)')
    new = git("rev-parse", "HEAD")
    git("merge-base", "--is-ancestor", old, new)
    if not git("diff", "--name-only", old, new, "--", *INPUTS):
        return

    version = Path("ProjectVersion.cmake")
    config, before = setting(version, r'^set\(\w+_VERSION "(\d+\.\d+\.\d+)"\)')
    prefix, last = before.rsplit(".", 1)
    after = f"{prefix}.{int(last) + 1}"
    readme = Path("README.md")
    notes, current = setting(readme, r'Current version \*\*(\d+\.\d+\.\d+)\*\*')
    heading = f"### {before}\n"
    if current != before or notes.count(heading) != 1 or f"### {after}\n" in notes:
        raise ValueError("Reconcile README version and release headings first")
    entry = (f"### {after}\n\n- Updated the shared HybridReverb2 room processing "
             f"to [`{new[:8]}`](https://github.com/Louis-Deng/HybridReverb2/commit/{new}).\n\n")
    notes = notes.replace(f"Current version **{before}**", f"Current version **{after}**")
    readme.write_text(notes.replace(heading, entry + heading))
    pin.write_text(source.replace(old, new))
    version.write_text(config.replace(f'"{before}"', f'"{after}"'))
    print(new)


if __name__ == "__main__":
    update(sys.argv[1])
