# N and Z at a byte function's return

[cpp/src/passes/nz_return.h](../../cpp/src/passes/nz_return.h) lets a
caller branch on a function's one-byte result straight after the
`JSR`. Without it, the caller tests the byte in A with `ORA #$00`, or
`CMP #$00`, because the flags at a callee's `RTS` depend on the
callee's last instruction. Under `-O`, a zp_abi function that returns
a one-byte integer in A promises instead that N and Z match A at its
return, and the test goes. It saves 2 bytes and 2 cycles at each test,
and costs the function a 1-byte, 2-cycle `TAX` at each return that
doesn't already leave the flags so. A function that returns its
parameter unchanged, as `unsigned char f(unsigned char c) { return
c; }` does with `c` arriving in A, needs the `TAX`, since nothing in
its body sets the flags.

The promise has three parts.

- `choose_nz_returns`, in `optimized_front` after the carry-return
  choices, picks the functions. A function with external linkage
  makes the promise whenever it's zp_abi in the unit, returns a
  one-byte integer, returns nothing in the carry flag, has no fixed
  address, isn't `main` or `noreturn`, and has a declaration that
  names no register and no zero-page address for a parameter. A
  declaration that names one is how a routine written in assembly is
  declared, as Ultima I's `prodos_mli` is, and the routine's code sets
  the flags as it does. Every unit sees the same declaration, so a
  unit that only calls the function makes the same choice as the
  defining unit, and the link metadata marks the function `nz=true`
  on its `def` and `ext` lines, which `linker.merge` checks.
  A `static` function's calls are all in its unit, so it makes the
  promise only when a call's result goes to a conditional jump or is
  returned.
- `apply_nz_returns` runs after
  [store X or Y directly](via_a_store_fold.md) and before the
  expansion of long branches, once every pass that reads the
  liveness of the flags has run. It walks each promised function
  forward, through labels and branches, and puts a `TAX` before each
  return that doesn't follow an instruction setting N and Z from A.
  A load into A, an `ADC`, `SBC`, `AND`, `ORA`, `EOR`, or shift of A,
  `PLA`, `TXA`, `TYA`, `TAX`, `TAY`, and `CMP #0` set them so, and a
  store leaves them unless an `LDY #off` sets up its operand. A call
  sets them so when the callee keeps the promise, which for a function
  of the unit is what the same walk finds. A tail call of a function
  that doesn't keep it becomes `JSR f; TAX; RTS`. X holds nothing at
  the return of a function whose result is one byte, so the `TAX` is
  free to change it. A call or a jump to a `noreturn` function ends
  the path, since nothing returns from it.
- `apply_tests_after_nz_calls`, right after `apply_nz_returns`, runs
  the rule of [redundant compare](redundant_compare.md) that drops a
  test of a register whose flags are already set, with a call of a
  promised function counting as setting N and Z from A
  (`AsmContext::nz_returns`). It runs this late because passes before
  it, such as [loop counter in X](loop_counter_to_x.md), put an `LDX`
  right after a call to restore a counter, which sets N and Z from X,
  and they take the flags to be dead after a call. The test stays
  where such an instruction comes between.

`check_nz_returns` runs the same walk at the end of
`optimized_region`, after [outlined runs](outline_runs.md), and
throws an `InternalError` naming any promised function with a return
that doesn't leave N and Z from A, since its callers would branch on
the wrong value.

## Example

```c
[[c6502::zp_abi, c6502::address(0xFD0C)]] unsigned char rdkey(void);
void beep(void);
unsigned char last;

unsigned char key(void) {
    unsigned char k = rdkey();
    last = k;
    return k & 0x7F;
}

unsigned char menu(void) {
    unsigned char k = key();
    if (k)
        return k;
    beep();
    return rdkey();
}
```

The "Before" listing is the same compile with `choose_nz_returns`
choosing nothing.

### Before

```
key:
   JSR   rdkey
   STA   last
   AND   #$7F
   RTS

menu:
   JSR   key
   ORA   #$00
   BEQ   .if_end@0
   RTS
.if_end@0:
   JSR   beep
   JMP   rdkey
```

### After

```
key:
   JSR   rdkey
   STA   last
   AND   #$7F
   RTS

menu:
   JSR   key
   BEQ   .if_end@0
   RTS
.if_end@0:
   JSR   beep
   JSR   rdkey
   TAX
   RTS
```

`key` ends with `AND #$7F`, which sets N and Z from A, so it needs
nothing, and `menu` drops its `ORA #$00`. `menu` makes the promise
too, and its tail call of `rdkey`, a routine at a fixed address,
gives no flags it can pass on, so the tail call becomes a call
followed by `TAX`. The 2 bytes saved and the 2 spent come out even
here. In Ultima I, 61 of the 63 tests right after a call go, and the
program's code is 160 bytes smaller. The two left follow calls of
`prodos_mli`, a routine written in assembly whose declaration names
its registers.

## What it leaves alone

- A function that returns in the carry flag, a routine at a fixed
  address, which sets the flags as its own code does, a function whose
  declaration names a register or a zero-page address for a
  parameter, a soft-stack function, and `main`.
- A routine written in assembly and declared like a C function, with
  no register named, is taken to make the promise like one, so it has
  to end by loading or computing its result in A, or with `TAX`. The
  linker can check the promise only against a unit compiled from C,
  whose link metadata records it.
- A result of 2 bytes or more, and a struct or union of one byte.
- Without `-O`, nothing changes, since no function is zp_abi there
  except a routine at a fixed address.

## Related

- [Carry-flag return choice](carry_return_choice.md), the other
  promise about the flags at a return.
- [Redundant compare](redundant_compare.md), which drops the caller's
  test.
- [calling_conventions.md](../calling_conventions.md), "Return values".
