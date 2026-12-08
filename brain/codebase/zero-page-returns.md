# Returning a value in zero page

- `return_pointers_in_zero_page` returns a pointer in the zero-page slot `F@ret` for a `static` function whose address isn't taken, and `ret_slot_coalescing` lets a caller read `F@ret` in place. Robert approved the compiler choosing a zero-page return on its own on 8 Dec 2026, provided it proves that the slot overlaps no other use.
- Extending this to a function with external linkage was built and measured on 8 Dec 2026, on the branch t3/extern-zero-page-returns-experiment (commit 38538727). Each unit has to make the choice from the declaration alone, as `choose_nz_returns` does, so every such callee pays 2 to 4 bytes for the stores into `F@ret`, and a caller that can't read the slot in place copies it out. Golden grew by 419 bytes (8 files smaller, 45 larger), and Ultima I grew by 3 bytes. At the `hit_flash` call in Ultima I the caller copied 8 bytes, because `draw_map` is extern.
- The designs left to try are a callee that returns in A and X and in `F@ret` at once, an attribute on the declaration, which Robert hasn't approved, and stores into `F@ret` marked removable, which the linker deletes when no unit reads the slot. The last of these costs nothing when no unit reads the slot and could build on the byte deletion that relaxation already does.
- At the `window_row` and `hgr1_row` calls the caller changes the high byte of the result before using it, so reading `F@ret` in place saves nothing there.

Related: [[codebase/placement-of-statics]], [[codebase/size-table-and-link]], [[plans/ultima1-port]]
