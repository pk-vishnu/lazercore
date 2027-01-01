#!/bin/sh
# Builds and runs the PC tests. Needs gcc.
set -e
cd "$(dirname "$0")"
audio=../rk75/keymaps/lazercore/audio
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
gcc -std=gnu11 -Wall -Werror -Istubs -I$audio test_audio.c $audio/*.c $audio/patterns/*.c -lm -o "$out/test_audio"
"$out/test_audio"
