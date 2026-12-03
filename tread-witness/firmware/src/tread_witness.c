#include "tread_witness.h"

#include <stddef.h>

bool tw_valid_calibration(const tw_calibration_t *cal) {
    return cal != NULL && cal->raw0 <= TW_ADC_MAX && cal->raw1 <= TW_ADC_MAX &&
           cal->raw0 != cal->raw1 && cal->mm0 >= 0.0f && cal->mm1 >= 0.0f &&
           cal->mm0 <= 10.0f && cal->mm1 <= 10.0f && cal->mm0 != cal->mm1;
}

float tw_voltage_mv(uint16_t raw) {
    if (raw > TW_ADC_MAX) return -1.0f;
    return ((float)raw * TW_REFERENCE_MV) / (float)TW_ADC_MAX;
}

bool tw_depth_mm(uint16_t raw, const tw_calibration_t *cal, float *depth_mm) {
    if (raw > TW_ADC_MAX || depth_mm == NULL || !tw_valid_calibration(cal)) return false;
    const float ratio = ((float)raw - (float)cal->raw0) /
                        ((float)cal->raw1 - (float)cal->raw0);
    *depth_mm = cal->mm0 + ratio * (cal->mm1 - cal->mm0);
    return true;
}
