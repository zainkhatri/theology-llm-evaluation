#ifndef ALGO_H
#define ALGO_H

#include <stdint.h>

// Regression settings (reduce REGRESSION_WINDOW_SIZE to save memory if needed)
#define REGRESSION_WINDOW_SIZE 60  // 60 data points (at 15s intervals = 15 minutes of data)

// O3 calculation parameters (from calibration: y = 211.35x - 28.277)
#define O3_SLOPE_COEFFICIENT 211.35
#define O3_SLOPE_INTERCEPT -28.277
#define O3_MAX_OUTPUT 500

uint16_t compute_o3_output(uint32_t resistance, float rh);

#endif