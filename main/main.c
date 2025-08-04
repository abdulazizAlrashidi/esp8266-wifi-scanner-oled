/**
 * ESP8266 Wi-Fi Scanner with OLED Display
 *
 * Scans for nearby Wi-Fi access points, displays their SSID, auth mode, and signal strength
 * on an SSD1306 OLED screen. Pressing the flash button cycles through detected networks.
 *
 * Dependencies: ESP8266 RTOS SDK, SSD1306 driver
 */

#include <stdio.h>
#include <string.h>

#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_log.h"
#include "esp_event.h"

#include "ssd1306.h"

#define MAX_APs 20              // The number of maximum scanned wifi APs
#define FLASH_BUTTON_GPIO 0     // The default GPIO pin of the flash button

/**
 * Returns a human-readable string representing the Wi-Fi auth mode.
 */
const char* get_auth_mode_name(wifi_auth_mode_t wifi_auth_mode) {
    switch (wifi_auth_mode) {
        case WIFI_AUTH_OPEN:
            return "open";
        case WIFI_AUTH_WEP:
            return "wep";
        case WIFI_AUTH_WPA_PSK:
            return "wpa_psk";
        case WIFI_AUTH_WPA2_PSK:
            return "wpa2_psk";
        case WIFI_AUTH_WPA_WPA2_PSK:
            return "wpa_wpa2_psk";
        case WIFI_AUTH_WPA2_ENTERPRISE:
            return "wpa2_enterprise";
        case WIFI_AUTH_WPA3_PSK:
            return "wpa3_psk";
        case WIFI_AUTH_WPA2_WPA3_PSK:
            return "wpa2_wpa3_psk";
        case WIFI_AUTH_MAX:
            return "max";
        default:
            return "unknown";
    }
}

/**
 * Converts RSSI (signal strength) value to a visual bar representation.
 */
const char* get_signal_strength(int8_t signal_strength) {
    if (signal_strength <= -90) {
        return "signal [*    ]";   // 1/5
    } else if (signal_strength <= -75) {
        return "signal [**   ]";   // 2/5
    } else if (signal_strength <= -65) {
        return "signal [***  ]";   // 3/5
    } else if (signal_strength <= -55) {
        return "signal [**** ]";   // 4/5
    } else {
        return "signal [*****]";   // 5/5
    }
}



void app_main(void)
{
    // Initialize NVS and Wi-Fi
    nvs_flash_init();
    esp_event_loop_create_default();
    wifi_init_config_t wifi_init_config = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&wifi_init_config);
    esp_wifi_start();
    
    // Initialize and start Wi-Fi scan
    wifi_scan_config_t wifi_scan_config = {};
    esp_wifi_scan_start(&wifi_scan_config, true);
    wifi_ap_record_t wifi_record[MAX_APs];
    uint16_t max_records = MAX_APs;
    esp_wifi_scan_get_ap_records(&max_records, wifi_record);

    // Configure GPIO for flash button
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << FLASH_BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

    int wifi_record_index = 0;
    char str[] = "No SSID Found";
    
    // Initialize and display first Wi-Fi record on OLED
    ssd1306_init();
    
    
    if (max_records > 0) {
        sprintf(str, "SSID");
        ssd1306_draw_string_centered(0, str, 1, 1, COLOR_WHITE);
        ssd1306_draw_string_centered(9, (char*) wifi_record[wifi_record_index].ssid, 1, 1, COLOR_WHITE);
        ssd1306_draw_string_centered(16, "------------------", 1, 1, COLOR_WHITE);
        ssd1306_draw_string_centered(24, "auth mode", 1, 1, COLOR_WHITE);
        ssd1306_draw_string_centered(34, get_auth_mode_name(wifi_record[wifi_record_index].authmode), 1, 1, COLOR_WHITE);
        ssd1306_draw_string_centered(42, "------------------", 1, 1, COLOR_WHITE);
        ssd1306_draw_string_centered(49, get_signal_strength(wifi_record[wifi_record_index].rssi), 1, 1, COLOR_WHITE);
    } else {
        ssd1306_draw_string_centered(25, str, 1, 1, COLOR_WHITE);
    }
    ssd1306_display();

    int last_level = 1;  // Assume unpressed at start (HIGH)
    
    // Main loop: wait for button press to cycle through networks
    while (1) {
        int current_level = gpio_get_level(FLASH_BUTTON_GPIO);
        if (last_level == 0 && current_level == 1) {
            if (max_records > 0) {
                ssd1306_draw_string_centered(9, (char*) wifi_record[wifi_record_index].ssid, 1, 1, COLOR_BLACK);
                ssd1306_draw_string_centered(34, get_auth_mode_name(wifi_record[wifi_record_index].authmode), 1, 1, COLOR_BLACK);
                ssd1306_draw_string_centered(49, get_signal_strength(wifi_record[wifi_record_index].rssi), 1, 1, COLOR_BLACK);
                ssd1306_display();
                if (wifi_record_index == max_records - 1) wifi_record_index = 0;
                else wifi_record_index++;
                ssd1306_draw_string_centered(9, (char*) wifi_record[wifi_record_index].ssid, 1, 1, COLOR_WHITE);
                ssd1306_draw_string_centered(34, get_auth_mode_name(wifi_record[wifi_record_index].authmode), 1, 1, COLOR_WHITE);
                ssd1306_draw_string_centered(49, get_signal_strength(wifi_record[wifi_record_index].rssi), 1, 1, COLOR_WHITE);
                ssd1306_display();
            }
        }
        last_level = current_level;
        vTaskDelay(pdMS_TO_TICKS(10));  // Debounce delay
    }
}