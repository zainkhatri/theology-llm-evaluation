#ifndef _ADC_H_
#define _ADC_H_

#include <stdint.h>

#include "ti_msp_dl_config.h"

#define ADC_MAX_VAL 4096
#define ADC_LOW_VAL (ADC_MAX_VAL >> 2)
#define ADC_HIGH_VAL (ADC_MAX_VAL - ADC_LOW_VAL)

void adc_init(void);
uint16_t adc_read(void);
void ADC0_IRQHandler(void);

#endif