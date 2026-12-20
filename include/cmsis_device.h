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

/**
 * @file
 * @brief The CMSIS device header of the Raspberry Pi devices.
 *
 * @details
 * µOS++ IIIe (the startup code, the Cortex-M port, and the semihosting
 * support) includes `<cmsis_device.h>` to reach the vendor CMSIS
 * definitions of the device in use. This header selects the vendor
 * header from a macro that the platform defines on the command line:
 *
 * - `MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2040`: the RP2040 (Cortex-M0+),
 *   with the `RP2040.h` header of the Pico SDK;
 * - `MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_ARM`: the Arm cores of the
 *   RP2350 (Cortex-M33), with the `RP2350.h` header of the Pico SDK.
 *
 * The RISC-V cores of the RP2350
 * (`MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_RISCV`) have no CMSIS
 * headers, and are rejected with an error; the RISC-V sources of this
 * package do not include this header.
 *
 * The vendor headers come from the CMSIS stub of the Pico SDK
 * (CMSIS-Core 6), not from the `arm-cmsis-core` package, since they
 * were generated for that version.
 */

#ifndef MICRO_OS_PLUS_RASPBERRYPI_CMSIS_DEVICE_H_
#define MICRO_OS_PLUS_RASPBERRYPI_CMSIS_DEVICE_H_

// ----------------------------------------------------------------------------

#if defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2040)

// ----------------------------------------------------------------------------

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
#if defined(__cplusplus)
#pragma GCC diagnostic ignored "-Wold-style-cast"
#else
#pragma GCC diagnostic ignored "-Wnested-externs"
#pragma GCC diagnostic ignored "-Wredundant-decls"
#endif // defined(__cplusplus)
#endif // defined(__GNUC__)

#if defined(__clang__) // Clang only.
// Nothing specific to Clang.
#elif defined(__GNUC__) // GCC only, since Clang is handled above.
#if defined(__cplusplus)
#pragma GCC diagnostic ignored "-Wuseless-cast"
#pragma GCC diagnostic ignored "-Wvolatile"
#endif // defined(__cplusplus)
#endif // defined(__clang__)

#include "RP2040.h"

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

#elif defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_ARM)

// ----------------------------------------------------------------------------

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
#if defined(__cplusplus)
#pragma GCC diagnostic ignored "-Wold-style-cast"
#else
#pragma GCC diagnostic ignored "-Wnested-externs"
#pragma GCC diagnostic ignored "-Wredundant-decls"
#pragma GCC diagnostic ignored "-Wold-style-definition"
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
#endif // defined(__cplusplus)
#endif // defined(__GNUC__)

#if defined(__clang__) // Clang only.
// Nothing specific to Clang.
#elif defined(__GNUC__) // GCC only, since Clang is handled above.
#pragma GCC diagnostic ignored "-Warith-conversion"
#if defined(__cplusplus)
#pragma GCC diagnostic ignored "-Wuseless-cast"
#pragma GCC diagnostic ignored "-Wvolatile"
#endif // defined(__cplusplus)
#endif // defined(__clang__)

#include "RP2350.h"

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

#elif defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_RP2350_RISCV)

#error "The RISC-V cores of the RP2350 have no CMSIS device header"

#else

#error "Define the Raspberry Pi device (MICRO_OS_PLUS_DEVICE_RASPBERRYPI_*)"

#endif // defined(MICRO_OS_PLUS_DEVICE_RASPBERRYPI_*)

// ----------------------------------------------------------------------------

#endif // MICRO_OS_PLUS_RASPBERRYPI_CMSIS_DEVICE_H_

// ----------------------------------------------------------------------------
