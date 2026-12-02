#include "app_types.h"
#include "runtime.h"

// Entry point called from _start using the SysV x86-64 ABI.
// -> i32: signed 32-bit return value.
// rdi <- argc: number of arguments, including the program name.
// rsi <- argv: array of strings; [0] program name, [1] first argument, [argc] NULL.
// rdx <- envp: array of environment strings in NAME=value form, terminated by NULL.
i32 app_main(usize argc, char **argv, char **envp)
{
    // argv and envp are not used yet.
    (void)argv;
    (void)envp;

    // Write a startup message to stderr using our freestanding implementation.
    debug_cstr("function-plot: runtime freestanding OK\n");

    // Return argc as the process exit code (explicit usize -> i32 conversion).
    // _start then takes the value from EAX and calls the exit syscall.
    return (i32)argc;
}
