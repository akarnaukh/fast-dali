#pragma once

#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

struct dali_frame_event_t {
    uint32_t data;
    uint8_t length;
    bool is_backward_frame;
    bool scan_frame;
};

struct dali_tx_frame_t {
    uint8_t bit_length;
    uint8_t data[3];
};

esp_err_t dali_sniffer_start(void);
QueueHandle_t dali_sniffer_get_event_queue(void);
esp_err_t dali_sniffer_send_frame(uint8_t address_byte, uint8_t data_byte);
esp_err_t dali_sniffer_send_frames(const dali_tx_frame_t *frames, size_t frame_count);

// The owning task may query/send until end_scan; other transmitters fail promptly.
esp_err_t dali_sniffer_begin_scan(void);
void dali_sniffer_end_scan(void);
// ESP_ERR_NOT_FOUND means no reply; transport errors are reported separately.
esp_err_t dali_sniffer_query(uint8_t address, uint8_t opcode, uint8_t *reply, bool dt8 = false);
