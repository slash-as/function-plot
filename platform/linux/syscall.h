/*
 * platform/linux/syscall.h - Linux x86-64 syscall layer (private).
 *
 * Contract between the C code and the assembly/syscall layer: syscall
 * numbers, mmap flags, the raw sys_call wrapper, and the C convenience
 * wrappers used by the program.
 */

// Include guard: define LINUX_SYSCALL_H only if it is not already defined in
// this translation unit.
#ifndef LINUX_SYSCALL_H
#define LINUX_SYSCALL_H

// Base types used by the declarations below.
#include "app_types.h"

// Compile-time constants; the Linux kernel expects the syscall number in RAX.
enum {
    SYS_write  = 1,   // Linux x86-64 write syscall
    SYS_mmap   = 9,   // Linux x86-64 mmap syscall
    SYS_munmap = 11,  // Linux x86-64 munmap syscall
    SYS_exit   = 60   // Linux x86-64 exit syscall
};

// mmap protection flags (Linux x86-64 values).
enum {
    PROT_READ  = 0x1,
    PROT_WRITE = 0x2
};

// mmap flags (Linux x86-64 values).
enum {
    MAP_PRIVATE   = 0x02,
    MAP_ANONYMOUS = 0x20
};

// Generic syscall wrapper implemented in arch/x86_64/syscall.S.
// n: syscall number
// a1..a6: up to six arguments
// return i64: non-negative on success, negative -errno on error
i64 sys_call(u64 n, u64 a1, u64 a2, u64 a3, u64 a4, u64 a5, u64 a6);

// C wrapper for write, implemented in platform/linux/syscall.c.
i64 sys_write(i32 fd, const void *buf, usize count);

// C wrapper for exit, implemented in platform/linux/syscall.c.
_Noreturn void sys_exit(i32 code);

// C wrapper for mmap, implemented in platform/linux/syscall.c.
// Returns the mapped address (non-negative) or a negative -errno.
i64 sys_mmap(void *addr, usize length, i32 prot, i32 flags, i32 fd, i64 offset);

// C wrapper for munmap, implemented in platform/linux/syscall.c.
// Returns 0 on success or a negative -errno.
i64 sys_munmap(void *addr, usize length);

#endif
