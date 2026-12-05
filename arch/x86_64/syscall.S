/*
 * arch/x86_64/syscall.S - Linux x86-64 syscall bridge.
 *
 * Implements sys_call to bridge the compiler's C ABI and the Linux x86-64
 * syscall ABI used by the kernel. It is a wrapper for Linux x86-64 kernel
 * syscalls.
 */

/* select the executable code section */
    .section .text

/* make sys_call global (visible) because platform/linux/syscall.c calls it */
    .globl sys_call

/* tell the linker and debugger that sys_call is a function */
    .type sys_call, @function

/* i64 sys_call(u64 n, u64 a1, u64 a2, u64 a3, u64 a4, u64 a5, u64 a6)
 *
 * C ABI:
 *   n  -> rdi
 *   a1 -> rsi
 *   a2 -> rdx
 *   a3 -> rcx
 *   a4 -> r8
 *   a5 -> r9
 *   a6 -> 8(%rsp)
 *
 * The kernel uses:
 * - rax: syscall number
 * - rdi, rsi, rdx, r10, r8, r9: arguments
 * - rax: return value
 *
 * The syscall instruction also clobbers:
 * - rcx: return address in user space
 * - r11: CPU flags (RFLAGS)
 *
 * Both are caller-saved, so the wrapper does not need to save them.
 * sys_call uses only caller-saved registers:
 *   rax, rdi, rsi, rdx, rcx, r8, r9, r10, r11
 *
 * It does not use:
 *   rbx, rbp, r12, r13, r14, r15
 *
 * Therefore no push/pop or stack frame is needed; the function is minimal.
 * The move order avoids overwriting a value before it has been copied.
 *
 * Linux x86-64 syscall ABI:
 *   n  -> rax
 *   a1 -> rdi
 *   a2 -> rsi
 *   a3 -> rdx
 *   a4 -> r10
 *   a5 -> r8
 *   a6 -> r9
 *
 * On x86-64, do not use int 0x80 for ordinary syscalls:
 *   - it is the 32-bit interface;
 *   - it truncates pointers to 32 bits;
 *   - it is slower.
 *
 * The kernel does not return -1 with errno; it returns a negative value
 * directly: -errno. The wrapper does not convert anything; it leaves the
 * value in rax. platform_write interprets it (EINTR, errors) and debug_write
 * checks the result.
 */

/* function entry label */
sys_call:
/* rax = syscall number; the first C argument is the syscall number, which
 * the kernel expects in rax */
    mov %rdi, %rax

/* rdi = a1; move the first syscall argument */
    mov %rsi, %rdi

/* rsi = a2; move the second syscall argument */
    mov %rdx, %rsi

/* rdx = a3; move the third syscall argument */
    mov %rcx, %rdx

/* r10 = a4; move the fourth syscall argument */
    mov %r8, %r10

/* r8 = a5; move the fifth syscall argument */
    mov %r9, %r8

/* r9 = a6; the first stack argument. At entry to sys_call:
 * rsp + 0 -> return address, rsp + 8 -> a6 */
    mov 8(%rsp), %r9

/* enter the kernel */
    syscall

/* return the i64 result in rax */
    ret

/* set the size of the sys_call symbol as the difference between the current
 * position and the start of the function */
    .size sys_call, .-sys_call

/* mark the stack as non-executable, avoiding the linker warning and
 * preserving this safety property with -Wl,-z,noexecstack */
    .section .note.GNU-stack,"",@progbits
