#pragma once
#include "../CRC16.h"

/* Default hardware implementation selector for the current platform.
 * CRC16(cfg, useCache, true) uses this; if the platform has no
 * implementation, a null pointer is returned and isHardwareEnabled()
 * stays false (pure software fallback).
 *
 * To add a platform: create hal/<Platform>CRC16Hardware.h/.cpp deriving
 * from CRC16Hardware and add a branch here. */
#if defined(ARDUINO_ARCH_STM32) && defined(CRC_BASE) && defined(CRC_POL_POL)
#include "STM32CRC16Hardware.h"
static inline CRC16Hardware *CRC16DefaultHardware(){
  static STM32CRC16Hardware hw;
  return &hw;
}
#else
static inline CRC16Hardware *CRC16DefaultHardware(){
  return nullptr;
}
#endif
