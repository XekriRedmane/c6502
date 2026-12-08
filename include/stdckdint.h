/* stdckdint.h — C23's checked integer arithmetic for c6502 (C23 §7.20).
 *
 * `ckd_add(result, a, b)`, `ckd_sub(result, a, b)`, and
 * `ckd_mul(result, a, b)` compute `a + b`, `a - b`, and `a * b` as
 * mathematical integers, store the result at `*result` wrapped to the
 * type `*result` has, and return a `bool` that is true when that type
 * can't hold the exact result. The three types needn't be the same, and
 * no operand is promoted or converted before the operation.
 *
 * Each type is an integer type other than plain `char`, `bool`, and a
 * bit-precise type, and the compiler rejects those. C23 also rules out
 * an enumerated type, and c6502 takes one as its underlying integer
 * type, since the type checker doesn't keep the two apart.
 * docs/language.md describes the code each call compiles to.
 */
#ifndef _STDCKDINT_H
#define _STDCKDINT_H

#define __STDC_VERSION_STDCKDINT_H__ 202311L

#define ckd_add(result, a, b) __c6502_ckd_add((result), (a), (b))
#define ckd_sub(result, a, b) __c6502_ckd_sub((result), (a), (b))
#define ckd_mul(result, a, b) __c6502_ckd_mul((result), (a), (b))

#endif /* _STDCKDINT_H */
