#ifndef BT_GATT_H
#define BT_GATT_H

#include <stdint.h>
#include <stdbool.h>
#include "animation.h"
#include "command.h"
#include "esp_gatts_api.h"      // Defines esp_gatts_cb_event_t, esp_ble_gatts_cb_param_t
#include "esp_gatt_defs.h"      // Defines esp_gatt_if_t, permissions, and standard UUIDs


void gatts_event_handler(
        esp_gatts_cb_event_t event,
        esp_gatt_if_t gatts_if,
        esp_ble_gatts_cb_param_t *param
        );

#endif //BT_GATT_H
