#pragma once

#include <string.h>
#include "driver/spi_master.h"
#include "rd_gpio.h"
#include "esp_err.h"
#include "esp_log.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HSPI_HOST    SPI2_HOST //(HSPI)
#define PIN_NUM_MISO GPIO_NUM_1
#define PIN_NUM_MOSI GPIO_NUM_10
#define PIN_NUM_CLK  GPIO_NUM_4
#define PIN_NUM_CS   15

#define FREQ_SPI        1000   // FREQ_SPI: 1MHz
#define SPI_BUF_MAX     4096 


class RD_SPI
{
    private:
        spi_device_handle_t spi_handle;
    public:
        RD_SPI(spi_device_handle_t spi);
        ~RD_SPI();
        spi_device_handle_t &get_spi_handle(void){
            return this->spi_handle;
        }
        void spi_master_init(void);
        void spi_send_data(uint8_t *data, uint8_t length);
        void spi_read_data(uint8_t *data_send, uint8_t length_tx, uint8_t *data_rec, uint8_t length_rx);


};

#ifdef __cplusplus
}
#endif

