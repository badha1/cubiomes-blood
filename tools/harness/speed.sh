#!/bin/sh
# Measures the library against the C version it was ported from, and prints a table in Markdown.
#
# usage: tools/harness/speed.sh
#
# Both do the same work one after the other, and it fails if their results differ. It needs a full
# clone, clang and CMake. Nothing else should be running, since that distorts the times.
set -eu
c_commit=f91cf70
harness=$(cd "$(dirname "$0")" && pwd)
repository=$(cd "$harness/../.." && pwd)
work=$(mktemp -d)
trap 'rm -r "$work"' EXIT

# The C library gets the release flags of its own build, which are faster than those of `compare.sh`.
mkdir "$work/source"
git -C "$repository" archive "$c_commit" | tar x -C "$work/source"
patch -s -p1 -d "$work/source" < "$harness/c/fixes.patch"
cmake -S "$work/source" -B "$work/build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang \
    -DCMAKE_C_FLAGS=-w > "$work/cmake.txt"
cmake --build "$work/build" --target cubiomes_static -j 4 >> "$work/cmake.txt"
clang -O3 -DNDEBUG -w -I"$work/source" "$harness/c/speed.c" "$work/build/libcubiomes_static.a" -lm \
    -o "$work/speed_c"
(cd "$repository" && blood build --release harness.main -o "$work/speed_blood" < /dev/null >&2)

"$work/speed_c" > "$work/c.txt"
"$work/speed_blood" speed 2> "$work/blood.txt"

awk '
function duration(ns) {
    if (ns >= 1e6) return sprintf("%.1f ms", ns / 1e6)
    if (ns >= 1e3) return sprintf("%.1f µs", ns / 1e3)
    return sprintf("%.0f ns", ns)
}
function times(ratio) { return sprintf(ratio >= 9.95 ? "%.0f×" : "%.1f×", ratio) }
FNR == 1 { file++ }
file == 1 { c[$1] = $2; checksum[$1] = $3; order[++count] = $1; next }
{
    name = $1
    is_parallel = sub(/\.parallel$/, "", name)
    if (checksum[name] != $3) { print "different results: " $1 > "/dev/stderr"; failed = 1 }
    if (is_parallel) parallel[name] = $2; else blood[name] = $2
}
END {
    print "| Operation | C | Blood | Speedup | Blood, all cores | Speedup |"
    print "| --- | ---: | ---: | ---: | ---: | ---: |"
    for (i = 1; i <= count; i++) {
        name = order[i]
        if (!(name in blood)) { print "not measured: " name > "/dev/stderr"; failed = 1; continue }
        all = name in parallel ? duration(parallel[name]) " | " times(c[name] / parallel[name]) : "|"
        print "| " name " | " duration(c[name]) " | " duration(blood[name]) " | " times(c[name] / blood[name]) " | " all " |"
    }
    exit failed
}' "$work/c.txt" "$work/blood.txt"
