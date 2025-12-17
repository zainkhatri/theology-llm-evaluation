#include "sht4x.h"

#include "logging.h"
#include "i2c.h"

static uint8_t sht4x_buffer[SHT4X_NUM_DATA_BYTES];

void sht4x_init() {
  sht4x_measure();
}

void sht4x_measure() {
  i2c_write(SHT4X_I2C_ADDRESS, SHT4X_MEASURE_HIGH_PRECISION_CMD);
}

void sht4x_read(double* temp, double* rh) {
  i2c_read(sht4x_buffer, SHT4X_I2C_ADDRESS, SHT4X_NUM_DATA_BYTES);
  uint16_t temp_raw = (sht4x_buffer[0] << 8) | sht4x_buffer[1];
  uint16_t rh_raw = (sht4x_buffer[3] << 8) | sht4x_buffer[4];
  *temp = temp_raw / 65535.0 * 175 - 45;
  *rh = rh_raw / 65535.0 * 125 - 6;
  LOG_DEBUG("%f, ", *temp);
  LOG_DEBUG("%f", *rh);
}
