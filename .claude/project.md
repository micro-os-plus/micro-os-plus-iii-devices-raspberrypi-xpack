# Project Rules — µOS++ IIIe Raspberry Pi Devices

This file is owned by the project; it was created from the template
`npm-packages-helper/templates/first-time/.claude/project-liquid.md`
and is never regenerated.

`CLAUDE.md` imports this file. Put here only the rules for this
project; the rules common to all projects are generated into
`CLAUDE.md` and are changed in the `npm-packages-helper` templates.
Where a rule here contradicts `CLAUDE.md`, the rule here applies.

## Project overview

The package defines the Raspberry Pi devices for µOS++ IIIe, with the
Arm Cortex-M port (`@micro-os-plus/micro-os-plus-iii-architecture-cortexm`). It is a
submodule of the µOS++ IIIe Suite (`targets/devices/raspberrypi`); the
rules of the suite are in its `.claude/project.md`.

- The RP2040 and the Arm cores of the RP2350 are ported. The CMake
  targets are `micro-os-plus::iii-device-raspberrypi-rp2040` and
  `micro-os-plus::iii-device-raspberrypi-rp2350-arm`, generated from
  `xcdl-package.jsonc`; the platform selects the device with
  `MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2040` or
  `MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_ARM`, and links
  `linker-scripts/rp2040/sections-flash.ld` or
  `linker-scripts/rp2350-arm/sections-flash.ld` after its own memory
  map.
- The sources of the RISC-V cores of the RP2350 (`src/rp2350-riscv`,
  `include/micro-os-plus/rp2350-riscv`, and the RISC-V branch of
  `src/system-clock.cpp`) are updated to µOS++ IIIe, with the
  `MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_RISCV` macro, and depend
  only on the header files of the Pico SDK; they are compiled only by
  hand (`riscv-none-elf-gcc`), and are not part of the build, since
  µOS++ IIIe has no RISC-V port, which must provide `reset_entry`,
  `__stack`, the linker script, and the interrupts.
  `include/cmsis_device.h` rejects the RISC-V macro, and the RISC-V
  sources do not include it. The IVe original is the
  `devices-raspberry-pi-xpack` repository.
- The vendor headers (`RP2040.h` and `RP2350.h`) and the CMSIS-Core 6
  headers are those of the Pico SDK
  (`@xpack-3rd-party/raspberrypi-pico-sdk`), from the `xpacks` folder of
  the top project; never add `arm-cmsis-core` to the same build. No SDK
  library is used, only header files.
- The µOS++ IIIe startup uses `_Heap_Limit`..`__stack` as the main
  stack; in the `sections-flash.ld` scripts this is SCRATCH_X and
  SCRATCH_Y, so the scratch sections must stay empty (a link-time
  `ASSERT` checks it).
- The package is tested by the `raspberry-pi-pico` (RP2040) and
  `raspberry-pi-pico-2-arm` (RP2350) platforms of `rtos/tests` in the
  suite, on the physical boards, only after the user confirms that the
  board is connected.
