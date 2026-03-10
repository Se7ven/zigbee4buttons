/* Blink Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "blink/blink.h"
#include "zigbee/zigbee.h"

static const char *TAG = "APP";

/* Use project configuration menu (idf.py menuconfig) to choose the GPIO to blink,
   or you can edit the following line and set a number here.
*/


extern "C" void app_main()
// void app_main()
{

    configure_led();
    xTaskCreate(blink_red, "Blink_main", 4096, NULL, 5, &xHandleBlink);
    xTaskCreate(zigbee_main, "Zigbee_main", 4096, NULL, 5, &xHandleMqtt);


}