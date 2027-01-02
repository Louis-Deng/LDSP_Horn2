#!/usr/bin/env bash
# Supply only verified archives from this checkout.
set -euo pipefail
version=$(sed -n 's/^set(LDSP_HORN2_VERSION "\([0-9.]*\)")$/\1/p' ProjectVersion.cmake)
tag=v${version:?Missing project version}
sha=$(git rev-parse HEAD)
repo=Louis-Deng/LDSP_Horn2
shopt -s nullglob
archives=("$1"/LDSP_Horn2-*.tar.gz)
(( ${#archives[@]} )) || exit 0

# Allow a packaging-only follow-up to fill missing assets without moving the tag.
remote=$(gh api "repos/$repo/git/matching-refs/tags/$tag" --jq ".[] | select(.ref == \"refs/tags/$tag\") | .object.sha")
if [[ -n "$remote" && "$remote" != "$sha" ]]; then
  if [[ "$remote" != "$(git rev-parse HEAD^)" ]] ||
     ! git diff --quiet "$remote" HEAD -- . ':!SETUP.md' ':!scripts/*-release.sh' ':!.github/workflows/release-builds.yml'; then
    echo "$tag already points to another revision. Skipping publication."
    exit 0
  fi
fi
if ! gh release view "$tag" -R "$repo" >/dev/null 2>&1; then
  gh release create "$tag" -R "$repo" --target "$sha" --title "LDSP_Horn2 $tag" \
    --notes "See the [release history](https://github.com/$repo/blob/$sha/README.md). macOS bundles are ad hoc signed." "${archives[@]}"
  exit 0
fi
assets=$(gh release view "$tag" -R "$repo" --json assets --jq '.assets[].name')
failed=0
for archive in "${archives[@]}"; do
  if ! grep -Fxq "$(basename "$archive")" <<< "$assets"; then
    gh release upload "$tag" -R "$repo" "$archive" || failed=1
  fi
done
exit "$failed"
