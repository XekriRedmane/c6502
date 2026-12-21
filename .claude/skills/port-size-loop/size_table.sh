#!/bin/bash
# Prints the size table of a game port. Each C unit gets a row with the
# code and data of the original's routines it translates, its own code
# and data, and the difference of the totals in percent. Each original
# program gets a subtotal row, and the last row totals all of them.
#
# Usage: size_table.sh MAP LISTDIR OBJDIR [ORIGPROF CPROF EXE]
#
#   MAP      the port's size map (examples/<game>/sizes.txt), whose lines are
#              program NAME BASE        a program, its listing NAME.lst and
#                                       binary NAME.bin, loaded at BASE (hex)
#              UNIT NAME FIRST [LAST]   the labels FIRST through LAST of
#                                       program NAME, in the listing's order,
#                                       are translated by UNIT, a C file
#              runs NAME LABEL[:N]...   the first N bytes of the data
#                                       lines under each LABEL of program
#                                       NAME, or all of them without N,
#                                       hold code that the program runs,
#                                       and count as code
#            A UNIT of "-" marks labels left untranslated. Their bytes are
#            listed in a row of their own and left out of the totals. "#"
#            starts a comment.
#   LISTDIR  the directory with each program's dasm listing and binary
#   OBJDIR   the directory with each unit's -c -O object, UNIT with .o for .c
#   ORIGPROF the original's profile, and CPROF the C program's, as
#            `c6502cpp game-run ultima1 SCRIPT --profile` writes them, with
#            the lines of several runs in one file
#   EXE      the C program's link of the objects in OBJDIR
#
# With the profiles, the table also has each unit's cycles in the
# original and in the C program, and their difference in percent. The
# original's cycles at an address go to the label at or below it, in the
# program that the profile's file name names in lowercase without dots
# (MAKE.INDATA is makeindata). The C program's go to the function whose
# bytes hold the address, in the profile's output section, and the
# function's unit is the object that defines it, named after its source
# in MAP's directory, a .c or .asm file. The cycles of the runtime's
# helpers are on the profile's lines of the calls that ran them
# (cpp/src/sim/game_run.h), so they go to the calling function's unit,
# since the original has no helpers. Rows after the total give the
# cycles of the units that no line of MAP names, of the Monitor and MLI
# hooks, of the addresses in no unit's label or function, and of all
# the runs, those of the original's labels left untranslated included.
# The last rows break down the runtime's helpers' cycles, which the rows
# above already count, by helper.
#
# Any label of a listed program that no line covers is reported on
# stderr, with its bytes, and the script exits with status 1.

set -e
map=$1; listdir=$2; objdir=$3; origprof=${4:-}; cprof=${5:-}; exe=${6:-}
if [ -n "$origprof" ] && [ -z "$exe" ]; then
    echo "size_table.sh: ORIGPROF, CPROF, and EXE go together" >&2
    exit 2
fi
here=$(cd "$(dirname "$0")" && pwd)
nm=${C6502:-$(cd "$here/../../.." && pwd)/cpp/build/bin/c6502cpp}
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

