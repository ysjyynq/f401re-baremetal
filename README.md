# STM32F401RE bare-metal implementation

This project explores STM32 architecture and peripherals on the NUCLEO-F401RE.
The firmware uses direct register access, with no HAL, LL, or RTOS dependency.

## Build

Add CMake 3.21+, Ninja, and the Arm GNU Toolchain (`arm-none-eabi`) to
`PATH`. From the repository root, run the following commands.

```sh
cmake --preset Debug
cmake --build --preset Debug
```

The output is `build/Debug/f401re_baremetal.elf`. Use `Release` in both
commands for an optimized build.