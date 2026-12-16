#include <stdio.h>
#include <string.h>

#include "esp_err.h"
#include "esp_log.h"

#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"

#include "ble_scan.h"
#include "hardware_config.h"

static const char *TAG = "ble_scan";

static int ble_gap_event_cb(struct ble_gap_event *event, void *arg);

static void ble_host_task(void *param)
{
    (void)param;
    ESP_LOGI(TAG, "NimBLE host task started");
    nimble_port_run();
    nimble_port_freertos_deinit();
}

static void start_passive_scan(void)
{
    uint8_t own_addr_type = 0;
    struct ble_gap_disc_params params = {0};

    int rc = ble_hs_id_infer_auto(0, &own_addr_type);
    if (rc != 0) {
        ESP_LOGE(TAG, "Cannot determine own BLE address type: rc=%d", rc);
        return;
    }

    /* Passive scanning avoids scan requests and does not connect to peripherals. */
    params.filter_duplicates = 1;
    params.passive = 1;
    params.itvl = 0;
    params.window = 0;
    params.filter_policy = 0;
    params.limited = 0;

    rc = ble_gap_disc(own_addr_type, BLE_HS_FOREVER, &params, ble_gap_event_cb, NULL);
    if (rc != 0) {
        ESP_LOGE(TAG, "Cannot start passive BLE scan: rc=%d", rc);
        return;
    }

    ESP_LOGI(TAG, "Passive BLE scan started; target MAC=%s", SURPLIFE_TARGET_BLE_MAC);
}

static void ble_host_on_sync(void)
{
    int rc = ble_hs_util_ensure_addr(0);
    if (rc != 0) {
        ESP_LOGE(TAG, "Cannot ensure local BLE identity address: rc=%d", rc);
        return;
    }
    start_passive_scan();
}

static void ble_host_on_reset(int reason)
{
    ESP_LOGE(TAG, "NimBLE host reset; reason=%d", reason);
}

static void format_address(const uint8_t addr[6], char out[18])
{
    /* NimBLE stores the BLE address least-significant octet first. */
    (void)snprintf(out, 18, "%02X:%02X:%02X:%02X:%02X:%02X",
                   addr[5], addr[4], addr[3], addr[2], addr[1], addr[0]);
}

static int ble_gap_event_cb(struct ble_gap_event *event, void *arg)
{
    (void)arg;

    switch (event->type) {
    case BLE_GAP_EVENT_DISC: {
        char address[18];
        format_address(event->disc.addr.val, address);
        ESP_LOGI(TAG, "Advertisement: addr=%s type=%u rssi=%d len=%u",
                 address,
                 (unsigned)event->disc.addr.type,
                 (int)event->disc.rssi,
                 (unsigned)event->disc.length_data);
        ESP_LOG_BUFFER_HEX_LEVEL(TAG, event->disc.data,
                                 event->disc.length_data, ESP_LOG_INFO);
        if (strcmp(address, SURPLIFE_TARGET_BLE_MAC) == 0) {
            ESP_LOGI(TAG, "TARGET MAC OBSERVED. Advertisement captured; no connection initiated.");
        }
        return 0;
    }
    case BLE_GAP_EVENT_DISC_COMPLETE:
        ESP_LOGW(TAG, "Passive scan completed; reason=%d", event->disc_complete.reason);
        return 0;
    default:
        return 0;
    }
}

esp_err_t ble_scan_start(void)
{
    esp_err_t err = nimble_port_init();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "nimble_port_init failed: %s", esp_err_to_name(err));
        return err;
    }

    ble_hs_cfg.reset_cb = ble_host_on_reset;
    ble_hs_cfg.sync_cb = ble_host_on_sync;

    nimble_port_freertos_init(ble_host_task);
    return ESP_OK;
}
