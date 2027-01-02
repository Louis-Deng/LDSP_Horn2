#!/usr/bin/env bash
set -euo pipefail
[[ $(uname) == Darwin && $(git branch --show-current) == main && -z $(git status --porcelain) ]] || {
  echo 'Run on macOS from a clean main checkout.' >&2
  exit 1
}
sha=$(git rev-parse HEAD)
repo=Louis-Deng/LDSP_Horn2
git push origin main
[[ $(git ls-remote origin refs/heads/main | cut -f1) == "$sha" ]]
bash scripts/build-macos-release.sh "$@"
directory="Builds/releases/$sha"
bash scripts/archive-release.sh macos-universal "$directory"
run=$(gh run list -R "$repo" --workflow release-builds.yml --commit "$sha" --event push --limit 1 --json databaseId --jq '.[0].databaseId')
gh run watch "${run:?No matching release workflow}" -R "$repo" --interval 30
[[ $(git rev-parse HEAD) == "$sha" && -z $(git status --porcelain) ]]
bash scripts/publish-release.sh "$directory"
