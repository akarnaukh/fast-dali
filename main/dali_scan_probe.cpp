#include "dali_scan_probe.h"

DaliScanResult dali_scan_probe(uint8_t address, bool existing, DaliScanQuery query,
                              void *context, dali_scan_device_t *device)
{
    *device = {};
    device->address = address;
    auto read = [&](uint8_t opcode, uint8_t *value, bool dt8 = false) {
        return query(context, address, opcode, value, dt8);
    };
    auto failure = [](DaliScanReply result) {
        return result == DaliScanReply::Error ? DaliScanResult::Error : DaliScanResult::Incomplete;
    };

    auto result = read(0x90, &device->status); // QUERY STATUS; zero is a valid reply.
    if (result == DaliScanReply::Missing) result = read(0x90, &device->status);
    if (result == DaliScanReply::Missing) return DaliScanResult::Absent;
    if (result != DaliScanReply::Ok) return failure(result);
    if (existing) return DaliScanResult::Found;

    uint8_t type = 0;
    result = read(0x99, &type);
    if (result != DaliScanReply::Ok) return failure(result);
    bool switching = type == 7;
    bool colour = type == 8;
    if (type == 255) {
        // QUERY NEXT DEVICE TYPE must immediately follow QUERY DEVICE TYPE / NEXT.
        int previous = -1;
        for (unsigned count = 0; count < 255; ++count) {
            result = read(0xA7, &type);
            if (result != DaliScanReply::Ok) return failure(result);
            if (type == 254) break;
            if (type == 255 || type <= previous) return DaliScanResult::Incomplete;
            switching |= type == 7;
            colour |= type == 8;
            previous = type;
        }
    }
    device->brightness = !switching;
    if (colour) {
        uint8_t features = 0;
        result = read(0xF9, &features, true); // ENABLE DEVICE TYPE 8 + QUERY COLOUR TYPE FEATURES.
        if (result != DaliScanReply::Ok) return failure(result);
        const unsigned channels = features >> 5;
        if (channels > 6 || ((features >> 2) & 7) > 6) return DaliScanResult::Incomplete;
        device->color_temperature = (features & 0x02) != 0;
        device->rgbw = channels >= 3;
    }

    uint8_t low = 0, high = 0;
    result = read(0xC0, &low);
    if (result != DaliScanReply::Ok) return failure(result);
    result = read(0xC1, &high);
    if (result != DaliScanReply::Ok) return failure(result);
    device->groups_mask = static_cast<uint16_t>(low | (high << 8));
    for (unsigned scene = 0; scene < 16; ++scene) {
        uint8_t level = 0;
        result = read(static_cast<uint8_t>(0xB0 + scene), &level);
        if (result != DaliScanReply::Ok) return failure(result);
        if (level != 255) device->scenes_mask |= static_cast<uint16_t>(1U << scene);
    }
    return DaliScanResult::Found;
}