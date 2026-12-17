[![GitHub package.json version](https://img.shields.io/github/package-json/v/micro-os-plus/micro-os-plus-iii-devices-raspberrypi-xpack)](https://github.com/micro-os-plus/micro-os-plus-iii-devices-raspberrypi-xpack/blob/xpack/package.json)
[![GitHub tag (latest by date)](https://img.shields.io/github/v/tag/micro-os-plus/micro-os-plus-iii-devices-raspberrypi-xpack)](https://github.com/micro-os-plus/micro-os-plus-iii-devices-raspberrypi-xpack/tags/)
[![license](https://img.shields.io/github/license/micro-os-plus/micro-os-plus-iii-devices-raspberrypi-xpack)](https://github.com/micro-os-plus/micro-os-plus-iii-devices-raspberrypi-xpack/blob/xpack/LICENSE)

# A source code library with Raspberry Pi devices support for µOS++ IIIe (an xpm/npm package)

This project provides the support code for the Raspberry Pi devices, like interrupt vectors, second stage bootloader, boot ROM image block, system clock, linker scripts, etc.

The open-source project is hosted on GitHub as
[micro-os-plus/micro-os-plus-iii-devices-raspberrypi-xpack](https://github.com/micro-os-plus/micro-os-plus-iii-devices-raspberrypi-xpack).

## Maintainer info

This page is addressed to developers who plan to include this source
library into their own projects.

For maintainer info, please see the
[README-MAINTAINER](maintenance/docs/README-MAINTAINER.md) file.

## Install

As a source code library, this project can be integrated into another project
in the traditional way,
by either copying the relevant files into the target project, or by linking
the entire project as a Git submodule.

However, the workflow can be further automated and the most convenient way is
to **add it as a dependency** to the project via **xpm**.

### Install with xpm/npm

Along with the source files, this project also includes a
`package.json` file with the metadata that allows it to be identified as an
**xpm/npm** package that can be installed automatically as a dependency.

#### Prerequisites

A recent [xpm](https://xpack.github.io/xpm/),
which is a portable [Node.js](https://nodejs.org/) command line application
that complements [npm](https://docs.npmjs.com)
with several extra features specific to
**C/C++ projects**.

It is recommended to install/update to the latest version with:

```sh
npm install --global xpm@latest
```

For details please follow the instructions in the
[xPack install](https://xpack.github.io/install/) page.

Warning: Be sure **xpm** is not installed with administrative/root rights.

#### xpm

This source code library can be installed as a sub-folder below `xpacks` with:

```sh
cd my-project
xpm init # Add a package.json if not already present

xpm install github:micro-os-plus/micro-os-plus-iii-devices-raspberrypi-xpack#v1.0.0 --save-dev --copy

ls -l xpacks/@micro-os-plus/micro-os-plus-iii-devices-raspberrypi
```

Note: On Windows use `dir` and back-slashes.

#### npm

The package can also be installed with [npm](https://docs.npmjs.com)
or related, but the content will end in the `node_modules` folder,
along with JavaScript code;
therefore it is recommended to install C/C++ packages via **xpm**.

### Add as a Git submodule

If, for any reason, xpm/npm are not available, it is always possible
to manually copy the relevant files into the target
project. However, this will need extra maintenance to keep the
project up to date.

A more convenient
solution is to link the entire project as a **Git submodule**,
for example below an `xpacks` folder:

```sh
cd my-project
git init # Unless already a Git project
mkdir -p xpacks

git submodule add https://github.com/micro-os-plus/micro-os-plus-iii-devices-raspberrypi-xpack.git \
  xpacks/@micro-os-plus/micro-os-plus-iii-devices-raspberrypi
```

## Branches

Apart from the unused `master` branch, there are two active branches:

- `xpack`, with the latest stable version (default)
- `xpack-development`, with the current development version

All development is done in the `xpack-development` branch, and contributions via
Pull Requests should be directed to this branch.

When new releases are published, the `xpack-development` branch is merged
into `xpack`.

## Developer info

### Overview

The package defines the devices used by the µOS++ IIIe applications
running on the Raspberry Pi microcontrollers, with the Arm Cortex-M port
(`@micro-os-plus/micro-os-plus-iii-architecture-cortexm`):

- `include/cmsis_device.h` - the CMSIS device header, included by
  µOS++ IIIe; it selects the vendor header from the device macro;
- `src/rp2040/vectors-rp2040.c` and `src/rp2350-arm/vectors-rp2350.c` -
  the interrupt vectors tables;
- `src/rp2040/bs2_default_padded_checksummed.S` - the second stage
  bootloader of the Pico SDK, for the W25Q080 flash of the
  Raspberry Pi Pico;
- `src/rp2350-arm/embedded-block-rp2350-arm.c` - the image definition
  block (`IMAGE_DEF`), which the RP2350 boot ROM requires in the first
  4 KB of the flash;
- `src/system-clock.cpp` - the `system_clock` driver, which brings the
  system clock up to the frequency used by default by the Pico SDK
  (125 MHz on the RP2040 and 150 MHz on the RP2350, from a 12 MHz
  crystal), directly on the registers;
- `src/system-rp2xxx.cpp` - the CMSIS `SystemInit()` and
  `SystemCoreClockUpdate()`;
- `src/exception-handlers.cpp` - the `SysTick_Handler()`, which calls
  the RTOS `os_systick_handler()`;
- `linker-scripts/rp2040/sections-flash.ld` and
  `linker-scripts/rp2350-arm/sections-flash.ld` - the sections of the
  applications running from the external flash.

No Pico SDK library is used; from the SDK only the header files are
used: the CMSIS headers (the CMSIS-Core 6 stub of the SDK, for which
the vendor headers were generated), the register definitions, and, for
the RP2350, the definitions of the boot ROM blocks.

### Status

The RP2040 (Cortex-M0+) is functional, and is used by the
`raspberry-pi-pico` platform of the µOS++ IIIe tests.

The Arm cores of the RP2350 (Cortex-M33) are functional, and are used
by the `raspberry-pi-pico-2-arm` platform of the µOS++ IIIe tests.

The sources of the RISC-V cores of the RP2350 (`src/rp2350-riscv` and
`include/micro-os-plus/rp2350-riscv`: the image definition block with
the entry point, the debugger entry point, and a minimal trap handler),
and the RISC-V branch of `src/system-clock.cpp`, are updated to µOS++
IIIe and compile, but are not part of the build: µOS++ IIIe has no
RISC-V port yet, which must provide the reset code (`reset_entry`), the
stack (`__stack`), the linker script, and the interrupts.

### Build & integration info

The project is written in C/C++ and it is expected
to be used in C and C++ projects.

The source code was compiled with GCC and clang (on macOS,
GNU/Linux and Windows), and should be warning free.

To ease the integration of this package into user projects, there
are already made CMake configuration files (see below).

For other build systems, consider the following details:

#### Include folders

The following folders should be passed to the compiler during the build:

- `include`
- `xpacks/@xpack-3rd-party/raspberrypi-pico-sdk/src/rp2_common/cmsis/stub/CMSIS/Core/Include`

and, for the RP2040:

- `xpacks/@xpack-3rd-party/raspberrypi-pico-sdk/src/rp2_common/cmsis/stub/CMSIS/Device/RP2040/Include`
- `xpacks/@xpack-3rd-party/raspberrypi-pico-sdk/src/rp2040/hardware_regs/include`

or, for the Arm cores of the RP2350:

- `xpacks/@xpack-3rd-party/raspberrypi-pico-sdk/src/rp2_common/cmsis/stub/CMSIS/Device/RP2350/Include`
- `xpacks/@xpack-3rd-party/raspberrypi-pico-sdk/src/rp2350/hardware_regs/include`
- `xpacks/@xpack-3rd-party/raspberrypi-pico-sdk/src/common/boot_picobin_headers/include`

Do not add the `arm-cmsis-core` headers to the same build; the vendor
headers require the CMSIS version of the Pico SDK.

#### Source files

The source files to be added to the build, for the RP2040, are:

- `src/exception-handlers.cpp`
- `src/rp2040/bs2_default_padded_checksummed.S`
- `src/rp2040/vectors-rp2040.c`
- `src/system-clock.cpp`
- `src/system-rp2xxx.cpp`

and, for the Arm cores of the RP2350:

- `src/exception-handlers.cpp`
- `src/rp2350-arm/embedded-block-rp2350-arm.c`
- `src/rp2350-arm/vectors-rp2350.c`
- `src/system-clock.cpp`
- `src/system-rp2xxx.cpp`

#### Preprocessor definitions

One of the following must be defined by the platform, for all the
sources:

- `MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2040` - selects the RP2040;
- `MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_ARM` - selects the Arm
  cores of the RP2350.

#### Compiler options

- `-std=c++20` or higher for C++ sources
- `-mcpu=cortex-m0plus -mthumb -mfloat-abi=soft` for the RP2040
- `-mcpu=cortex-m33 -mthumb -mfloat-abi=hard` (or `softfp`) for the
  RP2350

#### Linker scripts

The platform defines the memory regions (`FLASH`, `RAM`, `SCRATCH_X`,
and `SCRATCH_Y`), since the size of the flash depends on the board, and
links the sections of the device after them:

```sh
-T mem.ld -T linker-scripts/rp2040/sections-flash.ld
-T mem.ld -T linker-scripts/rp2350-arm/sections-flash.ld
```

The heap extends to the end of `RAM`; the main stack takes `SCRATCH_X`
and `SCRATCH_Y`, which must not hold any other section.

#### Startup hooks

The platform brings the clock up in the µOS++ IIIe startup hooks:

```c++
#include <micro-os-plus/devices-raspberry-pi/system-clock.h>

#include <cmsis-plus/rtos/os-hooks.h>

#include <cmsis_device.h>

void
os_startup_initialize_hardware_early (void)
{
  system_clock.initialise ();
}

void
os_startup_initialize_hardware (void)
{
  SystemCoreClockUpdate ();
}
```

#### Dependencies

- `@micro-os-plus/micro-os-plus-iii-rtos` (the RTOS, which provides the
  startup code and the exception handlers)
- `@micro-os-plus/micro-os-plus-iii-architecture-cortexm` (the Cortex-M port; the
  build links its `micro-os-plus::iii-architecture-cortexm` target)
- `@xpack-3rd-party/raspberrypi-pico-sdk` (only the header files)

#### CMake

To integrate the **micro-os-plus-iii-devices-raspberrypi** source library
into a CMake application,
add the test folders to the build:

```cmake
add_subdirectory("xpacks/@micro-os-plus/micro-os-plus-iii-devices-raspberrypi")
```

The result is an interface library that can be added as an application
dependency with:

```cmake
target_link_libraries(your-target PRIVATE

  micro-os-plus::iii-device-raspberrypi-rp2040
)
```

or, for the Arm cores of the RP2350:

```cmake
target_link_libraries(your-target PRIVATE

  micro-os-plus::iii-device-raspberrypi-rp2350-arm
)
```

The include folders of the Pico SDK are relative to
`${CMAKE_SOURCE_DIR}/xpacks`, so the SDK must be installed in the
`xpacks` folder of the top project.

### Examples

- none

### Known problems

- none

## License

Unless otherwise stated, the content is released under the terms of the
[MIT License](https://opensource.org/licenses/mit/),
with all rights reserved to
[Liviu Ionescu](https://github.com/ilg-ul).
