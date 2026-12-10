#pragma once

#include <stdint.h>

enum class DaliScanReply { Ok, Missing, Error };
enum class DaliScanResult { Absent, Found, Incomplete, Error };
using DaliScanQuery = DaliScanReply (*)(void *, uint8_t, uint8_t, uint8_t *, bool);

struct dali_scan_device_t {
    uint8_t address;
    uint8_t status;
    bool brightness;
    bool color_temperature;
    bool rgbw;
    uint16_t groups_mask;
    uint16_t scenes_mask;
};

// Read-only control-gear discovery. Existing devices only need a presence/status query.
DaliScanResult dali_scan_probe(uint8_t address, bool existing, DaliScanQuery query,
                              void *context, dali_scan_device_t *device);