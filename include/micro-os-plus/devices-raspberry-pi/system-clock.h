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

#ifndef MICRO_OS_PLUS_DEVICES_RASPBERRY_PI_SYSTEM_CLOCK_H_
#define MICRO_OS_PLUS_DEVICES_RASPBERRY_PI_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

// ----------------------------------------------------------------------------

#include <cstdint>

// ----------------------------------------------------------------------------

namespace device
{
  /**
   * @brief Driver of the RP2xxx system clock.
   *
   * @details
   * It brings the system clock up to the frequency used by default by
   * the Pico SDK, and reads it back. It is implemented directly on the
   * register bit-field definitions of the header-only `hardware_regs`
   * of the Pico SDK (no SDK library is called); CLOCKS, XOSC, PLL_SYS,
   * and RESETS are the CMSIS register structures of `<cmsis_device.h>`.
   *
   * The class has no state; the device package defines one instance,
   * `system_clock`, which is used by the platform hooks and by
   * `SystemCoreClockUpdate()`.
   */
  class system_clock
  {
  public:
    /**
     * @brief Construct the driver.
     *
     * @details
     * The constructor does not access the hardware; the clock is
     * configured only by `initialise()`.
     */
    system_clock () = default;

    /**
     * @brief Deleted copy constructor.
     *
     * @details
     * The driver represents a unique hardware resource.
     */
    system_clock (const system_clock&) = delete;

    /**
     * @brief Deleted copy assignment.
     *
     * @details
     * The driver represents a unique hardware resource.
     *
     * @return Not applicable.
     */
    system_clock&
    operator= (const system_clock&)
        = delete;

    /**
     * @brief Destroy the driver.
     *
     * @details
     * The destructor leaves the clock configuration unchanged.
     */
    ~system_clock () = default;

    /**
     * @brief Bring the system clock up.
     *
     * @details
     * It starts the crystal oscillator and the system PLL, and switches
     * clk_ref, clk_sys, and clk_peri from the ring oscillator used after
     * reset to the calibrated clock.
     *
     * It uses no global variable, so it can be called from
     * `os_startup_initialize_hardware_early()`, before the `.data` and
     * `.bss` sections are initialised.
     *
     * @return The resulting clk_sys frequency, in Hz.
     */
    std::uint32_t
    initialise (void);

    /**
     * @brief Get the current system clock frequency.
     *
     * @details
     * It reads back the configuration registers (PLL_SYS and the CLK_SYS
     * divider) and computes the frequency; it assumes that clk_sys is
     * sourced from PLL_SYS via the auxiliary multiplexer, as programmed
     * by `initialise()`.
     *
     * @return The current clk_sys frequency, in Hz.
     */
    std::uint32_t
    clock_get_frequency_hz (void);
  };
} // namespace device

// ----------------------------------------------------------------------------

/**
 * @brief The system clock driver of the device.
 *
 * @details
 * Defined in `src/system-clock.cpp`. Since the driver has no state, a
 * single instance serves both to bring the clock up, from
 * `os_startup_initialize_hardware_early()`, and to read it back, from
 * `SystemCoreClockUpdate()`.
 */
extern device::system_clock system_clock;

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // MICRO_OS_PLUS_DEVICES_RASPBERRY_PI_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------
