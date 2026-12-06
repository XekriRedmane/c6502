#!/bin/bash
# Prints the size table of a game port. Each C unit gets a row with the
# code and data of the original's routines it translates, its own code
# and data, and the difference of the totals in percent. Each original
# program gets a subtotal row, and the last row totals all of them.
#
# Usage: size_table.sh MAP LISTDIR OBJDIR
#
#   MAP      the port's size map (examples/<game>/sizes.txt), whose lines are
#              program NAME BASE        a program, its listing NAME.lst and
#                                       binary NAME.bin, loaded at BASE (hex)
#              UNIT NAME FIRST [LAST]   the labels FIRST through LAST of
#                                       program NAME, in the listing's order,
#                                       are translated by UNIT, a C file
#            A UNIT of "-" marks labels left untranslated. Their bytes are
#            listed in a row of their own and left out of the totals. "#"
#            starts a comment.
#   LISTDIR  the directory with each program's dasm listing and binary
#   OBJDIR   the directory with each unit's -c -O object, UNIT with .o for .c
#
# Any label of a listed program that no line covers is reported on
# stderr, with its bytes, and the script exits with status 1.

set -e
map=$1; listdir=$2; objdir=$3
here=$(cd "$(dirname "$0")" && pwd)
nm=${C6502:-$(cd "$here/../../.." && pwd)/cpp/build/bin/c6502cpp}
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

# $tmp/orig gets a line "program label code data" for each label.
grep -E '^[[:space:]]*program[[:space:]]' "$map" | while read -r _ prog base; do
    size=$(stat -c %s "$listdir/$prog.bin")
    end=$(printf "0x%X" $((0x${base#0x} + size)))
    awk -v end="$end" -f "$here/orig_sizes.awk" "$listdir/$prog.lst" |
        awk -v p="$prog" '$1 != "TOTAL" { print p, $1, $3, $4 }'
done > "$tmp/orig"

# $tmp/c gets a line "unit code data" for each C unit. __zp_init is left
# out, because the linker writes one __zp_init for the whole program.
grep -vE '^[[:space:]]*(#|program[[:space:]]|$)' "$map" | awk '{ print $1 }' | sort -u |
while read -r unit; do
    [ "$unit" = "-" ] && continue
    obj="$objdir/${unit%.*}.o"
    if [ ! -f "$obj" ]; then echo "$unit missing missing"; continue; fi
    "$nm" nm -S "$obj" | tr -d '\r' | awk -v u="$unit" '
        NF == 4 && $4 != "__zp_init" {
            n = strtonum("0x" $2)
            if ($3 ~ /^[Tt]$/) c += n
            else if ($3 ~ /^[DdRrBb]$/) d += n
        }
        END { print u, c + 0, d + 0 }'
done > "$tmp/c"

awk -v mapfile="$map" -v origfile="$tmp/orig" -v cfile="$tmp/c" '
function pct(oc, od, cc, cd) {
    if (oc + od == 0) return "n/a"
    return sprintf("%+.1f%%", 100.0 * (cc + cd - oc - od) / (oc + od))
}
BEGIN {
    while ((getline l < origfile) > 0) {
        split(l, f, " ")
        n[f[1]]++; lab[f[1], n[f[1]]] = f[2]; oc[f[1], f[2]] = f[3]; od[f[1], f[2]] = f[4]
        idx[f[1], f[2]] = n[f[1]]
    }
    while ((getline l < cfile) > 0) { split(l, f, " "); cc[f[1]] = f[2]; cd[f[1]] = f[3] }
    while ((getline l < mapfile) > 0) {
        sub(/#.*/, "", l)
        m = split(l, f, " ")
        if (m == 0) continue
        if (f[1] == "program") { progs[++np] = f[2]; continue }
        unit = f[1]; p = f[2]; first = f[3]; last = (m >= 4) ? f[4] : f[3]
        if (!((p, first) in idx)) { printf("%s: no label %s in %s\n", mapfile, first, p) > "/dev/stderr"; bad = 1; continue }
        if (!((p, last) in idx)) { printf("%s: no label %s in %s\n", mapfile, last, p) > "/dev/stderr"; bad = 1; continue }
        if (!((p, unit) in seen)) { seen[p, unit] = 1; units[p, ++nu[p]] = unit }
        for (i = idx[p, first]; i <= idx[p, last]; i++) {
            L = lab[p, i]
            if ((p, L) in owner && owner[p, L] != unit) { printf("%s: label %s of %s is in %s and %s\n", mapfile, L, p, owner[p, L], unit) > "/dev/stderr"; bad = 1 }
            owner[p, L] = unit
            uoc[p, unit] += oc[p, L]; uod[p, unit] += od[p, L]
        }
    }
    print "| File | Original code | Original data | C code | C data | Difference |"
    print "|---|---:|---:|---:|---:|---:|"
    for (k = 1; k <= np; k++) {
        p = progs[k]
        for (i = 1; i <= n[p]; i++) {
            L = lab[p, i]
            if (!((p, L) in owner) && oc[p, L] + od[p, L] > 0) {
                printf("%s: label %s (%d code, %d data) is in no unit\n", p, L, oc[p, L], od[p, L]) > "/dev/stderr"
                bad = 1
            }
        }
        poc = pod = pcc = pcd = 0
        for (j = 1; j <= nu[p]; j++) {
            u = units[p, j]
            if (u == "-") continue
            if (cc[u] == "missing") { printf("%s: no object\n", u) > "/dev/stderr"; bad = 1; continue }
            printf("| `%s` | %d | %d | %d | %d | %s |\n", u, uoc[p, u], uod[p, u], cc[u], cd[u], pct(uoc[p, u], uod[p, u], cc[u], cd[u]))
            poc += uoc[p, u]; pod += uod[p, u]; pcc += cc[u]; pcd += cd[u]
        }
        printf("| *%s* | *%d* | *%d* | *%d* | *%d* | *%s* |\n", p, poc, pod, pcc, pcd, pct(poc, pod, pcc, pcd))
        if ((p, "-") in seen)
            printf("| *%s, not translated* | *%d* | *%d* | | | |\n", p, uoc[p, "-"], uod[p, "-"])
        toc += poc; tod += pod; tcc += pcc; tcd += pcd
    }
    printf("| **Total** | **%d** | **%d** | **%d** | **%d** | **%s** |\n", toc, tod, tcc, tcd, pct(toc, tod, tcc, tcd))
    exit bad
}'
