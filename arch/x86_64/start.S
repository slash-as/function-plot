/* Entry point for the static non-PIE executable.
 *
 * At process entry the Linux kernel provides this stack layout:
 *
 *   rsp + 0              : argc
 *   rsp + 8              : argv[0]
 *   ...
 *   rsp + 8 + 8*argc     : NULL
 *   rsp + 16 + 8*argc    : envp[0]
 *   ...
 *
 * The stack is 16-byte aligned. We pass argc, argv, and envp to app_main
 * using the System V x86-64 calling convention.
 */

    .section .text              /* select the .text section for executable instructions */
    .globl _start               /* make _start visible to the linker; the Makefile uses -Wl,-e,_start to set the entry point */
    .type _start, @function     /* tell the linker and debugger that _start is a function; no code is generated */

/* entry point */
_start:
    xor %ebp, %ebp              /* mark the outermost stack frame; set %rbp to zero (a runtime convention that helps debugging and backtraces) */

    mov (%rsp), %rdi            /* rdi = argc; load argc from the first stack slot into rdi, the first SysV ABI argument register */
    lea 8(%rsp), %rsi           /* rsi = argv; compute the address of argv[0] (rsp + 8) and load it into rsi, the second argument of app_main */
    lea 16(%rsp,%rdi,8), %rdx   /* rdx = envp = argv + argc + 1; envp[0] follows the NULL terminator after the argc argv pointers: (rsp + 8) + argc*8 + 8 = rsp + 16 + argc*8 */

    andq $-16, %rsp             /* align the stack for the C ABI (16-byte alignment: -16 is 0xFFFFFFFFFFFFFFF0 in two's complement, so the AND clears the low 4 bits). The SysV ABI requires rsp to be 16-byte aligned before a call; the call then pushes the return address, so app_main enters with rsp % 16 == 8, the correct state for a C function. Alignment is done after computing argv and envp, so the pointers remain valid */
    call app_main               /* i32 app_main(usize argc, char **argv, char **envp); push the return address onto the stack and jump to app_main. The i32 return value arrives in eax */

    mov %eax, %edi              /* exit status = app_main return value; move the exit code into the first argument of the exit syscall */
    mov $60, %eax               /* Linux x86-64 SYS_exit; load the exit syscall number into rax. It is written directly because this is the lowest level of the program and does not use syscall.h */
    syscall                     /* execute the syscall. The kernel terminates the process with the exit code in edi */
1:  jmp 1b                      /* unreachable: exit should never return; local numeric label and backward jump. If exit did not terminate the process, this loop prevents execution of random memory */

/* set the size of the _start symbol as the difference between the current position and the start of the function */
    .size _start, .-_start
/* mark the stack as non-executable, avoiding the linker warning and preserving this safety property with -Wl,-z,noexecstack */
    .section .note.GNU-stack,"",@progbits
