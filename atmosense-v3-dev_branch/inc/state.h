#ifndef _STATE_H_
#define _STATE_H_

#include "measure.h"
#include "report.h"

#include <stdint.h>

#define NUM_STATES 2

typedef struct {
  uint32_t period;
  uint32_t elapsed_time;
  void (*state_func)();
} state_t;

state_t states[NUM_STATES] = {
    {STATE_MEASURE_PERIOD_MS, 0, state_measure},
    {STATE_REPORT_PERIOD_MS, 0, state_report},
};

#endif
