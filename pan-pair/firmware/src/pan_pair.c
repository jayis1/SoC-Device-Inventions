#include "pan_pair.h"
#include <stdio.h>

pan_reading_t pan_pair_decode(uint32_t frame) {
    pan_reading_t result = {0, 0, 0};
    int32_t raw = (int32_t)((frame >> 18) & 0x3fffU);
    if ((raw & 0x2000) != 0) raw -= 0x4000;
    result.fault = (uint8_t)(frame & 0x07U);
    if ((frame & 0x00010000U) != 0 || result.fault != 0) return result;
    result.milli_c = raw * 250;
    result.valid = 1;
    return result;
}

void pan_pair_format(char *out, unsigned long ms, pan_reading_t a, pan_reading_t b) {
    if (!out) return;
    if (a.valid && b.valid) {
        (void)snprintf(out, 96, "%lu,%.2f,%.2f,%02x,%02x\n", ms,
            (double)a.milli_c / 1000.0, (double)b.milli_c / 1000.0,
            (unsigned)a.fault, (unsigned)b.fault);
    } else {
        (void)snprintf(out, 96, "%lu,%s,%s,%02x,%02x\n", ms,
            a.valid ? "valid" : "nan", b.valid ? "valid" : "nan",
            (unsigned)a.fault, (unsigned)b.fault);
    }
}
