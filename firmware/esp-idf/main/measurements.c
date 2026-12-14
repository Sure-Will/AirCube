#include "measurements.h"

static uint16_t read_be16(const uint8_t *data)
{
    return ((uint16_t)data[0] << 8) | data[1];
}

static uint8_t sht31_crc(const uint8_t *word)
{
    uint8_t crc = 0xff;
    for (int i = 0; i < 2; ++i) {
        crc ^= word[i];
        for (int bit = 0; bit < 8; ++bit) {
            crc = (crc & 0x80) ? (crc << 1) ^ 0x31 : crc << 1;
        }
    }
    return crc;
}

bool sht31_decode(const uint8_t frame[6], sht31_sample_t *sample)
{
    if (sht31_crc(frame) != frame[2] || sht31_crc(frame + 3) != frame[5]) {
        return false;
    }
    sample->temperature_c = -45.0f + 175.0f * read_be16(frame) / 65535.0f;
    sample->humidity_percent = 100.0f * read_be16(frame + 3) / 65535.0f;
    return true;
}

float bh1750_high_res_lux(const uint8_t frame[2])
{
    return read_be16(frame) / 1.2f;
}
