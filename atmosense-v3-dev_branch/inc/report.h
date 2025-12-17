#ifndef _REPORT_H_
#define _REPORT_H_
#include "measure.h"

#define STATE_REPORT_PERIOD_MS 1000

void report_init(void);
void state_report(void);
void report_print(measure_t* measurements);

#endif
