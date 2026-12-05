#!/bin/sh
# Downloads Sony's ee-gcc 2.96 (as packaged by decomp.me) into tools/cc/.
# It is a 32-bit Linux program: on 64-bit Ubuntu first run
#   sudo dpkg --add-architecture i386 && sudo apt update && sudo apt install libc6:i386 libstdc++6:i386
set -e
cd "$(dirname "$0")"
mkdir -p cc/ee-gcc2.96
curl -L -o cc/ee-gcc2.96.tar.xz https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.96.tar.xz
tar xJf cc/ee-gcc2.96.tar.xz -C cc/ee-gcc2.96
rm cc/ee-gcc2.96.tar.xz
