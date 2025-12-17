#include "i2c.h"

#include <string.h>

static i2c_status_t i2c_controller_status = I2C_STATUS_IDLE;
static uint32_t i2c_tx_len = 0;
static uint32_t i2c_tx_count = 0;
static uint32_t i2c_rx_len = 0;
static uint32_t i2c_rx_count = 0;

static uint8_t i2c_rx_buffer[I2C_MAX_RX_PACKET_SIZE];
static uint8_t i2c_tx_buffer[I2C_MAX_TX_PACKET_SIZE];

void i2c_init(void) {
  NVIC_EnableIRQ(I2C_SHT40_INST_INT_IRQN);
}

// TODO: Implement multi-byte I2C write.
void i2c_write(uint8_t i2c_address, uint8_t tx_byte) {
  // Fill I2C FIFO.
  i2c_tx_len = 1;
  i2c_tx_buffer[0] = tx_byte;
  i2c_tx_count = DL_I2C_fillControllerTXFIFO(I2C_SHT40_INST, i2c_tx_buffer, i2c_tx_len);

  if (i2c_tx_count < i2c_tx_len) {
    DL_I2C_enableInterrupt(I2C_SHT40_INST, DL_I2C_INTERRUPT_CONTROLLER_TXFIFO_TRIGGER);
  } else {
    DL_I2C_disableInterrupt(I2C_SHT40_INST, DL_I2C_INTERRUPT_CONTROLLER_TXFIFO_TRIGGER);
  }

  // Send packet. Wait for I2C controller to be idle.
  i2c_controller_status = I2C_STATUS_TX_STARTED;
  while (!(DL_I2C_getControllerStatus(I2C_SHT40_INST) & DL_I2C_CONTROLLER_STATUS_IDLE));

  // Start TX.
  DL_I2C_startControllerTransfer(I2C_SHT40_INST, i2c_address, DL_I2C_CONTROLLER_DIRECTION_TX, i2c_tx_len);

  // Wait until the Controller sends all bytes.
  while ((i2c_controller_status != I2C_STATUS_TX_COMPLETE) && (i2c_controller_status != I2C_STATUS_ERROR)) {
    __WFE();
  }

  while (DL_I2C_getControllerStatus(I2C_SHT40_INST) & DL_I2C_CONTROLLER_STATUS_BUSY_BUS);

  if (DL_I2C_getControllerStatus(I2C_SHT40_INST) & DL_I2C_CONTROLLER_STATUS_ERROR) {
    // TODO: Handle I2C write error case.
  }
}

void i2c_read(uint8_t* rx_buffer, uint8_t i2c_address, uint8_t num_bytes) {
  while (!(DL_I2C_getControllerStatus(I2C_SHT40_INST) & DL_I2C_CONTROLLER_STATUS_IDLE));

  /* Send a read request to Target */
  i2c_rx_len = num_bytes;
  i2c_rx_count = 0;
  i2c_controller_status = I2C_STATUS_RX_STARTED;
  DL_I2C_startControllerTransfer(I2C_SHT40_INST, i2c_address, DL_I2C_CONTROLLER_DIRECTION_RX, i2c_rx_len);

  /* Wait for all bytes to be received in interrupt */
  while ((i2c_controller_status != I2C_STATUS_RX_COMPLETE) && (i2c_controller_status != I2C_STATUS_ERROR)) {
      __WFE();
  }

  while (DL_I2C_getControllerStatus(I2C_SHT40_INST) & DL_I2C_CONTROLLER_STATUS_BUSY_BUS);

  memcpy(rx_buffer, i2c_rx_buffer, num_bytes);
}

// I2C Master Handler
void I2C0_IRQHandler(void) {
  switch (DL_I2C_getPendingInterrupt(I2C_SHT40_INST)) {
    case DL_I2C_IIDX_CONTROLLER_RX_DONE:
      i2c_controller_status = I2C_STATUS_RX_COMPLETE;
      break;
    case DL_I2C_IIDX_CONTROLLER_TX_DONE:
      DL_I2C_disableInterrupt(I2C_SHT40_INST,
                              DL_I2C_INTERRUPT_CONTROLLER_TXFIFO_TRIGGER);
      i2c_controller_status = I2C_STATUS_TX_COMPLETE;
      break;
    case DL_I2C_IIDX_CONTROLLER_RXFIFO_TRIGGER:
      i2c_controller_status = I2C_STATUS_RX_INPROGRESS;
      /* Receive all bytes from target */
      while (DL_I2C_isControllerRXFIFOEmpty(I2C_SHT40_INST) != true) {
        if (i2c_rx_count < i2c_rx_len) {
          i2c_rx_buffer[i2c_rx_count++] = DL_I2C_receiveControllerData(I2C_SHT40_INST);
        } else {
          /* Ignore and remove from FIFO if the buffer is full */
          DL_I2C_receiveControllerData(I2C_SHT40_INST);
        }
      }
      break;
    case DL_I2C_IIDX_CONTROLLER_TXFIFO_TRIGGER:
      i2c_controller_status = I2C_STATUS_TX_INPROGRESS;
      /* Fill TX FIFO with next bytes to send */
      if (i2c_tx_count < i2c_tx_len) {
        i2c_tx_count += DL_I2C_fillControllerTXFIFO(
            I2C_SHT40_INST, &i2c_tx_buffer[i2c_tx_count], i2c_tx_len - i2c_tx_count);
      }
      break;
      /* Not used for this example */
    case DL_I2C_IIDX_CONTROLLER_ARBITRATION_LOST:
    case DL_I2C_IIDX_CONTROLLER_NACK:
      if ((i2c_controller_status == I2C_STATUS_RX_STARTED) ||
          (i2c_controller_status == I2C_STATUS_TX_STARTED)) {
         i2c_controller_status = I2C_STATUS_ERROR;
      }
      break;
    default:
      break;
  }
}
