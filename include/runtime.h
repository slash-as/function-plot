// runtime.h declares the support functions for debug, panic, and string length.
// All functions below are implemented in src/runtime.c.

// Include guard: define RUNTIME_H only if it is not already defined in this translation unit.
#ifndef RUNTIME_H
#define RUNTIME_H

// Base types used by the declarations below.
#include "app_types.h"

// Calculates the length of a NUL-terminated C string.
usize cstr_len(const char *s);

// Writes to stderr.
// s: pointer to the output buffer
// n: number of bytes to write
// Does not require NUL termination, appends no newline, and handles partial
// writes and EINTR.
void debug_write(const char *s, usize n);

// Writes a NUL-terminated C string; use only with valid, trusted strings.
void debug_cstr(const char *s);

// Panic function for unrecoverable errors.
// msg: pointer to a NUL-terminated message
// _Noreturn is a C11 keyword: the function never returns to its caller.
_Noreturn void panic(const char *msg);

#endif
