# Checking an expression twice in the type checker

- The type checker stamps the program in place, and checking an expression a second time doesn't give the first result. The first check wraps an array operand in the `AddressOf` that stands for its decay (`decay_if_array`), and a second check reads that node as a real `&`, so the operand's type becomes a pointer to the whole array.
- `check_address_of` checked the operand of `&*e` and, when it wasn't a pointer, fell through to check all of `*e` again. `int a[2][3]; int *q = &*a[1];` was rejected as converting `int (*)[3]` to `int *` until 0161dc9e on 26 Nov 2026. A path that falls through to a general check after a partial one is the shape to look for.

Related: [[principles/prove-it-works]]
