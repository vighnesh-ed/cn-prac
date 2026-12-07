#!/bin/bash
# Compiles every C++ and Java program in this folder (Linux / macOS / WSL / Git-Bash with g++ and javac).
# C++ executables are written next to their source:  <exp>/cpp/<name>      Java classes next to their source.
cd "$(dirname "$0")"
fail=0
for d in */; do
  d=${d%/}
  if [ -d "$d/cpp" ]; then
    for f in "$d"/cpp/*.cpp; do
      g++ -std=c++17 -pthread "$f" -o "${f%.cpp}" || { echo "FAILED: $f"; fail=1; }
    done
  fi
  if [ -d "$d/java" ]; then
    javac "$d"/java/*.java || { echo "FAILED: $d/java"; fail=1; }
  fi
done
[ $fail -eq 0 ] && echo "All C++ and Java programs compiled." || echo "Some programs failed - see messages above."
