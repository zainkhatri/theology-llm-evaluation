#ifndef _SHT4X_H_
#define _SHT4X_H_

#include <stdint.h>

#define SHT4X_I2C_ADDRESS 0x44

#define SHT4X_MEASURE_HIGH_PRECISION_CMD 0xFD
#define SHT4X_MEASURE_MED_PRECISION_CMD 0xF6
#define SHT4X_MEASURE_LOW_PRECISION_CMD 0xE0

#define SHT4X_MEASURE_HIGH_PRECISION_TIME_US 8600
#define SHT4X_NUM_DATA_BYTES 6

void sht4x_init();
void sht4x_measure();
void sht4x_read(double* temp, double* rh);

#endif
