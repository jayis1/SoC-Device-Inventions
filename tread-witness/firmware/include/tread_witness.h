#ifndef TREAD_WITNESS_H
#define TREAD_WITNESS_H

#include <stdbool.h>
#include <stdint.h>

#define TW_ADC_MAX 4095u
#define TW_REFERENCE_MV 3300.0f

typedef struct {
    uint16_t raw0;
    uint16_t raw1;
    float mm0;
    float mm1;
} tw_calibration_t;

bool tw_valid_calibration(const tw_calibration_t *cal);
float tw_voltage_mv(uint16_t raw);
bool tw_depth_mm(uint16_t raw, const tw_calibration_t *cal, float *depth_mm);

#endif
