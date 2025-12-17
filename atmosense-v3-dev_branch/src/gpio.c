#include "gpio.h"
#include "logging.h"

#include "ti_msp_dl_config.h"

static gas_select_t gas_selects[NUM_GAS_SELECT] = {
    GAS_SELECT_0,
    GAS_SELECT_1,
    GAS_SELECT_2,
    GAS_SELECT_3,
};

static rref_select_t rref_selects[NUM_RREF_SELECT] = {
    RREF_SELECT_0,
    RREF_SELECT_1,
    RREF_SELECT_2,
};

static pwm_enable_t heater_selects[NUM_PWM_ENABLE] = {
    PWM_ENABLE_0,
    PWM_ENABLE_1,
    PWM_ENABLE_2,
    PWM_ENABLE_3,
};

/**
 * Initializes GPIOs, disconnect sensors, select chan 0, use highest R ref.
 */
void gpio_init(void) {
  LOG_DEBUG("entry");
  // Disconnect gas sensors.
  DL_GPIO_writePinsVal(GS_PORT, GAS_SELECT_MASK, GAS_SELECT_NONE);

  // Select max resistance for min voltage across sensor.
  DL_GPIO_writePinsVal(RREF_PORT, RREF_SELECT_MASK, RREF_SELECT_MASK);
}

/**
 * Selects the gas sensor channel. SPDT switches controlled by GPIO.
 *
 * @param channel The channel to select, -1 or 255 for none.
 */
void gpio_select_gas_sensor(uint8_t channel) {
  LOG_DEBUG("entry");
  if (channel == 255) {
    DL_GPIO_writePinsVal(GS_PORT, GAS_SELECT_MASK, GAS_SELECT_NONE);
  } else if (channel <= NUM_GAS_SELECT) {
    DL_GPIO_writePinsVal(GS_PORT, GAS_SELECT_MASK, gas_selects[channel]);
  } else {
    LOG_ERROR("Invalid channel selected.");
  }
}

/**
 * Sets the GPIOs to connect the requested reference resistor to the 8:1 MUX.
 *
 * @param rref_select The reference resistor number to use.
 */
void gpio_select_rref(uint8_t rref_select) {
  LOG_DEBUG("entry");
  uint32_t val = 0;
  for (uint8_t i = 0; i < NUM_RREF_SELECT; ++i) {
    val |= rref_select & (0x01 << i) ? rref_selects[i] : 0;
  }
  DL_GPIO_writePinsVal(RREF_PORT, RREF_SELECT_MASK, val);
}

void gpio_set_heater(uint8_t heater_channel, uint8_t duty_cycle) {
  // TODO: Implement.
}
