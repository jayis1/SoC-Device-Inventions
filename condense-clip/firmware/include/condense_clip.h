#ifndef CONDENSE_CLIP_H
#define CONDENSE_CLIP_H
#include <stdbool.h>
#include <stdint.h>
#define CC_WET_ADC 1800u
#define CC_DRY_ADC 2200u
#define CC_CONFIRM_SAMPLES 3u
typedef enum { CC_NONE, CC_WET, CC_DRY, CC_PROBE_ERROR } cc_event_type;
typedef struct { cc_event_type type; uint32_t time_ms; int16_t temperature_centi_c; } cc_event;
/* Feed one ADC (0..4095) and probe result per second. Events use millis() wrap-safe timestamps. */
bool cc_sample(uint16_t adc, int16_t temp_centi_c, bool probe_valid, uint32_t now_ms, cc_event *event);
void cc_reset(void);
#endif
