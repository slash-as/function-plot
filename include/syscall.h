// syscall.h is the contract between the C code and the assembly/syscall layer.
// It defines syscall numbers and declares the low-level syscall wrapper plus
// the C convenience wrappers used by the program.

// Include guard: define SYSCALL_H only if it is not already defined in this
// translation unit.
#ifndef SYSCALL_H
#define SYSCALL_H

// Base types used by the declarations below.
#include "app_types.h"

// Compile-time constants; the Linux kernel expects the syscall number in RAX.
enum {
    SYS_write = 1, // Linux x86-64 write syscall
    SYS_exit  = 60 // Linux x86-64 exit syscall
};

// Generic syscall wrapper implemented in arch/x86_64/syscall.S.
// n: syscall number
// a1..a6: up to six arguments
// return i64: non-negative on success, negative -errno on error
i64 sys_call(u64 n, u64 a1, u64 a2, u64 a3, u64 a4, u64 a5, u64 a6);

// C wrapper for write, implemented in src/syscall.c.
i64 sys_write(i32 fd, const void *buf, usize count);

// C wrapper for exit, implemented in src/syscall.c.
_Noreturn void sys_exit(i32 code);

#endif
