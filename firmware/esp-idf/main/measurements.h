#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float temperature_c;
    float humidity_percent;
} sht31_sample_t;

// A corrupt temperature or humidity word invalidates the whole sample.
bool sht31_decode(const uint8_t frame[6], sht31_sample_t *sample);
float bh1750_high_res_lux(const uint8_t frame[2]);

#ifdef __cplusplus
}
#endif
