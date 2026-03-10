#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "led_strip.h"
#include "sdkconfig.h"
#include <ranges>
#include <vector>


#ifndef ZIGBEE4BUTTONS_BLINK_H
#define ZIGBEE4BUTTONS_BLINK_H

#endif //ZIGBEE4BUTTONS_BLINK_H

static uint8_t s_led_state = false;

inline TaskHandle_t xHandleBlink = NULL;

static int colors[24][3] = {
    {0, 255, 0},
    {0, 255, 0},
    {0, 255, 255},
    {0, 255, 255},
    {255,0,0},
    {255,0,0},
    {255,255,0},
    {255,255,0},
    {0,0,255},
    {0,0,255},
    {255,0,255},
    {255,0,255},
    {0,128,255},
    {0,128,255},
    {128,0,255},
    {128,0,255},
    {255,0,128},
    {255,0,128},
    {255,128,0},
    {255,128,0},
    {128,255,0},
    {128,255,0},
    {0,255,128},
    {0,255,128},
};

void configure_led(void);
void blink_led(void *pvParameters);
void blink_red(void *pvParameters);
void blink_green(void *pvParameters);

