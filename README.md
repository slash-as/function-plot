# function-plot
a project that draws a function in a form scratch multiplatform progrma with window.

## Platforms
- Linux arch x86-64, arm
  - wayland
  - x11
- Windows
  - win32
- MacOs
  - appkit

Render:
- OpenGL
- Vulkan
- Cuda?
- Direct3D?
- Metal?

## struccture of the project
```
 .
├──  arch
│   └──  x86_64
│       ├──  start.S
│       └──  syscall.S
├──  doc
│   ├──  assembly.md
│   ├──  c.md
│   └──  makefile.md
├──  include
│   ├──  app_types.h
│   ├──  platform.h
│   └──  runtime.h
├──  platform
│   ├──  linux
│   │   ├──  memory.c
│   │   ├──  runtime.c
│   │   ├──  syscall.c
│   │   └──  syscall.h
│   ├──  macos_appkit.m
│   └──  windows_win32.c
├── 󰣞 src
│   ├──  main.c
│   └──  runtime.c
├──  tests
│   └──  test_types.c
├──  LICENSE
├──  Makefile
└── 󰂺 README.md
```


cc -Iinclude -c src/main.c -o main.o

cc -std=c11 -Wall -Wextra -Iinclude -c src/main.c -o main.o

`nm` for List symbols in files

**Toolchain**
-ffreestanding -fno-builtin -fno-stack-protector
-nostdlib -static -no-pie
-Wl,-e,_start

ldd build/function-plot        # not a dynamic executable
readelf -d build/function-plot # nessuna NEEDED
nm -u build/function-plot      # nessun simbolo esterno
