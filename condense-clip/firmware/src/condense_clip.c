#include "condense_clip.h"
static bool wet;
static bool initialized;
static uint8_t count;
static cc_event_type candidate;
void cc_reset(void) { wet = false; initialized = false; count = 0; candidate = CC_NONE; }
bool cc_sample(uint16_t adc, int16_t temp, bool valid, uint32_t now, cc_event *e) {
    if (!e) return false;
    e->type = CC_NONE; e->time_ms = now; e->temperature_centi_c = temp;
    if (!valid) { e->type = CC_PROBE_ERROR; count = 0; candidate = CC_NONE; return true; }
    if (!initialized) { wet = false; initialized = true; }
    cc_event_type desired = wet ? (adc >= CC_DRY_ADC ? CC_DRY : CC_NONE) : (adc <= CC_WET_ADC ? CC_WET : CC_NONE);
    if (desired == CC_NONE) { count = 0; candidate = CC_NONE; return false; }
    if (candidate != desired) { candidate = desired; count = 1; } else if (count < CC_CONFIRM_SAMPLES) count++;
    if (count < CC_CONFIRM_SAMPLES) return false;
    wet = desired == CC_WET; count = 0; candidate = CC_NONE; e->type = desired; return true;
}
