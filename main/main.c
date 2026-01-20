/*
Brayden Green 1/20/2025

This code swithces on and off an LED every other
time a button is pressed. It has a button input
and a LED output.
*/
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED_PIN GPIO_NUM_10         // Choose your LED pin
#define BUTTON_PIN GPIO_NUM_11      // Choose your button pin
#define ALLOW_BUTTON_PIN GPIO_NUM_12


void app_main(void) {

    // TO-DO: Configure LED output
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_pullup_dis(LED_PIN);
    gpio_pulldown_dis(LED_PIN);
    gpio_intr_disable(LED_PIN);

    // TO-DO: Configure Button input
    gpio_reset_pin(BUTTON_PIN);
    gpio_set_direction(BUTTON_PIN, GPIO_MODE_INPUT);
    gpio_pullup_dis(BUTTON_PIN);
    gpio_pulldown_en(BUTTON_PIN);
    gpio_intr_disable(BUTTON_PIN);

    // Configures Allow Button Input
    gpio_reset_pin(ALLOW_BUTTON_PIN);
    gpio_set_direction(ALLOW_BUTTON_PIN, GPIO_MODE_INPUT);
    gpio_pullup_dis(ALLOW_BUTTON_PIN);
    gpio_pulldown_en(ALLOW_BUTTON_PIN);
    gpio_intr_disable(ALLOW_BUTTON_PIN);

    int four_click = 0;
    bool full_click = true;
    while (1) {
    // TO-DO: Implement LED toggle and button logic here
    if (gpio_get_level(ALLOW_BUTTON_PIN))
        {    
            if (gpio_get_level(BUTTON_PIN) && full_click == true) 
            {
                full_click = false;
                four_click+=1;
                if (four_click % 4 == 0)
                {
                    gpio_set_level(LED_PIN, 0);
                    if(four_click == 4)
                    {
                        four_click = 0;
                    }
                }
                else if (four_click % 2 == 0)
                {
                    gpio_set_level(LED_PIN, 1);
                }
                vTaskDelay(100/ portTICK_PERIOD_MS); 
            }
            if (!gpio_get_level(BUTTON_PIN))
            {
                full_click = true;
            }
            vTaskDelay(10 / portTICK_PERIOD_MS);
        }
    }

}