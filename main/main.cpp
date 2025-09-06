
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "CAN_LIB/mcp2515.h"

static spi_device_handle_t spi;

void spi_master_init(MCP2515 *obj) {
    // Cấu hình bus SPI
    spi_bus_config_t buscfg = {
        .mosi_io_num = PIN_NUM_MOSI,     // Chân MOSI
        .miso_io_num = PIN_NUM_MISO,     // Chân MISO 
        .sclk_io_num = PIN_NUM_CLK,      // Chân SCLK
        .quadwp_io_num = -1,             // Không sử dụng WP (Write Protect)
        .quadhd_io_num = -1,             // Không sử dụng HD (Hold)
        .max_transfer_sz = 0   // Kích thước truyền tối đa
    };

    // Cấu hình thiết bị SPI
    spi_device_interface_config_t devcfg = {
        .mode = 0,                            // Chế độ SPI 0
        .clock_speed_hz = FREQ_SPI * 1000,          // Clock 10 MHz
        .spics_io_num = PIN_NUM_CS,                  // Chân CS
        .queue_size = 128,                    // Hàng đợi 128 giao dịch
        //.pre_cb = NULL,                    // Không cần callback trước khi truyền
    };

    // Khởi tạo bus SPI có DMA 
    spi_bus_initialize(HSPI_HOST, &buscfg, SPI_DMA_CH_AUTO);


    spi_device_handle_t *spi_temp = obj->get_spi();
    // Gắn thiết bị slave vào bus SPI
    spi_bus_add_device(HSPI_HOST, &devcfg, spi_temp);
}


uint16_t rd_id = 0x123;
static uint32_t mask_filter = 0xffe0;
static uint32_t filter = (rd_id<<16);
__u8 data_test[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};

struct can_frame frame_send={
    .can_id = (0x123),
    .can_dlc = 8,
    .data = {0,1,2,3,4,5,6,7}
};

struct can_frame frame_read ={
    .can_id = 0,
    .can_dlc = 8,
    .data = {0,0,0,0,0,0,0,0}
};



extern "C" void app_main(void)
{
    // MCP2515 mcp_test(&spi);
    // spi_master_init(&mcp_test);
    // mcp_test.reset();
    // mcp_test.setBitrate(CAN_20KBPS);
    // mcp_test.setNormalMode();

    printf("start\n\n");
    vTaskDelay(1000/portTICK_PERIOD_MS);
    
    while (1)
    {
        // if(mcp_test.sendMessage(&frame_send) == MCP2515::ERROR_OK){
        //     printf("\nsend message ok\n");
        // }else{
        //     printf("\nsend fail\n");
        // }
         printf("hello\n\n");
        vTaskDelay(1000/portTICK_PERIOD_MS);

        // if(mcp_test.readMessage(&frame_read) == MCP2515::ERROR_OK){
        //     if(frame_read.can_id == 0x123){
        //         printf("\nframe rec: "); //RD_NOTE: log data read
        //         for (size_t i = 0; i < 8; i++)
        //         {
        //             printf("0x%02X ", frame_read.data[i]);
        //         }
        //         printf("\n");
        //     }
        // }else{
        //     printf("read fail\n");
        // }

        // vTaskDelay(10/portTICK_PERIOD_MS);

    }
}
