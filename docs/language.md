# The C that c6502 compiles

c6502 compiles most of C99 and a good part of C23. This document says
what each feature does in c6502, where its behavior is c6502's own
choice or differs from a compiler for a larger machine. The sizes of
the types, and what they cost on the 6502, are in the README's "C on
the 6502". What c6502 doesn't compile yet is listed in
[TODO.md](../TODO.md), under "What c6502 doesn't support yet".

## C99

Every integer type compiles, and so do `float` and `double` as types,
pointers, arrays, structs and unions (passed and returned by value),
enums, typedefs, `switch`, `goto`, function pointers, compound
literals, `static` and `extern` across source files, `const`, and
`volatile`. Plain `char` is unsigned. A scalar's initializer may be in
braces, as in `int x = {5};`.

A static object's initializer may convert the address of an object or
a function to an integer of 16 bits, which holds the whole address,
or of 8 bits, which holds its low byte, as in `unsigned char lo =
(unsigned char)&x;`. The integer may be an element, a member of a
struct or union, or a `_BitInt(16)` or `_BitInt(8)`. Only the linker
knows the address, so a
conversion of an address to any other integer or floating type there
is an error.

## Attributes

C23's attribute syntax, `[[...]]`, is accepted, with the standard
attributes and c6502's own, which carry the prefix `c6502::`. c6502's
attributes put objects and parameters in zero page, bind names to the
addresses of ROM routines and I/O registers, pass parameters in
registers, place a string literal argument in the bytes after the
`JSR`, return a `bool` in the carry flag, place code in sections, and
unroll loops. [attributes.md](attributes.md) describes each one.

## `bool`, `true`, and `false`

These are keywords, as in C23. `true` and `false` are constants of
type `bool`, so `sizeof(true)` is 1, and they work in constant
expressions and in `#if`, where `true` is 1 and `false` is 0.
`<stdbool.h>` is C23's, which defines only
`__bool_true_false_are_defined`. The older spelling `_Bool` still
compiles, with a warning at each use, since C23 makes it obsolescent.
A program that names something `bool`, `true`, or `false`, as C99
allowed, doesn't compile.

## `nullptr`

C23's `nullptr` is a keyword, a null pointer constant of type
`nullptr_t`, which `<stddef.h>` declares. It converts to any pointer
type and to `bool`, and it compares equal to `0`, to `NULL`, and to
every null pointer. Converting it to an integer, or comparing it with
`<`, is an error, as C23 specifies.

## The empty initializer

C23's `= {}` works for every object that can be initialized, which
includes a scalar, an array, a struct, a union, a subobject in a
longer list (`{ {}, 1 }`), and a compound literal such as `(struct
s){}`. Every
byte of the object is zero, which in c6502 is also a null pointer and
`+0.0`, and that includes a union's bytes past its first member. A
static object initialized this way goes in `.bss`. An automatic one is
cleared by stores when it's under 9 bytes and by a loop otherwise. An
array of unknown size can't be initialized by `{}`, as C23 specifies.

## Braces in initializers

An initializer may leave out the braces of an inner array, struct, or
union (C23 §6.7.11p21). The inner object then takes as many items from
the list around it as it has elements or members, and the items after
those go to what follows it. So `int a[2][3] = {1, 2, 3, 4, 5, 6};` and
`struct {struct {int x, y;} p; int n;} v = {1, 2, 3};` initialize every
element and member. A string initializes a whole character array, and
an expression of struct or union type initializes a whole struct or
union of that type, as `q` does in `struct {struct p a; int n;} v = {q,
1};` when `q` is a `struct p`. In the initializer of a static object, an
expression of struct or union type has to be a `constexpr` object, a
`constexpr` compound literal, or a member of either.

## Designated initializers

Designators (C99 §6.7.8, C23 §6.7.11) work in every braced list, as in
`int a[8] = {[2] = 1, [5] = 4, 5};`, `struct p q = {.y = 2, .x = 1};`,
and `struct s v = {.pt[1].y = 7};`. An index is an integer constant
expression, so an enumeration constant or a `constexpr` object can
name it. An item without a designator initializes the subobject after
the one that the item before it initialized. The item after `.pt[1].y =
7` goes to the member of `pt[1]` after `y`, or to `pt[2]` when `y` is the
last member. An array of unknown size is as long as its largest index
plus one. A later initializer of a subobject replaces an earlier one,
and a designator that reaches inside a subaggregate replaces only the
part it names, even when a string or an expression of struct or union
type initialized the subaggregate. In `struct s v = {.t = x, .t.l =
41};`, every member of `v.t` but `l` has its value from `x`. When a
constant initializes a union in a static object, a later designator in
the same list can't replace part of a member other than the one the
constant sets, and the compiler reports an error for such a designator.
`union u x = {.l = 5};` initializes the member `l`, and the union's other
bytes are zero.

