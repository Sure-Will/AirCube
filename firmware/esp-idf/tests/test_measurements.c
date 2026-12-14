#include "measurements.h"
#include <stdio.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "Line %d failed: %s\n", __LINE__, #condition); \
        return 1; \
    } \
} while (0)

int main(void)
{
    // Sensirion gives CRC(0xBEEF) = 0x92. Use different words to catch swapped fields.
    uint8_t frame[] = {0x66, 0x66, 0x93, 0xbe, 0xef, 0x92};
    sht31_sample_t sample;
    CHECK(sht31_decode(frame, &sample));
    CHECK(sample.temperature_c == 25.0f);
    CHECK(sample.humidity_percent > 74.58f && sample.humidity_percent < 74.59f);

    for (int i = 0; i < 6; ++i) {
        frame[i] ^= 1;
        sample.temperature_c = 0;
        sample.humidity_percent = 0;
        CHECK(!sht31_decode(frame, &sample));
        CHECK(sample.temperature_c == 0 && sample.humidity_percent == 0);
        frame[i] ^= 1;
    }

    const uint8_t limits[] = {0, 0, 0x81, 0xff, 0xff, 0xac};
    CHECK(sht31_decode(limits, &sample));
    CHECK(sample.temperature_c == -45.0f && sample.humidity_percent == 100.0f);

    // ROHM high-resolution example at the default measurement time.
    const uint8_t light[] = {0x83, 0x90};
    float lux = bh1750_high_res_lux(light);
    CHECK(lux > 28066.6f && lux < 28066.7f);
    return 0;
}
