/*
 * include/platform.h - the OS boundary.
 *
 * Declares the only OS services the application may call: write to a file
 * descriptor, terminate the process, and map/unmap anonymous memory. Each
 * backend in platform/<os>/ must implement these contracts.
 */

// Include guard: define PLATFORM_H only if it is not already defined in this
// translation unit.
#ifndef PLATFORM_H
#define PLATFORM_H

#include "app_types.h"

// Writes up to `count` bytes to `fd`.
// Returns the number of bytes written (>= 0), or -1 on error.
// The platform implementation retries on EINTR.
i64 platform_write(i32 fd, const void *buf, usize count);

// Terminates the process with `code`. Never returns.
_Noreturn void platform_exit(i32 code);

// Maps a region of anonymous memory.
// Returns a generic (void *) address of the mapped region, or NULL on error.
// size: the size in bytes; the kernel rounds it up to the page size.
void *platform_mem_map(usize size);

// Unmaps a region returned by platform_mem_map.
// addr: an address returned by platform_mem_map.
// size: must be the same size used for the mapping.
// Returns true if the syscall succeeds, false otherwise.
bool platform_mem_unmap(void *addr, usize size);

#endif
