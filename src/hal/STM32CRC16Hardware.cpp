#include "STM32CRC16Hardware.h"

#if defined(ARDUINO_ARCH_STM32) && defined(CRC_BASE) && defined(CRC_POL_POL)

uint16_t STM32CRC16Hardware::calculate(const CRC16Model &model, const uint8_t *data, uint32_t len){
  /* Configure the CRC unit for this model (cheap: a few register writes) */
  __HAL_RCC_CRC_CLK_ENABLE();
  CRC->POL  = model.polynomial;          /* MSB-first polynomial, e.g. 0x8005 */
  CRC->INIT = model.xorIn;               /* initial value, e.g. 0xFFFF */
  uint32_t cr = CRC_CR_POLYSIZE_0;       /* 16-bit polynomial */
  if(model.reflectIn)  cr |= CRC_CR_REV_IN_0;   /* byte-wise input reversal */
  if(model.reflectOut) cr |= CRC_CR_REV_OUT;    /* output reversal */
  CRC->CR = cr;
  CRC->CR |= CRC_CR_RESET;               /* reload INIT */

  /* Feed the byte stream: 4 bytes per 32-bit write (MSB byte first),
   * tail via 16/8-bit writes so no padding is processed (same as ST HAL). */
  uint32_t i = 0;
  for(; i + 4 <= len; i += 4){
    CRC->DR = ((uint32_t)data[i]     << 24) |
              ((uint32_t)data[i + 1] << 16) |
              ((uint32_t)data[i + 2] << 8)  |
               (uint32_t)data[i + 3];
  }
  uint32_t rem = len - i;
  if(rem >= 2){
    *(__IO uint16_t *)(__IO void *)(&CRC->DR) = (uint16_t)((data[i] << 8) | data[i + 1]);
    i += 2;
  }
  if(rem & 1U){
    *(__IO uint8_t *)(__IO void *)(&CRC->DR) = data[i];
  }

  return (uint16_t)((uint16_t)CRC->DR ^ model.xorOut);
}

#endif
