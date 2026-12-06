#pragma once
#include "Arduino.h"

class CRC16Model{
public:
  uint16_t xorIn;
  uint16_t xorOut;
  uint16_t polynomial;
  uint8_t reflectIn;
  uint8_t reflectOut;
};

extern CRC16Model CRC16IBM;
extern CRC16Model CRC16MAXIM;
extern CRC16Model CRC16USB;
extern CRC16Model CRC16MODBUS;
extern CRC16Model CRC16CCITT;
extern CRC16Model CRC16CCITT_False;
extern CRC16Model CRC16X25;
extern CRC16Model CRC16XMODEM;
extern CRC16Model CRC16DNP;

extern uint16_t *CRC16ReflectCache;

/* ---------- Hardware acceleration HAL ----------
 * Platform code implements this interface (see hal/STM32CRC16Hardware.h) and
 * passes an instance to CRC16::setHardware(). The library itself stays
 * platform-independent and falls back to software when hw is null.
 *
 * calculate() must return exactly the same value as the software path:
 *   CRC over data using model (xorIn/init, per-byte reflectIn, reflectOut,
 *   xorOut), 16-bit polynomial, MSB-first LFSR. */
class CRC16Hardware{
public:
  virtual ~CRC16Hardware() {}
  virtual uint16_t calculate(const CRC16Model &model, const uint8_t *data, uint32_t len) = 0;
};

class CRC16{
public:
  CRC16(CRC16Model cfg, bool useCache = true, bool useHardware = false);
  ~CRC16();
  CRC16(uint8_t reflectIn, uint8_t reflectOut, uint16_t polynomial, uint16_t xorIn, uint16_t xorOut, bool useCache = true, bool useHardware = false);
  void setModel(CRC16Model cfg);
  void updateRaw(uint8_t data);
  void updateRaw(uint8_t *data, uint32_t len);
  void update(uint8_t data);
  void update(uint8_t *data, uint32_t len);
  uint8_t reflectRaw(uint8_t data);
  uint16_t reflectRaw(uint16_t data);
  uint8_t reflect(uint8_t data);
  uint16_t reflect(uint16_t data);
  uint16_t get();
  void clear();
  /* One-shot: reset, feed the whole buffer, return the result. */
  uint16_t calculate(const uint8_t* data, uint32_t len);
  uint16_t calculate(uint8_t* data, uint32_t len);
  /* Optional hardware acceleration: pass an implementation, or null to
   * disable. calculate() delegates to it when set. useHardware in the
   * constructor picks the platform default (hal/CRC16HardwareDefault.h);
   * isHardwareEnabled() reports whether one was actually obtained. */
  void setHardware(CRC16Hardware *hardware){ hw = hardware; }
  bool isHardwareEnabled() const { return hw != 0; }
private:
  uint16_t *CRC16CRCCache;
  bool CRCUseCache;
  CRC16Hardware *hw;
  void updateFast(uint8_t data);
  void updateFast(uint8_t *data, uint32_t len);
  uint8_t reflectFast(uint8_t data);
  uint16_t reflectFast(uint16_t data);
  uint16_t calc(uint8_t data);
  union{
    CRC16Model config;
    struct{
      uint16_t xorIn;
      uint16_t xorOut;
      uint16_t polynomial;
      uint8_t reflectIn;
      uint8_t reflectOut;
    };
  };
  uint16_t crc;
};
