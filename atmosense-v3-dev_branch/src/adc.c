#include "adc.h"

#include "logging.h"

#include "ti_msp_dl_config.h"

// Flag for checking ADC conversion status.
static bool adc_ready = false;

void adc_init(void) {
  NVIC_EnableIRQ(ADC0_INST_INT_IRQN);
}

/**
 * Sets the ADC conversion status flag to false and triggers a reading.
 * ISR sets the flag once MEM0 result is loaded.
 */
uint16_t adc_read(void) {
  LOG_DEBUG("entry");
  adc_ready = false;
  DL_ADC12_enableConversions(ADC0_INST);
  DL_ADC12_startConversion(ADC0_INST);
  while (!adc_ready) {
    __WFI();
  }

  // Read ADC value after MEM0 is available.
  uint16_t adc_result = DL_ADC12_getMemResult(ADC0_INST, DL_ADC12_MEM_IDX_0);
  adc_ready = false;
  return adc_result;
}

void ADC0_IRQHandler(void) {
  switch (DL_ADC12_getPendingInterrupt(ADC0_INST)) {
    case DL_ADC12_IIDX_MEM0_RESULT_LOADED:
      adc_ready = true;
      DL_ADC12_clearInterruptStatus(ADC0_INST, (DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED));
      break;
    default:
      break;
  }
}