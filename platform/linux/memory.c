/*
 * platform/linux/memory.c - Linux anonymous memory.
 *
 * Implements platform_mem_map and platform_mem_unmap from include/platform.h
 * using mmap and munmap.
 */

#include "app_types.h"
#include "platform.h"
#include "syscall.h"

void *platform_mem_map(usize size)
{
    if (size == 0) return NULL;

    i64 r = sys_mmap(
        NULL, size,
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1, 0
    );

    if (r < 0) return NULL;

    return (void *)(usize)r;
}

bool platform_mem_unmap(void *addr, usize size)
{
    if (addr == NULL || size == 0) return false;

    return sys_munmap(addr, size) == 0;
}
