#!/bin/sh
# Builds libnbshim.so with the gcc already on your PC. No Android NDK needed.
# Usage: sh shim/build.sh [output-folder]      (default output folder: shim/out)
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
OUT="${1:-$HERE/out}"
mkdir -p "$OUT"
STUBS="$(mktemp -d)"
trap 'rm -rf "$STUBS"' EXIT

# Tiny placeholder libraries. They only exist so the linker records the right library names
# (libc.so, libdl.so, liblog.so) as dependencies. Android supplies the real ones at run time,
# and these placeholders are never shipped.
echo 'int placeholder;' | gcc -x c -shared -nostdlib -Wl,-soname,libc.so -o "$STUBS/libc.so" -
echo 'void* dlopen(const char*f,int m){return 0;} void* dlsym(void*h,const char*n){return 0;} int dlclose(void*h){return 0;}' \
  | gcc -x c -shared -nostdlib -Wl,-soname,libdl.so -o "$STUBS/libdl.so" -
echo 'int __android_log_print(int p,const char*t,const char*f,...){return 0;}' \
  | gcc -x c -shared -nostdlib -Wl,-soname,liblog.so -o "$STUBS/liblog.so" -

gcc -shared -fPIC -O2 -fno-stack-protector -fno-plt -nostdlib -ffreestanding -fvisibility=hidden \
    -Wl,--hash-style=both -Wl,-z,noexecstack -Wl,-soname,libnbshim.so -Wl,--no-undefined \
    -I"$HERE/third_party" -o "$OUT/libnbshim.so" "$HERE/nbshim.c" \
    -L"$STUBS" -Wl,--no-as-needed -llog -ldl -lc

echo "Built $OUT/libnbshim.so"
