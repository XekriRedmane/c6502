# What the port size table counts that the link removes

- The size table of a port (`.claude/skills/port-size-loop/size_table.sh`) sums each unit's `-c -O` object, before the link. The linker's `link_layout.fall_through` puts a function that ends with `JMP g` right before `g` when both are in one output section and nothing else falls into `g`, and drops the `JMP`. So every such tail `JMP` counts 3 bytes in the table and none in the linked program. Round 3 of the Ultima I loop ranked these at 117 bytes (rank 5). On 6 Dec 2026 the eleven linked Ultima I programs held no `JMP` to the next instruction, and every tail `JMP` left went to another output section, which the linker scripts place, or to a function that another caller already falls into.
- To check a pattern against the linked program, link each Ultima I program as examples/ultima1/README.md's "Building" does and read `c6502cpp objdump -d` of the ELF. C:/w/u1loop/fj/measure.sh, linked.py, and tails.py did that on 6 Dec 2026.
- The emitter's `apply_y_peephole` drops an `LDY #k` from the text when Y holds `k` already, by its own count from the last label, `JSR`, or `TAY`. A pass that reads the flags an `LDY #k` sets has to know that the emitter writes it, as `short_jumps` does by following Y the same way.

Related: [[codebase/game-machines]], [[codebase/golden-and-frozen-checks]], [[plans/ultima1-port]]
