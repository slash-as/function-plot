/*
 * include/runtime.h - freestanding runtime support.
 *
 * Declares the support functions for debug output, panic, and C string
 * length. All functions below are implemented in src/runtime.c.
 */

// Include guard: define RUNTIME_H only if it is not already defined in this
// translation unit.
#ifndef RUNTIME_H
#define RUNTIME_H

// Base types used by the declarations below.
#include "app_types.h"

// Calculates the length of a NUL-terminated C string.
usize cstr_len(const char *s);

// Handles partial writes; EINTR is handled by the platform backend.
void debug_write(const char *s, usize n);

// Writes a NUL-terminated C string; use only with valid, trusted strings.
void debug_cstr(const char *s);

// Panic function for unrecoverable errors.
// msg: pointer to a NUL-terminated message
// _Noreturn is a C11 keyword: the function never returns to its caller.
_Noreturn void panic(const char *msg);

#endif
