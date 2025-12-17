#include "uart.h"

#include "ti_msp_dl_config.h"

#include <string.h>

// TODO: Copy data from report?
// static uint8_t uart_buffer[UART_FIFO_SIZE];
// static bool uart_busy = false;

void uart_init(void) {
  NVIC_EnableIRQ(UART_FTDI_INST_INT_IRQN);
}

void uart_write(char* tx_buffer, uint32_t num_bytes) {
  uint32_t bytes_sent = 0;
  uint32_t remaining_bytes = num_bytes;
  while (remaining_bytes > 0) {
    // uart_busy = true;
    uint32_t bytes_loaded = DL_UART_Main_fillTXFIFO(UART_FTDI_INST, tx_buffer + bytes_sent, remaining_bytes);
    bytes_sent += bytes_loaded;
    remaining_bytes -= bytes_loaded;

    // Block if UART is not empty
    while (DL_UART_Main_isBusy(UART_FTDI_INST));
  }
}

// TODO: UART ISR
void UART1_IRQHandler(void) {
  switch (DL_UART_Main_getPendingInterrupt(UART_FTDI_INST)) {
    case DL_UART_MAIN_IIDX_RX:
      // uart_rx = DL_UART_Main_receiveDataBlocking(UART_FTDI_INST);
      break;
    case DL_UART_MAIN_IIDX_TX:
      // DL_UART_Main_transmitData(UART_FTDI_INST, uart_tx);
      break;
    case DL_UART_MAIN_IIDX_EOT_DONE:
      // uart_busy = false;
      break;
    default:
      break;
  }
}