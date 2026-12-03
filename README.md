# function-plot
a project that draws a function in a form scratch multiplatform progrma with window.

## struccture of the project
```
 .
├──  arch
├──  include
│   ├──  app_types.h
│   └──  platform.h
├──  platform
│   ├──  linux_wayland.c
│   ├──  linux_x11.c
│   ├──  macos_appkit.m
│   └──  windows_win32.c
├── 󰣞 src
│   └──  main.c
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
