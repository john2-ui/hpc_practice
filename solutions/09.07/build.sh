set -eu
"${CXX:-c++}" -std=c++20 -O3 pack.cpp -o pack
