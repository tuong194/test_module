#ifndef RD_ADC_H_
#define RD_ADC_H_

#include <stdio.h>
#include "driver/adc.h"
#include "esp_adc/adc_continuous.h"
#include "esp_err.h"

#define GET_UNIT(x)                 ((x>>3) & 0x1)
#define ADC_GET_CHANNEL(p_data)     ((p_data)->type2.channel)
#define ADC_GET_DATA(p_data)        ((p_data)->type2.data)

#define NUM_OF_ADC1_CHANNEL         1
#define NUM_SAMPLE_UI               210

#define ADC1_CHANNEL_U              ADC_CHANNEL_3      
#define ADC1_CHANNEL_I              ADC_CHANNEL_2       
#define ADC1_CHANNEL_L              ADC_CHANNEL_0       // 
#define ADC1_CHANNEL_T              ADC_CHANNEL_1       // GPIO0 temparature

#define ADC_UNIT                    ADC_UNIT_1    // ADC1  (esp32 c3 chỉ có ADC1)
#define ADC_CONV_MODE               ADC_CONV_SINGLE_UNIT_1
#define ADC_OUTPUT_TYPE             ADC_DIGI_OUTPUT_FORMAT_TYPE2

#define SAMPLE_FREQ_HZ              10000   // read 50Hz electric. 200 sample/1cycle/2channel.   50*200*4 = 40KHz
#define ADC_RESULT_BYTE_SIZE        SOC_ADC_DIGI_RESULT_BYTES // 2byte
#define ADC_FRAME_SIZE              (ADC_RESULT_BYTE_SIZE * NUM_OF_ADC1_CHANNEL)
#define SIZE_OF_ADC_BUFF            (NUM_SAMPLE_UI * ADC_RESULT_BYTE_SIZE * NUM_OF_ADC1_CHANNEL) // 210*4*4 = 3360 byte


#define ADC1_BIT_MASK       (BIT(0) | BIT(1) | BIT(2) | BIT(3))    




void rd_adc_init(void);
esp_err_t rd_read_value_adc();

#endif /* RD_ADC_H_ */
