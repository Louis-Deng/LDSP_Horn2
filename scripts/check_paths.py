"""Check every path component, even when two directories have distinct files."""
import os
import subprocess
from pathlib import Path, PurePosixPath

root = Path(__file__).resolve().parents[1]
paths = subprocess.check_output(
    ["git", "ls-files", "-z", "--cached", "--others", "--exclude-standard"], cwd=root
)
seen = {}
for name in os.fsdecode(paths).split("\0"):
    if not name:
        continue
    path = PurePosixPath(name)
    for item in (path, *path.parents):
        previous = seen.setdefault(str(item).casefold(), item)
        if previous != item:
            raise SystemExit(f"Case conflict between {previous} and {item}")
