# Function Plot — Project

> A didactic, cross-platform 2D desktop application that plots the graph of a
> real function `y = f(x)` on a navigable Cartesian plane.

**Last updated:** 2026-12-05

---

## 1. Goal

Function Plot lets the user:

1. enter a mathematical expression, for example `sin(x) + x/2`;
2. see its graph on a Cartesian plane;
3. navigate with pan and zoom;
4. see the grid, axes, ticks, and labels;
5. get clear errors when the expression is invalid.

The project is primarily educational: the goal is to understand C, the ABI,
system calls, system protocols, mathematics, and rendering by implementing the
core from scratch.

### What it is not (for now)

- it is not a CAS or a symbolic solver;
- it does not handle implicit, parametric, or polar functions;
- it does not use a GPU, OpenGL, or Vulkan;
- it does not target Windows or macOS yet;
- it does not include IME, clipboard, accessibility, or complete keyboard layouts;
- it does not use the CRT, libc, libm, libwayland, libxkbcommon, or other runtime libraries.

---

## 2. Technical constraints

| Constraint | Choice |
|---|---|
| Initial platform | Linux x86-64 |
| Graphics backend | Native Wayland, protocol implemented by hand |
| Executable | Static ELF, non-PIE |
| C runtime | No CRT, no libc, no libgcc |
| Entry point | `_start` written in assembly |
| System calls | Assembly wrappers + Linux x86-64 ABI |
| Graphics | Software renderer into a `u32` framebuffer |
| Mathematics | Implemented internally, no `libm` |
| Text | Internal bitmap font, no FreeType |
| Expressions | Internal lexer, parser, and evaluator |
| Keyboard | US/ASCII layout in the first version |
| Threading | Single-threaded for now |
| Floating point | `f64`, without `-ffast-math` |

The compiler, assembler, linker, and `make` are **build tools**. They are not
runtime dependencies and are not linked into the final product.

### Operating system boundary

We use the operating system only for what cannot be implemented in user space:

- kernel system calls: memory, files, sockets, time, exit;
- Wayland compositor: an external process reached over a Unix socket;
- ELF format: produced by the linker and loaded by the kernel.

We implement everything else internally: allocator, strings, formatting,
mathematics, parser, renderer, font, UI, cursor, decorations, and the Wayland
client.

---

## 3. Architecture

```text
+--------------------------------------------------------------+
| src/main.c                                                   |
| application state, events, UI, main loop                     |
+---------------------------+----------------------------------+
                            |
        +-------------------+-------------------+
        |                                       |
+-------v--------+                    +---------v---------+
| Core           |                    | Runtime           |
| math, expr,    |                    | start.S, syscall, |
| view, fb, font |                    | memory, debug     |
| arena, str     |                    +---------+---------+
+-------+--------+                              |
        |                                       |
        +-------------------+-------------------+
                            |
                  +---------v---------+
                  | Platform          |
                  | Wayland: socket,  |
                  | shm, xdg-shell,   |
                  | input, present    |
                  +---------+---------+
                            |
                  +---------v---------+
                  | Linux kernel      |
                  | syscall ABI       |
                  +-------------------+
```

### Planned modules

| Area | File / module | Responsibility |
|---|---|---|
| Base types | `include/app_types.h` | fixed-width types, `bool`, `NULL` |
| Runtime | `arch/x86_64/`, `src/runtime.c`, `platform/linux/syscall.c` | entry point, syscalls, debug, panic |
| Memory | `include/arena.h`, `src/arena.c` | arena, alignment, overflow checks |
| Strings | `include/str.h`, `src/str.c` | slices, comparison, copy |
| Mathematics | `include/fm_math.h`, `src/fm_math.c` | `sqrt`, trig, `exp`, `log`, `pow` |
| Expressions | `include/expr.h`, `src/expr.c` | lexer, parser, AST, evaluation |
| Viewport | `include/view.h`, `src/view.c` | world ↔ screen, pan, zoom, ticks |
| Framebuffer | `include/fb.h`, `src/fb.c` | pixels, lines, rectangles, clipping |
| Font | `include/font.h`, `src/font.c` | bitmap glyphs and text |
| UI | `include/ui.h`, `src/ui.c` | input bar, status, help |
| Platform | `include/platform.h`, `platform/linux/wayland.c` | window, events, presentation |
| Tests | `tests/` | type checks, unit tests, fuzzing |

