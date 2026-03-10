/*
 * SPDX-FileCopyrightText: 2021-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier:  LicenseRef-Included
 *
 * Zigbee HA_on_off_switch Example
 *
 * This example code is in the Public Domain (or CC0 licensed, at your option.)
 *
 * Unless required by applicable law or agreed to in writing, this
 * software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
 * CONDITIONS OF ANY KIND, either express or implied.
 */

#include "string.h"
#include "freertos/FreeRTOS.h"
#include "esp_err.h"
#include "esp_check.h"
#include "esp_log.h"
#include "ha/esp_zigbee_ha_standard.h"
#include "zcl_utility.h"
#include "zigbee.h"
#include "switch_driver.h"
#include <ranges>

#if !defined ZB_ED_ROLE
#error Define ZB_ED_ROLE in idf.py menuconfig to compile light switch (End Device) source code.
#endif
#define TAG "zigbee"
static void esp_zb_task(void *pvParameters)
{
    /* initialize Zigbee stack */
    esp_zb_cfg_t zb_nwk_cfg = {};
    zb_nwk_cfg.esp_zb_role = ESP_ZB_DEVICE_TYPE_ED;
    zb_nwk_cfg.install_code_policy = false;
    zb_nwk_cfg.nwk_cfg.zed_cfg = {
        .ed_timeout = ESP_ZB_ED_AGING_TIMEOUT_64MIN,
        .keep_alive = 3000,
    };

    esp_zb_init(&zb_nwk_cfg);
    uint8_t test_attr;
    test_attr = 0;
    /* basic cluster create with fully customized */
    ESP_LOGI(TAG, "Button count: %d", sizeof(test_attr));

    esp_zb_attribute_list_t *esp_zb_basic_cluster_arr[] = {};
    esp_zb_attribute_list_t *esp_zb_identify_cluster_arr[] = {};
    esp_zb_attribute_list_t *esp_zb_on_off_client_cluster_arr[] = {};
    esp_zb_attribute_list_t *esp_zb_identify_client_cluster_arr[] = {};

    esp_zb_cluster_list_t *esp_zb_cluster_list_arr[] = {};

    esp_zb_endpoint_config_t endpoint_config_arr[] = {};

    esp_zb_ep_list_t *esp_zb_ep_list = esp_zb_ep_list_create();

    for (int i = 1; i <= std::size(button_func_pair); i++) {
        esp_zb_basic_cluster_arr[i] = esp_zb_zcl_attr_list_create(ESP_ZB_ZCL_CLUSTER_ID_BASIC);
        esp_zb_basic_cluster_add_attr(esp_zb_basic_cluster_arr[i], ESP_ZB_ZCL_ATTR_BASIC_MANUFACTURER_NAME_ID, ESP_MANUFACTURER_NAME);
        esp_zb_basic_cluster_add_attr(esp_zb_basic_cluster_arr[i], ESP_ZB_ZCL_ATTR_BASIC_MODEL_IDENTIFIER_ID, ESP_MODEL_IDENTIFIER);
        esp_zb_basic_cluster_add_attr(esp_zb_basic_cluster_arr[i], ESP_ZB_ZCL_ATTR_BASIC_ZCL_VERSION_ID, &test_attr);
        esp_zb_basic_cluster_add_attr(esp_zb_basic_cluster_arr[i], ESP_ZB_ZCL_ATTR_BASIC_POWER_SOURCE_ID, &test_attr);
        esp_zb_cluster_update_attr(esp_zb_basic_cluster_arr[i], ESP_ZB_ZCL_ATTR_BASIC_ZCL_VERSION_ID, &test_attr);

        esp_zb_identify_cluster_arr[i] = esp_zb_zcl_attr_list_create(ESP_ZB_ZCL_CLUSTER_ID_IDENTIFY);
        esp_zb_identify_cluster_add_attr(esp_zb_identify_cluster_arr[i], ESP_ZB_ZCL_ATTR_IDENTIFY_IDENTIFY_TIME_ID, &test_attr);

        esp_zb_on_off_client_cluster_arr[i] = esp_zb_zcl_attr_list_create(ESP_ZB_ZCL_CLUSTER_ID_ON_OFF);
        esp_zb_identify_client_cluster_arr[i] = esp_zb_zcl_attr_list_create(ESP_ZB_ZCL_CLUSTER_ID_IDENTIFY);

        esp_zb_cluster_list_arr[i] = esp_zb_zcl_cluster_list_create();

        esp_zb_cluster_list_add_basic_cluster(esp_zb_cluster_list_arr[i], esp_zb_basic_cluster_arr[i], ESP_ZB_ZCL_CLUSTER_SERVER_ROLE);
        esp_zb_cluster_list_add_identify_cluster(esp_zb_cluster_list_arr[i], esp_zb_identify_cluster_arr[i], ESP_ZB_ZCL_CLUSTER_SERVER_ROLE);
        esp_zb_cluster_list_add_on_off_cluster(esp_zb_cluster_list_arr[i], esp_zb_on_off_client_cluster_arr[i], ESP_ZB_ZCL_CLUSTER_CLIENT_ROLE);
        esp_zb_cluster_list_add_identify_cluster(esp_zb_cluster_list_arr[i], esp_zb_identify_client_cluster_arr[i], ESP_ZB_ZCL_CLUSTER_CLIENT_ROLE);

        endpoint_config_arr[i] = {
            .endpoint = static_cast<uint8_t>(i),
            .app_profile_id = ESP_ZB_AF_HA_PROFILE_ID,
            .app_device_id = ESP_ZB_HA_ON_OFF_SWITCH_DEVICE_ID,
            .app_device_version = 0
        };

        ESP_ERROR_CHECK(esp_zb_ep_list_add_ep(esp_zb_ep_list, esp_zb_cluster_list_arr[i], endpoint_config_arr[i]));

    }
    ESP_ERROR_CHECK(esp_zb_device_register(esp_zb_ep_list));
    esp_zb_core_action_handler_register(zb_action_handler);
    ESP_ERROR_CHECK(esp_zb_set_primary_network_channel_set(ESP_ZB_PRIMARY_CHANNEL_MASK));
    ESP_ERROR_CHECK(esp_zb_set_secondary_network_channel_set(ESP_ZB_SECONDARY_CHANNEL_MASK));
    ESP_ERROR_CHECK(esp_zb_start(true));
    esp_zb_stack_main_loop();
}


void zigbee_main(void *pvParameters) {

    esp_zb_platform_config_t config = {
        .radio_config = ESP_ZB_DEFAULT_RADIO_CONFIG(),
        .host_config = ESP_ZB_DEFAULT_HOST_CONFIG(),
    };
    ESP_ERROR_CHECK(esp_zb_platform_config(&config));

    // while (true) {
        // ESP_LOGI(TAG, "main task started");
    // }
    esp_zb_task(pvParameters);
}

