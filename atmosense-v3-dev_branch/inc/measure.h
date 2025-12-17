#ifndef _MEASURE_H_
#define _MEASURE_H_

#include <stdint.h>

#define STATE_MEASURE_PERIOD_MS 250

#define MEASURE_NUM_CHANNELS 4
// 16000 @ 32MHz = 500us
// 100000 @ 32MHz = 3.3ms

#define MEASURE_SETTLING_TIME_CYCLES 100000 //changed from 16000 AS 9/5/25
#define MEASURE_RTD_RREF 47

#define RTD_ZERO_R 20.4f
#define RTD_OHMS_C 0.00175f

typedef struct {
  uint8_t channel;
  uint8_t rref_sel;
  uint8_t gas_temp_sel;
  uint8_t pwm_val;
} measure_ctl_t;

// Settings and raw readings for the current measure.
typedef struct {
  uint16_t gas_adc;
  uint16_t rtd_adc;
  uint32_t resistance;
  double rtd_temp;
  double temp;
  double rh;
} measure_t;

typedef enum {
  RREF_RES_0 = 17800L,
  RREF_RES_1 = 39200L,
  RREF_RES_2 = 88700L,
  RREF_RES_3 = 200000L,
  RREF_RES_4 = 442000L,
  RREF_RES_5 = 1000000L,
  RREF_RES_6 = 2260000L,
  RREF_RES_7 = 4990000L,
} rref_res_t;

void measure_init(void);
void measure_select(uint8_t channel);
void measure_read(uint8_t channel);
void measure_read_rht(void);
void measure_calc(void);
void measure_match(void);
void state_measure(void);
measure_t* get_measure_vals(void);

#endif
