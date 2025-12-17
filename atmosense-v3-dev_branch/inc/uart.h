#ifndef _UART_H_
#define _UART_H_

#include <stdint.h>

#define UART_TX_BUFFER_SIZE 1024
#define UART_FIFO_SIZE 4

void uart_init(void);
void uart_write(char* tx_buffer, uint32_t num_bytes);
void UART1_IRQHandler(void);

#endif