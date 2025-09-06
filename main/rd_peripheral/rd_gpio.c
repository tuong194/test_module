#include "rd_gpio.h"
#include "freertos/freeRTOS.h"

static void gpio_set_pin_input(gpio_num_t GPIO_NUM, gpio_int_type_t INTR_TYPE)
{
    gpio_config_t gpio_config_pin = {
        .pin_bit_mask = 1ULL << GPIO_NUM,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = INTR_TYPE};
    gpio_config(&gpio_config_pin);
    // gpio_evt_queue = xQueueCreate(30, sizeof(uint32_t));
}

static void gpio_set_pin_output(gpio_num_t GPIO_NUM)
{
    gpio_config_t gpio_config_pin = {
        .pin_bit_mask = 1ULL << GPIO_NUM,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&gpio_config_pin);
}

static void ledc_pwm_init_timer(void)
{
    // Prepare and then apply the LEDC PWM timer configuration
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_MODE,
        .duty_resolution = LEDC_DUTY_RES,
        .timer_num = LEDC_TIMER,
        .freq_hz = LEDC_FREQUENCY, // Set output frequency at ... kHz
        .clk_cfg = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));
}

static void ledc_pwm_init_channel(gpio_num_t GPIO_NUM, ledc_channel_t LEDC_CHANNEL_RD)
{
    // Prepare and then apply the LEDC PWM channel configuration
    ledc_channel_config_t ledc_channel = {
        .speed_mode = LEDC_MODE,
        .channel = LEDC_CHANNEL_RD,
        .timer_sel = LEDC_TIMER,
        .intr_type = LEDC_INTR_DISABLE,
        .gpio_num = GPIO_NUM,
        .duty = 0, // Set duty to 0%
        .hpoint = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
}

void rd_set_duty(ledc_channel_t LEDC_CHANNEL_RD, uint32_t duty)
{
    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_RD, duty);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_RD);
}

void RD_BlinkHBLed(void)
{
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    gpio_set_level(HB_LED_PIN, 1);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    gpio_set_level(HB_LED_PIN, 0);
}

void rd_gpio_init(void)
{
    gpio_set_pin_output(RELAY_PIN);
    gpio_set_pin_output(DIMER_PIN);
    gpio_set_pin_output(HB_LED_PIN);
    gpio_set_pin_output(RST_RIIM_PIN);

    ledc_pwm_init_timer();
    ledc_pwm_init_channel(DIMER_PIN, DIMER_CHANNEL);
    ledc_pwm_init_channel(RELAY_PIN, RELAY_CHANNEL);

    gpio_set_level(RST_RIIM_PIN, 0); // keep off
    vTaskDelay(100 / portTICK_PERIOD_MS);
    gpio_set_level(RST_RIIM_PIN, 1); // turn 0n
}

