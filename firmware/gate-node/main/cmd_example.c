#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "esp_console.h"
#include "driver/ledc.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"

#define LED_GPIO            GPIO_NUM_4
#define LEDC_MODE           LEDC_LOW_SPEED_MODE
#define LEDC_TIMER          LEDC_TIMER_0
#define LEDC_CHANNEL        LEDC_CHANNEL_0

#define LEDC_FREQUENCY_HZ   5000
#define LEDC_DUTY_BITS      10
#define LEDC_DUTY_MAX       (1u << LEDC_DUTY_BITS)


static const char *TAG = "led_demo";
static uint8_t s_led_duty_percent = 0;
static void configure_led_pwm(void)
{
    const ledc_timer_config_t timer_config = {
        .speed_mode     = LEDC_MODE,
        .timer_num      = LEDC_TIMER,
        .duty_resolution= LEDC_TIMER_10_BIT,
        .freq_hz        = LEDC_FREQUENCY_HZ,
        .clk_cfg        = LEDC_AUTO_CLK,
    };

    ESP_ERROR_CHECK(ledc_timer_config(&timer_config));

    const ledc_channel_config_t channel_config = {
        .gpio_num       = LED_GPIO,
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .duty           = 0,
        .hpoint         = 0,
    };

    ESP_ERROR_CHECK(ledc_channel_config(&channel_config));
}



static esp_err_t set_led_duty_percent(unsigned int percent)
{
    if(percent > 100) {
        return ESP_ERR_INVALID_ARG;
    }
    const uint32_t duty = (percent*LEDC_DUTY_MAX+50u)/100u;

    esp_err_t err = ledc_set_duty(LEDC_MODE, LEDC_CHANNEL,duty);
    if(err != ESP_OK) {
        return err;
    }
    err = ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
    if(err != ESP_OK) {
        return err;
    }
    s_led_duty_percent = percent;
    return ESP_OK;
}

static int cmd_led(int argc, char **argv)
{
    unsigned int duty = 0;
    if(argc == 2){
        if(strcmp(argv[1], "off") == 0){
            duty = 0;
        }
        else if(strcmp(argv[1], "on") == 0){
            duty = 100;
        }
        else if(strcmp(argv[1], "status") == 0){
            printf("LED duty: %u%%\n", s_led_duty_percent);
            return 0;
        }
    }
    else if(argc == 3 && strcmp(argv[1], "duty")==0){
        char *end = NULL;
        errno = 0;
        unsigned long value = strtoul(argv[2],&end,10);
        if(errno !=0 || end ==argv[2] || *end != '\0' || value>100){
            printf("Invalid duty value: %s\n", argv[2]);
            return 1;
        }
        duty = (unsigned int)value;
    }
    else{
        printf("Usage:\n");
        printf("  led on\n");
        printf("  led off\n");
        printf("  led duty <0-100>\n");
        printf("  led status\n");
        return 1;
    }

    esp_err_t err = set_led_duty_percent(duty);
    if(err!=ESP_OK){
        printf("Faild to set LED duty: %s\n",esp_err_to_name(err));
        return 1;

    }
    printf("LED duty set to %u%%\n",duty);
    return 0;
}

static const esp_console_cmd_t led_command = {
    .command = "led",
    .help = "Control LED brightness",
    .hint = "<on|off|duty 0-100|status>",
    .func = &cmd_led,
};

static void start_console(void){
    esp_console_repl_config_t repl_config = ESP_CONSOLE_REPL_CONFIG_DEFAULT();

    repl_config.prompt = "gate > ";
    repl_config.max_cmdline_length = 128;
    esp_console_repl_t *repl = NULL;

    ESP_ERROR_CHECK(esp_console_register_help_command());
    ESP_ERROR_CHECK(esp_console_cmd_register(&led_command));
    ESP_ERROR_CHECK(esp_console_new_repl_stdio(&repl_config,&repl));
    ESP_ERROR_CHECK(esp_console_start_repl(repl));

}

void app_main(void)
{
    configure_led_pwm();
    ESP_LOGI(TAG,"LED PWM Initiazlied");
    start_console();
}