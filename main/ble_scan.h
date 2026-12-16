#pragma once

#include "esp_err.h"

/* Starts NimBLE in passive Observer mode. Does not connect or write to any device. */
esp_err_t ble_scan_start(void);
