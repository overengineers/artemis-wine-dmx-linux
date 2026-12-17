#!/bin/sh
# Builds ftd2xx.dll (32-bit shim) with MinGW-w64.
# On Linux Mint: sudo apt install gcc-mingw-w64
set -e
i686-w64-mingw32-gcc -shared -O2 -Wl,--enable-stdcall-fixup \
    -o ftd2xx.dll ftd2xx_stub.c ftd2xx_w32.c ftd2xx.def
echo "built ftd2xx.dll"
