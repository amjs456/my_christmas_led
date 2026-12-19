#include "my_ws2812.h"

#include "freertos/FreeRTOS.h"


led_color_t led_red = {128, 0, 0};
led_color_t led_green = {0, 128, 0};
led_color_t led_blue = {0, 0, 128};
led_color_t led_white = {128, 128, 128};
led_color_t led_off = {0, 0, 0};

void app_main(void)
{
    my_ws2812_init();

    led_color_t led_colors[CONFIG_MAX_LEDS] = {0};

    for(int i = 0; i < CONFIG_MAX_LEDS; i++){
        if(i % 4 == 0){
            led_colors[i] = led_blue;
        } else if(i % 4 == 1){
            led_colors[i] = led_off;
        } else if(i % 4 == 2){
            led_colors[i] = led_white;
        } else {
            led_colors[i] = led_off;
        }
    }
    
    while(1){
        my_led_strip(led_colors);

        led_color_t temp = led_colors[CONFIG_MAX_LEDS - 1];
        for(int i = CONFIG_MAX_LEDS - 1; i >= 0; i--){

            led_colors[i] = led_colors[i-1];
        }
        led_colors[0] = temp;
        vTaskDelay(100);
    }
}