---

## 4. Current status

Legend: ✅ completed · 🟨 in progress · ⬜ planned

| Item | Status | Notes |
|---|---|---|
| Repository structure | ✅ | `include/`, `src/`, `platform/`, `tests/` |
| `include/app_types.h` | ✅ | base types without system headers |
| `tests/test_types.c` | ✅ | `_Static_assert` checks |
| `Makefile` | ✅ | static build, `check`, automatic dependencies |
| `src/main.c` | ✅ | `app_main` skeleton; prints startup message and returns `argc` |
| F0a — minimal runtime | ✅ | static ELF, no dynamic section, empty `nm -u`; stderr message and exit code verified |
| F0b — `mmap` and arena | 🟨 | next: `mmap`/`munmap`, memory functions, arena, runtime tests |
| F1 — renderer and static UI | ⬜ | not started |
| F2–F7 | ⬜ | see roadmap |

### Current block

The project is in phase **F0b**. F0a is complete: the binary is a static
non-PIE ELF with no dynamic section and no undefined symbols; it prints the
startup message to stderr and exits with the expected code.

Next work:

- add `SYS_mmap`/`SYS_munmap` and their C wrappers;
- implement `memcpy`, `memmove`, `memset`, and `memcmp`;
- implement the arena with alignment and overflow checks;
- add runtime tests and a `make test` target.

---

## 5. Roadmap

### F0 — Freestanding runtime

**Status: 🟨 in progress**

- [x] base types and compile-time checks;
- [x] Makefile with static build and `check` target;
- [x] `app_main` skeleton;
- [x] `_start` and `argc/argv/envp` passing;
- [x] `sys_call` wrapper;
- [x] `write` and `exit` system calls;
- [x] debug output and panic without libc;
- [ ] `mmap`/`munmap`;
- [ ] arena and overflow checks;
- [ ] `memcpy`, `memset`, `memmove`, `memcmp` if needed.

**Completion criterion:** static binary, no dynamic section, empty `nm -u`
output, message on stderr, correct exit code.

### F1 — Software renderer and static UI

**Status: ⬜**

- `u32` framebuffer, `stride`, clipping;
- clear, pixels, lines, rectangles;
- ASCII bitmap font;
- basic layout: expression bar, graph area, status line;
- PPM export for headless inspection.

**Criterion:** the static UI is rendered correctly into an image, without
opening a window yet.

### F2 — Wayland transport

**Status: ⬜**

- read `XDG_RUNTIME_DIR` and `WAYLAND_DISPLAY`;
- Unix socket, connection, and message framing;
- registry and global binding;
- `wl_display.sync` and roundtrip;
- error handling and clean shutdown.

**Criterion:** the program lists the compositor globals and exits without
crashing when the compositor is unavailable.

### F3 — Wayland window

**Status: ⬜**

- `memfd_create`, `ftruncate`, `mmap`;
- `wl_shm`, pool, and buffer;
- `wl_surface`, `xdg_surface`, `xdg_toplevel`;
- configure/ack, resize, close;
- frame callback and presentation;
- first visible UI.

**Criterion:** resizable window with the static UI and clean shutdown.

### F4 — Input and interactive UI

**Status: ⬜**

- pointer: enter, motion, button, axis;
- keyboard: US/ASCII keymap, modifiers, repeat;
- client-side cursor;
- expression field with caret, backspace, delete, home/end;
- focus, shortcuts, pan, and zoom.

**Criterion:** the user can type and edit an expression, navigate the plane, and
close the application.

### F5 — Mathematics, parser, and graph

**Status: ⬜**

- internal mathematical functions;
- lexer, recursive parser, AST;
- evaluation with `NaN` and infinity handling;
- input, depth, and node-count limits;
- per-column sampling and curve drawing.

