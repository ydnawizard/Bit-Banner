#include "main.h"

void app_main(void) {

    //*****-=INIT=-*****
    //**GPIO Driver**
    GPIO_init();
    //**MAX7219 Driver**
    MAX_Init();
    //****BLUETOOTH****
    //**Iniit Non Volatile Storage**
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    //**BT Classic not needed**
    ESP_ERROR_CHECK(esp_bt_controller_mem_release(ESP_BT_MODE_CLASSIC_BT));
    //**INIT BT Controller
    esp_bt_controller_config_t bt_cfg = BT_CONTROLLER_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_bt_controller_init(&bt_cfg));
    ESP_ERROR_CHECK(esp_bt_controller_enable(ESP_BT_MODE_BLE));
    //**INIT BT Host Stack
    ESP_ERROR_CHECK(esp_bluedroid_init());
    ESP_ERROR_CHECK(esp_bluedroid_enable());
    //**Pass GAP and GATTS event handler to bluedroid
    ESP_ERROR_CHECK(esp_ble_gatts_register_callback(gatts_event_handler));
    ESP_ERROR_CHECK(esp_ble_gap_register_callback(gap_event_handler));
    //**Send initial event to the GATTS event handler
    //**This will trigger the gap advertising and kick off
    //**an event loop in GAP and GATTS
    ESP_ERROR_CHECK(esp_ble_gatts_app_register(0));
    //MAX_Test();

    //INIT ANIMATION
    struct ani time_ani;
    ani_init(&time_ani);
    time_ani.speed = 23;
    main_seq.proc = malloc(1 * sizeof(ani));
    main_seq.proc[0]  = time_ani;
    ani_str_set(&main_seq.proc[0],"Hi Mary !");
    while(1)
    {
        scroll_horizontal(&main_seq.proc[0]);
        //ani_str_set(&_dis->_ani_seq->proc[0],"International");
    }


}
