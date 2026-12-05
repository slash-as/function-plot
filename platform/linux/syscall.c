/*
 * platform/linux/syscall.c - Linux x86-64 syscall wrappers.
 *
 * Implements the C convenience wrappers declared in syscall.h on top of the
 * raw sys_call wrapper from arch/x86_64/syscall.S.
 */

#include "app_types.h"
#include "syscall.h"

// Implement sys_write, declared in platform/linux/syscall.h.
// fd: file descriptor, e.g. 2 for stderr
// buf: pointer to the data to write
// count: number of bytes
// returns i64: bytes written or a negative error
i64 sys_write(i32 fd, const void *buf, usize count)
{
    // Call the assembly wrapper for the write syscall.
    return sys_call(
        SYS_write,          // write syscall number
        (u64)fd,            // cast the file descriptor to u64
        (u64)(usize)buf,    // convert the pointer to usize, then to u64
        (u64)count,         // cast the byte count to u64
        0, 0, 0             // unused arguments; the wrapper ignores them
    );
}

// Implement sys_exit, declared in platform/linux/syscall.h.
// _Noreturn is a C11 keyword: it tells the compiler that
// the function never returns to the caller, so no return value is expected.
_Noreturn void sys_exit(i32 code)
{
    // Call sys_call with the exit code, sign-extending it to 64 bits first.
    (void)sys_call(SYS_exit, (u64)(i64)code, 0, 0, 0, 0, 0);
    // Tell the compiler that execution cannot continue past this point.
    __builtin_unreachable();
}

// Implement sys_mmap, declared in platform/linux/syscall.h.
// addr: requested address, or NULL to let the kernel choose
// length: size in bytes
// prot: PROT_READ | PROT_WRITE
// flags: MAP_PRIVATE | MAP_ANONYMOUS
// fd: -1 for an anonymous mapping
// offset: 0 for an anonymous mapping
// returns i64: mapped address, or a negative -errno
i64 sys_mmap(void *addr, usize length, i32 prot, i32 flags, i32 fd, i64 offset)
{
    return sys_call(
        SYS_mmap,
        (u64)(usize)addr,   // pointer -> integer, no sign issues
        (u64)length,        // byte count
        (u64)(i64)prot,     // sign-extend the int argument
        (u64)(i64)flags,    // sign-extend the int argument
        (u64)(i64)fd,       // -1 must become 0xFFFFFFFFFFFFFFFF
        (u64)offset         // offset is already 64-bit signed
    );
}

// Implement sys_munmap, declared in platform/linux/syscall.h.
// addr: page-aligned start of the mapping
// length: number of bytes to unmap
// returns i64: 0 on success, or a negative -errno
i64 sys_munmap(void *addr, usize length)
{
    return sys_call(
        SYS_munmap,
        (u64)(usize)addr,
        (u64)length,
        0, 0, 0, 0
    );
}
