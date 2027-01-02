#!/usr/bin/env bash
set -euo pipefail

cmake --preset au-release -DBUILD_TESTING=OFF -DCMAKE_DISABLE_FIND_PACKAGE_JUCE=ON \
  '-DLDSP_HORN2_FORMATS=AU;VST3' '-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64' "$@"
cmake --build --preset au-release --target LDSP_Horn2_AU LDSP_Horn2_VST3 --parallel "${CMAKE_BUILD_PARALLEL_LEVEL:-2}"
cd Output/Release
test -s VST3/LDSP_Horn2.vst3/Contents/Resources/moduleinfo.json
test -s AU/LDSP_Horn2.component/Contents/Info.plist
for bundle in VST3/LDSP_Horn2.vst3 AU/LDSP_Horn2.component; do
  lipo "$bundle/Contents/MacOS/LDSP_Horn2" -verify_arch arm64 x86_64
  codesign --force --sign - --timestamp=none "$bundle"
  codesign --verify --strict --verbose "$bundle"
done
