#include "rd_spi.h"

//static const char *TAG = "SPI_BL0942";


RD_SPI::RD_SPI(spi_device_handle_t spi) : spi_handle(spi){

}

RD_SPI::~RD_SPI(){
    printf("delete SPI obj\n");
}

void RD_SPI::spi_master_init(void) {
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
        .pre_cb = NULL,                    // Không cần callback trước khi truyền
    };

    // Khởi tạo bus SPI có DMA 
    spi_bus_initialize(HSPI_HOST, &buscfg, SPI_DMA_CH_AUTO);

    spi_device_handle_t& spi = get_spi_handle();
    // Gắn thiết bị slave vào bus SPI
    spi_bus_add_device(HSPI_HOST, &devcfg, &spi);
}

void RD_SPI::spi_send_data(uint8_t *data_send, uint8_t length){
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length = length*8; 
    if(t.length<=32){
        t.flags = SPI_TRANS_USE_RXDATA | SPI_TRANS_USE_TXDATA; // nếu nhỏ hơn 4 byte thì set cờ này và sử dụng tx_data[4] và rx_data[4] thay vì dùng tx_buff và rx_buff (cấp phát bộ nhớ)
        for(size_t i = 0; i<length; i++){
            t.tx_data[i] = data_send[i];
        }
    }else{
        t.tx_buffer = data_send; 
    }
          
    spi_device_handle_t& spi = get_spi_handle();
    esp_err_t ret = spi_device_transmit(spi, &t);

    //printf("send data\n");
    if (ret != ESP_OK) {
        printf("SPI transaction failed: %s\n", esp_err_to_name(ret));
        return;
    }
}

void RD_SPI::spi_read_data(uint8_t *data_send, uint8_t length_tx, uint8_t *data_rec, uint8_t length_rx){
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length = length_tx*8; 
    t.tx_buffer = data_send;
    t.rx_buffer = data_rec; 
    t.rxlength = length_rx*8;       

    spi_device_handle_t& spi = get_spi_handle();
    esp_err_t ret = spi_device_transmit(spi, &t);

    //printf("read data\n");
    if (ret != ESP_OK) {
        printf("SPI transaction failed: %s\n", esp_err_to_name(ret));
        return;
    }
}



