---
name: release-horn2
description: Prepare a versioned Horn2 release, reconcile changes since the last commit, update the changelog and milestones, verify the build and perform authorized Git publication.
---

# Release Horn2

Read AGENTS.md, SETUP.md, ProjectVersion.cmake and the README release history. Inspect branch, upstream, status, staged and unstaged diffs, untracked files and the last release commit. Keep unrelated user edits separate. Identify the comparison baseline explicitly.

1. Follow project numbering. A major release increments the middle digit and resets the last to zero. A minor release increments the last digit. Update ProjectVersion.cmake, the README current version and its release entry. Leave prior studies labeled with the versions actually measured.
2. Link the milestone record to evidence for behavior, compatibility, measurements, test coverage and open issues. Distinguish newly changed behavior from inherited features. Check regenerated chart counts, stable IDs and measurement provenance.
3. Build the affected plugin format and SpatializerTest using SETUP.md. Run CTest, relevant standalone and Python tests, and `python3 scripts/check_paths.py`. Inspect the built plugin version. Record platform and configuration. A local Debug build cannot certify other CI platforms.
4. Inspect the staged diff and run `git diff --cached --check`. Exclude generated builds, captures, secrets and local paths. Commit only if requested. Include version, comparison point, material changes and limitations.
5. When push is authorized, check the destination and push the intended branch normally. Verify the remote SHA. Stop on divergence or rejected authorization and report the exact state. Treat a tag, published release or external announcement as separate actions. A push to main triggers the release-build workflow.
