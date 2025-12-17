#ifndef _GPIO_H_
#define _GPIO_H_

#include "ti_msp_dl_config.h"

#include <stdint.h>

typedef enum {
  GAS_SELECT_0 = GS_GS_SEL0_PIN,
  GAS_SELECT_1 = GS_GS_SEL1_PIN,
  GAS_SELECT_2 = GS_GS_SEL2_PIN,
  GAS_SELECT_3 = GS_GS_SEL3_PIN,
  GAS_SELECT_MASK = GAS_SELECT_0 | GAS_SELECT_1 | GAS_SELECT_2 | GAS_SELECT_3,
  GAS_SELECT_NONE = 0,
  NUM_GAS_SELECT = 4,
} gas_select_t;

typedef enum {
  RREF_SELECT_0 = RREF_RREF_SEL0_PIN,
  RREF_SELECT_1 = RREF_RREF_SEL1_PIN,
  RREF_SELECT_2 = RREF_RREF_SEL2_PIN,
  RREF_SELECT_MASK = RREF_SELECT_0 | RREF_SELECT_1 | RREF_SELECT_2,
  NUM_RREF_SELECT = 3,
  NUM_RREF_VALUES = 8,
} rref_select_t;

typedef enum {
  PWM_ENABLE_0 = 13,
  PWM_ENABLE_1 = 10,
  PWM_ENABLE_2 = 11,
  PWM_ENABLE_3 = 12,
  NUM_PWM_ENABLE = 4,
} pwm_enable_t;

#define PWM_DUTY_CYCLE_MAX 255
#define PWM_DUTY_CYCLE_MIN 0

typedef enum {
  I2C_SDA = 26,
  I2C_SCL = 27,
} i2c_ctl_t;

typedef enum {
  GAS_SENSOR = 19,
  TEMP_SENSOR = 15,
} adc_t;

void gpio_init(void);
void gpio_select_gas_sensor(uint8_t channel);
void gpio_select_rref(uint8_t select_channel);
void gpio_set_heater(uint8_t heater_channel, uint8_t duty_cycle);

#endif
