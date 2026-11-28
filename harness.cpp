/*
 *  ugly kconfig hacks
 */
#define AP_GPS_NMEA_ENABLED 1
// HAL_BOARD_SITL
#define CONFIG_HAL_BOARD 3
// HAL_BOARD_SUBTYPE_LINUX_NONE
#define CONFIG_HAL_BOARD_SUBTYPE 1000
#define HAL_PROGRAM_SIZE_LIMIT_KB 10000000

#include <cstddef>
#include <cstdint>
#include <iostream>

#include "AP_GPS/AP_GPS.h"
#include "AP_GPS/AP_GPS_NMEA.h"
#include "AP_GPS/GPS_Backend.h"

namespace Fuzz {

class UARTDriver;

class Fuzz::UARTDriver : public AP_HAL::UARTDriver {
public:
  UARTDriver(int _x) {}
  bool is_initialized() override { return true; }
  bool tx_pending() override { return false; }

  uint32_t txspace() override { return 0; }

protected:
  void _begin(uint32_t baud, uint16_t rxSpace, uint16_t txSpace) override {}
  size_t _write(const uint8_t *buffer, size_t size) override { return size; }
  ssize_t _read(uint8_t *buffer, uint16_t count) override { return 0; }
  void _end() override {};
  void _flush() override {};
  uint32_t _available() override { return 0; }
  bool _discard_input() override { return true; }
};

extern "C" int LLVMFuzzerTestOneInput(uint8_t *data, size_t len) {
  auto gps = AP_GPS();
  auto params = AP_GPS::Params();

  Fuzz::UARTDriver uart(0);
  AP_GPS::GPS_State state{};
  AP_GPS_NMEA nmea(gps, params, state, &uart);

  for (size_t i = 0; i < len; i++)
    nmea._decode(data[i]);

  return 0;
}

} // namespace Fuzz
