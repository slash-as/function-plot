/*
 * tests/test_types.c - compile-time checks for the base types.
 *
 * Verifies the width of the fixed-width aliases and that usize is
 * pointer-sized. This file is compiled by `make check`; it is not linked.
 */

#include "app_types.h"

_Static_assert(sizeof(u8)    == 1, "u8 must be 8 bit");
_Static_assert(sizeof(u32)   == 4, "u32 must be 32 bit");
_Static_assert(sizeof(u64)   == 8, "u64 must be 64 bit");
_Static_assert(sizeof(i32)   == 4, "i32 must be 32 bit");
_Static_assert(sizeof(i64)   == 8, "i64 must be 64 bit");
_Static_assert(sizeof(usize) == sizeof(void *), "usize must be pointer-sized");
_Static_assert(sizeof(void *) == 8, "this project targets 64-bit systems");

/* Later:
_Static_assert(sizeof(f64) == 8, "f64 must be 64-bit IEEE-754");
*/
