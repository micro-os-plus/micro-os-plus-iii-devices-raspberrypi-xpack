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

#if defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_RISCV)

// ----------------------------------------------------------------------------

#include "micro-os-plus/rp2350-riscv/trap-handler.h"

#include <cstdint>

// ----------------------------------------------------------------------------

namespace device
{
  namespace
  {
    /**
     * @brief Stop at an unexpected trap.
     *
     * @details
     * It is the Direct-mode `mtvec` target: since the interrupted
     * context is never resumed, it can be an ordinary function (no
     * register save and restore is needed, unlike a real trap entry);
     * `aligned(4)` keeps the low mode bits of `mtvec` zero (Direct mode),
     * although the compressed instructions allow a 2-byte function
     * alignment by default.
     *
     * The trap cause is read into a local variable, so that a debugger
     * inspecting this frame shows it; it is not decoded any further.
     */
    [[noreturn]] void __attribute__ ((aligned (4)))
    trap_handler (void)
    {
      [[maybe_unused]] std::uintptr_t mcause;
      __asm__ volatile ("csrr %0, mcause" : "=r"(mcause));

      for (;;)
        {
          __asm__ volatile ("wfi");
        }
    }
  } // namespace

  /**
   * @details
   * It writes the address of `trap_handler()` to `mtvec`; the low two
   * bits are zero, which selects the Direct mode.
   */
  void
  install_trap_handler (void)
  {
    __asm__ volatile ("csrw mtvec, %0"
                      :
                      : "r"(reinterpret_cast<std::uintptr_t> (&trap_handler)));
  }
} // namespace device

// ----------------------------------------------------------------------------

#endif // defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_RISCV)

// ----------------------------------------------------------------------------
