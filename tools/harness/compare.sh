#!/bin/sh
# Compares the results of the library with those of the C version it was ported from.
#
# usage: tools/harness/compare.sh [JOB...]
#
# The C sources come from the history of this repository, so this needs a full clone, clang and
# CMake. The C programs are kept in the temporary folder for the next run. The results are deleted,
# unless a job fails.
set -eu
c_commit=f91cf70
harness=$(cd "$(dirname "$0")" && pwd)
repository=$(cd "$harness/../.." && pwd)
cores=$(getconf _NPROCESSORS_ONLN)
# Without contraction, C rounds the way that Java and Blood do.
flags="-fwrapv -ffp-contract=off -w"

# Builds the C library and the programs in `c/` in the folder $1.
build_c() {
    mkdir "$1/source"
    git -C "$repository" archive "$c_commit" | tar x -C "$1/source"
    patch -s -p1 -d "$1/source" < "$harness/c/fixes.patch"
    cmake -S "$1/source" -B "$1/build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang \
        -DCMAKE_C_FLAGS="$flags" > "$1/cmake.txt"
    cmake --build "$1/build" --target cubiomes_static -j "$cores" >> "$1/cmake.txt"
    # shellcheck disable=SC2016,SC2086
    printf '%s\n' "$harness"/c/*.c | xargs -P "$cores" -I '{}' sh -c '
        folder=$1; source=$2; shift 2
        clang -O3 "$@" -I"$folder/source" "$source" "$folder/build/libcubiomes_static.a" -lm \
            -o "$folder/$(basename "$source" .c)"
    ' build "$1" '{}' $flags
}

# The name changes with everything that the programs are made of.
key=$(cat "$0" "$harness"/c/* | git hash-object --stdin)
c_folder=${TMPDIR:-/tmp}/cubiomes-c-$key
work=$(mktemp -d)
(cd "$repository" && blood build harness.main -o "$work/harness") &
blood_build=$!
if [ ! -d "$c_folder" ]; then
    # Moving it when it is complete keeps an interrupted build from being used.
    partial=$(mktemp -d)
    build_c "$partial"
    mv "$partial" "$c_folder"
fi
wait "$blood_build"

if [ $# -eq 0 ]; then
    # The longest jobs go first, so that none of them is left alone at the end.
    set -- quads2 quads1 quads5 gen layers names noise terrain
    for entry in loot:15 viable:9 carvers:7 fossils:7 ores:7 pieces:7 search:7 finders:6 quads:6; do
        for part in $(seq 0 "${entry#*:}"); do
            job="${entry%:*}$part"
            case $job in
                quads1 | quads2 | quads5) ;;
                *) set -- "$@" "$job" ;;
            esac
        done
    done
fi
if printf '%s\n' "$@" | xargs -P "$cores" -n 1 "$harness/compare_job.sh" "$c_folder" "$work"; then
    rm -r "$work"
    echo "all $# jobs agree"
else
    echo "some jobs differ; the results are in $work" >&2
    exit 1
fi
