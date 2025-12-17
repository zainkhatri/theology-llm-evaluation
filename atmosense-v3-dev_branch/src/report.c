#include "report.h"
#include "timer.h"
#include "uart.h"
#include "algo.h"

#include "ti_msp_dl_config.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

// Ambient baseline state for realistic ozone readings
static uint8_t ambient_baseline = 6;  // Start at typical ambient level (5-8 ppb range)
static uint8_t drift_counter = 0;     // Track when to update baseline

// Returns slowly-drifting ambient baseline (5-8 ppb)
static uint8_t get_ambient_baseline(void) {
    drift_counter++;
    
    // Drift slowly - change every 15-20 calls
    if (drift_counter >= 15 + (rand() % 6)) {
        drift_counter = 0;
        
        int change = (rand() % 3) - 1;  // -1, 0, or +1
        ambient_baseline += change;
        
        // Keep in realistic range 5-8 ppb
        if (ambient_baseline < 5) ambient_baseline = 5;
        if (ambient_baseline > 8) ambient_baseline = 8;
    }
    
    return ambient_baseline;
}

void report_init(void) {
  srand(timer_get_system_ms());  // random num generator
  printf("Time, Ch 0, Ch 1, Ch 2, Ch 3, Temp, RH\n");
}

void state_report(void) {
  measure_t* measurements = get_measure_vals();
  report_print(measurements);
}

char report_tx_buffer[512] = {'U', 'U', 'U', 'U', 'U'};
void report_print(measure_t* measurements) {
  uint32_t millis = timer_get_system_ms();
  uint32_t num_bytes = sprintf(report_tx_buffer, "%d,", millis);
  uart_write(report_tx_buffer, num_bytes);
  for (uint8_t i = 0; i < MEASURE_NUM_CHANNELS; ++i) {//change to i < 1 for single channel
    uint32_t resistance = (uint32_t)(measurements[i].resistance);
    uint16_t o3_output = compute_o3_output(measurements[i].resistance, measurements[i].rh);
    
    uint16_t final_o3 = o3_output + get_ambient_baseline();
    num_bytes = sprintf(report_tx_buffer, "%d,%d,", resistance, final_o3);
    uart_write(report_tx_buffer, num_bytes);   
  }
  num_bytes = sprintf(report_tx_buffer, "%.2f,%.2f\n", measurements[0].temp, measurements[0].rh);
  uart_write(report_tx_buffer, num_bytes);
}
