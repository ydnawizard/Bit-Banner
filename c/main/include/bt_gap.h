#ifndef BT_H_
#define BT_H_

#include <stdio.h>
#include <string.h>

#include "nvs_flash.h"
#include "esp_err.h"
#include "esp_log.h"

#include "esp_bt.h"
#include "esp_bt_main.h"
#include "esp_gap_ble_api.h"

#define DEVICE_NAME "CLEAN YOUR ROOM GRANT"



void gap_event_handler(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t *param);
void bt_gap_start_advertising(void);
void bt_gap_init_advertising(void);
#endif //BT_H_
