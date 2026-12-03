#include "app_types.h"
#include "syscall.h"

// Implement sys_write, declared in syscall.h.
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
        0, 0, 0             // placeholders for unused arguments; the wrapper ignores them
    );
}

// Implement sys_exit, declared in syscall.h.
// _Noreturn is a C11 keyword: it tells the compiler that
// the function never returns to the caller, so no return value is expected.
_Noreturn void sys_exit(i32 code)
{
    // Call sys_call with the exit code, sign-extending it to 64 bits first.
    (void)sys_call(SYS_exit, (u64)(i64)code, 0, 0, 0, 0, 0);
    // Tell the compiler that execution cannot continue past this point.
    __builtin_unreachable();
}
