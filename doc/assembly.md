## Why use assembly in a C project?

Assembly in this project is not used to write the application. It is needed where C cannot communicate directly with the CPU or the OS.

1. **Entry point of the process**
   Without the CRT (the C runtime: a set of libraries and startup code that runs before a C/C++ program), there is no CRT-provided `_start`. We need to receive the initial stack from the kernel, extract `argc`, `argv`, and `envp`, and call `app_main`.

2. **Privilege-level transitions**
   An x86-64 system call uses the `syscall` instruction, which transitions from ring 3 to ring 0. It is not a normal function call.

3. **Register ABI**
   The C ABI and the Linux syscall ABI use different registers. The assembly wrapper translates one into the other.

4. **Future uses**
   Context switches, signal trampolines, atomics, SIMD instructions, and access to special registers require assembly or intrinsics.

For multiplatform use:

```text
core C          -> portable
arch/<cpu>/     -> CPU ABI and machine instructions
platform/<os>/  -> operating-system API
```

## Why do syscalls need assembly?

Assembly is needed where C is not enough, for example:

- entering and leaving a trap;
- saving and restoring registers;
- switching stacks;
- context switches;
- accessing control registers.

A syscall is not a function call:

```text
user program                  kernel
     |                          |
     |  rax = syscall number    |
     |  rdi, rsi, ... = arguments
     |  syscall                 |
     |------------------------->|  ring 3 -> ring 0 transition
     |                          |  save state
     |                          |  run the C handler
     |<-------------------------|  restore state
     |  rax = result            |
```

Thus `syscall.S` translates the C call into the kernel ABI.

## The x86-64 architecture

x86-64 (also known as x64, AMD64, or Intel 64) is a 64-bit extension of the x86 architecture, a Complex Instruction Set Computer (CISC) Instruction Set Architecture (ISA). The original x86 ISA was introduced by Intel in 1978 and defines the interface between software and the CPU.

- x86 is the instruction family of Intel's **8086** microprocessor (part of the iAPX 86 family), a 16-bit microprocessor introduced by **Intel** in *June 1978* that established the x86 instruction set architecture.
- The "64" indicates the processor's register width and addressing capability, allowing 64-bit data processing and memory addressing.

The name signifies that this architecture is a backward-compatible extension of the original x86 ISA. It was developed by AMD in 1999 and first released in 2003.

In x86-64, memory is managed through 64-bit **virtual addresses** and an MMU (Memory Management Unit) that translates virtual addresses into physical addresses using a hierarchy of paging tables with four levels (PML4 → PDPT → PD → PT) and page sizes of 4 KiB, 2 MiB, or 1 GiB.

The maximum theoretical virtual address space with 64-bit byte addresses is `2^64` bytes = 16 EiB (exbibytes). In practice, however, addresses must be in canonical form: with 4-level paging, bits 48 through 63 (starting from 0) must all equal bit 47 (all 1s or all 0s).

This reduces the canonical address space to `2^48` bytes = 256 TiB, split into two blocks: `0x0000000000000000`–`0x00007FFFFFFFFFFF` when bit 47 is 0, and `0xFFFF800000000000`–`0xFFFFFFFFFFFFFFFF` when bit 47 is 1. Modern processors also support 57-bit virtual addresses (`2^57` = 128 PiB) through the **LA57** extension (Linear Address 57). LA57 is bit 12 of the **CR4** register and enables 5-level paging on x86-64, using PML5 → PML4 → PDPT → PD → PT. It is supported by Intel Ice Lake and later, and by AMD Zen 4 and later.

## The GNU Assembler

`as` is the **GNU Assembler**. It transforms assembly text into a relocatable ELF object file:

`start.S --> C preprocessor --> start.s --> as (GNU Assembler) --> start.o --> ld (GNU linker) --> executable`

A relocatable ELF object (type `ET_REL`, value 1 in the `e_type` field) is the `.o` file that the compiler or assembler produces for each source file. It is a piece of code and data **not yet linked**: it has no final address, but contains **placeholders** that the linker (`ld`) resolves when it combines multiple `.o` files into one executable or shared library.

It has:

- no program header table: it is never loaded into memory by the kernel and is used only by the linker;
- **relocation sections** (e.g., `.rela.text`): for every reference that needs resolution (for example, a symbol defined in another file), there is an entry that says where the placeholder is located, which symbol must be resolved, and what kind of correction to apply. In an `ET_REL` file, the `r_offset` field is an offset from the start of the section, not a virtual address;
- **typical sections**: `.text` (code), `.data` (initialized data), `.bss` (uninitialized data), `.symtab` (symbol table).

This is the output of the assembler. The linker then merges same-named sections from all `.o` files and applies relocations to produce an `ET_EXEC` or `ET_DYN` file. An exception is **Linux kernel modules** (`.ko`), which are `ET_REL` files but are loaded directly into memory by the kernel and relocated on the fly.

The Makefile does not invoke `as` directly; `as` is invoked by `cc`:

```make
$(OBJ_DIR)/arch/%.o: $(ARCH_DIR)/%.S
	@mkdir -p $(@D)
	$(CC) $(ASFLAGS) -c $< -o $@
```

With an uppercase `.S` file, `cc` runs the C preprocessor first and then invokes `as`; therefore we can use `#include`, `#define`, and `/* */` comments. With a lowercase `.s` file, the preprocessor is not run and `as` is invoked directly.

The GNU Assembler (`as`) does the following:

