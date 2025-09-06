#include "rd_i2c.h"
#include <string.h>

void i2c_master_init() {
    // Configure I2C parameters
    i2c_config_t i2c_config = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };

    // Apply configuration
    i2c_param_config(I2C_MASTER_NUM, &i2c_config);

    // Install I2C driver
    i2c_driver_install(I2C_MASTER_NUM, I2C_MODE_MASTER, 
                       I2C_MASTER_RX_BUF_DISABLE, 
                       I2C_MASTER_TX_BUF_DISABLE, 0);
}




uint8_t i2c_send_bytes_ds1337(uint8_t *data, size_t len) {
    uint8_t buffer[len];
    memcpy(&buffer[0], data, len); // Copy data to buffer

    uint8_t ret = i2c_master_write_to_device(I2C_MASTER_NUM, DS1337_ADDR, buffer, len, 1000 / portTICK_PERIOD_MS);
    if (ret == ESP_OK) {
        return 0;
    } else {
        printf("I2C write failed: %s\n", esp_err_to_name(ret));
        return 1;
    }

    return 0;
}
