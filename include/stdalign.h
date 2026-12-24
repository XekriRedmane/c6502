/* stdalign.h — C23's alignment header for c6502 (C23 §7.15).
 *
 * `alignas` and `alignof` are keywords in C23 (§6.4.1), so this
 * header defines nothing. C11's version defined them as macros for
 * `_Alignas` and `_Alignof`, along with `__alignas_is_defined` and
 * `__alignof_is_defined`, and C23 removes all four. The header is
 * kept so that a program written for C11 still compiles.
 *
 * Every type c6502 has is aligned to 1 byte, and so is
 * `max_align_t`. An alignment above 1 can be given to an object with
 * static storage duration, or to a struct or union member
 * (docs/language.md).
 */
#ifndef _STDALIGN_H
#define _STDALIGN_H

#endif /* _STDALIGN_H */
