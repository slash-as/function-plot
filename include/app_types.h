// Base types for the project. The core is independent of the C standard
// library; these are only type aliases and macros.

#ifndef APP_TYPES_H
#define APP_TYPES_H
// Include guard: prevents repeated expansion in the same translation unit.

// Avoid int, long, and unsigned: C does not guarantee their width, and it can
// vary between platforms. Use typedef (not #define) so the compiler can
// type-check, emit better diagnostics, and show the correct name in a debugger.
typedef __SIZE_TYPE__   usize;    // object sizes, indices, counts
typedef __UINT8_TYPE__  u8;       // 8-bit unsigned: raw bytes
typedef __UINT32_TYPE__ u32;      // 32-bit unsigned: pixels, colors, protocol fields
typedef __UINT64_TYPE__ u64;      // 64-bit unsigned: syscall args, addresses, timestamps
typedef __INT32_TYPE__  i32;      // 32-bit signed: screen coordinates, return codes
typedef __INT64_TYPE__  i64;      // 64-bit signed: syscall returns, offsets, time differences
typedef _Bool           bool;     // C99 boolean type: any nonzero value converts to 1

#define true 1
#define false 0
#define NULL ((void *)0)          // null pointer constant: use only with pointers, never integers

#endif
