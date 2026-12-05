# Makefile - build rules for function-plot.
#
# Static, freestanding, non-PIE ELF; no CRT or standard libraries.

TARGET := function-plot
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj

SRC_DIR := src
INC_DIR := include
PLATFORM_DIR := platform
ARCH_DIR := arch/x86_64
TEST_DIR := tests

# Tools

CC ?= cc

# Flags

CPPFLAGS := -I$(INC_DIR)

# -std=c11: language level; -O2 -g: optimize with debug symbols.
# Freestanding build: no hosted libc assumptions and no compiler builtins.
# No stack protector yet: it would require a runtime helper.
# Static non-PIE code: simple fixed entry point, no dynamic loader.
# -mno-red-zone: avoid the red zone if signal handlers are added later.
# Strict warnings: treat diagnostics as errors during development.
# -MMD -MP: emit header dependency files for automatic rebuilds.
CFLAGS := -std=c11 -O2 -g \
          -ffreestanding -fno-builtin -fno-stack-protector \
          -fno-pie -fno-asynchronous-unwind-tables -fno-unwind-tables \
          -mno-red-zone \
          -Wall -Wextra -Wpedantic -Werror \
          -MMD -MP

# Match the C objects: static, non-PIE assembly.
ASFLAGS := -fno-pie

# No CRT or standard libraries: our _start is the entry point.
# Static non-PIE ELF with a non-executable stack and no build-id.
LDFLAGS := -nostdlib -static -no-pie \
           -Wl,-e,_start -Wl,--build-id=none -Wl,-z,noexecstack

# Intentionally empty: the final binary links no external libraries.
LDLIBS :=

# Sources and objects

SRC_C := $(SRC_DIR)/main.c \
         $(SRC_DIR)/runtime.c

SRC_S := $(ARCH_DIR)/start.S \
         $(ARCH_DIR)/syscall.S

PLATFORM_C := $(PLATFORM_DIR)/linux/syscall.c \
			  $(PLATFORM_DIR)/linux/runtime.c \
			  $(PLATFORM_DIR)/linux/memory.c

OBJ := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/src/%.o,$(SRC_C)) \
	   $(patsubst $(PLATFORM_DIR)/%.c,$(OBJ_DIR)/platform/%.o,$(PLATFORM_C)) \
       $(patsubst $(ARCH_DIR)/%.S,$(OBJ_DIR)/arch/%.o,$(SRC_S))

TEST_C   := $(TEST_DIR)/test_types.c
TEST_OBJ := $(patsubst $(TEST_DIR)/%.c,$(OBJ_DIR)/tests/%.o,$(TEST_C))

DEPS := $(OBJ:.o=.d) $(TEST_OBJ:.o=.d)

# Targets

# Default target: build the executable.
all: $(BUILD_DIR)/$(TARGET)

# Link only the project objects; no external libraries.
$(BUILD_DIR)/$(TARGET): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) $(LDLIBS) -o $@

# Compile one C file; -MMD writes its dependency file next to the object.
$(OBJ_DIR)/src/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Compile one platform C file.
$(OBJ_DIR)/platform/%.o: $(PLATFORM_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Assemble one source file; the C preprocessor is not involved.
$(OBJ_DIR)/arch/%.o: $(ARCH_DIR)/%.S
	@mkdir -p $(@D)
	$(CC) $(ASFLAGS) -c $< -o $@

# Compile-time type checks; this target does not link or run anything.
check: $(TEST_OBJ)

# Compile test sources with the same flags as the application.
$(OBJ_DIR)/tests/%.o: $(TEST_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Build and run the executable.
run: all
	./$(BUILD_DIR)/$(TARGET)

# Remove all generated files.
clean:
	rm -rf $(BUILD_DIR)

# Load generated dependency files when they exist.
-include $(DEPS)

# Remove partially written outputs if a recipe fails.
.DELETE_ON_ERROR:

# These targets are commands, not files.
.PHONY: all check run clean
