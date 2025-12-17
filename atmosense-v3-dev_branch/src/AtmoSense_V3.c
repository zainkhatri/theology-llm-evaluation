/*
 * Copyright (c) 2025, Atmosense, Inc.
 * All rights reserved.
 */

#include "adc.h"
#include "gpio.h"
#include "i2c.h"
#include "logging.h"
#include "measure.h"
#include "report.h"
#include "state.h"
#include "timer.h"
#include "uart.h"

// int dutyValue = 900; For PWM Implmentation AS 9/5/25

#include "ti_msp_dl_config.h"

int main(void) {
  SYSCFG_DL_init();
  gpio_init();
  adc_init();
  i2c_init();
  uart_init();
  measure_init();

  //DL_TimerG_startCounter(TIMG0); Timer Starts PWM AS 9/5/25

//DL_TimerG_setCaptureCompareValue(TIMG0, DL_TIMER_CC_0_INDEX, dutyValue);
// Sets Duty Cycle for PWM time 9/5/25
  uint32_t system_ms = timer_get_system_ms();
  while (1) {
    for (uint8_t i = 0; i < NUM_STATES; ++i) {
      system_ms = timer_get_system_ms();
      if (system_ms - states[i].elapsed_time > states[i].period) {
        LOG_DEBUG("Elapsed time=%d", system_ms);
        states[i].elapsed_time = system_ms;
        // Run state.
        states[i].state_func();
      }
    }
    // Wait for interrupt, systick should generate an interrupt. 
    // Other interrupts will also trigger, but should be fine.
    __WFI();
  }
}