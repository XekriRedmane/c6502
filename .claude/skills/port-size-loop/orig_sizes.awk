# Splits a dasm listing (-l) into code and data bytes for each global
# label. HEX, DC, DS, DV, BYTE, WORD, and ALIGN lines count as data, and
# every other line that emits bytes counts as code. A line's size is the
# difference between its address and the next line's, except before an
# ORG, RORG, or SEG line, where it's the number of bytes the listing
# shows, or the distance to the ORG's address when the listing cuts them
# off.
#
# Usage: awk -v end=0xADDR [-v runs="LABEL[:N] ..."] -f orig_sizes.awk NAME.lst
# where end is the address just past the binary, for when the listing
# cuts off the bytes of its last line, and runs lists the labels whose
# data lines hold code that the program runs, such as a HEX block that
# it copies elsewhere and jumps to. The first N bytes of a label's data
# lines count as code, or all of them without N.
# Prints "LABEL ADDR CODE DATA" for each global label, in listing order,
# and "TOTAL - CODE DATA" last. Bytes before the first label go to "-".

function is_data(m) { return m ~ /^(HEX|DC|DC\.B|DC\.W|DS|DS\.B|DS\.W|BYTE|\.BYTE|WORD|\.WORD|DV|ALIGN)$/ }
function is_transition(m) { return m ~ /^(ORG|RORG|REND|SEG|SEG\.U)$/ }
function is_nobytes(m) { return m ~ /^(EQU|=|SET|EQM|PROCESSOR|SUBROUTINE|ECHO|INCLUDE|LIST|ERR|IF|ELSE|ENDIF|EIF|IFCONST|IFNCONST|REPEAT|REPEND|END)$/ }
function is_mnemonic(t) {
    t = toupper(t)
    return t ~ /^(ADC|AND|ASL|BCC|BCS|BEQ|BIT|BMI|BNE|BPL|BRK|BVC|BVS|CLC|CLD|CLI|CLV|CMP|CPX|CPY|DEC|DEX|DEY|EOR|INC|INX|INY|JMP|JSR|LDA|LDX|LDY|LSR|NOP|ORA|PHA|PHP|PLA|PLP|ROL|ROR|RTI|RTS|SBC|SEC|SED|SEI|STA|STX|STY|TAX|TAY|TSX|TXA|TXS|TYA|BRA|PHX|PHY|PLX|PLY|STZ|TRB|TSB)(\.[BWZ])?$/ || is_data(t) || is_transition(t) || is_nobytes(t)
}
{
    if (!match($0, /^ *[0-9]+ +[0-9a-fU]+/)) next
    split(substr($0, 1, RLENGTH), pre, " ")
    a = pre[2]
    rest = substr($0, RLENGTH + 1)
    sub(/^ \?\?\?\?/, "", rest)
    c = index(rest, ";"); if (c) rest = substr(rest, 1, c - 1)
    # The listing's cut-off mark can run into the label after it.
    sub(/^[ \t]*([0-9a-f][0-9a-f] )*[0-9a-f][0-9a-f]\*/, "& ", rest)
    nt = split(rest, tok, /[ \t]+/)
    nb = 0; trunc = 0; i = 1
    while (i <= nt && tok[i] == "") i++
    while (i <= nt && tok[i] ~ /^[0-9a-f][0-9a-f]\*?$/) { nb++; if (tok[i] ~ /\*/) trunc = 1; i++ }
    lab = ""; mn = ""
    if (i <= nt && !is_mnemonic(tok[i])) { lab = tok[i]; i++ }
    if (i <= nt) mn = toupper(tok[i])
    n++
    addr[n] = (a ~ /^[0-9a-f]+$/) ? strtonum("0x" a) : -1
    bytes[n] = (is_nobytes(mn) || is_transition(mn)) ? 0 : nb
    tr[n] = trunc; mnem[n] = mn; label[n] = lab
}
END {
    nr = split(runs, r, " ")
    for (j = 1; j <= nr; j++) {
        if (split(r[j], rn, ":") == 2) ran[rn[1]] = rn[2] + 0
        else ran[r[j]] = -1
    }
    cur = "-"; order[++no] = "-"; laddr["-"] = "-"
    for (k = 1; k <= n; k++) {
        # A label on a SUBROUTINE line names the code after it, and a
        # label on an EQU or "=" line names a value.
        if (label[k] != "" && label[k] !~ /^\./ && !is_transition(mnem[k]) && (mnem[k] == "SUBROUTINE" || !is_nobytes(mnem[k]))) {
            cur = label[k]
            if (!(cur in laddr)) { order[++no] = cur; laddr[cur] = sprintf("$%04X", addr[k]) }
        }
        if (bytes[k] == 0) continue
        sz = bytes[k]
        # A "label = *" line shows the address of the line before it.
        x = k + 1
        while (x <= n && mnem[x] ~ /^(EQU|=|SET)$/) x++
        # A REND line shows the relocated address after the block.
        if (x <= n && (!is_transition(mnem[x]) || mnem[x] == "REND") && addr[x] >= 0 && addr[k] >= 0)
            sz = addr[x] - addr[k]
        else if (tr[k] && x <= n && mnem[x] == "ORG" && addr[x] >= addr[k] + bytes[k])
            sz = addr[x] - addr[k]
        else if (tr[k] && x > n && end != "")
            sz = strtonum(end) - addr[k]
        else if (tr[k]) printf("warning: a truncated line at $%04X comes before a %s\n", addr[k], mnem[x]) > "/dev/stderr"
        run = 0
        if (is_data(mnem[k]) && (cur in ran)) {
            run = ran[cur] < 0 ? sz : ran[cur] - ranseen[cur]
            if (run > sz) run = sz
            if (run < 0) run = 0
            ranseen[cur] += sz
        }
        if (is_data(mnem[k])) { data[cur] += sz - run; td += sz - run; code[cur] += run; tc += run }
        else { code[cur] += sz; tc += sz }
    }
    for (j = 1; j <= no; j++) {
        l = order[j]
        if (code[l] + data[l] > 0) printf("%s %s %d %d\n", l, laddr[l], code[l], data[l])
    }
    printf("TOTAL - %d %d\n", tc, td)
}
