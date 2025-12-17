#ifndef _TIMER_H_
#define _TIMER_H_

#include "ti_msp_dl_config.h"

uint32_t timer_get_system_ms(void);
void SysTick_Handler(void);

#endif
