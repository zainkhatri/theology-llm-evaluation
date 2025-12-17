#include "measure.h"
#include "gpio.h"
#include "sht4x.h"
#include "logging.h"
#include "adc.h"

#include <string.h>

static measure_ctl_t measure_ctls[MEASURE_NUM_CHANNELS];
static measure_t measure_vals[MEASURE_NUM_CHANNELS];
static rref_res_t rref_reses[NUM_RREF_VALUES] = {
    RREF_RES_0, RREF_RES_1, RREF_RES_2, RREF_RES_3,
    RREF_RES_4, RREF_RES_5, RREF_RES_6, RREF_RES_7,
};

void measure_init(void) {
  LOG_DEBUG("entry");
  memset(measure_ctls, 0, sizeof(measure_ctls));
  memset(measure_vals, 0, sizeof(measure_vals));

  // Initialize gas channel array, set min res for max voltage.
  for (uint8_t i = 0; i < MEASURE_NUM_CHANNELS; ++i) {
    measure_ctls[i].channel = i;
    measure_ctls[i].rref_sel = 0; // 17.8K Ohm
    measure_ctls[i].gas_temp_sel = i;
    measure_ctls[i].pwm_val = 0;
  }

  for (uint8_t i = 0; i < MEASURE_NUM_CHANNELS; ++i) {
    measure_select(i);
    measure_read(i);
  }

  sht4x_init();
  //measure_match(); COMMENT OUT ES 8-28-2025
  measure_calc();
}

void state_measure(void) {
  LOG_DEBUG("entry");
  for (uint8_t i = 0; i < MEASURE_NUM_CHANNELS; ++i) {
    measure_select(i);
    measure_read(i);
  }
  measure_calc();
  //measure_match(); COMMENT OUT ES 8-28-2025
  // TODO: Read is reading the previous measurement, delay of state_measure.period.
  measure_read_rht();
}

/**
 * Selects the gas channel and RTD. Disconnect, select R ref, then connect.
 *
 * @param channel The gas and RTD channel to connect.
 */
void measure_select(uint8_t channel) {
  LOG_DEBUG("entry");
  // Disconnect sensors, set R reference, then connect.
  gpio_select_rref(measure_ctls[channel].rref_sel);
  gpio_select_gas_sensor(channel);
}

/**
 * Reads the gas sensor, RTD, and RH/T sensor.
 *
 * @param channel The gas RTD channel to read.
 */
void measure_read(uint8_t channel) {
  LOG_DEBUG("entry");
  // TODO: Update to Timer ISR triggered delay. Optimize for different resistances > 1MOhm
  DL_Common_delayCycles(MEASURE_SETTLING_TIME_CYCLES);
  measure_vals[channel].gas_adc = adc_read();
  LOG_DEBUG("%s: channel=%d, adc=%d", __FUNCTION__, channel,
            measure_vals[channel].gas_adc);
  // TODO: Implement RTD.
  // measure_vals[channel].rtd_adc = analogRead(TEMP_SENSOR);
  // LOG_DEBUG(measure_vals[channel].rtd_adc);
}

void measure_read_rht(void) {
  LOG_DEBUG("entry");
  double temperature = 0;
  double rh = 0;
  sht4x_read(&temperature, &rh);
  for (uint8_t i = 0; i < MEASURE_NUM_CHANNELS; ++i) {
    measure_vals[i].temp = temperature;
    measure_vals[i].rh = rh;
  }
  // Start the next measurement. Takes ~8ms
  sht4x_measure();
}

/**
 * Calculates the resistance and RH/T values from raw readings.
 */
void measure_calc(void) {
  LOG_DEBUG("entry");
  // V_out = V_in * R2 / (R1 + R2)
  // V_out * R1 + V_out * R2 = V_in * R2
  // V_out * R1 = V_in * R2 - V_out * R2
  // V_out * R1 = R2 * (V_in - V_out)
  // R2 = (V_out * R1) / (V_in - V_out)
  // R2 = R1 * V_out / (V_in - V_out)
  for (uint8_t i = 0; i < MEASURE_NUM_CHANNELS; ++i) {
    // double vout = measure_vals[i].gas_adc / 4096.0 * 3.3 / 4.0;
    // double vin = 1.0;
    // uint32_t vout = measure_vals[i].gas_adc;
    // uint32_t vin = 1241 << 2;
    // 1 volt, at 3.3V reference with 4x gain.
    uint32_t vin = 4964; //changed from 4961 AS 9-18
    uint32_t vout = measure_vals[i].gas_adc;
    uint32_t resistance = (uint32_t) ((rref_reses[measure_ctls[i].rref_sel] * vout)  / (vin - vout));
    measure_vals[i].resistance = resistance;
  // if resistance <100,000Kohms output OOR
  
    // V_out = V_in * RTD / (RTD + rref)
    // V_out * RTD + V_out * rref = Vin * RTD
    // V_out * rref = Vin * RTD - V_out * RTD
    // V_out * rref = RTD * (V_in - V_out)
    // V_out * rref / (V_in - V_out) = RTD
    double rtd_vout = measure_vals[i].rtd_adc / 1024.0 * 3.3;
    double rtd_res = rtd_vout * MEASURE_RTD_RREF / (3.3 - rtd_vout);

    // 20.407 * rtd_res - 510.9;
    measure_vals[i].rtd_temp = rtd_res;
    
    //Insert log debug to view Vout and Vin
  }
}

/**
 * Matches the reference resistance values based on the cached resistances.
 */
void measure_match(void) {
  LOG_DEBUG("entry");
  for (uint8_t channel = 0; channel < MEASURE_NUM_CHANNELS; ++channel) {
    for (int i = 0; i < NUM_RREF_VALUES; ++i) {
      // Select channel and RRef.
      measure_select(channel);
      measure_read(channel);
      if (measure_vals[channel].gas_adc >= ADC_HIGH_VAL &&
          measure_ctls[channel].rref_sel < NUM_RREF_VALUES - 1) {
        LOG_DEBUG("increasing rref");
        measure_ctls[channel].rref_sel++;
      } else if (measure_vals[channel].gas_adc <= ADC_LOW_VAL &&
                 measure_ctls[channel].rref_sel > 0) {
        LOG_DEBUG("decreasing rref");
        measure_ctls[channel].rref_sel--;
        measure_select(channel);
      } else {
        break;
      }
    }
  }
}

measure_t* measure_get(uint8_t channel) {
  if (channel > 0 && channel < MEASURE_NUM_CHANNELS) {
    return &measure_vals[channel];
  }
  return NULL;
}

measure_t* get_measure_vals(void) {
  return measure_vals;
}

/*normalize_resistance (){
static uint32_t prev_resistance[MEASURE_NUM_CHANNELS] = {0};
const float jump_threshold = 0.25f;



}
*/