The compiler never evaluates an initializer that a later one replaces
entirely, and it rejects such an initializer when it assigns,
increments, decrements, or calls a function, since C leaves it
unspecified whether those side effects happen. An expression that later
initializers replace only parts of is evaluated once.

## Structs and unions inside others

The type of a member can define a struct or union, as in `struct a {
struct b {int x;} m; };`. C has no scope for members, so `struct b` is
in scope after `struct a` ends.

The type of a parameter can define a struct or union too. The tag is in
scope to the end of the parameter list, or to the end of the body when
the list belongs to a function definition. The first clause of a `for`
can also define a struct or union, as in `for (struct {int i; char *p;}
v = {0, s}; v.i < 9; v.i++)`, and its tag is in scope to the end of the
loop. As C23 §6.8.6 permits, the clause can declare typedef names,
functions, and `static` and `extern` objects too. C99 §6.8.5p3 permits
only automatic objects there.

An inner struct or union with neither a tag nor a member name is
anonymous (C11, C23 §6.7.3.2), and its members are used as members of
the type around it.

```c
struct value {
    uint8_t kind;
    union {
        uint16_t word;
        struct { uint8_t lo, hi; };
    };
};
struct value v = {.kind = 1, .word = 0x1234};   // v.lo is 0x34
```

A name can appear only once among a type's own members and those of the
anonymous ones inside it. C has no anonymous member of a type with a
tag, as in `struct { struct b; }`, so c6502 rejects one, although some
compilers accept it as an extension.

## Definitions repeated in one scope

A struct, union, or enum may be defined again in the scope that already
defines it when the two definitions are the same (C23 §6.7.3.4p1), so a
header doesn't have to guard its types against a second `#include`.

```c
struct point { int x, y; };
struct point { int x, y; } origin;   // the same type
```

The members of a struct or union must have the same names, types,
alignment specifiers, and order. The constants of an enum must have the
same names and values, in any order, and both definitions must give the
same underlying type or none.

## The same struct in two scopes

A definition in another scope makes another type. Two structs or two
unions from different scopes are compatible when they have the same tag
and members (C23 §6.2.7p1), so one can be used where the other is
required. The members are compared by the rules above for definitions
repeated in one scope, except that the types of two members only have to
be compatible. A function's declaration and its definition can therefore
each define the type of a parameter.

```c
int sum(struct pair {int a, b;} *p);
int sum(struct pair {int a, b;} *p) { return p->a + p->b; }
```

The two types are compatible only where both are complete. Two
definitions without a tag always make different, incompatible types,
except that an anonymous member is compared by its own members.

## Arrays of unknown size

An array of unknown size is compatible with an array of any size when
their element types are compatible (C23 §6.7.7.3p6), so a pointer to one
converts to a pointer to the other. When two declarations of an object
or a function differ in this way, the code after them uses the size that
either one gives. Arithmetic on a pointer to an array of unknown size is
an error, and so is a subscript of such a pointer, because both scale by
the size of the array.

```c
int cells[2][3] = {{1, 2, 3}, {4, 5, 6}};
extern int (*row)[];
int (*row)[3] = cells;
int second(int (*r)[]) { return (*r)[1]; }
int main(void) { return second(row + 1) + sizeof *row; }   // 5 + 6
```

## Binary constants and digit separators

C23's binary constants, such as `0b1010'0101`, and digit separators,
such as `1'000'000` and `0xFF'FF`, work in C and in `#if`. A binary
constant takes the types a hexadecimal one does, so
`0b1111'1111'1111'1111` is an `unsigned int`. A separator anywhere
but between two digits is an error that says where it is.

## Bit-precise integers

