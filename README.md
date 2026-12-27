# STM32F401RE bare-metal blink

The NUCLEO-F401RE user LED (LD2) on PA5 toggles in a loop. The firmware
uses direct register access, with no HAL, LL, or RTOS dependency.

## Build

Open the folder containing CMakeLists.txt in VS Code. With the STM32Cube
extensions installed, select the Debug preset and click Build. A board is
only needed to flash or debug the firmware.

For a command-line build, put CMake 3.21+, Ninja and the Arm GNU bare-metal
toolchain (including newlib and libstdc++) on PATH. Run from the repository root:

```sh
cmake --preset Debug
cmake --build --preset Debug
```

The output is `build/Debug/f401re_baremetal.elf`. Replace Debug with Release
in both commands to build the optimized version.

## How it works

- `Src/main.c` calls `LED_Init()` once, then repeats `LED_Toggle()` and a busy wait.
- `Src/led.c` enables the GPIOA clock, sets PA5 to output and toggles its output bit.
- `Inc/led.h` declares the two functions.
- `Src/startup_stm32f401xx.S` and `stm32f401xe_flash.ld` define startup and memory layout.

Blink timing varies with the clock and compiler settings. On hardware, use
the onboard ST-LINK to flash the ELF, resume from main and check that LD2 blinks.

## Development

Format with the checked-in .clang-format. Review staged files with
`git diff --cached --name-only` and inspect the changes with `git diff --cached`.
Use Conventional Commits, for example `feat(gpio): add button input`.
GitHub Actions builds both presets on pushes and pull requests. A successful
build checks compilation and linking only.
