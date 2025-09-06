#ifndef INC_RD_I2C_H_
#define INC_RD_I2C_H_
#include "driver/i2c.h"

#define I2C_MASTER_NUM      I2C_NUM_0           // I2C port number
#define I2C_MASTER_SDA_IO   GPIO_NUM_21      // GPIO for SDA
#define I2C_MASTER_SCL_IO   GPIO_NUM_20      // GPIO for SCL
#define I2C_MASTER_FREQ_HZ  100000          // I2C frequency (100 kHz)
#define I2C_MASTER_TX_BUF_DISABLE 0        // I2C doesn't need TX buffer
#define I2C_MASTER_RX_BUF_DISABLE 0        // I2C doesn't need RX buffer

#define DS1337_ADDR  					0x68

void i2c_master_init();
uint8_t i2c_send_bytes_ds1337(uint8_t *data, size_t len);


#endif // INC_RD_I2C_H