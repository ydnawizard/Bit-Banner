#include "bt_gap.h"
static const char *TAG = "BLE_INIT";

void BT_init(void)
{
    esp_err_t ret;

    // Step 1: Initialize nonvolatile storage.
    ret = nvs_flash_init();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {

        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    ESP_ERROR_CHECK(ret);

    // Step 2: Initialize the Bluetooth controller.
    esp_bt_controller_config_t bt_cfg =
        BT_CONTROLLER_INIT_CONFIG_DEFAULT();

    ret = esp_bt_controller_init(&bt_cfg);
    ESP_ERROR_CHECK(ret);

    // Step 3: Enable Bluetooth Low Energy mode.
    ret = esp_bt_controller_enable(ESP_BT_MODE_BLE);
    ESP_ERROR_CHECK(ret);

    // Step 4: Initialize the Bluedroid host.
    ret = esp_bluedroid_init();
    ESP_ERROR_CHECK(ret);

    // Step 5: Enable the Bluedroid host.
    ret = esp_bluedroid_enable();
    ESP_ERROR_CHECK(ret);

    ESP_LOGI(TAG, "Bluetooth initialized successfully");
}

// Advertising interval parameters
static esp_ble_adv_params_t adv_params =
{
    .adv_int_min       = 0x40,  // 40 ms
    .adv_int_max       = 0x80,  // 80 ms
    .adv_type          = ADV_TYPE_IND,
    .own_addr_type     = BLE_ADDR_TYPE_PUBLIC,
    .channel_map       = ADV_CHNL_ALL,
    .adv_filter_policy = ADV_FILTER_ALLOW_SCAN_ANY_CON_ANY,
};

// Advertising packet configuration
static esp_ble_adv_data_t adv_data =
{
    .set_scan_rsp = false,
    .include_name = true,
    .include_txpower = true,
    .flag = ESP_BLE_ADV_FLAG_GEN_DISC |
            ESP_BLE_ADV_FLAG_BREDR_NOT_SPT,
};
void bt_gap_init_advertising(void) {
    esp_ble_gap_set_device_name("ESP32_Clock");
    esp_ble_gap_config_adv_data(&adv_data); // Triggers ESP_GAP_BLE_ADV_DATA_SET_COMPLETE_EVT when done
}

void bt_gap_start_advertising(void) {
    esp_ble_gap_start_advertising(&adv_params);
}

void gap_event_handler(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t *param) {
    switch (event) {

        case ESP_GAP_BLE_ADV_DATA_SET_COMPLETE_EVT:
            // The 31-byte advertising packet is now loaded into the radio!
            // TODO 1: Call the function to actually start advertising!
            bt_gap_start_advertising();
            break;

        case ESP_GAP_BLE_ADV_START_COMPLETE_EVT:
            // Bluedroid fires this to confirm whether the radio started broadcasting
            if (param->adv_start_cmpl.status == ESP_BT_STATUS_SUCCESS) {
                ESP_LOGI("GAP", "Advertising started successfully!");
            }
            break;

        default:
            break;
    }
}
