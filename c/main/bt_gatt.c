#include "bt_gatt.h"
#include "bt_gap.h"

// Values for general att (GATT) table
enum {
    IDX_SVC,
    IDX_CHAR_A,
    IDX_CHAR_VAL_A,
    IDX_CHAR_CFG_A,
    HRS_IDX_NB, // Equals 4
};

// 2. Constants in memory so we can pass pointers (&) into gatt_db
static const uint16_t primary_service_uuid       = ESP_GATT_UUID_PRI_SERVICE;  // 0x2800
static const uint16_t char_declaration_uuid      = ESP_GATT_UUID_CHAR_DECLARE; // 0x2803
static const uint16_t char_client_config_uuid    = ESP_GATT_UUID_CHAR_CLIENT_CONFIG; // 0x2902

// Your custom UUIDs and properties
static const uint16_t MY_SERVICE_UUID            = 0x00FF;
static const uint16_t MY_CHAR_A_UUID             = 0xFF01;
static const uint8_t  char_prop_read_write_notify = ESP_GATT_CHAR_PROP_BIT_READ |
                                                    ESP_GATT_CHAR_PROP_BIT_WRITE |
                                                    ESP_GATT_CHAR_PROP_BIT_NOTIFY;

// Initial values stored in Row 2 (Data) and Row 3 (CCCD switch)
static const uint8_t char_a_initial_val[4] = {0x11, 0x22, 0x33, 0x44};
static const uint8_t cccd_initial_val[2]   = {0x00, 0x00}; // Notifications start OFF

// 3. THIS is where gatt_db comes from!
static const esp_gatts_attr_db_t gatt_db[HRS_IDX_NB] = {

    // Row 0: Service Declaration (0x2800)
    [IDX_SVC] = {
        {ESP_GATT_AUTO_RSP},
        {ESP_UUID_LEN_16, (uint8_t *)&primary_service_uuid, ESP_GATT_PERM_READ,
         sizeof(uint16_t), sizeof(MY_SERVICE_UUID), (uint8_t *)&MY_SERVICE_UUID}
    },

    // Row 1: Characteristic A Header (0x2803)
    [IDX_CHAR_A] = {
        {ESP_GATT_AUTO_RSP},
        {ESP_UUID_LEN_16, (uint8_t *)&char_declaration_uuid, ESP_GATT_PERM_READ,
         sizeof(uint8_t), sizeof(uint8_t), (uint8_t *)&char_prop_read_write_notify}
    },

    // Row 2: Characteristic A Value (0xFF01)
    [IDX_CHAR_VAL_A] = {
        {ESP_GATT_AUTO_RSP},
        {ESP_UUID_LEN_16, (uint8_t *)&MY_CHAR_A_UUID, ESP_GATT_PERM_READ | ESP_GATT_PERM_WRITE,
         500, sizeof(char_a_initial_val), (uint8_t *)char_a_initial_val}
    },

    // Row 3: Characteristic A CCCD Notification Switch (0x2902)
    [IDX_CHAR_CFG_A] = {
        {ESP_GATT_AUTO_RSP},
        {ESP_UUID_LEN_16, (uint8_t *)&char_client_config_uuid, ESP_GATT_PERM_READ | ESP_GATT_PERM_WRITE,
         sizeof(uint16_t), sizeof(cccd_initial_val), (uint8_t *)cccd_initial_val}
    },
};
uint16_t my_handle_table[HRS_IDX_NB];
uint16_t saved_conn_id = 0;
esp_gatt_if_t saved_gatts_if = ESP_GATT_IF_NONE;
bool notifications_enabled = false;
void gatts_event_handler(esp_gatts_cb_event_t event, esp_gatt_if_t gatts_if, esp_ble_gatts_cb_param_t *param) {

    switch (event) {

        case ESP_GATTS_REG_EVT:
            esp_ble_gatts_create_attr_tab(gatt_db, gatts_if, HRS_IDX_NB, 0);
            bt_gap_init_advertising();
            break;

        case ESP_GATTS_CREAT_ATTR_TAB_EVT:
            memcpy(my_handle_table, param->add_attr_tab.handles, sizeof(my_handle_table));
            esp_ble_gatts_start_service(my_handle_table[IDX_SVC]);
            break;

        case ESP_GATTS_CONNECT_EVT:
            saved_conn_id = param->connect.conn_id;
            saved_gatts_if = gatts_if;
            break;

        case ESP_GATTS_WRITE_EVT:
            if(param->write.handle == my_handle_table[IDX_CHAR_VAL_A])
            {
                ESP_LOGI("GATT", "Phone wrote %d bytes to Char A: %.*s",
                        param->write.len,
                        param->write.len,
                        (char*)param->write.value);
            }
            if(param->write.handle == my_handle_table[IDX_CHAR_CFG_A] &&
                    param->write.len == 2)
            {
                uint16_t descr_value = (param->write.value[1] << 8) | param->write.value[0];
                if(descr_value == 0x0001)
                {
                    notifications_enabled = true;
                    ESP_LOGI("GATT","Notifications Enabled!");
                }
                else if (descr_value == 0x0000)
                {
                    notifications_enabled = false;
                    ESP_LOGI("GATT", "Notifications Disabled!");
                }
            }
            command_handler(param->write.value, param->write.len);

            break;

        case ESP_GATTS_DISCONNECT_EVT:
            bt_gap_start_advertising();
            break;

        default:
            break;
    }
}
