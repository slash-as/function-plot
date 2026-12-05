/*
 * src/main.c - application entry point.
 *
 * Receives argc/argv/envp from _start, exercises the runtime and the platform
 * memory boundary, and returns the process exit code.
 */

#include "app_types.h"
#include "runtime.h"
#include "platform.h"

// Entry point called from _start using the SysV x86-64 ABI.
// -> i32: signed 32-bit return value.
// rdi <- argc: number of arguments, including the program name.
// rsi <- argv: array of strings; [0] program name, [1] first argument,
// [argc] NULL.
// rdx <- envp: array of environment strings in NAME=value form, terminated
// by NULL.
i32 app_main(usize argc, char **argv, char **envp)
{
    // argv and envp are not used yet.
    (void)argv;
    (void)envp;

    // Write a startup message to stderr using our freestanding implementation.
    debug_cstr("function-plot: runtime freestanding OK\n");

    u8 *p = (u8 *)platform_mem_map(4096);
    if (p == NULL) panic("platform_mem_map failed");

    if (p[0] != 0) panic("mapped memory is not zero-filled");

    p[0] = 0x5A;
    if (p[0] != 0x5A) panic("mapped memory read/write failed");

    if (!platform_mem_unmap(p, 4096)) panic("platform_mem_unmap failed");
    debug_cstr("function-plot: mmap/munmap OK\n");

    // Return argc as the process exit code (explicit usize -> i32 conversion).
    // _start then takes the value from EAX and calls the exit syscall.
    return (i32)argc;
}
