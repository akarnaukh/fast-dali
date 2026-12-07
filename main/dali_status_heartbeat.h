#pragma once

#include "esp_err.h"

esp_err_t dali_status_heartbeat_start(void);
void dali_status_heartbeat_set_interval(uint32_t seconds);
uint32_t dali_status_heartbeat_get_interval(void);
