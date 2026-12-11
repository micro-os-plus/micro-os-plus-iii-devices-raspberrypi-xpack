/*
 * This file is part of the µOS++ project (https://micro-os-plus.github.io/).
 * Copyright (c) 2022-2026 Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can be
 * obtained from https://opensource.org/licenses/mit.
 */

// ----------------------------------------------------------------------------

// The CMSIS system functions exist only on the Arm cores.
#if defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2040) \
    || defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_ARM)

// ----------------------------------------------------------------------------

#include "micro-os-plus/devices-raspberry-pi/system-clock.h"

#include <cmsis_device.h>

// ----------------------------------------------------------------------------

// system_RP2xxx.h (pulled in via `<cmsis_device.h>`, RP2040.h or
// RP2350.h) declares SystemCoreClock/SystemInit/SystemCoreClockUpdate
// inside its own `#ifdef __cplusplus extern "C"` block, so the
// definitions below must be given matching C language linkage.
extern "C" uint32_t SystemCoreClock;
uint32_t SystemCoreClock;

// µOS++ IIIe calls it from the default
// `os_startup_initialize_hardware_early()`, before the `.data` and `.bss`
// sections are initialised; the platforms of this device override that
// hook to bring the clock up, so this function is normally not called.
extern "C" void
SystemInit (void)
{
  SystemCoreClockUpdate ();
}

extern "C" void
SystemCoreClockUpdate (void)
{
  SystemCoreClock = system_clock.clock_get_frequency_hz ();
}

// ----------------------------------------------------------------------------

#endif /* defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2040) \
          || defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_ARM) */

// ----------------------------------------------------------------------------
