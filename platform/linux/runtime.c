/*
 * platform/linux/runtime.c - Linux process services.
 *
 * Implements platform_write and platform_exit from include/platform.h using
 * raw Linux x86-64 syscalls.
 */

#include "app_types.h"
#include "platform.h"
#include "syscall.h"

// Writes up to `count` bytes to `fd`.
// buf: pointer to the output buffer
// count: number of bytes to write
// Does not require NUL termination, appends no newline, and handles partial
// writes and EINTR.
i64 platform_write(i32 fd, const void *buf, usize count)
{
    for (;;) {
        i64 r = sys_write(fd, buf, count);

        if (r == -4) continue;   // EINTR: retry after a signal
        if (r < 0) return -1;    // other error

        return r;
    }
}

_Noreturn void platform_exit(i32 code)
{
    sys_exit(code);
}
