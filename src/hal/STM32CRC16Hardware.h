#pragma once
#include "../CRC16.h"

#if defined(ARDUINO_ARCH_STM32) && defined(CRC_BASE) && defined(CRC_POL_POL)
/* STM32 CRC peripheral implementation of the CRC16Hardware HAL.
 *
 * Only models expressible by the hardware are accelerated:
 *   16-bit polynomial, MSB-first LFSR, byte-wise input reflection (reflectIn)
 *   and output reflection (reflectOut), initial value xorIn, final xorOut
 *   applied in software. CRC-16/MODBUS fits (0x8005, init 0xFFFF).
 *
 * Usage:
 *   STM32CRC16Hardware stm32Crc;
 *   CRC16 crc(CRC16MODBUS);
 *   crc.setHardware(&stm32Crc);
 */
class STM32CRC16Hardware : public CRC16Hardware {
public:
  uint16_t calculate(const CRC16Model &model, const uint8_t *data, uint32_t len) override;
};
#endif
