set -eu
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
cc -fPIC -shared export.S -o "$dir/libstep.so"
c++ -std=c++20 load.cpp -ldl -o "$dir/check"
readelf -Ws "$dir/libstep.so" | grep elf_step
readelf -r "$dir/libstep.so"
"$dir/check" "$dir/libstep.so"