**Criterion:** valid expressions produce a graph; invalid expressions produce
errors with positions; no crashes on random input.

### F6 — Navigation and graph quality

**Status: ⬜**

- grid, axes, “nice” ticks, numeric labels;
- cursor-anchored zoom;
- discontinuity handling;
- anti-aliasing and adaptive sampling;
- DPI and resizing;
- frame benchmarks.

**Criterion:** `sin`, `cos`, `tan`, `1/x`, and composite functions are drawn
without obvious artifacts and with smooth interaction.

### F7 — Robustness and maturity

**Status: ⬜**

- parser fuzzing;
- graphical regression tests;
- overflow and limit checks;
- API documentation;
- evaluation of stack protector, PIE, and ASLR;
- decision on Windows/macOS support.

**Criterion:** clean build, repeatable tests, no known crashes, documented
limits.

---

## 6. Development rules

- One small change at a time; no unrequested rewrites.
- Each module has a public header and a separate implementation.
- No per-frame allocations in the rendering path.
- Every buffer has an explicit length; no `strlen` on untrusted input.
- Every risky conversion must be checked: overflow, signs, `NaN`, infinities.
- No undefined behavior: shifts, casts, alignment, aliasing.
- `-Wall -Wextra -Wpedantic -Werror` during development.
- `make check` must always pass.
- The final binary must have no dynamic dependencies.

### Comment and file-header convention

Every source file (`.c`, `.h`, `.S`, `.m`) and the `Makefile` starts with a
short header: the path, the purpose in one line, and a few lines of context.
The header must not contain author, date, version, or changelog information;
Git already tracks those.

```c
/*
 * include/platform.h - the OS boundary.
 *
 * Declares the only OS services the application may call: write to a file
 * descriptor, terminate the process, and map/unmap anonymous memory. Each
 * backend in platform/<os>/ must implement these contracts.
 */
```

Rules:

- File headers and long multi-line explanations use `/* ... */`; function
  contracts and short inline notes use `//`. Makefiles use `#`.
- Comments are written in English, as the rest of the documentation.
- The declaration header is the reference for a public contract; the
  implementation comments explain the mechanism and the non-obvious choices.
- Comments explain why, not what the code already says.
- Keep lines close to 80 columns; tables and aligned declarations may be
  slightly wider.
- Do not use decorative banners.
- Include guards: `MODULE_H` for public headers (for example `RUNTIME_H`);
  private headers use the owning module as a prefix (for example
  `LINUX_SYSCALL_H`).
- A module keeps the same basename for header and implementation
  (`runtime.h` / `runtime.c`).
- Layout: `include/` holds public headers, `src/` their implementations,
  `platform/<os>/` private headers and OS backends, `arch/<arch>/` assembly,
  `tests/` compile-time checks and tests.

### Useful commands

```sh
make check
make
./build/function-plot uno due
echo $?

file build/function-plot
readelf -h build/function-plot | grep Entry
readelf -d build/function-plot
nm -u build/function-plot

make clean
```

---

## 7. Open decisions

| Topic | Status |
|---|---|
| Full XKB keyboard layout | deferred; US/ASCII first |
| IME and Unicode input | deferred |
| Window decorations | client-side, to be designed |
| Cursor | internal bitmap |
| HiDPI / fractional scaling | after the first UI |
| Stack protector | to be implemented without libc |
| PIE / ASLR | after the static non-PIE version |
| Windows | Win32 backend, to be evaluated |
| macOS | AppKit is required; “from scratch” will have a different boundary |

---

## 8. Next step

Start **F0b**:

1. add `SYS_mmap` and `SYS_munmap` to `platform/linux/syscall.h`;
2. add `sys_mmap` and `sys_munmap` to `platform/linux/syscall.c`;
3. implement `memcpy`, `memmove`, `memset`, and `memcmp`;
4. implement the arena with alignment and overflow checks;
5. add runtime tests and a `make test` target.

Then run:

```sh
make check
make test
```

Only after that move on to **F1: software renderer and static UI**.
