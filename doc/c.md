## C Development Guide

IR
SSA

```sh
make build/obj/arch/syscall.o

nm build/obj/arch/syscall.o

objdump -d build/obj/arch/syscall.o

make clean
make check
make
./build/function-plot uno due
echo $?

nm build/function-plot | grep ' T _start$'

file build/function-plot
readelf -h build/function-plot | grep -E 'Type|Machine|Entry'
readelf -d build/function-plot
nm -u build/function-plot
```
