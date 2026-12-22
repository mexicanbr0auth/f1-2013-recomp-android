#!/bin/sh
# Teste host do gerador mapped_guest.bin (fixtures sintéticas XEX2).
set -eu
cd "$(dirname "$0")/.."
python3 tests/make_fixtures.py >/dev/null
gcc -O2 -Ithirdparty/libmspack/mspack -c thirdparty/libmspack/mspack/lzxd.c -o /tmp/f1_lzxd.o
gcc -O2 -c thirdparty/tiny-aes/aes.c -o /tmp/f1_aes.o
g++ -std=c++20 -O2 -Wall -Wextra -Iinclude -Ithirdparty/libmspack/mspack \
    tests/test_xexgen.cpp src/xexgen.cpp src/f1_lzx.cpp \
    /tmp/f1_aes.o /tmp/f1_lzxd.o -o /tmp/f1_test_xexgen
/tmp/f1_test_xexgen tests/fixtures