# $tmp/orig gets a line "program label code data $address" for each label.
grep -E '^[[:space:]]*program[[:space:]]' "$map" | while read -r _ prog base; do
    size=$(stat -c %s "$listdir/$prog.bin")
    end=$(printf "0x%X" $((0x${base#0x} + size)))
    runs=$(sed 's/#.*//' "$map" | awk -v p="$prog" '$1 == "runs" && $2 == p { for (i = 3; i <= NF; i++) printf("%s ", $i) }')
    awk -v end="$end" -v runs="$runs" -f "$here/orig_sizes.awk" "$listdir/$prog.lst" |
        awk -v p="$prog" '$1 != "TOTAL" { print p, $1, $3, $4, $2 }'
done > "$tmp/orig"

# $tmp/c gets a line "unit code data" for each C unit. __zp_init is left
# out, because the linker writes one __zp_init for the whole program.
grep -vE '^[[:space:]]*(#|program[[:space:]]|runs[[:space:]]|$)' "$map" | awk '{ print $1 }' | sort -u |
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

# $tmp/csym gets a line "section start size unit name" for each function of
# EXE. A local function's unit is the object whose STT_FILE symbol comes
# before it, and a global's is the object that defines it, since the
# link puts the globals after every object's locals.
: > "$tmp/csym"
if [ -n "$exe" ]; then
    srcdir=$(dirname "$map")
    for obj in "$objdir"/*.o; do
        u=$(basename "${obj%.o}")
        if [ -f "$srcdir/$u.asm" ]; then u=$u.asm; else u=$u.c; fi
        "$nm" nm "$obj" | tr -d '\r' | awk -v u="$u" 'NF == 3 && $2 == "T" { print $3, u }'
    done > "$tmp/glob"
    "$nm" objdump -t "$exe" | tr -d '\r' | awk -v globfile="$tmp/glob" '
        BEGIN {
            while ((getline l < globfile) > 0) { split(l, f, " "); glob[f[1]] = f[2]; units[f[2]] = 1 }
        }
        $3 == "f" { unit = $6; sub(/\.o$/, "", unit); next }
        $3 == "F" {
            if ($4 == ".rest") u = "runtime"
            else if ($2 == "g") u = ($6 in glob) ? glob[$6] : "?"
            else u = (unit ".c" in units) ? unit ".c" : unit ".asm"
            print $4, strtonum("0x" $1), strtonum("0x" $5), u, $6
        }' > "$tmp/csym"
fi

awk -v mapfile="$map" -v origfile="$tmp/orig" -v cfile="$tmp/c" -v csymfile="$tmp/csym" \
    -v origprof="$origprof" -v cprof="$cprof" '
function pct(oc, od, cc, cd) {
    if (oc + od == 0) return "n/a"
    return sprintf("%+.1f%%", 100.0 * (cc + cd - oc - od) / (oc + od))
}
# The cycle columns of a row, or nothing without the profiles.
function cyc(o, c) {
    if (!cycles) return ""
    return sprintf(" %d | %d | %s |", o, c, o == 0 ? "n/a" : sprintf("%+.1f%%", 100.0 * (c - o) / o))
}
BEGIN {
    cycles = origprof != ""
    while ((getline l < origfile) > 0) {
        split(l, f, " ")
        n[f[1]]++; lab[f[1], n[f[1]]] = f[2]; oc[f[1], f[2]] = f[3]; od[f[1], f[2]] = f[4]
        idx[f[1], f[2]] = n[f[1]]
        at[f[1], n[f[1]]] = (f[5] ~ /^\$[0-9A-Fa-f]+$/) ? strtonum("0x" substr(f[5], 2)) : -1
    }
    while ((getline l < cfile) > 0) { split(l, f, " "); cc[f[1]] = f[2]; cd[f[1]] = f[3] }
    while ((getline l < mapfile) > 0) {
        sub(/#.*/, "", l)
        m = split(l, f, " ")
        if (m == 0) continue
        if (f[1] == "program") { progs[++np] = f[2]; continue }
        if (f[1] == "runs") {
            for (i = 3; i <= m; i++) {
                L = f[i]; sub(/:.*/, "", L)
                if (!((f[2], L) in idx)) { printf("%s: no label %s in %s\n", mapfile, L, f[2]) > "/dev/stderr"; bad = 1 }
            }
            continue
        }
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
    if (cycles) {
        while ((getline l < origprof) > 0) {
            split(l, f, " ")
            w = f[1]; a = f[2] + 0; c = f[3] + 0
            if (w == "ROM" || w == "MLI") { ohook += c; continue }
            p = tolower(w); gsub(/\./, "", p)
            best = 0
            for (i = 1; i <= n[p]; i++) {
                if (at[p, i] >= 0 && at[p, i] <= a && (best == 0 || at[p, i] >= at[p, best])) best = i
            }
            if (best == 0 || !((p, lab[p, best]) in owner)) { ostray += c; continue }
            ocyc[p, owner[p, lab[p, best]]] += c
        }
        while ((getline l < csymfile) > 0) {
            split(l, f, " ")
            k = ++ns[f[1]]; ss[f[1], k] = f[2]; sz[f[1], k] = f[3]; su[f[1], k] = f[4]; sn[f[1], k] = f[5]
        }
        while ((getline l < cprof) > 0) {
            m = split(l, f, " ")
            w = f[1]; a = f[2] + 0; c = f[3] + 0
            # A line of five fields gives the cycles of a helper at
            # address f[5] of section f[4], for the call at f[2] of f[1].
            if (m >= 5) {
                h = "?"
                for (i = 1; i <= ns[f[4]]; i++) if (ss[f[4], i] <= f[5] + 0 && f[5] + 0 < ss[f[4], i] + sz[f[4], i]) { h = sn[f[4], i]; break }
                hcyc[h] += c; thcyc += c
            }
            if (w == "ROM" || w == "MLI") { chook += c; continue }
            u = ""
            for (i = 1; i <= ns[w]; i++) if (ss[w, i] <= a && a < ss[w, i] + sz[w, i]) { u = su[w, i]; break }
            if (u == "runtime") crt += c
            else if (u == "" || u == "?") cstray += c
            else ccyc[u] += c
        }
    }
    head = "| File | Original code | Original data | C code | C data | Difference |"
    rule = "|---|---:|---:|---:|---:|---:|"
    if (cycles) { head = head " Original cycles | C cycles | Cycles difference |"; rule = rule "---:|---:|---:|" }
    print head
    print rule
    for (k = 1; k <= np; k++) {
        p = progs[k]
        for (i = 1; i <= n[p]; i++) {
            L = lab[p, i]
            if (!((p, L) in owner) && oc[p, L] + od[p, L] > 0) {
                printf("%s: label %s (%d code, %d data) is in no unit\n", p, L, oc[p, L], od[p, L]) > "/dev/stderr"
                bad = 1
            }
        }
        poc = pod = pcc = pcd = pocy = pccy = 0
        for (j = 1; j <= nu[p]; j++) {
            u = units[p, j]
            if (u == "-") continue
            if (cc[u] == "missing") { printf("%s: no object\n", u) > "/dev/stderr"; bad = 1; continue }
            printf("| `%s` | %d | %d | %d | %d | %s |%s\n", u, uoc[p, u], uod[p, u], cc[u], cd[u], pct(uoc[p, u], uod[p, u], cc[u], cd[u]), cyc(ocyc[p, u], ccyc[u]))
            poc += uoc[p, u]; pod += uod[p, u]; pcc += cc[u]; pcd += cd[u]
            pocy += ocyc[p, u]; pccy += ccyc[u]; shown[u] = 1
        }
        cs = cycles ? sprintf(" *%d* | *%d* | *%s* |", pocy, pccy, pocy == 0 ? "n/a" : sprintf("%+.1f%%", 100.0 * (pccy - pocy) / pocy)) : ""
        printf("| *%s* | *%d* | *%d* | *%d* | *%d* | *%s* |%s\n", p, poc, pod, pcc, pcd, pct(poc, pod, pcc, pcd), cs)
        if ((p, "-") in seen)
            printf("| *%s, not translated* | *%d* | *%d* | | | |%s\n", p, uoc[p, "-"], uod[p, "-"], cycles ? sprintf(" *%d* | | |", ocyc[p, "-"]) : "")
        toc += poc; tod += pod; tcc += pcc; tcd += pcd; tocy += pocy; tccy += pccy; ountr += ocyc[p, "-"]
    }
    cs = cycles ? sprintf(" **%d** | **%d** | **%s** |", tocy, tccy, tocy == 0 ? "n/a" : sprintf("%+.1f%%", 100.0 * (tccy - tocy) / tocy)) : ""
    printf("| **Total** | **%d** | **%d** | **%d** | **%d** | **%s** |%s\n", toc, tod, tcc, tcd, pct(toc, tod, tcc, tcd), cs)
    if (cycles) {
        for (u in ccyc) {
            if (!(u in shown)) printf("| `%s`, in no program | | | | | | | %d | |\n", u, ccyc[u])
        }
        # crt holds the cycles of helpers that ran while no call into them
        # from outside was open, which game-run never writes for the C
        # program, so the row is left out when it's zero.
        if (crt) printf("| *The runtime'"'"'s helpers, called from no unit* | | | | | | | %d | |\n", crt)
        printf("| *The Monitor and MLI hooks* | | | | | |%s\n", cyc(ohook, chook))
        printf("| *In no unit* | | | | | | %d | %d | |\n", ostray, cstray)
        for (u in ccyc) if (!(u in shown)) tccy += ccyc[u]
        printf("| *All of the runs* | | | | | |%s\n", cyc(tocy + ountr + ohook + ostray, tccy + crt + chook + cstray))
        printf("| *The runtime'"'"'s helpers, counted in the rows above* | | | | | | | %d | |\n", thcyc)
        PROCINFO["sorted_in"] = "@val_num_desc"
        for (h in hcyc) printf("| `%s` | | | | | | | %d | |\n", h, hcyc[h])
    }
    exit bad
}'
