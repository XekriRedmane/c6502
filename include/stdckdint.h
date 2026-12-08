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
 * an enumerated type, which c6502 can't tell from its underlying
 * integer type, so it takes one as that type.
 *
 * When `*result`'s type holds every value of both operands, an add or a
 * subtract is the 6502's own chain of ADC or SBC, and the result is its
 * carry for an unsigned type and its overflow flag for a signed one.
 * An operand counts as fitting when its type does, or when it's a
 * constant, a comparison, or a sum or difference of such that the type
 * holds, so `ckd_add(&r8, x8, 9 + (x8 >= 10))` is one byte's chain.
 * Any other call computes the result in a type wide enough to hold it
 * exactly and compares it with the limits of `*result`'s type.
 */
#ifndef _STDCKDINT_H
#define _STDCKDINT_H

#define __STDC_VERSION_STDCKDINT_H__ 202311L

#define ckd_add(result, a, b) __c6502_ckd_add((result), (a), (b))
#define ckd_sub(result, a, b) __c6502_ckd_sub((result), (a), (b))
#define ckd_mul(result, a, b) __c6502_ckd_mul((result), (a), (b))

#endif /* _STDCKDINT_H */
