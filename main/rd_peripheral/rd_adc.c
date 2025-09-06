#include "rd_adc.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include <inttypes.h>

static const char *ADC_TAG = "ADC: ";

// static uint16_t adc1_chan_mask = ADC1_BIT_MASK;
static uint8_t adc_dma_result[SIZE_OF_ADC_BUFF] = {0};


static adc_continuous_handle_t handle = NULL;
static TaskHandle_t s_task_handle;

static bool IRAM_ATTR s_conv_done_cb(adc_continuous_handle_t handle, const adc_continuous_evt_data_t *edata, void *user_data)
{
    BaseType_t mustYield = pdFALSE;
    // Notify that ADC continuous driver has done enough number of conversions
    vTaskNotifyGiveFromISR(s_task_handle, &mustYield);
    return (mustYield == pdTRUE);
}

static void continuous_adc_init(adc_channel_t *channel, uint8_t channel_num, adc_continuous_handle_t *out_handle)
{
    adc_continuous_handle_t handle = NULL;

    adc_continuous_handle_cfg_t adc_config = {
        .max_store_buf_size = 256, // max size buff
        .conv_frame_size = 256,
    };
    ESP_ERROR_CHECK(adc_continuous_new_handle(&adc_config, &handle));

    adc_continuous_config_t dig_cfg = {
        .sample_freq_hz = SAMPLE_FREQ_HZ, 
        .conv_mode = ADC_CONV_MODE,
        .format = ADC_OUTPUT_TYPE,
    };

    adc_digi_pattern_config_t adc_pattern[SOC_ADC_PATT_LEN_MAX] = {0};
    dig_cfg.pattern_num = channel_num;
    for (int i = 0; i < channel_num; i++)
    {
        adc_pattern[i].atten = ADC_ATTEN_DB_11;
        adc_pattern[i].channel = channel[i] & 0x7;
        adc_pattern[i].unit = ADC_UNIT;
        adc_pattern[i].bit_width = ADC_WIDTH_BIT_12;

        // ESP_LOGI(ADC_TAG, "adc_pattern[%d].atten is :%" PRIx8, i, adc_pattern[i].atten);
        // ESP_LOGI(ADC_TAG, "adc_pattern[%d].channel is :%" PRIx8, i, adc_pattern[i].channel);
        // ESP_LOGI(ADC_TAG, "adc_pattern[%d].unit is :%" PRIx8, i, adc_pattern[i].unit);
    }
    dig_cfg.adc_pattern = adc_pattern;
    ESP_ERROR_CHECK(adc_continuous_config(handle, &dig_cfg));

    *out_handle = handle;
}

void rd_adc_init(void)
{
    s_task_handle = xTaskGetCurrentTaskHandle();
    static adc_channel_t adc_channel_array[1] = {ADC1_CHANNEL_L};
    continuous_adc_init(adc_channel_array, 1, &handle);
    adc_continuous_evt_cbs_t cbs = {
        .on_conv_done = s_conv_done_cb,
    };
    ESP_ERROR_CHECK(adc_continuous_register_event_callbacks(handle, &cbs, NULL));
    // ESP_ERROR_CHECK(adc_continuous_start(handle));
}

esp_err_t rd_read_value_adc()
{
    static uint32_t ret_num = 0;
    ESP_ERROR_CHECK(adc_continuous_start(handle));
    // ulTaskNotifyTake(pdTRUE, portMAX_DELAY); // khi buff_adc đầy mới xử lý đoạn sau ko thì sẽ bị chờ ở đây
    vTaskDelay(pdMS_TO_TICKS(1000)); // delay 10ms để đảm bảo ADC đã sẵn sàng đọc dữ liệu
    esp_err_t ret = adc_continuous_read(handle, adc_dma_result, SIZE_OF_ADC_BUFF, &ret_num, ADC_MAX_DELAY); // ret_num: so byte thuc te trong buff
    ESP_ERROR_CHECK(adc_continuous_stop(handle));
    ESP_LOGW(ADC_TAG, "Read ADC data, ret_num = %"PRIu32"", ret_num);
    
    if(ret == ESP_OK)
    {
        for (int i = 0; i < ret_num; i += ADC_RESULT_BYTE_SIZE)
        {
            adc_digi_output_data_t *p = (adc_digi_output_data_t *)&adc_dma_result[i];
            // uint32_t chan_num = ADC_GET_CHANNEL(p);
            // uint32_t data = ADC_GET_DATA(p);
            int16_t chan_num = p->type2.channel;
            int16_t data =  p->type2.data;
            if (chan_num < SOC_ADC_CHANNEL_NUM(ADC_UNIT))
            {
                ESP_LOGI(ADC_TAG, "Channel: %" PRIu32 ", Value: %" PRIu32, (uint32_t)chan_num, (uint32_t)data);

            }
            else
            {
                //ESP_LOGW(ADC_TAG, "Invalid data [_%" PRIu32 "_%" PRIx32 "]", chan_num, data);
            }
        }
    
    }
    else if (ret == ESP_ERR_TIMEOUT){
        ESP_LOGW(ADC_TAG, "No data, increase timeout or reduce conv_num_each_intr");
    }
    // ESP_ERROR_CHECK(adc_continuous_stop(handle));
    return ret;
}


