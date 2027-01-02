#!/usr/bin/env bash
set -euo pipefail

platform=$1
bundles=(VST3/LDSP_Horn2.vst3)
if [[ "$platform" == macos-universal ]]; then
  bundles+=(AU/LDSP_Horn2.component)
fi
mkdir -p "$2"
COPYFILE_DISABLE=1 tar -czf "$2/LDSP_Horn2-$platform.tar.gz" LICENSE \
  -C "$PWD/docs" LICENSE-HybridReverb2 -C "$PWD/Output/Release" "${bundles[@]}"
