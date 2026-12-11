/*
 * This file is part of the µOS++ project (https://micro-os-plus.github.io/).
 * Copyright (c) 2026 Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can be
 * obtained from https://opensource.org/licenses/mit.
 */

// ----------------------------------------------------------------------------

#if defined(OS_USE_OS_APP_CONFIG_H)
#include <cmsis-plus/os-app-config.h>
#endif // defined(OS_USE_OS_APP_CONFIG_H)

#include <cmsis-plus/cortexm/exception-handlers.h>
#include <cmsis-plus/rtos/os-c-decls.h>

// ----------------------------------------------------------------------------

// The exception handlers of the Arm cores of the Raspberry Pi devices.
#if defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2040) \
    || defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_ARM)

// ----------------------------------------------------------------------------

/**
 * @brief The SysTick exception handler.
 *
 * @details
 * The RTOS uses SysTick as the system timer; the handler forwards each
 * tick to `os_systick_handler()`, which keeps track of the time.
 *
 * It returns without any effect while the scheduler is not started, so
 * it is safe if SysTick is enabled early, for example by vendor code.
 */
void __attribute__ ((section (".after_vectors")))
SysTick_Handler (void)
{
  os_systick_handler ();
}

// ----------------------------------------------------------------------------

#endif /* defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2040) \
          || defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_ARM) */

// ----------------------------------------------------------------------------