C23's `_BitInt(N)` and `unsigned _BitInt(N)` work for N up to
`BITINT_MAXWIDTH`, which is 64, with the `wb` and `uwb` constant
suffixes, in C and in `#if`. They aren't promoted, so `_BitInt(5) +
_BitInt(5)` is a `_BitInt(5)`, and arithmetic on them wraps at N bits.
c6502 wraps a signed one too, where C leaves overflow undefined. A
value takes ceil(N/8) bytes, so an `unsigned _BitInt(24)` is 3 bytes,
and adding, subtracting, comparing, and the bitwise operators work on
those 3 bytes directly. A multiply, divide, or shift by a variable of
a 3-, 5-, 6-, or 7-byte value uses the runtime's helper for the next
of 4 and 8 bytes.

## `<stdbit.h>`

C23's `<stdbit.h>` has all 14 of its operations, from
`stdc_leading_zeros` to `stdc_bit_ceil`, in the forms of one type and
the type-generic forms, and its endian and version macros. The
compiler folds a call of a constant, which makes it a constant
expression, and writes a short loop in place for any other call.
[stdbit.md](stdbit.md) describes them.

## `unreachable()`

`<stddef.h>` defines C23's `unreachable()` (§7.21.1) as the builtin
`__c6502_unreachable()`. Reaching it is undefined behavior, so `-O`
drops the branch into it, and the
conditions on the way to it bound the values that the code past it
reads. After `if (x > 99) unreachable();`, `x` is at most 99, and a
`+= 5` of an `unsigned int` that holds at most 99 adds and stores its
low byte only. The TAC interpreter stops with an error at a program
that reaches it. On the 6502, an unoptimized function returns at that
point, and an optimized one goes on as if the condition had been
false.

## `<stdckdint.h>`

C23's `ckd_add`, `ckd_sub`, and `ckd_mul` (§7.20) store the exact
result of their operands through their first argument, wrapped to the
type of `*result`, and return `true` when that type can't hold it.
They take every integer type except plain `char`, `bool`, and the
bit-precise types. C23 also excludes enumerated types, and c6502 takes
an enum as its underlying integer type, since the type checker doesn't
keep the two apart. When the type of `*result` holds both operands, an
add or subtract is one ADC or SBC chain, and the flag is its carry for
an unsigned result and its overflow flag for a signed one. So
`if (ckd_add(&r8, x8, 9 + (x8 >= 10)))` on `unsigned char`s is a byte's
`ADC` and a branch on the carry. Any other call computes the result in
a type wide enough to hold it and compares it with the result type's
limits, and a result that needs more than 64 bits is checked from the
carry or the product of the 64-bit magnitudes. When the first argument
is `&x` of a variable, the result is written to `x` as an assignment
would write it, and the call doesn't take the address of `x`, so a
local `x` can stay out of memory. The checked BCD builtins of
[builtins.md](builtins.md) treat their first argument the same way.

## Packed BCD

Three builtins work with packed BCD in the 6502's decimal mode.
`__c6502_bcd_add` and `__c6502_bcd_sub` add and subtract BCD numbers,
for scores and other decimal counters, and `__c6502_bin_to_bcd`
converts a 16-bit value to its five decimal digits, two to a byte, for
printing a number without dividing by ten. A call of constants folds
to a constant. [builtins.md](builtins.md) describes them.

A `[[noreturn]] void f(void)` whose body starts with
`__c6502_reset_stack()` empties the hardware stack and the soft stack
at its entry, so a call of it from any depth restarts the program at
`f`. [builtins.md](builtins.md) describes it, under "Restarting at a
function".

`__c6502_sei()` and `__c6502_cli()` mask and unmask interrupts, and
`__c6502_php()` and `__c6502_plp()` save the status register on the
hardware stack and restore it, each as the one instruction of its
name. The compiler moves no code across them, and requires each
`__c6502_php()` of a function to be pulled by a `__c6502_plp()` of
the same function on every path. [builtins.md](builtins.md)
describes them, under "Interrupts and the status register".

## `constexpr`

C23's `constexpr` declares an object whose value is fixed when the
program is compiled, alone or with `static` or `register`. The object
is `const`, and its name is a constant, so after `constexpr int N =
8;` the name `N` can size an array, be an enumeration value, a
`_BitInt` width, or a `case` label, and go in a static object's
initializer. So can a member of a `constexpr` structure, such as
`S.n`. The initializer must be a constant whose value the object's
type holds exactly, so `constexpr unsigned u = -1;` and `constexpr
float f = 0.1;` are errors, and a pointer must be null. The
initializer may name the object only in the operand of `sizeof`, as
in `constexpr int x = sizeof x;`, since its value isn't known until
the initializer ends. A `constexpr`
object at file scope has internal linkage, and c6502 takes its
`constexpr` declaration only as the one declaration of its name.
`restrict` isn't checked, since c6502 drops it. A static initializer
may also compute with floating constants, as `1.0 / 3.0`, in the type
of the operation, `float` or `double`.

## `static_assert`

C23's `static_assert(condition, "message");` and
`static_assert(condition);` work at file scope, in a block, and among
a struct's or union's members, and so does C11's spelling
`_Static_assert`. The condition is an integer constant expression,
which may take `sizeof` of a type or an object and use named
constants. When it is 0, the compile fails with "static assertion
failed" and the message as written in the source. An assertion
leaves nothing in the program.

## `alignas` and `alignof`

Every type c6502 has is aligned to 1 byte, `max_align_t` included, so
`alignof` gives 1 for every type that no alignment specifier changes,
and every alignment above 1 is what C23 calls an extended alignment.
C23 §6.2.8 leaves it to the implementation which extended alignments
are valid, and for objects of which storage durations. In c6502 they
are the powers of two from 2 to 32768, for objects with static or
automatic storage duration and for members of structs and unions.
c6502 has no thread storage duration, since it rejects `thread_local`.

`alignof(T)` is an integer constant of type `size_t`, and for an array
type it gives the element's alignment. It rejects a function type and
an incomplete type, as C23 specifies. It also rejects an expression as
its operand, which is a GNU extension, and `alignof(typeof(e))` gives
the alignment of an expression's type instead.

`alignas(T)` and `alignas(n)` give an alignment to an object, whose
address is then a multiple of it, or to a member of a struct or union.
The constant n is 0, which has no effect, or a power of two up to
32768, the largest alignment that more than one address in the 6502's
64K meets. Of several specifiers on one declaration, the strictest
counts, and a specifier weaker than the type's alignment is an error.
A member's offset is a multiple of its alignment, a struct or union
takes the strictest alignment of its members, and its size is rounded
up to a multiple of that alignment. So this struct has the size 256 and
the alignment 128.

```c
struct data { char x; alignas(128) char cacheline[128]; };
```

An object of such a type is aligned to the type's alignment. A struct
has no padding when none of its members has an alignment above 1. The
padding of a static object, and of a struct or a member that an
initializer such as `{}` leaves to be zeroed, reads as zero until
something writes it.

The amount of padding depends on the order of the members. When only
one member is aligned, declaring it first leaves no padding in front of
it, and the members after it take bytes that could otherwise be padding
at the end.

```c
struct late  { char x; alignas(4) char y[2]; char z; };  // 8 bytes
struct first { alignas(4) char y[2]; char x; char z; };  // 4 bytes
```

The linker places the static objects. The automatic objects with an
alignment above 1 go on the soft stack, in one *aligned area* that the
function makes when it's called and gives back when it returns
([calling_conventions.md](calling_conventions.md#the-aligned-area)
describes it). So each call of a recursive function has its own, and a
declaration in a loop takes no more room each time around. The objects
are in the order of their declarations, each at the next multiple of its
alignment, and c6502 doesn't reorder them to save padding.

These go in the area too:

- a compound literal in a function that isn't `static`, when its type or
  its own specifier has an alignment above 1,
- a parameter whose type has one, when the program takes its address,
- the temporary that holds a struct or union value, such as that of
  `c ? g : h` or `f()`, when the program sees its address, as in
  `sum((c ? g : h).a)`. As C23 §6.2.4p8 says, the temporary lasts until
  the end of the full expression.

A scalar under `alignas` goes in the area only when the program takes its
address. Otherwise the program can't tell where it is, and it's kept
wherever it would be without the specifier, such as in zero page.
Returning a struct with an alignment above 1 works like returning any
other struct, and so does passing one.

An area that can't be anywhere between the end of the hardware stack and
the end of memory is an error. For example, an area with the alignment
32768 can take at most 32768 bytes. Nothing checks when the program runs
that the soft stack has room for the area, which is also so for every
other use of the soft stack. The rounding can take up to one byte less
than the strictest alignment, so an object with `alignas(256)` lowers the
soft stack pointer by up to 255 bytes more than its size.

`alignas(0)` and `alignas(1)` are accepted wherever C23 allows a
specifier, which leaves out a typedef, a function, a parameter, a
`register` object, and any type name other than a compound literal's.

Every declaration of an object that gives an alignment has to give the
same one, and the definition has to give it when any declaration does
(C23 §6.7.6p8). An `extern` declaration's alignment goes in the unit's
link metadata, and the linker stops when the definition in another
unit has a weaker alignment.

`<stdalign.h>` is C23's, which defines nothing, since `alignas` and
`alignof` are keywords. C11's spellings `_Alignas` and `_Alignof` work
too. A type name can define a struct or union, as in `alignof(struct s
{char c; int n;})`, and its tag is in scope from there to the end of the
scope around the expression.

[linker_scripts.md](linker_scripts.md#aligned-objects) describes how
the linker places an aligned object, and
[attributes.md](attributes.md) how an alignment works with `address`,
`zeropage`, and `section`.

## Storage classes on a compound literal

C23's storage-class specifiers on a compound literal work. `(static
int[]){1, 2, 3}` inside a function is one object for the whole
program, so a function can return a pointer to it. `(constexpr
int){5}` is a constant, as a `constexpr` object's name is, and so is a
member of a `constexpr` structure literal, such as `(constexpr struct
pt){1, 2}.y`. `(register uint8_t){9}` has no address, and it follows
the rule for a `register` local, which c6502 keeps in the Y register,
so it has to be one byte. c6502 has no threads, so it rejects
`thread_local`, and C11's `_Thread_local`, on a compound literal and
on a declaration.

## `typeof` and `typeof_unqual`

C23's `typeof` and `typeof_unqual` work, on an expression or a type
name, anywhere a type can go. The expression isn't evaluated, so
`typeof(x++)` leaves `x` alone. `typeof` keeps the qualifiers, and
`typeof_unqual` drops them, from an array's elements too, so
`typeof_unqual` of a `const char *const` array is an array of `const
char *`. `<stddef.h>` declares `nullptr_t` as C23's does,
`typeof_unqual(nullptr)`.

## `auto`

C23's `auto` infers an object's type from its initializer when the
declaration has no type specifier, so `auto p = &a;` with a `double a`
makes `p` a `double *`. The initializer's qualifiers go, an array or a
function becomes a pointer, and the declaration's own qualifiers
apply, as in `const auto k = 5;`. It works with `static`, `register`,
and `constexpr`, at file scope and in a block. The name can't be used
in its own initializer. The name may be one that a typedef in an
outer scope declares, as in `auto const T = 5;` or `auto T
[[maybe_unused]] = 5;`, and the declaration then declares an object
named T. c6502 takes one plain name per such declaration, and not
`auto *p` or a function, which C23 leaves to the implementation.
With a type specifier, `auto` is C99's storage class, as in `auto int
x;`, in a block only.

## Enumerations with a fixed type

After `enum kind : uint8_t { LEAF, PAIR, LIST };`, the type `enum
kind` is a `uint8_t`, one byte, and each constant is a `uint8_t`
constant, so `sizeof LEAF` is 1 and the constant promotes as a
`uint8_t` does. This is how to get a one-byte enum, since a plain
`enum` is an `int`. The type may be any integer type other than a
bit-precise one or another enum, and a value the type can't hold is an
error, which includes counting past its largest value. `enum kind :
uint8_t;` declares the type, complete, before its constants, and a
later definition must give the same type. That declaration has to
stand alone, as C23 specifies, and a declaration or cast that names
the type afterward writes `enum kind`.

## `inline`

The function specifier `inline` works as C23 §6.7.5 defines it. A
`static inline` function is an ordinary `static` function, which `-O`
inlines when it's small, as it does any other. For a function with
external linkage, a definition whose file-scope declarations all have
`inline` and none has `extern` is an inline definition, which
provides no external definition of the function. c6502 compiles it as
a `static` function named `@inline.f` and sends every direct call of
`f` in the unit to it, so a program whose calls all see the inline
definition needs no external definition. Any other use of `f`, such as
`&f`, names the external definition, since a function has one address,
and some unit has to provide it. A declaration with `extern`, as in
`extern inline int f(int);` or a later `int f(int);`, makes the
definition in that unit the external one.

A function declared `inline` with external linkage has to be defined in
the same unit. An inline definition can't define a modifiable object
with static storage, and can't refer to an identifier with internal
linkage, such as a `static` object or function. Those are errors, and
so are `inline` on anything other than a function and on `main`, which
the startup code calls. A reference to an identifier with internal
linkage in a `typeof` operand of the definition's return or parameter
types isn't caught, since the parser replaces the operand with its
type.
