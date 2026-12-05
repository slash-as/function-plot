/*
 * src/runtime.c - freestanding runtime support.
 *
 * Implements the functions declared in include/runtime.h: string length,
 * debug output to stderr, and panic, on top of include/platform.h.
 */

#include "app_types.h"
#include "runtime.h"
#include "platform.h"

// Implement cstr_len, declared in runtime.h.
// s: pointer to a NUL-terminated string; the function does not modify it.
// returns: number of bytes before the terminator.
// The caller must provide a valid, NUL-terminated string.
usize cstr_len(const char *s)
{
    // Count bytes until the NUL terminator '\0'.
    usize n = 0;
    while (s[n] != '\0') n++;
    return n;
}

// Implement debug_write, declared in runtime.h.
// Writes exactly n bytes to stderr (file descriptor 2).
// s: input buffer; it does not need to be NUL-terminated.
// n: number of bytes to write.
// Handles partial writes and EINTR.
void debug_write(const char *s, usize n)
{
    // Number of bytes already written.
    usize off = 0;

    // Write all bytes.
    while (off < n) {

        // Call write with:
        // 2: stderr file descriptor
        // s + off: first byte not yet written
        // n - off: number of remaining bytes
        // r: bytes written or a negative error
        i64 r = platform_write(2, s + off, n - off);

        if (r <= 0) return;     // error or no progress: stop

        off += (usize)r;        // update the offset
    }
}

// Implement debug_cstr, declared in runtime.h.
// Writes a NUL-terminated string to stderr.
void debug_cstr(const char *s)
{
    // Write the whole string through debug_write.
    debug_write(s, cstr_len(s));
}

// Implement panic, declared in runtime.h.
// Writes "PANIC: <msg>\n" to stderr and exits with status 1.
// msg: NUL-terminated error message.
// Never returns.
_Noreturn void panic(const char *msg)
{
    debug_cstr("PANIC: ");      // print the prefix
    debug_cstr(msg);            // print the message
    debug_cstr("\n");           // print the newline
    platform_exit(1);           // exit with status 1; panic never returns
}
