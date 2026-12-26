#!/bin/sh
# Runs one job of `compare.sh` in both languages and compares the results.
#
# usage: compare_job.sh C_FOLDER WORK_FOLDER JOB
set -eu
c_folder=$1
work=$2
job=$3
# Differences that are known, in lines of `diff`. The loot and the salts of 1.19.2 (`finders0` and
# `pieces7`) were compared with the game, and the C version is wrong there.
case $job in
    quads4) known=72 ;;
    viable1) known=36 ;;
    finders0) known=4 ;;
    pieces7) known=5440 ;;
    loot0) known=388 ;;
    loot1) known=648 ;;
    loot2 | loot3 | loot4) known=872 ;;
    loot5) known=528 ;;
    loot6) known=434 ;;
    loot7) known=390 ;;
    *) known=0 ;;
esac

program=$(echo "$job" | tr -d '0-9')
part=$(echo "$job" | tr -d 'a-z')
"$c_folder/$program" ${part:+"$part"} > "$work/$job.raw.txt" 2> /dev/null
# The C library prints complaints such as `genPotential() bad layer` between the results.
grep -v '^[A-Za-z]*()' "$work/$job.raw.txt" > "$work/$job.c.txt"
"$work/harness" "$job" > "$work/$job.blood.txt"
rm "$work/$job.raw.txt"

lines=$(wc -l < "$work/$job.c.txt" | tr -d ' ')
different=$(diff -d "$work/$job.c.txt" "$work/$job.blood.txt" | grep -c '^[<>]' || true)
if [ "$lines" -gt 0 ] && [ "$different" -eq "$known" ]; then
    echo "$job: same, $lines lines, $known known differences"
else
    echo "$job: DIFFERENT, $lines lines, $different differences instead of $known"
    exit 1
fi
