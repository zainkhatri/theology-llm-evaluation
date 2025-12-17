#ifndef _I2C_H_
#define _I2C_H_

#include <stdint.h>

#include "ti_msp_dl_config.h"

#define I2C_MAX_RX_PACKET_SIZE 6
#define I2C_MAX_TX_PACKET_SIZE 4

#define I2C_FIFO_SIZE 8

typedef enum {
  I2C_STATUS_IDLE = 0,
  I2C_STATUS_RX_COMPLETE,
  I2C_STATUS_TX_COMPLETE,
  I2C_STATUS_RX_INPROGRESS,
  I2C_STATUS_TX_INPROGRESS,
  I2C_STATUS_RX_STARTED,
  I2C_STATUS_TX_STARTED,
  I2C_STATUS_ERROR,
} i2c_status_t;

void i2c_init(void);
void i2c_write(uint8_t i2c_address, uint8_t tx_buffer);
void i2c_read(uint8_t* rx_buffer, uint8_t i2c_address, uint8_t num_bytes);
void I2C0_IRQHandler(void);

#endif