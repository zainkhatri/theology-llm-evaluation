#include "timer.h"

#include "ti_msp_dl_config.h"

static uint32_t timer_ms = 0;

uint32_t timer_get_system_ms(void) {
  return timer_ms;
}

void SysTick_Handler(void) {
  timer_ms++;
}