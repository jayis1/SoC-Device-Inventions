#include "tread_witness.h"

#include <assert.h>
#include <math.h>
#include <stddef.h>

int main(void) {
    const tw_calibration_t cal = {100u, 4000u, 0.0f, 10.0f};
    float mm = -99.0f;
    assert(tw_valid_calibration(&cal));
    assert(fabsf(tw_voltage_mv(0u)) < 0.01f);
    assert(fabsf(tw_voltage_mv(TW_ADC_MAX) - 3300.0f) < 0.01f);
    assert(tw_voltage_mv((uint16_t)(TW_ADC_MAX + 1u)) < 0.0f);
    assert(tw_depth_mm(100u, &cal, &mm) && fabsf(mm) < 0.001f);
    assert(tw_depth_mm(2050u, &cal, &mm) && mm > 4.99f && mm < 5.01f);
    assert(tw_depth_mm(4000u, &cal, &mm) && fabsf(mm - 10.0f) < 0.001f);
    assert(!tw_depth_mm(1u, NULL, &mm));
    assert(!tw_depth_mm(4096u, &cal, &mm));
    assert(!tw_depth_mm(100u, &cal, NULL));
    const tw_calibration_t degenerate = {10u, 10u, 0.0f, 5.0f};
    assert(!tw_valid_calibration(&degenerate));
    const tw_calibration_t outside = {10u, 20u, 0.0f, 11.0f};
    assert(!tw_valid_calibration(&outside));
    return 0;
}
