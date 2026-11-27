/*
 *  ugly kconfig hacks
 */
#define AP_GPS_NMEA_ENABLED 1
// HAL_BOARD_LINUX
#define CONFIG_HAL_BOARD 7
// HAL_BOARD_SUBTYPE_LINUX_NONE
#define CONFIG_HAL_BOARD_SUBTYPE 1000
#define HAL_PROGRAM_SIZE_LIMIT_KB 10000000

#include "AP_GPS/AP_GPS.h"
#include "AP_GPS/AP_GPS_NMEA.h"
#include "AP_GPS/GPS_Backend.h"
#include "AP_HAL_SITL/AP_HAL_SITL_Namespace.h"
#include "AP_HAL_SITL/SITL_State.h"
#include "AP_HAL_SITL/UARTDriver.h"
#include <cstddef>
#include <cstdint>

extern "C" int LLVMFuzzerTestOneInput(uint8_t *data, size_t len) {
  auto gps = AP_GPS();
  auto params = AP_GPS::Params();

  HALSITL::SITL_State sitl_state;
  HALSITL::UARTDriver uart(3, &sitl_state);

  auto backend = AP_GPS_Backend(gps, params, uart);

  return 0;
}