- encodes machine instructions;
- creates sections such as `.text`, `.data`, `.bss`, `.rodata`, and `.note.GNU-stack`;
- builds the symbol table;
- generates relocations for symbols not yet resolved.

`as` does not:

- link multiple files;
- resolve `app_main`;
- choose the entry point;
- know the C ABI rules;
- check that the stack is aligned.

For example:

```sh
make build/obj/arch/start.o
```

Output:

```text
cc -fno-pie -c arch/x86_64/start.S -o build/obj/arch/start.o
```

```sh
readelf -r build/obj/arch/start.o
```

Output:

```text
Relocation section '.rela.text' at offset 0xf8 contains 1 entry:
  Offset          Info           Type           Sym. Value    Sym. Name + Addend
000000000015  000200000004 R_X86_64_PLT32    0000000000000000 app_main - 4
```

In this case, `app_main` is unresolved; `ld` will resolve it during linking.

Then:

```sh
nm build/obj/arch/start.o
```

Output:

```text
                 U app_main
0000000000000000 T _start
```

This shows:

- **T** = a global symbol defined in `.text`;
- **U** = a symbol used but not defined in this object.

The object dump of `start.o`:

```sh
objdump -d build/obj/arch/start.o
```

Output:

```text
build/obj/arch/start.o:     file format elf64-x86-64


Disassembly of section .text:

0000000000000000 <_start>:
   0:	31 ed                	xor    %ebp,%ebp
   2:	48 8b 3c 24          	mov    (%rsp),%rdi
   6:	48 8d 74 24 08       	lea    0x8(%rsp),%rsi
   b:	48 8d 54 fc 10       	lea    0x10(%rsp,%rdi,8),%rdx
  10:	48 83 e4 f0          	and    $0xfffffffffffffff0,%rsp
  14:	e8 00 00 00 00       	call   19 <_start+0x19>
  19:	89 c7                	mov    %eax,%edi
  1b:	b8 3c 00 00 00       	mov    $0x3c,%eax
  20:	0f 05                	syscall
  22:	eb fe                	jmp    22 <_start+0x22>
```

## The GNU Linker

`ld` stands for "link editor" and is the **GNU linker**.

## The registers

The following table summarizes the general-purpose registers in the System V x86-64 ABI.

| 64-bit | 32-bit | 16-bit | 8-bit | Typical use |
|--------|--------|--------|-------|-------------|
| `RAX` | `EAX` | `AX` | `AL` / `AH` | Accumulator, return value |
| `RBX` | `EBX` | `BX` | `BL` / `BH` | Callee-saved general-purpose |
| `RCX` | `ECX` | `CX` | `CL` / `CH` | 4th argument, counter |
| `RDX` | `EDX` | `DX` | `DL` / `DH` | 3rd argument, data |
| `RSI` | `ESI` | `SI` | `SIL` | 2nd argument, source index |
| `RDI` | `EDI` | `DI` | `DIL` | 1st argument, destination index |
| `RBP` | `EBP` | `BP` | `BPL` | Frame pointer, callee-saved |
| `RSP` | `ESP` | `SP` | `SPL` | Stack pointer |
| `R8`–`R15` | `R8D`–`R15D` | `R8W`–`R15W` | `R8B`–`R15B` | Extra GPRs (R8–R9: 5th/6th args; R10–R11: caller-saved; R12–R15: callee-saved) |

Note: in the Linux syscall ABI, the fourth argument is passed in `R10`, not `RCX`; the `syscall` instruction also clobbers `RCX` and `R11`.

## The entry point `_start`

The entry point of the program is in `arch/x86_64/start.S`, written in assembly at the lowest level of the program.

## TODO

The following refactoring proposals are not applied yet. They are kept here as a
checklist for future revisions of this guide.

- [ ] Add a document title (`# Assembly Guide`) and a short table of contents.
- [ ] Expand **The GNU Linker** with:
  - symbol resolution;
  - section merging;
  - entry-point selection with `-e _start`;
  - the difference between a `.o` file and an executable;
  - the project link command;
  - `readelf -h` and the ELF entry point.
- [ ] Expand **The entry point `_start`** with:
  - the initial stack layout;
  - `argc`, `argv`, and `envp` computation;
  - `andq $-16, %rsp` and stack alignment;
  - `call app_main`;
  - the `exit` syscall;
  - `.global`, `.type`, `.size`, and `.note.GNU-stack`.
- [ ] Add a **Linux syscall ABI** section before `syscall.S`, covering:
  - the `rax`, `rdi`, `rsi`, `rdx`, `r10`, `r8`, and `r9` registers;
  - the difference between the C ABI and the syscall ABI;
  - the `rcx` and `r11` clobbers;
  - the negative-`errno` convention;
  - why the assembly wrapper is necessary.
- [ ] Add a **Common mistakes** section with examples such as:
  - forgetting `.global`;
  - reversing source and destination operands in AT&T syntax;
  - misaligning the stack;
  - using `rcx` instead of `r10`;
  - using the wrong offset for the sixth argument;
  - starting a comment with `#` in a `.S` file.
- [ ] Add a **Glossary** with terms such as assembler, linker, object file,
  relocation, symbol, section, ABI, syscall, and ring 3/ring 0.
- [ ] Consider reordering the sections for a more didactic flow:
  ```text
  why assembly
  x86-64 architecture
  registers
  GNU as
  ELF object
  GNU ld
  entry point _start
  Linux syscall ABI
  syscall.S
  ```
- [ ] Keep **The GNU Linker** and **The entry point `_start`** marked as
  incomplete until their content has been expanded.
