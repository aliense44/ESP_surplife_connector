#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>

#include "esp_err.h"
#include "esp_heap_caps.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_idf_version.h"
#include "nvs_flash.h"

#include "hardware_config.h"
#include "ble_scan.h"

static const char *TAG = "surplife_gateway";

static esp_err_t init_nvs(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_LOGW(TAG, "NVS needs recovery; erasing NVS partition only");
        ESP_RETURN_ON_ERROR(nvs_flash_erase(), TAG, "NVS erase failed");
        err = nvs_flash_init();
    }
    return err;
}

static void log_memory_status(void)
{
    const size_t heap_total = heap_caps_get_total_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    const size_t heap_free = heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    const size_t psram_total = heap_caps_get_total_size(MALLOC_CAP_SPIRAM);
    const size_t psram_free = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);

    ESP_LOGI(TAG, "Internal 8-bit heap: free=%u / total=%u bytes",
             (unsigned)heap_free, (unsigned)heap_total);
    ESP_LOGI(TAG, "PSRAM heap: free=%u / total=%u bytes",
             (unsigned)psram_free, (unsigned)psram_total);
    ESP_LOGI(TAG, "Minimum free heap since boot: %u bytes",
             (unsigned)esp_get_minimum_free_heap_size());
}

void app_main(void)
{
    ESP_LOGI(TAG, "Surplife ESP Gateway booting");
    ESP_LOGI(TAG, "Board profile: %s", SURPLIFE_BOARD_NAME);
    ESP_LOGI(TAG, "ESP-IDF: %s", esp_get_idf_version());
    ESP_LOGI(TAG, "Compile-time ESP-IDF version: %d.%d.%d",
             ESP_IDF_VERSION_MAJOR, ESP_IDF_VERSION_MINOR, ESP_IDF_VERSION_PATCH);
    ESP_LOGI(TAG, "Target controller MAC: %s / product 0x%04X",
             SURPLIFE_TARGET_BLE_MAC, SURPLIFE_TARGET_PRODUCT_ID);
    ESP_LOGI(TAG, "Target matrix configured by project: %ux%u (%u pixels)",
             SURPLIFE_TARGET_WIDTH, SURPLIFE_TARGET_HEIGHT, SURPLIFE_TARGET_PIXEL_COUNT);
    ESP_LOGI(TAG, "OLED reserved: SH1106 %ux%u, I2C address 0x%02X, SDA GPIO%u, SCL GPIO%u",
             SURPLIFE_OLED_WIDTH, SURPLIFE_OLED_HEIGHT, SURPLIFE_OLED_I2C_ADDRESS,
             SURPLIFE_OLED_SDA_GPIO, SURPLIFE_OLED_SCL_GPIO);

    ESP_ERROR_CHECK(init_nvs());
    log_memory_status();

    ESP_ERROR_CHECK(ble_scan_start());
    ESP_LOGI(TAG, "Bootstrap complete. Passive BLE scanning is active; Wi-Fi, GATT connection, display and HTTP server are not started yet.");
}
