# Strings after the JSR without the attribute

`choose_inline_strings` in
[cpp/src/passes/inline_string_choice.h](../../cpp/src/passes/inline_string_choice.h)
gives a `static` function the convention of
`[[c6502::inline_string]]` without the attribute: each call writes the
string literal argument after its `JSR`, and the function reads it
through its return address and returns past it
([attributes.md](../attributes.md#inline_string)). It runs once on the
type-checked program, before translation to TAC, and only under `-O`.

## Example

```c
unsigned char out[8];
static void show(const char *s) { out[0] = s[0]; out[1] = s[1]; }
int main(void) {
    show("M0"); show("M1"); show("M2"); show("M3"); show("M4");
    show("M5"); show("M6"); show("M7"); show("M8"); show("M9");
    show("M10"); show("M11"); show("M12"); show("M13"); show("M14");
    show("M15"); show("M16"); show("M17"); show("M18"); show("M19");
    return out[1];
}
```

### Before

```
show:
   STA   __local_show__s
   STX   __local_show__0
   LDY   #$00
   LDA   (__local_show__s),Y
   STA   out
   INY
   LDA   (__local_show__s),Y
   STA   out+1
   RTS
main:
   LDX   #>str@0
   LDA   #<str@0
   JSR   show
   LDX   #>str@1
   LDA   #<str@1
   JSR   show
   ...
```

### After

```
show:
   JSR   inline_str_arg
   STA   __local_show__s
   STX   __local_show__0
   LDY   #$00
   LDA   (__local_show__s),Y
   STA   out
   INY
   LDA   (__local_show__s),Y
   STA   out+1
   JSR   inline_str_ret
   RTS
main:
   JSR   show
   DC.B  $4D, $30, $00
   JSR   show
   DC.B  $4D, $31, $00
   ...
```

The unit's code and strings go from 234 bytes (18 of `show`, 146 of
`main`, and 70 of strings) to 160 (24 of `show` and 136 of `main` with
the strings in it). The program also links in the two helpers, 55
bytes, once.

## Which functions it chooses

A function is chosen when all of these hold.

- It's `static` and defined in the unit, so every call of it is in the
  unit. A function with external linkage gets the convention only from
  the attribute, since a unit that calls it holds only its
  declaration.
- It isn't `main`, and none of its parameters has the attribute
  already.
- It has a parameter of a pointer to `const char`, `const signed char`,
  or `const unsigned char` with no other attribute, the first such one.
- Every call passes a string literal there with no NUL before its end.
- Its name is used nowhere but as the callee of a call, so its address
  isn't taken.
- It saves bytes, by the estimate below.

## The estimate

Each call saves 4 bytes, the two loads of the literal's address into A
and X. The function spends 3 bytes on the call of `inline_str_arg` and
3 on a call of `inline_str_ret` before each return, counting the fall
off its end. A function is chosen when its calls save more than it
spends. The helpers are in the program already when a function the
unit defines with the attribute calls one, because it reads its
string or returns other than by passing the string on. Otherwise they
may be in the program for the chosen functions alone, so the chosen
functions together have to save more than the helpers' 55 bytes too,
or none is chosen. A call of a function declared with the attribute,
or of a routine at a fixed address that has it, calls neither helper,
and neither does a function that only passes its string on, so none
of those counts.

A function with the attribute calls `inline_str_ret` at each return
that control can reach and that doesn't pass the string on, and at the
end of its body when control can reach that. To find those,
`choose_inline_strings` follows which statements control can reach in
each such function. Control doesn't come back from a call that passes
the string on, and doesn't go past a `return`, a `break`, a
`continue`, or a `goto`, so the statements after any of them are
reached again only at a label, a `case`, or a `default`. A loop whose
condition is absent, as in `for (;;)`, or a nonzero constant ends
only through a `break`. A `switch` with a `default` ends only through
a `break` or by running off the end of its body, and one without a
`default` can also end when no case matches. So a function whose body
is a `for (;;)` that it leaves only by `g(s); return;` calls neither
helper, and when no other function of the unit calls one, the chosen
functions have to save more than the helpers' bytes.

This reachability test can be wrong both ways. It reads no condition
but a loop's, so an `if (1)` with no `else`, or a `switch` with no
`default` whose cases cover every value, counts as able to complete.
The end of a body `{ if (1) { g(s); return; } }` then counts as
reachable, so the function counts as calling `inline_str_ret`
although `-O` gives it none, and `choose_inline_strings` may give the
convention to functions that together save less than the helpers' 55
bytes. The reachability test also skips every statement after a path
ends, up to the next label, `case`, or `default` at the same level, so
a label inside a block after a `return`, reached by a `goto`, is
skipped with its block, and so is the return or the end of the body
after it. A function like that calls `inline_str_ret` without being
counted, and the chosen functions then have to save more than 55
bytes, although the helpers are in the program already.

The estimate is too low in three places. A call whose argument would
be in zero-page bytes saves 8, a function that never reads the string
doesn't call `inline_str_arg`, and a function is charged for every
`return` in its body, reachable or not, and for the fall off its end
whenever its last statement isn't a `return`, even when a loop it
never leaves makes the end unreachable. The estimate is 1 byte too high
at a call that would otherwise end its function as a `JMP`, since that
call becomes a `JSR` and an `RTS`.

Each call takes about 100 more cycles than it did, and 12 more for each
byte of its string, since `inline_str_ret` reads the string again to
find its end ([attributes.md](../attributes.md#inline_string),
"Cost"). The choice weighs only bytes.

## What it can't choose

A chosen function that `-O` can't give `zp_abi`, because it's
recursive, calls through a pointer, or calls a soft-stack function
without a private pool, keeps the soft stack, and its calls pass the
literal's address in its frame as for any pointer. The attribute makes
that case an error, since it states the convention. The choice marks
the parameter with its own marker (`inline_string::kInferredMarker`)
so that ABI selection treats the two cases differently.

The TAC optimizer's inliner leaves a chosen function alone, as it does
one with the attribute, since its calls pass the literal's array where
the body reads a pointer.
